# Firmware Hub submission record

## Laboratory v1.0.0

| Field | Value |
| --- | --- |
| Repository | `BridgeTech-Agent-Lab/foundation-laboratory` |
| Release tag | `laboratory-v1.0.0` |
| Release commit | `7bc5289a13f0dd6860d01fd4e74719dc2d3d3c59` |
| Firmware asset | `laboratory-1.0.0.fwsc` |
| SHA-256 | `f43e717783aafb2eeee7e077131dcc1f81179f7f68f888631939b0b521497aeb` |
| Manifest ID | `laboratory` |
| License | `MPL-2.0` |
| FM-1 identity | `FM-1_83131002` |
| Hub kind | `other` |
| Hub verification code | `hub-2d7c4a91` |
| Card image | `docs/ui/laboratory/laboratory-card.png` |
| Metadata commit | `6d29663` |

The package was built by Laboratory native workflow run [#37](https://github.com/BridgeTech-Agent-Lab/foundation-laboratory/actions/runs/51083652143), which passed native smoke, package, identity, license, and checksum verification. Hardware validation also passed before release.

The Hub scan is intentionally recorded as pending. The Hub reads the root
`fmhub.json` from the default branch and checks the newest GitHub release on
its scan schedule.

The license is declared by the repository's `LICENSE` file. Do not add a
`license` property to `fmhub.json`; it is not part of the Hub metadata schema
and can cause the Hub to ignore otherwise valid card metadata such as the
image.
