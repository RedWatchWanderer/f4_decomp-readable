// Functions of gamebryo/corelibs/nianimation/NiQuaternionInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "NiRefObject.h"
#include "NiObject.h"
#include <DirectXMath.h>
#include "shared/NiQuaternion.h"
#include "shared/OwnedRef.h"
#include "NiPointer.h"
#include "types/NiCloningProcess.h"
#include "types/NiRotData.h"
#include "NiObjectNET.h"
#include "types/NiInterpolator.h"
#include "types/NiKeyBasedInterpolator.h"
#include "shared/NiAnimationKey.h"
#include "types/NiQuaternionInterpolator.h"

// @f4 0x141c434e0  gamebryo/corelibs/nianimation/NiQuaternionInterpolator.cpp:238
namespace ns_NiQuaternionInterpolator_CopyMembers {



class NiQuaternionInterpolator;

class NiKeyBasedInterpolator
{
public:
    void CopyMembers(NiKeyBasedInterpolator*, NiCloningProcess&);

    uint8_t unknown000[0x18];
};

class NiQuaternionInterpolator : public NiKeyBasedInterpolator
{
public:
    void CopyMembers(NiQuaternionInterpolator*, NiCloningProcess&);

    uint32_t m_kQuaternionValue_m_fW;
    uint32_t m_kQuaternionValue_m_fX;
    uint32_t m_kQuaternionValue_m_fY;
    uint32_t m_kQuaternionValue_m_fZ;
    NiPointer<NiRotData> m_spQuaternionData;
    uint32_t m_uiLastIdx;
};


// src: PC_PDB_2019 0x141c434e0 (function name)
// src: PDB 1.10.155 (parameter names, class names, member names, member types, base classes)
void NiQuaternionInterpolator::CopyMembers(NiQuaternionInterpolator* pkDest, NiCloningProcess& kCloning)
{
    // 0x141c2c970 is NiKeyBasedInterpolator::CopyMembers (PDB 1.10.155); the shared map names this address NiKeyBasedInterpolator::LinkObject
    NiKeyBasedInterpolator::CopyMembers(pkDest, kCloning);
    pkDest->m_kQuaternionValue_m_fW = this->m_kQuaternionValue_m_fW;
    pkDest->m_kQuaternionValue_m_fX = this->m_kQuaternionValue_m_fX;
    pkDest->m_kQuaternionValue_m_fY = this->m_kQuaternionValue_m_fY;
    pkDest->m_kQuaternionValue_m_fZ = this->m_kQuaternionValue_m_fZ;
    pkDest->m_spQuaternionData = this->m_spQuaternionData;
    pkDest->m_uiLastIdx = this->m_uiLastIdx;
}
}   // namespace ns_NiQuaternionInterpolator_CopyMembers

// @f4 0x141c43550  gamebryo/corelibs/nianimation/NiQuaternionInterpolator.cpp:253
namespace ns_NiQuaternionInterpolator_LoadBinary {
uint64_t NiKeyBasedInterpolator_LoadBinary();
uint64_t NiQuaternion_LoadBinary(uint64_t, uint64_t);
uint64_t NiStream_ResolveLinkID(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

void NiQuaternionInterpolator_LoadBinary(uint64_t self, uint64_t kStream)
{
    NiKeyBasedInterpolator_LoadBinary();
    NiQuaternion_LoadBinary(self + 0x18, kStream);
    const uint64_t callResult361 = NiStream_ResolveLinkID(kStream);
    const uint64_t value411 = reinterpret_cast<const uint64_t&>(reinterpret_cast<NiQuaternionInterpolator*>(self)->m_spQuaternionData);
    if (value411 == callResult361) {
        return;
    } else {
        if (callResult361 != 0) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult361)->value);
        }
        reinterpret_cast<uint64_t&>(reinterpret_cast<NiQuaternionInterpolator*>(self)->m_spQuaternionData) = callResult361;
        if (value411 == 0) {
            return;
        } else {
            const uint32_t atomicValue681 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value411)->value));
            if (atomicValue681 != 0) {
                return;
            } else {
                const uint64_t value741 = *reinterpret_cast<const uint64_t*>(value411);
                reinterpret_cast<NiRefObject*>(value411)->DeleteThis();
                return;
            }
        }
    }
}
}   // namespace ns_NiQuaternionInterpolator_LoadBinary

