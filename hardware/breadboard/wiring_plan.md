# Unimote: Anschlussplan Breadboard mit Nano

Der Aufbau hat fünf Schritte, jeder mit eigenem Bild:

1. Nano und Strom
2. Taster und grüne LED
3. Empfänger TSOP38238
4. Sender mit TSAL4400
5. 9V-Batterie, erst wenn alle Tests klappen

Bis Schritt 4 kommt der Strom über das USB-Kabel.

Die Schaltung ist dieselbe, die mit dem Arduino Mega fertig getestet ist. Steht der Aufbau mit dem Mega schon, reicht der Abschnitt „Umzug vom Mega“. Mit einem Nano und 9V-Block funktionieren Lernen und Senden ebenfalls, und der Code bleibt nach dem Abziehen der Batterie gespeichert (26.12.2026). Die Reichweite am Nano ist noch nicht gemessen.

![Fertiger Aufbau](breadboard_phase1.png)

## Pinbelegung

| Funktion | Nano-Pin | Weg |
|---|---|---|
| Learn-Taster | D2 | D2 → Taster → GND, interner Pull-up |
| Send-Taster | D3 | D3 → Taster → GND, interner Pull-up |
| TSOP38238 Signal | D4 | direkt an OUT |
| Status-LED | D5 | D5 → 330 Ω → LED → GND |
| IR-Sender | D9 | D9 → 330 Ω → Transistor 2N2222A, der die TSAL4400 schaltet |

Die Pins bleiben wie ursprünglich geplant. IRremote 4.7.1 fragt den Empfänger per Timer 2 ab, daher eignet sich jeder digitale Pin. D9 kann der ATmega328P bei Bedarf auch per Hardware-PWM (Timer 1) ansteuern.

## Teile

- Arduino Nano, 2 Taster, grüne LED, Jumperkabel
- 1 × Infrarot-Empfänger TSOP38238
- 1 × Infrarot-LED TSAL4400
- 1 × Transistor 2N2222A aus dem Elegoo-Kit
- 2 × 330 Ω (orange-orange-schwarz-schwarz-braun): grüne LED und Transistor
- 4 × 100 Ω (braun-schwarz-schwarz-schwarz-braun): drei für die IR-LED, einer für den Empfänger
- 1 × Elko 100 µF und 1 × Elko 10 µF aus dem Elegoo-Kit
- Für Schritt 5: 9V-Block und Batterieclip mit zwei Kabeln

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

Man sieht dabei kein Leuchten, denn Infrarot ist unsichtbar. Bleibt es in beide Richtungen bei „OL“, sagt das allein noch nicht, dass die LED kaputt ist. Dann entscheidet der Kameratest: Die LED leuchtet über einen Widerstand, und die Handykamera macht das Infrarotlicht sichtbar.

### Messung 1b: Anschlüsse am Transistor 2N2222A

Der Transistor ist ein elektronischer Schalter. Der Nano gibt ihm nur einen kleinen Strom, und der Transistor schaltet damit den großen Strom für die IR-LED. Er hat drei Beine: Emitter (E), Basis (B) und Kollektor (C).

1. Den Transistor so halten, dass man den Aufdruck auf der flachen Seite lesen kann, Beine nach unten.
2. Diodentest: Rot fest auf das mittlere Bein, Schwarz nacheinander auf das linke und das rechte. Beide Werte sollen bei etwa 0,6 bis 0,8 V liegen.
3. Der etwas höhere Wert zeigt den Emitter. Der Unterschied beträgt oft nur wenige Millivolt, also alle Stellen ablesen.

Gemessen am Transistor mit dem Aufdruck „2N 2222A -1726“: links 0,660 V, rechts 0,658 V. Der Emitter liegt also links, die Reihenfolge ist **E, B, C**, und so ist Schritt 4 gezeichnet. Weil der Unterschied so klein ist, bestätigt es erst der Sendetest.

