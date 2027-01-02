#pragma once

#include "Network/NetworkEnums.h"
#include "Protocol/Packets/NetworkSettingsPacket.h"
#include "Protocol/Types/AdventureSettingData.h"
#include "Protocol/Types/StartGameTypes.h"

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

struct ServerProperties;

enum class Difficulty : int { Peaceful = 0, Easy = 1, Normal = 2, Hard = 3 };

enum class ContentLogLevel : int { Error = 0, Warning = 1, Info = 2, Verbose = 3 };

enum class PropertyKind { String, Bool, Int, Float, Enum };

struct PropertyDefinition {
    const char *mKey;
    const char *mDefault;
    PropertyKind mKind;
    int mMinimum;
    int mMaximum;
    const char *mValues;
    const char *mDescription;
};

// BDS-style server.properties; unknown keys kept: a rewrite doesn't lose settings this build ignores.
// The settings are the fields of ServerProperties
class PropertiesSettings {
public:
    static const std::vector<PropertyDefinition> &getDefinitions();

    static const PropertyDefinition *findDefinition(const std::string &key);

    // a whole server.properties: every setting under its description, at its default when values lacks it
    static std::string getContents(const std::unordered_map<std::string, std::string> &values);

    static std::string getDefaultContents();

    PropertiesSettings();

    explicit PropertiesSettings(const std::string &path);

    bool load(const std::string &path);

    bool isLoaded() const {
        return mLoaded;
    }

    const std::string &getPath() const {
        return mPath;
    }

    bool hasProperty(const std::string &key) const;

    const std::vector<std::string> &getInvalidProperties() const {
        return mInvalid;
    }

    std::string getServerName() const;

    std::string getLanguage() const;

    GameType getGameType() const;

    bool getForceGameType() const;

    Difficulty getDifficulty() const;

    bool getAllowCheats() const;

    int getMaxPlayers() const;

    bool getOnlineMode() const;

    bool getNetworkEncryption() const;

    bool getAllowList() const;

    unsigned short getServerPort() const;

    unsigned short getServerPortV6() const;

    std::string getSignalingCertificate() const;

    std::string getSignalingPrivateKey() const;

    unsigned short getSignalingExtraPort() const;

    std::string getSignalingAcmeDomain() const;

    std::string getSignalingAcmeEmail() const;

    std::string getSignalingAcmeDirectory() const;

    std::string getSignalingAcmeChallenge() const;

    bool getEnableRedstone() const;

    bool getEnableMobAi() const;

    bool getEnableNaturalSpawning() const;

    // false: nether portals still light, but standing in one in the Overworld takes nobody to the Nether
    bool getEnableNether() const;

    // false: end portals still open, but stepping in one outside the End takes nobody to the End
    bool getEnableEnd() const;

    bool getEnableLanVisibility() const;

    int getViewDistance() const;

    int getTickDistance() const;

    int getPlayerIdleTimeout() const;

    int getServerPerformanceWarningThresholdMs() const;

    int getServerPerformanceWarningCooldownMinutes() const;

    int getMaxThreads() const;

    int getChunkEncodeThreads() const;

    int getAutoSaveInterval() const;

    size_t getMaxPendingTicksPerChunk() const;

    bool getSaveJournal() const;

    std::string getLevelName() const;

    std::string getLevelSeed() const;

    // comma-separated `worlds-autoload` list
    std::vector<std::string> getAutoloadWorlds() const;

    PlayerPermission getDefaultPlayerPermissionLevel() const;

    CommandPermission getMaxOpPermissionLevel() const;

    bool getTexturePackRequired() const;

    bool getPluginResourcePacksRequired() const;

    // on, a resource pack without a key of its own is encrypted with one the server makes and keeps
    bool getEncryptAllResourcePacks() const;

    // false: only the newest protocol may join
    // client checks are only known for the newest version: other versions are let in only when the
    // checks are off, whatever the file says
    bool getAnyVersion() const {
        return isAnyVersionRequested() && getAllowUnofficialClients();
    }

    bool isAnyVersionRequested() const;

    bool getContentLogFileEnabled() const;

    bool getContentLogConsoleOutputEnabled() const;

    ContentLogLevel getContentLogLevel() const;

    unsigned short getCompressionThreshold() const;

