// Functions of gamebryo/corelibs/nianimation/NiRotData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include <DirectXMath.h>
#include <stdint.h>

// @f4 0x141c44600
namespace ns_NiRotData_LoadBinary {
class StreamReader {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual uint64_t Read(void* buffer, uint32_t size);

    uint64_t unk08;
};

class Stream {
public:
    uint64_t unk000[115];
    StreamReader* reader;
};

typedef void* (*MakeFunc)(Stream*, uint32_t);
typedef void (*FillFunc)(void*, uint32_t, uint8_t);

// Per value type: element size, construct and fill functions.
extern uint8_t NiAnimationKey_ms_keysizes_12[];
extern MakeFunc NiAnimationKey_ms_loaders_12[];
extern FillFunc NiAnimationKey_ms_fillderived_12[];

void NiObject_LoadBinary(void* self, Stream* stream);

struct Value {
    uint64_t unk00, unk08, unk10, unk18;
    uint32_t unk20;
    uint8_t unk24;
};

// Takes over the data block.
void NiRotData_ReplaceAnim(Value* value, void* data, int count, int type);

static inline void ReadBytes(Stream* stream, void* buffer, uint32_t size)
{
    StreamReader* r = stream->reader;
    r->unk08 += r->Read(buffer, size);
}

void NiRotData_LoadBinary(Value* self, Stream* stream)
{
    int type;
    uint32_t count;

    NiObject_LoadBinary(self, stream);
    ReadBytes(stream, &count, 4);
    if (count > 0) {
        ReadBytes(stream, &type, 4);
        self->unk24 = NiAnimationKey_ms_keysizes_12[type];
        MakeFunc make = NiAnimationKey_ms_loaders_12[type];
        void* data = make(stream, count);
        NiAnimationKey_ms_fillderived_12[type](data, count, self->unk24);
        NiRotData_ReplaceAnim(self, data, count, type);
    }
}
}   // namespace ns_NiRotData_LoadBinary

// @f4 0x141c446d0
namespace ns_NiRotData_LinkObject {
void NiObject_LinkObject();

void NiRotData_LinkObject(void)
{
    NiObject_LinkObject();
    return;
}
}   // namespace ns_NiRotData_LinkObject

// @f4 0x141c446e0
namespace ns_NiRotData_RegisterStreamables {
void NiObject_RegisterStreamables();

void NiRotData_RegisterStreamables(void)
{
    NiObject_RegisterStreamables();
    return;
}
}   // namespace ns_NiRotData_RegisterStreamables

// @f4 0x141c446f0
namespace ns_NiRotData_SaveBinary {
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
struct NiRotDataSaveKey;
typedef void (*NiRotDataKeySave)(PairStream& stream, NiRotDataSaveKey* keys, unsigned int count);

extern NiRotDataKeySave NiAnimationKey_ms_saves_12[];  // the save function for each key type

// src: RTTI (.?AVNiRotData@@, a NiObject); fields from this function, names from the modding community (Gamebryo)
struct NiRotDataSaveView {
    void* vtable;
    void* unk08;
    uint32_t numKeys;         // 10
    uint32_t unk14;
    NiRotDataSaveKey* keys;     // 18
    int keyType;              // 20
};

void NiObject_SaveBinary(NiRotDataSaveView* data, PairStream& stream);  // NiObject::SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by NiRotData) and RTTI. Saves the key count and,
// when there are keys, the key type and the keys themselves.
void SaveBinary(NiRotDataSaveView* data, PairStream& stream)
{
    NiObject_SaveBinary(data, stream);
    PairSaveBinary(stream, data->numKeys);
    if (data->numKeys > 0) {
        PairSaveBinary(stream, data->keyType);
        NiAnimationKey_ms_saves_12[data->keyType](stream, data->keys, data->numKeys);
    }
}
}   // namespace ns_NiRotData_SaveBinary

