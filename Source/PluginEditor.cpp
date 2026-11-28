
#include "PluginEditor.h"
#include <cmath>

TAPEZONEAudioProcessorEditor::TAPEZONEAudioProcessorEditor(
    TAPEZONEAudioProcessor& p)
    : AudioProcessorEditor(&p), audioProcessor(p)
{
    setSize(1400, 820);
}

TAPEZONEAudioProcessorEditor::~TAPEZONEAudioProcessorEditor() = default;

void TAPEZONEAudioProcessorEditor::paint(juce::Graphics& g)
{
    using namespace juce;

    g.fillAll(Colour(5, 8, 15));

    auto body = getLocalBounds().toFloat().reduced(12);

    ColourGradient metal(
        Colour(65, 73, 88), 0, 0,
        Colour(15, 19, 29), 1400, 820, false);

    g.setGradientFill(metal);
    g.fillRoundedRectangle(body, 30);

    g.setColour(Colour(125, 143, 165));
    g.drawRoundedRectangle(body, 30, 3);

    // TOP CONTROL PANEL
    g.setColour(Colour(8, 12, 21));
    g.fillRoundedRectangle(35, 28, 1330, 86, 15);

    g.setColour(Colour(40, 220, 255));
    g.setFont(Font(42, Font::bold));
    g.drawText("TAPEZONE", 65, 35, 350, 48,
        Justification::centredLeft);

    g.setColour(Colours::white);
    g.setFont(Font(13, Font::bold));
    g.drawText("FOUR TAPE GHETTO BLASTER  //  ZONE OF LOOPS",
        70, 80, 450, 20, Justification::centredLeft);

    // BPM DISPLAY
    g.setColour(Colour(0, 0, 0));
    g.fillRoundedRectangle(570, 43, 210, 54, 8);

    g.setColour(Colour(40, 255, 210));
    g.setFont(Font(28, Font::bold));
    g.drawText("120.0 BPM", 575, 47, 200, 42,
        Justification::centred);

    // MASTER DISPLAY
    g.setColour(Colour(5, 12, 20));
    g.fillRoundedRectangle(820, 43, 500, 54, 8);

    for (int i = 0; i < 70; ++i)
    {
        float h = 5.0f + std::abs(
            std::sin(i * 0.37f)) * 27.0f;

        Colour c = i < 24 ? Colour(35, 220, 255)
            : i < 48 ? Colour(80, 255, 170)
            : Colour(210, 70, 255);

        g.setColour(c);
        float x = 835.0f + i * 6.8f;
        g.fillRoundedRectangle(x, 70.0f - h / 2,
            3.5f, h, 1.5f);
    }

    // NEON SPEAKER FUNCTION
    auto drawSpeaker = [&](float cx, float cy, Colour neon)
    {
        g.setColour(Colour(0, 0, 0));
        g.fillEllipse(cx - 112, cy - 112, 224, 224);

        g.setColour(Colour(45, 52, 67));
        g.drawEllipse(cx - 110, cy - 110, 220, 220, 8);

        for (int r = 0; r < 5; ++r)
        {
            float radius = 94.0f - r * 14.0f;

            g.setColour(neon.withAlpha(
                0.18f + r * 0.10f));

            g.drawEllipse(cx - radius, cy - radius,
                radius * 2, radius * 2, 5.0f);
        }

        g.setColour(Colour(17, 24, 35));
        g.fillEllipse(cx - 54, cy - 54, 108, 108);

        g.setColour(neon);
        g.drawEllipse(cx - 54, cy - 54, 108, 108, 4);

        g.setColour(Colour(37, 44, 57));
        g.fillEllipse(cx - 38, cy - 38, 76, 76);

        g.setColour(neon.withAlpha(0.8f));
        g.drawEllipse(cx - 38, cy - 38, 76, 76, 3);

        g.setColour(Colour(9, 13, 22));
        g.fillEllipse(cx - 17, cy - 17, 34, 34);

        g.setColour(neon);
        g.fillEllipse(cx - 7, cy - 7, 14, 14);
    };

    // LEFT AND RIGHT NEON SPEAKERS
    drawSpeaker(165, 405, Colour(30, 190, 255));
    drawSpeaker(1235, 405, Colour(185, 65, 255));

    g.setColour(Colour(40, 220, 255));
    g.setFont(Font(15, Font::bold));
    g.drawText("BASS SYSTEM", 65, 535, 200, 25,
        Justification::centred);

    g.setColour(Colour(185, 65, 255));
    g.drawText("BASS SYSTEM", 1135, 535, 200, 25,
        Justification::centred);

    // FOUR CASSETTE DECKS
    const Colour colours[4] =
    {
        Colour(35, 190, 255),
        Colour(255, 170, 45),
        Colour(35, 235, 190),
        Colour(185, 75, 255)
    };

    const String names[4] =
    {
        "01  ICE",
        "02  AMBER",
        "03  AQUA",
        "04  VIOLET"
    };

    for (int i = 0; i < 4; ++i)
    {
        int col = i % 2;
        int row = i / 2;

        float x = 300.0f + col * 410.0f;
        float y = 135.0f + row * 305.0f;

        Rectangle<float> panel(x, y, 395, 290);

        g.setColour(Colour(7, 12, 22));
        g.fillRoundedRectangle(panel, 14);

        g.setColour(colours[i]);
        g.drawRoundedRectangle(panel, 14, 2.5f);

        g.setFont(Font(19, Font::bold));
        g.drawText(names[i], x + 16, y + 9, 200, 27,
            Justification::centredLeft);

        // CASSETTE BODY
        Rectangle<float> cassette(
            x + 25, y + 43, 345, 112);

        g.setColour(Colour(43, 52, 66));
        g.fillRoundedRectangle(cassette, 9);

        g.setColour(colours[i]);
        g.drawRoundedRectangle(cassette, 9, 2);

        // CASSETTE WINDOW
        g.setColour(Colour(8, 13, 22));
        g.fillRoundedRectangle(
            x + 83, y + 55, 230, 83, 8);

        // CASSETTE REELS
        for (int r = 0; r < 2; ++r)
        {
            float rx = x + (r == 0 ? 132 : 264);
            float ry = y + 96;

            g.setColour(Colour(35, 43, 56));
            g.fillEllipse(rx - 27, ry - 27, 54, 54);

            g.setColour(colours[i]);
            g.drawEllipse(rx - 27, ry - 27, 54, 54, 3);

            g.drawEllipse(rx - 15, ry - 15, 30, 30, 2);
            g.fillEllipse(rx - 5, ry - 5, 10, 10);
        }

        // WAVEFORM DISPLAY
        Rectangle<float> wave(
            x + 15, y + 169, 365, 54);

        g.setColour(Colour(2, 7, 14));
        g.fillRoundedRectangle(wave, 5);

        g.setColour(colours[i]);

        for (int n = 0; n < 100; ++n)
        {
            float h = 3.0f + std::abs(
                std::sin(n * 0.42f + i)) * 21.0f;

            float px = wave.getX()
                + n * wave.getWidth() / 100.0f;

            g.drawLine(px, wave.getCentreY() - h,
                px, wave.getCentreY() + h, 2.0f);
        }

        // CONTROL BUTTONS - VISUAL DESIGN
        const String buttons[4] =
        {
            "LOAD", "PLAY", "STOP", "LOOP"
        };

        for (int b = 0; b < 4; ++b)
        {
            float bx = x + 17 + b * 91;

            g.setColour(Colour(20, 28, 41));
            g.fillRoundedRectangle(
                bx, y + 237, 79, 34, 7);

            g.setColour(colours[i]);
            g.drawRoundedRectangle(
                bx, y + 237, 79, 34, 7, 1.5f);

            g.setFont(Font(12, Font::bold));
            g.drawText(buttons[b],
                (int)bx, (int)y + 237, 79, 34,
                Justification::centred);
        }
    }

    // BOTTOM BOOMBOX CONTROL STRIP
    g.setColour(Colour(7, 11, 19));
    g.fillRoundedRectangle(300, 755, 805, 40, 9);

    g.setColour(Colour(40, 220, 255));
    g.setFont(Font(14, Font::bold));
    g.drawText("TAPEZONE  //  FOUR DECKS  //  NEON BASS",
        315, 758, 775, 32, Justification::centred);
}

void TAPEZONEAudioProcessorEditor::resized()
{
}
