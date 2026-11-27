
project(FrameSrc LANGUAGES CXX)

add_executable(${PROJECT_NAME} main.cpp)

target_link_libraries( ${PROJECT_NAME} 
    ProcessLib 
    ExportLib
    TimerLib
    SafeQueueLib
    WorkerThreadLib
    FrameReadLib
)
