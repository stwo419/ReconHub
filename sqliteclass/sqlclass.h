#pragma once
#include<sqlite3.h>
#include<string>
#include<vector>
#include"../log/log.h"
#include"../taskclass/taskclass.h"

class sqliteclass
{
public:
    sqliteclass();
    ~sqliteclass();

    bool createTaskInfo(TaskInfo& task);
    
    bool updateTaskInfo(const std::string& task_id,const int&& state,
                        const std::string& finish_time,const std::string& err_msg);

    TaskInfo selectById(const std::string &task_id);

    std::vector<TaskInfo> getAllTask();

    
private:
    sqlite3* m_db;
    std::string m_dbname;
    std::string m_errormsg;
};