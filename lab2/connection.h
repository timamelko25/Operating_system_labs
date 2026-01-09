#pragma once
#include <cstddef>

class Connection {
public:
    virtual ~Connection() = default;
    virtual bool Read(void *buf, size_t count) = 0;
    virtual bool Write(const void *buf, size_t count) = 0;
};

