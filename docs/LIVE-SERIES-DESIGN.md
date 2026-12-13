# LIVE SERIES · Designsystem 1.0

Gültig für STROMCLIP, später STROMVOICE und STROMFINAL. Leitmotiv: dunkles ruhiges Metallgehäuse, warme goldene Bedienakzente, gedämpfte grüne Ausgangssignale. Herstelleridentität und Produktidentität bleiben getrennt.

| Rolle | HEX | Verwendung |
|---|---|---|
| Gehäuse | #15191E | Grundfläche |
| Display | #090D11 | Signalmonitor und Statusfelder |
| Bedienelement | #272D34 | Knöpfe, Taster und inaktive Balken |
| Gold | #E0AA5A | Position, Produktsymbol, Ceiling |
| Aktive Auswahl | #76542C | Auswahlflächen künftiger Serienprodukte |
| Signalgrün | #77C4A2 | Ausgangshüllkurve |
| Statusgrün | #79D5A0 | Latenzstatus |
| Dynamik / Clip | #D6A057 | Aktivitätswert und Balken |
| Sekundärtext | #AAB4BE | Einheiten und Erläuterung |
| Haupttext | #EEEEEE | Produktname und Bedienelemente |
| Rahmen | #39434D | Trennung, Displayraster, Kanten |
| Analoge Fläche | #C6B99B | Reserve für künftige analoge Instrumente |
| Eingang Graublau | #8296A8 | Eingangshüllkurve; ergänzende Serienfarbe |

## Aufbau

Native Editorfläche 900 × 660 logische Pixel, OS-/Host-HiDPI-Skalierung. Keine frei veränderliche Fenstergröße in 0.1. Außenabstand 28 px, 9-px-Radien für Displays, 1-px-Rahmen. Kopf 144 px, Monitor y=154…389, Bedienbereich y=405…574, Max-/Resetzeile y=580…620, Fuß ab y=632. Große freie Flächen trennen Funktionen, keine Schmuckelemente im Signalpfad.

Kopf: originales helles Stromschlag-Audio-Logo (85 px) links, Herstellername, separates goldenes Produktsymbol, Produktname 38 px fett, Untertitel 12 px. Rechts Statusgrün mit `ZERO LATENCY`, `0 SAMPLES / 0.00 ms`. Logo unverändert aus vorhandenem Projekt übernommen, keine Ersetzung durch ein Icon.

Monitor: dunkles feines Raster, graublauer Eingang nach Input Gain, grüner Ausgang, gestrichelte goldene ±Ceiling. Legende und Einheit werden ausgeschrieben; Farbe ist nicht das einzige Unterscheidungsmerkmal. Historie enthält L/R-Min/Max, keine erfundene Einzelkanalwelle. Die Bildschirmdarstellung ist ausdrücklich linear.

Bedienung: genau zwei 104-px-Drehregler mit dezenter Schattierung, Metallkante, dunklem Kern, goldenem radialen Positionsstrich und zurückhaltendem Wertebogen. Beschriftung 12 px fett. Editierbarer Wert 112 × 28 px, Doppelklick 0 dB. Drehregler bieten native Tastaturbedienung und Hostgesten über JUCE-Attachments. Aktivität rechts mit großem Wert, Einheit und segmentiertem Balken. MAX CLIP und RESET bilden eine eigene schmale Zeile.

Typografie: native serifenlose JUCE-Systemschrift. Produkt 38, Aktivität 53, Maximum 21, Hauptlabels 12, Technik-/Fußtext 10–11 logische Pixel. Hauptwerte haben hohen Kontrast. Footers: LIVE SERIES links, DEV-Version mittig, Format und Hersteller rechts. Kein dominantes Orange.

## Produktsymbole und Wiederverwendung

| Produkt | Lucide-Bezug | Bedeutung |
|---|---|---|
| STROMCLIP | audio-waveform | direkte Peak-Bearbeitung |
| STROMVOICE | mic | Sprecherkanal |
| STROMFINAL | sliders-horizontal | Mixabschluss |

STROMCLIP zeichnet den 24er-Lucide-Wellenformpfad als goldene Linien; die ISC-Lizenz ist in `Assets/LUCIDE-LICENSE` enthalten. Andere Produkticons sind für spätere Implementierungen vorgesehen, nicht als zusätzliche Elemente in STROMCLIP.

`Source/LiveSeries.h` zentralisiert die vollständige Palette, Panel-/Textzeichnung, Produktsymbol und Rotary-LookAndFeel. Wiederverwendung erfolgt ohne DSP-Abhängigkeit. Neue Produkte sollen dieselben Rollen, Abstände und Zustände verwenden, aber ihre eigene reduzierte Bedienstruktur erhalten. Änderungen am Designsystem künftig versionsweise dokumentieren.
