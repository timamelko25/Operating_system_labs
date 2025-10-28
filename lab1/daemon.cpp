#include "daemon.h"
#include <iostream>
#include <fstream>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <signal.h>
#include <fcntl.h>
#include <filesystem>
#include <cstring>
#include <syslog.h>
#include <chrono>
#include <thread>

namespace fs = std::filesystem;

Daemon *Daemon::instance = nullptr;

Daemon &Daemon::getInstance()
{
    if (!instance)
    {
        instance = new Daemon();
    }
    return *instance;
}

void Daemon::initialize(const std::string &configPath)
{
    this->configPath = fs::absolute(configPath);
    openlog("daemon_copy", LOG_PID, LOG_DAEMON);
}

void Daemon::readConfig()
{
    config.clear();
    std::ifstream file(configPath);
    if (!file.is_open())
    {
        syslog(LOG_ERR, "Failed to open config file");
        return;
    }

    std::string line;
    while (std::getline(file, line))
    {
        size_t delimiter = line.find('=');
        if (delimiter != std::string::npos)
        {
            std::string key = line.substr(0, delimiter);
            std::string value = line.substr(delimiter + 1);
            key.erase(0, key.find_first_not_of(" \t"));
            key.erase(key.find_last_not_of(" \t") + 1);
            value.erase(0, value.find_first_not_of(" \t"));
            value.erase(value.find_last_not_of(" \t") + 1);
            config[key] = value;
        }
    }
    file.close();
    syslog(LOG_INFO, "Config reloaded");
}

void Daemon::daemonize()
{
    pid_t pid = fork();
    if (pid < 0)
    {
        syslog(LOG_ERR, "Fork failed");
        exit(EXIT_FAILURE);
    }
    if (pid > 0)
    {
        exit(EXIT_SUCCESS);
    }

    umask(0);
    if (setsid() < 0)
    {
        syslog(LOG_ERR, "Could not create session");
        exit(EXIT_FAILURE);
    }

    if (chdir("/") < 0)
    {
        syslog(LOG_ERR, "Could not change directory");
        exit(EXIT_FAILURE);
    }

    close(STDIN_FILENO);
    close(STDOUT_FILENO);
    close(STDERR_FILENO);
}

void Daemon::createPidFile()
{
    std::string pidPath = "/tmp/daemon_copy.pid";
    std::ifstream oldPidFile(pidPath);
    if (oldPidFile.is_open())
    {
        pid_t oldPid;
        oldPidFile >> oldPid;
        oldPidFile.close();

        std::string procPath = "/proc/" + std::to_string(oldPid);
        if (fs::exists(procPath))
        {
            syslog(LOG_WARNING, "Terminating existing daemon with PID %d", oldPid);
            kill(oldPid, SIGTERM);
            sleep(2);
        }
    }

    std::ofstream pidFile(pidPath);
    if (!pidFile.is_open())
    {
        syslog(LOG_ERR, "Could not create PID file");
        exit(EXIT_FAILURE);
    }
    pidFile << getpid();
    pidFile.close();
}

void Daemon::deletePidFile()
{
    std::remove("/var/run/daemon_copy.pid");
}

void Daemon::signalHandler(int sig)
{
    switch (sig)
    {
    case SIGHUP:
        syslog(LOG_INFO, "Received SIGHUP, reloading config");
        readConfig();
        break;
    case SIGTERM:
        syslog(LOG_INFO, "Received SIGTERM, shutting down");
        running = false;
        break;
    }
}

void Daemon::signalHandlerWrapper(int sig)
{
    if (instance)
    {
        instance->signalHandler(sig);
    }
}

bool Daemon::isFileOld(const std::string &path)
{
    auto ftime = fs::last_write_time(path);
    auto now = fs::file_time_type::clock::now();
    auto diff = std::chrono::duration_cast<std::chrono::minutes>(now - ftime);
    return diff.count() > 3;
}

void Daemon::copyFiles()
{
    try
    {
        auto source = config.find("source_dir");
        auto target = config.find("target_dir");
        if (source == config.end() || target == config.end())
        {
            syslog(LOG_ERR, "Missing source or target directory in config");
            return;
        }

        if (!fs::exists(source->second) || !fs::is_directory(source->second))
        {
            syslog(LOG_ERR, "Source directory does not exist");
            return;
        }

        fs::create_directories(target->second + "/NEW");
        fs::create_directories(target->second + "/OLD");

        for (const auto &entry : fs::directory_iterator(source->second))
        {
            if (entry.is_regular_file())
            {
                std::string destSubdir = isFileOld(entry.path()) ? "OLD" : "NEW";
                std::string destPath = target->second + "/" + destSubdir + "/" + entry.path().filename().string();
                fs::copy(entry.path(), destPath, fs::copy_options::overwrite_existing);
                syslog(LOG_DEBUG, "Copied %s to %s", entry.path().c_str(), destPath.c_str());
            }
        }
    }
    catch (const std::exception &ex)
    {
        syslog(LOG_ERR, "Error copying files: %s", ex.what());
    }
}

void Daemon::run()
{
    daemonize();
    createPidFile();
    readConfig();

    signal(SIGHUP, signalHandlerWrapper);
    signal(SIGTERM, signalHandlerWrapper);

    running = true;
    syslog(LOG_INFO, "Daemon started successfully");

    while (running)
    {
        copyFiles();

        int interval = 60;
        auto it = config.find("interval");
        if (it != config.end())
        {
            interval = std::stoi(it->second);
        }

        for (int i = 0; i < interval && running; ++i)
        {
            sleep(1);
        }
    }

    syslog(LOG_INFO, "Daemon stopped");
    deletePidFile();
    closelog();
}