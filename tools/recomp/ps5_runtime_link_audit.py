"""Audit candidate relocatable runtime objects. Never produce an executable."""
import argparse
from pathlib import Path
import struct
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

def main():
    ap=argparse.ArgumentParser()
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
    print("Symbol report created inside runner only; unresolved imports are expected.")
    print("No native executable or target SDK ABI validated.")
if __name__=="__main__":
    main()
