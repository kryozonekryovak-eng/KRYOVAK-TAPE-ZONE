
#include "PluginProcessor.h"
#include "PluginEditor.h"

TAPEZONEAudioProcessor::TAPEZONEAudioProcessor()
    : AudioProcessor(BusesProperties()
        .withOutput("Output", juce::AudioChannelSet::stereo(), true))
{
}

TAPEZONEAudioProcessor::~TAPEZONEAudioProcessor() = default;

void TAPEZONEAudioProcessor::prepareToPlay(double, int)
{
}

void TAPEZONEAudioProcessor::releaseResources()
{
}

bool TAPEZONEAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo()
        || layouts.getMainOutputChannelSet() == juce::AudioChannelSet::mono();
}

void TAPEZONEAudioProcessor::processBlock(
    juce::AudioBuffer<float>& buffer,
    juce::MidiBuffer& midiMessages)
{
    juce::ignoreUnused(midiMessages);
    juce::ScopedNoDenormals noDenormals;
    buffer.clear();
}

juce::AudioProcessorEditor* TAPEZONEAudioProcessor::createEditor()
{
    return new TAPEZONEAudioProcessorEditor(*this);
}

bool TAPEZONEAudioProcessor::hasEditor() const
{
    return true;
}

const juce::String TAPEZONEAudioProcessor::getName() const
{
    return "TAPEZONE";
}

bool TAPEZONEAudioProcessor::acceptsMidi() const
{
    return true;
}

bool TAPEZONEAudioProcessor::producesMidi() const
{
    return false;
}

bool TAPEZONEAudioProcessor::isMidiEffect() const
{
    return false;
}

double TAPEZONEAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int TAPEZONEAudioProcessor::getNumPrograms()
{
    return 1;
}

int TAPEZONEAudioProcessor::getCurrentProgram()
{
    return 0;
}

void TAPEZONEAudioProcessor::setCurrentProgram(int)
{
}

const juce::String TAPEZONEAudioProcessor::getProgramName(int)
{
    return {};
}

void TAPEZONEAudioProcessor::changeProgramName(int, const juce::String&)
{
}

void TAPEZONEAudioProcessor::getStateInformation(juce::MemoryBlock&)
{
}

void TAPEZONEAudioProcessor::setStateInformation(const void*, int)
{
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new TAPEZONEAudioProcessor();
}
