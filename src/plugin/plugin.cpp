#ifdef __linux__
#include "linux_build.hpp"
#else
#include "build.hpp"
#endif
#include "source.hpp"
#include "campaign.hpp"
#include "checkpoint.hpp"
#include "finale.hpp"
#if defined(CAMPAIGN6_DEDICATED) && defined(_WIN32)
#include "dedicated.hpp"
#elif !defined(CAMPAIGN6_DEDICATED)
#include "hud.hpp"
#endif
#include <array>
#include <cstdio>

// Keep RTTI stable across checkouts: MSVC embeds a path-dependent hash
// in the type name for a class in an anonymous namespace.
namespace campaign6 {
using namespace source;

#ifdef CAMPAIGN6_DEDICATED
constexpr bool dedicated = true;
#else
constexpr bool dedicated = false;
#endif

using Msg = void (*)(const char*, ...);
Msg logMessage;

// Layout of the two host-side objects in the pinned Steam build.
// g_pGameRules is the same pointer returned by terror_gamerules_data.
// The engine has 18 client records (bots included); do NOT reduce that
// pool to six. m_numGameSlots only limits connecting humans.
#ifdef __linux__
using namespace linux_server;
constexpr int prefix = 2; // Itanium ABI: offset-to-top and typeinfo
template<int N>
int humanCapacity(void*) { return N; }
#else
constexpr int prefix = 1; // MSVC RTTI locator
constexpr unsigned rulesPointer = 0x5ec2bc;
constexpr unsigned rulesTable = 0x4d8d64;
constexpr unsigned humanLimitMethod = 0x268cc0;
constexpr unsigned serverObject = 0x560e68;
constexpr unsigned serverTable = 0x31c054;
constexpr unsigned slotOffset = 0x180;
constexpr int methodCount = 177;
constexpr int humanLimitIndex = 131;

// The zero-argument x86 __thiscall getter only takes ECX (this).
template<int N>
int __fastcall humanCapacity(void*) { return N; }
#endif

struct Rules {
    Table** current = nullptr;
    Table original = nullptr;
    Table* bound = nullptr;
    std::array<void*, methodCount+prefix> local{};

    bool bind(void* server) {
        auto* base = reinterpret_cast<unsigned char*>(server);
        current = reinterpret_cast<Table**>(base + rulesPointer);
        original = reinterpret_cast<Table>(base + rulesTable);
        return original[humanLimitIndex] == base + humanLimitMethod;
    }
    bool install(int capacity) {
        if (!*current || **current != original) return false;
        // Copy the ABI prefix and the complete table. Only this map's
        // rules instance uses our copy. Engine code pages stay untouched.
        std::memcpy(local.data(), original - prefix, sizeof(local));
        local[prefix + humanLimitIndex] = reinterpret_cast<void*>(
            capacity == 3 ? &humanCapacity<3> :
            capacity == 5 ? &humanCapacity<5> : &humanCapacity<6>);
        bound = *current;
        *bound = local.data()+prefix;
        return true;
    }
    void restore() {
        if (bound && *current == bound && *bound == local.data()+prefix) *bound = original;
        bound = nullptr;
    }
};

class Plugin final : public Callbacks {
    void *engine = nullptr, *players = nullptr, *clients = nullptr, *helpers = nullptr;
    ConVar *mode = nullptr, *limit = nullptr, *visible = nullptr, *lobby = nullptr;
    int* slots = nullptr;
    int oldSlots = 0, oldLimit = 0, oldVisible = 0, oldLobby = 0;
    float oldMax = 0;
    ConVar::Bounds oldVisibleBounds{}, oldLobbyBounds{};
    Rules rules;
    Checkpoint checkpoint;
#if defined(CAMPAIGN6_DEDICATED) && defined(_WIN32)
    srcds::SteamExit steamExit;
#elif !defined(CAMPAIGN6_DEDICATED)
    hud::Display display;
#endif
    finale::Seats seats;
    bool isFinale = false;
    std::uint64_t nextSeatCheck = 0;
    int seatCount = -2;
    Edict* edicts = nullptr;
    int maxClients = 0;
    int capacity = 0;
    bool hudOnly = false;
    bool active = false;
    std::uint64_t nextPoll = 0;
    campaign::Fill fill;
    campaign::Roster last;
    std::array<campaign::Arrival, 33> arrivals{};

