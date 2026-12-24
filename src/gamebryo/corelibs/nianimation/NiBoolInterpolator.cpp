// Functions of gamebryo/corelibs/nianimation/NiBoolInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "NiRefObject.h"
#include <atomic>
#include <stddef.h>
#include <new>

// @f4 0x141c33e70
namespace ns_NiBoolInterpolator_CopyMembers {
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

class NiBoolInterpolator;
struct NiBoolData;

class NiKeyBasedInterpolator
{
public:
    void CopyMembers(NiKeyBasedInterpolator*, NiCloningProcess&);

    uint8_t unknown000[0x18];
};

class NiBoolInterpolator : public NiKeyBasedInterpolator
{
public:
    void CopyMembers(NiBoolInterpolator*, NiCloningProcess&);

    uint8_t m_bBoolValue;
    uint8_t unknown019[0x7];
    NiPointer<NiBoolData> m_spBoolData;
    uint32_t m_uiLastIdx;
};

struct NiBoolData : NiRefObject
{
};

// src: PC_PDB_2019 0x141c33e70 (function name)
// src: PDB 1.10.155 (parameter names, class names, member names, member types, base classes)
void NiBoolInterpolator::CopyMembers(NiBoolInterpolator* dest, NiCloningProcess& cloning)
{
    // 0x141c2c970 is NiKeyBasedInterpolator::CopyMembers (PDB 1.10.155); the shared map names this address NiKeyBasedInterpolator::LinkObject
    NiKeyBasedInterpolator::CopyMembers(dest, cloning);
    dest->m_bBoolValue = this->m_bBoolValue;
    dest->m_spBoolData = this->m_spBoolData;
    dest->m_uiLastIdx = this->m_uiLastIdx;
}
}   // namespace ns_NiBoolInterpolator_CopyMembers

// @f4 0x141c33ed0
namespace ns_NiBoolInterpolator_LoadBinary {
uint64_t NiKeyBasedInterpolator_LoadBinary();
class DispatchInterface_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
uint64_t NiStream_ResolveLinkID(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_64 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t NiBoolInterpolator_LoadBinary(uint64_t arg1, uint64_t arg2)
{
    NiKeyBasedInterpolator_LoadBinary();
    const uint64_t value261 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult491 = reinterpret_cast<DispatchInterface_31*>(value261)->Invoke(arg1 + 0x18, 1);
    *reinterpret_cast<uint64_t*>(value261 + 0x8) = (*reinterpret_cast<const uint64_t*>(value261 + 0x8) + callResult491);
    const uint64_t callResult591 = NiStream_ResolveLinkID(arg2);
    const uint64_t value641 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    if (value641 == callResult591) {
        return callResult591;
    } else {
        if (!(callResult591 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult591)->value);
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0x20) = callResult591;
        if (value641 == 0) {
            return callResult591;
        } else {
            const uint32_t atomicValue911 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value641)->value));
            if (atomicValue911 != 0) {
                return callResult591;
            } else {
                const uint64_t value971 = *reinterpret_cast<const uint64_t*>(value641);
                const uint64_t callResult1001 = reinterpret_cast<DispatchInterface_64*>(value641)->Invoke();
                return callResult1001;
            }
        }
    }
}
}   // namespace ns_NiBoolInterpolator_LoadBinary

// @f4 0x141c33f50
namespace ns_NiBoolInterpolator_LinkObject {
void NiKeyBasedInterpolator_LinkObject();

void NiBoolInterpolator_LinkObject(void)
{
    NiKeyBasedInterpolator_LinkObject();
    return;
}
}   // namespace ns_NiBoolInterpolator_LinkObject

// @f4 0x141c33f60
namespace ns_NiBoolInterpolator_RegisterStreamables {
extern "C" bool NiKeyBasedInterpolator_RegisterStreamables(void* self);

typedef void (*FUN_VTABLE_FUNC)(void*, void*);

struct Object {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

extern "C" bool NiBoolInterpolator_RegisterStreamables(Object* self, void* param_rdx)
{
    if (!NiKeyBasedInterpolator_RegisterStreamables(self)) {
        return false;
    }
    void* obj = self->unk20;
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        FUN_VTABLE_FUNC func =
            reinterpret_cast<FUN_VTABLE_FUNC>(vtable[0x1d]);
        func(obj, param_rdx);
    }
    return true;
}
}   // namespace ns_NiBoolInterpolator_RegisterStreamables

