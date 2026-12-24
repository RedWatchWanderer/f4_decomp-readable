// Functions of gamebryo/corelibs/nianimation/NiBSplineCompColorInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include "NiRefObject.h"
#include <float.h>
#include "NiPoint3.h"

// @f4 0x141c36ba0
namespace ns_NiBSplineCompColorInterpolator_CopyMembers {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x48];
	unsigned int u48;
	unsigned int u4c;
};

struct Arg1
{
	char pad00[0x48];
	unsigned int u48;
	unsigned int u4c;
};

void NiBSplineColorInterpolator_CopyMembers();

void NiBSplineCompColorInterpolator_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiBSplineColorInterpolator_CopyMembers();
	apArg1->u48 = apThis->u48;
	unsigned int v0 = apThis->u4c;
	apArg1->u4c = v0;
}
}   // namespace ns_NiBSplineCompColorInterpolator_CopyMembers

// @f4 0x141c36be0
namespace ns_NiBSplineCompColorInterpolator_LoadBinary {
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

// A record with a 8-byte field at +0x48.  src: reasoned name
struct Record {
    char unknown000[0x48];
    uint64_t value;

    void NiBSplineCompColorInterpolator_LoadBinary(File* file);
};

void NiBSplineColorInterpolator_LoadBinary(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::NiBSplineCompColorInterpolator_LoadBinary(File* file)
{
    NiBSplineColorInterpolator_LoadBinary(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 8);
}
}   // namespace ns_NiBSplineCompColorInterpolator_LoadBinary

// @f4 0x141c36c30
namespace ns_NiBSplineCompColorInterpolator_LinkObject {
void NiBSplineColorInterpolator_LinkObject();

void NiBSplineCompColorInterpolator_LinkObject(void)
{
    NiBSplineColorInterpolator_LinkObject();
    return;
}
}   // namespace ns_NiBSplineCompColorInterpolator_LinkObject

// @f4 0x141c36c40
namespace ns_NiBSplineCompColorInterpolator_RegisterStreamables {
unsigned char NiBSplineColorInterpolator_RegisterStreamables();

bool NiBSplineCompColorInterpolator_RegisterStreamables()
{
    unsigned char result = NiBSplineColorInterpolator_RegisterStreamables();
    return result != 0;
}
}   // namespace ns_NiBSplineCompColorInterpolator_RegisterStreamables

// @f4 0x141c36c60
namespace ns_NiBSplineCompColorInterpolator_SaveBinary {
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

// A record with a 8-byte field at +0x48.  src: reasoned name
struct Record {
    char unknown000[0x48];
    uint64_t value;

    void NiBSplineCompColorInterpolator_SaveBinary(File* file);
};

void NiBSplineColorInterpolator_SaveBinary(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::NiBSplineCompColorInterpolator_SaveBinary(File* file)
{
    NiBSplineColorInterpolator_SaveBinary(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 8);
}
}   // namespace ns_NiBSplineCompColorInterpolator_SaveBinary

// @f4 0x141c36d10
namespace ns_NiBSplineCompColorInterpolator_CreateObject {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        const unsigned int fence = MemoryManager_Instance_uiinitFence;
        if (fence != 2)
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
    kBSplineCompColorInterpolator = 0x74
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

class NiBSplineData;
class NiBSplineBasisData;

class NiBSplineInterpolator : public NiObject
{
protected:
    __declspec(nothrow) NiBSplineInterpolator(NiBSplineData* data, NiBSplineBasisData* basis);

private:
    char interpState[32];
};

class NiBSplineColorInterpolator : public NiBSplineInterpolator
{
public:
    __declspec(nothrow) NiBSplineColorInterpolator(NiBSplineData* data, unsigned int handle, NiBSplineBasisData* basis);

private:
    char colorState[24];
};

class NiBSplineCompColorInterpolator : public NiBSplineColorInterpolator
{
public:
    static NiObject* CreateObject();
    virtual ~NiBSplineCompColorInterpolator();

private:
    NiBSplineCompColorInterpolator()
        : NiBSplineColorInterpolator(nullptr, 0xffff, nullptr)
    {
        for (int i = 0; i < 2; ++i)
            m_afCompScalars[i] = FLT_MAX;
    }

