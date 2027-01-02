#include "Server/PropertiesSettings.h"

#include "Server/ServerProperties.h"

#include <cctype>
#include <cstdlib>
#include <cmath>
#include <deque>
#include <fstream>
#include <map>
#include <set>
#include <sstream>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace {
    bool isInteger(const std::string &value) {
        if (value.empty())
            return false;

        size_t index = value[0] == '-' ? 1 : 0;
        if (index >= value.size())
            return false;

        for (; index < value.size(); ++index) {
            if (std::isdigit((unsigned char) value[index]) == 0)
                return false;
        }

        return true;
    }

    bool isFloating(const std::string &value) {
        if (value.empty())
            return false;

        char *end = nullptr;
        std::strtod(value.c_str(), &end);
        return end != value.c_str() && *end == '\0';
    }

    bool isListed(const std::string &value, const char *values) {
        if (values == nullptr)
            return true;

        std::stringstream stream(values);
        std::string candidate;

        while (std::getline(stream, candidate, ',')) {
            if (candidate == value)
                return true;
        }

        return false;
    }

    PropertyKind kindOf(const falcon::ConfigLabel &label) {
        if (!label.choices.empty())
            return PropertyKind::Enum;
        switch (label.type) {
            case falcon::ConfigNode::Type::Bool:
                return PropertyKind::Bool;
            case falcon::ConfigNode::Type::Integer:
                return PropertyKind::Int;
            case falcon::ConfigNode::Type::Double:
                return PropertyKind::Float;
            default:
                return PropertyKind::String;
        }
    }

    // a default as it stands in the file
    std::string textOf(const falcon::ConfigNode &value) {
        std::ostringstream text;
        switch (value.type()) {
            case falcon::ConfigNode::Type::Bool:
                text << (value.get<bool>() ? "true" : "false");
                break;
            case falcon::ConfigNode::Type::Integer:
                text << value.get<int64_t>();
                break;
            case falcon::ConfigNode::Type::Double:
                text << value.get<double>();
                break;
            default:
                text << value.get<std::string>();
        }
        return text.str();
    }

    std::string join(const std::vector<std::string> &values) {
        std::string text;
        for (const std::string &value: values)
            text += (text.empty() ? "" : ",") + value;
        return text;
    }

    std::vector<std::string> split(const std::string &list) {
        std::vector<std::string> names;
        std::stringstream stream(list);
        std::string name;
        while (std::getline(stream, name, ',')) {
            const size_t first = name.find_first_not_of(" \t");
            const size_t last = name.find_last_not_of(" \t");
            if (first != std::string::npos)
                names.push_back(name.substr(first, last - first + 1));
        }
        return names;
    }
}

namespace {
    // other names of a setting accepted on input, never generated alongside: name, the setting it stands for
    const std::map<std::string, std::string, std::less<>> INPUT_ONLY = {
            // BDS spelling
            {"server-authoritative-block-breaking-pick-range-scalar", "server-authoritative-block-breaking-range-scalar"},
            {"simulation", "movement-simulation"}};

    bool isInputOnly(const std::string &key) {
        return INPUT_ONLY.contains(key);
    }
}

const std::vector<PropertyDefinition> &PropertiesSettings::getDefinitions() {
    static const std::vector<PropertyDefinition> definitions = [] {
        // the definitions point into it: a deque moves nothing
        static std::deque<std::string> texts;
        const auto keep = [](std::string text) { return texts.emplace_back(std::move(text)).c_str(); };

        std::vector<PropertyDefinition> result;
        for (const falcon::ConfigLabel &label: ServerProperties::labels())
            result.push_back(PropertyDefinition{keep(label.key), keep(textOf(*label.fallback)), kindOf(label),
                                                label.range ? (int) label.range->min : 0,
                                                label.range ? (int) label.range->max : 0,
                                                label.choices.empty() ? nullptr : keep(join(label.choices)),
                                                keep(label.description)});
        return result;
    }();

    return definitions;
}

