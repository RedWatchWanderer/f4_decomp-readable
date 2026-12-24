// Functions of Havok/physics/physics/collide/narrowphase/detector/trigger/hknpTriggerCollisionDetector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x141789020
namespace ns_hknpTriggerCollisionDetector_destructAndKillJacobian {
class IForwarder
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Forward(void* a0, void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, int a7);
};

void hknpTriggerCollisionDetector_destructAndKillJacobian(void* pThis, void* a0, void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, int a7)
{
    ((IForwarder*)pThis)->Forward(a0, a1, a2, a3, a4, a5, a6, a7);
}
}   // namespace ns_hknpTriggerCollisionDetector_destructAndKillJacobian

// @f4 0x141789030
namespace ns_hknpTriggerEvent_ctor {
struct hkCommand
{
    uint16_t m_sizePaddedTo16;
    uint8_t m_filterBits;
    uint8_t m_primaryType;
    uint16_t m_secondaryType;
};

struct hknpEvent : hkCommand
{
};

struct hknpBodyId
{
    uint32_t m_value;
};

struct hknpBinaryBodyEvent : hknpEvent
{
    hknpBodyId m_bodyIds[2];
};

struct hknpTriggerEvent : hknpBinaryBodyEvent
{
    uint8_t m_source;
    uint8_t m_status;
    uint32_t m_shapeKeys[2];
};

hknpTriggerEvent* hknpTriggerEvent_ctor(hknpTriggerEvent* s, hknpBodyId idA, hknpBodyId idB, uint8_t source, uint8_t status)
{
    s->m_filterBits = 0;
    s->m_primaryType = 3;
    s->m_secondaryType = 0;
    (&s->m_sizePaddedTo16)[0] = 0x20;
    (&s->m_bodyIds[0])[0] = idA;
    s->m_bodyIds[1] = idB;
    s->m_source = source;
    (&s->m_status)[0] = status;
    (&s->m_shapeKeys[0])[0] = (uint32_t)-1;
    (&s->m_shapeKeys[1])[0] = (uint32_t)-1;
    return s;
}
}   // namespace ns_hknpTriggerEvent_ctor

// @f4 0x141789060
namespace ns_hknpTriggerCollisionCache_getState {
// src: PC_PDB_2019 0x141789060
class hknpTriggerCollisionCache {
public:
    unsigned char getState() const;
};

unsigned char hknpTriggerCollisionCache::getState() const
{
    return *reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 0xa);
}
}   // namespace ns_hknpTriggerCollisionCache_getState

// @f4 0x141789070
namespace ns_hknpTriggerCollisionCache_setState {
// src: PC_PDB_2019 0x141789070  hknpTriggerCollisionCache::setState
struct hknpTriggerCollisionCache
{
    uint8_t pad0[0xa];        // 0x00
    uint8_t state;            // 0x0a
    void setState(unsigned char state);
};

void hknpTriggerCollisionCache::setState(unsigned char state)
{
    this->state = state;
}
}   // namespace ns_hknpTriggerCollisionCache_setState
