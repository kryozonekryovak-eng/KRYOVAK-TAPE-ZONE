
#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

class TAPEZONEAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit TAPEZONEAudioProcessorEditor(TAPEZONEAudioProcessor&);
    ~TAPEZONEAudioProcessorEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    TAPEZONEAudioProcessor& audioProcessor;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(TAPEZONEAudioProcessorEditor)
};
