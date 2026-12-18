#pragma once
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <bcrypt.h>
#include <shellapi.h>
#include <cstring>
#include "campaign.hpp"

namespace steam500 {
// Steam Win32 client 26742518 and SRCDS 26742533 (1.0.4.5) share these
// engine, server and cvar binaries. Fail closed after a game update.
constexpr char engineHash[] = "2B58FBB3B1084B8FC52C0702D8C859C2B7F709983396698ED5479DF49701C63C";
constexpr char serverHash[] = "D2C56417DFB1C3465D7578A0ED5ADD16DD6313E1FB25989128B63EEA3CDD680B";
constexpr char cvarHash[]   = "8BA16039901AA61A8C8999A1304CE03651A84B69A381E5212BF97A693092E65E";
constexpr char clientHash[] = "5B43ECE7CD0AB24F77386BF678F9581F07589A85B921E389E6399F59AABD7CFB";
constexpr char vguiHash[]   = "E71327C77998A4544A33DD4F4D6DE5569B4EBD81A6066B46DBDD46A8B44E9852";
constexpr char materialHash[] = "53BDF3D3646A7C0CFF29F1EBC4375DBD51E9D50E99983A9F3B3508BCED80A6BD";
constexpr char dedicatedHash[] = "39EDB953BBC5EE12E09403E08723D8834C0AED7699691CCA62FCCB50D353939A";
constexpr char srcdsHash[] = "BA726DBD3FDEEAFF7D64B349A50FCF5B71ADF7C130ED47CF8DD6859404C112B5";
constexpr char steamApiHash[] = "7ED31B27B2F64F2D1B115BC6065DC719538FF4277C2F16878AC883CE7300FDB4";

inline bool verified(HMODULE module, const char* expected) {
    wchar_t path[MAX_PATH];
    if (!module) return false;
    const auto n = GetModuleFileNameW(module, path, MAX_PATH);
    if (!n || n >= MAX_PATH) return false;

    const HANDLE file = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_DELETE,
                                    nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) return false;
    BCRYPT_ALG_HANDLE alg = nullptr;
    BCRYPT_HASH_HANDLE hash = nullptr;
    bool ok = BCryptOpenAlgorithmProvider(&alg, BCRYPT_SHA256_ALGORITHM, nullptr, 0) == 0 &&
              BCryptCreateHash(alg, &hash, nullptr, 0, nullptr, 0, 0) == 0;
    BYTE buffer[32768], digest[32];
    while (ok) {
        DWORD bytes = 0;
        ok = ReadFile(file, buffer, sizeof buffer, &bytes, nullptr) != FALSE;
        if (!ok || !bytes) break;
        ok = BCryptHashData(hash, buffer, bytes, 0) == 0;
    }
    ok = ok && BCryptFinishHash(hash, digest, sizeof digest, 0) == 0;
    if (hash) BCryptDestroyHash(hash);
    if (alg) BCryptCloseAlgorithmProvider(alg, 0);
    CloseHandle(file);
    if (!ok) return false;
    constexpr char digits[] = "0123456789ABCDEF";
    for (int i = 0; i != 32; ++i) {
        if (digits[digest[i] >> 4] != expected[i*2] ||
            digits[digest[i] & 15] != expected[i*2+1]) return false;
    }
    return true;
}

inline int requestedPlayers(bool& hudOnly) {
    hudOnly = false;
    int count = 0;
    auto args = CommandLineToArgvW(GetCommandLineW(), &count);
    if (!args) return 0;
    int players = campaign::defaultPlayers;
    bool feature = false, localPlugins = false;
    for (int i = 1; i < count; ++i) {
        if (!wcscmp(args[i], L"-campaign6")) feature = true;
        if (!wcscmp(args[i], L"-insecure")) localPlugins = true;
        if (!wcscmp(args[i], L"-c6hudonly")) hudOnly = true;
        if (!wcscmp(args[i], L"-c6players")) {
            players = campaign::parsePlayers(i + 1 < count ? args[++i] : nullptr);
            if (!players) break;
        }
    }
    LocalFree(args);
    return feature && localPlugins ? players : 0;
}
} // namespace steam500
