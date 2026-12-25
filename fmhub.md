# Firmware Hub project note

Laboratory is an original M-VAVE FM-1 function generator, XY stereo scope,
two-channel oscilloscope, measurement tool, and stereo effects test bench by
Haze Anderson. Its XY view is useful for exploring oscilloscope music from
stereo USB audio input. OpenAI Codex assisted with implementation, testing,
documentation, and release automation under Haze Anderson's direction.

Laboratory generates its waveforms in code and carries no samples or sound
banks, so its `fmhub.json` declares `sounds` as `none`. The card image is the
240×240 `docs/ui/laboratory/laboratory-card.png` asset derived from the
project's splash artwork.

The project is open source under MPL-2.0 and is built on the reusable FM-1
Foundation services and the open-source fm1-base project created and
maintained by Charles Vestal.

The metadata rules are recorded in
`docs/firmware-hub-metadata-contract.md` and enforced by
`tools/check_fmhub_metadata.py`.
