// Functions of gamebryo/corelibs/nianimation/BSRotAccumTransfInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141c49290
namespace ns_BSRotAccumTransfInterpolator_LoadBinary {
void NiTransformInterpolator_LoadBinary();

void BSRotAccumTransfInterpolator_LoadBinary(void)
{
    NiTransformInterpolator_LoadBinary();
    return;
}
}   // namespace ns_BSRotAccumTransfInterpolator_LoadBinary

// @f4 0x141c492a0
namespace ns_BSRotAccumTransfInterpolator_LinkObject {
__int64 NiTransformInterpolator_LinkObject();

__int64 BSRotAccumTransfInterpolator_LinkObject(__int64 obj)
{
    __int64 ptr2;
    __int64 result = NiTransformInterpolator_LinkObject();
    __int64 ptr = *(__int64*)((char*)obj + 0x38);
    if (ptr != 0) {
        result = (unsigned int)*(unsigned short*)((char*)ptr + 0x10);
        ptr2 = *(__int64*)((char*)ptr + 0x28);
        if ((unsigned int)result != 0) {
            *(int*)((char*)obj + 0x48) = (unsigned int)*(int*)((char*)ptr2 + 4);
            *(int*)((char*)obj + 0x4c) = (unsigned int)*(int*)((char*)ptr2 + 8);
            *(int*)((char*)obj + 0x50) = (unsigned int)*(int*)((char*)ptr2 + 0xc);
            result = (unsigned int)*(int*)((char*)ptr2 + 0x10);
            *(int*)((char*)obj + 0x54) = (unsigned int)result;
        }
    }
    return result;
}
}   // namespace ns_BSRotAccumTransfInterpolator_LinkObject

// @f4 0x141c492f0
namespace ns_BSRotAccumTransfInterpolator_RegisterStreamables {
void NiTransformInterpolator_RegisterStreamables();

void BSRotAccumTransfInterpolator_RegisterStreamables(void)
{
    NiTransformInterpolator_RegisterStreamables();
    return;
}
}   // namespace ns_BSRotAccumTransfInterpolator_RegisterStreamables

// @f4 0x141c49300
namespace ns_BSRotAccumTransfInterpolator_SaveBinary {
class NiStream;

class NiTransformInterpolator
{
public:
    virtual void SaveBinary(NiStream& arStream);
};

class BSRotAccumTransfInterpolator : public NiTransformInterpolator
{
public:
    virtual void SaveBinary(NiStream& arStream) override;
};

// src: PC_PDB_2019 0x141c49300
void BSRotAccumTransfInterpolator::SaveBinary(NiStream& arStream)
{
    NiTransformInterpolator::SaveBinary(arStream);
}
}   // namespace ns_BSRotAccumTransfInterpolator_SaveBinary

// @f4 0x141c49310
namespace ns_BSRotAccumTransfInterpolator_IsEqual {
void NiTransformInterpolator_IsEqual();

void BSRotAccumTransfInterpolator_IsEqual(void)
{
    NiTransformInterpolator_IsEqual();
    return;
}
}   // namespace ns_BSRotAccumTransfInterpolator_IsEqual

// @f4 0x141c49320
namespace ns_BSRotAccumTransfInterpolator_CreateObject {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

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
    kRotAccumTransfInterpolator = 0x74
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

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();

private:
    volatile long m_uiRefCount;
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


struct NiRefData
{
};

class NiTransformInterpolator : public NiObject
{
public:
    __declspec(nothrow) NiTransformInterpolator(NiRefData* data);

private:
    char interpolatorState[56];
};

static_assert(sizeof(NiTransformInterpolator) == 72, "layout");

struct NiQuaternion
{
    unsigned int x, y, z, w;

    NiQuaternion() {}
    NiQuaternion(const NiQuaternion& other)
        : x(other.x), y(other.y), z(other.z), w(other.w) {}
};

extern const NiQuaternion NiQuaternion_IDENTITY;

class BSRotAccumTransfInterpolator : public NiTransformInterpolator
{
public:
    static NiObject* CreateObject();

private:
    BSRotAccumTransfInterpolator()
        : NiTransformInterpolator(nullptr), PrevKeyRot(NiQuaternion_IDENTITY)
    {
    }

