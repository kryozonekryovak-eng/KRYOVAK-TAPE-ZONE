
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

    const juce::Colour buttonColour(25, 35, 48);
    const juce::Colour buttonText(100, 225, 255);

    for (int i = 0; i < 4; ++i)
    {
        loadButtons[i] = std::make_unique<juce::TextButton>("LOAD");
        playButtons[i] = std::make_unique<juce::TextButton>("PLAY");
        stopButtons[i] = std::make_unique<juce::TextButton>("STOP");
        loopButtons[i] = std::make_unique<juce::TextButton>("LOOP");

        addAndMakeVisible(*loadButtons[i]);
        addAndMakeVisible(*playButtons[i]);
        addAndMakeVisible(*stopButtons[i]);
        addAndMakeVisible(*loopButtons[i]);

        loadButtons[i]->setColour(
            juce::TextButton::buttonColourId, buttonColour);
        playButtons[i]->setColour(
            juce::TextButton::buttonColourId, buttonColour);
        stopButtons[i]->setColour(
            juce::TextButton::buttonColourId, buttonColour);
        loopButtons[i]->setColour(
            juce::TextButton::buttonColourId, buttonColour);

        loadButtons[i]->setColour(
            juce::TextButton::textColourOffId, buttonText);
        playButtons[i]->setColour(
            juce::TextButton::textColourOffId, juce::Colours::lime);
        stopButtons[i]->setColour(
            juce::TextButton::textColourOffId, juce::Colours::white);
        loopButtons[i]->setColour(
            juce::TextButton::textColourOffId, juce::Colours::orange);

        loadButtons[i]->onClick = [this, i]
        {
            loadDeck(i);
        };

        playButtons[i]->onClick = [this, i]
        {
            audioProcessor.playDeck(i);
            repaint();
        };

        stopButtons[i]->onClick = [this, i]
        {
            audioProcessor.stopDeck(i);
            repaint();
        };

        loopButtons[i]->setClickingTogglesState(true);
        loopButtons[i]->setToggleState(false,
            juce::dontSendNotification);

        loopButtons[i]->onClick = [this, i]
        {
            audioProcessor.setDeckLooping(
                i, loopButtons[i]->getToggleState());
        };
    }

    startTimerHz(15);
}

TAPEZONEAudioProcessorEditor::~TAPEZONEAudioProcessorEditor() = default;

void TAPEZONEAudioProcessorEditor::loadDeck(int deck)
{
    if (deck < 0 || deck >= 4)
        return;

    fileChoosers[deck] = std::make_unique<juce::FileChooser>(
        "Load audio into TAPEZONE deck",
        juce::File{},
        "*.wav;*.aiff;*.aif;*.flac;*.ogg");

    fileChoosers[deck]->launchAsync(
        juce::FileBrowserComponent::openMode |
        juce::FileBrowserComponent::canSelectFiles,
        [this, deck](const juce::FileChooser& chooser)
        {
            const auto file = chooser.getResult();

            if (file.existsAsFile())
            {
                if (audioProcessor.loadSample(deck, file))
                {
                    audioProcessor.stopDeck(deck);
                    repaint();
                }
            }
        });
}

void TAPEZONEAudioProcessorEditor::setTheme(int theme)
{
    currentTheme = juce::jlimit(0, 7, theme);
    repaint();
}

