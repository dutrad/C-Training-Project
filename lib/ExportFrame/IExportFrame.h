#pragma once

#include <opencv2/opencv.hpp>
#include "WorkerThread.h"

class IExportFrame : public WorkerThread<cv::Mat>
{
public:
    virtual ~IExportFrame() = default;
    virtual bool exportFrame(cv::Mat& frame) = 0;
    virtual void execute(cv::Mat& item) override { if(exportFrame(item)) this->setStopFlag(); };
};
