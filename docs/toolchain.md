# Toolchain

`toolchain/` (never committed) needs:

- `cc_mips_40.dll`: `CodeWar(rior)/Bin/Plugins/Compiler/CC_MIPS.DLL` from CodeWarrior for PlayStation Release 4, renamed.
  SHA-256 `566f256b84caa06db953f25a82c09132b395d728bf05aa702d56abdb915de0ac`.
- `mwccwrap.exe`, `PluginLib2.dll`, `PluginLib3.dll`, `ASINTPPC.DLL`: https://github.com/ThirstyWraith/mwccwrap (MIT,
  commit 1c58d68), built with MinGW (`make`) after applying `mwccwrap-version-option.patch`.

The patch matters: mwccwrap recognizes the compiler by a memory address, and when that fails it silently ignores every
option. `build.py` sets `MWCC_MIPS_VERSION=40` for it.

On Linux the build uses Wine. If Wine's server aborts at once, create `/run/user/<uid>`. The Windows path of `build.py`
(no Wine) has not been tested yet.

CodeWarrior's own linker is not used. `tools/link.py` places functions and data, and `build.py` writes the 64-byte
overlay header (`MWo1`, id, load address, code size, data size, bss size, name) and the closing zero word.
