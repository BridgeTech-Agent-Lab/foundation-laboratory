# Laboratory output level

Laboratory applies a product-local `MAIN` output trim after the complete
generator and effect chain. This is a final level control, not an effect-drive
control: changing it does not change oscillator settings or how the effects
respond internally.

The current range is approximately `-24 dB` through `0 dB`. Laboratory boots
at `-24 dB` so a newly connected speaker, headphone, or amplifier is not
immediately exposed to the full digital signal. The control is available on
the GLO measurement page as `K1 MAIN LEVEL`.

Scope capture and numeric output measurements observe the post-MAIN signal,
so the displayed values describe the signal delivered by Laboratory. The
existing FM-1 hardware volume control remains an additional external level
control.

This trim is fixed-point attenuation and does not replace a limiter. Effects
can still create internal clipping before the final trim, and users must keep
the physical FM-1 volume low while testing. A separate safety ceiling may be
evaluated after the attenuator has been validated on hardware.

The control state and fixed-point gain application are shared through
Foundation’s `framework/output.h`; the page layout and Laboratory-specific
default remain product-owned.