// @f4 0x141c33fb0
namespace ns_NiBoolInterpolator_SaveBinary {
struct NiBoolInterpolator;
struct Stream;
struct LinkWriter;

struct LinkWriter
{
    struct Dispatch
    {
        void* streamOperations[6];
        size_t (*Write)(LinkWriter*, const void*, size_t);
    };

    Dispatch* dispatch;
    size_t bytesWritten;

    void Write(const void* data, size_t size)
    {
        bytesWritten += dispatch->Write(this, data, size);
    }
};

struct Stream
{
    struct Dispatch
    {
        void* streamOperations[11];
        void (*SaveLink)(Stream*, const void*);
    };

    Dispatch* dispatch;
    uint64_t streamState[115];
    LinkWriter* writer;
};

struct NiBoolInterpolator
{
    void* vtable;
    uint64_t interpolatorState[2];
    bool value;
    const void* data;

    void SaveBinary(Stream* stream);
};

void NiKeyBasedInterpolator_SaveBinary(NiBoolInterpolator* interpolator, Stream* stream);

void NiBoolInterpolator::SaveBinary(Stream* stream)
{
    NiKeyBasedInterpolator_SaveBinary(this, stream);
    stream->writer->Write(&value, sizeof(value));
    return stream->dispatch->SaveLink(stream, data);
}
}   // namespace ns_NiBoolInterpolator_SaveBinary

// @f4 0x141c34010
namespace ns_NiBoolInterpolator_IsEqual {
// src: modding community (Gamebryo NiObject: IsEqual is vtable slot 31)
class NiBoolData {
public:
    virtual ~NiBoolData();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual bool IsEqual(NiBoolData* other);
};

// src: RTTI (.?AVNiBoolInterpolator@@); fields from this function, names from the modding community (Gamebryo)
class NiBoolInterpolator {
public:
    virtual ~NiBoolInterpolator();

    void* unk08;
    void* unk10;
    bool value;          // 18
    NiBoolData* boolData;  // 20
};

bool NiKeyBasedInterpolator_IsEqual(NiBoolInterpolator* interpolator, NiBoolInterpolator* other);  // NiKeyBasedInterpolator::IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by NiBoolInterpolator) and RTTI. Equal when the base
// is equal, the constant value matches and both hold equal key data or neither holds any.
bool IsEqual(NiBoolInterpolator* interpolator, NiBoolInterpolator* other)
{
    if (!NiKeyBasedInterpolator_IsEqual(interpolator, other)) {
        return false;
    }
    if (interpolator->value != other->value) {
        return false;
    }
    if ((interpolator->boolData && !other->boolData) || (!interpolator->boolData && other->boolData)) {
        return false;
    }
    if (interpolator->boolData && !interpolator->boolData->IsEqual(other->boolData)) {
        return false;
    }
    return true;
}
}   // namespace ns_NiBoolInterpolator_IsEqual

// @f4 0x141c34090
namespace ns_NiBoolInterpolator_CreateObject {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern unsigned char NiInterpolator_INVALID_BOOL;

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
    kBoolInterpolator = 0x74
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

class NiBoolData;

template <class T>
class NiPointer
{
public:
    NiPointer(T* ptr) : m_ptr(ptr) {}

private:
    T* m_ptr;
};

class NiBoolInterpolator : public NiKeyBasedInterpolator
{
public:
    static NiObject* CreateObject();
    virtual ~NiBoolInterpolator();

private:
    NiBoolInterpolator()
        : m_bBoolValue(NiInterpolator_INVALID_BOOL), m_spBoolData(nullptr), m_uiLastIdx(0) {}

