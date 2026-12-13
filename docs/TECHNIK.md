# Technische Dokumentation · Stromclip 1.0

## Signalweg und Genauigkeit

Pro Kanal und Sample: `y[n] = clamp(x[n] * 10^(gain/20), -limit, +limit)`. Das Signal hat keinerlei zeitlichen Speicher. Float32- und Float64-Hostverarbeitung werden unterstützt. Die mathematische Ceiling wird bei Bedarf zum nächstkleineren repräsentierbaren Samplewert gerundet; dadurch überschreitet auch die Rundung die eingestellte Grenze nicht. Genau an der Grenze bleibt das Sample erhalten. Bei Gain 0 und innerhalb der Grenze wird das originale Sample direkt zurückgegeben, einschließlich negativem Nullwert und Subnormalwerten. Kein Flush-to-zero im Plugin gesetzt.

NaN und ±Inf am Eingang werden auf 0 gesetzt. Endliche extreme Eingänge werden auf ±Ceiling begrenzt, auch bei Überlauf der Zwischenmultiplikation. Die Aktivität wird aus dem Betrag des endlichen Eingangssamples im logarithmischen Raum ermittelt und bleibt auch für extreme Float64-Werte endlich. Ungültige Gain-/Ceilingwerte fallen auf 0 dB zurück; endliche Parameter außerhalb des Bereichs werden begrenzt.

## Latenz und Automation

Kein Lookahead, Oversampling, Filter, Delay, Attack/Release, Soft Clipping oder automatischer Gain. `setLatencySamples(0)` in Konstruktor und Vorbereitung. Tail 0. Beide Parameter werden zu Beginn jedes Audioblocks atomar gelesen und gelten sofort für diesen Block. Host-Punkte innerhalb eines Blocks werden vom JUCE-Wrapper nach dessen Konvention behandelt; keine eigene Garantie samplegenauer Automation. Keine Parameterglättung: abrupte Änderungen können hörbare Sprünge erzeugen. Das ist eine bewusste Folge der verlangten unmittelbaren Hard-Clip-Verarbeitung.

Die gemessene Zusatzlatenz wird unabhängig von der Host-Meldung durch Impulse an verschiedenen Blockpositionen und Blockgrößen nachgewiesen. Geräte-, Treiber- und Hostlatenz sind davon getrennt.

## Audio-/GUI-Trennung

`Clipper.h` enthält den unabhängigen DSP-Kern. Der Audio-Thread allokiert nicht, nimmt keinen Lock und sendet keine GUI-Nachrichten. Die Visualisierung sammelt Min/Max-Hüllkurven beider Kanäle in rund 1,33-ms-Fenstern. Feste SPSC-Ringqueue: 2048 Einträge, Acquire/Release-Atomics, bei vollem Speicher wird nur das neue Anzeigefenster verworfen. Ein statischer Compile-Test verlangt lockfreie native Atomics. Geschlossener Editor deaktiviert das Sammeln. Der GUI-Timer liest mit 30 Hz; Audio wartet niemals auf ihn.

Die Ausgabe des Monitors ist keine zusätzliche Audiosignalverzögerung. Das Display zeigt 560 Hüllkurvenfenster, bei 48 kHz rund 0,747 s. Bei sehr kleinen Sampleraten verändert die ganzzahlige Fensterlänge diesen Zeitbereich etwas. Display-Signalbegrenzung auf ±32 dient nur der Koordinatenstabilität; sichtbar sind ±1,6. Die goldenen Linien folgen der aktuellen Ceiling, ältere Wellenzüge behalten ihren historischen Pegel.

Clip Activity ist der größte logarithmische Überhang vor der Begrenzung im letzten GUI-Intervall. MAX wird im Audio-Thread gehalten und atomar publiziert. RESET wirkt sofort auf die Anzeige und wird spätestens zu Beginn des nächsten Blocks vom Audio-Thread übernommen. Ein zeitgleich laufender Block kann bis dahin kurz seinen alten Wert publizieren. Keine Wirkung auf Gain, Ceiling oder Audiodaten. Die Anzeigen haben keine Attack-/Release-Verarbeitung im Audio.

## Host-Integration und Zustand

Gleiche Ein-/Ausgangsbusse, ausschließlich Mono oder Stereo. Kein MIDI, kein Sidechain, keine zusätzlichen Klangparameter. Stabile Parameter-IDs `inputGain` und `ceiling`, Versionshinweis 1. Hersteller-ID `Strm`, Plugin-ID `Stcl`, Bundle-ID `audio.stromschlag.stromclip`. Hostseitiger Bypass liegt außerhalb der aktiven Clipping-Verarbeitung und kann unbeschnittenes Audio durchlassen.

Der JUCE-APVTS-Zustand verwendet `STROMCLIP_STATE` und Schema 1. Vor dem Recall werden Typ, Länge, Schema und Vollständigkeit sowie endliche, zulässige Parameterwerte geprüft. Beschädigter/unbekannter Zustand lässt den aktuellen Klangzustand erhalten. Fensterbreite und -höhe werden als uiW/uiH außerhalb der Klangparameter gespeichert. Beide folgen dem festen Seitenverhältnis 1:1. Alte Zustände ohne Größenattribute verwenden 660 × 660. Ungültige UI-Größen fallen auf den Standard zurück oder werden begrenzt. Maximum und Verlauf werden nicht gespeichert. Speichern/Recall erfolgen über den Hostzustand; während `processBlock` wird kein XML verarbeitet.

