#include"log.h"


    log::log(){this->m_errorPath="errorLog.txt";};
    log::~log(){};
    std::string log::getTimeYY_mm_dd()
    {
        time_t now=time(NULL);
        tm *tm=localtime(&now);
        char buf[32];
        snprintf(buf,sizeof(buf),
                "%d-%d-%d %d:%d:%d",
                tm->tm_year+1900,tm->tm_mon+1,tm->tm_mday,
                tm->tm_hour,tm->tm_min,tm->tm_sec
                );
        std::string s(buf);
        return s;
    }
    bool log::writetime(int fd)
    {
        std::string timenow=this->getTimeYY_mm_dd();
        timenow+="\n";
        write(fd,timenow.c_str(),timenow.length());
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
    std::string path=t.log_file_path;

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