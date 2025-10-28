// Копировать содержимое папки 1 в папку 2 следующим образом: файлы старше трех минут должны помещаться в подпапку “OLD” папки 2, остальные — в подпапку “NEW”

#include "daemon.h"
#include <iostream>

int main(int argc, char *argv[])
{
    std::string configPath = "dir.conf";
    if (argc > 1)
    {
        configPath = argv[1];
    }

    Daemon::getInstance().initialize(configPath);
    Daemon::getInstance().run();

    return 0;
}