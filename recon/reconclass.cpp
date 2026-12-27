#include"reconclass.h"

reconclass::reconclass(TaskInfo task)
{
    this->m_taskInfo=task;
}

 reconclass::~reconclass(){this->m_taskInfo={};}

bool reconclass::run()
{
    if(false == this->init())
    {
        this->finish(taskState::TASK_ERROR);
        log::getInstance()->writeLog("error:recontask init task_id = "+m_taskInfo.task_id);
        return false;
    }
    else
    {
        std::cout<<m_taskInfo.task_id<<" init success\n";
    }

    if(false == this->preImages())
    {
        
        this->finish(taskState::TASK_ERROR);
        log::getInstance()->writeLog("error:recontask preImages task_id = "+m_taskInfo.task_id);
        return false;
    }
    else
    {
        std::cout<<m_taskInfo.task_id<<" preImages success\n";
    }

    if(false==this->featureExtractor())
    {
        
        this->finish(taskState::TASK_ERROR);
        log::getInstance()->writeLog("error:recontask featureExtractor task_id = "+m_taskInfo.task_id);
        return false;
    }
    else
    {
        std::cout<<m_taskInfo.task_id<<" featureExtractor success\n";
    }

    if(false==this->featureMatcher())
    {
        this->finish(taskState::TASK_ERROR);
        log::getInstance()->writeLog("error:recontask featureMatcher task_id = "+m_taskInfo.task_id);
        return false;
    }
    else
    {
        std::cout<<m_taskInfo.task_id<<" featureMatcher success\n";
    }

    if(false==this->reconSparse())
    {
        
        this->finish(taskState::TASK_ERROR);
        log::getInstance()->writeLog("error:recontask reconSparse task_id = "+m_taskInfo.task_id);
        return false;
    }
    else
    {
        std::cout<<m_taskInfo.task_id<<" reconSparse success\n";
    }

    if(false==this->binToPLY())
    {
        
        this->finish(taskState::TASK_ERROR);
        log::getInstance()->writeLog("error:recontask binToPLY task_id = "+m_taskInfo.task_id);
        return false;
    }
    else
    {
        std::cout<<m_taskInfo.task_id<<" binToPLY success\n";
    }
    
    return this->finish(taskState::TASK_FINISH);    
}

bool reconclass::binToPLY()
{
    pid_t pid=fork();
    if(pid<0)
    {
        std::cout<<"binToPLY子进程创建失败\n";
        return false;
    }
    if(pid==0)//子进程
    {
        // 打开任务日志，把 COLMAP 的标准输出和错误输出写进去
        int logFd = open(
            m_taskInfo.log_file_path.c_str(),
            O_WRONLY | O_CREAT | O_APPEND,
            0644
        );
        if(logFd<0)
        {
            _exit(127);
        }

        if (logFd >= 0)
        {
            dup2(logFd, STDOUT_FILENO);
            dup2(logFd, STDERR_FILENO);
            close(logFd);
        }

        execlp("colmap",
        "colmap",
        "model_converter",
        "--input_path",
        (m_colmapMapper+"/0").c_str(),
        "--output_path",
        (m_taskInfo.result_dir+"/model.PLY").c_str(),
        "--output_type",
        "PLY",
        nullptr
        );

        log::getInstance()->writeLog("error: colmap binToPLY fork cmd error");

        _exit(127);
    }

    int status = 0;
    pid_t waited = waitpid(pid, &status, 0);

    if (waited < 0)
    {
        m_taskInfo.err_msg = "waitpid failed: " + std::string(strerror(errno));
        return false;
    }

    if (!WIFEXITED(status))
    {
        m_taskInfo.err_msg = "colmap process abnormal exit";
        return false;
    }

    int exitCode = WEXITSTATUS(status);

    if (exitCode != 0)
    {
        m_taskInfo.err_msg = "colmap failed, exit code: " + std::to_string(exitCode);
        return false;
    }

    return true;
}

bool reconclass::init()
{
    this->m_taskLogPath=m_taskInfo.log_file_path;
    std::string imgDir=m_taskInfo.work_dir+"/"+"images";
    if(0!=mkdir(imgDir.c_str(),0755))
    {
        log::getInstance()->writeLog("recon mkdir images:failed "+m_taskInfo.task_id);
        return false;
    }
    m_imgDir=imgDir;

    std::string colmapWorkDir=m_taskInfo.work_dir+"/"+"colmapWork";
    if(0!=mkdir(colmapWorkDir.c_str(),0755))
    {
        log::getInstance()->writeLog("recon mkdir colmapWork:failed "+m_taskInfo.task_id);
        return false;
    }
    m_colmapWorkDir=colmapWorkDir;

    std::string colmapRet=m_taskInfo.work_dir+"/"+"colmapMapper";
    if(0!=mkdir(colmapRet.c_str(),0755))
    {
        log::getInstance()->writeLog("recon mkdir colmapRet:failed "+m_taskInfo.task_id);
        return false;
    }
    m_colmapMapper=colmapRet;

    return true;
}

bool reconclass::preImages()
{
    if(m_taskInfo.input_type==INPUTTYPE::PHOTO)
    {
        return this->photoImages();
    }
    else
    {
        return this->vedioImages();
    }
}

