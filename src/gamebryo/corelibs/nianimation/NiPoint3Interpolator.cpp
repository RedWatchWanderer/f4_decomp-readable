// Functions of gamebryo/corelibs/nianimation/NiPoint3Interpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <intrin.h>
#include <stdint.h>
#include "NiRefObject.h"
#include "MemoryManager.h"

// @f4 0x141c42a00
namespace ns_NiPoint3Interpolator_CopyMembers {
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

class NiPoint3Interpolator;
struct NiPosData;

class NiKeyBasedInterpolator
{
public:
    void CopyMembers(NiKeyBasedInterpolator*, NiCloningProcess&);

    uint8_t unknown000[0x18];
};

class NiPoint3Interpolator : public NiKeyBasedInterpolator
{
public:
    void CopyMembers(NiPoint3Interpolator*, NiCloningProcess&);

    uint32_t unknown018;
    uint32_t unknown01c;
    uint32_t unknown020;
    uint8_t unknown024[0x4];
    NiPointer<NiPosData> m_spPoint3Data;
    uint32_t m_uiLastIdx;
};

struct NiPosData : NiRefObject
{
};

// src: PC_PDB_2019 0x141c42a00 (function name)
// src: PDB 1.10.155 (parameter names, class names, member names, member types, base classes)
void NiPoint3Interpolator::CopyMembers(NiPoint3Interpolator* dest, NiCloningProcess& cloning)
{
    // 0x141c2c970 is NiKeyBasedInterpolator::CopyMembers (PDB 1.10.155); the shared map names this address NiKeyBasedInterpolator::LinkObject
    NiKeyBasedInterpolator::CopyMembers(dest, cloning);
    dest->unknown018 = this->unknown018;
    dest->unknown01c = this->unknown01c;
    dest->unknown020 = this->unknown020;
    dest->m_spPoint3Data = this->m_spPoint3Data;
    dest->m_uiLastIdx = this->m_uiLastIdx;
}
}   // namespace ns_NiPoint3Interpolator_CopyMembers

// @f4 0x141c42a70
namespace ns_NiPoint3Interpolator_LoadBinary {
uint64_t NiKeyBasedInterpolator_LoadBinary();
uint64_t NiPoint3_LoadBinary_NiStream(uint64_t, uint64_t);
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

uint64_t NiPoint3Interpolator_LoadBinary(uint64_t arg1, uint64_t arg2)
{
    NiKeyBasedInterpolator_LoadBinary();
    NiPoint3_LoadBinary_NiStream(arg1 + 0x18, arg2);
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
}   // namespace ns_NiPoint3Interpolator_LoadBinary

// @f4 0x141c42ae0
namespace ns_NiPoint3Interpolator_LinkObject {
void NiKeyBasedInterpolator_LinkObject();

void NiPoint3Interpolator_LinkObject(void)
{
    NiKeyBasedInterpolator_LinkObject();
    return;
}
}   // namespace ns_NiPoint3Interpolator_LinkObject

// @f4 0x141c42af0
namespace ns_NiPoint3Interpolator_RegisterStreamables {
struct Object;
class Type1_28;

struct Object
{
	char pad00[0x28];
	Type1_28* p28;
};

class Type1_28
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29(unsigned __int64);
};

unsigned char NiKeyBasedInterpolator_RegisterStreamables();

unsigned char NiPoint3Interpolator_RegisterStreamables(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned char r0 = NiKeyBasedInterpolator_RegisterStreamables();
	if (!(unsigned char)r0)
	{
	return (unsigned char)r0;
	}
	Type1_28* v0 = apThis->p28;
	if (v0)
	{
	v0->V29(auiArg1);
	}
	return 1;
}
}   // namespace ns_NiPoint3Interpolator_RegisterStreamables

// @f4 0x141c42b40
namespace ns_NiPoint3Interpolator_SaveBinary {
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

struct NiPoint3Interpolator {
    char unknown0[0x18];
    float value[3];
    char unknown1[4];
    const void* keyframeData;

    void SaveBinary(BinaryStream* stream);
};

void NiKeyBasedInterpolator_SaveBinary(NiPoint3Interpolator* interpolator, BinaryStream* stream);
void NiPoint3_SaveBinary_NiStream(float* value, BinaryStream* stream);

void NiPoint3Interpolator::SaveBinary(BinaryStream* stream)
{
    NiKeyBasedInterpolator_SaveBinary(this, stream);
    NiPoint3_SaveBinary_NiStream(value, stream);
    stream->WriteInterpolatorData(keyframeData);
}
}   // namespace ns_NiPoint3Interpolator_SaveBinary

