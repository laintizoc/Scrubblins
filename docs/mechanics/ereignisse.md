# Aktionen und Zufall

[Spielmechaniken](README.md) · [Verteilung](verteilung.md) · [Bürste und Treffer](putzen.md)

## Was löst der blaue Bogen aus?

Schon bei der Auswahl reagieren die Bewohner. Sobald die Bürste startet,
spielen sich die größeren Aktionen in den übrigen ungeputzten Bereichen ab.

![Reaktionen der sechs Scrubblins auf die Bereichswahl](../lore/gifs/auswahl.gif)

| Figur | Auslöser und Verhalten |
| --- | --- |
| [Grün](../lore/angsthase.md) | Zittert bei der Auswahl. Am Rand kann Grün über die Grenze fliehen, wenn der direkte Nachbarzahn frei, vorhanden und ungeputzt ist. |
| [Lila](../lore/schlafmuetze.md) | Wacht bei der Auswahl auf. Ein ungestörtes Nickerchen dauert rund zwölf Sekunden. Im Schlaf nimmt Lila an keiner großen Zufallsaktion teil. |
| [Orange](../lore/bauarbeiter.md) | Zeigt bei der Auswahl den Presslufthammer. Ein Loch entsteht erst beim tatsächlichen Bohren. |
| [Blau](../lore/akrobat.md) | Hüpft bei der Auswahl. Auf einem Wackelzahn schaukelt Blau oben am Zahn und unten an einem Gestell. |
| [Rosa](../lore/rosa.md) | Dreht sich um und wackelt mit dem Po. Auf einem Wackelzahn rüttelt sie am Zahn. |
| [Mampf](../lore/mampf.md) | Reagiert mit seiner eigenen Pose. Während des Putzens sucht er in anderen Bereichen nach Essen. |

**Grüns Ausnahme.** Pro neuer Markierung prüft das Spiel die Flucht einmal,
nach wenigen Bildern oder sofort bei **A**. Grün darf dabei als letzter
Bewohner den Bereich verlassen. Auch schnelles Bestätigen verhindert eine
mögliche Flucht nicht.

**So siehst du die Schaukel.** Markiere im manuellen Modus einen Bereich,
in dem Blau auf einem Wackelzahn sitzt. Warte vor dem Bestätigen etwa eine
Sekunde. Stehen mehrere Wackelzähne mit Blau oder Rosa zur Wahl, lost das
Spiel eine Figur aus. Etwa alle neun Sekunden gibt es eine neue Chance.

## Was kann gleichzeitig passieren?

- **Absperrungen** entstehen, wenn Orange direkt neben der Grenze zum
  aktiven Bereich auf demselben Kiefer sitzt. An beiden Rändern kann
  gleichzeitig eine Schranke stehen. Sie bleibt bis zum Bereichsende und
  verändert den Bürstenweg nicht.
- **Essen** prüft das Spiel ab etwa 1,6 Sekunden. Sitzt Mampf an einem
  Essensrest, kann er sofort loskauen. Nach rund 1,2 Sekunden ist der
  Rest weg, nach insgesamt etwa 2,3 Sekunden ist Mampf fertig.
- **Große Aktionen** wie Klettern oder Bohren teilen sich feste Startzeiten.
  Eine Absperrung kann währenddessen stehen bleiben. Kaut Mampf zum Starttermin,
  entfällt diese Gelegenheit.

## Wann startet die nächste große Aktion?

Das Spiel prüft nach rund **4 Sekunden** und danach etwa alle **10 Sekunden**,
ob eine Aktion anfangen kann. Es lässt am Ende Zeit für eine vollständige
Landung. Ein verpasster Termin wird nicht nachgeholt.

| Zeit pro Bereich | Mögliche Starts nach etwa |
| --- | --- |
| 20 Sekunden | 4 s |
| 25, 27 oder 30 Sekunden | 4 s und 14 s |
| 32 Sekunden | 4 s, 14 s und 24 s |

Für eigene Zeiten gilt die Prüfung aus `animate`. Die Szene läuft mit
rund 40 Schritten pro Sekunde. Die Termine liegen bei Schritt 160, 560,
960 und so weiter. Ein Termin ist nur möglich, wenn seine Schrittnummer
plus 256 kleiner ist als die eingestellte Sekundenzahl mal 39.

Bei jedem Termin gilt die folgende Reihenfolge.

