#pragma once

#include "Server/PropertiesSettings.h"

#include <falcon/ConfigStruct.hpp>

#include <limits>
#include <string>

FALCON_CONFIG_ENUM(GameType, {GameType::Survival, "survival"}, {GameType::Creative, "creative"},
                   {GameType::Adventure, "adventure"}, {GameType::Spectator, "spectator"})

FALCON_CONFIG_ENUM(Difficulty, {Difficulty::Peaceful, "peaceful"}, {Difficulty::Easy, "easy"},
                   {Difficulty::Normal, "normal"}, {Difficulty::Hard, "hard"})

FALCON_CONFIG_ENUM(PlayerPermission, {PlayerPermission::Visitor, "visitor"}, {PlayerPermission::Member, "member"},
                   {PlayerPermission::Operator, "operator"})

FALCON_CONFIG_ENUM(CommandPermission, {CommandPermission::GameDirectors, "operator"},
                   {CommandPermission::Admin, "admin"}, {CommandPermission::Host, "host"},
                   {CommandPermission::Owner, "owner"})

FALCON_CONFIG_ENUM(ContentLogLevel, {ContentLogLevel::Error, "error"}, {ContentLogLevel::Warning, "warning"},
                   {ContentLogLevel::Info, "info"}, {ContentLogLevel::Verbose, "verbose"})

FALCON_CONFIG_ENUM(NetworkSettingsPacket::CompressionAlgorithm,
                   {NetworkSettingsPacket::CompressionAlgorithm::ZLib, "zlib"},
                   {NetworkSettingsPacket::CompressionAlgorithm::Snappy, "snappy"})

FALCON_CONFIG_ENUM(ChatRestrictionLevel, {ChatRestrictionLevel::None, "None"},
                   {ChatRestrictionLevel::Dropped, "Dropped"}, {ChatRestrictionLevel::Disabled, "Disabled"})

FALCON_CONFIG_ENUM(TransportLayer, {TransportLayer::NetherNet, "nethernet"})

// the settings of server.properties, in the order of the generated file; a description is one line of plain words,
// written above its key. PropertiesSettings reads and writes the file
struct ServerProperties : falcon::ConfigStruct<ServerProperties> {
    static constexpr int UNBOUNDED = std::numeric_limits<int>::max();

    FALCON_CONFIG(mServerName, "server-name", "name shown in the server list", falcon::Default{"Falcon Server"})
    std::string mServerName;

    FALCON_CONFIG(mLanguage, "language",
                  "language for server-side messages such as console replies. Players use their own game language",
                  falcon::Default{"en_US"})
    std::string mLanguage;

    FALCON_CONFIG(mGameMode, "gamemode", "game mode players start in", falcon::Default{GameType::Survival})
    GameType mGameMode;

    FALCON_CONFIG(mForceGameMode, "force-gamemode",
                  "on, players are put back into the server's game mode at every join", falcon::Default{false})
    bool mForceGameMode;

    FALCON_CONFIG(mDifficulty, "difficulty", "world difficulty", falcon::Default{Difficulty::Easy})
    Difficulty mDifficulty;

    FALCON_CONFIG(mAllowCheats, "allow-cheats",
                  "on, cheat commands are available to players allowed to use them, and nobody earns achievements",
                  falcon::Default{true})
    bool mAllowCheats;

    FALCON_CONFIG(mMaxPlayers, "max-players", "players connected at once, above it joins are refused",
                  falcon::Default{10}, falcon::Range{1, UNBOUNDED})
    int mMaxPlayers;

    FALCON_CONFIG(mOnlineMode, "online-mode",
                  "on, players must authenticate with Xbox Live; off, anyone can take any name, an operator's too",
                  falcon::Default{true})
    bool mOnlineMode;

    FALCON_CONFIG(mNetworkEncryption, "network-encryption",
                  "on, the traffic of every client is encrypted after the login; off, only that of signed logins is",
                  falcon::Default{true})
    bool mNetworkEncryption;

    FALCON_CONFIG(mAllowList, "allow-list", "on, only the players of allowlist.json may join", falcon::Default{false})
    bool mAllowList;

