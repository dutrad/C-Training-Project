#include "VideoItem.h"

#include <QPainter>

VideoItem::VideoItem(QQuickItem* parent)
    : QQuickPaintedItem(parent)
{
    // Colour of the empty area around the video (like a camera screen)
    setFillColor(Qt::black);
}

void VideoItem::setImage(const QImage& image)
{
    _image = image;
    emit imageChanged();
    update(); // ask Qt to call paint() again
}

void VideoItem::paint(QPainter* painter)
{
    if (_image.isNull()) {
        return;
    }

    // Scale the frame to fit the item while keeping its aspect ratio,
    // and center it.
    const QSizeF frameSize = QSizeF(_image.size()).scaled(size(), Qt::KeepAspectRatio);
    const QRectF target((width() - frameSize.width()) / 2.0,
                        (height() - frameSize.height()) / 2.0,
                        frameSize.width(),
                        frameSize.height());

    painter->setRenderHint(QPainter::SmoothPixmapTransform);
    painter->drawImage(target, _image);
}
