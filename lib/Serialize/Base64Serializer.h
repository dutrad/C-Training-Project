#pragma once

#include "ISerializer.h"
#include <string>
#include <vector>
#include <sstream>
#include <iomanip>

class Base64Serializer : public ISerializer
{
public:
    Base64Serializer(const std::string &path = "") : ISerializer(path) {}
    ~Base64Serializer() override = default;
    std::string serialize(const cv::Mat& image) override;
    cv::Mat deserialize(const std::string& data) override;

private:
    static std::string base64Encode(const std::vector<uchar>& data);
    static std::vector<uchar> base64Decode(const std::string& encoded);
    static std::string extractJsonValue(const std::string& json, const std::string& key);
};
