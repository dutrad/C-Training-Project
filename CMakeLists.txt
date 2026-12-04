cmake_minimum_required(VERSION 3.5)

set(CMAKE_CXX_STANDARD 20)

find_package(Qt5 COMPONENTS Core Network Qml Quick REQUIRED)

include(FetchContent)
FetchContent_Declare(
        qt5_qml_plugin
        GIT_TAG main
        GIT_REPOSITORY https://github.com/mentalfl0w/Qt5QMLPlugin
        GIT_SHALLOW true
)

FetchContent_MakeAvailable(qt5_qml_plugin)
include(${qt5_qml_plugin_SOURCE_DIR}/Qt5QMLPlugin.cmake)

add_subdirectory(FrameSrc)
add_subdirectory(Interface)
add_subdirectory(lib)
