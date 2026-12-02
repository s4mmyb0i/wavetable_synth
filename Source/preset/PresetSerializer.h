#pragma once

#include <juce_audio_processors/juce_audio_processors.h>

struct PresetSerializer
{
    static constexpr int currentVersion = 1;

    static std::unique_ptr<juce::XmlElement> toXml (juce::AudioProcessorValueTreeState& apvts);
    static bool fromXml (juce::AudioProcessorValueTreeState& apvts, const juce::XmlElement& xml);
};
