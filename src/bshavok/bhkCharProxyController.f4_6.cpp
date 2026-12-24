// Functions of bshavok/bhkCharProxyController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiObject.h"

// @f4 0x141dc7b90
namespace ns_bhkCharacterProxy_Integrate {
class bhkWorld;
class hknpAllHitsCollector;

class hkStepInfo
{
public:
    hkPadSpu<float> m_startTime;       // 00
    hkPadSpu<float> m_endTime;         // 04
    hkPadSpu<float> m_deltaTime;       // 08
    hkPadSpu<float> m_invDeltaTime;    // 0C
};

struct hknpBodyId
{
    hkUint32 m_serialAndIndex;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    hkUint8 m_data[0x28];
};

// stand-in for the Bethesda hknpWorld subclass (only the members used here)
class hknpBSWorld
{
public:
    const hkVector4f& getGravity()
    {
        m_threadSafetyCheck.acquireReadAccess();
        m_threadSafetyCheck.releaseReadAccess();
        return m_gravity;
    }

    void markForWrite();   // markForWrite
    void hknpBSWorld_markForRead();   // markForRead
    void unmarkForWrite();   // unmarkForWrite
    void unmarkForRead();   // unmarkForRead

    hkUint8 pad000[0x5b0];
    hkVector4f m_gravity;                       // 5B0
    hkUint8 pad5c0[0x690 - 0x5c0];
    hknpThreadSafetyCheck m_threadSafetyCheck;  // 690
    hkUint8 pad6b8[0x6d0 - 0x6b8];
    bhkWorld* pbhkWorld;                        // 6D0
};

class bhkWorld
{
public:
    hkUint8 pad00[0x60];
    hknpBSWorld* pWorld;   // 60
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// stand-in for the scoped hknpBSWorld access lock
class bhkWorldLock
{
public:
    enum LockType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    bhkWorldLock(bhkWorld* apWorld, LockType aeType) : eType(aeType)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (apWorld)
            {
                pWorld = apWorld->pWorld;
                if (pWorld)
                {
                    if (eType == kRead)
                        pWorld->hknpBSWorld_markForRead();
                    else
                        pWorld->markForWrite();
                }
            }
            else
                pWorld = 0;
        }
        else
        {
            eType = kNone;
            pWorld = 0;
        }
    }

    ~bhkWorldLock()
    {
        if (pWorld)
        {
            if (eType == kRead)
                pWorld->unmarkForRead();
            else
                pWorld->unmarkForWrite();
        }
    }

    hknpBSWorld* pWorld;
    LockType eType;
};

class hknpAllHitsCollector
{
public:
    virtual ~hknpAllHitsCollector();
};

class bhkCharacterPointCollector : public hknpAllHitsCollector
{
public:
    bhkCharacterPointCollector(hknpBodyId aBodyId, bhkWorld* apWorld, bhkCharacterPointCollector* apIgnoredCollector);
    virtual ~bhkCharacterPointCollector();
    void handleCollisions();

    hkUint8 pad008[0x400 - 0x8];
    bhkWorld* pWorld;   // 400
    hkUint8 pad408[0x420 - 0x408];
};

class hknpCharacterProxy : public hkReferencedObject
{
public:
    struct ObjectInteraction;

    void integrateWithCollectors(const hkStepInfo& stepInfo, const hkVector4f& gravity, hknpAllHitsCollector& castCollector,
        hknpAllHitsCollector& startPointCollector, hkArray<ObjectInteraction, hkContainerHeapAllocator>* objectInteractionsOut);

    hkUint8 pad10[0x30 - 0x10];
    hknpBodyId m_bodyId;   // 30
};

class bhkCharacterProxy : public NiObject
{
public:
    void Integrate(hkStepInfo& arInfo, hkArray<hknpCharacterProxy::ObjectInteraction, hkContainerHeapAllocator>* apObjectInteractionsOut);
    hknpBSWorld* GethknpBSWorld();   // GethknpBSWorldRw

    hkRefPtr<hkReferencedObject> spProxyNP;                        // 10
    hkUint8 pad18[0x20 - 0x18];
    bhkCharacterPointCollector m_ignoredCollisionStartCollector;   // 20
};

// src: PC_PDB_2019 0x141dc7b90
void bhkCharacterProxy::Integrate(hkStepInfo& arInfo, hkArray<hknpCharacterProxy::ObjectInteraction, hkContainerHeapAllocator>* apObjectInteractionsOut)
{
    hknpCharacterProxy* pProxy = static_cast<hknpCharacterProxy*>(spProxyNP.val());
    if (pProxy)
    {
        hknpBSWorld* pBSWorld = GethknpBSWorld();
        bhkWorld* pWorld = pBSWorld ? pBSWorld->pbhkWorld : 0;
        bhkWorldLock lock(pWorld, bhkWorldLock::kWrite);
        bhkCharacterPointCollector castCollector(pProxy->m_bodyId, pWorld, &m_ignoredCollisionStartCollector);
        m_ignoredCollisionStartCollector.pWorld = pWorld;
        pProxy->integrateWithCollectors(arInfo, GethknpBSWorld()->getGravity(), castCollector, m_ignoredCollisionStartCollector, apObjectInteractionsOut);
        m_ignoredCollisionStartCollector.handleCollisions();
        m_ignoredCollisionStartCollector.pWorld = 0;
    }
}
}   // namespace ns_bhkCharacterProxy_Integrate
