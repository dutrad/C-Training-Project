#include "QtFrameServer.h"

#include <iostream>

QtFrameServer::QtFrameServer(const std::shared_ptr<ISerializer> &serializer, QObject *parent, quint16 port)
    : QTcpServer(parent), _serializer(serializer)
{
    if (this->listen(QHostAddress::Any, port)) {
        std::cout  << "Server started on port " << port << std::endl;
    } else {
        std::cout  << "ERROR! Unable to start server on port" << port << std::endl;
    }
    connect(this, &QtFrameServer::newConnection, this, &QtFrameServer::onNewConnection);
}

bool QtFrameServer::exportFrame(cv::Mat &frame)
{
    std::lock_guard<std::mutex> lock(_frameMutex);
    _lastFrame = frame;
    return true;
}

void QtFrameServer::waitConnection()
{
    this->waitForNewConnection(50000);
}

void QtFrameServer::onNewConnection()
{
    _socketConn = std::shared_ptr<QTcpSocket>(this->nextPendingConnection());
    connect(_socketConn.get(), &QTcpSocket::readyRead, this, &QtFrameServer::onReadyRead);
    std::cout << "New connection established" << std::endl;
}

void QtFrameServer::onReadyRead()
{
    auto requestBuffer = _socketConn->readAll();
    if (!requestBuffer.contains('\n')) {
        return;
    }

    std::vector<uint8_t> serializedData;
    _frameMutex.lock();
    _serializer->serialize(serializedData, _lastFrame);
    _frameMutex.unlock();

    const uint32_t size = static_cast<uint32_t>(serializedData.size());
    const std::array<uint8_t, 4> sizeHeader = {
        static_cast<uint8_t>((size >> 24) & 0xff),
        static_cast<uint8_t>((size >> 16) & 0xff),
        static_cast<uint8_t>((size >> 8) & 0xff),
        static_cast<uint8_t>(size & 0xff)
    };
    _socketConn->write(reinterpret_cast<const char*>(sizeHeader.data()), sizeHeader.size());
    _socketConn->write(reinterpret_cast<const char*>(serializedData.data()), static_cast<qint64>(serializedData.size()));
}
