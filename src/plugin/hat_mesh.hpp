#pragma once
#include <array>
#include <cmath>
#include <cstdint>
#include <iterator>

namespace holiday {
constexpr bool inSeason(int month, int day) {
    return (month == 12 && day >= 15 && day <= 31) ||
           (month == 1 && day >= 1 && day <= 5);
}

struct Vertex {
    float up, back, side;
    std::uint32_t color;
};

// Sweep elliptical rings along the fold, in head-bone coordinates. The
// band, cap and pom-pom have separate seams but share a single draw call.
struct Hat {
    struct Ring {
        float up, side, depth, width, tilt, shade;
    };
    static constexpr Ring band[] = {
        {5.2f,0,2.5f,2.3f,0,.50f}, {5.0f,0,4.3f,3.8f,0,.65f},
        {5.4f,0,4.9f,4.3f,0,.88f}, {6.4f,0,5.1f,4.5f,0,1},
        {7.4f,0,4.9f,4.3f,0,1},    {7.8f,0,4.4f,3.9f,0,.95f},
        {7.6f,0,3.5f,3.1f,0,.70f}
    };
    static constexpr Ring cap[] = {
        {7.0f,0,4.4f,3.9f,0,.52f},      {8.3f,0,4.2f,3.7f,5,.91f},
        {10.1f,.3f,3.6f,3.3f,17,1},     {11.5f,1.1f,3,2.8f,32,1},
        {12.4f,2.4f,2.5f,2.2f,62,.96f}, {12.5f,3.8f,2,1.8f,93,.86f},
        {11.8f,5.1f,1.6f,1.4f,126,1},   {10.6f,5.8f,1.2f,1,156,.88f},
        {8.5f,6.2f,.8f,.7f,175,.92f},   {6.1f,6.3f,.35f,.32f,180,.74f}
    };
    static constexpr Ring pom[] = {
        {3.6f,6.3f,0,0,0,.55f},        {3.9f,6.3f,.9f,.9f,0,.69f},
        {4.6f,6.3f,1.4f,1.4f,0,.88f},  {5.4f,6.3f,1.6f,1.6f,0,1},
        {6.2f,6.3f,1.4f,1.4f,0,1},     {6.9f,6.3f,.9f,.9f,0,.95f},
        {7.2f,6.3f,0,0,0,.87f}
    };
    static constexpr int sides = 24;
    static constexpr int rings = std::size(band) + std::size(cap) + std::size(pom);
    std::array<Vertex,rings*sides> vertices{};
    std::array<std::uint16_t,(rings-3)*sides*6> indices{};

    Hat() {
        int v = 0, i = 0;
        auto sweep = [&](const auto& profile, bool fur) {
            const int start = v;
            for (const auto& r : profile) {
                const float tilt = r.tilt * .017453293f;
                for (int j = 0; j < sides; ++j) {
                    const float angle = j * (6.2831853f/sides);
                    const float c = std::cos(angle), s = std::sin(angle);
                    const float fold = std::sin((fur ? 9 : 5)*angle + r.up);
                    const float radius = 1 + (fur ? .022f : .046f)*fold;
                    const float light = r.shade*(.79f - .08f*c - .16f*s + (fur ? .04f : .08f)*fold);
                    auto channel = [light](int n) { return static_cast<unsigned>(n*light); };
                    const auto color = 0xff000000u | (channel(fur ? 168 : 145) << 16) |
                                       (channel(fur ? 160 : 12) << 8) | channel(fur ? 151 : 21);
                    // Set the band slightly farther back at the nape and
                    // tilt it up over the eyes. Let the tip hang behind it.
                    const float back = r.depth*c*radius;
                    const float up = r.up - r.width*s*radius*std::sin(tilt);
                    vertices[v] = {5 + .91f*(up-5) - .09f*back,
                                   .52f + back + .24f*r.side,
                                   r.side + r.width*s*radius*std::cos(tilt),color};
                    if (v >= start + sides) {
                        const int next = j+1 == sides ? v+1-sides : v+1;
                        for (int k : {v-sides,v,next,next,next-sides,v-sides})
                            indices[i++] = static_cast<std::uint16_t>(k);
                    }
                    ++v;
                }
            }
        };
        sweep(band,true);
        sweep(cap,false);
        sweep(pom,true);
    }
};
} // namespace holiday
