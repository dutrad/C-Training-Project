#include "IExportFrame.h"

#include <QTcpServer>
#include <QTcpSocket>

#include "SafeQueue.hpp"
#include "ISerializer.h"

#include <memory>

class QtFrameServer : public QTcpServer, public IExportFrame {
    Q_OBJECT
public:
    QtFrameServer(const std::shared_ptr<ISerializer>& serializer, QObject* parent = nullptr, quint16 port = 12345);
    virtual bool exportFrame(cv::Mat& frame) override;

    void waitConnection();

private slots:
    void onNewConnection();
    void onReadyRead();

private:
    std::mutex _frameMutex;
    cv::Mat _lastFrame;
    std::shared_ptr<ISerializer> _serializer;
    std::shared_ptr<QTcpSocket> _socketConn;
};
