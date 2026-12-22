"""Audit candidate relocatable runtime objects. Never produce a target executable."""
import argparse
import hashlib
import shutil
import tempfile
from pathlib import Path
import struct
import re
import subprocess
from collections import Counter

def verify_object(path):
    b = path.read_bytes()
    if len(b)<64 or b[:6]!=b"\x7fELF\x02\x01" or struct.unpack_from("<HH",b,16)!=(1,62) or struct.unpack_from("<H",b,56)[0]!=0:
        raise SystemExit(f"Not an ELF64 x86-64 relocatable object: {path.name}")

def group(symbol):
    if symbol.startswith(("xbox_", "Xbox", "XBOX_", "Rtl", "Nt", "Ke", "Ex", "Hal")):
        return "guest runtime"
    if symbol.startswith(("apu_", "dsp_", "dsound_", "nv2a_", "pgraph_", "d3d8_", "resot_", "merc_")):
        return "graphics/audio/host integration"
    if symbol.startswith(("sce", "SDL_")):
        return "target SDK / SDL"
    if symbol.startswith(("pthread_", "sem_", "clock_", "nanosleep", "gettimeofday")):
        return "system threading and time"
    if symbol.startswith(("__","_Unwind")):
        return "compiler and system runtime"
    return "other platform/library interfaces"

# Source-only triage, restricted to existing generic compatibility/provider C
# files. A textual match is not evidence of an ABI-compatible definition.
PROVIDER_PATHS = (
    "src/platform/win32_compat.c",
    "ports/mercenaries/ps5/vendor/xboxrecomp/src/platform/win32_compat.c",
    "src/kernel/kernel_pool.c",
    "src/kernel/kernel_rtl.c",
    "src/kernel/kernel_file.c",
    "src/kernel/kernel_sync.c",
    "src/kernel/kernel_thread.c",
    "src/audio/dsound_device.c",
    "src/apu/apu_core.c",
    "src/apu/apu_vp.c",
    "src/apu/apu_dsp.c",
    "ports/mercenaries/ps5/src/runtime_compat_ps5.c",
    "ports/mercenaries/ps5/src/host_files.c",
    "ports/mercenaries/ps5/src/main_ps5.c",
    "src/kernel/kernel_thunks.c",
    "src/kernel/kernel_bridge.c",
    "ports/mercenaries/ps5/src/graphics_ps5.c",
)
STANDARD_C = set("""
abort abs atoi calloc close cos cosf exit fclose feof fflush fgetc fgets
fopen fprintf fputc fputs fread free fseek ftell fwrite getenv isalpha
isdigit isspace labs log logf malloc memchr memcmp memcpy memmove memset
perror pow powf printf putchar puts qsort rand realloc remove rename
round scanf sin sinf snprintf sprintf sqrt sqrtf srand sscanf strcat
strchr strcmp strcpy strerror strlen strncat strncmp strncpy strrchr
strstr strtol strtoul strtoull tan tanf time tolower toupper vsnprintf
vfprintf vprintf
""".split())

POSIX_MATH = set("""
closedir exp2f ferror fnmatch fstat fstatvfs fsync ftruncate getcwd hypot
log2f lround lseek mkdir open opendir read readdir rmdir setenv stat
strcasecmp strdup strnlen sysconf unlink unsetenv vsprintf write
""".split())
SYSTEM_ABI = set("""
__assert __error __isthreaded __stack_chk_fail __stack_chk_guard __stderrp
__tls_get_addr
""".split())

GRAPHICS_INTERFACES = {
    "nv2a_hw_flush_present", "nv2a_hw_idle_present", "nv2a_hw_readback",
}

def portable_library_probe(output, symbols):
    # Inspect exports of the installed Linux C/math libraries only; there is
    # no target linking, library substitution, or invocation of these APIs.
    selected = {s for s in symbols if s in STANDARD_C or s in POSIX_MATH
                or s.startswith(("pthread_", "sem_", "clock_"))}
    exports = set()
    for lib in ("libc.so.6", "libm.so.6"):
        location = Path(subprocess.check_output(
            ["cc", "-print-file-name=" + lib], text=True).strip())
        if not location.is_absolute() or not location.is_file():
            raise SystemExit(f"Linux library not found: {lib}")
        nm = subprocess.check_output(
            ["llvm-nm-18", "-D", "--defined-only", "--format=posix", str(location)],
            text=True)
        exports.update(line.split()[0].split("@", 1)[0]
                       for line in nm.splitlines() if line.split())
    matches = sorted(selected & exports)
    missing = sorted(selected - exports)
    print(f"LINUX LIBRARY EXPORT CHECK: {len(matches)}/{len(selected)}")
    for name in missing:
        print(f"LINUX LIBRARY EXPORT NOT FOUND: {name}")
    (output / "linux-standard-library-matches.txt").write_text(
        "\n".join(matches) + "\n")
    print("Host export availability does not validate target library or ABI.")

