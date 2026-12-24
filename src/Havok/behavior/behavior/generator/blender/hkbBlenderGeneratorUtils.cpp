// Functions of Havok/behavior/behavior/generator/blender/hkbBlenderGeneratorUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1418d12f0
namespace ns_hkbBlenderGeneratorUtils_getGeneratorWeight {
extern const float real_3f800000;   // 1.0f
extern const float real_40400000;   // 3.0f
extern const float real_40000000;   // 2.0f
struct hkbBlenderGeneratorChild {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    float m_weight;   // 40
};
template <class T> struct hkArrayBase { T* m_data; int m_size; int m_capacityAndFlags; const T& operator[](int i) const { return m_data[i]; } };
class hkbBlenderGenerator {
public:
    enum { FLAG_SMOOTH_GENERATOR_WEIGHTS = 4, FLAG_PARAMETRIC_BLEND = 16 };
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
    uint16_t unk98;
    uint16_t m_flags;                                   // 9a
    uint32_t unk9c;
    hkArrayBase<hkbBlenderGeneratorChild*> m_children;   // a0
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    float m_endIntervalWeight;                          // d0
    int m_numActiveChildren;
    int16_t m_beginIntervalIndex;                       // d8
    int16_t m_endIntervalIndex;                         // da
};
class hkbBlenderGeneratorUtils {
public:
    static float getGeneratorWeight(const hkbBlenderGenerator& gen, int generatorIndex);
};

// src: PC_PDB_2019 0x1418d12f0
float hkbBlenderGeneratorUtils::getGeneratorWeight(const hkbBlenderGenerator& gen, int generatorIndex) {
    if (gen.m_flags & hkbBlenderGenerator::FLAG_PARAMETRIC_BLEND) {
        if (generatorIndex == gen.m_endIntervalIndex)
            return gen.m_endIntervalWeight;
        else if (generatorIndex == gen.m_beginIntervalIndex)
            return real_3f800000 - gen.m_endIntervalWeight;
        else
            return 0.0f;
    }
    float w = gen.m_children[generatorIndex]->m_weight;
    if (w < 0.0f)
        w = 0.0f;
    else if (w > real_3f800000)
        w = real_3f800000;
    if (gen.m_flags & hkbBlenderGenerator::FLAG_SMOOTH_GENERATOR_WEIGHTS)
        return (w * w) * (real_40400000 - (w + w));
    return w;
}
}   // namespace ns_hkbBlenderGeneratorUtils_getGeneratorWeight
