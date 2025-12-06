#include "conn_pipe.h"
#include <unistd.h>
#include <errno.h>
#include <poll.h>
#include <cstring>

#include "message.h"

extern int pipes[10][2][2];
extern volatile bool running;

ConnPipe::ConnPipe(int id, bool create) {
    if (create) {
        fd_read_ = pipes[id][1][0];
        fd_write_ = pipes[id][0][1];
    } else {
        fd_read_ = pipes[id][0][0];
        fd_write_ = pipes[id][1][1];
    }
}

bool ConnPipe::Read(void* buf, size_t cnt) {
    if (fd_read_ == -1) return false;
    
    size_t total_read = 0;
    char* ptr = static_cast<char*>(buf);
    
    while (total_read < cnt) {
        struct pollfd pfd{};
        pfd.fd = fd_read_;
        pfd.events = POLLIN;

        int rv = poll(&pfd, 1, 500);
        if (rv < 0) {
            if (errno == EINTR) {
                continue;
            }
            return false;
        }

        if (rv == 0) {
            if (!running) {
                return false;
            }
            continue;
        }

        if (pfd.revents & (POLLERR | POLLHUP | POLLNVAL)) {
            return false;
        }

        ssize_t n = ::read(fd_read_, ptr + total_read, cnt - total_read);
        
        if (n <= 0) {
            if (n == 0) {
                return false;
            }
            if (errno == EINTR) {
                continue;
            }
            return false;
        }
        
        total_read += n;
    }
    
    return total_read == cnt;
}

bool ConnPipe::Write(const void* buf, size_t cnt) {
    if (fd_write_ == -1) return false;
    
    size_t total_written = 0;
    const char* ptr = static_cast<const char*>(buf);
    
    while (total_written < cnt) {
        ssize_t n = write(fd_write_, ptr + total_written, cnt - total_written);
        
        if (n <= 0) {
            if (errno == EINTR) {
                continue;
            }
            if (errno == EPIPE) {
                return false;
            }
            return false;
        }
        
        total_written += n;
    }
    
    return total_written == cnt;
}

ConnPipe::~ConnPipe() {
    if (fd_read_ != -1) {
        close(fd_read_);
        fd_read_ = -1;
    }
    if (fd_write_ != -1) {
        close(fd_write_);
        fd_write_ = -1;
    }
}