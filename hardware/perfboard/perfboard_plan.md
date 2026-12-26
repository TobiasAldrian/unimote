# Unimote: Plan für die Lochrasterplatine

**Stand: 26.12.2026, Fassung ohne Buchsenleisten. Gebaut und getestet.** Die fertig gelötete Platine funktioniert mit dem Nano und 9V. Die Reichweite ist mit der Platine noch nicht gemessen.

Der Nano wird direkt eingelötet. Darunter sind nur etwa 2,5 mm Platz, deshalb sitzt dort kein Bauteil.

## Platine

30 × 70 mm mit 10 × 24 einzelnen, durchkontaktierten Lötpunkten. Buchstaben und Zahlen entsprechen dem Aufdruck auf der Seite, auf der „30\*70MM“ steht. Diese Seite ist die **Bauteilseite**.

![Bauteilseite](perfboard_top.png)

## Bauteile und Löcher

| Teil | Löcher |
|---|---|
| Nano, USB-Buchse zu Spalte 24 | I10 (VIN) bis I24 (D13), C10 (TX1) bis C24 (D12) |
| Taster Learn | A4, A6, D4, D6 |
| Taster Send | G4, G6, J4, J6 |
| TSOP38238, runde Seite nach vorne | OUT C1, GND B1, VS A1 |
| TSAL4400, liegt nach vorne | langes Bein F1, kurzes Bein E1 |
| 2N2222A, flache Seite zu Reihe J | C D1, B D2, E D3 |
| Elko 100 µF | langes Bein (Plus) I2, kurzes Bein (heller Streifen) I1 |
| Elko 10 µF | langes Bein (Plus) F3, kurzes Bein (heller Streifen) F2 |
| Grüne LED | langes Bein F5, kurzes Bein E5 |
| 3 × 100 Ω für die Sende-LED | D7–H7, A7–A11, B7–B11 |
| 100 Ω für den Empfänger | J13–J17 |
| 330 Ω für die grüne LED | B13–B17 |
| 330 Ω für den Transistor | A17–A21 |
| Batterie Plus (über den Schalter) | J10 |
| Batterie Minus | J11 |

## Lötseite

Die Platine ist über die lange Kante umgedreht: Spalte 1 bleibt links, Reihe A liegt jetzt oben.

![Lötseite](perfboard_solder_side.png)

**Blanker Draht oder umgebogene Beinchen:**

| Netz | Weg |
|---|---|
| Minus | J4 → J1 → G1 → G2 → E2 → E5 |
| Minus | J4 → I4 → I8 → H8 → H11 → I11 → J11 |
| Minus | E3 → B3 → A3 → A4, dazu B1 → B3 |
| 5V | I2 → H2 → H7 → G7 → G13 → J13 |
| 5V | A11 → B11 |
| VIN | J10 → I10 |
| Sende-LED Plus | D7 → A7 |
| Sende-LED Minus | E1 → D1 |
| Empfänger Plus | F3 → G3 |
| D5 | C17 → B17 |
| D9 | C21 → A21 |

**Isolierter Draht:**

| Nr. | Farbe | Von | Nach | Aufgabe |
|---|---|---|---|---|
| 1 | rot | G11 | B11 | 5V |
| 2 | orange | C15 (D3) | G6 | Send |
| 3 | grün | C14 (D2) | D6 | Learn |
| 4 | blau | B13 | F5 | grüne LED |
| 5 | gelb | C16 (D4) | C1 | Signal vom Empfänger |
| 6 | violett | A17 | D2 | Transistor |
| 7 | rosa | A1 | F3 | Plus für den Empfänger |
| 8 | braun | J17 | G3 | Plus für den Empfänger |
| 9 | grau | D7 | F1 | Plus für die Sende-LED |

Andere Farben sind in Ordnung, es zählen die Löcher. Die Tasterbeine A6, D4, G4 und J6 bleiben frei. Angeschlossen sind immer zwei diagonale Beine, wie am Breadboard.

**Beide Seiten leiten:** Jeder Lötpunkt ist mit dem auf der anderen Seite verbunden. Blanke Drähte gibt es deshalb nur auf der Lötseite. Oben bleiben Widerstände, Elkos, Transistor und die gebogenen Beine der Sende-LED etwa 1 mm über der Platine.

## Reihenfolge beim Aufbau

Zuerst alles nur stecken und mit dem Bild vergleichen. **Der Nano kommt erst in Schritt 6 dazu**, vorher bleiben seine Löcher frei. Batterie und USB sind beim Löten immer ab.

