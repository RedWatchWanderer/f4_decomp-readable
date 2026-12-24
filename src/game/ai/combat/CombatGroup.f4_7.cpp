// Functions of game/ai/combat/CombatGroup in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include "BSPointerHandle.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <float.h>

// @f4 0x1410387a0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_CombatCluster_ctor {
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class Actor;

extern long NiRefObject_ms_uiObjects;          // NiRefObject::ms_uiObjects
extern volatile int CombatMathUtilities_ShapeT_CombatMathUtilities_Box_uiShapeType;
extern NiPoint3 NiPoint3_ZERO_2;
class Vector4 {
public:
    __m128 m_quad;   // 0x0
};
extern Vector4 NiMatrix3_IDENTITY;
extern __m128 NiMatrix3_IDENTITY_m_pEntry_1_v_x;
extern __m128 NiMatrix3_IDENTITY_m_pEntry_2_v_x;

class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    unsigned int m_uiRefCount;   // 0x8
};

class CombatObject : public NiRefObject {
public:
};

namespace CombatMathUtilities {
    class Box {
    public:
        Box()
        {
            cUnk02 = static_cast<char>(CombatMathUtilities_ShapeT_CombatMathUtilities_Box_uiShapeType);
            usUnk00 = 0;
            cUnk03 = 0;
            const Vector4 kTemp = NiMatrix3_IDENTITY;
            kRow0 = kTemp.m_quad;
            kRow1 = NiMatrix3_IDENTITY_m_pEntry_1_v_x;
            kRow2 = NiMatrix3_IDENTITY_m_pEntry_2_v_x;
            kCenter = NiPoint3_ZERO_2;
            kExtents = NiPoint3_ZERO_2;
        }

        unsigned short usUnk00;   // 0x0
        char cUnk02;              // 0x2
        char cUnk03;              // 0x3
        __m128 kRow0;             // 0x10
        __m128 kRow1;             // 0x20
        __m128 kRow2;             // 0x30
        NiPoint3 kCenter;         // 0x40
        NiPoint3 kExtents;        // 0x4c
    };
}

class CombatCluster : public CombatObject {
public:
    CombatCluster();
    virtual ~CombatCluster();

    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> MemberArray;   // 0x10
    CombatMathUtilities::Box Box;   // 0x30
    float fHeading;                 // 0x90
};

// src: PC_PDB_2019 0x1410387a0
CombatCluster::CombatCluster()
{
    fHeading = FLT_MAX;
}
}   // namespace ns_CombatCluster_ctor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
