#include "SaveFrame.h"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <sys/stat.h>

SaveFrame::SaveFrame(const std::string& directory, const std::string& prefix, const std::string& extension)
    : _directory(directory), _prefix(prefix), _extension(extension), _frameCount(0)
{
    ensureDirectoryExists();
    std::cout << "SaveFrame initialized - Directory: " << _directory 
              << ", Prefix: " << _prefix << ", Extension: " << _extension << std::endl;
}

void SaveFrame::exportFrame(cv::Mat& frame)
{
    if (frame.empty()) {
        std::cerr << "Warning: Empty frame, skipping save" << std::endl;
        return;
    }
    
    try {
        std::string filename = generateFilename();
        cv::imwrite(filename, frame);
        _frameCount++;

        
    } catch (const cv::Exception& e) {
        std::cerr << "OpenCV exception while saving frame: " << e.what() << std::endl;
    }
}

int SaveFrame::getFrameCount() const
{
    return _frameCount;
}

void SaveFrame::ensureDirectoryExists()
{
    // Create directory if it doesn't exist
    struct stat st = {0};
    if (stat(_directory.c_str(), &st) == -1) {
        if (mkdir(_directory.c_str(), 0755) == 0) {
            std::cout << "Created directory: " << _directory << std::endl;
        } else {
            std::cerr << "Warning: Could not create directory: " << _directory << std::endl;
        }
    }
}

std::string SaveFrame::generateFilename() const
{
    std::ostringstream oss;
    oss << _directory << "/" << _prefix << std::setfill('0') << std::setw(6) << _frameCount << _extension;
    return oss.str();
}