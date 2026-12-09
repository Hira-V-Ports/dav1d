#!/bin/sh
# hirav/gen_tables.sh -- hirav/tables/ written again from dav1d's own init code (gen_tables.c); run from the top.
set -e
out=$(mktemp -d)
cc -std=gnu11 -O1 -w -DDAV1D_HIRAV=0 -Ihirav/include -Iinclude -I. hirav/gen_tables.c -o "$out/gen_tables"
"$out/gen_tables" hirav/tables
rm -r "$out"