    FALCON_CONFIG(mServerPort, "server-port", "port the players connect on", falcon::Default{19132},
                  falcon::Range{1, 65535})
    int mServerPort;

    FALCON_CONFIG(mServerPortV6, "server-portv6",
                  "accepted for the files of the official server, no effect yet: Falcon listens on server-port alone",
                  falcon::Default{19133}, falcon::Range{1, 65535})
    int mServerPortV6;

    FALCON_CONFIG(mEnableRedstone, "enable-redstone", "off, redstone stops simulating", falcon::Default{true})
    bool mEnableRedstone;

    FALCON_CONFIG(mEnableMobAi, "enable-mob-ai", "off, mobs stop acting", falcon::Default{true})
    bool mEnableMobAi;

    FALCON_CONFIG(mEnableNaturalSpawning, "enable-natural-spawning", "off, mobs stop spawning by themselves",
                  falcon::Default{true})
    bool mEnableNaturalSpawning;

    FALCON_CONFIG(mEnableNether, "enable-nether", "off, nether portals still light but take nobody to the Nether",
                  falcon::Default{true})
    bool mEnableNether;

    FALCON_CONFIG(mEnableEnd, "enable-end", "off, end portals still open but take nobody to the End",
                  falcon::Default{true})
    bool mEnableEnd;

    FALCON_CONFIG(mEnableLanVisibility, "enable-lan-visibility",
                  "NetherNet only: off, the server is not listed on the local network, and the other worlds hosted on "
                  "this machine can take players from it; the address of the server still works",
                  falcon::Default{true})
    bool mEnableLanVisibility;

    FALCON_CONFIG(mViewDistance, "view-distance", "chunks sent around each player", falcon::Default{32},
                  falcon::Range{4, 96})
    int mViewDistance;

    FALCON_CONFIG(mTickDistance, "tick-distance", "chunks simulated around each player", falcon::Default{4},
                  falcon::Range{4, 12})
    int mTickDistance;

    FALCON_CONFIG(mPerformanceWarningThresholdMs, "server-performance-warning-threshold-ms",
                  "tick length in milliseconds past which the players are warned, 0 or less never warns",
                  falcon::Default{125}, falcon::Range{std::numeric_limits<int>::min(), UNBOUNDED})
    int mPerformanceWarningThresholdMs;

    FALCON_CONFIG(mPerformanceWarningCooldownMinutes, "server-performance-warning-cooldown-minutes",
                  "minutes before the players are warned again", falcon::Default{2}, falcon::Range{0, UNBOUNDED})
    int mPerformanceWarningCooldownMinutes;

    FALCON_CONFIG(mPlayerIdleTimeout, "player-idle-timeout",
                  "minutes of idleness before a player is kicked, 0 never kicks", falcon::Default{30},
                  falcon::Range{0, UNBOUNDED})
    int mPlayerIdleTimeout;

    FALCON_CONFIG(mMaxThreads, "max-threads", "threads loading and generating chunks, 0 picks by itself",
                  falcon::Default{8}, falcon::Range{0, 256})
    int mMaxThreads;

    FALCON_CONFIG(mChunkEncodeThreads, "chunk-encode-threads",
                  "Falcon only: threads encoding chunk packets beside the main thread, 0 leaves it to the main thread",
                  falcon::Default{0}, falcon::Range{0, 64})
    int mChunkEncodeThreads;

    FALCON_CONFIG(mAutoSaveInterval, "autosave-interval", "ticks between two autosaves, 0 disables",
                  falcon::Default{6000}, falcon::Range{0, UNBOUNDED})
    int mAutoSaveInterval;

    FALCON_CONFIG(mSaveJournal, "save-journal",
                  "Falcon only: on, a crash during a save never leaves the worlds and the players apart; off, saves "
                  "write less to the disk, but a crash can lose or duplicate items. Plugin transactions always use it",
                  falcon::Default{true})
    bool mSaveJournal;

