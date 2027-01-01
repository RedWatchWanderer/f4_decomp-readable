// Functions of bsmain/BSCompoundFrustum in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <cmath>
#include <smmintrin.h>
#include "types/NiCamera.h"

// @f4 0x141cf1450  bsmain/BSCompoundFrustum.cpp:172
namespace ns_BSCompoundFrustum_AddPortal {
class __declspec(align(16)) NiPlane {
public:
    NiPlane(const NiPoint3& first, const NiPoint3& second, const NiPoint3& third);

    float Distance(const NiPoint3& point) const
    {
        return (m_kNormal.x * point.x + m_kNormal.y * point.y + m_kNormal.z * point.z) - m_fConstant;
    }

private:
    NiPoint3 m_kNormal;
    float m_fConstant;
};

class NiFrustumPlanes {
public:
    void SetActivePlanes(unsigned int flags) { activePlanes = flags; }
    enum { AllPlanes = 0x3f };

private:
    NiPlane planes[6];
    unsigned int activePlanes;
    unsigned int basePlaneStates;
};

class BSOcclusionPlane {
public:
    void GetVertices(NiPoint3* vertices);
    void GetFrustumPlanes(const NiPoint3& eye, NiFrustumPlanes& planes);
};

class BSPortal : public BSOcclusionPlane {};
namespace BSCoreUtils { struct BSCPUFeatures; }

class NiFrustumPlanesArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool SetSize(unsigned int count);
    NiFrustumPlanes& operator[](unsigned int index)
    {
        return static_cast<NiFrustumPlanes*>(data)[index];
    }
};

struct BSCompoundFrustum_FunctionOp {
    enum { Portal = 7 };
    int code;
    unsigned int argument1;
    unsigned int argument2;
};

class BSCompoundFrustum_FunctionOpArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool SetSize(unsigned int count);
    BSCompoundFrustum_FunctionOp& operator[](unsigned int index)
    {
        return static_cast<BSCompoundFrustum_FunctionOp*>(data)[index];
    }
};

class BSCompoundFrustum {
public:
    void AddPortal(BSPortal* portal, bool reverse);

private:
    NiFrustumPlanesArray kPlanes;
    BSCompoundFrustum_FunctionOpArray kFunctionOperators;
    NiFrustumPlanes kViewFrustum;
    NiPoint3 kViewPosition;
    const NiCamera* pCamera;
    const BSCoreUtils::BSCPUFeatures* pCPUFeatures;
    int iFreePlane;
    int iFreeOp;
};

// src: PC_PDB_2019 0x141cf1450
void BSCompoundFrustum::AddPortal(BSPortal* apPortal, bool)
{
    if (iFreeOp + 2 >= static_cast<int>(kFunctionOperators.size))
        kFunctionOperators.SetSize(kFunctionOperators.size + 10);
    if (iFreePlane + 1 >= static_cast<int>(kPlanes.size))
        kPlanes.SetSize(kPlanes.size + 4);

    NiPoint3 kpoints[4];
    apPortal->GetVertices(kpoints);
    const NiPlane kplane(kpoints[0], kpoints[1], kpoints[2]);

    kFunctionOperators[iFreeOp].code = BSCompoundFrustum_FunctionOp::Portal;
    ++iFreeOp;
    kFunctionOperators[iFreeOp].code = iFreePlane;
    ++iFreeOp;

    apPortal->GetFrustumPlanes(kViewPosition, kPlanes[iFreePlane]);
    if (std::fabs(kplane.Distance(kViewPosition)) > 5.0f)
        kPlanes[iFreePlane].SetActivePlanes(NiFrustumPlanes::AllPlanes);
    else
        kPlanes[iFreePlane].SetActivePlanes(0);
    ++iFreePlane;
}
}   // namespace ns_BSCompoundFrustum_AddPortal