Der Name allein reicht nicht: „PN2222A“ hat die Reihenfolge E, B, C, „P2N2222A“ hat C, B, E. Ist bei einem anderen Transistor der rechte Wert höher, kommt er in Schritt 4 um 180° gedreht in dieselben Löcher.

## Umzug vom Mega

Nur wenn der Aufbau mit dem Mega schon steht. Alle Teile auf dem Breadboard bleiben stecken, nur die Kabel zum Mega kommen weg. USB und Batterie sind dabei ab.

Vorher muss `unimote.ino` im Nano sein. Ein neuer Nano bekommt es über USB (Anleitung unten), der alte [über den Mega](mega/program_nano_with_mega.md).

1. Nano in Spalte 1 bis 15 stecken, Pins in Reihe h und d, USB-Buchse nach links. Der alte steckt nach dem Programmieren schon dort.
2. Alle Kabel am Mega herausziehen und ihn weglegen. Die Kabel für das Programmieren (j1, j2, j13, a1) und die Kabel vom Mega zu 5V und GND ganz entfernen.
3. Rot: a12 (Pin 5V) → untere Plus-Schiene.
4. Schwarz: a14 (Pin GND) → untere Minus-Schiene.
5. Die freien Enden der Signalkabel in den Nano stecken:

| Kabel | vom Breadboard | früher Mega | jetzt Nano |
|---|---|---|---|
| Grün, Learn | g38 | 2 | i11 (D2) |
| Orange, Send | g45 | 3 | j10 (D3) |
| Gelb, Empfänger | e20 | 4 | j9 (D4) |
| Blau, LED | h52 | 5 | j8 (D5) |
| Violett, Sender | e25 | 9 | i4 (D9) |

**Kontrolle:** Mit dem Bild oben vergleichen, Piepstest, Foto. Nach dem OK mit Schritt 5 (Batterie) weitermachen.

## Verdrahtung Schritt für Schritt

- Das USB-Kabel ist bei jedem Umstecken abgezogen.
- „→“ heißt: ein Kabel von hier nach dort.
- Im Bild ist alles Neue kräftig, das schon Gebaute blass. Die Nummern im Bild sind dieselben wie im Text.
- D2 bis D9 sind Aufdrucke am Nano, also Namen von Pins. Mit der Reihenfolge der Schritte haben sie nichts zu tun.
- Bei einem anderen Breadboard zählen die Verbindungen, nicht die Spaltennummern.

### Kontrolle vor jedem Anstecken

Nach jedem Schritt, bevor das USB-Kabel hineinkommt:

1. Kabel für Kabel mit den Nummern im Bild vergleichen.
2. **Piepstest:** Multimeter auf das Piepser-Zeichen stellen. Eine Spitze an ein Kabel in der unteren Plus-Schiene, die andere an ein Kabel in der unteren Minus-Schiene. Ein kurzer Ton am Anfang ist in Ordnung, dauerhaftes Piepsen nicht. Dann haben Plus und Minus direkten Kontakt, das ist ein Kurzschluss, und das USB-Kabel bleibt draußen.
3. **Foto:** Gerade von oben, bei gutem Licht, sodass Spaltennummern und beide Enden jedes Kabels zu sehen sind. Das Foto im Chat schicken und erst nach dem OK anstecken.

### Schritt 1: Nano und Strom

![Schritt 1](step_1_power.png)

1. Nano über die Mittelrinne in Spalte 1 bis 15 stecken, Pins in Reihe h und d. Die USB-Buchse zeigt nach links über den Rand hinaus, damit das Kabel gut hineinpasst.
2. Rot: a12 (Pin 5V) → untere Plus-Schiene.
3. Schwarz: a14 (Pin GND) → untere Minus-Schiene.
4. Schwarz: untere Minus-Schiene → obere Minus-Schiene, bei Spalte 16.