// @f4 0x141c435c0  gamebryo/corelibs/nianimation/NiQuaternionInterpolator.cpp:261
void NiKeyBasedInterpolator_LinkObject();

void NiQuaternionInterpolator_LinkObject(void)
{
    NiKeyBasedInterpolator_LinkObject();
}

// @f4 0x141c435d0  gamebryo/corelibs/nianimation/NiQuaternionInterpolator.cpp:266
namespace ns_NiQuaternionInterpolator_RegisterStreamables {
class NiStream;
class NiRotData {
public:
    virtual void Slot0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Slot3();
    virtual void Slot4();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual bool RegisterStreamables(NiStream* stream);
};

struct NiQuaternionInterpolator {
    char base[0x28];
    NiRotData* m_spQuaternionData;
};

extern bool NiKeyBasedInterpolator_RegisterStreamables(NiQuaternionInterpolator* interpolator, NiStream* stream);

bool NiQuaternionInterpolator_RegisterStreamables(NiQuaternionInterpolator* interpolator, NiStream* kStream)
{
    if (!NiKeyBasedInterpolator_RegisterStreamables(interpolator, kStream))
        return false;

    if (interpolator->m_spQuaternionData)
        interpolator->m_spQuaternionData->RegisterStreamables(kStream);
    return true;
}
}   // namespace ns_NiQuaternionInterpolator_RegisterStreamables

// @f4 0x141c43620  gamebryo/corelibs/nianimation/NiQuaternionInterpolator.cpp:279
namespace ns_NiQuaternionInterpolator_SaveBinary {
class NiStream {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void RegisterFixedString();
    virtual void RegisterSaveObject();
    virtual void ChangeObject();
    virtual void GetLinkIDFromObject();
    virtual void SaveLinkID(const void* data);
};

class NiRotData;
struct NiQuaternionInterpolator {
    char base[0x18];
    float m_kQuaternionValue[4];
    const NiRotData* m_spQuaternionData;
};

extern void NiKeyBasedInterpolator_SaveBinary(NiQuaternionInterpolator* interpolator, NiStream* stream);

extern void NiQuaternion_SaveBinary(float* rotation, NiStream* stream);

void NiQuaternionInterpolator_SaveBinary(NiQuaternionInterpolator* interpolator, NiStream& kStream)
{
    NiKeyBasedInterpolator_SaveBinary(interpolator, &kStream);
    NiQuaternion_SaveBinary(interpolator->m_kQuaternionValue, &kStream);
    kStream.SaveLinkID(interpolator->m_spQuaternionData);
}
}   // namespace ns_NiQuaternionInterpolator_SaveBinary

// @f4 0x141c43700  gamebryo/corelibs/nianimation/NiQuaternionInterpolator.cpp:250
namespace ns_NiQuaternionInterpolator_CreateObject {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kQuaternionInterpolator = 0x74
};

extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext()
    {
        etMemContextS = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};

class NiKeyBasedInterpolator : public NiObject
{
protected:
    __declspec(nothrow) NiKeyBasedInterpolator();

private:
    char interpolatorState[8];
};

static_assert(sizeof(NiKeyBasedInterpolator) == 24, "layout");

extern const NiQuaternion NiInterpolator_INVALID_QUATERNION;



class NiQuaternionInterpolator : public NiKeyBasedInterpolator
{
public:
    static NiObject* CreateObject();

private:
    __forceinline __declspec(nothrow) NiQuaternionInterpolator()
        : m_kQuaternionValue(NiInterpolator_INVALID_QUATERNION), m_spQuaternionData(nullptr), m_uiLastIdx(0)
    {
    }

    NiQuaternion m_kQuaternionValue;
    NiPointer<NiRotData> m_spQuaternionData;
    unsigned int m_uiLastIdx;
};

static_assert(sizeof(NiQuaternionInterpolator) == 56, "layout");

// src: PC_PDB_2019 0x141c43700
NiObject* NiQuaternionInterpolator::CreateObject()
{
    AutoMemContext context(kQuaternionInterpolator);
    return new NiQuaternionInterpolator;
}
}   // namespace ns_NiQuaternionInterpolator_CreateObject

