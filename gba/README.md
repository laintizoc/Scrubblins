# Scrubblins für den Game Boy Advance

Öffne **Scrubblins.gba** in einem Game-Boy-Advance-Emulator wie mGBA.
Mit **L** oder **R** wechselst du auf dem Titelbild oder in den Einstellungen
zwischen Deutsch und Englisch. Die Sprache gilt bis zum Neustart.

Ein blauer Bogen mit zwei Punkten und ein Pfeil markieren den gewählten
Bereich. Die Zahnfarbe bleibt sichtbar. Jedes Mal, wenn die Bürste
über die Zahnmitte fährt, wird der Zahn eine Stufe heller. Die Zahnmännchen werden mit jedem Treffer
blasser. Augen und Konturen bleiben dunkel. Fertige Bereiche bleiben weiß.

Bei 100 % Geschwindigkeit entspricht die Putzzeit der tatsächlichen Zeit.
Im Schnellvorlauf läuft auch der Countdown schneller.

## Los geht's

1. Drücke **START** oder **A**. Mit **links und rechts** wählst du morgens
   oder abends. Das ändert die Farben des Hintergrunds.
2. Drücke **A**. Wie viel hast du heute genascht? Wähle nichts, wenig oder
   viel. Oben siehst du die gesamte Putzzeit, unten die Zahl der Figuren.
   Drücke **A** für die Bürstenwahl. Wähle mit dem **Steuerkreuz** deine
   Bürste und bestätige mit **A**. Mit **B** kommst du zur Naschfrage zurück.
   **START** überspringt die Bürstenwahl mit der zuletzt gewählten Bürste.
3. Im Modus **Selber wählen** bewegst du den Pfeil mit dem **Steuerkreuz**.
   Hoch und runter wechseln zwischen Ober- und Unterkiefer. Links und rechts wechseln zwischen
   den Seiten und der Mitte. Wie im Spiegel ist deine linke Seite links.
   Vor dem ersten Putzen kommst du mit **B** zurück ins Startmenü.
4. Bestätige mit **A** oder lass die Automatik starten. Oben steht,
   wo du gerade putzt. **START** pausiert den laufenden Putzvorgang
   und setzt ihn wieder fort.
5. Für jeden geputzten Bereich bekommst du einen Stern. Danach wählst du
   selbst den nächsten Bereich oder die Automatik macht weiter.
   Beim Auswählen bleibt die Putzuhr stehen.
   Wenn du fertig bist, kannst du mit **START** eine neue Runde beginnen.

## Welche Bürste möchtest du?

![Bürstenwahl mit runder elektrischer Bürste](../docs/screenshots/brushes-de.png)

| Bürste | Erkennungszeichen | Fahrten pro Bereich |
| --- | --- | ---: |
| Normal | Gelber Griff, rechteckiger Kopf | 12 |
| Elektrisch | Dicker Motorgriff und runder Kopf mit bewegten Borsten | 8 |
| Blitz | Gelber Blitz auf violettem Griff | 18 |

Die elektrische Bürste fährt langsamer, die Blitzbürste schneller.
Alle drei putzen gleich lange. Das Spiel merkt sich die Auswahl bis zum
Neustart. Beim ersten Start ist die normale Bürste ausgewählt.

## Pause und zweite Chance

Drücke **START** beim Putzen oder bei der Bereichswahl. Navigiere mit
dem Steuerkreuz und bestätige mit **A**. Mit **B** gehst du einen Schritt
zurück. **START** setzt die Runde direkt fort.

| Pausenmenü | Fertigen Bereich auswählen |
| :---: | :---: |
| ![Erneut putzen ist ausgewählt](../docs/screenshots/pause-de.png) | ![Bestätigung für oben links](../docs/screenshots/redo-de.png) |

- **Weiter** setzt den laufenden Timer oder die Bereichswahl fort.
- **Erneut putzen** ist ab dem ersten Stern verfügbar. Wähle einen
  fertigen Bereich und bestätige mit **A**. Nur dieser Stern geht zurück.
  Der laufende Bereich behält seine Restzeit. Den wieder offenen Bereich
  putzt du später noch einmal über die volle Zeit.
- **Hauptmenü** beendet nach einer zweiten Bestätigung mit **A** die Runde
  und führt zurück zur Tageszeit. Einstellungen, Zahnplan und Bürste bleiben
  erhalten.

Schon alle Sterne gesammelt? Mit **B** kannst du auf dem Abschlussbildschirm
noch einen Bereich öffnen. Mit **START** beginnst du eine neue Runde.

## Einstellungen mit SELECT

