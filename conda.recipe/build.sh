#!/bin/sh
set -euo pipefail

if [ ! -d conda_build ]; then
    mkdir conda_build
fi

cmake -B conda_build -S ${SRC_DIR}/cpp \
      -G Ninja \
      -D CMAKE_VERBOSE_MAKEFILE:BOOL=ON \
      -D CMAKE_MESSAGE_LOG_LEVEL:STRING=DEBUG \
      -D NODMODEL_BUILD_TESTS:BOOL=OFF \
      ${CMAKE_ARGS}
cmake --build conda_build -j${CPU_COUNT}
cmake --install conda_build --prefix ${PREFIX}