// @f4 0x141c437e0  gamebryo/corelibs/nianimation/NiQuaternionInterpolator.cpp:27
namespace ns_NiQuaternionInterpolator_ctor_NiRotData {
// The NiQuaternionInterpolator vtable.  src: RTTI
extern "C" char NiQuaternionInterpolator_vftable[];

// The default quaternion components stored by the constructor.  src: reasoned name
extern "C" const uint32_t NiInterpolator_INVALID_QUATERNION;
extern "C" const uint32_t NiInterpolator_INVALID_QUATERNION_m_fX;
extern "C" const uint32_t NiInterpolator_INVALID_QUATERNION_m_fY;
extern "C" const uint32_t NiInterpolator_INVALID_QUATERNION_m_fZ;

// The base interpolator constructor.  src: reasoned name
extern "C" void NiKeyBasedInterpolator_ctor(void* self);

// A reference-counted engine object with its count at +0x08.  src: PDB 1.10.155 (name)
struct NiRotData
{
    virtual void Slot0();
    volatile long m_uiRefCount;   // +0x08
};

// The quaternion interpolator: default quaternion, the interpolated object and
// a flag word.  src: RTTI
struct NiQuaternionInterpolator
{
    uint8_t    m_auGap00[0x18];
    uint32_t   m_kQuaternionValue_m_fW;    // +0x18
    uint32_t   m_kQuaternionValue_m_fX;    // +0x1c
    uint32_t   m_kQuaternionValue_m_fY;    // +0x20
    uint32_t   m_kQuaternionValue_m_fZ;    // +0x24
    NiRotData* m_pObject;    // +0x28
    uint32_t   m_uiLastIdx;  // +0x30
};

// Builds a quaternion interpolator around the given object.  src: reasoned name
NiQuaternionInterpolator* NiQuaternionInterpolator_ctor_NiRotData(NiQuaternionInterpolator* self, NiRotData* pkQuaternionData)
{
    NiKeyBasedInterpolator_ctor(self);
    *(void**)self = NiQuaternionInterpolator_vftable;

    self->m_kQuaternionValue_m_fW = NiInterpolator_INVALID_QUATERNION;
    self->m_kQuaternionValue_m_fX = NiInterpolator_INVALID_QUATERNION_m_fX;
    self->m_kQuaternionValue_m_fY = NiInterpolator_INVALID_QUATERNION_m_fY;
    self->m_kQuaternionValue_m_fZ = NiInterpolator_INVALID_QUATERNION_m_fZ;

    NiRotData*& rObject = self->m_pObject;
    rObject = pkQuaternionData;
    if (pkQuaternionData != 0)
        _InterlockedIncrement(&pkQuaternionData->m_uiRefCount);

    self->m_uiLastIdx = 0;

    return self;
}
}   // namespace ns_NiQuaternionInterpolator_ctor_NiRotData

// @f4 0x141c43850  gamebryo/corelibs/nianimation/NiQuaternionInterpolator.cpp:33
namespace ns_NiQuaternionInterpolator_ctor_NiQuaternion {
struct NiQuaternionInterpolator;
struct Arg1;

struct NiQuaternionInterpolator
{
	void** pVtable;
	char pad08[0x10];
	unsigned int m_kQuaternionValue_m_fW;
	unsigned int m_kQuaternionValue_m_fX;
	unsigned int m_kQuaternionValue_m_fY;
	unsigned int m_kQuaternionValue_m_fZ;
	unsigned __int64 m_spQuaternionData;
	unsigned int m_uiLastIdx;
};

struct Arg1
{
	unsigned int m_fW;
	unsigned int m_fX;
	unsigned int m_fY;
	unsigned int m_fZ;
};

extern void* NiQuaternionInterpolator_vftable[];
void NiKeyBasedInterpolator_ctor();

NiQuaternionInterpolator* NiQuaternionInterpolator_ctor_NiQuaternion(NiQuaternionInterpolator* apThis, Arg1* kPoseValue)
{
	NiKeyBasedInterpolator_ctor();
	apThis->pVtable = NiQuaternionInterpolator_vftable;
	apThis->m_kQuaternionValue_m_fW = kPoseValue->m_fW;
	apThis->m_kQuaternionValue_m_fX = kPoseValue->m_fX;
	apThis->m_kQuaternionValue_m_fY = kPoseValue->m_fY;
	unsigned int v0 = kPoseValue->m_fZ;
	apThis->m_kQuaternionValue_m_fZ = v0;
	apThis->m_spQuaternionData = 0;
	apThis->m_uiLastIdx = 0;
	return apThis;
}
}   // namespace ns_NiQuaternionInterpolator_ctor_NiQuaternion

// @f4 0x141c43a10  gamebryo/corelibs/nianimation/NiQuaternionInterpolator.cpp:37
class NiQuaternionInterpolator;

