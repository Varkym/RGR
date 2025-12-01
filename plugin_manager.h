#ifndef PLUGIN_MANAGER_H
#define PLUGIN_MANAGER_H

#include "algorithms/cipher_algorithm.h"
#include <vector>
#include <string>
#include <memory>

#ifdef _WIN32
    #include <windows.h>
    #define LIB_HANDLE HINSTANCE
    #define LIB_LOAD(path) LoadLibraryA(path.c_str())
    #define LIB_GETSYM(handle, name) GetProcAddress(handle, name)
    #define LIB_CLOSE(handle) FreeLibrary(handle)
#else
    #include <dlfcn.h>
    #define LIB_HANDLE void*
    #define LIB_LOAD(path) dlopen(path.c_str(), RTLD_LAZY)
    #define LIB_GETSYM(handle, name) dlsym(handle, name)
    #define LIB_CLOSE(handle) dlclose(handle)
#endif

struct Plugin {
    LIB_HANDLE handle;
    std::unique_ptr<CipherAlgorithm> algorithm;
    std::string name;
    std::string path;
};

class PluginManager {
public:
    PluginManager();
    ~PluginManager();
    
    bool loadPlugins(const std::string& directory = "plugins");
    void unloadPlugins();
    std::vector<CipherAlgorithm*> getAlgorithms() const;
    std::vector<std::string> getPluginNames() const;
    CipherAlgorithm* getAlgorithm(const std::string& name) const;
    
private:
    std::vector<Plugin> plugins;
    
    bool loadPlugin(const std::string& path);
    void scanPluginDirectory(const std::string& directory);
};

#endif
