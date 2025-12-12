#include <opencv2/core.hpp>
#include <opencv2/videoio.hpp>
#include <iostream>
#include <stdio.h>
#include <memory>

#include "ShowFrame.h"

int main()
{
    cv::Mat frame;
    cv::VideoCapture cap;
    cap.open("processed_frames/frame_%06d.jpg");
    if (!cap.isOpened()) {
        std::cerr << "ERROR! Unable to open camera\n";
        return -1;
    }

    std::unique_ptr<ShowFrame> showFrame = std::make_unique<ShowFrame>();
    showFrame->start();
    while (!showFrame->isFinished()){
        cap.read(frame);
        if (frame.empty()) {
            std::cerr << "ERROR! blank frame grabbed\n";
            break;
        }
        showFrame->push(frame);
    }

    return 0;
}