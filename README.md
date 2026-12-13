# ASM-2 "Assembler" – sintetizator VST3 (JUCE 8)

Emulare software a sintetizatorului analogic ASM-2 (Elby Designs), conform panoului din poză
(„Assembler", custom made for Krazda / STRAT-1). Monofonic, MIDI in, 90+ parametri automatizabili.

## Build (Windows / macOS / Linux)
Necesită CMake ≥ 3.22, un compilator C++17 și acces la internet (JUCE se descarcă automat).

    cmake -B build -DCMAKE_BUILD_TYPE=Release
    cmake --build build --config Release

Cu o copie locală de JUCE (fără download): `cmake -B build -DCMAKE_BUILD_TYPE=Release -DJUCE_DIR=/cale/spre/JUCE`.

Fișierul `.vst3` este copiat automat în folderul VST3 al sistemului (dezactivare: `-DASM_COPY_PLUGIN=OFF`);
apare și un executabil Standalone pentru test rapid.

**Windows:** GitHub Actions (`.github/workflows/build-windows.yml`) compilează cu MSVC la fiecare push;
`ASM-2-Assembler-Windows.zip` (VST3 + Standalone) se descarcă din pagina run-ului → *Artifacts*.
Copiați `ASM-2 Assembler.vst3` în `C:\Program Files\Common Files\VST3`.

## Structura semnalului (patch „hard-wired" al panoului)
- **Glide**: lin/log, aplicat pe CV-ul tastaturii (GCV). Fiecare VCO are comutator GCV on/off.
- **VCO1/VCO2**: saw/tri/sine/pulse (polyBLEP), Freq (±24 semitonuri), Fine, PW + PWM (zgomot), Sync (Off / 1>2 / 2>1).
  - VCO1: Log FM de la VCO2-sine, ADSR1, S&H; Lin FM de la LFO1 (tri/sq) și ADSR1.
  - VCO2: Log FM de la VCO1-square, ADSR1, S&H; Lin FM de la LFO2 (tri/sq) și ADSR2.
- **Ring mod**: VCO1 saw × VCO2 sine, cu nivele Signal / Carrier.
- **VCF1** (state-variable 12 dB): Freq, Reso, mod LP→BP→HP→Notch continuu; intrări VCO1, VCO2, Noise, Ring;
  CV: GCV, ADSR1, VCO2 (+), LFO1 tri, Random (−, inversoare).
- **VCF2** (ladder 4 poli, saturare tanh, 2× oversampling intern): Freq, Emphasis; aceleași 4 intrări; CV: GCV, ADSR2.
- **Noise**: alb sau colorat (Blue / Red), Level; **Random** (zgomot filtrat ~3 Hz); **S&H** cu Rate.
- **LFO1/2**: 0.1–120 Hz, Tune, CV Level (urmărire tastatură), ieșiri tri/sq.
- **ADSR1/2**: curbe exponențiale, A 1 ms–5 s, D/R 1 ms–10 s, buton MANUAL (gate manual).
- **VCA1/2**: Level + 3 semnale (VCF1, VCF2, Ring cu semn −) + CV (ADSR2 / S&H, respectiv ADSR2 / LFO2 tri).

Sunet implicit: VCO1 saw → VCF1 (LP) → VCA1 controlat de ADSR2.

## Presupuneri / diferențe față de hardware
- Plăcuța de jack-uri (patch bay) nu e modelată; rutarea este fixă conform etichetelor de pe panou.
- Pe panou comutatorul SYNC are 2 poziții; aici am adăugat și „Off".
- Knob-ul INVERTER este interpretat ca atenuverter (−1…+1) pentru ieșirea S&H.
- Knob-ul RED din secțiunea S&H este interpretat ca „Red" al zgomotului colorat (ca BLUE).
- Sync-ul este band-limitat (polyBLEP pe reset-ul de fază, ieșirile VCO întârziate cu 1 eșantion).
- VCF2 auto-oscilează la Emphasis maxim (k până la 5.2, feedback compensat pe jumătate de eșantion).
- Parametrii continui sunt netezi (~10 ms) pentru automatizare fără trepte.
- Fără polifonie (ca originalul): ultima notă are prioritate, legato fără retrigger; pitch-bend ±2 semitonuri.
