# Stromclip 0.2 DEV

**Stromschlag Audio · LIVE SERIES**  
ZERO LATENCY · INTELLIGENT PROCESSING · SIMPLE CONTROL

Digitaler Hard Clipper für Windows x64 · VST3. Die Audioverarbeitung aus 0.1 ist funktional abgenommen und **unverändert**. Neu in 0.2: 26,7 % schmaleres Standardfenster, größere Beschriftungen, freies proportionales Vergrößern und Verkleinern am sichtbaren Resize-Griff und gespeicherte Fenstergröße. Der Name in DAW, VST3 und Download lautet **Stromclip**; der gestalterische GUI-Titel bleibt STROMCLIP.

![Stromclip – Standardgröße](docs/Stromclip-0.2-DEV-100.png)

## DEV-Downloads

- [Windows x64 VST3](https://raw.githubusercontent.com/StromschlagProductions/Stromclip-vst/dev/0.2/downloads/Stromclip-0.2-DEV-Windows-x64-VST3.zip)
- [Vollständiger Quellcode inklusive JUCE](https://raw.githubusercontent.com/StromschlagProductions/Stromclip-vst/dev/0.2/downloads/Stromclip-0.2-DEV-Source.zip)
- [SHA256-Prüfsummen](downloads/SHA256SUMS.txt)

Entwicklungspakete im Repository, keine offiziellen Releases. Die ältere 0.1 bleibt im bisherigen Branch und als Download erhalten. [Buildstand](docs/BUILDINFO.json) · [Testprotokoll](docs/TESTPROTOKOLL.md).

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

## Echte Editor-Screenshots

[75 % / Minimum](docs/Stromclip-0.2-DEV-75.png) · [100 % / Standard](docs/Stromclip-0.2-DEV-100.png) · [125 %](docs/Stromclip-0.2-DEV-125.png) · [150 %](docs/Stromclip-0.2-DEV-150.png) · [200 % / Maximum](docs/Stromclip-0.2-DEV-200.png) · [Standard mit 2× Pixeldichte](docs/Stromclip-0.2-DEV-100-HiDPI.png).

Gerendert aus dem tatsächlichen Plugin-Editor, synthetisches Testsignal, Input +6 dB / Ceiling −6 dBFS. Keine nachgezeichneten Mockups.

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

CI: nativer Windows-Build, DSP-/Prozessor-/GUI-Tests, pluginval Strictness 8, sechs echte GUI-Aufnahmen und separate Linux-Sanitizer-Tests. Kompatibilitätsprüfung schützt den abgenommenen DSP, Audio-Wrapper, Original-Logo und die alten IDs. DEV-Paketierung erzeugt keine Releases oder Tags.

[Technik](docs/TECHNIK.md) · [LIVE SERIES Designsystem 1.1](docs/LIVE-SERIES-DESIGN.md) · [Grundlagen](docs/GRUNDLAGEN.md) · [Lizenzhinweise](THIRD_PARTY.md).

0.1 wurde nach Rückmeldung des Auftraggebers erfolgreich in Studio One Pro 8 praktisch getestet. Für 0.2 werden die automatisierten Nachweise gesondert dokumentiert; eine eigene zusätzliche Studio-One-Sitzung wird nicht behauptet. Keine Homepage- oder Bundle-Änderung.
