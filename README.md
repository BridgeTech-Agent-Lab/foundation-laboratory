# Laboratory

![Laboratory splash screen](docs/ui/laboratory/laboratory-splash.png)

Laboratory is a function generator, two-channel oscilloscope, measurement
tool, and effect test bench for the M-VAVE FM-1.

It is built for sound designers and curious hardware builders who want to see
and hear what a signal or effect is doing before using it in a musical
instrument. Generate a repeatable waveform, feed audio through the FM-1, view
both channels, and compare the result while you work.

## What Laboratory does

- Generates sine, triangle, and square waveforms;
- Provides independent A and B generator channels, routed as Left and Right;
- Covers 10 Hz–6 kHz for all waveforms, with sine available up to 18 kHz;
- Provides per-waveform frequency memory, digit-by-digit tuning, and a shared
  duty/shape control;
- Accepts stereo USB audio from a computer for testing external source
  material;
- Shows two oscilloscope traces with scale, position, and zoom controls;
- Reports peak, RMS, mean, peak-to-peak, and clipping measurements; and
- Routes signals through four ordered stereo effect slots.

The FM-1 audio output is not a calibrated oscilloscope or DC/CV generator.
Laboratory's measurements and traces are excellent for comparative effect
work, but they should not be treated as laboratory-grade electrical
measurements.

## Start here

1. Turn the FM-1 volume down before connecting speakers or headphones.
2. Press `PLAY` to start the generator.
3. Press `SEL` to open FUNCTION GEN.
4. Use `OCT−` and `OCT+` to select channel A or B.
5. Turn `PRESETS` to choose the waveform.
6. Use `K1` to select a frequency digit and `K2` to change its value.
7. Use `K3` to set normalized generator amplitude.
8. Turn `ALGORITHM` to change duty or shape.

Channel A is the Left lane and channel B is the Right lane. `PLAY` starts and
stops the generator from the main, generator, scope, and effect views. Press
`HOME` to leave an open page.

## Scope and measurements

Press `ENV` to open the SCOPE family. The two traces are displayed as Left and
Right channels, with fixed visual colors so they can be compared quickly. The
family always includes a scope-control page. When effects are registered, it
also includes an FX bypass page and one parameter page per effect. With the
current three effects, the family runs from `1/5` through `5/5`.

On the scope-control page:

- `SELECT` changes overall vertical scale;
- `K1` changes horizontal position;
- `K2` changes vertical position;
- `K3` changes horizontal zoom; and
- `K4` changes vertical zoom.

On the FX bypass page, `K1`–`K4` toggle the registered effect slots. The
following pages expose the parameters for Bit Crusher, Germanium OD, and Bass
Balls respectively. Use `ENV` to cycle through the family and `HOME` to
return to the main view.

Press `GLO` to open the measurement view. The display can show peak, RMS,
mean, peak-to-peak, and clipping values for the current signal path.
`K1` adjusts the final `MAIN` output trim from approximately −24 dB to 0 dB;
Laboratory starts at approximately −18 dB. This control is after the complete
effect chain, so it changes delivered level without changing effect drive.

## Effect test bench

Laboratory uses a four-slot stereo chain:

```text
MODEL or USB IN
  → Bit Crusher
  → Germanium OD
  → Bass Balls
  → reserved slot
  → digital output and Left/Right measurements
```

All effects are bypassed when Laboratory starts. On the main view, `K1`–`K4`
toggle the corresponding slots. Press `FX` to open the effect pages; repeated
`FX` presses select the next registered effect, `SELECT` enables or bypasses
the selected effect, and `K1`–`K4` edit its parameters. Empty slots do not
appear as navigable FX pages.

The generator amplitude is normalized from 0–100% and is applied before the
effect chain. It is not a calibrated voltage control. `MAIN` remains the
post-chain output trim.

The current effect controls are:

- Bit Crusher: bits, sample-and-hold, mix, and level;
- Germanium OD: gain, bias, and volts; and
- Bass Balls: response and distortion.

The fourth slot is reserved for a future Library effect. Effects are
validated in Laboratory before they are promoted for use in musical products.

## USB audio

When a stereo USB playback stream is active, Laboratory uses `USB IN` as its
source and sends it through the effect chain and FM-1 output. When playback
stops, it returns to the mathematical `MODEL` generator automatically.

This makes Laboratory useful with tools such as Audacity or GarageBand: play
a known signal into the FM-1, inspect both scope lanes, and record the output
for later comparison.

## Safety and current limits

Laboratory can produce unexpectedly loud signals, especially with coarse Bit
Crusher settings or heavily driven effects. Keep the FM-1 volume very low
before starting any test. For extra protection, consider plugging a
non-terminating plug into the headphone jack so the internal speaker is not
driven while you work. Raise the level gradually only when you have confirmed
the signal is safe. Do not connect the current FM-1 output to equipment that
requires calibrated DC or control voltage.

Laboratory is an evolving development instrument rather than a finished
standalone synthesizer. Its purpose is to make signal and effect behavior
repeatable, visible, and easier to improve.

## Required Foundation inheritance

Laboratory uses the reusable FM-1 Foundation services for shared controls,
pages, input behavior, LEDs, testing, and release infrastructure. Its exact
Foundation snapshot is recorded in [`foundation.snapshot`](foundation.snapshot)
and its product-specific boundaries are described in the
[Foundation conformance record](docs/foundation-conformance.md).

## Further reading

- [Effect routing](docs/laboratory-fx-routing.md)
- [Output level](docs/laboratory-output-level.md)
- [Measurement contract](docs/laboratory-measurement-contract.md)
- [Signal and DC/CV boundary](docs/laboratory-signal-contract.md)
- [Foundation conformance](docs/foundation-conformance.md)

## Project and licensing

Laboratory was created by Haze Anderson with OpenAI Codex assistance and is
built on the open-source [fm1-base project](https://github.com/charlesvestal/fm1-base),
created and maintained by Charles Vestal, and the reusable FM-1 Foundation
services.

Project-owned source is released under the Mozilla Public License 2.0. See
[`LICENSE`](LICENSE) and [`THIRD_PARTY_NOTICES.md`](THIRD_PARTY_NOTICES.md) for
the complete licensing boundaries.
