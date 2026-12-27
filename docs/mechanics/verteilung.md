# Wer sitzt auf welchem Zahn?

[Spielmechaniken](README.md) · [Bürste und Treffer](putzen.md) · [Aktionen und Zufall](ereignisse.md)

Das Spiel verteilt je nach Naschstufe **6, 8 oder 10 Scrubblins**.
Sind weniger Zähne vorhanden, bekommt höchstens jeder Zahn eine Figur.
Jede Runde startet ohne gebohrte Löcher.

## Erst die Plätze, dann die Rollen

Das Spiel mischt die Reihenfolge der sechs Bereiche. In jedem Durchgang
besetzt es pro Bereich höchstens einen freien Zahn. Erst wenn jeder
spielbare Bereich einen Bewohner hat, kommen die zweiten Bewohner dazu.
Bei 24 festen Zähnen und „Wenig“ starten also vier Bereiche mit je einer
Figur und zwei Bereiche mit je zwei Figuren.

Für jeden freien Zahn eines Bereichs zählt ein Zufallswert von 0 bis 15.
Dazu kommen alle passenden Punkte. Der höchste Wert gewinnt.

| Eigenschaft des Platzes | Punkte |
| --- | ---: |
| Wackelzahn | +50 |
| Mindestens eine direkte Zahnlücke auf demselben Kiefer | +22 |
| Unmittelbar vor der Neuverteilung unbesetzt | +5 |

Ein Wackelzahn hat damit immer Vorrang vor einem festen Zahn im selben
Durchgang. Bei Gleichstand gewinnt der zuerst geprüfte Platz. Wie lange
man vor dem Start wartet, fließt in die Zufallsauswahl ein.

**Auf festen Zähnen** wählt das Spiel zunächst unter Grün, Lila, Orange,
Blau und Rosa. Es vermeidet dabei eine schon im Bereich vergebene Rolle
und die zuletzt auf diesem Zahn gespeicherte Rolle. Die folgenden
Sonderregeln können zu Wiederholungen führen.

**Auf Wackelzähnen** wechseln sich [Blau](../lore/akrobat.md) und
[Rosa](../lore/rosa.md) bei der Vergabe ab. Wer zuerst drankommt,
entscheidet der Zufall. Die beiden behalten diese Startplätze auch bei
der anschließenden Vergabe der Sonderrollen.

## Krümel, Koch und Baustelle

Pro Bereich gibt es eine **75-prozentige Chance auf einen Essensrest**,
wenn mindestens zwei vorhandene Zähne direkt nebeneinanderstehen.
Das Spiel lost einen passenden Zwischenraum innerhalb des Bereichs aus.
Brokkoli, Keks und Apfelschale sind gleich wahrscheinlich.

Anschließend vergibt das Spiel zwei Rollen unter den bereits besetzten
festen Zähnen. Die Gesamtzahl der Figuren bleibt gleich. Für beide
Entscheidungen beginnt jeder Kandidat mit 0 bis 15 Zufallspunkten.

| Rolle | Zusätzliche Punkte für den Startplatz |
| --- | --- |
| [Mampf](../lore/mampf.md) | +16 direkt am Essen oder +23 für einen freien Hüpfer zum Essen im selben Bereich. +8, wenn hier zuletzt kein Mampf saß. +12, wenn der Platz gerade keinem Bauarbeiter gehört. |
| [Orange](../lore/bauarbeiter.md) | +20 direkt an einer Bereichsgrenze, +10 für einen vorhandenen Bauarbeiter und +8, wenn hier zuletzt kein Bauarbeiter saß. |

Mampf bekommt zuerst einen Platz, auch wenn gerade kein Krümel erreichbar
ist. Orange braucht einen weiteren besetzten festen Zahn. Deshalb kann
bei vielen Wackelzähnen eine der Rollen fehlen oder sogar beide. Es kann
mehrere Bauarbeiter geben.

## Eine Krone für die ganze Runde

Mit **15 % Wahrscheinlichkeit pro Runde** wählt das Spiel eine Figur für die
[Königskrone](../lore/koenig.md) aus. Es gibt höchstens eine Krone.
Bei sechs Figuren hat ein bestimmter der sechs besetzten Plätze also
insgesamt rund 2,5 % Chance auf die Krone. Die Krone wandert mit der Figur
und fliegt beim vierten Bürstentreffer davon.

Die Punkte in den Tabellen sind Gewichte für die Auswahl. Eine feste
Prozentchance pro Zahn lässt sich daraus ohne die übrigen Plätze nicht
ableiten.

**Im Code** stehen die Regeln in [game.c](../../gba/src/game.c) unter
`populate`, `beside_gap` und `food_at`.
