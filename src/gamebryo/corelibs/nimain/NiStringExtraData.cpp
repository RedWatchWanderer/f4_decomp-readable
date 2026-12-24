// Functions of gamebryo/corelibs/nimain/NiStringExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include <stddef.h>
#include "MemoryManager.h"
#include <string.h>
#include <new>
#include <windows.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x141ba9ed0
namespace ns_NiStringExtraData_CopyMembers {
struct Object;
struct Arg1;

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x18];
	Member18_Object k18;
};

struct Member18_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x18];
	Member18_Arg1 k18;
};

void NiExtraData_CopyMembers();
void BSFixedString_operator_assign(void*, void*);

void NiStringExtraData_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiExtraData_CopyMembers();
	BSFixedString_operator_assign(&apArg1->k18, &apThis->k18);
}
}   // namespace ns_NiStringExtraData_CopyMembers

// @f4 0x141ba9f10
namespace ns_NiStringExtraData_LoadBinary {
// Reads string extra data: its base data, then its string.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


class NiStream
{
public:
    void NiStream_LoadFixedString(BSFixedString& string);   // reads a string of the stream being loaded
};

// src: RTTI (NiExtraData); LoadBinary is its name in the shared symbol map.
class NiExtraData
{
public:
    void LoadBinary(NiStream& stream);

    unsigned char unknown000[0x18];
};

// src: RTTI (NiStringExtraData); the string field as the NIF format names it (NifTools nif.xml).
class NiStringExtraData : public NiExtraData
{
public:
    void NiStringExtraData_LoadBinary(NiStream& stream);

    BSFixedString stringData;
};

void NiStringExtraData::NiStringExtraData_LoadBinary(NiStream& stream)
{
    NiExtraData::LoadBinary(stream);
    stream.NiStream_LoadFixedString(stringData);
}
}   // namespace ns_NiStringExtraData_LoadBinary

// @f4 0x141ba9f50
namespace ns_NiStringExtraData_LinkObject {
void NiExtraData_LinkObject();

void NiStringExtraData_LinkObject(void)
{
    NiExtraData_LinkObject();
    return;
}
}   // namespace ns_NiStringExtraData_LinkObject

// @f4 0x141ba9f60
namespace ns_NiStringExtraData_RegisterStreamables {
// Registers string extra data with the stream: its base data, then its string.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
// Gamebryo's binary stream (layout after CommonLibF4 NiBinaryStream.h).
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual size_t DoWrite(const void* buffer, size_t bytes);   // src: CommonLibF4 NiBinaryStream.h, slot 06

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

    unsigned char unknown008[0x398];
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

class BSFixedString
{
public:
    void* data;
};

// src: RTTI (NiExtraData)
class NiExtraData : public NiObject
{
public:
    bool NiExtraData_RegisterStreamables(NiStream& stream);   // NiExtraData::RegisterStreamables, the base class's own
};

// src: RTTI (NiStringExtraData); the string field as the NIF format names it (NifTools nif.xml).
class NiStringExtraData : public NiExtraData
{
public:
    bool NiStringExtraData_RegisterStreamables(NiStream& stream);

    unsigned char unknown010[0x8];
    BSFixedString stringData;
};

bool NiStringExtraData::NiStringExtraData_RegisterStreamables(NiStream& stream)
{
    if (!NiExtraData::NiExtraData_RegisterStreamables(stream))
        return false;
    stream.RegisterFixedString(stringData);
    return true;
}
}   // namespace ns_NiStringExtraData_RegisterStreamables

// @f4 0x141ba9fb0
namespace ns_NiStringExtraData_SaveBinary {
uint64_t NiExtraData_SaveBinary();
uint64_t NiStream_SaveFixedString(uint64_t, uint64_t);

uint64_t NiStringExtraData_SaveBinary(uint64_t arg1, uint64_t arg2)
{
    NiExtraData_SaveBinary();
    return NiStream_SaveFixedString(arg2, arg1 + 0x18);
}
}   // namespace ns_NiStringExtraData_SaveBinary

// @f4 0x141ba9ff0
namespace ns_NiStringExtraData_IsEqual {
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

// src: RTTI (NiStringExtraData); the field as the NIF format names it (src: nif.xml (NifTools), String Data).
class NiStringExtraData : public NiExtraData
{
public:
    bool NiStringExtraData_IsEqual(NiObject* object);

    BSFixedString stringData;   // 018
};

bool NiStringExtraData::NiStringExtraData_IsEqual(NiObject* object)
{
    if (!object)
        return false;
    if (stringData.pData != static_cast<NiStringExtraData*>(object)->stringData.pData)
        return false;
    return true;
}
}   // namespace ns_NiStringExtraData_IsEqual

