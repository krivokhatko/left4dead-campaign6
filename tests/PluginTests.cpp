#include "../src/plugin/campaign.hpp"
#include "../src/plugin/finale.hpp"
#include "../src/plugin/hat_mesh.hpp"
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
static void testArrivals() {
    Roster dead{6,6,1,5}, live{6,6,1,6};
    live.liveBots[32] = 210;
    Arrival guest;
    Roster previous;
    auto tick = [&](const Roster& current, bool canIssue = true) {
        const auto* cmd = guest.poll(9,1,current,previous,canIssue);
        previous = current;
        return cmd;
    };
    auto quiet = [&](const Roster& current, int polls) {
        for (int i = 0; i < polls; ++i) assert(!tick(current));
    };
    auto join = [&](const Roster& current) {
        quiet(current,7);
        auto* cmd = tick(current);
        assert(cmd && !std::strcmp(cmd,"jointeam 2"));
    };
    auto confirm = [&](const Roster& current) {
        auto* cmd = tick(current);
        assert(cmd && !std::strcmp(cmd,"spec_next"));
    };
    quiet({},50);
    quiet(dead,50); // humans alive, no living bot to take over
    assert(!tick(live,false)); // another guest got this tick
    join(live);
    quiet(live,5);
    quiet(dead,50); // last bot died on the confirmation poll
    join(live);
    quiet(live,5);
    confirm(live);
    quiet(live,7);
    confirm(live);
    quiet(live,100); // exhausted; same bot never restarts the timer

    // A disconnect replaces the only live bot in the same client slot.
    // The new opportunity must survive contention with another newcomer.
    auto swapped = live;
    swapped.liveBots[32] = 211;
    assert(swapped.newLiveBot(live) && !live.newLiveBot(live));
    assert(!tick(swapped,false));
    join(swapped);
    quiet(swapped,5);
    confirm(swapped);
    quiet(swapped,7);
    // A rescue and another death coincide with the final confirmation.
    // Finish this sequence, then allow just one more if still spectating.
    auto rescued = live;
    rescued.liveBots[32] = 0;
    rescued.liveBots[3] = 212;
    confirm(rescued);
    join(rescued);
    quiet(rescued,5);
    confirm(rescued);
    quiet(rescued,7);
    confirm(rescued);
    quiet(rescued,100);
    assert(!guest.poll(9,2,rescued,rescued));
    for (int i = 0; i < 50; ++i) assert(!tick(i%2 ? dead : live)); // idle
    for (int i = 0; i < 7; ++i) assert(!guest.poll(11,0,live,live));
    assert(guest.poll(11,0,live,live)); // a different player reused the slot
}
static void testReplacementGuest() {
    // A spectator disconnects and another arrives between two samples.
    // Same client slot and same totals, but a different game user ID.
    auto waiting = [](int user) {
        Roster r;
        for (int i = 1; i <= 4; ++i) r.player(i,10+i,false,2,false);
        r.player(5,user,false,1,false);
        return r;
    };
    Fill fill;
    assert(additions(fill,waiting(15),100,5) == 3);
    assert(!additions(fill,waiting(15),100,5));
    assert(additions(fill,waiting(16),100,5) == 3);
    assert(!additions(fill,waiting(16),100,5));

    // Don't count a sample from the previous guest as a settled roster.
    Fill fresh;
    assert(!fresh.poll(waiting(15),5));
    assert(!fresh.poll(waiting(16),5));
    assert(fresh.poll(waiting(16),5));
}
static void testHats() {
    using holiday::inSeason;
    assert(!inSeason(12,14) && inSeason(12,15));
    assert(inSeason(12,31) && inSeason(1,1));
    assert(inSeason(1,5) && !inSeason(1,6));
    for (int day = 1; day <= 31; ++day) {
        assert(inSeason(12,day) == (day >= 15));
        assert(inSeason(1,day) == (day <= 5));
        for (int month = 2; month < 12; ++month) assert(!inSeason(month,day));
    }

    const holiday::Hat hat;
    for (auto index : hat.indices) assert(index < hat.vertices.size());
    for (const auto& v : hat.vertices) {
        assert(std::isfinite(v.up) && std::isfinite(v.back) && std::isfinite(v.side));
        assert(v.up > 3 && v.up < 16); // the pom-pom hangs beside the band
        assert((v.color >> 24) == 255);
    }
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
    for (int h : {480,600,720,768,900,1080,1440,2160}) {
        for (int w : {h*5/4,h*4/3,h*16/10,h*16/9,h*21/9}) {
            for (bool horizontal : {false,true}) {
                auto strip = hud::splitLayout(w,h,horizontal);
                auto grid = strip.grid;
                const int margin = grid.px(130);
                assert((strip.top < h/2) == horizontal);
                for (int i = 0; i < 4; ++i) {
                    assert(strip.x(i) >= (horizontal ? 0 : margin));
                    assert(strip.x(i) + grid.px(134) <= w-margin);
                    assert(strip.y(i) + grid.px(68) <= strip.height());
                    const int y = strip.top + strip.y(i);
                    assert(y >= (horizontal && i >= 2 ? h/2 : 0));
                    assert(y + grid.px(68) <= (horizontal && i < 2 ? h/2 : h));
                    for (int j = 0; j < i; ++j)
                        assert(strip.y(j) + grid.px(68) <= strip.y(i) ||
                               strip.x(j) + grid.px(134) <= strip.x(i));
                }
            }
        }
    }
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
    testHats();
    testHud();
    testArrivals();
    testReplacementGuest();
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
    r.player(1, 7, false, 1, false);
    r.player(2, 8, true, 3, false);
    r.player(3, 9, false, 2, false);
    r.player(4, 10, true, 2, true);
    Roster expected{2,2,1,1};
    expected.humanIds[1] = 7;
    expected.humanIds[3] = 9;
    assert(r == expected && !r.hasLiveBot());
    r.player(5, 11, true, 2, false);
    ++expected.survivors;
    ++expected.bots;
    ++expected.alive;
    expected.liveBots[5] = 11;
    assert(r == expected && r.hasLiveBot());
    assert(r.newLiveBot({}) && !Roster{}.newLiveBot(r));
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
    Fill retry;
    assert(additions(retry,{4,4,0,4}) == 3);
    assert(!additions(retry,{4,4,0,4}));
    assert(additions(retry,{5,4,0,4}) == 3); // fifth human is waiting
    Roster full{5,4,0,4};
    full.poolFull = true;
    assert(!additions(retry,full));
    assert(additions(retry,{5,4,0,4}) == 3);
    Fill busy;
    assert(!busy.poll({2,4,3,4},6));
    assert(!busy.poll({2,4,3,4},6,false)); // takeover on the fill tick
    assert(!busy.poll({2,4,3,4},6));
    assert(!additions(busy,{2,6,4,6})); // the Director supplied the rest
    assert(!finale::supported("l4d_hospital01_apartment"));
    assert(finale::supported("l4d_hospital05_rooftop"));
    const finale::Point line[] = {{0,0,0},{4,0,0},{6,0,0},{2,0,0}};
    const finale::Point box[] = {{0,0,0},{4,2,0},{0,2,0},{4,0,0}};
    assert(finale::partner(line) == 3);
    assert(finale::partner(box) == 2);
    assert(box[0].midpoint(box[2]).y == 1);
    std::puts("Campaign6 roster, mode, finale, HUD and seasonal hat tests passed.");
}
