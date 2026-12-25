/*
 * Test 02: IR-Empfaenger KY-022
 * Projekt: Unimote, universelle IR-Lernfernbedienung (Arduino Nano, ATmega328P)
 * Bibliothek: IRremote 4.7.1
 *
 * Verdrahtung:
 *   KY-022 "S"          -> D4
 *   KY-022 Mitte (+5V)  -> 5V
 *   KY-022 "-"          -> GND
 *
 * Erwartung (Serieller Monitor auf 115200 Baud):
 *   Jede Taste einer Fernbedienung gibt Protokoll, Anzahl der Zeitwerte
 *   und die Zeiten in Mikrosekunden aus.
 *   Die TV-Taste von frueher sollte wieder
 *   Protocol=NEC Address=0x7F00 Command=0xA zeigen.
 */

// Diese Einstellungen muessen VOR dem #include stehen, sonst wirken sie nicht.
#define RAW_BUFFER_LENGTH 400   // max. 399 Zeitwerte (Standard beim Nano: 199)
#define NO_LED_FEEDBACK_CODE    // kein automatisches Blinken durch IRremote

#include <IRremote.hpp>

const uint8_t PIN_IR_EMPFAENGER = 4;

void setup() {
  Serial.begin(115200);
  Serial.println(F("Test 02: KY-022, IRremote " VERSION_IRREMOTE));
  IrReceiver.begin(PIN_IR_EMPFAENGER, DISABLE_LED_FEEDBACK);
  Serial.println(F("Bereit. Fernbedienung auf den KY-022 richten und druecken."));
}

void loop() {
  if (!IrReceiver.decode()) {
    return;
  }

  Serial.println();
  if (IrReceiver.decodedIRData.flags & IRDATA_FLAGS_WAS_OVERFLOW) {
    Serial.println(F("Signal zu lang fuer den Puffer (Ueberlauf)."));
  } else {
    IrReceiver.printIRResultShort(&Serial);
    // rawlen zaehlt einen leeren Eintrag am Anfang mit, daher -1.
    Serial.print(F("Anzahl Zeitwerte: "));
    Serial.println(IrReceiver.decodedIRData.rawlen - 1);
    IrReceiver.printIRResultRawFormatted(&Serial, true);
  }
  IrReceiver.resume();
}
