#include <opencv2/core.hpp>
#include <opencv2/videoio.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include <iostream>
#include <stdio.h>
#include <vector>

#include "GaussianBlur.h"
#include "FaceDetection.h"
#include "ShowFrame.h"

int main()
{
    int frameCount = 0;
    cv::Mat frame;
    cv::VideoCapture cap;
    cap.open("rtsp://192.168.224.1:8554/webcam.h264");
    if (!cap.isOpened()) {
        std::cerr << "ERROR! Unable to open camera\n";
        return -1;
    }

    /* Create an instance of your implementation of IProcessFrame */
    std::vector<std::shared_ptr<IProcessFrame>> processors;
    processors.push_back(std::make_shared<FaceDetection>());
    processors.push_back(std::make_shared<GaussianBlur>());

    std::shared_ptr<IExportFrame> exportFramePtr;
    exportFramePtr = std::make_shared<ShowFrame>();

    std::cout << "Start grabbing" << std::endl
        << "Press any key to terminate" << std::endl;
    while(true) {
        cap.read(frame);

        if (frame.empty()) {
            std::cerr << "ERROR! blank frame grabbed\n";
            break;
        }
        for (auto& processor : processors) {
            processor->process(frame);
        }

        exportFramePtr->exportFrame(frame);
        if (cv::waitKey(5) >= 0)
            break;
    }
    return 0;
}
