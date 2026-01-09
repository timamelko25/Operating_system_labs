cmake_minimum_required(VERSION 3.10)
project(chat LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -pthread -lrt -Wall -Werror")

add_executable(host_shm host.cpp connection_factory.cpp conn_shm.cpp conn_mq.cpp conn_pipe.cpp)
add_executable(host_mq  host.cpp connection_factory.cpp conn_shm.cpp conn_mq.cpp conn_pipe.cpp)
add_executable(host_pipe host.cpp connection_factory.cpp conn_shm.cpp conn_mq.cpp conn_pipe.cpp)

target_compile_definitions(host_shm PRIVATE SHM)

target_compile_definitions(host_mq PRIVATE MQ)

target_compile_definitions(host_pipe PRIVATE PIPE)

