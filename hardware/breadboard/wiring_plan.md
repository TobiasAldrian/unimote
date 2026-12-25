# Unimote: Anschlussplan Breadboard (Phase 1)

![Breadboard-Aufbau](breadboard_phase1.png)

Strom kommt in Phase 1 nur über USB. Die 9V-Batterie kommt erst dazu, wenn alle Tests laufen.

## Pinbelegung

| Funktion | Nano-Pin | Weg |
|---|---|---|
| Learn-Taster | D2 | D2 → Taster → GND, interner Pull-up |
| Send-Taster | D3 | D3 → Taster → GND, interner Pull-up |
| KY-022 Signal | D4 | direkt an S |
| Status-LED | D5 | D5 → 330 Ω → LED → GND |
| IR-Sender | D9 | D9 → 330 Ω → Transistor PN2222, der die TSAL-LED schaltet |

Die Pins bleiben wie ursprünglich geplant. IRremote 4.7.1 fragt den Empfänger per Timer 2 ab, daher eignet sich jeder digitale Pin. D9 kann der ATmega328P bei Bedarf auch per Hardware-PWM (Timer 1) ansteuern.

## Teile

- Arduino Nano, KY-022, 2 Taster, grüne LED, Jumperkabel
- 1 × TSAL-Infrarot-LED (ersetzt den KY-005, der im Diodentest keinen Wert zeigte)
- 1 × Transistor PN2222 aus dem Elegoo-Kit
- 2 × 330 Ω (orange-orange-schwarz-schwarz-braun): grüne LED und Transistor
- 3 × 100 Ω (braun-schwarz-schwarz-schwarz-braun): IR-LED
- 1 × Elko 100 µF aus dem Elegoo-Kit

Widerstände zur Sicherheit mit dem Multimeter nachmessen.

## Kurz erklärt: So funktioniert das Breadboard

- Die fünf Löcher a bis e einer Spalte sind innen verbunden, ebenso die fünf Löcher f bis j. Über die Rinne in der Mitte gibt es keine Verbindung.
- Die langen Schienen am Rand (rot „+“, blau „−“) sind der Länge nach verbunden. Dort verteilen wir 5V und GND.
- „a12“ heißt: Reihe a, Spalte 12. Beides ist am Rand des Breadboards aufgedruckt.
- GND ist der gemeinsame Minuspol. Jedes Teil braucht eine Verbindung dorthin.

## Vorher messen

Die Teile liegen dabei lose auf dem Tisch, ohne Strom und ohne Kabel.

**Multimeter vorbereiten:** Schwarzes Kabel in „COM“, rotes Kabel in die Buchse mit „V“ und „Ω“. Den Drehschalter auf „Ω“ mit dem Diodenzeichen stellen und „SELECT“ drücken, bis am Display das Diodenzeichen (Dreieck mit Strich) steht. „OL“ heißt: Es fließt kein Strom.

### Messung 1a: Diodentest an der TSAL-LED

Eine LED lässt Strom nur in eine Richtung durch. Das Multimeter schickt einen winzigen, ungefährlichen Strom durch und zeigt die Spannung an.

1. Rote Spitze an das lange Bein (Plus), schwarze an das kurze Bein (Minus). Es sollen etwa 0,9 bis 1,3 V erscheinen.
2. Spitzen tauschen. Jetzt soll „OL“ stehen.

Man sieht dabei kein Leuchten, denn Infrarot ist unsichtbar.

### Messung 1b: Anschlüsse am Transistor PN2222

Der Transistor ist ein elektronischer Schalter. Der Nano gibt ihm nur einen kleinen Strom, und der Transistor schaltet damit den großen Strom für die IR-LED. Er hat drei Beine: Emitter (E), Basis (B) und Kollektor (C).

1. Aufdruck lesen. Hält man ihn mit der flachen Seite zu sich und den Beinen nach unten, gilt bei „PN2222“ oder „PN2222A“ von links nach rechts: **E, B, C**. Steht „P2N2222A“ darauf, ist es umgekehrt: C, B, E. Dann bitte melden.
2. Kontrolle im Diodentest: Rot an das mittlere Bein, Schwarz nacheinander an das linke und das rechte. Beide Male sollen etwa 0,6 bis 0,8 V erscheinen.

### Messung 2: Kurzschluss-Test am KY-022 (Empfänger)

