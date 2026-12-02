#pragma once

#include "PluginProcessor.h"
#include "juce_audio_utils/juce_audio_utils.h"
#include <initializer_list>
#include "ui/CpuMeter.h"
#include "ui/EnvelopeEditor.h"
#include "ui/EnvSourceSwitch.h"
#include "ui/FilterEditor.h"
#include "ui/FilterSourceSwitch.h"
#include "ui/FilterTypeSwitch.h"
#include "ui/NoiseTypeSwitch.h"
#include "ui/SourceEnableLed.h"
#include "ui/OscWaveformDisplay.h"
#include "ui/PresetBar.h"
#include "ui/SynthLookAndFeel.h"
#include "ui/VoiceModeSwitch.h"
#include "ui/WaveSelectKnob.h"
#include "ui/WarpModeSwitch.h"

class WavetableSynthAudioProcessorEditor final : public juce::AudioProcessorEditor
{
public:
    explicit WavetableSynthAudioProcessorEditor (WavetableSynthAudioProcessor&);
    ~WavetableSynthAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;
    void visibilityChanged() override;
    bool keyPressed (const juce::KeyPress& key) override;

private:
    void shiftComputerKeyboardOctave (int delta);
    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;

    void setupRotary (juce::Slider& slider, juce::Label& label, const juce::String& name,
                      const juce::String& unitSuffix = {});
    void layoutKnobColumn (juce::Rectangle<int> column, juce::Slider& slider, juce::Label& label,
                           int fixedSide = 0);
    void layoutOscPanel (juce::Rectangle<int> bounds, OscWaveformDisplay& waveform,
                         WaveSelectKnob& waveKnob, WarpModeSwitch& warpSwitch, juce::Slider& level,
                         juce::Label& levelLabel, juce::Slider* detune, juce::Label* detuneLabel,
                         juce::Slider& uniCount, juce::Label& uniCountLabel,
                         juce::Slider& uniDetune, juce::Label& uniDetuneLabel,
                         juce::Slider& warpAmount, juce::Label& warpAmountLabel,
                         juce::Slider& position, juce::Label& positionLabel, juce::Slider& pan,
                         juce::Label& panLabel);
    void paintSection (juce::Graphics& g, juce::Rectangle<int> bounds, const juce::String& title,
                       bool dimmed = false);
    void updatePositionEnabled (juce::Slider& waveSlider, juce::Slider& positionSlider,
                                juce::Label& positionLabel);
    void refreshAllPositionEnabled();
    void updateWarpAmountEnabled (WarpModeSwitch& warpSwitch, juce::Slider& warpAmountSlider,
                                  juce::Label& warpAmountLabel);
    void refreshAllWarpAmountEnabled();
    void attachEnvelopeSource (int sourceIndex);
    void attachFilterSource (int sourceIndex);
    void updateFilterHint (int sourceIndex);
    void setComponentsDimmed (bool dimmed, std::initializer_list<juce::Component*> components);
    void refreshSourcePanelDims();

    WavetableSynthAudioProcessor& processorRef;
    SynthLookAndFeel lookAndFeel_;

    juce::Label titleLabel_;
    PresetBar presetBar_;
    VoiceModeSwitch voiceModeSwitch_;
    CpuMeter cpuMeter_;

    // Osc 1
    SourceEnableLed osc1EnableLed_;
    OscWaveformDisplay osc1Waveform_;
    juce::Slider osc1LevelSlider_;
    juce::Label osc1LevelLabel_;
    WaveSelectKnob osc1WaveKnob_;
    WarpModeSwitch osc1WarpSwitch_;
    juce::Slider osc1UnisonCountSlider_, osc1UnisonDetuneSlider_, osc1WarpAmountSlider_;
    juce::Slider osc1PositionSlider_, osc1PanSlider_;
    juce::Label osc1UnisonCountLabel_, osc1UnisonDetuneLabel_, osc1WarpAmountLabel_;
    juce::Label osc1PositionLabel_, osc1PanLabel_;

    // Osc 2
    SourceEnableLed osc2EnableLed_;
    OscWaveformDisplay osc2Waveform_;
    juce::Slider osc2LevelSlider_, osc2DetuneSlider_;
    juce::Label osc2LevelLabel_, osc2DetuneLabel_;
    WaveSelectKnob osc2WaveKnob_;
    WarpModeSwitch osc2WarpSwitch_;
    juce::Slider osc2UnisonCountSlider_, osc2UnisonDetuneSlider_, osc2WarpAmountSlider_;
    juce::Slider osc2PositionSlider_, osc2PanSlider_;
    juce::Label osc2UnisonCountLabel_, osc2UnisonDetuneLabel_, osc2WarpAmountLabel_;
    juce::Label osc2PositionLabel_, osc2PanLabel_;

