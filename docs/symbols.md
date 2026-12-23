# Symbols

Named functions. Every other function keeps its `func_XXXXXXXX` name until
its role is known.

| name | address | source | role |
| --- | --- | --- | --- |
| `init_early_state` | `0x08001424` | `src/init/init_early_state.c` | first-stage state setup after reset |
| `init_video_memory` | `0x080014D0` | `src/init/init_video_memory.c` | clears VRAM and palette RAM via `CpuSet` |
| `early_init_wrapper` | `0x0800152C` | `src/init/early_init_wrapper.c` | calls `init_early_state` |
| `get_ewram_02029ED0` | `0x080A3E64` | `src/game/get_ewram_02029ED0.c` | returns `0x02029ED0` |
| `get_ewram_02024790` | `0x080A5C4C` | `src/game/get_ewram_02024790.c` | returns `0x02024790` |
| `get_ewram_020247B0` | `0x080A5C54` | `src/game/get_ewram_020247B0.c` | returns `0x020247B0` |
| `get_ewram_020247D0` | `0x080A5C5C` | `src/game/get_ewram_020247D0.c` | returns `0x020247D0` |
| `thumb_start` | `0x0810D65C` | `src/init/thumb_start.c` | Thumb entry from `arm_start` |

Units identified by origin but not yet renamed:

| unit | address | origin |
| --- | --- | --- |
| `func_0810A074` | `0x0810A074` | m4a `m4a_1.s` (hand-written assembly) |
| `func_0810B8EC` | `0x0810B8EC` | m4a `CgbSound` |
| `func_08115AA0` | `0x08115AA0` | BIOS-call library `SoftReset` |
| `func_08115AD4` | `0x08115AD4` | newlib `powf` (`w_powf.c`) |
| `func_08115EC0` | `0x08115EC0` | newlib `__ieee754_powf` (`ef_pow.c`) |
| `func_08116784` | `0x08116784` | newlib `rint` (`s_rint.c`) |

ARM code (not in `src/`, lifted as CPU states):

| name | range |
| --- | --- |
| `rom_entry` | `0x08000000`-`0x08000004` |
| `arm_start` | `0x080000C0`-`0x080000F4` |
| `irq_dispatch` | `0x080000FC`-`0x080001C0` |
