#include "../src/plugin/campaign.hpp"
#include "../src/plugin/finale.hpp"
#include "../src/plugin/layout.hpp"
#include <cassert>
#include <cstdio>
#include <initializer_list>
using namespace campaign;

static int additions(Fill& fill, Roster r, int polls = 100, int capacity = 6) {
    int n = 0;
    for (int i = 0; i < polls; ++i) if (fill.poll(r, capacity)) ++n;
    return n;
}
static void testHud() {
    hud::Team team;
    for (int id : {1,3,7,8}) team.add(id);
    assert(!team.missing({1,3,7,8}));
    assert((team.footer(2) == std::array<int,2>{2,0}));
    team.add(32);
    assert((team.footer(2) == std::array<int,2>{32,2}));
    assert((team.footer(0) == std::array<int,2>{0,0}));
    assert((team.footer(32) == std::array<int,2>{0,0}));
    assert(team.missing({8,32,1,7}) == 3);
    assert(team.missing({8,3,1,7}) == 32);
    assert(!team.missing({8,8,3,1}));
    assert(!team.missing({8,0,3,1}));
    assert(!team.missing({8,2,3,1}));
    assert(!team.missing({8,33,3,1}));
    assert(hud::layout(800,600,4).columns == 2);
    assert(hud::layout(1280,800,5).columns == 3);
    assert(hud::layout(1280,800,4).columns == 4);
    assert(hud::layout(1920,1080,5).columns == 5);
    for (int n : {4,5}) for (int h : {480,600,720,768,900,1080,1440,2160}) {
        for (int w : {h*5/4,h*4/3,h*16/10,h*16/9,h*21/9}) {
            auto g = hud::layout(w,h,n);
            int cell = hud::footerWidth(w,g.px(10),g.px(140),n+1);
            assert(cell >= g.px(90) && cell <= g.px(140));
            assert(cell*(n+1) <= w-2*g.px(10));
            for (int i = 0; i < n; ++i) {
                assert(g.y(i) + g.lift(n) >= 0);
                assert(g.x(i) + g.px(134) <= w - g.px(130));
                for (int j = 0; j < i; ++j)
                    assert(g.y(i) + g.px(68) <= g.y(j) || g.x(j) + g.px(134) <= g.x(i));
            }
        }
    }
}
int main() {
    testHud();
    for (int capacity : {3,5,6}) {
        for (int n = 0; n <= 18; ++n) {
            assert(checkpointCount(n, capacity, false) == n);
            assert((checkpointCount(n, capacity, true) < vanilla) == (n < capacity));
        }
    }
    assert(parsePlayers(L"5") == 5 && parsePlayers(L"6") == 6);
    assert(!parsePlayers(nullptr));
    for (auto v : {L"4",L"7",L"5x",L"",L"-insecure"}) assert(!parsePlayers(v));
    Fill trio;
    for (int humans = 1; humans <= 3; ++humans)
        assert(!additions(trio, {humans,3,3-humans,3},100,3));
    Fill five;
    assert(additions(five, {1,4,3,4},6,5) == 1);
    for (int humans = 1; humans <= 5; ++humans)
        assert(!additions(five, {humans,5,5-humans,4},100,5));
    assert(supported("coop"));
    for (auto m : {"versus", "survival", "", "coop_extra"}) assert(!supported(m));
    assert(!supported(nullptr));
    assert(!remotePlayer(false,1,false));
    assert(remotePlayer(true,1,false));
    assert(remotePlayer(false,2,false));
    assert(!remotePlayer(true,1,true) && !remotePlayer(true,2,true));
    Fill empty;
    assert(!additions(empty,{0,0,0,0}));
    assert(!additions(empty,{0,4,4,4}));
    assert(!additions(empty,{1,4,4,4})); // only spectator, no takeover yet
    assert(additions(empty,{1,4,3,4},6) == 1);
    Roster r;
    r.player(false, 1, false);
    r.player(true, 3, false);
    r.player(false, 2, false);
    r.player(true, 2, true);
    assert((r == Roster{2,2,1,1}));
    r.player(true, 2, false);
    assert((r == Roster{2,3,2,2,1}));
    assert(!(r == Roster{2,3,2,2,2}));
    Fill f;
    assert(!additions(f, {0,4,4,4}));
    assert(!additions(f, {1,3,2,3}));
    assert(!additions(f, {1,4,3,0}));
    assert(!additions(f, {1,4,3,4},1));
    assert(!std::strcmp(f.poll({1,4,3,4},6), "sb_add Zoey\n"));
    assert(!additions(f, {1,5,4,5},1));
    assert(!std::strcmp(f.poll({1,5,4,5},6), "sb_add Louis\n"));
    for (int humans = 1; humans <= 6; ++humans)
        assert(!additions(f, {humans,6,6-humans,4}));
    assert(!additions(f, {6,7,1,7}));
    assert(additions(f, {5,5,0,5}) == 3);
    assert(!additions(f, {5,5,0,0}));
    assert(!additions(f, {5,5,0,5},5));
    assert(additions(f, {5,5,0,5},1) == 1);
    Fill delayed;
    assert(!additions(delayed,{1,4,3,3},5));
    assert(additions(delayed,{1,4,3,3},1) == 1);
    assert(!additions(delayed,{1,4,3,3},5));
    Fill raced;
    assert(!additions(raced,{1,4,3,4},1));
    assert(!additions(raced,{1,6,5,6})); // filled by the Director before the next sample
    assert(!additions(raced,{1,5,4,5},5)); // a later drop is not fresh startup
    Arrival guest;
    Roster dead{6,6,1,5,0}, live{6,6,1,6,1};
    for (int i = 0; i < 50; ++i) assert(!guest.poll(9,1,{}));
    for (int i = 0; i < 7; ++i) assert(!guest.poll(9,1,dead));
    assert(!guest.poll(9,1,dead,false)); // another guest got this tick
    assert(!std::strcmp(guest.poll(9,1,dead), "jointeam 2"));
    for (int i = 0; i < 5; ++i) assert(!guest.poll(9,1,dead));
    assert(!std::strcmp(guest.poll(9,1,dead), "spec_next"));
    for (int i = 0; i < 7; ++i) assert(!guest.poll(9,1,dead));
    assert(!std::strcmp(guest.poll(9,1,dead), "spec_next"));
    for (int i = 0; i < 50; ++i) assert(!guest.poll(9,1,dead));
    for (int i = 0; i < 7; ++i) assert(!guest.poll(9,1,live));
    assert(!std::strcmp(guest.poll(9,1,live), "jointeam 2"));
    assert(!guest.poll(9,2,live));
    for (int i = 0; i < 50; ++i) assert(!guest.poll(9,1,i%2 ? dead : live));
    for (int i = 0; i < 7; ++i) assert(!guest.poll(11,0,live));
    assert(guest.poll(11,0,live));
    assert(!finale::supported("l4d_hospital01_apartment"));
    assert(finale::supported("l4d_hospital05_rooftop"));
    const finale::Point line[] = {{0,0,0},{4,0,0},{6,0,0},{2,0,0}};
    const finale::Point box[] = {{0,0,0},{4,2,0},{0,2,0},{4,0,0}};
    assert(finale::partner(line) == 3);
    assert(finale::partner(box) == 2);
    assert(box[0].midpoint(box[2]).y == 1);
    std::puts("Campaign6 roster, mode, finale and HUD tests passed.");
}
