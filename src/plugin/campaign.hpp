#pragma once
#include <array>
#include <cstring>
#include <cwchar>

namespace campaign {
constexpr int vanilla = 4;
constexpr int defaultPlayers = 6;

inline int parsePlayers(const wchar_t* value) {
    if (value && !std::wcscmp(value, L"5")) return 5;
    if (value && !std::wcscmp(value, L"6")) return 6;
    return 0;
}

inline bool supported(const char* mode) {
    return mode && std::strcmp(mode, "coop") == 0;
}

// Only the saved-bot loop tests "team size < 4" instead of survivor_limit.
// Stop at the requested size for a trio, or allow extra records for larger teams.
inline int checkpointCount(int count, int capacity, bool restoringBot) {
    if (!restoringBot) return count;
    if (count < vanilla && count >= capacity) return vanilla;
    if (count >= vanilla && count < capacity) return vanilla - 1;
    return count;
}

// Only the listen host owns a local slot. On SRCDS, even the first client
// can arrive as a spectator or reconnect to a vacated bot.
inline bool remotePlayer(bool dedicated, int slot, bool bot) {
    return !bot && (dedicated || slot != 1);
}

struct Roster {
    int humans = 0;
    int survivors = 0;
    int bots = 0;
    int alive = 0;
    // A slot can be reused between two polls. Track the current game user ID,
    // not the bot's model or name (both can repeat on the same team).
    std::array<int,33> liveBots{};
    std::array<int,33> humanIds{};
    bool poolFull = false;

    void player(int slot, int user, bool fake, int team, bool dead) {
        if (!fake) {
            ++humans;
            humanIds[slot] = user;
        }
        if (team != 2) return;
        ++survivors;           // A dead player still owns their slot.
        if (fake) ++bots;
        if (!dead) ++alive;
        if (fake && !dead) liveBots[slot] = user;
    }
    bool hasLiveBot() const {
        for (int id : liveBots) if (id) return true;
        return false;
    }
    bool newLiveBot(const Roster& previous) const {
        for (int i = 1; i <= 32; ++i)
            if (liveBots[i] && liveBots[i] != previous.liveBots[i]) return true;
        return false;
    }
    bool operator==(const Roster& r) const {
        return humans == r.humans && survivors == r.survivors &&
               bots == r.bots && alive == r.alive && liveBots == r.liveBots &&
               humanIds == r.humanIds && poolFull == r.poolFull;
    }
};

// A missed takeover is not the same as a player who joined and went idle.
struct Arrival {
    int id = -1;
    int waited = 0;
    bool retry = false;
    bool played = false;

    const char* poll(int user, int team, const Roster& roster, const Roster& previous,
                     bool canIssue = true) {
        if (id != user) *this = Arrival{user};
        if (team >= 2) played = true;
        if (played) return nullptr;
        // Dead bots still own slots, but cannot complete a live takeover.
        // If the last one dies mid-sequence, start over after a rescue.
        if (!roster.hasLiveBot()) {
            waited = 0;
            retry = false;
            return nullptr;
        }
        // Don't interrupt a staged takeover. Remember new opportunities even
        // on the last confirmation tick or while another guest has priority.
        if (waited >= 8 && roster.newLiveBot(previous)) retry = true;
        if (waited == 22 && retry) {
            waited = 0;
            retry = false;
        }
        if (!canIssue || waited == 22) return nullptr;
        ++waited;
        if (waited == 8) return "jointeam 2";
        // L4D1 stages a takeover on the spectator team. spec_next is
        // the game's normal confirmation for a waiting human.
        if (waited == 14 || waited == 22)
            return team == 1 ? "spec_next" : "jointeam 2";
        return nullptr;
    }
};

// Only extend a settled stock team. Never queue two additions from one sample:
// team changes, chapter transitions and the director can also supply a bot.
class Fill {
    Roster previous{};
    int stable = 0;
    int attempts = 0;
    bool initial = true;
public:
    const char* poll(const Roster& r, int capacity, bool canIssue = true) {
        if (!(previous == r)) {
            // A new arrival can still need a slot after three failed adds.
            // Don't otherwise keep retrying against an unchanged roster.
            if (r.survivors != previous.survivors || r.humans != previous.humans ||
                r.humanIds != previous.humanIds || !r.alive || !r.humans || r.poolFull) attempts = 0;
            if (r.survivors >= capacity ||
                (previous.survivors > vanilla && r.survivors < previous.survivors)) initial = false;
            previous = r;
            stable = 0;
        }
        // Infected and spectators share the engine's client pool. Wait for
        // space and for any takeover command to settle before adding a bot.
        if (r.poolFull || !canIssue) {
            stable = 0;
            return nullptr;
        }
        if (r.survivors < vanilla || r.survivors >= capacity ||
            r.survivors == r.bots || !r.alive || attempts >= 3) return nullptr;
        // The Director's checkpoint restore has its own guard. On a fresh
        // healthy roster wait two samples per new slot; keep the longer
        // settling period for retries, disconnects and partial wipes.
        const bool quick = initial && !attempts && r.alive == r.survivors;
        if (++stable < (quick ? 2 : 6)) return nullptr;
        stable = 0;
        ++attempts;
        // Unnamed sb_add only selects an unused identity. L4D1 has four.
        return r.survivors == 4 ? "sb_add Zoey\n" : "sb_add Louis\n";
    }
};
} // namespace campaign
