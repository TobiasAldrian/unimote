# Firmware

Hier liegen die Arduino-Sketches für Unimote.

| Ordner | Inhalt |
| --- | --- |
| `unimote/` | Hauptprogramm `unimote.ino` (folgt) |
| [`tests/test_01_buttons_led/`](tests/test_01_buttons_led/) | Taster und Status-LED |
| [`tests/test_02_receiver/`](tests/test_02_receiver/) | IR-Empfänger KY-022 |
| [`tests/test_03_sender/`](tests/test_03_sender/) | IR-Sender mit Selbstkontrolle über den Empfänger |
| [`tests/test_04_learn_store/`](tests/test_04_learn_store/) | Signal lernen und im EEPROM speichern |

Die Arduino IDE verlangt, dass ein Sketch im gleichnamigen Ordner liegt, zum Beispiel `unimote/unimote.ino`. Ab Test 02 wird die Bibliothek IRremote 4.7.1 gebraucht, sie lässt sich über den Library Manager installieren.

## Teststand

Getestet auf echter Hardware:

| Test | Arduino Mega 2560 | Arduino Nano |
| --- | --- | --- |
| 01 Taster und LED | läuft (25.12.2026) | offen |
| 02 Empfänger | läuft (25.12.2026) | offen |
| 03 Sender | offen | offen |
| 04 Lernen und Speichern | läuft (25.12.2026) | offen |