bool NiQuaternionInterpolator_IsQuaternionValueSupported(const NiQuaternionInterpolator*)
{
    return true;
}

// @f4 0x141c43a20  gamebryo/corelibs/nianimation/NiQuaternionInterpolator.cpp:163
namespace ns_NiQuaternionInterpolator_SetPoseValue {
struct NiQuaternion
{
    uint32_t m_fW; // +0x0
    uint32_t m_fX; // +0x4
    uint32_t m_fY; // +0x8
    uint32_t m_fZ; // +0xC
};

struct NiQuaternionInterpolator
{
    char pad0[0x18];
    uint32_t m_kQuaternionValue_m_fW; // +0x18
    uint32_t m_kQuaternionValue_m_fX; // +0x1C
    uint32_t m_kQuaternionValue_m_fY; // +0x20
    uint32_t m_kQuaternionValue_m_fZ; // +0x24
    uint64_t m_spQuaternionData; // +0x28
};

struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

void NiQuaternionInterpolator_SetPoseValue(uint64_t self, uint64_t kPoseValue)
{
    NiQuaternionInterpolator* pThis = reinterpret_cast<NiQuaternionInterpolator*>(self);
    NiQuaternion* pNiQuaternion = reinterpret_cast<NiQuaternion*>(kPoseValue);
    const uint64_t value131 = pThis->m_spQuaternionData;
    if (value131 != 0) {
        pThis->m_spQuaternionData = 0;
        const uint32_t atomicValue331 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value131)->value));
        if (atomicValue331 == 0) {
            const uint64_t value391 = *reinterpret_cast<const uint64_t*>(value131);
            reinterpret_cast<NiRefObject*>(value131)->DeleteThis();
        }
    }
    const uint32_t value451 = pNiQuaternion->m_fW;
    pThis->m_kQuaternionValue_m_fW = value451;
    const uint32_t value501 = pNiQuaternion->m_fX;
    pThis->m_kQuaternionValue_m_fX = value501;
    const uint32_t value561 = pNiQuaternion->m_fY;
    pThis->m_kQuaternionValue_m_fY = value561;
    const uint32_t value621 = pNiQuaternion->m_fZ;
    pThis->m_kQuaternionValue_m_fZ = value621;
}
}   // namespace ns_NiQuaternionInterpolator_SetPoseValue

// @f4 0x141c43a80  gamebryo/corelibs/nianimation/NiQuaternionInterpolator.cpp:42
class NiQuaternionInterpolator;

unsigned int NiQuaternionInterpolator_GetKeyChannelCount(const NiQuaternionInterpolator*)
{
    return 0x1u;
}

// @f4 0x141c43a90  gamebryo/corelibs/nianimation/NiQuaternionInterpolator.cpp:48
uint64_t NiQuaternionInterpolator_GetKeyCount(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x28);
    if (value1 == 0) {
        return value1;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x10);
    return static_cast<uint64_t>(value2);
}

// @f4 0x141c43ab0  gamebryo/corelibs/nianimation/NiQuaternionInterpolator.cpp:58
uint64_t NiQuaternionInterpolator_GetKeyType(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x28);
    if (value1 == 0) {
        return value1;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x20);
    return static_cast<uint64_t>(value2);
}

// @f4 0x141c43ad0  gamebryo/corelibs/nianimation/NiQuaternionInterpolator.cpp:72
class NiQuaternionInterpolator;

unsigned int NiQuaternionInterpolator_GetKeyContent(const NiQuaternionInterpolator*)
{
    return NiAnimationKey::ROTKEY;
}

// @f4 0x141c43ae0  gamebryo/corelibs/nianimation/NiQuaternionInterpolator.cpp:79
uint64_t NiQuaternionInterpolator_GetKeyArray(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x28);
    if (value1 == 0) {
        return value1;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x18);
    return value2;
}

// @f4 0x141c43b00  gamebryo/corelibs/nianimation/NiQuaternionInterpolator.cpp:94
uint64_t NiQuaternionInterpolator_GetKeyStride(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x28);
    if (value1 == 0) {
        return value1;
    }
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + 0x24);
    return static_cast<uint64_t>(static_cast<uint32_t>(value2));
}

