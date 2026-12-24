// Functions of Havok/geometry/internal/algorithms/gsk/hkcdGsk in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x14150e5d0
namespace ns_hkcdGsk_linearCast {
// src: RTTI hkcdGsk_Vector4ShapeInterface
extern void* hkcdGsk_Vector4ShapeInterface_vftable[];

// src: RTTI hkcdGsk_Vector4ShapeInterface
struct ShapeInterface {
    void** vtable;
    ShapeInterface() { vtable = hkcdGsk_Vector4ShapeInterface_vftable; }
};

// A vertex list.  src: reasoned name
struct Shape {
    const void* vertices;
    int32_t count;
};

// src: reasoned name
struct Result {
    char unknown000[0xb8];
};

// src: reasoned name
struct Output {
    char unknown000[0x10];
    char normal[0x10];
};

void hkcdGskImpl_hkcdGsk_Vector4ShapeInterface_linearCast_hkcdGsk_Cache(Result* result, ShapeInterface* shape, Shape* a, Shape* b, void* transform,
                   void* cache, Output* output, void* normal);

// Runs GSK between two vertex lists.  src: reasoned name
void hkcdGsk_linearCast(const void* verticesA, int32_t countA, const void* verticesB, int32_t countB,
                   void* transform, void* cache, Output* output)
{
    ShapeInterface shape;
    Shape a = { verticesA, countA };
    Shape b = { verticesB, countB };
    Result result;
    hkcdGskImpl_hkcdGsk_Vector4ShapeInterface_linearCast_hkcdGsk_Cache(&result, &shape, &a, &b, transform, cache, output, output->normal);
}
}   // namespace ns_hkcdGsk_linearCast

// @f4 0x14150e650
namespace ns_hkcdGsk_rayCast_hkcdVertex_int_hkcdGsk_RayCastInput_hkcdGsk_RayCastOutput {
struct StackObj20
{
    void* m0; // +0x0
    int m8; // +0x8
};

struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void hkcdGskBase_castRay_hkcdGsk_Vector4Shape(void*, void*, void*, Object*);

void hkcdGsk_rayCast(void* apArg1, int apArg2, void* apArg3, Object* apArg4)
{
    StackObj20 tmp;
    tmp.m0 = apArg1;
    tmp.m8 = apArg2;
    hkcdGskBase_castRay_hkcdGsk_Vector4Shape(&tmp, apArg3, &apArg4->m10, apArg4);
}
}   // namespace ns_hkcdGsk_rayCast_hkcdVertex_int_hkcdGsk_RayCastInput_hkcdGsk_RayCastOutput

// @f4 0x14150eb00
namespace ns_hkcdGskBase_castRay_hkcdGsk_Vector4Shape {
class hkVector4f { public: __m128 m_quad; };
class hkSimdFloat32 { public: __m128 m_real; };

struct hkcdVertex { unsigned char m_pad[16]; };
struct hkTransformf { unsigned char m_pad[64]; };
struct hkPadSpuInt { int m_value; unsigned char m_pad[12]; };

namespace hkcdGsk {
struct LinearCastInput { unsigned char m_pad[112]; };
struct RayCastInput : LinearCastInput { };
}

struct hkcdGsk_Vector4Shape {
    const hkcdVertex* m_vertices;
    int m_numVertices;
};

class hkcdGskBase {
public:
    hkVector4f m_checkTriangleDots;
    hkPadSpuInt m_lastDimB;
    hkcdVertex m_verticesA[4];
    hkcdVertex m_verticesBinA[4];
    hkVector4f m_support;
    hkVector4f m_closestPointOnEdgeA;

    template <typename SHAPE>
    struct RayCastShapeInterface {
        virtual void getSupportingVertices(const void*, const hkVector4f&, const hkVector4f&, const hkTransformf&, unsigned int*, hkcdVertex*, void*, void*) const;
        int m_x;
        unsigned char m_y;
    };

    template <typename SHAPE>
    static bool castRay(const SHAPE* shape, const hkcdGsk::RayCastInput& input, hkSimdFloat32& fractionInOut, hkVector4f& normalOut);
};

template <typename IFACE>
class hkcdGskImpl : public hkcdGskBase {
public:
    template <typename I>
    bool linearCast(const I* iface, const void* shapeA, const void* shapeB,
                    const hkcdGsk::LinearCastInput& input,
                    I* __restrict outIface,
                    hkSimdFloat32& fraction, hkVector4f& normal);
};

// src: PC_PDB_2019 0x14150eb00
template <typename SHAPE>
bool hkcdGskBase::castRay(const SHAPE* shape, const hkcdGsk::RayCastInput& input,
                          hkSimdFloat32& fractionInOut, hkVector4f& normalOut)
{
    typedef RayCastShapeInterface<SHAPE> Interface;
    hkcdGskImpl<Interface> gsk;
    Interface iface;
    iface.m_x = 0;
    iface.m_y = 0x41;

    bool hit = gsk.linearCast<Interface>(&iface, shape, 0, input, &iface, fractionInOut, normalOut);
    return hit && (_mm_ucomineq_ss(fractionInOut.m_real, _mm_setzero_ps()) != 0);
}

template bool hkcdGskBase::castRay<hkcdGsk_Vector4Shape>(const hkcdGsk_Vector4Shape*, const hkcdGsk::RayCastInput&, hkSimdFloat32&, hkVector4f&);
}   // namespace ns_hkcdGskBase_castRay_hkcdGsk_Vector4Shape

