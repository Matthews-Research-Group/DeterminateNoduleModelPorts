cmake_minimum_required(VERSION 3.25)
project(kineticmodel_python LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "" FORCE)
endif()

find_package(Python 3 COMPONENTS Interpreter Development.Module REQUIRED)
find_package(boost_python REQUIRED)

# Build the C++ model library (cpp/) without its Catch2 test suite.
set(NODMODEL_BUILD_TESTS OFF CACHE BOOL "" FORCE)
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/../cpp ${CMAKE_BINARY_DIR}/cpp)

Python_add_library(_kineticmodel MODULE WITH_SOABI
  src/bindings.cpp
)
target_include_directories(_kineticmodel PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_link_libraries(_kineticmodel PRIVATE nodmodel Boost::python)

# Drop the built extension straight into the importable package so the
# package works from the source tree under pixi, without an install step.
set_target_properties(_kineticmodel PROPERTIES
  LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/kineticmodel"
)

# Also support installation (e.g. scikit-build-core / pip).
if(DEFINED SKBUILD)
  install(TARGETS _kineticmodel LIBRARY DESTINATION kineticmodel)
endif()
