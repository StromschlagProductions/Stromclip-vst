# STROMCLIP 0.1 DEV

**Stromschlag Audio · LIVE SERIES**  
ZERO LATENCY · INTELLIGENT PROCESSING · SIMPLE CONTROL

Ein eigenständiger digitaler Hard Clipper für Live-Musik, Moderation, Gesang und Monitoring. Windows x64 · VST3. Genau zwei automatisierbare Parameter: **INPUT GAIN −24…+24 dB** und **CEILING −24…0 dBFS**, beide standardmäßig 0 dB.

![Echte Plugin-Oberfläche](docs/STROMCLIP-0.1-DEV.png)

Das verstärkte Eingangssignal wird sampleweise auf die positive und negative Ceiling begrenzt. Ohne Lookahead, Oversampling, Soft Clipping, Attack/Release oder automatische Lautheitskorrektur. Unterhalb der Grenze bleibt das Signal bei 0 dB Input Gain bitgleich. **0 Samples tatsächliche Zusatzlatenz und 0 Samples Host-Meldung.** Die Grenze betrifft digitale Sample Peaks; rekonstruierte True Peaks können darüber liegen. Starkes Hard Clipping erzeugt die dafür typischen Oberwellen und kann hörbar verzerren.

Die Anzeige vergleicht den Eingang **nach INPUT GAIN, vor Clipping** mit dem Ausgang. L/R werden als gemeinsame Min/Max-Hüllkurve dargestellt. Goldene Linien zeigen die aktuelle ±Ceiling, Clip Activity den höchsten Überhang im letzten Anzeigeintervall. MAX CLIP hält den stärksten Überhang seit Start bzw. RESET. Anzeigen beeinflussen das Audiosignal nicht.

## DEV-Downloads

- [Windows x64 VST3](https://raw.githubusercontent.com/StromschlagProductions/Stromclip-vst/dev/0.1/downloads/STROMCLIP-0.1-DEV-Windows-x64-VST3.zip)
- [Vollständiger Quellcode einschließlich JUCE](https://raw.githubusercontent.com/StromschlagProductions/Stromclip-vst/dev/0.1/downloads/STROMCLIP-0.1-DEV-Source.zip)
- [SHA256-Prüfsummen](downloads/SHA256SUMS.txt)

Die Downloads sind Entwicklungspakete im Repository, keine offiziellen Releases. Der vollständige Quellcode gehört zum Binärpaket. Maßgeblich sind der in `docs/BUILDINFO.json` genannte native Build und das [Testprotokoll](docs/TESTPROTOKOLL.md).

## Installation und Benutzung

1. `STROMCLIP-0.1-DEV-Windows-x64-VST3.zip` entpacken.
2. Den vollständigen Ordner `STROMCLIP.vst3` nach `C:\Program Files\Common Files\VST3\` kopieren. Der Ordner enthält `Contents\x86_64-win\STROMCLIP.vst3` und Ressourcen. Nicht nur die innere Binärdatei kopieren.
3. Studio One Pro 8 neu starten bzw. Plugins neu einlesen. Unter **Stromschlag Audio → STROMCLIP** als Insert auf einer Mono- oder Stereospur einsetzen.
4. Zunächst Input Gain bei 0 dB lassen und die Ceiling einstellen. Input Gain bei Bedarf erhöhen. Doppelklick auf einen Regler setzt ihn auf 0 dB; Zahlenfelder sind editierbar.
5. RESET löscht nur den Maximalwert. Host-Automation und Projekt-Recall speichern beide Klangparameter. Der Peak-Speicher ist flüchtig.

Der Signalmonitor skaliert linear auf ±1,6; größere Eingangspeaks liegen außerhalb des Fensters. Aktivitätswerte werden unabhängig davon berechnet. Bei gestoppter Wiedergabe zeigt die Aktivitätsanzeige 0, MAX bleibt erhalten.

## Bauen und prüfen

CMake ≥3.22, C++17, unter Windows Visual Studio 2022/2026 mit C++ Desktop-Workload:

```sh
cmake -S . -B build -A x64
cmake --build build --config Release --parallel 3
ctest --test-dir build -C Release --output-on-failure -V
```

JUCE 8.0.9 wird auf einen festen Commit gepinnt geladen; optional `-DSTROMCLIP_JUCE_PATH=/pfad/zu/JUCE`. Ergebnis: `build/Stromclip_artefacts/Release/VST3/STROMCLIP.vst3`. Die Windows-Laufzeit wird statisch eingebunden. Keine zusätzliche Klangbibliothek.

Portable Tests ohne JUCE:

```sh
cmake -S . -B build-dsp -DAUDIO_DSP_ONLY=ON -DCMAKE_BUILD_TYPE=Release
cmake --build build-dsp
ctest --test-dir build-dsp --output-on-failure -V
```

Die CI erstellt ausschließlich DEV-Artefakte, niemals Releases, Tags oder Homepage-Änderungen. Sie prüft DSP, echten JUCE-Prozessor und pluginval Strictness 8 und rendert den Screenshot aus dem echten Editor.

Technik: [Architektur](docs/TECHNIK.md) · [Designsystem](docs/LIVE-SERIES-DESIGN.md) · [Testprotokoll](docs/TESTPROTOKOLL.md) · [Projektgrundlagen](docs/GRUNDLAGEN.md) · [Lizenzhinweise](THIRD_PARTY.md).

0.1 DEV ist ein Entwicklungspaket. Studio One Pro 8 und reale Audiohardware müssen ergänzend im Zielstudio geprüft werden. Keine offizielle Veröffentlichung und keine Bundle-Integration.
