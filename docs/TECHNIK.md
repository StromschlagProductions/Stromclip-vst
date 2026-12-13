# Technische Dokumentation · STROMCLIP 0.1 DEV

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

Der JUCE-APVTS-Zustand verwendet `STROMCLIP_STATE` und Schema 1. Vor dem Recall werden Typ, Länge, Schema und Vollständigkeit sowie endliche, zulässige Parameterwerte geprüft. Beschädigter/unbekannter Zustand lässt den aktuellen Klangzustand erhalten. Maximum und Verlauf werden nicht gespeichert. Speichern/Recall erfolgen über den Hostzustand; während `processBlock` wird kein XML verarbeitet.

## Plattformen

C++17/JUCE 8.0.9, Windows x64 VST3 als erstes Ziel. Statische MSVC-Laufzeit. Quellarchitektur und DSP sind auf Linux/macOS ausgelegt; ausgelieferte DEV-Binärdatei ist ausschließlich Windows. Portierung bedeutet zusätzliche native Builds und Hosttests, keine andere DSP-Logik.