1. Multimeter auf das Piepser-Zeichen (Durchgangsprüfung) stellen. Zur Probe beide Messspitzen aneinander halten, es muss piepsen.
2. Eine Spitze an den mittleren Pin (+), die andere an den Pin mit „−“ halten.
3. Es darf **nicht** dauerhaft piepsen. Piepst es, das Modul nicht anschließen.

## Verdrahtung Schritt für Schritt

Das USB-Kabel ist bei jedem Umstecken abgezogen. Bei einem anderen Breadboard zählen die Verbindungen, nicht die Spaltennummern. „→“ heißt: ein Kabel von hier nach dort.

**A. Nano und Versorgung**

1. Nano über die Mittelrinne in Spalte 1 bis 15 stecken, USB-Buchse nach links, Pins in Reihe h und d.
2. Rot: a12 (5V) → untere Plus-Schiene.
3. Schwarz: a14 (GND) → untere Minus-Schiene.
4. Schwarz: untere Minus-Schiene → obere Minus-Schiene.

Manche Breadboards haben in der Mitte unterbrochene Schienen. Dann dort eine Brücke stecken.

**B. Taster und LED**

5. Beide Taster über die Rinne stecken (Reihe e und f): Learn in Spalte 38 und 40, Send in Spalte 45 und 47.
6. Learn: i11 (D2) → g38. Schwarz: d40 → Minus.
7. Send: j10 (D3) → g45. Schwarz: d47 → Minus.
8. LED-Leitung: j8 (D5) → h52. 330 Ω von g52 nach g56.
9. LED: langes Bein in f56, kurzes Bein in f57. Schwarz: h57 → obere Minus-Schiene.

Die Tasteranschlüsse liegen absichtlich diagonal. So stimmt es auch, wenn der Taster um 90° gedreht steckt.

Das lange Bein der LED ist Plus, das kurze Minus. Verkehrt herum bleibt sie dunkel, geht aber nicht kaputt.

**Test:** `test_01_buttons_led` hochladen (Anleitung unten). Learn drücken: LED blinkt 3-mal kurz. Send drücken: LED blinkt 10-mal schnell. Sonst bleibt sie aus.

**C. Empfänger KY-022** (USB vorher abstecken)

10. Das Modul steht senkrecht im Breadboard. Die Seite mit dem schwarzen Empfängerbauteil zeigt vom Breadboard weg nach außen. S in a20, Mitte (+) in a21, „−“ in a22. Immer nach dem Aufdruck am Modul prüfen, nicht nach der Position.
11. Gelb: j9 (D4) → e20. Rot: b21 → Plus. Schwarz: c22 → Minus.

**Test:** `test_02_receiver` hochladen und den Seriellen Monitor öffnen. Eine Fernbedienung aus etwa 20 bis 50 cm auf das schwarze Bauteil am KY-022 richten und kurz drücken. Es erscheint ein Block mit „Protocol=…“ und vielen Zahlen. Die Zahlen sind die Ein- und Aus-Zeiten des Signals in Mikrosekunden.

**D. Sender mit TSAL-LED und Transistor** (USB vorher abstecken)

12. Transistor in d29, d30 und d31 stecken, flache Seite zur unteren Kante. Damit liegt der Emitter in Spalte 29, die Basis in 30 und der Kollektor in 31.
13. Violett: i4 (D9) → e25. Einen 330-Ω-Widerstand von c25 nach c30 (Basis).
14. Schwarz: a29 (Emitter) → Minus.
15. TSAL-LED: **kurzes** Bein in a31, **langes** Bein in a32. Die Beine vorher vorsichtig um 90° biegen, sodass die LED waagrecht über die untere Kante nach außen schaut, in dieselbe Richtung wie der Empfänger.
16. Einen 100-Ω-Widerstand von b32 nach b36. Rot: a36 → Plus.
17. Elko 100 µF: langes Bein in die Plus-Schiene, kurzes Bein (Seite mit dem hellen Streifen) in die Minus-Schiene, bei Spalte 27. **Nicht vertauschen**, ein verpolter Elko kann platzen. Er liefert Strom für die kurzen Sendeimpulse.
18. Vor dem Anstecken alles mit dem Bild vergleichen. Die IR-LED nie ohne den 100-Ω-Widerstand an 5V anschließen.

