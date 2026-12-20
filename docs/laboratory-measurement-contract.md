# Laboratory measurement contract

This document defines the first measurement and oscilloscope contract for
Laboratory. It intentionally describes only what the current FM-1 target can
support reliably, while leaving a very small placeholder for a hypothetical
future DC-capable hardware revision.

## Measurement domains

Measurements are reported from one of two current domains:

- `MODEL`: the mathematical signal requested by Laboratory; and
- `USB IN`: the stereo audio stream received from the computer over USB; and
- `DIGITAL OUT`: the rendered signed Q23 samples delivered to the FM-1 audio
  path.

`PHYSICAL OUT` is only a capability placeholder. The current project does not
define voltage units, calibration storage, voltage feedback, or a CV API. A
future hardware target may add those separately if it is actually designed and
validated for that purpose.

## Two-channel oscilloscope

The display is a two-channel oscilloscope, not a generic stereo visualization.
The channels are:

- `LEFT`, rendered in blue; and
- `RIGHT`, rendered in yellow.

The labels describe the FM-1 output channels. They do not impose a musical
stereo interpretation or require that the channels carry different signals.
The initial Laboratory generator may continue to drive both channels equally.

The first scope contract provides:

- selectable channel: Left, Right, or Both;
- timebase;
- vertical scale;
- trigger level and slope;
- hold/freeze state; and
- a visible indication that the trace represents `MODEL` or `DIGITAL OUT`.

## Numeric measurements

For each selected channel, the measurement service may report:

- minimum and maximum;
- peak amplitude;
- peak-to-peak amplitude;
- RMS level;
- mean/DC offset;
- clipping/overrange status; and
- measured frequency.

The initial units are signed Q23 and normalized dBFS where useful. The service
must not present volts or imply calibrated physical voltage on the current
target.

## Sampling and update rules

The current target sample rate is 44.1 kHz. Measurements use a fixed rolling
window, selected during implementation to fit the target resource budget. A
1,024- or 2,048-sample window is the initial design range.

The audio callback performs only bounded integer accumulation and buffer work.
Foreground code snapshots a completed measurement window and formats values for
the display. Expensive division, text formatting, and scope rendering remain
outside the audio callback.

When output is stopped, the display holds the last completed measurement and
shows `HOLD`. It must not imply that a new physical measurement is being made.

## Model versus output

The same signal may have different model and rendered-output values because of
clamping, waveform limits, master level, or target processing. The UI should
make the selected domain clear. WAV captures and host measurements are evidence
of the digital domain only; they do not prove a physical voltage or DC path.

## Initial implementation boundary

The first implementation should provide USB stereo pass-through and numeric
peak, RMS, and mean/DC-offset measurements for the selected source and output,
followed by a basic two-channel trace. Frequency estimation, triggering,
timebase controls, and richer display behavior can follow once the measurement
window and resource cost are validated on the native target.
