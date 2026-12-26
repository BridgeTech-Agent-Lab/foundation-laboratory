# Laboratory FX routing

Laboratory uses the Foundation Library as the controlled test path for
reusable effects. The current development snapshot provides five ordered
stereo slots. Stereo Tremolo, Bit Crusher, Discontinued OD, Killer Bee Filter,
and Rad Bone are registered in slots 1–5.

## Current path

```text
MODEL or USB IN
      -> five optional Library effect slots
      -> DIGITAL OUT
      -> measurement and Left/Right scope capture
```

The roster and slot order are experimental and may change as effects are
validated; Laboratory is not a permanent effects product. The effect receives
both audio lanes through the Foundation Library's allocation-free dual-lane
API. Laboratory owns the source selection, bypass state, player-facing
parameter editing, reset behavior, and measurement display. The Library owns
the effect algorithm, parameter definitions, and internal calibration
metadata. MIX calibration slots are full-wet and are not player controls.

## Current controls

- Laboratory boots into the XY primary family.
- `HOME` cycles between XY, SCOPE, and FUNCTION GEN; `SEL` cycles pages within
  the active multi-page family.
- `HOME` from an FX page returns to the previously active primary family.
- The first XY page renders the final post-chain stereo trace and uses K1–K4
  for effect bypass; each following XY page exposes one registered effect's
  controls while that same trace updates live.

- `FX` enters the FX page when at least one effect is registered.
- `HOME` exits the FX page.
- Repeated `FX` presses cycle the registered FX family.
- Empty slots are not included in FX-page navigation.
- On the Home page, `K1`–`K4` represent the first four ordered chain slots.
- Each `K1`–`K4` toggles its registered effect when that slot is populated.
- When more than four slots are registered, hold the final F key on the keybed
  to bank `K1`–`K4` over to slots 5–8. The F key is lit only when that second
  bank exists; with the current five-slot roster, Rad Bone appears on K1 in
  the second bank.
- Turning `SELECT` clockwise enables the registered effect; turning it
  counterclockwise bypasses it.
- A registered effect's FX page exposes its visible Library-defined parameters
  on consecutive encoders from left to right. Internal MIX calibration slots
  retain their stored indices but do not consume a display column or encoder.
- If the selected effect declares calibration parameters, `SEL` enters its
  internal `FX CAL` view. `K1`–`K4` adjust the selected calibration parameter;
  `SEL` advances through calibration pages; `FX` returns to the normal FX
  page; and `HOME` exits the FX family. Effects without calibration
  parameters ignore `SEL` on their normal FX page.
- Calibration values are separate from the player-facing effect controls.
  They are intended for laboratory setup and effect integration, not routine
  performance editing.
- The canonical Foundation Library Bit Crusher uses a shared stereo peak
  envelope to select bounded power-of-two pre-gain up to 64×, followed by
  matching post-gain. This amplitude-preserving range staging applies across
  BITS 1–24 without a BITS-dependent gain discontinuity.
All registered slots are bypassed at boot. The first SCOPE page is the effect
bypass/status page, followed by five effect-parameter pages in the current
bench configuration; the FX family contains one page for each registered
effect. Empty slots remain non-navigable.

## Known limitation

Stereo Tremolo's MODE transition is smoothed in the Library, but a brief
audible or visible transient may still occur when switching between MONO and
STEREO while audio is running. Stereo lane separation is otherwise expected
to remain stable. This is recorded for follow-up calibration; it is not a
reason to change the shared dual-lane contract.

## Evidence boundary

Host tests verify parameter defaults, bypass state, parameter movement, and
the routed output path. Hardware testing must additionally compare the
generated signal and USB input through the effect using the numeric
measurements, Left/Right scope, and WAV capture.

Stereo Tremolo is deliberately first so its stereo modulation can be tested
through each later effect individually or in combination. The remaining four
effects are deliberately after it to exercise the shared dual-lane path. Rad
Bone is the current phaser prototype and is being measured here before any
The Elk integration.
