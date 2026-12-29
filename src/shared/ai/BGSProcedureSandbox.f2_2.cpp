// Functions of shared/ai/BGSProcedureSandbox in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <math.h>
#include <cmath>
#include "shared/HandleManager.h"
#include "NiPoint3.h"

// @f4 0x1406f3470
namespace ns_BGSProcedureSandbox_InitExecState {
// src: PC_PDB_2019 0x1406f3470

class Actor
{
public:
    int32_t Actor_GetActorBaseEnergyLevel();
};

class BGSPackage;

// One package data value: bools keep their value in bit 1 of the flags byte, numbers and forms at +0x10.
struct PackageDataValue
{
    bool GetBool() const
    {
        return (flags >> 1) & 1;
    }

    void* vtable;
    uint8_t flags;
    uint8_t padding09[7];
    union
    {
        float number;
        void* object;
    };
};

struct BGSProcessParams
{
    Actor* actor;
    void* target;
    BGSPackage* package;
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() { this->handle = 0; }
};

class ExtraDataList;

// The 0x20 handle-reference base of a reference: a vtable (DeleteThis at slot 1) and the handle/reference count.
class HandleRefObject
{
public:
    virtual ~HandleRefObject();
    virtual void DeleteThis();

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
        {
            DeleteThis();
        }
    }

    volatile long refCount;
};

struct PatrolRefData
{
    float idleTime;
};

class ExtraDataList
{
public:
    class TESObjectREFR* ExtraDataList_GetLinkedRef(class BGSKeyword* keyword, bool allowCleared) const;
    PatrolRefData* ExtraDataList_GetPatrolRefData() const;
};

class TESObjectREFR
{
public:
    static TESObjectREFR* FromHandleRef(HandleRefObject* object)
    {
        return reinterpret_cast<TESObjectREFR*>(reinterpret_cast<uint8_t*>(object) - 0x20);
    }

    uint8_t unknown00[0x20];
    HandleRefObject handleRef;
    uint8_t unknown30[0x100 - 0x30];
    ExtraDataList* extraList;
};

// An owning reference pointer; the reference count lives in the handle-reference base.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    NiPointer& operator=(T* object)
    {
        if (m_pObject != object)
        {
            if (object)
            {
                _InterlockedIncrement(&object->handleRef.refCount);
            }
            T* previous = m_pObject;
            m_pObject = object;
            if (previous)
            {
                previous->handleRef.DecRefHandle();
            }
        }
        return *this;
    }

    T* m_pObject;
};

// One slot of the global handle table: the age and in-use bits, and the object's handle-reference base.
struct HandleEntry
{
    uint32_t bits;
    HandleRefObject* object;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];


template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer)
{
    const uint32_t value = handle.handle;
    if (value == 0)
    {
        pointer = 0;
        return false;
    }

    const uint32_t index = value & 0x1fffff;
    const HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    pointer = entry.object ? T::FromHandleRef(entry.object) : 0;
    if ((entry.bits & 0x4000000) != 0 && (entry.bits & 0x3e00000) == (value & 0x3e00000) &&
        (static_cast<uint32_t>(pointer.m_pObject->handleRef.refCount) >> 11) == index)
    {
        return true;
    }
    pointer = 0;
    return false;
}

inline NiPointer<TESObjectREFR> GetReferencePointer(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> pointer;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, pointer);
    return pointer;
}

class IPackageDataAIWorldLocationHandle;
class TESWorldSpace;
class TESObjectCELL;
class BGSWorldLocation;

// The location a procedure works around (slot order from the game's location vtables).
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual IAIWorldLocation* Clone() const = 0;
    virtual void RecycleChildren() const = 0;
    virtual bool IsRefInSameSpace(TESObjectREFR* ref) const = 0;
    virtual float GetRefDistanceSqFrom(TESObjectREFR* ref) const = 0;
    virtual bool IsRefAt(TESObjectREFR* ref) const = 0;
    virtual float GetRadius() const = 0;
    virtual const NiPoint3* GetCenter() const = 0;
    virtual TESObjectCELL* GetParentCell() const = 0;
    virtual TESWorldSpace* GetWorldSpace() const = 0;
    virtual float GetOuterBoundRadius() const = 0;
    virtual float GetInnerRadius() const = 0;
    virtual bool IsMobile() const = 0;
    virtual bool GetPathingShouldOrientAtEnd() const = 0;
    virtual bool GetUseCenter() const = 0;
    virtual float GetHeading() const = 0;
    virtual bool GetWorldLocation(BGSWorldLocation& location) const = 0;
    virtual bool CanBeReached() const = 0;
    virtual BSPointerHandle<TESObjectREFR> GetReference() const = 0;
    virtual bool IsValid() const = 0;
};


struct PatrolIdleTime
{
    float seconds;
};

struct SandboxExecState
{
    void* vtable;
    uint8_t unknown08[0x38];
    const IAIWorldLocation* location;
    void* useFurniture;
    uint8_t unknown50[0x14];
    uint32_t flags;
    uint8_t unknown68[0x38];
    PatrolIdleTime patrolIdle;
    uint8_t unknownA4[0xc];
    float minWanderRadius;
    float maxWanderRadius;
    uint8_t unknownB8[0x18];
    float energy;
    float searchRadius;
    uint8_t unknownD8[0xf];
    bool preferPreferredPath;
    bool hasPatrolIdle;
    uint8_t unknownE9;
    bool noIdleChatter;
    bool joinScenes;

