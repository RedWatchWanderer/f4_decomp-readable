// Functions of gamebryo/corelibs/nianimation/NiQuaternionInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "NiRefObject.h"
#include "NiObject.h"
#include <DirectXMath.h>

// @f4 0x141c434e0
namespace ns_NiQuaternionInterpolator_CopyMembers {
class NiCloningProcess;

// The engine's reference-counted base: a private stand-in.
// src: PDB 1.10.155 (class name, member names)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t IncRefCount() { return _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    uint32_t DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0)
        {
            DeleteThis();
        }
        return newRefCount;
    }

    uint32_t m_uiRefCount;
};

// The engine's counted pointer: a private stand-in. It releases its object through its own Release member.
// src: PDB 1.10.155 (class name, member names, Acquire, Release and their parameter name)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(NULL) {}
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        if (m_pObject)
        {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer() { Release(m_pObject); }

    T* Acquire(T* apObject)
    {
        if (apObject)
        {
            apObject->IncRefCount();
        }
        return apObject;
    }
    void Release(T* apObject)
    {
        if (apObject)
        {
            apObject->DecRefCount();
        }
    }

    NiPointer& operator=(const NiPointer& rhs)
    {
        if (m_pObject != rhs.m_pObject)
        {
            T* pOld = m_pObject;
            m_pObject = Acquire(rhs.m_pObject);
            Release(pOld);
        }
        return *this;
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOld);
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class NiQuaternionInterpolator;
struct NiRotData;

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

    uint32_t unknown018;
    uint32_t unknown01c;
    uint32_t unknown020;
    uint32_t unknown024;
    NiPointer<NiRotData> m_spQuaternionData;
    uint32_t m_uiLastIdx;
};

struct NiRotData : NiRefObject
{
};

// src: PC_PDB_2019 0x141c434e0 (function name)
// src: PDB 1.10.155 (parameter names, class names, member names, member types, base classes)
void NiQuaternionInterpolator::CopyMembers(NiQuaternionInterpolator* dest, NiCloningProcess& cloning)
{
    // 0x141c2c970 is NiKeyBasedInterpolator::CopyMembers (PDB 1.10.155); the shared map names this address NiKeyBasedInterpolator::LinkObject
    NiKeyBasedInterpolator::CopyMembers(dest, cloning);
    dest->unknown018 = this->unknown018;
    dest->unknown01c = this->unknown01c;
    dest->unknown020 = this->unknown020;
    dest->unknown024 = this->unknown024;
    dest->m_spQuaternionData = this->m_spQuaternionData;
    dest->m_uiLastIdx = this->m_uiLastIdx;
}
}   // namespace ns_NiQuaternionInterpolator_CopyMembers

// @f4 0x141c43550
namespace ns_NiQuaternionInterpolator_LoadBinary {
uint64_t NiKeyBasedInterpolator_LoadBinary();
uint64_t NiQuaternion_LoadBinary(uint64_t, uint64_t);
uint64_t NiStream_ResolveLinkID(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_4d {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t NiQuaternionInterpolator_LoadBinary(uint64_t arg1, uint64_t arg2)
{
    NiKeyBasedInterpolator_LoadBinary();
    NiQuaternion_LoadBinary(arg1 + 0x18, arg2);
    const uint64_t callResult361 = NiStream_ResolveLinkID(arg2);
    const uint64_t value411 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (value411 == callResult361) {
        return callResult361;
    } else {
        if (!(callResult361 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult361)->value);
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0x28) = callResult361;
        if (value411 == 0) {
            return callResult361;
        } else {
            const uint32_t atomicValue681 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value411)->value));
            if (atomicValue681 != 0) {
                return callResult361;
            } else {
                const uint64_t value741 = *reinterpret_cast<const uint64_t*>(value411);
                const uint64_t callResult771 = reinterpret_cast<DispatchInterface_4d*>(value411)->Invoke();
                return callResult771;
            }
        }
    }
}
}   // namespace ns_NiQuaternionInterpolator_LoadBinary

