#pragma once

#include "IExportFrame.h"

class ShowFrame : public IExportFrame {
public:
    virtual bool exportFrame(cv::Mat& frame) override;
};