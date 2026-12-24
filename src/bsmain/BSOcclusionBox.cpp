// Functions of bsmain/BSOcclusionBox in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "BSSpinLock.h"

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
namespace ns_BSOcclusionShape_ctor_NiPoint3_NiMatrix3 {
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
}   // namespace ns_BSOcclusionShape_ctor_NiPoint3_NiMatrix3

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
