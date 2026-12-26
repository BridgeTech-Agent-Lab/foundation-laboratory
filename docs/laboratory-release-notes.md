# Laboratory release notes

## v1.0.7 (unreleased)

The latest published Laboratory release is `v1.0.6`. The current `main`
branch is the release candidate for `v1.0.7`.

This release candidate:

- makes the XY stereo scope the boot view and sets the HOME order to XY,
  SCOPE, then FUNCTION GEN;
- adds live effect-specific XY pages so registered effect controls can be
  adjusted while the Lissajous trace updates;
- keeps SCOPE as a six-page family: one effect bypass/status page followed by
  one parameter page for each of the five registered effects;
- adds the Foundation Library Rad Bone six-stage phaser prototype to the
  development FX roster, with RATE, FEEDBACK, SHIFT, AUTO/MANUAL, and internal
  PHASE MIX calibration controls; and
- adds a momentary final-F effect bank so XY and SCOPE can bypass effects 5–8
  without adding front-panel encoders; and
- gives SCOPE effect pages their effect names and keeps display-only SCALE and
  TIME/DIV controls visible in the current layout;
- exposes the current Foundation Library calibration contract through FX CAL
  pages without turning internal MIX values into player controls; and
- documents the stereo USB workflow for oscilloscope music, comparative
  measurements, and the mono-speaker limitation.

The release candidate remains a comparative development instrument, not a
calibrated oscilloscope, voltmeter, DC/CV generator, or permanent effects
product. Final native build, hardware validation, web asset deployment, and
browser installation results belong to the release record after tagging.

## v1.0.6

Published release. This maintenance release disables the inactive `SEL` LED on
the Credits page so the screen no longer advertises an unavailable control.
Native build, hardware validation, web asset deployment, and browser
installation passed.

## v1.0.5

Published release. Native build, hardware validation, web asset deployment,
and browser installation all passed. The Firmware Hub indexed this release and
recorded the first Laboratory install.

This release completes the current Laboratory bench workflow:

- boots into the SCOPE family and uses HOME to move among SCOPE, FUNCTION
  GEN, and XY views;
- provides independent A/Left and B/Right generator channels with waveform,
  frequency, duty/shape, and normalized amplitude controls;
- adds display-only SCOPE SCALE and TIME/DIV controls;
- provides an analog-style XY/Lissajous view with Left as X and Right as Y;
- preserves stereo USB input, stereo output, and independent Left/Right
  measurements;
- provides five temporary, ordered stereo effect slots for bench work,
  including the Rad Bone phaser prototype;
- keeps the default MAIN output trim at -24 dB; and
- expands display-only automatic gain so quiet signals remain visible without
  changing audio output or numeric measurements.

### Known limitation

The FM-1's built-in speaker is mono. It cannot demonstrate Left/Right
separation even though Laboratory's generator, scope, XY view, effects, USB
recording, and digital output path are stereo. Use standard TRS headphones or
record over USB for stereo validation.

Laboratory remains a comparative development instrument, not a calibrated
oscilloscope, voltmeter, DC/CV generator, or permanent effects product.
