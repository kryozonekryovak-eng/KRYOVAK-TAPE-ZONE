
#include "PluginEditor.h"
#include <cmath>

TAPEZONEAudioProcessorEditor::TAPEZONEAudioProcessorEditor(
    TAPEZONEAudioProcessor& processor)
    : AudioProcessorEditor(&processor),
      audioProcessor(processor)
{
    setSize(1100, 760);

    const juce::StringArray deckNames {
        "ICE DECK 01",
        "GOLD DECK 02",
        "AQUA DECK 03",
        "VIOLET DECK 04"
    };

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
        loopButtons[i]->setToggleState(
            audioProcessor.isDeckLooping(i),
            juce::dontSendNotification);

        loopButtons[i]->onClick = [this, i]
        {
            audioProcessor.setDeckLooping(
                i, loopButtons[i]->getToggleState());
        };

        loadButtons[i]->setColour(
            juce::TextButton::buttonColourId,
            juce::Colour(0xff17465b));

        playButtons[i]->setColour(
            juce::TextButton::buttonColourId,
            juce::Colour(0xff126044));

        stopButtons[i]->setColour(
            juce::TextButton::buttonColourId,
            juce::Colour(0xff673333));

        loopButtons[i]->setColour(
            juce::TextButton::buttonColourId,
            juce::Colour(0xff493b70));

        for (auto* button : {
            loadButtons[i].get(),
            playButtons[i].get(),
            stopButtons[i].get(),
            loopButtons[i].get() })
        {
            button->setColour(
                juce::TextButton::textColourOffId,
                juce::Colours::white);
        }
    }
}

TAPEZONEAudioProcessorEditor::~TAPEZONEAudioProcessorEditor() = default;

void TAPEZONEAudioProcessorEditor::loadDeck(int deck)
{
    fileChoosers[deck] = std::make_unique<juce::FileChooser>(
        "Choose a sample for TAPEZONE",
        juce::File{},
        "*.wav;*.wave;*.aif;*.aiff;*.flac;*.mp3");

    juce::Component::SafePointer<TAPEZONEAudioProcessorEditor> safeThis(this);

    fileChoosers[deck]->launchAsync(
        juce::FileBrowserComponent::openMode
            | juce::FileBrowserComponent::canSelectFiles,
        [safeThis, deck](const juce::FileChooser& chooser)
        {
            if (safeThis == nullptr)
                return;

            const auto file = chooser.getResult();

            if (file.existsAsFile())
            {
                const bool loaded =
                    safeThis->audioProcessor.loadSample(deck, file);

                if (!loaded)
                    juce::AlertWindow::showMessageBoxAsync(
                        juce::AlertWindow::WarningIcon,
                        "TAPEZONE",
                        "Could not load that audio file.");

                safeThis->repaint();
            }
        },
        this);
}