    unsigned char m_bBoolValue;
    NiPointer<NiBoolData> m_spBoolData;
    unsigned int m_uiLastIdx;
};

// src: PC_PDB_2019 0x141c34090
NiObject* NiBoolInterpolator::CreateObject()
{
    AutoMemContext context(kBoolInterpolator);
    return new NiBoolInterpolator;
}
}   // namespace ns_NiBoolInterpolator_CreateObject

// @f4 0x141c34160
namespace ns_NiBoolInterpolator_ctor_NiBoolData {
extern uint8_t NiInterpolator_INVALID_BOOL;
extern uint8_t NiBoolInterpolator_vftable[];
void NiKeyBasedInterpolator_ctor();

uint64_t * NiBoolInterpolator_ctor_NiBoolData(uint64_t *argument1,int64_t argument2)

{
  NiKeyBasedInterpolator_ctor();
  *argument1 = (uint64_t)NiBoolInterpolator_vftable;
  *(uint8_t *)(argument1 + 3) = NiInterpolator_INVALID_BOOL;
  argument1[4] = argument2;
  if (argument2 != 0) {
        _InterlockedIncrement((long *)((int *)(argument2 + 8)));
  }
  *(uint32_t *)(argument1 + 5) = 0;
  return argument1;
}
}   // namespace ns_NiBoolInterpolator_ctor_NiBoolData

// @f4 0x141c341c0
namespace ns_NiBoolInterpolator_ctor_bool {
// The derived interpolator built here.  src: RTTI
struct NiBoolInterpolator {
    void* vtable;        // +0x00
    char pad08[0x10];
    uint8_t value;       // +0x18
    char pad19[7];
    void* field20;       // +0x20
    uint32_t field28;    // +0x28
    char pad2c[4];
};

// The interpolator's vtable.  src: RTTI
extern "C" char NiBoolInterpolator_vftable[];

extern "C" void NiKeyBasedInterpolator_ctor(NiBoolInterpolator* self);

// Constructs a boolean interpolator.  src: RTTI
NiBoolInterpolator* NiBoolInterpolator_ctor_bool(NiBoolInterpolator* self, uint8_t value)
{
    NiKeyBasedInterpolator_ctor(self);

    self->vtable = NiBoolInterpolator_vftable;
    self->value = value;
    self->field20 = NULL;
    self->field28 = 0;

    return self;
}
}   // namespace ns_NiBoolInterpolator_ctor_bool

// @f4 0x141c342e0
namespace ns_NiBoolInterpolator_IsBoolValueSupported {
class NiBoolInterpolator;

bool NiBoolInterpolator_IsBoolValueSupported(const NiBoolInterpolator*)
{
    return true;
}
}   // namespace ns_NiBoolInterpolator_IsBoolValueSupported

