#include <opencv2/core.hpp>
#include <opencv2/videoio.hpp>
#include <iostream>
#include <stdio.h>
#include <vector>
#include <queue>
#include <atomic>
#include <thread>
#include <mutex>

#include "Base64Serializer.h"
#include "GaussianBlur.h"
#include "FaceDetection.h"
#include "ShowFrame.h"
#include "SaveVideo.h"
#include "SaveFrame.h"
#include "SafeQueue.h"

SafeQueue<cv::Mat> processQueue;
SafeQueue<cv::Mat> exportQueue;
std::vector<std::shared_ptr<IExportFrame>> exportVec;
std::shared_ptr<ISerializer> serializer;

std::atomic_bool exitMainLoop(false);
std::atomic_bool stopProcessing(false);

void processFrames(std::vector<std::shared_ptr<IProcessFrame>> &procVec)
{
    while (!stopProcessing.load() || !processQueue.empty())
    {
        if (!processQueue.empty())
        {
            cv::Mat frame;
            processQueue.pop(frame);

            for (auto &processor : procVec)
            {
                processor->process(frame);
            }

            for (auto &exporter : exportVec)
            {
                if (!exporter->push(frame)) exitMainLoop.store(true);

            }
            serializer->push(frame);
        }
        std::this_thread::yield();
    }
    std::cout << "Processing thread exiting..." << std::endl;
}

int main()
{
    cv::Mat frame;
    cv::VideoCapture cap;
    cap.open("rtsp://172.31.16.1:8554/webcam.h264");
    //cap.open("input_frames/frame_%06d.jpg");
    if (!cap.isOpened())
    {
        std::cerr << "ERROR! Unable to open camera\n";
        return -1;
    }

    /* Create an instance of your implementation of IProcessFrame */
    std::vector<std::shared_ptr<IProcessFrame>> procVec;
    // procVec.push_back(std::make_shared<FaceDetection>());
    procVec.push_back(std::make_shared<GaussianBlur>());
    std::thread processorThread(processFrames, std::ref(procVec));

    /* Create an instance of your implementation of IExportFrame */
    auto frameSize = cv::Size((int)cap.get(cv::CAP_PROP_FRAME_WIDTH),
                              (int)cap.get(cv::CAP_PROP_FRAME_HEIGHT));
    int fps = (int)cap.get(cv::CAP_PROP_FPS);

    exportVec.push_back(std::make_shared<SaveFrame>("processed_frames"));
    exportVec.push_back(std::make_shared<ShowFrame>());
    serializer = std::make_shared<Base64Serializer>("serialized_frames");
    serializer->start();

    for (auto &exporter : exportVec)
    {
        exporter->start();
    }

    std::cout << "Start grabbing" << std::endl
              << "Press any key to terminate" << std::endl;

    while (!exitMainLoop.load())
    {
        cap.read(frame);

        if (frame.empty())
        {
            std::cerr << "ERROR! blank frame grabbed\n";
            break;
        }

        processQueue.push(frame);
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    std::cout << "Exited main loop, waiting for threads to finish..." << std::endl;

    stopProcessing.store(true);
    processorThread.join();
    for (auto &exporter : exportVec)
    {
        exporter->stop();
    }
    serializer->stop();
    std::cout << "Exiting main thread." << std::endl;

    return 0;
}
