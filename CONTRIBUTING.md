# Zu Scrubblins beitragen

Fehlerberichte und Ideen sind auch ohne Beitragsvereinbarung willkommen.
Für einen Fehlerbericht helfen der Emulator, die Spielversion, die Sprache
und die Schritte, mit denen sich der Fehler nachstellen lässt.

## Änderungen einreichen

1. Lege für die Änderung einen eigenen Branch an und beschreibe im Pull Request
   kurz, was sich beim Spielen ändert.
2. Bearbeite Übersetzungen in [localization](localization/README.md) und
   Zeichnungen in [assets/art.py](assets/art.py). Aktualisiere die zugehörigen
   Exporte mit `make assets`.
3. Prüfe bei Änderungen am Spiel den Build mit `make` und die Bewegungen mit
   `make check-motion`. Mit libmgba kannst du zusätzlich `make check` ausführen.
   Gib an, was du getestet hast. Für reine Textkorrekturen genügt die Prüfung
   der betroffenen Dokumente.
4. Nenne übernommene Inhalte Dritter mit Quelle und Lizenz.
5. Lies die [Beitragsvereinbarung, Version 1.0](CLA.md). Du behältst dein
   Urheberrecht und erlaubst der Projektleitung zusätzlich, deinen Beitrag
   innerhalb der Scrubblins-Produktfamilie kommerziell zu nutzen.

## Zustimmung pro Pull Request

Setze den Haken in der Vorlage selbst oder bestätige mit deinem eigenen
Konto in einem Kommentar die folgende Erklärung.

> Ich stimme der Scrubblins-Beitragsvereinbarung (CLA) Version 1.0 für meine
> Beiträge in diesem Pull Request zu. Ich darf die darin beschriebenen Rechte
> einräumen und habe fremde Bestandteile gekennzeichnet.

Bei mehreren Beitragenden bestätigt jede Person die Vereinbarung für ihre
eigenen Beiträge. Die Projektleitung prüft die Zustimmungen und die Lizenzen
fremder Bestandteile vor dem Zusammenführen manuell. Bei einem geänderten
CLA-Text ist die bestätigte Fassung maßgeblich.
