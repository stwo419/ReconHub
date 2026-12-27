#include "fileworker.h"
#include<QDebug>

FileWorker::FileWorker(QObject *parent)
    : QObject{parent}
{}

void FileWorker::init()
{

}

void FileWorker::test()
{
    qDebug()<<"here is fileworker";
}

void FileWorker::submitTask(QString type, QString interval, QString quality)
{
    taskProto::PbTaskInfo tinfo;
    if(type=="视频")
        tinfo.set_input_type(1);
    else
        tinfo.set_input_type(0);
    tinfo.set_sample_interval(interval.toUInt());
    if(quality=="低")
        tinfo.set_quality_level(1);
    else if(quality=="高")
         tinfo.set_quality_level(3);
    else
        tinfo.set_quality_level(2);
    taskProto::PbMsgpackage pkage;
    pkage.set_msgtype(taskProto::PbMsgType::TASK_SUBMIT_REQ);
    pkage.set_data(tinfo.SerializePartialAsString());
    emit this->sendPkage(pkage);
    qDebug()<<tinfo.input_type()<<tinfo.sample_interval()<<tinfo.quality_level();
}

void FileWorker::refreashTask0_req()
{
    taskProto::PbMsgpackage pkage;
    pkage.set_msgtype(taskProto::PbMsgType::REFREASH_TASK0_LIST_REQ);
    pkage.set_data("1");
    emit this->sendPkage(pkage);
}

void FileWorker::refreashModel_req()
{
    taskProto::PbMsgpackage pkage;
    pkage.set_msgtype(taskProto::PbMsgType::REFREASH_MODEL_LIST_REQ);
    pkage.set_data("1");
    emit this->sendPkage(pkage);
}

void FileWorker::upLoadPhoto(QString taskId, QVariantList pathSet)
{
    this->piecePhotoAndSend(taskId,pathSet);
    taskProto::PbMsgpackage pkage;
    pkage.set_msgtype(taskProto::PbMsgType::TASK_SUBMIT_FINISH);
    pkage.set_data(taskId.toStdString());
    emit this->sendPkage(pkage);
}

void FileWorker::upLoadVedio(QString taskId, QVariantList pathSet)
{
    this->pieceVedioAndSend(taskId,pathSet);
    taskProto::PbMsgpackage pkage;
    pkage.set_msgtype(taskProto::PbMsgType::TASK_SUBMIT_FINISH);
    pkage.set_data(taskId.toStdString());
    emit this->sendPkage(pkage);
}

void FileWorker::getModel(QString tasId)
{
    taskProto::PbMsgpackage pkage;
    pkage.set_msgtype(taskProto::PbMsgType::GET_MODEL_REQ);
    pkage.set_data(tasId.toStdString());
    emit this->sendPkage(pkage);
}

void FileWorker::piecePhotoAndSend(QString taskId, QVariantList pathSet)
{
    QStringList StrPath=this->urlListToStringList(pathSet);
    for(int i=0;i<StrPath.size();++i)
    {
        QString path=StrPath[i];
        QFile file(path);
        if(false==file.open(QIODeviceBase::ReadOnly))
        {
            emit fileOpenFailed();
            return;
        }
        QByteArray data=file.readAll();

        uint pieceCount=file.size()/MAXPIECESIZE+(file.size()%MAXPIECESIZE==0?0:1);
        taskProto::pbPhotoInfo pi;
        pi.set_task_id(taskId.toStdString());
        pi.set_photo_name(path.right(path.length()-path.lastIndexOf("/")-1).toStdString());
        pi.set_photo_size(file.size());
        pi.set_photo_count(StrPath.size());
        pi.set_photo_no(i+1);
        pi.set_photo_piece_count(pieceCount);

        for(uint ofs=0;ofs<pieceCount;++ofs)
        {
            pi.set_photo_piece_no(ofs+1);
            QByteArray pieceData;
            uint needSize=MAXPIECESIZE;
            if(ofs==pieceCount-1)
                needSize=data.size()%MAXPIECESIZE;
            pieceData.resize(needSize);
            memcpy(pieceData.data(),data.data()+ofs*MAXPIECESIZE,needSize);
            pi.set_data(pieceData.toStdString());
            std::string pkageData=pi.SerializePartialAsString();
            taskProto::PbMsgpackage pkage;
            pkage.set_msgtype(taskProto::PbMsgType::PHOTO_SEND_REQ);
            pkage.set_data(pkageData);
            emit this->sendPkage(pkage);
        }
        file.close();
        qDebug()<<"Photo success upload:"<<path;
    }
}

void FileWorker::pieceVedioAndSend(QString taskId, QVariantList pathSet)
{
    QStringList StrPath=this->urlListToStringList(pathSet);
    for(int i=0;i<StrPath.size();++i)
    {
        QString path=StrPath[i];
        QFile file(path);
        if(false==file.open(QIODeviceBase::ReadOnly))
        {
            emit fileOpenFailed();
            return;
        }

        uint pieceCount=file.size()/MAXPIECESIZE+(file.size()%MAXPIECESIZE==0?0:1);
        taskProto::pbVideoInfo pv;
        pv.set_task_id(taskId.toStdString());
        pv.set_video_name(path.right(path.length()-path.lastIndexOf("/")-1).toStdString());
        pv.set_video_size(file.size());
        pv.set_video_piece_count(pieceCount);

        uint hasRead=0;
        uint fullSize=file.size();
        uint pieceNo=1;

        while(hasRead<fullSize)
        {
            QByteArray pieceData;
            uint needRead=MAXPIECESIZE;
            if(pieceNo==pieceCount)
                needRead=file.size()%MAXPIECESIZE;

            pieceData=file.read(needRead);
            hasRead+=pieceData.size();

            pv.set_video_piece_no(pieceNo);
            ++pieceNo;
            pv.set_data(pieceData.toStdString());

            taskProto::PbMsgpackage pkage;
            pkage.set_msgtype(taskProto::PbMsgType::VIDEO_SEND_REQ);
            pkage.set_data(pv.SerializePartialAsString());

            emit this->sendPkage(pkage);
        }
        file.close();
        qDebug()<<"Vedio success upload:"<<path;
    }
}

QStringList FileWorker::urlListToStringList(QVariantList &variant) {
    QStringList list;
    for(const QVariant& temp:variant)
    {
        QUrl tUrl=temp.toUrl();
        list.push_back(tUrl.toLocalFile());
    }
    return list;
}
