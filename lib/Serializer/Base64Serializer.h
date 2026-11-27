#pragma once

#include "ISerializer.h"

class Base64Serializer : public ISerializer
{
public:
    virtual ~Base64Serializer() = default;
    virtual void serialize(std::vector<uint8_t>& data, const cv::Mat& frame) override;
    virtual void deserialize(cv::Mat& frame, const std::vector<uint8_t>& data) override;
};
