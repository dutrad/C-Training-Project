#include "CameraController.h"

#include <QDateTime>
#include <QDir>
#include <QElapsedTimer>

#include "Base64Serializer.h"

CameraController::CameraController(QObject* parent)
    : QObject(parent)
    , _grabber(std::make_shared<Base64Serializer>())
{
    // ---- Connecting signals to slots ------------------------------------
    // Each time the timer ticks it emits timeout(), and Qt calls requestFrame().
    connect(&_frameTimer, &QTimer::timeout, this, &CameraController::requestFrame);

    connect(&_statsTimer, &QTimer::timeout, this, &CameraController::updateMeasuredFps);
    _statsTimer.start(1000);

    connect(&_grabber, &QTcpSocket::connected, this, [this]() {
        emit logMessage("Qt signal", "QTcpSocket::connected() -> lambda in CameraController");
        emit connectedChanged();
    });

    connect(&_grabber, &QTcpSocket::disconnected, this, &CameraController::onDisconnected);
}

bool CameraController::isRunning() const
{
    return _frameTimer.isActive();
}

bool CameraController::isConnected() const
{
    return _grabber.state() == QAbstractSocket::ConnectedState;
}

void CameraController::setRequestedFps(int fps)
{
    fps = qBound(1, fps, 60);
    if (fps == _requestedFps) {
        return;
    }

    _requestedFps = fps;
    _frameTimer.setInterval(1000 / _requestedFps); // also works while the timer is running
    emit logMessage("QML->C++", QString("requestedFps = %1 (Q_PROPERTY WRITE)").arg(fps));
    emit requestedFpsChanged();
}

QString CameraController::resolution() const
{
    if (_frame.isNull()) {
        return "-";
    }
    return QString("%1 x %2").arg(_frame.width()).arg(_frame.height());
}

void CameraController::start()
{
    emit logMessage("QML->C++", "start() slot called");
    if (isRunning()) {
        return;
    }

    if (!isConnected()) {
        emit logMessage("info", "Connecting to FrameSrc...");
        if (!_grabber.start()) {
            _grabber.abort();
            emit logMessage("error", "Connection failed. Is FrameSrc running?");
            return;
        }
    }

    _frameTimer.start(1000 / _requestedFps);
    emit logMessage("Qt signal", QString("QTimer started: timeout() -> requestFrame() every %1 ms")
                                     .arg(_frameTimer.interval()));

    emit runningChanged();
    emit logMessage("C++->QML", "runningChanged() emitted, QML bindings update");
}

void CameraController::stop()
{
    emit logMessage("QML->C++", "stop() slot called");
    if (!isRunning()) {
        return;
    }

    _frameTimer.stop();
    emit runningChanged();
    emit logMessage("C++->QML", "runningChanged() emitted, QML bindings update");
}

void CameraController::saveSnapshot()
{
    emit logMessage("QML->C++", "saveSnapshot() slot called");
    if (_frame.isNull()) {
        emit logMessage("error", "No frame to save yet");
        return;
    }

    const QString fileName = QDir::current().absoluteFilePath(
        "snapshot_" + QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss") + ".png");

    if (_frame.save(fileName)) {
        emit logMessage("info", "Saved " + fileName);
    } else {
        emit logMessage("error", "Could not save " + fileName);
    }
}

void CameraController::requestFrame()
{
    _timerTicks++;

    // readFrame() sends "GET_FRAME" to FrameSrc and waits for the answer.
    // While it waits, this thread (the GUI thread) can do nothing else:
    // that is what "blocking" means. The UI shows how long it took.
    QElapsedTimer stopwatch;
    stopwatch.start();

    cv::Mat mat;
    const bool ok = _grabber.readFrame(mat);

    _lastReadMs = stopwatch.nsecsElapsed() / 1e6;

    if (ok) {
        _frame = matToQImage(mat);
        if (_framesReceived == 0) {
            emit logMessage("C++->QML", "First frame! frameChanged() is now emitted for every frame");
        }
        _framesReceived++;
        emit frameChanged(); // the VideoItem in QML is bound to "frame" and repaints
    }

    emit statsChanged();
}

void CameraController::updateMeasuredFps()
{
    _measuredFps = _framesReceived - _framesAtLastSecond;
    _framesAtLastSecond = _framesReceived;
    emit statsChanged();
}

void CameraController::onDisconnected()
{
    emit logMessage("Qt signal", "QTcpSocket::disconnected() -> onDisconnected()");
    emit logMessage("error", "FrameSrc closed the connection (or is not running)");
    _frameTimer.stop();
    emit connectedChanged();
    emit runningChanged();
}

// OpenCV and Qt store images differently, so we convert cv::Mat -> QImage.
QImage CameraController::matToQImage(const cv::Mat& mat)
{
    switch (mat.type()) {
    case CV_8UC1: // grayscale (FrameSrc converts frames to gray)
        // copy() because the QImage would otherwise point into the cv::Mat's memory
        return QImage(mat.data, mat.cols, mat.rows, static_cast<int>(mat.step),
                      QImage::Format_Grayscale8).copy();
    case CV_8UC3: // colour: OpenCV uses BGR order, Qt expects RGB
        return QImage(mat.data, mat.cols, mat.rows, static_cast<int>(mat.step),
                      QImage::Format_RGB888).rgbSwapped();
    default:
        return QImage();
    }
}
