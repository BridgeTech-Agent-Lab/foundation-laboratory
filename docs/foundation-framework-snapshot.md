# Foundation framework snapshot

Laboratory’s reusable Foundation framework snapshot is synchronized from
Foundation commit `1ebfc2cdd263517250e5b6365d2fad80ef5f3ce8`.

This synchronization brings Laboratory’s shared ARP helper and its tests up to
the Foundation version, including elapsed-time advancement and keypress
retrigger support. The Laboratory application does not use ARP yet, so this
does not change its current generator or USB behavior.

The measurement service remains Laboratory-owned: `framework/measurement.h`
and `framework/measurement_test.c` are product-specific additions and are not
part of the Foundation snapshot.

Future synchronization should update the copied common framework only when
Laboratory needs a Foundation capability or correction. Laboratory-specific
framework extensions must remain clearly separated and documented here.
