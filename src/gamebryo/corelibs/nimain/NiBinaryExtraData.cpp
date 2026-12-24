// Functions of gamebryo/corelibs/nimain/NiBinaryExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "MemoryManager.h"
#include <new>
#include <stdint.h>

// @f4 0x141bcfea0
namespace ns_NiBinaryExtraData_CopyMembers {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x18];
	unsigned __int64 u18;
	unsigned int u20;
};

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
	unsigned int u20;
};

void NiExtraData_CopyMembers();
unsigned __int64 NiMalloc_u_int64(unsigned __int64);
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void*, size_t, const void*, size_t);

void NiBinaryExtraData_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiExtraData_CopyMembers();
	unsigned int v0 = apThis->u20;
	if (v0)
	{
	unsigned __int64 r1 = NiMalloc_u_int64(v0);
	apArg1->u18 = r1;
	memcpy_s((void*)r1, apThis->u20, (const void*)apThis->u18, apThis->u20);
	unsigned int v1 = apThis->u20;
	apArg1->u20 = v1;
	return;
	}
	apArg1->u18 = 0;
	apArg1->u20 = 0;
}
}   // namespace ns_NiBinaryExtraData_CopyMembers

// @f4 0x141bcff10
namespace ns_NiBinaryExtraData_LoadBinary {
struct NiStream;
struct Entry;
struct NiBinaryExtraData;

struct NiStream
{
    uint8_t unknown000[0x398];
    Entry* unknown398;
};

struct Entry
{
    virtual void unknown000();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual int64_t unknown028(void*, int);

    int64_t unknown008;
};

struct NiBinaryExtraData
{
    void LoadBinary(NiStream*);

    uint8_t unknown000[0x18];
    void* unknown018;
    uint32_t m_uiSize;
};

void* NiMalloc_u_int64(uint64_t);  // _NiMalloc (src: PDB 1.10.155)
void NiExtraData_LoadBinary(NiBinaryExtraData*, NiStream*);  // NiExtraData::LoadBinary (src: f4decomp symbol map)

// src: PDB 1.10.155 (function name, parameter names, class names, member names)
void NiBinaryExtraData::LoadBinary(NiStream* stream)
{
    Entry* entry;
    int64_t value;
    void* object;

    NiExtraData_LoadBinary(this, stream);
    entry = stream->unknown398;
    value = entry->unknown028(&this->m_uiSize, 4);
    entry->unknown008 = entry->unknown008 + value;
    if (this->m_uiSize != 0)
    {
        object = NiMalloc_u_int64((uint64_t)this->m_uiSize);
        this->unknown018 = object;
        entry = stream->unknown398;
        value = entry->unknown028(object, this->m_uiSize);
        entry->unknown008 = entry->unknown008 + value;
    }
}
}   // namespace ns_NiBinaryExtraData_LoadBinary

// @f4 0x141bcffa0
namespace ns_NiBinaryExtraData_LinkObject {
void NiExtraData_LinkObject();

void NiBinaryExtraData_LinkObject(void)
{
    NiExtraData_LinkObject();
    return;
}
}   // namespace ns_NiBinaryExtraData_LinkObject

// @f4 0x141bcffb0
namespace ns_NiBinaryExtraData_RegisterStreamables {
void NiExtraData_RegisterStreamables();

void NiBinaryExtraData_RegisterStreamables(void)
{
    NiExtraData_RegisterStreamables();
    return;
}
}   // namespace ns_NiBinaryExtraData_RegisterStreamables

// @f4 0x141bcffc0
namespace ns_NiBinaryExtraData_SaveBinary {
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

// src: RTTI (.?AVNiBinaryExtraData@@, a NiExtraData); fields from this function, names from the modding community
struct BinaryExtraDataStreamView {
    void* vtable;
    void* unk08;
    void* unk10;
    char* binaryData;   // 18
    uint32_t size;      // 20
};

void NiExtraData_SaveBinary(BinaryExtraDataStreamView* data, PairStream& stream);  // NiExtraData::SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by NiBinaryExtraData) and RTTI. Saves the base
// part, the size, and then the bytes themselves when there are any.
void SaveBinary(BinaryExtraDataStreamView* data, PairStream& stream)
{
    NiExtraData_SaveBinary(data, stream);
    PairSaveBinary(stream, data->size);
    if (data->size) {
        PairBinaryStream* output = stream.output;
        output->bytesDone += output->Write(data->binaryData, data->size);
    }
}
}   // namespace ns_NiBinaryExtraData_SaveBinary

// @f4 0x142aefe30
namespace ns_init_NiBinaryExtraData_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBinaryExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBinaryExtraData type by name.  src: STRING "NiBinaryExtraData"
void init_NiBinaryExtraData_ms_RTTI()
{
    NiRTTI_ctor(&NiBinaryExtraData_ms_RTTI, "NiBinaryExtraData", &NiExtraData_ms_RTTI);
}
}   // namespace ns_init_NiBinaryExtraData_ms_RTTI
