# dbadv-decomp

![C-Equivalent](https://img.shields.io/badge/C--equivalent-100%25-brightgreen?style=flat-square)
![Byte-Matched](https://img.shields.io/badge/byte--matched-4.95%25%20(168%2F3396)-blue?style=flat-square)
![Named Symbols](https://img.shields.io/badge/named%20symbols-8-purple?style=flat-square)
![ROM Rebuild](https://img.shields.io/badge/ROM%20rebuild-byte--identical-brightgreen?style=flat-square)

Matching decompilation of `Dragon Ball - Advanced Adventure (USA)`
(16 MiB, title `DRAGONBALLAA`, game code `BDVE`, revision 0).

The cartridge builds **byte for byte** from this tree. The original compiler is
**`agbcc` (GCC 2.9-arm-000512)**, identified by nine exact library matches
(`make setup` reproduces them); `wibo` is not needed for this game.

## Status

![Decompilation Progress](docs/progress.svg)

- **100% C-equivalent**: all 4,437 of the Thumb and ARM functions the
  lifter discovers have C that is verified equivalent, either by
  differential testing with full branch coverage (`make lift`) or by a byte
  match. This is behavioral equivalence on the tested inputs, under the
  assumptions in the evidence page, and not a proof for every input. The run
  replayed saved passing cases, which are not all in the repository, so a
  run from a fresh clone can verify fewer. See
  [`docs/evidence.md`](docs/evidence.md#lifting-results).
- **168 byte-matched C functions (106,936 bytes) out of 3,396 validated
  function starts (4.95%)**. `make check` compiles every function registered
  in `config/functions.json`; `make progress` takes its denominator from the
  ARMv4T census in `config/census.json`.
- **17 library members** (libc, libgcc, newlib libm helpers) are matched
  relocation-aware in `config/library.json`.
- **8 named functions** are listed in [`docs/symbols.md`](docs/symbols.md);
  the rest keep their `func_XXXXXXXX` names until their roles are known.

Selected matches include the following functions.

| function | address | size | source |
|----------|---------|------|--------|
| `func_080B6B0C` (versus-mode hit resolution) | `0x080B6B0C` | 7,202 B | `src/game/func_080B6B0C.c` |
| `func_08005D08` (tile map collision) | `0x08005D08` | 4,808 B | `src/game/func_08005D08.c` |
| `func_080C24C0` | `0x080C24C0` | 3,104 B | `src/game/func_080C24C0.c` |
| `func_0810A074` (m4a `m4a_1.s`) | `0x0810A074` | 3,100 B | `src/m4a/func_0810A074.c` |
| `func_080C18C8` | `0x080C18C8` | 3,064 B | `src/game/func_080C18C8.c` |
| `func_080C30E0` | `0x080C30E0` | 2,888 B | `src/game/func_080C30E0.c` |
| `func_0810DDCC` (background copy queue) | `0x0810DDCC` | 2,868 B | `src/game/func_0810DDCC.c` |
| `func_08014A6C` (player update) | `0x08014A6C` | 2,392 B | `src/game/func_08014A6C.c` |
| `func_080A96B0` | `0x080A96B0` | 2,364 B | `src/game/func_080A96B0.c` |
| `func_0810B8EC` (m4a `CgbSound`) | `0x0810B8EC` | 1,098 B | `src/game/func_0810B8EC.c` |
| `func_08115EC0` (newlib `__ieee754_powf`) | `0x08115EC0` | 2,002 B | `src/libm/func_08115EC0.c` |
| `func_08115AD4` (newlib `powf`) | `0x08115AD4` | 1,004 B | `src/libm/func_08115AD4.c` |
| `func_080C4594` | `0x080C4594` | 964 B | `src/game/func_080C4594.c` |
| `func_080FA8EC` | `0x080FA8EC` | 868 B | `src/game/func_080FA8EC.c` |
| `init_video_memory` | `0x080014D0` | 92 B | `src/init/init_video_memory.c` |
| `thumb_start` | `0x0810D65C` | 18 B | `src/init/thumb_start.c` |

`make units` splits the whole 16,777,216-byte ROM into 60,084 units.
`make rom-units` links the split and `make rom-c` overlays every compiled C
unit. Both produce a byte-identical ROM.

Two units are hand-written assembly, kept as file-scope `asm()` blocks because
they cannot be C: the m4a sound driver's `m4a_1.s` (Thumb and ARM code with
shared epilogues) and the BIOS-call library's `SoftReset`. Everything else is
plain C. See [`docs/evidence.md`](docs/evidence.md) for the compiler evidence
and notes on the reset path, the libraries and the lifting results.

## Commands

```sh
make setup      # identify, survey, match libraries, build the unit map
make units      # rebuild config/units.json from the current sources
make rom-units  # link the complete split, require byte-identity
make rom-c      # link the split + compiled C units, require byte-identity
make rom        # plain `.incbin` baseline
make check      # recompile every unit in config/functions.json, require bytes
make progress
make census     # count validated Thumb/ARM function starts (needs capstone)
make lift       # lift every function to C and verify it in Unicorn
make permute ADDR=0x08001234 SRC=src/game/func_08001234.c   # search for a byte match
make mass LIST=build/todo.txt                                # permute many functions
```

The toolchain goes in `toolchain/` (`tools/setup_toolchain.sh toolchain`
fetches agbcc and GNU binutils, and creates a virtualenv with Capstone,
Unicorn, Z3 and pycparser for the survey, the lifter and the permuter).

### Lifting and equivalence

`make lift` runs `tools/lift_all.py`. Parallel workers lift every Thumb
function to C (`lift_cfg.py`), with a CPU-state fallback for code ordinary C
cannot express, and lift the ARM reset and interrupt code as whole CPU states.
Each lift is compiled with agbcc and run alongside the original in Unicorn;
return values, RAM, I/O, BIOS calls and call traces must agree. A concolic
input search with Z3 must cover every reachable branch outcome, and Z3 proves
the remaining outcomes unreachable. `verified` is behavioral equivalence on
the tested inputs with full branch coverage, never a byte match.

Pass `LIFT_ARGS='--seed-cases build/lift_all/seed_cases.json'` to replay the
passing cases of a previous run first. `config/equiv_cases.json` holds
fixtures (arguments and initial RAM) for functions whose inputs the search
cannot build. The ROM-specific settings are in `config/compiler.json`
(`lift_scan_end`, `arm_state_entries`, stack-argument widths and step budgets).

### Byte matching

`make check` compiles each unit in `config/functions.json` at its original
address with its callees and globals pinned, and compares the bytes. A unit
can set its own `flags` and `compiler`; the m4a C code needs `old_agbcc`. The
permuter (`tools/matcher/`) starts from any equivalent C, such as a lift,
folds it toward source-like C, rebuilds loops from gotos, and searches
rewrites that keep the meaning until the bytes match. A match counts only when
it links at the original address and every byte is equal.

## Layout

```
baserom.gba             the user-supplied ROM (never committed)
asm/rom.s               plain .incbin baseline
config/compiler.json    agbcc + binutils paths, flags, lifter settings
config/functions.json   byte-matched C units
config/library.json     relocation-aware libc/libgcc/libm matches
config/census.json      validated function-start count (denominator)
config/equiv_cases.json lifter fixtures (arguments and initial RAM)
config/units.json       generated byte-covering unit map (git-ignored)
config/discovered.json  survey output, candidates not truth (git-ignored)
docs/                   evidence, symbols, progress bar
src/game/               game code
src/init/               reset-path Thumb code
src/m4a/                m4a sound driver (hand-written assembly)
src/libm/               newlib libm (built without -mthumb-interwork)
src/syscall/            BIOS-call library (hand-written assembly)
tools/                  build, survey, lifter, verifier and permuter
```

The ROM, `build/` and the toolchain are git-ignored and never committed.
