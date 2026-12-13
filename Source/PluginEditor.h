#pragma once
#include <juce_audio_utils/juce_audio_utils.h>
#include "PluginProcessor.h"

class AsmLookAndFeel : public juce::LookAndFeel_V4 {
public:
  void drawRotarySlider(juce::Graphics&, int x, int y, int w, int h, float pos,
                        float startAngle, float endAngle, juce::Slider&) override;
};

class AsmEditor : public juce::AudioProcessorEditor {
public:
  explicit AsmEditor(AsmProcessor&);
  ~AsmEditor() override;
  void paint(juce::Graphics&) override;
  void resized() override;

private:
  enum class Kind { Knob, Toggle, Combo, Momentary };
  struct Item { Kind kind; juce::String id, label; float col, row; };

  struct Cell : public juce::Component {
    Cell(juce::AudioProcessorValueTreeState&, const Item&);
    ~Cell() override {   // close a MANUAL gesture left open if the editor closes mid-press
      if (momentaryDown) if (auto* p = apvts.getParameter(item.id)) { p->setValueNotifyingHost(0.f); p->endChangeGesture(); }
    }
    void resized() override;
    juce::AudioProcessorValueTreeState& apvts;
    Item item;
    juce::Slider slider;
    juce::TextButton button;
    juce::ComboBox combo;
    juce::Label label;
    bool momentaryDown = false;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> sa;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> ba;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> ca;
  };
  struct Section { juce::String title; int col, row, w, h; };

  AsmProcessor& proc;
  AsmLookAndFeel laf;
  std::vector<std::unique_ptr<Cell>> cells;
  std::vector<Section> sections;
  static constexpr int cellW = 74, cellH = 92, offX = 16, offY = 52;
  JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(AsmEditor)
};
