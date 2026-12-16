#pragma once
#include <array>

namespace hud {
// Use the same units as the proportional VGUI resource files. The last
// 130 units belong to the local player's larger panel, not a teammate.
struct Layout {
    int height, columns;
    int px(int units) const { return (height * units + 240) / 480; }
    int x(int i) const { return px(140 * (i % columns)); }
    // Include the voice and incapacitation indicators above each portrait.
    int lift(int count) const { return wraps(count) ? px(68) : 0; }
    int y(int i) const { return i < columns ? 0 : -px(68); }
    bool wraps(int count) const { return count > columns; }
};

inline Layout layout(int width, int height, int count) {
    int space = (width * 480 / height - 130) / 140;
    if (space >= count) return {height, count};
    return {height, (count+1)/2};
}

// Two local health panels leave at most four teammates in the game's
// shared strip. Stack two per viewport for a horizontal split. For a
// vertical split keep them centered between the two local health panels.
struct SplitLayout {
    Layout grid;
    int left, top, gap;
    int x(int i) const { return left + grid.x(i); }
    int y(int i) const { return i < grid.columns ? 0 : gap; }
    int height() const { return grid.px(100) + gap; }
};

inline SplitLayout splitLayout(int width, int height, bool horizontal) {
    const int columns = !horizontal && width * 480 / height >= 2*130 + 4*140 ? 4 : 2;
    const Layout grid{height,columns};
    const int left = horizontal ? 0 : (width - grid.px(140*columns))/2;
    const int gap = horizontal ? height - height/2 : grid.lift(4);
    return {grid,left,height - grid.px(75) - gap,gap};
}

// Match entity indices rather than characters: multiple survivors can
// share a model. Wait for the four original bindings during a takeover.
struct Team {
    std::array<bool,33> connected{};
    int count = 0;
    void add(int id) {
        connected[id] = true;
        ++count;
    }
    // The chapter footer lists non-local survivors by entity index, then
    // the local player. Only the first four fit in its built-in array.
    std::array<int,2> footer(int me) const {
        std::array<int,2> ids{};
        if (count < 4 || count > 5 || me < 1 || me > 32 || connected[me]) return ids;
        int n = 0;
        for (int i = 1; i <= 32; ++i)
            if (connected[i] && ++n == 5) ids[0] = i;
        ids[count-4] = me;
        return ids;
    }
    int missing(const std::array<int,4>& panels) const {
        if (count != 5) return 0;
        auto remaining = connected;
        for (int id : panels) {
            if (id < 1 || id > 32 || !remaining[id]) return 0;
            remaining[id] = false;
        }
        for (int i = 1; i <= 32; ++i) if (remaining[i]) return i;
        return 0;
    }
};

inline int footerWidth(int screen, int margin, int stock, int players) {
    const int available = (screen - 2*margin) / players;
    return available < stock ? available : stock;
}
} // namespace hud
