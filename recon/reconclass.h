#pragma once
#include<unistd.h>
#include <sys/stat.h>
#include <sys/types.h>
#include<filesystem>
#include<string.h>
#include<sys/wait.h>
#include"../taskclass/taskclass.h"
#include"../sqliteclass/sqlclass.h"
#include"../log/log.h"

namespace fs=std::filesystem;

class reconclass
{
public:
    explicit reconclass(TaskInfo task);
    ~reconclass();
    bool run();

private:
    bool init();    //创建好相应的文件夹
    bool preImages();
    bool photoImages();

    bool vedioImages();

    bool featureExtractor();
    bool featureMatcher();
    bool reconSparse();

    bool binToPLY();

    bool finish(taskState state);

private:
    const uint16_t MINPhotoNum=5;

    TaskInfo m_taskInfo;
    sqliteclass m_sqlite;
    std::string m_taskLogPath;
    std::string m_imgDir;
    std::string m_colmapWorkDir;
    std::string m_colmapMapper;
};