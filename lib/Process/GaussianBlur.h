#pragma once

#include "IProcessFrame.h"

class GaussianBlur : public IProcessFrame
{
public:
    virtual void process(cv::Mat& frame) override;
};
