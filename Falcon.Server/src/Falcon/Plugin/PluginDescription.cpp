#include "Falcon/Plugin/PluginDescription.h"

#include "Falcon/Plugin/PluginConfigText.h"

#include <falcon/falcon_api.h>

#include <fstream>
#include <iterator>

namespace {
    // a plugin released with "authors": "Me" has always started: what is not a text or a list of texts counts as absent
    void ignoreWrongOptions(falcon::ConfigNode &root) {
        for (const falcon::ConfigLabel &label: PluginDescription::labels()) {
            const falcon::ConfigNode *value = root.find(label.key);
            if (value == nullptr || !label.fallback)
                continue;
            if (value->type() != label.type) {
                root.remove(label.key);
                continue;
            }
            if (!value->isList())
                continue;
            std::vector<std::string> texts;
            for (const falcon::ConfigNode &item: value->items()) {
                if (item.type() == falcon::ConfigNode::Type::String && !item.get<std::string>().empty())
                    texts.push_back(item.get<std::string>());
            }
            root.set(label.key, texts);
        }
    }

    bool isValidName(const std::string &name) {
        if (name.empty() || name.size() > 64)
            return false;

        for (const char character: name) {
            const bool allowed = (character >= 'a' && character <= 'z') || (character >= 'A' && character <= 'Z')
                                 || (character >= '0' && character <= '9') || character == '_' || character == '-';
            if (!allowed)
                return false;
        }
        return true;
    }

    bool parseApiVersion(const std::string &value, uint32_t &major, uint32_t &minor, uint32_t &patch) {
        const size_t firstDot = value.find('.');
        const size_t secondDot = firstDot == std::string::npos ? std::string::npos : value.find('.', firstDot + 1);
        const std::string majorText = firstDot == std::string::npos ? value : value.substr(0, firstDot);
        const std::string minorText = firstDot == std::string::npos
                                              ? "0"
                                              : value.substr(firstDot + 1, secondDot == std::string::npos
                                                                                   ? std::string::npos
                                                                                   : secondDot - firstDot - 1);
        const std::string patchText = secondDot == std::string::npos ? "0" : value.substr(secondDot + 1);
        if (majorText.empty() || minorText.empty() || patchText.empty())
            return false;

        for (const char character: majorText + minorText + patchText) {
            if (character < '0' || character > '9')
                return false;
        }

        major = (uint32_t) std::stoul(majorText);
        minor = (uint32_t) std::stoul(minorText);
        patch = (uint32_t) std::stoul(patchText);
        return true;
    }
}

bool PluginDescription::isApiSupported() const {
    if (mApiMajor != FALCON_API_VERSION_MAJOR || mApiMinor > FALCON_API_VERSION_MINOR)
        return false;

    return mApiMinor < FALCON_API_VERSION_MINOR || mApiPatch <= FALCON_API_VERSION_PATCH;
}

std::string PluginDescription::apiVersionText() const {
    return std::to_string(mApiMajor) + "." + std::to_string(mApiMinor) + "." + std::to_string(mApiPatch);
}

std::string PluginDescription::serverApiVersionText() {
    return std::to_string(FALCON_API_VERSION_MAJOR) + "." + std::to_string(FALCON_API_VERSION_MINOR) + "."
           + std::to_string(FALCON_API_VERSION_PATCH);
}

bool PluginDescription::load(const std::string &path, PluginDescription &out, std::string &error) {
    std::ifstream file(path, std::ios::binary);
    if (!file) {
        error = "cannot open " + path;
        return false;
    }

    const std::string source((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
    try {
        falcon::ConfigNode root = PluginConfigText::parse(FALCON_CONFIG_JSON, source, "plugin.json");
        ignoreWrongOptions(root);
        // keys of other tools are common there
        out = read(root, true);
    } catch (const falcon::ConfigError &problem) {
        error = problem.what();
        return false;
    }

    if (out.mRuntime.empty())
        out.mRuntime = "native";

    if (!isValidName(out.mName)) {
        error = "invalid or missing name";
        return false;
    }
    if (out.mVersion.empty() || out.mMain.empty()) {
        error = "missing version or main";
        return false;
    }
    const bool java = out.mRuntime == "java";
    if (java && out.mJar.empty())
        out.mJar = out.mName + ".jar";
    if ((java || out.mRuntime == "native")
        && !parseApiVersion(out.mApiVersion, out.mApiMajor, out.mApiMinor, out.mApiPatch)) {
        error = "invalid or missing api-version";
        return false;
    }
    return true;
}
