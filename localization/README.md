# Übersetzungen

[Deutsch](de.json) ist die Startsprache. [English](en.json) ist in derselben
ROM enthalten. **L** oder **R** wechselt auf dem Titelbild und in den
Einstellungen die Sprache. Die Beschriftung neben den Tasten nennt die
Zielsprache. Ein Neustart setzt die Sprache wie alle anderen Einstellungen zurück.

1. Bearbeite die UTF-8-Dateien mit denselben Schlüsseln in beiden Sprachen.
   Die Schrift verwendet Großbuchstaben. Die GBA-Tasten A, B, L, R, START
   und SELECT sowie die Symbole für Schlaf und Alarm bleiben unverändert.
2. Behalte die Reihenfolge der Listen bei. Bei `areas` steht jeweils vorne,
   links, rechts, zuerst im Oberkiefer. Bei `modes` ist die Reihenfolge
   manuell, von links nach rechts, zufällig. Bei `brush_names` und `speeds`
   stehen Normal, Elektrisch und Blitz in dieser Reihenfolge. `pause_items`
   enthält Weiter, Erneut putzen und Hauptmenü.
3. Beachte die Zeichen- und Listenlängen in [pack.py](../assets/pack.py).
   Weitere Glyphen lassen sich in [art.py](../assets/art.py) ergänzen.
4. Führe im Projektstamm `make assets`, `make` und `make check` aus.
   Prüfe die Beschriftung auf der 240 × 160 Pixel großen Anzeige.
   Mit `make preview` aktualisierst du auch die GIFs.

Für eine dritte Sprache brauchen der Umschalter in `game.c`, die Zielsprachenanzeige,
die Sprachliste in `pack.py` und die Tests eine Erweiterung.