    NiQuaternion PrevKeyRot;
};

static_assert(sizeof(BSRotAccumTransfInterpolator) == 88, "layout");

// src: PC_PDB_2019 0x141c49320
NiObject* BSRotAccumTransfInterpolator::CreateObject()
{
    AutoMemContext context(kRotAccumTransfInterpolator);
    return new BSRotAccumTransfInterpolator;
}
}   // namespace ns_BSRotAccumTransfInterpolator_CreateObject

// @f4 0x141c49510
namespace ns_BSRotAccumTransfInterpolator_CopyMembers {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x48];
	unsigned int u48;
	unsigned int u4c;
	unsigned int u50;
	unsigned int u54;
};

struct Arg1
{
	char pad00[0x48];
	unsigned int u48;
	unsigned int u4c;
	unsigned int u50;
	unsigned int u54;
};

void NiTransformInterpolator_CopyMembers();

void BSRotAccumTransfInterpolator_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiTransformInterpolator_CopyMembers();
	apArg1->u48 = apThis->u48;
	apArg1->u4c = apThis->u4c;
	apArg1->u50 = apThis->u50;
	unsigned int v0 = apThis->u54;
	apArg1->u54 = v0;
}
}   // namespace ns_BSRotAccumTransfInterpolator_CopyMembers

// @f4 0x141c49550
namespace ns_BSRotAccumTransfInterpolator_ctor_void {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x40];
	unsigned int u48;
	unsigned int u4c;
	unsigned int u50;
	unsigned int u54;
};

extern unsigned int NiQuaternion_IDENTITY;
extern unsigned int NiQuaternion_IDENTITY_m_fX;
extern unsigned int NiQuaternion_IDENTITY_m_fY;
extern unsigned int NiQuaternion_IDENTITY_m_fZ;
extern void* BSRotAccumTransfInterpolator_vftable[];
void NiTransformInterpolator_ctor_NiTransformData(Object*, unsigned int);

Object* BSRotAccumTransfInterpolator_ctor_void(Object* apThis)
{
	NiTransformInterpolator_ctor_NiTransformData(apThis, 0);
	apThis->pVtable = BSRotAccumTransfInterpolator_vftable;
	apThis->u48 = NiQuaternion_IDENTITY;
	apThis->u4c = NiQuaternion_IDENTITY_m_fX;
	apThis->u50 = NiQuaternion_IDENTITY_m_fY;
	apThis->u54 = NiQuaternion_IDENTITY_m_fZ;
	return apThis;
}
}   // namespace ns_BSRotAccumTransfInterpolator_ctor_void

// @f4 0x141c495a0
namespace ns_BSRotAccumTransfInterpolator_ctor_NiTransformInterpolator {
// src: PC_PDB_2019 0x141c495a0 BSRotAccumTransfInterpolator::BSRotAccumTransfInterpolator(NiTransformInterpolator*)

struct NiQuaternion
{
    float w;
    float x;
    float y;
    float z;
};

struct NiRotKey
{
    float m_fTime;
    NiQuaternion m_quat;
};

class NiTransformData
{
public:
    void* vtbl;
    uint32_t m_uiRefCount;
    uint32_t pad0c;
    uint16_t m_usNumRotKeys;
    uint16_t m_usNumPosKeys;
    uint16_t m_usNumScaleKeys;
    uint32_t m_eRotType;
    uint32_t m_ePosType;
    uint32_t m_eScaleType;
    uint8_t m_ucRotSize;
    uint8_t m_ucPosSize;
    uint8_t m_ucScaleSize;
    NiRotKey* m_pkRotKeys;

