#!/bin/bash
set -e
g++ -std=c++17 -fopenmp -march=native -O3 -ffast-math -fno-math-errno -fno-trapping-math -ffp-contract=fast -Wno-narrowing "${1:-film}".cpp -o "${1:-film}" -l:libembree4.so.4
