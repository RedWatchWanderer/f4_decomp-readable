// Functions of gamebryo/corelibs/nianimation/NiBlendBoolInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "NiRefObject.h"

// @f4 0x141c31370
namespace ns_NiBlendBoolInterpolator_CopyMembers {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x48];
	unsigned char u48;
};

struct Arg1
{
	char pad00[0x48];
	unsigned char u48;
};

void NiBlendInterpolator_CopyMembers();

void NiBlendBoolInterpolator_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiBlendInterpolator_CopyMembers();
	unsigned char v0 = apThis->u48;
	apArg1->u48 = (unsigned char)v0;
}
}   // namespace ns_NiBlendBoolInterpolator_CopyMembers

// @f4 0x141c313a0
namespace ns_NiBlendBoolInterpolator_LoadBinary {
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

// The file's stream sits at +0x398.  src: reasoned name
struct File {
    char unknown000[0x398];
    Stream* stream;
};

// A record with a 1-byte field at +0x48.  src: reasoned name
struct Record {
    char unknown000[0x48];
    uint8_t value;

    void NiBlendBoolInterpolator_LoadBinary(File* file);
};

void NiBlendInterpolator_LoadBinary(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::NiBlendBoolInterpolator_LoadBinary(File* file)
{
    NiBlendInterpolator_LoadBinary(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 1);
}
}   // namespace ns_NiBlendBoolInterpolator_LoadBinary

// @f4 0x141c313f0
namespace ns_NiBlendBoolInterpolator_LinkObject {
void NiBlendInterpolator_LinkObject();

void NiBlendBoolInterpolator_LinkObject(void)
{
    NiBlendInterpolator_LinkObject();
    return;
}
}   // namespace ns_NiBlendBoolInterpolator_LinkObject

// @f4 0x141c31400
namespace ns_NiBlendBoolInterpolator_RegisterStreamables {
void NiBlendInterpolator_RegisterStreamables();

void NiBlendBoolInterpolator_RegisterStreamables(void)
{
    NiBlendInterpolator_RegisterStreamables();
    return;
}
}   // namespace ns_NiBlendBoolInterpolator_RegisterStreamables

// @f4 0x141c31410
namespace ns_NiBlendBoolInterpolator_SaveBinary {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t position;
};

// The file's stream sits at +0x3a0.  src: reasoned name
struct File {
    char unknown000[0x3a0];
    Stream* stream;
};

// A record with a 1-byte field at +0x48.  src: reasoned name
struct Record {
    char unknown000[0x48];
    uint8_t value;

    void NiBlendBoolInterpolator_SaveBinary(File* file);
};

void NiBlendInterpolator_SaveBinary(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::NiBlendBoolInterpolator_SaveBinary(File* file)
{
    NiBlendInterpolator_SaveBinary(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 1);
}
}   // namespace ns_NiBlendBoolInterpolator_SaveBinary

// @f4 0x141c31460
namespace ns_NiBlendBoolInterpolator_IsEqual {
// Equal when the base comparison holds and the two values match.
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
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);

    unsigned char unknown008[0x8];
};

// src: RTTI (NiBlendInterpolator)
class NiBlendInterpolator : public NiObject
{
public:
    bool NiBlendInterpolator_IsEqual(NiObject* object);   // NiBlendInterpolator::IsEqual, the base class's own

    unsigned char unknown010[0x38];
};

// src: RTTI (NiBlendBoolInterpolator); the value named in our own words.
class NiBlendBoolInterpolator : public NiBlendInterpolator
{
public:
    bool NiBlendBoolInterpolator_IsEqual(NiObject* object);

    bool value;
};

bool NiBlendBoolInterpolator::NiBlendBoolInterpolator_IsEqual(NiObject* object)
{
    if (!NiBlendInterpolator::NiBlendInterpolator_IsEqual(object))
        return false;
    NiBlendBoolInterpolator* other = static_cast<NiBlendBoolInterpolator*>(object);
    if (value != other->value)
        return false;
    return true;
}
}   // namespace ns_NiBlendBoolInterpolator_IsEqual

