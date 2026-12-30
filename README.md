# VMProtect 3.12

VMProtect 3.12.0.2903 (x64 demo), taken apart and rebuilt as readable C++17.

Talk here: https://discord.gg/YGrA7583M

## What this is

A source reconstruction built from the 3.12 binaries, not the vendor's original source. The sealed source zip contains this README, the field guide, the full C++ tree, the 124-selftest suite and its fixtures. The git repository carries the same tree plus docs, minus `tests/`; `CMakeLists.txt` guards test targets behind `EXISTS tests/` so both the full tree and the test-less repo configure and build.

- **Unpacker** — 3.12 dropped the XOR layer: zero-raw sections are plain raw LZMA1 (lc=3, lp=0, pb=2, dict=16 MiB, EOS). All 12 zero-raw sections carry EOS-terminated streams: 4/12 are decode-verified byte-exact against embedded streams, 1/12 is relocation-exact, 7/12 retain residual bytes after base relocations, and 4 items remain boundaries (relocation offset table, runtime pointer patch table, stream descriptor table, runtime globals/BSS).
- **VM engine** — the protector is x64 threaded addend stubs: 7,114 stubs (`add r64, imm32 ; jmp r64` and `add rax, imm32 ; jmp rax`), token rule `target = call_site + 5 + imm`, 1,076 resolved statically, 1,366 observed in the captured traces, 1,224 handler semantics (454 proven, 22 provisional, 748 unknown). No 256-entry dispatch table at rest in the protector.
- **Bytecode** — 3.12 packet format decoded: two 4-byte encodings (`d1`/`d2`) with rolling bswap/xor/add key; 728/728 trace packets validated, 727/727 consecutive pairs. The output bytecode walker accepts instruction lengths 1-5, extracts immediates for 1-, 2- and 4-byte operands, and the recovered length histogram is 213/30/8/0/5 (no 8-byte immediate is implemented).
- **Output artifacts and deobfuscator** — protected outputs still use the classic table dispatch: 2 x 256-entry tables, 256/256 recovered opcode lengths, 4 static heads totalling 1,696 instructions, 265,787 trace instructions decoded. The receiver is honest about its limit: the embedded 3.12 semantics match **0 of 512** output-table handler slots, and the default lift emits **1,696 unresolved placeholders** (`VM_UNRESOLVED`). The result is a table/length/head extractor and packet walker, not a working output devirtualizer.
- **GUI** — a real Qt 5.6.0 app project (77 `src/` sources plus 12 shared core/addon sources, and 77 headers listed in `Vmp312Gui.pro`; MainWindow, dialogs, property managers, script editor, project model, compile wiring). 285 messages (including Dark/Light/Theme), 127 PNG icons, `dark.qss` / `light.qss`, real system theme detection (reads `AppsUseLightTheme` from `HKCU\Software\Microsoft\Windows\CurrentVersion\Themes\Personalize` and calls `DwmSetWindowAttribute`, attribute 20 with fallback 19, on window handles). Some Qt classes are thin wrappers; the substance sits in MainWindow, the dialogs, property managers and the 144-check Qt selftest (144 pass / 0 fail). A separate Win32 GUI model covers 72 app QMeta classes (selftest_121).
- **SDK** — 28 API signatures plus the 3.12 bindings: Go, Rust, VB6, Pascal, ASM.

## Provenance and legacy rows

3.12 shares a large codebase with 3.11, so the tree started from the 3.11 reconstruction and was rebuilt and re-verified against the 3.12 binaries. Identifiers and labels are 3.12 throughout (namespaces, guards, types, CMake options, installer expectations).

Some tables were measured on the 3.11 image and are kept verbatim as legacy evidence, with `Legacy` in their names:

- `core/errors.*` and `addons/S47/errors.*` — the recovered status-string catalog (`kLegacyStatusStrings`, etc.) keeps its 3.11 image RVAs and the measured `3.11.0` / `2835` rows; it has not been re-based to 3.12 RVAs.
- `runtime/handlers_all.*`, `helpers_all.*`, `vm_context.hpp` — legacy x86-32 handler bodies and context layout; 3.12 x64 handler bodies were not rebuilt.
- `core/vectors.hpp` — eight real x86 byte runs labelled `real legacy byte run`.
- 3.11-sourced status rows in `runtime/vm_312.cpp` are marked `DerivedLegacy` / `legacy-derived`.
- The legacy byte-identity row in `runtime/vm_312.cpp` is marked `3.12-unresolved`: the comparison dataset is not shipped in this tree and the identity figures were not re-measured here.

Nothing was invented to cover a gap.

## Limits

- 748 of 1,224 handler semantics stay `UNKNOWN`.
- Output handler bodies are not recovered: 0/512 slot matches, 0/1,696 lifted (`VM_UNRESOLVED`).
- The 3.12 VM engine is a validated census/model over stubs, resolved/observed targets and semantics, not an executing x64 VM.
- Unpacker coverage: 4/12 sections byte-exact from embedded streams, 1/12 relocation-exact, 7/12 residual after base relocations, 4 boundary items (relocation offset table, runtime pointer patch table, stream descriptor table, runtime globals/BSS).
- The 3.12 demo disables some features.
- The `msvc/` VS2022 solution (Release|x64) builds with MSBuild; the verified builds are also GNU/CMake and the Qt 5.6 msvc2015_64 GUI build.

## Build

CMake, GNU g++ (not clang), C++17, strict `-Wall -Wextra -Werror -O2`:

    cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_CXX_COMPILER=g++ -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_FLAGS="-Wall -Wextra -Werror -O2"
    cmake --build build --parallel 8

Tests (when `tests/` is present, i.e. in the sealed zip):

    ctest --test-dir build -j 4

Put MinGW's `bin` directory first on `PATH` before running the binaries or ctest; otherwise another `libstdc++-6.dll` (e.g. QEMU's) can win and the tests fail with `0xC0000139` or SEGV.

Targets: `vmp312` static lib, `deobfuscate` / `deobfuscate312`, `vmpcon`, `gui_harness`, `vmp_gui_full`, `vmp_gui_shell`, addon tools, plus the selftests when `tests/` is present.

MSVC solution:

    msbuild msvc\vmprotect312_msvc.sln /p:Configuration=Release /p:Platform=x64 /m

Qt 5.6 GUI (needs a Qt 5.6 msvc2015_64 kit + nmake):

    VMProtectQt\build_qt_gui.cmd <path-to-qmake.exe> [build-dir]

Selftest for the built GUI: set `V312_G04_SELFTEST=1` and `V312_G04_SELFTEST_ONLY=1`, then run `release\Vmp312Gui.exe -platform offscreen`.

The reverse-engineering notes, dead ends and evidence boundaries are in `DEVICE_DEOBFUSCATION_GUIDE.txt`.
