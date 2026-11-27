#include "TextGrabber.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <filesystem>

const std::string DEFAULT_EXTENSION = ".txt";
const std::string PREFIX = "frame_";

bool TextGrabber::start()
{
    if (!std::filesystem::exists(_directory)) {
        std::cerr << "Error: Directory does not exist: " << _directory << std::endl;
        return false;
    }
    return true;
}

bool TextGrabber::readFrame(cv::Mat &frame)
{
    std::string filename = generateFilename();
    std::ifstream inFile(filename, std::ios::binary);
    if (!inFile) {
        std::cerr << "Error: Could not open file: " << filename << std::endl;
        return false;
    }

    std::vector<uint8_t> serializedData((std::istreambuf_iterator<char>(inFile)), std::istreambuf_iterator<char>());
    inFile.close();

    try {
        _serializer->deserialize(frame, serializedData);
        _frameCount++;
    } catch (const cv::Exception& e) {
        std::cerr << "OpenCV exception while reading frame: " << e.what() << std::endl;
        return false;
    }

    return true;
}

inline std::string TextGrabber::generateFilename() const
{
    std::ostringstream oss;
    oss << _directory << "/" << PREFIX << std::setfill('0') << std::setw(6) << _frameCount << DEFAULT_EXTENSION;
    return oss.str();
}