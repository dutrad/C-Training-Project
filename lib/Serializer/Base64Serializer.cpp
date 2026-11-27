#include "Base64Serializer.h"

#include "base64.h"

void Base64Serializer::serialize(std::vector<uint8_t> &data, const cv::Mat &frame)
{
    if (frame.empty()) {
        data.clear();
        return;
    }

    std::vector<uint8_t> imageBytes;
    if (!cv::imencode(".jpg", frame, imageBytes)) {
        data.clear();
        return;
    }

    const std::string raw(imageBytes.begin(), imageBytes.end());
    const std::string encoded = base64_encode(raw);
    data.assign(encoded.begin(), encoded.end());
}

void Base64Serializer::deserialize(cv::Mat &frame, const std::vector<uint8_t> &data)
{
    frame.release();
    if (data.empty()) {
        return;
    }

    const std::string encoded(data.begin(), data.end());
    const std::string decoded = base64_decode(encoded);
    const std::vector<uint8_t> imageBytes(decoded.begin(), decoded.end());

    frame = cv::imdecode(imageBytes, cv::IMREAD_UNCHANGED);
}
