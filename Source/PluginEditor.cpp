
#include "PluginEditor.h"

TAPEZONEAudioProcessorEditor::TAPEZONEAudioProcessorEditor(
    TAPEZONEAudioProcessor& p)
    : AudioProcessorEditor(&p),
      audioProcessor(p)
{
    setSize(1100, 760);
}

TAPEZONEAudioProcessorEditor::~TAPEZONEAudioProcessorEditor() = default;

void TAPEZONEAudioProcessorEditor::paint(juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();

    // Dark gunmetal background
    g.fillAll(juce::Colour(18, 22, 29));

    // Main chassis
    g.setColour(juce::Colour(35, 42, 52));
    g.fillRoundedRectangle(bounds.reduced(12.0f), 18.0f);

    // Header
    g.setColour(juce::Colour(10, 14, 20));
    g.fillRoundedRectangle(25.0f, 22.0f, 1050.0f, 90.0f, 12.0f);

    g.setColour(juce::Colour(70, 225, 245));
    g.setFont(juce::Font(36.0f, juce::Font::bold));
    g.drawText("TAPEZONE", 48, 32, 350, 45,
        juce::Justification::centredLeft);

    g.setColour(juce::Colours::white);
    g.setFont(juce::Font(13.0f, juce::Font::bold));
    g.drawText("ZONE OF LOOPS  //  FOUR DECK CASSETTE SAMPLER",
        52, 76, 600, 20,
        juce::Justification::centredLeft);

    // Four deck panels
    const juce::Colour deckColours[] =
    {
        juce::Colour(40, 170, 255),
        juce::Colour(255, 174, 55),
        juce::Colour(35, 225, 195),
        juce::Colour(175, 95, 255)
    };

    const juce::String deckNames[] =
    {
        "DECK 01  //  ICE",
        "DECK 02  //  AMBER",
        "DECK 03  //  AQUA",
        "DECK 04  //  VIOLET"
    };

    for (int i = 0; i < 4; ++i)
    {
        const int column = i % 2;
        const int row = i / 2;

        juce::Rectangle<float> panel(
            30.0f + column * 525.0f,
            135.0f + row * 295.0f,
            505.0f,
            275.0f);

        g.setColour(juce::Colour(12, 17, 24));
        g.fillRoundedRectangle(panel, 12.0f);

        g.setColour(deckColours[i]);
        g.drawRoundedRectangle(panel, 12.0f, 2.0f);

        g.setFont(juce::Font(18.0f, juce::Font::bold));
        g.drawText(deckNames[i],
            panel.toNearestInt().reduced(18, 10).removeFromTop(30),
            juce::Justification::centredLeft);

        // Cassette body
        auto cassette = panel.reduced(45.0f, 65.0f);
        cassette.setHeight(105.0f);

        g.setColour(juce::Colour(48, 55, 65));
        g.fillRoundedRectangle(cassette, 8.0f);

        g.setColour(deckColours[i]);
        g.drawRoundedRectangle(cassette, 8.0f, 2.0f);

        // Cassette reels
        const float reelY = cassette.getCentreY();

        for (int reel = 0; reel < 2; ++reel)
        {
            const float reelX = cassette.getX()
                + cassette.getWidth() * (reel == 0 ? 0.28f : 0.72f);

            g.setColour(juce::Colour(18, 23, 30));
            g.fillEllipse(reelX - 25.0f, reelY - 25.0f, 50.0f, 50.0f);

            g.setColour(deckColours[i]);
            g.drawEllipse(reelX - 25.0f, reelY - 25.0f, 50.0f, 50.0f, 2.0f);

            g.fillEllipse(reelX - 7.0f, reelY - 7.0f, 14.0f, 14.0f);
        }

        // Waveform placeholder
        auto waveform = panel.reduced(18.0f, 0.0f);
        waveform.setY(panel.getBottom() - 75.0f);
        waveform.setHeight(45.0f);

        g.setColour(juce::Colour(5, 10, 16));
        g.fillRoundedRectangle(waveform, 5.0f);

        g.setColour(deckColours[i]);

        for (int x = 0; x < 65; ++x)
        {
            const float centreY = waveform.getCentreY();
            const float height = 5.0f
                + std::abs(std::sin((float)x * 0.55f + (float)i))
                * 15.0f;

            const float px = waveform.getX()
                + (float)x * waveform.getWidth() / 65.0f;

            g.drawLine(px, centreY - height,
                px, centreY + height, 2.0f);
        }
    }

    // Master footer
    g.setColour(juce::Colour(8, 12, 18));
    g.fillRoundedRectangle(30.0f, 735.0f, 1040.0f, 1.0f, 1.0f);
}

void TAPEZONEAudioProcessorEditor::resized()
{
}
