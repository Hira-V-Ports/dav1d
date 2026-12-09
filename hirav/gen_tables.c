/*
 * hirav/gen_tables.c -- the tables dav1d makes at run time, made at build time
 * for Hira-V (README.hira-v.md, "Pure"): a library shared by every process may
 * have nothing writable, so the wedge and inter-intra masks, the intra edge
 * tree and the last-nonzero-column tables become read-only data.
 *
 * It builds dav1d's own code upstream's way (DAV1D_HIRAV 0), runs its init
 * functions and writes what they made, byte for byte, into hirav/tables/:
 *
 *   cc -std=gnu11 -O1 -DDAV1D_HIRAV=0 -Ihirav/include -Iinclude -I. \
 *      hirav/gen_tables.c -o /tmp/gen_tables && /tmp/gen_tables hirav/tables
 *
 * (run from the repository's top; hirav/gen_tables.sh does it). The tables hold
 * no pointers -- the masks and the tree keep 16-bit offsets within themselves --
 * so the host's bytes are the target's (both little-endian; sizes.h checks the
 * sizes when the library is built).
 *
 * Copyright (c) 2026 the Hira-V authors; under dav1d's licence (BSD-2-Clause).
 */
#include "src/wedge.c"
#include "src/intra_edge.c"
#include "src/scan.c"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static FILE *open_out(const char *dir, const char *name) {
    char path[1024];
    snprintf(path, sizeof(path), "%s/%s", dir, name);
    FILE *f = fopen(path, "w");
    if (!f) { perror(path); exit(1); }
    fprintf(f, "/* %s -- written by hirav/gen_tables.c from dav1d's own init code. Do not edit. */\n", name);
    return f;
}

static void bytes(FILE *f, const void *p, size_t n) {
    const uint8_t *b = p;
    for (size_t i = 0; i < n; i++)
        fprintf(f, "%u,%s", b[i], (i % 32) == 31 ? "\n" : "");
    if (n % 32) fputc('\n', f);
}

#define SCAN_TBL(wh) \
    do { \
        fprintf(s, "static const uint8_t last_nonzero_col_from_eob_" #wh "[%zu] = {\n", \
                sizeof(last_nonzero_col_from_eob_##wh)); \
        bytes(s, last_nonzero_col_from_eob_##wh, sizeof(last_nonzero_col_from_eob_##wh)); \
        fprintf(s, "};\n"); \
    } while (0)

int main(int argc, char **argv) {
    const char *dir = argc > 1 ? argv[1] : "hirav/tables";

    dav1d_init_ii_wedge_masks();
    dav1d_init_intra_edge_tree();
    dav1d_init_last_nonzero_col_from_eob_tables();

    FILE *w = open_out(dir, "wedge.inc");
    bytes(w, &dav1d_masks, sizeof(dav1d_masks));
    fclose(w);

    FILE *e = open_out(dir, "intra_edge.inc");
    bytes(e, &nodes, sizeof(nodes));
    fclose(e);

    FILE *s = open_out(dir, "scan.inc");
    SCAN_TBL(4x4);   SCAN_TBL(8x8);   SCAN_TBL(16x16); SCAN_TBL(32x32);
    SCAN_TBL(4x8);   SCAN_TBL(8x4);   SCAN_TBL(8x16);  SCAN_TBL(16x8);
    SCAN_TBL(16x32); SCAN_TBL(32x16); SCAN_TBL(4x16);  SCAN_TBL(16x4);
    SCAN_TBL(8x32);  SCAN_TBL(32x8);
    fclose(s);

    FILE *z = open_out(dir, "sizes.h");
    fprintf(z, "#define DAV1D_HIRAV_MASKS_BYTES %zu\n", sizeof(dav1d_masks));
    fprintf(z, "#define DAV1D_HIRAV_EDGE_BYTES %zu\n", sizeof(nodes));
    fclose(z);
    return 0;
}
