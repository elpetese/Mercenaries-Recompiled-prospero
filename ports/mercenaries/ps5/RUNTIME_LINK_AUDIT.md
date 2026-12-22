# Combined runtime link audit
The 25 previously validated, existing generic runtime/host C sources are
recompiled from the exact reviewed repository revision with consistent target
flags, using public C headers only. The audit uses a relocatable link and
rejects conflicting definitions. The output is an ELF64 ET_REL object, not an
application or console-installable file. No game-specific generated code,
proprietary SDK, runtime signing, device access or artifact transfer is involved.

Undefined symbols are grouped in the workflow output. They are expected:
the actual authorized SDK, remaining source modules, target libraries and
full application link are still separate gates. A green audit means only
that these selected objects can be combined without duplicate-symbol
conflicts. It does not mean the full port is ready.

## Provider triage
The audit now prints each unresolved symbol and searches an explicit list of
existing generic C compatibility sources for apparent non-static function
bodies. It also labels likely standard-C and external-library dependencies.
These are source-level candidates, not verified definitions: preprocessing,
type signatures, symbol visibility, and ABI compatibility require separate
checks. No runtime behavior or target deployment is changed.

## Independent Linux provider probe
The root generic Win32/POSIX implementation is compiled to a Linux-host
relocatable object, with its root header lock typedefs enabled. Its global
function definitions are intersected with the target import list; the host
object is never linked into the target batch. The vendor implementation has
its own header dependency and is not compiled using a substitute. A match
proves symbol availability in the host object only, not the target ABI or
runtime correctness.

## Reference header provenance and host layout check

The original generic type header was located in public upstream
`bystritskiy/rePOP-ps5` at revision
`29807321d10626b7f4572730fc701a9f00733370`, path
`port/third_party/xboxrecomp/src/platform/xbox_winnt.h`, blob
`4e9fb36b5630d45e79b9c1303b9c1a1cd06df0d7`. The upstream MIT license
matches the existing vendor license byte-for-byte. The paired upstream
`win32_compat.h` is blob `9ea235c7ff8a5c70ccf1d522879756cc8040f3c9`.

A local x86-64 Linux C compiler produced two independent, non-executed
relocatable layout-probe objects: one from the current root header pair and
one from the exact upstream pair, with root lock declarations enabled.
The six recorded fields matched:

| Layout property | Root | Upstream reference |
| --- | ---: | ---: |
| CRITICAL_SECTION size | 80 | 80 |
| CRITICAL_SECTION alignment | 8 | 8 |
| LockSemaphore offset | 24 | 24 |
| RecursionCount offset | 12 | 12 |
| CONDITION_VARIABLE size | 8 | 8 |
| SRWLOCK size | 8 | 8 |

Sizes and offsets are bytes. Offsets were encoded as offset+1 in probe
symbol sizes and decoded in the table. These are host measurements only,
not target ABI validation. Substituting the upstream type header into a
temporary copy of the existing local vendor implementation failed a
Linux syntax-only check: the local vendor compatibility header declares
RegisterRawInputDevices using RAWINPUTDEVICE, which the pinned reference
does not define. Therefore the upstream header is not installed into the
active source tree. No placeholder type, implementation change, target
link, executable, or device access was attempted. The next prerequisite
is a matching licensed header revision or a separately reviewed generic
host API compatibility change.

## Existing RAWINPUTDEVICE type: isolated provider check
The local PS5 compatibility header already provides the missing type. The
new audit retains an exact, licensed upstream reference under the tools
folder, verifies its Git blob hash, and stages it with only that existing
declaration and the existing vendor compatibility sources in a temporary
Linux-host directory. Static layout assertions check size 16, flags offset
4, and window offset 8 (bytes, x86-64 host). The probe compiles to an object
and counts exported function definitions intersecting the prior imports.
Local validation found 141 exported definitions and all 62 source-candidate
imports, including two exclusive SRW-lock functions absent from the root
host object. No header is installed into the active runtime, and no target
ABI or execution is validated. The temporary source/object is discarded.

## Synthetic Linux-host runtime checks
A bounded 15-second synthetic executable is built only in the GitHub Linux
runner's temporary directory from the independent provider and a small C
harness. With no game assets or console access, it checks recursive critical
sections, exclusive/shared SRW locking (four threads, 10,000 increments),
manual/auto-reset events, normal semaphore wait/release, heap zero-init/free,
and once initialization. The temporary executable is removed and not
published. A passing test does not establish console ABI, runtime integration,
performance, or readiness to launch a game. The existing target object batch
remains relocatable only.

## Portable-library and ABI inventory
The previous 44 unclassified imports split into 29 C/POSIX/math functions,
7 compiler or system ABI internals, and 8 unresolved integration names.
The existing 37 standard-C and 5 threading candidates together with the
29 newly classified names form a 71-symbol portable-library set. The
runner inspects Linux libc.so.6 and libm.so.6 dynamic exports and compares
exact symbol names (without ELF version suffixes). This is a host export
inventory only: no target libraries are substituted or linked. The
remaining 26 platform-library imports and 7 ABI internals require their
appropriate authorized target runtime; the 8 integration names require
source and interface review. All 174 remain unresolved by the target
relocatable link.

## Remaining source-interface inventory
The provider audit now reviews three additional existing generic host/runtime
source paths plus the graphics interface consumer. Five of the eight previous
unclassified imports have apparent source definitions: two application
lifecycle interfaces in `main_ps5.c`, two existing runtime interfaces in
`kernel_bridge.c`, and the logging entry in `kernel_thunks.c`. This is only
source evidence; none of these files was newly compiled or linked. The other
three graphics-interface imports are declared by the consumer but no body was
found among the reviewed sources. No replacement, stub, hardware routine, or
execution was added. Review is limited to an authorized renderer and target
SDK. The 133 host-verified matches are unchanged, and all 174 target imports
remain unresolved.
