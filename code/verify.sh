#!/bin/sh
# Rebuild the tools and re-check the listed half graphs (needs clang/cc; nauty only for the searches).
set -e
cd "$(dirname "$0")"
cc -O3 -o half half.c && cc -O3 -o brute brute.c
echo "half.c (subset recursion):";  ./half  < ../data/half_n_le_10.g6 2>&1 >/dev/null; ./half < ../data/half_n11_deg2.g6 2>&1 >/dev/null
echo "brute.c (all 2^m subsets):"; cat ../data/half_n_le_10.g6 ../data/half_n11_deg2.g6 | ./brute | awk '{print $NF}' | sort | uniq -c
echo "brute.py on n <= 9:"; head -6 ../data/half_n_le_10.g6 | python3 -I brute.py | awk '{print $NF}' | sort | uniq -c
# Searches (nauty geng/labelg):
#   n <= 10 complete:   geng -Cq <n> | ./half          (2-connected graphs suffice by Theorem 1)
#   n = 11, deg-2 vertex: geng -cq 10 | ./t2 | python3 -I addw.py | labelg -q | sort -u
