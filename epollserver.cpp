#include<epollserver.h>


epollserver::epollserver(int PORT)
{

    m_listenfd=socket(AF_INET,SOCK_STREAM,0);

    sockaddr_in saddr;
    saddr.sin_family=AF_INET;
    saddr.sin_port=htons(PORT);
    saddr.sin_addr.s_addr=htonl(INADDR_ANY);
    
    int opt = 1;
    if (setsockopt(m_listenfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) == -1) 
    {
        perror("setsockopt SO_REUSEADDR");
    }   

    bind(m_listenfd,(sockaddr*)&saddr,sizeof(saddr));
    listen(m_listenfd,1024);

    setNonBlock(m_listenfd);

    m_epfd=epoll_create(16);

    epoll_event ev;
    ev.data.fd=m_listenfd;
    ev.events=EPOLLIN |EPOLLET;

    epoll_ctl(m_epfd,EPOLL_CTL_ADD,m_listenfd,&ev);

    if(0!=pthread_create(&m_waiThreadPtid,nullptr,recyclePid,this))
    {
        _exit(0);
    }

}

void* epollserver::recyclePid(void* argc)
{
    epollserver* epserv=reinterpret_cast<epollserver*>(argc);
    while(true){
        sleep(10);
        pid_t wtp;
        while((wtp=waitpid(-1,nullptr,WNOHANG))>0)
        {

        }
    }
}

epollserver::~epollserver()
{
    close(m_epfd);
    close(m_listenfd);
}

void epollserver::setNonBlock(int &fd)
{
    int flags=fcntl(fd,F_GETFL);
    flags |= O_NONBLOCK;
    fcntl(fd,F_SETFL,flags);
}

void epollserver::connectNewclient()
{
    sockaddr_in caddr;
    socklen_t len=sizeof(caddr);
    int cfd;
    while((cfd=accept(m_listenfd,(sockaddr *)&caddr,&len))>0)
    {
        setNonBlock(cfd);
        epoll_event event;
        event.data.fd=cfd;
        event.events=EPOLLIN|EPOLLET|EPOLLONESHOT;
        int n= epoll_ctl(m_epfd,EPOLL_CTL_ADD,cfd,&event);

        this->recvSMlock.lock();
        recvStatemechain rr{};
        rr.fullsize=sizeof(uint);
        rr.buf.clear();
        rr.ifFullHead=false;
        this->umRecvStatMechain[cfd]=rr;
        lockclass l;
        umSendLocker[cfd]=l;
        this->recvSMlock.unlock();

        char ipbuf[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &caddr.sin_addr, ipbuf, INET_ADDRSTRLEN); 
        std::cout<<" 客户端："<<ipbuf<<"连接成功!"<<std::endl;

        taskProto::PbMsgpackage pkage;
        pkage.set_data("hello client");
        pkage.set_msgtype(taskProto::PbMsgType::TASK_SUBMIT_FINISH);
        this->sendToClient(cfd,pkage);
    } 
}

TaskInfo epollserver::messageTaskinfoToTaskinfo(const taskProto::PbTaskInfo& pbti)
{
    TaskInfo t{};
    t.task_id=pbti.task_id();
    t.state=pbti.state();
    t.input_type=pbti.input_type();
    t.sample_interval=pbti.sample_interval();
    t.quality_level=pbti.quality_level();

    t.input_dir=pbti.input_dir();
    t.work_dir=pbti.work_dir();
    t.result_dir=pbti.result_dir();
    t.log_file_path=pbti.log_file_path();
    t.create_time=pbti.create_time();
    t.finish_time=pbti.finish_time();
    t.err_msg=pbti.err_msg();

    return t;
}

