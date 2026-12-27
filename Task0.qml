import QtQuick
import QtQuick.Layouts
import QtQuick.Controls.Basic
import QtQuick.Dialogs



Item {
    id:m_item

    signal taskSubmit()

    property var items: []

    function task0RefreashList(newitems){
       // m_listmodel.clear()

        for(let i=0;i<newitems.length;++i){
            m_listmodel.append({name:newitems[i]})
        }
        items=newitems
    }

    SplitView {
        anchors.fill: parent
        orientation: Qt.Horizontal

        Rectangle {
            SplitView.minimumWidth: 100
            SplitView.maximumWidth: 200
            SplitView.preferredWidth: 100
            color:"black"
            ListView {
                id: llList
                anchors.fill:parent
                model: ListModel {
                    id:m_listmodel
                    ListElement{name:"asd"}
                }
                delegate: ItemDelegate {
                    width: ListView.view.width
                    text: name
                    highlighted: ListView.isCurrentItem
                    onClicked:{
                        llList.currentIndex = index
                        m_rightView.currentIndex=index
                    }
                }
            }
        }

        Rectangle {
            SplitView.fillWidth: true
            color: "black"
            StackLayout{
                id:m_rightView
                anchors.fill: parent
                currentIndex: 0

            }
        }
    }

    FileDialog{
        id:m_filedialog
        fileMode: FileDialog.OpenFiles
        nameFilters: ["图片文件 (*.jpg *.jpeg *.png)",
                      "所有文件 (*)"]
        onAccepted: {
            //qmlIntf.testFileUrl(m_listmodel,selectedFiles)
        }
    }
}
