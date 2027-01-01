// Functions of gamebryo/corelibs/nianimation/NiRotData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include <DirectXMath.h>
#include <stdint.h>
#include "types/NiRotKey.h"
#include "shared/NiAnimationKey.h"
#include "types/NiRTTI.h"
#include "shared/NiBinaryStream.h"

// @f4 0x141c44600  gamebryo/corelibs/nianimation/NiRotData.cpp:111
namespace ns_NiRotData_LoadBinary {
class NiBinaryStream {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual uint64_t DoRead(void* buffer, uint32_t size);

    uint64_t m_uiAbsoluteCurrentPos;
    uint64_t Read(void* apBuffer, uint32_t auiBytes)
    {
        const uint64_t uiBytes = DoRead(apBuffer, auiBytes);
        m_uiAbsoluteCurrentPos += uiBytes;
        return uiBytes;
    }
};

class NiStream {
public:
    uint64_t unk000[115];
    NiBinaryStream* m_pkIstr;
};

typedef void* (*MakeFunc)(NiStream*, uint32_t);
typedef void (*FillFunc)(void*, uint32_t, uint8_t);

// Per value type: element size, construct and fill functions.
extern uint8_t NiAnimationKey_ms_keysizes_12[];
extern MakeFunc NiAnimationKey_ms_loaders_12[];
extern FillFunc NiAnimationKey_ms_fillderived_12[];

void NiObject_LoadBinary(void* self, NiStream* stream);

struct NiRotData {
    uint64_t unk00, unk08, unk10, m_pkKeys;
    uint32_t m_eType;
    uint8_t m_ucKeySize;
};

// Takes over the data block.
void NiRotData_ReplaceAnim(NiRotData* value, void* data, int count, int type);

static inline void ReadBytes(NiStream* stream, void* buffer, uint32_t size)
{
    NiBinaryStream* r = stream->m_pkIstr;
    r->Read(buffer, size);
}

void NiRotData_LoadBinary(NiRotData* self, NiStream& stream)
{
    NiAnimationKey::KeyType eRotType;
    uint32_t uiNumKeys;

    NiObject_LoadBinary(self, &stream);
    ReadBytes(&stream, &uiNumKeys, 4);
    if (uiNumKeys > 0) {
        ReadBytes(&stream, &eRotType, 4);
        self->m_ucKeySize = NiAnimationKey_ms_keysizes_12[eRotType];
        MakeFunc pfnCreateFunc = NiAnimationKey_ms_loaders_12[eRotType];
        void* pkRotKeys = pfnCreateFunc(&stream, uiNumKeys);
        NiAnimationKey_ms_fillderived_12[eRotType](pkRotKeys, uiNumKeys, self->m_ucKeySize);
        NiRotData_ReplaceAnim(self, pkRotKeys, uiNumKeys, eRotType);
    }
}
}   // namespace ns_NiRotData_LoadBinary

// @f4 0x141c446d0  gamebryo/corelibs/nianimation/NiRotData.cpp:137
void NiObject_LinkObject();

void NiRotData_LinkObject(void)
{
    NiObject_LinkObject();
    return;
}

// @f4 0x141c446e0  gamebryo/corelibs/nianimation/NiRotData.cpp:142
void NiObject_RegisterStreamables();

void NiRotData_RegisterStreamables(void)
{
    NiObject_RegisterStreamables();
    return;
}