    NetworkSettingsPacket::CompressionAlgorithm getCompressionAlgorithm() const;

    ChatRestrictionLevel getChatRestrictionLevel() const;

    bool getDisablePlayerInteraction() const;

    bool getClientSideChunkGenerationEnabled() const;

    bool getSubChunkRequestsEnabled() const;

    // Comma-separated structure names, as StructureFeature registers them.
    std::string getClientSideChunkGenerationServerStructures() const;

    /**
     * server-build-radius-ratio: the share of the view the server builds for client side generation clients, or a
     * negative value when it is "Disabled" and the ratio follows each client's hardware.
     */
    float getServerBuildRadiusRatio() const;

    bool getBlockNetworkIdsAreHashes() const;

    bool getDisableCustomSkins() const;

    // on, the server reports its version, system, player count and check counts to the Falcon service
    bool getEmitServerTelemetry() const;

    // off, the server does not ask GitHub which Falcon release is the latest
    bool getCheckVersionUpdates() const;

    // off, release or nightly
    std::string getAutoUpdate() const;

    // off, a client that does not behave as the game does is refused or removed
    bool getAllowUnofficialClients() const;

    // on, LAN players from a private address may join without the identity assertion the game leaves out there
    bool getAllowLanWithoutIdentity() const;

    // on, players join through a proxy, the only one to know their account and address
    bool getProxyMode() const;

    // comma-separated `trusted-proxies` list
    std::vector<std::string> getTrustedProxies() const;

    bool getDisableClientVibrantVisuals() const;

    // seconds between two skin changes of one player
    int getSkinChangeCooldown() const;

    int getSpawnProtection() const;

    // true: an operator has to be in creative to change or use the protected spawn
    bool isSpawnProtectionForOperators() const;

    // true: around the corner where the coordinates of the spawn block meet, not around the block
    bool isSpawnProtectionOnCorner() const;

    int getAutoCompactionInterval() const;

    int getMaxGamePacketsPerSecond() const;

    int getMaxInboundPacketsPerSecond() const;

    int getMaxCommandsPerSecond() const;

    int getMaxChatMessagesPerSecond() const;

    int getMaxFormResponsesPerSecond() const;

    int getMaxMovementPacketsPerSecond() const;

    const std::vector<std::string> &getDisabledCommands() const {
        return mDisabledCommands;
    }

    int getMaxChatMessageLength() const;

    int getWasmPluginMemoryMb() const;

    int getWasmPluginFuel() const;

    int getWasmPluginDiskMb() const;

    float getPlayerPositionAcceptanceThreshold() const;

    bool getMovementSimulation() const;

    bool getServerAuthoritativeMovementStrict() const;

    bool getServerAuthoritativeDismountStrict() const;

    bool getKeepItemCooldowns() const;

    bool getPredictedKnockback() const;

    int getPredictedKnockbackMaxPing() const;

    float getPlayerMovementActionDirectionThreshold() const;

    int getPlayerTickThrottledInputBatchSize() const;

    int getPlayerTickThrottledMaxTickCredits() const;

    bool getServerAuthoritativeBlockBreaking() const;

    float getServerAuthoritativeBlockBreakingRangeScalar() const;

    TransportLayer getTransportLayer() const;

    bool setProperty(const std::string &key, const std::string &value);

    // writes at the end of the file, under their descriptions, the settings it lacks: those a newer build brought.
    // What is there stays as it is; returns the settings written, none when the file cannot be
    std::vector<std::string> addMissingProperties();

    // the way BDS reports them at startup
    std::string getUnknownContents() const;

private:
    static bool _isKnownProperty(const std::string &key);

    static std::string _trim(const std::string &value);

    static void _writeDefault(const std::string &path);

    static void _renameFormerKeys(const std::string &path);

    static bool _isValidValue(const PropertyDefinition &definition, const std::string &value);

    void _validate();

    void _resolveValues();

    std::string mPath;
    bool mLoaded;
    // shared by the copies, replaced as a whole by every change
    std::shared_ptr<const ServerProperties> mValues;
    std::vector<std::string> mDisabledCommands;
    // the texts of the file, the keys this build does not know among them
    std::unordered_map<std::string, std::string> mProperties;
    std::vector<std::string> mInvalid;
};
