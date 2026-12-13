#include "PluginEditor.h"

namespace {
const juce::Colour kSalmon(0xffe8695f), kBg1(0xff3a2a2c), kBg2(0xff1d1416), kKnob(0xff101010);
}

void AsmLookAndFeel::drawRotarySlider(juce::Graphics& g, int x, int y, int w, int h, float pos,
                                      float a0, float a1, juce::Slider&) {
  auto b = juce::Rectangle<float>((float) x, (float) y, (float) w, (float) h).reduced(4.f);
  const float r = std::min(b.getWidth(), b.getHeight()) * 0.5f;
  const auto c = b.getCentre();
  const float ang = a0 + pos * (a1 - a0);
  // tick ring
  g.setColour(kSalmon.withAlpha(0.7f));
  for (int i = 0; i <= 10; ++i) {
    const float a = a0 + (a1 - a0) * (float) i / 10.f;
    g.drawLine(c.x + std::sin(a) * (r + 1.f), c.y - std::cos(a) * (r + 1.f),
               c.x + std::sin(a) * (r + 4.f), c.y - std::cos(a) * (r + 4.f), 1.f);
  }
  g.setColour(kKnob);
  g.fillEllipse(c.x - r + 3.f, c.y - r + 3.f, 2 * r - 6.f, 2 * r - 6.f);
  g.setColour(juce::Colours::white.withAlpha(0.18f));
  g.drawEllipse(c.x - r + 3.f, c.y - r + 3.f, 2 * r - 6.f, 2 * r - 6.f, 1.f);
  g.setColour(kSalmon);
  g.drawLine(c.x + std::sin(ang) * (r * 0.25f), c.y - std::cos(ang) * (r * 0.25f),
             c.x + std::sin(ang) * (r - 4.f),   c.y - std::cos(ang) * (r - 4.f), 2.5f);
}

AsmEditor::Cell::Cell(juce::AudioProcessorValueTreeState& s, const Item& it) : apvts(s), item(it) {
  addAndMakeVisible(label);
  label.setText(it.label, juce::dontSendNotification);
  label.setJustificationType(juce::Justification::centred);
  label.setFont(juce::Font(juce::FontOptions(11.f, juce::Font::bold)));
  label.setColour(juce::Label::textColourId, kSalmon);
  label.setInterceptsMouseClicks(false, false);

  switch (it.kind) {
    case Kind::Knob:
      addAndMakeVisible(slider);
      slider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
      slider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
      slider.setRotaryParameters(juce::MathConstants<float>::pi * 1.2f, juce::MathConstants<float>::pi * 2.8f, true);
      slider.setPopupDisplayEnabled(true, true, nullptr);
      sa = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, it.id, slider);
      break;
    case Kind::Toggle:
      addAndMakeVisible(button);
      button.setButtonText(it.label);
      button.setClickingTogglesState(true);
      button.setColour(juce::TextButton::buttonColourId, juce::Colour(0xff2a1a1c));
      button.setColour(juce::TextButton::buttonOnColourId, juce::Colour(0xffc0392b));
      ba = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(apvts, it.id, button);
      label.setText("", juce::dontSendNotification);
      break;
    case Kind::Momentary:
      addAndMakeVisible(button);
      button.setButtonText("MANUAL");
      button.setColour(juce::TextButton::buttonColourId, juce::Colour(0xffc0392b));
      // onStateChange also fires on hover: only act on press/release, wrapped in a host gesture.
      button.onStateChange = [this] {
        const bool down = button.isDown();
        if (down == momentaryDown) return;
        momentaryDown = down;
        if (auto* p = apvts.getParameter(item.id)) {
          if (down) { p->beginChangeGesture(); p->setValueNotifyingHost(1.f); }
          else      { p->setValueNotifyingHost(0.f); p->endChangeGesture(); }
        }
      };
      label.setText("", juce::dontSendNotification);
      break;
    case Kind::Combo:
      addAndMakeVisible(combo);
      ca = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(apvts, it.id, combo);
      break;
  }
}

void AsmEditor::Cell::resized() {
  auto r = getLocalBounds();
  if (item.kind == Kind::Knob) {
    label.setBounds(r.removeFromBottom(20));
    slider.setBounds(r.reduced(4));
  } else {
    button.setBounds(8, 22, cellW - 16, 28);
    combo.setBounds(6, 22, cellW - 12, 26);
    label.setBounds(r.removeFromBottom(20));
  }
}