// @f4 0x141c446f0  gamebryo/corelibs/nianimation/NiRotData.cpp:147
// src: modding community (NiBinaryStream: DoRead is slot 5, DoWrite slot 6, both return the byte count; the count so far at +8)
class PairBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t DoWrite(const void* buffer, size_t bytes);  // slot 6

    uint64_t m_uiAbsoluteCurrentPos;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct PairStream {
    uint8_t unk000[0x398];
    PairBinaryStream* m_pkIstr;   // 398
    PairBinaryStream* m_pkOstr;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(PairStream& stream, T& value)
{
    PairBinaryStream* input = stream.m_pkIstr;
    input->m_uiAbsoluteCurrentPos += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(PairStream& stream, const T& value)
{
    PairBinaryStream* output = stream.m_pkOstr;
    reinterpret_cast<NiBinaryStream*>(output)->Write(&value, sizeof(T));
}

// src: modding community (Gamebryo NiAnimationKey: keys of one type saved through a per-type function)
struct NiRotDataSaveKey;
typedef void (*NiRotDataKeySave)(PairStream& stream, NiRotDataSaveKey* keys, unsigned int count);

extern NiRotDataKeySave NiAnimationKey_ms_saves_12[];  // the save function for each key type

// src: RTTI (.?AVNiRotData@@, a NiObject); fields from this function, names from the modding community (Gamebryo)
struct NiRotDataSaveView {
    void* vtable;
    void* unk08;
    uint32_t m_uiNumKeys;         // 10
    uint32_t unk14;
    NiRotDataSaveKey* m_pkKeys;     // 18
    int m_eType;              // 20
};

void NiObject_SaveBinary(NiRotDataSaveView* data, PairStream& stream);  // NiObject::SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by NiRotData) and RTTI. Saves the key count and,
// when there are keys, the key type and the keys themselves.
void SaveBinary(NiRotDataSaveView* data, PairStream& stream)
{
    NiObject_SaveBinary(data, stream);
    PairSaveBinary(stream, data->m_uiNumKeys);
    if (data->m_uiNumKeys > 0) {
        PairSaveBinary(stream, data->m_eType);
        NiAnimationKey_ms_saves_12[data->m_eType](stream, data->m_pkKeys, data->m_uiNumKeys);
    }
}

// @f4 0x141c447a0  gamebryo/corelibs/nianimation/NiRotData.cpp:163
// src: modding community (Gamebryo NiAnimationKey: keys of one type compared through a per-type function)
struct NiRotDataKey;
typedef bool (*NiRotDataKeyEqual)(const NiRotDataKey& key, const NiRotDataKey& other);

extern NiRotDataKeyEqual NiAnimationKey_ms_equals_12[];  // NiRotKey's equality function for each key type

// src: RTTI (.?AVNiRotData@@, a NiObject); fields from this function, names from the modding community (Gamebryo)
struct NiRotDataView {
    void* vtable;
    void* unk08;
    uint32_t m_uiNumKeys;    // 10
    uint32_t unk14;
    char* m_pkKeys;          // 18 numKeys keys of keySize bytes
    int m_eType;         // 20
    uint8_t m_ucKeySize;     // 24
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
    if (data->m_uiNumKeys != other->m_uiNumKeys || data->m_eType != other->m_eType || data->m_ucKeySize != other->m_ucKeySize) {
        return false;
    }
    NiRotDataKeyEqual pfnEqualFunc = NiAnimationKey_ms_equals_12[data->m_eType];
    for (unsigned int ui = 0; ui < data->m_uiNumKeys; ++ui) {
        if (!pfnEqualFunc(*GetKeyAt(data->m_pkKeys, ui, data->m_ucKeySize), *GetKeyAt(other->m_pkKeys, ui, data->m_ucKeySize))) {
            return false;
        }
    }
    return true;
}

// @f4 0x141c44900  gamebryo/corelibs/nianimation/NiRotData.cpp:25
namespace ns_NiRotData_ctor {
struct NiRotData
{
	void** pVtable;
	char pad08[0x8];
	unsigned int m_uiNumKeys;
	char pad14[0x4];
	unsigned __int64 m_pkKeys;
	unsigned int m_eType;
	unsigned char m_ucKeySize;
};
extern void* NiRotData_vftable[];
void NiObject_ctor(NiRotData* apThis);

NiRotData* NiRotData_ctor(NiRotData* apThis)
{
	NiObject_ctor(apThis);
	apThis->pVtable = NiRotData_vftable;
	apThis->m_uiNumKeys = 0;
	apThis->m_pkKeys = 0;
	apThis->m_eType = 0;
	apThis->m_ucKeySize = 0;
	return apThis;
}
}   // namespace ns_NiRotData_ctor

// @f4 0x141c44940  gamebryo/corelibs/nianimation/NiRotData.cpp:29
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
    NiRotKey* m_pkKeys;         // 0x18
    int m_eType;           // 0x20
};

NiRotData::~NiRotData() throw()
{
    if (m_pkKeys)
        NiAnimationKey_ms_deletes_12[m_eType](m_pkKeys);
}
}   // namespace ns_NiRotData_dtor