// @f4 0x141c314a0
namespace ns_NiBlendBoolInterpolator_CreateObject {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern unsigned char NiInterpolator_INVALID_BOOL;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kBlendBoolInterpolator = 0x74
};

extern __declspec(thread) MEM_CONTEXT etMemContextS_2;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS_2)
    {
        etMemContextS_2 = context;
    }

    ~AutoMemContext()
    {
        etMemContextS_2 = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};

class NiBlendInterpolator : public NiObject
{
protected:
    __declspec(nothrow) NiBlendInterpolator();

private:
    char interpolatorState[56];
};

class NiBlendBoolInterpolator : public NiBlendInterpolator
{
public:
    static NiObject* CreateObject();
    virtual ~NiBlendBoolInterpolator();

private:
    NiBlendBoolInterpolator() : m_bBoolValue(NiInterpolator_INVALID_BOOL) {}

    unsigned char m_bBoolValue;
};

// src: PC_PDB_2019 0x141c314a0
NiObject* NiBlendBoolInterpolator::CreateObject()
{
    AutoMemContext context(kBlendBoolInterpolator);
    return new NiBlendBoolInterpolator;
}
}   // namespace ns_NiBlendBoolInterpolator_CreateObject

// @f4 0x141c31560
namespace ns_NiBlendBoolInterpolator_ctor_bool_float_u_char {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x40];
	unsigned char u48;
};

extern unsigned char NiInterpolator_INVALID_BOOL;
extern void* NiBlendBoolInterpolator_vftable[];
void NiBlendInterpolator_ctor_bool_float_u_char();

Object* NiBlendBoolInterpolator_ctor_bool_float_u_char(Object* apThis)
{
	NiBlendInterpolator_ctor_bool_float_u_char();
	apThis->pVtable = NiBlendBoolInterpolator_vftable;
	apThis->u48 = (unsigned char)NiInterpolator_INVALID_BOOL;
	return apThis;
}
}   // namespace ns_NiBlendBoolInterpolator_ctor_bool_float_u_char

// @f4 0x141c31650
namespace ns_NiBlendBoolInterpolator_IsBoolValueSupported {
class NiBlendBoolInterpolator;

bool NiBlendBoolInterpolator_IsBoolValueSupported(const NiBlendBoolInterpolator*)
{
    return true;
}
}   // namespace ns_NiBlendBoolInterpolator_IsBoolValueSupported

// @f4 0x141c31660
namespace ns_NiBlendBoolInterpolator_ctor_void {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x40];
	unsigned char u48;
};

extern unsigned char NiInterpolator_INVALID_BOOL;
extern void* NiBlendBoolInterpolator_vftable[];
void NiBlendInterpolator_ctor_void();

Object* NiBlendBoolInterpolator_ctor_void(Object* apThis)
{
	NiBlendInterpolator_ctor_void();
	apThis->pVtable = NiBlendBoolInterpolator_vftable;
	apThis->u48 = (unsigned char)NiInterpolator_INVALID_BOOL;
	return apThis;
}
}   // namespace ns_NiBlendBoolInterpolator_ctor_void

// @f4 0x141c316a0
namespace ns_NiBlendBoolInterpolator_InterpolatorIsCorrectType {
// NiBlendBoolInterpolator_InterpolatorIsCorrectType: calls virtual function 46 of the given object (this object is not used).
// src: reasoned (name unknown)
class Inner_141c316a0 {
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
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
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
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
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
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();  // 170
};

struct Object_141c316a0 {
    uint64_t unk00;  // 00

    void NiBlendBoolInterpolator_InterpolatorIsCorrectType(Inner_141c316a0* a_object);
};

void Object_141c316a0::NiBlendBoolInterpolator_InterpolatorIsCorrectType(Inner_141c316a0* a_object)
{
    a_object->Unk2E();
}
}   // namespace ns_NiBlendBoolInterpolator_InterpolatorIsCorrectType

