#pragma once

#include <opencv2/opencv.hpp>

class IExportFrame
{
public:
    virtual ~IExportFrame() = default;
    virtual bool exportFrame(cv::Mat& frame) = 0;
};