// @f4 0x141cf1780  bsmain/BSCompoundFrustum.cpp:302
namespace ns_BSCompoundFrustum_AddOcclusionPlane {
// src: F03 GeometryCommands::FUN_00aa8910; FO4 layouts and call bindings independently reconstructed.
struct NiPoint3{float x,y,z;NiPoint3(){}};
// Unknown plane name: address of its three-point constructor retained as the type placeholder.
struct NiPlane{NiPoint3 m_kNormal;float m_fConstant;NiPlane(){NiPlane_ctor();}NiPlane(const NiPoint3*,const NiPoint3*,const NiPoint3*);void NiPlane_ctor();int ClassifyPoint(const NiPoint3* point){float value=m_kNormal.x*point->x+m_kNormal.y*point->y+m_kNormal.z*point->z-m_fConstant;if(value<0.0f)return 2;else if(value>0.0f)return 1;else return 0;}};
struct __declspec(align(16)) NiFrustumPlanes{NiPlane m_akCullingPlanes[6];unsigned m_uiActivePlanes,m_uiBasePlaneStates;NiFrustumPlanes():m_uiActivePlanes(0x3f),m_uiBasePlaneStates(0x3f){}__forceinline void ClearPlane(int bit){m_uiActivePlanes&=~(1<<bit);}};
struct Elem0C{int a,jp,jf;};
struct BSOcclusionPlane{unsigned long long field0;unsigned long long field8;unsigned long long field10;unsigned long long field18;unsigned long long field20;unsigned long long field28;unsigned long long field30;unsigned long long field38;unsigned long long field40;unsigned long long field48;int kCullResult;unsigned field54;unsigned long long field58;unsigned long long kHalfExtents;unsigned long long field68;unsigned long long field70;unsigned long long field78;unsigned long long field80;unsigned long long field88;unsigned long long field90;unsigned long long field98;unsigned long long fielda0;unsigned long long fielda8;unsigned long long fieldb0;unsigned long long fieldb8;unsigned long long fieldc0;unsigned long long fieldc8;unsigned long long kCachedPlanes_m_Pad;unsigned long long fieldd8;unsigned long long fielde0;unsigned long long fielde8;unsigned long long fieldf0;unsigned long long fieldf8;unsigned long long field100;unsigned long long field108;BSOcclusionPlane* pLinkedPlanes[4];int BSOcclusionPlane_GetJoinedPlaneType();void BSOcclusionPlane_GetFrustumPlanes_NiFrustumPlanes(const NiPoint3&,NiFrustumPlanes*);void BSOcclusionPlane_GetVertices(NiPoint3*);__forceinline BSOcclusionPlane* NeighborAt(int i)const{return pLinkedPlanes[i];}__forceinline int GetType()const{return kCullResult;}__forceinline int SideIndex()const{return pLinkedPlanes[1]?1:3;}__forceinline int EndIndex()const{return pLinkedPlanes[0]?0:2;}};
struct BSTArray_NiFrustumPlanes{NiFrustumPlanes* pBuffer;void* field8;int iSize,field14;void BSTArray_NiFrustumPlanes_BSTArrayHeapAllocator_SetSize(int);__forceinline int GetCapacity()const{return iSize;}__forceinline NiFrustumPlanes& operator[](unsigned i){return pBuffer[i];}};
struct BSTArray_BSCompoundFrustum_FunctionOp{Elem0C* pBuffer;void* field8;int iSize,field14;void BSTArray_BSCompoundFrustum_FunctionOp_BSTArrayHeapAllocator_SetSize(int);__forceinline int GetCapacity()const{return iSize;}__forceinline Elem0C& operator[](unsigned i){return pBuffer[i];}};
struct BSCompoundFrustum{BSTArray_NiFrustumPlanes kPlanes;BSTArray_BSCompoundFrustum_FunctionOp kFunctionOperators;unsigned long long field30;unsigned long long field38;unsigned long long field40;unsigned long long field48;unsigned long long field50;unsigned long long field58;unsigned long long field60;unsigned long long field68;unsigned long long field70;unsigned long long field78;unsigned long long field80;unsigned long long field88;unsigned long long field90;unsigned long long kViewFrustum_m_Pad;NiPoint3 kViewPosition;unsigned fieldac;void* pCamera;void* pCPUFeatures;int iFreePlane,iFreeOp;void BSCompoundFrustum_AddOcclusionPlane(BSOcclusionPlane*);};
void BSCompoundFrustum::BSCompoundFrustum_AddOcclusionPlane(BSOcclusionPlane* apPlane)
{
    int type = apPlane->BSOcclusionPlane_GetJoinedPlaneType();
    BSOcclusionPlane* neighborTriangleA =
        type == 1 ? apPlane->NeighborAt(apPlane->SideIndex()) : apPlane->NeighborAt(apPlane->EndIndex());
    bool kA1_1 = false;
    int side = 0;
    if (neighborTriangleA)
    {
        NiPoint3 kPoints[4];
        NiFrustumPlanes ktempplanes;
        apPlane->BSOcclusionPlane_GetFrustumPlanes_NiFrustumPlanes(kViewPosition, &ktempplanes);
        apPlane->BSOcclusionPlane_GetVertices(kPoints);
        NiPlane koccplane(&kPoints[0], &kPoints[1], &kPoints[2]);
        side = koccplane.ClassifyPoint(&kViewPosition);
        neighborTriangleA->BSOcclusionPlane_GetFrustumPlanes_NiFrustumPlanes(kViewPosition, &ktempplanes);
        neighborTriangleA->BSOcclusionPlane_GetVertices(kPoints);
        koccplane = NiPlane(&kPoints[0], &kPoints[1], &kPoints[2]);
        kA1_1 = side == koccplane.ClassifyPoint(&kViewPosition);
    }
    if ((neighborTriangleA && neighborTriangleA->GetType() != 1) || !kA1_1)
    {
        if (iFreeOp + 2 >= kFunctionOperators.GetCapacity())
        {
            kFunctionOperators.BSTArray_BSCompoundFrustum_FunctionOp_BSTArrayHeapAllocator_SetSize(kFunctionOperators.GetCapacity() + 10);
        }
        if (iFreePlane + 1 >= kPlanes.GetCapacity())
            kPlanes.BSTArray_NiFrustumPlanes_BSTArrayHeapAllocator_SetSize(kPlanes.GetCapacity() + 4);
        kFunctionOperators[iFreeOp].a = 8;
        ++iFreeOp;
        kFunctionOperators[iFreeOp].a = iFreePlane;
        ++iFreeOp;
        apPlane->BSOcclusionPlane_GetFrustumPlanes_NiFrustumPlanes(kViewPosition, &kPlanes[iFreePlane]);
        ++iFreePlane;
        return;
    }
    switch (type)
    {
    case 0: {
        if (iFreeOp + 2 >= kFunctionOperators.GetCapacity())
        {
            kFunctionOperators.BSTArray_BSCompoundFrustum_FunctionOp_BSTArrayHeapAllocator_SetSize(kFunctionOperators.GetCapacity() + 10);
        }
        if (iFreePlane + 1 >= kPlanes.GetCapacity())
            kPlanes.BSTArray_NiFrustumPlanes_BSTArrayHeapAllocator_SetSize(kPlanes.GetCapacity() + 4);
        kFunctionOperators[iFreeOp].a = 8;
        ++iFreeOp;
        kFunctionOperators[iFreeOp].a = iFreePlane;
        ++iFreeOp;
        apPlane->BSOcclusionPlane_GetFrustumPlanes_NiFrustumPlanes(kViewPosition, &kPlanes[iFreePlane]);
        ++iFreePlane;
        return;
        break;
    }
    case 1: {
        if (iFreeOp + 12 >= kFunctionOperators.GetCapacity())
        {
            kFunctionOperators.BSTArray_BSCompoundFrustum_FunctionOp_BSTArrayHeapAllocator_SetSize(kFunctionOperators.GetCapacity() + 12);
        }
        if (iFreePlane + 4 >= kPlanes.GetCapacity())
            kPlanes.BSTArray_NiFrustumPlanes_BSTArrayHeapAllocator_SetSize(kPlanes.GetCapacity() + 4);
        kFunctionOperators[iFreeOp++].a = 4;
        kFunctionOperators[iFreeOp++].a = 8;
        kFunctionOperators[iFreeOp++].a = iFreePlane;
        kFunctionOperators[iFreeOp++].a = 8;
        kFunctionOperators[iFreeOp++].a = iFreePlane + 1;
        kFunctionOperators[iFreeOp++].a = 5;
        kFunctionOperators[iFreeOp++].a = 8;
        kFunctionOperators[iFreeOp++].a = iFreePlane + 2;
        kFunctionOperators[iFreeOp++].a = 8;
        kFunctionOperators[iFreeOp++].a = iFreePlane + 3;
        kFunctionOperators[iFreeOp++].a = 6;
        kFunctionOperators[iFreeOp++].a = 6;
        apPlane->BSOcclusionPlane_GetFrustumPlanes_NiFrustumPlanes(kViewPosition, &kPlanes[iFreePlane]);
        apPlane->BSOcclusionPlane_GetFrustumPlanes_NiFrustumPlanes(kViewPosition, &kPlanes[iFreePlane + 2]);
        int index1 = apPlane->pLinkedPlanes[1] ? 1 : 3;
        int kA114_2 = 0;
        side = 1;
        if (index1 == 1)
            kA114_2 = side == 1 ? 2 : 3;
        else
            kA114_2 = side == 1 ? 3 : 5;
        kPlanes[iFreePlane + 2].ClearPlane(kA114_2);
        BSOcclusionPlane* adjacent3 = apPlane->pLinkedPlanes[index1];
        adjacent3->BSOcclusionPlane_GetFrustumPlanes_NiFrustumPlanes(kViewPosition, &kPlanes[iFreePlane + 1]);
        adjacent3->BSOcclusionPlane_GetFrustumPlanes_NiFrustumPlanes(kViewPosition, &kPlanes[iFreePlane + 3]);
        if (index1 == 1)
            kA114_2 = kA114_2 == 2 ? 3 : 2;
        else
            kA114_2 = kA114_2 == 4 ? 5 : 4;
        kPlanes[iFreePlane + 3].ClearPlane(kA114_2);
        iFreePlane += 4;
        break;
    }
    }
}
}   // namespace ns_BSCompoundFrustum_AddOcclusionPlane

