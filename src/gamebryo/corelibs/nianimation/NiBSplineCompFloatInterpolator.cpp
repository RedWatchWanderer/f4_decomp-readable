// Functions of gamebryo/corelibs/nianimation/NiBSplineCompFloatInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <float.h>
#include <stdint.h>

// @f4 0x141c371c0
namespace ns_NiBSplineCompFloatInterpolator_CopyMembers {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x38];
	unsigned int u38;
	unsigned int u3c;
};

struct Arg1
{
	char pad00[0x38];
	unsigned int u38;
	unsigned int u3c;
};

void NiBSplineFloatInterpolator_CopyMembers();

void NiBSplineCompFloatInterpolator_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiBSplineFloatInterpolator_CopyMembers();
	apArg1->u38 = apThis->u38;
	unsigned int v0 = apThis->u3c;
	apArg1->u3c = v0;
}
}   // namespace ns_NiBSplineCompFloatInterpolator_CopyMembers

// @f4 0x141c37200
namespace ns_NiBSplineCompFloatInterpolator_LoadBinary {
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

// A record with a 8-byte field at +0x38.  src: reasoned name
struct Record {
    char unknown000[0x38];
    uint64_t value;

    void NiBSplineCompFloatInterpolator_LoadBinary(File* file);
};

void NiBSplineFloatInterpolator_LoadBinary(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::NiBSplineCompFloatInterpolator_LoadBinary(File* file)
{
    NiBSplineFloatInterpolator_LoadBinary(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 8);
}
}   // namespace ns_NiBSplineCompFloatInterpolator_LoadBinary

// @f4 0x141c37250
namespace ns_NiBSplineCompFloatInterpolator_LinkObject {
void NiBSplineFloatInterpolator_LinkObject();

void NiBSplineCompFloatInterpolator_LinkObject(void)
{
    NiBSplineFloatInterpolator_LinkObject();
    return;
}
}   // namespace ns_NiBSplineCompFloatInterpolator_LinkObject

// @f4 0x141c37260
namespace ns_NiBSplineCompFloatInterpolator_RegisterStreamables {
unsigned char NiBSplineFloatInterpolator_RegisterStreamables();

bool NiBSplineCompFloatInterpolator_RegisterStreamables()
{
    unsigned char result = NiBSplineFloatInterpolator_RegisterStreamables();
    return result != 0;
}
}   // namespace ns_NiBSplineCompFloatInterpolator_RegisterStreamables

// @f4 0x141c37280
namespace ns_NiBSplineCompFloatInterpolator_SaveBinary {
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

// A record with a 8-byte field at +0x38.  src: reasoned name
struct Record {
    char unknown000[0x38];
    uint64_t value;

