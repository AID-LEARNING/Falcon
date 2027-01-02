#pragma once

#include <falcon/ConfigNode.hpp>
#include <falcon/falcon_api.h>

#include <string>

// the text of a plugin's configuration files as the json of falcon_api.h, and back; no game state, any thread
namespace PluginConfigText {
    // {"value":...,"lines":[...]} or {"error":...,"line":...}
    std::string read(FalconConfigFormat format, const std::string &text);

    // {"text":...} or {"error":...,"path":...}
    std::string write(FalconConfigFormat format, const std::string &json);

    // for the files of the server itself; throws a falcon::ConfigError with the line, under that name
    falcon::ConfigNode parse(FalconConfigFormat format, const std::string &text, const std::string &name);
}
