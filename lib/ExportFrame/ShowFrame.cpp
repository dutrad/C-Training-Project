#include "ShowFrame.h"

void ShowFrame::exportFrame(cv::Mat &frame)
{
    cv::imshow("Live", frame);
}