const PropertyDefinition *PropertiesSettings::findDefinition(const std::string &key) {
    static const auto byKey = [] {
        const auto &definitions = getDefinitions();
        std::unordered_map<std::string_view, const PropertyDefinition *> index;
        index.reserve(definitions.size());
        for (const PropertyDefinition &definition: definitions)
            index.emplace(definition.mKey, &definition);
        return index;
    }();

    const auto found = byKey.find(key);
    return found == byKey.end() ? nullptr : found->second;
}

std::string PropertiesSettings::getContents(const std::unordered_map<std::string, std::string> &values) {
    std::string contents;

    for (const PropertyDefinition &definition: getDefinitions()) {
        const std::string key = definition.mKey;
        if (isInputOnly(key))
            continue;

        const auto value = values.find(key);
        contents += "# ";
        contents += definition.mDescription;
        contents += "\n" + key + "=";
        contents += value == values.end() ? definition.mDefault : value->second;
        contents += "\n";
    }

    return contents;
}

std::string PropertiesSettings::getDefaultContents() {
    return getContents({});
}

PropertiesSettings::PropertiesSettings() : mLoaded(false) {
    _resolveValues();
}

PropertiesSettings::PropertiesSettings(const std::string &path) : mLoaded(false) {
    load(path);
}

std::string PropertiesSettings::_trim(const std::string &value) {
    size_t start = 0;
    size_t end = value.size();

    while (start < end && (value[start] == ' ' || value[start] == '\t' || value[start] == '\r'))
        start++;

    while (end > start && (value[end - 1] == ' ' || value[end - 1] == '\t' || value[end - 1] == '\r'))
        end--;

    return value.substr(start, end - start);
}

void PropertiesSettings::_writeDefault(const std::string &path) {
    std::ofstream file(path);
    if (!file.is_open())
        return;

    file << getDefaultContents();
}

bool PropertiesSettings::_isValidValue(const PropertyDefinition &definition, const std::string &value) {
    switch (definition.mKind) {
        case PropertyKind::String:
            return true;
        case PropertyKind::Bool:
            if (std::string(definition.mKey) == "movement-simulation" || std::string(definition.mKey) == "simulation"
                || std::string(definition.mKey) == "server-authoritative-block-breaking"
                || std::string(definition.mKey) == "disable-client-vibrant-visuals")
                return value == "true" || value == "false";
            return value == "true" || value == "false" || value == "1" || value == "0";
        case PropertyKind::Int: {
            if (!isInteger(value))
                return false;

            const long parsed = std::strtol(value.c_str(), nullptr, 10);
            return parsed >= definition.mMinimum && parsed <= definition.mMaximum;
        }
        case PropertyKind::Float:
            if (!isFloating(value))
                return false;
            if (std::string(definition.mKey) == "server-authoritative-block-breaking-range-scalar"
                || std::string(definition.mKey) == "server-authoritative-block-breaking-pick-range-scalar") {
                const float scalar = std::strtof(value.c_str(), nullptr);
                return std::isfinite(scalar) && scalar > 1.0f;
            }
            return true;
        case PropertyKind::Enum:
            return isListed(value, definition.mValues);
    }

    return true;
}

void PropertiesSettings::_validate() {
    mInvalid.clear();

    for (const PropertyDefinition &definition: getDefinitions()) {
        const auto it = mProperties.find(definition.mKey);
        if (it == mProperties.end())
            continue;

        if (it->second.empty() && definition.mKind != PropertyKind::String) {
            it->second = definition.mDefault;
            continue;
        }

        if (_isValidValue(definition, it->second))
            continue;

        mInvalid.push_back(std::string(definition.mKey) + "=" + it->second);
        it->second = definition.mDefault;
    }
}

