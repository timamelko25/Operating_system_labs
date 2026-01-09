#pragma once
#include <string>
#include <semaphore.h>
#include "connection.h"

class ConnShm : public Connection {
public:
    ConnShm(int id, bool create);
    bool Read(void *buf, size_t count) override;
    bool Write(const void *buf, size_t count) override;
    ~ConnShm() override;

private:
    int id_;
    bool creator_;
    int fd_{-1};

    struct ShmBlock;
    ShmBlock *block_{nullptr};
};