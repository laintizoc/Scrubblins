# Zahnputzzeit

Öffne **Zahnputzzeit.gba** in einem Game-Boy-Advance-Emulator wie mGBA.
Stelle die Geschwindigkeit auf 100 % und schalte den Schnellvorlauf aus.
Der Timer folgt der emulierten Zeit.

Drücke die **START**-Taste des emulierten GBA. Die Bürste beginnt vorne oben.
Mit derselben Taste kannst du die Uhr anhalten, weitermachen und nach dem
Schlussbild eine neue Runde beginnen. Alle anderen GBA-Tasten sind ohne Funktion.

## So läuft die Runde

Die gelben Zähne zeigen dir, wo du gerade dran bist. Folge der Bürste.
Alle fünf Sekunden verschwindet ein Zahnmännchen im Schaum. Für jeden
fertigen Bereich gibt es einen Stern.

| Restzeit am Anfang | Bereich |
| --- | --- |
| 2:00 | Oben vorne |
| 1:40 | Oben Mitte |
| 1:20 | Oben hinten |
| 1:00 | Unten vorne |
| 0:40 | Unten Mitte |
| 0:20 | Unten hinten |

Vorne sind die vier mittleren Zähne. In der Mitte kommen links und rechts
je zwei Zähne daneben dran. Hinten folgen die vier äußeren Backenzähne.
Nach zwei Minuten gibt es Konfetti und zwei lächelnde Schneidezähne.
Das Spiel läuft zeitgesteuert und erkennt keine Putzbewegungen.

## Selbst bauen

Getestet unter Linux mit GNU Make, Zig 0.13.0, Python 3 und Pillow.
Mit Zig im Suchpfad genügt `make`. Alternativ in einer Python-Umgebung ausführen

```sh
python3 -m pip install ziglang==0.13.0 Pillow
make ZIG="python3 -m ziglang"
```

Die Datei `game.c` steuert die Animation, den Timer und die kurzen Pieptöne.
Die Konstante `TOOTH` legt die Dauer pro Zahn fest. `art.py` zeichnet die
Grafiken und erzeugt die Paletten, Hintergrundkacheln und Sprites.
`startup.s`, `gba.ld` und `header.py` bilden den Startcode, das Speicherlayout
und den ROM-Header. Der Build braucht keine Grafikdateien und kein externes BIOS.

## Emulatortest

Mit einem C-Compiler und den Entwicklungsdateien von libmgba 0.10.5
startet `make check` einen vollständigen Durchlauf ohne grafische Oberfläche.
Der Test prüft START, gehaltene und andere Tasten, Pause, Fortsetzen,
die sechs Bereichswechsel, Figuren und Sterne sowie einen erneuten Start.
