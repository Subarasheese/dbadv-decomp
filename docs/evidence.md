# Evidence

## Cartridge

| Field | Value |
| --- | --- |
| ROM range | `[0x08000000, 0x09000000)` (16 MiB) |
| Header title | `DRAGONBALLAA` |
| Game code | `BDVE` |
| Maker code | `70` |
| Software revision | `0` |
| Header complement | `0x71` |
| CRC32 | `7d7306df` |
| SHA-1 | `1338584d8cfa57402603197e65d2e2ff0184d24f` |
| SHA-256 | `89a13559f76cf708d679c2d4f1d90d97333205e27dae72b47a7200715c57702e` |

The ASCII string `EEPROM_V124` is at `0x08D2B8E0`: the game saves to EEPROM.

## Compiler

`tools/identify_compiler.py` (run by `make setup`) finds nine complete
library members of the `agbcc` toolchain in the ROM, 492 bytes in all:

| member | archive | address | size |
| --- | --- | --- | --- |
| `sf_finite.o` | `libc.a` | `0x081168F0` | 24 |
| `sf_isnan.o` | `libc.a` | `0x08116908` | 20 |
| `sf_copysign.o` | `libc.a` | `0x08116A08` | 20 |
| `_call_via_rX.o` | `libgcc.a` | `0x08116A1C` | 60 |
| `_lshrdi3.o` | `libgcc.a` | `0x081183E0` | 52 |
| `_muldi3.o` | `libgcc.a` | `0x08118414` | 112 |
| `_negdi2.o` | `libgcc.a` | `0x08118484` | 24 |
| `memcpy.o` | `libc.a` | `0x081184A8` | 96 |
| `memset.o` | `libc.a` | `0x08118508` | 84 |

`memcpy`/`memset` are compiler-specific C. With relocations allowed,
`tools/map_libraries.py` matches 17 members (7,272 bytes) into
`config/library.json`, including `_divsi3`, `_modsi3`, `_udivsi3`,
`_umodsi3`, `dp-bit` and `fp-bit`. One short match, `errno.o` at
`0x080A2C68` (12 bytes), is plausible but unconfirmed.

Game code is compiled with `-O2 -mthumb-interwork`. The newlib libm in the
ROM was built without `-mthumb-interwork`: `powf` (`0x08115AD4`) returns with
`pop {r4-r7, pc}` and calls the soft-float helpers directly, so its entry in
`config/functions.json` sets `"flags": ["-O2"]`. The C half of the m4a sound
library came prebuilt from the older compiler: `CgbSound` (`0x0810B8EC`)
matches with `old_agbcc`, set by `"compiler"` in its entry.

## Code range

Game code and libraries end at `0x0811855C` (`lift_scan_end` in
`config/compiler.json`); data follows.

## Reset and initialization

- The ARM branch at `0x08000000` goes to `arm_start` at `0x080000C0`. It
  sets the IRQ stack to `0x03007FA0` and the System stack to `0x03007F00`,
  and writes `irq_dispatch` (`0x080000FC`) to the BIOS IRQ callback slot at
  `0x03007FFC`. The `bx` at `0x080000EC` enters Thumb code at `0x0810D65C`
  (`thumb_start`) through the pointer `0x0810D65D`. Returning to ARM
  resumes at `0x080000F0`, which branches back to `arm_start`.
- `irq_dispatch` intersects the enabled and pending interrupt masks from the
  packed read at `0x04000200`. Pending bit `0x2000` (Game Pak) leads to a loop
  at `0x08000114`. It checks serial and timer 3 together with mask `0x00C0`,
  then walks the remaining masks in its encoded order, acknowledges the
  selected flags with a halfword write at `0x04000202` and branches through
  the table at `0x03001F10`.
- `thumb_start` calls `0x0810C228`, `early_init_wrapper` (`0x0800152C`) and
  `0x0810C90C` in order. The wrapper calls `init_early_state`, which runs
  `init_video_memory`, calls `0x08001350`, stores `2` at `0x02029F38`, and
  calls `0x08001468`.