## Plattformen

C++17/JUCE 8.0.9, Windows x64 VST3 als erstes Ziel. Statische MSVC-Laufzeit. Quellarchitektur und DSP sind auf Linux/macOS ausgelegt; ausgelieferte Binärdatei ist ausschließlich Windows. Portierung bedeutet zusätzliche native Builds und Hosttests, keine andere DSP-Logik.

Die Buildkonfiguration verwendet GCC/Clang `-ffp-contract=off` beziehungsweise MSVC `/fp:precise`. Automatische FMA-Kontraktion kann in der unveränderten JUCE-Parameter-Rasterung `-24 + 0.01 * 2400` einen kleinen Rest statt exakt 0 dB erzeugen. Das wurde mit aktivierter FMA-Unterstützung reproduziert (−0,000000536442 statt 0). Getrennte Rundung entspricht dem akzeptierten Windows-Build und erhält den bitgleichen Neutralpfad auch auf neueren Linux-Compilern. Engine, Parameterbereiche und Audio-Callback bleiben unverändert; der echte Prozessortest verlangt zusätzlich exakt 0 dB in beiden Rohparametern.


## GUI-Skalierung und Wiederherstellung

Standard 660 × 660 logische Pixel, zulässige Skalierung 75–200 % (495–1320). Ein sichtbarer goldgrauer JUCE-Resize-Griff verändert die Größe kontinuierlich. Der Bounds-Constrainer hält das Seitenverhältnis 1:1. Alle eigenen grafischen Elemente und Eingabekomponenten liegen auf einer 660er-Inhaltsfläche, die gemeinsam mit einem gleichmäßigen AffineTransform skaliert wird. Die Host-/HiDPI-Transformation des Editors bleibt unangetastet. Der native Resize-Griff bleibt als gut treffbares Host-Bedienelement in logischer Standardgröße.

Die UI-Größe wird atomar im Prozessor gehalten und beim Speichern als Nichtparameterzustand serialisiert. Größenänderungen melden dem Host eine Nichtparameteränderung. Beim Wiederöffnen und bei Recall wird die gespeicherte Größe unter Berücksichtigung der aktuellen logischen Bildschirmarbeitsfläche restauriert. 64 Pixel Reserve berücksichtigen Hostrahmen und Bildschirmleisten. Das Mindestmaß bleibt 495 Pixel; bei noch kleineren Arbeitsflächen wird keine vollständige Sichtbarkeit zugesichert. Der GUI-Timer berücksichtigt bei einem tatsächlichen Editor-Peer auch Änderungen der Bildschirmarbeitsfläche und überträgt einen während der Wiedergabe geladenen Größenwert auf den Message-Thread; der Audio-Callback liest keinerlei UI-Größen.

Die Entwicklung orientiert sich an Gale/Tumult (skalierte Inhaltsfläche, fester Aspekt, UI-Größe im Zustand). Der Bereich beginnt hier bei 75 % statt 50 %, um die bereits kritisierte Kleinschrift nicht unnötig weiter zu verkleinern; das Maximum beträgt 200 %. Alle Schriften und Vektorelemente werden in Zielauflösung gezeichnet. Nur das unveränderte Herstellerlogo bleibt an seine ursprüngliche Rasterauflösung gebunden.

Der Produktname lautet für Host, VST3-Metadaten und Dateien Stromclip. Der gestalterische GUI-Titel STROMCLIP bleibt bestehen. Manufacturer Strm, Plugin Stcl, Bundle-ID, beide VST3-CIDs, Parameter-IDs und Schema 1 bleiben unverändert. tools/check_compatibility.py schützt den alten DSP- und Audio-Wrapper-Stand und die ursprüngliche Logo-Datei gegen versehentliche Änderungen.


## Release 1.0 und Referenzkomponenten

Der abgenommene DSP und der eigentliche Audio-Wrapper bleiben unverändert. Gegenüber dem akzeptierten 0.2-Layout wird die gemeinsame Kopf-Mittelachse korrigiert, die freigegebene Produktschrift Selawik Bold eingebettet und die Produktversion auf 1.0 gesetzt. Die feste Achse y=67,5 richtet Logo, Produktsymbol, Titel und das gemeinsame Statusfeld aus. Die Implementierung des Feldes liegt wiederverwendbar in live::ZeroLatencyBadge.

Die technische Übernahmeanleitung für Stromvoice, Stromspacer und Stromfinal steht in LIVE-SERIES-GUI-REUSE.md. Andere Produkte erhalten eigene Plugin-/Parameter-IDs; die Identitäten von Stromclip werden niemals neu vergeben.

Der administrative Standardbranch kann mit der derzeitigen GitHub-Anbindung nicht geändert werden (HTTP 403). Maßgeblich für dieses Release sind deshalb ausdrücklich der unveränderliche Tag v1.0, der geprüfte Release-Commit und die dort verlinkten Assets, nicht der ältere Standardbranch dev/0.1.

Die verbindliche Produkttypografie und tatsächliche Referenzrecherche stehen in [PRODUKTTYPOGRAFIE.md](PRODUKTTYPOGRAFIE.md). Nur Produkttitel verwenden die eingebettete Schrift; Funktionslabels und DSP bleiben davon unabhängig.
