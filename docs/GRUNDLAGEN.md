# Untersuchte Projektgrundlagen

Nur lesend untersuchte Referenz-Checkouts von StromschlagProductions:

| Projekt | untersuchter Commit | Erkenntnis |
|---|---|---|
| Gale-vst | 3c2242fbf2677ddc45b1d9e7865f9e4f9d69d786 | JUCE 8.0.9, CMake, portable DSP-Tests, statische Windows-Laufzeit, echte Editor-Screenshots |
| Tumult-vst | 3b9f08f8ad5bf6109bb18d5ab59acfed9fc32ac9 | DSP-/Prozessortests, ASan/UBSan, vollständig abgewartetes pluginval Strictness 8, getrennte Freigabe und Buildartefakte |
| Stromschlag-Live | 3a24b6bf9e733f6c04eb6a50c4cd21c6d260f51a | getrennte DEV-Pakete, deutsche Projekt-/Testdokumentation |

Quelle des unveränderten Herstellerlogos: `Gale-vst/docs/logo-dunkel.png`. Gleiche Originalmarke in Tumult vorhanden. Die GUI-Themes der alten Plugins verwenden Grün/Orange; LIVE SERIES erhält entsprechend Auftrag eine eigene Gold-Palette. Keine Quelldatei der bestehenden DSPs kopiert. GClip ist funktionale Inspiration, keine Codequelle.

Die Referenzprojekte enthalten keine eindeutige eigene Haupt-Lizenzdatei. Daraus wird keine fremde Lizenz abgeleitet. Neuer Stromclip-Code wird für dieses Projekt unter AGPL-3.0 bereitgestellt, passend zum verwendeten JUCE-Open-Source-Modell. Fremde Marken- und Iconrechte bleiben separat dokumentiert. Vor einer späteren anders lizenzierten Veröffentlichung ist die JUCE-Lizenz zu klären.

Übernommene Entwicklungspraxis: Hersteller durchgängig Stromschlag Audio; Renderer bildet echte GUI ab; Build-Erfolg ist kein Hörtest; 0 gemeldete Samples ersetzen keine Impulsmessung; pluginval muss mit Exitcode und Erfolgstext abgeschlossen sein. Windows-Binärpaket und Host-Sitzung werden getrennt bewertet.

Abweichungen vom bisherigen öffentlichen Versionsschema: numerische Buildversion 0.1.0 für DEV 0.1, ausdrücklich keine reguläre Veröffentlichung. Eigenständiges Repository, kein Eingriff in Bundles, Releases oder Homepage.


## Ergänzung 0.2 DEV

Gale und Tumult skalieren eine gemeinsame Inhaltsfläche per AffineTransform, verwenden einen JUCE-Resize-Griff mit festem Aspekt und speichern uiW/uiH im Plugin-Zustand. Stromclip übernimmt dieses Muster mit kompakterer 660er-Grundfläche, sichtbarem Griff, 75–200 % und Bildschirm-Fitting. Die abgenommene DSP-Datei und der eigentliche Audio-Wrapper bleiben hashgleich. Numerische Buildversion jetzt 0.2.0; DEV-Arbeit im Branch dev/0.2, keine offizielle Veröffentlichung.


## Abschluss 1.0

Stromclip v1.0 ist die gemeinsame GUI-Referenz der vier Produkte Stromclip, Stromvoice, Stromspacer und Stromfinal. Die bestehenden GUI-Bausteine bleiben erhalten; hinzu kommt nur das wiederverwendbare Zero-Latency-Statusfeld mit gemeinsamer Mittelachse. Produktquellstand, Nachweise und Assets werden über den unveränderlichen Release-Tag und den zugehörigen nativen Build verknüpft. Historische Nachweise liegen unter docs/history/ und in den bisherigen Entwicklungsbranches.
