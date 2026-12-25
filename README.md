# Unimote

Unimote ist eine selbstgebaute IR-Lernfernbedienung mit Arduino Nano. Sie soll den Code einer beliebigen kompatiblen Infrarot-Fernbedienung lernen, dauerhaft speichern und auf Knopfdruck wieder senden.

> **Status: in Entwicklung.** Der Prototyp entsteht gerade am Breadboard. Es gibt noch keine getestete Firmware und keinen fertigen Schaltplan.

## Geplante Funktionen

- Einen IR-Code als RAW-Daten lernen, also ohne sich auf ein bestimmtes Protokoll festzulegen
- Den Code im EEPROM speichern, damit er auch nach dem Ausschalten erhalten bleibt
- Den gespeicherten Code per Taster senden
- Ohne PC mit einem 9-V-Block laufen

Unimote speichert immer genau einen Code. Ein neu gelernter Code ersetzt den alten.

### Geplante Bedienung

| Aktion | Verhalten |
| --- | --- |
| Learn-Taster drücken | Unimote wartet auf ein IR-Signal und speichert es |
| Send-Taster drücken | Unimote sendet den gespeicherten Code |
| LED blinkt 3-mal kurz | Der Code wurde gelernt |
| LED blinkt 10-mal schnell | Fehler, zum Beispiel kein Signal oder Signal zu lang |

## Hardware

| Bauteil | Aufgabe |
| --- | --- |
| Arduino Nano (ATmega328P) | Steuerung und Speicher (1024 Byte EEPROM) |
| KY-022 | IR-Empfänger |
| KY-005 | IR-Sender |
| 2 Taster | Learn und Send |
| Grüne LED | Statusanzeige |
| 9-V-Block mit Schalter | Stromversorgung |

Die Pinbelegung und der Anschlussplan folgen, sobald der Aufbau am Breadboard geprüft ist.

## Software

- [Arduino IDE](https://www.arduino.cc/en/software)
- [Arduino-IRremote](https://github.com/Arduino-IRremote/Arduino-IRremote), Version 4.7.1

## Projektstruktur

| Ordner | Inhalt |
| --- | --- |
| [`firmware/`](firmware/) | Arduino-Sketches: das Hauptprogramm und einzelne Testprogramme |
| [`hardware/`](hardware/) | Anschlusspläne für Breadboard und Lochrasterplatine |
| [`enclosure/`](enclosure/) | 3D-gedrucktes Gehäuse |
| [`docs/`](docs/) | Anleitung und Fotos |

## Fahrplan

- [ ] Prototyp am Breadboard
- [ ] Kompakter Aufbau auf Lochrasterplatine
- [ ] 3D-gedrucktes Gehäuse
- [ ] Anleitung, Schaltplan und Fotos

## Lizenz

Unimote steht unter der [MIT-Lizenz](LICENSE). Du darfst das Projekt nutzen, nachbauen, verändern und weitergeben, solange der Urheberhinweis und der Lizenztext dabei bleiben. Es gibt keine Gewährleistung.

Die Bibliothek Arduino-IRremote ist nicht Teil dieses Repositorys und hat eine eigene Lizenz.

© 2026 Tobias Aldrian
