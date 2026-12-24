// Functions of gamebryo/corelibs/nianimation/NiColorData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "NiRefObject.h"

// @f4 0x141c1e530
namespace ns_NiColorData_LoadBinary {
// src: modding community (NiBinaryStream: Read is slot 5, the count so far at +8)
class ColorDataBinaryStream {
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03(); virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);   // slot 5

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its input stream at +0x398)
struct ColorDataStream {
    uint8_t unk000[0x398];
    ColorDataBinaryStream* input;   // 398
};

// src: modding community (NiStreamLoadBinary, inlined)
template <class T>
inline void ColorDataLoadBinary(ColorDataStream& stream, T& value)
{
    ColorDataBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

typedef void* (*ColorKeyLoader)(ColorDataStream& stream, uint32_t count);
extern ColorKeyLoader NiAnimationKey_ms_loaders_18[];   // NiAnimationKey's per-type key loaders

struct NiColorDataView;
void NiObject_LoadBinary(NiColorDataView* data, ColorDataStream& stream);                       // NiObject::LoadBinary
void NiColorData_ReplaceAnim(NiColorDataView* data, void* keys, uint32_t count, int32_t type);     // NiColorData::ReplaceAnim

// src: RTTI (.?AVNiColorData@@)
struct NiColorDataView {
    uint8_t unk00[8];
};

// src: RTTI (slot 27 of NiColorData's vtable) and Gamebryo (NiColorData::LoadBinary): the base object, the key count
// and, when there are keys, their type and the keys read by that type's loader.
void LoadBinary(NiColorDataView* data, ColorDataStream& stream)
{
    NiObject_LoadBinary(data, stream);
    uint32_t count;
    ColorDataLoadBinary(stream, count);
    if (count > 0) {
        int32_t type;
        ColorDataLoadBinary(stream, type);
        ColorKeyLoader loader = NiAnimationKey_ms_loaders_18[type];
        void* keys = loader(stream, count);
        NiColorData_ReplaceAnim(data, keys, count, type);
    }
}
}   // namespace ns_NiColorData_LoadBinary

// @f4 0x141c1e5e0
namespace ns_NiColorData_LinkObject {
void NiObject_LinkObject();

void NiColorData_LinkObject(void)
{
    NiObject_LinkObject();
    return;
}
}   // namespace ns_NiColorData_LinkObject

// @f4 0x141c1e5f0
namespace ns_NiColorData_RegisterStreamables {
void NiObject_RegisterStreamables();

void NiColorData_RegisterStreamables(void)
{
    NiObject_RegisterStreamables();
    return;
}
}   // namespace ns_NiColorData_RegisterStreamables

