#include "IFrameReader.h"

#include <string>

class CVGrabber : public IFrameReader {
public:
    CVGrabber(const std::string file_path);
    virtual bool start() override;
    virtual bool readFrame(cv::Mat& frame) override;

private:
    std::string _filePath;
    cv::VideoCapture _vCapture;
};