// @f4 0x141baa0d0
namespace ns_NiStringExtraData_ctor_BSFixedString {
// src: PDB 1.10.155
struct NiExtraData {
    void* vtable;
    uint32_t refCount;
    uint32_t pad0C;
    BSFixedString m_kName;
};

extern const unsigned char NiStringExtraData_vftable[];

void* NiExtraData_ctor(void*);
void* BSFixedString_ctor(void*);
void* BSFixedString_operator_assign(void*, const void*);

// src: PDB 1.10.155
struct NiStringExtraData : NiExtraData {
    BSFixedString m_kString;

    NiStringExtraData(const BSFixedString* kString);
};

// src: PDB 1.10.155
NiStringExtraData::NiStringExtraData(const BSFixedString* kString)
{
    NiExtraData_ctor(this);
    *(const void**)this = NiStringExtraData_vftable;
    BSFixedString_ctor(&this->m_kString);
    BSFixedString_operator_assign(&this->m_kString, kString);
}
}   // namespace ns_NiStringExtraData_ctor_BSFixedString

// @f4 0x141baa150
namespace ns_NiStringExtraData_ctor {
// The vtable installed by the string-extra-data constructor.  src: RTTI
extern "C" char NiStringExtraData_vftable[];   // ??_7NiStringExtraData@@6B@

// The base constructor and the string member constructor.  src: reasoned name
extern "C" void NiExtraData_ctor(void* self);
extern "C" void BSFixedString_ctor(void* member);

// A string-valued extra data block.  src: RTTI (class key)
struct NiStringExtraData {
    void* m_vptr;            // 0x00
    uint8_t m_pad08[0x10];   // 0x08
    void* m_pString;         // 0x18
};

// Builds the extra-data block and its string member.  src: reasoned name
NiStringExtraData* NiStringExtraData_ctor(NiStringExtraData* self)
{
    NiExtraData_ctor(self);
    self->m_vptr = NiStringExtraData_vftable;
    BSFixedString_ctor(&self->m_pString);
    return self;
}
}   // namespace ns_NiStringExtraData_ctor

// @f4 0x141baa180
namespace ns_NiStringExtraData_dtor {
void BSFixedString_dtor(void* string) throw();
void NiExtraData_dtor(void* extraData) throw();

// BSFixedString as a member destructor sees it.  src: modding community
struct BSFixedString {
    ~BSFixedString() throw() { BSFixedString_dtor(this); }

    const char* data;
};

// NiExtraData; its destructor is out of line.  src: RTTI (class), modding community (layout)
class __declspec(novtable) NiExtraData {
public:
    virtual ~NiExtraData() throw() { NiExtraData_dtor(this); }

    uint32_t refCount;  // 08
    const char* name;   // 10
};

// src: RTTI
class NiStringExtraData : public NiExtraData {
public:
    virtual ~NiStringExtraData() throw();

    BSFixedString value;  // 18
};

// src: RTTI (class); releases the string, then the NiExtraData base
NiStringExtraData::~NiStringExtraData() throw()
{
}
}   // namespace ns_NiStringExtraData_dtor

// @f4 0x141baa1b0
namespace ns_NiStringExtraData_scalar_deleting_dtor {
struct LocalMemoryManager;
extern LocalMemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(LocalMemoryManager* pool, int* initFlag);
void MemoryManager_Deallocate(LocalMemoryManager* pool, void* block, int flags);
void BSFixedString_dtor(void** str);       // BSFixedString destructor
void NiExtraData_dtor(void* extraData); // NiExtraData destructor

extern const void* const NiStringExtraData_vftable[]; // NiStringExtraData::`vftable'

// src: RTTI NiStringExtraData
struct NiStringExtraData {
    const void* const* vtable;
    uint32_t refCount;
    void* name;
    void* value;
};

// src: RTTI NiStringExtraData (scalar deleting destructor)
NiStringExtraData* NiStringExtraData_ScalarDelete(NiStringExtraData* data, unsigned int flags)
{
    data->vtable = NiStringExtraData_vftable;
    BSFixedString_dtor(&data->value);
    NiExtraData_dtor(data);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, data, 0);
    }
    return data;
}
}   // namespace ns_NiStringExtraData_scalar_deleting_dtor

// @f4 0x141baa220
namespace ns_NiStringExtraData_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiStringExtraData_ms_RTTI;

class NiStringExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiStringExtraData::GetRTTI() const
{
    return &NiStringExtraData_ms_RTTI;
}
}   // namespace ns_NiStringExtraData_GetRTTI

// @f4 0x142aeeee0
namespace ns_init_NiStringExtraData_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiStringExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiStringExtraData type by name.  src: STRING "NiStringExtraData"
void init_NiStringExtraData_ms_RTTI()
{
    NiRTTI_ctor(&NiStringExtraData_ms_RTTI, "NiStringExtraData", &NiExtraData_ms_RTTI);
}
}   // namespace ns_init_NiStringExtraData_ms_RTTI
