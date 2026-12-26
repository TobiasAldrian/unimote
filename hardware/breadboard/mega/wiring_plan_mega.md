# Unimote: Anschlussplan mit Arduino Mega

Dieser Plan ist der Ersatz, solange kein programmierter Nano da ist. Für das fertige Gerät braucht es wieder einen Nano, denn der Mega ist zu groß.

Der Aufbau hat sechs Schritte, jeder mit eigenem Bild:

1. Mega und Strom
2. Taster und grüne LED
3. Empfänger KY-022
4. Sender mit TSAL-LED
5. Mehr Reichweite mit drei Widerständen
6. Empfänger TSOP38238 statt KY-022 (wahlweise)

Der Strom kommt nur über das USB-Kabel. Die 9V-Batterie kommt erst mit dem Nano dazu.

Wie es danach weitergeht: [Alten Nano über den Mega programmieren](program_nano_with_mega.md), dann „Umzug vom Mega“ im [Nano-Plan](../wiring_plan.md).

## Was beim Mega anders ist

- Der Mega ist zu groß für das Breadboard. Er liegt oberhalb davon, und die Kabel gehen direkt in seine schwarzen Buchsen. Dafür braucht es Kabel mit Stift an beiden Enden.
- Der Mega braucht ein anderes USB-Kabel als der Nano, meist USB-A auf USB-B wie bei vielen Druckern. Es zählt die Buchse am Mega.
- Den Mega auf Papier oder Karton legen, nie auf Metall. Auf der Unterseite sind blanke Lötstellen.
- Die Pins heißen am Mega nur „2“, „3“, „4“, „5“ und „9“ statt D2 bis D9. Es sind dieselben Nummern wie beim Nano, die Programme bleiben unverändert.
- Die USB-Buchse zeigt nach rechts. Die Schrift am Mega steht dann auf dem Kopf, im Bild ist sie zum Lesen umgedreht.
- Es zählt immer der Aufdruck am Mega, nicht die Position im Bild. Der Mega ist im Bild vereinfacht und niedriger gezeichnet.
- Alles andere auf dem Breadboard sitzt in denselben Löchern wie im Nano-Plan. Beim Umstieg auf einen neuen Nano bleiben Taster, LEDs, Empfänger und Sender stecken.

## Vorher

- Prüfen, ob die USB-Anschlüsse am PC funktionieren, zum Beispiel mit einer Maus.
- Den alten Nano ganz aus dem Breadboard nehmen, ebenso alle Kabel und Teile vom Kameratest.
- Spalte 1 bis 15 bleibt beim Mega leer, bis auf das rote Kabel, das darüber läuft.
- Teile, Messung am Transistor (1b) und am KY-022 (Messung 2) stehen im [Nano-Plan](../wiring_plan.md).

## Verdrahtung Schritt für Schritt

- Das USB-Kabel ist bei jedem Umstecken abgezogen.
- „→“ heißt: ein Kabel von hier nach dort.
- Im Bild ist alles Neue kräftig, das schon Gebaute blass. Die Nummern im Bild sind dieselben wie im Text.
- Bei einem anderen Breadboard zählen die Verbindungen, nicht die Spaltennummern.

### Kontrolle vor jedem Anstecken

Nach jedem Schritt, bevor das USB-Kabel hineinkommt:

1. Kabel für Kabel mit den Nummern im Bild vergleichen.
2. **Piepstest:** Multimeter auf das Piepser-Zeichen stellen. Eine Spitze an ein Kabel in der unteren Plus-Schiene, die andere an ein Kabel in der unteren Minus-Schiene. Ein kurzer Ton am Anfang ist in Ordnung, dauerhaftes Piepsen nicht. Dann haben Plus und Minus direkten Kontakt, das ist ein Kurzschluss, und das USB-Kabel bleibt draußen.
3. **Foto:** Gerade von oben, bei gutem Licht, sodass Spaltennummern und beide Enden jedes Kabels zu sehen sind. Das Foto im Chat schicken und erst nach dem OK anstecken.

### Schritt 1: Mega und Strom

![Schritt 1](mega_step_1_power.png)

