import QtQuick 2.15
import QtQuick.Controls 2.15
import Camera 1.0 // gives us VideoItem, the C++ element registered in main.cpp

// The "camera screen": the live video plus a camera-style overlay.
// Because this file is called CameraView.qml, other QML files can use it as CameraView { }.
Rectangle {
    id: root
    color: "black"
    radius: 6
    clip: true

    // A custom property: whoever uses CameraView can turn the overlay on or off
    property bool showOverlay: true

    VideoItem {
        anchors.fill: parent
        // Property binding: when C++ emits frameChanged(), QML reads camera.frame
        // again and gives it to VideoItem, which then repaints.
        image: camera.frame
    }

    // Shown while no video is playing
    Label {
        anchors.centerIn: parent
        visible: !camera.running
        text: camera.connected ? "PAUSED" : "NO SIGNAL"
        color: "#e0e0e0"
        font.pixelSize: 36
        font.bold: true
        padding: 16
        background: Rectangle {
            color: "#b0000000" // semi-transparent black, readable over any frame
            radius: 6
        }
    }

    // ---------------- Camera overlay (100% QML, no C++) ----------------
    Item {
        anchors.fill: parent
        anchors.margins: 16
        visible: root.showOverlay && camera.running

        // Top-left: blinking red dot + "LIVE"
        Row {
            spacing: 8

            Rectangle {
                width: 14
                height: 14
                radius: 7
                color: "red"
                anchors.verticalCenter: parent.verticalCenter

                // A QML animation: fade out and in again, forever
                SequentialAnimation on opacity {
                    loops: Animation.Infinite
                    NumberAnimation { to: 0.2; duration: 600 }
                    NumberAnimation { to: 1.0; duration: 600 }
                }
            }

            Label {
                text: "LIVE"
                color: "white"
                font.pixelSize: 18
                font.bold: true
                style: Text.Outline
                styleColor: "black"
            }
        }

        // Top-right: date and time, updated by a QML Timer (the QML version of QTimer)
        Label {
            id: clock
            anchors.right: parent.right
            color: "white"
            font.pixelSize: 18
            style: Text.Outline
            styleColor: "black"

            Timer {
                interval: 1000
                running: true
                repeat: true
                triggeredOnStart: true
                onTriggered: clock.text = Qt.formatDateTime(new Date(), "yyyy-MM-dd  hh:mm:ss")
            }
        }

        // Bottom-left: frame information coming from C++
        Label {
            anchors.left: parent.left
            anchors.bottom: parent.bottom
            text: camera.resolution + "   " + camera.measuredFps + " FPS"
            color: "white"
            font.pixelSize: 14
            style: Text.Outline
            styleColor: "black"
        }
    }
}
