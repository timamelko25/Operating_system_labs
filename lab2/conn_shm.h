#pragma once
#include <string>
#include <semaphore.h>

class ConnShm {
public:
    ConnShm(int id, bool create);
    bool Read(void *buf, size_t count);
    bool Write(const void *buf, size_t count);
    ~ConnShm();

private:
    int id_;
    bool creator_;
    int fd_{-1};

    struct ShmBlock;
    ShmBlock *block_{nullptr};
};