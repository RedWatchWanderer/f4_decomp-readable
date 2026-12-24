// Functions of gamebryo/corelibs/nimain/NiIntegersExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x141bc44a0
namespace ns_NiIntegersExtraData_CopyMembers {
void* NiMalloc_uint64(size_t size);

struct IndexedData {
    void NiIntegersExtraData_CopyMembers(IndexedData* copy);

    uint8_t unk00[0x18];
    uint32_t count;
    uint32_t unk1c;
    uint32_t* indices;
};

void NiExtraData_CopyMembers(IndexedData* data, IndexedData* copy);

// Copies the base part, then duplicates the index array into copy.
void IndexedData::NiIntegersExtraData_CopyMembers(IndexedData* copy) {
    NiExtraData_CopyMembers(this, copy);
    if (indices && count) {
        copy->count = count;
        copy->indices = static_cast<uint32_t*>(NiMalloc_uint64(static_cast<size_t>(count) * sizeof(uint32_t)));
        for (uint32_t i = 0; i < count; ++i) {
            copy->indices[i] = indices[i];
        }
    } else {
        copy->indices = 0;
        copy->count = 0;
    }
}
}   // namespace ns_NiIntegersExtraData_CopyMembers

// @f4 0x141bc4530
namespace ns_NiIntegersExtraData_LoadBinary {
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

void* NiMalloc_uint64(size_t size);  // NiMalloc (engine heap)

// src: RTTI (.?AVNiIntegersExtraData@@); the array this function loads (count and data)
struct NiIntegersExtraDataLoadView {
    void* vtable;
    void* unk08;
    void* unk10;
    uint32_t count;  // 18
    uint32_t unk1C;
    int32_t* data;   // 20
};

void NiExtraData_LoadBinary(NiIntegersExtraDataLoadView* data, PairStream& stream);  // NiExtraData::LoadBinary

// src: modding community (NiObject::LoadBinary, slot 27, overridden by NiIntegersExtraData) and RTTI. Loads the base part and
// the element count, then allocates and reads the elements (no block for an empty array).
void LoadBinary(NiIntegersExtraDataLoadView* data, PairStream& stream)
{
    NiExtraData_LoadBinary(data, stream);
    PairLoadBinary(stream, data->count);
    if (data->count) {
        data->data = static_cast<int32_t*>(NiMalloc_uint64(data->count * sizeof(int32_t)));
        PairBinaryStream* input = stream.input;
        input->bytesDone += input->Read(data->data, data->count * sizeof(int32_t));
    } else {
        data->data = 0;
    }
}
}   // namespace ns_NiIntegersExtraData_LoadBinary

// @f4 0x141bc45d0
namespace ns_NiIntegersExtraData_LinkObject {
void NiExtraData_LinkObject();

void NiIntegersExtraData_LinkObject(void)
{
    NiExtraData_LinkObject();
    return;
}
}   // namespace ns_NiIntegersExtraData_LinkObject

// @f4 0x141bc45e0
namespace ns_NiIntegersExtraData_RegisterStreamables {
void NiExtraData_RegisterStreamables();

void NiIntegersExtraData_RegisterStreamables(void)
{
    NiExtraData_RegisterStreamables();
    return;
}
}   // namespace ns_NiIntegersExtraData_RegisterStreamables

// @f4 0x141bc45f0
namespace ns_NiIntegersExtraData_SaveBinary {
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

// src: modding community (NiStreamSaveBinary for an array, inlined: one Write of the whole block)
template <class T>
inline void PairSaveBinaryArray(PairStream& stream, const T* values, uint32_t count)
{
    PairBinaryStream* output = stream.output;
    output->bytesDone += output->Write(values, static_cast<uint32_t>(sizeof(T)) * count);
}

// src: RTTI (.?AVNiIntegersExtraData@@); the array this function saves (count and data)
struct NiIntegersExtraDataArrayView {
    void* vtable;
    void* unk08;
    void* unk10;
    uint32_t count;  // 18
    uint32_t unk1C;
    int32_t* data;   // 20
};

void NiExtraData_SaveBinary(NiIntegersExtraDataArrayView* data, PairStream& stream);  // NiExtraData::SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by NiIntegersExtraData) and RTTI. Saves the base part, the
// element count, then the elements in one block.
void SaveBinary(NiIntegersExtraDataArrayView* data, PairStream& stream)
{
    NiExtraData_SaveBinary(data, stream);
    PairSaveBinary(stream, data->count);
    PairSaveBinaryArray(stream, data->data, data->count);
}
}   // namespace ns_NiIntegersExtraData_SaveBinary