// @f4 0x141cf34e0  bsmain/BSCompoundFrustum.cpp:1460
struct BoundingSphere {
    float x, y, z, radius;
};
struct Plane {
    float x, y, z, m_fConstant;

    int side(const BoundingSphere &sphere) const {
        const float distance = x * sphere.x + y * sphere.y + z * sphere.z - m_fConstant;
        if (distance <= -sphere.radius)
            return -1;
        if (distance >= sphere.radius)
            return 1;
        return 0;
    }
};

struct FrustumPlanes {
    __declspec(align(16)) Plane m_akCullingPlanes[6];
    unsigned m_uiActivePlanes;
};
struct VectorFeatures {
    unsigned char precedingFeatures[6];
    bool sse3;
    unsigned char ssse3;
    bool sse41;
};
struct CullContext {
    unsigned char cullState[0xb8];
    const VectorFeatures *features;
};

template <bool useTestZero>
static bool clipsPlane(const Plane &plane, __m128 center, __m128 radius) {
    __m128 product = _mm_mul_ps(_mm_load_ps(&plane.x), center);
    product = _mm_hadd_ps(product, product);
    product = _mm_hadd_ps(product, product);
    __m128i outside = _mm_castps_si128(_mm_cmplt_ps(product, radius));
    if (useTestZero)
        return !_mm_testz_si128(outside, outside);
    return _mm_movemask_epi8(_mm_cmpeq_epi8(outside, _mm_setzero_si128())) != 0xffff;
}

