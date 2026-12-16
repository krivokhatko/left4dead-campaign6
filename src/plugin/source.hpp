#pragma once
#include <cstddef>
#include <cstdint>

// Small x86 ABI view of L4D1. Slot numbers are zero-based; no game SDK
// libraries, copied engine code, SourceMod or Metamod are linked.
namespace source {
static_assert(sizeof(void*) == 4, "Steam L4D1 requires a 32-bit plugin");
#ifdef __linux__
using Factory = void* (*)(const char*, int*);
#else
using Factory = void* (__cdecl*)(const char*, int*);
#endif
using Table = void**;

template<int slot, class R, class... Args>
R call(void* instance, Args... args) {
#ifdef __linux__
    using Method = R(*)(void*, Args...);
#else
    using Method = R(__thiscall*)(void*, Args...);
#endif
    return reinterpret_cast<Method>((*static_cast<Table*>(instance))[slot])(instance, args...);
}

struct Edict {
    int flags, serial;
    void *networkable, *entity;
    bool occupied() const { return entity && !(flags & 2); }
};
static_assert(sizeof(Edict) == 16);

struct ConVar {
    void *base, *next;
    int registered;
    const char *name, *help;
    int flags;
    void* iConVar;
    ConVar* parent;
    const char *initial, *text;
    int length;
    float real;
    int value;
    struct Bounds {
        int hasMin;
        float minimum;
        int hasMax;
        float maximum;
    } bounds;
    void set(int n) {
        // GCC preserves declaration order, MSVC reverses these overloads.
#ifdef __linux__
        if (n != value) call<2, void>(&iConVar, n);
#else
        if (n != value) call<0, void>(&iConVar, n);
#endif
    }
};
static_assert(offsetof(ConVar, value) == 48 && offsetof(ConVar, bounds) == 52 &&
              offsetof(ConVar::Bounds, maximum) == 12);

inline ConVar* find(void* cvars, const char* name) {
    auto* var = call<12, ConVar*>(cvars, name); // ICvar::FindVar
    return var ? var->parent : nullptr;
}

// ISERVERPLUGINCALLBACKS002, with default no-ops for unused notifications.
// The interface has no virtual destructor: the engine borrows a singleton.
class Callbacks {
public:
    virtual bool Load(Factory, Factory) = 0;
    virtual void Unload() = 0;
    virtual void Pause() = 0;
    virtual void UnPause() = 0;
    virtual const char* GetPluginDescription() = 0;
    virtual void LevelInit(const char*) {}
    virtual void ServerActivate(Edict*, int, int) = 0;
    virtual void GameFrame(bool) = 0;
    virtual void LevelShutdown() = 0;
    virtual void ClientActive(Edict*) {}
    virtual void ClientDisconnect(Edict*) {}
    virtual void ClientPutInServer(Edict*, const char*) {}
    virtual void SetCommandClient(int) {}
    virtual void ClientSettingsChanged(Edict*) {}
    virtual int ClientConnect(bool*, Edict*, const char*, const char*, char*, int) { return 0; }
    virtual int ClientCommand(Edict*, const void*) { return 0; }
    virtual int NetworkIDValidated(const char*, const char*) { return 0; }
    virtual void OnQueryCvarValueFinished(int, Edict*, int, const char*, const char*) {}
};
} // namespace source
