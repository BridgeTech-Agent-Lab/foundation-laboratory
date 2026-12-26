# Laboratory release notes

## v1.0.7

Published release. Native build, hardware validation, styled web asset
deployment, and browser installation passed.

This release:

- makes the XY stereo scope the boot view and sets the HOME order to XY,
  SCOPE, then FUNCTION GEN;
- adds live effect-specific XY pages so registered effect controls can be
  adjusted while the Lissajous trace updates;
- keeps SCOPE as a five-page family: one effect bypass/status page followed by
  one parameter page for each of the four registered effects; and
- gives SCOPE effect pages their effect names and keeps display-only SCALE and
  TIME/DIV controls visible in the current layout;
- exposes the Foundation Library calibration contract through FX CAL
  pages without turning internal MIX values into player controls; and
- documents the stereo USB workflow for oscilloscope music, comparative
  measurements, and the mono-speaker limitation.

The published release remains a comparative development instrument, not a
calibrated oscilloscope, voltmeter, DC/CV generator, or permanent effects
product.

## Unreleased `main`

The current development branch adds work after the v1.0.7 package:

- an isolated Rad Bone calibration candidate with one registered stereo slot;
- focused host coverage for Rad Bone performance and page routing; and
- the corresponding current-main documentation, host coverage, and immutable
  versioned-package web workflow; and
- the validated Foundation Library Rad Bone contract at Library commit
  `030a1814e4f65daab4f67f67f86cd401660f4c1a`, including reverse-audio-shaped
  logarithmic RATE mapping calibrated to approximately 1.55 Hz at RATE 64,
  linear Manual SHIFT mapping pending matched notch-travel evidence, the 0–96
  public FEEDBACK range, the provisional 17 Hz ceiling, and extended
  extreme-setting stability coverage.

The other Library effects are intentionally omitted from this candidate. This
is a calibration and performance investigation, not a multi-effect stress
test; they can be reintroduced in a later Laboratory candidate after Rad Bone
is accepted.

These changes are not part of v1.0.7 and require a later release after native,
hardware, and web-install validation.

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
- provides four temporary, ordered stereo effect slots for bench work;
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
