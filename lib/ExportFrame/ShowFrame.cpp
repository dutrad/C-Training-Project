#include "ShowFrame.h"

bool ShowFrame::exportFrame(cv::Mat &frame)
{
    cv::imshow("Live", frame);
    return (cv::waitKey(5) < 0);
}
