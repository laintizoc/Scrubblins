# Zahnputzzeit 6

Öffne **Zahnputzzeit-6.gba** in einem Game-Boy-Advance-Emulator wie mGBA.
Stelle die Geschwindigkeit auf 100 % und schalte den Schnellvorlauf aus.
Der Timer folgt der emulierten Zeit. Das Spiel legt keine Spielstände an.

## So spielst du

1. Drücke **START**. Wähle mit **links oder rechts** morgens oder abends
   und drücke **A**.
2. Wie viel hast du heute genascht? Wähle nichts, wenig oder viel.
   Die Sanduhr zeigt die gesamte Putzzeit. Unten siehst du, wie viele
   Zahnmännchen mitspielen. Drücke **A**.
3. Wähle mit dem **Steuerkreuz** deine erste Stelle. Hoch und runter wechseln
   den Kiefer, links und rechts wechseln zwischen links, vorne und rechts.
   Der gelbe Pfeil und die leuchtenden Zähne zeigen deine Wahl.
   Vor dem ersten Putzen kommst du mit **B** zurück zur Startauswahl.
4. Drücke **A** und putze mit der Bürste auf dem Bildschirm mit.
   **START** pausiert den Countdown und setzt ihn wieder fort.
5. Für jeden fertigen Bereich bekommst du einen Stern. Wähle den nächsten
   Bereich und drücke wieder **A**. Geputzte Bereiche werden übersprungen.
   Mit sechs Sternen hast du es geschafft! **START** öffnet eine neue Runde.

## Wie lange dauert eine Runde?

| Heute genascht | Morgens | Abends |
| --- | --- | --- |
| Nichts | 6 Zahnmännchen · 2:30 min | 7 Zahnmännchen · 2:36 min |
| Wenig | 8 Zahnmännchen · 2:42 min | 9 Zahnmännchen · 2:48 min |
| Viel | 10 Zahnmännchen · 2:54 min | 11 Zahnmännchen · 3:00 min |

Alle sechs Bereiche bekommen gleich viel Zeit, jeweils 25 bis 30 Sekunden.
Die Uhr steht beim Auswählen und in den Pausen still.

## Was machen die Zahnmännchen?

Beim Start werden die Plätze neu ausgelost. In jedem Bereich sitzen
ein oder zwei Zahnmännchen. Beobachte sie schon bei der Bereichswahl!
Grün zittert, Lila schreckt aus dem Schlaf, Orange lässt den Bohrer fallen,
Blau hüpft und Rosa wackelt frech mit dem Po. Mit 15 % Wahrscheinlichkeit
trägt in einer Runde eines der Zahnmännchen die Königskrone.

Die Bürste fährt zwölfmal über alle vier Zähne im gewählten Bereich.
Bei besetzten Zähnen schrubbt sie extra hin und her. Die Zahnmännchen
verlieren ihr Grinsen, werden wütend und verschwinden im Schaum.

Anderswo im Mund bohren die Zahnmännchen gelegentlich Löcher oder hüpfen
zum Nachbarzahn. Manchmal klettern sie eine Leiter hoch oder seilen sich ab.
Ein Wechsel in einen anderen Bereich ist nur möglich, wenn dort ein freier
Zahn wartet und im bisherigen Bereich noch ein Zahnmännchen bleibt.
Bei sechs Figuren sind daher nur Sprünge innerhalb eines Bereichs möglich.
Nach dem Klettern oder Abseilen bleibt die Figur auf dem neuen Zahn,
während sich Leiter oder Seil einziehen.

Schon geputzte Bereiche bleiben sauber. Beim Versuch, dorthin zu wechseln,
schaut das Zahnmännchen erst hin, zuckt zurück, streckt die Zunge heraus
und dreht sich weg. Die Sprechblase „BÄH!“ ist rund zwei Sekunden sichtbar.
Rosa dreht sich bei der Auswahl seitlich, wackelt mit dem Po und zwinkert.

Die Zeit und die Anzahl der Figuren sind Spielregeln. Das Spiel erkennt
keine echten Putzbewegungen. Längeres Putzen gleicht Naschen nicht aus.
Echte Löcher lassen sich nicht wegputzen und gehören in die Zahnarztpraxis.

## Selbst bauen

Getestet unter Linux mit GNU Make, Zig 0.13.0, Python 3 und Pillow.
Mit Zig im Suchpfad genügt `make`. Alternativ in einer Python-Umgebung ausführen

```sh
python3 -m pip install ziglang==0.13.0 Pillow
make ZIG="python3 -m ziglang"
```

Der Build erzeugt `Zahnputzzeit.gba`. Die Datei `game.c` steuert Animation,
Timer und Pieptöne. Die Funktion `bonus()` liefert die zusätzliche Anzahl
an Figuren und Sekunden pro Bereich. `art.py` zeichnet die Grafiken und
erzeugt Paletten, Hintergrundkacheln und Sprites. `startup.s`, `gba.ld`
und `header.py` bilden den Startcode, das Speicherlayout und den ROM-Header.
Der Build braucht keine Grafikdateien und kein externes BIOS.

## Emulatortest

Mit einem C-Compiler und den Entwicklungsdateien von libmgba 0.10.5
startet `make check` einen vollständigen Durchlauf ohne grafische Oberfläche.
Der Test prüft unter anderem die sechs Kombinationen im Menü, Bereichswahl,
Countdown, Pausen, zwölf vollständige Bürstenbewegungen, Gesichtsausdrücke,
Sterne und den Neustart. Für volle Runden mit allen Einstellungen nach
`make check` unter Linux ausführen

```sh
for i in 0 1 2 3 4 5; do
    build/check Zahnputzzeit.gba /dev/null "$i" || exit 1
done
```


## Bewegungstest

Mit `make check-motion` simuliert ein lokaler C-Test 1.200 Runden mit
wechselnder Reihenfolge. Er prüft unter anderem die Bewegungsrichtung
am Seil und auf der Leiter, die Landeposition, freie Ziele, den Schutz
geputzter Zähne und die Dauer der Ekelreaktion. Der Test prüft auch
die Bewegung der Bürste zwischen den Zähnen. Dafür genügt ein C-Compiler
zusätzlich zu Python und Pillow.
