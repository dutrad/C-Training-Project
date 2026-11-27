#pragma once

#include <IProcessFrame.h>

class RGB2Gray : public IProcessFrame
{
public:
    ~RGB2Gray() override {
        std::cout << "RGB2Gray destructor" << std::endl;
    }
    virtual void init() override;
    virtual void process(cv::Mat& frame) override;
};
