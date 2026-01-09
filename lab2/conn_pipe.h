#pragma once
#include <cstddef>
#include "connection.h"

class ConnPipe : public Connection
{
public:
    ConnPipe(int id, bool create);
    bool Read(void *buf, size_t count) override;
    bool Write(const void *buf, size_t count) override;
    ~ConnPipe() override;

private:
    int fd_read_{-1}, fd_write_{-1};
};