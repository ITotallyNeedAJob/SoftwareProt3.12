# VMProtect 3.12

VMProtect 3.12.0.2903, taken apart and rebuilt as readable C++.

Talk here: https://discord.gg/YGrA7583M

## Where it's at

Built from the 3.12.0.2903 demo. Same reconstruction approach as the 3.11 tree, updated for the new build. This repo is the source minus the test suite (the tests and their multi-megabyte fixtures live in the sealed zip).

- **Unpacker** — 3.12 dropped the XOR layer: the payload is plain raw LZMA1 (lc=3, lp=0, pb=2, dict=16 MiB), decoded straight into the zero-raw sections, then relocations. 12/12 sections covered, byte-exact on the reproducible ones.
- **VM engine** — the threaded dispatch is x64 addend stubs now: 7,114 stubs (`add r64, imm32 ; jmp r64` and `add rax, imm32 ; jmp rax`), `target = call_site + 5 + imm`, 1,076 resolved statically, 1,366 observed live, 1,224 handler semantics (454 proven, 22 provisional, 748 unknown). No 256-entry table anywhere in the protector itself.
- **Bytecode** — 3.12 packet format decoded: two 4-byte encodings with rolling key, 1/2/4/8-byte inline operands, 728/728 trace packets validated.
- **Output artifacts** — protected files still use the classic table dispatch: 2 × 256-entry tables, 256/256 opcode lengths, 1,696-instruction static heads, 265,787 trace instructions decoded.
- **GUI** — the real Qt 5.6.0 app: 72 classes (all original class names, signals, slots), 285 messages (+Dark/Light/Theme), 127 PNG icons, dark/light qss, 101 decompiled-body-derived methods, real project load/save through vmpcfg, compile wired to the pe_protect pipeline, and a real editor.
- **SDK** — the 28 API signatures plus the 3.12 bindings: Go, Rust, VB6, Pascal, ASM.

## What we didn't get

The vendor's original source — impossible from binaries. 748 of 1,224 handler semantics stay unknown, the x86 output-VM handler semantics are not lifted (0/1,696 resolved — reported honestly), and 3.12 demo disables some features. All boundaries are named in code, none invented.

## Build

CMake, GNU g++ (not the clang on PATH), C++17, strict:

    cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_CXX_COMPILER=g++
    cmake --build build --parallel 8

Targets: `vmp312` static lib, `deobfuscate` / `deobfuscate312`, `vmpcon`, `gui_harness`, `vmp_gui_full`, `vmp_gui_shell`, addon tools.

Qt 5.6 GUI (needs a Qt 5.6 msvc kit + nmake):

    VMProtectQt\build_qt_gui.cmd <path-to-qmake.exe> [build-dir]

Full write-up of the reverse engineering, including the dead ends, is in `DEVICE_DEOBFUSCATION_GUIDE.txt`. Read that first.
