// Functions of shared/ai/BGSProcedureWander in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x140715270
namespace ns_BGSProcedureWanderExecState_Init_TESObjectREFR_bool_float_float {
extern float AITimer_fTimer;

class BSHandleRefObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    uint32_t refCount;
};

class TESObjectREFR {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    BSHandleRefObject handleRef;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;

    NiPointer(T* apObject) : m_pObject(apObject) {
        if (m_pObject) {
            _InterlockedIncrement(reinterpret_cast<long*>(&m_pObject->handleRef.refCount));
        }
    }

    ~NiPointer() {
        T* obj = m_pObject;
        if (obj) {
            BSHandleRefObject* ref = &obj->handleRef;
            if ((_InterlockedDecrement(reinterpret_cast<long*>(&ref->refCount)) & 0x3FF) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

class IAIWorldLocation {};

class BGSAIWorldLocationRefRadius : public IAIWorldLocation {
public:
    static BGSAIWorldLocationRefRadius* Allocate(const NiPointer<TESObjectREFR>& arRef, float afRadius);
};

struct AITimeStamp {
    float fTimeStamp;

    void SetTimeStamp() {
        fTimeStamp = AITimer_fTimer;
    }
};

class BGSProcedureWanderExecState {
public:
    uint64_t unk00;
    const IAIWorldLocation* pLocation;
    AITimeStamp fDelayTimer;
    float fMinDist;
    int32_t FramesWaitedForSuccess;
    uint32_t pad1C;
    void* spPathRequest;
    bool bPreferredOnly;

    void Init(TESObjectREFR* apRef, bool abPreferredOnly, float afMinDist, float afMaxDist);
};

// src: PC_PDB_2019 0x140715270
void BGSProcedureWanderExecState::Init(TESObjectREFR* apRef, bool abPreferredOnly, float afMinDist, float afMaxDist) {
    pLocation = BGSAIWorldLocationRefRadius::Allocate(NiPointer<TESObjectREFR>(apRef), afMaxDist);
    fDelayTimer.SetTimeStamp();
    fMinDist = afMinDist;
    bPreferredOnly = abPreferredOnly;
    FramesWaitedForSuccess = 0;
}
}   // namespace ns_BGSProcedureWanderExecState_Init_TESObjectREFR_bool_float_float

// @f4 0x140716a80
namespace ns_BSTDerivedCreator_BGSProcedureWander_IProcedure_Create {
extern int32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
BSTArrayHeapAllocator* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* base);

struct UnkArray
{
    UnkArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct UnkList
{
    UnkList() { unk18 = false; }

    UnkArray unk00;
    bool unk18;
};

class BGSProcedureBase
{
public:
    void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }
    void operator delete(void* memory);

    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    UnkList unk08;
    uint32_t unk28;
    uint64_t unk30;
};

class BGSProcedureWander : public BGSProcedureBase
{
public:
    virtual ~BGSProcedureWander();
};

BGSProcedureBase* BSTDerivedCreator_BGSProcedureWander_IProcedure_Create()
{
    return new BGSProcedureWander();
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureWander_IProcedure_Create

// @f4 0x142a62330
namespace ns_init_iFramesBetweenClosePointRequests {
// src: PC_PDB_2019 0x142a62330: iFramesBetweenClosePointRequests. One definition, two functions: its dynamic initializer 0x142a62330 and its atexit
// destructor 0x142bbc6e0.
SettingT<INISettingCollection> iFramesBetweenClosePointRequests("iFramesBetweenClosePointRequests:AI", 10);
}   // namespace ns_init_iFramesBetweenClosePointRequests

// @f4 0x142bbc6e0
namespace ns_atexit_iFramesBetweenClosePointRequests {
// src: PC_PDB_2019 0x142a62330: iFramesBetweenClosePointRequests. One definition, two functions: its dynamic initializer 0x142a62330 and its atexit
// destructor 0x142bbc6e0.
SettingT<INISettingCollection> iFramesBetweenClosePointRequests("iFramesBetweenClosePointRequests:AI", 10);
}   // namespace ns_atexit_iFramesBetweenClosePointRequests
