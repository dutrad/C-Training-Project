#pragma once

#include "IExportFrame.h"

class ShowFrame : public IExportFrame {
public:
    virtual void exportFrame(cv::Mat& frame) override;
};