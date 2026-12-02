#pragma once

#include <juce_audio_processors/juce_audio_processors.h>

class PresetManager
{
public:
    explicit PresetManager (juce::AudioProcessorValueTreeState& apvts);
    PresetManager (juce::AudioProcessorValueTreeState& apvts, juce::File presetsDir);

    static juce::File defaultPresetsDir();

    juce::File getPresetsDir() const { return presetsDir_; }
    juce::StringArray listPresets() const;
    bool savePreset (const juce::String& name);
    bool loadPreset (const juce::String& name);

    juce::String getCurrentPresetName() const { return currentName_; }

private:
    static juce::String sanitizeName (const juce::String& name);
    juce::File presetFile (const juce::String& name) const;

    juce::AudioProcessorValueTreeState& apvts_;
    juce::File presetsDir_;
    juce::String currentName_;
};
