#pragma once

#include <opencv2/opencv.hpp>

class IProcessFrame
{
public:
    virtual ~IProcessFrame() = default;
    virtual void process(cv::Mat& frame) = 0;
};
