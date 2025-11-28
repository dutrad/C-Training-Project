#include "SaveVideo.h"

SaveVideo::SaveVideo(cv::Size frameSize, int fps, const std::string &filename)
{
    _videoWriter.open(filename, cv::VideoWriter::fourcc('M', 'J', 'P', 'G'), fps, frameSize);
}

bool SaveVideo::exportFrame(cv::Mat &frame)
{
    if (_videoWriter.isOpened()) {
        _videoWriter.write(frame);
    }
    return false;
}