// @f4 0x141c447a0
namespace ns_NiRotData_IsEqual {
// src: modding community (Gamebryo NiAnimationKey: keys of one type compared through a per-type function)
struct NiRotDataKey;
typedef bool (*NiRotDataKeyEqual)(const NiRotDataKey& key, const NiRotDataKey& other);

extern NiRotDataKeyEqual NiAnimationKey_ms_equals_12[];  // NiRotKey's equality function for each key type

// src: RTTI (.?AVNiRotData@@, a NiObject); fields from this function, names from the modding community (Gamebryo)
struct NiRotDataView {
    void* vtable;
    void* unk08;
    uint32_t numKeys;    // 10
    uint32_t unk14;
    char* keys;          // 18 numKeys keys of keySize bytes
    int keyType;         // 20
    uint8_t keySize;     // 24
};

bool NiObject_IsEqual(NiRotDataView* data, NiRotDataView* other);  // NiObject::IsEqual

// src: modding community (Gamebryo NiAnimationKey::GetKeyAt, inlined)
inline NiRotDataKey* GetKeyAt(char* keys, unsigned int index, uint8_t keySize)
{
    return reinterpret_cast<NiRotDataKey*>(keys + index * keySize);
}

// src: modding community (NiObject::IsEqual, slot 31, overridden by NiRotData) and RTTI. Equal when the base part,
// the key count, key type and key size agree and every key compares equal with the type's function.
bool IsEqual(NiRotDataView* data, NiRotDataView* other)
{
    if (!NiObject_IsEqual(data, other)) {
        return false;
    }
    if (data->numKeys != other->numKeys || data->keyType != other->keyType || data->keySize != other->keySize) {
        return false;
    }
    NiRotDataKeyEqual equal = NiAnimationKey_ms_equals_12[data->keyType];
    for (unsigned int i = 0; i < data->numKeys; ++i) {
        if (!equal(*GetKeyAt(data->keys, i, data->keySize), *GetKeyAt(other->keys, i, data->keySize))) {
            return false;
        }
    }
    return true;
}
}   // namespace ns_NiRotData_IsEqual

// @f4 0x141c44900
namespace ns_NiRotData_ctor {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned int u10;
	char pad14[0x4];
	unsigned __int64 u18;
	unsigned int u20;
	unsigned char u24;
};
extern void* NiRotData_vftable[];
void NiObject_ctor(Object* apThis);

Object* NiRotData_ctor(Object* apThis)
{
	NiObject_ctor(apThis);
	apThis->pVtable = NiRotData_vftable;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u24 = 0;
	return apThis;
}
}   // namespace ns_NiRotData_ctor

// @f4 0x141c44940
namespace ns_NiRotData_dtor {
extern volatile long NiRefObject_ms_uiObjects;   // live NiRefObject count
extern void (*NiAnimationKey_ms_deletes_12[])(void*);   // per-type free functions

// src: RTTI (vtable ??_7NiRefObject@@6B@)
class NiRefObject
{
public:
    virtual ~NiRefObject() throw() { _InterlockedDecrement(&NiRefObject_ms_uiObjects); }
    virtual void DeleteThis() throw();

    volatile long refCount;   // 0x08
};

// src: RTTI (vtable ??_7NiRotData@@6B@)
class NiRotData : public NiRefObject
{
public:
    virtual ~NiRotData() throw();

    uint64_t pad10;
    void* data;         // 0x18
    int type;           // 0x20
};

NiRotData::~NiRotData() throw()
{
    if (data)
        NiAnimationKey_ms_deletes_12[type](data);
}
}   // namespace ns_NiRotData_dtor

// @f4 0x141c44990
namespace ns_NiRotData_ReplaceAnim {
extern "C" unsigned char __ImageBase[];

typedef void (*Handler)(void*);

// A typed payload holder: hands the outgoing payload to the handler for its old
// type, then installs a new payload and refreshes the cached type flag.
struct TypedValue {
    void* vtable;       // 0x00
    uint64_t reserved;  // 0x08
    int count;          // 0x10
    void* data;         // 0x18
    int type;           // 0x20
    uint8_t flag;       // 0x24

    void assign(void* a_data, int a_count, int a_type);
};

// src: reasoned name (fields 0x10/0x18/0x20/0x24 and a type-indexed handler table)
void TypedValue::assign(void* a_data, int a_count, int a_type) {
    unsigned char* base = __ImageBase;
    if (data)
        ((Handler*)(void*)&base[0x5c0b3c0])[type](data);
    if (a_data && a_count) {
        flag = base[0x5c0b7ec + a_type];
        count = a_count;
        data = a_data;
        type = a_type;
    } else {
        count = 0;
        data = 0;
        type = 0;
        flag = 0;
    }
}
}   // namespace ns_NiRotData_ReplaceAnim

