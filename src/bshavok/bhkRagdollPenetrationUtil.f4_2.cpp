// Functions of bshavok/bhkRagdollPenetrationUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x141db6240
namespace ns_bhkRagdollPenetrationUtil_Clear {
// src: PC_PDB_2019 0x141db6240

extern "C" __declspec(thread) int etMemContextS_2;

struct MemoryContextScope
{
    MemoryContextScope(int aiContext) : iOld(etMemContextS_2) { etMemContextS_2 = aiContext; }
    ~MemoryContextScope() { etMemContextS_2 = iOld; }
    int iOld;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t i) { return ((T*)data)[i]; }
    uint32_t GetSize() const { return size; }
    void Clear()
    {
        if (data)
        {
            BSTArrayHeapAllocator::Deallocate();
            size = 0;
        }
    }
};

class BSPrecisionTimer
{
public:
    void Reset() { uiElapsed = 0; }
    unsigned __int64 uiStart;
    unsigned __int64 uiElapsed;
};

class hknpBSWorld;

class bhkRagdollPenetrationUtil
{
public:
    class ConstrainedSystem
    {
    public:
        ~ConstrainedSystem();
        void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }
    };

    void Clear();

    void* vtable;
    unsigned int uiRefCount;
    BSTArray<ConstrainedSystem*> ActiveSystems;
    const hknpBSWorld* pWorld;
    BSPrecisionTimer DetectionTimer;
    int iGroup;
    unsigned int uiInitAttempts;
    bool bAttemptToInitializeNextUpdate;
};

void bhkRagdollPenetrationUtil::Clear()
{
    MemoryContextScope context(0x38);
    for (uint32_t i = 0; i < ActiveSystems.GetSize(); ++i)
    {
        delete ActiveSystems[i];
    }
    ActiveSystems.Clear();
    DetectionTimer.Reset();
}
}   // namespace ns_bhkRagdollPenetrationUtil_Clear

// @f4 0x141db6350
namespace ns_bhkRagdollPenetrationUtil_ConstrainedSystem_dtor {
// Marker slot in the Havok thread-local block.
extern __declspec(thread) unsigned int etMemContextS_2;

extern "C" void hkaNpRagdollPenetrationDetector_Output_dtor(void*);

struct TlsMarker {
    unsigned int saved;
    TlsMarker() : saved(etMemContextS_2) { etMemContextS_2 = 0x38; }
    ~TlsMarker() { etMemContextS_2 = saved; }
};

struct hkaNpRagdollPenetrationDetector {
    void** m_vtable;
    unsigned int m_memSizeAndRefCount;
};

struct bhkRagdollSystem {
    void** m_vtable;
    volatile long m_refCount;
};

struct PenetrationOutput {
    void* unk00;
    void* unk08;
};

namespace bhkRagdollPenetrationUtil {

struct ConstrainedSystem {
    void* pRoot3d;
    bhkRagdollSystem* spRagdollSystem;
    hkaNpRagdollPenetrationDetector* pDetectionUtil;
    PenetrationOutput PenetratedBones;
    bool bPenetrating;

    ~ConstrainedSystem();
};

// src: PC_PDB_2019 0x141db6350
ConstrainedSystem::~ConstrainedSystem()
{
    {
        TlsMarker marker;

        hkaNpRagdollPenetrationDetector* detector = pDetectionUtil;
        if (detector != nullptr && (unsigned short)(detector->m_memSizeAndRefCount >> 16) != 0)
        {
            while (true)
            {
                unsigned int oldCount = detector->m_memSizeAndRefCount;
                unsigned int diff = (oldCount - 1) ^ oldCount;
                unsigned int newCount = (diff & 0xffffu) ^ oldCount;
                if (_InterlockedCompareExchange((long*)&detector->m_memSizeAndRefCount,
                                                (long)newCount,
                                                (long)oldCount) == (long)oldCount)
                {
                    if ((unsigned short)newCount == 0)
                        ((void (*)(hkaNpRagdollPenetrationDetector*))detector->m_vtable[3])(detector);
                    break;
                }
            }
        }
    }

    hkaNpRagdollPenetrationDetector_Output_dtor(&PenetratedBones);

    bhkRagdollSystem* system = spRagdollSystem;
    if (system != nullptr)
    {
        long newRefCount = _InterlockedDecrement(&system->m_refCount);
        if (newRefCount == 0)
            ((void (*)(bhkRagdollSystem*))system->m_vtable[1])(system);
    }
}

}
}   // namespace ns_bhkRagdollPenetrationUtil_ConstrainedSystem_dtor

// @f4 0x141db6400
namespace ns_bhkRagdollPenetrationUtil_ConstrainedSystem_ClearRagdollBodyCollideFlags {
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }

    T* m_pObject;
};

class NiAVObject;
class hkaNpRagdollPenetrationDetector;

// stand-in for the Bethesda hknpWorld subclass (only the members used here)
class hknpBSWorld
{
public:
    void markForWrite();   // markForWrite
    void hknpBSWorld_markForRead();   // markForRead
    void unmarkForWrite();   // unmarkForWrite
    void unmarkForRead();   // unmarkForRead
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// stand-in for the scoped hknpBSWorld access lock (same form as verified 0x141d993f0 / 0x141dcb240)
class bhkWorldLock
{
public:
    enum LockType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    void Lock()
    {
        if (eType == kRead)
            pWorld->hknpBSWorld_markForRead();
        else
            pWorld->markForWrite();
    }

    bhkWorldLock(hknpBSWorld* apWorld, LockType aeType) : pWorld(apWorld), eType(aeType)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (pWorld)
                Lock();
        }
        else
        {
            pWorld = 0;
            eType = kNone;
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

// stand-in for the captureless lambda passed (as a temporary) to bhkPhysicsSystem::ForEachBody
struct ClearCollideFlagsFunctor
{
    ClearCollideFlagsFunctor() {}
};

class bhkPhysicsSystem
{
public:
    const hknpBSWorld* getWorld() const;                    // src: PC_PDB_2019 0x141d83de0
    void ForEachBody(const ClearCollideFlagsFunctor& arFunc);    // ForEachBody<lambda>
};

class bhkRagdollSystem : public bhkPhysicsSystem
{
};

namespace bhkRagdollPenetrationUtil
{
    struct hkaNpRagdollPenetrationDetectorOutput
    {
        unsigned char data[0x10];
    };

    struct ConstrainedSystem
    {
        NiAVObject* pRoot3d;                                  // 00
        NiPointer<bhkRagdollSystem> spRagdollSystem;          // 08
        hkaNpRagdollPenetrationDetector* pDetectionUtil;      // 10
        hkaNpRagdollPenetrationDetectorOutput PenetratedBones; // 18
        bool bPenetrating;                                    // 28

        void ClearRagdollBodyCollideFlags();
    };

    // src: PC_PDB_2019 0x141db6400
    void ConstrainedSystem::ClearRagdollBodyCollideFlags()
    {
        if (spRagdollSystem)
        {
            bhkWorldLock lock(const_cast<hknpBSWorld*>(spRagdollSystem->getWorld()), bhkWorldLock::kWrite);
            spRagdollSystem->ForEachBody(ClearCollideFlagsFunctor());
        }
    }
}
}   // namespace ns_bhkRagdollPenetrationUtil_ConstrainedSystem_ClearRagdollBodyCollideFlags