    // Osc 3
    SourceEnableLed osc3EnableLed_;
    OscWaveformDisplay osc3Waveform_;
    juce::Slider osc3LevelSlider_, osc3DetuneSlider_;
    juce::Label osc3LevelLabel_, osc3DetuneLabel_;
    WaveSelectKnob osc3WaveKnob_;
    WarpModeSwitch osc3WarpSwitch_;
    juce::Slider osc3UnisonCountSlider_, osc3UnisonDetuneSlider_, osc3WarpAmountSlider_;
    juce::Slider osc3PositionSlider_, osc3PanSlider_;
    juce::Label osc3UnisonCountLabel_, osc3UnisonDetuneLabel_, osc3WarpAmountLabel_;
    juce::Label osc3PositionLabel_, osc3PanLabel_;

    std::unique_ptr<SliderAttachment> osc1LevelAttachment_;
    std::unique_ptr<SliderAttachment> osc2LevelAttachment_;
    std::unique_ptr<SliderAttachment> osc3LevelAttachment_;
    std::unique_ptr<SliderAttachment> osc2DetuneAttachment_;
    std::unique_ptr<SliderAttachment> osc3DetuneAttachment_;
    std::unique_ptr<SliderAttachment> osc1UnisonCountAttachment_;
    std::unique_ptr<SliderAttachment> osc1UnisonDetuneAttachment_;
    std::unique_ptr<SliderAttachment> osc2UnisonCountAttachment_;
    std::unique_ptr<SliderAttachment> osc2UnisonDetuneAttachment_;
    std::unique_ptr<SliderAttachment> osc3UnisonCountAttachment_;
    std::unique_ptr<SliderAttachment> osc3UnisonDetuneAttachment_;
    std::unique_ptr<SliderAttachment> osc1WarpAmountAttachment_;
    std::unique_ptr<SliderAttachment> osc2WarpAmountAttachment_;
    std::unique_ptr<SliderAttachment> osc3WarpAmountAttachment_;
    std::unique_ptr<SliderAttachment> osc1PositionAttachment_;
    std::unique_ptr<SliderAttachment> osc2PositionAttachment_;
    std::unique_ptr<SliderAttachment> osc3PositionAttachment_;
    std::unique_ptr<SliderAttachment> osc1PanAttachment_;
    std::unique_ptr<SliderAttachment> osc2PanAttachment_;
    std::unique_ptr<SliderAttachment> osc3PanAttachment_;

    // Noise
    SourceEnableLed noiseEnableLed_;
    NoiseTypeSwitch noiseTypeSwitch_;
    juce::Slider noiseLevelSlider_, noisePanSlider_;
    juce::Label noiseLevelLabel_, noisePanLabel_;
    std::unique_ptr<SliderAttachment> noiseLevelAttachment_;
    std::unique_ptr<SliderAttachment> noisePanAttachment_;

    // Filter (Osc 1-3 bus | Noise selector rebinds graph + knobs + type)
    FilterSourceSwitch filterSourceSwitch_;
    FilterTypeSwitch filterTypeSwitch_;
    juce::Label filterHintLabel_;
    FilterEditor filterEditor_;
    juce::Slider cutoffSlider_, resonanceSlider_;
    juce::Label cutoffLabel_, resonanceLabel_;
    std::unique_ptr<SliderAttachment> cutoffAttachment_;
    std::unique_ptr<SliderAttachment> resonanceAttachment_;

    // Per-source ADSR (selector switches which params the editor + knobs bind to)
    EnvSourceSwitch envSourceSwitch_;
    EnvelopeEditor envelopeEditor_;
    juce::Slider attackSlider_, decaySlider_, sustainSlider_, releaseSlider_;
    juce::Label attackLabel_, decayLabel_, sustainLabel_, releaseLabel_;
    std::unique_ptr<SliderAttachment> attackAttachment_;
    std::unique_ptr<SliderAttachment> decayAttachment_;
    std::unique_ptr<SliderAttachment> sustainAttachment_;
    std::unique_ptr<SliderAttachment> releaseAttachment_;

    juce::Rectangle<int> osc1SectionBounds_;
    juce::Rectangle<int> osc2SectionBounds_;
    juce::Rectangle<int> osc3SectionBounds_;
    juce::Rectangle<int> noiseSectionBounds_;
    juce::Rectangle<int> filterSectionBounds_;
    juce::Rectangle<int> envSectionBounds_;

    juce::MidiKeyboardComponent keyboard_;
    int computerKeyboardOctave_ = 4; // A key = C in this octave

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (WavetableSynthAudioProcessorEditor)
};
