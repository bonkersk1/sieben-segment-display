# Schaltplan und Leiterplatte

Das [KiCad-Projekt für die 8-stellige Anzeige](8-digit/) enthält die Projektdatei, den Schaltplan, das Platinenlayout und die lokalen Footprints. In KiCad 9 die [Projektdatei](8-digit/7%20segment%208digit.kicad_pro) öffnen.

- Die beiden lokalen Steckverbinder-Footprints liegen unter [Library.pretty](8-digit/Library.pretty/).
- Der TO‑92‑Footprint verweist auf die [Digi-Key-KiCad-Bibliothek](https://github.com/Digi-Key/digikey-kicad-library). Für den Zugriff auf diese Bibliothek in KiCad unter **Einstellungen → Pfade konfigurieren** die Variable `DIGIKEY_KICAD_LIBRARY` auf deren lokalen Stammordner setzen.
- Gerber-, Bohr- und Fertigungsdaten einschließlich `Gerber.zip` liegen zusammen unter [Gerber](8-digit/Gerber/).
- [KiCad-Sicherungen](../../archiv/kicad-backups/) und [lokale KiCad-Dateien](../../archiv/kicad-lokal/) sind im Archiv abgelegt.

## Platinenaufbau

Zwei vierstellige LED-Blöcke mit gemeinsamer Kathode bilden das achtstellige Modul. Der GAL22V10 steuert die Segmente an, der GAL16V8 dekodiert die Stellenadresse. Die Transistoren schalten die acht Stellen nacheinander. [KiCad-Ansicht und bestückte Platine](../../docs/galerie.md#leiterplatte)