// @f4 0x141c435c0
namespace ns_NiQuaternionInterpolator_LinkObject {
void NiKeyBasedInterpolator_LinkObject();

void NiQuaternionInterpolator_LinkObject(void)
{
    NiKeyBasedInterpolator_LinkObject();
    return;
}
}   // namespace ns_NiQuaternionInterpolator_LinkObject

// @f4 0x141c435d0
namespace ns_NiQuaternionInterpolator_RegisterStreamables {
class BinaryStream;
class QuaternionKeys {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual bool RegisterStreamables(BinaryStream* stream);
};

struct QuaternionInterpolator {
    char base[0x28];
    QuaternionKeys* keys;
};

extern bool NiKeyBasedInterpolator_RegisterStreamables(QuaternionInterpolator* interpolator, BinaryStream* stream);

bool NiQuaternionInterpolator_RegisterStreamables(QuaternionInterpolator* interpolator, BinaryStream* stream)
{
    if (!NiKeyBasedInterpolator_RegisterStreamables(interpolator, stream))
        return false;

    if (interpolator->keys)
        interpolator->keys->RegisterStreamables(stream);
    return true;
}
}   // namespace ns_NiQuaternionInterpolator_RegisterStreamables

// @f4 0x141c43620
namespace ns_NiQuaternionInterpolator_SaveBinary {
class BinaryStream {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void WriteInterpolatorData(const void* data);
};

struct QuaternionInterpolator {
    char base[0x18];
    float rotation[4];
    const void* keyframeData;
};

extern void NiKeyBasedInterpolator_SaveBinary(QuaternionInterpolator* interpolator, BinaryStream* stream);

extern void NiQuaternion_SaveBinary(float* rotation, BinaryStream* stream);

void NiQuaternionInterpolator_SaveBinary(QuaternionInterpolator* interpolator, BinaryStream* stream)
{
    NiKeyBasedInterpolator_SaveBinary(interpolator, stream);
    NiQuaternion_SaveBinary(interpolator->rotation, stream);
    stream->WriteInterpolatorData(interpolator->keyframeData);
}
}   // namespace ns_NiQuaternionInterpolator_SaveBinary

// @f4 0x141c43700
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

struct NiQuaternion
{
    float w, x, y, z;
};

extern const NiQuaternion NiInterpolator_INVALID_QUATERNION;

class NiRotData;

template <class T>
class NiPointer
{
public:
    NiPointer() {}
    NiPointer(T* ptr) : m_ptr(ptr) {}

private:
    T* m_ptr;
};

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

// @f4 0x141c437e0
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

// A reference-counted engine object with its count at +0x08.  src: reasoned name
struct RefObject
{
    virtual void Slot0();
    volatile long m_iRefCount;   // +0x08
};

// The quaternion interpolator: default quaternion, the interpolated object and
// a flag word.  src: RTTI
struct NiQuaternionInterpolator
{
    uint8_t    m_auGap00[0x18];
    uint32_t   m_uiQuatX;    // +0x18
    uint32_t   m_uiQuatY;    // +0x1c
    uint32_t   m_uiQuatZ;    // +0x20
    uint32_t   m_uiQuatW;    // +0x24
    RefObject* m_pObject;    // +0x28
    uint32_t   m_uiFlags30;  // +0x30
};

// Builds a quaternion interpolator around the given object.  src: reasoned name
NiQuaternionInterpolator* NiQuaternionInterpolator_ctor_NiRotData(NiQuaternionInterpolator* self, RefObject* pObject)
{
    NiKeyBasedInterpolator_ctor(self);
    *(void**)self = NiQuaternionInterpolator_vftable;

    self->m_uiQuatX = NiInterpolator_INVALID_QUATERNION;
    self->m_uiQuatY = NiInterpolator_INVALID_QUATERNION_m_fX;
    self->m_uiQuatZ = NiInterpolator_INVALID_QUATERNION_m_fY;
    self->m_uiQuatW = NiInterpolator_INVALID_QUATERNION_m_fZ;

    RefObject*& rObject = self->m_pObject;
    rObject = pObject;
    if (pObject != 0)
        _InterlockedIncrement(&pObject->m_iRefCount);

    self->m_uiFlags30 = 0;

    return self;
}
}   // namespace ns_NiQuaternionInterpolator_ctor_NiRotData

