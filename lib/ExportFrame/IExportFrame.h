#pragma once

#include <opencv2/opencv.hpp>

class IExportFrame
{
public:
    virtual ~IExportFrame() = default;
    virtual void exportFrame(cv::Mat& frame) = 0;
};