1. Sechs Widerstände, dann beide Taster.
2. Transistor, beide Elkos, TSOP38238 und Sende-LED.
3. Grüne LED. Ihre Höhe hängt vom Gehäusedeckel ab, also die Beine vorerst lang lassen.
4. Blanke Verbindungen, aber noch nicht bis in die Nano-Löcher I10, I11, I13, C17 und C21. Danach die isolierten Drähte 1, 4, 6, 7, 8 und 9.
5. Batteriekabel: Schwarz an J11. Rot an ein Außenbein des Schalters, vom mittleren Bein ein Draht nach J10. Jetzt **Kontrolle A**.
6. Einen Streifen Isolierband auf die Bauteilseite kleben, zwischen Reihe C und Reihe I, Spalte 8 bis 24. Er trennt die Lötpunkte von der Unterseite des Nano. Nano einstecken: USB-Buchse zu Spalte 24, VIN in I10. Zuerst C10 und I24 anlöten, Sitz prüfen, dann die übrigen gelben Pins aus dem Bild. Insgesamt sind es 11: I10, I11, I13, I24, C10, C14, C15, C16, C17, C21, C24. Die anderen bleiben frei, so lässt sich der Nano notfalls wieder auslöten.
7. Alle Nano-Pins auf der **Lötseite** auf etwa 2 mm kürzen, Schutzbrille tragen. C11 bis C13 ganz kurz schneiden, dort laufen Drähte vorbei. Die 6 Stifte **oben** auf dem Nano nie kürzen.
8. Die blanken Verbindungen bis zu I10, I11, I13, C17 und C21 fertig machen, dann Draht 2, 3 und 5. Jetzt **Kontrolle B**.

## Kontrolle A: ohne Nano

Batterie ab, Multimeter auf Piepser. Ein kurzer Ton am Anfang ist in Ordnung, dauerhaftes Piepsen nicht:

| Zwischen | Soll |
|---|---|
| J10 (VIN) und J11 (Minus) | kein Dauerton |
| G11 (5V) und J4 (Minus) | kein Dauerton |
| J10 (VIN) und G11 (5V) | kein Dauerton |
| G11 und B11 (beide 5V) | Dauerton |

Dann die Batterie anstecken und Gleichspannung (V⎓) messen, Rot an J10, Schwarz an J11: etwa +9 V, bei ausgeschaltetem Schalter 0 V. Steht ein Minus davor, sind die Kabel vertauscht. Batterie wieder ab.

## Kontrolle B: mit Nano, vor dem ersten Einschalten

Batterie ab. Die vier Messungen aus Kontrolle A wiederholen, dazu:

| Zwischen | Soll |
|---|---|
| J4 und J11 (beide Minus) | Dauerton |
| G11 und I13 (beide 5V) | Dauerton |

Fotos von beiden Seiten machen und vergleichen. Erst danach die Batterie anstecken.

## Später neu programmieren

Beim Nano im ersten Gerät ist der USB-Anschluss vermutlich defekt. Programmiert wird dort über den Mega und die **6 Stifte oben auf dem Nano** (ICSP-Anschluss). Dort liegen alle nötigen Leitungen, auf der Platine braucht es dafür keine zusätzlichen Anschlüsse.

**Vor dem Einlöten** mit dem Piepser prüfen, welcher Stift wozu gehört. Stift 1 ist am Nano mit „1“ beschriftet:

| Stift | piepst mit Nano-Pin | kommt später an Mega |
|---|---|---|
| 1 | D12 | 50 |
| 2 | 5V | 5V |
| 3 | D13 | 52 |
| 4 | D11 | 51 |
| 5 | RST | 10 |
| 6 | GND | GND |

Stift 2 liegt neben Stift 1 auf der Seite zur USB-Buchse, 3 und 4 sind das mittlere Paar, 5 und 6 das letzte. Das ist die übliche Belegung. Weicht etwas ab, zählt die Messung.

Zum Programmieren: Batterie ab, sechs Kabel mit einer Buchse am Nano-Ende und einem Stift am Mega-Ende (F-M-Kabel aus dem Elegoo-Kit). Der Ablauf am PC steht in [program_nano_with_mega.md](../breadboard/mega/program_nano_with_mega.md). Nie Batterie und Mega gleichzeitig anschließen. Getestet ist dieser Ablauf über die Pins am Breadboard, über die 6 Stifte noch nicht.

## Abweichungen am ersten Gerät

Auf der gebauten Platine ist zusätzlich Zinn in A3, A5, F6 und H12. Außerdem sind C15 mit D15, C16 mit B16 und C21 mit D21 verbunden. Das stört nicht: A3 gehört ohnehin zu Minus, die anderen Löcher sind sonst nicht belegt. Beim Nachbauen sind diese Stellen nicht nötig.

## Höhen fürs Gehäuse (gerechnet, bis auf den Elko noch nicht gemessen)

| Teil | Höhe über der Bauteilseite |
|---|---|
| Oberkante der Nano-Platine | etwa 4 mm |
| 6 Stifte auf dem Nano | etwa 12,5 mm |
| Elko 100 µF, stehend (11 mm hoch, gemessen, plus 1 mm Abstand) | etwa 12 mm |
| Drähte und Lötstellen unten | höchstens 3,5 mm, wenn die Nano-Pins gekürzt sind |

## Quellen

- Platinen und Nano: Fotos vom 26.12.2026.
- TSOP38238: Vishay-Dokument 81733 (Belegung und Gehäusemaße).
- Nano: [Arduino Nano Manual 2.3](https://www.arduino.cc/en/uploads/Main/ArduinoNanoManual23.pdf) (Reihenfolge der Pins). Es zählt der Aufdruck am eigenen Nano.
- 100-µF-Elko: gemessen, 11 mm hoch und 6 mm dick, ohne Beine. Im Bild ist er mit 8 mm etwas zu groß gezeichnet, die Löcher stimmen.
