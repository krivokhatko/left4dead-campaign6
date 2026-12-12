#pragma once
#include "campaign.hpp"
#include "layout.hpp"
#include "scoreboard.hpp"

namespace hud {
// The checkpoint screen is not the Tab scoreboard. The native highlight
// formatter writes up to eight ranks by child name, but the resource creates
// only four. The health strip has a separate four-entry panel array.
class Transition {
    using Ptr = BYTE*;
    struct Rect { int x, y, w, h; };
    struct Child {
        Handle handle = 0;
        Ptr object = nullptr;
    };
    struct Rank { Child name, score, background, survivor; };
    struct Original { Handle handle; Rect rect; };
    Ptr base = nullptr;
    void *panels = nullptr, *vgui = nullptr;
    Handle screen = 0;
    Rank extra[2]{};
    Original moved[3+2*campaign::vanilla]{}; // card, backing, portrait, stock cells and bars
    int changes = 0;
    int shown = 0;
    bool reported = false;

    static Panel id(Ptr object) { return source::call<0,Panel>(object); }
    Handle weak(Ptr object) const { return source::call<15,Handle>(vgui,id(object)); }
    Panel resolve(Handle h) const { return h ? source::call<16,Panel>(vgui,h) : 0; }
    Ptr find(Ptr parent, const char* name) const {
        using Find = Ptr (__thiscall*)(void*,const char*,bool);
        return reinterpret_cast<Find>(base+0x27eb00)(parent,name,false);
    }
    Rect bounds(Ptr p) const {
        Rect r{};
        source::call<3,void>(panels,id(p),&r.x,&r.y);
        source::call<5,void>(panels,id(p),&r.w,&r.h);
        return r;
    }
    void place(Panel p, Rect r) const {
        source::call<2,void>(panels,p,r.x,r.y);
        source::call<4,void>(panels,p,r.w,r.h);
    }
    void move(Ptr p, Rect r) {
        if (changes >= int(std::size(moved))) return;
        moved[changes++] = {weak(p),bounds(p)};
        place(id(p),r);
    }
    Ptr stats() const {
        using Viewport = void* (__cdecl*)();
        auto* view = reinterpret_cast<Viewport>(base+0x1c4310)();
        auto* p = view ? source::call<5,Ptr>(view,"transition_stats") : nullptr;
        // IViewPortPanel and CTransitionStatsPanel on Steam build 26742518.
        return p && field<void*>(p,0) == base+0x4560e4 &&
               field<void*>(p,-0x200) == base+0x456124 ? p-0x200 : nullptr;
    }
    bool add(Child& child, Ptr parent, const char* name, bool label) {
        if (resolve(child.handle)) return true;
        if (find(parent,name)) return false; // don't replace custom controls
        using Allocate = void* (__cdecl*)(int);
        using Label = Ptr (__thiscall*)(void*,Ptr,const char*,const char*);
        using Background = Ptr (__thiscall*)(void*,Ptr,const char*);
        auto* mem = reinterpret_cast<Allocate>(base+0x1090)(label ? 0x194 : 0x13c);
        if (!mem) return false;
        auto* p = label ? reinterpret_cast<Label>(base+0x291a20)(mem,parent,name,"")
                        : reinterpret_cast<Background>(base+0x2899c0)(mem,parent,name);
        child = {weak(p),p};
        source::call<8,void>(panels,id(p),label ? 10 : 0);
        source::call<62,void>(p,true,true);
        source::call<32,void>(p,false);
        return true;
    }
    bool prepare(Ptr panel, Ptr card, int n) {
        for (int i = 0; i < n-4; ++i) {
            auto& row = extra[i];
            if (!add(row.name,card,i ? "Player6Name" : "Player5Name",true) ||
                !add(row.score,card,i ? "Player6Score" : "Player5Score",true) ||
                !add(row.background,card,i ? "Player6Background" : "Player5Background",false))
                return false;
            if (!resolve(row.survivor.handle)) {
                auto* p = survivorPanel(base,panel,i,0x448c88);
                if (!p) return false;
                row.survivor = {weak(p),p};
                source::call<8,void>(panels,id(p),55);
                source::call<62,void>(p,true,true);
                source::call<32,void>(p,false);
            }
        }
        return true;
    }
    void copyStyle(Ptr dest, Ptr src, int offset, bool label) const {
        auto r = bounds(src);
        r.y += offset;
        place(id(dest),r);
        if (label) {
            source::call<215,void>(dest,source::call<216,unsigned>(src)); // font
            source::call<207,void>(dest,field<int>(src,0x144)); // alignment
            source::call<56,void>(dest,field<unsigned>(src,0x8c)); // text color
            source::call<32,void>(dest,true);
        } else {
            source::call<55,void>(dest,field<unsigned>(src,0x90));
            source::call<70,void>(dest,true);
        }
    }
    bool highlight(Ptr card, int n) {
        auto* third = find(card,"Player3Name");
        auto* name = find(card,"Player4Name");
        auto* score = find(card,"Player4Score");
        auto* bg = find(card,"Player4Background");
        auto* image = find(card,"BackgroundImage");
        auto* hero = find(card,"HeroPortrait");
        if (!third || !name || !score || !bg || !image || !hero ||
            field<Ptr>(name,0) != base+0x46ce24 || field<Ptr>(score,0) != base+0x46ce24)
            return false;
        const int step = bounds(name).y - bounds(third).y;
        if (step <= 0) return false;
        const int grow = step*(n-4);
        auto r = bounds(card);
        r.y -= grow/2;
        r.h += grow;
        move(card,r);
        r = bounds(image);
        r.h += grow;
        move(image,r);
        r = bounds(hero);
        r.y += grow/2;
        move(hero,r);
        for (int i = 0; i < n-4; ++i) {
            const int dy = step*(i+1);
            copyStyle(extra[i].name.object,name,dy,true);
            copyStyle(extra[i].score.object,score,dy,true);
            copyStyle(extra[i].background.object,bg,dy,false);
        }
        return true;
    }
    bool footer(Ptr panel, const Team& team, int local) {
        const int n = team.count+1;
        const auto ids = team.footer(local);
        using Entity = Ptr (__cdecl*)(int);
        using Populate = bool (__thiscall*)(void*,int,Ptr,void*);
        auto entity = reinterpret_cast<Entity>(base+0x16d050);
        auto populate = reinterpret_cast<Populate>(base+0x2591f0);
        Ptr rows[6]{};
        for (int i = 0; i < 4; ++i) {
            rows[i] = field<Ptr>(panel,0x240+4*i);
            if (!rows[i] || field<Ptr>(rows[i],0) != base+0x4517ec) return false;
        }
        const auto first = bounds(rows[0]);
        const int width = footerWidth(bounds(panel).w,first.x,first.w,n);
        if (width <= 0 || first.h <= 0) return false;
        for (int i = 0; i < n-4; ++i) {
            auto* player = ids[i] ? entity(ids[i]) : nullptr;
            if (!player || !source::call<136,bool>(player) ||
                source::call<8,bool>(player+8) || source::call<76,int>(player) != 2) return false;
            rows[i+4] = extra[i].survivor.object;
            // The game's single-row formatter reads only the indexed panel
            // pointer from its receiver. Supply a private one-row destination.
            struct Destination { BYTE unused[0x240]; Ptr row; } dest{{},rows[i+4]};
            static_assert(offsetof(Destination,row) == 0x240);
            if (!populate(&dest,0,player,field<void*>(panel,0x22c))) return false;
        }
        for (int i = 0; i < n; ++i) {
            auto* p = rows[i];
            Rect cell{first.x+i*width,first.y,width,first.h};
            if (i < 4) move(p,cell);
            else place(id(p),cell);
            if (auto* bar = find(p,"SurvivorStatsHealth")) {
                auto r = bounds(bar);
                const int room = width-r.x-first.x;
                if (room > 0 && room < r.w) {
                    r.w = room;
                    if (i < 4) move(bar,r);
                    else place(id(bar),r);
                }
            }
            if (i >= 4) source::call<32,void>(p,true);
        }
        return true;
    }
    bool populated() const {
        for (int i = 0; i < shown-4; ++i) {
            const auto& r = extra[i];
            if (!resolve(r.survivor.handle) || !source::call<33,bool>(r.survivor.object)) return false;
            for (auto* label : {&r.name,&r.score}) {
                if (!resolve(label->handle)) return false;
                char text[128]{};
                source::call<205,void>(label->object,text,int(sizeof text));
                if (!text[0]) return false;
            }
        }
        return true;
    }
public:
    void init(Ptr client, void* ipanel, void* ivgui) {
        base = client;
        panels = ipanel;
        vgui = ivgui;
    }
    void clear() {
        for (int i = 0; i < changes; ++i)
            if (auto p = resolve(moved[i].handle)) place(p,moved[i].rect);
        for (auto& r : extra) {
            for (auto* c : {&r.name,&r.score,&r.background,&r.survivor}) {
                if (resolve(c->handle)) {
                    source::call<32,void>(c->object,false);
                    source::call<23,void>(c->object);
                }
                *c = {};
            }
        }
        screen = 0;
        changes = shown = 0;
        reported = false;
    }
    void update(const Team& team, int local, Print log) {
        const int n = team.count+1;
        const bool expanded = n == 5 || n == 6;
        if (!expanded && !screen) return;
        auto* panel = stats();
        if (screen && (!panel || resolve(screen) != id(panel))) clear();
        if (!panel) return;
        const bool active = field<bool>(panel,0x224) && source::call<33,bool>(panel);
        // The roster vanishes while the new chapter loads. Keep the last
        // snapshot until the game actually dismisses the transition panel.
        if (!active && (shown || !expanded)) { clear(); return; }
        if (shown) {
            if (!reported && populated()) {
                log("[Campaign6] Transition: %d ranks and survivor panels\n",shown);
                reported = true;
            }
            return;
        }
        if (!expanded) return;
        auto* card = field<Ptr>(panel,0x23c);
        if (!card || field<Ptr>(card,0) != base+0x451c8c) return;
        screen = weak(panel);
        // Register names before the first native highlight is formatted.
        if (!prepare(panel,card,n) || !active) return;
        if (highlight(card,n) && footer(panel,team,local)) shown = n;
        else clear();
    }
};
} // namespace hud
