#include "PluginEditor.h"
#include "Presets.h"

using namespace subvox;

namespace
{
const juce::Colour bg      { 0xff0e0e12 };
const juce::Colour panel   { 0xff1a1a22 };
const juce::Colour accent  { 0xffb26bff };
const juce::Colour textDim { 0xff8d8d9a };
}

SubvoxEditor::SubvoxEditor (SubvoxProcessor& p) : AudioProcessorEditor (&p), proc (p)
{
    for (int i = 0; i < NumParams; ++i)
    {
        auto& k = knobs[(size_t) i];
        const auto& d = paramDefs[i];
        auto* prm = proc.apvts.getParameter (d.id);

        k.slider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
        k.slider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 70, 16);
        k.slider.setColour (juce::Slider::rotarySliderFillColourId, accent);
        k.slider.setColour (juce::Slider::thumbColourId, juce::Colours::white);
        k.slider.setColour (juce::Slider::textBoxTextColourId, juce::Colours::white);
        k.slider.setColour (juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
        k.slider.setTextValueSuffix (d.unit);
        const double range = (double) d.max - (double) d.min;
        k.slider.setNumDecimalPlacesToDisplay (range > 100.0 ? 0 : (range > 10.0 ? 1 : 2));
        k.attachment = std::make_unique<juce::SliderParameterAttachment> (*prm, k.slider, nullptr);

        k.label.setText (d.name, juce::dontSendNotification);
        k.label.setJustificationType (juce::Justification::centred);
        k.label.setColour (juce::Label::textColourId, textDim);
        k.label.setFont (juce::FontOptions (12.f));

        addAndMakeVisible (k.slider);
        addAndMakeVisible (k.label);
    }

    for (auto* b : { &simpleBtn, &advancedBtn })
    {
        b->setClickingTogglesState (true);
        b->setRadioGroupId (10);
        b->setColour (juce::TextButton::buttonColourId, panel);
        b->setColour (juce::TextButton::buttonOnColourId, accent);
        addAndMakeVisible (b);
    }
    for (auto* b : { &mainBtn, &adlibBtn })
    {
        b->setClickingTogglesState (true);
        b->setRadioGroupId (11);
        b->setColour (juce::TextButton::buttonColourId, panel);
        b->setColour (juce::TextButton::buttonOnColourId, accent);
        b->onClick = [this] { selectPreset(); };
        addAndMakeVisible (b);
    }
    for (size_t i = 0; i < artistBtns.size(); ++i)
    {
        auto& b = artistBtns[i];
        b.setButtonText (artistNames[i]);
        b.setClickingTogglesState (true);
        b.setRadioGroupId (12);
        b.setColour (juce::TextButton::buttonColourId, panel);
        b.setColour (juce::TextButton::buttonOnColourId, accent);
        b.onClick = [this, i] { selectedArtist = (int) i; selectPreset(); };
        addAndMakeVisible (b);
    }

    // Restore UI state
    const int cp = proc.getCurrentPreset();
    mainBtn.setToggleState (cp < 8, juce::dontSendNotification);
    adlibBtn.setToggleState (cp >= 8, juce::dontSendNotification);
    if (cp >= 0)
    {
        selectedArtist = cp % 8;
        artistBtns[(size_t) selectedArtist].setToggleState (true, juce::dontSendNotification);
    }

    simpleBtn.onClick   = [this] { setAdvanced (false); };
    advancedBtn.onClick = [this] { setAdvanced (true); };
    const bool adv = (bool) proc.apvts.state.getProperty ("advanced", false);
    simpleBtn.setToggleState (! adv, juce::dontSendNotification);
    advancedBtn.setToggleState (adv, juce::dontSendNotification);
    setAdvanced (adv);
}

void SubvoxEditor::selectPreset()
{
    if (selectedArtist >= 0)
        proc.loadPreset (selectedArtist + (adlibBtn.getToggleState() ? 8 : 0));
}

void SubvoxEditor::setAdvanced (bool adv)
{
    advanced = adv;
    proc.apvts.state.setProperty ("advanced", adv, nullptr);
    for (int i = 0; i < NumParams; ++i)
    {
        const bool simpleKnob = (i == OutGain || i == Intensity);
        const bool show = adv || simpleKnob;
        knobs[(size_t) i].slider.setVisible (show);
        knobs[(size_t) i].label.setVisible (show);
    }
    setSize (700, adv ? 590 : 430);
    resized();
}

void SubvoxEditor::paint (juce::Graphics& g)
{
    g.fillAll (bg);
    g.setColour (juce::Colours::white);
    g.setFont (juce::FontOptions (26.f, juce::Font::bold));
    g.drawText ("SUBVOX", 20, 10, 200, 32, juce::Justification::centredLeft);
    g.setColour (textDim);
    g.setFont (juce::FontOptions (12.f));
    g.drawText ("underground vocal chain", 20, 38, 200, 14, juce::Justification::centredLeft);

    g.setFont (juce::FontOptions (11.f));
    g.drawText ("Presets are original interpretations inspired by each artist's general sound. No endorsement implied.",
                20, getHeight() - 22, getWidth() - 40, 14, juce::Justification::centredLeft);
}

void SubvoxEditor::resized()
{
    auto area = getLocalBounds().reduced (20);
    area.removeFromBottom (14);

    auto header = area.removeFromTop (36);
    advancedBtn.setBounds (header.removeFromRight (90));
    header.removeFromRight (6);
    simpleBtn.setBounds (header.removeFromRight (90));
    area.removeFromTop (20);

    auto bankRow = area.removeFromTop (30);
    mainBtn.setBounds (bankRow.removeFromLeft (110));
    bankRow.removeFromLeft (6);
    adlibBtn.setBounds (bankRow.removeFromLeft (110));
    area.removeFromTop (12);

    if (! advanced)
    {
        const int cols = 4, rows = 2, gap = 8;
        const int w = (area.getWidth() - gap * (cols - 1)) / cols;
        const int h = 62;
        for (int i = 0; i < 8; ++i)
            artistBtns[(size_t) i].setBounds (area.getX() + (i % cols) * (w + gap),
                                              area.getY() + (i / cols) * (h + gap), w, h);
        area.removeFromTop (rows * (h + gap) + 14);

        auto row = area.removeFromTop (130);
        const int kw = 120;
        auto centre = row.withSizeKeepingCentre (kw * 2 + 20, row.getHeight());
        for (int idx : { (int) Intensity, (int) OutGain })
        {
            auto cell = centre.removeFromLeft (kw);
            knobs[(size_t) idx].label.setBounds (cell.removeFromTop (16));
            knobs[(size_t) idx].slider.setBounds (cell);
            centre.removeFromLeft (20);
        }
    }
    else
    {
        const int gap = 6;
        const int w = (area.getWidth() - gap * 7) / 8;
        for (int i = 0; i < 8; ++i)
            artistBtns[(size_t) i].setBounds (area.getX() + i * (w + gap), area.getY(), w, 28);
        area.removeFromTop (28 + 14);

        const int cols = 6, rows = 5;
        const int cw = area.getWidth() / cols;
        const int ch = area.getHeight() / rows;
        for (int i = 0; i < NumParams; ++i)
        {
            auto cell = juce::Rectangle<int> (area.getX() + (i % cols) * cw, area.getY() + (i / cols) * ch, cw, ch).reduced (4, 2);
            knobs[(size_t) i].label.setBounds (cell.removeFromTop (14));
            knobs[(size_t) i].slider.setBounds (cell);
        }
    }
}
