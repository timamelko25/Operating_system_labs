#! /bin/bash
echo "Building"

g++ -Wall -Werror main.cpp daemon.cpp -o daemon_copy

echo "Build complete. Output: daemon_copy"

rm -f *.o

echo "Cleaning other files"