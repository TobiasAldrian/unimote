# Unimote

Unimote ist eine selbstgebaute IR-Lernfernbedienung mit Arduino Nano. Sie lernt den Code einer kompatiblen Infrarot-Fernbedienung, speichert ihn dauerhaft und sendet ihn auf Knopfdruck wieder.

> **Status: Unimote läuft auf der Lochrasterplatine.** Mit Arduino Nano und 9-V-Block lernt das Gerät echte Fernbedienungen und sendet ihre Codes. Die Reichweite auf der Platine ist noch nicht gemessen, am Breadboard mit einem Arduino Mega waren es höchstens 5 m. Als Nächstes folgt das Gehäuse. Einzelheiten stehen im [Teststand](firmware/README.md#teststand).

## Funktionen

- Einen IR-Code als RAW-Daten lernen, also ohne sich auf ein bestimmtes Protokoll festzulegen
- Den Code im EEPROM speichern, damit er auch nach dem Ausschalten erhalten bleibt
- Den gespeicherten Code per Taster senden
- Ohne PC mit einem 9-V-Block laufen

Unimote speichert immer genau einen Code. Ein neu gelernter Code ersetzt den alten.

### Bedienung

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
| TSOP38238 | IR-Empfänger |
| IR-LED TSAL4400 (3 mm, 940 nm) mit Transistor 2N2222A | IR-Sender |
| 2 Taster | Learn und Send |
| Grüne LED | Statusanzeige |
| 9-V-Block | Stromversorgung |

Der [Anschlussplan](hardware/breadboard/wiring_plan.md) zeigt Pinbelegung und Verdrahtung am Breadboard, die [Teileliste](hardware/parts_list.md) alle Bauteile. Der [Lochrasterplan](hardware/perfboard/perfboard_plan.md) beschreibt den kompakten Aufbau. Dieselbe Schaltung läuft auch mit einem Arduino Mega, dafür gibt es einen [eigenen Anschlussplan](hardware/breadboard/mega/wiring_plan_mega.md).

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

- [x] Prototyp am Breadboard
- [x] Kompakter Aufbau auf Lochrasterplatine
- [ ] 3D-gedrucktes Gehäuse
- [ ] Anleitung, Schaltplan und Fotos

## Lizenz

Unimote steht unter der [MIT-Lizenz](LICENSE). Du darfst das Projekt nutzen, nachbauen, verändern und weitergeben, solange der Urheberhinweis und der Lizenztext dabei bleiben. Es gibt keine Gewährleistung.

Die Bibliothek Arduino-IRremote ist nicht Teil dieses Repositorys und hat eine eigene Lizenz.

© 2026 Tobias Aldrian