// @f4 0x14151a8f0
namespace ns_hkcdGsk_Vector4Shape_getSupportingVertex {
static inline void Help_1(__m128& v1019, __m128& v1018, __m128& v1020, __m128& v1021)
{
    v1019 = (__m128)(v1018);
    v1020 = (__m128)(v1018);
    v1021 = _mm_shuffle_ps(v1019, v1018, (int)85);
}

__forceinline void Help_2(__int64& v1005, __int64& v1003, __int64& v1015, __int64& v1002, __int64& v1016, __m128& v1017, __m128& v1001, __m128& v1018, __m128& v1019, __m128& v1020, __m128& v1021, __m128& v1022, __m128& v1023, __m128& v1024, __m128& v1025, float& t5001, float& t5002, __m128& v1014, unsigned int& v1006)
{
    if (v1005 < v1003) {
        v1015 = (__int64)(v1002 + (__int64)16);
        v1016 = (__int64)(v1003 - (__int64)1);
        do {
            v1017 = (__m128)(v1001);
            v1018 = _mm_mul_ps(v1017, *(__m128*)((char*)(v1015)));
            Help_1(v1019, v1018, v1020, v1021);
            v1022 = _mm_shuffle_ps(v1020, v1018, (int)0);
            v1023 = _mm_shuffle_ps(v1018, v1018, (int)170);
            v1024 = _mm_add_ps(v1021, v1022);
            v1025 = _mm_add_ps(v1024, v1023);
            t5001 = _mm_cvtss_f32(v1025);
            t5002 = _mm_cvtss_f32(v1014);
            if (_mm_ucomigt_ss(v1025, v1014)) {
                v1006 = (unsigned int)((unsigned int)(v1005));
                v1014 = (__m128)(v1025);
            }
            v1005 = (unsigned int)((unsigned int)(v1005) + (int)1);
            v1015 = (__int64)(v1015 + (__int64)16);
            v1016 = (__int64)(v1016 - (__int64)1);
        } while (v1016 != (__int64)0);
    }
}

__int64 hkcdGsk_Vector4Shape_getSupportingVertex(__int64 a0, __int64 a1, __int64 a2)
{
    __m128 v1001;
    __int64 v1002;
    __int64 v1003;
    __m128 v1004;
    __int64 v1005;
    unsigned int v1006;
    __m128 v1007;
    __m128 v1008;
    __m128 v1009;
    __m128 v1012;
    __m128 v1013;
    __m128 v1014;
    __int64 v1015;
    __int64 v1016;
    __m128 v1017;
    __m128 v1018;
    __m128 v1019;
    __m128 v1020;
    __m128 v1021;
    __m128 v1022;
    __m128 v1023;
    __m128 v1024;
    float t5002;
    __int64 v1026;
    __int64 v1027;
    __m128 v1025;
    {
      float t5001;
      __m128 v1028;
      v1004 = (__m128)(*(__m128*)((char*)((__int64)(a1))));
      v1001 = (__m128)(v1004);
      v1002 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
      v1003 = (__int64)(*(int*)((char*)((__int64)(a0)) + 8));
      v1005 = (unsigned int)((int)1);
      v1006 = (unsigned int)((unsigned int)0);
      v1007 = _mm_mul_ps(v1004, *(__m128*)((char*)(v1002)));
      v1008 = (__m128)(v1007);
      v1009 = (__m128)(v1007);
      __m128 v1010;
      v1010 = _mm_shuffle_ps(v1008, v1007, (int)85);
      __m128 v1011 = _mm_shuffle_ps(v1009, v1007, (int)0);
      v1012 = _mm_shuffle_ps(v1007, v1007, (int)170);
      v1013 = _mm_add_ps(v1010, v1011);
      v1014 = _mm_add_ps(v1013, v1012);
      Help_2(v1005, v1003, v1015, v1002, v1016, v1017, v1001, v1018, v1019, v1020, v1021, v1022, v1023, v1024, v1025, t5001, t5002, v1014, v1006);
      v1026 = (__int64)((int)(v1006));
      v1027 = (__int64)(v1026 + v1026);
      v1028 = (__m128)(*(__m128*)((char*)(v1002) + (v1027)*8));
      *(__m128*)((char*)((__int64)(a2))) = (__m128)(v1028);
    }
    return (__int64)(v1027);
}
}   // namespace ns_hkcdGsk_Vector4Shape_getSupportingVertex

// @f4 0x14151a980
namespace ns_hkcdGskBase_RayCastShapeInterface_getSupportingVertices {
// src: PC_PDB_2019 0x14151a980

class hkVector4f
{
public:
	__m128 m_quad;

	void setZero() { m_quad = _mm_setzero_ps(); }
};

class hkcdVertex : public hkVector4f
{
};

class hkTransformf
{
public:
	hkVector4f m_rotation[3];
	hkVector4f m_translation;
};

class hkcdGsk_Vector4Shape
{
public:
	void getSupportingVertex(const hkVector4f& direction, hkcdVertex& vertexOut) const;
};

class RayCastTarget
{
public:
	void hkcdGskBase_RayCastShapeInterface_getSupportingVertices(void const* shapeA, const hkVector4f& directionA, void const* shapeB,
	                   const hkTransformf& aTb, hkcdVertex* vertexAinAOut, hkcdVertex* vertexBinBOut,
	                   hkVector4f* vertexBinAout) const;
};

void RayCastTarget::hkcdGskBase_RayCastShapeInterface_getSupportingVertices(void const* shapeA, const hkVector4f& directionA, void const* shapeB,
                                  const hkTransformf& aTb, hkcdVertex* vertexAinAOut, hkcdVertex* vertexBinBOut,
                                  hkVector4f* vertexBinAout) const
{
	vertexBinBOut->setZero();
	vertexBinAout->setZero();
	static_cast<const hkcdGsk_Vector4Shape*>(shapeA)->getSupportingVertex(directionA, *vertexAinAOut);
}
}   // namespace ns_hkcdGskBase_RayCastShapeInterface_getSupportingVertices