Drücke **SELECT** auf dem Titelbild oder im Startmenü. Wechsle mit **hoch
und runter** zwischen den drei Zeiten, dem Wackelzahnmodus und **Zonen**.
Mit **links und rechts** änderst du die Sekunden einzeln. Halte die Taste für größere
Änderungen gedrückt. **START** oder **SELECT** kehrt direkt zum Startmenü
oder Titelbild zurück. Die Einstellungen gelten sofort und bleiben für
weitere Runden erhalten, bis das Spiel neu gestartet wird. Kein Spielstand.

### Zonen

Mit **links**, **rechts** oder **A** stellst du die Reihenfolge ein.

- **Selber wählen** ist die Voreinstellung. Wähle jeden Bereich selbst
  mit dem Steuerkreuz und bestätige mit **A**.
- **Links nach rechts** führt dich oben von links über die Schneidezähne
  nach rechts. Unten geht es wieder links los.
- **Zufällig** wählt jedes Mal einen der übrigen Bereiche aus.

In beiden automatischen Modi zeigt der blaue Bogen den nächsten Bereich
drei Sekunden lang an. Mit **A** kannst du sofort losputzen. Diese Vorschau
kommt zur reinen Putzzeit hinzu. Schon geputzte Bereiche und Bereiche
ohne Zähne lässt die Automatik aus.

### Putzzeit je Bereich

| Heute genascht | Einstellung ab Werk | Zeit je Bereich | Gesamt bei sechs Bereichen | Figuren |
| --- | --- | --- | --- | --- |
| Nichts | 25 s Grundzeit | 25 s | 2:30 min | 6 |
| Wenig | +2 s | 27 s | 2:42 min | 8 |
| Viel | +5 s | 30 s | 3:00 min | 10 |

Die Grundzeit kann zwischen 20 und 60 Sekunden liegen. Jeder Zuschlag
kann einzeln von 0 bis 30 Sekunden eingestellt werden. Das Spiel addiert
immer nur den gewählten Zuschlag zur Grundzeit. Bei 26 Sekunden Grundzeit,
+3 für wenig und +6 für viel ergeben sich 26, 29 oder 32 Sekunden.
Die Tageszeit hat keinen Einfluss auf die Dauer oder die Figurenanzahl.

### Wackelzähne und Zahnlücken

Wähle **Wackelzahnmodus** und drücke **A**. Im Zahnplan steuerst du
den Rahmen mit dem **Steuerkreuz**. Mit jedem Druck auf **A** wechselt
der Zahn zwischen **fest**, **wackelt**, **Lücke** und wieder **fest**.
Wackelzähne haben eine violette Markierung. Mit **B** kommst du zurück
zu den Zeitfeldern. Mit **START** schließt du die Einstellungen.

Bereiche, in denen alle Zähne fehlen, werden ausgelassen. Die Gesamtzeit
und die Zahl der Sterne passen sich daran an. Falls alle 24 Zähne fehlen,
öffnet sich vor dem Spielen wieder der Zahnplan. Die Figurenanzahl ist auf
die Zahl der vorhandenen Zähne begrenzt.

## Im Mund

Die [Spielmechaniken](../docs/mechanics/README.md) erklären, wie das Spiel
die Figuren verteilt, Treffer zählt und Aktionen auswählt.

- Ungeputzte Zähne haben einen warmen Farbton. Zwischen manchen Zähnen
  steckt etwas zu essen. Nach einigen Bürstenstrichen verschwinden die
  Reste. Fertige Bereiche strahlen weiß und glitzern.
- Der orange Bauarbeiter trägt einen gelben Helm. Sitzt er auf dem
  Nachbarzahn direkt links oder rechts vom aktiven Bereich, stellt er
  eine rot-weiße Baustellenabsperrung mit Warnleuchten auf. Sie bleibt
  bis zum Ende dieses Abschnitts stehen. An beiden Rändern kann gleichzeitig
  gebaut werden. Die Bürste erreicht weiter alle Zähne.
- Mampf ist rot und trägt eine weiße Kochmütze. Während du putzt,
  sucht er in den anderen ungeputzten Bereichen einen freien Weg zu
  Essensresten. Sitzt er neben einem Krümel, schnappt er ihn sich
  und kaut mit vollen Backen. Der Krümel verschwindet. Sein Zahn
  muss trotzdem noch geputzt werden.
- Mampf und der Bauarbeiter zählen zu den üblichen 6, 8 oder 10 Figuren.
  Die Rollen von Rosa und Blau auf Wackelzähnen bleiben erhalten. Bei
  sehr vielen Lücken oder Wackelzähnen können Plätze für die beiden fehlen.
- Rosa rüttelt am Wackelzahn. Blau baut sich eine Schaukel. Wer auf dem
  Wackelzahn sitzt, kann von Runde zu Runde wechseln. Lass den Bereich
  kurz ausgewählt, um den beiden zuzusehen.
