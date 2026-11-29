#!/bin/sh
# Rebuild the tools and re-check the listed half graphs (needs clang/cc; nauty only for the searches).
# Runs about 15 minutes (brute.c loops over all 2^30 edge subsets of the 12-vertex example); run it niced.
set -e
cd "$(dirname "$0")"
cc -O3 -o half half.c && cc -O3 -o brute brute.c
echo "half.c (subset recursion):";  ./half  < ../data/half_n_le_10.g6 2>&1 >/dev/null; ./half < ../data/half_n11_deg2.g6 2>&1 >/dev/null
echo "brute.c (all 2^m subsets):"; cat ../data/half_n_le_10.g6 ../data/half_n11_deg2.g6 | ./brute | awk '{print $NF}' | sort | uniq -c
echo "census.c on the new lists:"; cc -O3 -o census census.c; cat ../data/half_n11_mindeg3.g6 ../data/half_n12_example.g6 | ./census -nofilter 2>&1 >/dev/null
echo "frontier.py (independent DP) on the new lists:"; cat ../data/half_n11_mindeg3.g6 ../data/half_n12_example.g6 | python3 -I frontier.py | awk '{print $NF}' | sort | uniq -c
echo "brute.c on the new lists:"; cat ../data/half_n11_mindeg3.g6 ../data/half_n12_example.g6 | ./brute | awk '{print $NF}' | sort | uniq -c
echo "brute.py on n <= 9:"; head -6 ../data/half_n_le_10.g6 | python3 -I brute.py | awk '{print $NF}' | sort | uniq -c
# Searches (nauty geng/labelg):
#   n <= 10 complete:   geng -Cq <n> | ./half          (2-connected graphs suffice by Theorem 1)
#   n = 11, deg-2 vertex: geng -cq 10 | ./t2 | python3 -I addw.py | labelg -q | sort -u
#   n = 11, min degree >= 3: sh run11.sh   (geng -C -d3 -q 11 i/60 | ./census, i = 0..59)
#   n = 12 example: ./t2rand 11 28 32 1500000 <seed> (random networks with 3c+b = 2)
