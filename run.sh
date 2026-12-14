#!/bin/sh
# Build (if needed) and start the shell. Needs CMake 3.13+ and a C++23 compiler.
set -e
cd "$(dirname "$0")"
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release > /dev/null
cmake --build build > /dev/null
exec ./build/shell "$@"