    NiRotKey* GetRotAnim(unsigned int& uiNumKeys, uint32_t& eType, unsigned char& ucSize) const
    {
        uiNumKeys = m_usNumRotKeys;
        eType = m_eRotType;
        ucSize = m_ucRotSize;
        return m_pkRotKeys;
    }
};

class NiTransformInterpolator
{
public:
    NiTransformInterpolator(NiTransformData* pkData);

    void* vtbl;
    uint8_t pad08[0x30];
    NiTransformData* m_spData;
    uint8_t pad40[0x8];
    NiQuaternion m_kRotValue;

    NiRotKey* GetRotData(unsigned int& uiNumKeys, uint32_t& eType, unsigned char& ucSize) const
    {
        if (m_spData)
            return m_spData->GetRotAnim(uiNumKeys, eType, ucSize);
        uiNumKeys = 0;
        eType = 0;
        ucSize = 0;
        return 0;
    }
};

extern void* BSRotAccumTransfInterpolator_vftable[];

class BSRotAccumTransfInterpolator_ctor_NiTransformInterpolator : public NiTransformInterpolator
{
public:
    BSRotAccumTransfInterpolator_ctor_NiTransformInterpolator(NiTransformInterpolator* pkInterp);
};

BSRotAccumTransfInterpolator_ctor_NiTransformInterpolator::BSRotAccumTransfInterpolator_ctor_NiTransformInterpolator(NiTransformInterpolator* pkInterp)
    : NiTransformInterpolator(pkInterp->m_spData)
{
    vtbl = BSRotAccumTransfInterpolator_vftable;
    unsigned int uiNumKeys;
    uint32_t eType;
    unsigned char ucSize;
    NiRotKey* pkKeys = GetRotData(uiNumKeys, eType, ucSize);
    if (uiNumKeys)
        m_kRotValue = pkKeys->m_quat;
}
}   // namespace ns_BSRotAccumTransfInterpolator_ctor_NiTransformInterpolator

// @f4 0x141c49600
namespace ns_BSRotAccumTransfInterpolator_dtor {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct Object
{
	void** pVtable;
	char pad08[0x30];
	NiRefObject* p38;
};
extern void* BSRotAccumTransfInterpolator_vftable[];
void NiKeyBasedInterpolator_dtor(Object* apThis);

void BSRotAccumTransfInterpolator_dtor(Object* apThis)
{
	apThis->pVtable = BSRotAccumTransfInterpolator_vftable;
	if (NiRefObject* p38 = apThis->p38)
	{
		if (_InterlockedDecrement(&p38->m_uiRefCount) == 0)
			p38->DeleteThis();
	}
	NiKeyBasedInterpolator_dtor(apThis);
}
}   // namespace ns_BSRotAccumTransfInterpolator_dtor

// @f4 0x141c499b0
namespace ns_CreateNS_BSRotAccumTransfInterpolator_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSRotAccumTransfInterpolator_CreateObject();

void CreateNS_BSRotAccumTransfInterpolator_Create(void)
{
    BSRotAccumTransfInterpolator_CreateObject();
    return;
}
}   // namespace ns_CreateNS_BSRotAccumTransfInterpolator_Create

// @f4 0x141c499c0
namespace ns_BSRotAccumTransfInterpolator_scalar_deleting_dtor {
// BSRotAccumTransfInterpolator_scalar_deleting_dtor: BSRotAccumTransfInterpolator, virtual function slot 0 (deleting destructor):
// drops the held reference, runs the base interpolator teardown and returns the object to the
// small-block pool when bit 0 of a_flags asks for it.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

struct InterpRefObject
{
    virtual void Unk_00();
    virtual void DeleteThis();

    long refCount;
};

class BSRotAccumTransfInterpolator
{
public:
    virtual ~BSRotAccumTransfInterpolator() {}

    BSRotAccumTransfInterpolator* BSRotAccumTransfInterpolator_scalar_deleting_dtor(unsigned int a_flags);
    void NiKeyBasedInterpolator_dtor();

