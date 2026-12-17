# VMProtect Unpacker

VMProtect 3.x unpacker. static LZMA decompression, runtime process dump, IAT reconstruction, VM stub recovery, bytecode lifter. working on the newest VMP version as of december 2026.

## Features

- **Static unpack** — LZMA decompression + offline IAT recovery via Unicorn emulation of the VMP loader, no process launch needed
- **Runtime dump** — launches the target, waits for unpacking to finish, dumps and rebuilds the import table
- **PID attach** — attaches to an already-running process, captures the image and recovers imports
- **VM lifter** — disassembles VMP bytecode handlers into a readable IR, writes a per-handler report
- **Strip VMP** — optional removal of VMP sections from the output binary

## Usage

```
VMProtect.exe [--wait ms] [--decompress-only] [--strip-vmp] <packed> <out>
VMProtect.exe --runtime [--wait ms] [--strip-vmp] <packed> <out>
VMProtect.exe --pid <pid> [--module name] [--strip-vmp] <out>
VMProtect.exe --lift [--vmenter va] [--max-ops n] <in> [outdir]
```

## Examples

```
VMProtect.exe packed.exe unpacked.exe
VMProtect.exe --strip-vmp packed.exe unpacked.exe
VMProtect.exe --decompress-only packed.exe decompressed.exe
VMProtect.exe --runtime packed.exe dumped.exe
VMProtect.exe --pid 1234 dumped.exe
VMProtect.exe --pid 1234 --module Loader.exe dumped.exe
VMProtect.exe --lift virtualized.exe
VMProtect.exe --lift --vmenter 0x140001000 --max-ops 256 virtualized.exe lift-out
```

`--decompress-only` skips IAT recovery. if offline emulation fails for a particular build, the tool suggests `--decompress-only` or `--runtime` as fallbacks.

## Build

1. install [vcpkg](https://github.com/microsoft/vcpkg) and set `VCPKG_ROOT` env var
2. install dependencies:
   ```
   vcpkg install unicorn:x64-windows zydis:x64-windows zycore:x64-windows
   ```
3. open `VMProtect.sln` in Visual Studio 2022+ and build Release x64
4. copy `unicorn.dll`, `Zydis.dll`, `Zycore.dll` from vcpkg installed bin to the output directory

## Repo Layout

```
entry.cxx              — cli entry point
module/
  decompression.cxx    — LZMA static unpack
  decompression2.cxx   — runtime dump + pid attach
  emulator.cxx         — unicorn wrapper
  iat.cxx              — IAT rebuild
  oep.cxx              — OEP detection
  static_iat.cxx       — offline loader emulation
  vmp.cxx              — VM stub analysis
  lifter.cxx           — bytecode lifter
```

## Notes

- stub emulation is disabled by default because it crashes on some newer VMP builds. pointer-based IAT recovery still works and covers most imports.
- `--pid` mode is the most reliable for heavily virtualized targets.
- runtime DLLs (`unicorn.dll`, `Zydis.dll`, `Zycore.dll`) must be next to the exe.
