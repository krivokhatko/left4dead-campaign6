#pragma once
#include "source.hpp"
#include <cstdio>
#include <cstring>

namespace finale {
inline bool supported(const char* name) {
    static const char* const stock[] = {
        "l4d_hospital05_rooftop", "l4d_garage02_lots", "l4d_smalltown05_houseboat",
        "l4d_airport05_runway", "l4d_farm05_cornfield", "l4d_river03_port"
    };
    for (auto map : stock) if (!std::strcmp(name, map)) return true;
    return false;
}

struct Point {
    float x, y, z;
    float distanceSquared(Point p) const {
        return (x-p.x)*(x-p.x) + (y-p.y)*(y-p.y) + (z-p.z)*(z-p.z);
    }
    Point midpoint(Point p) const {
        return {(x+p.x)*0.5f, (y+p.y)*0.5f, (z+p.z)*0.5f};
    }
};

// Divide the four seats into the two shortest pairs. This gives distinct
// midpoints both for rectangular cabins and the single row in Blood Harvest.
inline int partner(const Point (&p)[4]) {
    int best = 1;
    float cost = p[0].distanceSquared(p[1]) + p[2].distanceSquared(p[3]);
    for (int i = 2; i <= 3; ++i) {
        float candidate = p[0].distanceSquared(p[i]) + p[1].distanceSquared(p[5-i]);
        if (candidate < cost) {
            cost = candidate;
            best = i;
        }
    }
    return best;
}

class Seats {
    // GCC emits an extra virtual destructor entry for CServerTools and
    // CBaseEntity. The SetKeyValue overload order also differs from MSVC.
#ifdef __linux__
    static constexpr int delta = 1, setString = 12;
    static constexpr unsigned positionOffset = 0xb45c08;
#else
    static constexpr int delta = 0, setString = 13;
    static constexpr unsigned positionOffset = 0x4d66d4;
#endif
    void* tools = nullptr;
    void* positionTable = nullptr;
    int find(void** seats) const {
        using source::call;
        int count = 0;
        for (auto* e = call<7+delta,void*>(tools); e; e = call<8+delta,void*>(tools, e)) {
            if (*static_cast<void**>(e) != positionTable) continue;
            if (count < 4) seats[count] = e;
            ++count;
        }
        return count;
    }
    void add(void* anchor, Point p, const char* order) const {
        using source::call;
        auto* seat = call<14+delta,void*>(tools, "info_survivor_position");
        if (!seat) return;
        char origin[96];
        std::snprintf(origin, sizeof origin, "%.2f %.2f %.2f", p.x, p.y, p.z);
        call<setString,bool>(tools, seat, "origin", origin);
        call<setString,bool>(tools, seat, "Order", order);
        call<15+delta,void>(tools, seat); // DispatchSpawn
        // CBaseEntity::SetParent maintains the world offset even as the
        // map moves an existing rescue point with a vehicle or attachment.
        call<32+delta,void>(seat, anchor, -1);
    }
public:
    void bind(void* serverTools, unsigned char* server) {
        tools = serverTools;
        positionTable = server + positionOffset; // CSurvivorPosition
    }
    // Wait until the map has removed non-Campaign spawn groups. Never
    // change an unexpected layout, and never create another pair on top.
    int extend(int capacity) const {
        if (!tools) return -1;
        void* seats[4]{};
        int count = find(seats);
        if (count != 4) return count;
        Point p[4]{};
        for (int i = 0; i < 4; ++i) {
            char origin[96]{};
            if (!source::call<10+delta,bool>(tools, seats[i], "origin", origin, int(sizeof origin))) return -1;
#ifdef __linux__
            if (std::sscanf(origin, "%f %f %f", &p[i].x, &p[i].y, &p[i].z) != 3) return -1;
#else
            if (sscanf_s(origin, "%f %f %f", &p[i].x, &p[i].y, &p[i].z) != 3) return -1;
#endif
        }
        const int b = partner(p);
        const int c = b == 1 ? 2 : 1;
        const int d = 6-b-c;
        add(seats[0], p[0].midpoint(p[b]), "5");
        if (capacity == 6) add(seats[c], p[c].midpoint(p[d]), "6");
        return find(seats);
    }
};
} // namespace finale
