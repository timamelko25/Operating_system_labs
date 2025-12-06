#pragma once
#include <mqueue.h>
#include <cstddef>

class ConnMq
{
public:
    ConnMq(int id, bool create);
    bool Read(void *buf, size_t count);
    bool Write(const void *buf, size_t count);
    ~ConnMq();

private:
    int id_;
    bool creator_;
    mqd_t mq_read_{-1}, mq_write_{-1};
};