void PropertiesSettings::_resolveValues() {
    falcon::ConfigNode node = falcon::ConfigNode::map();
    for (const PropertyDefinition &definition: getDefinitions()) {
        const auto found = mProperties.find(definition.mKey);
        // setProperty takes any text: a wrong one counts as the default until load reports it
        if (found == mProperties.end() || !_isValidValue(definition, found->second))
            continue;

        const std::string &value = found->second;
        switch (definition.mKind) {
            case PropertyKind::Bool:
                node.set(definition.mKey, value == "true" || value == "1");
                break;
            case PropertyKind::Int:
                node.set(definition.mKey, std::atoi(value.c_str()));
                break;
            case PropertyKind::Float:
                node.set(definition.mKey, std::atof(value.c_str()));
                break;
            default:
                node.set(definition.mKey, value);
        }
    }

    ServerProperties values = ServerProperties::read(node);
    // a file predating movement-simulation keeps its behaviour: the former name if set, else strict mode:
    // it asks for the simulation, and used to get it by default
    if (!hasProperty("movement-simulation"))
        values.mMovementSimulation = hasProperty("simulation") ? values.mSimulation : values.mMovementStrict;
    // Falcon's spelling first; the BDS pick-range spelling stays for existing files
    if (!hasProperty("server-authoritative-block-breaking-range-scalar"))
        values.mBlockBreakingRangeScalar = values.mBlockBreakingPickRangeScalar;

    mDisabledCommands = split(values.mDisabledCommands);
    mValues = std::make_shared<const ServerProperties>(std::move(values));
}

namespace {
    // settings that changed name, rewritten in the file at the next start
    const std::map<std::string, std::string, std::less<>> RENAMED = {
            {"experimental-predicted-knockback", "predicted-knockback"},
            {"experimental-predicted-knockback-max-ping", "predicted-knockback-max-ping"}};
}

void PropertiesSettings::_renameFormerKeys(const std::string &path) {
    std::ifstream input(path);
    if (!input.is_open())
        return;

    std::vector<std::string> lines;
    std::set<std::string> keys;
    bool renamed = false;
    const auto keyOf = [](const std::string &line) {
        const std::string trimmed = _trim(line);
        const size_t separator = trimmed.find('=');
        return trimmed.empty() || trimmed[0] == '#' || separator == std::string::npos
                       ? std::string()
                       : _trim(trimmed.substr(0, separator));
    };
    for (std::string line; std::getline(input, line);) {
        const std::string key = keyOf(line);
        keys.insert(key);
        renamed |= RENAMED.contains(key);
        lines.push_back(std::move(line));
    }
    input.close();
    if (!renamed)
        return;

    std::vector<std::string> kept;
    for (const std::string &line: lines) {
        const auto former = RENAMED.find(keyOf(line));
        if (former == RENAMED.end()) {
            kept.push_back(line);
            continue;
        }
        // the description over it names the old setting
        const bool described = !kept.empty() && kept.back().starts_with("# ")
                               && kept.back().find("experimental") != std::string::npos;
        if (described)
            kept.pop_back();
        // already there under its new name: that one was written last
        if (!keys.insert(former->second).second)
            continue;
        if (described)
            kept.push_back(std::string("# ") + findDefinition(former->second)->mDescription);
        kept.push_back(former->second + line.substr(line.find('=')));
    }

    std::ofstream output(path, std::ios::trunc);
    for (const std::string &line: kept)
        output << line << "\n";
}

bool PropertiesSettings::load(const std::string &path) {
    mPath = path;
    mProperties.clear();
    mLoaded = false;
    _renameFormerKeys(path);

    std::ifstream file(path);
    if (!file.is_open()) {
        _writeDefault(path);
        file.open(path);
    }

    if (!file.is_open()) {
        _resolveValues();
        return false;
    }

    std::string line;
    while (std::getline(file, line)) {
        const std::string trimmed = _trim(line);
        if (trimmed.empty() || trimmed[0] == '#')
            continue;

        const size_t separator = trimmed.find('=');
        if (separator == std::string::npos)
            continue;

        const std::string key = _trim(trimmed.substr(0, separator));
        if (key.empty())
            continue;

        const std::string value = _trim(trimmed.substr(separator + 1));
        // still there when the file could not be written
        if (const auto renamed = RENAMED.find(key); renamed != RENAMED.end())
            mProperties.try_emplace(renamed->second, value);
        else
            mProperties[key] = value;
    }

    _validate();
    _resolveValues();

    mLoaded = true;
    return true;
}