// @f4 0x141bc4670
namespace ns_NiIntegersExtraData_IsEqual {
// src: RTTI (NiIntegersExtraData) and Gamebryo's NiIntegersExtraData::IsEqual: equal when the other object exists,
// has the same number of integers, and both arrays are missing or hold the same values.

class NiObject
{
public:
    virtual void Unk00();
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
    virtual bool IsEqual(NiObject* pObject);   // slot 31
};

// src: RTTI (NiIntegersExtraData)
class NiIntegersExtraData : public NiObject
{
public:
    virtual bool IsEqual(NiObject* pObject);

    char unk08[0x18 - 0x08];
    uint32_t m_uiSize;   // 18
    int32_t* m_piValue;  // 20
};

bool NiIntegersExtraData::IsEqual(NiObject* pObject)
{
    if (!pObject)
        return false;

    NiIntegersExtraData* pExtra = (NiIntegersExtraData*)pObject;

    if (m_uiSize != pExtra->m_uiSize)
        return false;

    if ((m_piValue && !pExtra->m_piValue) || (!m_piValue && pExtra->m_piValue))
        return false;

    if (m_piValue) {
        for (uint32_t i = 0; i < m_uiSize; i++) {
            if (m_piValue[i] != pExtra->m_piValue[i])
                return false;
        }
    }

    return true;
}
}   // namespace ns_NiIntegersExtraData_IsEqual

// @f4 0x141bc46d0
namespace ns_NiIntegersExtraData_CreateObject {
// The per-thread allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t etMemContextS;

// The engine's heap.  src: reasoned name
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned) throw();

// The extra-data base part; its constructor is the shared one.  src: RTTI NiExtraData
struct ExtraDataBase {
    void** vtable;
    char unknown008[0x10];
};

void NiExtraData_ctor(ExtraDataBase* base) throw();

// src: RTTI NiIntegersExtraData
extern void* NiIntegersExtraData_vftable[];

// A count and an array of values.  src: RTTI NiIntegersExtraData
struct NiIntegersExtraData : ExtraDataBase {
    NiIntegersExtraData()
    {
        NiExtraData_ctor(this);
        vtable = NiIntegersExtraData_vftable;
        values = 0;
        count = 0;
    }

    uint32_t count;
    void* values;
};

// Sets the thread's allocation context for a scope.  src: reasoned name
struct ContextScope {
    uint32_t saved;
    explicit ContextScope(uint32_t id) : saved(etMemContextS) { etMemContextS = id; }
    ~ContextScope() { etMemContextS = saved; }
};

// Creates a NiIntegersExtraData with the thread context set to 0x3c.
NiIntegersExtraData* NiIntegersExtraData_CreateObject()
{
    ContextScope scope(0x3c);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(NiIntegersExtraData), 0, false);
    if (memory)
        return new (memory) NiIntegersExtraData();
    return nullptr;
}
}   // namespace ns_NiIntegersExtraData_CreateObject

// @f4 0x141bc4790
namespace ns_NiIntegersExtraData_ctor_uint {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x18];
	unsigned __int64 u20;
};

extern void* NiIntegersExtraData_vftable[];
void NiExtraData_ctor();
void NiIntegersExtraData_SetArray(Object*, unsigned int, unsigned __int64);

Object* NiIntegersExtraData_ctor_uint(Object* apThis, unsigned int auiArg1, unsigned __int64 auiArg2)
{
	NiExtraData_ctor();
	apThis->u20 = 0;
	apThis->pVtable = NiIntegersExtraData_vftable;
	NiIntegersExtraData_SetArray(apThis, (unsigned int)auiArg1, auiArg2);
	return apThis;
}
}   // namespace ns_NiIntegersExtraData_ctor_uint

// @f4 0x141bc47f0
namespace ns_NiIntegersExtraData_SetArray {
void NiFree(void* ptr);
void* NiMalloc_uint64(size_t bytes);

struct TargetArray {
    char reserved0[0x18];
    uint32_t count;      // +0x18
    char reserved1[4];
    void* data;          // +0x20
};

void NiIntegersExtraData_SetArray(TargetArray* self, uint32_t count, const int* src)
{
    NiFree(self->data);
    if (src != 0 && count != 0) {
        uint32_t n = count;
        self->count = count;
        self->data = NiMalloc_uint64((size_t)count * 4);
        if (n != 0) {
            for (uint32_t i = 0; i < n; ++i)
                ((int*)self->data)[i] = src[i];
        }
    } else {
        self->count = 0;
        self->data = 0;
    }
}
}   // namespace ns_NiIntegersExtraData_SetArray

// @f4 0x141bc48e0
namespace ns_NiStreamLoadBinary_int_uint {
// A Gamebryo byte stream.  src: RTTI
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    // src: reasoned (stream slots 1-4)
    virtual bool IsValid() const;
    virtual void Seek(int offset);
    virtual uint32_t GetPosition() const;
    virtual void GetBufferInfo(void* info);
    // src: reasoned (reads or writes raw bytes and returns the count)
    virtual uint64_t DoRead(void* buffer, uint64_t bytes);
    virtual uint64_t DoWrite(const void* buffer, uint64_t bytes);

