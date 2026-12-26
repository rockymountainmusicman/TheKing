# The Unicycle

Called The King until December 2026. The plugin IDs, and the file names on Windows and the Mac, keep the old name (presets in the old folder are still listed), so
sessions and presets still open. Since 0.3.1 DAWs list it as The Unicycle. A DAW that looks a saved plugin up by its name, not its ID, needs it loaded again in sessions saved with "The King".

A VST3 (and standalone) plugin modelling a dual-channel overdrive pedal. Two independent channels, each with gain, tone, presence, volume and a selectable diode-clipping mode.

## Presets
The bar at the top of the window lists the factory presets and **Your presets**. **<** and **>** step through them. **Save** asks for
a name and stores all the current settings in `Documents / Umberfield Presets / The Unicycle` (a small `.ufxpreset` file, safe to copy to another
computer); **Delete** moves one of your presets to the trash, and **Open the presets folder** shows them. The same presets appear in
the version built into The Workshop.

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
Source/dsp/VolumeTaper.h   the Volume knob's taper
Source/PluginProcessor.*   parameters, 4x oversampling, 2 channels
Source/PluginEditor.*      the face (its look is in PrintLook.h)
art/                       the panel picture, the scripts that draw it, and the fonts
tests/DspTest.cpp          standalone DSP sanity tests
docs/circuit-notes.md      schematic-to-DSP mapping and assumptions
```

## Parameters

Per channel: On, Gain, Tone, Presence, Volume, Clipping (Off / Soft 1 diode / Hard 2 diodes / Asymmetric 1+2). At 12 o'clock Volume is as loud as 3 out of 10 on the original circuit's control, and 10 is 6 dB above that; the clipping settings are evened out in loudness. Sessions saved before 0.3.0 keep their loudness: one that was louder than the knob now goes opens at 10 and shows how many dB it is above it.

Global: Input Trim (-12 to +24 dB, default +6) and Output Trim (-12 to +12 dB).

Factory presets are in the menu at the top right of the window. They are starting points and do not change the Input or Output Trim.

Supported layouts: mono in/mono out (channel 1 only), stereo in/stereo out (channel 1 = left, channel 2 = right),
and mono in/stereo out (the same input feeds both channels, so each can be set differently).

## Installer and window size

The GitHub Actions run also builds a Windows installer (`TheKing-Setup.exe`, in the `TheKing-installer` artifact). It installs the VST3 into `C:\Program Files\Common Files\VST3\Umberfield Audio` and can optionally add the standalone app. The installer is unsigned, so Windows SmartScreen may warn when you run it.

The plugin window is resizable (drag the bottom-right corner) and keeps its proportions.

## Status

Builds on Windows and Linux CI and loads in a DAW. Level, drive and clipping modes were retuned after first listening tests. See `docs/circuit-notes.md` for the assumptions that need checking against the original schematic.

## Installing (Windows, Mac and Linux)

Every push builds all three on GitHub. Open the run under **Actions** and download from its artifacts:

- **TheKing-Windows** (from *Build*): run `TheKing-Setup.exe`. The VST3 goes to `C:\Program Files\Common Files\VST3\Umberfield Audio`, the app to
  `C:\Program Files\Umberfield Audio`, with a Desktop shortcut if you want one.
  A copy from before the Umberfield Audio folder is removed. The bare VST3 is in the download too.
- **TheKing-Mac** (from *Build Mac*): open `TheKing-Mac.pkg`, for Intel and Apple Silicon, macOS 11 or later. It installs the VST3, the Audio
  Unit (Logic, GarageBand), and the app in *Applications / Umberfield Audio* with a Desktop shortcut if you want one. It is not signed with an Apple developer account, so the first time macOS
  blocks it: open *System Settings > Privacy & Security* and click *Open Anyway*.
- **TheKing-Linux** (from *Build*): unpack `TheKing-Linux.tar.gz` and run `./install.sh`. The VST3 goes to `~/.vst3/Umberfield Audio`, the app to
  the applications menu, with a Desktop shortcut if you want one.
  `./install.sh --uninstall` removes it. Built on Ubuntu 24.04 (needs glibc 2.39 or later).

## Bookends

The strip along the bottom puts the two amplifiers of Umberto's hand-built pedal around the whole plugin: a MOSFET booster with a
fixed 5k resistor in front and a Fetzer Valve JFET stage behind, with a volume knob ahead of the JFET. It is off by default and then a plain wire, so songs
saved before it sound the same. **Volume** at 0 dB is as loud as without Bookends; higher is louder and warmer. Switched on, the
two stages add about one sample of delay (0.02 ms), which is not reported to the host. Factory presets leave the strip as it is.
