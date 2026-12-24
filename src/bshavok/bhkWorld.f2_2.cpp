// Functions of bshavok/bhkWorld in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x141d728a0
namespace ns_bhkWorld_UpdateGlobalWindValues {
// A four-float SIMD vector.  src: modding community (hkVector4)
class hkVector4 {
public:
    void set(float a, float b, float c, float d)
    {
        m_quad = _mm_setr_ps(a, b, c, d);
    }

    __m128 m_quad;
};

struct Unknown_Settings {
    float unk00;
    float unk04;
    float unk08;
    float unk0C;
    float unk10;
};

struct Unknown_Entry {
    uint64_t unk00;
    uint64_t unk08;
    hkVector4 unk10;
    float unk20;
    float unk24;
    float unk28;
};

extern Unknown_Settings bhkWorld_CachedWindValues;
extern uint32_t bhkWorld_uiactionPoolSize;
extern Unknown_Entry** bhkWorld_WindActionPoolA;
extern float fHavokWindMultiplier_uValue_str;

class Unknown {
public:
    void bhkWorld_UpdateGlobalWindValues(const Unknown_Settings* settings);
};

// Applies changed settings to every registered entry and remembers them.
void Unknown::bhkWorld_UpdateGlobalWindValues(const Unknown_Settings* settings)
{
    if (bhkWorld_CachedWindValues.unk00 == settings->unk00 && bhkWorld_CachedWindValues.unk04 == settings->unk04 && bhkWorld_CachedWindValues.unk08 == settings->unk08 &&
        bhkWorld_CachedWindValues.unk0C == settings->unk0C && bhkWorld_CachedWindValues.unk10 == settings->unk10) {
        return;
    }
    for (uint32_t i = 0; i < bhkWorld_uiactionPoolSize; ++i) {
        if (bhkWorld_WindActionPoolA[i]) {
            bhkWorld_WindActionPoolA[i]->unk10.set(settings->unk00, settings->unk04, 0.0f, 0.0f);
            bhkWorld_WindActionPoolA[i]->unk20 = fHavokWindMultiplier_uValue_str * settings->unk08;
            bhkWorld_WindActionPoolA[i]->unk24 = fHavokWindMultiplier_uValue_str * settings->unk0C;
            bhkWorld_WindActionPoolA[i]->unk28 = settings->unk10;
        }
    }
    bhkWorld_CachedWindValues.unk00 = settings->unk00;
    bhkWorld_CachedWindValues.unk04 = settings->unk04;
    bhkWorld_CachedWindValues.unk08 = settings->unk08;
    bhkWorld_CachedWindValues.unk0C = settings->unk0C;
    bhkWorld_CachedWindValues.unk10 = settings->unk10;
}
}   // namespace ns_bhkWorld_UpdateGlobalWindValues
