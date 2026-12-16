# The King

A VST3 (and standalone) plugin modelling a dual-channel overdrive pedal. Two independent channels, each with gain, tone, presence, volume and a selectable diode-clipping mode.

## Build

Requires CMake 3.22+ and a C++17 compiler. JUCE 8 is fetched automatically.

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
```

The VST3 lands in `build/TheKing_artefacts/Release/VST3/`. On Linux you need the usual JUCE dependencies (ALSA, freetype, X11, GL); see `.github/workflows/build.yml`.

## Layout

```
Source/dsp/KingCircuit.h   JUCE-free circuit model (filters + diode solver)
Source/PluginProcessor.*   parameters, 4x oversampling, 2 channels
Source/PluginEditor.*      simple GUI
tests/DspTest.cpp          standalone DSP sanity tests
docs/circuit-notes.md      schematic-to-DSP mapping and assumptions
```

## Parameters

Per channel: On, Gain, Tone, Presence, Volume, Clipping (Off / Soft / Hard / Both).

## Status

First draft. The DSP test passes, but the plugin target has not been compiled or listened to yet. See `docs/circuit-notes.md` for the assumptions that need checking against the original schematic.
