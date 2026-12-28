# Spielmechaniken

Warum putzt die Bürste weiter, obwohl Grün schon geflohen ist? **Für den
Fortschritt zählen die Zähne.** Jeder Bereich mit mindestens einem Zahn
bekommt die volle Putzzeit und bringt am Ende einen Stern. Die Scrubblins
bestimmen, was währenddessen im Mund passiert.

| Frage | Wo steht die Regel? |
| --- | --- |
| Wie lange dauert eine Runde mit Zahnlücken? | [Putzzeit und Bereichswahl](#putzzeit-und-bereichswahl) |
| Wo landen Mampf und Orange? Wie selten ist die Krone? | [Verteilung zu Rundenbeginn](verteilung.md) |
| Wann wird ein Zahn weiß und wann verschwindet sein Bewohner? | [Bürste und Treffer](putzen.md) |
| Wann kommen Schaukel, Stabhochsprung und Ekelreaktion zum Zug? | [Aktionen und Zufall](ereignisse.md) |

## Putzzeit und Bereichswahl

Ober- und Unterkiefer haben je drei Bereiche mit je vier Zahnplätzen.
Links und rechts entsprechen der eigenen Sicht wie im Spiegel.

| Kiefer | Links | Vorne | Rechts |
| --- | --- | --- | --- |
| Oben | 4 Backenzähne | 4 Schneidezähne | 4 Backenzähne |
| Unten | 4 Backenzähne | 4 Schneidezähne | 4 Backenzähne |

Im Zahnplan kann jeder Platz **fest**, **wackelnd** oder eine **Lücke**
sein. Erst bei vier Lücken entfällt der ganze Bereich. Fehlen alle 24
Zähne, öffnet das Spiel wieder den Zahnplan.

### Was zählt zur Zeit?

Die reine Putzzeit ergibt sich aus der Zahl spielbarer Bereiche mal der
Zeit pro Bereich. Zur Grundzeit kommt nur der Zuschlag der gewählten
Naschstufe. Die Tabelle zeigt die Voreinstellungen.

| Heute genascht | Pro Bereich | Alle sechs Bereiche | Fünf Bereiche | Max. Figuren |
| --- | ---: | ---: | ---: | ---: |
| Nichts | 25 s | 2:30 min | 2:05 min | 6 |
| Wenig | 25 + 2 s | 2:42 min | 2:15 min | 8 |
| Viel | 25 + 5 s | 3:00 min | 2:30 min | 10 |

Unter **SELECT** lässt sich die Grundzeit von 20 bis 60 Sekunden einstellen.
Beide Zuschläge sind unabhängig voneinander zwischen 0 und 30 Sekunden
wählbar. Morgens und abends ändern sich nur die Farben. Einstellungen und
Zahnplan gelten bis zum Neustart.

### Wie kommt der nächste Bereich dran?

- **Selber wählen** beginnt, wenn möglich, oben vorne. Der blaue Bogen
  lässt sich mit dem Steuerkreuz verschieben. **A** startet die Bürste.
- **Links nach rechts** geht oben von links über vorne nach rechts und
  beginnt unten wieder links.
- **Zufällig** lost den nächsten Bereich unter allen noch offenen aus.
  Bei drei offenen Bereichen hat jeder etwa ein Drittel Chance.

Alle drei Modi überspringen abgeschlossene Bereiche und solche ohne Zähne.
In der Automatik zeigt der Bogen das nächste Ziel rund drei Sekunden lang.
**A** kürzt diese Vorschau ab. Beim Auswählen und während einer Pause mit
**START** steht die Putzuhr still.

### Was passiert beim erneuten Öffnen?

**START → Erneut putzen** bietet nur Bereiche mit einem Stern an. Ein
übersprungener Bereich mit vier Lücken taucht hier nie auf. Bestätigst
du einen Bereich, entfernt das Spiel seinen Stern und setzt seine Zahnfarbe
zurück. Die übrigen Sterne und der laufende Timer bleiben erhalten. Die
Automatik berücksichtigt die Zone wieder ab der nächsten Auswahl.

Die Figurendaten des Bereichs bleiben während der Runde erhalten.
Darum erscheinen die dort weggeputzten Scrubblins beim erneuten Öffnen
wieder. Die volle Bereichszeit kommt zur Runde hinzu. Nach dem letzten
Stern öffnet **B** die gleiche Auswahl direkt vom Abschlussbildschirm.

### Beispiel mit einer leeren Zone

Oben links fehlen alle vier Zähne. Unten rechts wackelt ein Zahn.
Bei „Wenig“ bleiben fünf Bereiche zu je 27 Sekunden. Das sind 2:15
Minuten Putzzeit. Mit fünf vollständigen Vorschauen dauert die Runde ab
der ersten Auswahl rund 2:30 Minuten und bringt fünf Sterne.

Die Zeiten beziehen sich auf normale Emulatorgeschwindigkeit. Das Spiel
misst keine echten Putzbewegungen. Die Naschzuschläge sind eine Spielregel.

## Regeln im Code nachprüfen

In [game.c](../../gba/src/game.c) berechnen `round_seconds`, `n_areas`
und `n_bugs` die Rundendaten. `next_area` und `move_cursor` steuern die
Reihenfolge. Die folgenden Tests laufen im Projektstamm.

| Befehl | Was er prüft |
| --- | --- |
| `make check-motion` | [Bewegungen und Ereignisse](../../gba/tests/motion.c) einschließlich 480 Zahnkonstellationen |
| `make check` | [Emulatortests](../../gba/tests/mgba.c) für Sprachen, Zeit, Auswahl, Bürste und Farbwechsel |

[Spielanleitung und Testumgebung](../../gba/README.md) · [Lore mit GIFs](../lore/README.md) · [Projektübersicht](../../README.md)
