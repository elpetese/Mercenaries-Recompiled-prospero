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

## Local host integration recovery

The console's PS5 NOTICE identifies the same rePOP-ps5 upstream and states
that new Mercenaries integration is covered by the parent repository license
(MIT). These existing text-only host integration sources were recovered from
the owner's local source tree with headers preserved and verified blob hashes:

- `src/runtime_compat_ps5.c` (`a173765dbdf3b966422241f72e5d2f3cad82da93`)
- `src/graphics_ps5.c` (`711c73dc485e7aa49590a2cbefaf24cf5a4a2a1e`)
- `src/profile_ini.c` (`f094385bbe9f45f0c488c63350411643e9d3e30f`)
- `src/preview_log_ps5.c` (`eaa53500b3aa936b00822a39faf3b41163d3227f`)
- `src/nv2a_ps5_compat.c` (`a78d556f15db4a9d0b7543d76ddfa6f139bad4ee`)
- `src/merc_optional_ps5.c` (`696feddd112768f7713a33aaa55d4ff924fbca0c`)
- `compat/windows.h` (`c12539e63f60248e2b7f48d5dbbe0001e0560f1d`)
- `src/mmio_ps5.c` (`2ceb5bf6c4f367182c4533de54a8e0778bd01ed1`)

These are compatibility and presentation sources, including optional desktop
UI and diagnostics stubs, not evidence of complete graphics or runtime support.
The modified XboxRecomp pushbuffer executor has now been reviewed against the
pinned upstream and restored; all transitive build dependencies still need validation. No game assets or lifted
game code are included.

## NV2A pushbuffer executor

The existing `vendor/xboxrecomp/src/kernel/nv2a_pb_exec.c` was recovered from
the owner’s source tree; blob `aa0a48b503abe8d3798391d8859f1109752cb773`.
It differs from the pinned upstream blob `03a15e2d6d3d5b7b61e24dffc8afe739370ad0b2`
by PS5-compatible includes, conditionals, presentation integration and related
source adjustments. The upstream MIT license and NOTICE are retained. Initial
source inventory is complete; the workflow now checks additional direct
host/vendor dependencies separately. This is not a successful native build.

## Additional direct CMake inputs

The next 23 source files were recovered from the pinned upstream or the owner’s existing PS5 host integration. Blob hashes match the console files after line-ending normalization. Source provenance:

