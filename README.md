# Scrubblins

**Ein Zahnputz-Timer für Kinder im Grundschulalter, spielbar im GBA-Emulator.**

Mampf jagt Krümeln hinterher, der Bauarbeiter stellt Absperrungen auf und
Rosa wackelt am Zahn. Beim Putzen werden die Zähne heller und die Scrubblins
immer blasser. Für jeden fertigen Bereich gibt es einen Stern.

![Scrubblins im Emulator mit Bereichswahl und Wechsel von der Kaufläche zur Vorderseite](docs/animations/scrubblins-de.gif)

[Spielanleitung](gba/README.md) · [Spielmechaniken](docs/mechanics/) · [Die Scrubblins](docs/lore/) · [Grafiken](assets/README.md) · [Roadmap](ROADMAP.md)

## Eine Runde spielen

Öffne **Scrubblins.gba** in [mGBA](https://mgba.io/) bei **100 % Geschwindigkeit**.
Der Timer folgt der emulierten Zeit. Schnellvorlauf verkürzt die Runde.

| Taste | Funktion |
| --- | --- |
| **L** oder **R** | Auf dem Titelbild oder in den Einstellungen zwischen Deutsch und Englisch wechseln |
| **SELECT** | Einstellungen und Zahnplan öffnen |
| **Steuerkreuz** | Tageszeit, genaschte Menge, Zahnbürste und Bereich wählen |
| **A** | Auswahl bestätigen oder den Countdown vorzeitig beenden |
| **START** | Starten, Pausenmenü öffnen oder fortsetzen |
| **B** | Zurückgehen oder nach dem letzten Stern einen Bereich erneut öffnen |

Nach der Naschfrage wählst du die Zahnbürste. **Elektrisch** fährt achtmal,
**Normal** zwölfmal und **Blitz** 18-mal durch jeden Bereich. Die Putzzeit
bleibt für alle drei gleich.

![Die drei Bürsten im Auswahlmenü](docs/screenshots/brushes-de.png)

Mit **START** öffnest du beim Auswählen oder Putzen das Pausenmenü.
**Erneut putzen** gibt einen Stern zurück und öffnet den gewählten Bereich.
**Hauptmenü** beendet die Runde nach einer Bestätigung.

Bei den Backenzähnen putzt die Bürste zuerst die Kauflächen und dann die Vorderseiten. Bei den Schneidezähnen
bleibt sie auf der Vorderseite. Über Zahnlücken hebt sie ab, über wackelnde
Zähne fährt sie besonders sanft.

Unter **SELECT → Zonen** kannst du selbst wählen, von links nach rechts
putzen oder die Reihenfolge auslosen lassen. Die Automatik zeigt vor jedem
Bereich drei Sekunden lang den blauen Bogen. Bei sechs Bereichen dauert die
reine Putzzeit ab Werk 2:30, 2:42 oder 3:00 Minuten. Die Tageszeit ändert die
Hintergrundfarben. Alle Einstellungen bleiben bis zum Neustart erhalten.

## Aus dem Quellcode bauen

Mit GNU Make, Python 3, Pillow und Zig 0.13.0 im Suchpfad reicht `make`.
Alternativ in einer Python-Umgebung im Projektstamm ausführen

```sh
python3 -m pip install ziglang==0.13.0 Pillow
make ZIG="python3 -m ziglang"
```

Die fertige ROM liegt unter `gba/Scrubblins.gba`.

| Befehl | Ergebnis |
| --- | --- |
| `make assets` | PNGs, Schrift und Farbdaten neu exportieren |
| `make check-motion` | Bewegungen, Putzzeit und Zonenauswahl mit einem C-Compiler testen |
| `make check` | Sprachwechsel und vier Spieldurchläufe mit libmgba prüfen |
| `make preview` | Neue GIFs und Screenshots für beide Sprachen aufnehmen |

Für die letzten beiden Befehle brauchst du die Entwicklungsdateien von
libmgba. Getestet mit libmgba 0.10.5 unter Linux. Der GIF-Export verwendet
einen 32-Bit-Bildpuffer. Die Vorschau kürzt eine Putzphase ab.

## Im Repository

- [gba/](gba/) enthält den C-Code, den GBA-Startcode, die Build-Werkzeuge und Tests.
- [assets/](assets/) enthält die Grafikquellen und die exportierten Spritebögen.
- [localization/](localization/) enthält die deutschen und englischen Spieltexte.
- [docs/](docs/) enthält die [Spielmechaniken](docs/mechanics/), die [Lore mit GIFs](docs/lore/) und die Emulatoraufnahmen.
- [ROADMAP.md](ROADMAP.md) trennt die fertigen Funktionen von den Vorschlägen für spätere Versionen.

Die Tags `v1` bis `v11` rekonstruieren die früheren Ausgaben von **Zahnputzzeit**
aus den archivierten Quellcode-ZIPs. Die Commit-Daten zeigen den Importzeitpunkt.
Ab `v12` heißt das Projekt **Scrubblins**.

Das Spiel begleitet das Putzen ohne Kamera und erkennt keine Putzbewegungen.
Die Nasch-Zuschläge sind eine Spielregel. Echte Löcher lassen sich nicht wegputzen.

## Lizenz und Beiträge

Für den projekteigenen Code, die Grafiken, Animationen, Spieltexte und
Dokumentation gilt die [PolyForm Noncommercial License 1.0.0](LICENSE).
Sie erlaubt unter anderem, Scrubblins für nichtkommerzielle Zwecke zu
nutzen, zu verändern und weiterzugeben. Die genauen Erlaubnisse, auch für
bestimmte Einrichtungen, stehen im [Lizenztext](LICENSE). Rechte Dritter
bleiben unberührt.

Lege bei einer Weitergabe die Lizenz oder den
[offiziellen Lizenzlink](https://polyformproject.org/licenses/noncommercial/1.0.0)
und etwaige vorgeschriebene Hinweise bei. Das gilt auch für eine einzelne ROM.

Für Beiträge zum offiziellen Projekt gibt es eine separate
[Beitragsvereinbarung](CLA.md). Sie erlaubt der Projektleitung, eingereichte
Beiträge auch in kommerziellen Scrubblins-Produkten zu verwenden.
Die Beitragenden behalten ihr Urheberrecht. Wie du deine Zustimmung
dokumentierst, steht in [CONTRIBUTING.md](CONTRIBUTING.md).