    FALCON_CONFIG(mMaxPendingTicksPerChunk, "max-pending-ticks-per-chunk",
                  "Falcon only: block ticks a chunk can have waiting; a machine built to flood it cannot fill the "
                  "memory. 0 sets no limit, as Bedrock Dedicated Server",
                  falcon::Default{32768}, falcon::Range{0, UNBOUNDED})
    int mMaxPendingTicksPerChunk;

    FALCON_CONFIG(mLevelName, "level-name", "folder of the default world under worlds/",
                  falcon::Default{"Bedrock level"})
    std::string mLevelName;

    FALCON_CONFIG(mLevelSeed, "level-seed", "seed of a new world, empty for a random one", falcon::Default{""})
    std::string mLevelSeed;

    FALCON_CONFIG(mWorldsAutoload, "worlds-autoload", "extra world folders loaded at startup, comma separated",
                  falcon::Default{""})
    std::string mWorldsAutoload;

    FALCON_CONFIG(mDefaultPlayerPermissionLevel, "default-player-permission-level",
                  "permission of the players who are not operators", falcon::Default{PlayerPermission::Member})
    PlayerPermission mDefaultPlayerPermissionLevel;

    // a rank above it stays reachable by hand-editing the op list
    FALCON_CONFIG(mOpPermissionLevel, "op-permission-level", "highest rank /op may grant",
                  falcon::Default{CommandPermission::GameDirectors})
    CommandPermission mOpPermissionLevel;

    FALCON_CONFIG(mTexturePackRequired, "texturepack-required",
                  "on, players must accept the server's resource packs to join", falcon::Default{false})
    bool mTexturePackRequired;

    FALCON_CONFIG(mEncryptAllResourcePacks, "encrypt-all-resource-packs",
                  "on, every resource pack of the server and of its plugins is sent encrypted. A pack without a .key "
                  "file gets a random key, kept in resource_pack_keys. Leave it off for packs players download from a "
                  "CDN",
                  falcon::Default{false})
    bool mEncryptAllResourcePacks;

    FALCON_CONFIG(mPluginResourcePacksRequired, "plugin-resource-packs-required",
                  "require the entire pack offer when a plugin bundles a resource pack. Off leaves "
                  "texturepack-required in effect",
                  falcon::Default{true})
    bool mPluginResourcePacksRequired;

    FALCON_CONFIG(mContentLogFileEnabled, "content-log-file-enabled",
                  "on, what the server's packs and scripts log is also written to a file of the logs folder",
                  falcon::Default{false})
    bool mContentLogFileEnabled;

    FALCON_CONFIG(mContentLogConsoleOutputEnabled, "content-log-console-output-enabled",
                  "off, the server says so at startup; what packs and scripts log is shown in the console either way",
                  falcon::Default{false})
    bool mContentLogConsoleOutputEnabled;

    FALCON_CONFIG(mContentLogLevel, "content-log-level", "least serious message written to the content log file",
                  falcon::Default{ContentLogLevel::Info})
    ContentLogLevel mContentLogLevel;

    FALCON_CONFIG(mCompressionThreshold, "compression-threshold",
                  "size in bytes from which packets are compressed, 0 or 1 compresses them all", falcon::Default{1},
                  falcon::Range{0, 65535})
    int mCompressionThreshold;

    FALCON_CONFIG(mCompressionAlgorithm, "compression-algorithm", "algorithm compressing the packets",
                  falcon::Default{NetworkSettingsPacket::CompressionAlgorithm::ZLib})
    NetworkSettingsPacket::CompressionAlgorithm mCompressionAlgorithm;

    FALCON_CONFIG(mAnyVersion, "any-version",
                  "on, clients of other protocol versions may join; only with allow-unofficial-clients on too",
                  falcon::Default{false})
    bool mAnyVersion;

    FALCON_CONFIG(mChatRestriction, "chat-restriction",
                  "what clients are told about chat: None leaves it open, Dropped drops the players' messages, Disabled "
                  "hides it; the server itself drops nothing",
                  falcon::Default{ChatRestrictionLevel::None})
    ChatRestrictionLevel mChatRestriction;

