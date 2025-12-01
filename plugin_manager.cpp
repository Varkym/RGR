#include "plugin_manager.h"
#include <iostream>
#include <filesystem>
#include <stdexcept>

using namespace std;

#ifdef _WIN32
    const string PLUGIN_EXT = ".dll";
#elif __APPLE__
    const string PLUGIN_EXT = ".dylib";
#else
    const string PLUGIN_EXT = ".so";
#endif

PluginManager::PluginManager() {}

PluginManager::~PluginManager() {
    unloadPlugins();
}

bool PluginManager::loadPlugins(const string& directory) {
    unloadPlugins();
    scanPluginDirectory(directory);
    return !plugins.empty();
}

void PluginManager::unloadPlugins() {
    for (auto& plugin : plugins) {
        if (plugin.handle) {
            LIB_CLOSE(plugin.handle);
        }
    }
    plugins.clear();
}

bool PluginManager::loadPlugin(const string& path) {
    LIB_HANDLE handle = LIB_LOAD(path);
    if (!handle) {
        return false;
    }
    
    using CreateFunc = CipherAlgorithm*(*)();
    using GetNameFunc = const char*(*)();
    
    auto createFunc = (CreateFunc)LIB_GETSYM(handle, "create_cipher");
    auto getNameFunc = (GetNameFunc)LIB_GETSYM(handle, "get_algorithm_name");
    
    if (!createFunc || !getNameFunc) {
        LIB_CLOSE(handle);
        return false;
    }
    
    try {
        CipherAlgorithm* algorithm = createFunc();
        if (!algorithm) {
            throw runtime_error("Ошибка создания алгоритма");
        }
        
        Plugin plugin;
        plugin.handle = handle;
        plugin.algorithm = unique_ptr<CipherAlgorithm>(algorithm);
        plugin.name = getNameFunc();
        plugin.path = path;
        
        plugins.push_back(move(plugin));
        return true;
        
    } catch (const exception& e) {
        LIB_CLOSE(handle);
        return false;
    }
}

void PluginManager::scanPluginDirectory(const string& directory) {
    try {
        if (!filesystem::exists(directory)) {
            filesystem::create_directories(directory);
            return;
        }
        
        for (const auto& entry : filesystem::directory_iterator(directory)) {
            if (entry.is_regular_file() && entry.path().extension() == PLUGIN_EXT) {
                loadPlugin(entry.path().string());
            }
        }
    } catch (const exception& e) {
    }
}

vector<CipherAlgorithm*> PluginManager::getAlgorithms() const {
    vector<CipherAlgorithm*> result;
    for (const auto& plugin : plugins) {
        result.push_back(plugin.algorithm.get());
    }
    return result;
}

vector<string> PluginManager::getPluginNames() const {
    vector<string> result;
    for (const auto& plugin : plugins) {
        result.push_back(plugin.name);
    }
    return result;
}

CipherAlgorithm* PluginManager::getAlgorithm(const string& name) const {
    for (const auto& plugin : plugins) {
        if (plugin.name == name) {
            return plugin.algorithm.get();
        }
    }
    return nullptr;
}
