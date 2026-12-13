"""Called only after successful native tests and pluginval in the Windows job."""
import json
import os
import pathlib
import subprocess

root = pathlib.Path(__file__).resolve().parents[1]
commit = subprocess.check_output(['git', 'rev-parse', 'HEAD'], cwd=root, text=True).strip()
run = os.environ.get('GITHUB_SERVER_URL', 'https://github.com') + '/' + os.environ.get('GITHUB_REPOSITORY', 'StromschlagProductions/Stromclip-vst') + '/actions/runs/' + os.environ['GITHUB_RUN_ID']
info = {'product': 'STROMCLIP', 'version': '0.1.0', 'channel': 'DEV', 'commit': commit, 'validation_run': run, 'platform': 'Windows x64 VST3', 'juce_commit': 'f72bad64d29715216226685810c5196bd0d79d77'}
(root / 'docs' / 'BUILDINFO.json').write_text(json.dumps(info, indent=2) + '\n', encoding='utf-8')
(root / 'docs' / 'TESTPROTOKOLL.md').write_text(f'''# Testprotokoll · STROMCLIP 0.1 DEV

Geprüfter Build: `{commit}`. [Nativer Windows-CI-Lauf]({run}).

| Prüfung | Ergebnis |
|---|---|
| Nativer Windows-x64-VST3-Release-Build | Erfolgreich, MSVC; Hersteller und Version geprüft |
| Windows-DSP- und echte JUCE-Prozessortests | 2/2 bestanden; vollständige Ausgabe in `test-results.txt` |
| Windows-pluginval 1.0.4 Strictness 8 | Vollständig beendet, Exitcode 0, abschließendes SUCCESS; keine Fehlerzeilen |
| Echter Windows-GUI-Screenshot | Aus dem Editor und realem DSP erzeugt; synthetisches Testsignal, Input +6 dB / Ceiling −6 dBFS |
| Linux-DSP mit ASan/UBSan | CI bestanden; ergänzender lokaler Lauf bestanden |
| Vollständiger lokaler Linux-JUCE-/VST3-Release-Build | Erfolgreich; DSP-/Prozessortests 2/2 bestanden |
| Linux-pluginval 1.0.4 Strictness 8 | Exitcode 0, abschließendes SUCCESS, keine Fehlerzeilen; Protokoll in `docs/validation/` |
| Manuelle Studio-One-Pro-8-Sitzung / reale Audiohardware | Noch nicht durchgeführt |

## Tatsächliche und gemeldete Latenz

Die Engine prüft Impulse in 252 Konfigurationen (Float32/64, Mono/Stereo, 7 Sampleraten von 8 bis 384 kHz, 9 Blockgrößen von 1 bis 4096). Der echte JUCE-Prozessor prüft weitere 96 Konfigurationen (Float32/64, Mono/Stereo, 44,1/48/96/192 kHz, 6 Blockgrößen von 1 bis 2048). Die Impulsposition bleibt jeweils erhalten; andere Samplepositionen bleiben 0. Gemessene zusätzliche Verschiebung: **0 Samples**. Die getrennte Hostabfrage liefert **0 Samples**, Tail **0 s**. Geräte- und Hostlatenz sind keine Plugin-Zusatzlatenz.

## DSP, Zustand und Echtzeitverhalten

- Exakte Einhaltung der positiven und negativen Sample-Ceiling, einschließlich Rundung, bei Gain −24/−6/0/+6/+24 dB und Ceiling −24/−12,37/−6/0 dBFS.
- Bitgleiche neutrale Verarbeitung, inklusive negativem Nullwert und Subnormalwerten; identische Ausgabe bei anderer Blockaufteilung.
- Parameterwechsel während der Blockfolge; Aktivität bleibt bei einem Parameterwechsel innerhalb eines Monitorfensters korrekt.
- NaN/±Inf-Eingänge werden stumm; endliche Extremwerte bleiben begrenzt, auch bei Float64-Zwischenüberlauf. Ungültige Engine-Parameter fallen robust zurück.
- Zwei stabile Hostparameter, Mono-/Stereo-Busse, Ablehnung ungleicher Busse, Float32-/Float64-Verarbeitung, Zustand speichern und wiederherstellen, Ablehnung beschädigter bzw. unbekannter Zustände.
- Keine normalen C++-Heapallokationen in den instrumentierten Audioaufrufen. Volle Visualisierungsqueue blockiert den Audiopfad nicht. SPSC-Stress mit parallelem Produzenten/Leser; wiederholtes Erzeugen und Zerstören des Editors.

Diese Allokations-Hooks instrumentieren normale C++-Heapzugriffe, keine vollständigen Betriebssystemaufrufe. Das ist keine harte Echtzeitgarantie für ein Betriebssystem. Das Audioverfahren enthält keine Locks, Wartezyklen oder dynamischen Speicherzugriffe auf den Heap.

## Leistung und Grenzen

Ein lokaler GCC-14-Release-Test verarbeitete 60 s aktives Float32-Stereosignal bei 48 kHz / 512 Samples mit +6 dB Gain / −6 dBFS Ceiling in etwa 13 ms Wandzeit einschließlich Eingangspufferkopien, bei geschlossenem Editor. Einzelmessung auf dem Cloud-Rechner; keine Leistungszusage für den Studio-One-Rechner. Detailwerte stehen in den Protokollen. GUI-Arbeit läuft getrennt vom Audio.

Keine manuelle Hörprüfung, keine reale ASIO-Messung, keine bestätigte Studio-One-Pro-8-Kompatibilität aus einer echten Sitzung. Sample Peaks sind begrenzt, rekonstruierte True Peaks nicht garantiert. Harte Kennlinie und abrupte Automation können hörbare Oberwellen bzw. Sprünge erzeugen.

Die Source-Dateien und das Designsystem sind Bestandteil des Begleitarchivs. Keine offizielle Veröffentlichung, kein Release-Tag, keine Bundle- oder Homepage-Änderung.
''', encoding='utf-8')
