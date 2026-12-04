#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>

#include "CameraController.h"
#include "VideoItem.h"

int main(int argc, char** argv)
{
    QCoreApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QGuiApplication app(argc, argv);

    qmlRegisterType<VideoItem>("Camera", 1, 0, "VideoItem");

    CameraController camera;

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty("camera", &camera);
    engine.load(QUrl(QStringLiteral("qrc:/qml/main.qml")));
    if (engine.rootObjects().isEmpty()) {
        return -1;
    }


    return app.exec();
}
