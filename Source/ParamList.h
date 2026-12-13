#pragma once
// X-macro lists: single source of truth for parameters (IDs == struct member names).
// X(id, "Name", min, max, default, skew)

#define ASM_FLOAT_PARAMS(X) \
  X(glide,        "Glide",              0.f, 1.f, 0.f, 1.f) \
  /* VCO 1 */ \
  X(vco1_freq,    "VCO1 Freq",        -24.f, 24.f, 0.f, 1.f) \
  X(vco1_fine,    "VCO1 Fine",         -1.f, 1.f, 0.f, 1.f) \
  X(vco1_logV2,   "VCO1 LogFM VCO2 Sine", 0.f, 1.f, 0.f, 1.f) \
  X(vco1_logAdsr, "VCO1 LogFM ADSR1",  0.f, 1.f, 0.f, 1.f) \
  X(vco1_logSH,   "VCO1 LogFM S&H",    0.f, 1.f, 0.f, 1.f) \
  X(vco1_linLfo,  "VCO1 LinFM LFO1",   0.f, 1.f, 0.f, 1.f) \
  X(vco1_linAdsr, "VCO1 LinFM ADSR1",  0.f, 1.f, 0.f, 1.f) \
  X(vco1_pwm,     "VCO1 PWM Depth",    0.f, 1.f, 0.f, 1.f) \
  X(vco1_pw,      "VCO1 Pulse Width", 0.02f, 0.98f, 0.5f, 1.f) \
  /* VCO 2 */ \
  X(vco2_freq,    "VCO2 Freq",        -24.f, 24.f, 0.f, 1.f) \
  X(vco2_fine,    "VCO2 Fine",         -1.f, 1.f, 0.f, 1.f) \
  X(vco2_logV1,   "VCO2 LogFM VCO1 Square", 0.f, 1.f, 0.f, 1.f) \
  X(vco2_logAdsr, "VCO2 LogFM ADSR1",  0.f, 1.f, 0.f, 1.f) \
  X(vco2_logSH,   "VCO2 LogFM S&H",    0.f, 1.f, 0.f, 1.f) \
  X(vco2_linLfo,  "VCO2 LinFM LFO2",   0.f, 1.f, 0.f, 1.f) \
  X(vco2_linAdsr, "VCO2 LinFM ADSR2",  0.f, 1.f, 0.f, 1.f) \
  X(vco2_pwm,     "VCO2 PWM Depth",    0.f, 1.f, 0.f, 1.f) \
  X(vco2_pw,      "VCO2 Pulse Width", 0.02f, 0.98f, 0.5f, 1.f) \
  /* Ring */ \
  X(ring_sig,     "Ring Signal (VCO1 Saw)",  0.f, 1.f, 0.7f, 1.f) \
  X(ring_car,     "Ring Carrier (VCO2 Sine)",0.f, 1.f, 0.7f, 1.f) \
  /* VCF 1 (state variable) */ \
  X(vcf1_freq,    "VCF1 Freq",         20.f, 20000.f, 3000.f, 0.3f) \
  X(vcf1_res,     "VCF1 Resonance",     0.f, 1.f, 0.1f, 1.f) \
  X(vcf1_mode,    "VCF1 Mode LP-BP-HP-Notch", 0.f, 3.f, 0.f, 1.f) \
  X(vcf1_in1,     "VCF1 In VCO1",       0.f, 1.f, 0.8f, 1.f) \
  X(vcf1_in2,     "VCF1 In VCO2",       0.f, 1.f, 0.f, 1.f) \
  X(vcf1_in3,     "VCF1 In Noise",      0.f, 1.f, 0.f, 1.f) \
  X(vcf1_in4,     "VCF1 In Ring",       0.f, 1.f, 0.f, 1.f) \
  X(vcf1_cvGcv,   "VCF1 CV1+ GCV",      0.f, 1.f, 0.f, 1.f) \
  X(vcf1_cvAdsr1, "VCF1 CV2+ ADSR1",    0.f, 1.f, 0.f, 1.f) \
  X(vcf1_cvVco2,  "VCF1 CV3+ VCO2",     0.f, 1.f, 0.f, 1.f) \
  X(vcf1_cvLfo1,  "VCF1 CV1- LFO1 Tri", 0.f, 1.f, 0.f, 1.f) \
  X(vcf1_cvRandom,"VCF1 CV2- Random",   0.f, 1.f, 0.f, 1.f) \
  /* VCF 2 (ladder) */ \
  X(vcf2_freq,    "VCF2 Freq",         20.f, 20000.f, 20000.f, 0.3f) \
  X(vcf2_emph,    "VCF2 Emphasis",      0.f, 1.f, 0.f, 1.f) \
  X(vcf2_in1,     "VCF2 In VCO1",       0.f, 1.f, 0.f, 1.f) \
  X(vcf2_in2,     "VCF2 In VCO2",       0.f, 1.f, 0.f, 1.f) \
  X(vcf2_in3,     "VCF2 In Noise",      0.f, 1.f, 0.f, 1.f) \
  X(vcf2_in4,     "VCF2 In Ring",       0.f, 1.f, 0.f, 1.f) \
  X(vcf2_cvGcv,   "VCF2 CV1 GCV",       0.f, 1.f, 0.f, 1.f) \
  X(vcf2_cvAdsr2, "VCF2 CV2 ADSR2",     0.f, 1.f, 0.f, 1.f) \
  /* Noise / S&H / Inverter */ \
  X(noise_blue,   "Noise Blue",         0.f, 1.f, 0.f, 1.f) \
  X(noise_red,    "Noise Red",          0.f, 1.f, 0.f, 1.f) \
  X(noise_level,  "Noise Level",        0.f, 1.f, 0.f, 1.f) \
  X(inverter,     "S&H Inverter",      -1.f, 1.f, 1.f, 1.f) \
  X(sh_rate,      "S&H Rate",          0.2f, 30.f, 4.f, 0.4f) \
  /* LFOs */ \
  X(lfo1_freq,    "LFO1 Freq",         0.1f, 120.f, 5.f, 0.3f) \
  X(lfo1_tune,    "LFO1 Tune",         -1.f, 1.f, 0.f, 1.f) \
  X(lfo1_cv,      "LFO1 CV Level (GCV)",0.f, 1.f, 0.f, 1.f) \
  X(lfo2_freq,    "LFO2 Freq",         0.1f, 120.f, 5.f, 0.3f) \
  X(lfo2_tune,    "LFO2 Tune",         -1.f, 1.f, 0.f, 1.f) \
  X(lfo2_cv,      "LFO2 CV Level (GCV)",0.f, 1.f, 0.f, 1.f) \
  /* ADSRs */ \
  X(adsr1_a,      "ADSR1 Attack",   0.001f, 5.f, 0.005f, 0.35f) \
  X(adsr1_d,      "ADSR1 Decay",    0.001f, 10.f, 0.3f, 0.35f) \
  X(adsr1_s,      "ADSR1 Sustain",     0.f, 1.f, 0.6f, 1.f) \
  X(adsr1_r,      "ADSR1 Release",  0.001f, 10.f, 0.3f, 0.35f) \
  X(adsr2_a,      "ADSR2 Attack",   0.001f, 5.f, 0.005f, 0.35f) \
  X(adsr2_d,      "ADSR2 Decay",    0.001f, 10.f, 0.3f, 0.35f) \
  X(adsr2_s,      "ADSR2 Sustain",     0.f, 1.f, 0.6f, 1.f) \
  X(adsr2_r,      "ADSR2 Release",  0.001f, 10.f, 0.3f, 0.35f) \
  /* VCA 1 */ \
  X(vca1_level,   "VCA1 Level",         0.f, 1.f, 0.f, 1.f) \
  X(vca1_vcf1,    "VCA1 Signal1+ VCF1", 0.f, 1.f, 0.8f, 1.f) \
  X(vca1_vcf2,    "VCA1 Signal2+ VCF2", 0.f, 1.f, 0.f, 1.f) \
  X(vca1_ring,    "VCA1 Signal1- Ring", 0.f, 1.f, 0.f, 1.f) \
  X(vca1_cvAdsr2, "VCA1 CV1 ADSR2",     0.f, 1.f, 1.f, 1.f) \
  X(vca1_cvSH,    "VCA1 CV2 S&H",       0.f, 1.f, 0.f, 1.f) \
  /* VCA 2 */ \
  X(vca2_level,   "VCA2 Level",         0.f, 1.f, 0.f, 1.f) \
  X(vca2_vcf1,    "VCA2 Signal1+ VCF1", 0.f, 1.f, 0.f, 1.f) \
  X(vca2_vcf2,    "VCA2 Signal2+ VCF2", 0.f, 1.f, 0.f, 1.f) \
  X(vca2_ring,    "VCA2 Signal1- Ring", 0.f, 1.f, 0.f, 1.f) \
  X(vca2_cvAdsr2, "VCA2 CV1 ADSR2",     0.f, 1.f, 0.f, 1.f) \
  X(vca2_cvLfo2,  "VCA2 CV2 LFO2 Tri",  0.f, 1.f, 0.f, 1.f) \
  X(master,       "Master Volume",      0.f, 1.f, 0.7f, 1.f)

// B(id, "Name", default)
#define ASM_BOOL_PARAMS(B) \
  B(glideLog,   "Glide Log (off = Lin)", 1.f) \
  B(vco1_gcv,   "VCO1 GCV",              1.f) \
  B(vco2_gcv,   "VCO2 GCV",              1.f) \
  B(vco1_lfoSq, "VCO1 LFO Square",       0.f) \
  B(vco2_lfoSq, "VCO2 LFO Square",       0.f) \
  B(noise_white,"Noise White (off = Coloured)", 1.f) \
  B(man1,       "ADSR1 Manual",          0.f) \
  B(man2,       "ADSR2 Manual",          0.f)

// C(id, "Name", default index)   (choice strings are added in PluginProcessor.cpp)
#define ASM_CHOICE_PARAMS(C) \
  C(vco1_wave, "VCO1 Waveform", 2.f) \
  C(vco2_wave, "VCO2 Waveform", 2.f) \
  C(sync,      "Sync",          0.f)
