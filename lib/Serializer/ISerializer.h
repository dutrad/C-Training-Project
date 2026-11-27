#pragma once

#include <opencv2/opencv.hpp>

#include <vector>

class ISerializer
{
public:
    virtual ~ISerializer() = default;
    virtual void serialize(std::vector<uint8_t>& data, const cv::Mat& frame) = 0;
    virtual void deserialize(cv::Mat& frame, const std::vector<uint8_t>& data) = 0;
};