    float m_afCompScalars[2];
};

// src: PC_PDB_2019 0x141c36d10
NiObject* NiBSplineCompColorInterpolator::CreateObject()
{
    AutoMemContext context(kBSplineCompColorInterpolator);
    return new NiBSplineCompColorInterpolator;
}
}   // namespace ns_NiBSplineCompColorInterpolator_CreateObject

// @f4 0x141c36dd0
namespace ns_NiBSplineCompColorInterpolator_ctor_NiBSplineData_u_int_NiBSplineBasisData {
struct Object
{
	void** pVtable;
	char pad08[0x40];
	unsigned __int64 u48;
};
void NiBSplineColorInterpolator_ctor_NiBSplineData_u_int_NiBSplineBasisData(Object* apThis);
extern void* NiBSplineCompColorInterpolator_vftable[];

Object* NiBSplineCompColorInterpolator_ctor_NiBSplineData_u_int_NiBSplineBasisData(Object* apThis)
{
	NiBSplineColorInterpolator_ctor_NiBSplineData_u_int_NiBSplineBasisData(apThis);
	apThis->pVtable = NiBSplineCompColorInterpolator_vftable;
	apThis->u48 = 0x7f7fffff7f7fffff;
	return apThis;
}
}   // namespace ns_NiBSplineCompColorInterpolator_ctor_NiBSplineData_u_int_NiBSplineBasisData

// @f4 0x141c36e10
namespace ns_NiBSplineCompColorInterpolator_ctor_NiColorA {
uint64_t NiBSplineColorInterpolator_ctor_NiColorA();

extern unsigned char NiBSplineCompColorInterpolator_vftable[];

uint64_t NiBSplineCompColorInterpolator_ctor_NiColorA(uint64_t arg1)
{
    NiBSplineColorInterpolator_ctor_NiColorA();
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(NiBSplineCompColorInterpolator_vftable);
    *reinterpret_cast<uint64_t*>(arg1 + 0x48) = 0x7f7fffff7f7fffffULL;
    return arg1;
}
}   // namespace ns_NiBSplineCompColorInterpolator_ctor_NiColorA

// @f4 0x141c36fe0
namespace ns_NiBSplineCompColorInterpolator_UsesCompressedControlPoints {
class NiBSplineCompColorInterpolator;

bool NiBSplineCompColorInterpolator_UsesCompressedControlPoints(const NiBSplineCompColorInterpolator*)
{
    return true;
}
}   // namespace ns_NiBSplineCompColorInterpolator_UsesCompressedControlPoints

// @f4 0x141c36ff0
namespace ns_CreateNS_NiBSplineCompColorInterpolator_Create {
void NiBSplineCompColorInterpolator_CreateObject();

void CreateNS_NiBSplineCompColorInterpolator_Create(void)
{
    NiBSplineCompColorInterpolator_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiBSplineCompColorInterpolator_Create

// @f4 0x141c37000
namespace ns_NiBSplineCompColorInterpolator_dtor {
void NiBSplineInterpolator_dtor();

void NiBSplineCompColorInterpolator_dtor(void)
{
    NiBSplineInterpolator_dtor();
    return;
}
}   // namespace ns_NiBSplineCompColorInterpolator_dtor

// @f4 0x141c37010
namespace ns_NiBSplineCompColorInterpolator_scalar_deleting_dtor {
struct MemoryManager;
struct Object;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void NiBSplineInterpolator_dtor(Object* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void FreeObject(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

Object* NiBSplineCompColorInterpolator_scalar_deleting_dtor(Object* object, uint32_t deletionFlags)
{
    NiBSplineInterpolator_dtor(object);
    if (deletionFlags & 1)
        FreeObject(object);
    return object;
}
}   // namespace ns_NiBSplineCompColorInterpolator_scalar_deleting_dtor

// @f4 0x141c37070
namespace ns_NiBSplineCompColorInterpolator_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiBSplineCompColorInterpolator_ms_RTTI;

class NiBSplineCompColorInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBSplineCompColorInterpolator::GetRTTI() const
{
    return &NiBSplineCompColorInterpolator_ms_RTTI;
}
}   // namespace ns_NiBSplineCompColorInterpolator_GetRTTI

// @f4 0x141c37080
namespace ns_NiBSplineCompColorInterpolator_Update_float_NiObjectNET_float {
void NiInterpolator_Update_float_NiObjectNET_float();

void NiBSplineCompColorInterpolator_Update_float_NiObjectNET_float(void)
{
    NiInterpolator_Update_float_NiObjectNET_float();
    return;
}
}   // namespace ns_NiBSplineCompColorInterpolator_Update_float_NiObjectNET_float

// @f4 0x141c37090
namespace ns_NiBSplineCompColorInterpolator_Update_float_NiObjectNET_NiPoint3 {
void NiInterpolator_Update_float_NiObjectNET_NiPoint3();

void NiBSplineCompColorInterpolator_Update_float_NiObjectNET_NiPoint3(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiPoint3();
    return;
}
}   // namespace ns_NiBSplineCompColorInterpolator_Update_float_NiObjectNET_NiPoint3

// @f4 0x141c370a0
namespace ns_NiBSplineCompColorInterpolator_Update_float_NiObjectNET_NiQuatTransform {
void NiInterpolator_Update_float_NiObjectNET_NiQuatTransform();

void NiBSplineCompColorInterpolator_Update_float_NiObjectNET_NiQuatTransform(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiQuatTransform();
    return;
}
}   // namespace ns_NiBSplineCompColorInterpolator_Update_float_NiObjectNET_NiQuatTransform

// @f4 0x141c370b0
namespace ns_NiBSplineCompColorInterpolator_Update_float_NiObjectNET_NiQuaternion {
void NiInterpolator_Update_float_NiObjectNET_NiQuaternion();

void NiBSplineCompColorInterpolator_Update_float_NiObjectNET_NiQuaternion(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiQuaternion();
    return;
}
}   // namespace ns_NiBSplineCompColorInterpolator_Update_float_NiObjectNET_NiQuaternion

// @f4 0x141c370c0
namespace ns_NiBSplineCompColorInterpolator_Update_float_NiObjectNET_bool {
void NiInterpolator_Update_float_NiObjectNET_bool();

void NiBSplineCompColorInterpolator_Update_float_NiObjectNET_bool(void)
{
    NiInterpolator_Update_float_NiObjectNET_bool();
    return;
}
}   // namespace ns_NiBSplineCompColorInterpolator_Update_float_NiObjectNET_bool

// @f4 0x142af1630
namespace ns_init_NiBSplineCompColorInterpolator_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBSplineCompColorInterpolator_ms_RTTI;
extern TypeInfo NiBSplineColorInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBSplineCompColorInterpolator type by name.  src: STRING "NiBSplineCompColorInterpolator"
void init_NiBSplineCompColorInterpolator_ms_RTTI()
{
    NiRTTI_ctor(&NiBSplineCompColorInterpolator_ms_RTTI, "NiBSplineCompColorInterpolator", &NiBSplineColorInterpolator_ms_RTTI);
}
}   // namespace ns_init_NiBSplineCompColorInterpolator_ms_RTTI