// @f4 0x141c342f0
namespace ns_NiBoolInterpolator_SetPoseValue {
class DispatchInterface_2a {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

void NiBoolInterpolator_SetPoseValue(uint64_t arg1, uint8_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    if (value1 == 0) {
        *reinterpret_cast<uint8_t*>(arg1 + 0x18) = static_cast<uint8_t>(static_cast<uint32_t>(arg2));
        return;
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = 0;
    const uint32_t atomicValue3 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value1 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue3 != 0) {
        *reinterpret_cast<uint8_t*>(arg1 + 0x18) = static_cast<uint8_t>(static_cast<uint32_t>(arg2));
        return;
    }
    reinterpret_cast<DispatchInterface_2a*>(value1)->Invoke();
    *reinterpret_cast<uint8_t*>(arg1 + 0x18) = static_cast<uint8_t>(static_cast<uint32_t>(arg2));
    return;
}
}   // namespace ns_NiBoolInterpolator_SetPoseValue

// @f4 0x141c34340
namespace ns_NiBoolInterpolator_GetKeyChannelCount {
class NiBoolInterpolator;

unsigned int NiBoolInterpolator_GetKeyChannelCount(const NiBoolInterpolator*)
{
    return 1u;
}
}   // namespace ns_NiBoolInterpolator_GetKeyChannelCount

// @f4 0x141c34350
namespace ns_NiBoolInterpolator_GetKeyCount {
struct Data {
    char unk00[0x10];
    unsigned int value;  // 10
};

struct Object {
    char unk00[0x20];
    Data* data;  // 20
};

// src: reasoned; the data +0x10 value, or 0 without data. Name unknown.
unsigned int NiBoolInterpolator_GetKeyCount(const Object* object)
{
    Data* data = object->data;
    if (!data) {
        return 0;
    }
    return data->value;
}
}   // namespace ns_NiBoolInterpolator_GetKeyCount

// @f4 0x141c34370
namespace ns_NiBoolInterpolator_GetKeyType {
struct Data {
    char unk00[0x20];
    unsigned int value;  // 20
};

struct Object {
    char unk00[0x20];
    Data* data;  // 20
};

// src: reasoned; the data +0x20 value, or 0 without data. Name unknown.
unsigned int NiBoolInterpolator_GetKeyType(const Object* object)
{
    Data* data = object->data;
    if (!data) {
        return 0;
    }
    return data->value;
}
}   // namespace ns_NiBoolInterpolator_GetKeyType

// @f4 0x141c34390
namespace ns_NiBoolInterpolator_GetKeyContent {
class NiBoolInterpolator;

unsigned int NiBoolInterpolator_GetKeyContent(const NiBoolInterpolator*)
{
    return 5u;
}
}   // namespace ns_NiBoolInterpolator_GetKeyContent

// @f4 0x141c343a0
namespace ns_NiBoolInterpolator_GetKeyArray {
struct Data {
    char unk00[0x18];
    void* value;  // 18
};

struct Object {
    char unk00[0x20];
    Data* data;  // 20
};

// src: reasoned; the data +0x18 pointer, or null without data. Name unknown.
void* NiBoolInterpolator_GetKeyArray(const Object* object)
{
    Data* data = object->data;
    if (!data) {
        return 0;
    }
    return data->value;
}
}   // namespace ns_NiBoolInterpolator_GetKeyArray

// @f4 0x141c343c0
namespace ns_NiBoolInterpolator_GetKeyStride {
struct Data {
    char unk00[0x24];
    unsigned char value;  // 24
};

struct Object {
    char unk00[0x20];
    Data* data;  // 20
};

// src: reasoned; the data +0x24 byte, or 0 without data. Name unknown.
unsigned long long NiBoolInterpolator_GetKeyStride(const Object* object)
{
    Data* data = object->data;
    if (!data) {
        return 0;
    }
    return data->value;
}
}   // namespace ns_NiBoolInterpolator_GetKeyStride

// @f4 0x141c343e0
namespace ns_NiBoolInterpolator_GetChannelPosed {
// Posed (any channel) when there is no key data and the value differs from the invalid value.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


extern bool NiInterpolator_INVALID_BOOL;   // the value that marks an interpolator's bool as invalid

// Private stand-ins until include/ has the types; fields named in our own words.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// src: RTTI (NiBoolData)
class NiBoolData : public NiObject
{
};

// src: RTTI (NiBoolInterpolator)
class NiBoolInterpolator : public NiObject
{
public:
    bool GetChannelPosed(uint16_t channel) const;

    unsigned char unknown010[0x8];
    bool value;
    unsigned char unknown019[0x7];
    NiBoolData* data;
};

bool NiBoolInterpolator::GetChannelPosed(uint16_t channel) const
{
    if (data != NULL)
        return false;
    if (value == NiInterpolator_INVALID_BOOL)
        return false;
    return true;
}
}   // namespace ns_NiBoolInterpolator_GetChannelPosed

// @f4 0x141c34400
namespace ns_NiBoolInterpolator_Collapse {
// src: PC_PDB_2019 0x141c34400 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, enumerators)

// src: PDB 1.10.155 (members, virtual slots 0 and 1, IncRefCount, DecRefCount); the decremented count in a named local
// as CommonLibF4 NiRefObject.h spells it
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        unsigned int newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0)
            DeleteThis();
    }

    unsigned int m_uiRefCount;
};

// src: PDB 1.10.155 (member, the assignment, Acquire, Release and their parameters); the assignment takes the new
// object, stores it, then releases the old one, as the game does
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* previous = m_pObject;
            m_pObject = Acquire(apObject);
            Release(previous);
        }
        return *this;
    }

    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }
    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