**Test:** `test_03_sender` hochladen und den Seriellen Monitor öffnen. Ein Blatt weißes Papier etwa 10 cm vor LED und Empfänger halten, damit das Infrarotlicht zurückgeworfen wird. Send drücken. Es soll „OK: KY-022 hat genau diesen Code empfangen.“ erscheinen.

**Danach für mehr Reichweite:** USB abstecken und zwei weitere 100-Ω-Widerstände daneben stecken: c32 → c36 und d32 → d36. Drei gleiche Widerstände nebeneinander wirken wie einer mit einem Drittel des Wertes, also rund 33 Ω. So fließt etwa dreimal so viel Strom durch die LED.

**Lernen und Speichern:** `test_04_learn_store` prüft Learn, das Speichern und den Neustart. Dafür reichen die Teile A bis C, der Sender wird nicht gebraucht.

## Programm hochladen und Ergebnis ansehen

1. Nano per USB an den PC stecken.
2. Im Projektordner `unimote/firmware/tests/` den Ordner des Tests öffnen und die `.ino`-Datei doppelklicken. Die Arduino IDE geht auf.
3. Oben im Auswahlfeld das Board „Arduino Nano“ und den Port wählen. Der richtige Port ist der, der beim Anstecken neu auftaucht.
4. Auf den Pfeil nach rechts (Hochladen) klicken und warten, bis unten die Erfolgsmeldung erscheint.
5. Scheitert das Hochladen, unter Werkzeuge → Prozessor „ATmega328P (Old Bootloader)“ wählen und noch einmal versuchen.
6. Serieller Monitor: das Lupensymbol oben rechts. Dort „115200 baud“ einstellen. In diesem Fenster schreibt der Nano seine Meldungen.

## Platzierung

IR-LED und Empfänger sitzen an derselben Kante und schauen vom Benutzer weg. Die Taster liegen frei daneben. So lässt sich das Breadboard schon wie die spätere Fernbedienung halten.

## Geprüfte Werte

| Teil | Wert | Quelle |
|---|---|---|
| KY-022 | 3,3 bis 5 V, 0,4 bis 1,5 mA, 38 kHz | [Joy-IT](https://sensorkit.joy-it.net/en/sensors/ky-022) |
| TSAL-LED (TSAL6100, 6200 und 6400 sind elektrisch gleich) | 940 nm, 100 mA Dauerstrom, 200 mA Pulsstrom, etwa 1,35 V bei 100 mA | [Vishay TSAL6200](https://electro-tech-online.com/custompdfs/2010/12/tsal6200.pdf) |
| PN2222 | höchstens 600 mA, Beine E-B-C | [onsemi](https://www.onsemi.com/pdf/datasheet/pn2222t-d.pdf) |
| Nano V3 (AZ-Delivery) | VIN 7 bis 12 V, 20 mA pro Pin | Anleitung von AZ-Delivery |

- **IR-LED mit 1 × 100 Ω:** (5 V − 1,3 V − 0,2 V) / 100 Ω ≈ 35 mA.
- **IR-LED mit 3 × 100 Ω parallel:** (5 V − 1,35 V − 0,3 V) / 33 Ω ≈ 100 mA. Das hält die LED sogar dauerhaft aus, gesendet wird nur in kurzen Pulsen.
- **D9 zur Basis:** (4,5 V − 0,8 V) / 330 Ω ≈ 11 mA, also unter der Grenze von 20 mA.
- **D5 mit LED:** (5 V − 2 V) / 330 Ω ≈ 9 mA.
- **LED auf dem KY-022:** Sie flackert beim Empfang von selbst. Das ist Hardware auf dem Modul und kein Fehler im Programm.

## Reichweite

Ziel ist normale Zimmerdistanz. Gemessen wird am fertigen Aufbau, erst mit einem und dann mit drei 100-Ω-Widerständen. Die TSAL-LED strahlt gebündelt nach vorne, daher beim Test auf das Gerät zielen.

## 9V-Batterie (nach den Tests)

- Plus über den Schalter an **VIN**, Minus an **GND**. Niemals an den 5V-Pin.
- Vor dem Anschließen die Polung mit dem Multimeter prüfen.
- Es fließen geschätzt 20 bis 25 mA, auch wenn nichts gesendet wird. Bei angenommenen 500 mAh sind das grob 20 Stunden. Der Schalter ist deshalb nötig.
- Unter 7 V liegt die Batterie außerhalb des empfohlenen VIN-Bereichs, der Block lässt sich also nicht ganz leeren.
