import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material
import QtQuick.Layouts
ApplicationWindow {
    id: win
    width: 1050; height: 720; minimumWidth: 680; minimumHeight: 480
    visible: true; title: "Linux Gaming Diagnostics"; color: "#101013"
    Material.theme: Material.Dark
    Material.accent: theme.accent
    Shortcut { sequence: "Ctrl+Q"; onActivated: Qt.quit() }
    Shortcut { sequence: "Ctrl+R"; onActivated: backend.refresh() }
    ColumnLayout { anchors.fill: parent; anchors.margins: 20; spacing: 12
        Label { text: "Linux Gaming Diagnostics"; font.pixelSize: 26; font.bold: true; Layout.fillWidth: true }
    RowLayout { Layout.fillWidth: true
        Button { text: qsTr("Scan again"); onClicked: backend.refresh() }
        TextField { id: logPath; Layout.fillWidth: true; placeholderText: qsTr("Absolute Proton or Wine log path") }
        Button { text: qsTr("Inspect log"); onClicked: backend.inspectLog(logPath.text) }
    }
    ListView { id: list; Layout.fillWidth: true; Layout.fillHeight: true; clip: true; model: backend.findings
        delegate: Rectangle { required property string modelData; required property int index; width: list.width; height: Math.max(42, line.implicitHeight+16); color: index % 2 ? "#202024" : "#17171b"
            Label { id: line; text: modelData; anchors.fill: parent; anchors.margins: 8; wrapMode: Text.WrapAnywhere }
        }
    }
    RowLayout { Layout.fillWidth: true
        TextField { id: reportPath; Layout.fillWidth: true; placeholderText: qsTr("Absolute report path") }
        Button { text: qsTr("Export path-redacted report"); onClicked: backend.exportReport(reportPath.text) }
    }
        Label { objectName: "status"; text: backend.status; Layout.fillWidth: true; wrapMode: Text.Wrap; color: theme.accent }
    }
}
