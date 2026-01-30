project(FrameGrabber LANGUAGES CXX)

add_executable(${PROJECT_NAME} main.cpp)

find_package( OpenCV REQUIRED )
include_directories( ${OpenCV_INCLUDE_DIRS} )
target_link_libraries( ${PROJECT_NAME} ${OpenCV_LIBS} )

target_link_libraries( ${PROJECT_NAME} ProcessLib ExportLib SafeQueueLib WorkerThreadLib SerializeLib)