    void SetFlag(uint32_t flag, bool value)
    {
        if (value)
        {
            flags |= flag;
        }
        else
        {
            flags &= ~flag;
        }
    }
    bool GetFlag(uint32_t flag) const
    {
        return (flags & flag) != 0;
    }
};

class BGSProcessContext
{
public:
    void BGSProcessContext_SetNodeFailed();
    BGSPackage* GetPackage() const
    {
        return rParams.package;
    }

    BGSProcessParams& rParams;
    SandboxExecState& rExecState;
};

class BGSSceneFillerSingleton
{
public:
    void BGSSceneFillerSingleton_RegisterSceneFiller(Actor& actor);
};

extern BGSSceneFillerSingleton* BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton;
extern float fAIWanderDefaultMinDist_uValue_str;
extern float fSandboxCylinderTop_uValue_str;
extern float fSandboxCylinderBottom_uValue_str;
extern float AITimer_fTimer;

struct ParameterArray
{
    const PackageDataValue* BGSProcedureBase_ParameterArray_GetParam_2(uint32_t index, BGSPackage* package) const;

    bool GetBool(uint32_t index, const BGSProcessContext& context, bool defaultValue) const
    {
        const PackageDataValue* value = BGSProcedureBase_ParameterArray_GetParam_2(index, context.GetPackage());
        return value ? value->GetBool() : defaultValue;
    }
    float GetFloat(uint32_t index, const BGSProcessContext& context, float defaultValue) const
    {
        const PackageDataValue* value = BGSProcedureBase_ParameterArray_GetParam_2(index, context.GetPackage());
        return value ? value->number : defaultValue;
    }
    void* GetObject(uint32_t index, const BGSProcessContext& context) const
    {
        const PackageDataValue* value = BGSProcedureBase_ParameterArray_GetParam_2(index, context.GetPackage());
        return value ? value->object : 0;
    }

    void* data;
};

class BGSProcedureBase
{
public:
    IPackageDataAIWorldLocationHandle* BGSProcedureBase_AllocateLocation(BGSProcessContext& context, uint32_t index, const IAIWorldLocation*& location) const;

    void* vtable;
    ParameterArray params;
};

class BGSProcedureSandbox : public BGSProcedureBase
{
public:
    void InitExecState(BGSProcessContext& arContext) const;
};

void BGSProcedureSandbox::InitExecState(BGSProcessContext& arContext) const
{
    SandboxExecState& state = arContext.rExecState;
    Actor* actor = arContext.rParams.actor;
    if (state.location && state.location->IsValid())
    {
        return;
    }

    BGSProcedureBase_AllocateLocation(arContext, 0, state.location);
    if (!state.location || !state.location->IsValid())
    {
        arContext.BGSProcessContext_SetNodeFailed();
        return;
    }

    state.SetFlag(0x1, params.GetBool(1, arContext, false));
    state.SetFlag(0x2, params.GetBool(2, arContext, false));
    state.SetFlag(0x8, params.GetBool(4, arContext, false));
    state.SetFlag(0x10, params.GetBool(5, arContext, false));
    state.SetFlag(0x40, params.GetBool(9, arContext, state.GetFlag(0x10)));
    state.SetFlag(0x20, params.GetBool(6, arContext, false));
    state.preferPreferredPath = params.GetBool(7, arContext, false);
    state.energy = params.GetFloat(8, arContext, static_cast<float>(actor->Actor_GetActorBaseEnergyLevel()));
    state.searchRadius = params.GetFloat(10, arContext, fAIWanderDefaultMinDist_uValue_str);
    state.joinScenes = params.GetBool(11, arContext, false);
    state.noIdleChatter = params.GetBool(12, arContext, false);
    state.useFurniture = params.GetObject(13, arContext);
    state.minWanderRadius = fabsf(params.GetFloat(14, arContext, fSandboxCylinderTop_uValue_str));
    state.maxWanderRadius = -fabsf(params.GetFloat(15, arContext, fSandboxCylinderBottom_uValue_str));

    if (state.joinScenes)
    {
        BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton->BGSSceneFillerSingleton_RegisterSceneFiller(*actor);
    }

    state.hasPatrolIdle = false;
    NiPointer<TESObjectREFR> sploc = GetReferencePointer(state.location->GetReference());
    TESObjectREFR* ref = sploc.m_pObject;
    if (ref)
    {
        if (ref->extraList->ExtraDataList_GetLinkedRef(0, true))
        {
            const PatrolRefData* patrol = ref->extraList->ExtraDataList_GetPatrolRefData();
            if (patrol)
            {
                PatrolIdleTime idle = { AITimer_fTimer + patrol->idleTime };
                state.hasPatrolIdle = true;
                state.patrolIdle = idle;
            }
        }
        ref->handleRef.DecRefHandle();
    }
}
}   // namespace ns_BGSProcedureSandbox_InitExecState