    uint64_t Read(void* buffer, uint64_t bytes)
    {
        uint64_t read = DoRead(buffer, bytes);
        absolutePosition += read;
        return read;
    }

    uint64_t Write(const void* buffer, uint64_t bytes)
    {
        uint64_t written = DoWrite(buffer, bytes);
        absolutePosition += written;
        return written;
    }

    uint64_t absolutePosition;
};

// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;
};

// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Reads count values from the object file's input stream.  src: modding community (Buffout 4 PDB)
template <>
void NiStreamLoadBinary<int>(NiStream& stream, int* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}
}   // namespace ns_NiStreamLoadBinary_int_uint

// @f4 0x141bc4910
namespace ns_NiStreamSaveBinary_int_uint {
// A Gamebryo byte stream.  src: RTTI
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    // src: reasoned (stream slots 1-4)
    virtual bool IsValid() const;
    virtual void Seek(int offset);
    virtual uint32_t GetPosition() const;
    virtual void GetBufferInfo(void* info);
    // src: reasoned (reads or writes raw bytes and returns the count)
    virtual uint64_t DoRead(void* buffer, uint64_t bytes);
    virtual uint64_t DoWrite(const void* buffer, uint64_t bytes);

    uint64_t Read(void* buffer, uint64_t bytes)
    {
        uint64_t read = DoRead(buffer, bytes);
        absolutePosition += read;
        return read;
    }

    uint64_t Write(const void* buffer, uint64_t bytes)
    {
        uint64_t written = DoWrite(buffer, bytes);
        absolutePosition += written;
        return written;
    }

    uint64_t absolutePosition;
};

// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;
};

// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Writes count values to the object file's output stream.  src: modding community (Buffout 4 PDB)
template <>
void NiStreamSaveBinary<int>(NiStream& stream, int* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}
}   // namespace ns_NiStreamSaveBinary_int_uint

// @f4 0x141bc4940
namespace ns_NiIntegersExtraData_ctor {
extern void* NiIntegersExtraData_vftable[];struct Object{void* vtable;void* field8;void* field10;unsigned count;void* data;void NiExtraData_ctor();Object* NiIntegersExtraData_ctor();};Object* Object::NiIntegersExtraData_ctor(){NiExtraData_ctor();vtable=NiIntegersExtraData_vftable;data=0;count=0;return this;}
}   // namespace ns_NiIntegersExtraData_ctor

// @f4 0x141bc4970
namespace ns_NiIntegersExtraData_dtor {
extern "C" void* NiIntegersExtraData_vftable;
extern "C" void NiFree_NiMemoryDefines(void* ptr);
extern "C" void NiExtraData_dtor(void* self);

struct NiIntegersExtraData {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

extern "C" void NiIntegersExtraData_dtor(NiIntegersExtraData* self)
{
    self->vtable = &NiIntegersExtraData_vftable;
    NiFree_NiMemoryDefines(self->unk20);
    self->unk20 = nullptr;
    NiExtraData_dtor(self);
}
}   // namespace ns_NiIntegersExtraData_dtor

// @f4 0x141bc49b0
namespace ns_NiIntegersExtraData_scalar_deleting_dtor {
extern "C" void* NiIntegersExtraData_vftable;
extern "C" void NiFree_NiMemoryDefines(void* ptr);
extern "C" void NiExtraData_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct NiIntegersExtraData {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

extern "C" NiIntegersExtraData* NiIntegersExtraData_scalar_deleting_dtor(NiIntegersExtraData* self, uint32_t flags)
{
    self->vtable = &NiIntegersExtraData_vftable;
    NiFree_NiMemoryDefines(self->unk20);
    self->unk20 = nullptr;
    NiExtraData_dtor(self);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_NiIntegersExtraData_scalar_deleting_dtor

// @f4 0x141bc4a30
namespace ns_NiIntegersExtraData_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiIntegersExtraData_ms_RTTI;

class NiIntegersExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiIntegersExtraData::GetRTTI() const
{
    return &NiIntegersExtraData_ms_RTTI;
}
}   // namespace ns_NiIntegersExtraData_GetRTTI

// @f4 0x142aef5f0
namespace ns_init_NiIntegersExtraData_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiIntegersExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiIntegersExtraData type by name.  src: STRING "NiIntegersExtraData"
void init_NiIntegersExtraData_ms_RTTI()
{
    NiRTTI_ctor(&NiIntegersExtraData_ms_RTTI, "NiIntegersExtraData", &NiExtraData_ms_RTTI);
}
}   // namespace ns_init_NiIntegersExtraData_ms_RTTI