// @f4 0x141c43cd0  gamebryo/corelibs/nianimation/NiQuaternionInterpolator.cpp:170
// src: PDB 1.10.155 name NiQuaternionInterpolator::GuaranteeTimeRange.
struct Record
{
    unsigned __int64 field00, field08, field10, field18, field20;
    void* m_spQuaternionData;
};
extern void NiRotData_GuaranteeKeysAtStartAndEnd(void* data, float first, float second);

// src: reasoned - forwards two float values to the optional data object.
void NiQuaternionInterpolator_GuaranteeTimeRange(Record* record, float fStartTime, float fEndTime)
{
    if (record->m_spQuaternionData)
        NiRotData_GuaranteeKeysAtStartAndEnd(record->m_spQuaternionData, fStartTime, fEndTime);
}

// @f4 0x141c43db0  gamebryo/corelibs/nianimation/NiQuaternionInterpolator.cpp:250
// Same code as 0x14019c020 (matched). Original: CreateNS_NiQuaternionInterpolator::Create
void NiQuaternionInterpolator_CreateObject();

void CreateNS_NiQuaternionInterpolator_Create(void)
{
    NiQuaternionInterpolator_CreateObject();
}

// @f4 0x141c43e00
namespace ns_NiQuaternionInterpolator_dtor {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct NiQuaternionInterpolator
{
	char pad00[0x28];
	NiRefObject* m_spQuaternionData;
};
void NiKeyBasedInterpolator_dtor(NiQuaternionInterpolator* apThis);

void NiQuaternionInterpolator_dtor(NiQuaternionInterpolator* apThis)
{
	if (NiRefObject* p28 = apThis->m_spQuaternionData)
	{
		if (_InterlockedDecrement(&p28->m_uiRefCount) == 0)
			p28->DeleteThis();
	}
	NiKeyBasedInterpolator_dtor(apThis);
}
}   // namespace ns_NiQuaternionInterpolator_dtor

// @f4 0x141c43e30  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_NiRotData_operator_assign_NiQuaternionInterpolator(OwnedRef** destination, OwnedRef* const* arPtr) {
    auto next = *arPtr;
    auto ptmp = *destination;
    if (ptmp != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (ptmp && _InterlockedDecrement(&ptmp->referenceCount) == 0) {
            ptmp->DeleteThis();
        }
    }
    return destination;
}

