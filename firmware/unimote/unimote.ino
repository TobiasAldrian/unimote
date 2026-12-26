/*
 * Unimote: universelle IR-Lernfernbedienung
 * Hardware:   Arduino Nano (ATmega328P) oder Arduino Mega 2560, gleiche Pins
 * Bibliothek: IRremote 4.7.1
 *
 * Verdrahtung:
 *   D2 -> Learn-Taster -> GND
 *   D3 -> Send-Taster -> GND
 *   D4 <- TSOP38238 (OUT)
 *   D5 -> 330 Ohm -> Status-LED -> GND
 *   D9 -> 330 Ohm -> Basis 2N2222A, der die TSAL4400 schaltet
 *
 * Learn (D2): wartet bis zu 10 Sekunden auf ein IR-Signal und speichert es.
 *             3x kurzes Blinken = gespeichert, 10x schnelles Blinken = Fehler.
 *             Nach einer Stoerung muss dasselbe Signal zweimal kommen.
 * Send (D3):  sendet den gespeicherten Code. Ohne Code: 10x schnelles Blinken.
 */

// Diese Einstellungen muessen VOR dem #include stehen, sonst wirken sie nicht.
#define RAW_BUFFER_LENGTH 504   // reicht genau fuer MAX_ZEITWERTE, siehe unten
#define NO_LED_FEEDBACK_CODE    // kein automatisches Blinken durch IRremote
#define IR_SEND_PIN 9           // Transistor mit TSAL4400

#include <IRremote.hpp>
#include <EEPROM.h>
#include <util/crc16.h>

// ---------------------------------------------------------------- Pins
const uint8_t PIN_TASTER_LEARN = 2;
const uint8_t PIN_TASTER_SEND = 3;
const uint8_t PIN_IR_EMPFAENGER = 4;
const uint8_t PIN_STATUS_LED = 5;

// ---------------------------------------------------------------- Einstellungen
const uint8_t DRUCK_MS = 5;                   // so lange muss der Taster zu sein
const uint8_t LOSLASS_MS = 20;                // und so lange offen, bis ein neuer Druck zaehlt
const unsigned long SENDEPAUSE_MS = 50;       // trennt zwei Signale beim schnellen Druecken
const unsigned long LERNZEIT_MS = 10000;      // so lange wartet Learn auf ein Signal
const unsigned long WIEDERHOLFENSTER_MS = 300; // Suche nach einem gleichen zweiten Signal
const unsigned long MAX_WIEDERHOLPAUSE_MS = 100; // laengere Pause = zweimal gedrueckt
const uint16_t MIN_ZEITWERTE = 15;            // kuerzere Signale sind Stoerungen
const uint8_t MAX_ZEITARTEN = 5;              // siehe istStoerung()
const uint8_t TRAEGER_KHZ = 38;               // der Empfaenger kann die Frequenz nicht messen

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
// Senden und Lernen dauern laenger als ein schneller Tastendruck. Deshalb prueft
// ein Timer die Taster jede Millisekunde im Hintergrund und merkt sich den Druck.
struct Taster {
  uint8_t pin;
  bool unten;                    // entprellter Zustand
  uint8_t zaehler;               // Millisekunden, die der Pin schon anders ist
  volatile bool gedrueckt;       // gemerkter Druck, noch nicht bearbeitet
};

Taster tasterLearn = { PIN_TASTER_LEARN, false, 0, false };
Taster tasterSend = { PIN_TASTER_SEND, false, 0, false };

void pruefeTaster(Taster &t) {
  bool jetztUnten = digitalRead(t.pin) == LOW;
  if (jetztUnten == t.unten) {
    t.zaehler = 0;
    return;
  }
  t.zaehler++;
  if (t.zaehler >= (jetztUnten ? DRUCK_MS : LOSLASS_MS)) {
    t.unten = jetztUnten;
    t.zaehler = 0;
    if (jetztUnten) {
      t.gedrueckt = true;
    }
  }
}

// Timer 0 laeuft ohnehin fuer millis(), hier wird nur ein zweiter Zeitpunkt benutzt.
ISR(TIMER0_COMPA_vect) {
  pruefeTaster(tasterLearn);
  pruefeTaster(tasterSend);
}

// Liefert genau einmal pro Tastendruck true.
bool wurdeGedrueckt(Taster &t) {
  if (!t.gedrueckt) {
    return false;
  }
  t.gedrueckt = false;
  return true;
}

// Waehrend Lernen und Blinken gedrueckte Tasten sollen danach nichts ausloesen.
void vergissTastendruecke() {
  tasterLearn.gedrueckt = false;
  tasterSend.gedrueckt = false;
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
  // Kurze Signale enthalten zusammen noch weniger verschiedene Zeiten.
  uint8_t erlaubteSumme = (anzahl < 19) ? 4 : (anzahl < 25) ? 5 : 7;
  bool zuBunt = signale + pausen > erlaubteSumme;
  return zufaellig || gleichmaessig || zuBunt;
}

