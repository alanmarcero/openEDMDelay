# Changelog

## v1.8.9

- Revealed the compact `PresetBrowser` match dropdown automatically when typing a search query or when user presets exist, and refreshed all four README screenshots.
- Fixed unreachable `Choice` control tooltips, added `TapGrid` automation gestures and `L40`/`R40` pan parsing, and guarded the output meter clip latch against right-click and Alt-click.

## v1.8.8

- In BBD mode, a tap at 50% level plays 6 dB below a full tap (it played 12 dB below), each repeat at 50% feedback drops 6.3 dB (it dropped 12.3 dB), and -50 dBFS input repeats at the Digital mode level (it was 15.7 dB lower). BBD programs with feedback ring longer: 3 s after the input stops, the Quarter / Analog tail sits at -74 dB (it sat at -111 dB).
- With a Stereo offset set, the Gate, Stutter and Reverse glitches act on both channels. They acted on one side only.
- The README and the Grid rate tooltip give the 96 second delay limit. The README promised 96 beats, which runs past 96 s below 60 BPM.
- Switch parameters restore as fully on or off when a session loads.
- The THIRD_PARTY.md file in the release zip names the credited synth by its model only.

## v1.8.7

- Adds an app icon to the Windows and macOS builds.
- Rewrites the README with the current controls, formats, and build steps.

## v1.8.6

- Unifies parameter locking across all parameters under a single Right/Alt-click `Lock Param` menu item (checked when enabled) and removes separate lock icons and section locks.
- Adds a Value submenu alongside MIDI CC in knob/control right-click menus.

## v1.8.5

- Adds right-click MIDI CC parameter assignments saved with the session.

## v1.8.4

- Clamps sample rates to `[8000, 384000]` Hz in `DelayEngine::prepare` and `DelayProcessor::prepareToPlay`.

## v1.8.3

- Polishes editor controls, lock overlays, preset browsing, and suite layout.
- Aligns the JUCE 8 license and hardens CI.

## v1.8.2

- **Parameter Locking:** Add per-parameter locking across every plugin parameter, persisted in session state and preserved across preset loads and randomization.

## v1.8.1

- **UI & Suite Fixes:** UI polish, paged lower panels, wheel-safe scroll, engine-accurate dimming, synced preset pickers, feedback-accurate echoes, fixed-aspect scaling, centre-out pan, dBFS output meter, and screen-reader titles.

## v1.8.0

Core DSP engine upgrades across pitch, character, feedback, and dynamics:

- **Shimmer pitch-shift & anti-alias filter:** Octave-up (+12 semitones) shimmer feedback pitch-shifting with a 9 kHz anti-aliasing low-pass filter before feedback injection.
- **Hermite fractional delay interpolation:** 4-point Hermite interpolation for fractional digital taps and stereo Haas offsets.
- **Analog tape head-bump & Ornstein-Uhlenbeck flutter:** 80–110 Hz 2-pole head-bump resonance paired with stochastic Ornstein-Uhlenbeck flutter and wow modulation.
- **Time-scaled BBD filtering:** BBD anti-alias and reconstruction low-pass cutoff scaled inversely with delay time, with 1:2 companding and pre/de-emphasis.
- **Anti-aliased Lo-Fi decimator:** Pre-filtered Lo-Fi decimation to prevent ultrasonic foldover.
- **Stereo-decorrelated unitary Hadamard diffuser:** Energy-preserving unitary Hadamard feedback matrix with distinct prime delay lengths across stereo channels.
- **2x oversampled feedback saturation:** 2x oversampled feedback waveshaping to suppress odd-harmonic aliasing.
- **WSOLA reverse & boundary safety:** WSOLA-based reverse echo splicing with write-boundary clamping to prevent clicks and pre-delay leakage on short taps.
- **Smooth dB-domain ducking:** 5 ms dB-smoothed ducking envelope to eliminate single-sample gain steps and low-frequency ripple.
- **Equal-power rate transitions & BBD varispeed:** Equal-power crossfading on rate changes and continuous varispeed Doppler slewing in BBD mode.
