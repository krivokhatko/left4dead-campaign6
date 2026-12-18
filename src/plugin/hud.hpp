#pragma once
#include "build.hpp"
#include "layout.hpp"
#include "tick.hpp"
#include "hats.hpp"
#include "scoreboard.hpp"
#include "transition.hpp"

namespace hud {
using source::call;
using source::ConVar;

class Display final : private Tick {
    Hats hats;
    Scoreboard scoreboard;
    Transition transition;
    BYTE *base = nullptr, *extra = nullptr;
    ConVar *mode = nullptr, *net = nullptr;
    Print print = nullptr;
    Handle extraHandle = 0, groupHandle = 0;
    int graphWas = 0, graphSet = 0;
    int lastCount = 0, lastWidth = 0, lastHeight = 0, lastMissing = 0;
    std::array<int,4> lastIds{};
    bool busy = false, inSplit = false;

    // client.dll, Steam build 26742518. gHUD[0] stores CHudElement
    // subobjects. Check both interfaces before using a VGUI object.
    BYTE* display() const {
        auto* hud = base + 0x56c700;
        const int n = field<int>(hud, 0x28);
        auto** entries = field<BYTE**>(hud, 0x1c);
        for (int i = 0; entries && i < n && i < 512; ++i) {
            BYTE* e = entries[i];
            if (e && field<void*>(e,0) == base+0x447034 &&
                field<void*>(e-0x16c,0) == base+0x447084) return e-0x16c;
        }
        return nullptr;
    }
    BYTE* teammate(BYTE* group, int i) const {
        auto* row = field<BYTE*>(group,0x1ac + 4*i);
        if (!row || field<void*>(row,0) != base+0x447dcc ||
            field<void*>(row,0x38) != base+0x447a3c) return nullptr;
        return row;
    }
    int local(int slot) const {
        using Local = BYTE* (__cdecl*)(int);
        auto* p = reinterpret_cast<Local>(base+0x5dfb0)(slot);
        return p ? call<9,int>(p+8) : 0;
    }
    Team team(BYTE* pr) const {
        Team result;
        if (!pr) return result;
        const int me = local(0);
        if (!me) return result;
        auto* players = pr+0x5d8;
        if (call<13,int>(players,me) != 2) return result;
        for (int i = 1; i <= 32; ++i) {
            if (i != me && call<4,bool>(players,i) &&
                call<13,int>(players,i) == 2) result.add(i);
        }
        return result;
    }
    void bind(int player) {
        using Assign = void (__thiscall*)(void*,int,int);
        using Refresh = void (__thiscall*)(void*);
        reinterpret_cast<Assign>(base+0x23e8a0)(extra,player ? 2 : 0,player ? player : -1);
        reinterpret_cast<Refresh>(base+0x240040)(extra);
    }
    Panel create(BYTE* group, Panel first) {
        // Same TeammatePanel factory as TeamDisplayHud.res. Let VGUI own
        // the child. Never index beyond the four stock panel pointers.
        using Factory = BYTE* (__cdecl*)();
        using Style = void (__thiscall*)(void*,int);
        auto* gui = reinterpret_cast<Factory>(base+0x240320)();
        if (!gui) return 0;
        extra = gui-0x38;
        const auto p = call<0,Panel>(gui);
        extraHandle = weak(p);
        call<40,void>(gui,group); // SetParent
        call<32,void>(gui,false);
        int w, h;
        call<5,void>(panels,first,&w,&h);
        call<4,void>(panels,p,w,h);
        call<62,void>(gui,true,true); // apply TeammatePanel.res before refresh
        reinterpret_cast<Style>(base+0x23e9c0)(extra,0);
        return p;
    }
    void graphHeight(int clearance) {
        // Only move the live net graph panel. Never change archived cvars.
        auto* graph = field<BYTE*>(base,0x595008);
        if (!net || !graph || field<void*>(graph,0) != base+0x40ad1c) return;
        int& height = *reinterpret_cast<int*>(graph+0xf210);
        if (graphSet && height != graphSet) graphSet = 0;
        const int normal = graphSet ? graphWas : height;
        if (net->value && clearance > normal && clearance > 0) {
            graphWas = normal;
            height = graphSet = clearance;
        } else if (graphSet) {
            height = normal;
            graphSet = 0;
        }
    }
    void reset(bool split = false) {
        graphHeight(0);
        if (!lastCount) return;
        scoreboard.clear(false);
        if (extra && resolve(extraHandle)) bind(0);
        auto* group = display();
        const auto p = resolve(groupHandle);
        // The game has already positioned the shared strip on split entry.
        // Don't overwrite its anchor with the previous single-player layout.
        if (!split && group && p && call<0,Panel>(group) == p) {
            const auto stock = layout(lastWidth,lastHeight,3);
            call<2,void>(panels,p,0,lastHeight-stock.px(75));
            call<4,void>(panels,p,lastWidth,stock.px(100));
            for (int i = 0; i < 4; ++i) {
                if (auto* row = teammate(group,i))
                    call<2,void>(panels,call<0,Panel>(row+0x38),stock.px(140*i),0);
            }
        }
        lastCount = 0;
    }
    void update() {
        auto* pr = campaign::supported(mode->text) ? field<BYTE*>(base,0x548328) : nullptr;
        hats.update(pr != nullptr);
        auto* engine = field<void*>(base,0x54ca0c);
        if (!engine) return;
        const bool split = call<131,bool>(engine);
        const auto roster = team(pr);
        if (split) transition.update({},0,print);
        else transition.update(roster,roster.count >= 4 ? local(0) : 0,print);
        const bool expanded = roster.count == 4 || roster.count == 5;
        if (split || !expanded) reset(split);
        if (!expanded) { inSplit = false; return; }
        auto* group = display();
        if (!group) return;
        const auto p = call<0,Panel>(group);
        std::array<Panel,5> rows{};
        std::array<int,4> ids{};
        for (int i = 0; i < 4; ++i) {
            auto* row = teammate(group,i);
            if (!row) return;
            ids[i] = field<int>(row,0x284);
            rows[i] = call<0,Panel>(row+0x38);
        }
        int w, h;
        call<5,void>(engine,&w,&h);
        if (w <= 0 || h <= 0) return;
        if (split) {
            // The native strip is anchored at the divider for stacked views
            // or along the bottom for side-by-side views. Its four bindings
            // already exclude both local players; never add a fifth here.
            int x, y;
            call<3,void>(panels,p,&x,&y);
            const bool horizontal = y < h/2;
            const auto strip = splitLayout(w,h,horizontal);
            call<2,void>(panels,p,0,strip.top);
            call<4,void>(panels,p,w,strip.height());
            for (int i = 0; i < 4; ++i)
                call<2,void>(panels,rows[i],strip.x(i),strip.y(i));
            if (!inSplit || lastIds != ids) {
                print("[Campaign6] Split HUD %dx%d: %s, stock=%d,%d,%d,%d\n",w,h,
                      horizontal ? "horizontal" : "vertical",ids[0],ids[1],ids[2],ids[3]);
                lastIds = ids;
            }
            inSplit = true;
            return;
        }
        inSplit = false;
        const int missing = roster.missing(ids);
        if (extra && !resolve(extraHandle)) extra = nullptr;
        if (missing) {
            rows[4] = extra ? resolve(extraHandle) : create(group,rows[0]);
            if (rows[4]) bind(missing);
        } else if (extra && lastMissing) bind(0);

        auto grid = layout(w,h,roster.count);
        const int lift = grid.lift(roster.count);
        call<2,void>(panels,p,0,h-grid.px(75)-lift);
        call<4,void>(panels,p,w,grid.px(100)+lift);
        for (int i = 0; i < roster.count; ++i)
            if (rows[i]) call<2,void>(panels,rows[i],grid.x(i),grid.y(i)+lift);
        graphHeight(grid.px(68)+(lift ? 4 : 24)+lift);
        scoreboard.update(p,print);
        if (lastCount != roster.count || lastWidth != w || lastHeight != h ||
            lastMissing != missing || lastIds != ids || groupHandle != weak(p)) {
            print("[Campaign6] HUD %dx%d: %d teammates, %d columns, stock=%d,%d,%d,%d extra=%d\n",
                  w,h,roster.count,grid.columns,ids[0],ids[1],ids[2],ids[3],missing);
            lastWidth = w;
            lastHeight = h;
            lastMissing = missing;
            lastCount = roster.count;
            lastIds = ids;
            groupHandle = weak(p);
        }
    }
    void OnTick() override {
        if (!busy && signal) {
            busy = true;
            update();
            busy = false;
        }
    }
public:
    bool load(void* cvars, ConVar* gameMode, Print log) {
        auto client = GetModuleHandleW(L"client.dll");
        if (!steam500::verified(client,steam500::clientHash) ||
            !steam500::verified(GetModuleHandleW(L"vgui2.dll"),steam500::vguiHash)) return false;
        base = reinterpret_cast<BYTE*>(client);
        mode = gameMode;
        print = log;
        net = source::find(cvars,"net_graph");
        if (!start(field<void*>(base,0x5c5e40),field<void*>(base,0x5c5e44))) return false;
        hats.init(base);
        scoreboard.init(base,panels,vgui);
        transition.init(base,panels,vgui);
        return true;
    }
    void unload() {
        if (!signal) return;
        busy = true;
        hats.stop();
        reset();
        transition.clear();
        scoreboard.clear(true);
        if (extra && resolve(extraHandle)) call<23,void>(extra+0x38);
        extra = nullptr;
        stop();
        busy = false;
    }
};
} // namespace hud
