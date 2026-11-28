
#include "PluginEditor.h"
#include <cmath>

TAPEZONEAudioProcessorEditor::TAPEZONEAudioProcessorEditor(
    TAPEZONEAudioProcessor& p)
    : AudioProcessorEditor(&p),
      audioProcessor(p)
{
    setSize(1100, 760);

    themeSelector.addItem("LION FUR", 1);
    themeSelector.addItem("PANTHER FUR", 2);
    themeSelector.addItem("CHEETAH", 3);
    themeSelector.addItem("LIONESS FUR", 4);
    themeSelector.addItem("TEDDY BEARS", 5);
    themeSelector.addItem("BABY POLAR BEAR", 6);
    themeSelector.addItem("CARE BEARS", 7);
    themeSelector.addItem("FLUFFY GRIZZLY", 8);

    themeSelector.setSelectedId(1);
    themeSelector.setColour(
        juce::ComboBox::backgroundColourId,
        juce::Colour(15, 20, 28));
    themeSelector.setColour(
        juce::ComboBox::textColourId,
        juce::Colours::white);
    themeSelector.setColour(
        juce::ComboBox::outlineColourId,
        juce::Colour(70, 225, 245));

    themeSelector.onChange = [this]
    {
        setTheme(themeSelector.getSelectedId() - 1);
    };

    addAndMakeVisible(themeSelector);
}

TAPEZONEAudioProcessorEditor::~TAPEZONEAudioProcessorEditor() = default;

void TAPEZONEAudioProcessorEditor::setTheme(int theme)
{
    currentTheme = juce::jlimit(0, 7, theme);
    repaint();
}

void TAPEZONEAudioProcessorEditor::paint(juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();

    juce::Colour background;
    juce::Colour chassis;
    juce::Colour accent;
    juce::Colour secondary;

    switch (currentTheme)
    {
        case 0: // LION FUR
            background = juce::Colour(48, 30, 15);
            chassis = juce::Colour(91, 59, 30);
            accent = juce::Colour(255, 190, 75);
            secondary = juce::Colour(190, 125, 48);
            break;

        case 1: // PANTHER FUR
            background = juce::Colour(5, 5, 9);
            chassis = juce::Colour(25, 27, 34);
            accent = juce::Colour(160, 120, 255);
            secondary = juce::Colour(65, 75, 100);
            break;

        case 2: // CHEETAH
            background = juce::Colour(75, 48, 20);
            chassis = juce::Colour(115, 79, 35);
            accent = juce::Colour(255, 205, 70);
            secondary = juce::Colour(35, 24, 15);
            break;

        case 3: // LIONESS FUR
            background = juce::Colour(80, 57, 34);
            chassis = juce::Colour(125, 92, 56);
            accent = juce::Colour(255, 215, 145);
            secondary = juce::Colour(190, 145, 90);
            break;

        case 4: // TEDDY BEARS
            background = juce::Colour(91, 55, 37);
            chassis = juce::Colour(125, 78, 55);
            accent = juce::Colour(255, 190, 135);
            secondary = juce::Colour(190, 125, 95);
            break;

        case 5: // BABY POLAR BEAR
            background = juce::Colour(185, 215, 235);
            chassis = juce::Colour(225, 240, 250);
            accent = juce::Colour(55, 145, 220);
            secondary = juce::Colour(135, 190, 225);
            break;

        case 6: // CARE BEARS
            background = juce::Colour(95, 55, 140);
            chassis = juce::Colour(145, 85, 190);
            accent = juce::Colour(255, 115, 190);
            secondary = juce::Colour(100, 220, 245);
            break;

        default: // FLUFFY GRIZZLY
            background = juce::Colour(75, 48, 36);
            chassis = juce::Colour(125, 83, 61);
            accent = juce::Colour(255, 190, 145);
            secondary = juce::Colour(195, 135, 100);
            break;
    }

    g.fillAll(background);

    g.setColour(chassis);
    g.fillRoundedRectangle(bounds.reduced(12.0f), 18.0f);

    g.setColour(background.darker(0.5f));
    g.fillRoundedRectangle(25.0f, 22.0f, 1050.0f, 90.0f, 12.0f);

    g.setColour(accent);
    g.setFont(juce::Font(36.0f, juce::Font::bold));
    g.drawText("TAPEZONE", 48, 32, 350, 45,
        juce::Justification::centredLeft);

    g.setColour(juce::Colours::white);
    g.setFont(juce::Font(13.0f, juce::Font::bold));
    g.drawText("ZONE OF LOOPS  //  WYLD SIDE",
        52, 76, 600, 20,
        juce::Justification::centredLeft);

    g.setColour(accent);
    g.setFont(juce::Font(15.0f, juce::Font::bold));
    g.drawText("DR.KRYOVAK", 820, 48, 230, 30,
        juce::Justification::centredRight);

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

        g.setColour(background.darker(0.35f));
        g.fillRoundedRectangle(panel, 12.0f);

        g.setColour(accent);
        g.drawRoundedRectangle(panel, 12.0f, 2.0f);

        g.setColour(juce::Colours::white);
        g.setFont(juce::Font(18.0f, juce::Font::bold));
        g.drawText(deckNames[i],
            panel.toNearestInt().reduced(18, 10).removeFromTop(30),
            juce::Justification::centredLeft);

        auto cassette = panel.reduced(45.0f, 65.0f);
        cassette.setHeight(105.0f);

        g.setColour(secondary);
        g.fillRoundedRectangle(cassette, 8.0f);

        g.setColour(deckColours[i]);
        g.drawRoundedRectangle(cassette, 8.0f, 2.0f);

        const float reelY = cassette.getCentreY();

        for (int reel = 0; reel < 2; ++reel)
        {
            const float reelX = cassette.getX()
                + cassette.getWidth() * (reel == 0 ? 0.28f : 0.72f);

            g.setColour(background.darker(0.6f));
            g.fillEllipse(reelX - 25.0f, reelY - 25.0f, 50.0f, 50.0f);

            g.setColour(deckColours[i]);
            g.drawEllipse(reelX - 25.0f, reelY - 25.0f, 50.0f, 50.0f, 2.0f);

            g.fillEllipse(reelX - 7.0f, reelY - 7.0f, 14.0f, 14.0f);
        }

        auto waveform = panel.reduced(18.0f, 0.0f);
        waveform.setY(panel.getBottom() - 75.0f);
        waveform.setHeight(45.0f);

        g.setColour(background.darker(0.6f));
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

    g.setColour(background.darker(0.6f));
    g.fillRoundedRectangle(30.0f, 735.0f, 1040.0f, 1.0f, 1.0f);
}

void TAPEZONEAudioProcessorEditor::resized()
{
    themeSelector.setBounds(690, 48, 190, 30);
}
