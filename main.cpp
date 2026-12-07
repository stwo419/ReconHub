#pragma once
#include<iostream>
#include"./epollserver.h"
#include"./sqliteclass/sqlclass.h"


using namespace std;

void TestCreateTask(sqliteclass& db)
{
    TaskInfo task{};
    task.task_id = "20261130_1743_abc12345";
    task.state = 0;
    task.input_type = 0;         // 图片序列
    task.sample_interval = 0;
    task.quality_level = 1;

    task.input_dir = "/home/xxx/recon_storage/task_20261130_1743_abc12345/input";
    task.work_dir = "/home/xxx/recon_storage/task_20261130_1743_abc12345/work";
    task.result_dir = "/home/xxx/recon_storage/task_20261130_1743_abc12345/result";
    task.log_file_path = "/home/xxx/recon_storage/task_20261130_1743_abc12345/log.txt";

    task.create_time = "2026-11-30 17:43:00";
    task.finish_time = "";
    task.err_msg = "";

    bool ret = db.createTaskInfo(task);
    if (ret)
    {
        printf("CreateTask 测试成功\n");
    }
    else
    {
        printf("CreateTask 测试失败\n");
    }
}

int main(int argc,char* argv[])
{
    //改变目录到project
    if(0!=chdir("/home/stwo/_mycoding/workspace/newproject"))
    {
        log::getInstance()->writeLog("failed chdir: cant chdir to /home/stwo/_mycoding/workspace/newproject");
        return 0;
    }

    //cout<<sizeof(taskProto::PbTaskInfo)<<" "<<sizeof(TaskInfo)<<endl;

    // std::cout<<sizeof(int)<<std::endl;
    epollserver server(7911);
    server.eventLoop();
    // sqliteclass s;
    // std::vector<TaskInfo> v=s.getAllTask();
    // std::cout<<v[0].task_id;
    // TaskInfo t=v[0];
    // log::writeTaskLog(t);
    // log::getInstance()->writeLog("task failed");




    return 0;
}