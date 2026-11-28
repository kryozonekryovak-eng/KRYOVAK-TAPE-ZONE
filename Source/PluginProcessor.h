
#pragma once

#include <JuceHeader.h>
#include <array>
#include <atomic>
#include <memory>

class TAPEZONEAudioProcessor : public juce::AudioProcessor
{
public:
    TAPEZONEAudioProcessor();
    ~TAPEZONEAudioProcessor() override;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;

    void processBlock(
        juce::AudioBuffer<float>& buffer,
        juce::MidiBuffer& midiMessages) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;

    double getTailLengthSeconds() const override;
    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram(int index) override;
    const juce::String getProgramName(int index) override;
    void changeProgramName(int index, const juce::String& newName) override;

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    // FOUR DECK CONTROLS
    bool loadSample(int deck, const juce::File& file);
    void playDeck(int deck);
    void stopDeck(int deck);
    void setDeckLooping(int deck, bool shouldLoop);

    bool isDeckPlaying(int deck) const;
    bool isDeckLooping(int deck) const;

    std::shared_ptr<juce::AudioBuffer<float>> getDeckSample(int deck) const;
    juce::String getDeckFileName(int deck) const;

    // TAPE SPEED CONTROLS
    void setDeckSpeed(int deck, double speed);
    double getDeckSpeed(int deck) const;

private:
    static constexpr int numberOfDecks = 4;

    std::array<std::shared_ptr<juce::AudioBuffer<float>>, numberOfDecks> samples;

    std::array<std::atomic<bool>, numberOfDecks> playing;
    std::array<std::atomic<bool>, numberOfDecks> looping;
    std::array<std::atomic<bool>, numberOfDecks> resetPosition;

    std::array<std::atomic<double>, numberOfDecks> sourceRates;
    std::array<std::atomic<double>, numberOfDecks> speedMultipliers;

    std::array<double, numberOfDecks> playbackPositions {};
    std::array<juce::String, numberOfDecks> fileNames;

    double currentSampleRate = 44100.0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(TAPEZONEAudioProcessor)
};
