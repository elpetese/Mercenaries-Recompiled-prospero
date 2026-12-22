import importlib.util
from pathlib import Path
from tempfile import TemporaryDirectory
import unittest

MODULE = Path(__file__).with_name("ps5_relocate_cmake.py")
spec = importlib.util.spec_from_file_location("relocator", MODULE)
relocator = importlib.util.module_from_spec(spec)
spec.loader.exec_module(relocator)

class RelocationTest(unittest.TestCase):
    def test_top_level_recipe(self):
        text = ('cmake_minimum_required(VERSION 3.24)\n'
                'set(RT "/mnt/ext1/ps5build/mercenaries-recompiled/source/src")\n'
                'set(Z "/mnt/ext1/ps5build/sysroot/lib/libz.a")\n')
        result = relocator.relocate("CMakeLists.txt", text)
        self.assertIn("${MERCENARIES_ROOT}/src", result)
        self.assertIn("${MERCENARIES_PS5_SYSROOT}/lib/libz.a", result)
        self.assertIn("CACHE PATH", result)
        self.assertNotIn("/mnt/ext1/", result)
        self.assertEqual(result, relocator.relocate("CMakeLists.txt", result))

    def test_sdl_toolchain(self):
        text = ('include("/mnt/ext1/ps5build/llvm-native/ps5-llvm-link.cmake")\n'
                'set(CMAKE_PROJECT_INCLUDE "/mnt/ext1/ps5build/mercenaries-recompiled/source/ports/mercenaries/ps5/cmake/sdl-native-project.cmake")\n')
        result = relocator.relocate("cmake/sdl-native-toolchain.cmake", text)
        self.assertIn("${MERCENARIES_PS5_DEPS_ROOT}/llvm-native/ps5-llvm-link.cmake", result)
        self.assertIn("${CMAKE_CURRENT_LIST_DIR}/sdl-native-project.cmake", result)
        self.assertIn("CMAKE_TRY_COMPILE_PLATFORM_VARIABLES", result)
        self.assertEqual(result, relocator.relocate("cmake/sdl-native-toolchain.cmake", result))

    def test_render_recipe(self):
        result = relocator.relocate("render/CMakeLists.txt",
            'set(PREFIX "/mnt/ext1/ps5build/spirv-tools-install")\n')
        self.assertIn("${MERCENARIES_PS5_DEPS_ROOT}/spirv-tools-install", result)

    def test_unknown_paths_fail_closed(self):
        with self.assertRaises(ValueError):
            relocator.relocate("CMakeLists.txt", 'include("/mnt/usb0/unknown.cmake")')
        with self.assertRaises(ValueError):
            relocator.relocate("unapproved.txt", "data")

    def test_stage_is_source_only_and_preserves_original(self):
        with TemporaryDirectory() as base:
            root = Path(base)
            source, output = root / "source", root / "output"
            original = 'set(RT "/mnt/ext1/ps5build/mercenaries-recompiled/source/src")\n'
            for name in relocator.FILES:
                path = source / name
                path.parent.mkdir(parents=True, exist_ok=True)
                path.write_text(original if name == "CMakeLists.txt" else "\n")
            (source / "default.xbe").write_bytes(b"placeholder")
            relocator.stage(source, output)
            self.assertEqual((source / "CMakeLists.txt").read_text(), original)
            self.assertFalse((output / "default.xbe").exists())
            self.assertEqual({str(p.relative_to(output)) for p in output.rglob("*") if p.is_file()},
                             set(relocator.FILES))
            with self.assertRaises(FileExistsError):
                relocator.stage(source, output)

if __name__ == "__main__":
    unittest.main()
