#ifndef STATEMECHAIN_H
#define STATEMECHAIN_H
#include<QString>

const uint BUFSIZE=4096;
const uint MAXPIECESIZE=4096;
enum ENUMSTATEMECHAIN{
    RECV_HEAD=0,
    RECV_body=1,
};

struct stateMechain
{
    quint64 full;       //sizeof(uint)
    int curStat;
    std::string data;
};

#endif // STATEMECHAIN_H
