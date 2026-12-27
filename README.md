# Zahnputzzeit

Öffne **Zahnputzzeit.gba** in einem Game-Boy-Advance-Emulator wie mGBA.
Stelle die Geschwindigkeit auf 100 % und schalte den Schnellvorlauf aus.
Der Timer folgt der emulierten Zeit.

Drücke die **START**-Taste des emulierten GBA. Die Bürste beginnt vorne oben.
Mit derselben Taste kannst du die Uhr anhalten, weitermachen und nach dem
Schlussbild eine neue Runde beginnen. Alle anderen GBA-Tasten sind ohne Funktion.

## So läuft die Runde

Die gelben Zähne zeigen dir, wo du gerade dran bist. Folge der Bürste.
In jedem der sechs Bereiche schauen zwei oder drei Zahnmännchen aus
kleinen Löchern. Die Bürste putzt auch die freien Zähne. Nach 25 Sekunden
bekommst du einen Stern und der nächste Bereich leuchtet auf.

| Restzeit am Anfang | Bereich |
| --- | --- |
| 2:30 | Oben vorne |
| 2:05 | Oben links |
| 1:40 | Oben rechts |
| 1:15 | Unten vorne |
| 0:50 | Unten links |
| 0:25 | Unten rechts |

Vorne sind die vier Schneidezähne. Dann putzt du die vier Zähne links
und danach die vier Zähne rechts, jeweils von vorne nach hinten.
Wie im Spiegel ist deine linke Seite auf dem Bildschirm links.
Die Bürste zeigt dir zuerst die drei Bereiche oben und danach die drei unten.
Nach zweieinhalb Minuten gibt es Konfetti und zwei lächelnde Schneidezähne.

Beim Start einer Runde werden die Plätze neu ausgelost. In jedem Bereich
ändert sich mindestens ein Platz gegenüber der vorherigen Runde. Wenn ein
Zahn wieder besetzt ist, zieht dort ein anderes Zahnmännchen ein.
Eine Pause behält die Verteilung bei. Das Spiel speichert keine Daten.
Nach einem Neustart des Emulators fließt der Zeitpunkt des Tastendrucks
in die Auslosung ein.

Das Spiel läuft zeitgesteuert und erkennt keine Putzbewegungen.
Die Löcher verschwinden im Spiel mit den Zahnmännchen. Echte Löcher im
Zahn lassen sich nicht wegputzen und gehören in die Zahnarztpraxis.

## Selbst bauen

Getestet unter Linux mit GNU Make, Zig 0.13.0, Python 3 und Pillow.
Mit Zig im Suchpfad genügt `make`. Alternativ in einer Python-Umgebung ausführen

```sh
python3 -m pip install ziglang==0.13.0 Pillow
make ZIG="python3 -m ziglang"
```

Die Datei `game.c` steuert die Animation, den Timer und die kurzen Pieptöne.
Die Konstante `AREA` legt die Dauer pro Bereich fest. `art.py` zeichnet die
Grafiken und erzeugt die Paletten, Hintergrundkacheln und Sprites.
`startup.s`, `gba.ld` und `header.py` bilden den Startcode, das Speicherlayout
und den ROM-Header. Der Build braucht keine Grafikdateien und kein externes BIOS.

## Emulatortest

Mit einem C-Compiler und den Entwicklungsdateien von libmgba 0.10.5
startet `make check` einen vollständigen Durchlauf ohne grafische Oberfläche.
Der Test prüft START, gehaltene und andere Tasten, Pause, Fortsetzen,
die Putzreihenfolge und Markierung der sechs Bereiche, die Verteilung der Figuren und Löcher, die Sterne
sowie neue Runden und einen Neustart des Emulators.
