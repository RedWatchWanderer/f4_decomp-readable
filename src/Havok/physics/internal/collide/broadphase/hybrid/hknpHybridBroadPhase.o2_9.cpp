// Functions of Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhase in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14178afd0
namespace ns_hknpHybridBroadPhase_markBodiesDirty {
struct hknpBodyId
{
    uint32_t m_value;
};

struct DirtyBodyBits
{
    uint32_t* m_words;
    int m_wordCount;
    int m_capacityAndFlags;
    int m_bitCount;

    void set(int index)
    {
        uint32_t& word = m_words[index >> 5];
        word |= 1u << (index & 31);
    }
};

extern void hkBitFieldBase_setSizeAndFill(DirtyBodyBits*, int, int, int);

// src: PC_PDB_2019
class hknpHybridBroadPhase
{
public:
    virtual void markBodiesDirty(hknpBodyId* ids, int numIds);

private:
    unsigned char m_broadPhaseState[0x70];
    DirtyBodyBits m_dirtyBodies;
    uint32_t m_minDirtyBody;
    uint32_t m_maxDirtyBody;
};

void hknpHybridBroadPhase::markBodiesDirty(hknpBodyId* ids, int numIds)
{
    for (int64_t index = 0; index < numIds; ++index)
    {
        if (ids[index].m_value >= static_cast<uint32_t>(m_dirtyBodies.m_bitCount))
            hkBitFieldBase_setSizeAndFill(&m_dirtyBodies, 0, (ids[index].m_value + 32) & ~31u, 0);

        m_dirtyBodies.set(ids[index].m_value);
        m_minDirtyBody = m_minDirtyBody < ids[index].m_value ? m_minDirtyBody : ids[index].m_value;
        m_maxDirtyBody = m_maxDirtyBody > ids[index].m_value ? m_maxDirtyBody : ids[index].m_value;
    }
}
}   // namespace ns_hknpHybridBroadPhase_markBodiesDirty

// @f4 0x141795110
namespace ns_hkMemoryAllocator_bufAlloc_hknpBodyId {
struct Object {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int* value);
};

void* hkMemoryAllocator_bufAlloc_hknpBodyId(Object* object, int& value)
{
    int scaled = value * 4;
    void* result = object->unknown018(&scaled);
    value = scaled / 4;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hknpBodyId
