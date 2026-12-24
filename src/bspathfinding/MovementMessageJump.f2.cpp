// Functions of bspathfinding/MovementMessageJump in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <math.h>

// @f4 0x142538c60
namespace ns_MovementMessageJump_Execute {
extern float real_3f800000;
extern float fDropDownLedgeMaxXYJumpDistance_uValue_str;

struct Message {
    uint64_t unk00;
    uint32_t unk08;
    uint8_t unk0c;
};

struct Point {
    __m128 coords;
};

struct PathSolution {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint32_t unkA0;
};

struct StateData {
    __m128 unk00;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    PathSolution* path;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    float unk48;
};

struct __declspec(align(16)) Delta {
    float x;
    float y;
    float z;
    float w;
};

struct ActionData {
    float result;
};

bool BSPathingSolution_ComputeLocationFromParameter(PathSolution* path, float parameter, Point& point);
bool BSPathingSolution_FindPointOnPath(PathSolution* path, float parameter, float maxDistance, bool useExact,
                   float& result, Point& point, float extra);

static inline float Floor(float value)
{
    return floorf(value);
}

bool MovementMessageJump_Execute(Message* self, const StateData& state, ActionData& output)
{
    __m128 one = _mm_load_ss(&real_3f800000);
    bool useFallback = true;

    if (self->unk0c != 0) {
        float nextParameter = Floor(_mm_cvtss_f32(_mm_add_ss(_mm_load_ss(&state.unk48), one)));
        Point point;
        if (BSPathingSolution_ComputeLocationFromParameter(state.path, nextParameter, point)) {
            float radius = fDropDownLedgeMaxXYJumpDistance_uValue_str;
            Delta delta;
            _mm_store_ps(reinterpret_cast<float*>(&delta), _mm_sub_ps(state.unk00, point.coords));
            if (radius > 0.0f) {
                float dy = delta.y, dx = delta.x;
                float distance = sqrtf(dx * dx + dy * dy);
                if (distance > radius) {
                    const bool found = BSPathingSolution_FindPointOnPath(state.path, state.unk48, radius, true,
                                                     output.result, point, _mm_cvtss_f32(one));
                    useFallback = !found;
                }
            }
        }
    }

    if (useFallback) {
        float fallback = Floor(_mm_cvtss_f32(_mm_add_ss(_mm_load_ss(&state.unk48), one)));
        (&output.result)[0] = fallback;
    }

    PathSolution* path = state.path;
    const float current = output.result;
    const float minimum = state.unk48;
    const float maximum = (float)((&path->unkA0)[0] - 1);
    if (current > maximum)
        output.result = maximum;
    else if (!(current >= minimum))
        (&output.result)[0] = minimum;

    return true;
}
}   // namespace ns_MovementMessageJump_Execute
