#pragma once

#include <opencv2/opencv.hpp>

class IProcessFrame
{
public:
    virtual ~IProcessFrame() = default;
    virtual void init() {
        std::cout << "IProcessFrame init" << std::endl;
    };
    virtual void process(cv::Mat& frame) = 0;
};
