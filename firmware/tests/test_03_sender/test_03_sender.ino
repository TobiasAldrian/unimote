/*
 * Test 03: IR-Sender (TSAL-LED mit Transistor) mit Selbstkontrolle ueber den KY-022
 * Projekt: Unimote, universelle IR-Lernfernbedienung (Arduino Nano, ATmega328P)
 * Bibliothek: IRremote 4.7.1
 *
 * Verdrahtung (zusaetzlich zu Test 01 und Test 02):
 *   D9 -> 330 Ohm -> Basis 2N2222A
 *   Emitter 2N2222A -> GND
 *   5V -> 100 Ohm -> TSAL-LED langes Bein, kurzes Bein -> Kollektor 2N2222A
 *   Elko 100 uF zwischen 5V (langes Bein) und GND (kurzes Bein)
 *
 * Bedienung: Send-Taster (D3) druecken.
 *   Es wird der NEC-Code der TV-Taste gesendet, den du frueher empfangen hast
 *   (Adresse 0x7F00, Kommando 0x0A). Gleichzeitig hoert der KY-022 mit.
 *
 * Erwartung (Serieller Monitor auf 115200 Baud):
 *   "OK: KY-022 hat genau diesen Code empfangen."
 *   Dafuer ein weisses Blatt Papier etwa 10 cm vor LED und Empfaenger halten,
 *   damit das IR-Licht zum KY-022 zurueckgeworfen wird.
 */

// Diese Einstellungen muessen VOR dem #include stehen, sonst wirken sie nicht.
#define IR_SEND_PIN 9
#define NO_LED_FEEDBACK_CODE    // kein automatisches Blinken durch IRremote

#include <IRremote.hpp>

const uint8_t PIN_TASTER_SEND = 3;
const uint8_t PIN_IR_EMPFAENGER = 4;

const uint16_t TEST_ADRESSE = 0x7F00;
const uint8_t TEST_KOMMANDO = 0x0A;

void setup() {
  pinMode(PIN_TASTER_SEND, INPUT_PULLUP);
  Serial.begin(115200);
  Serial.println(F("Test 03: IR-Sender, IRremote " VERSION_IRREMOTE));

  IrSender.begin();   // nutzt IR_SEND_PIN
  IrReceiver.begin(PIN_IR_EMPFAENGER, DISABLE_LED_FEEDBACK);
  Serial.println(F("Bereit. Send-Taster druecken."));
}

void sendeUndPruefe() {
  // Alten Empfang verwerfen, damit nur der eigene Code geprueft wird.
  if (IrReceiver.decode()) {
    IrReceiver.resume();
  }

  Serial.println(F("Sende NEC 0x7F00 / 0x0A ..."));
  Serial.flush();     // serielle Interrupts wuerden das Sendetiming stoeren

  IrSender.sendNEC(TEST_ADRESSE, TEST_KOMMANDO, 0);
  IrReceiver.restartAfterSend();
  delay(RECORD_GAP_MICROS / 1000 + 5);   // Ende des Signals abwarten

  if (!IrReceiver.decode()) {
    Serial.println(F("FEHLER: KY-022 hat nichts empfangen."));
    return;
  }
  bool stimmt = IrReceiver.decodedIRData.protocol == NEC
                && IrReceiver.decodedIRData.address == TEST_ADRESSE
                && IrReceiver.decodedIRData.command == TEST_KOMMANDO;
  if (stimmt) {
    Serial.println(F("OK: KY-022 hat genau diesen Code empfangen."));
  } else {
    Serial.print(F("ABWEICHUNG, empfangen wurde: "));
    IrReceiver.printIRResultShort(&Serial);
  }
  IrReceiver.resume();
}

void loop() {
  if (digitalRead(PIN_TASTER_SEND) == LOW) {
    delay(30);                                    // entprellen
    if (digitalRead(PIN_TASTER_SEND) == LOW) {
      sendeUndPruefe();
      while (digitalRead(PIN_TASTER_SEND) == LOW) {
        delay(10);                                // auf Loslassen warten
      }
      delay(30);
    }
  }
}
