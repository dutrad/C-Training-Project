#pragma once

#include "IExportFrame.h"
#include <string>

class SaveFrame : public IExportFrame {
public:
    SaveFrame(const std::string& directory = "frames", const std::string& prefix = "frame_", const std::string& extension = ".jpg");
    virtual bool exportFrame(cv::Mat& frame) override;
    
    // Get the number of frames saved so far
    int getFrameCount() const;

private:
    std::string _directory;
    std::string _prefix;
    std::string _extension;
    int _frameCount;

    void ensureDirectoryExists();
    
    inline std::string generateFilename() const;
};