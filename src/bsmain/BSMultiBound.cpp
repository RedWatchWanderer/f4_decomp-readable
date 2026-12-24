// Functions of bsmain/BSMultiBound in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141caa600
namespace ns_BSMultiBound_CopyMembers {
uint64_t NiObject_CopyMembers();
class DispatchInterface_27 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_51 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t BSMultiBound_CopyMembers(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    NiObject_CopyMembers();
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    const uint64_t callResult391 = reinterpret_cast<DispatchInterface_27*>(value291)->Invoke(arg3);
    const uint64_t value451 = *reinterpret_cast<const uint64_t*>(arg2 + 0x18);
    if (!(value451 == callResult391)) {
        if (!(callResult391 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult391)->value);
        }
        *reinterpret_cast<uint64_t*>(arg2 + 0x18) = callResult391;
        if (!(value451 == 0)) {
            const uint32_t atomicValue721 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value451)->value));
            if (!(atomicValue721 != 0)) {
                const uint64_t value781 = *reinterpret_cast<const uint64_t*>(value451);
                const uint64_t callResult811 = reinterpret_cast<DispatchInterface_51*>(value451)->Invoke();
                return callResult811;
            } else {
                return callResult391;
            }
        } else {
            return callResult391;
        }
    } else {
        return callResult391;
    }
}
}   // namespace ns_BSMultiBound_CopyMembers

// @f4 0x141caa670
namespace ns_BSMultiBound_LoadBinary {
void NiObject_LoadBinary(void*, void*);
void NiStream_ReadLinkID(void*);

void BSMultiBound_LoadBinary(void* apArg1, void* apArg2)
{
    NiObject_LoadBinary(apArg1, apArg2);
    NiStream_ReadLinkID(apArg2);
}
}   // namespace ns_BSMultiBound_LoadBinary

// @f4 0x141caa6a0
namespace ns_BSMultiBound_LinkObject {
// src: RTTI (NiRefObject); layout src: modding community.
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0)
            DeleteThis();
    }

    volatile long refCount; // 0x08
};

// src: modding community (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* other)
    {
        if (object != other)
        {
            T* previous = object;
            if (other)
                other->IncRefCount();
            object = other;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    T* object;
};

class NiStream;
class BSMultiBoundShape;

// src: RTTI
class BSMultiBound : public NiRefObject
{
public:
    void LinkObject(NiStream& stream);

    uint32_t                     unk10;
    NiPointer<BSMultiBoundShape> shape; // 0x18
};

// src: RTTI
class BSMultiBoundShape : public NiRefObject
{
};

void               NiObject_LinkObject(BSMultiBound* object, NiStream& stream); // the base class LinkObject
BSMultiBoundShape* NiStream_GetObjectFromLinkID(NiStream& stream);                       // next linked object from the stream

// Resolves the shape reference after loading.
// src: RTTI (BSMultiBound, virtual slot 28) + modding community (slot 28 of NiObject is LinkObject)
void BSMultiBound::LinkObject(NiStream& stream)
{
    NiObject_LinkObject(this, stream);
    shape = NiStream_GetObjectFromLinkID(stream);
}
}   // namespace ns_BSMultiBound_LinkObject

// @f4 0x141caa700
namespace ns_BSMultiBound_RegisterStreamables {
extern "C" bool NiObject_RegisterStreamables(void* self, void* arg);

extern "C" bool BSMultiBound_RegisterStreamables(void* self, void* arg)
{
    if (!NiObject_RegisterStreamables(self, arg)) {
        return false;
    }
    void* obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x18);
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void (*VFunc)(void*, void*);
    VFunc func = reinterpret_cast<VFunc>(vtable[0xE8 / 8]);
    func(obj, arg);
    return true;
}
}   // namespace ns_BSMultiBound_RegisterStreamables

// @f4 0x141caa750
namespace ns_BSMultiBound_SaveBinary {
class Arg1;
struct Object;

class Arg1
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
	virtual void V11(unsigned __int64);
};

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
};

void NiObject_SaveBinary();

void BSMultiBound_SaveBinary(Object* apThis, Arg1* apArg1)
{
	NiObject_SaveBinary();
	apArg1->V11(apThis->u18);
}
}   // namespace ns_BSMultiBound_SaveBinary

// @f4 0x141caa790
namespace ns_BSMultiBound_IsEqual {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
	char pad14[0x4];
	unsigned __int64 u18;
};

struct Object
{
	char pad00[0x10];
	unsigned int u10;
	char pad14[0x4];
	unsigned __int64 u18;
};

void NiObject_IsEqual();

