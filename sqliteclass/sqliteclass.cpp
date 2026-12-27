#include"./sqlclass.h"

sqliteclass::sqliteclass()
{
    m_dbname="task";

    int ret=sqlite3_open(m_dbname.c_str(),&m_db);
    
    if(ret!=SQLITE_OK)
    {
        m_errormsg=sqlite3_errmsg(m_db);
        log::getInstance()->writeLog("failed sqlite created:"+m_errormsg);
        exit(0);
    }
    std::string cmd="CREATE TABLE IF NOT EXISTS task_info("
        "task_id         TEXT PRIMARY KEY,"
        "state           INTEGER NOT NULL CHECK(state IN (0,1,2,3)),"
        "input_type      INTEGER NOT NULL CHECK(input_type IN (0,1)),"
        "sample_interval INTEGER NOT NULL DEFAULT 0,"
        "quality_level   INTEGER NOT NULL DEFAULT 1 CHECK(quality_level IN (1,2,3)),"
        "input_dir       TEXT NOT NULL,"
        "work_dir        TEXT NOT NULL,"
        "result_dir      TEXT NOT NULL,"
        "log_file_path   TEXT NOT NULL,"
        "create_time     TEXT NOT NULL,"
        "finish_time     TEXT,"
        "err_msg         TEXT"
        ")";

    int res=sqlite3_exec(m_db,cmd.c_str(),nullptr,nullptr,nullptr);
    if(res!=SQLITE_OK)
    {
        m_errormsg=sqlite3_errmsg(m_db);       
        log::getInstance()->writeLog("Failed sqlite3 create failed:"+m_errormsg);
    }
}
sqliteclass::~sqliteclass()
{
    sqlite3_close(m_db);
}

bool sqliteclass::createTaskInfo(TaskInfo& task)
{
    std::string task_id=task.task_id;
    int state=task.state;
    int input_type=task.input_type;
    int sample_interval=task.sample_interval;
    int quality_level=task.quality_level;
    std::string input_dir=task.input_dir;
    std::string work_dir=task.work_dir;
    std::string result_dir=task.result_dir;
    std::string log_file_path=task.log_file_path;
    std::string create_time=task.create_time;
    std::string finish_time=task.finish_time;
    std::string err_msg=task.err_msg;
    if(state!=0)
    {
        log::getInstance()->writeLog("Failed sqlite3 insert task: state override  "+std::to_string(state));
        return false;
    }
    if(input_type!=0&&input_type!=1)
    {
        log::getInstance()->writeLog("Failed sqlite3 insert task: input_type override  "+std::to_string(input_type));
        return false;
    }
    if(quality_level<1||quality_level>3)
    {
        log::getInstance()->writeLog("Failed sqlite3 insert task: quality_level override  "+std::to_string(quality_level));
        return false;
    }
    
   const char* insert_sql = R"(
                    INSERT INTO task_info (
                        task_id,
                        state,
                        input_type,
                        sample_interval,
                        quality_level,
                        input_dir,
                        work_dir,
                        result_dir,
                        log_file_path,
                        create_time
                    ) VALUES (?,?,?,?,?,?,?,?,?,?)
                    )";
    sqlite3_stmt* stmt = nullptr;
    int ret = sqlite3_prepare_v2(m_db, insert_sql, -1, &stmt, nullptr);
    if (ret != SQLITE_OK)
    {
        log::getInstance()->writeLog("prepare insert sql failed");
        return false;
    }

    // 绑定，下标从1开始
    sqlite3_bind_text(stmt, 1, task_id.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt, 2, state);
    sqlite3_bind_int(stmt, 3, input_type);
    sqlite3_bind_int(stmt, 4, sample_interval);
    sqlite3_bind_int(stmt, 5, quality_level);
    sqlite3_bind_text(stmt, 6, input_dir.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 7, work_dir.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 8, result_dir.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 9, log_file_path.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 10, create_time.c_str(), -1, SQLITE_STATIC);

    ret = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    if (ret == SQLITE_DONE)
    {
        return true;
    }
    else
    {
        m_errormsg=sqlite3_errmsg(m_db);
        log::getInstance()->writeLog("insert task failed:"+m_errormsg);
        return false;
    }
}