// Mittelwert der kuerzesten Zeiten in Hundertstel eines 50-us-Schritts.
// start = 0 prueft die "Licht an"-Zeiten, start = 1 die Pausen dazwischen.
uint16_t kurzeZeit(uint8_t start) {
  uint8_t kleinste = 255;
  for (uint16_t i = start; i < kopf.anzahl; i += 2) {
    kleinste = min(kleinste, zeitwerte[i]);
  }
  uint32_t summe = 0;
  uint16_t anzahl = 0;
  for (uint16_t i = start; i < kopf.anzahl; i += 2) {
    if (zeitwerte[i] <= kleinste + 3) {
      summe += zeitwerte[i];
      anzahl++;
    }
  }
  return summe * 100 / anzahl;
}

// Der Empfaenger macht "Licht an" etwas zu lang und die Pausen zu kurz. Beim
// Senden kaeme derselbe Fehler am Geraet noch einmal dazu. Bei den meisten
// Fernbedienungen sind die kuerzeste Licht-Zeit und die kuerzeste Pause gleich
// lang, daran laesst sich der Fehler erkennen und ausgleichen.
void gleicheEmpfaengerAus() {
  int licht = kurzeZeit(0);
  int pause = kurzeZeit(1);
  if (licht < 800 || pause < 800 || abs(licht - pause) > 550) {
    return;                                   // Protokoll mit ungleichen Zeiten
  }
  int8_t fehler = (licht - pause + (licht > pause ? 100 : -100)) / 200;
  for (uint16_t i = 0; i < kopf.anzahl; i++) {
    int wert = zeitwerte[i] + ((i & 1) ? fehler : -fehler);
    zeitwerte[i] = min(wert, 255);
  }
}

// Merkt sich das gerade empfangene Signal samt Kopfdaten im Arbeitsspeicher.
void uebernimmSignal(uint16_t anzahl) {
  kopf.anzahl = anzahl;
  kopf.traegerKHz = TRAEGER_KHZ;
  kopf.wiederholungen = 0;
  kopf.pauseMs = 0;
  IrReceiver.compensateAndStoreIRResultInArray(zeitwerte);
  gleicheEmpfaengerAus();
}

// Kam dasselbe Signal gleich noch einmal, wird es spaeter dreimal gesendet.
// Nach einer laengeren Pause wurde die Taste zweimal gedrueckt, dann nicht:
// Dreimal Ein/Aus wuerde das Geraet mehrmals umschalten.
void merkeWiederholung() {
  unsigned long pause = (unsigned long)IrReceiver.decodedIRData.initialGapTicks * MICROS_PER_TICK / 1000;
  if (pause <= MAX_WIEDERHOLPAUSE_MS) {
    kopf.wiederholungen = 2;
    kopf.pauseMs = pause;
  }
}

// In ruhiger Umgebung genuegt ein Signal. Wurde vorher eine Stoerung empfangen,
// zum Beispiel von einem Handy, muss dasselbe Signal zweimal kommen: Taste
// halten oder noch einmal druecken.
Lernergebnis lerneSignal() {
  uint8_t neueLaufnummer = (aktiverPlatz == KEIN_PLATZ) ? 0 : kopf.laufnummer + 1;
  unsigned long start = millis();
  bool empfangen = false;
  bool stoerungErkannt = false;
  bool hatKandidat = false;                   // ein Signal wartet auf Bestaetigung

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
      // 1 bis 3 Zeitwerte: Rest eines Signals oder Halten der Taste (NEC).
      if (!stoerungErkannt && anzahl > 3) {
        Serial.println(F("Stoerung erkannt, das Signal muss jetzt zweimal kommen."));
        stoerungErkannt = true;
      }
    } else if (IrReceiver.irparams.OverflowFlag) {
      IrReceiver.stop();
      return SIGNAL_ZU_LANG;
    } else if (!stoerungErkannt) {
      uebernimmSignal(anzahl);
      empfangen = true;
    } else if (hatKandidat && istGleichesSignal()) {
      merkeWiederholung();
      empfangen = true;
    } else {
      uebernimmSignal(anzahl);
      hatKandidat = true;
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
        merkeWiederholung();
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
    vergissTastendruecke();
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
  vergissTastendruecke();
}

void behandleSend() {
  if (!ladeCode()) {
    Serial.println(F("Kein Code gespeichert."));
    meldeFehler();
    vergissTastendruecke();
    return;
  }
  Serial.println(F("SEND"));
  Serial.flush();                             // serielle Interrupts stoeren das Timing
  sendeCode();
  delay(SENDEPAUSE_MS);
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
  OCR0A = 128;                                 // Tasterpruefung einschalten
  TIMSK0 |= _BV(OCIE0A);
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