    FALCON_CONFIG(mDisablePlayerInteraction, "disable-player-interaction",
                  "on, clients are told to ignore the other players when they interact with the world",
                  falcon::Default{false})
    bool mDisablePlayerInteraction;

    FALCON_CONFIG(mClientSideChunkGeneration, "client-side-chunk-generation-enabled",
                  "on, clients generate their chunks locally and the server sends fewer", falcon::Default{false})
    bool mClientSideChunkGeneration;

    FALCON_CONFIG(mClientSideChunkGenerationServerStructures, "client-side-chunk-generation-server-structures",
                  "Falcon only: structures whose chunks stay on the server under client side generation, because Falcon "
                  "does not generate them exactly yet",
                  falcon::Default{"village,temple,shipwreck,monument,ancient_city,trial_chambers"})
    std::string mClientSideChunkGenerationServerStructures;

    FALCON_CONFIG(mBlockNetworkIdsAreHashes, "block-network-ids-are-hashes",
                  "on, clients are told that block network ids are hashes of the block states", falcon::Default{true})
    bool mBlockNetworkIdsAreHashes;

    FALCON_CONFIG(mSubChunkRequestsEnabled, "sub-chunk-requests-enabled",
                  "Falcon only: on, clients ask for a chunk section by section, as from the game's own server; off, they "
                  "get it whole and show it before its light is worked out: dark patches in the distance",
                  falcon::Default{true})
    bool mSubChunkRequestsEnabled;

    FALCON_CONFIG(mDisableCustomSkins, "disable-custom-skins", "on, clients are told not to show custom skins",
                  falcon::Default{false})
    bool mDisableCustomSkins;

    FALCON_CONFIG(mAllowUnofficialClients, "allow-unofficial-clients",
                  "off, a client that does not behave as the game does is refused or removed", falcon::Default{false})
    bool mAllowUnofficialClients;

    FALCON_CONFIG(mAllowLanWithoutIdentity, "allow-lan-without-identity",
                  "on, connections from the local network may leave out the proof the game does not send from the LAN "
                  "worlds list; online-mode still checks who the player is",
                  falcon::Default{true})
    bool mAllowLanWithoutIdentity;

    FALCON_CONFIG(mProxyMode, "proxy-mode",
                  "Falcon only: on, players join through the proxies of trusted-proxies and through nothing else, and "
                  "keep their own Xbox account and address; needs allow-unofficial-clients, and a plugin that reads the "
                  "logins of that proxy",
                  falcon::Default{false})
    bool mProxyMode;

    FALCON_CONFIG(mTrustedProxies, "trusted-proxies",
                  "Falcon only: with proxy-mode, exact addresses the proxies connect from, comma separated. Whoever "
                  "connects from one of them can be any player",
                  falcon::Default{""})
    std::string mTrustedProxies;

    FALCON_CONFIG(mEmitServerTelemetry, "emit-server-telemetry",
                  "on, the server reports its version, system, player count and check counts to the Falcon service",
                  falcon::Default{false})
    bool mEmitServerTelemetry;

    FALCON_CONFIG(mCheckVersionUpdates, "check-version-updates",
                  "off, the server does not ask GitHub which Falcon release, or nightly for a nightly, is the latest",
                  falcon::Default{true})
    bool mCheckVersionUpdates;

    FALCON_CONFIG(mAutoUpdate, "auto-update",
                  "which builds the server installs by itself: the releases, or the nightlies too. It downloads a new one "
                  "while it runs, which starts with the next restart. The build before is kept beside it and comes back "
                  "by itself when the new one crashes as it starts",
                  falcon::Default{"off"}, falcon::Choices{"off", "release", "nightly"})
    std::string mAutoUpdate;

    FALCON_CONFIG(mDisableClientVibrantVisuals, "disable-client-vibrant-visuals",
                  "on, clients are told not to use vibrant visuals", falcon::Default{true})
    bool mDisableClientVibrantVisuals;

    FALCON_CONFIG(mSkinChangeCooldown, "skin-change-cooldown", "seconds a player waits between two skin changes",
                  falcon::Default{30}, falcon::Range{0, UNBOUNDED})
    int mSkinChangeCooldown;

