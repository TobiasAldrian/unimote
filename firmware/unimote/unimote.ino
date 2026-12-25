/*
 * Unimote: universelle IR-Lernfernbedienung
 * Hardware:   Arduino Nano (ATmega328P) oder Arduino Mega 2560, gleiche Pins
 * Bibliothek: IRremote 4.7.1
 *
 * Verdrahtung:
 *   D2 -> Learn-Taster -> GND
 *   D3 -> Send-Taster -> GND
 *   D4 <- KY-022 Signal (S)
 *   D5 -> 330 Ohm -> Status-LED -> GND
 *   D9 -> 330 Ohm -> Basis 2N2222A, der die TSAL-LED schaltet
 *
 * Learn (D2): wartet bis zu 10 Sekunden auf ein IR-Signal und speichert es.
 *             3x kurzes Blinken = gespeichert, 10x schnelles Blinken = Fehler.
 * Send (D3):  sendet den gespeicherten Code. Ohne Code: 10x schnelles Blinken.
 */

// Diese Einstellungen muessen VOR dem #include stehen, sonst wirken sie nicht.
#define RAW_BUFFER_LENGTH 504   // reicht genau fuer MAX_ZEITWERTE, siehe unten
#define NO_LED_FEEDBACK_CODE    // kein automatisches Blinken durch IRremote
#define IR_SEND_PIN 9           // Transistor mit TSAL-LED

#include <IRremote.hpp>
#include <EEPROM.h>
#include <util/crc16.h>

// ---------------------------------------------------------------- Pins
const uint8_t PIN_TASTER_LEARN = 2;
const uint8_t PIN_TASTER_SEND = 3;
const uint8_t PIN_IR_EMPFAENGER = 4;
const uint8_t PIN_STATUS_LED = 5;

// ---------------------------------------------------------------- Einstellungen
const unsigned long ENTPRELLZEIT_MS = 30;
const unsigned long LERNZEIT_MS = 10000;      // so lange wartet Learn auf ein Signal
const unsigned long WIEDERHOLFENSTER_MS = 300; // Suche nach einem gleichen zweiten Signal
const uint16_t MIN_ZEITWERTE = 11;            // kuerzere Signale sind Stoerungen
const uint8_t MAX_ZEITARTEN = 5;              // siehe istStoerung()
const uint8_t TRAEGER_KHZ = 38;               // der KY-022 kann die Frequenz nicht messen

// ---------------------------------------------------------------- Speicherformat
// Benutzt werden 1024 Byte EEPROM (beim Nano alles, beim Mega ein Viertel),
// geteilt in zwei Plaetze zu 512 Byte. Ein neuer Code kommt immer in den Platz,
// der gerade nicht benutzt wird. Faellt beim Schreiben der Strom aus, ist der
// alte Code deshalb noch vollstaendig da.
//
// Jeder Zeitwert belegt 1 Byte in Schritten von 50 us, so wie IRremote misst.
// Platz: 512 - 10 Byte Kopf = 502 Byte. Ein Signal beginnt und endet immer
// mit "Licht an", hat also eine ungerade Anzahl: hoechstens 501 Zeitwerte.
struct Kopf {
  uint16_t kennung;         // fester Wert, erkennt ein Unimote-Format
  uint8_t laufnummer;       // der Platz mit der neueren Nummer gilt
  uint8_t traegerKHz;
  uint16_t anzahl;          // Anzahl der Zeitwerte
  uint8_t wiederholungen;   // so oft wird das Signal zusaetzlich gesendet
  uint8_t pauseMs;          // Pause zwischen den Wiederholungen
  uint16_t pruefsumme;      // CRC-16 ueber den Kopf davor und alle Zeitwerte
};

const uint16_t KENNUNG = 0x5531;              // "U1"
const uint16_t PLATZ_GROESSE = 512;
const uint16_t MAX_ZEITWERTE = 501;
const uint8_t KEIN_PLATZ = 255;

static_assert(sizeof(Kopf) == 10, "Kopf hat eine unerwartete Groesse");
static_assert(sizeof(Kopf) + MAX_ZEITWERTE <= PLATZ_GROESSE, "Platz zu klein");
static_assert(2 * PLATZ_GROESSE <= E2END + 1, "EEPROM zu klein");
static_assert(MAX_ZEITWERTE + 3 == RAW_BUFFER_LENGTH, "Puffer passt nicht zum Speicher");

