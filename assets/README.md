# Pixelgrafik

Die Grafik entsteht in [art.py](art.py) mit Python und Pillow. Ändere dort die
Zeichnungen und in [localization](../localization) die Texte. Mit `make assets`
im Projektstamm exportierst du die folgenden PNGs und JSON-Dateien neu. Der
ROM-Build liest die Zeichenroutinen direkt. Änderungen an den exportierten PNGs
allein erscheinen deshalb nicht im Spiel und werden beim Export überschrieben.

![Figuren und Posen](characters/bugs.png) ![Bürstenmodelle und Winkel](sprites/brushes.png)

| Ordner | Inhalt |
| --- | --- |
| [characters](characters/) | Einzelne Bewegungsphasen und Reaktionen aller Figuren |
| [characters/roles](characters/roles/) | Ein Blatt pro Figur, jeweils sechs Bilder pro Zeile |
| [sprites](sprites/) | Bürste, Zähne, Krümel, Löcher, Werkzeug, Seil, Leiter, Schaum, Symbole und Effekte |
| [backgrounds](backgrounds/) | Mund mit und ohne Zähne, Abendfarben und Menühintergrund |
| [ui/de](ui/de/) und [ui/en](ui/en/) | Köpfe, Hinweisleisten, Buttons, Einstellungen und Sprechblase |
| [fonts](fonts/) | Pixelalphabet mit 5 × 7 Punkten in 6 × 8 großen Feldern, Reihenfolge wie in glyphs.json |
| [palettes](palettes/) | Originalfarben, GBA-Farben für Tag, Abend und Objekte sowie Aufhellungsstufen |

Die [Lore](../docs/lore/) stellt die sechs Scrubblins und die Königskrone vor.
Dort siehst du die Fähigkeiten der Figuren als animierte GIFs.

## Bilder lesen

Alle PNGs sind in Originalgröße. Beim Vergrößern bleiben die Kanten mit
Nächster-Nachbar-Skalierung scharf. [frames.json](sprites/frames.json)
enthält Breite und Höhe eines Einzelbilds, Anzahl und Spaltenzahl der
Spritebögen. Die Zeilen der gemeinsamen Figurenbögen folgen dieser Reihenfolge.

| Zeile | Datei | Rolle |
| --- | --- | --- |
| 1 | [shy](characters/roles/shy.png) | [Angsthase](../docs/lore/angsthase.md) |
| 2 | [sleepy](characters/roles/sleepy.png) | [Schlafmütze](../docs/lore/schlafmuetze.md) |
| 3 | [builder](characters/roles/builder.png) | [Bauarbeiter](../docs/lore/bauarbeiter.md) |
| 4 | [acrobat](characters/roles/acrobat.png) | [Akrobat](../docs/lore/akrobat.md) |
| 5 | [rosa](characters/roles/rosa.png) | [Frechdachs](../docs/lore/rosa.md) |
| 6 | [mampf](characters/roles/mampf.png) | [Mampf](../docs/lore/mampf.md) |

In jedem Rollenblatt zeigt die obere Reihe die sechs Grundposen. Unten folgen
zwei Auswahlreaktionen, zwei Griffposen, Ekel und Seitenansicht. Die Spezialposen
von Rosa und Mampf liegen separat in `sway.png` und `bite.png`.

[teeth.png](sprites/teeth.png) enthält 24 Reihen zu je sieben Feldern à 24 × 32
Pixel. Die Spalten zeigen fest, Lücke und fünf Neigungen. Die Reihen folgen
der Spiellogik, erst oben und dann unten, jeweils vorne, links, rechts.
[brushes.png](sprites/brushes.png) enthält vier Gruppen mit je fünf Winkeln à
96 × 32 Pixel. Auf die normale Bürste folgen die elektrische Bürste,
die Blitzbürste und die zweite Borstenstellung der elektrischen Bürste.
Die Spielbewegungen, Spiegelungen und zeitliche Abfolge stehen in
[game.c](../gba/src/game.c).

## Technik

[pack.py](pack.py) prüft Textlängen, Speicherbedarf und die Übereinstimmung
der sprachunabhängigen Daten. Die ROM enthält nur eine gemeinsame Kopie
der Figuren und Spielgrafiken. Texte werden als fertige Pixelgrafiken abgelegt.
[export.py](export.py) erzeugt die lesbaren Dateien dieses Ordners.