// @f4 0x141c42c10
namespace ns_NiPoint3Interpolator_CreateObject {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern float NiInterpolator_INVALID_POINT3;
extern float NiInterpolator_INVALID_POINT3_y;
extern float NiInterpolator_INVALID_POINT3_z;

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
    kPoint3Interpolator = 0x74
};

extern __declspec(thread) MEM_CONTEXT etMemContextS_2;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS_2)
    {
        etMemContextS_2 = context;
    }

    ~AutoMemContext()
    {
        etMemContextS_2 = previousContext;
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

struct NiPoint3
{
    NiPoint3() {}
    NiPoint3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}

    float x, y, z;
};

class NiPosData;

template <class T>
class NiPointer
{
public:
    NiPointer() {}
    NiPointer(T* ptr) : m_ptr(ptr) {}

private:
    T* m_ptr;
};

class NiPoint3Interpolator : public NiKeyBasedInterpolator
{
public:
    static NiObject* CreateObject();

private:
    NiPoint3Interpolator() : NiKeyBasedInterpolator()
    {
        m_kPoint3Value.x = NiInterpolator_INVALID_POINT3;
        m_kPoint3Value.y = NiInterpolator_INVALID_POINT3_y;
        m_kPoint3Value.z = NiInterpolator_INVALID_POINT3_z;
        m_spPoint3Data = nullptr;
        (&m_uiLastIdx)[0] = 0;
    }

    NiPoint3 m_kPoint3Value;
    NiPointer<NiPosData> m_spPoint3Data;
    unsigned int m_uiLastIdx;
};

static_assert(sizeof(NiPoint3Interpolator) == 56, "layout");

// src: PC_PDB_2019 0x141c42c10
NiObject* NiPoint3Interpolator::CreateObject()
{
    AutoMemContext context(kPoint3Interpolator);
    return new NiPoint3Interpolator;
}
}   // namespace ns_NiPoint3Interpolator_CreateObject

// @f4 0x141c42cf0
namespace ns_NiPoint3Interpolator_ctor_NiPosData {
uint64_t NiKeyBasedInterpolator_ctor();
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

extern unsigned char NiPoint3Interpolator_vftable[];
extern float NiInterpolator_INVALID_POINT3;
extern float NiInterpolator_INVALID_POINT3_y;
extern float NiInterpolator_INVALID_POINT3_z;

uint64_t NiPoint3Interpolator_ctor_NiPosData(uint64_t arg1, uint64_t arg2)
{
    NiKeyBasedInterpolator_ctor();
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(NiPoint3Interpolator_vftable);
    const float value3 = NiInterpolator_INVALID_POINT3;
    *reinterpret_cast<float*>(arg1 + 0x18) = value3;
    const float value5 = NiInterpolator_INVALID_POINT3_y;
    *reinterpret_cast<float*>(arg1 + 0x1c) = value5;
    const float value7 = NiInterpolator_INVALID_POINT3_z;
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = arg2;
    *reinterpret_cast<float*>(arg1 + 0x20) = value7;
    if (arg2 == 0) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x30) = 0;
        return arg1;
    }
    _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(arg2)->value);
    *reinterpret_cast<uint32_t*>(arg1 + 0x30) = 0;
    return arg1;
}
}   // namespace ns_NiPoint3Interpolator_ctor_NiPosData

// @f4 0x141c42d60
namespace ns_NiPoint3Interpolator_ctor_NiPoint3 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	char pad24[0x4];
	unsigned __int64 u28;
	unsigned int u30;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

extern void* NiPoint3Interpolator_vftable[];
void NiKeyBasedInterpolator_ctor();

Object* NiPoint3Interpolator_ctor_NiPoint3(Object* apThis, Arg1* apArg1)
{
	NiKeyBasedInterpolator_ctor();
	apThis->pVtable = NiPoint3Interpolator_vftable;
	apThis->u18 = apArg1->u0;
	apThis->u1c = apArg1->u4;
	unsigned int v0 = apArg1->u8;
	apThis->u20 = v0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	return apThis;
}
}   // namespace ns_NiPoint3Interpolator_ctor_NiPoint3

// @f4 0x141c42ed0
namespace ns_NiPoint3Interpolator_IsPoint3ValueSupported {
class NiPoint3Interpolator;

bool NiPoint3Interpolator_IsPoint3ValueSupported(const NiPoint3Interpolator*)
{
    return true;
}
}   // namespace ns_NiPoint3Interpolator_IsPoint3ValueSupported

// @f4 0x141c42ee0
namespace ns_NiPoint3Interpolator_SetPoseValue {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_2a {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint32_t NiPoint3Interpolator_SetPoseValue(uint64_t arg1, uint64_t arg2)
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
    return value561;
}
}   // namespace ns_NiPoint3Interpolator_SetPoseValue