private:
    T* m_pObject;
};

// src: PDB 1.10.155 (the key types with their literal values, member)
class NiAnimationKey
{
public:
    enum KeyType
    {
        NOINTERP = 0,
        LINKEY = 1,
        BEZKEY = 2,
        TCBKEY = 3,
        EULERKEY = 4,
        STEPKEY = 5,
        NUMKEYTYPES = 6
    };

protected:
    float m_fTime;
};

// src: PDB 1.10.155 (base, member, GetBool, GetKeyAt and its parameters); keys of one array are ucKeySize bytes apart
class NiBoolKey : public NiAnimationKey
{
public:
    const bool GetBool() const { return m_bBool; }
    NiBoolKey* GetKeyAt(unsigned int uiIndex, unsigned char ucKeySize)
    {
        return reinterpret_cast<NiBoolKey*>(reinterpret_cast<char*>(this) + uiIndex * ucKeySize);
    }

private:
    bool m_bBool;
};

// src: PDB 1.10.155 (base, members, GetAnim and its parameters)
class NiBoolData : public NiRefObject
{
public:
    NiBoolKey* GetAnim(unsigned int& uiNumKeys, NiAnimationKey::KeyType& eType, unsigned char& ucSize) const
    {
        uiNumKeys = m_uiNumKeys;
        eType = m_eType;
        ucSize = m_ucKeySize;
        return m_pkKeys;
    }

private:
    unsigned int m_uiNumKeys;
    NiBoolKey* m_pkKeys;
    NiAnimationKey::KeyType m_eType;
    unsigned char m_ucKeySize;
};

// NiInterpolator::INVALID_BOOL (src: PDB 1.10.155), a static member the shared map does not name
extern const unsigned char NiInterpolator_INVALID_BOOL;

// src: PDB 1.10.155 (members, Collapse)
class NiBoolInterpolator
{
public:
    void Collapse();

private:
    uint8_t unknown000[0x18];
    unsigned char m_bBoolValue;
    NiPointer<NiBoolData> m_spBoolData;
};

// Drops the keys when they cannot change the value: without keys the value is invalid; with one key, or linear or step
// keys that all hold the first key's value, that value is kept as the pose.
void NiBoolInterpolator::Collapse()
{
    if (m_spBoolData)
    {
        unsigned int keyCount;
        NiAnimationKey::KeyType keyType;
        unsigned char keySize;
        NiBoolKey* keys = m_spBoolData->GetAnim(keyCount, keyType, keySize);
        if (keyCount == 0)
        {
            m_spBoolData = 0;
            m_bBoolValue = NiInterpolator_INVALID_BOOL;
        }
        else
        {
            bool firstValue = keys->GetKeyAt(0, keySize)->GetBool();

            bool posed = false;
            if (keyCount == 1)
            {
                posed = true;
            }
            else if (keyType == NiAnimationKey::LINKEY || keyType == NiAnimationKey::STEPKEY)
            {
                posed = true;
                for (unsigned int index = 1; posed && index < keyCount; index++)
                {
                    if (keys->GetKeyAt(index, keySize)->GetBool() != firstValue)
                    {
                        posed = false;
                    }
                }
            }

            if (posed)
            {
                m_spBoolData = 0;
                m_bBoolValue = firstValue;
            }
        }
    }
}
}   // namespace ns_NiBoolInterpolator_Collapse

// @f4 0x141c344f0
namespace ns_NiBoolInterpolator_GuaranteeTimeRange {
void NiBoolData_GuaranteeKeysAtStartAndEnd(void* data);

struct Object {
    char unk00[0x20];
    void* data;  // 20
};

// src: reasoned; NiBoolData_GuaranteeKeysAtStartAndEnd on the data when there is some. Name unknown.
void NiBoolInterpolator_GuaranteeTimeRange(const Object* object)
{
    void* data = object->data;
    if (data) {
        NiBoolData_GuaranteeKeysAtStartAndEnd(data);
    }
}
}   // namespace ns_NiBoolInterpolator_GuaranteeTimeRange

