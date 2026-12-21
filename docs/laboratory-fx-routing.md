# Laboratory FX routing

Laboratory uses the Foundation Library as the controlled test path for
reusable effects. The first chain implementation provides four ordered stereo
slots. Bit Crusher is registered in slot 1; slots 2–4 are explicit empty
reservations for later Foundation Library modules. This lets the routing and
bypass contract be tested before the larger effect catalog is complete.

## Current path

```text
MODEL or USB IN
      -> FX slot 1: Bit Crusher (optional)
      -> FX slot 2: empty
      -> FX slot 3: empty
      -> FX slot 4: empty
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
- Repeated `FX` presses cycle the four-page FX family (`1/4` through `4/4`).
- FX pages `2/4`–`4/4` visibly identify empty reserved slots and accept no
  effect or parameter changes until a Library module is registered there.
- On the Home page, `K1`–`K4` represent the four ordered chain slots.
- `K1` toggles the registered Bit Crusher; `K2`–`K4` are reserved empty slots
  until their Library effects are registered and therefore remain inactive.
- Turning `SELECT` clockwise enables the registered effect; turning it
  counterclockwise bypasses it.
- `K1` edits Bit Crusher bits.
- `K2` edits sample-and-hold length in frames.
- `K3` edits wet/dry mix.
- `K4` edits output level.

All slots are bypassed at boot. The current registered effect is the pinned
Foundation Library Bit Crusher in slot 1. The empty pages make the four-slot
contract visible before additional effects are registered.

## Evidence boundary

Host tests verify parameter defaults, bypass state, parameter movement, and
the routed output path. Hardware testing must additionally compare the
generated signal and USB input through the effect using the numeric
measurements, Left/Right scope, and WAV capture.

Germanium OD and Bass Balls remain separate Library modules until their
contracts and Laboratory characterization are ready. Adding them to the
catalog is a later step; their former presence in a product does not make the
product implementation authoritative.