bool PropertiesSettings::setProperty(const std::string &key, const std::string &value) {
    mProperties[key] = value;
    _resolveValues();

    std::vector<std::string> lines;
    bool replaced = false;

    std::ifstream input(mPath);
    std::string line;
    while (std::getline(input, line)) {
        const std::string trimmed = _trim(line);
        const size_t separator = trimmed.find('=');
        if (!replaced && !trimmed.empty() && trimmed[0] != '#' && separator != std::string::npos
            && _trim(trimmed.substr(0, separator)) == key) {
            lines.push_back(key + "=" + value);
            replaced = true;
            continue;
        }

        lines.push_back(line);
    }
    input.close();

    if (!replaced)
        lines.push_back(key + "=" + value);

    std::ofstream output(mPath, std::ios::trunc);
    if (!output.is_open())
        return false;

    for (const std::string &entry: lines)
        output << entry << "\n";

    return true;
}

std::vector<std::string> PropertiesSettings::addMissingProperties() {
    if (!mLoaded)
        return {};

    std::vector<std::pair<std::string, std::string>> missing;
    std::string contents;
    for (const PropertyDefinition &definition: getDefinitions()) {
        const std::string key = definition.mKey;
        // set under its other name: written too, it would win over the line the owner edits
        bool named = hasProperty(key) || isInputOnly(key);
        for (const auto &[other, setting]: INPUT_ONLY)
            named |= setting == key && hasProperty(other);
        if (named)
            continue;

        // its value follows another setting while the file lacks it: the one in use is kept
        const std::string value = key == "movement-simulation" ? (getMovementSimulation() ? "true" : "false")
                                                               : definition.mDefault;
        contents += std::string("# ") + definition.mDescription + "\n" + key + "=" + value + "\n";
        missing.emplace_back(key, value);
    }
    if (missing.empty())
        return {};

    // the last line of a file edited by hand often has no end
    bool ended = true;
    {
        std::ifstream input(mPath, std::ios::binary | std::ios::ate);
        if (input.is_open() && input.tellg() > 0) {
            input.seekg(-1, std::ios::end);
            ended = input.get() == '\n';
        }
    }

    // added at the end, never written over: a failure leaves what the owner had
    std::ofstream output(mPath, std::ios::app);
    if (!output.is_open())
        return {};
    if (!ended)
        output << "\n";
    output << contents;
    output.flush();
    if (!output)
        return {};

    std::vector<std::string> added;
    for (auto &[key, value]: missing) {
        added.push_back(key);
        mProperties[key] = std::move(value);
    }
    return added;
}

bool PropertiesSettings::_isKnownProperty(const std::string &key) {
    return findDefinition(key) != nullptr;
}

std::string PropertiesSettings::getUnknownContents() const {
    std::map<std::string, std::string> unknown;

    for (const auto &entry: mProperties) {
        if (!_isKnownProperty(entry.first))
            unknown.insert(entry);
    }

    std::string contents("{");
    for (const auto &entry: unknown) {
        if (contents.size() > 1)
            contents += ", ";

        contents += entry.first;
        contents += "=";
        contents += entry.second;
    }

    contents += "}";
    return contents;
}

bool PropertiesSettings::hasProperty(const std::string &key) const {
    return mProperties.find(key) != mProperties.end();
}

std::string PropertiesSettings::getServerName() const {
    return mValues->mServerName;
}

std::string PropertiesSettings::getLanguage() const {
    return mValues->mLanguage;
}

bool PropertiesSettings::getForceGameType() const {
    return mValues->mForceGameMode;
}

bool PropertiesSettings::getAllowCheats() const {
    return mValues->mAllowCheats;
}

int PropertiesSettings::getMaxPlayers() const {
    return mValues->mMaxPlayers;
}

bool PropertiesSettings::getOnlineMode() const {
    return mValues->mOnlineMode;
}

bool PropertiesSettings::getNetworkEncryption() const {
    return mValues->mNetworkEncryption;
}

bool PropertiesSettings::getAllowList() const {
    return mValues->mAllowList;
}

unsigned short PropertiesSettings::getServerPort() const {
    return (unsigned short) mValues->mServerPort;
}