// @f4 0x141c34510
namespace ns_NiBoolInterpolator_GetSequenceInterpolator {
class NiObject {
public:
    virtual ~NiObject();
    virtual void DeleteThis() throw();
    volatile long m_uiRefCount;
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        long count0 = _InterlockedDecrement(&m_uiRefCount);
        if (count0 == 0)
            DeleteThis();
    }
};

template <class T> class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& ptr)
    {
        T* pObject = ptr.m_pObject;
        T* old = m_pObject;
        if (old != pObject) {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    operator bool() const { return m_pObject != 0; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

class NiBoolData : public NiObject {
public:
    void GetSequenceData(float aStartTime, float aEndTime, NiPointer<NiBoolData>& spnewBoolData) throw();
};

class NiInterpolator : public NiObject {
public:
    virtual NiInterpolator* GetSequenceInterpolator(float aStartTime, float aEndTime) throw();
    float m_fLastTime;
};

class NiBoolInterpolator : public NiInterpolator {
public:
    virtual NiInterpolator* GetSequenceInterpolator(float aStartTime, float aEndTime) throw();
    unsigned char m_bBoolValue;
    NiPointer<NiBoolData> m_spBoolData;
    unsigned int m_uiLastIdx;
};

// src: PC_PDB_2019 0x141c34510
NiInterpolator* NiBoolInterpolator::GetSequenceInterpolator(float aStartTime, float aEndTime) throw()
{
    NiBoolInterpolator* interp = static_cast<NiBoolInterpolator*>(NiInterpolator::GetSequenceInterpolator(aStartTime, aEndTime));
    if (m_spBoolData && interp) {
        NiPointer<NiBoolData> spnewBoolData;
        m_spBoolData->GetSequenceData(aStartTime,aEndTime,spnewBoolData);
        interp->m_spBoolData = spnewBoolData;
        interp->m_uiLastIdx = 0;
    }
    return interp;
}
}   // namespace ns_NiBoolInterpolator_GetSequenceInterpolator

// @f4 0x141c345d0
namespace ns_CreateNS_NiBoolInterpolator_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiBoolInterpolator_CreateObject();

void CreateNS_NiBoolInterpolator_Create(void)
{
    NiBoolInterpolator_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiBoolInterpolator_Create

// @f4 0x141c345e0
namespace ns_NiBoolInterpolator_dtor {
extern "C" {
    void NiKeyBasedInterpolator_dtor(void* param);
}

struct RefCounted {
    void* vtable;
    int32_t refCount;
    uint32_t pad;
};

struct RefCountedVTable {
    void* unk_0;
    void (*Release)(RefCounted* self);
};

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    RefCounted* refCounted;
};

void NiBoolInterpolator_dtor(TargetObject* self) {
    RefCounted* rc = self->refCounted;
    if (rc != nullptr) {
        if (_InterlockedDecrement((long*)&rc->refCount) == 0) {
            RefCountedVTable* vtable = *(RefCountedVTable**)rc;
            vtable->Release(rc);
        }
    }
    NiKeyBasedInterpolator_dtor(self);
}
}   // namespace ns_NiBoolInterpolator_dtor

// @f4 0x141c34610
namespace ns_NiPointer_NiBoolData_operator_assign_NiBoolData {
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
RefCell42a* NiPointer_NiBoolData_operator_assign_NiBoolData(RefCell42a* self, RefCounted42a* next)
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
}   // namespace ns_NiPointer_NiBoolData_operator_assign_NiBoolData

// @f4 0x141c34660
namespace ns_NiBoolInterpolator_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void NiKeyBasedInterpolator_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* NiBoolInterpolator_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[4]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    NiKeyBasedInterpolator_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_NiBoolInterpolator_scalar_deleting_dtor

// @f4 0x141c34740
namespace ns_NiBoolInterpolator_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiBoolInterpolator_ms_RTTI;

class NiBoolInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBoolInterpolator::GetRTTI() const
{
    return &NiBoolInterpolator_ms_RTTI;
}
}   // namespace ns_NiBoolInterpolator_GetRTTI

// @f4 0x141c34750
namespace ns_NiBoolInterpolator_IsNiBoolInterpolator {
class NiBoolInterpolator;

NiBoolInterpolator* NiBoolInterpolator_IsNiBoolInterpolator(NiBoolInterpolator* self)
{
    return self;
}
}   // namespace ns_NiBoolInterpolator_IsNiBoolInterpolator

// @f4 0x141c34760
namespace ns_NiBoolInterpolator_SetBoolData {
struct RefObject
{
    void* vtable;
    long refCount;
    uint32_t unk0c;
    void* unk10;
    void* unk18;
    RefObject* unk20;
};


extern "C" void NiBoolInterpolator_SetBoolData(RefObject* rcx, RefObject* rdx)
{
    RefObject* self = rcx;
    RefObject* other = rdx;

    RefObject* current_ptr = self->unk20;

    if (current_ptr == other)
    {
        return;
    }

    if (other != nullptr)
    {
        _InterlockedIncrement(&other->refCount);
    }

    self->unk20 = other;

    if (current_ptr != nullptr)
    {
        if (_InterlockedDecrement(&current_ptr->refCount) == 0)
        {
            void** vtable_ptr = (void**)current_ptr->vtable;
            void (*destructor)(void*) = (void (*)(void*))vtable_ptr[1];
            destructor(current_ptr);
        }
    }
}
}   // namespace ns_NiBoolInterpolator_SetBoolData

// @f4 0x141c34790
namespace ns_NiBoolInterpolator_Update_float_NiObjectNET_float {
void NiInterpolator_Update_float_NiObjectNET_float();

void NiBoolInterpolator_Update_float_NiObjectNET_float(void)
{
    NiInterpolator_Update_float_NiObjectNET_float();
    return;
}
}   // namespace ns_NiBoolInterpolator_Update_float_NiObjectNET_float

// @f4 0x141c347a0
namespace ns_NiBoolInterpolator_Update_float_NiObjectNET_NiColorA {
void NiInterpolator_Update_float_NiObjectNET_NiColorA();

void NiBoolInterpolator_Update_float_NiObjectNET_NiColorA(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiColorA();
    return;
}
}   // namespace ns_NiBoolInterpolator_Update_float_NiObjectNET_NiColorA

// @f4 0x141c347b0
namespace ns_NiBoolInterpolator_Update_float_NiObjectNET_NiPoint3 {
void NiInterpolator_Update_float_NiObjectNET_NiPoint3();

void NiBoolInterpolator_Update_float_NiObjectNET_NiPoint3(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiPoint3();
    return;
}
}   // namespace ns_NiBoolInterpolator_Update_float_NiObjectNET_NiPoint3

// @f4 0x141c347c0
namespace ns_NiBoolInterpolator_Update_float_NiObjectNET_NiQuatTransform {
void NiInterpolator_Update_float_NiObjectNET_NiQuatTransform();

void NiBoolInterpolator_Update_float_NiObjectNET_NiQuatTransform(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiQuatTransform();
    return;
}
}   // namespace ns_NiBoolInterpolator_Update_float_NiObjectNET_NiQuatTransform

// @f4 0x141c347d0
namespace ns_NiBoolInterpolator_Update_float_NiObjectNET_NiQuaternion {
void NiInterpolator_Update_float_NiObjectNET_NiQuaternion();

void NiBoolInterpolator_Update_float_NiObjectNET_NiQuaternion(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiQuaternion();
    return;
}
}   // namespace ns_NiBoolInterpolator_Update_float_NiObjectNET_NiQuaternion

// @f4 0x142af1590
namespace ns_init_NiBoolInterpolator_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBoolInterpolator_ms_RTTI;
extern TypeInfo NiKeyBasedInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBoolInterpolator type by name.  src: STRING "NiBoolInterpolator"
void init_NiBoolInterpolator_ms_RTTI()
{
    NiRTTI_ctor(&NiBoolInterpolator_ms_RTTI, "NiBoolInterpolator", &NiKeyBasedInterpolator_ms_RTTI);
}
}   // namespace ns_init_NiBoolInterpolator_ms_RTTI