Kopf kopf;                                    // aktuell geladener Code
uint8_t zeitwerte[MAX_ZEITWERTE];             // Zeitwerte dazu
uint8_t aktiverPlatz = KEIN_PLATZ;

enum Lernergebnis { GELERNT, KEIN_SIGNAL, SIGNAL_ZU_LANG, SPEICHERFEHLER };

// ---------------------------------------------------------------- Taster
struct Taster {
  uint8_t pin;
  bool stabil;                   // entprellter Zustand, HIGH = losgelassen
  bool letzterRohwert;
  unsigned long letzteAenderung;
};

Taster tasterLearn = { PIN_TASTER_LEARN, HIGH, HIGH, 0 };
Taster tasterSend = { PIN_TASTER_SEND, HIGH, HIGH, 0 };

// Liefert genau einmal pro Tastendruck true.
bool wurdeGedrueckt(Taster &t) {
  bool rohwert = digitalRead(t.pin);
  if (rohwert != t.letzterRohwert) {
    t.letzterRohwert = rohwert;
    t.letzteAenderung = millis();
  }
  if (rohwert != t.stabil && millis() - t.letzteAenderung >= ENTPRELLZEIT_MS) {
    t.stabil = rohwert;
    return t.stabil == LOW;
  }
  return false;
}

// ---------------------------------------------------------------- Status-LED
void blinke(uint8_t anzahl, unsigned int anMs, unsigned int ausMs) {
  for (uint8_t i = 0; i < anzahl; i++) {
    digitalWrite(PIN_STATUS_LED, HIGH);
    delay(anMs);
    digitalWrite(PIN_STATUS_LED, LOW);
    delay(ausMs);
  }
}

void meldeErfolg() { blinke(3, 150, 150); }
void meldeFehler() { blinke(10, 50, 50); }

// ---------------------------------------------------------------- EEPROM
uint16_t adresseVon(uint8_t platz) {
  return platz * PLATZ_GROESSE;
}

uint16_t crcUeberKopf(const Kopf &k) {
  uint16_t crc = 0xFFFF;
  const uint8_t *bytes = (const uint8_t *)&k;
  for (uint8_t i = 0; i < offsetof(Kopf, pruefsumme); i++) {
    crc = _crc_ccitt_update(crc, bytes[i]);
  }
  return crc;
}

// Liest den Kopf eines Platzes und prueft Kennung, Laenge und Pruefsumme.
bool istPlatzGueltig(uint8_t platz, Kopf &k) {
  EEPROM.get(adresseVon(platz), k);
  if (k.kennung != KENNUNG || k.anzahl < MIN_ZEITWERTE || k.anzahl > MAX_ZEITWERTE) {
    return false;
  }
  uint16_t crc = crcUeberKopf(k);
  uint16_t start = adresseVon(platz) + sizeof(Kopf);
  for (uint16_t i = 0; i < k.anzahl; i++) {
    crc = _crc_ccitt_update(crc, EEPROM.read(start + i));
  }
  return crc == k.pruefsumme;
}

// Laedt den neuesten gueltigen Code. Liefert false, wenn es keinen gibt.
bool ladeCode() {
  Kopf a, b;
  bool aGueltig = istPlatzGueltig(0, a);
  bool bGueltig = istPlatzGueltig(1, b);

  if (!aGueltig && !bGueltig) {
    aktiverPlatz = KEIN_PLATZ;
    return false;
  }
  // Differenz mit Vorzeichen: stimmt auch, wenn die Nummer von 255 auf 0 springt.
  bool nimmB = bGueltig && (!aGueltig || (int8_t)(b.laufnummer - a.laufnummer) > 0);
  aktiverPlatz = nimmB ? 1 : 0;
  kopf = nimmB ? b : a;

  uint16_t start = adresseVon(aktiverPlatz) + sizeof(Kopf);
  for (uint16_t i = 0; i < kopf.anzahl; i++) {
    zeitwerte[i] = EEPROM.read(start + i);
  }
  return true;
}

