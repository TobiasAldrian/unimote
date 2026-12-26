# Unimote: Alten Nano über den Mega programmieren

Beim alten Nano reagiert der USB-Anschluss nicht mehr. Der Mega kann das Programm stattdessen direkt in den Chip schreiben. Danach läuft der Nano ohne PC.

Drei Regeln für den ganzen Ablauf:

- An den alten Nano kommt **kein USB-Kabel**.
- **Nie Batterie und Mega gleichzeitig** am Nano. In Teil 1 hat er nur die Batterie, in Teil 3 nur den Strom vom Mega.
- Beim Umstecken sind USB und Batterie immer ab.

## Teil 1: Ist der Nano heil?

![Nano prüfen](nano_check_9v.png)

Der Mega ist dabei nicht am USB. Der Aufbau auf dem Breadboard bleibt stecken, bis auf zwei Kabel:

- Das Kabel von Mega Pin 9 nach e25 ganz herausnehmen. In den Bildern ist es violett, die Farbe kann anders sein.
- Rotes Kabel vom Mega 5V: Es soll nicht über den Nano laufen. In der unteren Plus-Schiene nach Spalte 17 stecken.

**Aufbauen:**

1. Nano in Spalte 1 bis 15 stecken, Pins in Reihe h und d, USB-Buchse nach links.
2. Batterieclip **ohne Batterie**: Schwarz in a14 (Pin GND).
3. Rot in b15 (Pin VIN). Nicht in Spalte 13 daneben, dort verträgt der Nano keine 9 V.
4. Ein einzelnes Kabel in a12 (Pin 5V), das andere Ende bleibt frei.
5. Ein einzelnes Kabel in j12 (Pin GND), das andere Ende bleibt frei. Die freien Enden dürfen nichts berühren.

**Messen ohne Strom (Piepstest):**

- Batterieclip richtig gepolt? Rotes Kabel (b15) und der **größere, geschlitzte** Druckknopf am Clip: soll piepsen. Schwarzes Kabel (a14) und der kleinere, runde: soll piepsen. Ist es umgekehrt, den Clip nicht verwenden.
- Zwischen den freien Enden aus a12 und j12: kein dauerhaftes Piepsen.
- Zwischen den zwei Druckknöpfen am Batterieclip: kein dauerhaftes Piepsen.

Piepst es bei einem der letzten zwei Punkte dauerhaft, keine Batterie anstecken.

**Foto schicken.** Erst nach dem OK geht es weiter.

**Messen mit Batterie:**

1. Multimeter auf Gleichspannung (V mit geradem Strich) stellen.
2. Batterie an den Clip stecken. Am Nano soll ein Lämpchen leuchten.
3. Rote Messspitze an das Kabel aus a12, schwarze an das Kabel aus j12. Es sollen etwa **4,8 bis 5,2 V** sein.
4. Eine Minute warten und mit dem Finger vorsichtig in die Nähe der Chips gehen. Handwarm ist in Ordnung.
5. Batterie abziehen.

Wird etwas heiß, riecht es verbrannt oder liegt der Wert außerhalb, sofort die Batterie abziehen und diesen Nano nicht verbauen.

Passt alles, funktioniert die Stromversorgung. Ob auch der Chip in Ordnung ist, zeigt Teil 4.

## Teil 2: Mega zum Programmiergerät machen

Batterie und Clip sind weg, das Kabel an Mega Pin 9 ist noch heraußen. Das ist wichtig: Das Programm in diesem Teil steuert Pin 9 selbst an, und die Infrarot-LED würde sonst dauernd mit hohem Strom leuchten.

1. Mega per USB anstecken.
2. In der Arduino IDE: Datei → Beispiele → 11.ArduinoISP → **ArduinoISP**.
3. Board „Arduino Mega or Mega 2560“ und seinen Port wählen.
4. Den Seriellen Monitor in allen Fenstern schließen, sonst ist der Port belegt. Mit dem Pfeil hochladen und die Erfolgsmeldung abwarten.
5. USB abziehen.

## Teil 3: Mega und Nano verbinden

![Nano programmieren](nano_programming.png)

Die zwei Messkabel aus a12 und j12 herausnehmen. Dann neu stecken:

