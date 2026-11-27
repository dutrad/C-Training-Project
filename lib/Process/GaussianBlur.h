#include "IProcessFrame.h"

class GaussianBlur : public IProcessFrame
{
public:
    ~GaussianBlur() override {
        std::cout << "GaussianBlur destructor" << std::endl;
    }
    virtual void init() override;
    virtual void process(cv::Mat& frame) override;
};