1. Mega oberhalb vom Breadboard hinlegen, USB-Buchse nach rechts.
2. Rot: Mega **5V** → untere Plus-Schiene. Diese 5V-Buchse sitzt am Ende der doppelten Buchsenreihe, neben Pin 22.
3. Schwarz: Mega **GND** → obere Minus-Schiene. Diese GND-Buchse sitzt neben Pin 13.
4. Schwarz: obere Minus-Schiene → untere Minus-Schiene, bei Spalte 16.

Manche Breadboards haben in der Mitte unterbrochene Schienen. Dann dort eine Brücke stecken.

**Kontrolle:** Vergleichen, Piepstest, Foto. Erst nach dem OK das USB-Kabel anstecken.

### Schritt 2: Taster und grüne LED

![Schritt 2](mega_step_2_buttons_led.png)

1. Learn-Taster über die Rinne stecken (Reihe e und f), Spalte 38 und 40.
2. Send-Taster ebenso, Spalte 45 und 47.
3. Grün: Mega Pin 2 → g38.
4. Orange: Mega Pin 3 → g45.
5. Schwarz: d40 → untere Minus-Schiene.
6. Schwarz: d47 → untere Minus-Schiene.
7. Blau: Mega Pin 5 → h52.
8. Widerstand 330 Ω: g52 → g56.
9. Grüne LED: langes Bein in f56, kurzes Bein in f57.
10. Schwarz: h57 → obere Minus-Schiene.

Die Tasteranschlüsse liegen absichtlich diagonal. So stimmt es auch, wenn der Taster um 90° gedreht steckt.

Das lange Bein der LED ist Plus, das kurze Minus. Verkehrt herum bleibt sie dunkel, geht aber nicht kaputt.

**Kontrolle:** Vergleichen, Piepstest, Foto. Erst nach dem OK das USB-Kabel anstecken.

**Test:** `test_01_buttons_led` hochladen (Anleitung unten). Learn drücken: LED blinkt 3-mal kurz. Send drücken: LED blinkt 10-mal schnell. Sonst bleibt sie aus.

### Schritt 3: Empfänger KY-022

![Schritt 3](mega_step_3_receiver.png)

1. Das Modul steht senkrecht im Breadboard. Die Seite mit dem schwarzen Empfängerbauteil zeigt nach außen. S in a20, Mitte (+) in a21, „−“ in a22. Immer nach dem Aufdruck am Modul prüfen, nicht nach der Position. Liegt „−“ links und S rechts, sitzt „−“ in Spalte 20 und S in Spalte 22. Dann Gelb nach e22 und Schwarz nach c20 stecken.
2. Gelb: Mega Pin 4 → e20.
3. Rot: b21 → untere Plus-Schiene.
4. Schwarz: c22 → untere Minus-Schiene.

**Kontrolle:** Vergleichen, Piepstest, Foto. Erst nach dem OK das USB-Kabel anstecken.

**Test Empfang:** `test_02_receiver` hochladen und den Seriellen Monitor öffnen. Eine Fernbedienung aus etwa 20 bis 50 cm auf das schwarze Bauteil am KY-022 richten und kurz drücken. Es erscheint ein Block mit „Protocol=…“ und vielen Zahlen. Die Zahlen sind die Ein- und Aus-Zeiten des Signals in Mikrosekunden.

**Test Lernen und Speichern:** `test_04_learn_store` hochladen und den Seriellen Monitor öffnen. Learn drücken, dann eine Taste der Fernbedienung. Nach 3-mal Blinken das USB-Kabel ab- und wieder anstecken und Send drücken. Es sollen dieselben Zahlen erscheinen wie vorher. Der Sender wird dafür noch nicht gebraucht.

### Schritt 4: Sender mit TSAL-LED

![Schritt 4](mega_step_4_sender.png)

Erst bauen, wenn der Transistor gemessen ist (Messung 1b im Nano-Plan).

