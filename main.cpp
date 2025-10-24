#include <opencv2/core.hpp>
#include <opencv2/videoio.hpp>
#include <iostream>
#include <stdio.h>
#include <vector>

#include "GaussianBlur.h"
#include "FaceDetection.h"
#include "ShowFrame.h"
#include "SaveVideo.h"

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

    /* Create an instance of your implementation of IProcessFrame */
    std::vector<std::shared_ptr<IProcessFrame>> procVec;
    procVec.push_back(std::make_shared<FaceDetection>());
    procVec.push_back(std::make_shared<GaussianBlur>());

    /* Create an instance of your implementation of IExportFrame */
    std::vector<std::shared_ptr<IExportFrame>> exportVec;
    auto frameSize = cv::Size((int)cap.get(cv::CAP_PROP_FRAME_WIDTH),
                              (int)cap.get(cv::CAP_PROP_FRAME_HEIGHT));
    int fps = (int)cap.get(cv::CAP_PROP_FPS);
    exportVec.push_back(std::make_shared<SaveVideo>(frameSize, 10, "output.avi"));
    exportVec.push_back(std::make_shared<ShowFrame>());

    std::cout << "Start grabbing" << std::endl
        << "Press any key to terminate" << std::endl;
    while(true) {
        cap.read(frame);

        if (frame.empty()) {
            std::cerr << "ERROR! blank frame grabbed\n";
            break;
        }

        // Apply all processing steps
        for (auto& processor : procVec) {
            processor->process(frame);
        }

        // Export the processed frame
        for (auto& exporter : exportVec) {
            exporter->exportFrame(frame);
        }

        // Exit on any key press
        if (cv::waitKey(5) >= 0)
            break;
    }
    return 0;
}