// @f4 0x141c42f30
namespace ns_NiPoint3Interpolator_GetKeyChannelCount {
class NiPoint3Interpolator;

unsigned int NiPoint3Interpolator_GetKeyChannelCount(const NiPoint3Interpolator*)
{
    return 1u;
}
}   // namespace ns_NiPoint3Interpolator_GetKeyChannelCount

// @f4 0x141c42f40
namespace ns_NiPoint3Interpolator_GetKeyCount {
struct Inner28 { uint64_t pad[2]; uint32_t v; };
struct Outer28 { uint64_t pad[5]; Inner28* inner; };
uint32_t NiPoint3Interpolator_GetKeyCount(const Outer28* o) { Inner28* p = o->inner; if (!p) return 0; return p->v; }
}   // namespace ns_NiPoint3Interpolator_GetKeyCount

// @f4 0x141c42f60
namespace ns_NiPoint3Interpolator_GetKeyType {
struct LinkedData
{
	unsigned long long m_unk00;
	unsigned long long m_unk08;
	unsigned long long m_unk10;
	unsigned long long m_unk18;
	unsigned int m_value;
};

struct DataOwner
{
	unsigned long long m_unk00;
	unsigned long long m_unk08;
	unsigned long long m_unk10;
	unsigned long long m_unk18;
	unsigned long long m_unk20;
	LinkedData* m_data;

	unsigned int NiPoint3Interpolator_GetKeyType();
};

unsigned int DataOwner::NiPoint3Interpolator_GetKeyType()
{
	if (!m_data)
		return 0;
	return m_data->m_value;
}
}   // namespace ns_NiPoint3Interpolator_GetKeyType

// @f4 0x141c42f80
namespace ns_NiPoint3Interpolator_GetKeyContent {
class NiPoint3Interpolator;

unsigned int NiPoint3Interpolator_GetKeyContent(const NiPoint3Interpolator*)
{
    return 1u;
}
}   // namespace ns_NiPoint3Interpolator_GetKeyContent

// @f4 0x141c42f90
namespace ns_NiPoint3Interpolator_GetKeyArray {
struct Inner28b { uint64_t pad[3]; void* v; };
struct Outer28b { uint64_t pad[5]; Inner28b* inner; };
void* NiPoint3Interpolator_GetKeyArray(const Outer28b* o) { Inner28b* p = o->inner; if (!p) return 0; return p->v; }
}   // namespace ns_NiPoint3Interpolator_GetKeyArray

// @f4 0x141c42fb0
namespace ns_NiPoint3Interpolator_GetKeyStride {
// Flag record owned by the interpolator; the flag of interest sits at 0x24.
struct NiInterpFlagRecord {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    bool value; // 0x24
};

// NiPoint3Interpolator -- src: RTTI, virtual function slot 65.
struct NiPoint3Interpolator {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    NiInterpFlagRecord* flags; // 0x28

    bool GetPoint3Valid() const;
};

bool NiPoint3Interpolator::GetPoint3Valid() const {
    if (flags == nullptr)
        return false;
    return flags->value;
}
}   // namespace ns_NiPoint3Interpolator_GetKeyStride

// @f4 0x141c43150
namespace ns_NiPoint3Interpolator_GuaranteeTimeRange {
struct Record
{
    unsigned __int64 field00, field08, field10, field18, field20;
    void* data;
};
extern void NiPosData_GuaranteeKeysAtStartAndEnd(void* data, float first, float second);

// src: reasoned - forwards two float values to the optional data object.
void UpdateOptionalData(Record* record, float first, float second)
{
    if (record->data)
        NiPosData_GuaranteeKeysAtStartAndEnd(record->data, first, second);
}
}   // namespace ns_NiPoint3Interpolator_GuaranteeTimeRange

// @f4 0x141c43230
namespace ns_CreateNS_NiPoint3Interpolator_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPoint3Interpolator_CreateObject();