1. Transistor 2N2222A in d29, d30 und d31 stecken, flache Seite mit dem Aufdruck zur unteren Kante. Damit liegt der Emitter in Spalte 29, die Basis in 30 und der Kollektor in 31.
2. Violett: Mega Pin 9 → e25.
3. Widerstand 330 Ω: c25 → c30 (Basis).
4. Schwarz: a29 (Emitter) → untere Minus-Schiene.
5. TSAL-LED (TSAL4400): **kurzes** Bein in a31, **langes** Bein in a32. Die Beine vorher vorsichtig um 90° biegen, sodass die LED waagrecht über die untere Kante nach außen schaut, in dieselbe Richtung wie der Empfänger.
6. Widerstand 100 Ω: b32 → b36.
7. Rot: a36 → untere Plus-Schiene.
8. Elko 100 µF bei Spalte 27: langes Bein in die untere Plus-Schiene, kurzes Bein (Seite mit dem hellen Streifen) in die untere Minus-Schiene. **Nicht vertauschen**, ein verpolter Elko kann platzen. Er liefert Strom für die kurzen Sendeimpulse.

Die IR-LED nie ohne den 100-Ω-Widerstand an 5V anschließen.

**Kontrolle:** Vergleichen, Piepstest, Foto. Erst nach dem OK das USB-Kabel anstecken.

**Test:** `test_03_sender` hochladen und den Seriellen Monitor öffnen. Ein Blatt weißes Papier etwa 10 cm vor LED und Empfänger halten, damit das Infrarotlicht zurückgeworfen wird. Send drücken. Es soll „OK: KY-022 hat genau diesen Code empfangen.“ erscheinen. Klappt es nicht oder nur ganz nah, USB abziehen, den Transistor um 180° drehen und noch einmal testen.

Der ganze Aufbau nach Schritt 4 auf einen Blick:

![Fertiger Aufbau nach Schritt 4](mega_complete.png)

### Schritt 5: Mehr Reichweite mit drei Widerständen

![Schritt 5](mega_step_5_range.png)

1. Zweiter Widerstand 100 Ω: d32 → d36.
2. Dritter Widerstand 100 Ω: e32 → e36.

Der erste Widerstand bleibt, wo er ist. In Reihe b oder c ist er gleich gut. Das Bein in d32 darf das Transistorbein in d31 nicht berühren.

Drei gleiche Widerstände nebeneinander wirken wie einer mit rund 33 Ω. Der Strom durch die LED steigt von etwa 35 auf 100 mA. Das ergibt rechnerisch die 1,7-fache Reichweite. Für die TSAL4400 ist das erlaubt: Beim Senden fließt der Strom nur in kurzen Pulsen, dafür sind 200 mA zulässig. Mehr als drei nicht einsetzen: Schon mit drei liegt der Strom am Grenzwert für Dauerbetrieb (100 mA), falls Pin 9 durch einen Fehler an bliebe.

**Kontrolle:** Vergleichen, Piepstest, Foto. Erst nach dem OK das USB-Kabel anstecken.

**Reichweite messen:** LED genau auf das Gerät richten und Send 5-mal drücken. Der größte Abstand, bei dem es 5 von 5 Mal klappt, zählt. Danach in halber Entfernung zur Seite drehen und merken, ab welchem Winkel es nicht mehr geht.

Bringen die zwei Widerstände nichts, USB abziehen, den Transistor um 180° drehen und noch einmal messen.

### Schritt 6: Empfänger TSOP38238 statt KY-022

![Schritt 6](mega_step_6_tsop.png)

Der Tausch macht das Gerät kleiner. Die Reichweite beim Senden ändert er nicht, denn der Empfänger wird nur zum Lernen gebraucht.

**Achtung:** Beim TSOP38238 sind Plus und Minus anders angeordnet als am KY-022. Einfach an denselben Platz gesteckt wäre er verpolt und könnte kaputtgehen.

| Loch | KY-022 wie in Schritt 3 | TSOP38238, runde Seite zu dir, Beine nach unten |
|---|---|---|
| a20 | S | links: OUT |
| a21 | + | Mitte: GND (Minus) |
| a22 | − | rechts: VS (Plus) |

USB abziehen und den KY-022 herausnehmen. Dann die drei Kabel, die zu ihm geführt haben, am Breadboard herausziehen und neu stecken. So stimmt es auch, wenn sie vorher anders angeordnet waren.