// @f4 0x141c43850
namespace ns_NiQuaternionInterpolator_ctor_NiQuaternion {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned __int64 u28;
	unsigned int u30;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
};

extern void* NiQuaternionInterpolator_vftable[];
void NiKeyBasedInterpolator_ctor();

Object* NiQuaternionInterpolator_ctor_NiQuaternion(Object* apThis, Arg1* apArg1)
{
	NiKeyBasedInterpolator_ctor();
	apThis->pVtable = NiQuaternionInterpolator_vftable;
	apThis->u18 = apArg1->u0;
	apThis->u1c = apArg1->u4;
	apThis->u20 = apArg1->u8;
	unsigned int v0 = apArg1->uc;
	apThis->u24 = v0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	return apThis;
}
}   // namespace ns_NiQuaternionInterpolator_ctor_NiQuaternion

// @f4 0x141c43a10
namespace ns_NiQuaternionInterpolator_IsQuaternionValueSupported {
class NiQuaternionInterpolator;

bool NiQuaternionInterpolator_IsQuaternionValueSupported(const NiQuaternionInterpolator*)
{
    return true;
}
}   // namespace ns_NiQuaternionInterpolator_IsQuaternionValueSupported

// @f4 0x141c43a20
namespace ns_NiQuaternionInterpolator_SetPoseValue {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_2a {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint32_t NiQuaternionInterpolator_SetPoseValue(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (!(value131 == 0)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x28) = 0;
        const uint32_t atomicValue331 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value131)->value));
        if (!(atomicValue331 != 0)) {
            const uint64_t value391 = *reinterpret_cast<const uint64_t*>(value131);
            reinterpret_cast<DispatchInterface_2a*>(value131)->Invoke();
        }
    }
    const uint32_t value451 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = value451;
    const uint32_t value501 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x1c) = value501;
    const uint32_t value561 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = value561;
    const uint32_t value621 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = value621;
    return value621;
}
}   // namespace ns_NiQuaternionInterpolator_SetPoseValue

// @f4 0x141c43a80
namespace ns_NiQuaternionInterpolator_GetKeyChannelCount {
class NiQuaternionInterpolator;

unsigned int NiQuaternionInterpolator_GetKeyChannelCount(const NiQuaternionInterpolator*)
{
    return 0x1u;
}
}   // namespace ns_NiQuaternionInterpolator_GetKeyChannelCount

// @f4 0x141c43a90
namespace ns_NiQuaternionInterpolator_GetKeyCount {
uint64_t NiQuaternionInterpolator_GetKeyCount(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (!(value1 != 0)) {
        return value1;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x10);
    return static_cast<uint64_t>(value2);
}
}   // namespace ns_NiQuaternionInterpolator_GetKeyCount

// @f4 0x141c43ab0
namespace ns_NiQuaternionInterpolator_GetKeyType {
uint64_t NiQuaternionInterpolator_GetKeyType(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (!(value1 != 0)) {
        return value1;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x20);
    return static_cast<uint64_t>(value2);
}
}   // namespace ns_NiQuaternionInterpolator_GetKeyType

// @f4 0x141c43ad0
namespace ns_NiQuaternionInterpolator_GetKeyContent {
class NiQuaternionInterpolator;

unsigned int NiQuaternionInterpolator_GetKeyContent(const NiQuaternionInterpolator*)
{
    return 2u;
}
}   // namespace ns_NiQuaternionInterpolator_GetKeyContent

// @f4 0x141c43ae0
namespace ns_NiQuaternionInterpolator_GetKeyArray {
uint64_t NiQuaternionInterpolator_GetKeyArray(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (!(value1 != 0)) {
        return value1;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x18);
    return value2;
}
}   // namespace ns_NiQuaternionInterpolator_GetKeyArray

