// Functions of bsmain/BSOcclusionBox in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x141cc7af0
namespace ns_BSOcclusionBox_CreateClone {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void* MemoryManager_Allocate(MemoryManager*, size_t, uint32_t, bool);

struct CloneContext;

struct OcclusionShape
{
    uint8_t shapeState[0x54];
    bool boundsDirty;
    uint8_t shapeTail[0xb];
};

struct OcclusionBox : OcclusionShape
{
    float halfWidth;
    float halfHeight;
    float halfDepth;
    uint8_t cachedGeometry[0x1b4];

    OcclusionBox* BSOcclusionBox_CreateClone(CloneContext& context) const;
};

OcclusionBox* BSOcclusionBox_ctor(void* storage);
void BSOcclusionShape_CopyMembers(const OcclusionShape*, OcclusionShape*, CloneContext&);

inline void* AllocateOcclusionBox()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(OcclusionBox), 16, true);
}

OcclusionBox* OcclusionBox::BSOcclusionBox_CreateClone(CloneContext& context) const
{
    void* memory = AllocateOcclusionBox();
    OcclusionBox* copy = memory ? BSOcclusionBox_ctor(memory) : 0;
    BSOcclusionShape_CopyMembers(this, copy, context);
    copy->halfWidth = halfWidth;
    copy->halfHeight = halfHeight;
    copy->halfDepth = halfDepth;
    bool& boundsDirty = copy->boundsDirty;
    boundsDirty = true;
    return copy;
}
}   // namespace ns_BSOcclusionBox_CreateClone

// @f4 0x141cc7b90
namespace ns_BSOcclusionBox_CopyMembers {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x60];
	unsigned int u60;
	unsigned int u64;
	unsigned int u68;
};

struct Arg1
{
	char pad00[0x54];
	unsigned char u54;
	char pad55[0xb];
	unsigned int u60;
	unsigned int u64;
	unsigned int u68;
};

void BSOcclusionShape_CopyMembers();

void BSOcclusionBox_CopyMembers(Object* apThis, Arg1* apArg1)
{
	BSOcclusionShape_CopyMembers();
	apArg1->u60 = apThis->u60;
	apArg1->u64 = apThis->u64;
	unsigned int v0 = apThis->u68;
	apArg1->u68 = v0;
	apArg1->u54 = 1;
}
}   // namespace ns_BSOcclusionBox_CopyMembers

// @f4 0x141cc8190
namespace ns_BSOcclusionBox_GetVertices {
extern "C" void BSOcclusionBox_UpdateVertices(void* self);
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

extern "C" void BSOcclusionBox_GetVertices(void* self, void* dest)
{
    BSOcclusionBox_UpdateVertices(self);
    memcpy_s(dest, 0x80, reinterpret_cast<uint8_t*>(self) + 0x150, 0x80);
}
}   // namespace ns_BSOcclusionBox_GetVertices

// @f4 0x141cc8820
namespace ns_BSOcclusionBox_GetFrustumPlanes {
// A block of 28 values the object keeps twice (at 0x70 and 0xe0).
struct ValueBlock
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
    uint32_t unk4c;
    uint32_t unk50;
    uint32_t unk54;
    uint32_t unk58;
    uint32_t unk5c;
    uint32_t unk60;
    uint32_t unk64;
    uint32_t unk68;
    uint32_t unk6c;
};

// The object the values are read from.
struct Source
{
    uint8_t unk00[0x70];
    ValueBlock unk70;   // 0x70
    ValueBlock unke0;   // 0xe0
};

bool BSOcclusionBox_UpdateFrustumPlanes(Source* self, void* argument);

// Updates the object, then hands out copies of both value blocks; returns what the update returned.
bool BSOcclusionBox_GetFrustumPlanes(Source* self, void* argument, ValueBlock* first,
                   ValueBlock* second)
{
    bool result = BSOcclusionBox_UpdateFrustumPlanes(self, argument);
    *first = self->unk70;
    *second = self->unke0;
    return result;
}
}   // namespace ns_BSOcclusionBox_GetFrustumPlanes

// @f4 0x141cc9860
namespace ns_BSOcclusionBox_GetIsPlane {
class BSOcclusionBox;

bool BSOcclusionBox_GetIsPlane(const BSOcclusionBox*)
{
    return false;
}
}   // namespace ns_BSOcclusionBox_GetIsPlane

// @f4 0x141cc9870
namespace ns_BSOcclusionBox_GetIsBox {
class BSOcclusionBox;

bool BSOcclusionBox_GetIsBox(const BSOcclusionBox*)
{
    return true;
}
}   // namespace ns_BSOcclusionBox_GetIsBox

