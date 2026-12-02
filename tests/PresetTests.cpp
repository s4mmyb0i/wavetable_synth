#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include "params/ParamIDs.h"
#include "params/ParameterLayout.h"
#include "preset/PresetManager.h"
#include "preset/PresetSerializer.h"

#include <juce_audio_processors/juce_audio_processors.h>

namespace
{
class TestProcessor final : public juce::AudioProcessor
{
public:
    TestProcessor()
        : AudioProcessor (
              BusesProperties().withOutput ("Out", juce::AudioChannelSet::stereo(), true)),
          apvts (*this, nullptr, "PARAMS", createParameterLayout())
    {
    }

    void prepareToPlay (double, int) override {}
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override
    {
        return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo();
    }
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override {}
    juce::AudioProcessorEditor* createEditor() override { return nullptr; }
    bool hasEditor() const override { return false; }
    const juce::String getName() const override { return "PresetTest"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}
    void getStateInformation (juce::MemoryBlock&) override {}
    void setStateInformation (const void*, int) override {}

    juce::AudioProcessorValueTreeState apvts;
};

juce::File makeTempPresetsDir()
{
    auto dir = juce::File::getSpecialLocation (juce::File::currentExecutableFile)
                   .getParentDirectory()
                   .getChildFile ("preset_test_tmp")
                   .getChildFile (juce::Uuid().toString());
    REQUIRE (dir.createDirectory());
    return dir;
}

void setFloatParam (juce::AudioProcessorValueTreeState& apvts, const char* id, float value)
{
    auto* param = apvts.getParameter (id);
    REQUIRE (param != nullptr);
    param->beginChangeGesture();
    param->setValueNotifyingHost (param->convertTo0to1 (value));
    param->endChangeGesture();
}

float getFloatParam (juce::AudioProcessorValueTreeState& apvts, const char* id)
{
    auto* raw = apvts.getRawParameterValue (id);
    REQUIRE (raw != nullptr);
    return raw->load();
}
} // namespace

TEST_CASE ("serializer writes PARAMS xml with version", "[preset]")
{
    const juce::ScopedJuceInitialiser_GUI juce;
    TestProcessor processor;

    const auto xml = PresetSerializer::toXml (processor.apvts);
    REQUIRE (xml != nullptr);
    REQUIRE (xml->hasTagName ("PARAMS"));
    REQUIRE (xml->getIntAttribute ("version") == PresetSerializer::currentVersion);
}

TEST_CASE ("serializer round-trips parameter values", "[preset]")
{
    const juce::ScopedJuceInitialiser_GUI juce;
    TestProcessor processor;

    setFloatParam (processor.apvts, ParamIDs::osc1Level, 0.37f);
    setFloatParam (processor.apvts, ParamIDs::cutoff, 1500.0f);

    const auto xml = PresetSerializer::toXml (processor.apvts);
    REQUIRE (xml != nullptr);

    setFloatParam (processor.apvts, ParamIDs::osc1Level, 1.0f);
    setFloatParam (processor.apvts, ParamIDs::cutoff, 200.0f);

    REQUIRE (PresetSerializer::fromXml (processor.apvts, *xml));
    REQUIRE (getFloatParam (processor.apvts, ParamIDs::osc1Level)
             == Catch::Approx (0.37f).margin (0.01f));
    REQUIRE (getFloatParam (processor.apvts, ParamIDs::cutoff)
             == Catch::Approx (1500.0f).margin (1.0f));
}

TEST_CASE ("serializer rejects mismatched root tag", "[preset]")
{
    const juce::ScopedJuceInitialiser_GUI juce;
    TestProcessor processor;

    juce::XmlElement bad ("NOT_PARAMS");
    REQUIRE_FALSE (PresetSerializer::fromXml (processor.apvts, bad));
}

TEST_CASE ("manager save load list round-trip", "[preset]")
{
    const juce::ScopedJuceInitialiser_GUI juce;
    TestProcessor processor;
    auto dir = makeTempPresetsDir();
    const juce::ScopeGuard cleanup { [&dir] { dir.deleteRecursively(); } };

    PresetManager manager (processor.apvts, dir);

    setFloatParam (processor.apvts, ParamIDs::osc2Level, 0.55f);
    REQUIRE (manager.savePreset ("My Pad"));
    REQUIRE (manager.getCurrentPresetName() == "My Pad");
    REQUIRE (dir.getChildFile ("My Pad.xml").existsAsFile());

    auto names = manager.listPresets();
    REQUIRE (names.contains ("My Pad"));

    setFloatParam (processor.apvts, ParamIDs::osc2Level, 0.0f);
    REQUIRE (manager.loadPreset ("My Pad"));
    REQUIRE (getFloatParam (processor.apvts, ParamIDs::osc2Level)
             == Catch::Approx (0.55f).margin (0.01f));
}

TEST_CASE ("manager rejects empty name and missing preset", "[preset]")
{
    const juce::ScopedJuceInitialiser_GUI juce;
    TestProcessor processor;
    auto dir = makeTempPresetsDir();
    const juce::ScopeGuard cleanup { [&dir] { dir.deleteRecursively(); } };

    PresetManager manager (processor.apvts, dir);

    REQUIRE_FALSE (manager.savePreset (""));
    REQUIRE_FALSE (manager.savePreset ("   "));
    REQUIRE_FALSE (manager.loadPreset ("Does Not Exist"));
}

TEST_CASE ("manager sanitizes unsafe preset names", "[preset]")
{
    const juce::ScopedJuceInitialiser_GUI juce;
    TestProcessor processor;
    auto dir = makeTempPresetsDir();
    const juce::ScopeGuard cleanup { [&dir] { dir.deleteRecursively(); } };

    PresetManager manager (processor.apvts, dir);

    setFloatParam (processor.apvts, ParamIDs::osc1Level, 0.25f);
    REQUIRE (manager.savePreset ("cool/pad:v1"));
    REQUIRE (manager.getCurrentPresetName() == "cool-pad-v1");
    REQUIRE (dir.getChildFile ("cool-pad-v1.xml").existsAsFile());

    setFloatParam (processor.apvts, ParamIDs::osc1Level, 1.0f);
    REQUIRE (manager.loadPreset ("cool/pad:v1"));
    REQUIRE (getFloatParam (processor.apvts, ParamIDs::osc1Level)
             == Catch::Approx (0.25f).margin (0.01f));
}
