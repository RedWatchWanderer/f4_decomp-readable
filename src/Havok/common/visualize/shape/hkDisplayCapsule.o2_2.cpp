// Functions of Havok/common/visualize/shape/hkDisplayCapsule in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141928fa0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkDisplayCapsule_getWireframeGeometry {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkDisplayCapsule::getWireframeGeometry (0x141928fa0, 605 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?getWireframeGeometry@hkDisplayCapsule@@UEAAXAEAV?$hkArrayBase@VhkVector4f@@@@AEAVhkMemoryAllocator@@@Z
// signature:  public: virtual void __cdecl hkDisplayCapsule::getWireframeGeometry(class hkArrayBase<class hkVector4f> &,class hkMemoryAllocator &)
// params:     hkArrayBase<hkVector4f> & lines, hkMemoryAllocator & a
// locals:     tempGeometry  (names only: the PDB facts carry no local types)
// inlined:    (none recorded)
// callee:     0x1418319c0 hkGeometryUtils::createCapsuleGeometry
// callee:     0x1414d7200 hkArrayUtil::_reserveMore
//   note:     hkArrayUtil::_reserveMore is a member of the shared hkArrayUtil: public: static void __cdecl hkArrayUtil::_reserveMore(class hkMemoryAllocator &,void *,int)
// vcalls:     through vtable slots +0x20 (slot 4)
//   vtable:   hkDisplayCapsule: base hkDisplayGeometry: slot 4 (+0x20) holds __atonexitinit, not a hkDisplayGeometry member (folded code or pure virtual)
//   vtable:   hkDisplayGeometry: slot 4 (+0x20) holds __atonexitinit, not a hkDisplayGeometry member (folded code or pure virtual)
//   vtable:   hkGeometry: virtuals declared in vftable order (1 entries)
// lines:      27 statement groups from the dev PDB line table (1.10.155 rva 0x1928f90, relocations only)
//   +0x00..+0x0c hkdisplaycapsule.cpp:30  3 ins
//   +0x0d..+0x18 hkdisplaycapsule.cpp:31  2 ins
//   +0x19..+0x23 hkdisplaycapsule.cpp:32  2 ins
//   +0x24..+0x25 hkdisplaycapsule.cpp:31  1 ins
//   +0x26..+0x2e hkdisplaycapsule.cpp:32  1 ins
//   +0x2f..+0x39 hkdisplaycapsule.cpp:31  2 ins
//   +0x3a..+0x3c hkdisplaycapsule.cpp:30  1 ins
//   +0x3d..+0x40 hkdisplaycapsule.cpp:31  1 ins
//   +0x41..+0x56 hkdisplaycapsule.cpp:32  4 ins
//   +0x57..+0x5a hkdisplaycapsule.cpp:31  1 ins
//   +0x5b..+0x65 hkdisplaycapsule.cpp:32  2 ins
//   +0x66..+0x75 hkdisplaycapsule.cpp:31  3 ins
//   +0x76..+0x80 hkdisplaycapsule.cpp:32  3 ins
//   +0x81..+0x8c hkdisplaycapsule.cpp:31  2 ins
//   +0x8d..+0x91 hkdisplaycapsule.cpp:32  1 ins  calls ?createCapsuleGeometry@hkGeometryUtils@@SAXAEBVhkVector4f@@0
//   +0x92..+0xc7 hkdisplaycapsule.cpp:34  8 ins
//   +0xc8..+0xcf hkdisplaycapsule.cpp:31  2 ins
//   +0xd0..+0xd4 hkdisplaycapsule.cpp:36  1 ins
//   +0xd5..+0xd9 hkdisplaycapsule.cpp:37  2 ins
//   +0xda..+0xdf hkdisplaycapsule.cpp:36  2 ins
//   +0xe0..+0xf9 hkdisplaycapsule.cpp:39  10 ins
//   +0xfa..+0x102 hkdisplaycapsule.cpp:40  3 ins
//   +0x103..+0x140 hkdisplaycapsule.cpp:42  17 ins  calls ?_reserveMore@hkArrayUtil@@SAXAEAVhkMemoryAllocator@@PEAXH@Z
//   +0x141..+0x17f hkdisplaycapsule.cpp:43  17 ins  calls ?_reserveMore@hkArrayUtil@@SAXAEAVhkMemoryAllocator@@PEAXH@Z
//   +0x180..+0x18c hkdisplaycapsule.cpp:37  3 ins
//   +0x18d..+0x1d4 hkdisplaycapsule.cpp:34  12 ins
//   +0x1d5..+0x25c hkdisplaycapsule.cpp:47  27 ins  calls qword ptr [rax + 0x20], qword ptr [rax + 0x20]
//   statement order: 30 31 32 31 32 31 30 31 32 31 32 31 32 31 32 34 31 36 37 36 39 40 42 43 37 34 47
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkDisplayCapsule.obj  (module hkDisplayCapsule.obj, compiler 17.0.61030.0, build_diff relocations only, tier high)
// source:     Havok/Common/Visualize/Shape/hkDisplayCapsule.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuCommon/Visualize/hkVisualize.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_COMMON_BUILD _UNICODE UNICODE
// class hdr:  Havok/common/visualize/shape/hkdisplaycapsule.h:14
// types:      5 defined here, 0 forward-declared, 1 enums
// enums:      hkDisplayGeometryType (no class record: taken as enums, 4 bytes; enumerators not in the facts)
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkDisplayCapsule;
class hkDisplayGeometry;
struct hkGeometry;
class hkGeometryUtils;
enum hkDisplayGeometryType {};   // enumerators are not in the PDB facts
// Havok/common/visualize/shape/hkdisplaygeometry.h:19  (size 0x70)
class hkDisplayGeometry : public hkReferencedObject
{
public:
    // virtual list not emitted: slot 4 (+0x20) holds __atonexitinit, not a hkDisplayGeometry member (folded code or pure virtual)
    hkGeometry* m_geometry;   // 0x10
    hkTransformf m_transform;   // 0x20
    hkDisplayGeometryType m_type;   // 0x60
};
// Havok/common/visualize/shape/hkdisplaycapsule.h:14  (size 0xa0)
class hkDisplayCapsule : public hkDisplayGeometry
{
public:
    // virtual list not emitted: base hkDisplayGeometry: slot 4 (+0x20) holds __atonexitinit, not a hkDisplayGeometry member (folded code or pure virtual)
    virtual void getWireframeGeometry(hkArrayBase<hkVector4f> & lines, hkMemoryAllocator & a) throw();   // the target
    hkVector4f m_top;   // 0x70
    hkVector4f m_bottom;   // 0x80
    float m_radius;   // 0x90
    int m_numSides;   // 0x94
    int m_numHeightSegments;   // 0x98
};
// Havok/common/base/types/geometry/hkgeometry.h:19  (size 0x30)
struct hkGeometry : public hkReferencedObject
{
    struct Triangle;
    // Havok/common/base/types/geometry/hkgeometry.h:35  (size 0x10)
    struct Triangle
    {
        int m_a;   // 0x0
        int m_b;   // 0x4
        int m_c;   // 0x8
        int m_material;   // 0xc
    };
    // virtual functions in vftable order (the overrides and new slots of this class)
    hkArray<hkVector4f,hkContainerHeapAllocator> m_vertices;   // 0x10
    hkArray<hkGeometry::Triangle,hkContainerHeapAllocator> m_triangles;   // 0x20
};
// Havok/common/geometryutilities/misc/hkgeometryutils.h:18  (size 0x1)
class hkGeometryUtils
{
public:
    static void createCapsuleGeometry(hkVector4f const & start, hkVector4f const & end, float radius, int heightSamples, int thetaSamples, hkTransformf const & transform, hkGeometry & geometryOut) throw();   // callee 0x1418319c0
};

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkDisplayCapsule hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 160 ? 1 : -1];
typedef char hkl_off0_m_top[offsetof(hkl_t0, m_top) == 112 ? 1 : -1];
typedef char hkl_off0_m_bottom[offsetof(hkl_t0, m_bottom) == 128 ? 1 : -1];
typedef char hkl_off0_m_radius[offsetof(hkl_t0, m_radius) == 144 ? 1 : -1];
typedef char hkl_off0_m_numSides[offsetof(hkl_t0, m_numSides) == 148 ? 1 : -1];
typedef char hkl_off0_m_numHeightSegments[offsetof(hkl_t0, m_numHeightSegments) == 152 ? 1 : -1];
typedef hkDisplayGeometry hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 112 ? 1 : -1];
typedef char hkl_off1_m_geometry[offsetof(hkl_t1, m_geometry) == 16 ? 1 : -1];
typedef char hkl_off1_m_transform[offsetof(hkl_t1, m_transform) == 32 ? 1 : -1];
typedef char hkl_off1_m_type[offsetof(hkl_t1, m_type) == 96 ? 1 : -1];
typedef hkGeometry hkl_t2;
typedef char hkl_size2[sizeof(hkl_t2) == 48 ? 1 : -1];
typedef char hkl_off2_m_vertices[offsetof(hkl_t2, m_vertices) == 16 ? 1 : -1];
typedef char hkl_off2_m_triangles[offsetof(hkl_t2, m_triangles) == 32 ? 1 : -1];
typedef hkGeometry::Triangle hkl_t3;
typedef char hkl_size3[sizeof(hkl_t3) == 16 ? 1 : -1];
typedef char hkl_off3_m_a[offsetof(hkl_t3, m_a) == 0 ? 1 : -1];
typedef char hkl_off3_m_b[offsetof(hkl_t3, m_b) == 4 ? 1 : -1];
typedef char hkl_off3_m_c[offsetof(hkl_t3, m_c) == 8 ? 1 : -1];
typedef char hkl_off3_m_material[offsetof(hkl_t3, m_material) == 12 ? 1 : -1];
typedef hkGeometryUtils hkl_t4;
typedef char hkl_size4[sizeof(hkl_t4) == 1 ? 1 : -1];

extern const hkTransformf g_vectorfConstants_29_m128_f32_0;

void hkDisplayCapsule::getWireframeGeometry(hkArrayBase<hkVector4f>& lines, hkMemoryAllocator& a) throw()
{
    hkGeometry tempGeometry;
    hkGeometryUtils::createCapsuleGeometry(m_top, m_bottom, m_radius, m_numHeightSegments, m_numSides, g_vectorfConstants_29_m128_f32_0, tempGeometry);
    for (int i = 0; i < tempGeometry.m_triangles.getSize(); i++)
    {
        const hkGeometry::Triangle& t = tempGeometry.m_triangles[i];
        for (int j = 0; j < 3; j++)
        {
            int k = (j + 1) % 3;
            if ((&t.m_a)[j] < (&t.m_a)[k])
            {
                lines._pushBack(a, tempGeometry.m_vertices[(&t.m_a)[j]]);
                lines._pushBack(a, tempGeometry.m_vertices[(&t.m_a)[k]]);
            }
        }
    }
}
}   // namespace ns_hkDisplayCapsule_getWireframeGeometry
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