// @f4 0x141c318b0
namespace ns_CreateNS_NiBlendBoolInterpolator_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiBlendBoolInterpolator_CreateObject();

void CreateNS_NiBlendBoolInterpolator_Create(void)
{
    NiBlendBoolInterpolator_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiBlendBoolInterpolator_Create

// @f4 0x141c318d0
namespace ns_NiBlendBoolInterpolator_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiBlendInterpolator_dtor(void*, int);

void* NiBlendBoolInterpolator_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiBlendInterpolator_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_NiBlendBoolInterpolator_scalar_deleting_dtor

// @f4 0x141c31930
namespace ns_NiBlendBoolInterpolator_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiBlendBoolInterpolator_ms_RTTI;

class NiBlendBoolInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBlendBoolInterpolator::GetRTTI() const
{
    return &NiBlendBoolInterpolator_ms_RTTI;
}
}   // namespace ns_NiBlendBoolInterpolator_GetRTTI

// @f4 0x141c31940
namespace ns_NiBlendBoolInterpolator_Update_float_NiObjectNET_float {
void NiInterpolator_Update_float_NiObjectNET_float();

void NiBlendBoolInterpolator_Update_float_NiObjectNET_float(void)
{
    NiInterpolator_Update_float_NiObjectNET_float();
    return;
}
}   // namespace ns_NiBlendBoolInterpolator_Update_float_NiObjectNET_float

// @f4 0x141c31950
namespace ns_NiBlendBoolInterpolator_Update_float_NiObjectNET_NiColorA {
void NiInterpolator_Update_float_NiObjectNET_NiColorA();

void NiBlendBoolInterpolator_Update_float_NiObjectNET_NiColorA(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiColorA();
    return;
}
}   // namespace ns_NiBlendBoolInterpolator_Update_float_NiObjectNET_NiColorA

// @f4 0x141c31960
namespace ns_NiBlendBoolInterpolator_Update_float_NiObjectNET_NiPoint3 {
void NiInterpolator_Update_float_NiObjectNET_NiPoint3();

void NiBlendBoolInterpolator_Update_float_NiObjectNET_NiPoint3(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiPoint3();
    return;
}
}   // namespace ns_NiBlendBoolInterpolator_Update_float_NiObjectNET_NiPoint3

// @f4 0x141c31970
namespace ns_NiBlendBoolInterpolator_Update_float_NiObjectNET_NiQuatTransform {
void NiInterpolator_Update_float_NiObjectNET_NiQuatTransform();

void NiBlendBoolInterpolator_Update_float_NiObjectNET_NiQuatTransform(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiQuatTransform();
    return;
}
}   // namespace ns_NiBlendBoolInterpolator_Update_float_NiObjectNET_NiQuatTransform

// @f4 0x141c31980
namespace ns_NiBlendBoolInterpolator_Update_float_NiObjectNET_NiQuaternion {
void NiInterpolator_Update_float_NiObjectNET_NiQuaternion();

void NiBlendBoolInterpolator_Update_float_NiObjectNET_NiQuaternion(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiQuaternion();
    return;
}
}   // namespace ns_NiBlendBoolInterpolator_Update_float_NiObjectNET_NiQuaternion

// @f4 0x142af14a0
namespace ns_init_NiBlendBoolInterpolator_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBlendBoolInterpolator_ms_RTTI;
extern TypeInfo NiBlendInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBlendBoolInterpolator type by name.  src: STRING "NiBlendBoolInterpolator"
void init_NiBlendBoolInterpolator_ms_RTTI()
{
    NiRTTI_ctor(&NiBlendBoolInterpolator_ms_RTTI, "NiBlendBoolInterpolator", &NiBlendInterpolator_ms_RTTI);
}
}   // namespace ns_init_NiBlendBoolInterpolator_ms_RTTI