// @f4 0x141c44990  gamebryo/corelibs/nianimation/NiRotData.cpp:41
// src: PDB 1.10.155 name NiRotData::ReplaceAnim.
extern "C" unsigned char __ImageBase[];

typedef void (*Handler)(void*);

// A typed payload holder: hands the outgoing payload to the handler for its old
// type, then installs a new payload and refreshes the cached type flag.
struct TypedValue {
    void* vtable;       // 0x00
    uint64_t reserved;  // 0x08
    int m_uiNumKeys;          // 0x10
    void* m_pkKeys;         // 0x18
    int m_eType;           // 0x20
    uint8_t m_ucKeySize;       // 0x24

    void ReplaceAnim(void* a_data, int a_count, int a_type);
};

// description (ours): (fields 0x10/0x18/0x20/0x24 and a type-indexed handler table)
void TypedValue::ReplaceAnim(void* a_data, int a_count, int a_type) {
    unsigned char* base = __ImageBase;
    if (m_pkKeys)
        ((Handler*)(void*)&base[0x5c0b3c0])[m_eType](m_pkKeys);
    if (a_data && a_count) {
        m_ucKeySize = base[0x5c0b7ec + a_type];
        m_uiNumKeys = a_count;
        m_pkKeys = a_data;
        m_eType = a_type;
    } else {
        m_uiNumKeys = 0;
        m_pkKeys = 0;
        m_eType = 0;
        m_ucKeySize = 0;
    }
}

// @f4 0x141c44a60  gamebryo/corelibs/nianimation/NiRotData.cpp:74

// src: reasoned names for the key category and interpolation type.
enum class KeyContent : uint32_t {
    POSKEY = 1
};

enum class KeyType : uint32_t;

void NiAnimationKey_GuaranteeKeyAtStartAndEnd(KeyContent content, KeyType type, NiAnimationKey*& keys, uint32_t& keyCount,
                  float startTime, float endTime);

// src: RTTI for NiRotData. The fields reflect the rotation key count, storage and interpolation type.
class NiRotData : public NiObject {
public:
    void GuaranteeKeysAtStartAndEnd(float fStartTime, float fEndTime);

private:
    uint32_t m_uiNumKeys;
    NiRotKey* m_pkKeys;
    KeyType m_eType;
};

// src: reasoned name, forwards the rotation keys and time interval to the key adjustment routine.
void NiRotData::GuaranteeKeysAtStartAndEnd(float fStartTime, float fEndTime) {
    if (m_uiNumKeys > 0) {
        NiAnimationKey* pkKeys = m_pkKeys;
        NiAnimationKey_GuaranteeKeyAtStartAndEnd(KeyContent::POSKEY, m_eType, pkKeys, m_uiNumKeys, fStartTime, fEndTime);
        m_pkKeys = reinterpret_cast<NiRotKey*>(pkKeys);
    }
}

