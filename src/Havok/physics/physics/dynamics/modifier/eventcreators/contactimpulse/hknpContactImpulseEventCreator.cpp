// Functions of Havok/physics/physics/dynamics/modifier/eventcreators/contactimpulse/hknpContactImpulseEventCreator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <cstddef>

// @f4 0x14177e5f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpContactImpulseEventCreator_manifoldDestroyedCallback {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x14177e5f0 (symbol map: hknpContactImpulseEventCreator::manifoldDestroyedCallback; the command
//      writer at hknpSimulationThreadContext+0x3a0 is an hkBlockStreamCommandWriter, whose exec(const hkCommand&) is
//      vtable slot 0x20; the event is a 0x40-byte hkCommand of primary type 3 (physics events), sub type 3, laid out
//      as in the sibling postContactSolve 0x14177e690)

struct hknpBodyIdBaseDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> hknpBodyIdBase;

struct hknpBodyId : public hknpBodyIdBase
{
    hknpBodyId() {}
};

class hkCommand14177e5f0
{
public:
    hkCommand14177e5f0(hkUint8 primaryType, hkUint16 secondaryType, int sizeInBytes)
    {
        m_sizePaddedTo16 = hkUint16(sizeInBytes);
        m_filterBits = 0;
        m_primaryType = primaryType;
        m_secondaryType = secondaryType;
    }

    hkUint16 m_sizePaddedTo16;   // 00
    hkUint8 m_filterBits;        // 02
    hkUint8 m_primaryType;       // 03
    hkUint16 m_secondaryType;    // 04
};

struct hknpBinaryBodyEvent : public hkCommand14177e5f0
{
    hknpBinaryBodyEvent(hkUint16 type, int sizeInBytes, hknpBodyId idA, hknpBodyId idB)
        : hkCommand14177e5f0(3, type, sizeInBytes)
    {
        m_bodyIds[0] = idA;
        m_bodyIds[1] = idB;
    }

    hknpBodyId m_bodyIds[2];   // 08
};

struct hknpManifoldCollisionCache;

struct hknpContactImpulseEvent : public hknpBinaryBodyEvent
{
    enum Status
    {
        STATUS_NONE = 0,
        STATUS_STARTED = 1,
        STATUS_FINISHED = 2,
        STATUS_CONTINUED = 3
    };

    hknpContactImpulseEvent(hknpBodyId idA, hknpBodyId idB)
        : hknpBinaryBodyEvent(3, sizeof(hknpContactImpulseEvent), idA, idB)
    {
    }

    hknpManifoldCollisionCache* m_manifoldCache;   // 10
    hkUint8 m_manifoldIndex;                       // 18
    hkUint8 m_solverStep;                          // 19
    hkUint8 unk1a[6];                              // 1a
    hkUint8 m_status;                              // 20
    hkUint8 unk21[3];                              // 21
    hkReal m_frictionImpulse;                      // 24
    hkUint8 unk28[8];                              // 28
    hkVector4 m_contactImpulses;                   // 30
};

class hkBlockStreamCommandWriter14177e5f0 : public hkReferencedObject
{
public:
    virtual void exec(const hkCommand14177e5f0& command);   // 20
};

class hknpSimulationThreadContext
{
public:
    uint8_t unk000[0x40];
    int m_solverStep;                                // 40
    uint8_t unk044[0x3a0 - 0x44];
    hkBlockStreamCommandWriter14177e5f0* m_commandWriter;     // 3a0
};

class hknpModifierSharedData;

struct hknpBody
{
    uint8_t unk00[0x60];
    hknpBodyId m_id;   // 60
};

struct hknpCdBodyBase
{
    const hknpBody* m_body;   // 00
};

struct hknpManifoldCollisionCache
{
    enum ImpulseEventFlags
    {
        IMPULSE_EVENT_ENABLED = 1 << 0,
        IMPULSE_EVENT_STARTED = 1 << 1,
        IMPULSE_EVENT_REPORT_FINISHED = 1 << 2
    };

    uint8_t unk00[0x23];
    hkUint8 m_impulseEventFlags;   // 23
};

struct hknpCollisionCacheDestructReason
{
    enum Enum
    {
        UNKNOWN = 0
    };
};

// src: RTTI
class hknpContactImpulseEventCreator
{
public:
    virtual void manifoldDestroyedCallback(const hknpSimulationThreadContext& tl,
                                           const hknpModifierSharedData& sharedData, const hknpCdBodyBase& cdBodyA,
                                           const hknpCdBodyBase& cdBodyB, hknpManifoldCollisionCache* __restrict cache,
                                           hknpCollisionCacheDestructReason::Enum reason);
};

void hknpContactImpulseEventCreator::manifoldDestroyedCallback(const hknpSimulationThreadContext& tl,
                                                               const hknpModifierSharedData& sharedData,
                                                               const hknpCdBodyBase& cdBodyA,
                                                               const hknpCdBodyBase& cdBodyB,
                                                               hknpManifoldCollisionCache* __restrict cache,
                                                               hknpCollisionCacheDestructReason::Enum reason)
{
    const int flags = hknpManifoldCollisionCache::IMPULSE_EVENT_ENABLED |
                      hknpManifoldCollisionCache::IMPULSE_EVENT_REPORT_FINISHED;
    if ((cache->m_impulseEventFlags & flags) == flags) {
        hknpContactImpulseEvent event(cdBodyA.m_body->m_id, cdBodyB.m_body->m_id);
        event.m_manifoldCache = 0;
        event.m_manifoldIndex = 0;
        event.m_solverStep = hkUint8(tl.m_solverStep);
        event.m_status = hknpContactImpulseEvent::STATUS_FINISHED;
        event.m_frictionImpulse = 0.0f;
        event.m_contactImpulses = hkVector4::getConstant<HK_QUADREAL_0>();
        tl.m_commandWriter->exec(event);
    }
}
}   // namespace ns_hknpContactImpulseEventCreator_manifoldDestroyedCallback
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
