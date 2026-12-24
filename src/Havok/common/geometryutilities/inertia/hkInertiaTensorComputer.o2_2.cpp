// Functions of Havok/common/geometryutilities/inertia/hkInertiaTensorComputer in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141765e50
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkInertiaTensorComputer_computeSphereSurfaceMassProperties {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkInertiaTensorComputer::computeSphereSurfaceMassProperties (0x141765e50, 490 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?computeSphereSurfaceMassProperties@hkInertiaTensorComputer@@SA?AUhkResult@@MMMAEAUhkMassProperties@@@Z
// signature:  public: static struct hkResult __cdecl hkInertiaTensorComputer::computeSphereSurfaceMassProperties(float,float,float,struct hkMassProperties &)
// params:     float radius, float mass, float surfaceThickness, hkMassProperties & result
// locals:     m, resultSmall, resultBig  (names only: the PDB facts carry no local types)
// inlined:    (none recorded)
// callee:     0x1417652b0 hkInertiaTensorComputer::computeSphereVolumeMassProperties
// callee:     0x14169ce20 hkMatrix3f::sub  (by address: hkMatrix3f_sub)
// callee:     0x14169ce90 hkMatrix3f::mul
//   note:     hkMatrix3f::mul is a member of the shared hkMatrix3f: public: void __cdecl hkMatrix3f::mul(class hkSimdFloat32 const &)
// lines:      59 statement groups from the dev PDB line table (1.10.155 rva 0x1765e40, relocations only)
//   +0x00..+0x11 hkinertiatensorcomputer.cpp:67  4 ins
//   +0x12..+0x24 hkinertiatensorcomputer.cpp:69  4 ins
//   +0x25..+0x27 hkinertiatensorcomputer.cpp:67  1 ins
//   +0x28..+0x2a hkinertiatensorcomputer.cpp:70  1 ins
//   +0x2b..+0x2f hkinertiatensorcomputer.cpp:69  1 ins
//   +0x30..+0x31 hkinertiatensorcomputer.cpp:70  1 ins
//   +0x32..+0x3f hkinertiatensorcomputer.cpp:72  3 ins
//   +0x40..+0x43 hkinertiatensorcomputer.cpp:77  1 ins
//   +0x44..+0x47 hkinertiatensorcomputer.cpp:76  1 ins
//   +0x48..+0x4b hkinertiatensorcomputer.cpp:77  1 ins
//   +0x4c..+0x50 hkinertiatensorcomputer.cpp:78  2 ins
//   +0x51..+0x5d hkinertiatensorcomputer.cpp:84  3 ins
//   +0x5e..+0x6d hkinertiatensorcomputer.cpp:92  2 ins
//   +0x6e..+0x77 hkinertiatensorcomputer.cpp:103  2 ins
//   +0x78..+0x80 hkinertiatensorcomputer.cpp:100  1 ins
//   +0x81..+0x91 hkinertiatensorcomputer.cpp:101  2 ins
//   +0x92..+0x95 hkinertiatensorcomputer.cpp:93  1 ins
//   +0x96..+0x99 hkinertiatensorcomputer.cpp:90  1 ins
//   +0x9a..+0x9d hkinertiatensorcomputer.cpp:93  1 ins
//   +0x9e..+0xa1 hkinertiatensorcomputer.cpp:90  1 ins
//   +0xa2..+0xa5 hkinertiatensorcomputer.cpp:93  1 ins
//   +0xa6..+0xa9 hkinertiatensorcomputer.cpp:94  1 ins
//   +0xaa..+0xb8 hkinertiatensorcomputer.cpp:100  3 ins
//   +0xb9..+0xbc hkinertiatensorcomputer.cpp:93  1 ins
//   +0xbd..+0xc0 hkinertiatensorcomputer.cpp:94  1 ins
//   +0xc1..+0xc3 hkinertiatensorcomputer.cpp:103  1 ins
//   +0xc4..+0xc7 hkinertiatensorcomputer.cpp:100  1 ins
//   +0xc8..+0xcb hkinertiatensorcomputer.cpp:101  1 ins
//   +0xcc..+0xcf hkinertiatensorcomputer.cpp:103  1 ins
//   +0xd0..+0xd3 hkinertiatensorcomputer.cpp:94  1 ins
//   +0xd4..+0xdf hkinertiatensorcomputer.cpp:101  3 ins
//   +0xe0..+0xe9 hkinertiatensorcomputer.cpp:103  3 ins  calls ?computeSphereVolumeMassProperties@hkInertiaTensorComputer@@
//   +0xea..+0xf4 hkinertiatensorcomputer.cpp:105  2 ins
//   +0xf5..+0x10e hkinertiatensorcomputer.cpp:107  7 ins  calls ?computeSphereVolumeMassProperties@hkInertiaTensorComputer@@
//   +0x10f..+0x128 hkinertiatensorcomputer.cpp:113  4 ins
//   +0x129..+0x12c hkinertiatensorcomputer.cpp:112  1 ins
//   +0x12d..+0x130 hkinertiatensorcomputer.cpp:114  1 ins
//   +0x131..+0x134 hkinertiatensorcomputer.cpp:112  1 ins
//   +0x135..+0x13c hkinertiatensorcomputer.cpp:113  2 ins
//   +0x13d..+0x140 hkinertiatensorcomputer.cpp:114  1 ins
//   +0x141..+0x148 hkinertiatensorcomputer.cpp:113  2 ins
//   +0x149..+0x14d hkinertiatensorcomputer.cpp:114  1 ins  calls hkMatrix3f_sub
//   +0x14e..+0x153 hkinertiatensorcomputer.cpp:116  1 ins
//   +0x154..+0x159 hkinertiatensorcomputer.cpp:117  1 ins
//   +0x15a..+0x162 hkinertiatensorcomputer.cpp:120  2 ins
//   +0x163..+0x167 hkinertiatensorcomputer.cpp:116  1 ins
//   +0x168..+0x16c hkinertiatensorcomputer.cpp:117  1 ins
//   +0x16d..+0x170 hkinertiatensorcomputer.cpp:119  1 ins
//   +0x171..+0x175 hkinertiatensorcomputer.cpp:116  1 ins
//   +0x176..+0x179 hkinertiatensorcomputer.cpp:117  1 ins
//   +0x17a..+0x17e hkinertiatensorcomputer.cpp:120  1 ins
//   +0x17f..+0x183 hkinertiatensorcomputer.cpp:119  1 ins
//   +0x184..+0x187 hkinertiatensorcomputer.cpp:120  1 ins
//   +0x188..+0x18b hkinertiatensorcomputer.cpp:119  1 ins
//   +0x18c..+0x18e hkinertiatensorcomputer.cpp:120  1 ins
//   +0x18f..+0x193 hkinertiatensorcomputer.cpp:119  1 ins
//   +0x194..+0x1ad hkinertiatensorcomputer.cpp:120  4 ins  calls ?mul@hkMatrix3f@@QEAAXAEBVhkSimdFloat32@@@Z
//   +0x1ae..+0x1d0 hkinertiatensorcomputer.cpp:122  5 ins
//   +0x1d1..+0x1e9 hkinertiatensorcomputer.cpp:123  5 ins
//   statement order: 67 69 67 70 69 70 72 77 76 77 78 84 92 103 100 101 93 90 93 90 93 94 100 93 94 103 100 101 103 94 101 103 105 107 113 112 114 112 113 114 113 114 116 117 120 116 117 119 116 117 120 119 120 119 120 119 120 122 123
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkInertiaTensorComputer.obj  (module hkInertiaTensorComputer.obj, compiler 17.0.61030.0, build_diff relocations only, tier high)
// source:     Havok/Common/GeometryUtilities/Inertia/hkInertiaTensorComputer.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuCommon/GeometryUtilities/hkGeometryUtilities.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_COMMON_BUILD _UNICODE UNICODE
// class hdr:  Havok/common/geometryutilities/inertia/hkinertiatensorcomputer.h:80
// types:      2 defined here, 0 forward-declared, 0 enums
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkInertiaTensorComputer;
struct hkMassProperties;
// Havok/common/geometryutilities/inertia/hkinertiatensorcomputer.h:80  (size 0x1)
class hkInertiaTensorComputer
{
public:
    static hkResult computeSphereSurfaceMassProperties(float radius, float mass, float surfaceThickness, hkMassProperties & result);   // the target
    static hkResult computeSphereVolumeMassProperties(float radius, float mass, hkMassProperties & result);   // callee 0x1417652b0
};
// havok/source/common/geometryutilities/inertia/hkinertiatensorcomputer.h:27  (size 0x50)
struct hkMassProperties
{
    float m_volume;   // 0x0
    float m_mass;   // 0x4
    hkVector4f m_centerOfMass;   // 0x10
    hkMatrix3f m_inertiaTensor;   // 0x20
};
extern "C" void hkMatrix3f_sub(hkMatrix3f* self, hkMatrix3f const & a);   // hkMatrix3f::sub (its decorated name ?sub@hkMatrix3f@@QEAAXAEBV1@@Z is not in the checker's symbol map, so the call binds by address)

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkInertiaTensorComputer hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 1 ? 1 : -1];
typedef hkMassProperties hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 80 ? 1 : -1];
typedef char hkl_off1_m_volume[offsetof(hkl_t1, m_volume) == 0 ? 1 : -1];
typedef char hkl_off1_m_mass[offsetof(hkl_t1, m_mass) == 4 ? 1 : -1];
typedef int8_t hkl_off1_m_centerOfMass[offsetof(hkl_t1, m_centerOfMass) == 16 ? 1 : -1];
typedef char hkl_off1_m_inertiaTensor[offsetof(hkl_t1, m_inertiaTensor) == 32 ? 1 : -1];

