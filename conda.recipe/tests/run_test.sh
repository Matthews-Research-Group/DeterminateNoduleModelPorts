#!/bin/sh
set -euo pipefail

if [ ! -d build_test ]; then
    mkdir build_test
fi

cd build_test

cmake -S ../cpp/tests/consumer -B . -G Ninja \
      -D CMAKE_BUILD_TYPE=Release \
      -D CMAKE_VERBOSE_MAKEFILE:BOOL=ON \
      -D CMAKE_MESSAGE_LOG_LEVEL:STRING=DEBUG
cmake --build .
./consumer

cd ..