taskProto::PbTaskInfo epollserver::taskinfoToMessageTaskinfo(const TaskInfo& tttt)
{
    taskProto::PbTaskInfo pbt{};
    pbt.set_task_id(tttt.task_id);
    pbt.set_state(tttt.state);
    pbt.set_input_type(tttt.input_type);
    pbt.set_sample_interval(tttt.sample_interval);
    pbt.set_quality_level(tttt.quality_level);
    pbt.set_input_dir(tttt.input_dir);
    pbt.set_work_dir(tttt.work_dir);
    pbt.set_result_dir(tttt.result_dir);
    pbt.set_log_file_path(tttt.log_file_path);
    pbt.set_create_time(tttt.create_time);
    pbt.set_finish_time(tttt.finish_time);
    pbt.set_err_msg(tttt.err_msg);

    return pbt;
}

bool epollserver::clientExit(int cfd)
{
    if(0!=epoll_ctl(m_epfd,EPOLL_CTL_DEL,cfd,nullptr))
        return false;
    close(cfd);

    recvSMlock.lock();
    auto it=this->umRecvStatMechain.find(cfd);
    this->umRecvStatMechain.erase(it);
    auto itlock=umSendLocker.find(cfd);
    this->umSendLocker.erase(itlock);
    recvSMlock.unlock();

    std::cout<<"客户端："<<cfd<<"  退出\n";
    return true;
}

void epollserver::coutTaskInfo(const TaskInfo &t)
{
    std::cout << "===== TaskInfo =====" << std::endl;
    std::cout << "task_id        : " << t.task_id        << std::endl;
    std::cout << "state          : " << t.state          << std::endl;
    std::cout << "input_type     : " << t.input_type     << std::endl;
    std::cout << "sample_interval: " << t.sample_interval<< std::endl;
    std::cout << "quality_level  : " << t.quality_level  << std::endl;
    std::cout << "input_dir      : " << t.input_dir      << std::endl;
    std::cout << "work_dir       : " << t.work_dir       << std::endl;
    std::cout << "result_dir     : " << t.result_dir     << std::endl;
    std::cout << "log_file_path  : " << t.log_file_path  << std::endl;
    std::cout << "create_time    : " << t.create_time    << std::endl;
    std::cout << "finish_time    : " << t.finish_time    << std::endl;
    std::cout << "err_msg        : " << t.err_msg        << std::endl;
    std::cout << "====================" << std::endl;
}

void epollserver::coutMessageTaskInfo(const taskProto::PbTaskInfo &ttt)
{
    TaskInfo t=messageTaskinfoToTaskinfo(ttt);
    std::cout << "===== messageTaskInfo =====" << std::endl;
    std::cout << "task_id        : " << t.task_id        << std::endl;
    std::cout << "state          : " << t.state          << std::endl;
    std::cout << "input_type     : " << t.input_type     << std::endl;
    std::cout << "sample_interval: " << t.sample_interval<< std::endl;
    std::cout << "quality_level  : " << t.quality_level  << std::endl;
    std::cout << "input_dir      : " << t.input_dir      << std::endl;
    std::cout << "work_dir       : " << t.work_dir       << std::endl;
    std::cout << "result_dir     : " << t.result_dir     << std::endl;
    std::cout << "log_file_path  : " << t.log_file_path  << std::endl;
    std::cout << "create_time    : " << t.create_time    << std::endl;
    std::cout << "finish_time    : " << t.finish_time    << std::endl;
    std::cout << "err_msg        : " << t.err_msg        << std::endl;
    std::cout << "====================" << std::endl;
}

void epollserver::epollCtlModOneshot(int cfd)
{
    epoll_event ev;
    ev.data.fd=cfd;
    ev.events=EPOLLIN|EPOLLET|EPOLLONESHOT;
    epoll_ctl(m_epfd,EPOLL_CTL_MOD,cfd,&ev);
}

void epollserver::eventLoop()
{
    while(true)
    {
        int nready=epoll_wait(m_epfd,events,256,-1);
        for(int i=0;i<nready;++i)
        {
            int sockfd=events[i].data.fd;
           // task_t task;
            if(sockfd==m_listenfd)  //监听事件
            {
                connectNewclient();
            }
            else
            {
                funcArgc* fa=new funcArgc();
                fa->cfd=sockfd;
                fa->epserver=this;

                task_t task;
                task.argc=reinterpret_cast<void *>(fa);
                task.function=recvDataTask;
                m_pool.add_task_auto_working(task);
            }
        }

        while(!m_queRecon.empty())
        {
            m_reconLock.lock();
            reconclass currRecon=m_queRecon.front();
            m_queRecon.pop();
            m_reconLock.unlock();

            pid_t pid=fork();
            if(pid<0)
            {
                log::getInstance()->writeLog("error:recon child thread");
                return;
            }
            if(pid==0)
            {
                bool ok=currRecon.run();
                _exit(ok?0:1);
            }
        }

    }
}

