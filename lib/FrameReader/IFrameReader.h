#pragma once

#include <opencv2/opencv.hpp>

class IFrameReader
{
public:
    virtual ~IFrameReader() = default;
    virtual bool start() = 0;
    virtual bool readFrame(cv::Mat& frame) = 0;
};
