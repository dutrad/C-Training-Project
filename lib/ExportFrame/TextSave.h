#pragma once

#include "IExportFrame.h"
#include "ISerializer.h"
#include <memory>
#include <string>

class TextSave : public IExportFrame {
public:
    TextSave(const std::string& directory = "frames", const std::string& prefix = "frame_", const std::shared_ptr<ISerializer>& serializer = nullptr);
    virtual bool exportFrame(cv::Mat& frame) override;

private:
    std::string _directory;
    std::string _prefix;
    uint64_t _frameCount;

    void ensureDirectoryExists();
    
    inline std::string generateFilename() const;

    std::shared_ptr<ISerializer> _serializer;
};