#include "preset/PresetManager.h"
#include "preset/PresetSerializer.h"

PresetManager::PresetManager (juce::AudioProcessorValueTreeState& apvts)
    : PresetManager (apvts, defaultPresetsDir())
{
}

PresetManager::PresetManager (juce::AudioProcessorValueTreeState& apvts, juce::File presetsDir)
    : apvts_ (apvts), presetsDir_ (std::move (presetsDir))
{
}

juce::File PresetManager::defaultPresetsDir()
{
    // macOS: ~/Library/Audio/Presets/<Company>/<Product>
    // Windows: %AppData%/Audio/Presets/<Company>/<Product>
    return juce::File::getSpecialLocation (juce::File::userApplicationDataDirectory)
        .getChildFile ("Audio")
        .getChildFile ("Presets")
        .getChildFile (JucePlugin_Manufacturer)
        .getChildFile (JucePlugin_Name);
}

juce::String PresetManager::sanitizeName (const juce::String& name)
{
    return name.trim()
        .replaceCharacter ('/', '-')
        .replaceCharacter ('\\', '-')
        .replaceCharacter (':', '-')
        .replaceCharacter ('*', '-')
        .replaceCharacter ('?', '-')
        .replaceCharacter ('"', '\'')
        .replaceCharacter ('<', '-')
        .replaceCharacter ('>', '-')
        .replaceCharacter ('|', '-');
}

juce::File PresetManager::presetFile (const juce::String& name) const
{
    return presetsDir_.getChildFile (sanitizeName (name) + ".xml");
}

juce::StringArray PresetManager::listPresets() const
{
    juce::StringArray names;

    if (! presetsDir_.isDirectory())
        return names;

    for (const auto& file : presetsDir_.findChildFiles (juce::File::findFiles, false, "*.xml"))
        names.add (file.getFileNameWithoutExtension());

    names.sort (true);
    return names;
}

bool PresetManager::savePreset (const juce::String& name)
{
    const auto clean = sanitizeName (name);
    if (clean.isEmpty())
        return false;

    if (! presetsDir_.createDirectory())
        return false;

    const auto xml = PresetSerializer::toXml (apvts_);
    if (xml == nullptr)
        return false;

    if (! xml->writeTo (presetFile (clean)))
        return false;

    currentName_ = clean;
    return true;
}

bool PresetManager::loadPreset (const juce::String& name)
{
    const auto clean = sanitizeName (name);
    if (clean.isEmpty())
        return false;

    const auto file = presetFile (clean);
    if (! file.existsAsFile())
        return false;

    const auto xml = juce::XmlDocument::parse (file);
    if (xml == nullptr)
        return false;

    if (! PresetSerializer::fromXml (apvts_, *xml))
        return false;

    currentName_ = clean;
    return true;
}
