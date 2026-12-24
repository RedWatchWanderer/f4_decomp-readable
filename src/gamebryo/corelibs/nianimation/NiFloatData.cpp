// Functions of gamebryo/corelibs/nianimation/NiFloatData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x141c1d250
namespace ns_NiFloatData_LoadBinary {
class StreamReader_141c1d250 {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual uint64_t Read(void* buffer, uint32_t size);

    uint64_t unk08;
};

class Stream_141c1d250 {
public:
    uint64_t unk000[115];
    StreamReader_141c1d250* reader;
};

typedef void* (*MakeFunc_141c1d250)(Stream_141c1d250*, uint32_t);
typedef void (*FillFunc_141c1d250)(void*, uint32_t, uint8_t);

// Per value type: element size, construct and fill functions.
extern uint8_t NiAnimationKey_ms_keysizes[];
extern MakeFunc_141c1d250 NiAnimationKey_ms_loaders[];
extern FillFunc_141c1d250 NiAnimationKey_ms_fillderived[];

void NiObject_LoadBinary(void* self, Stream_141c1d250* stream);

struct Value_141c1d250 {
    uint64_t unk00, unk08, unk10, unk18;
    uint32_t unk20;
    uint8_t unk24;
};

// Takes over the data block.
void NiFloatData_ReplaceAnim(Value_141c1d250* value, void* data, int count, int type);

static inline void ReadBytes_141c1d250(Stream_141c1d250* stream, void* buffer, uint32_t size)
{
    StreamReader_141c1d250* r = stream->reader;
    r->unk08 += r->Read(buffer, size);
}

void NiFloatData_LoadBinary(Value_141c1d250* self, Stream_141c1d250* stream)
{
    int type;
    uint32_t count;

    NiObject_LoadBinary(self, stream);
    ReadBytes_141c1d250(stream, &count, 4);
    if (count > 0) {
        ReadBytes_141c1d250(stream, &type, 4);
        self->unk24 = NiAnimationKey_ms_keysizes[type];
        MakeFunc_141c1d250 make = NiAnimationKey_ms_loaders[type];
        void* data = make(stream, count);
        NiAnimationKey_ms_fillderived[type](data, count, self->unk24);
        NiFloatData_ReplaceAnim(self, data, count, type);
    }
}
}   // namespace ns_NiFloatData_LoadBinary

// @f4 0x141c1d320
namespace ns_NiFloatData_LinkObject {
void NiObject_LinkObject();

void NiFloatData_LinkObject(void)
{
    NiObject_LinkObject();
    return;
}
}   // namespace ns_NiFloatData_LinkObject

// @f4 0x141c1d330
namespace ns_NiFloatData_RegisterStreamables {
void NiObject_RegisterStreamables();

void NiFloatData_RegisterStreamables(void)
{
    NiObject_RegisterStreamables();
    return;
}
}   // namespace ns_NiFloatData_RegisterStreamables

// @f4 0x141c1d340
namespace ns_NiFloatData_SaveBinary {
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
struct NiFloatDataSaveKey;
typedef void (*NiFloatDataKeySave)(PairStream& stream, NiFloatDataSaveKey* keys, unsigned int count);

extern NiFloatDataKeySave NiAnimationKey_ms_saves[];  // the save function for each key type

// src: RTTI (.?AVNiFloatData@@, a NiObject); fields from this function, names from the modding community (Gamebryo)
struct NiFloatDataSaveView {
    void* vtable;
    void* unk08;
    uint32_t numKeys;         // 10
    uint32_t unk14;
    NiFloatDataSaveKey* keys;     // 18
    int keyType;              // 20
};

void NiObject_SaveBinary(NiFloatDataSaveView* data, PairStream& stream);  // NiObject::SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by NiFloatData) and RTTI. Saves the key count and,
// when there are keys, the key type and the keys themselves.
void SaveBinary(NiFloatDataSaveView* data, PairStream& stream)
{
    NiObject_SaveBinary(data, stream);
    PairSaveBinary(stream, data->numKeys);
    if (data->numKeys > 0) {
        PairSaveBinary(stream, data->keyType);
        NiAnimationKey_ms_saves[data->keyType](stream, data->keys, data->numKeys);
    }
}
}   // namespace ns_NiFloatData_SaveBinary

