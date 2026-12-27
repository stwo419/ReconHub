#include "qmlInterface.h"

QmlInterface::QmlInterface(QObject *parent)
    : QObject{parent}
{
    mNetThraed=new QThread(this);
    mNetWork=new NetWork;
    mNetWork->moveToThread(mNetThraed);
    //给net线程里面的对象设置start和finish相关的槽函数
    conInitDel<NetWork>(mNetThraed,mNetWork);

    mFileDealThraed=new QThread(this);
    mFileWorker=new FileWorker;
    mFileWorker->moveToThread(mFileDealThraed);
    conInitDel<FileWorker>(mFileDealThraed,mFileWorker);

    mMsgDealThraed=new QThread(this);
    mMsgDealWork=new MsgDeal;
    mMsgDealWork->moveToThread(mMsgDealThraed);
    conInitDel<MsgDeal>(mMsgDealThraed,mMsgDealWork);

    this->connectSet();

    mFileDealThraed->start();
    mNetThraed->start();
    mMsgDealThraed->start();
}

template<class T>
void QmlInterface::conInitDel(QThread *thread, T* obj)
{
    connect(thread,&QThread::started,
            obj,&T::init,
            Qt::QueuedConnection);
    connect(thread,&QThread::finished,
            obj,&T::deleteLater);
}

QmlInterface::~QmlInterface()
{
    if(mNetThraed&&mNetThraed->isRunning())
    {
        mNetThraed->exit();
        mNetThraed->wait();
    }
    if(mFileDealThraed&&mFileDealThraed->isRunning())
    {
        mFileDealThraed->exit();
        mFileDealThraed->wait();
    }
    if(mMsgDealThraed&&mMsgDealThraed->isRunning())
    {
        mMsgDealThraed->exit();
        mMsgDealThraed->wait();
    }
}

void QmlInterface::test()
{
    emit this->getModel("20261226_162822");
}

void QmlInterface::connectSet()
{
    connect(this,&QmlInterface::testnet,
            mNetWork,&NetWork::test,
            Qt::QueuedConnection);

    // connect(this,&QmlInterface::testFileUrl,
    //         mFileWorker,&FileWorker::pieceVedioAndSend,
    //         Qt::QueuedConnection);

    connect(this,&QmlInterface::testFile,[=](){
        taskProto::PbMsgpackage pkage;
        pkage.set_data("hello msgdeal");
        emit testMsg(pkage);
            });
    connect(this,&QmlInterface::testMsg,
            mMsgDealWork,&MsgDeal::dealWithMsg
            );
//以上为测试
    connect(mFileWorker,&FileWorker::sendPkage,
            mNetWork,&NetWork::SendData,
            Qt::QueuedConnection);//filedeal把文件打包为taskProto::PbMsgpackage pkage之后就通知networker发送

    connect(mNetWork,&NetWork::getFullMsg,
            mMsgDealWork,&MsgDeal::dealWithMsg,
            Qt::QueuedConnection);  //接收到完整消息之后就通知msgdeal执行

    connect(this,&QmlInterface::submitTasReq,
            mFileWorker,&FileWorker::submitTask,
            Qt::QueuedConnection);
//以下为刷新列表
    connect(mMsgDealWork,&MsgDeal::SigRefreashModel_resp,
            this,&QmlInterface::refreashModel_resp,
            Qt::QueuedConnection);//无qml接取
    connect(mMsgDealWork,&MsgDeal::SigRefreashTask0_resp,
            this,&QmlInterface::refreashTask0_resp,
            Qt::QueuedConnection);//无qml接取
    connect(this,&QmlInterface::refreashTask0_req,
            mFileWorker,&FileWorker::refreashTask0_req,
            Qt::QueuedConnection);
    connect(this,&QmlInterface::refreashModel_req,
            mFileWorker,&FileWorker::refreashModel_req,
            Qt::QueuedConnection);
    connect(mMsgDealWork,&MsgDeal::refreshTaskReq,
            mFileWorker,&FileWorker::refreashTask0_req,
            Qt::QueuedConnection);
//以上为刷新列表

    connect(this,&QmlInterface::upLoadPhoto,
            mFileWorker,&FileWorker::upLoadPhoto,
            Qt::QueuedConnection);
    connect(this,&QmlInterface::upLoadVedio,
            mFileWorker,&FileWorker::upLoadVedio,
            Qt::QueuedConnection);
    connect(this,&QmlInterface::getModel,
            mFileWorker,&FileWorker::getModel,
            Qt::QueuedConnection);
    connect(mMsgDealWork,&MsgDeal::showModel,
            this,&QmlInterface::showModel,
            Qt::QueuedConnection);
    /* connect(,,
               ,,
               Qt::QueuedConnection);
    */


}