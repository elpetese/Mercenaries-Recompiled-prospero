# PS5 build recipe recovery

This directory contains only the recovered CMake recipes and their provenance
notices. It does not contain the complete PS5 host implementation, vendored
runtime, retail game data, lifted/generated game code, SDK libraries, or
console executables. It cannot yet configure or link a playable build.

The recovered recipes have been relocated away from console-local paths.
Supply the relevant development inputs via:

- `PS5_PAYLOAD_SDK`: installed SDK root for the intended development toolchain.
- `MERCENARIES_PS5_SYSROOT`: target sysroot containing the required libraries.
- `MERCENARIES_PS5_DEPS_ROOT`: separately prepared dependency installs and toolchain inputs.

The source-only relocation utility and its tests are under `tools/recomp/`.
The remaining PS5 integration sources must be recovered with their applicable
licenses and reviewed before publication. Original game data and generated
game-specific outputs remain local to the owner.
