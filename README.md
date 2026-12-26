# Laboratory

![Laboratory splash screen](docs/ui/laboratory/laboratory-splash.png)

Laboratory is an XY stereo scope, function generator, two-channel oscilloscope,
measurement tool, and effect test bench for the M-VAVE FM-1, with USB audio
input for enjoying oscilloscope music.

It is built for sound designers and curious hardware builders who want to see
and hear what a signal or effect is doing before using it in a musical
instrument. Generate a repeatable waveform, feed audio through the FM-1, view
both channels, and compare the result while you work.

The XY stereo scope is the primary feature view. Feed stereo USB audio into
Laboratory and use it to enjoy and study oscilloscope music as a live
Left/Right Lissajous image.

## What Laboratory does

- Generates sine, triangle, and square waveforms, with duty-cycle/shape
  control available for all three;
- Provides independent A and B generator channels, routed as Left and Right;
- Covers 10 Hz–6 kHz for all waveforms, with sine available up to 18 kHz;
- Provides per-waveform frequency memory, digit-by-digit tuning, and a shared
  duty/shape control;
- Accepts stereo USB audio from a computer for testing external source
  material;
- Shows two oscilloscope traces with scale, timebase, position, and zoom controls;
- Provides an analog-style XY/Lissajous view with Left as X and Right as Y;
- Reports peak, RMS, mean, peak-to-peak, and clipping measurements; and
- Routes signals through five ordered stereo effect slots.

The FM-1 audio output is not a calibrated oscilloscope or DC/CV generator.
Laboratory's measurements and traces are excellent for comparative effect
work, but they should not be treated as laboratory-grade electrical
measurements.

The built-in FM-1 speaker is mono, so it cannot demonstrate Left/Right
separation. Use standard TRS headphones or record over USB when checking
stereo generator channels, stereo effects, or XY behavior.

## Start here

The [Laboratory instruction manual](https://www.hazeanderson.com/laboratory/laboratory-manual.html)
explains the controls and test workflow. The [browser installer](https://www.hazeanderson.com/laboratory/install.html)
is the recommended way to install a published release.

The latest published release is `v1.0.7`. Its native build, hardware
validation, styled web assets, and browser installation passed. The current
`main` branch contains post-release development work: the fifth Rad Bone
prototype slot and the momentary final-F effect bank. Those changes are not
part of the published v1.0.7 package until a later release is created.

1. Turn the FM-1 volume down before connecting speakers or headphones.
2. After the splash screen, Laboratory opens on XY.
3. Press `HOME` to cycle between XY, SCOPE, and FUNCTION GEN.
4. Press `SEL` to cycle pages within the active primary family.
5. Use `OCT−` and `OCT+` to select channel A or B.
6. Turn `PRESETS` to choose the waveform.
7. Use `K1` to select a frequency digit and `K2` to change its value.
8. Use `K3` to set normalized generator amplitude.
9. Turn `ALGORITHM` to change duty or shape.
10. Hold `EDIT` to open Credits; press `HOME` to exit.

Channel A is the Left lane and channel B is the Right lane. `PLAY` starts and
stops the generator from the generator, scope, and effect views; it is green
when stopped and red while running. On SCOPE, the illuminated leftmost C♯/D♯
pair advertises SCALE and the illuminated rightmost C♯/D♯ pair advertises
TIME/DIV. On XY, the leftmost pair advertises SCALE. `HOME` cycles the three
primary views in the order XY, SCOPE, FUNCTION GEN, then back to XY. From FX or
measurement pages, `HOME` returns to the previously active primary view.

## XY stereo scope, scope, and measurements

The XY stereo scope is the boot view and the first primary family. It renders
the post-chain Left/Right signal as a live Lissajous image, making it useful
for stereo experiments and oscilloscope music from USB audio input. The SCOPE
family is the second primary view. It displays the two time-domain traces as
Left and Right channels, with fixed visual colors so they can be compared
quickly. The current bench registers Stereo Tremolo, Bit Crusher, Discontinued
OD, Killer Bee Filter, and the Rad Bone phaser prototype, so the family contains
one FX bypass/status page followed by one parameter page for each registered
effect: six pages in total.

On every SCOPE page:

- the leftmost `C♯` key decreases overall vertical scale;
- the leftmost `D♯` key increases overall vertical scale;
- the rightmost `C♯` key decreases `TIME/DIV`;
- the rightmost `D♯` key increases `TIME/DIV`.

The first SCOPE page uses `K1`–`K4` to toggle the first four registered effect
slots; the following pages expose their parameters. When more than four effects
are registered, hold the final F key on the keybed to expose slots 5–8 on K1–K4.
That F key is lit only when the second bank exists. Use `SEL` to cycle through
the SCOPE family and `HOME` to cycle through the primary views. The XY status
page uses the same effect-bank behavior.

## XY stereo scope

XY is a primary stereo scope for visualizing audio as a Lissajous trace. Feed
stereo USB audio into Laboratory to explore oscilloscope music visually while
the same signal remains available at the FM-1 output. Its first page shows the
final post-chain signal and provides K1–K4 effect bypass controls; following
pages are created for each registered effect and expose that effect's controls
while the same final trace updates live. Left is X and Right is Y. It uses
display-only scaling and a separate capture window, so it does not change
audio output or numeric measurements. Use `SEL` to cycle the XY family,
`HOME` to leave it, and the leftmost `C♯`/`D♯` pair to adjust `SCALE`;
`TIME/DIV` does not apply.

Press `GLO` to open the measurement view. The display can show peak, RMS,
mean, peak-to-peak, and clipping values for the current signal path.
`K1` adjusts the final `MAIN` output trim from approximately −24 dB to 0 dB;
Laboratory starts at −24 dB. This control is after the complete
effect chain, so it changes delivered level without changing effect drive.

## Effect test bench

Laboratory provides a five-slot stereo effect-chain bench:

```text
MODEL or USB IN
  → five available Library effect slots
  → digital output and Left/Right measurements
```

The current snapshot registers Stereo Tremolo, Bit Crusher, Discontinued OD,
Killer Bee Filter, and Rad Bone in slots 1–5 and bypasses them at boot. The
stereo tremolo runs first, so its Left and Right modulation can be examined
through each later effect individually or in combination. The effect plumbing
allows a candidate to be measured, revised, and replaced without redesigning
the interface. The FM-1 has only four effect encoders, so Rad Bone is enabled
or bypassed from its FX page with SELECT.

The Library effects run full-wet in Laboratory. Their legacy MIX slots remain
available to the internal calibration contract but are not player controls.
On an FX page, turn `SELECT` to enable or bypass the effect. If that effect
has calibration metadata, press `SEL` for its `FX CAL` page, use `SEL` to
cycle calibration parameters, turn `FX` to return to the normal FX page, and
press `HOME` to leave the FX family.

The generator amplitude is normalized from 0–100% and is applied before the
effect chain. It is not a calibrated voltage control. `MAIN` remains the
post-chain output trim.

Validated effects are maintained in Foundation Library and promoted to musical
products after Laboratory testing. The Laboratory roster and slot order are
deliberately temporary and may change as effects are tuned; they are not a
permanent product catalog.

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

- [Instruction manual](https://www.hazeanderson.com/laboratory/laboratory-manual.html)
- [Browser installer](https://www.hazeanderson.com/laboratory/install.html)
- [Effect routing](docs/laboratory-fx-routing.md)
- [Output level](docs/laboratory-output-level.md)
- [Measurement contract](docs/laboratory-measurement-contract.md)
- [Release notes](docs/laboratory-release-notes.md)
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