void epollserver::recvDataTask(void* argc)
 {
    funcArgc* ptrArgc=reinterpret_cast<funcArgc *>(argc);
    int cfd=ptrArgc->cfd;
    epollserver* epserver=ptrArgc->epserver;
    delete ptrArgc;
    ptrArgc=nullptr;
    epserver->recvSMlock.lock();
    recvStatemechain& statmechain=epserver->umRecvStatMechain[cfd];
    epserver->recvSMlock.unlock();
    while(true)
    {
        char cabuf[MAXPIECESIZE];
        uint64_t remain=statmechain.fullsize-statmechain.buf.size();
        ssize_t n=recv(cfd,cabuf,remain>MAXPIECESIZE?MAXPIECESIZE:remain,0);
        //std::cout<<"remain:"<<remain<<std::endl;
        if(n>0)
        {
            statmechain.buf.append(cabuf,n);
            if(statmechain.ifFullHead==false&&statmechain.fullsize==sizeof(int)&&sizeof(int)==statmechain.buf.size())
            {
                int bagsize;
                memcpy(&bagsize,statmechain.buf.data(),sizeof(int));
                
                bagsize=ntohl(bagsize);
                
                statmechain.buf.clear();
                statmechain.fullsize=bagsize;
                statmechain.ifFullHead=true;
            }
            else if(statmechain.fullsize==statmechain.buf.size()&&statmechain.ifFullHead==true)
            {
                taskProto::PbMsgpackage packge;
                bool isok=packge.ParsePartialFromString(statmechain.buf);
                if(!isok)
                {
                    statmechain.buf.clear();
                    statmechain.fullsize=sizeof(int);
                    log::getInstance()->writeLog("msgpackage parse failed");

                    statmechain.buf.clear();
                    statmechain.fullsize=sizeof(uint);
                    statmechain.ifFullHead=false;
                    continue;
                }
                taskfuncArgc* tf=new  taskfuncArgc();
                tf->cfd=cfd;
                tf->epserver=epserver;
                tf->pkage=packge;

                task_t task;
                task.argc=reinterpret_cast<void *>(tf);
                task.function=recvInfoHandle;
                epserver->m_pool.add_task_auto_working(task);

                statmechain.buf.clear();
                statmechain.fullsize=sizeof(uint);
                statmechain.ifFullHead=false;
            }

        }
        else if(n==0&&remain!=0)
        {
            epserver->clientExit(cfd);
            return;
        }
        else if(n<0&&errno==EAGAIN)
        {
            break;
        }
        else
        {
            epserver->clientExit(cfd);
            break;
        }

    }
    
    epserver->epollCtlModOneshot(cfd);
 }
void epollserver::sendToClient(int cfd,taskProto::PbMsgpackage& pkage)
{
    umSendLocker[cfd].lock();
    std::string bagfull;
    std::string str=pkage.SerializeAsString();
    const uint pkageFull=str.size();
    uint netHead=htonl(pkageFull);
    bagfull.append(reinterpret_cast<const char *>(&netHead),sizeof(netHead));
    bagfull+=str;

    ssize_t hassend=0;
    while(hassend<bagfull.size())
    {
        int remain=bagfull.size()-hassend;
        ssize_t n=send(cfd,bagfull.data()+hassend,remain,0);
        if(n>=0)
            hassend+=n;
        else if(n==-1)
        {
            if(errno==EAGAIN)
                continue;
            else{
            log::getInstance()->writeLog("send msg failed");
            umSendLocker[cfd].unlock();
            return;
            }
        }

        if(hassend>=bagfull.size())
            break;
    }
    umSendLocker[cfd].unlock();
}
bool epollserver::pwriteFull(int wfd,const std::string &data,const off_t &offset)
{   //offset为每个片偏移的头的位置
    int haswrite=0;
    int full_size=data.size();
    while(haswrite<full_size)
    {
        int remain=full_size-haswrite;
        int n=pwrite(wfd,data.data()+haswrite,remain,offset+haswrite);
        if(n>0)
        {
            haswrite+=n;
        }
        else
        {
            log::getInstance()->writeLog("pwrite failed:return value < 0");
            return false;
        }
    }
    return true;
}