// @f4 0x141c44ab0  gamebryo/corelibs/nianimation/NiRotData.cpp:85
namespace ns_NiRotData_GetSequenceData {
struct NiRefObject;
struct NiRotData;
struct NiPointer_NiRotData;
struct Object4;
struct Object5;

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

class NiRotKey;
struct NiRotData
{
    uint8_t pad0[0x10];
    int m_uiNumKeys;
    uint8_t pad14[0x4];
    NiRotKey* m_pkKeys;
    int m_eType;
    void GetSequenceData(float apArg2, float apArg3, NiPointer_NiRotData* apArg4);
};

struct NiPointer_NiRotData
{
    Object5* m_pObject;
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
    virtual void* DeleteThis();
    int m_uiRefCount;
};

extern "C" void NiObject_CreateDeepCopy(NiRotData*, NiRefObject**, float, void*);
extern "C" void NiAnimationKey_CopySequence(int, int, void*, int, float, float, void*, void*);
extern "C" void NiRotData_ReplaceAnim(NiRefObject*, void*, int, int);

void NiRotData::GetSequenceData(float fStartTime, float fEndTime, NiPointer_NiRotData* apArg4)
{
    NiRefObject* spDeepCopy;
    unsigned int uiNewNumKeys;
    NiAnimationKey* pkNewKeys;
    (&spDeepCopy)[0] = 0;
    NiObject_CreateDeepCopy(this, &spDeepCopy, fEndTime, apArg4);
    NiRefObject* value8 = spDeepCopy;
    if (value8 != 0)
    {
        _InterlockedIncrement((long*)&value8->m_uiRefCount);
    }
    if (m_uiNumKeys != 0)
    {
        int value2 = m_uiNumKeys;
        void* value3 = m_pkKeys;
        int value4 = m_eType;
        (&pkNewKeys)[0] = 0;
        (&uiNewNumKeys)[0] = 0;
        NiAnimationKey_CopySequence(NiAnimationKey::ROTKEY, value4, value3, value2, fStartTime, fEndTime, &pkNewKeys, &uiNewNumKeys);
        NiRotData_ReplaceAnim(value8, pkNewKeys, uiNewNumKeys, m_eType);
    }
    if (apArg4->m_pObject != (void*)value8)
    {
        Object5* value10 = apArg4->m_pObject;
        if (value8 != 0)
        {
            void* value9 = apArg4->m_pObject;
            _InterlockedIncrement((long*)&value8->m_uiRefCount);
            value10 = (Object5*)value9;
        }
        (&apArg4->m_pObject)[0] = (Object5*)value8;
        if (value10 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value10->m_uiRefCount);
            if (count0 == 0)
            {
                value10->DeleteThis();
            }
        }
    }
    if (value8 != 0)
    {
        if (_InterlockedDecrement((long*)&value8->m_uiRefCount) == 0)
        {
            value8->DeleteThis();
        }
    }
    NiRefObject* value12 = spDeepCopy;
    if (value12 != 0)
    {
        if (_InterlockedDecrement((long*)&value12->m_uiRefCount) == 0)
        {
            value12->DeleteThis();
        }
    }
}
}   // namespace ns_NiRotData_GetSequenceData

// @f4 0x141c44be0  gamebryo/corelibs/nianimation/NiRotData.cpp:108
// Same code as 0x14019c020 (matched). Original name unknown.
void NiRotData_CreateObject();

void CreateNS_NiRotData_Create(void)
{
    NiRotData_CreateObject();
    return;
}

// @f4 0x141c44bf0
namespace ns_NiRotData_scalar_deleting_dtor {
extern const void* const NiRotData_vftable[];
extern const void* const NiRefObject_vftable[];

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern long NiRefObject_ms_uiObjects;
extern void (*NiAnimationKey_ms_deletes_12[])(void*);

class NiRotKey;
struct NiRotData
{
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    NiRotKey* m_pkKeys;
    int32_t m_eType;
};
void MemoryManager_UpdateInitState(void*,int*);
void MemoryManager_Deallocate(uint64_t* heap, NiRotData* object, int mode);

void* NiRotData_scalar_deleting_dtor(NiRotData* object, uint32_t flags)
{
    object->vtable = NiRotData_vftable;

    if (object->m_pkKeys)
    {
        int index = object->m_eType;
        NiAnimationKey_ms_deletes_12[index](object->m_pkKeys);
    }

    object->vtable = NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState((void*)(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(reinterpret_cast<uint64_t*>(&MemoryManager_Instance_cbuffer), object, 0);
    }

    return object;
}
}   // namespace ns_NiRotData_scalar_deleting_dtor

// @f4 0x141c44c80  gamebryo/corelibs/nianimation/NiRotData.h:32
namespace ns_NiRotData_GetRTTI {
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

// @f4 0x142af1c40  gamebryo/corelibs/nianimation/NiRotData.cpp:20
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
