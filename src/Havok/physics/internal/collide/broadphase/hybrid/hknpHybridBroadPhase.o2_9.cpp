// Functions of Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhase in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hknpCollisionTypes.h"

// @f4 0x14178afd0

struct hkBitField
{
    uint32_t* m_storage_m_words_m_data;
    int m_storage_m_words_m_size;
    int m_storage_m_words_m_capacityAndFlags;
    int m_storage_m_numBits;

    void set(int index)
    {
        uint32_t& word = m_storage_m_words_m_data[index >> 5];
        word |= 1u << (index & 31);
    }
};

extern void hkBitFieldBase_setSizeAndFill(hkBitField*, int, int, int);

// src: PC_PDB_2019
class hknpHybridBroadPhase
{
public:
    virtual void markBodiesDirty(hknpBodyId* ids, int numIds);

private:
    unsigned char m_broadPhaseState[0x70];
    hkBitField m_dirtyBodies;
    uint32_t m_minDirtyBody;
    uint32_t m_maxDirtyBody;
};

void hknpHybridBroadPhase::markBodiesDirty(hknpBodyId* ids, int numIds)
{
    for (int64_t index = 0; index < numIds; ++index)
    {
        if (ids[index].m_value >= static_cast<uint32_t>(m_dirtyBodies.m_storage_m_numBits))
            hkBitFieldBase_setSizeAndFill(&m_dirtyBodies, 0, (ids[index].m_value + 32) & ~31u, 0);

        m_dirtyBodies.set(ids[index].m_value);
        m_minDirtyBody = m_minDirtyBody < ids[index].m_value ? m_minDirtyBody : ids[index].m_value;
        m_maxDirtyBody = m_maxDirtyBody > ids[index].m_value ? m_maxDirtyBody : ids[index].m_value;
    }
}

// @f4 0x141795110
struct Object {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int* value);
};

void* hkMemoryAllocator_bufAlloc_hknpBodyId(Object* object, int& reqNumInOut)
{
    int scaled = reqNumInOut * 4;
    void* p = object->unknown018(&scaled);
    reqNumInOut = scaled / 4;
    return p;
}