// Schreibt kopf und zeitwerte in den freien Platz und liest zur Kontrolle nach.
bool speichereCode(uint8_t neueLaufnummer) {
  uint8_t ziel = (aktiverPlatz == 0) ? 1 : 0;

  kopf.kennung = KENNUNG;
  kopf.laufnummer = neueLaufnummer;
  uint16_t crc = crcUeberKopf(kopf);
  for (uint16_t i = 0; i < kopf.anzahl; i++) {
    crc = _crc_ccitt_update(crc, zeitwerte[i]);
  }
  kopf.pruefsumme = crc;

  uint16_t start = adresseVon(ziel) + sizeof(Kopf);
  for (uint16_t i = 0; i < kopf.anzahl; i++) {
    EEPROM.update(start + i, zeitwerte[i]);   // schreibt nur geaenderte Bytes
  }
  EEPROM.put(adresseVon(ziel), kopf);         // Kopf zuletzt

  Kopf kontrolle;
  if (!istPlatzGueltig(ziel, kontrolle) || kontrolle.pruefsumme != crc) {
    return false;
  }
  aktiverPlatz = ziel;
  return true;
}

// ---------------------------------------------------------------- Lernen
void starteEmpfang() {
  // Reste eines frueher abgebrochenen Empfangs verwerfen. Mit dem Zaehler auf 0
  // beginnt die Aufnahme erst nach einer Pause, also nie mitten im Signal.
  IrReceiver.irparams.StateForISR = IR_REC_STATE_STOP;
  IrReceiver.irparams.TickCounterForISR = 0;
  IrReceiver.start();
}

// Vergleicht das gerade empfangene Signal mit dem gemerkten ersten Signal.
bool istGleichesSignal() {
  if (IrReceiver.irparams.OverflowFlag || IrReceiver.decodedIRData.rawlen - 1 != kopf.anzahl) {
    return false;
  }
  for (uint16_t i = 0; i < kopf.anzahl; i++) {
    int alt = zeitwerte[i];
    int neu = IrReceiver.irparams.rawbuf[i + 1];
    if (abs(alt - neu) > 3 + alt / 8) {
      return false;
    }
  }
  return true;
}

// Zaehlt, wie viele deutlich verschiedene Zeiten in einem Signal vorkommen.
// start = 1 prueft die "Licht an"-Zeiten, start = 2 die Pausen dazwischen.
// Bei mehr als MAX_ZEITARTEN wird abgebrochen.
uint8_t zaehleZeitarten(uint16_t anzahl, uint8_t start) {
  uint8_t arten[MAX_ZEITARTEN];
  uint8_t gefunden = 0;
  for (uint16_t i = start; i <= anzahl; i += 2) {
    int wert = IrReceiver.irparams.rawbuf[i];
    bool bekannt = false;
    for (uint8_t j = 0; j < gefunden && !bekannt; j++) {
      bekannt = abs(wert - arten[j]) <= 3 + arten[j] / 8;
    }
    if (!bekannt) {
      if (gefunden == MAX_ZEITARTEN) {
        return MAX_ZEITARTEN + 1;
      }
      arten[gefunden++] = wert;
    }
  }
  return gefunden;
}

// Eine Fernbedienung benutzt nur wenige verschiedene Zeiten, zum Beispiel eine
// fuer 0 und eine fuer 1. Stoerungen sind entweder zufaellig (Wackelkontakt)
// oder ganz gleichmaessig (Lampen, Handysensoren) und enthalten dann keinen Code.
bool istStoerung(uint16_t anzahl) {
  if (anzahl < MIN_ZEITWERTE) {
    return true;
  }
  uint8_t erlaubtePausen = min(2 + anzahl / 12, (uint16_t)MAX_ZEITARTEN);
  uint8_t signale = zaehleZeitarten(anzahl, 1);
  uint8_t pausen = zaehleZeitarten(anzahl, 2);
  bool zufaellig = signale > 4 || pausen > erlaubtePausen;
  bool gleichmaessig = signale == 1 && pausen == 1;
  return zufaellig || gleichmaessig;
}

