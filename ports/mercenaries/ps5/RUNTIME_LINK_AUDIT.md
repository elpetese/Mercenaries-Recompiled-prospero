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
