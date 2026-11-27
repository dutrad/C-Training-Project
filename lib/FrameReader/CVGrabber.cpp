#include "CVGrabber.h"

CVGrabber::CVGrabber(const std::string file_path) : _filePath(file_path)
{
}

bool CVGrabber::start()
{
    _vCapture.open(_filePath);
    if (!_vCapture.isOpened())
    {
        std::cerr << "ERROR! Unable to open camera\n";
        return false;
    }
    return true;
}

bool CVGrabber::readFrame(cv::Mat &frame)
{
    if (!_vCapture.isOpened())
    {
        std::cerr << "ERROR! Camera not opened\n";
        return false;
    }
    if (!_vCapture.read(frame))
    {
        frame.release();
        _vCapture.set(cv::CAP_PROP_POS_FRAMES, 0);
    }
    return true;
}