bool sqliteclass::updateTaskInfo(const std::string& task_id,const int&& state,
                        const std::string& finish_time,const std::string& err_msg)
{
    if(state<0||state>3)
    {
        log::getInstance()->writeLog("Failed sqlite3 update task: state override");
        return false;
    }
    
   const char* insert_sql = R"(
                    UPDATE task_info
                    SET state=?,finish_time=?,err_msg=?
                    where task_id=?
                    )";

    sqlite3_stmt* stmt = nullptr;
    int ret = sqlite3_prepare_v2(m_db, insert_sql, -1, &stmt, nullptr);
    if (ret != SQLITE_OK)
    {
        m_errormsg=sqlite3_errmsg(m_db);
        log::getInstance()->writeLog("prepare insert sql failed"+m_errormsg);
        return false;
    }

    // 绑定，下标从1开始
    sqlite3_bind_int(stmt, 1, state);
    sqlite3_bind_text(stmt, 2, finish_time.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 3, err_msg.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 4, task_id.c_str(), -1, SQLITE_STATIC);

    ret = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    if (ret == SQLITE_DONE)
    {
        return true;
    }
    else
    {
        m_errormsg=sqlite3_errmsg(m_db);
        log::getInstance()->writeLog("insert task failed"+m_errormsg);
        return false;
    }
}

std::vector<TaskInfo> sqliteclass::getAllTask()
{
    std::vector<TaskInfo> res;
    const char* cmd="select * from task_info";
    sqlite3_stmt* stmt = nullptr;
    int ret = sqlite3_prepare_v2(m_db, cmd, -1, &stmt, nullptr);
    if (ret != SQLITE_OK)
        return std::vector<TaskInfo>{};

    while (sqlite3_step(stmt) == SQLITE_ROW)
    {
        TaskInfo t{};
        t.task_id = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
        t.state = sqlite3_column_int(stmt, 1);
        t.input_type = sqlite3_column_int(stmt, 2);
        t.sample_interval = sqlite3_column_int(stmt, 3);
        t.quality_level = sqlite3_column_int(stmt, 4);

        t.input_dir = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5));
        t.work_dir = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 6));
        t.result_dir = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 7));
        t.log_file_path = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 8));
        t.create_time = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 9));

        const unsigned char* p_finish = sqlite3_column_text(stmt,10);
        if(p_finish) t.finish_time = reinterpret_cast<const char*>(p_finish);
        const unsigned char* p_err = sqlite3_column_text(stmt,11);
        if(p_err) t.err_msg = reinterpret_cast<const char*>(p_err);

        res.push_back(t);
    }
    sqlite3_finalize(stmt);
    return res;
}

TaskInfo sqliteclass::selectById(const std::string &task_id)
{
    const char* cmd=R"(
                    select *
                    from task_info
                    where task_id=?
                    )";
    sqlite3_stmt* stmt=nullptr;
    int res=sqlite3_prepare_v2(m_db,cmd,-1,&stmt,nullptr);
    if(res!=SQLITE_OK)
    {
        m_errormsg=sqlite3_errmsg(m_db);
        log::getInstance()->writeLog("failed select single prepare:"+m_errormsg);
        sqlite3_finalize(stmt);
        return TaskInfo{};
    }

    sqlite3_bind_text(stmt,1,task_id.c_str(),-1,SQLITE_STATIC);

    res=sqlite3_step(stmt);

    if(res!=SQLITE_ROW&&res!=SQLITE_DONE)
    {
        m_errormsg=sqlite3_errmsg(m_db);
        log::getInstance()->writeLog("failed select single step:"+m_errormsg);
        sqlite3_finalize(stmt);
        return TaskInfo{};
    }

    TaskInfo t{};
    t.task_id = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
    t.state = sqlite3_column_int(stmt, 1);
    t.input_type = sqlite3_column_int(stmt, 2);
    t.sample_interval = sqlite3_column_int(stmt, 3);
    t.quality_level = sqlite3_column_int(stmt, 4);

    t.input_dir = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5));
    t.work_dir = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 6));
    t.result_dir = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 7));
    t.log_file_path = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 8));
    t.create_time = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 9));

    const unsigned char* p_finish = sqlite3_column_text(stmt,10);
    if(p_finish) t.finish_time = reinterpret_cast<const char*>(p_finish);
    const unsigned char* p_err = sqlite3_column_text(stmt,11);
    if(p_err) t.err_msg = reinterpret_cast<const char*>(p_err);
    sqlite3_finalize(stmt);

    return t;
}