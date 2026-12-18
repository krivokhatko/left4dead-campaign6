#pragma once
#include "hat_mesh.hpp"
#include "tick.hpp"

namespace hud {
// Client only, Steam 26742518. Reuse the pose from the survivor's ordinary
// opaque draw. This also lets the game decide when to draw the local player
// (third person, split screen) and keeps the hat out of first-person views.
class Hats {
    using Table = source::Table;
    struct Matrix { float row[3][4]; };
    // Only the prefixes of DrawModelState_t and ModelRenderInfo_t we use.
    struct State { BYTE* studio; };
    struct Info {
        float origin[3], angles[3];
        BYTE* renderable;
        void *model, *transform, *lightingOffset, *lightingOrigin;
        int flags, id;
    };
    static_assert(offsetof(Info,flags) == 44);
    using Draw = void (__thiscall*)(void*, const State*, const Info*, const Matrix*);
    static constexpr int execute = 19;
    inline static Hats* active = nullptr;
    BYTE* client = nullptr;
    Table* models = nullptr;
    Table original = nullptr;
    std::array<void*,1+30> local{}; // MSVC RTTI and VEngineModel016
    void *materials = nullptr, *fabric = nullptr;

    // IMesh::LockMesh streams, VMaterialSystem080. Sizes are byte strides.
    struct Streams {
        int stride[18], size, compression, weights;
        BYTE* data[18];
        int first, offset;
        unsigned short* indices;
        int indexOffset, firstIndex, indexSize;
    };
    static_assert(offsetof(Streams,indices) == 0xa4 && sizeof(Streams) == 0xb4);

    static void submit(void* mesh, const Matrix& head) {
        using source::call;
        static const holiday::Hat hat;
        constexpr int vertices = static_cast<int>(hat.vertices.size());
        constexpr int indices = static_cast<int>(hat.indices.size());
        Streams out{};
        call<10,void>(mesh,2); // MATERIAL_TRIANGLES
        call<17,void>(mesh,vertices,indices,&out);
        if (!out.data[0] || !out.data[4] || out.stride[0] < 12 || out.stride[4] < 4 ||
            !out.indices || out.indexSize != 1) {
            call<20,void>(mesh,0,0,&out);
            call<24,void>(mesh); // MarkAsDrawn, e.g. during a device reset
            return;
        }
        for (int i = 0; i < vertices; ++i) {
            const auto& v = hat.vertices[i];
            auto* xyz = reinterpret_cast<float*>(out.data[0] + i*out.stride[0]);
            for (int axis = 0; axis < 3; ++axis) {
                const auto& m = head.row[axis];
                xyz[axis] = m[0]*v.up + m[1]*v.back + m[2]*v.side + m[3];
            }
            std::memcpy(out.data[4] + i*out.stride[4], &v.color, sizeof v.color);
        }
        for (int i = 0; i < indices; ++i)
            out.indices[i] = static_cast<unsigned short>(out.first + hat.indices[i]);
        call<20,void>(mesh,vertices,indices,&out);
        call<12,void>(mesh,-1,0); // Draw the whole dynamic mesh
    }
    void render(const Matrix& head) const {
        using source::call;
        auto* context = call<95,void*>(materials); // GetRenderContext
        if (!context) return;
        call<2,void>(context); // BeginRender
        if (auto* mesh = call<56,void*>(context,true,nullptr,nullptr,fabric))
            submit(mesh,head);
        call<3,void>(context); // EndRender
        call<1,void>(context); // Release
    }
    static void __fastcall draw(void* self, void*, const State* state, const Info* info, const Matrix* bones) {
        auto& hats = *active;
        reinterpret_cast<Draw>(hats.original[execute])(self,state,info,bones);
        if (!bones || !info || info->id < 1 || info->id > 32) return;
        // STUDIO_RENDER with optional STUDIO_TWOPASS. Skip separate
        // translucent, shadow and depth passes, and non-player renderables.
        if (info->flags != 1 && info->flags != 9) return;
        if (!info->renderable || !state || !state->studio) return;
        auto* table = field<BYTE*>(info->renderable,0); // C_TerrorPlayer or C_SurvivorBot
        if (table != hats.client+0x42fe1c && table != hats.client+0x4692cc) return;

        // All four stock survivors share bone 14. Check the studio header
        // and bone name rather than assuming the same rig on replacements.
        constexpr int head = 14, boneSize = 216;
        constexpr char prefix[] = "survivors/survivor_";
        constexpr char name[] = "ValveBiped.Bip01_Head1";
        auto* studio = state->studio;
        const int length = field<int>(studio,76), start = field<int>(studio,160);
        if (std::memcmp(studio+12,prefix,sizeof prefix-1) ||
            field<int>(studio,156) <= head || start < 0 || length < start ||
            length-start < (head+1)*boneSize) return;
        const int offset = start + head*boneSize;
        const int index = field<int>(studio,offset);
        if (index <= 0 || index > length-offset-static_cast<int>(sizeof name) ||
            std::memcmp(studio+offset+index,name,sizeof name)) return;
        hats.render(bones[head]);
    }
public:
    void init(BYTE* base) {
        models = nullptr;
        auto* engine = reinterpret_cast<BYTE*>(GetModuleHandleW(L"engine.dll"));
        auto module = GetModuleHandleW(L"materialsystem.dll");
        if (!engine || !steam500::verified(module,steam500::materialHash)) return;
        auto* materialBase = reinterpret_cast<BYTE*>(module);
        client = base;
        materials = field<void*>(engine,0x61c428);
        models = field<Table*>(client,0x54ca10);
        original = reinterpret_cast<Table>(engine+0x3151bc);
        if (!materials || !models || *models != original || original[execute] != engine+0x1424f0 ||
            *static_cast<Table*>(materials) != reinterpret_cast<Table>(materialBase+0x8d2a4))
            models = nullptr;
    }
    void update(bool coop) {
        if (!models) return;
        SYSTEMTIME now;
        GetLocalTime(&now);
        if (!coop || !holiday::inSeason(now.wMonth,now.wDay)) {
            stop();
            return;
        }
        if (active || *models != original) return;
        auto* material = source::call<70,void*>(materials,"debug/debugvertexcolor","Other",false,nullptr);
        if (!material || source::call<42,bool>(material)) return;
        fabric = material;
        source::call<12,void>(fabric); // IncrementReferenceCount
        std::memcpy(local.data(),original-1,sizeof local);
        local[execute+1] = reinterpret_cast<void*>(&draw);
        active = this;
        *models = local.data()+1;
    }
    void stop() {
        if (!active) return;
        if (*models == local.data()+1) *models = original;
        active = nullptr;
        source::call<13,void>(fabric); // DecrementReferenceCount
        fabric = nullptr;
    }
};
} // namespace hud
