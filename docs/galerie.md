# Bildergalerie

## Cockpit und Werkbank

### Drei Anzeigen unter dem Simulatorbild

![Drei leuchtende LED-Anzeigen unter einem Bildschirm mit Fluginstrumenten](bilder/dreifachanzeige-im-cockpit.webp)

Jedes Modul hat seinen eigenen Zahlenwert. Auf dem rechten Display bleibt auch bei einem negativen Wert Platz für das Minuszeichen. Die Anzeigeeinheiten sind als einzelne Gehäuse nebeneinander angeordnet.

### Zwei Module im Testaufbau

![Zwei achtstellige Displays in grauen Gehäusen mit angeschlossenen Leitungen](bilder/zwei-displays-auf-dem-testplatz.webp)

Auf der Werkbank laufen zwei Module nebeneinander. An den Unterkanten der Gehäuse treten die Anschlussleitungen aus. Die Ziffern leuchten hinter einem durchgehenden Sichtfenster.

## Leiterplatte

### Vom KiCad-Layout zur bestückten Platine

![KiCad-3D-Ansicht der achtstelligen Displayplatine](bilder/kicad-rendering-displayplatine.webp)

In der KiCad-Ansicht sind die beiden vierstelligen LED-Blöcke, die Footprints für die Digit-Treiber, die beiden GALs und die Stiftleisten zu sehen.

![Bestückte Platine mit zwei LED-Blöcken, Transistoren und zwei gesockelten GAL-Bausteinen](bilder/bestueckte-displayplatine.webp)

Auf der bestückten Platine sitzen die beiden GALs in DIP-Sockeln. Die Reihe aus acht Transistoren unter den LED-Blöcken schaltet die einzelnen Stellen. [Zum Schaltplan und den Fertigungsdaten](../hardware/schaltplaene/)

## Gehäusekonstruktion

### Front mit Sichtfenster

![CAD-Modell des Displaydeckels mit langem rechteckigem Sichtfenster](bilder/cad-displaydeckel.png)

Das Sichtfenster legt alle acht Stellen frei. Die Aussparung an der Unterkante lässt Platz für die Anschlussleitungen. [Displaydeckel als 3MF](../mechanik/3d-druck/Display%20Deckel.3mf)

### Rückseite mit Montageöffnungen

![CAD-Modell der Displayrückseite mit zwei schlüssellochförmigen Montageöffnungen](bilder/cad-displayrueckseite.png)

Die Rückseite hat zwei Schlüssellochöffnungen zum Einhängen an Schrauben. Der umlaufende Rand folgt der Kontur des Deckels. [Displayrückseite als 3MF](../mechanik/3d-druck/Display%20R%C3%BCckseite.3mf)
