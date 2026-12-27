# Zahnputzzeit

Öffne **Zahnputzzeit.gba** in einem Game-Boy-Advance-Emulator wie mGBA.
Stelle die Geschwindigkeit auf 100 % und schalte den Schnellvorlauf aus.
Der Timer folgt der emulierten Zeit.

## So spielst du

1. Drücke **START**, um zur Auswahl zu kommen.
2. Zeige mit dem **Steuerkreuz** auf den Bereich, den du putzen möchtest.
   Mit hoch und runter wechselst du den Kiefer, mit links und rechts die
   Zahnreihe. Der gelbe Pfeil und die leuchtenden Zähne zeigen deine Wahl.
3. Drücke **A**. Jetzt hast du **25 Sekunden** für diesen Bereich.
   Mit **START** kannst du pausieren und weitermachen.
4. Nach dem Signal bekommst du einen Stern. Wähle den nächsten Bereich und
   drücke wieder **A**. Während du auswählst, steht die Uhr.
5. Mit sechs Sternen hast du es geschafft! Drücke **START** für eine neue Runde.

## Wo möchtest du anfangen?

| Links | Vorne | Rechts |
| --- | --- | --- |
| Oben links | Oben vorne | Oben rechts |
| Unten links | Unten vorne | Unten rechts |

Wie im Spiegel ist deine linke Seite auf dem Bildschirm links.
Vorne sind die vier Schneidezähne. Zu jeder Seite gehören die vier Zähne
daneben bis ganz nach hinten. Die Auswahl überspringt fertige Bereiche.

Die Bürste fährt zwölfmal über alle vier Zähne im gewählten Bereich.
Auch die freien Zähne bekommen Schaum ab. Aus den kleinen Löchern schauen
zwei oder drei Zahnmännchen. Bei jedem Durchgang zählt das Spiel mit,
wie oft die Bürste sie erwischt. Sie verlieren ihr Grinsen, werden wütend
und schließlich schwindelig. Dann verschwinden sie nacheinander im Schaum.

Die sechs Abschnitte ergeben zusammen **2 Minuten und 30 Sekunden Putzzeit**.
Die Zeit zum Auswählen und alle Pausen kommen zusätzlich dazu.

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
Der Test wählt die sechs Bereiche in einer eigenen Reihenfolge und prüft
Markierung, Countdown, Pausen, gehaltene Tasten, zwölf vollständige
Bürstenbewegungen, Gesichtsausdrücke, Löcher, Sterne und neue Runden.