// @f4 0x141c1e600
namespace ns_NiColorData_SaveBinary {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class PairBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct PairStream {
    uint8_t unk000[0x398];
    PairBinaryStream* input;   // 398
    PairBinaryStream* output;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(PairStream& stream, T& value)
{
    PairBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(PairStream& stream, const T& value)
{
    PairBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

// src: modding community (Gamebryo NiAnimationKey: keys of one type saved through a per-type function)
struct NiColorDataSaveKey;
typedef void (*NiColorDataKeySave)(PairStream& stream, NiColorDataSaveKey* keys, unsigned int count);

extern NiColorDataKeySave NiAnimationKey_ms_saves_18[];  // the save function for each key type

// src: RTTI (.?AVNiColorData@@, a NiObject); fields from this function, names from the modding community (Gamebryo)
struct NiColorDataSaveView {
    void* vtable;
    void* unk08;
    uint32_t numKeys;         // 10
    uint32_t unk14;
    NiColorDataSaveKey* keys;     // 18
    int keyType;              // 20
};

void NiObject_SaveBinary(NiColorDataSaveView* data, PairStream& stream);  // NiObject::SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by NiColorData) and RTTI. Saves the key count and,
// when there are keys, the key type and the keys themselves.
void SaveBinary(NiColorDataSaveView* data, PairStream& stream)
{
    NiObject_SaveBinary(data, stream);
    PairSaveBinary(stream, data->numKeys);
    if (data->numKeys > 0) {
        PairSaveBinary(stream, data->keyType);
        NiAnimationKey_ms_saves_18[data->keyType](stream, data->keys, data->numKeys);
    }
}
}   // namespace ns_NiColorData_SaveBinary

// @f4 0x141c1e6b0
namespace ns_NiColorData_IsEqual {
typedef bool (*KeyEqual_141c1e6b0)(const void* left, const void* right);

// Key comparison functions, by key type.
extern KeyEqual_141c1e6b0 NiAnimationKey_ms_equals_18[];

// src: RTTI
class NiColorData
{
public:
    bool NiObject_IsEqual(NiColorData* other); // base class IsEqual
    bool NiColorData_IsEqual(NiColorData* other);

    uint64_t unk00;
    uint64_t unk08;
    uint32_t keyCount; // 0x10
    uint8_t* keys;     // 0x18
    int32_t  keyType;  // 0x20
    uint8_t  keySize;  // 0x24
};

// IsEqual: the same number, type and size of keys, each comparing equal.
bool NiColorData::NiColorData_IsEqual(NiColorData* other)
{
    if (!NiObject_IsEqual(other))
    {
        return false;
    }
    if (keyCount != other->keyCount || keyType != other->keyType || keySize != other->keySize)
    {
        return false;
    }
    KeyEqual_141c1e6b0 equal = NiAnimationKey_ms_equals_18[keyType];
    for (uint32_t i = 0; i < keyCount; ++i)
    {
        if (!equal(keys + keySize * i, other->keys + keySize * i))
        {
            return false;
        }
    }
    return true;
}
}   // namespace ns_NiColorData_IsEqual

// @f4 0x141c1e860
namespace ns_NiColorData_ReplaceAnim {
class NiColorData;
class NiColorKey;
namespace NiAnimationKey {
enum KeyType {};
}
class NiColorData {
public:
    void ReplaceAnim(NiColorKey * pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
};

extern uint8_t NiAnimationKey_ms_deletes_18;
extern uint8_t NiAnimationKey_ms_keysizes_18;

// src: PC_PDB_2019 0x141c1e860
void NiColorData::ReplaceAnim(NiColorKey * pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)pkKeys;
    uint32_t a3 = (uint32_t)eType;
    struct { uint8_t v; } w_NVar1;

    if (*(int64_t *)(self + 0x18) != 0) {
        (*(void (**)(int64_t))(&NiAnimationKey_ms_deletes_18 + (int64_t)*(int *)(self + 0x20) * 8))(*(int64_t *)(self + 0x18));
    }
    if (!((a1 == (uint8_t *)0x0) || (uiNumKeys == 0))) {
        w_NVar1.v = *(uint8_t *)(&NiAnimationKey_ms_keysizes_18 + (int)a3);
        *(uint32_t *)(self + 0x10) = uiNumKeys;
        *(uint8_t **)(self + 0x18) = a1;
        *(uint32_t *)(self + 0x20) = a3;
    }
    else {
        w_NVar1.v = (uint8_t)0x0;
        *(uint32_t *)(self + 0x10) = 0;
        *(uint64_t *)(self + 0x18) = 0;
        *(uint32_t *)(self + 0x20) = 0;
    }
    self[0x24] = w_NVar1.v;
    return;
}
}   // namespace ns_NiColorData_ReplaceAnim

// @f4 0x141c1e930
namespace ns_NiColorData_GuaranteeKeysAtStartAndEnd {
uint64_t NiAnimationKey_GuaranteeKeyAtStartAndEnd(uint32_t, uint32_t, uint64_t, uint64_t, float, float);

void NiColorData_GuaranteeKeysAtStartAndEnd(uint64_t arg1, float arg2, float arg3)
{
    uint64_t outputValue1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if (value1 <= 0) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0x20);
    outputValue1 = value2;
    NiAnimationKey_GuaranteeKeyAtStartAndEnd(3, value3, reinterpret_cast<uintptr_t>(&outputValue1), arg1 + 0x10, arg2, arg3);
    const uint64_t value6 = outputValue1;
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = value6;
    return;
}
}   // namespace ns_NiColorData_GuaranteeKeysAtStartAndEnd

// @f4 0x141c1e980
namespace ns_NiColorData_GetSequenceData {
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

extern "C" void NiObject_CreateDeepCopy(void*, void*, float, void*);
extern "C" void NiColorData_ReplaceAnim(void*, void*, int, int);
extern "C" void NiAnimationKey_CopySequence(int, int, void*, int, float, float, void*, void*);

void NiColorData_GetSequenceData(Object2* apArg1, float apArg2, float apArg3, Object3* apArg4)
{
    Object* tmp;
    int tmp2;
    void* tmp3;
    tmp = 0;
    NiObject_CreateDeepCopy(apArg1, &tmp, apArg3, apArg4);
    Object4* value8 = (Object4*)tmp;
    if (tmp != 0)
    {
        _InterlockedIncrement((long*)&tmp->m8);
    }
    if (apArg1->m10 != 0)
    {
        int value2 = apArg1->m10;
        void* value3 = apArg1->m18;
        int value4 = apArg1->m20;
        tmp3 = 0;
        tmp2 = 0;
        NiAnimationKey_CopySequence(3, value4, value3, value2, apArg2, apArg3, &tmp3, &tmp2);
        NiColorData_ReplaceAnim(value8, tmp3, tmp2, apArg1->m20);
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
        apArg4->m0 = (Object5*)value8;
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
    if (tmp != 0)
    {
        Object4* value12 = (Object4*)tmp;
        if (_InterlockedDecrement((long*)&tmp->m8) == 0)
        {
            value12->vf1();
        }
    }
}
}   // namespace ns_NiColorData_GetSequenceData

// @f4 0x141c1eab0
namespace ns_CreateNS_NiColorData_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiColorData_CreateObject();

void CreateNS_NiColorData_Create(void)
{
    NiColorData_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiColorData_Create

// @f4 0x141c1eb00
namespace ns_NiPointer_NiColorData_operator_assign_NiPointer_NiColorData {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_NiColorData_operator_assign_NiPointer_NiColorData(OwnedRef** destination, OwnedRef* const* source) {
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
}   // namespace ns_NiPointer_NiColorData_operator_assign_NiPointer_NiColorData

// @f4 0x142af0a60
namespace ns_init_NiColorData_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiColorData_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiColorData type by name.  src: STRING "NiColorData"
void init_NiColorData_ms_RTTI()
{
    NiRTTI_ctor(&NiColorData_ms_RTTI, "NiColorData", &NiObject_ms_RTTI);
}
}   // namespace ns_init_NiColorData_ms_RTTI
