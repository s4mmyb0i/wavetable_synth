#pragma once

#include "preset/PresetManager.h"
#include <juce_gui_basics/juce_gui_basics.h>

// Header preset browser: combo + Save / Save As.
class PresetBar final : public juce::Component
{
public:
    explicit PresetBar (PresetManager& manager);

    void resized() override;
    void refreshList();

private:
    void loadSelected();
    void saveCurrent();
    void saveAs();

    PresetManager& manager_;
    juce::ComboBox combo_;
    juce::TextButton saveButton_ {"Save"};
    juce::TextButton saveAsButton_ {"Save As"};
    bool ignoreComboChange_ = false;
};
