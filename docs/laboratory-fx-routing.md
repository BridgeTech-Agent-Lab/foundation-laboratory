# Laboratory FX routing

Laboratory uses the Foundation Library as the controlled test path for
reusable effects. The chain provides four ordered stereo slots. The validated
Bit Crusher, Germanium OD, and Bass Balls candidates have been promoted to
products and are no longer registered in the public Laboratory build, leaving
all four slots available for the next candidate.

## Current path

```text
MODEL or USB IN
      -> four optional Library effect slots
      -> DIGITAL OUT
      -> measurement and Left/Right scope capture
```

The effect receives both audio lanes through the Foundation Library's
allocation-free dual-lane API. Laboratory owns the source selection, bypass
state, parameter editing, reset behavior, and measurement display. The
Library owns the effect algorithm and its parameter definitions.

## Current controls

- `FX` enters the FX page when at least one effect is registered.
- `HOME` exits the FX page.
- Repeated `FX` presses cycle the registered FX family.
- Empty slots are not included in FX-page navigation.
- On the Home page, `K1`–`K4` represent the four ordered chain slots.
- Each `K1`–`K4` toggles its registered effect when that slot is populated.
- Turning `SELECT` clockwise enables the registered effect; turning it
  counterclockwise bypasses it.
- A registered effect's FX page exposes its Library-defined parameters on
  `K1`–`K4`.
- The canonical Foundation Library Bit Crusher uses a shared stereo peak
  envelope to select bounded power-of-two pre-gain up to 64×, followed by
  matching post-gain. This amplitude-preserving range staging applies across
  BITS 1–24 without a BITS-dependent gain discontinuity.
All registered slots are bypassed at boot. With no current registrations, the
FX family contributes no navigable pages and the four slots remain available
for future Library candidates.

## Evidence boundary

Host tests verify parameter defaults, bypass state, parameter movement, and
the routed output path. Hardware testing must additionally compare the
generated signal and USB input through the effect using the numeric
measurements, Left/Right scope, and WAV capture.

The former Laboratory registrations remain documented here as completed
validation history. Their Library contracts remain the source of truth; their
former presence in Laboratory does not make any product implementation
authoritative.
