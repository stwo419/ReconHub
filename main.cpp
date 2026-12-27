#pragma once
#include<iostream>
#include"./epollserver.h"
#include"./sqliteclass/sqlclass.h"


using namespace std;

int main(int argc,char* argv[])
{
    //改变目录到project
    if(0!=chdir("/home/stwo/_mycoding/workspace/newproject"))
    {
        log::getInstance()->writeLog("failed chdir: cant chdir to /home/stwo/_mycoding/workspace/newproject");
        return 0;
    }

    epollserver server(7911);
    server.eventLoop();
    
    // sqliteclass sql;
    // TaskInfo t=sql.selectById("20261226_162822");
    // reconclass recon(t);
    // if(false==recon.run())
    // {
    //     return -1;
    // }
    // std::cout<<"recon "<<t.task_id<<" success"<<std::endl;
   
    return 0;
}