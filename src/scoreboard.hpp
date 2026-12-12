#pragma once
#include "tick.hpp"
#include <array>

namespace hud {
// Both Tab and the safe-room footer use this class, with different styles.
inline BYTE* survivorPanel(BYTE* base, BYTE* parent, int i, unsigned style) {
    using Allocate = void* (__cdecl*)(int);
    using Construct = BYTE* (__thiscall*)(void*,void*,const char*,const char*);
    auto* mem = reinterpret_cast<Allocate>(base+0x1090)(0x1d0);
    if (!mem) return nullptr;
    // The constructor retains the resource name. Use the game's own string.
    return reinterpret_cast<Construct>(base+0x252ea0)(mem,parent,
        i ? "Survivor6" : "Survivor5",reinterpret_cast<const char*>(base+style));
}

// CTerrorClientScoreBoardDialog sorts all survivors into KeyValues records
// but owns only four SurvivorStatsPanel pointers. Additional VGUI children
// consume the rest in that same order, without modifying the stock array.
class Scoreboard {
    using PanelPtr = BYTE*;
    void *panels = nullptr, *vgui = nullptr;
    PanelPtr base = nullptr;
    Handle board = 0;
    std::array<Handle,2> extra{};
    int shown = 0;

    PanelPtr resolveRow(Handle h, unsigned table) const {
        if (!h) return nullptr;
        auto p = source::call<16,Panel>(vgui,h);
        if (!p) return nullptr;
        auto* panel = source::call<38,PanelPtr>(reinterpret_cast<void*>(p)); // VPanel::Client
        return panel && field<void*>(panel,0) == base+table ? panel : nullptr;
    }
    PanelPtr find(Panel group) {
        if (auto* panel = resolveRow(board,0x44c134)) return panel;
        auto root = source::call<20,Panel>(panels,group); // GetParent (after GetChildren)
        if (!root) return nullptr;
        int count = source::call<17,int>(panels,root);
        for (int i = 0; i < count; ++i) {
            const Panel p = source::call<18,Panel>(panels,root,i);
            if (!p) continue;
            const Handle h = source::call<15,Handle>(vgui,p);
            if (auto* panel = resolveRow(h,0x44c134)) {
                board = h;
                return panel;
            }
        }
        return nullptr;
    }
    PanelPtr create(PanelPtr parent, int i, int w, int h) {
        auto* row = survivorPanel(base,parent,i,0x44c634);
        if (!row) return nullptr;
        auto p = source::call<0,Panel>(row);
        extra[i] = source::call<15,Handle>(vgui,p);
        source::call<4,void>(panels,p,w,h);
        source::call<8,void>(panels,p,1);
        source::call<62,void>(row,true,true);
        return row;
    }
public:
    void init(BYTE* client, void* ipanel, void* ivgui) {
        base = client;
        panels = ipanel;
        vgui = ivgui;
    }
    void clear(bool remove) {
        for (auto& h : extra) {
            if (auto* row = resolveRow(h,0x4517ec)) {
                source::call<32,void>(row,false);
                if (remove) source::call<23,void>(row);
            }
            if (remove) h = 0;
        }
        shown = 0;
    }
    void update(Panel group, Print log) {
        auto* parent = find(group);
        if (!parent || !source::call<33,bool>(parent)) return;
        const int n = field<int>(parent,0x2b4);
        auto** data = field<void**>(parent,0x2a8);
        if (!data || n < 5 || n > 6) {
            if (shown) clear(false);
            return;
        }

        auto* third = field<PanelPtr>(parent,0x2d8);
        auto* fourth = field<PanelPtr>(parent,0x2dc);
        if (!third || !fourth || field<void*>(fourth,0) != base+0x4517ec) return;
        const Panel last = source::call<0,Panel>(fourth);
        int x, y, w, h, prevX, prevY;
        source::call<3,void>(panels,source::call<0,Panel>(third),&prevX,&prevY);
        source::call<3,void>(panels,last,&x,&y);
        source::call<5,void>(panels,last,&w,&h);
        if (y <= prevY || w <= 0 || h <= 0) return;
        for (int i = 0; i < 2; ++i) {
            auto* row = resolveRow(extra[i],0x4517ec);
            if (4+i >= n || !data[4+i]) {
                if (row) source::call<32,void>(row,false);
                continue;
            }
            if (!row) row = create(parent,i,w,h);
            if (!row) return;
            const Panel p = source::call<0,Panel>(row);
            source::call<4,void>(panels,p,w,h);
            source::call<2,void>(panels,p,x,y+(i+1)*(y-prevY));
            source::call<228,void>(row,data[4+i]);
            source::call<32,void>(row,true);
        }
        if (shown != n) log("[Campaign6] Scoreboard: %d survivors\n",n);
        shown = n;
    }
};
} // namespace hud