// @f4 0x141c43b00
namespace ns_NiQuaternionInterpolator_GetKeyStride {
uint64_t NiQuaternionInterpolator_GetKeyStride(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (!(value1 != 0)) {
        return value1;
    }
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + 0x24);
    return static_cast<uint64_t>(static_cast<uint32_t>(value2));
}
}   // namespace ns_NiQuaternionInterpolator_GetKeyStride

// @f4 0x141c43cd0
namespace ns_NiQuaternionInterpolator_GuaranteeTimeRange {
struct Record
{
    unsigned __int64 field00, field08, field10, field18, field20;
    void* data;
};
extern void NiRotData_GuaranteeKeysAtStartAndEnd(void* data, float first, float second);

// src: reasoned - forwards two float values to the optional data object.
void UpdateOptionalData(Record* record, float first, float second)
{
    if (record->data)
        NiRotData_GuaranteeKeysAtStartAndEnd(record->data, first, second);
}
}   // namespace ns_NiQuaternionInterpolator_GuaranteeTimeRange

// @f4 0x141c43db0
namespace ns_CreateNS_NiQuaternionInterpolator_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiQuaternionInterpolator_CreateObject();

void CreateNS_NiQuaternionInterpolator_Create(void)
{
    NiQuaternionInterpolator_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiQuaternionInterpolator_Create

// @f4 0x141c43e00
namespace ns_NiQuaternionInterpolator_dtor {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct Object
{
	char pad00[0x28];
	NiRefObject* p28;
};
void NiKeyBasedInterpolator_dtor(Object* apThis);

void NiQuaternionInterpolator_dtor(Object* apThis)
{
	if (NiRefObject* p28 = apThis->p28)
	{
		if (_InterlockedDecrement(&p28->m_uiRefCount) == 0)
			p28->DeleteThis();
	}
	NiKeyBasedInterpolator_dtor(apThis);
}
}   // namespace ns_NiQuaternionInterpolator_dtor

// @f4 0x141c43e30
namespace ns_NiPointer_NiRotData_operator_assign_NiQuaternionInterpolator {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_NiRotData_operator_assign_NiQuaternionInterpolator(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace ns_NiPointer_NiRotData_operator_assign_NiQuaternionInterpolator

// @f4 0x141c43e70
namespace ns_NiPointer_NiRotData_operator_assign_NiQuaternionInterpolator_2 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_NiRotData_operator_assign_NiQuaternionInterpolator_2(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_NiRotData_operator_assign_NiQuaternionInterpolator_2

// @f4 0x141c43ed0
namespace ns_NiQuaternionInterpolator_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class NiKeyBasedInterpolator;

void NiKeyBasedInterpolator_dtor(NiKeyBasedInterpolator* object);  // NiKeyBasedInterpolator's destructor

// src: modding community (NiRefObject: reference count at +8, DeleteThis is vtable slot 1)
class NiQuaternionInterpolatorMemberRef {
public:
    virtual ~NiQuaternionInterpolatorMemberRef();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: RTTI (.?AVNiQuaternionInterpolator@@); the reference it holds at +0x28
struct NiQuaternionInterpolatorDtorView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    NiQuaternionInterpolatorMemberRef* member;  // 28
};

// src: RTTI (slot 0 of NiQuaternionInterpolator's vtable: its scalar deleting destructor, written out). Releases the reference at
// +0x28 (an NiPointer), runs NiKeyBasedInterpolator's destructor, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiQuaternionInterpolatorDtorView* object, unsigned int flags)
{
    NiQuaternionInterpolatorMemberRef* member = object->member;
    if (member && _InterlockedDecrement(&member->refCount) == 0) {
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

// @f4 0x141c43fb0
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

// @f4 0x141c43fc0
namespace ns_NiPointer_NiRotData_Release {
// NiPointer_NiRotData_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object {
    uint64_t unk00;  // 00

    void NiPointer_NiRotData_Release(Inner* a_object);
};

void Object::NiPointer_NiRotData_Release(Inner* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace ns_NiPointer_NiRotData_Release

// @f4 0x141c43fe0
namespace ns_NiQuaternionInterpolator_SetQuaternionData {
struct RefObject {
    void* vtable;
    long refCount;
};

struct RefHolder {
    uint8_t unk00[0x28];
    RefObject* object;
};

void NiQuaternionInterpolator_SetQuaternionData(RefHolder* holder, RefObject* incoming)
{
    RefObject* previous = holder->object;
    if (previous != incoming) {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);

        holder->object = incoming;

        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0) {
            void* vtable = previous->vtable;
            ((void(__fastcall*)(RefObject*))((*(void***)((char*)vtable + 8))))(previous);
        }
    }
}
}   // namespace ns_NiQuaternionInterpolator_SetQuaternionData

// @f4 0x141c44010
namespace ns_NiQuaternionInterpolator_Update {
void NiInterpolator_Update();

void NiQuaternionInterpolator_Update(void)
{
    NiInterpolator_Update();
    return;
}
}   // namespace ns_NiQuaternionInterpolator_Update

// @f4 0x141c44020
namespace ns_NiQuaternionInterpolator_Update_NiColorA {
void NiInterpolator_Update_NiColorA();

void NiQuaternionInterpolator_Update_NiColorA(void)
{
    NiInterpolator_Update_NiColorA();
    return;
}
}   // namespace ns_NiQuaternionInterpolator_Update_NiColorA

// @f4 0x141c44030
namespace ns_NiQuaternionInterpolator_Update_NiPoint3 {
// src: PC_PDB_2019 0x141c44030
class NiObjectNET;

class NiInterpolator
{
public:
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, bool& bValue);
};

// The base Update overloads share one implementation.
extern bool NiInterpolator_Update_NiPoint3(NiInterpolator* interpolator, float fTime, NiObjectNET* pkInterpTarget, bool& bValue);

class NiKeyBasedInterpolator : public NiInterpolator
{
};

class NiQuaternionInterpolator : public NiKeyBasedInterpolator
{
public:
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, bool& bValue) override;
};

// src: PC_PDB_2019 0x141c44030
bool NiQuaternionInterpolator::Update(float fTime, NiObjectNET* pkInterpTarget, bool& bValue)
{
    return NiInterpolator_Update_NiPoint3(this, fTime, pkInterpTarget, bValue);
}
}   // namespace ns_NiQuaternionInterpolator_Update_NiPoint3

// @f4 0x141c44040
namespace ns_NiQuaternionInterpolator_Update_NiQuatTransform {
void NiInterpolator_Update_NiQuatTransform();

void NiQuaternionInterpolator_Update_NiQuatTransform(void)
{
    NiInterpolator_Update_NiQuatTransform();
    return;
}
}   // namespace ns_NiQuaternionInterpolator_Update_NiQuatTransform

// @f4 0x141c44050
namespace ns_NiQuaternionInterpolator_Update_bool {
void NiInterpolator_Update_bool();

void NiQuaternionInterpolator_Update_bool(void)
{
    NiInterpolator_Update_bool();
    return;
}
}   // namespace ns_NiQuaternionInterpolator_Update_bool

// @f4 0x142af1b60
namespace ns_init_NiQuaternionInterpolator_ms_RTTI {
extern unsigned char NiQuaternionInterpolator_ms_RTTI[];  // NiKeyBasedInterpolator::ms_RTTI
extern const char str_NiQuaternionInterpolator[];     // "NiQuaternionInterpolator"
extern unsigned char NiKeyBasedInterpolator_ms_RTTI[];  // NiQuaternionInterpolator::ms_RTTI

void *NiRTTI_ctor(void *thisPtr, const char *name, void *parentRTTI);

void *init_NiQuaternionInterpolator_ms_RTTI(void)
{
    return NiRTTI_ctor(NiQuaternionInterpolator_ms_RTTI, str_NiQuaternionInterpolator, NiKeyBasedInterpolator_ms_RTTI);
}
}   // namespace ns_init_NiQuaternionInterpolator_ms_RTTI