    FALCON_CONFIG(mKeepItemCooldowns, "keep-item-cooldowns",
                  "Falcon only: on, a player who leaves finds their item cooldowns where they were on their return; off, "
                  "they are gone, as on the official server",
                  falcon::Default{false})
    bool mKeepItemCooldowns;

    FALCON_CONFIG(mSpawnProtection, "spawn-protection",
                  "blocks protected on each side of the spawn, a square, from non-operators and indirect changes "
                  "including blasts, fire, fluids and pistons. 0 protects only the spawn column",
                  falcon::Default{16}, falcon::Range{0, UNBOUNDED})
    int mSpawnProtection;

    FALCON_CONFIG(mSpawnProtectionCenter, "spawn-protection-center",
                  "block: the protected square has the spawn block in its middle, 33 by 33 blocks for 16. corner: its "
                  "middle is the exact spawn coordinates, 32 by 32 blocks for 16, for a spawn built around the corner of "
                  "four blocks",
                  falcon::Default{"block"}, falcon::Choices{"block", "corner"})
    std::string mSpawnProtectionCenter;

    FALCON_CONFIG(mSpawnProtectionOperators, "spawn-protection-operators",
                  "always: operators build and use blocks in the protected spawn in any game mode. creative: only in "
                  "creative, in survival they are held off like everyone",
                  falcon::Default{"always"}, falcon::Choices{"always", "creative"})
    std::string mSpawnProtectionOperators;

    FALCON_CONFIG(mMovementSimulation, "movement-simulation",
                  "on, the server replays player movement and corrects the clients that diverge", falcon::Default{false})
    bool mMovementSimulation;

    // former name of movement-simulation: still read, no longer generated
    FALCON_CONFIG(mSimulation, "simulation",
                  "former name of movement-simulation, still read, no longer generated", falcon::Default{true})
    bool mSimulation;

    FALCON_CONFIG(mMovementStrict, "server-authoritative-movement-strict",
                  "on, movement-simulation corrects smaller differences too; no effect without it",
                  falcon::Default{false})
    bool mMovementStrict;

    FALCON_CONFIG(mDismountStrict, "server-authoritative-dismount-strict",
                  "on, the server decides where a player lands when leaving a mount", falcon::Default{false})
    bool mDismountStrict;

    FALCON_CONFIG(mEntityInteractionsStrict, "server-authoritative-entity-interactions-strict",
                  "accepted for the files of the official server, no effect yet", falcon::Default{false})
    bool mEntityInteractionsStrict;

    FALCON_CONFIG(mBlockBreaking, "server-authoritative-block-breaking",
                  "on, the server breaks the block when its own count of the progress is done", falcon::Default{false})
    bool mBlockBreaking;

    FALCON_CONFIG(mBlockBreakingRangeScalar, "server-authoritative-block-breaking-range-scalar",
                  "multiplier of the reach allowed for block breaking, above 1; only with "
                  "server-authoritative-block-breaking on",
                  falcon::Default{1.5})
    float mBlockBreakingRangeScalar;

    FALCON_CONFIG(mBlockBreakingPickRangeScalar, "server-authoritative-block-breaking-pick-range-scalar",
                  "the official server's name for server-authoritative-block-breaking-range-scalar", falcon::Default{1.5})
    float mBlockBreakingPickRangeScalar;

    FALCON_CONFIG(mServerBuildRadiusRatio, "server-build-radius-ratio",
                  "share of the view the server builds itself under client side generation, from 0 to 1; Disabled "
                  "follows the hardware of each client",
                  falcon::Default{"Disabled"})
    std::string mServerBuildRadiusRatio;

    FALCON_CONFIG(mPlayerPositionAcceptanceThreshold, "player-position-acceptance-threshold",
                  "squared distance in blocks a client may drift before movement-simulation corrects it",
                  falcon::Default{0.5})
    float mPlayerPositionAcceptanceThreshold;

    FALCON_CONFIG(mPlayerTickThrottledInputBatchSize, "player-tick-throttled-input-batch-size",
                  "movement inputs a late player may have waiting, the oldest are dropped past it; -1 for no limit",
                  falcon::Default{-1}, falcon::Range{-1, UNBOUNDED})
    int mPlayerTickThrottledInputBatchSize;

