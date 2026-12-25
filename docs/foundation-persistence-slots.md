# Foundation persistence-slot contract

This is a planned Foundation service for products that need to save compact,
versioned user data. It is intentionally generic: Foundation owns the record
envelope and storage-safety rules, while each product owns the meaning of its
payload.

## Contract

A persistence slot should support:

- a bounded slot index;
- a product or record type identifier;
- a schema version;
- an explicit payload length;
- integrity validation, including a checksum or equivalent validity marker;
- save, load, and clear operations;
- rejection of malformed, newer, or incompatible records;
- migration from supported older schema versions; and
- power-loss-safe, deferred writes that coalesce rapid changes.

The payload must be an explicit byte format. Products must not persist raw
compiler-layout-dependent structs.

Foundation's existing `framework/persistence.h` provides the versioned record
envelope, migration helpers, and deferred-write timing primitives. A future
slot backend still needs to add bounded storage selection, integrity checking,
and the actual FM-1 write/read integration.

## Storage boundary

The internal FM-1 persistence contract is for compact records such as
instrument settings, calibration values, presets, and other small product
state. It does not promise that arbitrary audio samples, animation frames, or
images fit in writable device storage. Those assets remain compiled firmware
resources unless a future product supplies an external-storage backend.

## Product ownership

Products define:

- the number of slots they expose;
- the payload schema and its migrations;
- which controls or state are captured;
- the save/load/clear UI; and
- any confirmation or factory-reset behavior.

NRDLR is the first planned consumer: its randomizer should be able to save an
interesting result and recall it later, including its effect, LFO, stereo, and
output settings. The randomizer semantics and user interface remain NRDLR
responsibilities.

## Safety requirements

Before this contract is implemented, tests must cover empty slots, corrupted
records, unsupported versions, interrupted writes, bounded payload sizes,
repeated saves, and power-cycle restoration. Write endurance and the number of
safe slots must be measured on the actual FM-1 storage backend.

