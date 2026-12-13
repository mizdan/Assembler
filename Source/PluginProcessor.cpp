#include "PluginProcessor.h"
#include "PluginEditor.h"

AsmProcessor::AsmProcessor()
  : AudioProcessor(BusesProperties().withOutput("Output", juce::AudioChannelSet::stereo(), true)),
    apvts(*this, nullptr, "ASM2", createLayout()) {}

namespace {
// The MANUAL gate buttons are momentary: never save or restore them as pressed.
void clearMomentary(juce::ValueTree& state) {
  for (auto child : state)
    if (child.hasType("PARAM") && (child["id"] == "man1" || child["id"] == "man2"))
      child.setProperty("value", 0.f, nullptr);
}
}

juce::AudioProcessorValueTreeState::ParameterLayout AsmProcessor::createLayout() {
  using namespace juce;
  AudioProcessorValueTreeState::ParameterLayout l;
#define X(id, name, mn, mx, df, sk) \
  l.add(std::make_unique<AudioParameterFloat>(ParameterID{#id, 1}, name, NormalisableRange<float>(mn, mx, 0.f, sk), df));
  ASM_FLOAT_PARAMS(X)
#undef X
#define B(id, name, df) l.add(std::make_unique<AudioParameterBool>(ParameterID{#id, 1}, name, df > 0.5f));
  ASM_BOOL_PARAMS(B)
#undef B
  const StringArray waves{"Sine", "Tri", "Saw", "Pulse"};
  l.add(std::make_unique<AudioParameterChoice>(ParameterID{"vco1_wave", 1}, "VCO1 Waveform", waves, 2));
  l.add(std::make_unique<AudioParameterChoice>(ParameterID{"vco2_wave", 1}, "VCO2 Waveform", waves, 2));
  l.add(std::make_unique<AudioParameterChoice>(ParameterID{"sync", 1}, "Sync", StringArray{"Off", "1>2", "2>1"}, 0));
  return l;
}

asm2::Params AsmProcessor::readParams() const {
  asm2::Params p;
#define X(id, name, mn, mx, df, sk) p.id = apvts.getRawParameterValue(#id)->load();
  ASM_FLOAT_PARAMS(X)
#undef X
#define B(id, name, df) p.id = apvts.getRawParameterValue(#id)->load();
  ASM_BOOL_PARAMS(B)
#undef B
#define C(id, name, df) p.id = apvts.getRawParameterValue(#id)->load();
  ASM_CHOICE_PARAMS(C)
#undef C
  return p;
}

void AsmProcessor::prepareToPlay(double sr, int) {
  engine.prepare(sr);
}

bool AsmProcessor::isBusesLayoutSupported(const BusesLayout& l) const {
  return l.getMainOutputChannelSet() == juce::AudioChannelSet::stereo()
      || l.getMainOutputChannelSet() == juce::AudioChannelSet::mono();
}

void AsmProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi) {
  juce::ScopedNoDenormals noDenormals;
  const int n = buffer.getNumSamples();
  buffer.clear();
  if (buffer.getNumChannels() == 0) return;
  float* mono = buffer.getWritePointer(0);     // render in place: no audio-thread allocation
  const auto p = readParams();

  int pos = 0;
  auto renderTo = [&](int end) {
    end = juce::jlimit(pos, n, end);
    if (end > pos) { engine.render(mono + pos, end - pos, p); pos = end; }
  };
  for (const auto meta : midi) {
    renderTo(meta.samplePosition);
    const auto m = meta.getMessage();
    if (m.isNoteOn()) engine.noteOn(m.getNoteNumber());
    else if (m.isNoteOff()) engine.noteOff(m.getNoteNumber());
    else if (m.isAllNotesOff() || m.isAllSoundOff()) engine.allNotesOff();
    else if (m.isPitchWheel()) engine.setPitchBend((m.getPitchWheelValue() - 8192) / 8192.f);
  }
  renderTo(n);

  for (int ch = 1; ch < buffer.getNumChannels(); ++ch)
    buffer.copyFrom(ch, 0, buffer, 0, 0, n);
}

juce::AudioProcessorEditor* AsmProcessor::createEditor() { return new AsmEditor(*this); }

void AsmProcessor::getStateInformation(juce::MemoryBlock& dest) {
  auto state = apvts.copyState();
  clearMomentary(state);
  if (auto xml = state.createXml()) copyXmlToBinary(*xml, dest);
}
void AsmProcessor::setStateInformation(const void* data, int size) {
  if (auto xml = getXmlFromBinary(data, size))
    if (xml->hasTagName(apvts.state.getType())) {
      auto state = juce::ValueTree::fromXml(*xml);
      clearMomentary(state);
      apvts.replaceState(state);
    }
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new AsmProcessor(); }
