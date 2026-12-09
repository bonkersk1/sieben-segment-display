# Sieben-Segment-Display

Sieben-Segment-Display für Microsoft Flight Simulator 2020 und Microsoft Flight Simulator 2024.

| Bereich | Einstieg |
| --- | --- |
| [Arduino](firmware/arduino/) | Sketches für eine, zwei oder drei 8-stellige Anzeigen |
| [CUPL und JEDEC](firmware/cupl/) | Digit-Demultiplexer, Segmentdecoder und Programmierdateien für GAL16V8 und GAL22V10 |
| [KiCad und Gerber](hardware/schaltplaene/) | Editierbarer Schaltplan, Leiterplatte, lokale Footprints und Fertigungsdaten |
| [3D-Druck](mechanik/3d-druck/) | Displaydeckel und Rückseite |
| [Archiv](archiv/) | KiCad-Sicherungen, lokale Einstellungen und das originale CUPL-ZIP |

## PC-Anbindung der Displays

Für meine Displays verwende ich [Microsoft-FS2020-To-Arduino von Seahawk240](https://github.com/Seahawk240/Microsoft-FS2020-To-Arduino). Das Windows-Programm verbindet Microsoft Flight Simulator über eine serielle Schnittstelle mit dem Arduino. Das Originalprojekt beschreibt MSFS 2020 und stellt den Download sowie Arduino-Beispiele bereit.
