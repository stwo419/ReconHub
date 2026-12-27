#pragma once
#include<sys/epoll.h>
#include<iostream>
#include <netinet/in.h>
#include<stdio.h>
#include<mutex>
#include<queue>
#include<fcntl.h>
#include<unistd.h>
#include <sys/stat.h>
#include <sys/types.h>
#include"./threadpool/threadPool.h"
#include"./sqliteclass/sqlclass.h"
#include"./protobuf/protobuf/taskProto.pb.h"
#include"./recon/reconclass.h"
#include <arpa/inet.h>
#include<map>
#include<sys/types.h>
class epollserver;

struct funcArgc
{
    int cfd;
    epollserver *epserver;
};

struct taskfuncArgc:public funcArgc
{
    taskProto::PbMsgpackage pkage;
    // int cfd;
    // epollserver *epserver;
};

struct recvStatemechain
{
    std::string buf;
    int fullsize;
    bool ifFullHead;//头接受完整为true
};

class epollserver
{
public:
    epollserver(int PORT);
    ~epollserver();

    void eventLoop();

private:
void epollCtlModOneshot(int cfd);
//net
    void setNonBlock(int &fd);
    void connectNewclient();
//任务函数
    static void recvDataTask(void* argc);
    static void recvInfoHandle(void* argc);
    static void* recyclePid(void* argc);
    void sendToClient(int cfd,taskProto::PbMsgpackage& pkage);
    bool pwriteFull(int wfd,const std::string &data,const off_t &offset);

    //创建好所有的目录，再插入数据库
    void task_submit(int cfd,taskProto::PbMsgpackage pkage,epollserver *epserver);
    void recvPhoto(int cfd,taskProto::PbMsgpackage pkage,epollserver *epserver);    
    void recvVideo(int cfd,taskProto::PbMsgpackage pkage,epollserver *epserver);    
    void refreash_list(int cfd,taskProto::PbMsgpackage pkage,epollserver *epserver);

    void task_submit_finish(int cfd,taskProto::PbMsgpackage pkage,epollserver *epserver);
    void get_model_req(int cfd,taskProto::PbMsgpackage pkage,epollserver *epserver);



    TaskInfo messageTaskinfoToTaskinfo(const taskProto::PbTaskInfo& pbti);
    taskProto::PbTaskInfo taskinfoToMessageTaskinfo(const TaskInfo& tttt);
    bool clientExit(int cfd);

    void coutTaskInfo(const TaskInfo &t);
    void coutMessageTaskInfo(const taskProto::PbTaskInfo &ttt);

private:
    int m_listenfd;
    int m_epfd;
    epoll_event events[256];

//线程池
    threadPool m_pool=10;

//数据库
    sqliteclass m_sqlite;
//状态机
    lockclass recvSMlock;
    std::unordered_map<int,recvStatemechain> umRecvStatMechain;
    std::unordered_map<int,lockclass> umSendLocker;
//重建的任务队列   用子进程重建
    std::queue<reconclass> m_queRecon;
    lockclass m_reconLock;
    pthread_t m_waiThreadPtid;
};