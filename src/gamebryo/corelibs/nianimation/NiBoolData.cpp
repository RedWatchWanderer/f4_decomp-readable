// Functions of gamebryo/corelibs/nianimation/NiBoolData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x141c33500
namespace ns_NiBoolData_LoadBinary {
class NiBinaryStream
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual uint64_t DoRead(void* pvBuffer, uint32_t uiBytes);

    uint64_t m_uiAbsoluteCurrentPos;
};

class NiStream
{
public:
    uint8_t m_aucData[0x398];
    NiBinaryStream* m_pkIstr;
};

struct NiAnimationKey
{
    enum KeyType { NOINTERP, LINKEY, BEZKEY, TCBKEY, EULERKEY, STEPKEY, NUMKEYTYPES };
};

class NiBoolKey;
typedef NiBoolKey* (*NiBoolKeyCreateFunction)(NiStream& kStream, unsigned int uiNumKeys);
typedef void (*NiBoolKeyFillDerivedFunction)(NiBoolKey* pkKeys, unsigned int uiNumKeys, unsigned char ucSize);

extern NiBoolKeyCreateFunction NiAnimationKey_ms_loaders_30[NiAnimationKey::NUMKEYTYPES];
extern NiBoolKeyFillDerivedFunction NiAnimationKey_ms_fillderived_30[NiAnimationKey::NUMKEYTYPES];
extern unsigned char NiAnimationKey_ms_keysizes_30[NiAnimationKey::NUMKEYTYPES];

void NiObject_LoadBinary(void* pkObject, NiStream& kStream);

class NiBoolData
{
public:
    virtual void Slot00();
    void ReplaceAnim(NiBoolKey* pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    void LoadBinary(NiStream& kStream);

    uint32_t m_uiRefCount;
    uint64_t m_pkUnused10;
    NiBoolKey* m_pkKeys;
    uint32_t m_uiNumKeys;
    uint8_t m_ucKeySize;
};

static inline void LoadBinaryBytes(NiStream& kStream, void* pvBuffer, uint32_t uiBytes)
{
    NiBinaryStream* pkStream = kStream.m_pkIstr;
    pkStream->m_uiAbsoluteCurrentPos += pkStream->DoRead(pvBuffer, uiBytes);
}

// src: PC_PDB_2019 0x141c33500
void NiBoolData::LoadBinary(NiStream& kStream)
{
    NiObject_LoadBinary(this, kStream);

    unsigned int uiNumKeys;
    NiAnimationKey::KeyType eBoolType = NiAnimationKey::STEPKEY;
    LoadBinaryBytes(kStream, &uiNumKeys, 4);
    if (uiNumKeys > 0)
    {
        LoadBinaryBytes(kStream, &eBoolType, 4);
        m_ucKeySize = NiAnimationKey_ms_keysizes_30[eBoolType];
        NiBoolKeyCreateFunction pfnCreate = NiAnimationKey_ms_loaders_30[eBoolType];
        NiBoolKey* pkKeys = pfnCreate(kStream, uiNumKeys);
        NiBoolKeyFillDerivedFunction pfnFill = NiAnimationKey_ms_fillderived_30[eBoolType];
        pfnFill(pkKeys, uiNumKeys, m_ucKeySize);
        ReplaceAnim(pkKeys, uiNumKeys, eBoolType);
    }
}
}   // namespace ns_NiBoolData_LoadBinary

// @f4 0x141c335e0
namespace ns_NiBoolData_LinkObject {
void NiObject_LinkObject();

void NiBoolData_LinkObject(void)
{
    NiObject_LinkObject();
    return;
}
}   // namespace ns_NiBoolData_LinkObject

