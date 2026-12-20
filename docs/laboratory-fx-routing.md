# Laboratory FX routing

Laboratory uses the Foundation Library as the controlled test path for
reusable effects. The first implementation deliberately contains one
registered effect so the routing, bypass, measurement, and scope behavior can
be validated before a larger effect catalog or chain is added.

## Current path

```text
MODEL or USB IN
      -> Bit Crusher (optional)
      -> DIGITAL OUT
      -> measurement and Left/Right scope capture
```

The effect receives both audio lanes through the Foundation Library's
allocation-free dual-lane API. Laboratory owns the source selection, bypass
state, parameter editing, reset behavior, and measurement display. The
Library owns the effect algorithm and its parameter definitions.

## Current controls

- `FX` enters the FX page.
- `HOME` exits the FX page.
- Turning `SELECT` clockwise enables the registered effect; turning it
  counterclockwise bypasses it.
- `K1` edits Bit Crusher bits.
- `K2` edits sample-and-hold length in frames.
- `K3` edits wet/dry mix.
- `K4` edits output level.

The effect is bypassed at boot. The current registered effect is the pinned
Foundation Library Bit Crusher. Repeated `FX` presses retain the Foundation
family-routing contract and are reserved for cycling additional registered
effects when they are added.

## Evidence boundary

Host tests verify parameter defaults, bypass state, parameter movement, and
the routed output path. Hardware testing must additionally compare the
generated signal and USB input through the effect using the numeric
measurements, Left/Right scope, and WAV capture.

Germanium OD and Bass Balls remain separate Library modules until their
contracts and Laboratory characterization are ready. Adding them to the
catalog is a later step; their former presence in a product does not make the
product implementation authoritative.
