
#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <cmath>
#include <limits>

TAPEZONEAudioProcessor::TAPEZONEAudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
    : AudioProcessor(BusesProperties()
        .withOutput("Output", juce::AudioChannelSet::stereo(), true))
#endif
{
    for (int i = 0; i < numberOfDecks; ++i)
    {
        playing[i].store(false);
        looping[i].store(true);
        resetPosition[i].store(false);
        sourceRates[i].store(44100.0);
        speedMultipliers[i].store(1.0);
    }
}

TAPEZONEAudioProcessor::~TAPEZONEAudioProcessor() = default;

const juce::String TAPEZONEAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool TAPEZONEAudioProcessor::acceptsMidi() const { return true; }
bool TAPEZONEAudioProcessor::producesMidi() const { return false; }
bool TAPEZONEAudioProcessor::isMidiEffect() const { return false; }

double TAPEZONEAudioProcessor::getTailLengthSeconds() const { return 0.0; }

int TAPEZONEAudioProcessor::getNumPrograms() { return 1; }
int TAPEZONEAudioProcessor::getCurrentProgram() { return 0; }

void TAPEZONEAudioProcessor::setCurrentProgram(int) {}
const juce::String TAPEZONEAudioProcessor::getProgramName(int) { return {}; }
void TAPEZONEAudioProcessor::changeProgramName(int, const juce::String&) {}

void TAPEZONEAudioProcessor::prepareToPlay(double sampleRate, int)
{
    currentSampleRate = sampleRate;

    for (int i = 0; i < numberOfDecks; ++i)
        resetPosition[i].store(true);
}

void TAPEZONEAudioProcessor::releaseResources() {}

bool TAPEZONEAudioProcessor::isBusesLayoutSupported(
    const BusesLayout& layouts) const
{
    const auto output = layouts.getMainOutputChannelSet();

    return output == juce::AudioChannelSet::mono()
        || output == juce::AudioChannelSet::stereo();
}

void TAPEZONEAudioProcessor::processBlock(
    juce::AudioBuffer<float>& buffer,
    juce::MidiBuffer& midiMessages)
{
    juce::ignoreUnused(midiMessages);
    juce::ScopedNoDenormals noDenormals;

    buffer.clear();

    const int outputChannels = buffer.getNumChannels();
    const int numberOfSamples = buffer.getNumSamples();

    for (int deck = 0; deck < numberOfDecks; ++deck)
    {
        if (resetPosition[deck].exchange(false))
            playbackPositions[deck] = 0.0;

        if (!playing[deck].load())
            continue;

        auto sample = std::atomic_load(&samples[deck]);

        if (sample == nullptr || sample->getNumSamples() == 0)
        {
            playing[deck].store(false);
            continue;
        }

        const int sampleLength = sample->getNumSamples();
        const int sampleChannels = sample->getNumChannels();

        const double rate =
            (sourceRates[deck].load() / currentSampleRate)
            * speedMultipliers[deck].load();

        const bool shouldLoop = looping[deck].load();

        for (int i = 0; i < numberOfSamples; ++i)
        {
            if (playbackPositions[deck] >= sampleLength)
            {
                if (shouldLoop)
                    playbackPositions[deck] = std::fmod(
                        playbackPositions[deck],
                        static_cast<double>(sampleLength));
                else
                {
                    playing[deck].store(false);
                    break;
                }
            }

            const int position =
                static_cast<int>(playbackPositions[deck]);

            const int nextPosition = shouldLoop
                ? (position + 1) % sampleLength
                : juce::jmin(position + 1, sampleLength - 1);

            const float fraction = static_cast<float>(
                playbackPositions[deck] - position);

            for (int channel = 0; channel < outputChannels; ++channel)
            {
                const int sourceChannel = sampleChannels == 1
                    ? 0
                    : juce::jmin(channel, sampleChannels - 1);

                const float first =
                    sample->getSample(sourceChannel, position);

                const float second =
                    sample->getSample(sourceChannel, nextPosition);

                const float value =
                    first + (second - first) * fraction;

                buffer.addSample(channel, i, value * 0.25f);
            }

            playbackPositions[deck] += rate;
        }
    }
}

