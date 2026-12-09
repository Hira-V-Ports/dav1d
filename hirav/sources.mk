# hirav/sources.mk -- dav1d's sources as src/meson.build lists them (1.5.5), for Hira-V's Makefiles
# (software/Makefile "AV1", emu/Makefile). Paths from the repository's top.
#   DAV1D_SRCS       built once
#   DAV1D_TMPL_SRCS  built once per bit depth (-DBITDEPTH=8, -DBITDEPTH=16)
#   DAV1D_RV64_SRCS  the RISC-V vector assembly (RV64 with RVV 1.0: HAVE_ASM, DAV1D_HIRAV_ASM), and its C
#   DAV1D_RV64_8_ASM, DAV1D_RV64_16_ASM  the assembly for each bit depth
DAV1D_SRCS := \
  src/cdf.c src/cpu.c src/ctx.c src/data.c src/decode.c src/dequant_tables.c src/getbits.c src/intra_edge.c \
  src/itx_1d.c src/lf_mask.c src/lib.c src/log.c src/mem.c src/msac.c src/obu.c src/pal.c src/picture.c src/qm.c \
  src/ref.c src/refmvs.c src/scan.c src/tables.c src/thread_task.c src/warpmv.c src/wedge.c
DAV1D_TMPL_SRCS := \
  src/cdef_apply_tmpl.c src/cdef_tmpl.c src/fg_apply_tmpl.c src/filmgrain_tmpl.c src/ipred_prepare_tmpl.c \
  src/ipred_tmpl.c src/itx_tmpl.c src/lf_apply_tmpl.c src/loopfilter_tmpl.c src/looprestoration_tmpl.c \
  src/lr_apply_tmpl.c src/mc_tmpl.c src/recon_tmpl.c
DAV1D_RISCV_SRCS := src/riscv/cpu.c
DAV1D_RV64_ASM := src/riscv/64/cpu.S src/riscv/64/pal.S src/riscv/64/cdef.S
DAV1D_RV64_8_ASM := src/riscv/64/filmgrain.S src/riscv/64/ipred.S src/riscv/64/itx.S src/riscv/64/mc.S
DAV1D_RV64_16_ASM := src/riscv/64/cdef16.S src/riscv/64/filmgrain16.S src/riscv/64/ipred16.S src/riscv/64/mc16.S
