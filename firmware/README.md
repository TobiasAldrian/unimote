# Firmware

Hier liegen die Arduino-Sketches für Unimote.

| Ordner | Inhalt |
| --- | --- |
| [`unimote/`](unimote/) | Hauptprogramm: lernen, speichern und senden |
| [`tests/test_01_buttons_led/`](tests/test_01_buttons_led/) | Taster und Status-LED |
| [`tests/test_02_receiver/`](tests/test_02_receiver/) | IR-Empfänger (TSOP38238 oder KY-022) |
| [`tests/test_03_sender/`](tests/test_03_sender/) | IR-Sender mit Selbstkontrolle über den Empfänger |
| [`tests/test_04_learn_store/`](tests/test_04_learn_store/) | Signal lernen und im EEPROM speichern |

Die Arduino IDE verlangt, dass ein Sketch im gleichnamigen Ordner liegt, zum Beispiel `unimote/unimote.ino`. Das Hauptprogramm und die Tests ab 02 brauchen die Bibliothek IRremote 4.7.1. Sie lässt sich über den Library Manager installieren.

## Teststand

Getestet auf echter Hardware:

| Programm | Arduino Mega 2560 | Arduino Nano |
| --- | --- | --- |
| 01 Taster und LED | läuft (25.12.2026) | offen |
| 02 Empfänger, mit KY-022 | läuft (25.12.2026) | offen |
| 02 Empfänger, mit TSOP38238 | läuft (26.12.2026) | offen |
| 03 Sender | läuft (25.12.2026) | offen |
| 04 Lernen und Speichern | läuft (25.12.2026) | offen |
| Hauptprogramm `unimote`, mit KY-022 | lernt und sendet (25.12.2026) | offen, nur simuliert |
| Hauptprogramm `unimote`, mit TSOP38238 | lernt und sendet (26.12.2026) | lernt, speichert und sendet am 9-V-Block (26.12.2026) |
| Hauptprogramm `unimote`, aktuelle Fassung auf der Lochrasterplatine | offen | lernt und sendet am 9-V-Block (27.12.2026) |

Im Sendetest kam der gesendete NEC-Code (Adresse 0x7F00, Kommando 0x0A) am KY-022 genau so wieder an.

Diese Neuerungen der aktuellen Fassung sind einzeln nur in der Simulation geprüft:

- Nach einer erkannten Störung muss dasselbe Signal zweimal kommen, bevor es gespeichert wird.
- Tastendrücke gehen während des Sendens nicht verloren.
- Schnelles Doppeldrücken beim Lernen führt nicht zu dreifachem Senden.
- Der Zeitfehler des IR-Empfängers wird ausgeglichen.

Beim Lernen sollte kein Handy in der Nähe liegen, denn manche Handys senden selbst Infrarot und stören.

Gemessene Reichweite mit der TSAL4400 und dem KY-022 auf dem Mega, bei passendem Winkel. Am Nano und auf der Lochrasterplatine ist sie noch nicht gemessen:

| Vorwiderstand der IR-LED | Reichweite |
| --- | --- |
| 1 × 100 Ω | etwa 2 bis 3 m (25.12.2026) |
| 3 × 100 Ω parallel | höchstens 5 m (26.12.2026) |

Der TSOP38238 als Ersatz für den KY-022 hat im Test 02 ein Sony-Signal (12 Bit, 25 Zeitwerte) samt Wiederholung empfangen. Im Gesamttest mit Hauptprogramm, TSAL4400 und drei 100-Ω-Widerständen klappten Lernen und Senden.

**Bekannt:** Eine der ausprobierten Fernbedienungen wurde mit dem KY-022 nicht erkannt. Mit dem TSOP38238 funktioniert sie. Der Grund ist nicht geklärt.

Einen Nano ohne funktionierenden USB-Anschluss kann man [über einen Mega programmieren](../hardware/breadboard/mega/program_nano_with_mega.md). So kam auch das Hauptprogramm auf den getesteten Nano (26.12.2026).

Speicherbedarf des aktuellen Hauptprogramms:

| Board | Flash | RAM |
| --- | --- | --- |
| Arduino Nano | 6126 Byte (19 %) | 1309 Byte (63 %) |
| Arduino Mega 2560 | rund 6,9 kB (2 %) | 1309 Byte (15 %) |
