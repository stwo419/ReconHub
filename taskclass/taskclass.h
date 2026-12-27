#pragma once
#include<string>

const int MAXPIECESIZE=4096;

enum taskState
{
    TASK_WAITING=0,
    TASK_WORKING=1,
    TASK_FINISH=2,
    TASK_ERROR=3
};

enum INPUTTYPE
{
    PHOTO=0,
    VEDIO=1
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