def source_matches(source, symbol):
    # Strip comments; only look for a non-static declaration-like prefix and
    # a function body rather than a call or prototype. Multiline signatures
    # are accepted. Conditional compilation/macros and types are not resolved.
    pattern = (r"(?m)^[ \t]*(?P<prefix>[A-Za-z_][\w \t*]*?)"
               r"[ \t*]+" + re.escape(symbol) +
               r"\s*\([^;{}]*?\)\s*\{")
    for m in re.finditer(pattern, source):
        prefix = m.group("prefix").split()
        if not set(prefix) & {"static", "return", "if", "while", "switch", "for", "else"}:
            return True
    return False

def provider_report(root, symbols):
    sources = {}
    for name in PROVIDER_PATHS:
        path = root / name
        if not path.is_file():
            print(f"PROVIDER SOURCE ABSENT: {name}")
            continue
        raw = path.read_text(encoding="utf-8", errors="replace")
        sources[name] = re.sub(r"/\*.*?\*/|//[^\n]*", "", raw, flags=re.S)
    counts = Counter()
    lines = []
    for symbol in symbols:
        hits = [name for name, source in sources.items() if source_matches(source, symbol)]
        if hits:
            status = "source-candidate"
            detail = ", ".join(hits)
        elif symbol in STANDARD_C:
            status = "standard-C-candidate"
            detail = "C library; target ABI not verified"
        elif symbol in POSIX_MATH:
            status = "POSIX-math-candidate"
            detail = "portable OS/C/math API; target ABI not verified"
        elif symbol in SYSTEM_ABI:
            status = "system-ABI-candidate"
            detail = "compiler or system internals; verified target runtime required"
        elif symbol.startswith(("pthread_", "sem_", "clock_")):
            status = "thread-time-library-candidate"
            detail = "portable threading/time API; target ABI not verified"
        elif symbol.startswith(("sce", "SDL_")):
            status = "external-platform-candidate"
            detail = "platform library; target ABI not verified"
        elif symbol in GRAPHICS_INTERFACES:
            status = "graphics-interface-unresolved"
            detail = "no function body located in reviewed sources; separate authorized renderer review required"
        else:
            status = "unclassified"
            detail = "requires manual dependency review"
        counts[status] += 1
        line = f"{symbol}: {status} | {detail}"
        lines.append(line)
        print(f"IMPORT PROVIDER {line}")
    for status, count in sorted(counts.items()):
        print(f"PROVIDER SUMMARY {status}: {count}")
    return lines

def host_provider_probe(root, output, symbols):
    # Compile the existing generic Linux compatibility layer independently.
    # RESOT_PS5 enables the root header's lock typedefs; this is deliberately
    # a Linux-host object, not an SDK build or a target-linked provider.
    host_source = root / "src/platform/win32_compat.c"
    host_object = output / "linux-win32-provider.o"
    cmd = ["clang-18", "-std=c11", "-DRESOT_PS5=1", "-Wall", "-Wextra",
           "-c", str(host_source), "-o", str(host_object)]
    result = subprocess.run(cmd, capture_output=True, text=True)
    if result.returncode:
        print("HOST PROVIDER BLOCKED: compiler rejected Linux compatibility layer")
        print(result.stderr)
    else:
        verify_object(host_object)
        nm = subprocess.check_output(
            ["llvm-nm-18", "--extern-only", "--defined-only", "--format=posix",
             str(host_object)], text=True)
        defined = {line.split()[0] for line in nm.splitlines()
                   if len(line.split()) >= 2 and line.split()[1] in {"T", "W"}}
        matches = sorted(set(symbols) & defined)
        print(f"HOST PROVIDER VERIFIED FUNCTIONS: {len(defined)}")
        print(f"HOST PROVIDER IMPORT INTERSECTION: {len(matches)}")
        for name in matches:
            print(f"HOST PROVIDER MATCH {name}")
        (output / "linux-provider-matches.txt").write_text(
            "\n".join(matches) + "\n", encoding="utf-8")
    vendor_header = root / "ports/mercenaries/ps5/vendor/xboxrecomp/src/platform/xbox_winnt.h"
    if not vendor_header.is_file():
        print("VENDOR PROVIDER BLOCKED: own xbox_winnt.h absent; no fallback header substituted")
    else:
        print("VENDOR PROVIDER HEADER PRESENT: separate ABI review still required")
    print("Linux object was not linked with target objects or executed.")