// src: rebuilt from the listing and PDB layouts (Havok hkInertiaTensorComputer.cpp, 2014 SDK has header only)
extern "C" const hkSimdFloat32 g_vectorfConstants_53_m128_f32_0;
hkResult hkInertiaTensorComputer::computeSphereSurfaceMassProperties(float radius, float mass, float surfaceThickness, hkMassProperties& result)
{
    hkSimdFloat32 m(mass);
    if (!m.isGreaterZero())
        return HK_FAILURE;
    hkSimdFloat32 r(radius);
    hkSimdFloat32 t(surfaceThickness);
    if (!r.isGreater(t))
        return HK_FAILURE;
    if (!t.isGreaterZero())
        return HK_FAILURE;
    hkSimdFloat32 bigMass = g_vectorfConstants_53_m128_f32_0 * r * r * r;
    hkSimdFloat32 k = g_vectorfConstants_53_m128_f32_0;
    hkSimdFloat32 smallR = r - t;
    hkSimdFloat32 smallMass = smallR * k * smallR * smallR;
    hkMassProperties resultBig; resultBig.m_volume = 0; resultBig.m_mass = 0;
    hkMassProperties resultSmall; resultSmall.m_volume = 0; resultSmall.m_mass = 0;
    resultBig.m_centerOfMass.setZero(); resultBig.m_inertiaTensor.setZero();
    resultSmall.m_centerOfMass.setZero(); resultSmall.m_inertiaTensor.setZero();
    if (computeSphereVolumeMassProperties(r.getReal(), bigMass.getReal(), resultBig) == HK_FAILURE) return HK_FAILURE;
    if (computeSphereVolumeMassProperties(smallR.getReal(), smallMass.getReal(), resultSmall) == HK_FAILURE) return HK_FAILURE;
    result.m_centerOfMass.setZero();
    result.m_inertiaTensor = resultBig.m_inertiaTensor;
    hkMatrix3f_sub(&result.m_inertiaTensor, resultSmall.m_inertiaTensor);
    result.m_mass = resultBig.m_mass - resultSmall.m_mass;
    result.m_volume = resultBig.m_volume - resultSmall.m_volume;
    m.setDiv<HK_ACC_FULL, HK_DIV_IGNORE>(m, bigMass - smallMass);
    hkSimdFloat32 nm; nm.setFromFloat(result.m_mass);
    nm.mul(m);
    result.m_inertiaTensor.mul(m);
    result.m_mass = nm.getReal();
    return HK_SUCCESS;
}
}   // namespace ns_hkInertiaTensorComputer_computeSphereSurfaceMassProperties
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141767e90
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkInertiaTensorComputer_convertInertiaTensorToPrincipleAxis {
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkInertiaTensorComputer;
class hkInertiaTensorComputer
{
public:
    static void convertInertiaTensorToPrincipleAxis(hkMatrix3f & inertia, hkRotationf & principleAxisOut);   // the target
};

typedef hkInertiaTensorComputer hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 1 ? 1 : -1];
void hkInertiaTensorComputer::convertInertiaTensorToPrincipleAxis(hkMatrix3f& inertia, hkRotationf& principleAxisOut)
{
	hkVector4f eigenVal;
	inertia.diagonalizeSymmetricApproximation(principleAxisOut, eigenVal, 10);
	eigenVal.setMax(eigenVal, hkVector4f::getConstant<HK_QUADREAL_EPS>());
	hkVector4f c0; c0.setMul(hkVector4f::getConstant<HK_QUADREAL_1000>(), eigenVal);
	hkVector4f c1; c1.setMul(hkVector4f::getConstant<HK_QUADREAL_0100>(), eigenVal);
	hkVector4f c2; c2.setMul(hkVector4f::getConstant<HK_QUADREAL_0010>(), eigenVal);
	inertia.setCols(c0, c1, c2);
	principleAxisOut.getColumn<0>().normalize<3>();
	principleAxisOut.getColumn<1>().setCross(principleAxisOut.getColumn<2>(), principleAxisOut.getColumn<0>());
	principleAxisOut.getColumn<1>().normalize<3>();
	principleAxisOut.getColumn<2>().setCross(principleAxisOut.getColumn<0>(), principleAxisOut.getColumn<1>());
	principleAxisOut.getColumn<2>().normalize<3>();
}
}   // namespace ns_hkInertiaTensorComputer_convertInertiaTensorToPrincipleAxis
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141768230
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_InternalInertiaTensorComputer_compProjectionIntegrals {
// src: Havok 2013.2 Common/GeometryUtilities/Inertia/hkInertiaTensorComputer.cpp + PC_PDB_2019 0x141768230
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 InternalInertiaTensorComputer_mod3table
extern "C" const int InternalInertiaTensorComputer_mod3table_hkInertiaTensorComputer[3];
// src: PC_PDB_2019 InternalInertiaTensorComputer_scaleConst = { 1/6, 1/12, 1/20, 2 }
extern "C" const hkVector4f InternalInertiaTensorComputer_scaleConst_hkInertiaTensorComputer;

class InternalInertiaTensorComputer
{
public:
    void compProjectionIntegrals(const hkVector4f* v);

    static inline const hkVector4f forwardSubstitute(int C, hkVector4fParameter n)
    {
        hkVector4f r;
        if (C == 0)
        {
            r.setPermutation<hkVectorPermutation::YZXW>(n);
        }
        else if (C == 1)
        {
            r.setPermutation<hkVectorPermutation::ZXYW>(n);
        }
        else
        {
            r = n;
        }
        return r;
    }

    int m_C;
    int m_A;
    int m_B;

    hkSimdFloat32 m_P1;
    hkSimdFloat32 m_Pab;
    hkSimdFloat32 m_Paab;
    hkSimdFloat32 m_Pabb;
    hkVector4f m_P_a;
    hkVector4f m_P_b;
};

// InternalInertiaTensorComputer::compProjectionIntegrals  // src: PC_PDB_2019 0x141768230
void InternalInertiaTensorComputer::compProjectionIntegrals(const hkVector4f* v)
{
    m_P1.setZero();
    m_Pab.setZero();
    m_Paab.setZero();
    m_Pabb.setZero();

    m_P_a.setZero();
    m_P_b.setZero();

    const hkSimdFloat32 two = hkSimdFloat32::getConstant<HK_QUADREAL_2>();
    const hkSimdFloat32 three = hkSimdFloat32::getConstant<HK_QUADREAL_3>();
    const hkSimdFloat32 four = hkSimdFloat32::getConstant<HK_QUADREAL_4>();

    // We are only dealing with triangle meshes so
    // number of vertices is always 3!
    for (int i = 0; i < 3; i++)
    {
        const hkVector4f v_perm = forwardSubstitute(m_C, v[i]);
        const hkSimdFloat32 a0 = v_perm.getComponent<0>();
        const hkSimdFloat32 b0 = v_perm.getComponent<1>();

        const int next = InternalInertiaTensorComputer_mod3table_hkInertiaTensorComputer[i];
        const hkVector4f v1_perm = forwardSubstitute(m_C, v[next]);
        const hkSimdFloat32 a1 = v1_perm.getComponent<0>();
        const hkSimdFloat32 b1 = v1_perm.getComponent<1>();

        const hkSimdFloat32 da = a1 - a0;
        const hkSimdFloat32 db = b1 - b0;
        const hkSimdFloat32 a0_2 = a0 * a0;
        const hkSimdFloat32 a0_3 = a0_2 * a0;
        const hkSimdFloat32 a0_4 = a0_2 * a0_2;
        const hkSimdFloat32 b0_2 = b0 * b0;
        const hkSimdFloat32 b0_3 = b0_2 * b0;
        const hkSimdFloat32 b0_4 = b0_2 * b0_2;
        const hkSimdFloat32 a1_2 = a1 * a1;
        const hkSimdFloat32 a1_3 = a1_2 * a1;
        const hkSimdFloat32 b1_2 = b1 * b1;
        const hkSimdFloat32 b1_3 = b1_2 * b1;

        const hkSimdFloat32 C1 = a1 + a0;
        const hkSimdFloat32 Cab = three*a1_2 + two*a1*a0 + a0_2;
        const hkSimdFloat32 Kab = a1_2 + two*a1*a0 + three*a0_2;
        const hkSimdFloat32 Caab = a0*Cab + four*a1_3;
        const hkSimdFloat32 Kaab = a1*Kab + four*a0_3;
        const hkSimdFloat32 Cabb = four*b1_3 + three*b1_2*b0 + two*b1*b0_2 + b0_3;
        const hkSimdFloat32 Kabb = b1_3 + two*b1_2*b0 + three*b1*b0_2 + four*b0_3;

        m_P1.add(db*C1);

        {
            const hkSimdFloat32 Ca = a1*C1 + a0_2;
            const hkSimdFloat32 Caa = a1*Ca + a0_3;
            const hkSimdFloat32 Caaa = a1*Caa + a0_4;
            hkVector4f P_a; P_a.set(Ca, Caa, Caaa, two);
            m_P_a.addMul(db, P_a);
        }
        {
            const hkSimdFloat32 Cb = b1*(b1 + b0) + b0_2;
            const hkSimdFloat32 Cbb = b1*Cb + b0_3;
            const hkSimdFloat32 Cbbb = b1*Cbb + b0_4;
            hkVector4f P_b; P_b.set(Cb, Cbb, Cbbb, two);
            m_P_b.addMul(da, P_b);
        }

        m_Pab.add(db*(b1*Cab + b0*Kab));
        m_Paab.add(db*(b1*Caab + b0*Kaab));
        m_Pabb.add(da*(a1*Cabb + a0*Kabb));
    }

    const hkSimdFloat32 invTwentyFour = hkSimdFloat32::fromFloat(1.0f / 24.0f);
    const hkSimdFloat32 invSixty = hkSimdFloat32::fromFloat(1.0f / 60.0f);

    hkVector4f scaleA = InternalInertiaTensorComputer_scaleConst_hkInertiaTensorComputer;
    hkVector4f scaleB; scaleB.setNeg<4>(scaleA);

    m_P1.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());

    m_P_a.mul(scaleA);
    m_P_b.mul(scaleB);

    m_Pab.mul(invTwentyFour);
    m_Paab.mul(invSixty);
    m_Pabb.mul(-invSixty);
}
}   // namespace ns_InternalInertiaTensorComputer_compProjectionIntegrals
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417685c0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_InternalInertiaTensorComputer_compFaceIntegrals {
// src: Havok 2013.2 Common/GeometryUtilities/Inertia/hkInertiaTensorComputer.cpp + PC_PDB_2019 0x1417685c0
#define HK_DISABLE_MATH_CONSTRUCTORS

class InternalInertiaTensorComputer
{
public:
    void compProjectionIntegrals(const hkVector4f* v);
    void compFaceIntegrals(const hkVector4f* v, hkVector4fParameter n);

    static inline const hkVector4f forwardSubstitute(int C, hkVector4fParameter n)
    {
        hkVector4f r;
        if (C == 0)
        {
            r.setPermutation<hkVectorPermutation::YZXW>(n);
        }
        else if (C == 1)
        {
            r.setPermutation<hkVectorPermutation::ZXYW>(n);
        }
        else
        {
            r = n;
        }
        return r;
    }

    int m_C;
    int m_A;
    int m_B;

    hkSimdFloat32 m_P1;
    hkSimdFloat32 m_Pab;
    hkSimdFloat32 m_Paab;
    hkSimdFloat32 m_Pabb;
    hkVector4f m_P_a;
    hkVector4f m_P_b;

    hkSimdFloat32 m_Faab;
    hkSimdFloat32 m_Fbbc;
    hkSimdFloat32 m_Fcca;
    hkVector4f m_F_a;
    hkVector4f m_F_b;
    hkVector4f m_F_c;
};

// InternalInertiaTensorComputer::compFaceIntegrals  // src: PC_PDB_2019 0x1417685c0
void InternalInertiaTensorComputer::compFaceIntegrals(const hkVector4f* v, hkVector4fParameter n)
{
    compProjectionIntegrals(v);

    const hkSimdFloat32 w = -n.dot<3>(v[0]);

    const hkVector4f n_perm = forwardSubstitute(m_C, n);
    hkSimdFloat32 k1; k1.setReciprocal<HK_ACC_FULL,HK_DIV_IGNORE>(n_perm.getComponent<2>());
    const hkSimdFloat32 k2 = k1 * k1;
    const hkSimdFloat32 k3 = k2 * k1;
    const hkSimdFloat32 k4 = k2 * k2;

    hkVector4f n_perm2; n_perm2.setMul(n_perm, n_perm);
    const hkSimdFloat32 nA = n_perm.getComponent<0>();
    const hkSimdFloat32 nB = n_perm.getComponent<1>();
    const hkSimdFloat32 nA_2 = n_perm2.getComponent<0>();
    const hkSimdFloat32 nB_2 = n_perm2.getComponent<1>();

    const hkSimdFloat32 two = hkSimdFloat32::getConstant<HK_QUADREAL_2>();
    const hkSimdFloat32 three = hkSimdFloat32::getConstant<HK_QUADREAL_3>();

    m_F_a.setMul(k1, m_P_a);
    m_F_b.setMul(k1, m_P_b);

    hkVector4f nAPa; nAPa.setMul(nA, m_P_a);
    hkVector4f nBPb; nBPb.setMul(nB, m_P_b);

    m_F_c.set( -k2 * (nAPa.getComponent<0>() + nBPb.getComponent<0>() + w*m_P1),
                k3 * (nA*nAPa.getComponent<1>() + two*nA*nB*m_Pab + nB*nBPb.getComponent<1>() + w*(two*(nAPa.getComponent<0>() + nBPb.getComponent<0>()) + w*m_P1)),
               -k4 * (nA_2*nAPa.getComponent<2>() + three*nA_2*nB*m_Paab
                    + three*nA*nB_2*m_Pabb + nB_2*nBPb.getComponent<2>()
                    + three*w*(nA*nAPa.getComponent<1>() + two*nA*nB*m_Pab + nB*nBPb.getComponent<1>())
                + w*w*(three*(nAPa.getComponent<0>() + nBPb.getComponent<0>()) + w*m_P1)),
                two);

    m_Faab = k1 * m_Paab;
    m_Fbbc = -k2 * (nA*m_Pabb + nBPb.getComponent<2>() + w*m_P_b.getComponent<1>());
    m_Fcca = k3 * (nA*nAPa.getComponent<2>() + two*nA*nB*m_Paab + nB_2*m_Pabb
            + w*(two*(nAPa.getComponent<1>() + nB*m_Pab) + w*m_P_a.getComponent<0>()));
}
}   // namespace ns_InternalInertiaTensorComputer_compFaceIntegrals
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
