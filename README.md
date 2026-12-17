# VMProtect Unpacker

VMProtect 3.x unpacker. static LZMA decompression, runtime process dump, IAT reconstruction, VM stub recovery, bytecode lifter. working on the newest VMP version as of december 2026.

## Features

- **Static unpack**: LZMA decompression + offline IAT recovery using Unicorn to emulate the VMP loader, doesn't need to launch the process
- **Runtime dump**: launches the target, waits for it to unpack itself, then dumps and rebuilds the import table
- **PID attach**: hooks into a process thats already running, grabs the image and recovers imports
- **VM lifter**: pulls apart VMP bytecode handlers into readable IR, writes a report for each handler
- **Strip VMP**: optionally strips out VMP sections from the final binary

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

`--decompress-only` skips IAT recovery. if offline emulation fails for a particular build, the tool will tell you to use `--decompress-only` or `--runtime` instead.

## Build

1. install [vcpkg](https://github.com/microsoft/vcpkg) and set `VCPKG_ROOT` env var
2. install dependencies:
   ```
   vcpkg install unicorn:x64-windows zydis:x64-windows zycore:x64-windows
   ```
3. open `VMProtect.sln` in Visual Studio 2022+ and build Release x64
4. copy `unicorn.dll`, `Zydis.dll`, `Zycore.dll` from vcpkg installed bin next to the exe

## Repo Layout

```
entry.cxx              cli entry point
module/
  decompression.cxx    LZMA static unpack
  decompression2.cxx   runtime dump + pid attach
  emulator.cxx         unicorn wrapper
  iat.cxx              IAT rebuild
  oep.cxx              OEP detection
  static_iat.cxx       offline loader emulation
  vmp.cxx              VM stub analysis
  lifter.cxx           bytecode lifter
```

## Notes

- i didnt write this from scratch, i just added stuff and fixed a lot of errors to get it working properly
- stub emulation is turned off right now because it crashes on some newer VMP builds. pointer-based IAT recovery still works fine and gets most imports
- `--pid` mode is your best bet for heavily virtualized targets
- runtime DLLs (`unicorn.dll`, `Zydis.dll`, `Zycore.dll`) need to be next to the exe