// @f4 0x141c335f0
namespace ns_NiBoolData_RegisterStreamables {
// src: PC_PDB_2019 0x141c335f0
class NiStream;

class NiObject
{
public:
    virtual bool RegisterStreamables(NiStream& stream);
};

class NiBoolData : public NiObject
{
public:
    virtual bool RegisterStreamables(NiStream& stream) override;
};

// src: PC_PDB_2019 0x141c335f0
bool NiBoolData::RegisterStreamables(NiStream& stream)
{
    return NiObject::RegisterStreamables(stream);
}
}   // namespace ns_NiBoolData_RegisterStreamables

// @f4 0x141c33600
namespace ns_NiBoolData_SaveBinary {
struct InputStream {
    virtual void Close();
    virtual bool IsOpen() const;
    virtual bool AtEnd() const;
    virtual size_t Length() const;
    virtual bool Seek(size_t position);
    virtual void Flush();
    virtual size_t Read(void* data, size_t bytes);

    size_t position;

    void ReadUInt32(void* value)
    {
        position += Read(value, sizeof(uint32_t));
    }
};

struct Archive {
    unsigned char archiveState[0x3a0];
    InputStream* input;

    void ReadUInt32(void* value) { input->ReadUInt32(value); }
};

struct SerializedBuffer {
    uint32_t count;
    void* entries;
    int32_t type;
};

struct SerializedRecord {
    const void* dispatch;
    uint32_t referenceCount;
    uint32_t recordFlags;
    SerializedBuffer buffer;
};

typedef void (*BufferReader)(Archive*, void*, uint32_t);

extern "C" {
    extern BufferReader NiAnimationKey_ms_saves_30[];
    void NiObject_SaveBinary(SerializedRecord*, Archive*);
}

void NiBoolData_SaveBinary(SerializedRecord* record, Archive* archive)
{
    NiObject_SaveBinary(record, archive);
    archive->ReadUInt32(&record->buffer.count);
    if (record->buffer.count > 0) {
        archive->ReadUInt32(&record->buffer.type);
        NiAnimationKey_ms_saves_30[record->buffer.type](archive, record->buffer.entries, record->buffer.count);
    }
}
}   // namespace ns_NiBoolData_SaveBinary

// @f4 0x141c336b0
namespace ns_NiBoolData_IsEqual {
typedef bool (__cdecl* KeyCompare)(void*, void*);
extern KeyCompare NiAnimationKey_ms_equals_30[];
struct NiFloatData {
    uintptr_t unk00, unk08;
    unsigned int m_uiNumKeys;
    void* m_pKeyArray;
    int m_eRequestType;
    unsigned char m_ucKeyDataSize;
    bool NiObject_IsEqual(NiFloatData* other);
    bool Equals(NiFloatData* other);
};
// src: New Vegas NiFloatData equality twin.
bool NiFloatData::Equals(NiFloatData* other)
{
    if (!NiObject_IsEqual(other))
    {
        return false;
    }
    if (m_uiNumKeys != other->m_uiNumKeys)
    {
        return false;
    }
    if (m_eRequestType != other->m_eRequestType)
    {
        return false;
    }
    if (m_ucKeyDataSize != other->m_ucKeyDataSize)
    {
        return false;
    }
    KeyCompare cmp = NiAnimationKey_ms_equals_30[m_eRequestType];
    unsigned int iKeyIndex = 0;
    if (m_uiNumKeys > 0)
    {
        do
        {
            void* a = (char*)other->m_pKeyArray + (unsigned int)m_ucKeyDataSize * iKeyIndex;
            void* n = (char*)m_pKeyArray + (unsigned int)m_ucKeyDataSize * iKeyIndex;
            if (!cmp(n, a))
            {
                return false;
            }
            ++iKeyIndex;
        } while (iKeyIndex < m_uiNumKeys);
    }
    return true;
}
}   // namespace ns_NiBoolData_IsEqual

// @f4 0x141c33750
namespace ns_NiBoolData_CreateObject {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context

void MemoryManager_UpdateInitState(void* manager, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }

    uint32_t saved;
};

class NiObject_ctor_
{
public:
    NiObject_ctor_() throw();
    virtual void Slot0();
    long references;
    char unknown0c[4];
};