// @f4 0x141c1d3f0
namespace ns_NiFloatData_IsEqual {
// src: modding community (Gamebryo NiAnimationKey: keys of one type compared through a per-type function)
struct NiFloatDataKey;
typedef bool (*NiFloatDataKeyEqual)(const NiFloatDataKey& key, const NiFloatDataKey& other);

extern NiFloatDataKeyEqual NiAnimationKey_ms_equals[];  // NiFloatKey's equality function for each key type

// src: RTTI (.?AVNiFloatData@@, a NiObject); fields from this function, names from the modding community (Gamebryo)
struct NiFloatDataView {
    void* vtable;
    void* unk08;
    uint32_t numKeys;    // 10
    uint32_t unk14;
    char* keys;          // 18 numKeys keys of keySize bytes
    int keyType;         // 20
    uint8_t keySize;     // 24
};

bool NiObject_IsEqual(NiFloatDataView* data, NiFloatDataView* other);  // NiObject::IsEqual

// src: modding community (Gamebryo NiAnimationKey::GetKeyAt, inlined)
inline NiFloatDataKey* GetKeyAt(char* keys, unsigned int index, uint8_t keySize)
{
    return reinterpret_cast<NiFloatDataKey*>(keys + index * keySize);
}

// src: modding community (NiObject::IsEqual, slot 31, overridden by NiFloatData) and RTTI. Equal when the base part,
// the key count, key type and key size agree and every key compares equal with the type's function.
bool IsEqual(NiFloatDataView* data, NiFloatDataView* other)
{
    if (!NiObject_IsEqual(data, other)) {
        return false;
    }
    if (data->numKeys != other->numKeys || data->keyType != other->keyType || data->keySize != other->keySize) {
        return false;
    }
    NiFloatDataKeyEqual equal = NiAnimationKey_ms_equals[data->keyType];
    for (unsigned int i = 0; i < data->numKeys; ++i) {
        if (!equal(*GetKeyAt(data->keys, i, data->keySize), *GetKeyAt(other->keys, i, data->keySize))) {
            return false;
        }
    }
    return true;
}
}   // namespace ns_NiFloatData_IsEqual

// @f4 0x141c1d5a0
namespace ns_NiFloatData_ReplaceAnim {
class NiFloatData;
class NiFloatKey;
namespace NiAnimationKey {
enum KeyType {};
}
class NiFloatData {
public:
    void ReplaceAnim(NiFloatKey * pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
};

extern uint8_t NiAnimationKey_ms_deletes;
extern uint8_t NiAnimationKey_ms_keysizes;

// src: PC_PDB_2019 0x141c1d5a0
void NiFloatData::ReplaceAnim(NiFloatKey * pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)pkKeys;
    uint32_t a3 = (uint32_t)eType;
    struct { uint8_t v; } w_NVar1;

    if (*(int64_t *)(self + 0x18) != 0) {
        (*(void (**)(int64_t))(&NiAnimationKey_ms_deletes + (int64_t)*(int *)(self + 0x20) * 8))(*(int64_t *)(self + 0x18));
    }
    if (!(((a1 == (uint8_t *)0x0) || (uiNumKeys == 0)) || (a3 == 0))) {
        w_NVar1.v = *(uint8_t *)(&NiAnimationKey_ms_keysizes + (int)a3);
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
}   // namespace ns_NiFloatData_ReplaceAnim

// @f4 0x141c1d640
namespace ns_NiFloatData_SetAnim {
// NiFloatData_SetAnim: conditionally initializes fields at +0x10, +0x18, +0x20, +0x24.
// If any of rdx, r8d, r9d is zero, zero all four fields; otherwise set them from the args.
// field24 is looked up from a byte table at NiAnimationKey_ms_keysizes using r9d as index.
// src: reasoned from the conditional field stores (test/je pattern) and the table lookup.

struct LumRecord {
    uint8_t pad[0x10];
    uint32_t field10;
    uint8_t pad2[4];
    uint64_t field18;
    uint32_t field20;
    uint8_t field24;
};

extern uint8_t NiAnimationKey_ms_keysizes[];

void NiFloatData_SetAnim(LumRecord* record, uint64_t value, uint32_t index, uint32_t count)
{
    if (value != 0 && index != 0 && count != 0) {
        uint8_t lookup = NiAnimationKey_ms_keysizes[(int32_t)count];
        record->field24 = lookup;
        record->field10 = index;
        record->field18 = value;
        record->field20 = count;
    } else {
        record->field10 = 0;
        record->field18 = 0;
        record->field20 = 0;
        record->field24 = 0;
    }
}
}   // namespace ns_NiFloatData_SetAnim

// @f4 0x141c1d690
namespace ns_NiFloatData_GuaranteeKeysAtStartAndEnd {
// A released-entry queue: a count, a slot word and a flags word.
struct ReleaseQueue
{
    uint32_t unk00;   // 0x00
    uint32_t unk04;   // 0x04
    uint32_t unk08;   // 0x08
    uint32_t unk0c;   // 0x0c
    uint32_t count;   // 0x10
    uint32_t unk14;   // 0x14
    uint64_t slot;    // 0x18
    uint32_t flags;   // 0x20
};

// Rebuilds the queue payload; the two floats are passed on the stack.
void NiAnimationKey_GuaranteeKeyAtStartAndEnd(uint32_t a1, uint32_t a2, uint64_t* slot, uint32_t* count, float f1, float f2);

// Rewrites the queue slot when the queue still holds entries.
void NiFloatData_GuaranteeKeysAtStartAndEnd(ReleaseQueue* queue, float first, float second)
{
    if (queue->count > 0)
    {
        uint64_t slot = queue->slot;
        NiAnimationKey_GuaranteeKeyAtStartAndEnd(0, queue->flags, &slot, &queue->count, first, second);
        queue->slot = slot;
    }
}
}   // namespace ns_NiFloatData_GuaranteeKeysAtStartAndEnd

// @f4 0x141c1d6e0
namespace ns_NiFloatData_GetSequenceData {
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

void* NiObject_CreateDeepCopy(void*, void*, float, void*);
void* NiFloatData_ReplaceAnim(void*, void*, int, int);
void* NiAnimationKey_CopySequence(int, int, void*, int, float, float, void*, void*);

void NiFloatData_GetSequenceData(Object2* apArg1, float apArg2, float apArg3, Object3* apArg4)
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
        NiAnimationKey_CopySequence(0, value4, value3, value2, apArg2, apArg3, &tmp3, &tmp2);
        NiFloatData_ReplaceAnim(value8, tmp3, tmp2, apArg1->m20);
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
    Object* value12 = tmp;
    if (value12 != 0)
    {
        if (_InterlockedDecrement((long*)&value12->m8) == 0)
        {
            value12->vf1();
        }
    }
}
}   // namespace ns_NiFloatData_GetSequenceData

// @f4 0x141c1d810
namespace ns_CreateNS_NiFloatData_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiFloatData_CreateObject();

void CreateNS_NiFloatData_Create(void)
{
    NiFloatData_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiFloatData_Create

// @f4 0x141c1d820
namespace ns_NiBinaryStreamLoadEnum_NiAnimationKey_KeyType {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Read(void* apBuffer, unsigned int auiSize);
	virtual __int64 Write(const void* apBuffer, unsigned int auiSize);
	__int64 iPos;
};

void NiBinaryStreamLoadEnum_NiAnimationKey_KeyType(Stream* apThis, void* apValue)
{
	apThis->iPos += apThis->Read(apValue, 4);
}
}   // namespace ns_NiBinaryStreamLoadEnum_NiAnimationKey_KeyType

// @f4 0x141c1d840
namespace ns_NiBinaryStreamSaveEnum_NiAnimationKey_KeyType {
struct PositionTrackingStream141c1d840 {
    typedef size_t (*Transfer)(PositionTrackingStream141c1d840*, void*, size_t);

