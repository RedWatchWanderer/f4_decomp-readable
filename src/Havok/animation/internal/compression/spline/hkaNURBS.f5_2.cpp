// Functions of Havok/animation/internal/compression/spline/hkaNURBS in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141fc0460
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkaNURBS_ApproximateCurve {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Each coordinate access passes a point and a signed index and returns the coordinate address.
// @f4-second-body 0x141fc0b40
float& hkaNURBS_Point_operator_index_hkaNURBS_2(float* coordinates, int index)
{
    return coordinates[index];
}

class hkaNURBS
{
  public:
    class Point
    {
      public:
        float coordinates[4];
        Point(float x = 0, float y = 0, float z = 0, float w = 0);
        float& operator[](int index) { return hkaNURBS_Point_operator_index_hkaNURBS_2(coordinates, index); }
    };
    static void ApproximateCurve(int, const float*, const hkVector4f*, int, float, int*, float*, int*,
                                 hkVector4f*);
};
// The input descriptors use their common base. The caller retains the storage and capacity across the call.
extern void hkaNURBS_GlobalCurveApproxErrBnd(int m, const hkArrayBase<hkaNURBS::Point>& Q, const hkArrayBase<float>& ub, int p,
                          float E, int& n, hkArray<float>& U, hkArray<hkaNURBS::Point>& P);

// Both arrays use the same allocator request. The heap updates the byte count on each call.
class CurveBufferRequest
{
    int bytes;

  public:
    __forceinline CurveBufferRequest() {}

    template <class T> __forceinline T* Allocate(int& capacity)
    {
        hkMemoryAllocator& heap = hkContainerHeapAllocator::s_alloc;
        bytes = capacity * int(sizeof(T));
        T* buffer = static_cast<T*>(heap.bufAlloc(bytes));
        capacity = bytes / int(sizeof(T));
        return buffer;
    }
};

template <class T> struct CurveInput
{
    T* data;
    int length;
    int flags;
    __forceinline CurveInput(hkArrayBase<T>& view, int count, CurveBufferRequest& request)
        : length(count)
    {
        int capacity = count;
        T* buffer = capacity ? request.Allocate<T>(capacity) : 0;
        data = buffer;
        flags = capacity ? capacity : hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        view._setDataUnchecked(data, length, flags);
        hkArrayUtil::construct(data, length, typename hkTrait::IsPodType<T>::type());
    }

    __forceinline ~CurveInput()
    {
        hkArrayUtil::destruct(data, length, typename hkTrait::IsPodType<T>::type());
        if (!(flags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG))
            hkContainerHeapAllocator::s_alloc._bufFree<T>(data, flags & hkArrayBase<T>::CAPACITY_MASK);
    }
};

// src: PC_PDB_2019 0x141fc0460
void hkaNURBS::ApproximateCurve(int numSamples, const float* sampleTimes, const hkVector4f* sampleData,
                                int degree, float tolerance, int* numKnotsOut, float* knotsOut,
                                int* numPointsOut, hkVector4f* pointsOut)
{
    hkArrayBase<Point> inPoints((hkFinishLoadedObjectFlag()));
    hkArrayBase<float> inTimes((hkFinishLoadedObjectFlag()));

    struct Inputs
    {
        CurveInput<Point> samples;
        CurveInput<float> times;
        __forceinline Inputs(hkArrayBase<Point>& inPoints, hkArrayBase<float>& inTimes, int n, CurveBufferRequest&& request)
            : samples(inPoints, n, request), times(inTimes, n, request) {}
    };

    Inputs inputs(inPoints, inTimes, numSamples, CurveBufferRequest());
    for (int i = 0; i < numSamples; ++i)
    {
        inputs.times.data[i] = sampleTimes[i];
        inputs.samples.data[i][0] = sampleData[i].m_quad.m128_f32[0];
        inputs.samples.data[i][1] = sampleData[i].m_quad.m128_f32[1];
        inputs.samples.data[i][2] = sampleData[i].m_quad.m128_f32[2];
        inputs.samples.data[i][3] = sampleData[i].m_quad.m128_f32[3];
    }

    hkArray<Point> pointsArr;
    hkArray<float> knotsArr;
    {
        int n;
        hkaNURBS_GlobalCurveApproxErrBnd(numSamples - 1, inPoints, inTimes, degree, tolerance, n, knotsArr, pointsArr);
        *numPointsOut = n + 1;
        *numKnotsOut = n + degree + 2;
    }
    int pointIndex = 0;
    if (pointIndex < *numPointsOut)
    {
        Point* controls = pointsArr.begin();
        do
        {
            pointsOut[pointIndex].m_quad.m128_f32[0] = controls[pointIndex][0];
            pointsOut[pointIndex].m_quad.m128_f32[1] = controls[pointIndex][1];
            pointsOut[pointIndex].m_quad.m128_f32[2] = controls[pointIndex][2];
            pointsOut[pointIndex].m_quad.m128_f32[3] = controls[pointIndex][3];
        } while (++pointIndex < *numPointsOut);
    }
    for (int i = 0; i < *numKnotsOut; ++i)
        knotsOut[i] = knotsArr[i];
}
}   // namespace ns_hkaNURBS_ApproximateCurve
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141fc6440
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkaNURBS_IsWellPosed {
// src: layouts from PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout; function body rebuilt from the listing and PDB line map (hkanurbs.cpp lines 1317-1349); not ported from SDK source
// Layout header for hkaNURBS::IsWellPosed (0x141fc6440, 439 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?IsWellPosed@hkaNURBS@@CA?AVhkBool@@HHAEBV?$hkArray@MUhkContainerHeapAllocator@@@@H0M@Z
// signature:  private: static class hkBool __cdecl hkaNURBS::IsWellPosed(int,int,class hkArray<float,struct hkContainerHeapAllocator> const &,int,class hkArray<float,struct hkContainerHeapAllocator> const &,float)
// params:     int n, int p, hkArray<float,hkContainerHeapAllocator> const & U, int mb, hkArray<float,hkContainerHeapAllocator> const & ub, float tol
// locals:     (none)  (names only: the PDB facts carry no local types)
// inlined:    (none recorded)
// callee:     0x141fc1f50 hkaNURBS::FindSpan
// callee:     0x141fc6b90 hkaNURBS::IsUnique
// vcalls:     through vtable slots +0x18 (slot 3), +0x20 (slot 4)
// lines:      20 statement groups from the dev PDB line table (1.10.155 rva 0x1fc6430, relocations only)
//   +0x00..+0x18 hkanurbs.cpp:1317  11 ins
//   +0x19..+0x21 hkanurbs.cpp:1318  3 ins
//   +0x22..+0x23 hkanurbs.cpp:1323  1 ins
//   +0x24..+0x26 hkanurbs.cpp:1318  1 ins
//   +0x27..+0x7b hkanurbs.cpp:1323  24 ins  calls qword ptr [rax + 0x18]
//   +0x7c..+0xbf hkanurbs.cpp:1326  10 ins
//   +0xc0..+0xd7 hkanurbs.cpp:1328  7 ins  calls ?FindSpan@hkaNURBS@@CAHHHMAEBV?$hkArray@MUhkContainerHeapAll
//   +0xd8..+0xe6 hkanurbs.cpp:1330  4 ins
//   +0xe7..+0xf2 hkanurbs.cpp:1331  5 ins
//   +0xf3..+0xf7 hkanurbs.cpp:1333  2 ins
//   +0xf8..+0x102 hkanurbs.cpp:1331  2 ins
//   +0x103..+0x107 hkanurbs.cpp:1333  2 ins
//   +0x108..+0x10e hkanurbs.cpp:1335  2 ins
//   +0x10f..+0x127 hkanurbs.cpp:1326  7 ins
//   +0x128..+0x13f hkanurbs.cpp:1340  5 ins
//   +0x140..+0x15f hkanurbs.cpp:1342  9 ins  calls ?IsUnique@hkaNURBS@@CA?AVhkBool@@HAEBV?$hkArray@MUhkContaine
//   +0x160..+0x169 hkanurbs.cpp:1340  4 ins
//   +0x16a..+0x19a hkanurbs.cpp:1348  11 ins  calls qword ptr [rax + 0x20]
//   +0x19b..+0x1a9 hkanurbs.cpp:1349  9 ins
//   +0x1aa..+0x1b6 hkanurbs.cpp:1344  2 ins
//   statement order: 1317 1318 1323 1318 1323 1326 1328 1330 1331 1333 1331 1333 1335 1326 1340 1342 1340 1348 1349 1344
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkaNURBS.obj  (module hkaNURBS.obj, compiler 17.0.60610.1, build_diff relocations only, tier high)
// source:     Havok/Animation/Internal/Compression/Spline/hkaNURBS.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_DISABLE_MIXED_FLOAT_DOUBLE_OPERATORS HK_ANIMATION_BUILD _UNICODE UNICODE
// class hdr:  Havok/animation/internal/compression/spline/hkanurbs.h:13
// types:      1 defined here, 0 forward-declared, 0 enums
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkaNURBS;
// Havok/animation/internal/compression/spline/hkanurbs.h:13  (size 0x1)
class hkaNURBS
{
public:
private:
    static hkBool IsWellPosed(int n, int p, hkArray<float,hkContainerHeapAllocator> const & U, int mb, hkArray<float,hkContainerHeapAllocator> const & ub, float tol);   // the target
    static int FindSpan(int n, int p, float u, hkArray<float,hkContainerHeapAllocator> const & U);   // callee 0x141fc1f50
    static hkBool IsUnique(int i, hkArray<float,hkContainerHeapAllocator> const & U, int m);   // callee 0x141fc6b90
public:
};

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkaNURBS hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 1 ? 1 : -1];

hkBool hkaNURBS::IsWellPosed(int n, int p, hkArray<float,hkContainerHeapAllocator> const & U, int mb, hkArray<float,hkContainerHeapAllocator> const & ub, float tol)
{
    int m = n + p + 1;
    hkArray<hkBool> found(n + 1, false);
    for (int j = 0; j <= mb; j++)
    {
        float u = ub[j];
        int span = FindSpan(n, p, u, U);
        float lo = U[span] + tol;
        int next = (span == m) ? m : span + 1;
        if (u >= lo && u <= U[next] - tol)
        {
            found[span - p] = true;
        }
    }
    for (int i = 0; i <= n; i++)
    {
        if (IsUnique(p + i, U, m) && !found[i])
        {
            return false;
        }
    }
    return true;
}
}   // namespace ns_hkaNURBS_IsWellPosed
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
