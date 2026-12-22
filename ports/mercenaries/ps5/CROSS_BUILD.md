# PS5 cross-target build checkpoint

The public cloud workflow `ps5-cross-target.yml` tests Clang 18 C and C++ with
the exact target triple specified in the recovered CMake recipe:
`x86_64-sie-ps5`. It also compiles the existing portable host font source.
It intentionally produces **relocatable** ELF objects only, with no executable,
linker invocation, game image, private SDK copy, device access, or artifact
execution. ELF format is checked independently. A passing compiler probe
does not establish console ABI or application compatibility.

The previous console build used a local toolchain and dependency installation.
Before a genuine supported PS5 application build, supply an authorized
development SDK/sysroot and the corresponding target libraries through the
existing CMake cache variables:

- `PS5_PAYLOAD_SDK`: installed target development SDK.
- `MERCENARIES_PS5_SYSROOT`: target sysroot with required libraries.
- `MERCENARIES_PS5_DEPS_ROOT`: authorized dependency builds.
- Target SDL3, glslang and SPIRV-Tools archives and native shader inputs.

Keep retail files and generated game-specific code on the owner's storage.
The public CI has no access to proprietary SDKs, game inputs, console shells
or signing credentials. Validate a separate ordinary homebrew/development
application in an authorized target environment before attempting integration.
