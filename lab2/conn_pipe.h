#pragma once
#include <cstddef>

class ConnPipe
{
public:
    ConnPipe(int id, bool create);
    bool Read(void *buf, size_t count);
    bool Write(const void *buf, size_t count);
    ~ConnPipe();

private:
    int fd_read_{-1}, fd_write_{-1};
};