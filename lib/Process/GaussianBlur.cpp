#include "GaussianBlur.h"

void GaussianBlur::process(cv::Mat &frame)
{
    cv::GaussianBlur(frame, frame, cv::Size(15, 15), 0);
}
