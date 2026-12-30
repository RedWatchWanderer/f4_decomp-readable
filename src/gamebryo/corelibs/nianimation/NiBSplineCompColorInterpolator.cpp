// Functions of gamebryo/corelibs/nianimation/NiBSplineCompColorInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include "NiRefObject.h"
#include <float.h>
#include "NiPoint3.h"
#include "types/NiBSplineData.h"
#include "types/NiBSplineBasisData.h"

// @f4 0x141c36ba0
namespace ns_NiBSplineCompColorInterpolator_CopyMembers {
struct NiBSplineCompColorInterpolator;
struct Arg1;

struct NiBSplineCompColorInterpolator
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

void NiBSplineCompColorInterpolator_CopyMembers(NiBSplineCompColorInterpolator* apThis, Arg1* apArg1)
{
	NiBSplineColorInterpolator_CopyMembers();
	apArg1->u48 = apThis->u48;
	unsigned int u4c2 = apThis->u4c;
	apArg1->u4c = u4c2;
}
}   // namespace ns_NiBSplineCompColorInterpolator_CopyMembers

// @f4 0x141c36be0
namespace ns_NiBSplineCompColorInterpolator_LoadBinary {
// A byte stream.  src: reasoned name
struct NiBinaryStream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t m_uiAbsoluteCurrentPos;
};

// The file's stream sits at +0x398.  src: reasoned name
struct NiStream {
    char unknown000[0x398];
    NiBinaryStream* m_pkIstr;
};

// A record with a 8-byte field at +0x48.  src: reasoned name
struct NiBSplineCompColorInterpolator {
    char unknown000[0x48];
    uint64_t m_afCompScalars;

    void NiBSplineCompColorInterpolator_LoadBinary(NiStream* file);
};

void NiBSplineColorInterpolator_LoadBinary(NiBSplineCompColorInterpolator* record, NiStream* file);

// Reads the field from the file after the shared setup.
void NiBSplineCompColorInterpolator::NiBSplineCompColorInterpolator_LoadBinary(NiStream* file)
{
    NiBSplineColorInterpolator_LoadBinary(this, file);
    NiBinaryStream* s = file->m_pkIstr;
    s->m_uiAbsoluteCurrentPos += s->Read(&m_afCompScalars, 8);
}
}   // namespace ns_NiBSplineCompColorInterpolator_LoadBinary

// @f4 0x141c36c30
void NiBSplineColorInterpolator_LinkObject();

void NiBSplineCompColorInterpolator_LinkObject(void)
{
    NiBSplineColorInterpolator_LinkObject();
    return;
}

// @f4 0x141c36c40
unsigned char NiBSplineColorInterpolator_RegisterStreamables();

bool NiBSplineCompColorInterpolator_RegisterStreamables()
{
    unsigned char result = NiBSplineColorInterpolator_RegisterStreamables();
    return result != 0;
}

// @f4 0x141c36c60
namespace ns_NiBSplineCompColorInterpolator_SaveBinary {
// A byte stream.  src: reasoned name
struct NiBinaryStream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t m_uiAbsoluteCurrentPos;
};

// The file's stream sits at +0x3a0.  src: reasoned name
struct NiStream {
    char unknown000[0x3a0];
    NiBinaryStream* m_pkOstr;
};

// A record with a 8-byte field at +0x48.  src: reasoned name
struct NiBSplineCompColorInterpolator {
    char unknown000[0x48];
    uint64_t m_afCompScalars;

    void NiBSplineCompColorInterpolator_SaveBinary(NiStream* file);
};

void NiBSplineColorInterpolator_SaveBinary(NiBSplineCompColorInterpolator* record, NiStream* file);

// Reads the field from the file after the shared setup.
void NiBSplineCompColorInterpolator::NiBSplineCompColorInterpolator_SaveBinary(NiStream* file)
{
    NiBSplineColorInterpolator_SaveBinary(this, file);
    NiBinaryStream* s = file->m_pkOstr;
    s->m_uiAbsoluteCurrentPos += s->Read(&m_afCompScalars, 8);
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

extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext()
    {
        etMemContextS = previousContext;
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
namespace ns_NiBSplineCompColorInterpolator_ctor_NiBSplineData {
struct NiBSplineCompColorInterpolator
{
	void** pVtable;
	char pad08[0x40];
	unsigned __int64 m_afCompScalars;
};
void NiBSplineColorInterpolator_ctor_NiBSplineData(NiBSplineCompColorInterpolator* apThis);
extern void* NiBSplineCompColorInterpolator_vftable[];

NiBSplineCompColorInterpolator* NiBSplineCompColorInterpolator_ctor_NiBSplineData(NiBSplineCompColorInterpolator* apThis)
{
	NiBSplineColorInterpolator_ctor_NiBSplineData(apThis);
	apThis->pVtable = NiBSplineCompColorInterpolator_vftable;
	apThis->m_afCompScalars = 0x7f7fffff7f7fffff;
	return apThis;
}
}   // namespace ns_NiBSplineCompColorInterpolator_ctor_NiBSplineData

// @f4 0x141c36e10
uint64_t NiBSplineColorInterpolator_ctor_NiColorA();

extern unsigned char NiBSplineCompColorInterpolator_vftable[];

uint64_t NiBSplineCompColorInterpolator_ctor_NiColorA(uint64_t self)
{
    NiBSplineColorInterpolator_ctor_NiColorA();
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(NiBSplineCompColorInterpolator_vftable);
    *reinterpret_cast<uint64_t*>(self + 0x48) = 0x7f7fffff7f7fffffULL;
    return self;
}

// @f4 0x141c36fe0
class NiBSplineCompColorInterpolator;

bool NiBSplineCompColorInterpolator_UsesCompressedControlPoints(const NiBSplineCompColorInterpolator*)
{
    return true;
}

// @f4 0x141c36ff0
void NiBSplineCompColorInterpolator_CreateObject();

void CreateNS_NiBSplineCompColorInterpolator_Create(void)
{
    NiBSplineCompColorInterpolator_CreateObject();
    return;
}

// @f4 0x141c37000
void NiBSplineInterpolator_dtor();

void NiBSplineCompColorInterpolator_dtor(void)
{
    NiBSplineInterpolator_dtor();
    return;
}

// @f4 0x141c37010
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
void NiInterpolator_Update();

void NiBSplineCompColorInterpolator_Update(void)
{
    NiInterpolator_Update();
    return;
}

// @f4 0x141c37090
void NiInterpolator_Update_NiPoint3();

void NiBSplineCompColorInterpolator_Update_NiPoint3(void)
{
    NiInterpolator_Update_NiPoint3();
    return;
}

// @f4 0x141c370a0
void NiInterpolator_Update_NiQuatTransform();

void NiBSplineCompColorInterpolator_Update_NiQuatTransform(void)
{
    NiInterpolator_Update_NiQuatTransform();
    return;
}

// @f4 0x141c370b0
void NiInterpolator_Update_NiQuaternion();

void NiBSplineCompColorInterpolator_Update_NiQuaternion(void)
{
    NiInterpolator_Update_NiQuaternion();
    return;
}

// @f4 0x141c370c0
void NiInterpolator_Update_bool();

void NiBSplineCompColorInterpolator_Update_bool(void)
{
    NiInterpolator_Update_bool();
    return;
}

// @f4 0x142af1630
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
