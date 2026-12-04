#pragma once

#include "IFrameReader.h"

#include <QTcpSocket>

#include <memory>

#include "ISerializer.h"

class QtFrameGrabber : public QTcpSocket, public IFrameReader {
    Q_OBJECT
public:
    QtFrameGrabber(const std::shared_ptr<ISerializer>& serializer, QObject* parent = nullptr, uint16_t port = 12345)
    : QTcpSocket(parent), _serializer(serializer), _port(port) {}
    virtual bool start() override;
    virtual bool readFrame(cv::Mat& frame) override;

private:
    uint16_t _port;
    std::shared_ptr<ISerializer> _serializer;
};
