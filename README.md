# Unimote

Unimote ist eine selbstgebaute IR-Lernfernbedienung mit Arduino Nano. Sie soll den Code einer beliebigen kompatiblen Infrarot-Fernbedienung lernen, dauerhaft speichern und auf Knopfdruck wieder senden.

> **Status: in Entwicklung.** Der Prototyp entsteht gerade am Breadboard. Auf einem echten Arduino Mega ist der Gesamttest bestanden: Unimote lernt echte Fernbedienungen und sendet ihre Codes, mit höchstens 5 m Reichweite. Der Schutz gegen Störsignale ist simuliert, auf echter Hardware aber noch nicht bestätigt. Auf einen Arduino Nano ließ sich das Hauptprogramm laden, Lernen und Senden sind dort noch nicht getestet. Einzelheiten stehen im [Teststand](firmware/README.md#teststand).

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
| TSOP38238 | IR-Empfänger |
| IR-LED TSAL4400 (3 mm, 940 nm) mit Transistor 2N2222A | IR-Sender |
| 2 Taster | Learn und Send |
| Grüne LED | Statusanzeige |
| 9-V-Block mit Schalter | Stromversorgung |

Der [Anschlussplan](hardware/breadboard/wiring_plan.md) zeigt Pinbelegung und Verdrahtung am Breadboard, die [Teileliste](hardware/parts_list.md) alle Bauteile. Mit einem Nano ist der Aufbau noch nicht getestet, er kann sich also noch ändern.

Getestet ist dieselbe Schaltung bisher mit einem Arduino Mega, dafür gibt es einen [eigenen Anschlussplan](hardware/breadboard/mega/wiring_plan_mega.md). Für das fertige Gerät ist ein Nano geplant, weil der Mega zu groß ist.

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