void epollserver::task_submit(int cfd,taskProto::PbMsgpackage pkage,epollserver *epserver)
{
    //先反序列化再执行sql最后创建相关文件夹
    taskProto::PbTaskInfo tsinfo;
    if(false==tsinfo.ParsePartialFromString(pkage.data()))
    {
        log::getInstance()->writeLog("task submit: Failed");
        return;
    }
    //创建好任务id
    std::cout<<tsinfo.quality_level()<<std::endl;
    TaskInfo t=epserver->messageTaskinfoToTaskinfo(tsinfo);
// this->coutTaskInfo(t);
    time_t now=time(NULL);
    tm* tm=localtime(&now);
    char buf[32];
    snprintf(buf,sizeof(buf),
            "%d%d%d_%d%d%d",
            tm->tm_year+1900,tm->tm_mon+1,tm->tm_mday,
            tm->tm_hour,tm->tm_min,tm->tm_sec
            );
    std::string id(buf);
    t.task_id=id;

    //创建相关目录
    std::string tasMainPath="./taskResource/"+t.task_id;
    if(0!=mkdir(tasMainPath.c_str(),0755))
    {
        log::getInstance()->writeLog("mkdir mainPath:failed "+t.task_id);
        return;
    }

    std::string taskInputPath="./taskResource/"+t.task_id+"/upload";
    if(0!=mkdir(taskInputPath.c_str(),0755))
    {
        log::getInstance()->writeLog("mkdir inputPath:failed "+t.task_id);
        return;
    }

    std::string taskTempPath="./taskResource/"+t.task_id+"/temp";
    if(0!=mkdir(taskTempPath.c_str(),0755))
    {
        log::getInstance()->writeLog("mkdir TempPath :failed "+t.task_id);
        return;
    }

    std::string taskOutPath="./taskResource/"+t.task_id+"/output";
    if(0!=mkdir(taskOutPath.c_str(),0755))
    {
        log::getInstance()->writeLog("mkdir outPath:failed "+t.task_id);
        return;
    }
    std::string timeYYMMDD=log::getInstance()->getTimeYY_mm_dd();
    
    t.state=taskState::TASK_WAITING;
    t.input_dir=taskInputPath;
    t.work_dir=taskTempPath;
    t.result_dir=taskOutPath;
    t.log_file_path="./taskResource/"+t.task_id+"/"+t.task_id+"_TaskLog.txt";
    t.create_time=timeYYMMDD;
    if(false==epserver->m_sqlite.createTaskInfo(t))
    {
        log::getInstance()->writeLog("task submit:createTask falied"+t.task_id);
        return;
    }
    //任务创建成果了给客户端回发一个任务创建成功的通知
    taskProto::PbMsgpackage retupkage;
    taskProto::PbTaskInfo retinfo=epserver->taskinfoToMessageTaskinfo(t);
    std::string data=retinfo.SerializePartialAsString();
    retupkage.set_msgtype(taskProto::PbMsgType::TASK_SUBMIT_RESP);
    retupkage.set_data(data);
    epserver->sendToClient(cfd,retupkage);
}
    
