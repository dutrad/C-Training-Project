#include <opencv2/core.hpp>
#include <opencv2/videoio.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include <iostream>
#include <stdio.h>

#include "GaussianBlur.h"
#include "FaceDetection.h"

int main()
{
    int frameCount = 0;
    cv::Mat frame;
    cv::VideoCapture cap;
    cap.open("rtsp://172.31.16.1:8554/webcam.h264");
    if (!cap.isOpened()) {
        std::cerr << "ERROR! Unable to open camera\n";
        return -1;
    }

    std::shared_ptr<IProcessFrame> procFramePtr;
    /* Create an instance of your implementation of IProcessFrame */
    procFramePtr = std::make_shared<FaceDetection>();
 
    std::cout << "Start grabbing" << std::endl
        << "Press any key to terminate" << std::endl;
    while(true) {
        cap.read(frame);

        if (frame.empty()) {
            std::cerr << "ERROR! blank frame grabbed\n";
            break;
        }
        procFramePtr->process(frame);

        cv::imshow("Live", frame);
        if (cv::waitKey(5) >= 0)
            break;
    }
    return 0;
}
