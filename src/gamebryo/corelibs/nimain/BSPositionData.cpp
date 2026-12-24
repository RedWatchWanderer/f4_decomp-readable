// Functions of gamebryo/corelibs/nimain/BSPositionData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include <new>
#include <windows.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "Setting.h"

// @f4 0x141baa230
namespace ns_BSPositionData_CreateClone {
class BSPositionData;

BSPositionData* BSPositionData_CreateClone(BSPositionData* self)
{
    return self;
}
}   // namespace ns_BSPositionData_CreateClone

// @f4 0x141baa240
namespace ns_BSPositionData_LoadBinary {
uint64_t NiExtraData_LoadBinary();
class DispatchInterface_3a {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
uint64_t BSPositionData_LoadData(uint64_t, uint64_t, uint32_t);

uint64_t BSPositionData_LoadBinary(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    NiExtraData_LoadBinary();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    outputValue1 = 0;
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface_3a*>(value2)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1), 4);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    const uint32_t value7 = outputValue1;
    const uint64_t callResult3 = BSPositionData_LoadData(arg1, arg2, value7);
    return callResult3;
}
}   // namespace ns_BSPositionData_LoadBinary

// @f4 0x141baa2b0
namespace ns_BSPositionData_LinkObject {
void NiExtraData_LinkObject();

void BSPositionData_LinkObject(void)
{
    NiExtraData_LinkObject();
    return;
}
}   // namespace ns_BSPositionData_LinkObject

// @f4 0x141baa2c0
namespace ns_BSPositionData_RegisterStreamables {
void NiExtraData_RegisterStreamables();

void BSPositionData_RegisterStreamables(void)
{
    NiExtraData_RegisterStreamables();
    return;
}
}   // namespace ns_BSPositionData_RegisterStreamables

// @f4 0x141baa2d0
namespace ns_BSPositionData_SaveBinary {
struct BinaryOutput {
    virtual ~BinaryOutput();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual size_t DoWrite(const void* data, size_t size) = 0;
    size_t position;

    void Write(const void* data, size_t size) {
        position += DoWrite(data, size);
    }
};

class NiStream {
public:
    uint8_t unknown00[0x3a0];
    BinaryOutput* output;
};

class NiExtraData {
public:
    uint8_t objectData[0x18];
    void SaveBinary(NiStream& stream);
};

class BSPositionData : public NiExtraData {
public:
    uint16_t* positions;        // 0x18
    uint8_t pad20[8];
    uint32_t count;             // 0x28

    void SaveBinary(NiStream& stream);
};

void BSPositionData::SaveBinary(NiStream& stream)
{
    NiExtraData::SaveBinary(stream);
    stream.output->Write(&count, sizeof(count));
    uint32_t n = count;
    if (n)
    {
        uint32_t bytes = n * sizeof(uint16_t);
        stream.output->Write(positions, bytes);
    }
}
}   // namespace ns_BSPositionData_SaveBinary

// @f4 0x141baa350
namespace ns_BSPositionData_IsEqual {
void NiExtraData_IsEqual();

void BSPositionData_IsEqual(void)
{
    NiExtraData_IsEqual();
    return;
}
}   // namespace ns_BSPositionData_IsEqual

// @f4 0x141baa360
namespace ns_BSPositionData_CreateObject {
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t BSPositionData_TagS;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern char str_empty[];
extern uint8_t atexit_BSFixedString_QEmptyString_empty;
extern void* BSPositionData_vftable[];

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);
void NiExtraData_ctor_BSFixedString(void* object, const void* source);
void atexit_atonexit(void* object);
void NiExtraData_SetName(void* object, const void* name);

struct Object
{
    uint8_t unk00[8];
};

extern Object BSFixedString_QEmptyString_empty;

void BSFixedString_ctor_char(Object* string, const char* text);

struct PositionData
{
    void* vtable;
    uint8_t unk08[0x10];
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
    uint32_t unk34;
};

void* BSPositionData_CreateObject()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x38, 0, false);
    PositionData* data = (PositionData*)memory;

    if (memory)
    {
        NiExtraData_ctor_BSFixedString(memory, &BSPositionData_TagS);
        data->unk30 = 1;
        data->vtable = BSPositionData_vftable;
        data->unk18 = 0;
        data->unk20 = 0;
        data->unk28 = 0;
    }
    else
    {
        data = 0;
    }

    uint32_t flags = BSFixedString_QEmptyString_local_static_guard;
    if ((flags & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = flags | 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
        atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty);
    }

    NiExtraData_SetName(data, &BSFixedString_QEmptyString_empty);
    return data;
}
}   // namespace ns_BSPositionData_CreateObject

