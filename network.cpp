#include "network.h"
#include<QDebug>

NetWork::NetWork(QObject *parent)
{

    this->m_tcpcocket=new QTcpSocket(this);

    connect(m_tcpcocket, &QTcpSocket::connected, this, [](){
        qDebug() << "==== Qt 连接成功 ====";
    });
    connect(m_tcpcocket, &QTcpSocket::errorOccurred, this, [this](){
        qDebug() << "==== Qt socket 错误 ====" << m_tcpcocket->errorString();
        emit this->tcpError();
    });

    connect(m_tcpcocket, &QTcpSocket::readyRead, this, &NetWork::recvData);
}

void NetWork::test()
{
    taskProto::PbMsgpackage pkage;
    pkage.set_msgtype(taskProto::PbMsgType::TASK_SUBMIT_FINISH);
    pkage.set_data("hello server");
    this->SendData(pkage);
}

void NetWork::init()
{
    recvStatMechain.curStat=ENUMSTATEMECHAIN::RECV_HEAD;
    recvStatMechain.full=sizeof(uint);
    recvStatMechain.data.clear();

    this->getConfig();
    this->m_tcpcocket->connectToHost(m_ip,m_port.toInt());
    qDebug()<<m_ip<<m_port.toInt();
}

void NetWork::recvData()
{
    while(m_tcpcocket->bytesAvailable()!=0)
    {
        char cabuf[BUFSIZE];
        uint remain=recvStatMechain.full-recvStatMechain.data.size();
        int n=m_tcpcocket->read(cabuf,std::min(remain,BUFSIZE));
        if(n>0)
        {
            recvStatMechain.data.append(cabuf,n);
            if(recvStatMechain.curStat==ENUMSTATEMECHAIN::RECV_HEAD
                    &&recvStatMechain.data.size()==recvStatMechain.full)
            {
                uint bagsize;
                memcpy(&bagsize,recvStatMechain.data.data(),recvStatMechain.full);
                bagsize=qFromBigEndian<uint>(&bagsize);

                recvStatMechain.curStat=ENUMSTATEMECHAIN::RECV_body;
                recvStatMechain.data.clear();
                recvStatMechain.full=bagsize;
            }
            else if(recvStatMechain.curStat==ENUMSTATEMECHAIN::RECV_body
                       &&recvStatMechain.data.size()==recvStatMechain.full)
            {
                taskProto::PbMsgpackage pkage;
                if(false==pkage.ParsePartialFromString(recvStatMechain.data))
                {
                    qDebug()<<"parse error";
                }//反序列化结束且失败
                else
                {
                    emit this->getFullMsg(pkage);
                }//反序列化结束且成功

                recvStatMechain.curStat=ENUMSTATEMECHAIN::RECV_HEAD;
                recvStatMechain.data.clear();
                recvStatMechain.full=sizeof(uint);
            }
        }
        else
        {
            break;
        }
    }
}

void NetWork::SendData(taskProto::PbMsgpackage pkage)
{
    //RAII锁结束时自动释放
    std::lock_guard<std::mutex> guard(m_sendMtx);

    std::string bagfull;
    std::string str=pkage.SerializeAsString();
    const uint pkageFull=str.size();
    uint netHead=qToBigEndian(pkageFull);
    bagfull.append(reinterpret_cast<const char *>(&netHead),sizeof(netHead));
    bagfull+=str;
    // qDebug()<<pkageFull<<str<<pkage.data().size();
    ssize_t hassend=0;
    while(hassend<bagfull.size())
    {
        int remain=bagfull.size()-hassend;
        ssize_t n=m_tcpcocket->write(bagfull.data(),remain);
        if(n>=0)
            hassend+=n;
        else
            break;
        if(hassend>=bagfull.size())
            break;
    }

}

void NetWork::getConfig()
{
    QFile file(":/config.config");
    if(false==file.open(QIODeviceBase::ReadOnly))
    {
        qDebug("error");
    }
    QByteArray data=file.readLine();
    this->m_ip=data.left(data.indexOf(" "));
    this->m_port=data.right(data.length()-data.indexOf(" ")-1);

}