1. **Wackelzahn.** Beim ersten, vierten, siebten und jedem weiteren dritten
   Termin haben Blau und Rosa auf einem Wackelzahn Vorrang. Wenn möglich,
   kommt ein anderer Zahn als beim letzten Mal dran.
2. **Krümelsuche.** Findet Mampf einen Weg zum Essen, macht er den ersten
   Schritt auf einem kürzesten Weg. Bei der nächsten Gelegenheit sucht er
   erneut. Ein Hüpfer, ein Stabhochsprung und ein Kieferwechsel zählen
   jeweils als ein Schritt.
3. **Zufall.** Bleibt der Termin frei, entscheidet das Spiel, welche Art
   von Aktion bevorzugt wird. Gibt es keine zulässige Aktion, bleibt es ruhig.

### Wie fällt die Zufallsentscheidung?

Beim zweiten, fünften, achten und jedem weiteren dritten Termin bevorzugt
das Spiel den Kieferwechsel. Sobald ein Bereich fertig oder wegen fehlender
Zähne übersprungen ist, wählt es bei diesen Terminen mit gleicher Chance
zwischen Kieferwechsel und Ekel. Für eine sichtbare Ekelreaktion braucht es
einen tatsächlich vorhandenen sauberen Zahn.

Bei allen übrigen Terminen sind Bohren, Hüpfen und Kieferwechsel als
Vorauswahl gleich wahrscheinlich. Das ergibt **keine feste Bohrchance
für Orange**. Andere Figuren können ebenfalls bohren, Mampf nie. Hat der
Zahn schon ein Loch, scheidet er für das Bohren aus.

Jede zulässige Aktion erhält 0 bis 9 Zufallspunkte. Die höchste Summe
gewinnt. Diese Zuschläge erklären, warum man bestimmte Aktionen öfter sieht.

| Bedingung | Punkte |
| --- | ---: |
| Hüpfer, Kieferwechsel oder Ekel passt zur jeweiligen Vorauswahl | +20 |
| Orange bohrt oder Blau hüpft | +9 |
| Stabhochsprung bei bevorzugtem Hüpfer oder Kieferwechsel, sofern die letzte Aktion kein Stabhochsprung war | +45 |

Bei der Vorauswahl „Bohren“ kommen nur Bohraktionen infrage. Ekel ist
ausschließlich bei der Vorauswahl „Ekel“ möglich und darf sich nicht direkt
wiederholen. Auch bei einer bevorzugten Bewegung können andere erlaubte
Bewegungen zum Zug kommen.

## Wohin dürfen die Figuren ziehen?

| Weg | Regel |
| --- | --- |
| Hüpfer | Zum direkten Nachbarzahn auf demselben Kiefer. |
| [Stabhochsprung](../lore/gifs/stabhochsprung.gif) | Über eine oder mehrere aufeinanderfolgende Lücken bis zum ersten vorhandenen Zahn. Ein besetzter Zahn lässt sich so nicht überspringen. |
| [Leiter](../lore/gifs/leiter.gif) oder [Seil](../lore/gifs/seil.gif) | Zum gegenüberliegenden Zahn. Nach der Landung verschwindet die Ausrüstung und die Figur bleibt am Ziel. |
| [Ekel](../lore/gifs/ekel.gif) | Beim Blick auf einen sauberen Zahn verzieht die Figur das Gesicht, zeigt „Bäh!“ und dreht sich um. Ihr Platz bleibt derselbe. |

Ein Landeplatz muss frei sein. Der gerade geputzte Bereich und fertige
Bereiche sind gesperrt. Bei einem gewöhnlichen Wechsel zwischen Bereichen
muss mindestens eine Figur zurückbleiben und am Ziel dürfen vorher höchstens
zwei sitzen. Das gilt auch für Mampfs Suche. Für die Flucht bei der Auswahl
gelten Grüns eigene Regeln.

Bei zufälligen Bewegungen darf die zuletzt umgezogene Figur nicht gleich
wieder die Bereichsgrenze wechseln. Ein Hüpfer innerhalb desselben
Bereichs bleibt möglich. Die [Krone](../lore/koenig.md) reist immer mit,
ein gebohrtes Loch bleibt zurück.

**Im Code** verteilen `animate` und `start_event` in
[game.c](../../gba/src/game.c) die Aktionen. `flee`, `loose_player`,
`build_sites`, `snack` und `pursue` regeln die Ausnahmen. `can_land`
prüft den Platz, `finish_trip` schließt den Wechsel ab.