1. Gelb: Mega Pin 4 → e20.
2. Schwarz (Minus): untere Minus-Schiene → b21.
3. Rot (Plus): untere Plus-Schiene → b26.
4. Widerstand 100 Ω: d22 → d26.
5. Elko 10 µF: langes Bein in c22, kurzes Bein (heller Streifen) in c21. **Nicht vertauschen.**
6. Zuletzt den TSOP38238 mit der runden Seite nach außen: OUT in a20, GND in a21, VS in a22.

Spalte 22 bekommt den Strom nur über den Widerstand, dort steckt kein rotes Kabel. Die Kabelfarben dürfen anders sein, es zählt, wohin das andere Ende führt. Widerstand und Elko empfiehlt das Datenblatt, sie schützen den Empfänger vor Spannungsspitzen.

**Kontrolle:** Vergleichen, Piepstest, Foto. Erst nach dem OK das USB-Kabel anstecken.

**Test:** `test_02_receiver` hochladen und eine Fernbedienung drücken, dann `test_03_sender`. Wo dort „KY-022“ steht, ist jetzt der TSOP38238 gemeint. Der TSOP hat keine eigene Leuchte, beim Empfang blinkt also nichts. Danach wieder das Hauptprogramm hochladen.

Der ganze Aufbau nach Schritt 6:

![Fertiger Aufbau nach Schritt 6](mega_complete_tsop.png)

## Programm hochladen und Ergebnis ansehen

1. Mega per USB an den PC stecken.
2. Im Projektordner `unimote/firmware/tests/` den Ordner des Tests öffnen und die `.ino`-Datei doppelklicken. Die Arduino IDE geht auf.
3. Oben im Auswahlfeld das Board „Arduino Mega or Mega 2560“ und den Port wählen. Der richtige Port ist der, der beim Anstecken neu auftaucht.
4. Auf den Pfeil nach rechts (Hochladen) klicken und warten, bis unten die Erfolgsmeldung erscheint.
5. Serieller Monitor: das Lupensymbol oben rechts. Dort „115200 baud“ einstellen. In diesem Fenster schreibt der Mega seine Meldungen.

## Geprüft

- Alle Testprogramme und das Hauptprogramm `firmware/unimote` kompilieren für den Mega (ATmega2560). Auf einem echten Mega sind Test 01 bis 04 bestanden. Das Hauptprogramm hat dort ein echtes Signal gelernt und gesendet, Reichweite etwa 2 bis 3 m mit einem 100-Ω-Widerstand bei passendem Winkel. Die Fassung mit dem später ergänzten Schutz gegen Störsignale lernt und sendet auf einem echten Nano. Wie gut der Schutz selbst wirkt, ist nur simuliert.
- Lage der 5V- und GND-Buchsen: [Pinbelegung Arduino Mega 2560 Rev3](https://tams.informatik.uni-hamburg.de/lehre/2023ss/vorlesung/es/doc/Pinout-Mega2560rev3_latest.pdf). Ein Nachbau kann anders aussehen, daher zählt der Aufdruck.
- Schritt 5 ist auf dem echten Mega gemessen (26.12.2026): mit drei 100-Ω-Widerständen, zusammen 33 Ω, höchstens 5 m Reichweite. Mit einem Widerstand waren es etwa 2 bis 3 m.
- Schritt 6 ist auf dem echten Mega aufgebaut (26.12.2026): `test_02_receiver` hat mit dem TSOP38238 ein Sony-Signal samt Wiederholung sauber empfangen (12 Bit, 25 Zeitwerte). Danach bestand der ganze Aufbau mit TSOP38238 und drei Widerständen auch den Test mit dem Hauptprogramm: Lernen und Senden funktionieren, auch mit einer Fernbedienung, die mit dem KY-022 nicht erkannt wurde.
- TSOP38238: Belegung OUT, GND, VS, 2,5 bis 5,5 V, 38 kHz, Empfangswinkel ±45°, Schutzbeschaltung 33 Ω bis 1 kΩ und mehr als 0,1 µF. Quelle: Vishay-Datenblatt „TSOP382.., TSOP384..“, Dokument 81733.
