# Arduino-Sketches

| Anzeigen | Board | Sketch-Ordner |
| --- | --- | --- |
| 1 × 8 Stellen | Arduino Uno | [7_seg_simconnect_flimmerfrei_8digitMUX](7_seg_simconnect_flimmerfrei_8digitMUX/) |
| 2 × 8 Stellen | Arduino Mega 2560 | [2x8digit_doublebuffer_v2](2x8digit_doublebuffer_v2/) |
| 3 × 8 Stellen | Arduino Mega 2560 | [3x8_displays_arduino_mega_v2](3x8_displays_arduino_mega_v2/) |

In der Arduino-IDE die gleichnamige `.ino` im gewünschten Ordner öffnen. Die Pinbelegung steht im jeweiligen Sketch, die Logikbausteine unter [CUPL und JEDEC](../cupl/).

## Serielle Werte

Alle drei Sketches empfangen mit **115.200 Baud**. Als Testwert lässt sich beispielsweise `@10/0=-1892$` senden. Das Dollarzeichen beendet den Datensatz; der Teil hinter dem Gleichheitszeichen ist der Zahlenwert. Die Sketches runden ihn auf eine ganze Zahl. Bei den Mehrfachanzeigen bestimmt die numerische ID, in welcher Reihenfolge die empfangenen Werte auf den Displays erscheinen.
