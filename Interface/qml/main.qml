import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

// The main window. It puts together:
//   - CameraView  (CameraView.qml): the live video with a camera-style overlay
//   - the controls on the right (buttons, slider, switch)
//   - EventLog    (EventLog.qml):   a log that shows Qt's signals and slots at work
//
// "camera" is the C++ CameraController object, exposed in main.cpp.
ApplicationWindow {
    id: window
    width: 1280
    height: 760
    minimumWidth: 960
    minimumHeight: 600
    visible: true
    title: "Camera Viewer - Qt/QML demo"

    // Handling a C++ signal in QML: every time CameraController emits
    // logMessage(kind, text), this function runs.
    Connections {
        target: camera
        function onLogMessage(kind, text) {
            eventLog.add(kind, text)
        }
    }

    Component.onCompleted: eventLog.add("info", "QML loaded. Start FrameSrc, then press Start.")

    RowLayout {
        anchors.fill: parent
        anchors.margins: 12
        spacing: 12

        // ---------------- Left: the camera screen ----------------
        CameraView {
            Layout.fillWidth: true
            Layout.fillHeight: true
            // A binding between two QML items: no C++ involved
            showOverlay: overlaySwitch.checked
        }

        // ---------------- Right: controls and "under the hood" ----------------
        ColumnLayout {
            Layout.preferredWidth: 380
            Layout.maximumWidth: 380
            Layout.fillHeight: true
            spacing: 12

            GroupBox {
                title: "Camera"
                Layout.fillWidth: true

                ColumnLayout {
                    anchors.fill: parent

                    RowLayout {
                        spacing: 8
                        Rectangle {
                            width: 12
                            height: 12
                            radius: 6
                            // Binding: the colour follows the C++ property "connected"
                            color: camera.connected ? "#66bb6a" : "#ef5350"
                        }
                        Label {
                            text: camera.connected ? "Connected to FrameSrc" : "Not connected"
                        }
                    }

                    RowLayout {
                        Layout.fillWidth: true

                        Button {
                            Layout.fillWidth: true
                            text: camera.running ? "Stop" : "Start"
                            highlighted: true
                            onClicked: {
                                // Calling a C++ slot from QML
                                if (camera.running) {
                                    eventLog.add("QML", "Button clicked() -> calling camera.stop()")
                                    camera.stop()
                                } else {
                                    eventLog.add("QML", "Button clicked() -> calling camera.start()")
                                    camera.start()
                                }
                            }
                        }

                        Button {
                            Layout.fillWidth: true
                            text: "Snapshot"
                            enabled: camera.framesReceived > 0
                            onClicked: camera.saveSnapshot()
                        }
                    }
                }
            }

            GroupBox {
                title: "Settings"
                Layout.fillWidth: true

                ColumnLayout {
                    anchors.fill: parent

                    Label {
                        text: "Requested frame rate: " + camera.requestedFps + " FPS"
                    }

                    Slider {
                        Layout.fillWidth: true
                        from: 1
                        to: 60
                        stepSize: 1
                        value: camera.requestedFps           // C++ -> QML (binding)
                        onMoved: camera.requestedFps = value // QML -> C++ (property write)
                    }

                    Switch {
                        id: overlaySwitch
                        text: "Camera overlay"
                        checked: true
                        onToggled: eventLog.add("QML", "Switch toggled() -> overlay "
                                                + (checked ? "on" : "off") + " (pure QML, no C++)")
                    }
                }
            }

            GroupBox {
                title: "Under the hood"
                Layout.fillWidth: true

                ColumnLayout {
                    anchors.fill: parent

                    // Each value is a Q_PROPERTY of the C++ CameraController.
                    // When C++ emits statsChanged(), these labels update by themselves.
                    GridLayout {
                        columns: 2
                        columnSpacing: 16

                        Label { text: "QTimer timeout() emitted" }
                        Label { text: camera.timerTicks; font.bold: true }

                        Label { text: "frameChanged() emitted" }
                        Label { text: camera.framesReceived; font.bold: true }

                        Label { text: "Measured frame rate" }
                        Label { text: camera.measuredFps + " FPS"; font.bold: true }

                        Label { text: "readFrame() blocked the GUI" }
                        Label { text: camera.lastReadMs.toFixed(1) + " ms"; font.bold: true }

                        Label { text: "Frame size" }
                        Label { text: camera.resolution; font.bold: true }
                    }

                    Label {
                        Layout.fillWidth: true
                        wrapMode: Text.WordWrap
                        font.pixelSize: 12
                        opacity: 0.7
                        text: "These numbers are C++ Q_PROPERTYs. QML re-reads them whenever their NOTIFY signal is emitted."
                    }
                }
            }

            EventLog {
                id: eventLog
                Layout.fillWidth: true
                Layout.fillHeight: true
            }
        }
    }
}
