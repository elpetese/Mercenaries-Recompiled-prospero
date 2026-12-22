"""Compile a fixed list of existing runtime sources to candidate relocatable objects.
No game-derived inputs, system SDK, executable linker, console I/O or deployment.
"""
import argparse
from pathlib import Path
import struct
import subprocess
import sys

SOURCES = [
    "src/kernel/kernel_path.c",
    "src/kernel/kernel_pool.c",
    "src/kernel/kernel_rtl.c",
    "src/kernel/kernel_file.c",
    "src/kernel/kernel_sync.c",
    "src/kernel/kernel_thread.c",
    "src/audio/dsound_device.c",
    "src/apu/apu_core.c",
    "src/apu/apu_vp.c",
    "src/apu/apu_dsp.c",
    "ports/mercenaries/ps5/src/audio_ps5.c",
    "ports/mercenaries/ps5/src/input_ps5.c",
    "ports/mercenaries/ps5/src/buttons_ps5.c",
    "ports/mercenaries/ps5/src/profile_ini.c",
    "ports/mercenaries/ps5/src/nv2a_ps5_compat.c",
    "ports/mercenaries/ps5/src/video_ps5.c"
]
ROOT_INCLUDES = [
    "src", "src/kernel", "src/apu", "src/nv2a", "src/d3d",
    "src/audio", "src/input", "ports/mercenaries/ps5/compat",
    "ports/mercenaries/ps5/src",
]
def is_object(path):
    data = path.read_bytes()
    return (len(data) >= 64 and data[:6] == b"\x7fELF\x02\x01"
            and struct.unpack_from("<HH", data, 16) == (1, 62)
            and struct.unpack_from("<H", data, 56)[0] == 0)

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--source", type=Path, required=True)
    ap.add_argument("--headers", type=Path, required=True)
    ap.add_argument("--output", type=Path, required=True)
    args = ap.parse_args()
    source = args.source.resolve()
    headers = args.headers.resolve()
    output = args.output.resolve()
    output.mkdir(parents=True, exist_ok=True)
    resource = subprocess.check_output(["clang-18", "-print-resource-dir"], text=True).strip()
    triple = subprocess.check_output(["clang-18", "--target=x86_64-sie-ps5", "-print-target-triple"], text=True).strip()
    if triple != "x86_64-sie-ps5":
        raise SystemExit("Unexpected target")
    flags = ["clang-18", "--target=x86_64-sie-ps5", "-std=c11", "-nostdinc",
             "-isystem", str(Path(resource) / "include"),
             "-isystem", str(headers), "-DRESOT_PS5=1", "-DMERCENARIES_PS5=1",
             "-DRESOT_RUNTIME_RETAIL=1", "-Wall", "-Wextra"]
    for inc in ROOT_INCLUDES:
        flags.extend(["-I", str(source / inc)])
    good = []
    failed = []
    for rel in SOURCES:
        target = output / (rel.replace("/", "_")[:-2] + ".o")
        print("COMPILING", rel, flush=True)
        proc = subprocess.run(flags + ["-c", str(source / rel), "-o", str(target)],
                              cwd=source, text=True, capture_output=True)
        if proc.returncode or not target.is_file() or not is_object(target):
            print(proc.stdout + proc.stderr, end="", flush=True)
            print("FAILED", rel, flush=True)
            failed.append(rel)
        else:
            print("VERIFIED", rel, target.stat().st_size, "bytes", flush=True)
            good.append(target)
    print(f"RESULT {len(good)}/{len(SOURCES)} verified candidate target objects", flush=True)
    for rel in failed:
        print("UNRESOLVED", rel, flush=True)
    if failed:
        return 1
    archive = output / "libmerc_runtime_batch.a"
    subprocess.run(["ar", "rcs", str(archive)] + [str(p) for p in good], check=True)
    print("Static archive created; no SDK ABI or executable link validated.")
    return 0
if __name__ == "__main__":
    sys.exit(main())
