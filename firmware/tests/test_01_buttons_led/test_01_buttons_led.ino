/*
 * Test 01: Taster und Status-LED
 * Projekt: Unimote, universelle IR-Lernfernbedienung (Arduino Nano, ATmega328P)
 *
 * Verdrahtung:
 *   D2  -> Learn-Taster -> GND   (interner Pull-up, kein Widerstand noetig)
 *   D3  -> Send-Taster  -> GND   (interner Pull-up, kein Widerstand noetig)
 *   D5  -> 330 Ohm -> gruene LED (langes Bein) , kurzes Bein -> GND
 *
 * Erwartung (Serieller Monitor auf 115200 Baud):
 *   Learn druecken: "LEARN gedrueckt" genau einmal, LED blinkt 3x kurz
 *   Send druecken:  "SEND gedrueckt" genau einmal, LED blinkt 10x schnell
 *   Sonst bleibt die LED aus.
 */

const uint8_t PIN_TASTER_LEARN = 2;
const uint8_t PIN_TASTER_SEND = 3;
const uint8_t PIN_STATUS_LED = 5;

const unsigned long ENTPRELLZEIT_MS = 30;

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

void blinke(uint8_t anzahl, unsigned int anMs, unsigned int ausMs) {
  for (uint8_t i = 0; i < anzahl; i++) {
    digitalWrite(PIN_STATUS_LED, HIGH);
    delay(anMs);
    digitalWrite(PIN_STATUS_LED, LOW);
    delay(ausMs);
  }
}

void setup() {
  pinMode(PIN_TASTER_LEARN, INPUT_PULLUP);
  pinMode(PIN_TASTER_SEND, INPUT_PULLUP);
  pinMode(PIN_STATUS_LED, OUTPUT);
  digitalWrite(PIN_STATUS_LED, LOW);

  Serial.begin(115200);
  Serial.println(F("Test 01: Taster und Status-LED"));
}

void loop() {
  if (wurdeGedrueckt(tasterLearn)) {
    Serial.println(F("LEARN gedrueckt -> 3x kurz"));
    blinke(3, 150, 150);
  }
  if (wurdeGedrueckt(tasterSend)) {
    Serial.println(F("SEND gedrueckt -> 10x schnell"));
    blinke(10, 50, 50);
  }
}
