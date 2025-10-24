#pragma once

#include "IExportFrame.h"

class SaveVideo : public IExportFrame {
public:
    SaveVideo(cv::Size frameSize, int fps, const std::string& filename);
    virtual void exportFrame(cv::Mat& frame) override;
private:
    cv::VideoWriter _videoWriter;
};