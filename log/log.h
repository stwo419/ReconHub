#pragma once
#include <unistd.h>
#include <fcntl.h>
#include"../lockclass/lockclass.h"
#include<string.h>
#include<string>
#include<ctime>
#include<iostream>
#include"../taskclass/taskclass.h"

 class log
 {
public:
    log();
    ~log();
    bool writeLog(std::string location);

    static bool writeTaskLog(const TaskInfo &t);
    static log* getInstance();
private:
    bool writetime(int fd);

    std::string m_errorPath; 
    lockclass locker;
 };