    void NiBSplineCompFloatInterpolator_SaveBinary(File* file);
};

void NiBSplineFloatInterpolator_SaveBinary(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::NiBSplineCompFloatInterpolator_SaveBinary(File* file)
{
    NiBSplineFloatInterpolator_SaveBinary(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 8);
}
}   // namespace ns_NiBSplineCompFloatInterpolator_SaveBinary

// @f4 0x141c373f0
namespace ns_NiBSplineCompFloatInterpolator_ctor_NiBSplineData_u_int_NiBSplineBasisData {
struct Object
{
	void** pVtable;
	char pad08[0x30];
	unsigned __int64 u38;
};
void NiBSplineFloatInterpolator_ctor_NiBSplineData_u_int_NiBSplineBasisData(Object* apThis);
extern void* NiBSplineCompFloatInterpolator_vftable[];

Object* NiBSplineCompFloatInterpolator_ctor_NiBSplineData_u_int_NiBSplineBasisData(Object* apThis)
{
	NiBSplineFloatInterpolator_ctor_NiBSplineData_u_int_NiBSplineBasisData(apThis);
	apThis->pVtable = NiBSplineCompFloatInterpolator_vftable;
	apThis->u38 = 0x7f7fffff7f7fffff;
	return apThis;
}
}   // namespace ns_NiBSplineCompFloatInterpolator_ctor_NiBSplineData_u_int_NiBSplineBasisData

// @f4 0x141c37430
namespace ns_NiBSplineCompFloatInterpolator_ctor_float {
struct Object
{
	void** pVtable;
	char pad08[0x30];
	unsigned __int64 u38;
};
void NiBSplineFloatInterpolator_ctor_float(Object* apThis);
extern void* NiBSplineCompFloatInterpolator_vftable[];

Object* NiBSplineCompFloatInterpolator_ctor_float(Object* apThis)
{
	NiBSplineFloatInterpolator_ctor_float(apThis);
	apThis->pVtable = NiBSplineCompFloatInterpolator_vftable;
	apThis->u38 = 0x7f7fffff7f7fffff;
	return apThis;
}
}   // namespace ns_NiBSplineCompFloatInterpolator_ctor_float

// @f4 0x141c375a0
namespace ns_NiBSplineCompFloatInterpolator_UsesCompressedControlPoints {
class NiBSplineCompFloatInterpolator;

bool NiBSplineCompFloatInterpolator_UsesCompressedControlPoints(const NiBSplineCompFloatInterpolator*)
{
    return true;
}
}   // namespace ns_NiBSplineCompFloatInterpolator_UsesCompressedControlPoints

// @f4 0x141c375b0
namespace ns_CreateNS_NiBSplineCompFloatInterpolator_Create {
void NiBSplineCompFloatInterpolator_CreateObject();

void CreateNS_NiBSplineCompFloatInterpolator_Create(void)
{
    NiBSplineCompFloatInterpolator_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiBSplineCompFloatInterpolator_Create

// @f4 0x141c375c0
namespace ns_NiBSplineCompFloatInterpolator_dtor {
void NiBSplineInterpolator_dtor();

void NiBSplineCompFloatInterpolator_dtor(void)
{
    NiBSplineInterpolator_dtor();
    return;
}
}   // namespace ns_NiBSplineCompFloatInterpolator_dtor

// @f4 0x141c375d0
namespace ns_NiBSplineFloatInterpolator_dtor {
void NiBSplineInterpolator_dtor();

void NiBSplineFloatInterpolator_dtor(void)
{
    NiBSplineInterpolator_dtor();
    return;
}
}   // namespace ns_NiBSplineFloatInterpolator_dtor

// @f4 0x141c375e0
namespace ns_NiBSplineCompFloatInterpolator_scalar_deleting_dtor {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline MemoryManager* GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return &MemoryManager_Instance_cbuffer;
}

struct Object;

void NiBSplineInterpolator_dtor(Object* object);

// Deleting destructor: destroys the object and frees it when asked to.
Object* NiBSplineCompFloatInterpolator_scalar_deleting_dtor(Object* object, uint32_t flags)
{
    NiBSplineInterpolator_dtor(object);
    if (flags & 1)
        MemoryManager_Deallocate(GetMemoryManager(), object, false);
    return object;
}
}   // namespace ns_NiBSplineCompFloatInterpolator_scalar_deleting_dtor

// @f4 0x141c37640
namespace ns_NiBSplineCompFloatInterpolator_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiBSplineCompFloatInterpolator_ms_RTTI;

class NiBSplineCompFloatInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBSplineCompFloatInterpolator::GetRTTI() const
{
    return &NiBSplineCompFloatInterpolator_ms_RTTI;
}
}   // namespace ns_NiBSplineCompFloatInterpolator_GetRTTI

// @f4 0x141c37650
namespace ns_NiBSplineCompFloatInterpolator_Update_float_NiObjectNET_NiColorA {
void NiInterpolator_Update_float_NiObjectNET_NiColorA();

void NiBSplineCompFloatInterpolator_Update_float_NiObjectNET_NiColorA(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiColorA();
    return;
}
}   // namespace ns_NiBSplineCompFloatInterpolator_Update_float_NiObjectNET_NiColorA

// @f4 0x141c37660
namespace ns_NiBSplineCompFloatInterpolator_Update_float_NiObjectNET_NiPoint3 {
// src: PC_PDB_2019 0x141c37660
class NiObjectNET;

class NiInterpolator
{
public:
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiPoint3& kValue);
};

class NiBSplineFloatInterpolator : public NiInterpolator
{
};

class NiBSplineCompFloatInterpolator : public NiBSplineFloatInterpolator
{
public:
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiPoint3& kValue) override;
};

// src: PC_PDB_2019 0x141c37660
bool NiBSplineCompFloatInterpolator::Update(float fTime, NiObjectNET* pkInterpTarget, NiPoint3& kValue)
{
    return NiInterpolator::Update(fTime, pkInterpTarget, kValue);
}
}   // namespace ns_NiBSplineCompFloatInterpolator_Update_float_NiObjectNET_NiPoint3

// @f4 0x141c37670
namespace ns_NiBSplineCompFloatInterpolator_Update_float_NiObjectNET_NiQuatTransform {
void NiInterpolator_Update_float_NiObjectNET_NiQuatTransform();

void NiBSplineCompFloatInterpolator_Update_float_NiObjectNET_NiQuatTransform(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiQuatTransform();
    return;
}
}   // namespace ns_NiBSplineCompFloatInterpolator_Update_float_NiObjectNET_NiQuatTransform

// @f4 0x141c37680
namespace ns_NiBSplineCompFloatInterpolator_Update_float_NiObjectNET_NiQuaternion {
void NiInterpolator_Update_float_NiObjectNET_NiQuaternion();

void NiBSplineCompFloatInterpolator_Update_float_NiObjectNET_NiQuaternion(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiQuaternion();
    return;
}
}   // namespace ns_NiBSplineCompFloatInterpolator_Update_float_NiObjectNET_NiQuaternion

// @f4 0x141c37690
namespace ns_NiBSplineCompFloatInterpolator_Update_float_NiObjectNET_bool {
void NiInterpolator_Update_float_NiObjectNET_bool();

void NiBSplineCompFloatInterpolator_Update_float_NiObjectNET_bool(void)
{
    NiInterpolator_Update_float_NiObjectNET_bool();
    return;
}
}   // namespace ns_NiBSplineCompFloatInterpolator_Update_float_NiObjectNET_bool

// @f4 0x142af1650
namespace ns_init_NiBSplineCompFloatInterpolator_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBSplineCompFloatInterpolator_ms_RTTI;
extern TypeInfo NiBSplineFloatInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBSplineCompFloatInterpolator type by name.  src: STRING "NiBSplineCompFloatInterpolator"
void init_NiBSplineCompFloatInterpolator_ms_RTTI()
{
    NiRTTI_ctor(&NiBSplineCompFloatInterpolator_ms_RTTI, "NiBSplineCompFloatInterpolator", &NiBSplineFloatInterpolator_ms_RTTI);
}
}   // namespace ns_init_NiBSplineCompFloatInterpolator_ms_RTTI