    FALCON_CONFIG(mPlayerTickThrottledMaxTickCredits, "player-tick-throttled-max-tick-credits",
                  "ticks a late player may catch up on, -1 for no limit", falcon::Default{-1},
                  falcon::Range{-1, UNBOUNDED})
    int mPlayerTickThrottledMaxTickCredits;

    FALCON_CONFIG(mPlayerMovementActionDirectionThreshold, "player-movement-action-direction-threshold",
                  "how straight a player must look at what they attack, from 0 to 1", falcon::Default{0.85})
    float mPlayerMovementActionDirectionThreshold;

    FALCON_CONFIG(mPredictedKnockback, "predicted-knockback",
                  "Falcon only: on, the others see a player with a ping of 50 ms or more fly off as soon as it is hit, "
                  "then slide to where it really is; hits follow what the attacker sees",
                  falcon::Default{false})
    bool mPredictedKnockback;

    FALCON_CONFIG(mPredictedKnockbackMaxPing, "predicted-knockback-max-ping",
                  "ping in milliseconds over which a player is shown where it really is, as without "
                  "predicted-knockback: the higher, the more of its way is a guess",
                  falcon::Default{500}, falcon::Range{50, 1000})
    int mPredictedKnockbackMaxPing;

    FALCON_CONFIG(mAllowInboundScriptDebugging, "allow-inbound-script-debugging",
                  "accepted for the files of the official server, no effect yet", falcon::Default{false})
    bool mAllowInboundScriptDebugging;

    FALCON_CONFIG(mAllowOutboundScriptDebugging, "allow-outbound-script-debugging",
                  "accepted for the files of the official server, no effect yet", falcon::Default{false})
    bool mAllowOutboundScriptDebugging;

    FALCON_CONFIG(mScriptDebuggerAutoAttach, "script-debugger-auto-attach",
                  "accepted for the files of the official server, no effect yet", falcon::Default{"disabled"})
    std::string mScriptDebuggerAutoAttach;

    FALCON_CONFIG(mDisablePersona, "disable-persona", "accepted for the files of the official server, no effect yet",
                  falcon::Default{false})
    bool mDisablePersona;

    FALCON_CONFIG(mFluidBudgetMs, "fluid-budget-ms", "accepted for the files of the official server, no effect yet",
                  falcon::Default{20}, falcon::Range{-1, UNBOUNDED})
    int mFluidBudgetMs;

    FALCON_CONFIG(mAutoCompactionInterval, "auto-compaction-interval",
                  "seconds between two compactions of the world's database, done when the world is quiet; 0 never "
                  "compacts",
                  falcon::Default{360}, falcon::Range{0, UNBOUNDED})
    int mAutoCompactionInterval;

    FALCON_CONFIG(mMaxInboundPacketsPerSecond, "max-inbound-packets-per-second",
                  "packets one client may send per second before it is disconnected, 0 for no limit",
                  falcon::Default{2500}, falcon::Range{0, UNBOUNDED})
    int mMaxInboundPacketsPerSecond;

    // a new name for max-game-packets-per-second: the 80 it wrote in the files refused players breaking
    // blocks fast in creative
    FALCON_CONFIG(mMaxPlayerPacketsPerSecond, "max-player-packets-per-second",
                  "packets one player may send per second on average before being disconnected, with a reserve for lag "
                  "spikes; chunk, pack and latency packets are not counted, 0 for no limit",
                  falcon::Default{400}, falcon::Range{0, UNBOUNDED})
    int mMaxPlayerPacketsPerSecond;

    FALCON_CONFIG(mMaxCommandsPerSecond, "max-commands-per-second",
                  "commands one player may run per second, 0 for no limit", falcon::Default{10},
                  falcon::Range{0, UNBOUNDED})
    int mMaxCommandsPerSecond;