def vendor_host_probe(root, output, symbols):
    """Isolated Linux-only check using a pinned reference and existing type."""
    reference = root / "tools/recomp/reference/xbox_winnt.h"
    reference_bytes = reference.read_bytes()
    blob = hashlib.sha1(f"blob {len(reference_bytes)}\0".encode() + reference_bytes).hexdigest()
    if blob != "4e9fb36b5630d45e79b9c1303b9c1a1cd06df0d7":
        raise SystemExit("Unexpected reference header contents")
    compat = (root / "ports/mercenaries/ps5/compat/windows.h").read_text()
    declarations = [line for line in compat.splitlines()
                    if line.startswith("typedef struct ") and line.endswith("} RAWINPUTDEVICE;")]
    if len(declarations) != 1:
        raise SystemExit("Expected one existing RAWINPUTDEVICE declaration")
    vendor = root / "ports/mercenaries/ps5/vendor/xboxrecomp/src/platform"
    raw = reference_bytes.decode("utf-8")
    marker = '#include "win32_compat.h"'
    if raw.count(marker) != 1:
        raise SystemExit("Unexpected reference include structure")
    with tempfile.TemporaryDirectory(prefix="vendor-host-probe-") as temp:
        staging = Path(temp)
        for name in ("win32_compat.c", "win32_compat.h"):
            shutil.copyfile(vendor / name, staging / name)
        (staging / "xbox_winnt.h").write_text(
            raw.replace(marker, declarations[0] + "\n" + marker))
        layout = staging / "layout.c"
        layout.write_text(
            '#include "xbox_winnt.h"\n#include <stddef.h>\n'
            '_Static_assert(sizeof(RAWINPUTDEVICE)==16, "size");\n'
            '_Static_assert(offsetof(RAWINPUTDEVICE,dwFlags)==4, "flags offset");\n'
            '_Static_assert(offsetof(RAWINPUTDEVICE,hwndTarget)==8, "window offset");\n')
        subprocess.run(["clang-18", "-std=c11", "-fsyntax-only", str(layout)], check=True)
        print("VENDOR HOST STRUCT CHECK: size=16 flags offset=4 window offset=8")
        obj = staging / "vendor-linux.o"
        subprocess.run(["clang-18", "-std=c11", "-Wall", "-Wextra", "-ffunction-sections",
                        "-fdata-sections", "-pthread", "-c",
                        str(staging / "win32_compat.c"), "-o", str(obj)], check=True)
        verify_object(obj)
        nm = subprocess.check_output(
            ["llvm-nm-18", "--extern-only", "--defined-only", "--format=posix", str(obj)],
            text=True)
        defined = {line.split()[0] for line in nm.splitlines()
                   if len(line.split()) >= 2 and line.split()[1] in {"T", "W"}}
        matches = sorted(set(symbols) & defined)
        print(f"VENDOR HOST VERIFIED FUNCTIONS: {len(defined)}")
        print(f"VENDOR HOST IMPORT INTERSECTION: {len(matches)}")
        (output / "vendor-linux-provider-matches.txt").write_text(
            "\n".join(matches) + "\n")
        test = staging / "host_sync_smoke.c"
        shutil.copyfile(root / "tools/recomp/host_sync_smoke.c", test)
        executable = staging / "synthetic-linux-host-smoke"
        subprocess.run(["clang-18", "-std=c11", "-Wall", "-Wextra", "-pthread",
                        "-Wl,--gc-sections", str(test), str(obj), "-lm",
                        "-o", str(executable)], check=True)
        subprocess.run([str(executable)], check=True, timeout=15)
    print("Temporary reference not installed in active sources; only synthetic Linux-host tests executed.")

def main():
    ap=argparse.ArgumentParser()
    ap.add_argument("--source", type=Path, required=True)
    ap.add_argument("--objects", type=Path, required=True)
    ap.add_argument("--output", type=Path, required=True)
    args=ap.parse_args()
    objects=sorted(args.objects.glob("*.o"))
    if len(objects)!=25:
        raise SystemExit(f"Expected 25 input objects, found {len(objects)}")
    for p in objects:
        verify_object(p)
    out=args.output.resolve()
    out.parent.mkdir(parents=True,exist_ok=True)
    if out.parent==args.objects.resolve():
        raise SystemExit("Combined object must not share input directory")
    # A strict relocatable link diagnoses conflicting definitions while preserving
    # undefined imports for later SDK/link validation. No entry point or loader.
    subprocess.run(["ld.lld-18","-r","-o",str(out),*[str(p.resolve()) for p in objects]],check=True)
    verify_object(out)
    undefined=subprocess.check_output(["llvm-nm-18","--undefined-only","--format=posix",str(out)],text=True)
    symbols=sorted({line.split()[0] for line in undefined.splitlines() if line.strip()})
    print(f"STRICT RELOCATABLE LINK PASSED: {len(objects)} objects, {out.stat().st_size} bytes")
    print(f"UNRESOLVED UNIQUE SYMBOLS: {len(symbols)}")
    counts=Counter(group(s) for s in symbols)
    for name,count in sorted(counts.items()):
        print(f"IMPORT GROUP {name}: {count}")
    report=out.parent/"unresolved-symbols.txt"
    report.write_text("\n".join(symbols)+"\n",encoding="utf-8")
    providers=provider_report(args.source.resolve(), symbols)
    (out.parent/"provider-candidates.txt").write_text("\n".join(providers)+"\n",encoding="utf-8")
    print("Source matches are heuristic candidates only; no providers were newly linked.")
    portable_library_probe(out.parent, symbols)
    host_provider_probe(args.source.resolve(), out.parent, symbols)
    vendor_host_probe(args.source.resolve(), out.parent, symbols)
    print("No native executable or target SDK ABI validated.")
if __name__=="__main__":
    main()
