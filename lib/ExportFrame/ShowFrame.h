#pragma once

#include <IExportFrame.h>

class ShowFrame : public IExportFrame
{
public:
    ShowFrame() = default;
    virtual ~ShowFrame() = default;
    virtual bool exportFrame(cv::Mat& frame) override;
};