class NiBoolData : public NiObject_ctor_
{
public:
    NiBoolData() throw() : count(0), keys(0), keyType(0), flag(0) {}
    virtual void Slot0();

    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }

    uint32_t count;
    uint32_t pad14;
    void* keys;
    uint32_t keyType;
    uint8_t flag;
};

NiBoolData* NiBoolData_CreateObject()
{
    ScopedMemoryContext context(0x74);
    return new NiBoolData;
}
}   // namespace ns_NiBoolData_CreateObject

// @f4 0x141c33890
namespace ns_NiBoolData_ReplaceAnim {
typedef void(*DeleteKeys)(void*);extern DeleteKeys NiAnimationKey_ms_deletes_30[];extern unsigned char NiAnimationKey_ms_keysizes_30[];struct Track{void* field00;void* field08;unsigned count,field14;void* keys;int type;unsigned char stride;void NiBoolData_ReplaceAnim(void*,unsigned,int);};void Track::NiBoolData_ReplaceAnim(void* input,unsigned n,int t){if(keys)NiAnimationKey_ms_deletes_30[type](keys);if(input&&n){unsigned char s=NiAnimationKey_ms_keysizes_30[t];stride=s;count=n;keys=input;type=t;}else{count=0;keys=0;type=0;stride=0;}}
}   // namespace ns_NiBoolData_ReplaceAnim

// @f4 0x141c33960
namespace ns_NiBoolData_GuaranteeKeysAtStartAndEnd {
uint64_t NiAnimationKey_GuaranteeKeyAtStartAndEnd(uint32_t, uint32_t, uint64_t, uint64_t, float, float);

void NiBoolData_GuaranteeKeysAtStartAndEnd(uint64_t arg1, float arg2, float arg3)
{
    uint64_t outputValue1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if (value1 <= 0) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0x20);
    outputValue1 = value2;
    NiAnimationKey_GuaranteeKeyAtStartAndEnd(5, value3, reinterpret_cast<uintptr_t>(&outputValue1), arg1 + 0x10, arg2, arg3);
    const uint64_t value6 = outputValue1;
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = value6;
    return;
}
}   // namespace ns_NiBoolData_GuaranteeKeysAtStartAndEnd

// @f4 0x141c339b0
namespace ns_NiBoolData_GetSequenceData {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object2
{
    uint8_t pad0[0x10];
    int m10;
    uint8_t pad14[0x4];
    void* m18;
    int m20;
};

struct Object3
{
    Object5* m0;
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

extern "C" void* NiObject_CreateDeepCopy(void*, void*, float, void*);
extern "C" void* NiAnimationKey_CopySequence(int, int, void*, int, float, float, void*, void*);
extern "C" void* NiBoolData_ReplaceAnim(void*, void*, int, int);

void NiBoolData_GetSequenceData(Object2* apArg1, float apArg2, float apArg3, Object3* apArg4)
{
    Object* tmp;
    int tmp2;
    void* tmp3;
    (&tmp)[0] = 0;
    NiObject_CreateDeepCopy(apArg1, &tmp, apArg3, apArg4);
    Object4* value8 = (Object4*)tmp;
    if (tmp != 0)
    {
        _InterlockedIncrement((long*)&value8->m8);
    }
    if (apArg1->m10 != 0)
    {
        int value2 = apArg1->m10;
        void* value3 = apArg1->m18;
        int value4 = apArg1->m20;
        (&tmp3)[0] = 0;
        (&tmp2)[0] = 0;
        NiAnimationKey_CopySequence(5, value4, value3, value2, apArg2, apArg3, &tmp3, &tmp2);
        NiBoolData_ReplaceAnim(value8, tmp3, tmp2, apArg1->m20);
    }
    if ((void*)apArg4->m0 != (void*)value8)
    {
        Object5* value10 = apArg4->m0;
        if (value8 != 0)
        {
            void* value9 = apArg4->m0;
            _InterlockedIncrement((long*)&value8->m8);
            value10 = (Object5*)value9;
        }
        (&apArg4->m0)[0] = (Object5*)value8;
        if (value10 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value10->m8);
            if (count0 == 0)
            {
                value10->vf1();
            }
        }
    }
    if (value8 != 0)
    {
        if (_InterlockedDecrement((long*)&value8->m8) == 0)
        {
            value8->vf1();
        }
    }
    Object* value12 = tmp;
    if (value12 != 0)
    {
        if (_InterlockedDecrement((long*)&value12->m8) == 0)
        {
            value12->vf1();
        }
    }
}
}   // namespace ns_NiBoolData_GetSequenceData

