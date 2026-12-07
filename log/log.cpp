#include"log.h"


    log::log(){this->m_errorPath="errorLog.txt";};
    log::~log(){};
    bool log::writetime(int fd)
    {
        time_t now=time(NULL);
        char *buf=ctime(&now);
        write(fd,buf,strlen(buf));
        return true;
    }

    log* log::getInstance()
    {
        static log mylog;
        return &mylog;
    }

    bool log::writeLog(std::string location)
    {
        locker.lock();
        int fd=open(this->m_errorPath.c_str(),O_WRONLY|O_APPEND|O_CREAT,0644);
        if(fd<0)
            throw std::exception();
        
        std::string logmsg;

        writetime(fd);

        logmsg="    ";
        logmsg+=location;
        logmsg+="\n";

        write(fd,logmsg.c_str(),logmsg.length());

        if(close(fd)!=0)    throw std::exception();

        locker.unlock();
        return true;
    }

bool log::writeTaskLog(const TaskInfo &t)
{
    std::string path="./taskResource/"+t.task_id+"/"+t.task_id+"_TaskLog.txt";

    int fd=open(path.c_str(),O_WRONLY|O_APPEND|O_CREAT,0644);
    if(fd<0)
    {
        log::getInstance()->writeLog("failed open Log");
        return false;
    }
    
    std::string logmsg;

    log::getInstance()->writetime(fd);

    logmsg="    ";
    switch(t.state)
    {
        case 0:logmsg+="task wait";
            break;
        case 1:logmsg+="task working";
            break;
        case 2:logmsg+="task success";
            break;
        case 3:logmsg+="task failed";
            break;
        default:
            break;
    }
    logmsg+="\n";

    write(fd,logmsg.c_str(),logmsg.length());

    if(close(fd)!=0)    throw std::exception();
    else return true;

}