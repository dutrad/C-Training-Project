#include "TextSave.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <filesystem>

const std::string DEFAULT_EXTENSION = ".txt";

TextSave::TextSave(const std::string& directory, const std::string& prefix, const std::shared_ptr<ISerializer>& serializer)
    : _directory(directory), _prefix(prefix), _frameCount(0), _serializer(serializer)
{
    ensureDirectoryExists();
    std::cout << "TextSave initialized - Directory: " << _directory 
              << ", Prefix: " << _prefix << ", Extension: " << DEFAULT_EXTENSION << std::endl;
}

bool TextSave::exportFrame(cv::Mat& frame)
{
    if (frame.empty()) {
        std::cerr << "Warning: Empty frame, skipping save" << std::endl;
        return false;
    }
    
    try {
        std::vector<uint8_t> serializedData;
        _serializer->serialize(serializedData, frame);

        std::string filename = generateFilename();
        std::ofstream outFile(filename, std::ios::binary);
        outFile.write(reinterpret_cast<const char*>(serializedData.data()), serializedData.size());
        outFile.close();
        _frameCount++;
    } catch (const cv::Exception& e) {
        std::cerr << "OpenCV exception while saving frame: " << e.what() << std::endl;
        return false;
    }

    return true;
}

void TextSave::ensureDirectoryExists()
{
    if (!std::filesystem::exists(_directory)) {
        if (std::filesystem::create_directories(_directory)) {
            std::cout << "Created directory: " << _directory << std::endl;
        } else {
            std::cerr << "Error: Could not create directory: " << _directory << std::endl;
        }
    }
}

inline std::string TextSave::generateFilename() const
{
    std::ostringstream oss;
    oss << _directory << "/" << _prefix << std::setfill('0') << std::setw(6) << _frameCount << DEFAULT_EXTENSION;
    return oss.str();
}