// @f4 0x141cc9880
namespace ns_BSOcclusionShape_ctor_NiPoint3 {
extern "C" const unsigned char BSOcclusionShape_vftable[];
extern "C" void NiObject_ctor(void* object);

struct __declspec(align(4)) NiPoint3
{
    float x;
    float y;
    float z;
};

struct __declspec(align(8)) NiPoint3A : NiPoint3
{
};

union __declspec(align(16)) NiPoint4
{
    __m128 v;
    float m_pt[4];
};

struct __declspec(align(16)) NiMatrix3
{
    NiPoint4 m_pEntry[3];
};

enum BSMBCullResult  // src: PDB 1.10.155
{
    BS_CULL_UNTESTED = 0,
};

struct __declspec(align(16)) BSOcclusionShape  // src: PDB 1.10.155
{
    const void* __vftable;      // 0x00
    unsigned int m_uiRefCount;  // 0x08
    NiPoint3A kCenter;          // 0x10
    NiMatrix3 kRotation;        // 0x20
    BSMBCullResult kCullResult; // 0x50
    bool bDirtyVertices;        // 0x54
};

BSOcclusionShape* BSOcclusionShape_ctor(  // src: PDB 1.10.155 BSOcclusionShape::BSOcclusionShape
    BSOcclusionShape* pThis,
    const NiPoint3* arCenter,
    const NiMatrix3* arRotation)
{
    NiObject_ctor(pThis);
    pThis->__vftable = BSOcclusionShape_vftable;
    static_cast<NiPoint3&>(pThis->kCenter) = *arCenter;
    _mm_store_ps(pThis->kRotation.m_pEntry[0].m_pt, _mm_load_ps(arRotation->m_pEntry[0].m_pt));
    _mm_store_ps(pThis->kRotation.m_pEntry[1].m_pt, _mm_load_ps(arRotation->m_pEntry[1].m_pt));
    _mm_store_ps(pThis->kRotation.m_pEntry[2].m_pt, _mm_load_ps(arRotation->m_pEntry[2].m_pt));
    pThis->bDirtyVertices = true;
    pThis->kCullResult = BS_CULL_UNTESTED;
    return pThis;
}
}   // namespace ns_BSOcclusionShape_ctor_NiPoint3

// @f4 0x141cc98f0
namespace ns_BSOcclusionBox_dtor {
struct OcclusionGeometry
{
    virtual ~OcclusionGeometry();
};

extern const void* BSOcclusionBox_vftable[];
extern const void* NiRefObject_vftable[];
extern volatile long NiRefObject_ms_uiObjects;

struct OcclusionBox
{
    const void* const* dispatch;
    uint32_t references;
    uint8_t occlusionState[0x1c0];
    OcclusionGeometry* geometry;

    void BSOcclusionBox_dtor();
};

void OcclusionBox::BSOcclusionBox_dtor()
{
    dispatch = BSOcclusionBox_vftable;
    delete geometry;
    dispatch = NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
}
}   // namespace ns_BSOcclusionBox_dtor

// @f4 0x141cc9930
namespace ns_BSOcclusionBox_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x1c8];
    Object2* m1d0; // +0x1d0
};

struct Object2
{
    virtual void* vf0(int);
};


extern int MemoryManager_Instance_uiinitFence;
extern int NiRefObject_ms_uiObjects;
extern unsigned char NiRefObject_vftable[];
extern unsigned char BSOcclusionBox_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, unsigned char);
void* MemoryManager_UpdateInitState(void*, void*);

void* BSOcclusionBox_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = BSOcclusionBox_vftable;
    if (apArg1->m1d0 != 0)
    {
        apArg1->m1d0->vf0(1);
    }
    apArg1->m0 = NiRefObject_vftable;
    _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}
}   // namespace ns_BSOcclusionBox_scalar_deleting_dtor

// @f4 0x141cc99f0
namespace ns_BSOcclusionBox_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSOcclusionBox_ms_RTTI;

class BSOcclusionBox {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSOcclusionBox::GetRTTI() const
{
    return &BSOcclusionBox_ms_RTTI;
}
}   // namespace ns_BSOcclusionBox_GetRTTI

// @f4 0x141cc9a00
namespace ns_BSOcclusionShape_QAdjustedViewPlanes {
// A global singleton instance.
extern char BSOcclusionShape_kAdjustedViewPlanes[];

// Returns the global instance at BSOcclusionShape_kAdjustedViewPlanes.
void* BSOcclusionShape_QAdjustedViewPlanes()
{
    return BSOcclusionShape_kAdjustedViewPlanes;
}
}   // namespace ns_BSOcclusionShape_QAdjustedViewPlanes

// @f4 0x142af4ac0
namespace ns_init_BSOcclusionBox_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSOcclusionBox_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSOcclusionBox type by name.  src: STRING "BSOcclusionBox"
void init_BSOcclusionBox_ms_RTTI()
{
    NiRTTI_ctor(&BSOcclusionBox_ms_RTTI, "BSOcclusionBox", &NiObject_ms_RTTI);
}
}   // namespace ns_init_BSOcclusionBox_ms_RTTI
