#include "GaussianBlur.h"

void GaussianBlur::init()
{
    std::cout << "GaussianBlur init" << std::endl;
}

void GaussianBlur::process(cv::Mat &frame)
{
    cv::GaussianBlur(frame, frame, cv::Size(5, 5), 0);
}