AsmEditor::AsmEditor(AsmProcessor& p) : juce::AudioProcessorEditor(&p), proc(p) {
  setLookAndFeel(&laf);
  auto K = [&](const char* id, const char* lbl, float c, float r) { cells.push_back(std::make_unique<Cell>(proc.apvts, Item{Kind::Knob, id, lbl, c, r})); };
  auto T = [&](const char* id, const char* lbl, float c, float r) { cells.push_back(std::make_unique<Cell>(proc.apvts, Item{Kind::Toggle, id, lbl, c, r})); };
  auto C = [&](const char* id, const char* lbl, float c, float r) { cells.push_back(std::make_unique<Cell>(proc.apvts, Item{Kind::Combo, id, lbl, c, r})); };
  auto M = [&](const char* id, float c, float r) { cells.push_back(std::make_unique<Cell>(proc.apvts, Item{Kind::Momentary, id, "", c, r})); };

  // GLIDE
  K("glide", "GLIDE", 0, 0); T("glideLog", "LOG", 0, 1);
  // VCO1 / VCO2
  K("vco1_freq", "FREQ", 1, 0); K("vco1_fine", "FINE", 2, 0); T("vco1_gcv", "GCV", 3, 0);
  K("vco2_freq", "FREQ", 1, 1); K("vco2_fine", "FINE", 2, 1); T("vco2_gcv", "GCV", 3, 1);
  C("sync", "SYNC", 4, 0.5f);
  // VCO1 modulation (cols 5-13, row 0)
  K("vco1_logV2", "VCO2 SIN", 5, 0); K("vco1_logAdsr", "ADSR1", 6, 0); K("vco1_logSH", "S&H", 7, 0);
  T("vco1_lfoSq", "LFO SQ", 8, 0); K("vco1_linLfo", "LFO1", 9, 0); K("vco1_linAdsr", "ADSR1", 10, 0);
  K("vco1_pwm", "PWM", 11, 0); K("vco1_pw", "PW", 12, 0); C("vco1_wave", "WAVE", 13, 0);
  // VCO2 modulation (row 1)
  K("vco2_logV1", "VCO1 SQR", 5, 1); K("vco2_logAdsr", "ADSR1", 6, 1); K("vco2_logSH", "S&H", 7, 1);
  T("vco2_lfoSq", "LFO SQ", 8, 1); K("vco2_linLfo", "LFO2", 9, 1); K("vco2_linAdsr", "ADSR2", 10, 1);
  K("vco2_pwm", "PWM", 11, 1); K("vco2_pw", "PW", 12, 1); C("vco2_wave", "WAVE", 13, 1);
  // NOISE / INV / S&H
  K("noise_blue", "BLUE", 14, 0); K("noise_level", "LEVEL", 15, 0);
  T("noise_white", "WHITE", 14, 1); K("noise_red", "RED", 15, 1);
  K("inverter", "INVERTER", 14, 2); K("sh_rate", "S&H RATE", 15, 2);
  // RING
  K("ring_sig", "SIGNAL", 0, 2); K("ring_car", "CARRIER", 1, 2);
  // VCF1
  K("vcf1_freq", "FREQ", 2, 2); K("vcf1_res", "RESO", 3, 2);
  K("vcf1_in1", "VCO1", 4, 2); K("vcf1_in2", "VCO2", 5, 2); K("vcf1_in3", "NOISE", 6, 2); K("vcf1_in4", "RING", 7, 2);
  K("vcf1_cvGcv", "GCV", 8, 2); K("vcf1_cvAdsr1", "ADSR1", 9, 2); K("vcf1_cvVco2", "VCO2", 10, 2);
  K("vcf1_cvLfo1", "LFO1 -", 11, 2); K("vcf1_cvRandom", "RANDOM -", 12, 2); K("vcf1_mode", "LP BP HP NT", 13, 2);
  // VCF2
  K("vcf2_freq", "FREQ", 2, 3); K("vcf2_emph", "EMPHASIS", 3, 3);
  K("vcf2_in1", "VCO1", 4, 3); K("vcf2_in2", "VCO2", 5, 3); K("vcf2_in3", "NOISE", 6, 3); K("vcf2_in4", "RING", 7, 3);
  K("vcf2_cvGcv", "GCV", 8, 3); K("vcf2_cvAdsr2", "ADSR2", 9, 3);
  // MASTER
  K("master", "VOLUME", 14, 3);
  // LFO / ADSR / VCA rows
  K("lfo1_freq", "FREQ", 0, 4); K("lfo1_tune", "TUNE", 1, 4); K("lfo1_cv", "CV LEVEL", 2, 4);
  K("adsr1_a", "ATTACK", 3, 4); K("adsr1_d", "DECAY", 4, 4); K("adsr1_s", "SUSTAIN", 5, 4); K("adsr1_r", "RELEASE", 6, 4); M("man1", 7, 4);
  K("vca1_level", "LEVEL", 8, 4); K("vca1_vcf1", "VCF1", 9, 4); K("vca1_vcf2", "VCF2", 10, 4); K("vca1_ring", "RING -", 11, 4);
  K("vca1_cvAdsr2", "ADSR2", 12, 4); K("vca1_cvSH", "S&H", 13, 4);
  K("lfo2_freq", "FREQ", 0, 5); K("lfo2_tune", "TUNE", 1, 5); K("lfo2_cv", "CV LEVEL", 2, 5);
  K("adsr2_a", "ATTACK", 3, 5); K("adsr2_d", "DECAY", 4, 5); K("adsr2_s", "SUSTAIN", 5, 5); K("adsr2_r", "RELEASE", 6, 5); M("man2", 7, 5);
  K("vca2_level", "LEVEL", 8, 5); K("vca2_vcf1", "VCF1", 9, 5); K("vca2_vcf2", "VCF2", 10, 5); K("vca2_ring", "RING -", 11, 5);
  K("vca2_cvAdsr2", "ADSR2", 12, 5); K("vca2_cvLfo2", "LFO2 TRI", 13, 5);

  for (auto& c : cells) addAndMakeVisible(*c);

  sections = {
    {"GLIDE", 0, 0, 1, 2}, {"VCO 1 / 2", 1, 0, 4, 2}, {"VCO1 MOD", 5, 0, 9, 1}, {"VCO2 MOD", 5, 1, 9, 1},
    {"NOISE / INV / S&H", 14, 0, 2, 3}, {"RING", 0, 2, 2, 1}, {"VCF 1", 2, 2, 12, 1}, {"VCF 2 (LADDER)", 2, 3, 8, 1},
    {"OUT", 14, 3, 1, 1}, {"LFO 1", 0, 4, 3, 1}, {"ADSR 1", 3, 4, 5, 1}, {"VCA 1", 8, 4, 6, 1},
    {"LFO 2", 0, 5, 3, 1}, {"ADSR 2", 3, 5, 5, 1}, {"VCA 2", 8, 5, 6, 1}};

  setSize(offX * 2 + cellW * 16, offY + cellH * 6 + 16);
}