// @f4 0x141c44a60
namespace ns_NiRotData_GuaranteeKeysAtStartAndEnd {
class NiAnimationKey;
class NiRotKey;

// src: reasoned names for the key category and interpolation type.
enum class KeyContent : uint32_t {
    Rotation = 1
};

enum class KeyType : uint32_t;

void NiAnimationKey_GuaranteeKeyAtStartAndEnd(KeyContent content, KeyType type, NiAnimationKey*& keys, uint32_t& keyCount,
                  float startTime, float endTime);

// src: RTTI for NiRotData. The fields reflect the rotation key count, storage and interpolation type.
class NiRotData : public NiObject {
public:
    void GuaranteeKeysAtStartAndEnd(float startTime, float endTime);

private:
    uint32_t keyCount;
    NiRotKey* keys;
    KeyType keyType;
};

// src: reasoned name, forwards the rotation keys and time interval to the key adjustment routine.
void NiRotData::GuaranteeKeysAtStartAndEnd(float startTime, float endTime) {
    if (keyCount > 0) {
        NiAnimationKey* adjustedKeys = reinterpret_cast<NiAnimationKey*>(keys);
        NiAnimationKey_GuaranteeKeyAtStartAndEnd(KeyContent::Rotation, keyType, adjustedKeys, keyCount, startTime, endTime);
        keys = reinterpret_cast<NiRotKey*>(adjustedKeys);
    }
}
}   // namespace ns_NiRotData_GuaranteeKeysAtStartAndEnd

// @f4 0x141c44ab0
namespace ns_NiRotData_GetSequenceData {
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

extern "C" void NiObject_CreateDeepCopy(Object2*, Object**, float, void*);
extern "C" void NiAnimationKey_CopySequence(int, int, void*, int, float, float, void*, void*);
extern "C" void NiRotData_ReplaceAnim(Object*, void*, int, int);

void NiRotData_GetSequenceData(Object2* apArg1, float apArg2, float apArg3, Object3* apArg4)
{
    Object* tmp;
    int tmp2;
    void* tmp3;
    (&tmp)[0] = 0;
    NiObject_CreateDeepCopy(apArg1, &tmp, apArg3, apArg4);
    Object* value8 = tmp;
    if (value8 != 0)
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
        NiAnimationKey_CopySequence(2, value4, value3, value2, apArg2, apArg3, &tmp3, &tmp2);
        NiRotData_ReplaceAnim(value8, tmp3, tmp2, apArg1->m20);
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
}   // namespace ns_NiRotData_GetSequenceData

// @f4 0x141c44be0
namespace ns_CreateNS_NiRotData_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiRotData_CreateObject();

void CreateNS_NiRotData_Create(void)
{
    NiRotData_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiRotData_Create

// @f4 0x141c44bf0
namespace ns_NiRotData_scalar_deleting_dtor {
extern const void* const NiRotData_vftable[];
extern const void* const NiRefObject_vftable[];

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern long NiRefObject_ms_uiObjects;
extern void (*NiAnimationKey_ms_deletes_12[])(void*);

struct RotData
{
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
    int32_t callbackIndex;
};
void MemoryManager_UpdateInitState(void*,int*);
void MemoryManager_Deallocate(uint64_t* heap, RotData* object, int mode);

void* NiRotData_scalar_deleting_dtor(RotData* object, uint32_t flags)
{
    object->vtable = NiRotData_vftable;

    if (object->unk18)
    {
        int index = object->callbackIndex;
        NiAnimationKey_ms_deletes_12[index](object->unk18);
    }

    object->vtable = NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState((void*)(reinterpret_cast<uint64_t*>(&MemoryManager_Instance_cbuffer)), &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(reinterpret_cast<uint64_t*>(&MemoryManager_Instance_cbuffer), object, 0);
    }

    return object;
}
}   // namespace ns_NiRotData_scalar_deleting_dtor

// @f4 0x141c44c80
namespace ns_NiRotData_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiRotData_ms_RTTI;

class NiRotData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiRotData::GetRTTI() const
{
    return &NiRotData_ms_RTTI;
}
}   // namespace ns_NiRotData_GetRTTI

// @f4 0x142af1c40
namespace ns_init_NiRotData_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiRotData_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiRotData type by name.  src: STRING "NiRotData"
void init_NiRotData_ms_RTTI()
{
    NiRTTI_ctor(&NiRotData_ms_RTTI, "NiRotData", &NiObject_ms_RTTI);
}
}   // namespace ns_init_NiRotData_ms_RTTI
