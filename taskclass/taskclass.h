#pragma once
#include<string>

enum taskState
{
    TASK_WAITING=0,
    TASK_WORKING=0,
    TASK_FINISH=0,
    TASK_ERROR=0
};

struct TaskInfo
{
    std::string task_id;//server   2026126_xxxxxx 后四位为时分秒
    int state;//server
    int input_type;//client
    int sample_interval;//client
    int quality_level;//client

    std::string input_dir;  //server
    std::string work_dir;   //server
    std::string result_dir; //server
    std::string log_file_path;  //server

    std::string create_time;   //server //2026-12-2 21:52:37 这种形式
    std::string finish_time;    //server
    std::string err_msg;        //server
};