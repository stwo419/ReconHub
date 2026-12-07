#include"lockclass.h"

lockclass::lockclass()
{
    if(pthread_mutex_init(&m_lock,nullptr)!=0)
        throw std::exception();
}

lockclass::~lockclass()
{
    if(pthread_mutex_destroy(&m_lock)!=0)
        throw std::exception();
}