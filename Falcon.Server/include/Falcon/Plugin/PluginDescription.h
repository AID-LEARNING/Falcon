#pragma once

#include <falcon/ConfigStruct.hpp>

#include <cstdint>
#include <string>
#include <vector>

// the plugin.json of a plugin
class PluginDescription : public falcon::ConfigStruct<PluginDescription> {
public:
    static bool load(const std::string &path, PluginDescription &out, std::string &error);

    // same major version, server API at least as recent; patch only matters within one minor:
    // it marks functions appended to the API table
    bool isApiSupported() const;

    std::string apiVersionText() const;

    static std::string serverApiVersionText();

    FALCON_CONFIG(mName, "name", "1 to 64 letters, digits, _ and -")
    std::string mName;

    FALCON_CONFIG(mVersion, "version", "version of the plugin itself")
    std::string mVersion;

    FALCON_CONFIG(mMain, "main", "library, class or module the server starts")
    std::string mMain;

    FALCON_CONFIG(mRuntime, "runtime", "native, internal, java or wasm", falcon::Default{""})
    std::string mRuntime;

    FALCON_CONFIG(mDescription, "description", "what the plugin does", falcon::Default{""})
    std::string mDescription;

    FALCON_CONFIG(mJar, "jar", "file of a Java plugin, <name>.jar without it", falcon::Default{""})
    std::string mJar;

    FALCON_CONFIG(mApiVersion, "api-version", "PluginAPI a native or Java plugin was built with", falcon::Default{""})
    std::string mApiVersion;

    FALCON_CONFIG(mAuthors, "authors", "", falcon::Default{})
    std::vector<std::string> mAuthors;

    FALCON_CONFIG(mDepend, "depend", "plugins it cannot start without", falcon::Default{})
    std::vector<std::string> mDepend;

    FALCON_CONFIG(mSoftDepend, "softdepend", "plugins that start before it when they are there", falcon::Default{})
    std::vector<std::string> mSoftDepend;

    FALCON_CONFIG(mLoadBefore, "loadbefore", "plugins that start after it", falcon::Default{})
    std::vector<std::string> mLoadBefore;

    uint32_t mApiMajor = 0;
    uint32_t mApiMinor = 0;
    uint32_t mApiPatch = 0;
};
