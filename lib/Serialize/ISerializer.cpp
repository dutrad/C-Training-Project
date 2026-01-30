#include "ISerializer.h"
#include <filesystem>
#include <iostream>

ISerializer::ISerializer(const std::string &path)
    : _path(path), _frameCount(0)
{
    if (!_path.empty())
    {
        if (!std::filesystem::exists(_path))
        {
            if (std::filesystem::create_directories(_path))
            {
                std::cout << "Created directory: " << _path << std::endl;
            }
            else
            {
                std::cerr << "Error: Could not create directory: " << _path << std::endl;
            }
        }
    }
}

void ISerializer::execute(cv::Mat &item)
{
    serialize(item);
};