# Stromclip 1.0

**Stromschlag Audio · LIVE SERIES**  
ZERO LATENCY · INTELLIGENT PROCESSING · SIMPLE CONTROL

Digitaler Hard Clipper für Windows x64 · VST3. **0 Samples tatsächliche und gemeldete Zusatzlatenz.** Die abgenommene Audioverarbeitung bleibt unverändert. Kompakte 660×660-Oberfläche, große Beschriftungen, stufenlos proportional skalierbar von 75–200 % und gespeicherte Fenstergröße. Logo, Produkttitel, Produktsymbol und Statusfeld liegen auf einer gemeinsamen Mittelachse.

![Stromclip – nativer Windows-Präsentationsstand mit Fußzeile v1.0](docs/presentation/Stromclip-v1.0-100.png)

**Darstellungsstandard: LIVE SERIES · v1.0 · VST3.** Die Präsentationsaufnahmen zeigen den nativen Editor mit ausschließlich ergänztem v-Präfix in der Fußzeile. Das veröffentlichte Plugin v1.0 zeigt weiterhin 1.0; dafür wird kein neues offizielles Release erzeugt. [Herkunft der Aufnahmen](docs/presentation/README.md).

## Offizielle Downloads

- [Stromclip 1.0 Release](https://github.com/StromschlagProductions/Stromclip-vst/releases/tag/v1.0)
- [Windows x64 VST3](https://github.com/StromschlagProductions/Stromclip-vst/releases/download/v1.0/Stromclip-v1.0-Windows-x64-VST3.zip)
- [Vollständiger Quellcode inklusive JUCE](https://github.com/StromschlagProductions/Stromclip-vst/releases/download/v1.0/Stromclip-v1.0-Source.zip)
- [SHA256-Prüfsummen](https://github.com/StromschlagProductions/Stromclip-vst/releases/download/v1.0/SHA256SUMS.txt)
- [Testprotokoll](https://github.com/StromschlagProductions/Stromclip-vst/releases/download/v1.0/Stromclip-v1.0-Testprotokoll.md) · [Geprüfter Buildstand](https://github.com/StromschlagProductions/Stromclip-vst/releases/download/v1.0/Stromclip-v1.0-BUILDINFO.json)

Maßgeblich ist der unveränderliche Tag [v1.0](https://github.com/StromschlagProductions/Stromclip-vst/tree/v1.0). Der Standardbranch `release/1.0` enthält zusätzlich die aktuelle Präsentation und verbindliche Designnachträge. Frühere Pakete und Entwicklungsbranches bleiben erhalten.

## Installation und bestehende Projekte

1. Studio One schließen. Den bisherigen vollständigen Ordner **STROMCLIP.vst3** unter `C:\Program Files\Common Files\VST3\` sichern und entfernen. Unter Windows unterscheiden sich die Namen nur durch Groß-/Kleinschreibung; keine parallelen Kopien derselben Plugin-ID installieren.
2. Neues ZIP entpacken und den gesamten Ordner **Stromclip.vst3** nach `C:\Program Files\Common Files\VST3\` kopieren. Die innere Datei `Contents\x86_64-win\Stromclip.vst3` allein reicht nicht aus.
3. Studio One Pro 8 starten und Plugins bei Bedarf neu einlesen. Auswahl: **Stromschlag Audio → Stromclip**.
4. Bestehende Instanzen verwenden dieselben Hersteller-/Plugin-/VST3- und Parameter-IDs. Alte Zustände ohne Fenstergröße bleiben ladbar; die neue Oberfläche startet dann mit 660 × 660 Pixeln. Bestehende Projekte vor einem Upgrade wie üblich sichern.

## Bedienung und Skalierung

Genau zwei Klangparameter: **INPUT GAIN −24…+24 dB**, **CEILING −24…0 dBFS**, beide standardmäßig 0 dB. Zahlenfelder sind editierbar; Doppelklick setzt den Regler auf 0 dB. RESET löscht nur den flüchtigen Maximalwert.

Der Resize-Griff rechts unten erlaubt kontinuierliche, proportionale Skalierung von 75 bis 200 % (495–1320 logische Pixel). Die Standardhöhe bleibt 660 Pixel, die Breite sinkt von 900 auf 660. Das gesamte Layout einschließlich Schriften und Reglern skaliert gemeinsam. Die letzte Größe bleibt beim Wiederöffnen erhalten und wird im Plugin-Zustand des DAW-Projekts gespeichert. Auf kleineren Bildschirmen wird eine restaurierte Größe passend begrenzt. OS-/Host-HiDPI wird zusätzlich berücksichtigt.

Der Signalmonitor vergleicht den Eingang **nach INPUT GAIN, vor Clipping** mit dem begrenzten Ausgang. L/R werden als gemeinsame Min/Max-Hüllkurve dargestellt. Goldene ±Ceiling-Linien, aktuelle Clip-Aktivität in dB oberhalb der Ceiling und MAX CLIP bleiben funktional wie in 0.1. Die lineare Darstellung zeigt ±1,6; größere Eingangspeaks liegen außerhalb des Fensters. Numerische Aktivitätswerte werden davon unabhängig berechnet.

Kein Lookahead, Oversampling, Soft Clipping, Attack/Release oder automatischer Gain. **0 Samples tatsächliche und gemeldete Zusatzlatenz.** Neutrales Gain lässt Samples unterhalb der Ceiling bitgleich. Die Grenze betrifft Sample Peaks; rekonstruierte True Peaks können darüber liegen. Änderungen der Klangparameter gelten ohne Glättung ab dem nächsten Audioblock.

## Native Präsentationsaufnahmen mit v-Präfix

[75 % / Minimum](docs/presentation/Stromclip-v1.0-75.png) · [100 % / Standard](docs/presentation/Stromclip-v1.0-100.png) · [125 %](docs/presentation/Stromclip-v1.0-125.png) · [150 %](docs/presentation/Stromclip-v1.0-150.png) · [200 % / Maximum](docs/presentation/Stromclip-v1.0-200.png) · [Standard mit 2× Pixeldichte](docs/presentation/Stromclip-v1.0-100-HiDPI.png).

Neu aus dem tatsächlichen nativen Windows-Editor gerendert, mit genau einer temporären Caption-Korrektur gegenüber v1.0: 1.0 → v1.0. Synthetisches Testsignal, Input +6 dB / Ceiling −6 dBFS. Keine Bildretusche; keine neue Plugin-Binärdatei veröffentlicht. [Aufnahmen und Herkunft](docs/presentation/README.md).

Die [originalen Aufnahmen des ausgelieferten Release-Builds](https://github.com/StromschlagProductions/Stromclip-vst/releases/download/v1.0/Stromclip-v1.0-100.png), Archive und Prüfsummen bleiben unverändert. Neue LIVE-SERIES-Produkte verwenden gemäß [Designsystem](docs/LIVE-SERIES-DESIGN.md#verbindliche-versionsdarstellung-in-der-fußzeile) von Anfang an **v0.1 DEV**, **v1.0** usw.

## Bauen und prüfen

CMake ≥3.22, C++17; Windows: Visual Studio mit C++ Desktop-Workload.

```sh
cmake -S . -B build -A x64
cmake --build build --config Release --parallel 3
ctest --test-dir build -C Release --output-on-failure -V
python tools/check_compatibility.py build/Stromclip_artefacts/Release/VST3/Stromclip.vst3/Contents/Resources/moduleinfo.json
```

JUCE 8.0.9 ist auf Commit und Archivhash gepinnt. Das Quellpaket enthält JUCE und baut ohne weiteren Framework-Download. Optional `-DSTROMCLIP_JUCE_PATH=/pfad/zu/JUCE`. Ergebnis: `build/Stromclip_artefacts/Release/VST3/Stromclip.vst3`. Statische MSVC-Laufzeit, kein separates VC++-Redistributable.

Portable DSP-Prüfung ohne JUCE:

```sh
cmake -S . -B build-dsp -DAUDIO_DSP_ONLY=ON -DCMAKE_BUILD_TYPE=Release
cmake --build build-dsp
ctest --test-dir build-dsp --output-on-failure -V
```

CI: native Windows-/Linux-Builds, DSP-/Prozessor-/GUI-Tests, pluginval Strictness 8 auf beiden Plattformen, sechs echte Windows-GUI-Aufnahmen und separate ASan-/UBSan-Tests. Kompatibilitätsprüfung schützt den abgenommenen DSP, Audio-Wrapper, Original-Logo und die alten IDs. Die Veröffentlichung ist separat und ausdrücklich freigegeben; ihr Gate verlangt drei vollständig erfolgreiche CI-Jobs desselben Produkt-Commits.

[Technik](docs/TECHNIK.md) · [LIVE SERIES Referenzstandard](docs/LIVE-SERIES-DESIGN.md) · [GUI-Wiederverwendung](docs/LIVE-SERIES-GUI-REUSE.md) · [Grundlagen](docs/GRUNDLAGEN.md) · [Lizenzhinweise](THIRD_PARTY.md).

0.1 wurde nach Rückmeldung des Auftraggebers erfolgreich in Studio One Pro 8 praktisch getestet. Für 1.0 werden die automatisierten Nachweise gesondert dokumentiert; eine eigene zusätzliche Studio-One-Sitzung wird nicht behauptet. Keine Homepage- oder Bundle-Änderung.

Produkttitel: eingebettetes **Selawik Bold 1.01**, unverändert unter SIL OFL 1.1. [Typografierecherche und verbindliche Entscheidung](docs/PRODUKTTYPOGRAFIE.md) · [Font-Herkunft](Assets/fonts/ORIGIN.md). Funktionale Schriftrollen bleiben unverändert.