// @f4 0x141c43e70  gamebryo/corelibs/nimain/nismartpointer.h:155
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void DeleteThis(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* m_pObject;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_NiRotData_operator_assign_NiQuaternionInterpolator_2(RefCell42a* self, RefCounted42a* apObject)
{
    RefCounted42a* ptmp = self->m_pObject;

    if (ptmp != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->m_pObject = apObject;
        if (ptmp != NULL) {
            if (_InterlockedDecrement(&ptmp->m_uiRefCount) == 0) {
                ptmp->DeleteThis(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}

// @f4 0x141c43ed0
namespace ns_NiQuaternionInterpolator_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class NiKeyBasedInterpolator;

void NiKeyBasedInterpolator_dtor(NiKeyBasedInterpolator* object);  // NiKeyBasedInterpolator's destructor

// src: modding community (NiRefObject: reference count at +8, DeleteThis is vtable slot 1)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;  // 08
};

// src: RTTI (.?AVNiQuaternionInterpolator@@); the reference it holds at +0x28
struct NiQuaternionInterpolator {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    NiRefObject* m_spQuaternionData;  // 28
};

// src: RTTI (slot 0 of NiQuaternionInterpolator's vtable: its scalar deleting destructor, written out). Releases the reference at
// +0x28 (an NiPointer), runs NiKeyBasedInterpolator's destructor, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiQuaternionInterpolator* object, unsigned int flags)
{
    NiRefObject* member = object->m_spQuaternionData;
    if (member && _InterlockedDecrement(&member->m_uiRefCount) == 0) {
        member->DeleteThis();
    }
    NiKeyBasedInterpolator_dtor(reinterpret_cast<NiKeyBasedInterpolator*>(object));
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_NiQuaternionInterpolator_scalar_deleting_dtor

// @f4 0x141c43fb0  gamebryo/corelibs/nianimation/NiQuaternionInterpolator.h:28
namespace ns_NiQuaternionInterpolator_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiQuaternionInterpolator_ms_RTTI;

class NiQuaternionInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiQuaternionInterpolator::GetRTTI() const
{
    return &NiQuaternionInterpolator_ms_RTTI;
}
}   // namespace ns_NiQuaternionInterpolator_GetRTTI

// @f4 0x141c43fc0  gamebryo/corelibs/nimain/nismartpointer.h:82
namespace ns_NiPointer_NiRotData_Release {
// NiPointer_NiRotData_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class NiRotData {
public:
    virtual void Unk00();
    virtual void DeleteThis();  // 08

        volatile long m_uiRefCount;  // 08
};

struct Object {
    uint64_t unk00;  // 00

    void NiPointer_NiRotData_Release(NiRotData* a_object);
};

void Object::NiPointer_NiRotData_Release(NiRotData* apObject)
{
    if (apObject && _InterlockedDecrement(&apObject->m_uiRefCount) == 0) {
        apObject->DeleteThis();
    }
}
}   // namespace ns_NiPointer_NiRotData_Release

// @f4 0x141c43fe0  gamebryo/corelibs/nianimation/NiQuaternionInterpolator.inl:23
namespace ns_NiQuaternionInterpolator_SetQuaternionData {
struct NiRotData {
    void* vtable;
    long m_uiRefCount;
};

struct NiQuaternionInterpolator {
    uint8_t unk00[0x28];
    NiRotData* m_spQuaternionData;
    void SetQuaternionData(NiRotData* incoming);
};

void NiQuaternionInterpolator::SetQuaternionData(NiRotData* pkQuaternionData)
{
    NiRotData* previous = m_spQuaternionData;
    if (previous != pkQuaternionData) {
        if (pkQuaternionData != 0)
            _InterlockedIncrement(&pkQuaternionData->m_uiRefCount);

        m_spQuaternionData = pkQuaternionData;

        if (previous != 0) {
            ((NiRefObject *)previous)->DecRefCount();
        }
    }
}
}   // namespace ns_NiQuaternionInterpolator_SetQuaternionData

// @f4 0x141c44010  gamebryo/corelibs/nianimation/NiQuaternionInterpolator.h:79
void NiInterpolator_Update();

void NiQuaternionInterpolator_Update(void)
{
    NiInterpolator_Update();
}

// @f4 0x141c44020  gamebryo/corelibs/nianimation/NiQuaternionInterpolator.h:78
void NiInterpolator_Update_NiColorA();

void NiQuaternionInterpolator_Update_NiColorA(void)
{
    NiInterpolator_Update_NiColorA();
}

// @f4 0x141c44030  gamebryo/corelibs/nianimation/NiQuaternionInterpolator.h:77
namespace ns_NiQuaternionInterpolator_Update_NiPoint3 {
// src: PC_PDB_2019 0x141c44030


// The base Update overloads share one implementation.
extern bool NiInterpolator_Update_NiPoint3(NiInterpolator* interpolator, float fTime, NiObjectNET* pkInterpTarget, bool& bValue);


class NiQuaternionInterpolator : public NiKeyBasedInterpolator
{
public:
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, bool& bValue) override;
};

// src: PC_PDB_2019 0x141c44030
bool NiQuaternionInterpolator::Update(float fTime, NiObjectNET* pkInterpTarget, bool& kValue)
{
    return NiInterpolator_Update_NiPoint3(this, fTime, pkInterpTarget, kValue);
}
}   // namespace ns_NiQuaternionInterpolator_Update_NiPoint3

// @f4 0x141c44040  gamebryo/corelibs/nianimation/NiQuaternionInterpolator.h:76
void NiInterpolator_Update_NiQuatTransform();

void NiQuaternionInterpolator_Update_NiQuatTransform(void)
{
    NiInterpolator_Update_NiQuatTransform();
}

// @f4 0x141c44050  gamebryo/corelibs/nianimation/NiQuaternionInterpolator.h:75
void NiInterpolator_Update_bool();

void NiQuaternionInterpolator_Update_bool(void)
{
    NiInterpolator_Update_bool();
}

// @f4 0x142af1b60  gamebryo/corelibs/nianimation/NiQuaternionInterpolator.cpp:21
extern unsigned char NiQuaternionInterpolator_ms_RTTI[];  // NiKeyBasedInterpolator::ms_RTTI
extern unsigned char NiKeyBasedInterpolator_ms_RTTI[];  // NiQuaternionInterpolator::ms_RTTI

void *NiRTTI_ctor(void *thisPtr, const char *name, void *parentRTTI);

void init_NiQuaternionInterpolator_ms_RTTI(void)
{
    NiRTTI_ctor(NiQuaternionInterpolator_ms_RTTI, "NiQuaternionInterpolator", NiKeyBasedInterpolator_ms_RTTI);
}
