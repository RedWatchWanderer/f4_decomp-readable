// Functions of gamebryo/corelibs/nicollision/NiBoundingVolume in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stddef.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <new>
#include <algorithm>
#include <array>
#include <string.h>

// @f4 0x141bf3500
namespace ns_NiBoundingVolume_CreateFromStream {
// The binary input of a stream.
struct StreamInput
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual uint64_t Read(void* buffer, uint32_t size); // slot 5

    uint64_t position; // 0x08
};

class NiObject;

// src: RTTI
class NiStream
{
public:
    NiObject* NiBoundingVolume_CreateFromStream();

    uint8_t                unk000[0x398];
    StreamInput* input; // 0x398
};

typedef NiObject* (*LoadFunction)(NiStream* stream);

extern LoadFunction NiBoundingVolume_ms_apfnLoaders[6]; // one loader per stored kind

// Reads the kind and calls its loader; unknown kinds give NULL.
NiObject* NiStream::NiBoundingVolume_CreateFromStream()
{
    StreamInput* in = input;
    int32_t kind;
    in->position += in->Read(&kind, 4);
    if (static_cast<uint32_t>(kind) <= 5)
    {
        LoadFunction load = NiBoundingVolume_ms_apfnLoaders[kind];
        return load(this);
    }
    return NULL;
}
}   // namespace ns_NiBoundingVolume_CreateFromStream

// @f4 0x141bf3570
namespace ns_NiBoundingVolume_LoadBinary {
class NiBoundingVolume;

void NiBoundingVolume_LoadBinary(NiBoundingVolume*)
{
}
}   // namespace ns_NiBoundingVolume_LoadBinary

// @f4 0x141bf3580
namespace ns_NiBoundingVolume_SaveBinary {
// Saves the base data: the volume type, written as four bytes.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject;

// Gamebryo's binary stream (layout after CommonLibF4 NiBinaryStream.h).
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual size_t DoRead(void* buffer, size_t bytes);           // src: CommonLibF4 NiBinaryStream.h, slot 05
    virtual size_t DoWrite(const void* buffer, size_t bytes);    // src: CommonLibF4 NiBinaryStream.h, slot 06

    // Reads the bytes and advances the stream's position by what was read.
    void Read(void* buffer, size_t bytes) { absoluteCurrentPos += DoRead(buffer, bytes); }

    // Writes the bytes and advances the stream's position by what was written.
    void Write(const void* buffer, size_t bytes) { absoluteCurrentPos += DoWrite(buffer, bytes); }

    size_t absoluteCurrentPos;   // src: CommonLibF4 NiBinaryStream.h
};

class BSFixedString;

// Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);

    unsigned char unknown008[0x390];
    NiBinaryStream* istr;        // src: CommonLibF4 NiStream.h
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// src: RTTI (NiBoundingVolume); slots no allowed source names by their offset.
class NiBoundingVolume
{
public:
    virtual ~NiBoundingVolume();
    virtual void unknownVirtual008();
    virtual void unknownVirtual010();
    virtual uint32_t unknownVirtual018() const;   // the volume's type

    void SaveBinary(NiStream& stream);
};

void NiBoundingVolume::SaveBinary(NiStream& stream)
{
    uint32_t type = unknownVirtual018();
    stream.ostr->Write(&type, sizeof(type));
}
}   // namespace ns_NiBoundingVolume_SaveBinary

