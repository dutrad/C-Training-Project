#pragma once

#include <QImage>
#include <QQuickPaintedItem>

// A custom QML element written in C++.
//
// main.cpp registers it with qmlRegisterType<VideoItem>(...), and after that
// QML can use it like any built-in element:
//
//     import Camera 1.0
//     VideoItem { image: camera.frame }
//
class VideoItem : public QQuickPaintedItem
{
    Q_OBJECT
    Q_PROPERTY(QImage image READ image WRITE setImage NOTIFY imageChanged)

public:
    explicit VideoItem(QQuickItem* parent = nullptr);

    QImage image() const { return _image; }
    void setImage(const QImage& image);

    // Qt calls paint() whenever the item has to be redrawn (after update()).
    void paint(QPainter* painter) override;

signals:
    void imageChanged();

private:
    QImage _image;
};