void TAPEZONEAudioProcessorEditor::paint(juce::Graphics& g)
{
    const juce::Colour background(0xff090d16);
    const juce::Colour metal(0xff202a38);

    const juce::Colour deckColours[4] = {
        juce::Colour(0xff26cfff),
        juce::Colour(0xffffb52e),
        juce::Colour(0xff21e0c0),
        juce::Colour(0xffb77aff)
    };

    g.fillAll(background);

    g.setGradientFill(
        juce::ColourGradient(
            juce::Colour(0xff273449),
            0.0f, 0.0f,
            background,
            0.0f, 760.0f,
            false));

    g.fillRoundedRectangle(
        getLocalBounds().toFloat().reduced(12.0f),
        24.0f);

    // Main title
    g.setColour(juce::Colours::white);
    g.setFont(juce::Font(34.0f, juce::Font::bold));
    g.drawText(
        "TAPEZONE",
        0, 18, getWidth(), 42,
        juce::Justification::centred);

    g.setColour(juce::Colour(0xff26cfff));
    g.setFont(14.0f);
    g.drawText(
        "FOUR TAPE GHETTO BLASTER  //  ZONE OF LOOPS",
        0, 61, getWidth(), 24,
        juce::Justification::centred);

    // BPM display
    g.setColour(juce::Colour(0xff101923));
    g.fillRoundedRectangle(470.0f, 91.0f, 160.0f, 38.0f, 8.0f);

    g.setColour(juce::Colour(0xff35e6ff));
    g.setFont(juce::Font(21.0f, juce::Font::bold));
    g.drawText(
        "120.0 BPM",
        470, 91, 160, 38,
        juce::Justification::centred);

    // Neon speaker artwork
    for (int side = 0; side < 2; ++side)
    {
        const float centreX = side == 0 ? 120.0f : 980.0f;
        const float centreY = 390.0f;

        const juce::Colour glow = side == 0
            ? juce::Colour(0xff20cfff)
            : juce::Colour(0xffa45aff);

        for (int ring = 0; ring < 5; ++ring)
        {
            const float radius = 112.0f - ring * 15.0f;

            g.setColour(glow.withAlpha(
                0.15f + ring * 0.12f));

            g.drawEllipse(
                centreX - radius,
                centreY - radius,
                radius * 2.0f,
                radius * 2.0f,
                3.0f);
        }

        g.setColour(juce::Colour(0xff111b29));
        g.fillEllipse(centreX - 55.0f, centreY - 55.0f,
                      110.0f, 110.0f);

        g.setColour(glow);
        g.drawEllipse(centreX - 55.0f, centreY - 55.0f,
                      110.0f, 110.0f, 4.0f);

        g.setColour(juce::Colour(0xff33465c));
        g.fillEllipse(centreX - 28.0f, centreY - 28.0f,
                      56.0f, 56.0f);

        g.setColour(glow);
        g.drawEllipse(centreX - 28.0f, centreY - 28.0f,
                      56.0f, 56.0f, 3.0f);
    }

    // Four cassette decks
    for (int deck = 0; deck < 4; ++deck)
    {
        const int column = deck % 2;
        const int row = deck / 2;

        const float x = 245.0f + column * 405.0f;
        const float y = 145.0f + row * 260.0f;
        const float width = 390.0f;
        const float height = 235.0f;

        g.setColour(juce::Colour(0xff111b29));
        g.fillRoundedRectangle(x, y, width, height, 14.0f);

        g.setColour(deckColours[deck]);
        g.drawRoundedRectangle(
            x, y, width, height, 14.0f, 2.5f);

        g.setColour(deckColours[deck]);
        g.setFont(juce::Font(17.0f, juce::Font::bold));
        g.drawText(
            "TAPE " + juce::String(deck + 1),
            static_cast<int>(x + 16),
            static_cast<int>(y + 10),
            150, 25,
            juce::Justification::left);

        // Cassette body
        g.setColour(metal);
        g.fillRoundedRectangle(
            x + 18.0f, y + 43.0f, width - 36.0f, 57.0f, 8.0f);

        g.setColour(deckColours[deck].withAlpha(0.8f));
        g.drawRoundedRectangle(
            x + 18.0f, y + 43.0f, width - 36.0f, 57.0f, 8.0f, 2.0f);

        // Cassette reels
        for (int reel = 0; reel < 2; ++reel)
        {
            const float reelX = x + 115.0f + reel * 125.0f;
            const float reelY = y + 71.0f;

            g.setColour(juce::Colour(0xff080e18));
            g.fillEllipse(reelX - 18.0f, reelY - 18.0f,
                          36.0f, 36.0f);

            g.setColour(deckColours[deck]);
            g.drawEllipse(reelX - 18.0f, reelY - 18.0f,
                          36.0f, 36.0f, 2.0f);

            g.drawEllipse(reelX - 7.0f, reelY - 7.0f,
                          14.0f, 14.0f, 2.0f);
        }

        // File name
        g.setColour(juce::Colours::white);
        g.setFont(12.0f);

        const auto fileName = audioProcessor.getDeckFileName(deck);

        g.drawText(
            fileName.isEmpty() ? "NO TAPE LOADED" : fileName,
            static_cast<int>(x + 18),
            static_cast<int>(y + 105),
            static_cast<int>(width - 36),
            20,
            juce::Justification::centredLeft);

        // Waveform display
        const float waveX = x + 18.0f;
        const float waveY = y + 132.0f;
        const float waveWidth = width - 36.0f;
        const float waveHeight = 32.0f;
        const float centreY = waveY + waveHeight * 0.5f;

        g.setColour(juce::Colour(0xff080e18));
        g.fillRoundedRectangle(
            waveX, waveY, waveWidth, waveHeight, 5.0f);

        g.setColour(deckColours[deck]);

        auto sample = audioProcessor.getDeckSample(deck);

        if (sample != nullptr && sample->getNumSamples() > 0)
        {
            const int length = sample->getNumSamples();
            const int bars = static_cast<int>(waveWidth);

            for (int i = 0; i < bars; ++i)
            {
                const int sampleIndex = juce::jlimit(
                    0, length - 1,
                    static_cast<int>(
                        (static_cast<double>(i) / bars) * length));

                const float value = sample->getSample(0, sampleIndex);
                const float amplitude =
                    juce::jlimit(1.0f, 14.0f,
                        std::abs(value) * 28.0f);

                g.drawVerticalLine(
                    static_cast<int>(waveX + i),
                    centreY - amplitude,
                    centreY + amplitude);
            }
        }
        else
        {
            g.drawLine(
                waveX, centreY,
                waveX + waveWidth, centreY,
                1.5f);
        }

        // Playback status
        g.setColour(audioProcessor.isDeckPlaying(deck)
            ? juce::Colour(0xff42ff9b)
            : juce::Colour(0xff778899));

        g.setFont(11.0f);

        g.drawText(
            audioProcessor.isDeckPlaying(deck)
                ? "PLAYING"
                : "STOPPED",
            static_cast<int>(x + 18),
            static_cast<int>(y + 165),
            90, 16,
            juce::Justification::left);
    }

    // Bottom branding
    g.setColour(juce::Colour(0xff26cfff));
    g.setFont(12.0f);
    g.drawText(
        "DR.KRYOVAK  //  KRYOZONE",
        0, 730, getWidth(), 18,
        juce::Justification::centred);
}

void TAPEZONEAudioProcessorEditor::resized()
{
    for (int deck = 0; deck < 4; ++deck)
    {
        const int column = deck % 2;
        const int row = deck / 2;

        const int x = 263 + column * 405;
        const int y = 145 + row * 260;

        const int buttonY = y + 198;
        const int buttonWidth = 83;
        const int buttonHeight = 27;
        const int spacing = 7;

        loadButtons[deck]->setBounds(
            x, buttonY, buttonWidth, buttonHeight);

        playButtons[deck]->setBounds(
            x + buttonWidth + spacing,
            buttonY, buttonWidth, buttonHeight);

        stopButtons[deck]->setBounds(
            x + (buttonWidth + spacing) * 2,
            buttonY, buttonWidth, buttonHeight);

        loopButtons[deck]->setBounds(
            x + (buttonWidth + spacing) * 3,
            buttonY, buttonWidth, buttonHeight);
    }
}