unsigned short PropertiesSettings::getServerPortV6() const {
    return (unsigned short) mValues->mServerPortV6;
}

std::string PropertiesSettings::getSignalingCertificate() const {
    return mValues->mSignalingCertificate;
}

std::string PropertiesSettings::getSignalingPrivateKey() const {
    return mValues->mSignalingPrivateKey;
}

unsigned short PropertiesSettings::getSignalingExtraPort() const {
    return (unsigned short) mValues->mSignalingExtraPort;
}

std::string PropertiesSettings::getSignalingAcmeDomain() const {
    return mValues->mSignalingAcmeDomain;
}

std::string PropertiesSettings::getSignalingAcmeEmail() const {
    return mValues->mSignalingAcmeEmail;
}

std::string PropertiesSettings::getSignalingAcmeDirectory() const {
    return mValues->mSignalingAcmeDirectory;
}

std::string PropertiesSettings::getSignalingAcmeChallenge() const {
    return mValues->mSignalingAcmeChallenge;
}

bool PropertiesSettings::getEnableRedstone() const {
    return mValues->mEnableRedstone;
}

bool PropertiesSettings::getEnableMobAi() const {
    return mValues->mEnableMobAi;
}

bool PropertiesSettings::getEnableNaturalSpawning() const {
    return mValues->mEnableNaturalSpawning;
}

bool PropertiesSettings::getEnableNether() const {
    return mValues->mEnableNether;
}

bool PropertiesSettings::getEnableEnd() const {
    return mValues->mEnableEnd;
}

bool PropertiesSettings::getEnableLanVisibility() const {
    return mValues->mEnableLanVisibility;
}

int PropertiesSettings::getViewDistance() const {
    return mValues->mViewDistance;
}

int PropertiesSettings::getTickDistance() const {
    return mValues->mTickDistance;
}

int PropertiesSettings::getPlayerIdleTimeout() const {
    return mValues->mPlayerIdleTimeout;
}

int PropertiesSettings::getServerPerformanceWarningThresholdMs() const {
    return mValues->mPerformanceWarningThresholdMs;
}

int PropertiesSettings::getServerPerformanceWarningCooldownMinutes() const {
    return mValues->mPerformanceWarningCooldownMinutes;
}

int PropertiesSettings::getMaxThreads() const {
    return mValues->mMaxThreads;
}

int PropertiesSettings::getChunkEncodeThreads() const {
    return mValues->mChunkEncodeThreads;
}

int PropertiesSettings::getAutoSaveInterval() const {
    return mValues->mAutoSaveInterval;
}

size_t PropertiesSettings::getMaxPendingTicksPerChunk() const {
    return (size_t) mValues->mMaxPendingTicksPerChunk;
}

bool PropertiesSettings::getSaveJournal() const {
    return mValues->mSaveJournal;
}

std::string PropertiesSettings::getLevelName() const {
    return mValues->mLevelName;
}

std::string PropertiesSettings::getLevelSeed() const {
    return mValues->mLevelSeed;
}

std::vector<std::string> PropertiesSettings::getAutoloadWorlds() const {
    return split(mValues->mWorldsAutoload);
}

std::vector<std::string> PropertiesSettings::getTrustedProxies() const {
    return split(mValues->mTrustedProxies);
}

bool PropertiesSettings::getTexturePackRequired() const {
    return mValues->mTexturePackRequired;
}

bool PropertiesSettings::getPluginResourcePacksRequired() const {
    return mValues->mPluginResourcePacksRequired;
}

bool PropertiesSettings::getEncryptAllResourcePacks() const {
    return mValues->mEncryptAllResourcePacks;
}

bool PropertiesSettings::isAnyVersionRequested() const {
    return mValues->mAnyVersion;
}

bool PropertiesSettings::getContentLogFileEnabled() const {
    return mValues->mContentLogFileEnabled;
}

bool PropertiesSettings::getContentLogConsoleOutputEnabled() const {
    return mValues->mContentLogConsoleOutputEnabled;
}

unsigned short PropertiesSettings::getCompressionThreshold() const {
    return (unsigned short) mValues->mCompressionThreshold;
}

