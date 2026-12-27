# dav1d in Hira-V

dav1d is VideoLAN's AV1 decoder, and Hira-V's AV1 decoder library is built on it: **av1-dec.lib**, in Hira-V's
`software/lib/av1-dec/`, documented in Hira-V's `docs/AV1.md`.

| | |
|---|---|
| Upstream | https://code.videolan.org/videolan/dav1d |
| Version | **1.5.5** (tag `1.5.5`), this branch `hirav` on top of it |
| Licence | BSD-2-Clause (`COPYING`) |

## What is built

`src/meson.build`'s lists, written out in `hirav/sources.mk` for Hira-V's Makefiles: the common sources once, the
templated ones once per bit depth (8 and 16: every AV1 depth), and on RV64 machines with RVV 1.0 (the K3, the
Blackhole) the RISC-V vector assembly (`src/riscv/64/*.S`) with `src/riscv/cpu.c`. `hirav/include/config.h` is what
meson would write (`HAVE_ASM` from `DAV1D_HIRAV_ASM`, set by the RVV builds); `hirav/include/vcs_version.h` the version.
The C code is built without the vector unit everywhere; the assembly turns it on per function (`.option arch, +v`).

## What `hirav` changes

Everything is under `#if DAV1D_HIRAV` (set by `hirav/include/config.h`), so upstream's own build is untouched.

**Pure.** A Hira-V library is one copy of code and data shared by every process, with no MMU, so it may have nothing
writable. dav1d's writable state, and where each now is:

| dav1d's | Now |
|---|---|
| `dav1d_masks` (wedge and inter-intra masks, 136 KB, made by `dav1d_init_ii_wedge_masks()`) | **constant**: made at build time by dav1d's own init code (`hirav/gen_tables.c`, `hirav/tables/wedge.inc`) |
| the intra edge tree (`nodes`, 4 KB, `dav1d_init_intra_edge_tree()`) and `dav1d_intra_edge_tree` | **constant**, the same way (`hirav/tables/intra_edge.inc`) |
| `last_nonzero_col_from_eob_*` (`scan.c`, made once) | **constant**, the same way (`hirav/tables/scan.inc`) |
| `dav1d_qm_tbl` (pointers, filled by `dav1d_init_qm_tables()`) | **constant**: a static initializer of the same pointers |
| `dav1d_cpu_flags`, `dav1d_cpu_flags_mask` | **per process**: a block the embedder keeps by key (`DAV1D_PROCESS_STATE_FN`, Hira-V: libu's `u::proc_local`) |
| the `pthread_once` flags of `dav1d_open()` and `scan.c` | gone: nothing is left to do once |

The generated tables hold no pointers (the masks and the tree keep 16-bit offsets within themselves), so the host's
bytes are the target's; `hirav/tables/sizes.h` makes the build check the layout. `sh hirav/gen_tables.sh` (from the
top) writes them again.

**Threads** (`hirav/include/hirav_thread.h`, included by `src/thread.h` in place of `<pthread.h>`): a Hira-V library
cannot start a thread, so `pthread_create()` hands dav1d's worker to one of the helper threads the program gave the
decoder (Hira-V's `av1::Threads`); mutexes and condition variables are futex words. The embedder defines the
`dav1d_hirav_*` functions (Hira-V: `software/lib/av1-dec/threads.cpp`).

**The CPU flags on RISC-V** (`src/riscv/cpu.c`): the vector flag is set without the RVV 0.7.1 probe, which would
execute a vector instruction -- on Hira-V that pins the process to the kind of hart it is on, and the embedder pins it
deliberately first. Hira-V builds the assembly only for RVV 1.0 machines.

**The build's binary checks** (Hira-V's `docs/Checks.md`): Hira-V judges every image it links, this library's
too. One rule meets a deliberate choice of dav1d's here: `src/riscv/64/mc.S`'s `filter_fn` functions (the 26
`put_`/`prep_*tap_*tap_rvv` 8-bit motion-compensation filters) call their local `filter_row` helpers with `jal` and
rely on them keeping caller-saved registers (a2-a6, t5, t6), a private convention. Hira-V's
`rv.call-clobber-reliance` reports that (it guards code a patched callee could break); the helpers are local, never
patched alone, so the range is exempted in the source, rule and reason given (`HV_CHECK_ALLOW_BEGIN`/`_END` from
Hira-V's `hv_check.h`, on the include path only of Hira-V's RVV builds, `DAV1D_HIRAV_ASM`; elsewhere the marks are
empty).

## A repository of its own

This folder is a submodule of Hira-V from a fork of dav1d (branch `hirav`), as `software/ports/libjxl` is.
