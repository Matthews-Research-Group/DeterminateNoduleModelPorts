cmake_minimum_required(VERSION 3.25)
project(determinate_nodule_model
  VERSION 1.0.0
  DESCRIPTION "Kinetic model of the determinate nodule (C++ port of kineticmodel/)"
  LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "" FORCE)
endif()

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

find_package(GSL REQUIRED)

add_library(nodmodel SHARED
  src/vmaxvalues.cpp
  src/struct_accessors.cpp
  src/kineticparams.cpp
  src/rxns.cpp
  src/nodmodel.cpp
  src/gcgn.cpp
  src/simulation.cpp
)
add_library(determinate_nodule_model::nodmodel ALIAS nodmodel)

# PIC so the static library can also be linked into a shared library (the
# Boost.Python extension in python/) and export symbols on windows.
set_target_properties(
  nodmodel PROPERTIES
  POSITION_INDEPENDENT_CODE ON
  WINDOWS_EXPORT_ALL_SYMBOLS ON
)

target_include_directories(nodmodel PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)
target_link_libraries(nodmodel PUBLIC GSL::gsl GSL::gslcblas)

add_executable(nodmodel_run apps/nodmodel_run.cpp)
target_link_libraries(nodmodel_run PRIVATE nodmodel)

option(NODMODEL_BUILD_TESTS "Build the C++ Catch2 test suite" ON)
option(NODMODEL_INSTALL "Generate install rules for the C++ package" ON)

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

# --- Installation: make the package locatable via find_package() ------------

if(NODMODEL_INSTALL)

set(DNM_CMAKE_INSTALL_DIR
  "${CMAKE_INSTALL_LIBDIR}/cmake/determinate_nodule_model")

install(TARGETS nodmodel
  EXPORT determinate_nodule_modelTargets
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
  LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
  INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(TARGETS nodmodel_run
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

install(EXPORT determinate_nodule_modelTargets
  FILE determinate_nodule_modelTargets.cmake
  NAMESPACE determinate_nodule_model::
  DESTINATION ${DNM_CMAKE_INSTALL_DIR}
)

configure_package_config_file(
  ${CMAKE_CURRENT_SOURCE_DIR}/cmake/determinate_nodule_modelConfig.cmake.in
  ${CMAKE_CURRENT_BINARY_DIR}/determinate_nodule_modelConfig.cmake
  INSTALL_DESTINATION ${DNM_CMAKE_INSTALL_DIR}
)

write_basic_package_version_file(
  ${CMAKE_CURRENT_BINARY_DIR}/determinate_nodule_modelConfigVersion.cmake
  VERSION ${PROJECT_VERSION}
  COMPATIBILITY SameMajorVersion
)

install(FILES
  ${CMAKE_CURRENT_BINARY_DIR}/determinate_nodule_modelConfig.cmake
  ${CMAKE_CURRENT_BINARY_DIR}/determinate_nodule_modelConfigVersion.cmake
  DESTINATION ${DNM_CMAKE_INSTALL_DIR}
)

endif()

