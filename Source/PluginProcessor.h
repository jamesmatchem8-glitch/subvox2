#pragma once
#include "Params.h"
#include <array>
#include <atomic>

class SubvoxProcessor : public juce::AudioProcessor
{
public:
    SubvoxProcessor();
    ~SubvoxProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "Subvox"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 4.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock&) override;
    void setStateInformation (const void*, int) override;

    // Message-thread only. 0-7 main, 8-15 adlib.
    void loadPreset (int index);
    int getCurrentPreset() const { return currentPreset.load(); }

    juce::AudioProcessorValueTreeState apvts;

private:
    static juce::AudioProcessorValueTreeState::ParameterLayout createLayout();

    using Filt = juce::dsp::ProcessorDuplicator<juce::dsp::IIR::Filter<float>, juce::dsp::IIR::Coefficients<float>>;
    using Delay = juce::dsp::DelayLine<float, juce::dsp::DelayLineInterpolationTypes::Linear>;

    void updateFilters (const float* p, bool force);

    std::array<std::atomic<float>*, subvox::NumParams> raw {};
    std::atomic<int> currentPreset { -1 };

    double sr = 44100.0;

    // Foundation
    Filt hpf, eqLow, eqMid, eqHigh, cloud;
    float lastHpf = -1.f, lastEqLow = -99.f, lastEqMid = -99.f, lastEqMidF = -1.f, lastEqMidQ = -1.f,
          lastEqHigh = -99.f, lastCloud = -1.f;

    // Saturation / lo-fi
    std::array<float, 2> held { 0.f, 0.f };
    std::array<int, 2> holdCount { 0, 0 };

    // Dynamics
    juce::dsp::Compressor<float> comp;
    juce::dsp::Limiter<float> limiter;

    // De-esser
    std::array<juce::dsp::IIR::Filter<float>, 2> deessDet, deessHp;
    float deessEnv = 0.f, lastDeessFreq = -1.f;

    // Time-based
    juce::dsp::Chorus<float> doubler;
    Delay delayLine { 192000 * 2 };
    std::array<float, 2> dlySmoothed { 0.f, 0.f }, dlyLp { 0.f, 0.f };
    juce::Reverb reverb;

    // Gain smoothing
    float lastInGain = 1.f, lastMakeup = 1.f, lastOutGain = 1.f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SubvoxProcessor)
};