bool TAPEZONEAudioProcessor::loadSample(
    int deck, const juce::File& file)
{
    if (deck < 0 || deck >= numberOfDecks || !file.existsAsFile())
        return false;

    juce::AudioFormatManager formatManager;
    formatManager.registerBasicFormats();

    std::unique_ptr<juce::AudioFormatReader> reader(
        formatManager.createReaderFor(file));

    if (reader == nullptr
        || reader->lengthInSamples <= 0
        || reader->lengthInSamples > std::numeric_limits<int>::max())
        return false;

    const int channels = juce::jlimit(
        1, 2, static_cast<int>(reader->numChannels));

    const int length = static_cast<int>(reader->lengthInSamples);

    auto newSample =
        std::make_shared<juce::AudioBuffer<float>>(channels, length);

    newSample->clear();

    if (!reader->read(newSample.get(), 0, length, 0, true, true))
        return false;

    playing[deck].store(false);
    resetPosition[deck].store(true);
    sourceRates[deck].store(reader->sampleRate);

    std::atomic_store(&samples[deck], newSample);
    fileNames[deck] = file.getFileName();

    return true;
}

void TAPEZONEAudioProcessor::playDeck(int deck)
{
    if (deck < 0 || deck >= numberOfDecks)
        return;

    if (std::atomic_load(&samples[deck]) == nullptr)
        return;

    resetPosition[deck].store(true);
    playing[deck].store(true);
}

void TAPEZONEAudioProcessor::stopDeck(int deck)
{
    if (deck < 0 || deck >= numberOfDecks)
        return;

    playing[deck].store(false);
}

void TAPEZONEAudioProcessor::setDeckLooping(
    int deck, bool shouldLoop)
{
    if (deck < 0 || deck >= numberOfDecks)
        return;

    looping[deck].store(shouldLoop);
}

bool TAPEZONEAudioProcessor::isDeckPlaying(int deck) const
{
    if (deck < 0 || deck >= numberOfDecks)
        return false;

    return playing[deck].load();
}

bool TAPEZONEAudioProcessor::isDeckLooping(int deck) const
{
    if (deck < 0 || deck >= numberOfDecks)
        return false;

    return looping[deck].load();
}

std::shared_ptr<juce::AudioBuffer<float>>
TAPEZONEAudioProcessor::getDeckSample(int deck) const
{
    if (deck < 0 || deck >= numberOfDecks)
        return nullptr;

    return std::atomic_load(&samples[deck]);
}

juce::String TAPEZONEAudioProcessor::getDeckFileName(int deck) const
{
    if (deck < 0 || deck >= numberOfDecks)
        return {};

    return fileNames[deck];
}

// TAPE SPEED: 6.25% TO 400%
void TAPEZONEAudioProcessor::setDeckSpeed(int deck, double speed)
{
    if (deck < 0 || deck >= numberOfDecks)
        return;

    speedMultipliers[deck].store(
        juce::jlimit(0.0625, 4.0, speed));
}

double TAPEZONEAudioProcessor::getDeckSpeed(int deck) const
{
    if (deck < 0 || deck >= numberOfDecks)
        return 1.0;

    return speedMultipliers[deck].load();
}

bool TAPEZONEAudioProcessor::hasEditor() const { return true; }

juce::AudioProcessorEditor* TAPEZONEAudioProcessor::createEditor()
{
    return new TAPEZONEAudioProcessorEditor(*this);
}

void TAPEZONEAudioProcessor::getStateInformation(
    juce::MemoryBlock& destData)
{
    juce::ignoreUnused(destData);
}

void TAPEZONEAudioProcessor::setStateInformation(
    const void* data, int sizeInBytes)
{
    juce::ignoreUnused(data, sizeInBytes);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new TAPEZONEAudioProcessor();
}
