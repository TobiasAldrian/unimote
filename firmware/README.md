# Firmware

Hier liegen die Arduino-Sketches für Unimote.

| Ordner | Inhalt |
| --- | --- |
| [`unimote/`](unimote/) | Hauptprogramm: lernen, speichern und senden |
| [`tests/test_01_buttons_led/`](tests/test_01_buttons_led/) | Taster und Status-LED |
| [`tests/test_02_receiver/`](tests/test_02_receiver/) | IR-Empfänger KY-022 |
| [`tests/test_03_sender/`](tests/test_03_sender/) | IR-Sender mit Selbstkontrolle über den Empfänger |
| [`tests/test_04_learn_store/`](tests/test_04_learn_store/) | Signal lernen und im EEPROM speichern |

Die Arduino IDE verlangt, dass ein Sketch im gleichnamigen Ordner liegt, zum Beispiel `unimote/unimote.ino`. Das Hauptprogramm und die Tests ab 02 brauchen die Bibliothek IRremote 4.7.1. Sie lässt sich über den Library Manager installieren.

## Teststand

Getestet auf echter Hardware:

| Programm | Arduino Mega 2560 | Arduino Nano |
| --- | --- | --- |
| 01 Taster und LED | läuft (25.12.2026) | offen |
| 02 Empfänger | läuft (25.12.2026) | offen |
| 03 Sender | läuft (25.12.2026) | offen |
| 04 Lernen und Speichern | läuft (25.12.2026) | offen |
| Hauptprogramm `unimote`, erste Fassung | lernt und sendet (25.12.2026) | offen, nur simuliert |
| Hauptprogramm `unimote`, mit Schutz gegen Störsignale (aktuell) | offen, nur simuliert | offen, nur simuliert |

Im Sendetest kam der gesendete NEC-Code (Adresse 0x7F00, Kommando 0x0A) am KY-022 genau so wieder an.

Die Reichweite lag bei etwa 2 bis 3 m, mit einem 100-Ω-Widerstand und passendem Winkel.

**Bekanntes Problem:** Eine der ausprobierten Fernbedienungen wird nicht erkannt. Der Grund ist noch offen.

Das aktuelle Hauptprogramm kompiliert für beide Boards:

| Board | Flash | RAM |
| --- | --- | --- |
| Arduino Nano | 5492 Byte | 1315 Byte |
| Arduino Mega 2560 | 6304 Byte | 1315 Byte |
