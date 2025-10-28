#pragma once

#include <string>
#include <unordered_map>

class Daemon
{
public:
    static Daemon &getInstance();
    void initialize(const std::string &configPath);
    void run();

private:
    std::string configPath;
    std::unordered_map<std::string, std::string> config;
    bool running = false;
    static Daemon *instance;

    Daemon() = default;
    void readConfig();
    void daemonize();
    void createPidFile();
    void deletePidFile();
    void signalHandler(int sig);
    static void signalHandlerWrapper(int sig);
    void copyFiles();
    bool isFileOld(const std::string &path);
};