// @f4 0x141c33ae0
namespace ns_CreateNS_NiBoolData_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiBoolData_CreateObject();

void CreateNS_NiBoolData_Create(void)
{
    NiBoolData_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiBoolData_Create

// @f4 0x141c33b10
namespace ns_NiBoolData_ctor {
struct Base_NiObject_ctor
{
    virtual void slot0();
    virtual void slot1();
    long referenceCount;
    Base_NiObject_ctor() throw();
};
struct NiBoolData : Base_NiObject_ctor
{
    unsigned int count;
    void* keys;
    int type;
    unsigned char typeByte;
    NiBoolData() throw();
};
// src: RTTI vtable.
NiBoolData::NiBoolData() throw()
{
    count = 0;
    keys = 0;
    type = 0;
    typeByte = 0;
}
}   // namespace ns_NiBoolData_ctor

// @f4 0x141c33b70
namespace ns_NiPointer_NiBoolData_operator_assign_NiPointer_NiBoolData {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_NiBoolData_operator_assign_NiPointer_NiBoolData(OwnedRef** destination, OwnedRef* const* source) {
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
}   // namespace ns_NiPointer_NiBoolData_operator_assign_NiPointer_NiBoolData

// @f4 0x141c33bc0
namespace ns_NiBoolKey_vector_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NiBoolKey_vector_deleting_dtor(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 2) != 0)
    {
        if ((apArg2 & 1) != 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, (void*)((uintptr_t)apArg1 - 4), 0);
        }
        return (void*)((uintptr_t)apArg1 - 4);
    }
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_NiBoolKey_vector_deleting_dtor

// @f4 0x141c33c50
namespace ns_NiBoolData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiBoolData_dtor(void*, int);

void* NiBoolData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiBoolData_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_NiBoolData_scalar_deleting_dtor

// @f4 0x141c33d20
namespace ns_NiBoolData_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiBoolData_ms_RTTI;

class NiBoolData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBoolData::GetRTTI() const
{
    return &NiBoolData_ms_RTTI;
}
}   // namespace ns_NiBoolData_GetRTTI

// @f4 0x141c33d30
namespace ns_NiBoolKey_GetSaveFunction {
extern void* NiAnimationKey_ms_saves_30[];

void* NiBoolKey_GetSaveFunction(int32_t index)
{
    return NiAnimationKey_ms_saves_30[index];
}
}   // namespace ns_NiBoolKey_GetSaveFunction

// @f4 0x141c33d40
namespace ns_NiPointer_NiBoolData_Release {
// NiPointer_NiBoolData_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object {
    uint64_t unk00;  // 00

    void NiPointer_NiBoolData_Release(Inner* a_object);
};

void Object::NiPointer_NiBoolData_Release(Inner* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace ns_NiPointer_NiBoolData_Release

// @f4 0x142af1570
namespace ns_init_NiBoolData_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBoolData_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBoolData type by name.  src: STRING "NiBoolData"
void init_NiBoolData_ms_RTTI()
{
    NiRTTI_ctor(&NiBoolData_ms_RTTI, "NiBoolData", &NiObject_ms_RTTI);
}
}   // namespace ns_init_NiBoolData_ms_RTTI
