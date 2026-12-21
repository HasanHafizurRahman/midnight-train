#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
export OPENBLAS_NUM_THREADS=1
export OMP_WAIT_POLICY=PASSIVE
export CUE_LENGTH=42
mode=${1:-all}
case "$mode" in
  all|build|test)
    python3 type.py
    bash cc
    bash buildgate
    g++ -fopenmp -O3 -march=native -ffast-math -std=c++17 print.cpp -o print
    if [[ "$mode" = test ]];then
      bash stills l 960 4.2 9 13.23 24.83 27.45 31.72 38.41
      bash stills p 960 4.2 9 13.23 24.83 27.45 31.72 38.41
    fi
    [[ "$mode" = all ]] || exit 0
    ;;
  sound|picture|export) ;;
  *) echo "Use all, build, test, sound, picture or export.";exit 2;;
esac
if [[ "$mode" = all || "$mode" = sound ]];then
  for module in winter signals diesel melody score mix; do python3 "$module.py";done
fi
reels=(l0 p0 l1 p1 l2 p2 l3 p3 l4 p4 l5 p5 l6 p6)
if [[ "$mode" = all || "$mode" = picture ]];then
  bash render "${reels[@]}"
fi
if [[ "$mode" = all || "$mode" = export ]];then
  bash encode "${reels[@]}"
  bash cut l p
  python3 qa.py "${OUT:-delivery}"
fi
