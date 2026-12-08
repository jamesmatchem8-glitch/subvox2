#pragma once
#include "Params.h"
#include <vector>
#include <utility>

namespace subvox
{
// IMPORTANT: these are original, hand-tuned interpretations of each artist's general vocal
// *style* (e.g. "bright + distorted", "dark + washed out"). They are NOT the artists' real
// chains and no artist endorses them. Audition by ear and adjust to taste.
struct Preset
{
    const char* artist;
    bool adlib;
    std::vector<std::pair<Pid, float>> v; // overrides applied on top of paramDefs defaults
};

// Index layout: 0-7 = Main vocal presets, 8-15 = Adlib presets, same artist order in both banks.
inline const char* const artistNames[8] = { "Osamason", "Che", "Nettspend", "Xaviersobased",
                                            "Bleood", "Rexv2", "xtsy*", "Nine Vicious" };

inline const std::vector<Preset>& getPresets()
{
    static const std::vector<Preset> p =
    {
        // ---------------- MAIN ----------------
        { "Osamason", false, { {Hpf,110}, {Drive,.55f}, {Crush,.08f}, {SatMix,.6f}, {CompThresh,-22}, {CompRatio,6}, {CompAtt,3}, {CompRel,90}, {CompMakeup,5},
                               {DeEssAmt,.3f}, {EqLow,-2}, {EqMidGain,2.5f}, {EqMidFreq,2200}, {EqHigh,3}, {DblMix,.3f}, {DblDepth,.25f}, {DblDelay,14},
                               {DlyTime,110}, {DlyFb,.2f}, {DlyMix,.12f}, {DlyTone,5000}, {RevSize,.25f}, {RevMix,.1f}, {Cloud,.55f} } },
        { "Che", false, { {Hpf,100}, {Drive,.4f}, {SatMix,.5f}, {CompThresh,-24}, {CompRatio,7}, {CompAtt,2}, {CompRel,70}, {CompMakeup,6},
                          {DeEssAmt,.45f}, {EqLow,-1}, {EqMidGain,3.5f}, {EqMidFreq,1800}, {EqHigh,1.5f}, {DblMix,.15f},
                          {DlyTime,90}, {DlyFb,.1f}, {DlyMix,.08f}, {RevSize,.15f}, {RevMix,.06f}, {Cloud,.3f} } },
        { "Nettspend", false, { {Hpf,120}, {Drive,.3f}, {Crush,.3f}, {SatMix,.55f}, {CompThresh,-20}, {CompRatio,4}, {CompAtt,8}, {CompRel,140}, {CompMakeup,4},
                                {DeEssAmt,.5f}, {EqLow,-3}, {EqMidGain,1}, {EqMidFreq,1200}, {EqHigh,-2}, {DblMix,.5f}, {DblDepth,.4f}, {DblDelay,22},
                                {DlyTime,260}, {DlyFb,.3f}, {DlyMix,.18f}, {DlyTone,3500}, {RevSize,.5f}, {RevDamp,.6f}, {RevMix,.2f}, {Cloud,.2f} } },
        { "Xaviersobased", false, { {Hpf,100}, {Drive,.5f}, {Crush,.05f}, {SatMix,.6f}, {CompThresh,-22}, {CompRatio,5}, {CompAtt,4}, {CompRel,100}, {CompMakeup,4},
                                    {DeEssAmt,.35f}, {EqLow,-1.5f}, {EqMidGain,2}, {EqMidFreq,2500}, {EqHigh,4}, {DblMix,.4f}, {DblDepth,.3f}, {DblDelay,16},
                                    {DlyTime,130}, {DlyFb,.25f}, {DlyMix,.14f}, {RevSize,.35f}, {RevMix,.14f}, {Cloud,.65f} } },
        { "Bleood", false, { {Hpf,90}, {Drive,.25f}, {Crush,.1f}, {SatMix,.5f}, {CompThresh,-18}, {CompRatio,3.5f}, {CompAtt,10}, {CompRel,160}, {CompMakeup,3},
                             {DeEssAmt,.4f}, {EqLow,1}, {EqMidGain,-1.5f}, {EqMidFreq,900}, {EqHigh,-1.5f}, {DblMix,.35f}, {DblDepth,.35f}, {DblDelay,20},
                             {DlyTime,320}, {DlyFb,.4f}, {DlyMix,.2f}, {DlyTone,3000}, {RevSize,.75f}, {RevDamp,.7f}, {RevMix,.26f}, {Cloud,.25f} } },
        { "Rexv2", false, { {Hpf,130}, {Drive,.6f}, {Crush,.35f}, {SatMix,.7f}, {CompThresh,-24}, {CompRatio,8}, {CompAtt,1.5f}, {CompRel,60}, {CompMakeup,6},
                            {DeEssAmt,.3f}, {EqLow,-3}, {EqMidGain,3}, {EqMidFreq,2000}, {EqMidQ,1.4f}, {EqHigh,2}, {DblMix,.2f}, {DblDepth,.2f}, {DblDelay,12},
                            {DlyTime,85}, {DlyFb,.15f}, {DlyMix,.1f}, {RevSize,.2f}, {RevMix,.08f}, {Cloud,.4f} } },
        { "xtsy*", false, { {Hpf,120}, {Drive,.2f}, {Crush,.05f}, {SatMix,.5f}, {CompThresh,-18}, {CompRatio,3.5f}, {CompAtt,6}, {CompRel,110}, {CompMakeup,3},
                            {DeEssAmt,.55f}, {EqLow,-2}, {EqMidGain,1.5f}, {EqMidFreq,3000}, {EqHigh,4.5f}, {DblMix,.55f}, {DblDepth,.4f}, {DblDelay,18},
                            {DlyTime,150}, {DlyFb,.3f}, {DlyMix,.15f}, {DlyTone,8000}, {RevSize,.45f}, {RevDamp,.35f}, {RevMix,.18f}, {Cloud,.85f} } },
        { "Nine Vicious", false, { {Hpf,95}, {Drive,.45f}, {Crush,.05f}, {SatMix,.55f}, {CompThresh,-23}, {CompRatio,6}, {CompAtt,4}, {CompRel,100}, {CompMakeup,5.5f},
                                   {DeEssAmt,.35f}, {EqLow,1}, {EqMidGain,3}, {EqMidFreq,1400}, {EqMidQ,.9f}, {EqHigh,1}, {DblMix,.2f}, {DblDepth,.2f}, {DblDelay,15},
                                   {DlyTime,100}, {DlyFb,.15f}, {DlyMix,.08f}, {RevSize,.2f}, {RevMix,.08f}, {Cloud,.35f} } },

        // ---------------- ADLIB ----------------
        { "Osamason", true, { {Hpf,260}, {Drive,.7f}, {Crush,.15f}, {SatMix,.75f}, {CompThresh,-22}, {CompRatio,8}, {CompAtt,3}, {CompRel,90}, {CompMakeup,4},
                              {DeEssAmt,.3f}, {EqMidGain,3}, {EqMidFreq,3000}, {EqHigh,3}, {DblMix,.4f}, {DblDepth,.25f}, {DblDelay,14},
                              {DlyTime,220}, {DlyFb,.45f}, {DlyMix,.35f}, {DlyTone,4500}, {RevSize,.55f}, {RevMix,.3f}, {Cloud,.6f} } },
        { "Che", true, { {Hpf,220}, {Drive,.6f}, {SatMix,.6f}, {CompThresh,-24}, {CompRatio,7}, {CompAtt,2}, {CompRel,70}, {CompMakeup,5},
                         {DeEssAmt,.45f}, {EqMidGain,4}, {EqMidFreq,2500}, {EqHigh,1.5f},
                         {DlyTime,180}, {DlyFb,.4f}, {DlyMix,.3f}, {RevSize,.4f}, {RevMix,.22f}, {Cloud,.3f} } },
        { "Nettspend", true, { {Hpf,280}, {Drive,.35f}, {Crush,.4f}, {SatMix,.6f}, {CompThresh,-20}, {CompRatio,4}, {CompAtt,8}, {CompRel,140}, {CompMakeup,4},
                               {DeEssAmt,.5f}, {EqHigh,-2}, {DblMix,.55f}, {DblDepth,.4f}, {DblDelay,22},
                               {DlyTime,330}, {DlyFb,.5f}, {DlyMix,.38f}, {DlyTone,3500}, {RevSize,.7f}, {RevDamp,.6f}, {RevMix,.35f}, {Cloud,.2f} } },
        { "Xaviersobased", true, { {Hpf,250}, {Drive,.65f}, {Crush,.05f}, {SatMix,.65f}, {CompThresh,-22}, {CompRatio,5}, {CompAtt,4}, {CompRel,100}, {CompMakeup,4},
                                   {DeEssAmt,.35f}, {EqMidGain,2}, {EqMidFreq,2500}, {EqHigh,4}, {DblMix,.45f}, {DblDepth,.3f}, {DblDelay,16},
                                   {DlyTime,240}, {DlyFb,.45f}, {DlyMix,.32f}, {RevSize,.6f}, {RevMix,.28f}, {Cloud,.7f} } },
        { "Bleood", true, { {Hpf,240}, {Drive,.4f}, {Crush,.1f}, {SatMix,.5f}, {CompThresh,-18}, {CompRatio,3.5f}, {CompAtt,10}, {CompRel,160}, {CompMakeup,3},
                            {DeEssAmt,.4f}, {EqMidGain,-1.5f}, {EqMidFreq,900}, {EqHigh,-1.5f}, {DblMix,.4f}, {DblDepth,.35f}, {DblDelay,20},
                            {DlyTime,420}, {DlyFb,.55f}, {DlyMix,.4f}, {DlyTone,3000}, {RevSize,.9f}, {RevDamp,.7f}, {RevMix,.4f}, {Cloud,.25f} } },
        { "Rexv2", true, { {Hpf,300}, {Drive,.75f}, {Crush,.5f}, {SatMix,.75f}, {CompThresh,-24}, {CompRatio,8}, {CompAtt,1.5f}, {CompRel,60}, {CompMakeup,5},
                           {DeEssAmt,.3f}, {EqMidGain,3}, {EqMidFreq,2000}, {EqMidQ,1.4f}, {EqHigh,2}, {DblMix,.25f}, {DblDepth,.2f}, {DblDelay,12},
                           {DlyTime,160}, {DlyFb,.5f}, {DlyMix,.35f}, {RevSize,.45f}, {RevMix,.22f}, {Cloud,.4f} } },
        { "xtsy*", true, { {Hpf,260}, {Drive,.25f}, {Crush,.05f}, {SatMix,.5f}, {CompThresh,-18}, {CompRatio,3.5f}, {CompAtt,6}, {CompRel,110}, {CompMakeup,3},
                           {DeEssAmt,.55f}, {EqMidGain,1.5f}, {EqMidFreq,3000}, {EqHigh,4.5f}, {DblMix,.65f}, {DblDepth,.4f}, {DblDelay,18},
                           {DlyTime,250}, {DlyFb,.5f}, {DlyMix,.35f}, {DlyTone,9000}, {RevSize,.7f}, {RevDamp,.35f}, {RevMix,.32f}, {Cloud,.9f} } },
        { "Nine Vicious", true, { {Hpf,230}, {Drive,.6f}, {Crush,.05f}, {SatMix,.6f}, {CompThresh,-23}, {CompRatio,6}, {CompAtt,4}, {CompRel,100}, {CompMakeup,5},
                                  {DeEssAmt,.35f}, {EqMidGain,3}, {EqMidFreq,1400}, {EqMidQ,.9f}, {EqHigh,1}, {DblMix,.25f}, {DblDepth,.2f}, {DblDelay,15},
                                  {DlyTime,200}, {DlyFb,.4f}, {DlyMix,.28f}, {RevSize,.4f}, {RevMix,.2f}, {Cloud,.35f} } },
    };
    return p;
}
} // namespace subvox
