#ifndef FILEWORKER_H
#define FILEWORKER_H

#include <QObject>
#include<QFile>
#include<QVariantList>
#include<QUrl>
#include<QByteArray>
#include<QStringList>
#include<QTimer>
#include"protobuf/protocbuf.pb.h"
#include"stateMechain.h"

class FileWorker : public QObject
{
    Q_OBJECT
public:
    explicit FileWorker(QObject *parent = nullptr);

signals:
    void sendPkage(taskProto::PbMsgpackage pkage);
    void fileOpenFailed();
public slots:
    void test();

    void init();
    void submitTask(QString type,QString interval,QString quality);

    void refreashTask0_req();
    void refreashModel_req();

    void upLoadPhoto(QString taskId,QVariantList pathSet);
    void upLoadVedio(QString taskId,QVariantList pathSet);

    void getModel(QString tasId);

private:
    void piecePhotoAndSend(QString taskId,QVariantList pathSet);
    void pieceVedioAndSend(QString taskId,QVariantList pathSet);
    QStringList urlListToStringList(QVariantList &variant);

};

#endif // FILEWORKER_H
