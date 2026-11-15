#!/usr/bin/env bash
# Usage: bash build.sh <file.cpp> <workspace_root> [--run]
file="$1"
run="$3"

# bin is always created in the same folder as the .cpp file
dir="$(dirname "$file")"
mkdir -p "$dir/bin"

name="$(basename "$file" .cpp)"
out="$dir/bin/$name"

# programs that use gnuplot-iostream need the Boost iostreams library
libs=()
if grep -qF 'gnuplot-iostream.h' "$file"; then
    libs+=(-lboost_iostreams)
fi

if g++ -fdiagnostics-color=always -g "$file" -o "$out" "${libs[@]}"; then
    echo "Success -> $out"
    if [ "$run" = "--run" ]; then
        # run from the .cpp folder so output files (e.g. grafik.png) land next to the source
        abs_out="$(realpath "$out")"
        (cd "$dir" && "$abs_out")
    fi
else
    exit 1
fi