- `src/memory_layout_ps5.c` — `1e9b3475f93047e1589b02f726eebe2573df9a08` (reviewed adaptation of `port/third_party/xboxrecomp/src/kernel/xbox_memory_layout.c`)
- `src/guest_event_ps5.c` — `eb2f150b3aeefbc499e87ca0acd4d8210ef814f4` (reviewed local PS5 host integration)
- `src/ps5_vulkan_compat.c` — `0ccb2126bb6046ca261467df247026703d093a52` (reviewed local PS5 host integration)
- `render/shader_compiler.h` — `c524f384afd9b721745d4cd2aa69aab76b709ea0` (exact upstream `port/render/shader_compiler.h`)
- `vendor/xboxrecomp/src/platform/win32_compat.c` — `4988468b82572f27cb8910972cdf1915196c2d34` (exact upstream `port/third_party/xboxrecomp/src/platform/win32_compat.c`)
- `vendor/xboxrecomp/src/platform/win32_compat.h` — `fd025751c7a04488b8fa0aa830e57a72aaae82e8` (reviewed local adaptation of `port/third_party/xboxrecomp/src/platform/win32_compat.h`)
- `vendor/xboxrecomp/src/audio/wma_decoder.c` — `016e83ffd8bab4f1f63b11c56f22b861c08a5145` (exact upstream `port/third_party/xboxrecomp/src/audio/wma_decoder.c`)
- `vendor/xboxrecomp/src/kernel/icall_feedback.c` — `8cbecde35b1a401df2f21efd03ad3b0505b6b938` (exact upstream `port/third_party/xboxrecomp/src/kernel/icall_feedback.c`)
- `vendor/xboxrecomp/src/kernel/recomp_trace.c` — `d5c5669dc63c622b3364b2f4e5bf94f1d7786350` (exact upstream `port/third_party/xboxrecomp/src/kernel/recomp_trace.c`)
- `vendor/xboxrecomp/src/kernel/nv2a_pb_scan.c` — `600751d53b0c3a4a796081a8060dbb08d4fe1d9c` (exact upstream `port/third_party/xboxrecomp/src/kernel/nv2a_pb_scan.c`)
- `vendor/xboxrecomp/src/kernel/nv2a_vsh_interp.c` — `dcf419ec0a12545e8ab2f5cee9ad9511a6977aef` (exact upstream `port/third_party/xboxrecomp/src/kernel/nv2a_vsh_interp.c`)
- `vendor/xboxrecomp/src/kernel/nv2a_combiner.c` — `01134467f997eeaeeb0d4bf6708ad55a3ae8a5ec` (exact upstream `port/third_party/xboxrecomp/src/kernel/nv2a_combiner.c`)
- `vendor/xboxrecomp/src/kernel/nv2a_vsh_interp.h` — `5054c5c0040973fef436bd9d9f636cb45f5b4833` (exact upstream `port/third_party/xboxrecomp/src/kernel/nv2a_vsh_interp.h`)
- `vendor/xboxrecomp/src/kernel/nv2a_combiner.h` — `8abfc5fa76198465ef0256c4d64349ea7a432dc8` (exact upstream `port/third_party/xboxrecomp/src/kernel/nv2a_combiner.h`)
- `vendor/xboxrecomp/src/kernel/nv2a_hw_d3d11.inc` — `44341949dbd372b92156b6fd03f1f02e7a0bc722` (exact upstream `port/third_party/xboxrecomp/src/kernel/nv2a_hw_d3d11.inc`)
- `vendor/xboxrecomp/src/kernel/nv2a_pb_payload.inc` — `3c9c83f82c253ca172ad1d25cbe43021db620be7` (exact upstream `port/third_party/xboxrecomp/src/kernel/nv2a_pb_payload.inc`)
- `vendor/xboxrecomp/src/kernel/nv2a_direct.inc` — `57d0e6f52861caebd0238bf7920df38f1b3a2e47` (exact upstream `port/third_party/xboxrecomp/src/kernel/nv2a_direct.inc`)
- `vendor/xboxrecomp/src/kernel/nv2a_direct.h` — `f3a98e919bbc73ab418bab37c601a6173a43f2a4` (exact upstream `port/third_party/xboxrecomp/src/kernel/nv2a_direct.h`)
- `vendor/xboxrecomp/src/usb/ohci.c` — `aded2298785a4ad52703ae2636979b5120ee71ff` (reviewed local adaptation of `port/third_party/xboxrecomp/src/usb/ohci.c`)
- `vendor/xboxrecomp/src/usb/usb_gamepad.c` — `b8b217034d49822b8923dfd98fff3843a7cea8dd` (exact upstream `port/third_party/xboxrecomp/src/usb/usb_gamepad.c`)
- `vendor/xboxrecomp/src/video/video_player.c` — `18d26338c210c9ad2e9bd84649b0eec937b3e147` (exact upstream `port/third_party/xboxrecomp/src/video/video_player.c`)
- `vendor/xboxrecomp/src/video/video_pump.c` — `6fdf22282fd65cb9d5d789bfc329744fc5917a85` (exact upstream `port/third_party/xboxrecomp/src/video/video_pump.c`)
- `vendor/xboxrecomp/src/video/fb_present.c` — `4e919b670bc4547ae318c7a11e38b6e182a728df` (exact upstream `port/third_party/xboxrecomp/src/video/fb_present.c`)

The upstream contributors and LGPL license referenced by XboxRecomp’s notice are retained. The memory layout source is runtime memory and allocation logic, not a lifted game program or embedded retail data. The preflight checks only direct source availability; actual compilation, toolchain and transitive headers remain separate validation stages.
