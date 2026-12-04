
project(Interface LANGUAGES CXX)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

add_executable(${PROJECT_NAME}
    main.cpp
    CameraController.h
    CameraController.cpp
    VideoItem.h
    VideoItem.cpp
    qml.qrc
)

target_link_libraries( ${PROJECT_NAME}
    FrameReadLib
    SerializeLib
    Qt5::Qml
    Qt5::Quick
)
