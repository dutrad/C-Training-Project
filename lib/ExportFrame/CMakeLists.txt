project(ExportLib LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)

add_library(${PROJECT_NAME}
    SaveVideo.cpp
    SaveFrame.cpp
    ShowFrame.cpp
)

target_include_directories(${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

find_package( OpenCV REQUIRED )
include_directories( ${OpenCV_INCLUDE_DIRS} )
target_link_libraries( ${PROJECT_NAME} PUBLIC ${OpenCV_LIBS} )

target_link_libraries(${PROJECT_NAME} PRIVATE WorkerThreadLib)
