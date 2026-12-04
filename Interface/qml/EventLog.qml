import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

// A reusable component: a log that shows how QML and C++ talk to each other.
// Use it as   EventLog { id: eventLog }   and call   eventLog.add(kind, text)
GroupBox {
    id: root
    title: "Signals & slots log"

    // Colour for each kind of event
    readonly property var kindColors: ({
        "QML":       "#90caf9", // something happened in QML (click, toggle...)
        "QML->C++":  "#64b5f6", // QML called a C++ slot or wrote a C++ property
        "C++->QML":  "#81c784", // C++ emitted a signal that QML listens to
        "Qt signal": "#ffb74d", // a Qt object (QTimer, QTcpSocket) emitted a signal
        "info":      "#bdbdbd",
        "error":     "#e57373"
    })

    function add(kind, text) {
        logModel.append({
            "time": Qt.formatTime(new Date(), "hh:mm:ss.zzz"),
            "kind": kind,
            "message": text
        })
        if (logModel.count > 300) {
            logModel.remove(0)
        }
        logView.positionViewAtEnd()
    }

    ColumnLayout {
        anchors.fill: parent

        // ListView shows one "delegate" per entry of the model
        ListView {
            id: logView
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true
            spacing: 4
            model: ListModel { id: logModel }
            ScrollBar.vertical: ScrollBar { }

            delegate: RowLayout {
                width: logView.width
                spacing: 6

                Label {
                    Layout.alignment: Qt.AlignTop
                    text: model.time
                    color: "#9e9e9e"
                    font.pixelSize: 11
                }
                Label {
                    Layout.alignment: Qt.AlignTop
                    Layout.preferredWidth: 74
                    text: model.kind
                    color: root.kindColors[model.kind]
                    font.pixelSize: 11
                    font.bold: true
                }
                Label {
                    Layout.fillWidth: true
                    text: model.message
                    wrapMode: Text.Wrap
                    font.pixelSize: 11
                }
            }
        }

        RowLayout {
            Layout.fillWidth: true

            Label {
                Layout.fillWidth: true
                text: logModel.count + (logModel.count === 1 ? " event" : " events")
                opacity: 0.7
            }
            Button {
                text: "Clear"
                flat: true
                onClicked: logModel.clear()
            }
        }
    }
}
