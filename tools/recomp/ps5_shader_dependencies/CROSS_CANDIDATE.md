# Shader archive cross-build candidate

The independent cross-build workflow uses the pinned public BSD C header source
and the Ubuntu-packaged LLVM 18 libc++ headers for a compile-only experiment.
It does not build or run SDK utilities, loaders, stubs or console software.
The native C++ ABI configuration in the owner's authorized SDK may differ:
even successful archives are **not approved for linking or deployment** until
rebuilt or validated against that exact SDK's headers and libraries.

The Linux dependency workflow remains the executable shader correctness test.
The cross-build targets are static archives only; the CMake project suppresses
the executable smoke test when cross-compiling. No archives or game inputs
are published by either workflow. The exact production SDK is a separate
authorized build input, not supplied to a public runner.

The translator is now compiled into `libmerc_shader_translation.a` as part
of the same static-only candidate build. A host test links this library and
validates only synthetic shader inputs. The cross build checks archive format
and the compiler target, not the final application link. It has no PS5 network
connection, no install step, and no executable launch or artifact deployment.