void epollserver::recvPhoto(int cfd,taskProto::PbMsgpackage pkage,epollserver *epserver)
{
    taskProto::pbPhotoInfo ph_info;
    if(false==ph_info.ParsePartialFromString(pkage.data()))
    {
        log::getInstance()->writeLog("Photo recv failed:parse");
        return;
    }
    std::string tid=ph_info.task_id();
    TaskInfo task_info=epserver->m_sqlite.selectById(ph_info.task_id());
    if(task_info.task_id.empty())
    {
        log::getInstance()->writeLog("Photo recv failed:select taskinfo from sqlite");
        return;
    }
    std::string path=task_info.input_dir+"/"+ph_info.photo_name();

    int wfd=open(path.c_str(),O_WRONLY|O_CREAT,0644);  
    if(wfd<0)
    {
        log::getInstance()->writeLog("Photo recv failed(recvPhoto): file open error");
        return;
    }  
    //检查文件大小是否合规，以便于图像片的插入
    struct stat st;
    fstat(wfd,&st);
    if(st.st_size!=ph_info.photo_size())
    {
        off_t len=ph_info.photo_size();
        ftruncate(wfd,len);
    }
    off_t offset=(ph_info.photo_piece_no()-1)*4096;
    std::string data=ph_info.data();

    if(false==pwriteFull(wfd,data,offset))
    {
        close(wfd);
        return;
    }

    close(wfd);
}

void epollserver::recvVideo(int cfd,taskProto::PbMsgpackage pkage,epollserver *epserver)
{
    taskProto::pbVideoInfo v_info;
    if(false==v_info.ParsePartialFromString(pkage.data()))
    {
        log::getInstance()->writeLog("video recv failed:parse");
        return;
    }
    std::string tid=v_info.task_id();
    TaskInfo task_info=epserver->m_sqlite.selectById(tid);
    if(task_info.task_id.empty())
    {
        log::getInstance()->writeLog("video recv failed:select taskinfo from sqlite");
        return;
    }
    std::string path=task_info.input_dir+"/"+v_info.video_name();

    int wfd=open(path.c_str(),O_WRONLY|O_CREAT|O_CLOEXEC,0644);  
    if(wfd<0)
    {
        log::getInstance()->writeLog("video recv failed(recvPhoto): file open error");
        return;
    }  
    //检查文件大小是否合规，以便于视频片的插入
    struct stat st;
    fstat(wfd,&st);
    if(st.st_size!=v_info.video_size())
    {
        off_t len=v_info.video_size();
        ftruncate(wfd,len);
    }
    off_t offset=(v_info.video_piece_no()-1)*4096;
    std::string data=v_info.data();

    if(false==pwriteFull(wfd,data,offset))
    {
        close(wfd);
        return;
    }

    close(wfd);
}

void epollserver::refreash_list(int cfd,taskProto::PbMsgpackage pkage,epollserver *epserver)
{
    std::vector<TaskInfo> allTask=m_sqlite.getAllTask();
    taskProto::pbRefreashList final{};
    taskProto::PbMsgType msgType=pkage.msgtype();
    for(auto &obj:allTask)
    {
        if(msgType==taskProto::PbMsgType::REFREASH_TASK0_LIST_REQ&&obj.state==taskState::TASK_WAITING)
            final.add_task_id(obj.task_id);
        else if(msgType==taskProto::PbMsgType::REFREASH_MODEL_LIST_REQ&&obj.state==taskState::TASK_FINISH)
            final.add_task_id(obj.task_id);
    }
    taskProto::PbMsgpackage repPkage;
    if(msgType==taskProto::PbMsgType::REFREASH_TASK0_LIST_REQ)
        repPkage.set_msgtype(taskProto::PbMsgType::REFREASH_TASK0_LIST_RESP);
    else if(msgType==taskProto::PbMsgType::REFREASH_MODEL_LIST_REQ)
        repPkage.set_msgtype(taskProto::PbMsgType::REFREASH_MODEL_LIST_RESP);
    repPkage.set_data(final.SerializePartialAsString());
    sendToClient(cfd,repPkage);
}

void epollserver::task_submit_finish(int cfd,taskProto::PbMsgpackage pkage,epollserver *epserver)
{   
    sleep(1);
    std::string task_id=pkage.data();
    TaskInfo tinf=m_sqlite.selectById(task_id);
    reconclass recon(tinf);
    m_reconLock.lock();
    m_queRecon.push(recon);
    m_reconLock.unlock();
    if(false==m_sqlite.updateTaskInfo(task_id,taskState::TASK_WORKING,std::string{""},std::string{""}))
    {
        log::getInstance()->writeLog("failed change state taskid:"+task_id);
        return;
    }
}

