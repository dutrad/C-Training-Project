#pragma once

#include "WorkerThread.h"
#include <opencv2/opencv.hpp>
#include <string>

class ISerializer : public WorkerThread<cv::Mat>
{
public:
    ISerializer(const std::string &path = "");
    virtual ~ISerializer() = default;

    virtual std::string serialize(const cv::Mat &image) = 0;
    virtual cv::Mat deserialize(const std::string &data) = 0;

    void execute(cv::Mat &item) override;

protected:
    std::string _path;
    uint64_t _frameCount;
};