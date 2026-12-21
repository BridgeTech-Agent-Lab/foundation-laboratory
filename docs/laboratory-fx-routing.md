# Laboratory FX routing

Laboratory uses the Foundation Library as the controlled test path for
reusable effects. The first chain implementation provides four ordered stereo
slots. Bit Crusher is registered in slot 1 and Germanium OD in slot 2; slots
3–4 are explicit empty reservations for later Foundation Library modules.
This lets the routing and bypass contract be tested before the larger effect
catalog is complete.

## Current path

```text
MODEL or USB IN
      -> FX slot 1: Bit Crusher (optional)
      -> FX slot 2: Germanium OD (optional)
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
- FX pages `3/4`–`4/4` visibly identify empty reserved slots and accept no
  effect or parameter changes until a Library module is registered there.
- On the Home page, `K1`–`K4` represent the four ordered chain slots.
- `K1` toggles Bit Crusher; `K2` toggles Germanium OD; `K3`–`K4` are reserved
  empty slots until their Library effects are registered.
- Turning `SELECT` clockwise enables the registered effect; turning it
  counterclockwise bypasses it.
- On FX page `1/4`, `K1` edits Bit Crusher bits, `K2` edits sample-and-hold
  length in frames, `K3` edits wet/dry mix, and `K4` edits output level.
- On FX page `2/4`, `SELECT` bypasses or enables Germanium OD.
- Germanium OD exposes `GAIN`, `BIAS`, and `VOLTS` on `K1`–`K3`.

All slots are bypassed at boot. The current registered effects are the pinned
Foundation Library Bit Crusher in slot 1 and Germanium OD in slot 2. The empty
pages make the four-slot contract visible before additional effects are
registered.

## Evidence boundary

Host tests verify parameter defaults, bypass state, parameter movement, and
the routed output path. Hardware testing must additionally compare the
generated signal and USB input through the effect using the numeric
measurements, Left/Right scope, and WAV capture.

Bass Balls remains a separate Library module until its contract and Laboratory
characterization are ready; its former presence in a product does not make the
product implementation authoritative.