- Liegt eine Lücke auf dem Weg, kann ein Zahnmännchen mit einem Stab
  hinüberspringen. Dafür braucht es einen freien Landeplatz.
- Grün kann bei der Bereichswahl schnell über die Grenze zum Nachbarzahn
  fliehen, wenn dieser frei und ungeputzt ist. Auch ein leerer Bereich
  mit vorhandenen Zähnen bekommt seine volle Putzzeit.
- Lila schläft etwa zwölf Sekunden am Stück und wacht bei der Auswahl
  des eigenen Bereichs auf. Im Schlaf bleibt Lila am Platz.
  Größere Aktionen wie Klettern und Springen dauern jetzt etwa anderthalbmal
  so lange. Sie können nach vier Sekunden und danach frühestens alle zehn
  Sekunden beginnen, sofern noch genug Zeit im Bereich bleibt.
- Orange bohrt gelegentlich Löcher und Rosa provoziert
  die Bürste. Mit 15 % Wahrscheinlichkeit trägt ein Zahnmännchen die
  Königskrone. Beim Klettern oder Abseilen bleiben die Figuren am Ziel.
  Vor sauberen Bereichen drehen sie sich angewidert um.
- Bei den Schneidezähnen putzt die Bürste nur die Vorderseiten.
  Links und rechts putzt sie zuerst die Kauflächen. Dann dreht
  sich der Bürstenkopf und putzt die Vorderseiten mit einer
  kleinen Auf- und Abbewegung. Die Anzeige oben wechselt passend dazu.
  Bei besetzten Zähnen schrubbt sie zusätzlich hin und her. Vor einer Zahnlücke hebt sie in
  einem Bogen ab. Auch über mehrere Lücken hinweg bleibt sie angehoben
  und setzt erst am nächsten Zahn wieder auf.
- Auf Wackelzähnen macht die Bürste kleinere, sanftere Bewegungen.
  Der Zahn neigt sich dabei leicht mit den Borsten und richtet sich
  wieder auf. Die eingestellte Zeit pro Bereich bleibt gleich.

Die Zeit und die Figuren sind Spielregeln. Das Spiel erkennt keine echten
Putzbewegungen. Längeres Putzen gleicht Naschen nicht aus. Echte Löcher
lassen sich nicht wegputzen und gehören in die Zahnarztpraxis.

## Selbst bauen

Die folgenden Befehle gelten im Ordner `gba/`.
Getestet unter Linux mit GNU Make, Zig 0.13.0, Python 3 und Pillow.
Mit Zig im Suchpfad genügt `make`. Alternativ in einer Python-Umgebung ausführen

```sh
python3 -m pip install ziglang==0.13.0 Pillow
make ZIG="python3 -m ziglang"
```

Der Build erzeugt `Scrubblins.gba`. Die Datei `src/game.c` steuert Spiel,
Animationen und Timer. `../assets/art.py` zeichnet die Grafiken und erzeugt Paletten,
Hintergrundkacheln und Sprites. `src/startup.s`, `src/gba.ld` und `tools/header.py` bilden
Startcode, Speicherlayout und ROM-Header. Der Build braucht keine
externen Grafiken und kein externes BIOS.

## Tests

`make check-motion` testet die Bewegungslogik, die Zeitberechnung, Lücken,
die Flucht und beide Wackelzahn-Animationen mit einem lokalen C-Compiler.
Weitere Prüfungen decken die Grenzen für Absperrungen, die Suche nach
Essensresten, das Kauen und den Schutz geputzter Bereiche ab.
Der Test prüft alle drei Bürsten für die 480 spielbaren Kombinationen aus
Bereich und Zahnzuständen. Der zusätzliche Emulatortest mit Zahnplan
prüft die Kippbewegung beider Kiefer und das Abheben über der Lücke.
Mit den Entwicklungsdateien von libmgba 0.10.5 startet `make check`
einen Sprachtest, Tests aller Bürsten und Pausenoptionen sowie vier vollständige Runden mit manueller Auswahl, eigenem Zahnplan und den
beiden Automatikmodi. Der Test prüft auch den Wechsel der Bürstengrafiken,
die Helligkeitsstufen pro Zahn und die Farbstufen der Figuren.
Für alle sechs Kombinationen
und einen zusätzlichen Durchlauf mit eigenen Zeiten und Zahnplan nach
`make check` unter Linux ausführen

```sh
for i in 0 1 2 3 4 5; do
    build/check Scrubblins.gba /dev/null "$i" || exit 1
done
build/check Scrubblins.gba /dev/null 5 custom
```
