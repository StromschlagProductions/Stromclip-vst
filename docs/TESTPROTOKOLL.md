# Testprotokoll · STROMCLIP 0.1 DEV

Lokaler vollständiger JUCE-8.0.9-/Linux-VST3-Release-Build erfolgreich. DSP- und Prozessortests: 2/2 bestanden (0,68 s). Separater ASan-/UBSan-Lauf: 1/1 bestanden (0,33 s). Windows-/pluginval-Ergebnisse werden nach den tatsächlichen Läufen ergänzt. Die CI legt `test-results.txt` und vollständige `pluginval-logs` dem Windows-Paket bei. Der Screenshot wird aus dem echten Editor mit einem ausdrücklich synthetischen Testsignal erzeugt.

Geprüfte Eigenschaften: getrennte tatsächliche/gemeldete Latenz, Mono/Stereo, Float32/64, exakte Ceiling beider Vorzeichen, Gain, bitgleiche neutrale Verarbeitung, Sample-Rates und Blockgrößen, Blockautomation, Zustand/ungültiger Zustand, ungültige Samples, C++-Allokationsfreiheit während Verarbeitung, voller Anzeigespeicher, parallele SPSC-Nutzung, Editor-Lebenszyklus.

Noch kein manueller Test in Studio One Pro 8 und keine Messung mit realer Audiohardware. Native Hostlatenz durch Treiber/Host ist kein Plugin-Lookahead. Allokations-Hooks überwachen normale C++-Heapzugriffe, keine vollständigen Betriebssystemaufrufe. Harte Echtzeitgarantien für ein Betriebssystem ergeben sich daraus nicht.
