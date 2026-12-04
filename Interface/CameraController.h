#pragma once

#include <QImage>
#include <QObject>
#include <QTimer>

#include "QtFrameGrabber.h"

class CameraController : public QObject
{
    Q_OBJECT

    Q_PROPERTY(QImage frame READ frame NOTIFY frameChanged)

    Q_PROPERTY(bool running READ isRunning NOTIFY runningChanged)
    Q_PROPERTY(bool connected READ isConnected NOTIFY connectedChanged)

    Q_PROPERTY(int requestedFps READ requestedFps WRITE setRequestedFps NOTIFY requestedFpsChanged)

    Q_PROPERTY(int timerTicks READ timerTicks NOTIFY statsChanged)
    Q_PROPERTY(int framesReceived READ framesReceived NOTIFY statsChanged)
    Q_PROPERTY(int measuredFps READ measuredFps NOTIFY statsChanged)
    Q_PROPERTY(double lastReadMs READ lastReadMs NOTIFY statsChanged)
    Q_PROPERTY(QString resolution READ resolution NOTIFY statsChanged)

public:
    explicit CameraController(QObject* parent = nullptr);

    QImage frame() const { return _frame; }
    bool isRunning() const;
    bool isConnected() const;
    int requestedFps() const { return _requestedFps; }
    void setRequestedFps(int fps);

    int timerTicks() const { return _timerTicks; }
    int framesReceived() const { return _framesReceived; }
    int measuredFps() const { return _measuredFps; }
    double lastReadMs() const { return _lastReadMs; }
    QString resolution() const;

public slots:
    // Public slots can be called directly from QML
    void start();
    void stop();
    void saveSnapshot();

signals:
    void frameChanged();
    void runningChanged();
    void connectedChanged();
    void requestedFpsChanged();
    void statsChanged();

    // Feeds the "Signals & slots log" panel in QML
    void logMessage(const QString& kind, const QString& text);

private slots:
    void requestFrame();     
    void updateMeasuredFps();
    void onDisconnected();   

private:
    static QImage matToQImage(const cv::Mat& mat);

    QtFrameGrabber _grabber;
    QTimer _frameTimer;     
    QTimer _statsTimer;     

    QImage _frame;
    int _requestedFps = 30;
    int _timerTicks = 0;
    int _framesReceived = 0;
    int _framesAtLastSecond = 0;
    int _measuredFps = 0;
    double _lastReadMs = 0.0;
};
