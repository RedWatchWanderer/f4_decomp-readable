// Functions of shared/nvflex/utility in the original source (src: PDB 1.10.155).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_utility
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint4.h"
#include "BSTArray_inst.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>

// @f4 0x14027c150
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_NVFlex_getMeshShape {
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_utility

namespace hknpShapeType
{
enum Enum : int;
}
class hknpShape : public hkReferencedObject
{
  public:
    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf&, hkAabb&) const;
};
struct FlexTriangleMesh;

static inline void SetPoint(NiPoint4& out, float x, float y, float z, float w)
{
    out.v.x = x;
    out.v.y = y;
    out.v.z = z;
    out.v.w = w;
}
static inline void CopyPoint(NiPoint4& out, const NiPoint4& src)
{
    SetPoint(out, src.v.x, src.v.y, src.v.z, src.v.w);
}

// One collision primitive as the solver takes it.
union FlexCollisionGeometry {
    struct
    {
        FlexTriangleMesh* mesh;
        float scale;
    } triangleMesh;
};

extern const float fHk2BSScaleSC_utility;

template <class T, class Allocator> static __forceinline T& At(BSTArray<T, Allocator>& array, uint32_t index)
{
    return static_cast<T*>(array.data)[index];
}
template <class T, class Allocator> static __forceinline void Add(BSTArray<T, Allocator>& array)
{
    BSTArrayAllocatorFunctor<Allocator> functor(&array);
    uint32_t index = array.AddUninitialized(functor, array.capacity, sizeof(T));
    if (index != 0xFFFFFFFF)
        new (&At(array, index)) T;
}

namespace NVFlex
{

namespace timer
{
class CPU;
}

// Measures the time spent in a scope.
template <class Clock> class Timer
{
  public:
    Timer(const char* name);
    ~Timer();

    char data[0x18];
};

class PinnedArrayAllocator
{
  public:
    void* data;
    uint32_t capacity;
};

struct Quaternion
{
    Quaternion() : x(0.0f), y(0.0f), z(0.0f), w(0.0f) {}
    void Set(float a, float b, float c, float d)
    {
        x = a;
        y = b;
        z = c;
        w = d;
    }
    float x, y, z, w;
};

// Each collision object owns a range of bodies and a range of geometries.
struct CollisionObjectInfo
{
    int numGeometries;  // 00
    int numBodies;      // 04
    int geometryOffset; // 08
    int bodyOffset;     // 0C
};

static __forceinline void ConvertTransform(const hkTransformf& trans, NiPoint4& position,
                                           Quaternion& rotation)
{
    hkQuaternionf q;
    q.set(trans.getRotation());
    NiPoint3 centerPoint;
    centerPoint.x = trans.getTranslation().getComponent(0).getReal() * fHk2BSScaleSC_utility;
    centerPoint.y = trans.getTranslation().getComponent(1).getReal() * fHk2BSScaleSC_utility;
    centerPoint.z = trans.getTranslation().getComponent(2).getReal() * fHk2BSScaleSC_utility;
    SetPoint(position, centerPoint.x, centerPoint.y, centerPoint.z, 1.0f);
    rotation.Set(q.m_vec(0), q.m_vec(1), q.m_vec(2), q.m_vec(3));
    float inv = 1.0f / sqrtf(rotation.w * rotation.w + rotation.x * rotation.x + rotation.y * rotation.y +
                             rotation.z * rotation.z);
    rotation.x *= inv;
    rotation.y *= inv;
    rotation.z *= inv;
    rotation.w *= inv;
}

// src: PC_PDB_2019 0x14027c150
void getMeshShape(const hknpShape& s, FlexTriangleMesh* mesh, const hkTransformf& trans, float scale,
                  bool bodyIsInCache, CollisionObjectInfo& objectInfo,
                  BSTArray<FlexCollisionGeometry, PinnedArrayAllocator>& geometries,
                  BSTArray<NiPoint4, PinnedArrayAllocator>& aabbMins,
                  BSTArray<NiPoint4, PinnedArrayAllocator>& aabbMaxs,
                  BSTArray<NiPoint4, PinnedArrayAllocator>& positions,
                  BSTArray<Quaternion, PinnedArrayAllocator>& rotations,
                  BSTArray<NiPoint4, PinnedArrayAllocator>& prevPositions,
                  BSTArray<Quaternion, PinnedArrayAllocator>& prevRotations,
                  BSTArray<int, PinnedArrayAllocator>& offsets, BSTArray<int, PinnedArrayAllocator>& flags)
{
    Timer<timer::CPU> t("NVFlex::getMeshShape");

    int bodyIndex = objectInfo.bodyOffset + objectInfo.numBodies;
    int geometryIndex = objectInfo.geometryOffset + objectInfo.numGeometries;

    if (!bodyIsInCache)
    {
        Add(aabbMins);
        Add(aabbMaxs);
        Add(offsets);
        Add(positions);
        Add(rotations);
        Add(prevPositions);
        Add(prevRotations);
        At(offsets, bodyIndex) = geometryIndex;
    }

    NiPoint4 position;
    Quaternion rotation;
    ConvertTransform(trans, position, rotation);
    hkAabb aabb;
    s.calcAabb(trans, aabb);
    const hkQuadReal low = aabb.m_min.m_quad;
    const hkQuadReal high = aabb.m_max.m_quad;
    NiPoint3 lowerPoint, upperPoint;
    lowerPoint.x = hkVector4f(low).getComponent(0).getReal() * fHk2BSScaleSC_utility;
    lowerPoint.y = hkVector4f(low).getComponent(1).getReal() * fHk2BSScaleSC_utility;
    lowerPoint.z = hkVector4f(low).getComponent(2).getReal() * fHk2BSScaleSC_utility;
    upperPoint.x = hkVector4f(high).getComponent(0).getReal() * fHk2BSScaleSC_utility;
    upperPoint.y = hkVector4f(high).getComponent(1).getReal() * fHk2BSScaleSC_utility;
    upperPoint.z = hkVector4f(high).getComponent(2).getReal() * fHk2BSScaleSC_utility;
    SetPoint(At(aabbMins, bodyIndex), lowerPoint.x, lowerPoint.y, lowerPoint.z, 0.0f);
    SetPoint(At(aabbMaxs, bodyIndex), upperPoint.x, upperPoint.y, upperPoint.z, 0.0f);
    objectInfo.numBodies++;

    if (bodyIsInCache)
    {
        CopyPoint(At(prevPositions, bodyIndex), At(positions, bodyIndex));
        At(prevRotations, bodyIndex) = At(rotations, bodyIndex);
        CopyPoint(At(positions, bodyIndex), position);
        At(rotations, bodyIndex).Set(rotation.x, rotation.y, rotation.z, rotation.w);
    }
    else
    {
        Add(geometries);
        Add(flags);
        objectInfo.numGeometries++;

        FlexCollisionGeometry g;
        g.triangleMesh.mesh = mesh;
        g.triangleMesh.scale = scale;
        At(geometries, geometryIndex) = g;
        At(flags, bodyIndex) = 3;

        CopyPoint(At(positions, bodyIndex), position);
        CopyPoint(At(prevPositions, bodyIndex), position);
        At(rotations, bodyIndex) = rotation;
        At(prevRotations, bodyIndex) = rotation;
    }
}

} // namespace NVFlex
}   // namespace ns_NVFlex_getMeshShape
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_MASKTOCMP_F")
