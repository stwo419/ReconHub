#include "msgdeal.h"
#include<QDebug>
#include <qvariant.h>
MsgDeal::MsgDeal(QObject *parent)
    : QObject{parent}
{}

void MsgDeal::init()
{

}

void MsgDeal::handleSubmit(taskProto::PbMsgpackage pkage)
{
    taskProto::PbTaskInfo tinf;
    if(false==tinf.ParsePartialFromString(pkage.data()))
    {
        return;
    }
    qDebug()<<tinf.task_id();
    ///
    ///可扩展为受到挥发报文之后就给qml显示当前的task_id
    ///
    emit this->refreshTaskReq();
}

void MsgDeal::handleRefreashModel(taskProto::PbMsgpackage pkage)
{
    taskProto::pbRefreashList list;
    if(false==list.ParsePartialFromString(pkage.data()))
    {
        return;
    }
    QVariantList varList;
    for(int i=0;i<list.task_id_size();++i)
    {
        QVariant variant=QString::fromStdString(list.task_id(i));
        varList.append(variant);
    }
    emit this->SigRefreashModel_resp(varList);
    qDebug()<<varList;
}

void MsgDeal::handleRefreashTask0(taskProto::PbMsgpackage pkage)
{
    taskProto::pbRefreashList list;
    if(false==list.ParsePartialFromString(pkage.data()))
    {
        return;
    }
    QVariantList varList;
    for(int i=0;i<list.task_id_size();++i)
    {
        QVariant variant=QString::fromStdString(list.task_id(i));
        varList.append(variant);
    }
    emit this->SigRefreashTask0_resp(varList);
    qDebug()<<varList;
}

void MsgDeal::handleGetModel(taskProto::PbMsgpackage pkage)
{
    taskProto::pbGetModel modelPiece;
    if(false==modelPiece.ParsePartialFromString(pkage.data()))
    {
        return;
    }
    QString modelPath=QString::fromStdString(modelPiece.task_id()+modelPiece.model_name());
    QFile file(modelPath);

    file.open(QIODeviceBase::WriteOnly);

    if(file.size()!=modelPiece.model_size())
    {
        file.resize(modelPiece.model_size());
    }

    file.seek(MAXPIECESIZE*(modelPiece.model_piece_no()-1));
    file.write(modelPiece.data().c_str());
    file.close();
}

void MsgDeal::handleGetModelFinish(taskProto::PbMsgpackage pkage)
{
    taskProto::pbGetModel modelPiece;
    if(false==modelPiece.ParsePartialFromString(pkage.data()))
    {
        return;
    }
    QString modelPath=QString::fromStdString(modelPiece.task_id()+modelPiece.model_name());

    emit showModel(modelPath);
}



void MsgDeal::dealWithMsg(taskProto::PbMsgpackage pkage)
{
    switch (pkage.msgtype()) {
    case taskProto::PbMsgType::TASK_SUBMIT_RESP:
        this->handleSubmit(pkage);
        break;
    case taskProto::PbMsgType::REFREASH_MODEL_LIST_RESP:
        this->handleRefreashModel(pkage);
        break;
    case taskProto::PbMsgType::REFREASH_TASK0_LIST_RESP:
        this->handleRefreashTask0(pkage);
        break;
    case taskProto::PbMsgType::GET_MODEL_RESP:
        this->handleGetModel(pkage);
        break;
    case taskProto::PbMsgType::Get_MODEL_FINISH:
        this->handleGetModelFinish(pkage);
        break;
    default:
        break;
    }
}