bool reconclass::photoImages()
{
    std::string srcDir=m_taskInfo.input_dir;
    std::string outDir=m_imgDir;
    
    for (const auto& entry : fs::directory_iterator(srcDir))
        {
            if (!entry.is_regular_file())
            {
                continue;
            }

            fs::path from = entry.path();
            fs::path to = fs::path(outDir) / from.filename();

            fs::copy_file(
                from,
                to,
                fs::copy_options::overwrite_existing
            );
        }
    return true;
}

bool reconclass::vedioImages()
{

}

bool reconclass::featureExtractor()
{
    pid_t pid=fork();
    if(pid<0)
    {
        std::cout<<"featureExtractor子进程创建失败\n";
        return false;
    }
    if(pid==0)//子进程
    {
        // 打开任务日志，把 COLMAP 的标准输出和错误输出写进去
        int logFd = open(
            m_taskInfo.log_file_path.c_str(),
            O_WRONLY | O_CREAT | O_APPEND,
            0644
        );
        if(logFd<0)
        {
            _exit(127);
        }

        if (logFd >= 0)
        {
            dup2(logFd, STDOUT_FILENO);
            dup2(logFd, STDERR_FILENO);
            close(logFd);
        }
        std::string dbpath=m_colmapWorkDir+"/"+"database.db";
        execlp("colmap",
        "colmap",
        "feature_extractor",
        "--database_path",
        dbpath.c_str(),
        "--image_path",
        m_imgDir.c_str(),
        nullptr
        );

        log::getInstance()->writeLog("error: colmap feature_extractor fork cmd error");

        _exit(127);
    }

    int status = 0;
    pid_t waited = waitpid(pid, &status, 0);

    if (waited < 0)
    {
        m_taskInfo.err_msg = "waitpid failed: " + std::string(strerror(errno));
        return false;
    }

    if (!WIFEXITED(status))
    {
        m_taskInfo.err_msg = "colmap process abnormal exit";
        return false;
    }

    int exitCode = WEXITSTATUS(status);

    if (exitCode != 0)
    {
        m_taskInfo.err_msg = "colmap failed, exit code: " + std::to_string(exitCode);
        return false;
    }

    return true;
    
}
bool reconclass::featureMatcher()
{
    pid_t pid=fork();
    if(pid<0)
    {
        std::cout<<"featureMatcher子进程创建失败\n";
        return false;
    }
    if(pid==0)//子进程
    {
        // 打开任务日志，把 COLMAP 的标准输出和错误输出写进去
        int logFd = open(
            m_taskInfo.log_file_path.c_str(),
            O_WRONLY | O_CREAT | O_APPEND,
            0644
        );

        if (logFd >= 0)
        {
            dup2(logFd, STDOUT_FILENO);
            dup2(logFd, STDERR_FILENO);
            close(logFd);
        }

        std::string dbpath=m_colmapWorkDir+"/"+"database.db";
        execlp("colmap",
        "colmap",
        "exhaustive_matcher",
        "--database_path",
        dbpath.c_str(),
        nullptr
        );

        log::getInstance()->writeLog("error: colmap feature_matcher fork cmd error");

        _exit(127);

    }

    int status = 0;
    pid_t waited = waitpid(pid, &status, 0);

    if (waited < 0)
    {
        m_taskInfo.err_msg = "waitpid failed: " + std::string(strerror(errno));
        return false;
    }

    if (!WIFEXITED(status))
    {
        m_taskInfo.err_msg = "colmap process abnormal exit";
        return false;
    }

    int exitCode = WEXITSTATUS(status);

    if (exitCode != 0)
    {
        m_taskInfo.err_msg = "colmap failed, exit code: " + std::to_string(exitCode);
        return false;
    }

    return true;

}
bool reconclass::reconSparse()
{
    pid_t pid=fork();
    if(pid<0)
    {
        std::cout<<"reconSparse子进程创建失败\n";
        return false;
    }
    if(pid==0)//子进程
    {
        // 打开任务日志，把 COLMAP 的标准输出和错误输出写进去
        int logFd = open(
            m_taskInfo.log_file_path.c_str(),
            O_WRONLY | O_CREAT | O_APPEND,
            0644
        );

        if (logFd >= 0)
        {
            dup2(logFd, STDOUT_FILENO);
            dup2(logFd, STDERR_FILENO);
            close(logFd);
        }

        std::string dbpath=m_colmapWorkDir+"/"+"database.db";
        execlp("colmap",
        "colmap",
        "mapper",
        "--database_path",
        dbpath.c_str(),
        "--image_path",
        m_imgDir.c_str(),
        "--output_path",
        m_colmapMapper.c_str(),
        nullptr
        );
    bool binToPLY();

        log::getInstance()->writeLog("error: colmap feature_matcher fork cmd error");

        _exit(127);
    }

    int status = 0;
    pid_t waited = waitpid(pid, &status, 0);

    if (waited < 0)
    {
        m_taskInfo.err_msg = "waitpid failed: " + std::string(strerror(errno));
        return false;
    }

    if (!WIFEXITED(status))
    {
        m_taskInfo.err_msg = "colmap process abnormal exit";
        return false;
    }

    int exitCode = WEXITSTATUS(status);

    if (exitCode != 0)
    {
        m_taskInfo.err_msg = "colmap failed, exit code: " + std::to_string(exitCode);
        return false;
    }

    return true;

}

bool reconclass::finish(taskState state)
{
    return m_sqlite.updateTaskInfo(m_taskInfo.task_id,
                            state,
                            log::getInstance()->getTimeYY_mm_dd(),
                            m_taskInfo.err_msg
                            );
    
}