# Stromclip 1.0 installieren und aktualisieren

Die vollständige Anleitung steht unter „Installation und bestehende Projekte“ in [README](../README.md) und in den [Release-Hinweisen](releases/1.0.md). Windows x64, VST3, primärer Zielhost Studio One Pro 8.

Kompletten Ordner Stromclip.vst3 nach `C:\Program Files\Common Files\VST3\` kopieren. Host vorher schließen, vorhandenen älteren Ordner sichern/entfernen, keine parallelen Kopien derselben Plugin-ID. Innerer Pfad: `Stromclip.vst3/Contents/x86_64-win/Stromclip.vst3`. Anschließend Host starten und ggf. neu einlesen. Kein separates VC++-Redistributable.

Alte Instanzen werden über unveränderte VST3-/Plugin-/Parameter-IDs erkannt. Alte Zustände ohne UI-Größe sind ladbar. Größe wird bei Bedarf auf die verfügbare logische Bildschirmfläche begrenzt. Bestehende Projekte vor Upgrades sichern. Host-Bypass kann unbeschnittenes Audio durchlassen. Begrenzung gilt für digitale Sample Peaks, nicht garantierte True Peaks.
