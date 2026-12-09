# CUPL und JEDEC

Die Ordner enthalten CUPL-Quelltext und die vorhandenen zugehörigen Ausgaben der Werkzeuge. JEDEC-Dateien sind an ihrer Endung `.jed` erkennbar.

| Entwurf | Inhalt |
| --- | --- |
| [3zu8_DEMUX](gal16v8-digit-demux/) | GAL16V8 für die Auswahl einer von acht Stellen |
| [SevenSeg_CC](gal22v10-sevenseg-cc/) | GAL22V10-Segmentdecoder für gemeinsame Kathode |
| [7NEUDEKODE](gal22v10-7neudekode/) | GAL22V10-Variante mit BCD an Pins 2–5 und Segment A an Pin 23 |
| [DEKODERVLT](gal22v10-dekodervlt/) | GAL22V10-Variante mit BCD an Pins 1–4 und Segment A an Pin 14 |
| [7SEGALT](gal22v10-7segalt/) | Ältere GAL22V10-Variante mit `.PLD` und `.mx` |
| [7 TEST](gal22v10-sevenseg-test/) | GAL22V10-Teststand `SEVENSEG` |
| [Weitere Programmierdateien](programmierdateien/) | `BCD_7SEG_FINAL.jed` und `SEVENSEG_TEST.jed` ohne eindeutig zugeordneten Quellstand |
| [Referenz](referenz/) | BCD-, Modus- und Multiplex-Tabelle sowie Decodiermuster |

`7NEUDEKODE.PLD` und `DEKODERVLT.PLD` verwenden intern denselben Namen `BCD_7SEG_FINAL` bei unterschiedlicher Pinbelegung. Die hochgeladene JEDEC-Datei dieses Namens liegt separat. Beim Programmieren den Baustein und die Pinbelegung mit der eigenen Platine abgleichen.
