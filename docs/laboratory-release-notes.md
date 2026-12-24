# Laboratory release notes

## Current development status after v1.0.6

The latest published Laboratory release is `v1.0.6`. The current `main`
branch contains the release documentation record and no newer firmware
changes.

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
