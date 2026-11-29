#!/bin/sh
# n = 11 census, min degree >= 3, 2-connected; 60 geng classes, 4 parallel, nice 15
cd "$(dirname "$0")"; mkdir -p c11
seq 0 59 | xargs -P 4 -I{} sh -c 'test -f c11/{}.done || { nice -n 15 geng -C -d3 -q 11 {}/60 | nice -n 15 ./census > c11/{}.txt 2> c11/{}.err && touch c11/{}.done; }'
