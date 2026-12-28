# openEDMDelay

Beat-synced eight-tap delay effect plugin with analog tape, BBD, and lo-fi feedback engines, per-tap shaping, sidechain ducking, shimmer, reverse echoes, and wet-path glitch processing.

[Download latest release](https://github.com/alanmarcero/openEDMDelay/releases/latest) | [Install with OpenVST Manager](https://github.com/alanmarcero/alan-m-OpenVSTManager-releases/releases/latest) | [All plugins](https://alanmarcero.com/plugins)

![openEDMDelay](docs/screenshots/preview.png)

## Features and controls

openEDMDelay processes mono and stereo audio with an optional mono or stereo sidechain input and zero reported latency on the dry path. Delay grids follow host tempo from 20 to 400 BPM (falling back to an adjustable 120 BPM internal clock). The lower section switches across three tabs: Main, Groove & Taps, and FX & Glitch.

| Section | Controls and behavior |
| --- | --- |
| Tap field and grid | Eight independent taps positioned across 1 to 16 steps on 16 tempo-synced divisions (straight, triplet, and dotted from 1/32 to 1/1 dotted, up to 96 beats). The longest delay is 96 seconds, so below 60 BPM the longest taps play at 96 seconds. Drag taps on the Tap Field to adjust step and level, right-click to mute, or apply 12 rhythm templates while preserving grid and effects |
| Routing and character | Stereo, Ping Pong, or Mono routing; four feedback characters: Digital (4-point Hermite interpolation), Tape (80 to 110 Hz head-bump resonance and stochastic wow/flutter), BBD (delay-time-scaled filtering, 1:2 companding, varispeed), and Lo-fi (anti-aliased decimation). Includes 2x oversampled feedback saturation, Drive (0% to 100%), Motion (0% to 100%), Wobble rate (0.05 to 8.00 Hz), and 5 wobble shapes (Sine, Triangle, Square, Random walk, Sample & hold) |
| Time and echo filters | Feedback (0% to 97%), Decay (0% to 100%), Internal BPM (20 to 400 BPM), and feedback High-pass and Low-pass filters (20 Hz to 20 kHz) with selectable Off, 6, 12, 24, or 48 dB/oct slopes |
| Duck | Beat, Input, or Sidechain ducking (0% to 100%) with tempo-synced Duck rate (16 divisions), Duck hold (0% to 100%), gain-reduction readout, and a beat-locked 2-beat sidechain scope |
| Groove and taps | Global Swing (0% to 100%), Groove mode (Manual swing, Shuffle, Broken), Feedback hold (recirculates the current phrase without new input), and Pattern morph (0% to 100%). Per-tap Chance (0% to 100%), Ratchets (1 to 8), 12 dB/oct HP/LP filter, color (Digital, Tape, BBD, Lo-fi), Drive, and Morph target step (1 to 16) |
| FX and glitch | 4-stage unitary Hadamard stereo diffuser (Diffusion 0% to 100%, Size 2 to 30 ms), octave-up (+12 st) Shimmer pitch-shifting in the feedback path (0% to 100%), WSOLA Reverse echoes (0% to 100% mix with 16 tempo-synced Reverse lengths), and wet-path Glitch processor (Off, Gate, Stutter, Reverse) with beat rate and Glitch mix (0% to 100%) |
| Output | Dry/wet Mix (0% to 100%), stereo Width (0% to 100%), Stereo offset Haas delay (-20.0 to +20.0 ms), Output gain (-24.0 to +12.0 dB), dBFS output meter, and Bypass |

Additional editor and session features:

- 72 read-only factory programs organized into 12 functional categories (6 each in Slapback, Quarter, Dotted, Triplet, Ping-Pong, Tape Dub, Filtered, Ducked, Multi-Tap, Ambient, Reverse, and Piano).
- User presets save, rename, delete, search, and favorite under `~/Documents/Alan Marcero/openEDMDelay/Presets`.
- Undo and redo (Cmd/Ctrl+Z, Shift+Cmd/Ctrl+Z) plus A/B compare slots with copy actions.
- Right-click (or Alt-click) any parameter control to assign MIDI CC 0-127, open the Value submenu, or toggle Lock Param so the parameter stays unchanged across preset loads.
- Fixed-aspect resizable editor window with beat-synced tape reel indicators.

## Screenshots

Groove & Taps view:

![openEDMDelay Groove and Taps view](docs/screenshots/openEDMDelay-performance.png)

FX & Glitch view:

![openEDMDelay FX and Glitch view](docs/screenshots/openEDMDelay-glitch.png)

## Installation

Recommended: install and keep the plugin updated with [OpenVST Manager](https://github.com/alanmarcero/alan-m-OpenVSTManager-releases/releases/latest).

Manual install (Windows x64):

1. Download `openEDMDelay-Windows-x64.zip` (and optionally `SHA256SUMS.txt`) from the [latest release](https://github.com/alanmarcero/openEDMDelay/releases/latest).
2. Extract the formats you use:
   - VST3: copy `openEDMDelay.vst3` to `C:\Program Files\Common Files\VST3`.
   - Standalone: run `openEDMDelay.exe` from any folder.
3. Rescan plugins in your DAW. Set Mix to 100% when placing the plugin on a send or auxiliary return.

Standard plugin folders on other platforms (when using custom builds):

- macOS VST3: `~/Library/Audio/Plug-Ins/VST3` or `/Library/Audio/Plug-Ins/VST3`
- macOS AU: `~/Library/Audio/Plug-Ins/Components` or `/Library/Audio/Plug-Ins/Components`
- Linux VST3: `~/.vst3`

## Formats and platforms

`CMakeLists.txt` defines the following JUCE plugin targets:

| Platform | Target formats |
| --- | --- |
| macOS | VST3, AU, Standalone |
| Windows | VST3, Standalone |
| Linux | VST3, Standalone |

Beta status: all plugins in this collection are in beta and may change substantially between releases. Prebuilt GitHub releases currently ship Windows x64 binaries (`openEDMDelay-Windows-x64.zip` with VST3 and Standalone). Prebuilt macOS and Linux packages are not kept up to date yet; build from source on those platforms if needed.

## Build from source

Requirements: CMake 3.22 or newer, a C++20 compiler, and Git (CMake fetches JUCE 8.0.9 automatically via `FetchContent`). On Linux, install the standard JUCE X11, ALSA, and FreeType development libraries.

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel
ctest --test-dir build --output-on-failure
```

On Windows or other multi-config generators, pass `-C Release` to `ctest`:

```bash
ctest --test-dir build -C Release --output-on-failure
```

CMake options: `-DOED_BUILD_PLUGIN=OFF` builds only the core DSP library and core tests; `-DOED_BUILD_TESTS=OFF` disables test targets.

## License

GNU Affero General Public License v3.0 (AGPL-3.0). See [LICENSE](LICENSE) and [THIRD_PARTY.md](THIRD_PARTY.md). JUCE remains under its own license.