unsigned char BSMultiBound_IsEqual(Object* apThis, Arg1* apArg1)
{
	NiObject_IsEqual();
	if (apThis->u18 == apArg1->u18)
	{
	unsigned int v0 = apArg1->u10;
	if (apThis->u10 == v0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_BSMultiBound_IsEqual

// @f4 0x141caa870
namespace ns_BSMultiBound_ctor {
extern void* BSMultiBound_vftable[]; // ??_7BSMultiBound@@6B@

void NiObject_ctor(void* object); // base constructor

// A reference-counted object (count at 8; slot 1 destroys it).
struct RefCounted
{
    virtual void unk00();
    virtual void DeleteThis(); // slot 1

    volatile long refCount; // 0x08
};

// src: Bethesda's NiPointer
struct Pointer
{
    void Reset()
    {
        RefCounted* old = ptr;
        if (old)
        {
            ptr = NULL;
            if (_InterlockedDecrement(&old->refCount) == 0)
            {
                old->DeleteThis();
            }
        }
    }

    RefCounted* volatile ptr;
};

// src: RTTI
struct BSMultiBound
{
    BSMultiBound* BSMultiBound_ctor(); // constructor

    void**            vtable; // 0x00
    uint8_t           unk08[8];
    uint32_t          unk10;  // 0x10
    uint8_t           unk14[4];
    Pointer data;   // 0x18
};

BSMultiBound* BSMultiBound::BSMultiBound_ctor()
{
    NiObject_ctor(this);
    vtable = BSMultiBound_vftable;
    data.ptr = NULL;
    unk10 = 0;
    data.Reset();
    return this;
}
}   // namespace ns_BSMultiBound_ctor

// @f4 0x141caa8c0
namespace ns_BSMultiBound_dtor {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_46 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern unsigned char BSMultiBound_vftable[];
extern unsigned char NiRefObject_vftable[];
extern volatile long NiRefObject_ms_uiObjects;

uint64_t BSMultiBound_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(BSMultiBound_vftable);
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    if (!(value231 == 0)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x18) = 0;
        const uint32_t atomicValue401 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value231)->value));
        if (!(atomicValue401 != 0)) {
            const uint64_t value461 = *reinterpret_cast<const uint64_t*>(value231);
            reinterpret_cast<DispatchInterface_31*>(value231)->Invoke();
        }
    }
    const uint64_t value521 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    if (!(value521 == 0)) {
        const uint32_t atomicValue611 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value521)->value));
        if (!(atomicValue611 != 0)) {
            const uint64_t value671 = *reinterpret_cast<const uint64_t*>(value521);
            reinterpret_cast<DispatchInterface_46*>(value521)->Invoke();
        }
    }
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(NiRefObject_vftable);
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    return reinterpret_cast<uintptr_t>(NiRefObject_vftable);
}
}   // namespace ns_BSMultiBound_dtor

// @f4 0x141caa930
namespace ns_BSMultiBound_GetPointWithin {
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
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
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual bool Slot47();
};

struct Object {
    char unk00[0x18];
    Target* target;  // 18
};

// src: reasoned; slot 47 of the target, or false without one. Name unknown.
bool BSMultiBound_GetPointWithin(const Object* object)
{
    Target* target = object->target;
    if (target) {
        return target->Slot47();
    }
    return false;
}
}   // namespace ns_BSMultiBound_GetPointWithin

// @f4 0x141caa950
namespace ns_CreateNS_BSMultiBound_Create {
void BSMultiBound_CreateObject();

void CreateNS_BSMultiBound_Create(void)
{
    BSMultiBound_CreateObject();
    return;
}
}   // namespace ns_CreateNS_BSMultiBound_Create

// @f4 0x141caa960
namespace ns_NiPointer_BSMultiBoundShape_ctor {
struct Pointer {
    void* ptr;
};

Pointer* NiPointer_BSMultiBoundShape_ctor(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_NiPointer_BSMultiBoundShape_ctor

// @f4 0x141caa970
namespace ns_NiPointer_BSMultiBoundShape_dtor {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void NiPointer_BSMultiBoundShape_dtor(RefCounted** apObject)
{
	RefCounted* pObject = *apObject;
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
}
}   // namespace ns_NiPointer_BSMultiBoundShape_dtor

// @f4 0x141caa990
namespace ns_NiPointer_BSMultiBoundShape_operator_eq {
class NiObject {
public:
    bool NiPointer_BSMultiBoundShape_operator_eq(const NiObject* other);

    void* vtable;
};

bool NiObject::NiPointer_BSMultiBoundShape_operator_eq(const NiObject* other)
{
    return vtable == other->vtable;
}
}   // namespace ns_NiPointer_BSMultiBoundShape_operator_eq

// @f4 0x141caa9a0
namespace ns_BSMultiBound_scalar_deleting_dtor {
struct MemoryManager;
struct Object;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSMultiBound_dtor(Object* object);

Object* BSMultiBound_scalar_deleting_dtor(Object* object, uint32_t flags)
{
    BSMultiBound_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSMultiBound_scalar_deleting_dtor

// @f4 0x141caaa00
namespace ns_BSMultiBound_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSMultiBound_ms_RTTI;

class BSMultiBound {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSMultiBound::GetRTTI() const
{
    return &BSMultiBound_ms_RTTI;
}
}   // namespace ns_BSMultiBound_GetRTTI

// @f4 0x141caaa10
namespace ns_BSMultiBound_QBoundFrameCount {
struct Object
{
    uint8_t unk00[0x10];
    uint32_t value; // 0x10
};

// Returns the 32-bit field at offset 0x10.
uint32_t BSMultiBound_QBoundFrameCount(const Object* object)
{
    return object->value;
}
}   // namespace ns_BSMultiBound_QBoundFrameCount

// @f4 0x142af45e0
namespace ns_init_BSMultiBound_ms_RTTI {
extern unsigned char NiObject_ms_RTTI;
extern unsigned char BSMultiBound_ms_RTTI;
extern void NiRTTI_ctor(void* registration, const char* name, void* type);
// src: executable string BSMultiBound identifies the registered type.
void RegisterBSMultiBoundType()
{
    NiRTTI_ctor(&BSMultiBound_ms_RTTI, "BSMultiBound", &NiObject_ms_RTTI);
}
}   // namespace ns_init_BSMultiBound_ms_RTTI