- `init_video_memory` writes three IWRAM values, then clears 96 KiB of VRAM
  at `0x06000000` and 1 KiB of palette RAM at `0x05000000`. Both fills use
  the Thumb BIOS wrapper at `0x08115A88`, whose software interrupt selects
  `CpuSet`.

## EWRAM accessors

`0x080A3E64` returns `0x02029ED0`; the call site at `0x0800703C` uses fields
there to fill halfwords at `0x02027FE0`. The adjacent accessors at
`0x080A5C4C`, `0x080A5C54` and `0x080A5C5C` return `0x02024790`,
`0x020247B0` and `0x020247D0`, which feed DMA3 destination stores at
`0x080A27AC`, `0x080A27C4` and `0x080A27DA`. Their names use the addresses
until the structures are identified.

## Hand-written assembly

Two units cannot be C and are kept as file-scope `asm()` blocks generated
from the ROM by `tools/asm_unit.py`:

- `0x0810A074`-`0x0810AC90`: the m4a sound driver's `m4a_1.s`
  (`umul3232H32` through `ply_mod`), Thumb and ARM code with shared
  epilogues.
- `0x08115AA0`: `SoftReset` from the BIOS-call library. It clears IME, sets
  `sp` and issues `svc 1` and `svc 0`; setting `sp` cannot be written in C.

## Lifting results

The last full run verified 4,268 of 4,278 candidates. Eight of the other ten
are byte-matched units. The remaining two, `0x0810FA60` and its caller
`0x0810EAB4`, failed because a unit had been registered at `0x0810FA68`, inside
`0x0810FA60`. That unit was replaced with a byte match of the whole function
and the affected callers were verified again. With the 168 byte-matched units,
that covers all 4,437 functions. `verified` means equal behavior on the tested
inputs with every reachable branch outcome covered.

Coverage counts only outcomes that Z3 cannot rule out; 61 functions rely on
such a proof. The proofs assume that:

- memory accesses are aligned, and accesses through a pointer hit mapped
  memory or readable I/O registers;
- the stack pointer lies between `0x03007800` and `0x03007F00`;
- interrupts do not change RAM or the control registers while the function
  runs (timers, sound, serial, DMA, key and interrupt state may change);
- the first argument of `0x08025E7C`, `0x08088E30` and `0x0808A450` points into
  EWRAM or IWRAM (`thumb_ram_arguments` in `config/compiler.json`). They are
  state handlers kept at offset `0x10` of an object and called with that
  object; `0x0805ED00` installs the last two.

`0x08113CE0` copies two routines into IWRAM. The verifier accepts writes there
only if they store the bytes already in place.

## Lifting observations

- The ARM reset routines reach the CPSR write at `0x080000C4`; the IRQ
  dispatcher reaches an indirect branch at `0x080001BC`. The ARM lifts model
  the System, IRQ and Supervisor banks, the CPSR update, and the destination
  and instruction set chosen by `bx`. The IRQ verification covers every
  combination of pending and enabled bits after intersection.
- `0x080E018C` reads a fifth argument from `[sp, #0x28]`; `0x080E1250` and
  `0x080E1266` pass `5` and `9` there (`thumb_stack_call_widths`).
- The common callee `0x080F1464` can store the incoming `r5` at `0x080F14F4`
  before setting it, so its callers depend on a register value ordinary C
  leaves to the allocator. The verifier skips such runs.
- `0x08108C0C` can index into its saved `r4` slot when its selector is `4`,
  and `0x080F643C` can read past a three-byte stack buffer when the selector
  is `8`.
- Functions at `0x0810DDCC` (2.8 KB) and `0x080B6B0C` use agbcc's long
  branches: `bl` to a target inside the function, which the lifter treats as
  a jump.
- Calls through function pointers compile to `bl _call_via_rN`; a unit that
  makes one lists `_call_via_r1` (`0x08116A20`) among its callees.
