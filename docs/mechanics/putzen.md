# Bürste und Treffer

[Spielmechaniken](README.md) · [Verteilung](verteilung.md) · [Aktionen und Zufall](ereignisse.md)

Die Bürste fährt **zwölfmal durch den ganzen Bereich**. Hin und zurück
zählt als zwei Durchgänge. Alle zwölf dauern gleich lang. Bei 30 Sekunden
Putzzeit braucht die Bürste also 2,5 Sekunden für einen Weg.

| Bereich | Durchgänge 1 bis 4 | Durchgänge 5 bis 12 |
| --- | --- | --- |
| Vorne | Vorderseiten | Vorderseiten |
| Links und rechts | Kauflächen | Vorderseiten |

| Auf der Kaufläche | An der Vorderseite |
| :---: | :---: |
| ![Bürste auf den Kauflächen der Backenzähne](../screenshots/chewing-de.png) | ![Bürstenkopf an den Vorderseiten der Zähne](../screenshots/front-de.png) |

An den Seiten dreht sich der Bürstenkopf bei der vierten Wende. Auf den
Vorderseiten kommt zur seitlichen Bewegung eine kleine Auf- und Abbewegung.

## Was ändert sich an einem einzelnen Zahn?

- **Fester Zahn mit Bewohner.** Die Bürste schrubbt dort zusätzlich hin
  und her, solange die Figur noch da ist. Das zählt als ein Treffer pro
  Durchgang, auch wenn die Borsten mehrmals über dieselbe Stelle fahren.
- **Wackelzahn.** Die Bürste macht kleinere Bewegungen und der Zahn neigt
  sich mit. Auch mit Bewohner bleibt der sanfte Bewegungsablauf erhalten.
- **Lücke.** Die Bürste hebt schon kurz davor ab. Über mehrere Lücken
  hinweg bleibt sie oben. Erst am nächsten Zahn setzt sie wieder auf.

Die Zeit pro Bereich bleibt gleich. Innerhalb eines Durchgangs bekommt
jeder Wackelzahn drei Zeitanteile, jeder feste Zahn und jede Lücke zwei.
Bei einem Wackelzahn und drei festen Zähnen entfallen somit drei von neun
Anteilen auf den Wackelzahn. Wackeln alle vier, teilen sie die Zeit gleich.

## Wann verschwindet ein Scrubblin?

Der Fortschritt zählt beim Überqueren der Zahnmitte. Der Zahn wird um
eine von zwölf Stufen heller. Zugleich verliert der Bewohner Farbe.
Nach 2, 4 und 7 Treffern wechselt sein Gesichtsausdruck, sofern er noch
da ist. Beim vierten Treffer fliegt auch eine mögliche Krone weg.

Beim Start des Bereichs zählt das Spiel die besetzten Plätze in der
Reihenfolge der ersten Bürstenfahrt. Freie Zähne, Lücken und ein gerade
fliehender Angsthase zählen dabei nicht mit.

| Figur in dieser Reihenfolge | Verschwindet beim Treffer |
| --- | ---: |
| Erste | 12 |
| Zweite | 10 |
| Dritte | 8 |
| Vierte | 6 |

Bei zwei Bewohnern verschwindet also der zweite zuerst. Die Bürste macht
in jedem Fall alle zwölf Durchgänge. Auch der bereits verlassene Zahn
wird bis zum Schluss heller.

![Grün verblasst mit den Treffern, während die Zähne heller werden.](../lore/gifs/wegschrubben.gif)

*Die Aufnahme zeigt den Bereich in vierfachem Tempo.*

## Was passiert mit Essen und Löchern?

Jeder Essensrest gehört im Spiel zu einem der beiden angrenzenden Zähne.
Bleibt der Rest liegen, verschwindet Brokkoli mit dem fünften Treffer
auf diesen Zahn, der Keks mit dem siebten und die Apfelschale mit dem
neunten. Verschwindet der Bewohner schon früher, blendet das Spiel dabei
auch die Reste an diesem Platz aus. [Mampf](../lore/mampf.md) kann sie
bereits vor dem Putzen essen.

Ein gebohrtes Loch bleibt beim Zahn, auch wenn der Scrubblin weiterzieht.
Es verschwindet aus dem Bild, sobald der Zahn seine vorgesehene Trefferzahl
erreicht. Bei einem unbesetzten Zahn sind das zwölf Treffer. Echte Löcher
lassen sich nicht wegputzen.

**Im Code** bestimmen `sweep_phase`, `scrub` und `gap_arc` in
[game.c](../../gba/src/game.c) den Bürstenweg. `contacts` zählt Treffer,
`set_colours` setzt die Farbstufen und `residents` zeichnet die sichtbaren
Figuren, Reste und Löcher. Die Treffergrenzen stehen in `resistance`.
