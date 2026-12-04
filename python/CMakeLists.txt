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
find_package(GSL REQUIRED)

set(CXX_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../cpp)
file(GLOB CXX_SOURCES "${CXX_DIR}/src/*.cpp")
if(NOT CXX_SOURCES)
  message(FATAL_ERROR "Failed to find C++ source files in \"${CXX_DIR}\"")
endif()

Python_add_library(_core MODULE WITH_SOABI
  src/bindings.cpp
  ${CXX_SOURCES}
)
target_include_directories(
  _core PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}/src
  ${CXX_DIR}/include
)
target_link_libraries(
  _core PRIVATE
  Boost::python
  GSL::gsl GSL::gslcblas
)

# scikit-build-core / pip turn this into determinate_nodule_model/_core*.so.
install(TARGETS _core LIBRARY DESTINATION determinate_nodule_model)
