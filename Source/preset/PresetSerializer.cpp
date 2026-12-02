#include "preset/PresetSerializer.h"

std::unique_ptr<juce::XmlElement> PresetSerializer::toXml (juce::AudioProcessorValueTreeState& apvts)
{
    auto xml = apvts.copyState().createXml();
    if (xml != nullptr)
        xml->setAttribute ("version", currentVersion);
    return xml;
}

bool PresetSerializer::fromXml (juce::AudioProcessorValueTreeState& apvts, const juce::XmlElement& xml)
{
    if (! xml.hasTagName (apvts.state.getType()))
        return false;

    apvts.replaceState (juce::ValueTree::fromXml (xml));
    return true;
}