// @f4 0x141bf35c0
namespace ns_NiBoundingVolume_TestIntersect {
class NiBoundingVolume
{
public:
    virtual ~NiBoundingVolume();
    virtual void vf01();
    virtual void vf02();
    virtual int Type() const; // slot 3
    static bool TestIntersect(float fTime, const NiBoundingVolume& kBV0, const NiPoint3& kVel0, const NiBoundingVolume& kBV1, const NiPoint3& kVel1);
};

typedef bool (*TestIntersectFunction)(float, const NiBoundingVolume&, const NiPoint3&, const NiBoundingVolume&, const NiPoint3&);
extern TestIntersectFunction* NiBoundingVolume_ms_pfnTestFuncTable; // test-intersect dispatch table [6][6]

bool NiBoundingVolume::TestIntersect(float fTime, const NiBoundingVolume& kBV0, const NiPoint3& kVel0, const NiBoundingVolume& kBV1, const NiPoint3& kVel1)
{
    TestIntersectFunction pfnTest = NiBoundingVolume_ms_pfnTestFuncTable[kBV0.Type() * 6 + kBV1.Type()];
    if (pfnTest)
        return pfnTest(fTime, kBV0, kVel0, kBV1, kVel1);
    pfnTest = NiBoundingVolume_ms_pfnTestFuncTable[kBV1.Type() * 6 + kBV0.Type()];
    return pfnTest(fTime, kBV1, kVel1, kBV0, kVel0);
}
}   // namespace ns_NiBoundingVolume_TestIntersect

// @f4 0x141bf3690
namespace ns_NiBoundingVolume_FindIntersect {
struct Operand
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual int unk18();
};

typedef void (*Handler)(float value, Operand* first, void* mid, Operand* second, void* data1, void* data2, void* data3, uint8_t flags, void* data4, void* data5);

extern Handler* NiBoundingVolume_ms_pfnFindFuncTable;

void NiBoundingVolume_FindIntersect(float value, Operand* first, void* mid, Operand* second, void* data1, void* data2, void* data3, uint8_t flags, void* data4, void* data5)
{
    intptr_t firstRow = (intptr_t)first->unk18() * 6;
    Handler handler = NiBoundingVolume_ms_pfnFindFuncTable[firstRow + second->unk18()];

    if (handler != 0)
    {
        handler(value, first, mid, second, data1, data2, data3, flags, data4, data5);
    }
    else
    {
        intptr_t secondRow = (intptr_t)second->unk18() * 6;
        handler = NiBoundingVolume_ms_pfnFindFuncTable[secondRow + first->unk18()];
        handler(value, second, data1, first, mid, data2, data3, flags, data5, data4);
    }
}
}   // namespace ns_NiBoundingVolume_FindIntersect

// @f4 0x141bf37f0
namespace ns_NiBoundingVolume_TestTriIntersect {
class NiPoint3;

class NiBoundingVolume
{
public:
    virtual void v00(); virtual void v01(); virtual void v02();
    virtual int Type() const;

    static bool TestTriIntersect(float fTime, const NiBoundingVolume& kBV0, const NiPoint3& kVel0, const NiPoint3& kVert0, const NiPoint3& kVert1, const NiPoint3& kVert2, const NiPoint3& kVel1);
};

typedef bool (*TriTestFunction)(float, const NiBoundingVolume&, const NiPoint3&, const NiPoint3&, const NiPoint3&, const NiPoint3&, const NiPoint3&);
extern TriTestFunction* NiBoundingVolume_ms_pfnTriTestFuncTable;

// src: PC_PDB_2019 0x141bf37f0
bool NiBoundingVolume::TestTriIntersect(float fTime, const NiBoundingVolume& kBV0, const NiPoint3& kVel0, const NiPoint3& kVert0, const NiPoint3& kVert1, const NiPoint3& kVert2, const NiPoint3& kVel1)
{
    TriTestFunction pfnTest = NiBoundingVolume_ms_pfnTriTestFuncTable[kBV0.Type()];
    return pfnTest(fTime, kBV0, kVel0, kVert0, kVert1, kVert2, kVel1);
}
}   // namespace ns_NiBoundingVolume_TestTriIntersect

