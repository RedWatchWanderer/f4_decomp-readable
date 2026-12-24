// Functions of Havok/behavior/behavior/modifier/attribute/hkbAttributeModifierUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <atomic>

// @f4 0x141fc87c0
namespace ns_hkbAttributeModifierUtils_modifyInternal {
struct Assignment
{
    int32_t m_attributeIndex;
    float m_attributeValue;
};

struct Assignments
{
    Assignment* m_data;
    int32_t m_size;
};

struct AttributeModifier
{
    char pad0[0x58];
    Assignments m_assignments;
};

struct Tracks
{
    char pad0[4];
    int32_t m_numTracks;
    char pad8[0x6a];
    int16_t m_numData;
    int16_t m_dataOffset;
    char pad76[6];
    int8_t m_storage;
};

struct GeneratorOutput
{
    Tracks* m_tracks;
};

// hkbAttributeModifierUtils::modifyInternal  // src: PDB 1.10.155
void hkbAttributeModifierUtils_modifyInternal(const AttributeModifier* mod, const int32_t* attributeIdMap,
                   GeneratorOutput* inOut)
{
    Tracks* tracks = inOut->m_tracks;
    if (tracks->m_numTracks > 6 && (tracks->m_storage & 0x10) == 0)
    {
        float* data = reinterpret_cast<float*>(reinterpret_cast<char*>(tracks) +
                                               tracks->m_dataOffset);
        int32_t index = 0;
        for (;;)
        {
            if (index >= mod->m_assignments.m_size)
                break;
            const Assignment* assignment = &mod->m_assignments.m_data[index];
            const int32_t sourceIndex = assignment->m_attributeIndex;
            if (sourceIndex != -1)
            {
                const int32_t destIndex = attributeIdMap[sourceIndex];
                if (destIndex >= 0 && destIndex < tracks->m_numData)
                    data[destIndex] = assignment->m_attributeValue;
            }
            ++index;
        }
    }
}
}   // namespace ns_hkbAttributeModifierUtils_modifyInternal
