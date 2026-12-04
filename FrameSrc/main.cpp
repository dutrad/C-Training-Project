#include <iostream>
#include <stdio.h>
#include <memory>
#include <thread>
#include <QCoreApplication>
#include "WorkerThread.hpp"
#include "RGB2Gray.h"
#include "GaussianBlur.h"
#include "QtFrameServer.h"
#include "Timer.h"
#include "CVGrabber.h"
#include "Base64Serializer.h"

std::vector<std::shared_ptr<IExportFrame>> exportVec;

std::vector<std::shared_ptr<IProcessFrame>> processVec;

void exportFrames(cv::Mat frame) {
    for (auto& exportFrame : exportVec) {
        exportFrame->exportFrame(frame);
    }
}
WorkerThread<cv::Mat> exportWorker(exportFrames);

void processFrames(cv::Mat frame) {
    for (auto& process : processVec) {
        process->process(frame);
    }
    exportWorker.push(frame);
}
WorkerThread<cv::Mat> processWorker(processFrames);

int main(int argc, char** argv)
{
    QCoreApplication application(argc, argv);
    Timer processTimer("Process");
    processTimer.start(); 
    cv::Mat frame;

    auto filePath = argc > 1 ? std::string(argv[1]) : std::string("../video.mp4");
    CVGrabber frameReader(filePath);
    if (!frameReader.start()) {
        std::cerr << "ERROR! Unable to open camera\n";
        return -1;
    }
 
    processVec.push_back(std::make_shared<RGB2Gray>());
    processVec.push_back(std::make_shared<GaussianBlur>());

    auto frameServer = std::make_shared<QtFrameServer>(std::make_shared<Base64Serializer>());
    exportVec.push_back(frameServer);

    frameServer->waitConnection();
    Timer mainTimer("Main Loop");

    for (auto& process : processVec) {
        process->init();
    }
    std::cout << "Start grabbing" << std::endl
        << "Press any key to terminate" << std::endl;

    processWorker.start();
    exportWorker.start();
    while(true) {
        if (!frameReader.readFrame(frame)) {
            std::cerr << "ERROR! Unable to grab frame\n";
            break;
        }
        if (frame.empty()) {
            continue;
        }

        processWorker.push(frame);
        QCoreApplication::processEvents();
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    processWorker.join();
    exportWorker.join();

    processTimer.stop();
    return 0;
}