Manche Breadboards haben in der Mitte unterbrochene Schienen. Dann dort eine Brücke stecken.

**Kontrolle:** Vergleichen, Piepstest, Foto. Erst nach dem OK das USB-Kabel anstecken.

### Schritt 2: Taster und grüne LED

![Schritt 2](step_2_buttons_led.png)

1. Learn-Taster über die Rinne stecken (Reihe e und f), Spalte 38 und 40.
2. Send-Taster ebenso, Spalte 45 und 47.
3. Grün: i11 (Pin D2) → g38.
4. Orange: j10 (Pin D3) → g45.
5. Schwarz: d40 → untere Minus-Schiene.
6. Schwarz: d47 → untere Minus-Schiene.
7. Blau: j8 (Pin D5) → h52.
8. Widerstand 330 Ω: g52 → g56.
9. Grüne LED: langes Bein in f56, kurzes Bein in f57.
10. Schwarz: h57 → obere Minus-Schiene.

Die Tasteranschlüsse liegen absichtlich diagonal. So stimmt es auch, wenn der Taster um 90° gedreht steckt.

Das lange Bein der LED ist Plus, das kurze Minus. Verkehrt herum bleibt sie dunkel, geht aber nicht kaputt.

**Kontrolle:** Vergleichen, Piepstest, Foto. Erst nach dem OK das USB-Kabel anstecken.

**Test:** `test_01_buttons_led` hochladen (Anleitung unten). Learn drücken: LED blinkt 3-mal kurz. Send drücken: LED blinkt 10-mal schnell. Sonst bleibt sie aus.

### Schritt 3: Empfänger TSOP38238

![Schritt 3](step_3_receiver.png)

Von vorne gesehen (runde Seite zu dir, Beine nach unten) sind die Beine: links OUT, Mitte GND (Minus), rechts VS (Plus). Nicht vertauschen, sonst kann er kaputtgehen.

1. Gelb: j9 (Pin D4) → e20.
2. Schwarz: untere Minus-Schiene → b21.
3. Rot: untere Plus-Schiene → b26.
4. Widerstand 100 Ω: d22 → d26.
5. Elko 10 µF: langes Bein in c22, kurzes Bein (heller Streifen) in c21. **Nicht vertauschen.**
6. Zuletzt den TSOP38238 mit der runden Seite nach außen: OUT in a20, GND in a21, VS in a22.

Spalte 22 bekommt den Strom nur über den Widerstand, dort steckt kein rotes Kabel. Widerstand und Elko empfiehlt das Datenblatt, sie schützen den Empfänger vor Spannungsspitzen.

**Kontrolle:** Vergleichen, Piepstest, Foto. Erst nach dem OK das USB-Kabel anstecken.

**Test Empfang:** `test_02_receiver` hochladen und den Seriellen Monitor öffnen. Eine Fernbedienung aus etwa 20 bis 50 cm auf den Empfänger richten und kurz drücken. Es erscheint ein Block mit „Protocol=…“ und vielen Zahlen. Die Zahlen sind die Ein- und Aus-Zeiten des Signals in Mikrosekunden.

**Test Lernen und Speichern:** `test_04_learn_store` hochladen und den Seriellen Monitor öffnen. Learn drücken, dann eine Taste der Fernbedienung. Nach 3-mal Blinken das USB-Kabel ab- und wieder anstecken und Send drücken. Es sollen dieselben Zahlen erscheinen wie vorher. Der Sender wird dafür noch nicht gebraucht.

### Schritt 4: Sender mit TSAL4400

![Schritt 4](step_4_sender.png)

Erst bauen, wenn der Transistor gemessen ist (Messung 1b).