void epollserver::get_model_req(int cfd,taskProto::PbMsgpackage pkage,epollserver *epserver)
{
    std::string task_id=pkage.data();
    TaskInfo tinfo=epserver->m_sqlite.selectById(task_id);
    std::string modelPath=tinfo.result_dir+"/model.PLY";
    int opfd=0;
    if((opfd=open(modelPath.c_str(),O_RDONLY))<=0)
    {
        log::getInstance()->writeLog("error: open model file"+modelPath);
        return;
    }

    struct stat sta;
    fstat(opfd,&sta);
    uint64_t fullsize=sta.st_size;
    uint64_t piece_count=fullsize/MAXPIECESIZE;
    if(fullsize%MAXPIECESIZE!=0)
        piece_count++;

    taskProto::PbMsgpackage retpkage;
    retpkage.set_msgtype(taskProto::PbMsgType::GET_MODEL_RESP);

    taskProto::pbGetModel modelPiece;
    modelPiece.set_task_id(task_id);
    modelPiece.set_model_name("model.PLY");
    modelPiece.set_model_size(fullsize);
    modelPiece.set_model_piece_count(piece_count);
    
    int offs=0;
    for(int i=0;i<piece_count;++i)
    {
        char buf[MAXPIECESIZE];
        uint need=MAXPIECESIZE;
        if(i==piece_count-1)
            need=fullsize%MAXPIECESIZE;

        uint hasread=0;
        while(hasread<need)
        {
            uint remain=need-hasread;
            int n=read(opfd,buf+hasread,remain);
            if(n<=0)
            {
                return;
            }
            else
                hasread+=n;
        }

        modelPiece.clear_data();
        modelPiece.clear_model_piece_no();
        modelPiece.set_model_piece_no(i+1);
        modelPiece.set_data(buf,hasread);

        retpkage.set_data(modelPiece.SerializePartialAsString());
        epserver->sendToClient(cfd,retpkage);
    }
    close(opfd);

    taskProto::PbMsgpackage finpkage;
    finpkage.set_msgtype(taskProto::PbMsgType::Get_MODEL_FINISH);
    finpkage.set_data(modelPiece.SerializePartialAsString());
    epserver->sendToClient(cfd,finpkage);

}

void epollserver::recvInfoHandle(void* argc)
 {
    taskfuncArgc* ptrtfa=reinterpret_cast<taskfuncArgc*>(argc);
    
    int cfd=ptrtfa->cfd;
    taskProto::PbMsgpackage pkage=ptrtfa->pkage;
    epollserver *epserver=ptrtfa->epserver;
    
    delete ptrtfa;
    ptrtfa=nullptr;

    switch(pkage.msgtype())
    {
        case taskProto::PbMsgType::TASK_SUBMIT_REQ:
            epserver->task_submit(cfd,pkage,epserver);
            break;
        case  taskProto::PbMsgType::PHOTO_SEND_REQ:
            epserver->recvPhoto(cfd,pkage,epserver);
            break;
        case  taskProto::PbMsgType::VIDEO_SEND_REQ:
            epserver->recvVideo(cfd,pkage,epserver);
            break;
        case taskProto::PbMsgType::REFREASH_TASK0_LIST_REQ:
        case taskProto::PbMsgType::REFREASH_MODEL_LIST_REQ:
            epserver->refreash_list(cfd,pkage,epserver);
            break;
        case taskProto::PbMsgType::TASK_SUBMIT_FINISH:
            epserver->task_submit_finish(cfd,pkage,epserver);
            break;
        case taskProto::PbMsgType::GET_MODEL_REQ:
            epserver->get_model_req(cfd,pkage,epserver);
            break;
        default:
            log::getInstance()->writeLog("no such messagetype");
            break;
    }
    
 }