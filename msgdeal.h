#ifndef MSGDEAL_H
#define MSGDEAL_H

#include <QObject>
#include<QFile>
#include"protobuf/protocbuf.pb.h"
#include"stateMechain.h"

class MsgDeal : public QObject
{
    Q_OBJECT
public:
    explicit MsgDeal(QObject *parent = nullptr);
    void init();
    void handleSubmit(taskProto::PbMsgpackage pkage);
    void handleRefreashModel(taskProto::PbMsgpackage pkage);
    void handleRefreashTask0(taskProto::PbMsgpackage pkage);
    void handleGetModel(taskProto::PbMsgpackage pkage);
    void handleGetModelFinish(taskProto::PbMsgpackage pkage);

signals:
    void refreshTaskReq();

    void SigRefreashTask0_resp(QVariantList list);
    void SigRefreashModel_resp(QVariantList list);
    void showModel(QString modelPath);
public slots:
    void dealWithMsg(taskProto::PbMsgpackage pkage);
};



#endif // MSGDEAL_H
