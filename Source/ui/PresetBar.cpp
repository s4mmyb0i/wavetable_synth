#include "ui/PresetBar.h"
#include "ui/SynthLookAndFeel.h"

PresetBar::PresetBar (PresetManager& manager) : manager_ (manager)
{
    combo_.setTextWhenNothingSelected ("Init");
    combo_.setTextWhenNoChoicesAvailable ("No presets");
    combo_.onChange = [this]
    {
        if (! ignoreComboChange_)
            loadSelected();
    };
    addAndMakeVisible (combo_);

    saveButton_.setColour (juce::TextButton::buttonColourId, SynthLookAndFeel::panel);
    saveButton_.setColour (juce::TextButton::textColourOffId, SynthLookAndFeel::textPrimary);
    saveButton_.onClick = [this] { saveCurrent(); };
    addAndMakeVisible (saveButton_);

    saveAsButton_.setColour (juce::TextButton::buttonColourId, SynthLookAndFeel::panel);
    saveAsButton_.setColour (juce::TextButton::textColourOffId, SynthLookAndFeel::textPrimary);
    saveAsButton_.onClick = [this] { saveAs(); };
    addAndMakeVisible (saveAsButton_);

    refreshList();
}

void PresetBar::resized()
{
    auto bounds = getLocalBounds();
    constexpr int kBtnW = 64;
    constexpr int kGap = 6;

    saveAsButton_.setBounds (bounds.removeFromRight (kBtnW));
    bounds.removeFromRight (kGap);
    saveButton_.setBounds (bounds.removeFromRight (kBtnW));
    bounds.removeFromRight (kGap);
    combo_.setBounds (bounds);
}

void PresetBar::refreshList()
{
    ignoreComboChange_ = true;

    const auto selected = combo_.getText().isNotEmpty() ? combo_.getText()
                                                        : manager_.getCurrentPresetName();
    combo_.clear (juce::dontSendNotification);

    const auto names = manager_.listPresets();
    for (int i = 0; i < names.size(); ++i)
        combo_.addItem (names[i], i + 1);

    if (selected.isNotEmpty())
    {
        const int idx = names.indexOf (selected);
        if (idx >= 0)
            combo_.setSelectedItemIndex (idx, juce::dontSendNotification);
        else
            combo_.setText (selected, juce::dontSendNotification);
    }

    ignoreComboChange_ = false;
}

void PresetBar::loadSelected()
{
    const auto name = combo_.getText();
    if (name.isEmpty())
        return;

    manager_.loadPreset (name);
}

void PresetBar::saveCurrent()
{
    auto name = manager_.getCurrentPresetName();
    if (name.isEmpty())
        name = combo_.getText().trim();

    if (name.isEmpty())
    {
        saveAs();
        return;
    }

    if (manager_.savePreset (name))
        refreshList();
}

void PresetBar::saveAs()
{
    auto* prompt = new juce::AlertWindow ("Save Preset", "Preset name:", juce::MessageBoxIconType::NoIcon);
    prompt->addTextEditor ("name", manager_.getCurrentPresetName(), "Name");
    prompt->addButton ("Save", 1, juce::KeyPress (juce::KeyPress::returnKey));
    prompt->addButton ("Cancel", 0, juce::KeyPress (juce::KeyPress::escapeKey));

    prompt->enterModalState (true,
                             juce::ModalCallbackFunction::create (
                                 [this, prompt] (int result)
                                 {
                                     if (result == 1)
                                     {
                                         const auto name = prompt->getTextEditorContents ("name").trim();
                                         if (name.isNotEmpty() && manager_.savePreset (name))
                                             refreshList();
                                     }
                                 }),
                             true);
}
