# FBTECH Music 0.6.0

DAW C++/JUCE per FBTECH Music con host VST3 e strumenti FBTECH nativi VST3 su Linux amd64.

**FBTECH Orchestra** usa FluidSynth e banche SF2 selezionabili. Include 128 programmi General MIDI con nomi italiani: pianoforti, organi, bassi, archi, fiati, ottoni e cori; modalità batteria GM; cinque accompagnamenti (ballata, pop, rock, dance, latino) sincronizzati al tempo del progetto e guidati dagli accordi MIDI ricevuti. La DAW espone il BPM e lo salva nel progetto.

**FBTECH Vocal FX** offre compressione, de-esser, eco, ambiente, doppia voce e mix stereo.

I plugin elaborano su CPU e non richiedono RTX. Il pacchetto propone `fluid-soundfont-gm`; sono selezionabili altre banche `.sf2`, secondo le relative licenze.

La pipeline `.github/workflows/build-linux.yml` compila in Debian 12 amd64 e produce `FBTECH-Music_0.6.0_amd64.deb`, installando DAW e VST3 in `/usr/lib/vst3`.
