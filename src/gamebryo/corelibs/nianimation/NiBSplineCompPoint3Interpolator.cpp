// Functions of gamebryo/corelibs/nianimation/NiBSplineCompPoint3Interpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <float.h>
#include <stdint.h>

// @f4 0x141c37790
namespace ns_NiBSplineCompPoint3Interpolator_CopyMembers {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x40];
	unsigned int u40;
	unsigned int u44;
};

struct Arg1
{
	char pad00[0x40];
	unsigned int u40;
	unsigned int u44;
};

void NiBSplinePoint3Interpolator_CopyMembers();

void NiBSplineCompPoint3Interpolator_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiBSplinePoint3Interpolator_CopyMembers();
	apArg1->u40 = apThis->u40;
	unsigned int v0 = apThis->u44;
	apArg1->u44 = v0;
}
}   // namespace ns_NiBSplineCompPoint3Interpolator_CopyMembers

// @f4 0x141c377d0
namespace ns_NiBSplineCompPoint3Interpolator_LoadBinary {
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

// A record with a 8-byte field at +0x40.  src: reasoned name
struct Record {
    char unknown000[0x40];
    uint64_t value;

    void NiBSplineCompPoint3Interpolator_LoadBinary(File* file);
};

void NiBSplinePoint3Interpolator_LoadBinary(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::NiBSplineCompPoint3Interpolator_LoadBinary(File* file)
{
    NiBSplinePoint3Interpolator_LoadBinary(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 8);
}
}   // namespace ns_NiBSplineCompPoint3Interpolator_LoadBinary

// @f4 0x141c37820
namespace ns_NiBSplineCompPoint3Interpolator_LinkObject {
void NiBSplinePoint3Interpolator_LinkObject();

void NiBSplineCompPoint3Interpolator_LinkObject(void)
{
    NiBSplinePoint3Interpolator_LinkObject();
    return;
}
}   // namespace ns_NiBSplineCompPoint3Interpolator_LinkObject

// @f4 0x141c37830
namespace ns_NiBSplineCompPoint3Interpolator_RegisterStreamables {
unsigned char NiBSplinePoint3Interpolator_RegisterStreamables();

bool NiBSplineCompPoint3Interpolator_RegisterStreamables()
{
    unsigned char result = NiBSplinePoint3Interpolator_RegisterStreamables();
    return result != 0;
}
}   // namespace ns_NiBSplineCompPoint3Interpolator_RegisterStreamables

// @f4 0x141c37850
namespace ns_NiBSplineCompPoint3Interpolator_SaveBinary {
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

// A record with a 8-byte field at +0x40.  src: reasoned name
struct Record {
    char unknown000[0x40];
    uint64_t value;

    void NiBSplineCompPoint3Interpolator_SaveBinary(File* file);
};

void NiBSplinePoint3Interpolator_SaveBinary(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::NiBSplineCompPoint3Interpolator_SaveBinary(File* file)
{
    NiBSplinePoint3Interpolator_SaveBinary(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 8);
}
}   // namespace ns_NiBSplineCompPoint3Interpolator_SaveBinary

// @f4 0x141c37900
namespace ns_NiBSplineCompPoint3Interpolator_CreateObject {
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
    kBSplineCompPoint3Interpolator = 0x74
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

struct NiPoint3
{
    NiPoint3() : x(0.0f), y(0.0f), z(0.0f) {}
    float x, y, z;
};

class NiBSplinePoint3Interpolator : public NiBSplineInterpolator
{
public:
    __declspec(nothrow) NiBSplinePoint3Interpolator(NiBSplineData* data, unsigned int handle, NiBSplineBasisData* basis);
    virtual ~NiBSplinePoint3Interpolator();

private:
    NiPoint3 m_kPoint3Value;
    unsigned int m_kPoint3CPHandle;
};

class NiBSplineCompPoint3Interpolator : public NiBSplinePoint3Interpolator
{
public:
    static NiObject* CreateObject();
    virtual ~NiBSplineCompPoint3Interpolator();

private:
    NiBSplineCompPoint3Interpolator()
        : NiBSplinePoint3Interpolator(nullptr, 0xffff, nullptr)
    {
        for (int i = 0; i < 2; ++i)
            m_afCompScalars[i] = FLT_MAX;
    }