1. Transistor 2N2222A in d29, d30 und d31 stecken, flache Seite mit dem Aufdruck zur unteren Kante. Damit liegt der Emitter in Spalte 29, die Basis in 30 und der Kollektor in 31.
2. Violett: i4 (Pin D9) → e25.
3. Widerstand 330 Ω: c25 → c30 (Basis).
4. Schwarz: a29 (Emitter) → untere Minus-Schiene.
5. TSAL4400: **kurzes** Bein in a31, **langes** Bein in a32. Die Beine vorher vorsichtig um 90° biegen, sodass die LED waagrecht über die untere Kante nach außen schaut, in dieselbe Richtung wie der Empfänger.
6. Widerstand 100 Ω: b32 → b36.
7. Widerstand 100 Ω: d32 → d36.
8. Widerstand 100 Ω: e32 → e36.
9. Rot: a36 → untere Plus-Schiene.
10. Elko 100 µF bei Spalte 27: langes Bein in die untere Plus-Schiene, kurzes Bein (Seite mit dem hellen Streifen) in die untere Minus-Schiene. **Nicht vertauschen**, ein verpolter Elko kann platzen. Er liefert Strom für die kurzen Sendeimpulse.

Die IR-LED nie ohne Widerstand an 5V anschließen. Drei gleiche Widerstände nebeneinander wirken wie einer mit rund 33 Ω. Mehr als drei nicht einsetzen.

Das Bein in d32 darf das Transistorbein in d31 nicht berühren.

**Kontrolle:** Vergleichen, Piepstest, Foto. Erst nach dem OK das USB-Kabel anstecken.

**Test:** `test_03_sender` hochladen und den Seriellen Monitor öffnen. Ein Blatt weißes Papier etwa 10 cm vor LED und Empfänger halten, damit das Infrarotlicht zurückgeworfen wird. Send drücken. Es soll „OK: KY-022 hat genau diesen Code empfangen.“ erscheinen. Mit „KY-022“ ist hier der TSOP38238 gemeint. Klappt es nicht oder nur ganz nah, USB abziehen, den Transistor um 180° drehen und noch einmal testen.

### Schritt 5: 9V-Batterie (erst wenn alle Tests klappen)

![Schritt 5](step_5_battery.png)

Damit läuft die Fernbedienung ohne PC. Das Programm bleibt im Nano gespeichert.

USB ist dabei ab.

1. Batterieclip **ohne Batterie**: Schwarz (−) → untere Minus-Schiene.
2. Rot (+) → b15 (Pin VIN).

Vorher die Polung prüfen (Piepstest ohne Batterie): Das rote Kabel gehört zum größeren, geschlitzten Druckknopf am Clip, das schwarze zum kleineren, runden.

- Plus kommt nur an **VIN**, niemals an den 5V-Pin, an RST daneben oder an die Plus-Schiene.
- **Kontrolle:** Vergleichen, Piepstest, Foto. Erst nach dem OK die Batterie an den Clip stecken.
- Zum Ausschalten die Batterie abziehen. Ein Schalter ist erst für die Platine vorgesehen.
- Nicht gleichzeitig USB anstecken.

**Test:** Learn drücken, dann eine Taste der Fernbedienung. Dabei kein Handy in die Nähe legen, manche Handys senden selbst Infrarot und stören das Lernen. Nach 3-mal Blinken auf das Gerät zielen und Send drücken. Danach die Batterie kurz abziehen, wieder anstecken und noch einmal Send drücken. Der Code muss noch da sein.

- Es fließen geschätzt 20 bis 25 mA, auch wenn nichts gesendet wird. Bei angenommenen 500 mAh sind das grob 20 Stunden Laufzeit, dauernd angesteckt wäre die Batterie also in etwa einem Tag leer. Ein Akku hat meist weniger Kapazität.
- Unter 7 V liegt die Batterie außerhalb des empfohlenen VIN-Bereichs, der Block lässt sich also nicht ganz leeren.

## Programm hochladen und Ergebnis ansehen

Das gilt für einen Nano mit funktionierendem USB. Der alte Nano wird [über den Mega](mega/program_nano_with_mega.md) programmiert.