1. Der Nano bleibt, wo er ist.
2. Rot: a12 (Pin 5V) → untere Plus-Schiene.
3. Schwarz: a14 (Pin GND) → untere Minus-Schiene.
4. Mega Pin 10 → j13 (Nano RST).
5. Mega Pin 50 → j1 (Nano D12).
6. Mega Pin 51 → j2 (Nano D11).
7. Mega Pin 52 → a1 (Nano D13).

Die Pins 50 bis 52 sitzen in der doppelten Buchsenreihe am Ende des Mega. Es zählt der Aufdruck. Die Kabelfarben 4 bis 7 sind egal.

**Kontrolle:** Vergleichen, Piepstest zwischen unterer Plus- und Minus-Schiene, Foto. Erst nach dem OK das USB-Kabel am Mega anstecken.

## Teil 4: Programm auf den Nano laden

1. `unimote/firmware/unimote/unimote.ino` öffnen.
2. Werkzeuge → Board → Arduino AVR Boards → **Arduino Nano**.
3. Werkzeuge → Prozessor → **ATmega328P**.
4. Werkzeuge → Port → der Port vom Mega.
5. Werkzeuge → Programmer → **Arduino as ISP**. Nicht „ArduinoISP“, das ist ein anderes Gerät.
6. Sketch → **Mit Programmer hochladen**. Nicht den Pfeil benutzen, der ist für USB.

Kommt unten eine Erfolgsmeldung ohne roten Fehlertext, ist das Programm im Nano, und der Chip hat geantwortet. Dann USB abziehen.

| Meldung | Bedeutung | Was tun |
|---|---|---|
| „not in sync“ oder „not responding“ | Meist wurde der Pfeil benutzt oder kein Programmer gewählt | Programmer „Arduino as ISP“ wählen und „Mit Programmer hochladen“ benutzen. Hilft das nicht, Teil 2 wiederholen |
| „cannot open port“, „Zugriff verweigert“ | Ein anderes Fenster benutzt den Port | Den Seriellen Monitor in allen Fenstern der Arduino IDE schließen |
| „Device signature = 0x000000“ oder „0xffffff“ | Der Nano antwortet nicht | USB abziehen, die Kabel 2 bis 7 prüfen |
| Andere Signatur als 0x1e950f | Anderer Chip als erwartet | Meldung kopieren und schicken |

Klappt es auch nach der Kontrolle aller Kabel nicht, ist vermutlich mehr als der USB-Teil defekt. Dann kommt ein neuer Nano ins Gerät.

Danach geht es im [Nano-Plan](../wiring_plan.md) weiter, Abschnitt „Umzug vom Mega“.

## Gut zu wissen

- Diese Art des Hochladens löscht den ganzen Chip, auch einen gelernten Code. Nach dem Umzug also zuerst Learn drücken.
- Auch das kleine Startprogramm für USB (Bootloader) wird gelöscht. Für das fertige Gerät ist es nicht nötig. Spätere Änderungen laufen wieder über den Mega.
- Der Nano sollte im Gerät herausnehmbar sein, damit das geht.
- Soll der Mega wieder selbst als Unimote laufen, `unimote.ino` mit Board „Arduino Mega or Mega 2560“ ganz normal mit dem Pfeil hochladen, die Kabel 1 bis 7 entfernen und das Kabel an Mega Pin 9 wieder einstecken.

## Geprüft

- Pins am Mega (50, 51, 52 und 10) und am Nano (11, 12, 13): [Arduino-Hilfeseite](https://support.arduino.cc/hc/en-us/articles/4841602539164-Burn-the-bootloader-on-UNO-Mega-and-classic-Nano-using-another-Arduino). Ein Kondensator am Reset ist laut dieser Seite beim Mega 2560 Rev3 nicht nötig.
- Pin 7, 8 und 9 als Anzeige-Ausgänge: [Quelltext von ArduinoISP](https://github.com/arduino/arduino-examples/blob/main/examples/11.ArduinoISP/ArduinoISP/ArduinoISP.ino). Er kompiliert für den Mega.
- `unimote.ino` kompiliert für den Nano (5492 von 30720 Byte).
- Teil 1 ist auf echter Hardware bestanden (26.12.2026): Der alte Nano liefert mit 9 V an VIN 5 V am 5V-Pin und wird nicht warm. Teil 2 bis 4 sind am selben Tag ebenfalls gelungen: `unimote.ino` ließ sich über den Mega auf den Nano laden. Danach funktionierten auch Lernen und Senden mit dem Nano am 9V-Block. Der Code bleibt ohne Batterie gespeichert.
