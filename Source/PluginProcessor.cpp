#include "PluginProcessor.h"
#include "PluginEditor.h"
#include "Presets.h"

using namespace subvox;

juce::AudioProcessorValueTreeState::ParameterLayout SubvoxProcessor::createLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;
    for (int i = 0; i < NumParams; ++i)
    {
        const auto& d = paramDefs[i];
        juce::NormalisableRange<float> range (d.min, d.max);
        if (d.skewCentre > 0.f)
            range.setSkewForCentre (d.skewCentre);

        layout.add (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { d.id, 1 }, d.name, range, d.def,
            juce::AudioParameterFloatAttributes().withLabel (d.unit)));
    }
    return layout;
}

SubvoxProcessor::SubvoxProcessor()
    : AudioProcessor (BusesProperties()
                          .withInput ("Input", juce::AudioChannelSet::stereo(), true)
                          .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "STATE", createLayout())
{
    for (int i = 0; i < NumParams; ++i)
        raw[(size_t) i] = apvts.getRawParameterValue (paramDefs[i].id);
}

bool SubvoxProcessor::isBusesLayoutSupported (const BusesLayout& l) const
{
    return l.getMainOutputChannelSet() == juce::AudioChannelSet::stereo()
        && l.getMainInputChannelSet()  == juce::AudioChannelSet::stereo();
}

void SubvoxProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    sr = sampleRate;
    juce::dsp::ProcessSpec spec { sampleRate, (juce::uint32) samplesPerBlock, 2 };

    for (auto* f : { &hpf, &eqLow, &eqMid, &eqHigh, &cloud })
    {
        f->prepare (spec);
        f->reset();
    }

    comp.prepare (spec);
    comp.reset();
    limiter.prepare (spec);
    limiter.setThreshold (-1.0f);
    limiter.setRelease (60.0f);
    limiter.reset();

    doubler.prepare (spec);
    doubler.setRate (0.7f);
    doubler.setFeedback (0.f);
    doubler.reset();

    delayLine.setMaximumDelayInSamples ((int) (sampleRate * 1.5));
    delayLine.prepare (spec);
    delayLine.reset();

    reverb.setSampleRate (sampleRate);
    reverb.reset();

    for (auto& f : deessDet) f.reset();
    for (auto& f : deessHp)  f.reset();
    deessEnv = 0.f;
    held = { 0.f, 0.f };
    holdCount = { 0, 0 };
    dlyLp = { 0.f, 0.f };

    // Force first coefficient computation
    float p[NumParams];
    for (int i = 0; i < NumParams; ++i) p[i] = raw[(size_t) i]->load();
    lastHpf = lastEqLow = lastEqMid = lastEqMidF = lastEqMidQ = lastEqHigh = lastCloud = lastDeessFreq = -999.f;
    updateFilters (p, true);

    lastInGain  = juce::Decibels::decibelsToGain (p[InGain]);
    lastMakeup  = juce::Decibels::decibelsToGain (p[CompMakeup]);
    lastOutGain = juce::Decibels::decibelsToGain (p[OutGain]);
    dlySmoothed = { (float) (p[DlyTime] * 0.001 * sr), (float) (p[DlyTime] * 1.25 * 0.001 * sr) };
}

void SubvoxProcessor::updateFilters (const float* p, bool)
{
    using Coeffs = juce::dsp::IIR::Coefficients<float>;
    const auto maxF = (float) (sr * 0.45);
    auto clampF = [maxF] (float f) { return juce::jlimit (20.f, maxF, f); };

    if (p[Hpf] != lastHpf)
    {
        lastHpf = p[Hpf];
        *hpf.state = *Coeffs::makeHighPass (sr, clampF (p[Hpf]));
    }
    if (p[EqLow] != lastEqLow)
    {
        lastEqLow = p[EqLow];
        *eqLow.state = *Coeffs::makeLowShelf (sr, 200.f, 0.707f, juce::Decibels::decibelsToGain (p[EqLow]));
    }
    if (p[EqMidGain] != lastEqMid || p[EqMidFreq] != lastEqMidF || p[EqMidQ] != lastEqMidQ)
    {
        lastEqMid = p[EqMidGain]; lastEqMidF = p[EqMidFreq]; lastEqMidQ = p[EqMidQ];
        *eqMid.state = *Coeffs::makePeakFilter (sr, clampF (p[EqMidFreq]), p[EqMidQ], juce::Decibels::decibelsToGain (p[EqMidGain]));
    }
    if (p[EqHigh] != lastEqHigh)
    {
        lastEqHigh = p[EqHigh];
        *eqHigh.state = *Coeffs::makeHighShelf (sr, clampF (5000.f), 0.707f, juce::Decibels::decibelsToGain (p[EqHigh]));
    }
    if (p[Cloud] != lastCloud)
    {
        lastCloud = p[Cloud];
        *cloud.state = *Coeffs::makeHighShelf (sr, clampF (11000.f), 0.707f, juce::Decibels::decibelsToGain (p[Cloud] * 8.f));
    }
    if (p[DeEssFreq] != lastDeessFreq)
    {
        lastDeessFreq = p[DeEssFreq];
        auto det = Coeffs::makeBandPass (sr, clampF (p[DeEssFreq]), 1.5f);
        auto hp  = Coeffs::makeHighPass (sr, clampF (p[DeEssFreq] * 0.7f));
        for (auto& f : deessDet) f.coefficients = det;
        for (auto& f : deessHp)  f.coefficients = hp;
    }
}

void SubvoxProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    const int n = buffer.getNumSamples();
    if (buffer.getNumChannels() < 2 || n == 0)
        return;

    float p[NumParams];
    for (int i = 0; i < NumParams; ++i) p[i] = raw[(size_t) i]->load();

    // Intensity macro: 0.5 = preset as-is, 0 = effects off, 1 = double strength.
    const float s = p[Intensity] * 2.f;
    auto macro = [s] (float v) { return juce::jlimit (0.f, 1.f, v * s); };
    const float drive  = macro (p[Drive]);
    const float crush  = macro (p[Crush]);
    const float dblMix = macro (p[DblMix]);
    const float dlyMix = macro (p[DlyMix]);
    const float revMix = macro (p[RevMix]);

    updateFilters (p, false);

    juce::dsp::AudioBlock<float> block (buffer);
    juce::dsp::ProcessContextReplacing<float> ctx (block);

    // 1. Foundation: input gain + low cut
    {
        const float g = juce::Decibels::decibelsToGain (p[InGain]);
        buffer.applyGainRamp (0, n, lastInGain, g);
        lastInGain = g;
        hpf.process (ctx);
    }

    // 2. Saturation + crush
    if (drive > 0.001f || crush > 0.001f)
    {
        const float k      = 1.f + drive * 14.f;
        const float comp_  = 1.f / std::sqrt (k);
        const float levels = std::pow (2.f, (16.f - crush * 11.f) - 1.f);
        const int   hold   = 1 + (int) std::floor (crush * crush * 7.f);
        const float mix    = p[SatMix];

        for (int ch = 0; ch < 2; ++ch)
        {
            auto* d = buffer.getWritePointer (ch);
            auto& h = held[(size_t) ch];
            auto& hc = holdCount[(size_t) ch];
            for (int i = 0; i < n; ++i)
            {
                const float x = d[i];
                float y = x;
                if (drive > 0.001f)
                    y = std::tanh (y * k) * comp_;
                if (crush > 0.001f)
                {
                    if (hc <= 0) { h = std::round (y * levels) / levels; hc = hold; }
                    --hc;
                    y = h;
                }
                d[i] = x + (y - x) * mix;
            }
        }
    }

    // 3. Compressor + makeup
    {
        comp.setThreshold (p[CompThresh]);
        comp.setRatio (p[CompRatio]);
        comp.setAttack (p[CompAtt]);
        comp.setRelease (p[CompRel]);
        comp.process (ctx);
        const float g = juce::Decibels::decibelsToGain (p[CompMakeup]);
        buffer.applyGainRamp (0, n, lastMakeup, g);
        lastMakeup = g;
    }

    // 4. De-esser (split-band: only the highs above the detector are turned down)
    if (p[DeEssAmt] > 0.01f)
    {
        const float amt = p[DeEssAmt];
        const float thr = juce::Decibels::decibelsToGain (-10.f - 20.f * (1.f - amt));
        const float minGain = juce::Decibels::decibelsToGain (-12.f * amt);
        const float atk = 1.f - std::exp (-1.f / (float) (sr * 0.001));
        const float rel = 1.f - std::exp (-1.f / (float) (sr * 0.040));
        auto* l = buffer.getWritePointer (0);
        auto* r = buffer.getWritePointer (1);
        for (int i = 0; i < n; ++i)
        {
            const float det = juce::jmax (std::abs (deessDet[0].processSample (l[i])),
                                          std::abs (deessDet[1].processSample (r[i])));
            deessEnv += (det > deessEnv ? atk : rel) * (det - deessEnv);
            const float g = deessEnv > thr ? juce::jmax (minGain, thr / deessEnv) : 1.f;
            const float hl = deessHp[0].processSample (l[i]);
            const float hr = deessHp[1].processSample (r[i]);
            l[i] = l[i] - hl + hl * g;
            r[i] = r[i] - hr + hr * g;
        }
    }

    // 5. EQ
    eqLow.process (ctx);
    eqMid.process (ctx);
    eqHigh.process (ctx);

    // 6. Doubler
    if (dblMix > 0.001f)
    {
        doubler.setDepth (p[DblDepth]);
        doubler.setCentreDelay (p[DblDelay]);
        doubler.setMix (dblMix * 0.5f);
        doubler.process (ctx);
    }

    // 7. Delay (right channel is offset 1.25x for width)
    if (dlyMix > 0.001f)
    {
        const float fb = p[DlyFb];
        const float a  = std::exp (-juce::MathConstants<float>::twoPi * juce::jlimit (200.f, (float) (sr * 0.45), p[DlyTone]) / (float) sr);
        const float target[2] = { (float) (p[DlyTime] * 0.001 * sr), (float) (p[DlyTime] * 1.25 * 0.001 * sr) };
        const float maxD = (float) (sr * 1.4);
        for (int ch = 0; ch < 2; ++ch)
        {
            auto* d = buffer.getWritePointer (ch);
            auto& sm = dlySmoothed[(size_t) ch];
            auto& lp = dlyLp[(size_t) ch];
            for (int i = 0; i < n; ++i)
            {
                sm += (target[ch] - sm) * 0.002f;
                const float delayed = delayLine.popSample (ch, juce::jlimit (1.f, maxD, sm));
                lp = (1.f - a) * delayed + a * lp;
                const float in = d[i];
                delayLine.pushSample (ch, in + lp * fb);
                d[i] = in + lp * dlyMix;
            }
        }
    }

    // 8. Reverb
    if (revMix > 0.001f)
    {
        juce::Reverb::Parameters rp;
        rp.roomSize = p[RevSize];
        rp.damping  = p[RevDamp];
        rp.wetLevel = revMix * 0.4f;
        rp.dryLevel = 1.f;
        rp.width    = 1.f;
        rp.freezeMode = 0.f;
        reverb.setParameters (rp);
        reverb.processStereo (buffer.getWritePointer (0), buffer.getWritePointer (1), n);
    }

    // 9. Cloud (air) -> output gain -> safety limiter
    cloud.process (ctx);
    {
        const float g = juce::Decibels::decibelsToGain (p[OutGain]);
        buffer.applyGainRamp (0, n, lastOutGain, g);
        lastOutGain = g;
    }
    limiter.process (ctx);
}

