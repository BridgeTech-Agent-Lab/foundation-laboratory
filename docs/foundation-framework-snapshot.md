# Foundation framework snapshot

Laboratory’s reusable Foundation framework snapshot is synchronized from
Foundation commit `f26c70972c23e23af5012a48b2524f11910edb70`.

This synchronization brings Laboratory’s shared ARP helper and its tests up to
the Foundation version, including elapsed-time advancement and keypress
retrigger support. The Laboratory application does not use ARP yet, so this
does not change its current generator or USB behavior.

The shared MAIN output trim is provided by `framework/output.h`. Laboratory
uses the shared implementation and now retains Foundation’s conservative
`-24 dB` boot default. Foundation’s generic calibration state, descriptor,
bounded adjustment helpers, label policy, and standard FX CAL renderer are
also synchronized here. Laboratory adapts Foundation Library calibration
metadata at the product boundary; its Rad Bone values remain product-owned
and volatile.

The measurement service remains Laboratory-owned: `framework/measurement.h`
and `framework/measurement_test.c` are product-specific additions and are not
part of the Foundation snapshot.

Future synchronization should update the copied common framework only when
Laboratory needs a Foundation capability or correction. Laboratory-specific
framework extensions must remain clearly separated and documented here.
