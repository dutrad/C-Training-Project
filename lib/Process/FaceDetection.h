#pragma once

#include "IProcessFrame.h"

class FaceDetection : public IProcessFrame {
public:
    virtual void process(cv::Mat& frame) override;
};