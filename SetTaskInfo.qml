import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Window {
    id: setTaskInfoDialog
    width: 360
    height: 240
    flags: Qt.Dialog
    modality: Qt.ApplicationModal

    // 暴露给外部读取的结果
    readonly property alias type: combo1.currentText
    readonly property alias interval: combo2.currentText
    readonly property alias quality: combo3.currentText

    // Window 没有自带的 accepted/rejected，需要自己定义
    signal accepted()
    signal rejected()

    function accept() {
        accepted()
        close()
    }

    function reject() {
        rejected()
        close()
    }

    GridLayout {
        anchors.top: parent.top
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.topMargin: 30
        columns: 2
        rowSpacing: 10
        columnSpacing: 8

        Text { text: "重建文件类型:" }
        ComboBox {
            id: combo1
            model: ["图片", "视频"]
            onCurrentTextChanged: {
                combo2.enabled = (currentText !== "图片")
            }
        }

        Text { text: "视频抽帧间隙（秒）:" }
        ComboBox {
            id: combo2
            enabled: combo1.currentText !== "图片"
            editable: true
            model: ["1", "3", "5"]
            currentIndex: 0
            validator: RegularExpressionValidator {
                regularExpression: /[0-9]*/
            }
        }

        Text { text: "重建质量选择:" }
        ComboBox {
            id: combo3
            model: ["低", "中（默认）", "高"]
            currentIndex: 1
        }
    }

    Row {
        anchors.bottom: parent.bottom
        anchors.right: parent.right
        anchors.margins: 8
        spacing: 8

        Button {
            text: "确定"
            onClicked: setTaskInfoDialog.accept()
        }
        Button {
            text: "取消"
            onClicked: setTaskInfoDialog.reject()
        }
    }
}