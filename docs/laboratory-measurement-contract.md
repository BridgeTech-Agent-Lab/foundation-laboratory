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
  path after the Laboratory `MAIN` output trim.

`PHYSICAL OUT` is only a capability placeholder. The current project does not
define voltage units, calibration storage, voltage feedback, or a CV API. A
future hardware target may add those separately if it is actually designed and
validated for that purpose.

## Evidence capture and retention

Laboratory follows the shared [Foundation Library evidence policy](https://github.com/BridgeTech-Agent-Lab/foundation-library/blob/main/docs/future-test-and-analysis.md#evidence-capture-and-retention)
for effect testing, calibration, and synthesizer comparisons. In practical
terms:

1. Keep the long source session temporarily while selecting and checking the
   comparison window. It is a source archive, not automatically a test fixture.
2. Select the shortest representative excerpt that still demonstrates the
   behavior under test, and record its start/end time, source identity, and
   signal path.
3. Capture bypass, Laboratory implementation, and reference hardware with the
   same replay, sample rate, channel layout, and recording levels whenever
   possible. Do not normalize the raw captures.
4. Record effect/synth settings, MAIN or external gain, sample format,
   duration, normalization status, and SHA-256 for every retained artifact.
   RMS-matched or converted files are derived analysis artifacts and must be
   labeled as such.
5. Keep the contract, settings, excerpt boundaries, checksum, and analysis
   result in durable documentation or an evidence bundle. Do not place a large
   full-session recording in the normal source tree merely because it was used
   once.
6. When the decision is complete, delete superseded temporary files or move
   them to the explicitly designated workspace archive. Preserve a large raw
   session only when its continuing research value is documented and its
   storage location is intentional.

This policy applies equally to Foundation Library effects, Laboratory's own
signal path, and comparisons against external pedals, synthesizers, or other
reference instruments. The goal is repeatable evidence with a justified
storage footprint, not indefinite retention of every recording made during
testing.

## Effect-roster change rule

Laboratory is a workbench, not a permanently fixed effect product. Effects
will be swapped in and out regularly as Library candidates are developed and
calibrated.

The stable Laboratory contract is therefore:

- The effect roster is a bench configuration. Swapping a candidate should not
  require redesigning the shared audio, page-family, bypass, measurement, or
  evidence infrastructure.
- Host tests must continue to cover the stable Laboratory behavior: boot,
  page navigation, bypass, parameter movement, routed output, scope/XY
  readiness, USB paths, and clipping behavior. Roster-specific assertions
  should be limited to the minimum needed to prove the currently registered
  candidate is present, reachable, and routed correctly.
- Historical assertions for effects removed from the current bench do not
  remain in the main smoke fixture. Their evidence belongs with that effect's
  Library or Laboratory calibration record.
- README, manuals, conformance documents, and routing documentation describe
  the stable registered-effect interface rather than enumerating every
  temporary bench roster. Update them when a user-visible or contractual
  behavior changes, not for every routine effect swap.
- Release notes may identify a meaningful released effect or interface change.
  A temporary calibration roster does not by itself justify a public product
  documentation revision or a release.

This rule keeps routine calibration changes small, keeps the smoke test focused
on the actual experiment, and prevents transient bench composition from being
mistaken for a permanent Laboratory feature set.

## Two-channel oscilloscope

The display is a two-channel oscilloscope, not a generic stereo visualization.
The channels are:

- `LEFT`, rendered in blue; and
- `RIGHT`, rendered in yellow.

The labels describe the FM-1 output channels. They do not impose a musical
stereo interpretation or require that the channels carry different signals.
The initial Laboratory generator may continue to drive both channels equally.

The current scope provides:

- a selectable display timebase;
- vertical display scale;
- automatic rising-edge trigger anchoring when the signal supports it; and
- a visible indication of the current source and output measurement state.

It continuously retains 96 points from the rendered Left and Right output,
taking one point every eight audio samples. The display draws Left in blue and
Right in amber/yellow in two compact lanes. Its vertical display gain is
automatic and display-only: one shared automatic gain is calculated from the
most recent completed Left/Right output peak, clamped to 1x--16x, gently
smoothed in the foreground, and combined with the user-facing `SCALE` control.
The automatic portion targets approximately 62.5% of each lane's available
height. The combined display gain is clamped at 28x before the trace is clipped
to the viewport, preserving the full 1.75x SCALE range after the automatic 16x
ceiling. Both lanes use the same gain so their relative balance remains
meaningful. Neither gain changes audio or numeric measurements.

## Two-channel generator and XY stereo scope

The Laboratory product UI boots into the XY stereo scope and provides the live
two-lane SCOPE view as a time-domain companion. The XY view is intended for
stereo visualization and oscilloscope music from USB audio input; it renders a
display-only Lissajous trace from Left and Right. The detailed controls are
organized into Foundation page families:

- `XY`, the boot family selected with HOME and cycled with SEL. Its first page
  shows the post-chain stereo trace and its following pages expose each
  registered effect's controls; and
- `FUNCTION GEN`, selected with HOME and cycled with SEL; and
- `SCOPE`, selected with HOME and cycled with SEL. It contains
  the FX bypass/status page and one Rad Bone parameter page in the current
  isolated calibration configuration.

HOME cycles between XY, SCOPE, and FUNCTION GEN. From the numeric `MEASURE`
view or the FX family, HOME returns to the previously active primary view. GLO
opens the numeric `MEASURE` view, and FX remains its own page family.
PLAY is green while stopped and red while running. On SCOPE, the illuminated
leftmost C♯/D♯ pair advertises `SCALE` and the rightmost pair advertises
`TIME/DIV`.
Every SCOPE page accepts the leftmost C♯/D♯ key pair as the display-only
`SCALE` control: C♯ decreases it and D♯ increases it. The rightmost C♯/D♯ key
pair controls the shared display-only `TIME/DIV`: C♯ decreases it and D♯
increases it. The first SCOPE page uses K1-K4 as FX slot bypass controls;
unregistered slots remain inert and their states are shown in the footer. Each
following SCOPE page edits one registered effect's visible parameters with
consecutive K controls while keeping the waveform and measurements visible.
Internal MIX calibration slots retain
their stored indices but are not displayed or editable.

The host fixture covers keybed scaling and timebase selection and verifies that
SELECT remains inert on the current SCOPE pages. The timebase ladder is
10ms/div, 20ms/div, 50ms/div, 100ms/div, 200ms/div, 500ms/div, and 1s/div.
Short windows retain individual samples; longer windows use bounded extrema
per capture bucket so the display remains useful without changing audio or
measurements.

### XY mode

XY is a primary page family that renders the post-chain stereo signal as a
display-only Lissajous trace: Left is the X axis and Right is the Y axis. Its
first page is the final-output view with effect bypass controls; each following
page corresponds to a registered effect and exposes that effect's controls
while the same final trace updates live. It uses a separate coherent stereo ring buffer, so it
does not change the time-domain SCOPE capture, audio output, or numeric
measurements. `SEL` cycles the family, the leftmost C♯/D♯ pair adjusts the
shared display-only SCALE, and TIME/DIV has no effect in XY mode.

The generator produces two real output lanes. Channel A feeds Left and
Channel B feeds Right. They initialize with matching settings, but each
channel has its own waveform, frequency, duty/shape, amplitude, and phase
state. `OCT-` selects A/Left and `OCT+` selects B/Right so the active channel
can be edited independently. Both channels are passed through the FX path as
Left/Right samples.

The generator controls are available on the GEN family. When effects are
registered, the home screen's effect switches are the registered FX bypass
controls. OCT- selects the active
A/Left channel and OCT+ selects the active
B/Right channel. The selection is currently a control-target and interface
contract; the linked generator settings still produce identical lanes.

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

Laboratory's `MAIN` output trim is applied after the generator and complete FX
chain. Scope capture and numeric output measurements observe that post-trim
signal, while the trim itself does not alter the generator or effect
parameters. The trim is a Laboratory safety/output feature, not part of the
Foundation Library effect contract.

## Sampling and update rules

The current target sample rate is 44.1 kHz. The first implementation uses
fixed, non-overlapping 1,024-sample windows. Each completed window is retained
until the next one completes, so stopping the source does not erase the last
usable result.

The audio callback performs only bounded integer accumulation and buffer work.
Foreground code snapshots a completed measurement window and formats values for
the display. Expensive division, text formatting, and scope rendering remain
outside the audio callback.

When output is stopped, the service holds the last completed measurement. The
current compact display does not yet have a separate `HOLD` indicator, so it
must not be interpreted as a fresh measurement while stopped.

### Deferred calibration: FX bypass settling

After an effect is bypassed, the scope waveform may take a short moment to
settle into its new shape. This is an observed display/measurement-window
transition, not a change to the intended bypass contract: the effect toggle
responds immediately, while the retained trace, completed measurement window,
and foreground display gain continue to update. The effect remains functionally
bypassed during this interval.

This is acceptable for the Laboratory's role as a practical effect-calibration
tool, but it is a future calibration task. Revisit the trace reacquisition,
measurement-window handoff, and display smoothing together, using captured WAV
and scope evidence before changing the audio path.

### Deferred calibration: baseline trace phase anchoring

Four baseline SCOPE captures made during Bit Crusher validation showed the
same clean MODEL sine-wave shape and no clipping, but the horizontal phase of
the displayed trace moved between captures. Captures 1 and 3 begin at a
different phase position from captures 2 and 4, while the waveform period and
overall measurements remain broadly consistent.

This supports the observed trace-jitter report as a display-window or trigger
alignment issue rather than evidence that the audio oscillator itself is
jittering. The local evidence is retained as
`../lab-tests/bitcrusher-validation/00-baseline-scope-1.png` through
`00-baseline-scope-4.png`.

Before changing the audio path, revisit this with a fixed trigger phase or
stable ring-buffer read position, then compare the scope captures against a
WAV recording of the same signal.

## Model versus output

The same signal may have different model and rendered-output values because of
clamping, waveform limits, master level, or target processing. The UI should
make the selected domain clear. WAV captures and host measurements are evidence
of the digital domain only; they do not prove a physical voltage or DC path.

## Current implementation boundary

The current implementation provides USB stereo pass-through and numeric
minimum/maximum, peak, peak-to-peak, RMS, mean/DC-offset, and clipping
measurements for both `USB IN` and `DIGITAL OUT`. The audio callback retains
independent Left and Right accumulators; the compact product display shows the
larger channel value for the selected metric, while the completed window still
contains both channels for host tests and the current scope/XY renderers. K3
selects the displayed metric.

Frequency estimation, selectable channel views, a freeze/hold indicator, and a
richer trace remain later phases.

## Current diagnostic UI

Laboratory already provides a three-page DEV mode entered by holding `EDIT`
during boot. `SEL` cycles the pages: the first shows run/source, waveform,
frequency, duty, and selected metric; the second shows sample rate, scope
readiness, input/output peaks, and USB frame count; the third exposes raw and
combined key masks plus the effect-bank shift state. The normal product views
remain focused on the generator, measurements, SCOPE, and XY visualization.

## Deferred engineering TODO: lean Laboratory refactor

The Rad Bone-only calibration candidate demonstrated that removing inactive
effect registrations can restore responsiveness in the XY and SCOPE views.
This is useful evidence, but it is not yet a complete resource diagnosis.

On an experimental branch, perform a full lean-code refactor before adding
more Laboratory features:

- inventory flash, RAM, pool, render-time, and audio-callback work before and
  after each refactor step;
- make the effect roster a genuinely declarative bench configuration so state,
  parameter synchronization, DSP dispatch, page IDs, calibration metadata,
  and bypass controls do not need separate hard-coded lists;
- remove dead effect state, page capacity, duplicate routing, and unused UI
  paths from each candidate build without weakening the stable Laboratory
  page, measurement, USB, or evidence contracts;
- retain only the minimum roster-specific smoke assertions required by the
  effect-roster rule above; and
- repeat the XY/SCOPE freeze experiment with Rad Bone active, recording CPU,
  render, and audio-underrun evidence where available.

This TODO is governed by the effect-roster contract recorded in Laboratory
commit `b5a5caa`: routine bench swaps must remain small, and documentation
should change only when stable user-visible or contractual behavior changes.
No implementation work is implied by this entry.
