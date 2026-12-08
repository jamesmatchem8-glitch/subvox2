#pragma once
#include "PluginProcessor.h"
#include <array>
#include <memory>

class SubvoxEditor : public juce::AudioProcessorEditor
{
public:
    explicit SubvoxEditor (SubvoxProcessor&);
    ~SubvoxEditor() override = default;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    struct Knob
    {
        juce::Slider slider;
        juce::Label label;
        std::unique_ptr<juce::SliderParameterAttachment> attachment; // destroyed before slider
    };

    void setAdvanced (bool adv);
    void selectPreset();

    SubvoxProcessor& proc;
    bool advanced = false;
    int selectedArtist = -1;

    std::array<Knob, subvox::NumParams> knobs;
    juce::TextButton simpleBtn { "Simple" }, advancedBtn { "Advanced" };
    juce::TextButton mainBtn { "Main Vocal" }, adlibBtn { "Adlib" };
    std::array<juce::TextButton, 8> artistBtns;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SubvoxEditor)
};
