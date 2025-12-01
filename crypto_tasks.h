#ifndef CRYPTO_TASKS_H
#define CRYPTO_TASKS_H

#include "plugin_manager.h"

class Tasks {
public:
    static PluginManager pluginManager;
    
    static bool initializePlugins();
    static void Atbash();
    static void Tarabar();
    static void Gronsfeld();
};

#endif
