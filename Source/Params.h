#pragma once
#include <juce_audio_utils/juce_audio_utils.h>
#include <juce_dsp/juce_dsp.h>

namespace subvox
{
// Order matters: the editor lays knobs out in this order, and presets refer to these names.
enum Pid
{
    InGain, Hpf,                                              // Foundation
    Drive, Crush, SatMix,                                     // Saturation / lo-fi
    CompThresh, CompRatio, CompAtt, CompRel, CompMakeup,      // Compressor
    DeEssAmt, DeEssFreq,                                      // De-esser
    EqLow, EqMidGain, EqMidFreq, EqMidQ, EqHigh,              // EQ
    DblMix, DblDepth, DblDelay,                               // Doubler
    DlyTime, DlyFb, DlyMix, DlyTone,                          // Delay
    RevSize, RevDamp, RevMix,                                 // Reverb
    Cloud,                                                    // Cloud (air)
    OutGain, Intensity,                                       // Master
    NumParams
};

struct ParamDef
{
    const char* id;
    const char* name;
    float min, max, def;
    float skewCentre; // <= 0 means linear
    const char* unit;
};

inline const ParamDef paramDefs[NumParams] =
{
    { "in_gain",     "Input",         -12.f,  12.f,   0.f,    0.f,  " dB" },
    { "hpf",         "Low Cut",        20.f, 400.f,  90.f,  100.f,  " Hz" },
    { "drive",       "Drive",           0.f,   1.f,  0.15f,   0.f,  "" },
    { "crush",       "Crush",           0.f,   1.f,   0.f,    0.f,  "" },
    { "sat_mix",     "Sat Mix",         0.f,   1.f,  0.5f,    0.f,  "" },
    { "comp_thresh", "Comp Thresh",   -40.f,   0.f, -18.f,    0.f,  " dB" },
    { "comp_ratio",  "Comp Ratio",      1.f,  20.f,   4.f,    4.f,  ":1" },
    { "comp_att",    "Comp Attack",    0.1f,  50.f,   6.f,    8.f,  " ms" },
    { "comp_rel",    "Comp Release",   20.f, 500.f, 120.f,  120.f,  " ms" },
    { "comp_makeup", "Comp Makeup",     0.f,  18.f,   3.f,    0.f,  " dB" },
    { "deess_amt",   "De-Ess",          0.f,   1.f,  0.35f,   0.f,  "" },
    { "deess_freq",  "De-Ess Freq",  4000.f,10000.f,6500.f,   0.f,  " Hz" },
    { "eq_low",      "EQ Low",        -12.f,  12.f,   0.f,    0.f,  " dB" },
    { "eq_mid_gain", "EQ Mid",        -12.f,  12.f,   0.f,    0.f,  " dB" },
    { "eq_mid_freq", "EQ Mid Freq",   300.f,5000.f,1500.f, 1200.f,  " Hz" },
    { "eq_mid_q",    "EQ Mid Q",       0.3f,   4.f,   1.f,    1.f,  "" },
    { "eq_high",     "EQ High",       -12.f,  12.f,   0.f,    0.f,  " dB" },
    { "dbl_mix",     "Double Mix",      0.f,   1.f,   0.f,    0.f,  "" },
    { "dbl_depth",   "Double Depth",    0.f,   1.f,  0.3f,    0.f,  "" },
    { "dbl_delay",   "Double Delay",    5.f,  35.f,  18.f,    0.f,  " ms" },
    { "dly_time",    "Delay Time",     20.f, 800.f, 120.f,  200.f,  " ms" },
    { "dly_fb",      "Delay Feedback",  0.f,  0.9f,  0.2f,    0.f,  "" },
    { "dly_mix",     "Delay Mix",       0.f,   1.f,  0.1f,    0.f,  "" },
    { "dly_tone",    "Delay Tone",   1000.f,16000.f,6000.f, 5000.f, " Hz" },
    { "rev_size",    "Reverb Size",     0.f,   1.f,  0.3f,    0.f,  "" },
    { "rev_damp",    "Reverb Damp",     0.f,   1.f,  0.5f,    0.f,  "" },
    { "rev_mix",     "Reverb Mix",      0.f,   1.f,  0.1f,    0.f,  "" },
    { "cloud",       "Cloud",           0.f,   1.f,  0.3f,    0.f,  "" },
    { "out_gain",    "Output",        -12.f,  12.f,   0.f,    0.f,  " dB" },
    { "intensity",   "Intensity",       0.f,   1.f,  0.5f,    0.f,  "" },
};
} // namespace subvox
