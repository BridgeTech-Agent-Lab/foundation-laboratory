# Laboratory

Laboratory is a dedicated FM-1 function-generator and measurement instrument.
It exists to make waveform, effect, and signal-path behavior measurable before
those implementations become part of a musical product.

The project includes a rasterized laboratory splash screen. Native CI overlays
the development or release version label at build time, so the same source
asset can identify development candidates and published firmware.

![Laboratory splash screen](docs/ui/laboratory/laboratory-splash.png)

## Phase 1: function generator

The first native candidate provides a fixed 440 Hz test tone with three
waveforms: sine, triangle, and square. `PLAY` starts and stops the generator;
PRESETS cycles the waveform; K1 selects one of seven frequency digits; K2
increments or decrements the selected digit; and ALGORITHM controls a shared
duty/shape value from 1–127, defaulting to 64. The frequency display is
fixed-width `00,000.00 Hz`, covering 10 Hz–6 kHz with 0.01 Hz resolution. Sine
can retain a requested value up to 18 kHz; triangle and square show `LIMIT` and
use 6 kHz when the requested value exceeds their practical range. On sine it
changes positive-half-cycle timing; on triangle it moves the apex, with 127
approximating a rising saw; on square it controls pulse width. The host smoke
test captures one WAV per waveform so later effect work can be compared
against stable source material.

The output is currently dual-mono and uses the FM-1's signed Q23 audio path.
When an external USB audio playback stream is active, Laboratory automatically
uses the stereo `USB IN` source and passes it through to the FM-1 output; when
the stream is inactive it returns to the mathematical `MODEL` generator. The
host smoke test exercises this path with a deterministic WAV fixture. The
current build also provides a basic two-channel trace, numeric measurement
readouts, and a four-slot Foundation Library FX route. Slot 1 currently
registers Bit Crusher in slot 1, Germanium OD in slot 2, and Bass Balls in
slot 3 with independent bypass controls; slot 4 is reserved for a later
effect. See the
[Laboratory FX routing contract](docs/laboratory-fx-routing.md).
The SCOPE page footer also reports recent output `P`, `R`, `M`, `PP`, and `C`
statistics as normalized full-scale percentages, with `C` indicating clipping.

## Required Foundation inheritance

Laboratory records its exact Foundation snapshot in
[`foundation.snapshot`](foundation.snapshot) and its adopted, omitted, and
product-owned boundaries in
[`docs/foundation-conformance.md`](docs/foundation-conformance.md). The
snapshot is intentionally pinned; it changes only through a reviewed
Foundation migration.

Laboratory's signal model is being designed with DC offset as a first-class
quantity, but the current FM-1 build is an audio-output instrument only. It
does not claim to provide calibrated DC or control-voltage output. See the
[signal contract](docs/laboratory-signal-contract.md) for the boundary between
internal signal modeling and a future DC-coupled hardware target.

The current numeric measurement service and first two-channel Left/Right
oscilloscope trace are defined in the
[measurement contract](docs/laboratory-measurement-contract.md). The current
service measures independent Left and Right 1,024-sample windows for USB input
and digital output; K3 selects peak, RMS, mean, peak-to-peak, or clipping on
the compact display.

Laboratory also adopts Foundation’s standard UI contracts. GLO cycles the
MEASURE and SCOPE pages, HOME exits those pages, long EDIT opens Credits, and
holding EDIT during boot opens the power-cycle-only DEV view. See the
[Foundation conformance audit](docs/foundation-conformance.md) for the exact
boundary between shared infrastructure and Laboratory-owned behavior.

The native workflow pins both the Foundation revision and the separate
Foundation Library revision. Library effects are not authoritative merely
because a product once contained similarly named code; Laboratory validation
is the gate for promoting an effect implementation.

This directory is a small, copyable starting point for a new native FM-1
instrument. It is deliberately a product skeleton, not a finished voice.

The generated repository includes an MPL-2.0 `LICENSE` and a
`THIRD_PARTY_NOTICES.md` file documenting the pinned `fm1-base` platform,
recursive board support, and optional component obligations.

Use `tools/create_native_product.py` from the Foundation repository to create
a new product repository with this starter, the shared framework headers and
tests, the touch-contract checker, and a configured native CI workflow.

The generated product owns:

- `laboratory/app.c` and `laboratory/app.h`;
- `laboratory/version.h`, with a CI-generated `DEV` or release version;
- `laboratory/tests/basic.txt`;
- product metadata and any generated raster assets;
- `tools/generate_assets.py` and the shared deterministic raster generator;
- `tools/check_target_arithmetic.py`, which rejects target-unsafe wide
  division before the SDK build;
- `resource-budget.json` and `tools/check_target_budget.py`, which check the
  generated flash/RAM report and enforce the audio-callback safety contract;
- the copied `framework/` services, runtime sources, and tests;
- the native workflow under `.github/workflows/`.
- `install.html`, a browser installer page with `${version}` release
  placeholders;
- `web/<slug>-installer.js` and the pinned Web MIDI modules under
  `web/vendor/fm1-base/`;
- a release-triggered web workflow under `.github/workflows/`, which verifies
  the tagged firmware package, renders the release version and identity,
  validates the deployable payload, attaches a website archive to the release,
  and uploads a deployable candidate artifact;
- `tools/deploy-web-assets.sh`, which verifies a candidate archive and copies
  only the release-owned website files to a remote site.

The starter app intentionally enables touch input and calls the Foundation
touch wrappers in the required lifecycle hooks. Replace its silent audio and
minimal host expectations with the product's voice and controls only after
the first native package builds.

The generated workflow builds without Bluetooth (`--no-ble`). Bluetooth is an
explicit later platform choice, not an accidental dependency of a new
instrument.

The starter includes the optional timed block-render contract from
`framework/instrument.h`. Its implementation is overlaid and included in the
FM-1 unity build, so a product can use `FmInstrument` and `fm_render_block()`
without adding a second linker-specific source path.

The generated `version.h` is replaced during every CI build. Development
builds expose `PRODUCT_VERSION_LABEL` as `VERSION: DEV`; a tag such as
`laboratory-v1.0.0` exposes `VERSION: 1.0.0`. Use that label anywhere
the product displays its version.

To add raster assets, create `docs/ui/raster-assets.json` and place source
images under `docs/ui/<product>/`. Run `tools/generate_assets.py` locally and
commit the generated headers. CI reruns the generator and fails if the
checked-in headers are stale or exceed their declared byte budgets.

When a product release is published with a tag such as
`laboratory-v1.0.0`, the generated web workflow creates
`laboratory-web-v1.0.0.tar.gz` as a release asset and uploads a
`laboratory-web-<run>-candidate` artifact. Validate the artifact before
deploying it with `tools/deploy-web-assets.sh --check`; then pass the same
archive and an `scp` destination to deploy the installer page, package,
checksum, and JavaScript assets without touching a separately maintained
manual page.