bool PropertiesSettings::getDisablePlayerInteraction() const {
    return mValues->mDisablePlayerInteraction;
}

bool PropertiesSettings::getClientSideChunkGenerationEnabled() const {
    return mValues->mClientSideChunkGeneration;
}

bool PropertiesSettings::getSubChunkRequestsEnabled() const {
    return mValues->mSubChunkRequestsEnabled;
}

std::string PropertiesSettings::getClientSideChunkGenerationServerStructures() const {
    return mValues->mClientSideChunkGenerationServerStructures;
}

float PropertiesSettings::getServerBuildRadiusRatio() const {
    const std::string &value = mValues->mServerBuildRadiusRatio;
    if (value.empty() || value == "Disabled")
        return -1.0f;

    char *end = nullptr;
    const float ratio = std::strtof(value.c_str(), &end);
    if (end == value.c_str() || *end != '\0' || !(ratio >= 0.0f && ratio <= 1.0f))
        return -1.0f;

    return ratio;
}

bool PropertiesSettings::getBlockNetworkIdsAreHashes() const {
    return mValues->mBlockNetworkIdsAreHashes;
}

bool PropertiesSettings::getDisableCustomSkins() const {
    return mValues->mDisableCustomSkins;
}

bool PropertiesSettings::getEmitServerTelemetry() const {
    return mValues->mEmitServerTelemetry;
}

bool PropertiesSettings::getCheckVersionUpdates() const {
    return mValues->mCheckVersionUpdates;
}

std::string PropertiesSettings::getAutoUpdate() const {
    return mValues->mAutoUpdate;
}

bool PropertiesSettings::getAllowUnofficialClients() const {
    return mValues->mAllowUnofficialClients;
}

bool PropertiesSettings::getAllowLanWithoutIdentity() const {
    return mValues->mAllowLanWithoutIdentity;
}

bool PropertiesSettings::getProxyMode() const {
    return mValues->mProxyMode;
}

bool PropertiesSettings::getDisableClientVibrantVisuals() const {
    return mValues->mDisableClientVibrantVisuals;
}

int PropertiesSettings::getSkinChangeCooldown() const {
    return mValues->mSkinChangeCooldown;
}

int PropertiesSettings::getSpawnProtection() const {
    return mValues->mSpawnProtection;
}

bool PropertiesSettings::isSpawnProtectionForOperators() const {
    return mValues->mSpawnProtectionOperators == "creative";
}

bool PropertiesSettings::isSpawnProtectionOnCorner() const {
    return mValues->mSpawnProtectionCenter == "corner";
}

int PropertiesSettings::getAutoCompactionInterval() const {
    return mValues->mAutoCompactionInterval;
}

int PropertiesSettings::getMaxGamePacketsPerSecond() const {
    return mValues->mMaxPlayerPacketsPerSecond;
}

int PropertiesSettings::getMaxInboundPacketsPerSecond() const {
    return mValues->mMaxInboundPacketsPerSecond;
}

int PropertiesSettings::getMaxCommandsPerSecond() const {
    return mValues->mMaxCommandsPerSecond;
}

int PropertiesSettings::getMaxChatMessagesPerSecond() const {
    return mValues->mMaxChatMessagesPerSecond;
}

int PropertiesSettings::getMaxFormResponsesPerSecond() const {
    return mValues->mMaxFormResponsesPerSecond;
}

int PropertiesSettings::getMaxMovementPacketsPerSecond() const {
    return mValues->mMaxMovementPacketsPerSecond;
}

int PropertiesSettings::getMaxChatMessageLength() const {
    return mValues->mMaxChatMessageLength;
}

int PropertiesSettings::getWasmPluginMemoryMb() const {
    return mValues->mWasmPluginMemoryMb;
}

int PropertiesSettings::getWasmPluginFuel() const {
    return mValues->mWasmPluginFuel;
}

int PropertiesSettings::getWasmPluginDiskMb() const {
    return mValues->mWasmPluginDiskMb;
}

float PropertiesSettings::getPlayerPositionAcceptanceThreshold() const {
    return mValues->mPlayerPositionAcceptanceThreshold;
}

