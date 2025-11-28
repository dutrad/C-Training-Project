#include <opencv2/core.hpp>
#include <opencv2/videoio.hpp>
#include <iostream>
#include <stdio.h>
#include <vector>
#include <queue>
#include <atomic>
#include <thread>
#include <mutex>

#include "GaussianBlur.h"
#include "FaceDetection.h"
#include "ShowFrame.h"
#include "SaveVideo.h"
#include "SaveFrame.h"

std::queue<cv::Mat> frameQueue;
std::mutex queueMutex;
std::atomic_bool exitFlag(false);

void exportFrames(std::vector<std::shared_ptr<IExportFrame>> &exportVec) {
    while (!exitFlag.load()) {
        std::lock_guard<std::mutex> lock(queueMutex);
        if (!frameQueue.empty()) {
            cv::Mat frame = frameQueue.front();
            frameQueue.pop();
            
            bool exitRequested = false;
            for (auto& exporter : exportVec) {
                exitRequested |= exporter->exportFrame(frame);
            }

            if (exitRequested) {
                exitFlag.store(true);
            }
        }
    }
}

int main()
{
    cv::Mat frame;
    cv::VideoCapture cap;
    //cap.open("rtsp://172.31.16.1:8554/webcam.h264");
    cap.open("input_frames/frame_%06d.jpg");
    if (!cap.isOpened()) {
        std::cerr << "ERROR! Unable to open camera\n";
        return -1;
    }

    /* Create an instance of your implementation of IProcessFrame */
    std::vector<std::shared_ptr<IProcessFrame>> procVec;
    //procVec.push_back(std::make_shared<FaceDetection>());
    procVec.push_back(std::make_shared<GaussianBlur>());

    /* Create an instance of your implementation of IExportFrame */
    std::vector<std::shared_ptr<IExportFrame>> exportVec;
    auto frameSize = cv::Size((int)cap.get(cv::CAP_PROP_FRAME_WIDTH),
                              (int)cap.get(cv::CAP_PROP_FRAME_HEIGHT));
    int fps = (int)cap.get(cv::CAP_PROP_FPS);
    
    exportVec.push_back(std::make_shared<SaveFrame>("output_frames"));
    //exportVec.push_back(std::make_shared<ShowFrame>());
    std::thread exporterThread(exportFrames, std::ref(exportVec));
    exporterThread.detach();

    std::cout << "Start grabbing" << std::endl
        << "Press any key to terminate" << std::endl;
    while(exitFlag.load() == false) {
        cap.read(frame);

        if (frame.empty()) {
            std::cerr << "ERROR! blank frame grabbed\n";
            break;
        }

        // Apply all processing steps
        for (auto& processor : procVec) {
            processor->process(frame);
        }

        std::lock_guard<std::mutex> lock(queueMutex);
        frameQueue.push(frame);
    }

    exitFlag.store(true);
    if (exporterThread.joinable()) {
        exporterThread.join();
    }
    
    return 0;
}
