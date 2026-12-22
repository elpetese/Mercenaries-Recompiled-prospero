# PS5 source recovery

This directory contains recovered relocatable CMake recipes and a reviewed
subset of MIT-licensed PS5 host integration sources: startup, main host,
audio, input, display, button and controller code. The corresponding
upstream PS5 notice and license are preserved.

It does not contain a complete host/runtime, imported vendor libraries,
retail assets, generated game-specific code, proprietary SDK objects, or
console executables. A playable game build has not been validated.

The build recipes are independent of console-local absolute paths. Supply
the separately prepared development inputs through CMake cache variables:

- `PS5_PAYLOAD_SDK`: installed SDK for the intended development toolchain.
- `MERCENARIES_PS5_SYSROOT`: target sysroot with the required libraries.
- `MERCENARIES_PS5_DEPS_ROOT`: reviewed dependency installs and toolchain inputs.

Use the source-only relocation utility and tests under `tools/recomp/`.
The source preflight intentionally reports any missing host components;
it does not claim successful compilation or gameplay. Original game input
and generated game-specific outputs must remain local to the owner.
