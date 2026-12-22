# Laboratory signal contract

This document defines the boundary between Laboratory's signal model, the
current FM-1 audio output, and a possible future DC-coupled/CV hardware target.

The numeric measurement and two-channel oscilloscope behavior is defined in the
[measurement contract](laboratory-measurement-contract.md).

## Purpose

Laboratory is both:

- a function generator for producing repeatable signals; and
- an oscilloscope and measurement instrument for evaluating those signals and
  the Foundation FX Library.

The signal model must be more expressive than the first hardware output mode.
A signal may have frequency, phase, amplitude, waveform shape, duty/shape,
stereo lanes, and DC offset even when a particular target cannot physically
reproduce every field.

## Current FM-1 target

The current Laboratory target provides dual-mono signed audio through the FM-1
Q23 audio path. It is an audio-output instrument, not a calibrated CV source.
Laboratory must not claim that a generated DC offset is present as a physical
steady voltage at the current FM-1 output.

Laboratory may still model and display DC offset for measurement and
future-proofing. Measurement UI must distinguish clearly between:

- `MODEL`: the mathematical signal requested by Laboratory; and
- `OUTPUT`: what the current FM-1 audio path is validated to reproduce.

## Signal fields

The reusable signal description should reserve these fields:

- sample rate;
- requested and effective frequency with fixed-point digit selection;
- phase;
- waveform and duty/shape;
- amplitude;
- DC offset;
- left/right lane routing; and
- output capability and calibration metadata.

The current generator already has requested/effective frequency, digit selection,
waveform, duty/shape, normalized amplitude, and dual-mono routing. DC offset is
a contract field first; it becomes a physical output feature only on a
validated DC-capable target.

Generator amplitude is a normalized 0–100% pre-chain level. It controls how
hard a generated signal drives the effects and is not a calibrated voltage.
USB IN bypasses this generator-only control. `MAIN` remains the final
post-chain output trim.

Laboratory also accepts a stereo `USB IN` source from the computer when the
FM-1 USB audio playback stream is active. With no active stream, the product
falls back to `MODEL`; the source shown by the UI and reported by tests must
make that choice explicit.

## Measurement contract

The oscilloscope/measurement view should eventually report, with units and
target context:

- measured frequency;
- peak and peak-to-peak amplitude;
- RMS level;
- measured DC offset;
- phase and stereo relationship when applicable; and
- whether each value is modeled, measured at the FM-1 audio path, or calibrated
  against an external instrument.

WAV captures and host measurements remain digital evidence. They do not prove
that the physical FM-1 output carries DC or a particular voltage.

## Future DC-coupled/CV target

A future FM-1 hardware target may add true DC-coupled output. Before enabling a
CV mode, it must define and validate:

1. output voltage range and resolution;
2. offset and gain calibration procedure;
3. protection against shorts and unsafe external voltages;
4. selectable audio versus CV behavior;
5. output settling and slew behavior;
6. per-channel/stereo routing; and
7. measured accuracy across representative loads.

The firmware should expose a capability flag or target profile so a product
cannot advertise CV output merely because the internal signal model contains a
DC offset field.

## Consequence for future products

Effects and synths may use Laboratory's mathematical signal model for design
and regression tests today. They must not depend on physical DC output unless
the target profile explicitly provides and validates it. This keeps the
current FM-1 workflow useful while leaving a clean path to a future CV-capable
revision.
