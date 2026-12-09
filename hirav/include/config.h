/* hirav/include/config.h -- what dav1d's meson writes as config.h, for Hira-V (README.hira-v.md).
 * The machine's flags come from the compiler; HAVE_ASM from the build (DAV1D_HIRAV_ASM: the RVV builds). */
#ifndef DAV1D_HIRAV_CONFIG_H
#define DAV1D_HIRAV_CONFIG_H

/* the Hira-V changes (README.hira-v.md): pure (nothing writable; per-process
 * state through the embedder's DAV1D_PROCESS_STATE_FN), threads on Hira-V's */
#ifndef DAV1D_HIRAV
#define DAV1D_HIRAV 1
#endif
#ifndef DAV1D_PROCESS_STATE_FN
#define DAV1D_PROCESS_STATE_FN dav1d_hirav_process_state
#endif

#define ARCH_AARCH64 0
#define ARCH_ARM 0
#define ARCH_LOONGARCH 0
#define ARCH_LOONGARCH32 0
#define ARCH_LOONGARCH64 0
#define ARCH_PPC64LE 0
#define ARCH_X86 0
#define ARCH_X86_32 0
#define ARCH_X86_64 0
#if defined(__riscv)
#define ARCH_RISCV 1
#if __riscv_xlen == 64
#define ARCH_RV32 0
#define ARCH_RV64 1
#else
#define ARCH_RV32 1
#define ARCH_RV64 0
#endif
#else
#define ARCH_RISCV 0
#define ARCH_RV32 0
#define ARCH_RV64 0
#endif

#define CONFIG_8BPC 1
#define CONFIG_16BPC 1
#define CONFIG_LOG 0
#define CONFIG_ASM_DEBUG 0
#define ENDIANNESS_BIG 0

/* RISC-V vector assembly: the RVV builds (the K3's x-x100, the Blackhole's x-ttbh) define DAV1D_HIRAV_ASM */
#if defined(DAV1D_HIRAV_ASM) && ARCH_RV64
#define HAVE_ASM 1
#else
#define HAVE_ASM 0
#endif
#define TRIM_DSP_FUNCTIONS 0
#define HAVE_AS_FUNC 0

#define HAVE_C11_GENERIC 1
#define HAVE_CLOCK_GETTIME 0
#define HAVE_SIGACTION 0
#define HAVE_POSIX_MEMALIGN 0
#define HAVE_MEMALIGN 0
#define HAVE_ALIGNED_ALLOC 1
#define HAVE_DLSYM 0
#define HAVE_SYS_TYPES_H 1
#define HAVE_UNISTD_H 0
#define HAVE_IO_H 0
#define HAVE_PTHREAD_NP_H 0
#define HAVE_PTHREAD_GETAFFINITY_NP 0
#define HAVE_PTHREAD_SETAFFINITY_NP 0
#define HAVE_PTHREAD_SETNAME_NP 0
#define HAVE_PTHREAD_SET_NAME_NP 0
#define HAVE_GETAUXVAL 0
#define HAVE_ELF_AUX_INFO 0

#endif