    unsigned char pad08[0x30];
    InterpRefObject* accum;
};

BSRotAccumTransfInterpolator* BSRotAccumTransfInterpolator::BSRotAccumTransfInterpolator_scalar_deleting_dtor(unsigned int a_flags)
{
    this->BSRotAccumTransfInterpolator::~BSRotAccumTransfInterpolator();
    InterpRefObject* ref = accum;
    if (ref && _InterlockedDecrement(&ref->refCount) == 0) {
        ref->DeleteThis();
    }
    NiKeyBasedInterpolator_dtor();
    if (a_flags & 1) {
        if (MemoryManager_Instance_uiinitFence.state != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSRotAccumTransfInterpolator_scalar_deleting_dtor

// @f4 0x141c49a40
namespace ns_BSRotAccumTransfInterpolator_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSRotAccumTransfInterpolator_ms_RTTI;

class BSRotAccumTransfInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSRotAccumTransfInterpolator::GetRTTI() const
{
    return &BSRotAccumTransfInterpolator_ms_RTTI;
}
}   // namespace ns_BSRotAccumTransfInterpolator_GetRTTI

// @f4 0x141c49a50
namespace ns_BSRotAccumTransfInterpolator_Update_float_NiObjectNET_float {
void NiInterpolator_Update_float_NiObjectNET_float();

void BSRotAccumTransfInterpolator_Update_float_NiObjectNET_float(void)
{
    NiInterpolator_Update_float_NiObjectNET_float();
    return;
}
}   // namespace ns_BSRotAccumTransfInterpolator_Update_float_NiObjectNET_float

// @f4 0x141c49a60
namespace ns_BSRotAccumTransfInterpolator_Update_float_NiObjectNET_NiColorA {
void NiInterpolator_Update_float_NiObjectNET_NiColorA();

void BSRotAccumTransfInterpolator_Update_float_NiObjectNET_NiColorA(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiColorA();
    return;
}
}   // namespace ns_BSRotAccumTransfInterpolator_Update_float_NiObjectNET_NiColorA

// @f4 0x141c49a70
namespace ns_BSRotAccumTransfInterpolator_Update_float_NiObjectNET_NiPoint3 {
void NiInterpolator_Update_float_NiObjectNET_NiPoint3();

void BSRotAccumTransfInterpolator_Update_float_NiObjectNET_NiPoint3(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiPoint3();
    return;
}
}   // namespace ns_BSRotAccumTransfInterpolator_Update_float_NiObjectNET_NiPoint3

// @f4 0x141c49a80
namespace ns_BSRotAccumTransfInterpolator_Update_float_NiObjectNET_NiQuaternion {
void NiInterpolator_Update_float_NiObjectNET_NiQuaternion();

void BSRotAccumTransfInterpolator_Update_float_NiObjectNET_NiQuaternion(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiQuaternion();
    return;
}
}   // namespace ns_BSRotAccumTransfInterpolator_Update_float_NiObjectNET_NiQuaternion

// @f4 0x141c49a90
namespace ns_BSRotAccumTransfInterpolator_Update_float_NiObjectNET_bool {
void NiInterpolator_Update_float_NiObjectNET_bool();

void BSRotAccumTransfInterpolator_Update_float_NiObjectNET_bool(void)
{
    NiInterpolator_Update_float_NiObjectNET_bool();
    return;
}
}   // namespace ns_BSRotAccumTransfInterpolator_Update_float_NiObjectNET_bool

// @f4 0x142af1dd0
namespace ns_init_BSRotAccumTransfInterpolator_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSRotAccumTransfInterpolator_ms_RTTI;
extern TypeInfo NiTransformInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSRotAccumTransfInterpolator type by name.  src: STRING "BSRotAccumTransfInterpolator"
void init_BSRotAccumTransfInterpolator_ms_RTTI()
{
    NiRTTI_ctor(&BSRotAccumTransfInterpolator_ms_RTTI, "BSRotAccumTransfInterpolator", &NiTransformInterpolator_ms_RTTI);
}
}   // namespace ns_init_BSRotAccumTransfInterpolator_ms_RTTI
