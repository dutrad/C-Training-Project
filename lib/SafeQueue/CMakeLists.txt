project(SafeQueue LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)

add_library(SafeQueue INTERFACE)

target_include_directories(SafeQueue INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})