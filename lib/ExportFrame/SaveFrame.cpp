#include "SaveFrame.h"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <filesystem>

SaveFrame::SaveFrame(const std::string& directory, const std::string& prefix, const std::string& extension)
    : _directory(directory), _prefix(prefix), _extension(extension), _frameCount(0)
{
    ensureDirectoryExists();
    std::cout << "SaveFrame initialized - Directory: " << _directory 
              << ", Prefix: " << _prefix << ", Extension: " << _extension << std::endl;
}

bool SaveFrame::exportFrame(cv::Mat& frame)
{
    if (frame.empty()) {
        std::cerr << "Warning: Empty frame, skipping save" << std::endl;
        return false;
    }
    
    try {
        std::string filename = generateFilename();
        cv::imwrite(filename, frame);
        _frameCount++;

        
    } catch (const cv::Exception& e) {
        std::cerr << "OpenCV exception while saving frame: " << e.what() << std::endl;
    }

    return false;
}

int SaveFrame::getFrameCount() const
{
    return _frameCount;
}

void SaveFrame::ensureDirectoryExists()
{
    // Create directory if it doesn't exist
    if (!std::filesystem::exists(_directory)) {
        if (std::filesystem::create_directories(_directory)) {
            std::cout << "Created directory: " << _directory << std::endl;
        } else {
            std::cerr << "Error: Could not create directory: " << _directory << std::endl;
        }
    }
}

inline std::string SaveFrame::generateFilename() const
{
    std::ostringstream oss;
    oss << _directory << "/" << _prefix << std::setfill('0') << std::setw(6) << _frameCount << _extension;
    return oss.str();
}
