cmake_minimum_required(VERSION 3.25)
project(determinate_nodule_model_consumer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Verifies the installed determinate_nodule_model package is locatable and
# usable via find_package(). Configure with
#   -DCMAKE_PREFIX_PATH=<the install prefix>
find_package(determinate_nodule_model REQUIRED)

add_executable(consumer main.cpp)
target_link_libraries(consumer PRIVATE determinate_nodule_model::nodmodel)
