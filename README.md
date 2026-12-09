# Sieben-Segment-Display fürs Flugsimulator-Cockpit

Für mein Cockpit zeige ich Werte aus Microsoft Flight Simulator auf roten LED-Anzeigen neben dem Monitor an. Jedes Modul hat acht Stellen. Mit den Sketches in diesem Repo lässt sich eine einzelne Anzeige am Arduino Uno betreiben. Ein Arduino Mega 2560 steuert je nach Sketch zwei oder drei Anzeigen.

![Drei rote Sieben-Segment-Anzeigen unter dem Flugsimulator-Monitor](docs/bilder/dreifachanzeige-im-cockpit.webp)

*Drei achtstellige Module im Cockpitaufbau. Rechts zeigt das Display einen negativen Wert.*

## Vom Simulator zur Anzeige

Auf dem Windows-PC verwende ich [Microsoft-FS2020-To-Arduino von Seahawk240](https://github.com/Seahawk240/Microsoft-FS2020-To-Arduino). Das Programm überträgt die Simulatorwerte seriell. Der Arduino empfängt sie mit **115.200 Baud**, rundet sie für die Anzeige auf ganze Zahlen und steuert den Multiplex-Takt.

Auf der Displayplatine übernimmt der **GAL22V10** die Segmentdekodierung. Ein **GAL16V8** wählt aus den drei Adressbits eine der acht Stellen aus. Zwei vierstellige LED-Blöcke bilden zusammen die Anzeige. Die Platine passt in ein zweiteiliges 3D-Druckgehäuse mit Sichtfenster für die Ziffern.

## Projektdateien

| Bereich | Einstieg |
| --- | --- |
| [Bildergalerie](docs/galerie.md) | Cockpitbetrieb, Werkbank, bestückte Platine und Gehäusekonstruktion |
| [Arduino](firmware/arduino/) | Sketches für eine, zwei oder drei Anzeigen |
| [CUPL und JEDEC](firmware/cupl/) | Digit-Demultiplexer, Segmentdecoder und Programmierdateien für GAL16V8 und GAL22V10 |
| [KiCad und Gerber](hardware/schaltplaene/) | Editierbarer Schaltplan, Leiterplatte, lokale Footprints und Fertigungsdaten |
| [3D-Druck](mechanik/3d-druck/) | Displaydeckel und Rückseite |
| [Archiv](archiv/) | KiCad-Sicherungen und lokale Einstellungen |

Das Displayprojekt ist für Microsoft Flight Simulator 2020 und 2024 gedacht. Download und Arduino-Beispiele zur PC-Anbindung stehen im verlinkten Originalprojekt, das MSFS 2020 beschreibt.

Feel free to modify this project or make it better, as long as you follow the license terms that apply to the files you use.
