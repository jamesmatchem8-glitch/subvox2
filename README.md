# Subvox: underground-rap vocal chain plugin (VST3)

A Muze-style "one plugin = whole vocal chain" effect for FL Studio, with preset banks themed around
Osamason, Che, Nettspend, Xaviersobased, Bleood, Rexv2, xtsy* and Nine Vicious.

## Easiest: let GitHub build it (no installs)
1. Create a free GitHub account, make a new repository, and upload everything in this folder
   (including the hidden `.github` folder; easiest is `git push` or GitHub Desktop).
2. Open the repo's **Actions** tab. The "Build Subvox" run starts automatically (about 10 min).
3. Open the finished run, download **Subvox-Windows-VST3** (or the macOS one) from Artifacts.
4. Windows: copy the `Subvox.vst3` folder to `C:\Program Files\Common Files\VST3\`.
   macOS: unzip, run `xattr -cr Subvox.vst3` (build is unsigned), copy to `~/Library/Audio/Plug-Ins/VST3/`.
5. FL Studio: Options > Manage plugins > Find installed plugins, then add Subvox to a mixer insert.

## Build (Windows, manual)
1. Install Visual Studio 2022 (Desktop C++ workload) and CMake 3.22+.
2. In this folder:
   ```
   cmake -B build -G "Visual Studio 17 2022"
   cmake --build build --config Release --target Subvox_VST3
   ```
   (First configure downloads JUCE 8.0.6 from GitHub. Or pass `-DSUBVOX_JUCE_DIR=C:/path/to/JUCE`.)
3. Copy `build/Subvox_artefacts/Release/VST3/Subvox.vst3` to `C:\Program Files\Common Files\VST3\`.
4. FL Studio: Options > Manage plugins > Find installed plugins (verify), then add Subvox to a mixer insert.

## Build (macOS)
`cmake -B build -G Xcode && cmake --build build --config Release --target Subvox_VST3`
then copy the .vst3 to `~/Library/Audio/Plug-Ins/VST3/`.

## Use
Put it on the vocal's mixer insert. Simple mode: pick Main Vocal or Adlib, pick an artist, set Intensity.
Advanced mode: every knob. Intensity 50% = preset exactly as written; 0% = effects off; 100% = double strength.

## Signal chain (fixed order)
Foundation (input gain, low cut) > Saturation + Crush > Compressor > De-esser > 3-band EQ >
Doubler > Delay > Reverb > Cloud (air shelf) > Output > Safety limiter. Zero added latency.

## Honest limitations
* Presets are my own tuned interpretations of each artist's general style, not their real chains.
  Audition by ear. Artist names describe a sound only; no endorsement.
* No pitch correction / auto-tune, key detection, Analyze, community preset sharing, or drag-to-reorder
  effects (all of which Muze has). Delay is in ms, not tempo-synced.
* Tested: compiles clean, and a smoke test (Tests.cpp) runs all 16 presets at 44.1/48/96 kHz and several
  block sizes with no NaNs, blow-ups or crashes. Not tested: loading inside FL Studio itself, or on Windows/macOS.
* JUCE is dual-licensed (AGPLv3 / commercial). Check its terms before distributing or selling.
