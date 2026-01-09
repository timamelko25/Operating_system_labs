#include "connection_factory.h"

#if defined(SHM)
#include "conn_shm.h"
Connection* CreateConnection(int id, bool create) {
    return new ConnShm(id, create);
}
#elif defined(MQ)
#include "conn_mq.h"
Connection* CreateConnection(int id, bool create) {
    return new ConnMq(id, create);
}
#elif defined(PIPE)
#include "conn_pipe.h"
Connection* CreateConnection(int id, bool create) {
    return new ConnPipe(id, create);
}
#else
#error "Define SHM, MQ or PIPE"
#endif

