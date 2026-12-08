#include "Source/PluginProcessor.h"
#include "Source/Presets.h"
#include <cstdio>
#include <random>

int main()
{
    juce::ScopedJuceInitialiser_GUI init;
    int failures = 0;
    std::mt19937 rng (1);
    std::uniform_real_distribution<float> nd (-1.f, 1.f);

    for (double sr : { 44100.0, 48000.0, 96000.0 })
    for (int blockSize : { 64, 512, 1024 })
    for (float intensity : { 0.f, 0.5f, 1.f })
    for (int preset = -1; preset < 16; ++preset)
    {
        SubvoxProcessor proc;
        proc.setPlayConfigDetails (2, 2, sr, blockSize);
        proc.prepareToPlay (sr, blockSize);
        if (preset >= 0) proc.loadPreset (preset);
        proc.apvts.getParameter ("intensity")->setValueNotifyingHost (intensity);

        float peak = 0.f; double phase = 0.0; bool bad = false;
        const int total = (int) sr * 3;
        for (int done = 0; done < total; done += blockSize)
        {
            juce::AudioBuffer<float> b (2, blockSize);
            for (int i = 0; i < blockSize; ++i)
            {
                // "vocal-ish": 220 Hz tone + harmonics + noise bursts, loud
                const float env = (done / (int) sr) % 2 == 0 ? 0.8f : 0.05f;
                float v = env * (0.5f * std::sin ((float) phase) + 0.25f * std::sin (3.f * (float) phase) + 0.1f * nd (rng));
                phase += 2.0 * juce::MathConstants<double>::pi * 220.0 / sr;
                b.setSample (0, i, v); b.setSample (1, i, v);
            }
            juce::MidiBuffer m;
            proc.processBlock (b, m);
            for (int c = 0; c < 2; ++c)
                for (int i = 0; i < blockSize; ++i)
                {
                    float x = b.getSample (c, i);
                    if (! std::isfinite (x)) bad = true;
                    peak = std::max (peak, std::abs (x));
                }
        }
        if (bad || peak > 1.5f || peak < 1.0e-4f)
        {
            std::printf ("FAIL sr=%.0f blk=%d int=%.1f preset=%d bad=%d peak=%f\n", sr, blockSize, intensity, preset, (int) bad, peak);
            ++failures;
        }
    }

    // state round trip
    {
        SubvoxProcessor a; a.setPlayConfigDetails (2, 2, 48000, 512); a.prepareToPlay (48000, 512);
        a.loadPreset (10);
        juce::MemoryBlock mb; a.getStateInformation (mb);
        SubvoxProcessor b; b.setPlayConfigDetails (2, 2, 48000, 512); b.prepareToPlay (48000, 512);
        b.setStateInformation (mb.getData(), (int) mb.getSize());
        const bool ok = b.getCurrentPreset() == 10
            && std::abs (b.apvts.getRawParameterValue ("dly_time")->load() - 330.f) < 0.5f;
        std::printf ("state round trip: %s\n", ok ? "ok" : "FAIL"); if (! ok) ++failures;
    }
    // preset sanity: every override lands inside the parameter range
    for (auto& pr : subvox::getPresets())
        for (auto& kv : pr.v)
        {
            auto& d = subvox::paramDefs[kv.first];
            if (kv.second < d.min || kv.second > d.max)
            { std::printf ("OUT OF RANGE: %s %s=%f\n", pr.artist, d.id, kv.second); ++failures; }
        }
    std::printf ("presets: %d, failures: %d\n", (int) subvox::getPresets().size(), failures);
    return failures;
}
