#include "QtFrameGrabber.h"

#include <cstdint>
#include <iostream>
#include <limits>
#include <stdexcept>

namespace {
bool readExact(QTcpSocket& socket, char* buffer, qint64 size)
{
    qint64 bytesRead = 0;
    while (bytesRead < size) {
        if (socket.bytesAvailable() == 0 && !socket.waitForReadyRead()) {
            return false;
        }

        const qint64 count = socket.read(buffer + bytesRead, size - bytesRead);
        if (count <= 0) {
            return false;
        }
        bytesRead += count;
    }
    return true;
}
}

bool QtFrameGrabber::start()
{
    this->connectToHost("localhost", _port);
    if (this->waitForConnected()) {   // optional blocking call
        std::cout << "Connected to host: " << _port << std::endl;
    }
    else {
        std::cout << "Unable to connect to host at port: " << _port << std::endl; 
        return false;
    }
    return true;
}

bool QtFrameGrabber::readFrame(cv::Mat &frame)
{
    if (!_serializer) {
        std::cerr << "No frame serializer is configured" << std::endl;
        return false;
    }

    static const char request[] = "GET_FRAME\n";
    this->write(request, sizeof(request) - 1);

    uint8_t sizeHeader[4];
    if (!readExact(*this, reinterpret_cast<char*>(sizeHeader), sizeof(sizeHeader))) {
        std::cerr << "Failed to read frame size" << std::endl;
        return false;
    }
    const uint32_t dataSize =
        (static_cast<uint32_t>(sizeHeader[0]) << 24) |
        (static_cast<uint32_t>(sizeHeader[1]) << 16) |
        (static_cast<uint32_t>(sizeHeader[2]) << 8) |
        static_cast<uint32_t>(sizeHeader[3]);
    if (dataSize == 0 || dataSize > static_cast<uint32_t>(std::numeric_limits<int>::max())) {
        std::cerr << "Received an invalid frame size" << std::endl;
        return false;
    }

    std::vector<uint8_t> data(dataSize);
    if (!readExact(*this, reinterpret_cast<char*>(data.data()), data.size())) {
        std::cerr << "Failed to read serialized frame" << std::endl;
        return false;
    }


    _serializer->deserialize(frame, data);
    return !frame.empty();
}