// @f4 0x141baa530
namespace ns_BSPositionData_dtor {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 u18;
	unsigned __int64 u20;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* BSPositionData_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void NiExtraData_dtor(Object*);

void BSPositionData_dtor(Object* apThis)
{
	unsigned __int64 v0 = apThis->u18;
	apThis->pVtable = BSPositionData_vftable;
	if (v0)
	{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)v0, false);
	}
	unsigned __int64 v1 = apThis->u20;
	if (v1)
	{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)v1, false);
	}
	NiExtraData_dtor(apThis);
}
}   // namespace ns_BSPositionData_dtor

// @f4 0x141baa5d0
namespace ns_BSPositionData_CreateFromEarlyVersion {
struct Arg1;
struct Local10;
class Type2_398;
struct Result2;

struct Arg1
{
	char pad00[0x398];
	Type2_398* p398;
};

struct Local10
{
	unsigned int u0;
	char pad04[0x4];
};

class Type2_398
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual unsigned __int64 V5(void*, unsigned int);
	unsigned __int64 u8;
};

struct Result2
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned int u30;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern char BSPositionData_TagS[];
extern void* BSPositionData_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void NiExtraData_ctor_BSFixedString(Result2*, void*);
void BSPositionData_LoadData(Result2*, Arg1*, unsigned int);
void NiObjectNET_AddExtraData(unsigned __int64, Result2*);

Result2* BSPositionData_CreateFromEarlyVersion(unsigned __int64 auiArg0, Arg1* apArg1)
{
	Local10 kLocal10;
	Type2_398* v0 = apArg1->p398;
	kLocal10.u0 = 0;
	unsigned __int64 r0 = v0->V5(&kLocal10, 4);
	v0->u8 = v0->u8 + r0;
	Result2* v2;
	if (kLocal10.u0)
	{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result2* r2 = static_cast<Result2*>(MemoryManager_Instance_cbuffer.Allocate(0x38, 0, false));
	Result2* v1;
	if (r2)
	{
	NiExtraData_ctor_BSFixedString(r2, BSPositionData_TagS);
	r2->u18 = 0;
	r2->pVtable = BSPositionData_vftable;
	r2->u20 = 0;
	r2->u28 = 0;
	r2->u30 = 1;
	v1 = r2;
	}
	else
	{
	v1 = 0;
	}
	BSPositionData_LoadData(v1, apArg1, kLocal10.u0);
	NiObjectNET_AddExtraData(auiArg0, v1);
	v2 = v1;
	}
	else
	{
	v2 = 0;
	}
	return v2;
}
}   // namespace ns_BSPositionData_CreateFromEarlyVersion

// @f4 0x141baa6c0
namespace ns_BSPositionData_CreateFromVertexIndexData {
// The normalized byte input is finite and nonzero. Its magnitude is always
// representable as a normal half, but the older half converter includes the
// general saturation and denormal branches.
static uint16_t FloatToHalf(float value)
{
  uint32_t bits;
  memcpy(&bits, &value, sizeof(bits));
  const uint32_t sign = (bits >> 16) & 0x8000;
  bits &= 0x7fffffff;
  uint32_t magnitude;
  if (bits > 0x47ffefff) {
    magnitude = 0x7fff;
  } else {
    if (bits < 0x38800000) {
      const unsigned shift = 113 - (bits >> 23);
      bits = (0x800000 | (bits & 0x7fffff)) >> shift;
    } else {
      bits += 0xc8000000;
    }
    magnitude = ((bits + 0xfff + ((bits >> 13) & 1)) >> 13) & 0x7fff;
  }
  return static_cast<uint16_t>(sign | magnitude);
}

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, int *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);

struct HalfPoint {
  unsigned short x, y, z;
};
struct VertexLayout {
  unsigned stride, position, normal, skin;
};
struct SkinVertex {
  unsigned short weights[4];
  unsigned char indices[4];
};
struct NiExtraData {
  virtual ~NiExtraData();
  unsigned refCount;
  const char *name;
};
struct BSPositionData : NiExtraData {
  unsigned short *data;
  SkinVertex *skin;
  unsigned dataLength, skinLength, flags;
};
extern BSPositionData *BSPositionData_ctor_uint(void *, unsigned, unsigned);

