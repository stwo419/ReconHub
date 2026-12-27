#ifndef NETWORK_H
#define NETWORK_H

#include <QObject>
#include <QQmlEngine>
#include <QTcpSocket>
#include <QString>
#include<QtEndian>
#include <QFile>
#include<mutex>
#include <QByteArray>
#include"protobuf/protocbuf.pb.h"
#include"stateMechain.h"

class NetWork : public QObject
{
    Q_OBJECT
public:
    explicit NetWork(QObject *parent = nullptr);
    void test();


signals:
    void tcpError();
    void tcpSuccess();
    void getFullMsg(taskProto::PbMsgpackage pkage);


public slots:
    void init();
    void recvData();
    void SendData(taskProto::PbMsgpackage pkage);


private:
    void getConfig();



private:
    QTcpSocket* m_tcpcocket=nullptr;
    QString m_ip;
    QString m_port;
    stateMechain recvStatMechain;

    std::mutex m_sendMtx;
};

#endif // NETWORK_H
