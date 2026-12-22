"""Stage console-independent CMake recipes without copying game code or data."""
from pathlib import Path
import argparse

FILES = (
    "CMakeLists.txt",
    "cmake/ps5.cmake",
    "cmake/sdl-native-toolchain.cmake",
    "cmake/sdl-native-project.cmake",
    "render/CMakeLists.txt",
)
LEGACY_DEPS = "/mnt/ext1/ps5build"
LEGACY_SOURCE = LEGACY_DEPS + "/mercenaries-recompiled/source"
LEGACY_SYSROOT = LEGACY_DEPS + "/sysroot"

def add_cache(text, name, description, propagate=False):
    statement = 'set(' + name + ' "$ENV{' + name + '}" CACHE PATH "' + description + '")\n'
    if "set(" + name + " " not in text:
        lines = text.splitlines(keepends=True)
        pos = 1 if lines and lines[0].lstrip().startswith("cmake_minimum_required(") else 0
        lines.insert(pos, statement)
        text = "".join(lines)
    if propagate:
        line = "list(APPEND CMAKE_TRY_COMPILE_PLATFORM_VARIABLES " + name + ")\n"
        if line not in text:
            text = line + text
    return text

def relocate(relative, text):
    if relative not in FILES:
        raise ValueError("unsupported recipe: " + relative)
    if relative == "cmake/sdl-native-toolchain.cmake":
        text = text.replace(LEGACY_SOURCE + "/ports/mercenaries/ps5/cmake/sdl-native-project.cmake",
                            "${CMAKE_CURRENT_LIST_DIR}/sdl-native-project.cmake")
    if relative == "CMakeLists.txt":
        text = text.replace(LEGACY_SOURCE + "/", "${MERCENARIES_ROOT}/")
        text = text.replace(LEGACY_SYSROOT + "/", "${MERCENARIES_PS5_SYSROOT}/")
    if relative in ("render/CMakeLists.txt", "cmake/sdl-native-toolchain.cmake",
                    "cmake/sdl-native-project.cmake"):
        text = text.replace(LEGACY_DEPS + "/", "${MERCENARIES_PS5_DEPS_ROOT}/")
    if "${MERCENARIES_PS5_SYSROOT}" in text:
        text = add_cache(text, "MERCENARIES_PS5_SYSROOT", "User-supplied PS5 target sysroot")
    if "${MERCENARIES_PS5_DEPS_ROOT}" in text:
        text = add_cache(text, "MERCENARIES_PS5_DEPS_ROOT", "User-supplied PS5 build dependencies",
                         relative == "cmake/sdl-native-toolchain.cmake")
    for prefix in ("/mnt/ext1/", "/mnt/usb0/", "/data/local/"):
        if prefix in text:
            raise ValueError(relative + ": unmapped console-local path " + prefix)
    return text

def stage(source, output):
    source, output = Path(source).resolve(), Path(output).resolve()
    if not source.is_dir() or source == output or source in output.parents:
        raise ValueError("use a separate output directory outside the source tree")
    if output.exists():
        raise FileExistsError(str(output))
    recipes = {}
    for relative in FILES:
        path = source / relative
        if not path.is_file() or path.is_symlink():
            raise FileNotFoundError(str(path))
        recipes[relative] = relocate(relative, path.read_text(encoding="utf-8"))
    output.mkdir(parents=True, exist_ok=False)
    for relative, text in recipes.items():
        target = output / relative
        target.parent.mkdir(parents=True, exist_ok=True)
        target.write_text(text, encoding="utf-8")
    return tuple(recipes)

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--source", type=Path, required=True)
    parser.add_argument("--output", type=Path, required=True)
    args = parser.parse_args()
    for name in stage(args.source, args.output):
        print("Staged:", name)
    print("Recipes only; no game data, generated code, or SDK files copied.")

if __name__ == "__main__":
    main()
