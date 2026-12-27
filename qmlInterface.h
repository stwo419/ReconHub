#ifndef QMLINTERFACE_H
#define QMLINTERFACE_H

#include <QObject>
#include <QQmlEngine>
#include<QThread>
#include "network.h"
#include "fileworker.h"
#include"msgdeal.h"

class QmlInterface : public QObject
{
    Q_OBJECT
    QML_ELEMENT
public:
    explicit QmlInterface(QObject *parent = nullptr);
    ~QmlInterface();
    Q_INVOKABLE void test();

    template<class T>
    inline void conInitDel(QThread* thread,T* obj);
    inline void connectSet();
signals:
    void testnet();
    void testFile();
    void testMsg(taskProto::PbMsgpackage pkage);
    void testFileUrl(QString taskId,QVariantList pathSet);

    void submitTasReq(QString type,QString interval,QString quality);
    void refreashTask0_resp(QVariantList resplist);
    void refreashModel_resp(QVariantList resplist);
    void refreashTask0_req();
    void refreashModel_req();
    void getModel(QString taskId);
    void showModel(QString modelPath);

    void upLoadPhoto(QString taskId,QVariantList pathSet);
    void upLoadVedio(QString taskId,QVariantList pathSet);
private:
    QThread* mFileDealThraed=nullptr;
    FileWorker* mFileWorker=nullptr;

    QThread* mNetThraed=nullptr;
    NetWork* mNetWork=nullptr;

    QThread* mMsgDealThraed=nullptr;
    MsgDeal* mMsgDealWork=nullptr;
};

#endif // QMLINTERFACE_H
