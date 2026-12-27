# Foundation conformance audit

Laboratory uses Foundation as its reusable FM-1 product base. This document
records which contracts are adopted, which are intentionally omitted, and the
verification matrix for the current product.

## Adopted Foundation services

| Contract | Laboratory implementation | Status |
| --- | --- | --- |
| Framework snapshot | Common helpers synchronized from Foundation commit `f26c70972c23e23af5012a48b2524f11910edb70` | Verified |
| Gesture routing | `FmGestureRouter` handles PLAY, HOME, GLO, EDIT, and SEL gestures | Verified |
| Page controller | XY is the boot family; SEL cycles pages within XY, SCOPE, and FUNCTION GEN; HOME cycles XY, SCOPE, and FUNCTION GEN, while secondary pages return to the previously active primary view | Verified |
| Standard Credits | Long EDIT enters; EDIT remains lit; HOME exits | Verified |
| DEV convention | EDIT held at boot enters a power-cycle-only DEV modal; SEL changes DEV pages | Verified |
| Display state | `FmDisplayState` invalidates and suppresses unchanged frames | Verified |
| LED composition | `FmLedFrame` composes transport, page, Credits, DEV, and touch-key states | Verified |
| Encoder acceleration | Every Laboratory encoder path uses `fm_encoder_accelerated_delta` | Verified |
| Foundation Library FX route | Isolated one-slot dual-lane registration and routing contract at Library commit `030a1813fa38f4db315add1847a4fac1990c2798`; Rad Bone is registered and bypassed at boot for the current calibration candidate | Verified |
| Target safety | Shared target-arithmetic check runs against the application and framework sources | Verified |
| Shared output trim | `framework/output.h` provides the MAIN dB state and fixed-point gain application; Laboratory boots at `-24 dB` | Verified |
| Standard calibration pages | `FmCalibrationDescriptor` and `FmCalibrationState` own generic page navigation and bounds; `fm_standard_render_calibration` owns the shared FX CAL layout | Verified |

## Product-owned extensions

Laboratory retains ownership of the function-generator and measurement layer:

- sine, triangle, and square waveform generation;
- per-waveform frequency memory and practical frequency limits;
- duty/shape control;
- USB stereo input routing;
- Left/Right scope trace collection;
- display-only XY stereo-scope/Lissajous trace collection, including the USB
  audio path used for oscilloscope-music experiments;
- numeric measurement windows and metric selection.
- the final post-chain `MAIN` output trim’s product-page controls; the shared
  Foundation output service owns the state and gain application.
- Foundation Library source selection, effect bypass, and player-facing parameter
  mapping. Library MIX calibration slots remain stored for compatibility and
  are internal full-wet values on the normal FX page. Effects that declare
  calibration metadata expose it through a separate `FX CAL` view entered with
  `SEL`; these are not routine player controls.

These are not Foundation services because they are specific to Laboratory’s
instrument role.

## Intentionally omitted Foundation services

The following Foundation services remain available in the copied framework but
are not consumed by Laboratory:

- note ownership and the shared MIDI input pump;
- arpeggiation;
- the other Library effects, intentionally not registered in this isolated Rad Bone candidate;
- LFO modulation;
- deferred persistence. The planned generic versioned blob-slot contract is
  documented in [`foundation-persistence-slots.md`](foundation-persistence-slots.md);
  it is not yet implemented as a complete FM-1 storage backend.

This is intentional. Laboratory has no playable pitch voice and no persistent
user patch state. They can be adopted later if the product gains those
requirements.

## Verification matrix

### Host/CI

- framework unit tests pass;
- native Laboratory smoke test passes;
- waveform WAV captures are produced;
- USB playback and recording smoke paths pass;
- numeric measurement and scope readiness pass;
- Credits entry/exit and page-family routing pass;
- target arithmetic and target resource checks pass;
- generated splash and identity assets are current.

### Hardware

- 240×240 splash renders correctly;
- generator waveform, frequency, digit, duty, and PLAY controls work;
- USB stereo input reaches both scope lanes and output;
- XY is the boot family; SEL cycles its single Rad Bone FX page; the final F
  bank is inactive for this one-slot candidate; HOME cycles XY, SCOPE, and
  FUNCTION GEN;
- the XY stereo scope renders USB IN as a live Left/Right Lissajous trace;
- on a registered effect with calibration metadata, SEL enters the Foundation
  FX CAL view, SEL cycles calibration pages, Foundation bounds encoder edits,
  FX returns to the normal FX page, and HOME exits the FX family;
- XY maps Left to X and Right to Y without changing audio or measurement paths;
- MEASURE and FX return with HOME to the previously active primary family;
- PLAY starts/stops the generator from both pages;
- Credits uses long EDIT to enter and HOME to exit;
- DEV entry, SEL page cycling, identity display, and power-cycle exit work;
- encoder acceleration remains responsive across main and page controls.

The audit is complete for the current feature set. New Foundation adoption
should be justified by a Laboratory requirement and added to this matrix.
