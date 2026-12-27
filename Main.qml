import QtQuick
import QtQuick.Layouts
import QtQuick.Controls.Basic
import QtQuick.Dialogs
import recon_3D

ApplicationWindow {
    id: window
    width: 640
    height: 480
    minimumWidth: 200
    minimumHeight: 250
    visible: true
    title: qsTr("recon 3D model")

    property bool lightMode: Application.styleHints.colorScheme === Qt.Light
    property color reallyDark: "#1f1f1f"
    property color dark: "#262626"
    property color reallyLight: "#e7e7e7"
    property color light: "#e0e0e0"

    //连接失败弹窗
    Window {
            id: tipWin
            width: 200
            height: 100
            visible: false
            modality: Qt.ApplicationModal
            Text {
                anchors.centerIn: parent
                text: qsTr("连接错误")
            }
        }

    QmlInterface{
        id: qmlIntf
        onRefreashTask0_resp:{
            task0.task0RefreashList(resplist)
        }
        onRefreashModel_resp:{
            task0.task0RefreashList(resplist)
        }
    }

    SetTaskInfo{
        id:sti
        onAccepted: {
            qmlIntf.submitTasReq(type,interval,quality)
        }
    }

    SplitView {
        anchors.fill: parent
        orientation: Qt.Horizontal

        Rectangle {
            SplitView.minimumWidth: 50
            SplitView.maximumWidth: 50
            SplitView.preferredWidth: 50
            color:"black"
            ListView {
                id: llList
                anchors.fill:parent
                model: ListModel {
                    ListElement { name: "欢迎"; color: "black" }
                    ListElement { name: "任务"; color: "red" }
                    ListElement { name: "模型"; color: "blue" }
                }
                delegate: ItemDelegate {
                    width: ListView.view.width
                    text: name
                    highlighted: ListView.isCurrentItem
                    onClicked:{
                        llList.currentIndex = index
                        rightView.currentIndex=index
                    }
                }
            }
        }

        Rectangle {
            SplitView.fillWidth: true
            color: "black"
            StackLayout{
                id:rightView
                anchors.fill: parent
                currentIndex: 0
                Text{
                    id:m_text
                    anchors.fill: parent
                    anchors.centerIn: parent
                    text: "welcome"
                    color: "red"
                }


                Task0{
                    id:task0
                }

                ReconModel{

                }
            }
        }
    }

    // Button {
    //     id:btn1
    //     width: 100
    //     height: 100
    //     anchors.right: parent.right
    //     text: "test net"
    //     onClicked: {
    //         qmlIntf.testnet()      //测试代码
    //     }
    // }

    // Button {
    //     width: 100
    //     height: 100
    //     anchors.right: parent.right
    //     anchors.top:btn1.bottom
    //     text: "test fileworker"
    //     onClicked: {
    //         qmlIntf.testFile()      //测试代码
    //     }
    // }

    // Button {
    //     width: 100
    //     height: 100
    //     text: "test"
    //     onClicked: {
    //         sti.show()      //测试代码
    //     }
    // }

    //连接失败弹窗

    Connections {
        target: qmlIntf
        onTcpError: {
        tipWin.visible = true
        Qt.quit()
        }
    }
}
