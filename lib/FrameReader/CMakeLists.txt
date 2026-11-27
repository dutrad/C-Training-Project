project(FrameReadLib LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)

add_library(${PROJECT_NAME}
    CVGrabber.cpp
    TextGrabber.cpp
    QtFrameGrabber.cpp
)

target_include_directories(${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

find_package( OpenCV REQUIRED )
include_directories( ${OpenCV_INCLUDE_DIRS} )
target_link_libraries( ${PROJECT_NAME} 
    ${OpenCV_LIBS} 
    SerializeLib
    Qt5::Core
    Qt5::Network
)

target_sources(${PROJECT_NAME} PRIVATE QtFrameGrabber.h)
set_target_properties(${PROJECT_NAME} PROPERTIES AUTOMOC ON)
