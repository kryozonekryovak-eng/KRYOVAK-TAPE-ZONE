
#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"
#include <array>
#include <memory>

class TAPEZONEAudioProcessorEditor
    : public juce::AudioProcessorEditor
{
public:
    TAPEZONEAudioProcessorEditor(TAPEZONEAudioProcessor&);
    ~TAPEZONEAudioProcessorEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    TAPEZONEAudioProcessor& audioProcessor;

    std::array<std::unique_ptr<juce::TextButton>, 4> loadButtons;
    std::array<std::unique_ptr<juce::TextButton>, 4> playButtons;
    std::array<std::unique_ptr<juce::TextButton>, 4> stopButtons;
    std::array<std::unique_ptr<juce::TextButton>, 4> loopButtons;

    std::array<std::unique_ptr<juce::FileChooser>, 4> fileChoosers;

    // TAPEZONE THEME SELECTOR
    juce::ComboBox themeSelector;

    int currentTheme = 0;

    void loadDeck(int deck);
    void setTheme(int theme);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(
        TAPEZONEAudioProcessorEditor)
};
