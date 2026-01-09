#pragma once
#include <mqueue.h>
#include <cstddef>
#include "connection.h"

class ConnMq : public Connection
{
public:
    ConnMq(int id, bool create);
    bool Read(void *buf, size_t count) override;
    bool Write(const void *buf, size_t count) override;
    ~ConnMq() override;

private:
    int id_;
    bool creator_;
    mqd_t mq_read_{-1}, mq_write_{-1};
};