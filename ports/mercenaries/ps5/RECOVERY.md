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

## Exact upstream recovery

The following files match the console copy (Git blob SHA-1 after CRLF normalization)
and the corresponding MIT-licensed source at `bystritskiy/rePOP-ps5`, commit
`29807321d10626b7f4572730fc701a9f00733370`:

- `src/memory_ps5.c` ← `port/ps5/src/memory_ps5.c` (`5ae69d2f69619048ff55cd70fea073d4aa06372b`)
- `src/font_ps5.c` ← `port/ps5/src/font_ps5.c` (`b0d750211d751071a3d96ce3a206aeb8cc87357f`)
- `src/sha256.c` ← `port/android/src/sha256.c` (`c404ccd8a105f54bda821983f81667bae7977096`)
- `src/sha256.h` ← `port/android/src/sha256.h` (`4d9647fb500c2d50ee2d6eddd1977054fc4d19f5`)
- `src/host_files.c` ← `port/android/src/host_files.c` (`8b04d929055660cb6ccf1edd545c35acaa23dc65`)
- `src/host_files.h` ← `port/android/src/host_files.h` (`76fd228a3551d5eab91c7a8801040eb0bc36765f`)
- `render/shader_compiler.cpp` ← `port/render/shader_compiler.cpp` (`fa7f4872b1b05e5a76c2a552a0ac332dffb521c6`)
- `vendor/xboxrecomp/NOTICE` ← `port/third_party/xboxrecomp/NOTICE` (`f2a4948fa136073d247dcb30c750791d434001f5`)

The original XboxRecomp license and notice are retained; this does not import
its implementation or any retail game or generated game assets. Upstream's
PS5 notice documents the separate GPL-3.0-or-later dependencies. Runtime,
compatibility and vendor files that differ from upstream still require review.
