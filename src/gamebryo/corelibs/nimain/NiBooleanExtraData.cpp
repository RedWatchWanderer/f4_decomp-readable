// Functions of gamebryo/corelibs/nimain/NiBooleanExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "Setting.h"
#include <xmmintrin.h>

// @f4 0x141bd0330
namespace ns_NiBooleanExtraData_CopyMembers {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x18];
	unsigned char u18;
};

struct Arg1
{
	char pad00[0x18];
	unsigned char u18;
};

void NiExtraData_CopyMembers();

void NiBooleanExtraData_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiExtraData_CopyMembers();
	unsigned char v0 = apThis->u18;
	apArg1->u18 = (unsigned char)v0;
}
}   // namespace ns_NiBooleanExtraData_CopyMembers

// @f4 0x141bd0360
namespace ns_NiBooleanExtraData_LoadBinary {
// Reads boolean extra data: its base data, then its value, stored as one byte.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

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

// src: RTTI (NiExtraData); LoadBinary is its name in the shared symbol map.
class NiExtraData
{
public:
    void LoadBinary(NiStream& stream);

    unsigned char unknown000[0x18];
};

// src: RTTI (NiBooleanExtraData); the field as the NIF format names it (NifTools nif.xml).
class NiBooleanExtraData : public NiExtraData
{
public:
    void NiBooleanExtraData_LoadBinary(NiStream& stream);

    bool booleanData;
};

void NiBooleanExtraData::NiBooleanExtraData_LoadBinary(NiStream& stream)
{
    NiExtraData::LoadBinary(stream);
    uint8_t stored;
    stream.istr->Read(&stored, sizeof(stored));
    booleanData = stored != 0;
}
}   // namespace ns_NiBooleanExtraData_LoadBinary

// @f4 0x141bd03b0
namespace ns_NiBooleanExtraData_LinkObject {
void NiExtraData_LinkObject();

void NiBooleanExtraData_LinkObject(void)
{
    NiExtraData_LinkObject();
    return;
}
}   // namespace ns_NiBooleanExtraData_LinkObject

// @f4 0x141bd03c0
namespace ns_NiBooleanExtraData_RegisterStreamables {
void NiExtraData_RegisterStreamables();

void NiBooleanExtraData_RegisterStreamables(void)
{
    NiExtraData_RegisterStreamables();
    return;
}
}   // namespace ns_NiBooleanExtraData_RegisterStreamables

// @f4 0x141bd03d0
namespace ns_NiBooleanExtraData_SaveBinary {
// Writes boolean extra data: its base data, then its value as one byte.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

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

// src: RTTI (NiExtraData); SaveBinary is its name in the shared symbol map.
class NiExtraData
{
public:
    void SaveBinary(NiStream& stream);

    unsigned char unknown000[0x18];
};

// src: RTTI (NiBooleanExtraData); the field as the NIF format names it (NifTools nif.xml).
class NiBooleanExtraData : public NiExtraData
{
public:
    void NiBooleanExtraData_SaveBinary(NiStream& stream);

    bool booleanData;
};

void NiBooleanExtraData::NiBooleanExtraData_SaveBinary(NiStream& stream)
{
    NiExtraData::SaveBinary(stream);
    uint8_t stored = booleanData;
    stream.ostr->Write(&stored, sizeof(stored));
}
}   // namespace ns_NiBooleanExtraData_SaveBinary

// @f4 0x141bd0420
namespace ns_NiBooleanExtraData_IsEqual {
// Whether another object holds the same value (no object: no).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (NiObject)
// src: RTTI (NiExtraData); name after CommonLibF4 NiExtraData.h
class NiExtraData : public NiObject
{
public:
    BSFixedString name;   // 010
};

// src: RTTI (NiBooleanExtraData); the field as the NIF format names it (src: nif.xml (NifTools), Boolean Data).
class NiBooleanExtraData : public NiExtraData
{
public:
    bool NiBooleanExtraData_IsEqual(NiObject* object);

    bool booleanData;   // 018
};

bool NiBooleanExtraData::NiBooleanExtraData_IsEqual(NiObject* object)
{
    if (!object)
        return false;
    if (booleanData != static_cast<NiBooleanExtraData*>(object)->booleanData)
        return false;
    return true;
}
}   // namespace ns_NiBooleanExtraData_IsEqual

// @f4 0x141bd0500
namespace ns_NiBooleanExtraData_ctor {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned char uiValue;
};
extern void* NiBooleanExtraData_vftable[];
void NiExtraData_ctor(Object* apThis);

Object* NiBooleanExtraData_ctor(Object* apThis)
{
	NiExtraData_ctor(apThis);
	apThis->pVtable = NiBooleanExtraData_vftable;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace ns_NiBooleanExtraData_ctor

// @f4 0x141bd0540
namespace ns_NiBooleanExtraData_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void NiExtraData_dtor(void* object);

// src: RTTI (NiBooleanExtraData, vtable slot 0 is its scalar deleting destructor)
class NiBooleanExtraData
{
public:
	virtual ~NiBooleanExtraData() { NiExtraData_dtor(this); }

	void* NiBooleanExtraData_scalar_deleting_dtor(unsigned int flags);
};

void* NiBooleanExtraData::NiBooleanExtraData_scalar_deleting_dtor(unsigned int flags)
{
	this->NiBooleanExtraData::~NiBooleanExtraData();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_NiBooleanExtraData_scalar_deleting_dtor

// @f4 0x141bd05a0
namespace ns_NiBooleanExtraData_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiBooleanExtraData_ms_RTTI;

class NiBooleanExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBooleanExtraData::GetRTTI() const
{
    return &NiBooleanExtraData_ms_RTTI;
}
}   // namespace ns_NiBooleanExtraData_GetRTTI

// @f4 0x142aefe50
namespace ns_init_NiBooleanExtraData_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBooleanExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBooleanExtraData type by name.  src: STRING "NiBooleanExtraData"
void init_NiBooleanExtraData_ms_RTTI()
{
    NiRTTI_ctor(&NiBooleanExtraData_ms_RTTI, "NiBooleanExtraData", &NiExtraData_ms_RTTI);
}
}   // namespace ns_init_NiBooleanExtraData_ms_RTTI