void CreateNS_NiPoint3Interpolator_Create(void)
{
    NiPoint3Interpolator_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiPoint3Interpolator_Create

// @f4 0x141c43240
namespace ns_NiPoint3Interpolator_dtor {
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

void NiPoint3Interpolator_dtor(Object* apThis)
{
	if (NiRefObject* p28 = apThis->p28)
	{
		if (_InterlockedDecrement(&p28->m_uiRefCount) == 0)
			p28->DeleteThis();
	}
	NiKeyBasedInterpolator_dtor(apThis);
}
}   // namespace ns_NiPoint3Interpolator_dtor

// @f4 0x141c43270
namespace ns_NiPoint3Interpolator_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class NiKeyBasedInterpolator;

void NiKeyBasedInterpolator_dtor(NiKeyBasedInterpolator* object);  // NiKeyBasedInterpolator's destructor

// src: modding community (NiRefObject: reference count at +8, DeleteThis is vtable slot 1)
class NiPoint3InterpolatorMemberRef {
public:
    virtual ~NiPoint3InterpolatorMemberRef();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: RTTI (.?AVNiPoint3Interpolator@@); the reference it holds at +0x28
struct NiPoint3InterpolatorDtorView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    NiPoint3InterpolatorMemberRef* member;  // 28
};

// src: RTTI (slot 0 of NiPoint3Interpolator's vtable: its scalar deleting destructor, written out). Releases the reference at
// +0x28 (an NiPointer), runs NiKeyBasedInterpolator's destructor, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiPoint3InterpolatorDtorView* object, unsigned int flags)
{
    NiPoint3InterpolatorMemberRef* member = object->member;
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
}   // namespace ns_NiPoint3Interpolator_scalar_deleting_dtor

// @f4 0x141c43310
namespace ns_NiPoint3Interpolator_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiPoint3Interpolator_ms_RTTI;

class NiPoint3Interpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPoint3Interpolator::GetRTTI() const
{
    return &NiPoint3Interpolator_ms_RTTI;
}
}   // namespace ns_NiPoint3Interpolator_GetRTTI

// @f4 0x141c43320
namespace ns_NiPoint3Interpolator_SetPoint3Data {
struct RefObject {
    void* vtable;
    long refCount;
};

struct RefHolder {
    uint8_t unk00[0x28];
    RefObject* object;
};

void NiPoint3Interpolator_SetPoint3Data(RefHolder* holder, RefObject* incoming)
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
}   // namespace ns_NiPoint3Interpolator_SetPoint3Data

// @f4 0x141c43350
namespace ns_NiPoint3Interpolator_Update_float_NiObjectNET_float {
void NiInterpolator_Update_float_NiObjectNET_float();

void NiPoint3Interpolator_Update_float_NiObjectNET_float(void)
{
    NiInterpolator_Update_float_NiObjectNET_float();
    return;
}
}   // namespace ns_NiPoint3Interpolator_Update_float_NiObjectNET_float

// @f4 0x141c43360
namespace ns_NiPoint3Interpolator_Update_float_NiObjectNET_NiColorA {
void NiInterpolator_Update_float_NiObjectNET_NiColorA();

void NiPoint3Interpolator_Update_float_NiObjectNET_NiColorA(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiColorA();
    return;
}
}   // namespace ns_NiPoint3Interpolator_Update_float_NiObjectNET_NiColorA

// @f4 0x141c43370
namespace ns_NiPoint3Interpolator_Update_float_NiObjectNET_NiQuatTransform {
void NiInterpolator_Update_float_NiObjectNET_NiQuatTransform();

void NiPoint3Interpolator_Update_float_NiObjectNET_NiQuatTransform(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiQuatTransform();
    return;
}
}   // namespace ns_NiPoint3Interpolator_Update_float_NiObjectNET_NiQuatTransform

// @f4 0x141c43380
namespace ns_NiPoint3Interpolator_Update_float_NiObjectNET_NiQuaternion {
void NiInterpolator_Update_float_NiObjectNET_NiQuaternion();

void NiPoint3Interpolator_Update_float_NiObjectNET_NiQuaternion(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiQuaternion();
    return;
}
}   // namespace ns_NiPoint3Interpolator_Update_float_NiObjectNET_NiQuaternion

// @f4 0x141c43390
namespace ns_NiPoint3Interpolator_Update_float_NiObjectNET_bool {
void NiInterpolator_Update_float_NiObjectNET_bool();

void NiPoint3Interpolator_Update_float_NiObjectNET_bool(void)
{
    NiInterpolator_Update_float_NiObjectNET_bool();
    return;
}
}   // namespace ns_NiPoint3Interpolator_Update_float_NiObjectNET_bool

// @f4 0x142af1b40
namespace ns_init_NiPoint3Interpolator_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPoint3Interpolator_ms_RTTI;
extern TypeInfo NiKeyBasedInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPoint3Interpolator type by name.  src: STRING "NiPoint3Interpolator"
void init_NiPoint3Interpolator_ms_RTTI()
{
    NiRTTI_ctor(&NiPoint3Interpolator_ms_RTTI, "NiPoint3Interpolator", &NiKeyBasedInterpolator_ms_RTTI);
}
}   // namespace ns_init_NiPoint3Interpolator_ms_RTTI