// src: RTTI identifies BSPositionData and its NiExtraData base.
BSPositionData *BSPositionData_CreateFromVertexIndexData(const unsigned char *vertices,
                              const unsigned short *indices,
                              unsigned vertexCount, unsigned indexCount,
                              const VertexLayout &layout, bool copySkin) {
  const unsigned vertexWords = 6 * vertexCount;
  const unsigned totalWords = 6 * vertexCount + indexCount;
  const unsigned skinWords = 12 * vertexCount;
  BSPositionData *result = 0;
  if (vertices && indices) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void *storage =
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(BSPositionData), 0, false);
    result = storage ? BSPositionData_ctor_uint(storage, totalWords + 2, skinWords) : 0;

    unsigned short *data = result->data;
    const unsigned stride = layout.stride;
    for (unsigned i = 0; i < vertexCount; ++i) {
      const unsigned char *source = vertices + i * stride + layout.position;
      memcpy(data + 3u * i, source, sizeof(HalfPoint));
    }
    for (unsigned i = 0; i < vertexCount; ++i) {
      unsigned short *dest = data + vertexCount * 3u + 3u * i;
      const unsigned char *normal = vertices + i * stride + layout.normal;
      dest[0] = FloatToHalf(
          normal[0] * (2.0f / 255.0f) - 1.0f);
      dest[1] = FloatToHalf(
          normal[1] * (2.0f / 255.0f) - 1.0f);
      dest[2] = FloatToHalf(
          normal[2] * (2.0f / 255.0f) - 1.0f);
    }
    memcpy(data + vertexWords, indices, sizeof(*indices) * indexCount);
    if (copySkin) {
      const unsigned char *skin = vertices + layout.skin;
      SkinVertex *output = result->skin;
      for (unsigned i = 0; i < vertexCount; ++i) {
        const unsigned char *source = skin + i * stride;
        memcpy(output + i, source, sizeof(*output));
      }
    }
  }
  return result;
}
}   // namespace ns_BSPositionData_CreateFromVertexIndexData

// @f4 0x141baab20
namespace ns_NiStreamLoadBinary_unsigned_short_uint {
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
void NiStreamLoadBinary<uint16_t>(NiStream& stream, uint16_t* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}
}   // namespace ns_NiStreamLoadBinary_unsigned_short_uint

// @f4 0x141baab50
namespace ns_NiStreamSaveBinary_unsigned_short_uint {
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
void NiStreamSaveBinary<uint16_t>(NiStream& stream, uint16_t* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}
}   // namespace ns_NiStreamSaveBinary_unsigned_short_uint

// @f4 0x141baab80
namespace ns_BSPositionData_ctor {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned int u30;
};

extern char BSPositionData_TagS[];
extern void* BSPositionData_vftable[];
void NiExtraData_ctor_BSFixedString(Object*, void*);

Object* BSPositionData_ctor(Object* apThis)
{
	NiExtraData_ctor_BSFixedString(apThis, BSPositionData_TagS);
	apThis->u30 = 1;
	apThis->pVtable = BSPositionData_vftable;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	return apThis;
}
}   // namespace ns_BSPositionData_ctor

// @f4 0x141baabc0
namespace ns_BSPositionData_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSPositionData;

void BSPositionData_dtor(BSPositionData* object);  // BSPositionData's destructor

// src: RTTI (slot 0 of BSPositionData's vtable, .?AVBSPositionData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSPositionData* object, unsigned int flags)
{
    BSPositionData_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSPositionData_scalar_deleting_dtor

// @f4 0x141baac20
namespace ns_BSPositionData_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSPositionData_ms_RTTI;

class BSPositionData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSPositionData::GetRTTI() const
{
    return &BSPositionData_ms_RTTI;
}
}   // namespace ns_BSPositionData_GetRTTI

// @f4 0x141baac30
namespace ns_BSPositionData_KeepForExport {
class BSPositionData;

bool BSPositionData_KeepForExport(const BSPositionData*)
{
    return true;
}
}   // namespace ns_BSPositionData_KeepForExport

// @f4 0x141baac40
namespace ns_BSPositionData_QDataForWrite {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* BSPositionData_QDataForWrite(UnkObject* self) {
    return self->unk18;
}
}   // namespace ns_BSPositionData_QDataForWrite

// @f4 0x141baac50
namespace ns_BSPositionData_QSkinningDataForWrite {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* BSPositionData_QSkinningDataForWrite(UnkObject* self) {
    return self->unk20;
}
}   // namespace ns_BSPositionData_QSkinningDataForWrite

// @f4 0x142aeef00
namespace ns_init_BSPositionData_TagS {
class BSFixedString;

extern BSFixedString BSPositionData_TagS;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSPositionData_TagS();

// src: The initializer's string literal supplies the name.
void InitializeBSPosDataFixedString()
{
    BSFixedString_ctor_char(&BSPositionData_TagS, "BSPosData");
    atexit_atonexit(atexit_BSPositionData_TagS);
}
}   // namespace ns_init_BSPositionData_TagS

// @f4 0x142aeef30
namespace ns_init_BSPositionData_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSPositionData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSPositionData type by name.  src: STRING "BSPositionData"
void init_BSPositionData_ms_RTTI()
{
    NiRTTI_ctor(&BSPositionData_ms_RTTI, "BSPositionData", &NiExtraData_ms_RTTI);
}
}   // namespace ns_init_BSPositionData_ms_RTTI

// @f4 0x142bfe050
namespace ns_atexit_BSPositionData_TagS {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSPositionData_TagS;
void BSFixedString_dtor(void *object);

void atexit_BSPositionData_TagS() { BSFixedString_dtor(&BSPositionData_TagS); }
}   // namespace ns_atexit_BSPositionData_TagS