Lernergebnis lerneSignal() {
  uint8_t neueLaufnummer = (aktiverPlatz == KEIN_PLATZ) ? 0 : kopf.laufnummer + 1;
  unsigned long start = millis();
  bool empfangen = false;
  bool stoerungGemeldet = false;

  starteEmpfang();
  while (!empfangen) {
    if (millis() - start >= LERNZEIT_MS) {
      IrReceiver.stop();
      return KEIN_SIGNAL;
    }
    if (!IrReceiver.available()) {
      continue;                               // noch kein vollstaendiges Signal
    }
    // rawlen zaehlt einen leeren Eintrag am Anfang mit, daher -1.
    uint16_t anzahl = IrReceiver.decodedIRData.rawlen - 1;
    if (istStoerung(anzahl)) {
      if (!stoerungGemeldet) {
        Serial.println(F("Stoerung oder unvollstaendiges Signal, warte weiter."));
        stoerungGemeldet = true;
      }
    } else if (IrReceiver.irparams.OverflowFlag) {
      IrReceiver.stop();
      return SIGNAL_ZU_LANG;
    } else {
      kopf.anzahl = anzahl;
      kopf.traegerKHz = TRAEGER_KHZ;
      kopf.wiederholungen = 0;
      kopf.pauseMs = 0;
      IrReceiver.compensateAndStoreIRResultInArray(zeitwerte);
      empfangen = true;
    }
    IrReceiver.resume();
  }

  // Manche Fernbedienungen (zum Beispiel Sony) senden dasselbe Signal mehrmals,
  // und das Geraet reagiert erst darauf. Kommt gleich danach dasselbe Signal
  // noch einmal, wird es spaeter auch insgesamt dreimal gesendet.
  start = millis();
  while (millis() - start < WIEDERHOLFENSTER_MS) {
    if (IrReceiver.available()) {
      if (istGleichesSignal()) {
        unsigned long pause = (unsigned long)IrReceiver.decodedIRData.initialGapTicks * MICROS_PER_TICK / 1000;
        if (pause <= 255) {
          kopf.wiederholungen = 2;
          kopf.pauseMs = pause;
        }
      }
      break;
    }
  }
  IrReceiver.stop();

  return speichereCode(neueLaufnummer) ? GELERNT : SPEICHERFEHLER;
}

// ---------------------------------------------------------------- Senden
void sendeCode() {
  for (uint8_t i = 0; i <= kopf.wiederholungen; i++) {
    if (i > 0) {
      delay(kopf.pauseMs);
    }
    IrSender.sendRaw(zeitwerte, kopf.anzahl, kopf.traegerKHz);
  }
}

// ---------------------------------------------------------------- Ablauf
void behandleLearn() {
  Serial.println(F("LEARN: Fernbedienung auf den Empfaenger richten und Taste kurz druecken."));
  Lernergebnis ergebnis = lerneSignal();

  if (ergebnis == GELERNT) {
    Serial.print(F("Gelernt und gespeichert, Zeitwerte: "));
    Serial.println(kopf.anzahl);
    meldeErfolg();
    return;
  }
  if (ergebnis == KEIN_SIGNAL) {
    Serial.println(F("FEHLER: kein Signal empfangen."));
  } else if (ergebnis == SIGNAL_ZU_LANG) {
    Serial.println(F("FEHLER: Signal zu lang, nichts gespeichert."));
  } else {
    Serial.println(F("FEHLER: Speichern fehlgeschlagen."));
  }
  ladeCode();                                 // der alte Code gilt weiter
  meldeFehler();
}

void behandleSend() {
  if (!ladeCode()) {
    Serial.println(F("Kein Code gespeichert."));
    meldeFehler();
    return;
  }
  Serial.println(F("SEND"));
  Serial.flush();                             // serielle Interrupts stoeren das Timing
  sendeCode();
}

void setup() {
  pinMode(PIN_TASTER_LEARN, INPUT_PULLUP);
  pinMode(PIN_TASTER_SEND, INPUT_PULLUP);
  pinMode(PIN_STATUS_LED, OUTPUT);
  digitalWrite(PIN_STATUS_LED, LOW);

  Serial.begin(115200);
  Serial.println(F("Unimote, IRremote " VERSION_IRREMOTE));

  IrReceiver.setReceivePin(PIN_IR_EMPFAENGER); // Empfang laeuft nur waehrend Learn
  pinMode(PIN_IR_EMPFAENGER, INPUT_PULLUP);    // haelt den Pin bei losem Kabel ruhig
  IrSender.begin();                            // nutzt IR_SEND_PIN
  Serial.println(ladeCode() ? F("Gespeicherter Code gefunden.") : F("Noch kein Code gespeichert."));
}

void loop() {
  if (wurdeGedrueckt(tasterLearn)) {
    behandleLearn();
  }
  if (wurdeGedrueckt(tasterSend)) {
    behandleSend();
  }
}