void TAPEZONEAudioProcessorEditor::paint(juce::Graphics& g)
{
    juce::Colour background;
    juce::Colour chassis;
    juce::Colour accent;
    juce::Colour secondary;

    switch (currentTheme)
    {
        case 0:
            background = juce::Colour(48, 30, 15);
            chassis = juce::Colour(91, 59, 30);
            accent = juce::Colour(255, 190, 75);
            secondary = juce::Colour(190, 125, 48);
            break;

        case 1:
            background = juce::Colour(5, 5, 9);
            chassis = juce::Colour(25, 27, 34);
            accent = juce::Colour(160, 120, 255);
            secondary = juce::Colour(65, 75, 100);
            break;

        case 2:
            background = juce::Colour(75, 48, 20);
            chassis = juce::Colour(115, 79, 35);
            accent = juce::Colour(255, 205, 70);
            secondary = juce::Colour(35, 24, 15);
            break;

        case 3:
            background = juce::Colour(80, 57, 34);
            chassis = juce::Colour(125, 92, 56);
            accent = juce::Colour(255, 215, 145);
            secondary = juce::Colour(190, 145, 90);
            break;

        case 4:
            background = juce::Colour(91, 55, 37);
            chassis = juce::Colour(125, 78, 55);
            accent = juce::Colour(255, 190, 135);
            secondary = juce::Colour(190, 125, 95);
            break;

        case 5:
            background = juce::Colour(185, 215, 235);
            chassis = juce::Colour(225, 240, 250);
            accent = juce::Colour(55, 145, 220);
            secondary = juce::Colour(135, 190, 225);
            break;

        case 6:
            background = juce::Colour(95, 55, 140);
            chassis = juce::Colour(145, 85, 190);
            accent = juce::Colour(255, 115, 190);
            secondary = juce::Colour(100, 220, 245);
            break;

        default:
            background = juce::Colour(75, 48, 36);
            chassis = juce::Colour(125, 83, 61);
            accent = juce::Colour(255, 190, 145);
            secondary = juce::Colour(195, 135, 100);
            break;
    }

    g.fillAll(background);

    g.setColour(chassis);
    g.fillRoundedRectangle(
        getLocalBounds().toFloat().reduced(12.0f), 18.0f);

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
    g.drawText("DR.KRYOVAK", 895, 48, 155, 30,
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

        const auto fileName = audioProcessor.getDeckFileName(i);

        g.setFont(juce::Font(11.0f));
        g.setColour(accent);
        g.drawText(
            fileName.isEmpty() ? "NO TAPE LOADED" : fileName,
            (int)panel.getX() + 18,
            (int)panel.getY() + 39,
            460, 18,
            juce::Justification::centredLeft,
            true);

        auto cassette = panel.withSizeKeepingCentre(330.0f, 105.0f);
        cassette.setY(panel.getY() + 65.0f);

        g.setColour(secondary);
        g.fillRoundedRectangle(cassette, 8.0f);

        g.setColour(deckColours[i]);
        g.drawRoundedRectangle(cassette, 8.0f, 2.0f);

        const float reelY = cassette.getCentreY();

        for (int reel = 0; reel < 2; ++reel)
        {
            const float reelX = cassette.getX()
                + cassette.getWidth() *
                (reel == 0 ? 0.28f : 0.72f);

            g.setColour(background.darker(0.6f));
            g.fillEllipse(
                reelX - 25.0f, reelY - 25.0f, 50.0f, 50.0f);

            g.setColour(deckColours[i]);
            g.drawEllipse(
                reelX - 25.0f, reelY - 25.0f, 50.0f, 50.0f, 2.0f);

            g.fillEllipse(
                reelX - 7.0f, reelY - 7.0f, 14.0f, 14.0f);
        }

        auto waveform = panel.reduced(18.0f, 0.0f);
        waveform.setY(panel.getBottom() - 78.0f);
        waveform.setHeight(30.0f);

        g.setColour(background.darker(0.6f));
        g.fillRoundedRectangle(waveform, 5.0f);

        g.setColour(deckColours[i]);

        auto sample = audioProcessor.getDeckSample(i);

        if (sample != nullptr && sample->getNumSamples() > 0)
        {
            const auto* data = sample->getReadPointer(0);
            const int totalSamples = sample->getNumSamples();

            for (int x = 0; x < 150; ++x)
            {
                const int position = juce::jlimit(
                    0, totalSamples - 1,
                    x * totalSamples / 150);

                const float height =
                    std::abs(data[position]) *
                    waveform.getHeight() * 0.9f;

                const float px = waveform.getX()
                    + (float)x * waveform.getWidth() / 150.0f;

                g.drawLine(
                    px, waveform.getCentreY() - height,
                    px, waveform.getCentreY() + height,
                    1.5f);
            }
        }
        else
        {
            for (int x = 0; x < 100; ++x)
            {
                const float height = 3.0f +
                    std::abs(std::sin(
                        (float)x * 0.55f + (float)i)) * 10.0f;

                const float px = waveform.getX()
                    + (float)x * waveform.getWidth() / 100.0f;

                g.drawLine(
                    px, waveform.getCentreY() - height,
                    px, waveform.getCentreY() + height,
                    1.5f);
            }
        }
    }
}

void TAPEZONEAudioProcessorEditor::resized()
{
    themeSelector.setBounds(690, 48, 190, 30);

    for (int i = 0; i < 4; ++i)
    {
        const int column = i % 2;
        const int row = i / 2;

        const int panelX = 30 + column * 525;
        const int panelY = 135 + row * 295;

        const int buttonWidth = 95;
        const int buttonHeight = 27;
        const int gap = 8;

        const int totalWidth = buttonWidth * 4 + gap * 3;
        const int startX = panelX + (505 - totalWidth) / 2;
        const int buttonY = panelY + 235;

        loadButtons[i]->setBounds(
            startX, buttonY, buttonWidth, buttonHeight);

        playButtons[i]->setBounds(
            startX + buttonWidth + gap,
            buttonY, buttonWidth, buttonHeight);

        stopButtons[i]->setBounds(
            startX + (buttonWidth + gap) * 2,
            buttonY, buttonWidth, buttonHeight);

        loopButtons[i]->setBounds(
            startX + (buttonWidth + gap) * 3,
            buttonY, buttonWidth, buttonHeight);
    }
}
