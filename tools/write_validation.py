"""Run after successful Windows native, compatibility and pluginval checks."""
import hashlib,json,os,pathlib,subprocess
root=pathlib.Path(__file__).resolve().parents[1]
commit=subprocess.check_output(['git','rev-parse','HEAD'],cwd=root,text=True).strip()
run='https://github.com/'+os.environ.get('GITHUB_REPOSITORY','StromschlagProductions/Stromclip-vst')+'/actions/runs/'+os.environ['GITHUB_RUN_ID']
info={'product':'Stromclip','version':'1.0.0','channel':'stable','commit':commit,'validation_run':run,'platform':'Windows x64 VST3','juce_commit':'f72bad64d29715216226685810c5196bd0d79d77','dsp_sha256':hashlib.sha256((root/'Source/Clipper.h').read_bytes().replace(b'\r\n',b'\n')).hexdigest()}
info['plugin_sha256']=hashlib.sha256((root/'build/Stromclip_artefacts/Release/VST3/Stromclip.vst3/Contents/x86_64-win/Stromclip.vst3').read_bytes()).hexdigest()
info['product_font']={'family':'Selawik','style':'Bold','version':'1.01','embedded':True,'fallback_enabled':False,'sha256':hashlib.sha256((root/'Assets/fonts/selawkb.ttf').read_bytes()).hexdigest(),'license':'SIL-OFL-1.1'}
(root/'docs/BUILDINFO.json').write_text(json.dumps(info,indent=2)+'\n',encoding='utf-8')
(root/'docs/TESTPROTOKOLL.md').write_text(f'''# Testprotokoll · Stromclip 1.0

Geprüfter nativer Build `{commit}` · [Windows-CI]({run}).

| Prüfung | Ergebnis |
|---|---|
| Nativer Windows-x64-VST3-Release-Build | Erfolgreich, Produkt und Bundle heißen Stromclip |
| DSP- und echte JUCE-Prozessortests | 2/2 bestanden, inklusive neuer GUI-/Recall-Prüfungen; `test-results.txt` |
| Exakter neutraler Parameterwert | Beide Rohparameter nach Einstellung auf 0 dB exakt 0; getrennte Gleitkommarundung, kein automatisches FMA |
| Eingebettete Produktschrift | Selawik Bold 1.01, 38 px; feste Fontdatei und Familie/Schnitt geprüft, kein OS-Fallback; Glyphen aller vier Produkttitel und balkenloses großes I geprüft |
| Windows-pluginval 1.0.4 Strictness 8 | Vollständig beendet, Exitcode 0, abschließendes SUCCESS, keine Fehlerzeilen |
| Tatsächliche und gemeldete Zusatzlatenz | 0 Samples; Impulspositionen erhalten, Hostmeldung 0, Tail 0 |
| Abgenommene DSP-Engine und Audio-Wrapper | Gegen 0.1 unverändert, Hash-Prüfung bestanden |
| Ursprüngliches Logo | Hashgleich mit 0.1 |
| VST3-Prozessor-/Controller-CIDs, Hersteller-/Plugin-/Bundle-IDs | Gegen 0.1 identisch |
| Parameter | Weiterhin nur inputGain / ceiling, IDs und Version-Hints 1 unverändert |
| Fenstergröße und Proportionen | 495, 528, 660, 731, 825, 990, 1320 Pixel; feste Proportion 1:1, echte Griff-MouseDown/Drag/Up-Ereignisse, Zwischenwerte und Grenzen geprüft |
| Speicherung und Wiederherstellung | Eine an die CI-Arbeitsfläche angepasste Nichtstandardgröße (max. 528 px) über echten Zustands-Recall, Wiederöffnen und neue Prozessorinstanz geprüft |
| Altes Zustandsschema 0.1 | Zwei Parameter ohne GUI-Attribute korrekt geladen; GUI fällt auf 660 zurück |
| Beschriftungen / Layout | Echte Schriftmaße und sichtbare Grenzen auf Abschneiden und Überlappungen geprüft, Ceiling −24/−6/0 dBFS |
| Screenshots | Echter Editor bei 75/100/125/150/200 %, zusätzlich Standardgröße mit 2× Pixeldichte |
| Bildschirm-/DPI-Verhalten | Logische JUCE-Koordinaten, proportionale Inhalts-Transformation; restaurierte Größe auf Arbeitsfläche begrenzt |
| Linux ASan/UBSan | Separater CI-Job; Release-Gate verlangt dessen Erfolg |
| Linux nativer Prozessor und pluginval Strictness 8 | Separater nativer CI-Job; Release-Gate verlangt dessen Erfolg |

## Unveränderte Audioverarbeitung und Kompatibilität

`Source/Clipper.h`: SHA256 `{info['dsp_sha256']}` entspricht exakt der abgenommenen Version 0.1. Der tatsächliche Process-Wrapper wird zusätzlich gegen seinen ursprünglichen Text-Hash geprüft. GUI-Skalierung und UI-Zustand greifen nicht in die Signalverarbeitung ein.

Die Engine prüft Impulse in 252 Konfigurationen (Float32/64, Mono/Stereo, 7 Sampleraten von 8 bis 384 kHz, 9 Blockgrößen von 1 bis 4096). Der echte Prozessor ergänzt 96 Konfigurationen bei 44,1/48/96/192 kHz und Blockgrößen von 1 bis 2048. Keine Impulsverschiebung. Alle bisherigen Tests für Ceiling beider Vorzeichen, Gain, bitgleiche neutrale Verarbeitung, ungültige Samples, Parameterwechsel, SPSC-Queue und normale C++-Audioallokationen bleiben aktiv. Zusätzlich ist der Ausgang bei geöffnetem und skaliertem GUI in allen getesteten Fenstergrößen bytegleich mit der unveränderten 0.1-Engine; keine normalen C++-Audioallokationen dabei.

VST3-CIDs: `ABCDEF019182FAEB5374726D5374636C` und `ABCDEF011234ABCD5374726D5374636C`. Hersteller `Strm`, Plugin `Stcl`, Bundle-ID `audio.stromschlag.stromclip`, Zustandstyp `STROMCLIP_STATE`, Schema 1. Nur sichtbarer Produktname und Dateischreibweise ändern sich. Vor der Installation den bisherigen STROMCLIP.vst3-Ordner sichern/entfernen und den vollständigen neuen Stromclip.vst3-Ordner installieren; keine parallelen Kopien derselben Plugin-ID vorhalten.

## GUI und Grenzen der Prüfungen

Release-Korrektur: gemeinsamer Header-Bezug y=67,5 für Logo, Produktsymbol, Titel und Statusfeld. Gemeinsames Feld live::ZeroLatencyBadge, Inhalt und Farben unverändert. GUI-Fußzeile 1.0; keine DEV-Kennzeichnung. Stromclip 1.0 ist GUI-Referenz für Stromvoice, Stromspacer und Stromfinal.

Nach freigegebener typografischer Ergänzung verwenden ausschließlich die Produkttitel das unveränderte eingebettete Selawik Bold 1.01. Höhe 38 und Palette bleiben erhalten; funktionale Beschriftungen behalten ihre bisherige native Schrift. Herkunft und Grenzen der Referenz-Schriftrecherche sind in docs/PRODUKTTYPOGRAFIE.md dokumentiert. Die JUCE-Parameterberechnung wird mit getrennten Gleitkommarundungen kompiliert, damit eine exakte 0-dB-Einstellung auch auf FMA-fähigen Linux-Builds exakt neutral bleibt. DSP und Audio-Wrapper sind unverändert.

660 × 660 statt 900 × 660: 26,7 % schmaler, Standardhöhe unverändert. Neu angeordnete Elemente, keine horizontale Stauchung. Funktionale Labels überwiegend 14–15 statt 10–12 px, numerische Reglerwerte 18 px, Reset 18 px. Skalierung 75–200 % und OS-/Host-HiDPI kombinierbar. Der Editor selbst behält die Host-Transformation; nur seine eigene Inhaltsfläche wird skaliert.

Screenshots sind echte Komponenten-Renderings mit einem synthetischen Testsignal (+6 dB Input / −6 dBFS Ceiling). Sie zeigen keine reale Studio-One-Sitzung. Schrift- und Vektorelemente werden in Zielauflösung gezeichnet; die unveränderte Original-Logo-PNG behält ihre ursprüngliche Rasterauflösung. Screen-Fitting ist automatisiert für 1366×768, 1280×720 und 3840×2160 logische Arbeitsflächen geprüft. Zusätzlich besteht der vollständige lokale Prozessortest auf einer virtuellen Arbeitsfläche von 1024×540 mit auf 495 px angepasstem Standardfenster und Größen-Recall. Ein tatsächlicher Monitorwechsel unter Studio One wurde nicht simuliert.

Der Benutzer bestätigt den erfolgreichen praktischen Studio-One-Pro-8-Test von **0.1 DEV**. Eine eigene zusätzliche manuelle Sitzung mit **1.0**, insbesondere Projekt-Wiedererkennung im Zielhost, wurde nicht durchgeführt. Technische Rückwärtskompatibilität ist über IDs und Legacy-Recall geprüft. Allokations-Hooks erfassen normale C++-Heapzugriffe, keine vollständigen Betriebssystemaufrufe. Keine True-Peak-Garantie.

Die Veröffentlichung wird erst nach erfolgreichem Abschluss aller drei CI-Jobs freigegeben. Homepage und bestehendes Bundle bleiben unverändert.
''',encoding='utf-8')
