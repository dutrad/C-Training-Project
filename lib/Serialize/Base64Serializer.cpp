#include "Base64Serializer.h"
#include <stdexcept>
#include <algorithm>
#include <fstream>

// Base64 encoding table
static const std::string base64_chars =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
    "abcdefghijklmnopqrstuvwxyz"
    "0123456789+/";

std::string Base64Serializer::base64Encode(const std::vector<uchar> &data)
{
    std::string ret;
    int i = 0;
    int j = 0;
    uchar char_array_3[3];
    uchar char_array_4[4];
    size_t in_len = data.size();
    const uchar *bytes_to_encode = data.data();

    while (in_len--)
    {
        char_array_3[i++] = *(bytes_to_encode++);
        if (i == 3)
        {
            char_array_4[0] = (char_array_3[0] & 0xfc) >> 2;
            char_array_4[1] = ((char_array_3[0] & 0x03) << 4) + ((char_array_3[1] & 0xf0) >> 4);
            char_array_4[2] = ((char_array_3[1] & 0x0f) << 2) + ((char_array_3[2] & 0xc0) >> 6);
            char_array_4[3] = char_array_3[2] & 0x3f;

            for (i = 0; (i < 4); i++)
                ret += base64_chars[char_array_4[i]];
            i = 0;
        }
    }

    if (i)
    {
        for (j = i; j < 3; j++)
            char_array_3[j] = '\0';

        char_array_4[0] = (char_array_3[0] & 0xfc) >> 2;
        char_array_4[1] = ((char_array_3[0] & 0x03) << 4) + ((char_array_3[1] & 0xf0) >> 4);
        char_array_4[2] = ((char_array_3[1] & 0x0f) << 2) + ((char_array_3[2] & 0xc0) >> 6);

        for (j = 0; (j < i + 1); j++)
            ret += base64_chars[char_array_4[j]];

        while ((i++ < 3))
            ret += '=';
    }

    return ret;
}

std::vector<uchar> Base64Serializer::base64Decode(const std::string &encoded_string)
{
    size_t in_len = encoded_string.size();
    int i = 0;
    int j = 0;
    int in_ = 0;
    uchar char_array_4[4], char_array_3[3];
    std::vector<uchar> ret;

    while (in_len-- && (encoded_string[in_] != '='))
    {
        if (!isalnum(encoded_string[in_]) && encoded_string[in_] != '+' && encoded_string[in_] != '/')
        {
            in_++;
            continue;
        }

        char_array_4[i++] = encoded_string[in_];
        in_++;
        if (i == 4)
        {
            for (i = 0; i < 4; i++)
                char_array_4[i] = base64_chars.find(char_array_4[i]);

            char_array_3[0] = (char_array_4[0] << 2) + ((char_array_4[1] & 0x30) >> 4);
            char_array_3[1] = ((char_array_4[1] & 0xf) << 4) + ((char_array_4[2] & 0x3c) >> 2);
            char_array_3[2] = ((char_array_4[2] & 0x3) << 6) + char_array_4[3];

            for (i = 0; (i < 3); i++)
                ret.push_back(char_array_3[i]);
            i = 0;
        }
    }

    if (i)
    {
        for (j = 0; j < i; j++)
            char_array_4[j] = base64_chars.find(char_array_4[j]);

        char_array_3[0] = (char_array_4[0] << 2) + ((char_array_4[1] & 0x30) >> 4);
        char_array_3[1] = ((char_array_4[1] & 0xf) << 4) + ((char_array_4[2] & 0x3c) >> 2);

        for (j = 0; (j < i - 1); j++)
            ret.push_back(char_array_3[j]);
    }

    return ret;
}

std::string Base64Serializer::extractJsonValue(const std::string &json, const std::string &key)
{
    std::string searchKey = "\"" + key + "\"";
    size_t keyPos = json.find(searchKey);
    if (keyPos == std::string::npos)
    {
        throw std::runtime_error("Key '" + key + "' not found in JSON");
    }

    size_t colonPos = json.find(':', keyPos);
    if (colonPos == std::string::npos)
    {
        throw std::runtime_error("Invalid JSON format");
    }

    // Skip whitespace after colon
    size_t valueStart = colonPos + 1;
    while (valueStart < json.size() && std::isspace(json[valueStart]))
    {
        valueStart++;
    }

    // Check if value is a string (quoted) or number
    size_t valueEnd;
    if (json[valueStart] == '"')
    {
        // String value
        valueStart++;
        valueEnd = json.find('"', valueStart);
        if (valueEnd == std::string::npos)
        {
            throw std::runtime_error("Invalid JSON string");
        }
        return json.substr(valueStart, valueEnd - valueStart);
    }
    else
    {
        // Number value
        valueEnd = json.find_first_of(",}", valueStart);
        if (valueEnd == std::string::npos)
        {
            throw std::runtime_error("Invalid JSON format");
        }
        std::string value = json.substr(valueStart, valueEnd - valueStart);
        // Trim whitespace
        value.erase(value.find_last_not_of(" \n\r\t") + 1);
        return value;
    }
}

std::string Base64Serializer::serialize(const cv::Mat &image)
{
    if (image.empty())
    {
        throw std::runtime_error("Cannot serialize empty image");
    }

    // Encode image to PNG format in memory
    std::vector<uchar> buffer;
    std::vector<int> params = {cv::IMWRITE_PNG_COMPRESSION, 9};

    if (!cv::imencode(".png", image, buffer, params))
    {
        throw std::runtime_error("Failed to encode image to PNG");
    }

    // Convert to base64
    std::string base64Data = base64Encode(buffer);

    // Create JSON
    std::ostringstream json;
    json << "{\n";
    json << "  \"width\": " << image.cols << ",\n";
    json << "  \"height\": " << image.rows << ",\n";
    json << "  \"channels\": " << image.channels() << ",\n";
    json << "  \"type\": " << image.type() << ",\n";
    json << "  \"format\": \"png\",\n";
    json << "  \"encoding\": \"base64\",\n";
    json << "  \"data\": \"" << base64Data << "\"\n";
    json << "}";

    _frameCount++;
    if (!_path.empty())
    {
        std::ofstream outFile(_path + "/frame_" + std::to_string(_frameCount) + ".json");
        if (!outFile.is_open())
        {
            throw std::runtime_error("Failed to open file for writing: " + _path);
        }
        outFile << json.str();
        outFile.close();
    }

    return json.str();
}

cv::Mat Base64Serializer::deserialize(const std::string &data)
{
    try
    {
        // Extract base64 data from JSON
        std::string base64Data = extractJsonValue(data, "data");

        // Decode base64
        std::vector<uchar> buffer = base64Decode(base64Data);

        // Decode image from buffer
        cv::Mat image = cv::imdecode(buffer, cv::IMREAD_UNCHANGED);

        if (image.empty())
        {
            throw std::runtime_error("Failed to decode image from buffer");
        }

        return image;
    }
    catch (const std::exception &e)
    {
        throw std::runtime_error(std::string("Deserialization failed: ") + e.what());
    }
}