bool PropertiesSettings::getMovementSimulation() const {
    return mValues->mMovementSimulation;
}

bool PropertiesSettings::getServerAuthoritativeMovementStrict() const {
    return mValues->mMovementStrict;
}

bool PropertiesSettings::getServerAuthoritativeDismountStrict() const {
    return mValues->mDismountStrict;
}

bool PropertiesSettings::getKeepItemCooldowns() const {
    return mValues->mKeepItemCooldowns;
}

bool PropertiesSettings::getPredictedKnockback() const {
    return mValues->mPredictedKnockback;
}

int PropertiesSettings::getPredictedKnockbackMaxPing() const {
    return mValues->mPredictedKnockbackMaxPing;
}

float PropertiesSettings::getPlayerMovementActionDirectionThreshold() const {
    return mValues->mPlayerMovementActionDirectionThreshold;
}

int PropertiesSettings::getPlayerTickThrottledInputBatchSize() const {
    return mValues->mPlayerTickThrottledInputBatchSize;
}

int PropertiesSettings::getPlayerTickThrottledMaxTickCredits() const {
    return mValues->mPlayerTickThrottledMaxTickCredits;
}

bool PropertiesSettings::getServerAuthoritativeBlockBreaking() const {
    return mValues->mBlockBreaking;
}

float PropertiesSettings::getServerAuthoritativeBlockBreakingRangeScalar() const {
    return mValues->mBlockBreakingRangeScalar;
}

TransportLayer PropertiesSettings::getTransportLayer() const {
    return mValues->mTransport == "nethernet" ? TransportLayer::NetherNet : TransportLayer::Unknown;
}

GameType PropertiesSettings::getGameType() const {
    const std::string &value = mValues->mGameMode;

    if (value == "creative")
        return GameType::Creative;
    if (value == "adventure")
        return GameType::Adventure;
    if (value == "spectator")
        return GameType::Spectator;

    return GameType::Survival;
}

Difficulty PropertiesSettings::getDifficulty() const {
    const std::string &value = mValues->mDifficulty;

    if (value == "peaceful")
        return Difficulty::Peaceful;
    if (value == "normal")
        return Difficulty::Normal;
    if (value == "hard")
        return Difficulty::Hard;

    return Difficulty::Easy;
}

PlayerPermission PropertiesSettings::getDefaultPlayerPermissionLevel() const {
    const std::string &value = mValues->mDefaultPlayerPermissionLevel;

    if (value == "visitor")
        return PlayerPermission::Visitor;
    if (value == "operator")
        return PlayerPermission::Operator;

    return PlayerPermission::Member;
}

// the highest rank /op may grant; a rank above it stays reachable by hand-editing the op list
CommandPermission PropertiesSettings::getMaxOpPermissionLevel() const {
    const std::string &value = mValues->mOpPermissionLevel;

    if (value == "admin")
        return CommandPermission::Admin;
    if (value == "host")
        return CommandPermission::Host;
    if (value == "owner")
        return CommandPermission::Owner;

    return CommandPermission::GameDirectors;
}

ContentLogLevel PropertiesSettings::getContentLogLevel() const {
    const std::string &value = mValues->mContentLogLevel;

    if (value == "error")
        return ContentLogLevel::Error;
    if (value == "warning")
        return ContentLogLevel::Warning;
    if (value == "verbose")
        return ContentLogLevel::Verbose;

    return ContentLogLevel::Info;
}

NetworkSettingsPacket::CompressionAlgorithm PropertiesSettings::getCompressionAlgorithm() const {
    if (mValues->mCompressionAlgorithm == "snappy")
        return NetworkSettingsPacket::CompressionAlgorithm::Snappy;

    return NetworkSettingsPacket::CompressionAlgorithm::ZLib;
}

ChatRestrictionLevel PropertiesSettings::getChatRestrictionLevel() const {
    const std::string &value = mValues->mChatRestriction;

    if (value == "Dropped")
        return ChatRestrictionLevel::Dropped;
    if (value == "Disabled")
        return ChatRestrictionLevel::Disabled;

    return ChatRestrictionLevel::None;
}