void SubvoxProcessor::loadPreset (int index)
{
    const auto& presets = getPresets();
    if (! juce::isPositiveAndBelow (index, (int) presets.size()))
        return;

    float values[NumParams];
    for (int i = 0; i < NumParams; ++i) values[i] = paramDefs[i].def;
    // Keep the user's Output and Intensity when switching presets.
    values[OutGain]   = raw[OutGain]->load();
    values[Intensity] = raw[Intensity]->load();
    for (auto& kv : presets[(size_t) index].v) values[kv.first] = kv.second;

    for (int i = 0; i < NumParams; ++i)
        if (auto* prm = apvts.getParameter (paramDefs[i].id))
            prm->setValueNotifyingHost (prm->convertTo0to1 (values[i]));

    currentPreset = index;
}

juce::AudioProcessorEditor* SubvoxProcessor::createEditor() { return new SubvoxEditor (*this); }

void SubvoxProcessor::getStateInformation (juce::MemoryBlock& dest)
{
    apvts.state.setProperty ("preset", currentPreset.load(), nullptr);
    if (auto xml = apvts.copyState().createXml())
        copyXmlToBinary (*xml, dest);
}

void SubvoxProcessor::setStateInformation (const void* data, int size)
{
    if (auto xml = getXmlFromBinary (data, size))
        if (xml->hasTagName (apvts.state.getType()))
        {
            apvts.replaceState (juce::ValueTree::fromXml (*xml));
            currentPreset = (int) apvts.state.getProperty ("preset", -1);
        }
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new SubvoxProcessor(); }