    FALCON_CONFIG(mDisabledCommands, "disabled-commands",
                  "commands closed to players who are not operators, comma separated; me,tell stops the messages sent "
                  "outside the chat",
                  falcon::Default{""})
    std::string mDisabledCommands;

    FALCON_CONFIG(mMaxChatMessagesPerSecond, "max-chat-messages-per-second",
                  "chat messages one player may send per second, 0 for no limit", falcon::Default{2},
                  falcon::Range{0, UNBOUNDED})
    int mMaxChatMessagesPerSecond;

    FALCON_CONFIG(mMaxFormResponsesPerSecond, "max-form-responses-per-second",
                  "form responses one player may send per second, 0 for no limit", falcon::Default{20},
                  falcon::Range{0, UNBOUNDED})
    int mMaxFormResponsesPerSecond;

    FALCON_CONFIG(mMaxMovementPacketsPerSecond, "max-movement-packets-per-second",
                  "movement packets one player may send per second, 0 for no limit", falcon::Default{40},
                  falcon::Range{0, UNBOUNDED})
    int mMaxMovementPacketsPerSecond;

    FALCON_CONFIG(mMaxChatMessageLength, "max-chat-message-length",
                  "bytes of a chat message, a longer one is dropped; 0 for no limit", falcon::Default{512},
                  falcon::Range{0, UNBOUNDED})
    int mMaxChatMessageLength;

    FALCON_CONFIG(mWasmPluginMemoryMb, "wasm-plugin-memory-mb",
                  "memory one WebAssembly plugin may use, in megabytes", falcon::Default{64}, falcon::Range{1, 4096})
    int mWasmPluginMemoryMb;

    FALCON_CONFIG(mWasmPluginFuel, "wasm-plugin-fuel", "fuel units one call into a WebAssembly plugin may burn",
                  falcon::Default{10000000}, falcon::Range{1, UNBOUNDED})
    int mWasmPluginFuel;

    FALCON_CONFIG(mWasmPluginDiskMb, "wasm-plugin-disk-mb",
                  "disk space the data folder of one WebAssembly plugin may use, in megabytes", falcon::Default{64},
                  falcon::Range{1, 65536})
    int mWasmPluginDiskMb;

    FALCON_CONFIG(mTransport, "transport", "network transport the players connect over",
                  falcon::Default{TransportLayer::NetherNet})
    TransportLayer mTransport;

    FALCON_CONFIG(mSignalingCertificate, "signaling-certificate",
                  "Falcon only: PEM chain and key for https on the signaling port; the game tries https before http",
                  falcon::Default{""})
    std::string mSignalingCertificate;

    FALCON_CONFIG(mSignalingPrivateKey, "signaling-private-key", "private key matching signaling-certificate",
                  falcon::Default{""})
    std::string mSignalingPrivateKey;

    FALCON_CONFIG(mSignalingExtraPort, "signaling-extra-port",
                  "Falcon only: second signaling listener, 0 for none; the game tries 443 and 80 by itself only when "
                  "server-port is 19132",
                  falcon::Default{0}, falcon::Range{0, 65535})
    int mSignalingExtraPort;

    FALCON_CONFIG(mSignalingAcmeDomain, "signaling-acme-domain",
                  "Falcon only: domain the players type, empty for no ACME; the certificate lands in certificates/",
                  falcon::Default{""})
    std::string mSignalingAcmeDomain;

    FALCON_CONFIG(mSignalingAcmeEmail, "signaling-acme-email", "contact email of the ACME account",
                  falcon::Default{""})
    std::string mSignalingAcmeEmail;

    FALCON_CONFIG(mSignalingAcmeDirectory, "signaling-acme-directory",
                  "ACME directory the certificate is requested from",
                  falcon::Default{"https://acme-v02.api.letsencrypt.org/directory"})
    std::string mSignalingAcmeDirectory;

    FALCON_CONFIG(mSignalingAcmeChallenge, "signaling-acme-challenge",
                  "tls-alpn-01 answers on TCP 443, http-01 on TCP 80", falcon::Default{"tls-alpn-01"},
                  falcon::Choices{"tls-alpn-01", "http-01"})
    std::string mSignalingAcmeChallenge;
};