// @f4 0x141bf3850
namespace ns_NiBoundingVolume_FindTriIntersect {
class NiPoint3;
// src: PC_PDB_2019 0x141bf3850
class NiBoundingVolume {
public:
    virtual ~NiBoundingVolume();
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual int GetType() const = 0;
    static bool FindTriIntersect(float time, const NiBoundingVolume& volume, const NiPoint3& velocity, const NiPoint3& first, const NiPoint3& second, const NiPoint3& third, const NiPoint3& triangleVelocity, float& hitTime, NiPoint3& point, bool calcNormals, NiPoint3& normal, NiPoint3& triangleNormal);
};

typedef bool (*TriIntersection)(float time, const NiBoundingVolume& volume, const NiPoint3& velocity, const NiPoint3& first, const NiPoint3& second, const NiPoint3& third, const NiPoint3& triangleVelocity, float& hitTime, NiPoint3& point, bool calcNormals, NiPoint3& normal, NiPoint3& triangleNormal);
extern TriIntersection* NiBoundingVolume_ms_pfnTriFindFuncTable;

bool NiBoundingVolume::FindTriIntersect(float time, const NiBoundingVolume& volume, const NiPoint3& velocity, const NiPoint3& first, const NiPoint3& second, const NiPoint3& third, const NiPoint3& triangleVelocity, float& hitTime, NiPoint3& point, bool calcNormals, NiPoint3& normal, NiPoint3& triangleNormal) {
    TriIntersection intersect = NiBoundingVolume_ms_pfnTriFindFuncTable[volume.GetType()];
    return intersect(time, volume, velocity, first, second, third, triangleVelocity, hitTime, point, calcNormals, normal, triangleNormal);
}
}   // namespace ns_NiBoundingVolume_FindTriIntersect

// @f4 0x141bf38d0
namespace ns_NiBoundingVolume_ConvertToSphereBV_Fast {
struct Event {
    char unk00[0xc];
    float value;  // 0c
};

extern void (*NiBoundingVolume_ms_pfnConvertToSphereBV_Fast)(float value, Event* event);

// src: reasoned; passes the event value and the event to the global hook when one is installed. Name unknown.
void NiBoundingVolume_ConvertToSphereBV_Fast(Event* event)
{
    void (*hook)(float value, Event* event) = NiBoundingVolume_ms_pfnConvertToSphereBV_Fast;
    if (hook) {
        hook(event->value, event);
    }
}
}   // namespace ns_NiBoundingVolume_ConvertToSphereBV_Fast

// @f4 0x141bf38f0
namespace ns_NiBoundingVolume_ConvertToSphereBV_Safe {
struct Event {
    char unk00[0xc];
    float value;  // 0c
};

extern void (*NiBoundingVolume_ms_pfnConvertToSphereBV_Safe)(float value, Event* event);

// src: reasoned; passes the event value and the event to the second global hook when one is installed. Name unknown.
void NiBoundingVolume_ConvertToSphereBV_Safe(Event* event)
{
    void (*hook)(float value, Event* event) = NiBoundingVolume_ms_pfnConvertToSphereBV_Safe;
    if (hook) {
        hook(event->value, event);
    }
}
}   // namespace ns_NiBoundingVolume_ConvertToSphereBV_Safe

// @f4 0x141bf3910
namespace ns_NiBoundingVolume_ConvertToBoxBV {
extern "C" {
    extern void* NiBoundingVolume_ms_pfnConvertToBoxBV;
}

extern "C" void NiBoundingVolume_ConvertToBoxBV()
{
    void* func_ptr = NiBoundingVolume_ms_pfnConvertToBoxBV;

    if (func_ptr != nullptr)
    {
        void (*target_func)() = (void (*)())func_ptr;
        target_func();
    }
}
}   // namespace ns_NiBoundingVolume_ConvertToBoxBV

// @f4 0x141bf3930
namespace ns_NiBinaryStreamLoadEnum_int {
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

void NiBinaryStreamLoadEnum_int(Stream* apThis, void* apValue)
{
	apThis->iPos += apThis->Read(apValue, 4);
}
}   // namespace ns_NiBinaryStreamLoadEnum_int

// @f4 0x141bf3950
namespace ns_NiStreamLoadEnum_int {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t position;
};

// The reader's stream sits at +0x398.  src: reasoned name
struct Reader {
    char unknown000[0x398];
    Stream* stream;

    void NiStreamLoadEnum_int(void* buffer);
};

// Reads 4 bytes and moves the stream on by what was read.
void Reader::NiStreamLoadEnum_int(void* buffer)
{
    Stream* s = stream;
    s->position += s->Read(buffer, 4);
}
}   // namespace ns_NiStreamLoadEnum_int
