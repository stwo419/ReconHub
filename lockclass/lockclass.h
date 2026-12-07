#pragma once
#include<pthread.h>
#include<exception>
class lockclass
{
public:
    lockclass();
    ~lockclass();
    bool lock(){return pthread_mutex_lock(&this->m_lock)==0;}
    bool unlock(){return pthread_mutex_unlock(&this->m_lock)==0;}

private:
    pthread_mutex_t m_lock;
};

