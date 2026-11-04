cmake_minimum_required(VERSION 3.25)
project(determinate_nodule_model_python LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "" FORCE)
endif()

find_package(Python 3 COMPONENTS Interpreter Development.Module REQUIRED)
find_package(boost_python REQUIRED)

# Build the C++ model library (cpp/) without its Catch2 test suite or install
# rules, so the wheel ships only the compiled extension.
set(NODMODEL_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(NODMODEL_INSTALL OFF CACHE BOOL "" FORCE)
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/../cpp ${CMAKE_BINARY_DIR}/cpp)

Python_add_library(_core MODULE WITH_SOABI
  src/bindings.cpp
)
target_include_directories(_core PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_link_libraries(_core PRIVATE nodmodel Boost::python)

# scikit-build-core / pip turn this into determinate_nodule_model/_core*.so.
install(TARGETS _core LIBRARY DESTINATION determinate_nodule_model)