    float m_afCompScalars[2];
};

// src: PC_PDB_2019 0x141c37900
NiObject* NiBSplineCompPoint3Interpolator::CreateObject()
{
    AutoMemContext context(kBSplineCompPoint3Interpolator);
    NiBSplineCompPoint3Interpolator* object = new NiBSplineCompPoint3Interpolator;
    return object;
}
}   // namespace ns_NiBSplineCompPoint3Interpolator_CreateObject

// @f4 0x141c379c0
namespace ns_NiBSplineCompPoint3Interpolator_ctor_NiBSplineData_u_int_NiBSplineBasisData {
struct Object
{
	void** pVtable;
	char pad08[0x38];
	unsigned __int64 u40;
};
void NiBSplinePoint3Interpolator_ctor_NiBSplineData_u_int_NiBSplineBasisData(Object* apThis);
extern void* NiBSplineCompPoint3Interpolator_vftable[];

Object* NiBSplineCompPoint3Interpolator_ctor_NiBSplineData_u_int_NiBSplineBasisData(Object* apThis)
{
	NiBSplinePoint3Interpolator_ctor_NiBSplineData_u_int_NiBSplineBasisData(apThis);
	apThis->pVtable = NiBSplineCompPoint3Interpolator_vftable;
	apThis->u40 = 0x7f7fffff7f7fffff;
	return apThis;
}
}   // namespace ns_NiBSplineCompPoint3Interpolator_ctor_NiBSplineData_u_int_NiBSplineBasisData

// @f4 0x141c37a00
namespace ns_NiBSplineCompPoint3Interpolator_ctor_NiPoint3 {
struct Object
{
	void** pVtable;
	char pad08[0x38];
	unsigned __int64 u40;
};
void NiBSplinePoint3Interpolator_ctor_NiPoint3(Object* apThis);
extern void* NiBSplineCompPoint3Interpolator_vftable[];

Object* NiBSplineCompPoint3Interpolator_ctor_NiPoint3(Object* apThis)
{
	NiBSplinePoint3Interpolator_ctor_NiPoint3(apThis);
	apThis->pVtable = NiBSplineCompPoint3Interpolator_vftable;
	apThis->u40 = 0x7f7fffff7f7fffff;
	return apThis;
}
}   // namespace ns_NiBSplineCompPoint3Interpolator_ctor_NiPoint3

// @f4 0x141c37bb0
namespace ns_NiBSplineCompPoint3Interpolator_UsesCompressedControlPoints {
class NiBSplineCompPoint3Interpolator;

bool NiBSplineCompPoint3Interpolator_UsesCompressedControlPoints(const NiBSplineCompPoint3Interpolator*)
{
    return true;
}
}   // namespace ns_NiBSplineCompPoint3Interpolator_UsesCompressedControlPoints

// @f4 0x141c37bc0
namespace ns_CreateNS_NiBSplineCompPoint3Interpolator_Create {
void NiBSplineCompPoint3Interpolator_CreateObject();

void CreateNS_NiBSplineCompPoint3Interpolator_Create(void)
{
    NiBSplineCompPoint3Interpolator_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiBSplineCompPoint3Interpolator_Create

// @f4 0x141c37bd0
namespace ns_NiBSplineCompPoint3Interpolator_dtor {
void NiBSplineInterpolator_dtor();

void NiBSplineCompPoint3Interpolator_dtor(void)
{
    NiBSplineInterpolator_dtor();
    return;
}
}   // namespace ns_NiBSplineCompPoint3Interpolator_dtor

// @f4 0x141c37be0
namespace ns_NiBSplinePoint3Interpolator_dtor {
void NiBSplineInterpolator_dtor();

void NiBSplinePoint3Interpolator_dtor(void)
{
    NiBSplineInterpolator_dtor();
    return;
}
}   // namespace ns_NiBSplinePoint3Interpolator_dtor

// @f4 0x141c37bf0
namespace ns_NiBSplineCompPoint3Interpolator_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiBSplineInterpolator_dtor(void*, int);

void* NiBSplineCompPoint3Interpolator_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiBSplineInterpolator_dtor(apArg1, apArg2);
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
}   // namespace ns_NiBSplineCompPoint3Interpolator_scalar_deleting_dtor

// @f4 0x141c37c50
namespace ns_NiBSplineCompPoint3Interpolator_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiBSplineCompPoint3Interpolator_ms_RTTI;

class NiBSplineCompPoint3Interpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBSplineCompPoint3Interpolator::GetRTTI() const
{
    return &NiBSplineCompPoint3Interpolator_ms_RTTI;
}
}   // namespace ns_NiBSplineCompPoint3Interpolator_GetRTTI

// @f4 0x141c37c60
namespace ns_NiBSplineCompPoint3Interpolator_Update_float_NiObjectNET_float {
void NiInterpolator_Update_float_NiObjectNET_float();

void NiBSplineCompPoint3Interpolator_Update_float_NiObjectNET_float(void)
{
    NiInterpolator_Update_float_NiObjectNET_float();
    return;
}
}   // namespace ns_NiBSplineCompPoint3Interpolator_Update_float_NiObjectNET_float

// @f4 0x141c37c70
namespace ns_NiBSplineCompPoint3Interpolator_Update_float_NiObjectNET_NiColorA {
void NiInterpolator_Update_float_NiObjectNET_NiColorA();

void NiBSplineCompPoint3Interpolator_Update_float_NiObjectNET_NiColorA(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiColorA();
    return;
}
}   // namespace ns_NiBSplineCompPoint3Interpolator_Update_float_NiObjectNET_NiColorA

// @f4 0x141c37c80
namespace ns_NiBSplineCompPoint3Interpolator_Update_float_NiObjectNET_NiQuatTransform {
void NiInterpolator_Update_float_NiObjectNET_NiQuatTransform();

void NiBSplineCompPoint3Interpolator_Update_float_NiObjectNET_NiQuatTransform(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiQuatTransform();
    return;
}
}   // namespace ns_NiBSplineCompPoint3Interpolator_Update_float_NiObjectNET_NiQuatTransform

// @f4 0x141c37c90
namespace ns_NiBSplineCompPoint3Interpolator_Update_float_NiObjectNET_NiQuaternion {
void NiInterpolator_Update_float_NiObjectNET_NiQuaternion();

void NiBSplineCompPoint3Interpolator_Update_float_NiObjectNET_NiQuaternion(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiQuaternion();
    return;
}
}   // namespace ns_NiBSplineCompPoint3Interpolator_Update_float_NiObjectNET_NiQuaternion

// @f4 0x141c37ca0
namespace ns_NiBSplineCompPoint3Interpolator_Update_float_NiObjectNET_bool {
void NiInterpolator_Update_float_NiObjectNET_bool();

void NiBSplineCompPoint3Interpolator_Update_float_NiObjectNET_bool(void)
{
    NiInterpolator_Update_float_NiObjectNET_bool();
    return;
}
}   // namespace ns_NiBSplineCompPoint3Interpolator_Update_float_NiObjectNET_bool

// @f4 0x142af1670
namespace ns_init_NiBSplineCompPoint3Interpolator_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBSplineCompPoint3Interpolator_ms_RTTI;
extern TypeInfo NiBSplinePoint3Interpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBSplineCompPoint3Interpolator type by name.  src: STRING "NiBSplineCompPoint3Interpolator"
void init_NiBSplineCompPoint3Interpolator_ms_RTTI()
{
    NiRTTI_ctor(&NiBSplineCompPoint3Interpolator_ms_RTTI, "NiBSplineCompPoint3Interpolator", &NiBSplinePoint3Interpolator_ms_RTTI);
}
}   // namespace ns_init_NiBSplineCompPoint3Interpolator_ms_RTTI