    int humanLimit() const {
        return call<18,int>(clients); // IServerGameClients::GetMaxHumanPlayers
    }
    void activate() {
        if (hudOnly || active || !edicts || !campaign::supported(mode->text)) return;
        if (maxClients < capacity || maxClients > 32 || *slots < 0 || *slots > 32 ||
            !limit->bounds.hasMax || limit->bounds.maximum != 4 ||
            humanLimit() != 4 || !rules.install(capacity)) {
            logMessage("[Campaign6] Incompatible map or settings; not activated.\n");
            return;
        }
        if (!checkpoint.install(capacity)) {
            rules.restore();
            logMessage("[Campaign6] Unexpected survivor team; not activated.\n");
            return;
        }
        oldSlots = *slots;
        oldLimit = limit->value;
        oldMax = limit->bounds.maximum;
        oldVisible = visible->value;
        oldVisibleBounds = visible->bounds;
        oldLobby = lobby->value;
        oldLobbyBounds = lobby->bounds;
        active = true;
        const float size = static_cast<float>(capacity);
        limit->bounds.maximum = size;
        limit->set(capacity);
        // server.cfg runs after activation. A hibernating SRCDS may not
        // call GameFrame. Keep both the advertised capacity and direct
        // connections in effect even before the first guest joins.
        visible->bounds = {1,size,1,size};
        visible->set(capacity);
        lobby->bounds = {1,0,1,0};
        lobby->set(0);
        *slots = capacity;
        if (humanLimit() != capacity || limit->value != capacity ||
            visible->value != capacity || lobby->value != 0) {
            logMessage("[Campaign6] Settings rejected; restoring stock rules.\n");
            deactivate();
            return;
        }
        logMessage("[Campaign6] coop: humans=%d gameSlots=%d (was %d) survivor_limit=%d "
                   "visible=%d lobbyOnly=%d clientPool=%d\n",
                   humanLimit(), *slots, oldSlots, limit->value, visible->value, lobby->value, maxClients);
        last = {};
        fill = {};
        arrivals = {};
        nextPoll = 0;
        nextSeatCheck = 0;
        seatCount = -2;
    }
    void deactivate() {
        if (!active) return;
        active = false;
        checkpoint.restore();
        rules.restore();
        if (*slots == capacity) *slots = oldSlots;
        limit->bounds.maximum = oldMax;
        limit->set(oldLimit);
        visible->bounds = oldVisibleBounds;
        visible->set(oldVisible);
        lobby->bounds = oldLobbyBounds;
        lobby->set(oldLobby);
        logMessage("[Campaign6] Stock settings restored.\n");
    }
    void pollRoster() {
        campaign::Roster r;
        r.poolFull = true;
        struct Guest { int slot, user, team; };
        Guest guests[32]{};
        int count = 0;
        for (int i = 1; i <= maxClients; ++i) {
            auto* e = &edicts[i];
            if (!e->occupied()) {
                r.poolFull = false;
                continue;
            }
            auto* info = call<0,void*>(players, e);
            if (!info || !call<7,bool>(info)) continue;
            const auto fake = call<11,bool>(info);
            const int team = call<3,int>(info);
            const int user = call<1,int>(info);
            r.player(i, user, fake, team, call<12,bool>(info));
            if (campaign::remotePlayer(dedicated, i, fake))
                guests[count++] = {i,user,team};
        }
        // A bot can be rescued or taken over later in the same enumeration.
        // Use the complete current sample and send at most one command.
        Edict* newcomer = nullptr;
        const char* command = nullptr;
        for (int i = 0; i < count; ++i) {
            const auto& g = guests[i];
            if (auto* step = arrivals[g.slot].poll(g.user,g.team,r,last,!newcomer)) {
                newcomer = &edicts[g.slot];
                command = step;
            }
        }
        if (newcomer) {
            // Let the game select an available bot and handle takeover.
            logMessage("[Campaign6] New arrival: %s\n", command);
            call<1,void>(helpers, newcomer, command);
        }
        if (!(r == last)) {
            logMessage("[Campaign6] %d humans, %d survivors (%d bots, %d alive)\n",
                       r.humans, r.survivors, r.bots, r.alive);
            last = r;
        }
        if (auto* cmd = fill.poll(r, capacity, !newcomer)) {
            logMessage("[Campaign6] %s", cmd);
            call<36,void>(engine, cmd); // IVEngineServer::ServerCommand
        }
    }
public:
    bool Load(Factory engineFactory, Factory gameFactory) override {
#ifdef __linux__
        unsigned char *host = nullptr, *server = nullptr;
        capacity = linux_server::requestedPlayers();
        if (!capacity || !engineFactory || !gameFactory ||
            !linux_server::bind(host, server, logMessage)) return false;
#else
        auto tier0 = GetModuleHandleW(L"tier0.dll");
        capacity = steam500::requestedPlayers(hudOnly);
        if (!tier0 || !capacity || !engineFactory || !gameFactory) return false;
        const auto proc = GetProcAddress(tier0, "Msg");
        if (!proc) return false;
        std::memcpy(&logMessage, &proc, sizeof(proc));
        auto server = GetModuleHandleW(L"server.dll");
        auto host = GetModuleHandleW(L"engine.dll");
        if (!steam500::verified(server, steam500::serverHash) ||
            !steam500::verified(host, steam500::engineHash) ||
            !steam500::verified(GetModuleHandleW(L"vstdlib.dll"), steam500::cvarHash)) {
            logMessage("[Campaign6] Unsupported game build. No changes made.\n");
            return false;
        }

#ifdef CAMPAIGN6_DEDICATED
        if (hudOnly || !steam500::verified(GetModuleHandleW(nullptr), steam500::srcdsHash) ||
            !steam500::verified(GetModuleHandleW(L"dedicated.dll"), steam500::dedicatedHash) ||
            !steamExit.bind()) {
            logMessage("[Campaign6] Expected Windows SRCDS build 26742533. No changes made.\n");
            return false;
        }
#endif
#endif
        engine = engineFactory("VEngineServer022", nullptr);
        if (!engine || call<2,bool>(engine) != dedicated) { // IsDedicatedServer
            logMessage("[Campaign6] Wrong plugin for this host. No changes made.\n");
            return false;
        }
        auto* cvars = engineFactory("VEngineCvar007", nullptr);
        if (!cvars) return false;
        mode = find(cvars, "mp_gamemode");
        if (!mode) return false;
#ifndef CAMPAIGN6_DEDICATED
        if (hudOnly) {
            // Do not bind server objects or change any server rules in guest mode.
            if (!display.load(cvars, mode, logMessage)) return false;
            logMessage("[Campaign6] Guest HUD only. Server settings unchanged.\n");
            return true;
        }
#endif
        auto* base = reinterpret_cast<unsigned char*>(host);
        auto* sv = base + serverObject;
        if (*reinterpret_cast<void**>(sv) != base + serverTable || !rules.bind(server) ||
            !checkpoint.bind(reinterpret_cast<unsigned char*>(server))) {
            logMessage("[Campaign6] Unexpected engine objects. No changes made.\n");
            return false;
        }
        slots = reinterpret_cast<int*>(sv + slotOffset);
        helpers = engineFactory("ISERVERPLUGINHELPERS001", nullptr);
        players = gameFactory("PlayerInfoManager002", nullptr);
        clients = gameFactory("ServerGameClients003", nullptr);
        seats.bind(gameFactory("VSERVERTOOLS001", nullptr), reinterpret_cast<unsigned char*>(server));
        if (!helpers || !players || !clients) {
            logMessage("[Campaign6] Cannot obtain Source interfaces.\n");
            return false;
        }
        limit = find(cvars, "survivor_limit");
        visible = find(cvars, "sv_visiblemaxplayers");
        lobby = find(cvars, "sv_allow_lobby_connect_only");
        if (!limit || !visible || !lobby) {
            logMessage("[Campaign6] Missing required game variables.\n");
            return false;
        }
#ifdef CAMPAIGN6_DEDICATED
        logMessage("[Campaign6] Loaded for SRCDS build 26742533 (%d players).\n", capacity);
#else
        if (!display.load(cvars, mode, logMessage)) {
            logMessage("[Campaign6] Unsupported client HUD. No changes made.\n");
            return false;
        }
        logMessage("[Campaign6] Loaded for L4D1 build 26742518 (%d players).\n", capacity);
#endif
        return true;
    }
    void Unload() override {
#if defined(CAMPAIGN6_DEDICATED) && defined(_WIN32)
        // Test *before* our fallback LevelShutdown: a manual plugin_unload
        // while the map is running must not touch the host's Steam context.
        if (steamExit.finish(!edicts && !active))
            logMessage("[Campaign6] Released residual SRCDS Steamworks context.\n");
#elif !defined(CAMPAIGN6_DEDICATED)
        display.unload();
#endif
        LevelShutdown();
    }
    void Pause() override { deactivate(); }
    void UnPause() override { activate(); }
    const char* GetPluginDescription() override {
#ifdef __linux__
        return "Campaign6 - L4D1 Campaign (3/5/6 survivors)";
#else
        return "Campaign6 - L4D1 five/six-survivor Campaign";
#endif
    }
    void LevelInit(const char* name) override {
        if (hudOnly) return;
        isFinale = finale::supported(name);
        logMessage("[Campaign6] Level: %s\n", name);
    }
    void ServerActivate(Edict* list, int, int count) override {
        if (hudOnly) return;
#if defined(CAMPAIGN6_DEDICATED) && defined(_WIN32)
        steamExit.started = true;
#endif
        edicts = list;
        maxClients = count;
        activate();
    }
    void GameFrame(bool simulating) override {
        if (!active || !simulating || GetTickCount64() < nextPoll) return;
        nextPoll = GetTickCount64() + 250;
        if (!campaign::supported(mode->text)) {
            deactivate();
            return;
        }
        // The engine can reapply its map settings after ServerActivate.
        if (*slots != capacity) *slots = capacity;
        limit->set(capacity);
        // Leave room for saved players and placeholders while the Director
        // waits for the other clients. Don't take over or fill their slots.
        if (checkpoint.transitioning()) return;
        pollRoster();
        // Death Toll creates the boat and its seats late, not at map load.
        // The director can also replace map entities after a team wipe.
        if (isFinale && last.survivors > campaign::vanilla && nextPoll >= nextSeatCheck) {
            const int count = seats.extend(capacity);
            if (count != seatCount)
                logMessage("[Campaign6] Rescue positions: %d\n", count);
            seatCount = count;
            nextSeatCheck = nextPoll + (count == capacity ? 5000 : 1000);
        }
    }
    void LevelShutdown() override {
        deactivate();
        edicts = nullptr;
    }
};
Plugin plugin;
} // namespace campaign6

#ifdef __linux__
extern "C" __attribute__((visibility("default")))
#else
extern "C" __declspec(dllexport)
#endif
void* CreateInterface(const char* name, int* result) {
    const bool valid = name && std::strcmp(name, "ISERVERPLUGINCALLBACKS002") == 0;
    if (result) *result = valid ? 0 : 1;
    return valid ? static_cast<source::Callbacks*>(&campaign6::plugin) : nullptr;
}
