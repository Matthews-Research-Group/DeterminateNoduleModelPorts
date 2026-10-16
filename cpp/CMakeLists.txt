cmake_minimum_required(VERSION 3.25)
project(nodmodel LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "" FORCE)
endif()

find_package(GSL REQUIRED)

add_library(nodmodel
  src/vmaxvalues.cpp
  src/struct_accessors.cpp
  src/kineticparams.cpp
  src/rxns.cpp
  src/nodmodel.cpp
  src/gcgn.cpp
  src/simulation.cpp
)
target_include_directories(nodmodel PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(nodmodel PUBLIC GSL::gsl GSL::gslcblas)

add_executable(nodmodel_run apps/nodmodel_run.cpp)
target_link_libraries(nodmodel_run PRIVATE nodmodel)

option(NODMODEL_BUILD_TESTS "Build the C++ Catch2 test suite" ON)

if(NODMODEL_BUILD_TESTS)
  enable_testing()
  find_package(Catch2 3 REQUIRED)

  add_executable(nodmodel_tests
    tests/test_algebraic.cpp
    tests/test_simulation.cpp
  )
  target_link_libraries(nodmodel_tests PRIVATE nodmodel Catch2::Catch2WithMain)
  target_compile_definitions(nodmodel_tests PRIVATE
    REFERENCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}/tests/reference"
  )

  include(CTest)
  include(Catch)
  catch_discover_tests(nodmodel_tests)
endif()