    const Transfer* dispatch;
    size_t position;
};

// src: reasoned name from transferring four bytes and advancing by the actual transfer count.
void TransferStreamWord_141c1d840(PositionTrackingStream141c1d840* stream, void* buffer)
{
    const size_t transferred = stream->dispatch[6](stream, buffer, 4);
    stream->position += transferred;
}
}   // namespace ns_NiBinaryStreamSaveEnum_NiAnimationKey_KeyType

// @f4 0x141c1d860
namespace ns_NiStreamLoadEnum_NiAnimationKey_KeyType {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Read(void* apBuffer, unsigned int auiSize);
	virtual __int64 Write(const void* apBuffer, unsigned int auiSize);
	__int64 iPos;
};

void NiStreamLoadEnum_NiAnimationKey_KeyType(char* apThis, void* apValue)
{
	Stream* pStream = *reinterpret_cast<Stream**>(apThis + 0x398);
	pStream->iPos += pStream->Read(apValue, 4);
}
}   // namespace ns_NiStreamLoadEnum_NiAnimationKey_KeyType

// @f4 0x141c1d890
namespace ns_NiStreamSaveEnum_NiAnimationKey_KeyType {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual uint64_t unknown030(void* context, int count);
    uint64_t total;
};

struct Object
{
    uint8_t unknown000[0x3a0];
    VirtualObject* unknown3a0;
};

void NiStreamSaveEnum_NiAnimationKey_KeyType(Object* object, void* context)
{
    VirtualObject* vo = object->unknown3a0;
    uint64_t value = vo->unknown030(context, 4);
    vo->total += value;
}
}   // namespace ns_NiStreamSaveEnum_NiAnimationKey_KeyType

// @f4 0x141c1d900
namespace ns_NiPointer_NiFloatData_operator_assign_NiPointer_NiFloatData {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_NiFloatData_operator_assign_NiPointer_NiFloatData(OwnedRef** destination, OwnedRef* const* source) {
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
}   // namespace ns_NiPointer_NiFloatData_operator_assign_NiPointer_NiFloatData

// @f4 0x142af0a20
namespace ns_init_NiFloatData_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiFloatData_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiFloatData type by name.  src: STRING "NiFloatData"
void init_NiFloatData_ms_RTTI()
{
    NiRTTI_ctor(&NiFloatData_ms_RTTI, "NiFloatData", &NiObject_ms_RTTI);
}
}   // namespace ns_init_NiFloatData_ms_RTTI
