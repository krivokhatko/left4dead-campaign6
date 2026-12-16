#pragma once
#if !defined(__i386__) || !defined(CAMPAIGN6_DEDICATED)
#error The native Linux plugin is for 32-bit SRCDS only
#endif
#include <cstdio>
#include <cstring>
#include <cstdint>
#include <ctime>
#include <link.h>
#include <dlfcn.h>
#include "campaign.hpp"

namespace linux_server {
inline std::uint64_t GetTickCount64() {
    timespec ts{};
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return std::uint64_t(ts.tv_sec) * 1000 + ts.tv_nsec / 1000000;
}

inline int requestedPlayers() {
    auto* file = std::fopen("/proc/self/cmdline", "rb");
    if (!file) return 0;
    char argv[8192]{};
    const auto n = std::fread(argv, 1, sizeof argv, file);
    std::fclose(file);
    if (!n || n == sizeof argv || argv[n - 1]) return 0;
    bool enabled = false, insecure = false;
    int capacity = campaign::defaultPlayers; // the same default as on Windows
    for (auto* p = argv; p < argv + n; p += std::strlen(p)+1) {
        if (!std::strcmp(p, "-campaign6")) enabled = true;
        if (!std::strcmp(p, "-insecure")) insecure = true;
        if (!std::strcmp(p, "-c6players")) {
            p += std::strlen(p)+1;
            if (p >= argv+n || std::strlen(p) != 1 ||
                (p[0] != '3' && p[0] != '5' && p[0] != '6')) return 0;
            capacity = p[0] - '0';
        }
    }
    return enabled && insecure ? capacity : 0;
}

// ELF32/i386, Steam app 222840 build 26742533. Pointers use the load
// bias, never a fixed process address. Table addresses skip two ABI words.
constexpr unsigned rulesPointer = 0xc1fb68; // g_pGameRules
constexpr unsigned rulesTable = 0xb46508; // CTerrorGameRules
constexpr unsigned humanLimitMethod = 0x2c9806;
constexpr unsigned serverObject = 0x340800; // sv
constexpr unsigned serverTable = 0x2d93e8; // CGameServer
constexpr unsigned slotOffset = 0x178;
constexpr int methodCount = 178;
constexpr int humanLimitIndex = 132;

// Also check the *loaded* objects' GNU build IDs before using any layouts.
// Linux provisioning separately checks the on-disk files with sha256sum.
struct Module {
    const char* file;
    const char* id;
    const char* path = nullptr;
    unsigned char* base = nullptr;
};

inline bool matches(const dl_phdr_info& module, const char* expected) {
    for (unsigned i = 0; i < module.dlpi_phnum; i++) {
        const auto& segment = module.dlpi_phdr[i];
        if (segment.p_type != PT_NOTE) continue;
        auto* p = reinterpret_cast<const unsigned char*>(module.dlpi_addr + segment.p_vaddr);
        auto* end = p + segment.p_filesz;
        while (end-p >= static_cast<int>(sizeof(Elf32_Nhdr))) {
            Elf32_Nhdr h;
            std::memcpy(&h, p, sizeof h);
            p += sizeof h;
            const auto available = static_cast<unsigned>(end-p);
            if (h.n_namesz > available || h.n_descsz > available) break;
            const auto names = (h.n_namesz+3u) & ~3u, bytes = (h.n_descsz+3u) & ~3u;
            if (names > available || bytes > available-names) break;
            if (h.n_type == NT_GNU_BUILD_ID && h.n_namesz == 4 && h.n_descsz == 20 &&
                !std::memcmp(p,"GNU",4)) {
                constexpr char hex[] = "0123456789abcdef";
                for (unsigned j = 0; j < 20; ++j) {
                    const unsigned char value = p[names+j];
                    if (hex[value>>4] != expected[2*j] || hex[value&15] != expected[2*j+1]) return false;
                }
                return true;
            }
            p += names + bytes;
        }
    }
    return false;
}

inline bool bind(unsigned char*& host, unsigned char*& server, void (*&msg)(const char*, ...)) {
    Module files[] = {
        {"engine.so", "03a5155fddd1fb624d60d460646907e1938433ec"},
        {"server.so", "d83f213f17cd33b2fe95c94e701805a55535b316"},
        {"libtier0.so", "99cfd82965dce6f3366616b5b56ad6bf92a7f67d"},
        {"libvstdlib.so", "7192a75926c77ed1a01ced6b55dc313bf1af22fa"},
        {"dedicated.so", "6984ddbce729b956b449ebdfee7c7b3d5bdd2f85"},
        {"", "689364eb731e694434ccf64ace913a16bfce9631"}, // main executable
    };
    auto visit = [](dl_phdr_info* info, std::size_t, void* data) -> int {
        const auto* slash = std::strrchr(info->dlpi_name, '/');
        const char* name = slash ? slash+1 : info->dlpi_name;
        for (auto& entry : *static_cast<decltype(files)*>(data)) {
            if (std::strcmp(name, entry.file)) continue;
            if (entry.path || !matches(*info, entry.id)) return 1;
            entry.path = info->dlpi_name;
            entry.base = reinterpret_cast<unsigned char*>(info->dlpi_addr);
        }
        return 0;
    };
    if (dl_iterate_phdr(visit, &files)) return false;
    for (auto& entry : files) if (!entry.path) return false;
    host = files[0].base;
    server = files[1].base;
    void* tier = dlopen(files[2].path, RTLD_LAZY | RTLD_NOLOAD);
    if (!tier) return false;
    msg = reinterpret_cast<decltype(+msg)>(dlsym(tier, "Msg"));
    dlclose(tier);
    return msg && host && server;
}
} // namespace linux_server
