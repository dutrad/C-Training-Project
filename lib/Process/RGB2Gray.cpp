#include "RGB2Gray.h"

void RGB2Gray::init()
{
    std::cout << "RGB2Gray init" << std::endl;
}

void RGB2Gray::process(cv::Mat &frame)
{
    cv::cvtColor(frame, frame, cv::COLOR_RGB2GRAY);
}
