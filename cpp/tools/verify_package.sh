#!/usr/bin/env bash
# Installs the C++ package into cpp/install and checks that a downstream
# project can locate it with find_package(determinate_nodule_model).
set -euo pipefail

here="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cpp="$(dirname "$here")"
prefix="$cpp/install"
build="$cpp/build-consumer"

cmake --install "$cpp/build" --prefix "$prefix"

rm -rf "$build"
cmake -S "$cpp/tests/consumer" -B "$build" -G Ninja \
  -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH="$prefix"
cmake --build "$build"

"$build/consumer"