AsmEditor::~AsmEditor() { setLookAndFeel(nullptr); }

void AsmEditor::paint(juce::Graphics& g) {
  g.setGradientFill(juce::ColourGradient(kBg1, 0, 0, kBg2, 0, (float) getHeight(), false));
  g.fillAll();
  g.setColour(kSalmon);
  g.setFont(juce::Font(juce::FontOptions(26.f, juce::Font::bold)));
  g.drawText("ASSEMBLER", offX, 8, 300, 34, juce::Justification::left);
  g.setFont(juce::Font(juce::FontOptions(12.f, juce::Font::plain)));
  g.drawText("ASM-2 style analogue synthesiser  -  mono  -  hard-wired patch", 200, 14, 600, 24, juce::Justification::left);
  for (auto& s : sections) {
    auto r = juce::Rectangle<float>((float) (offX + s.col * cellW), (float) (offY + s.row * cellH),
                                    (float) (s.w * cellW), (float) (s.h * cellH)).reduced(2.f);
    g.setColour(kSalmon.withAlpha(0.85f));
    g.drawRoundedRectangle(r, 5.f, 1.2f);
    g.setFont(juce::Font(juce::FontOptions(10.f, juce::Font::bold)));
    const float tw = juce::GlyphArrangement::getStringWidth(g.getCurrentFont(), s.title) + 10.f;
    g.fillRect(r.getX() + 6.f, r.getY(), tw, 12.f);
    g.setColour(kBg2);
    g.drawText(s.title, juce::Rectangle<float>(r.getX() + 6.f, r.getY(), tw, 12.f), juce::Justification::centred);
  }
}

void AsmEditor::resized() {
  for (auto& c : cells)
    c->setBounds(offX + (int) (c->item.col * cellW), offY + (int) (c->item.row * cellH) + 6, cellW, cellH - 8);
}