1. Nano per USB an den PC stecken.
2. Im Projektordner `unimote/firmware/tests/` den Ordner des Tests öffnen und die `.ino`-Datei doppelklicken. Die Arduino IDE geht auf.
3. Oben im Auswahlfeld das Board „Arduino Nano“ und den Port wählen. Der richtige Port ist der, der beim Anstecken neu auftaucht.
4. Auf den Pfeil nach rechts (Hochladen) klicken und warten, bis unten die Erfolgsmeldung erscheint.
5. Scheitert das Hochladen, unter Werkzeuge → Prozessor „ATmega328P (Old Bootloader)“ wählen und noch einmal versuchen.
6. Serieller Monitor: das Lupensymbol oben rechts. Dort „115200 baud“ einstellen. In diesem Fenster schreibt der Nano seine Meldungen.

## Platzierung

IR-LED und Empfänger sitzen an derselben Kante und schauen vom Benutzer weg. Die Taster liegen frei daneben. Die USB-Buchse sitzt am linken Rand und bleibt zugänglich. So lässt sich das Breadboard schon wie die spätere Fernbedienung halten.

## Geprüfte Werte

| Teil | Wert | Quelle |
|---|---|---|
| TSOP38238 | OUT, GND, VS, 2,5 bis 5,5 V, 38 kHz, Empfangswinkel ±45° | Vishay-Datenblatt, Dokument 81733 |
| TSAL4400 | 3 mm, 940 nm, 100 mA Dauerstrom, 200 mA Pulsstrom, höchstens 160 mW, etwa 1,35 V bei 100 mA | [Vishay TSAL4400](https://www.vishay.com/docs/81006/tsal4400.pdf) |
| PN2222 (Vergleichstyp zum 2N2222A) | höchstens 600 mA | [onsemi](https://www.onsemi.com/pdf/datasheet/pn2222t-d.pdf) |
| Nano V3 (AZ-Delivery) | VIN 7 bis 12 V, 20 mA pro Pin | Anleitung von AZ-Delivery |

- **IR-LED mit 3 × 100 Ω parallel:** (5 V − 1,35 V − 0,3 V) / 33 Ω ≈ 100 mA. Das ist der Grenzwert für Dauerstrom. Gesendet wird nur in kurzen Pulsen, dafür sind 200 mA erlaubt. Mehr als drei Widerstände daher nicht einsetzen.
- **D9 zur Basis:** (4,5 V − 0,8 V) / 330 Ω ≈ 11 mA, also unter der Grenze von 20 mA.
- **D5 mit LED:** (5 V − 2 V) / 330 Ω ≈ 9 mA.

## Reichweite

Ziel ist normale Zimmerdistanz. Die TSAL4400 strahlt gebündelt nach vorne, daher beim Test auf das Gerät zielen.

Gemessen am Aufbau mit dem Mega: etwa 2 bis 3 m mit einem Widerstand, höchstens 5 m mit drei.

Verbaut ist die TSAL4400 (3 mm). Zum Vergleich andere TSAL-Typen mit 5 mm, Werte bei 100 mA laut Vishay:

| Type | Winkel | Lichtstärke nach vorne, typisch | Reichweite, rechnerisch |
|---|---|---|---|
| [TSAL4400](https://www.vishay.com/docs/81006/tsal4400.pdf) (verbaut) | ±25° | 36 mW/sr | 1 |
| [TSAL6400](https://www.vishay.com/docs/81011/tsal6400.pdf) | ±25° | 50 mW/sr | 1,2-fach |
| [TSAL6200](https://electro-tech-online.com/custompdfs/2010/12/tsal6200.pdf) | ±17° | 60 mW/sr | 1,3-fach |
| [TSAL6100](https://wwwlegacy.vishay.com/docs/81009/tsal6100.pdf) | ±10° | 170 mW/sr | 2,2-fach |