// src: reasoned from the active frustum planes and sphere radius
bool SphereRequiresFrustumClipping(const CullContext &context, const BoundingSphere &arBound,
                                   const FrustumPlanes &apPlanes) {
    bool bres = false;
    if (apPlanes.m_uiActivePlanes) {
        if (context.features->sse41) {
            __m128 center = _mm_set_ps(-1.0f, arBound.z, arBound.y, arBound.x);
            __m128 vrad = _mm_set1_ps(arBound.radius);
            if (((apPlanes.m_uiActivePlanes & 1u) &&
                 clipsPlane<true>(apPlanes.m_akCullingPlanes[0], center, vrad)) ||
                ((apPlanes.m_uiActivePlanes & 2u) &&
                 clipsPlane<true>(apPlanes.m_akCullingPlanes[1], center, vrad)) ||
                ((apPlanes.m_uiActivePlanes & 4u) &&
                 clipsPlane<true>(apPlanes.m_akCullingPlanes[2], center, vrad)) ||
                ((apPlanes.m_uiActivePlanes & 8u) &&
                 clipsPlane<true>(apPlanes.m_akCullingPlanes[3], center, vrad)) ||
                ((apPlanes.m_uiActivePlanes & 16u) &&
                 clipsPlane<true>(apPlanes.m_akCullingPlanes[4], center, vrad)) ||
                ((apPlanes.m_uiActivePlanes & 32u) && clipsPlane<true>(apPlanes.m_akCullingPlanes[5], center, vrad)))
                return true;
        } else if (context.features->sse3) {
            __m128 center = _mm_set_ps(-1.0f, arBound.z, arBound.y, arBound.x);
            __m128 vrad = _mm_set1_ps(arBound.radius);
            if (((apPlanes.m_uiActivePlanes & 1u) &&
                 clipsPlane<false>(apPlanes.m_akCullingPlanes[0], center, vrad)) ||
                ((apPlanes.m_uiActivePlanes & 2u) &&
                 clipsPlane<false>(apPlanes.m_akCullingPlanes[1], center, vrad)) ||
                ((apPlanes.m_uiActivePlanes & 4u) &&
                 clipsPlane<false>(apPlanes.m_akCullingPlanes[2], center, vrad)) ||
                ((apPlanes.m_uiActivePlanes & 8u) &&
                 clipsPlane<false>(apPlanes.m_akCullingPlanes[3], center, vrad)) ||
                ((apPlanes.m_uiActivePlanes & 16u) &&
                 clipsPlane<false>(apPlanes.m_akCullingPlanes[4], center, vrad)) ||
                ((apPlanes.m_uiActivePlanes & 32u) &&
                 clipsPlane<false>(apPlanes.m_akCullingPlanes[5], center, vrad)))
                return true;
        } else {
            int J;
            for (J = 0; J < 6; ++J)
                if ((apPlanes.m_uiActivePlanes & (1u << J)) && apPlanes.m_akCullingPlanes[J].side(arBound) != 1)
                    break;
            bres = J != 6;
        }
    }
    return bres;
}
