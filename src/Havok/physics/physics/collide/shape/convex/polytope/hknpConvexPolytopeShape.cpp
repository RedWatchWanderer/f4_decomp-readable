// Functions of Havok/physics/physics/collide/shape/convex/polytope/hknpConvexPolytopeShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141655150
namespace ns_hkMath_quadReciprocal_hknpConvexPolytopeShape {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 hkMath_quadReciprocal_hknpConvexPolytopeShape(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace ns_hkMath_quadReciprocal_hknpConvexPolytopeShape

// @f4 0x141655170
namespace ns_hkMath_quadReciprocalSquareRoot_hknpConvexPolytopeShape {
struct Vector4
{
    __m128 value;
};

// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 hkMath_quadReciprocalSquareRoot_hknpConvexPolytopeShape(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}
}   // namespace ns_hkMath_quadReciprocalSquareRoot_hknpConvexPolytopeShape

// @f4 0x1416551a0
namespace ns_hkMath_quadAsin_hknpConvexPolytopeShape {
extern const __m128 hkMath_hkSse_signMask;
extern const __m128 hkMath_hkSse_piOver2;
extern const __m128 hkMath_hkSse_floatOne;
extern const __m128 hkMath_hkSse_floatHalf;
extern const __m128 linearLimit_hknpConvexPolytopeShape;
extern const __m128 coeff4_hknpConvexPolytopeShape;
extern const __m128 coeff3_hknpConvexPolytopeShape;
extern const __m128 coeff2_hknpConvexPolytopeShape;
extern const __m128 coeff1_hknpConvexPolytopeShape;
extern const __m128 coeff0_hknpConvexPolytopeShape;

namespace hkMath
{
// src: PC_PDB_2019 0x1416551a0
__m128 quadAsin(const __m128& xx)
{
    __m128 signMask = hkMath_hkSse_signMask;
    __m128 value = _mm_load_ps((const float*)&xx);
    __m128 absValue = _mm_andnot_ps(signMask, value);
    __m128 sign = _mm_and_ps(value, signMask);

    __m128 one = hkMath_hkSse_floatOne;
    __m128 x = _mm_min_ps(one, absValue);
    __m128 small = _mm_cmplt_ps(x, linearLimit_hknpConvexPolytopeShape);

    __m128 scale = hkMath_hkSse_floatHalf;
    __m128 t = _mm_mul_ps(_mm_sub_ps(one, x), scale);
    __m128 root = _mm_sqrt_ps(t);
    __m128 nearOne = _mm_cmplt_ps(scale, x);

    __m128 rootPart = _mm_or_ps(_mm_and_ps(root, nearOne), _mm_andnot_ps(nearOne, x));
    __m128 square = _mm_mul_ps(x, x);
    __m128 squarePart = _mm_or_ps(_mm_andnot_ps(nearOne, square), _mm_and_ps(nearOne, t));

    __m128 poly = coeff4_hknpConvexPolytopeShape;
    poly = _mm_mul_ps(poly, squarePart);
    poly = _mm_add_ps(poly, coeff3_hknpConvexPolytopeShape);
    poly = _mm_mul_ps(poly, squarePart);
    poly = _mm_add_ps(poly, coeff2_hknpConvexPolytopeShape);
    poly = _mm_mul_ps(poly, squarePart);
    poly = _mm_add_ps(poly, coeff1_hknpConvexPolytopeShape);
    poly = _mm_mul_ps(poly, squarePart);
    poly = _mm_add_ps(poly, coeff0_hknpConvexPolytopeShape);
    poly = _mm_mul_ps(poly, squarePart);
    poly = _mm_mul_ps(poly, rootPart);
    poly = _mm_add_ps(poly, rootPart);

    __m128 result = _mm_sub_ps(hkMath_hkSse_piOver2, _mm_add_ps(poly, poly));
    result = _mm_or_ps(_mm_and_ps(result, nearOne), _mm_andnot_ps(nearOne, poly));
    result = _mm_or_ps(_mm_andnot_ps(small, result), _mm_and_ps(small, x));
    return _mm_xor_ps(result, sign);
}
}
}   // namespace ns_hkMath_quadAsin_hknpConvexPolytopeShape

// @f4 0x1416552a0
namespace ns_hkMath_asin_hknpConvexPolytopeShape {
extern const __m128 hkMath_hkSse_signMask;
extern const __m128 hkMath_hkSse_piOver2;
extern const __m128 hkMath_hkSse_floatOne;
extern const __m128 hkMath_hkSse_floatHalf;
extern const __m128 linearLimit_hknpConvexPolytopeShape;
extern const __m128 coeff4_hknpConvexPolytopeShape;
extern const __m128 coeff3_hknpConvexPolytopeShape;
extern const __m128 coeff2_hknpConvexPolytopeShape;
extern const __m128 coeff1_hknpConvexPolytopeShape;
extern const __m128 coeff0_hknpConvexPolytopeShape;

namespace hkMath {

// src: PC_PDB_2019 0x1416552a0
float asin(float r) {
    __m128 vr = _mm_load_ss(&r);
    __m128 sign = _mm_and_ps(hkMath_hkSse_signMask, vr);
    __m128 absR = _mm_andnot_ps(hkMath_hkSse_signMask, vr);
    __m128 x = _mm_min_ps(hkMath_hkSse_floatOne, absR);
    __m128 oneMinusX = _mm_sub_ps(hkMath_hkSse_floatOne, x);
    __m128 linearMask = _mm_cmplt_ps(x, linearLimit_hknpConvexPolytopeShape);
    __m128 zHi = _mm_mul_ps(oneMinusX, hkMath_hkSse_floatHalf);
    __m128 sqrtZHi = _mm_sqrt_ps(zHi);
    __m128 hiMask = _mm_cmplt_ps(hkMath_hkSse_floatHalf, x);

    __m128 y = _mm_or_ps(_mm_and_ps(sqrtZHi, hiMask), _mm_andnot_ps(hiMask, x));
    __m128 zLo = _mm_mul_ps(x, x);
    __m128 z = _mm_or_ps(_mm_andnot_ps(hiMask, zLo), _mm_and_ps(hiMask, zHi));

    __m128 p = _mm_mul_ps(coeff4_hknpConvexPolytopeShape, z);
    p = _mm_add_ps(p, coeff3_hknpConvexPolytopeShape);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff2_hknpConvexPolytopeShape);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff1_hknpConvexPolytopeShape);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff0_hknpConvexPolytopeShape);
    p = _mm_mul_ps(p, z);
    p = _mm_mul_ps(p, y);
    p = _mm_add_ps(p, y);

    __m128 hiRes = _mm_sub_ps(hkMath_hkSse_piOver2, _mm_add_ps(p, p));
    __m128 res = _mm_or_ps(_mm_and_ps(hiRes, hiMask), _mm_andnot_ps(hiMask, p));
    res = _mm_or_ps(_mm_andnot_ps(linearMask, res), _mm_and_ps(linearMask, x));
    res = _mm_xor_ps(res, sign);
    return _mm_cvtss_f32(res);
}

} // namespace hkMath
}   // namespace ns_hkMath_asin_hknpConvexPolytopeShape

// @f4 0x1416553d0
namespace ns_hknpConvexPolytopeShape_ctor {
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hknpShape
{
public:
    virtual ~hknpShape();
    uint16_t m_memSizeAndFlags;     // 0x08
    int16_t m_referenceCount;       // 0x0a
    char pad0c[4];
    uint16_t m_flags;               // 0x10
    char pad12[0x40 - 0x12];
};

class hknpConvexShape : public hknpShape
{
public:
    hknpConvexShape(hkFinishLoadedObjectFlag flag) throw();
    virtual ~hknpConvexShape();
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    hknpConvexPolytopeShape(hkFinishLoadedObjectFlag flag) throw();
    virtual ~hknpConvexPolytopeShape();

    int m_planes;       // 0x40
    int m_faces;        // 0x44
    int m_indices;      // 0x48
};

// src: PC_PDB_2019 0x1416553d0
hknpConvexPolytopeShape::hknpConvexPolytopeShape(hkFinishLoadedObjectFlag flag) throw()
    : hknpConvexShape(flag)
{
    if (flag.m_finishing)
        m_flags |= 3;
}
}   // namespace ns_hknpConvexPolytopeShape_ctor

// @f4 0x141655410
namespace ns_hknpConvexPolytopeShape_calcSize {
struct Layout
{
    uint8_t unk00[0x30];
    uint16_t unk30;
    uint16_t unk32;
    uint8_t unk34[0xc];
    uint16_t unk40;
    uint16_t unk42;
    uint16_t unk44;
    uint16_t unk46;
    uint16_t unk48;
    uint16_t unk4a;
};

uint32_t hknpConvexPolytopeShape_calcSize(Layout* layout)
{
    int32_t a = ((int32_t)layout->unk30 + 3) * 16 + layout->unk32;
    int32_t b = ((int32_t)layout->unk40 + 4) * 16 + layout->unk42;
    int32_t c = layout->unk46 + ((int32_t)layout->unk44 + 0x11) * 4;
    int32_t d = (int32_t)layout->unk48 + 0x48 + layout->unk4a;

    int32_t result = 0x50;
    if (a > b) b = a;
    if (c > d) d = c;
    if (b > d) d = b;
    if (d > result) result = d;

    return (result + 0xf) & 0xfffffff0;
}
}   // namespace ns_hknpConvexPolytopeShape_calcSize

// @f4 0x141655490
namespace ns_hknpConvexPolytopeShape_getFaceVertices {
class hkcdVertex : public hkVector4f {};

template <class T>
struct hkRelArray
{
    hkUint16 m_size;
    hkUint16 m_offset;

    const T* begin() const
    {
        return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset);
    }
};

class hknpShape : public hkReferencedObject
{
protected:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUlong m_userData;
    class hkRefCountedProperties* m_properties;
    hkUint8 m_shapeState[8];
};

class hknpConvexShape : public hknpShape
{
protected:
    hkRelArray<hkcdVertex> m_vertices;
    hkUint8 m_convexState[12];
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    virtual int getFaceVertices(int faceIndex, hkVector4f& plane, hkcdVertex* const verticesOut) const;

private:
    struct Face
    {
        hkUint16 m_firstIndex;
        hkUint8 m_numIndices;
        hkUint8 m_minHalfAngle;
    };

    hkRelArray<hkVector4f> m_planes;
    hkRelArray<Face> m_faces;
    hkRelArray<hkUint8> m_indices;
};

extern const hkUint8 s_indexMask[];

// src: PC_PDB_2019 0x141655490
int hknpConvexPolytopeShape::getFaceVertices(int faceIndex, hkVector4f& plane,
                                            hkcdVertex* const __restrict verticesOut) const
{
    const hkcdVertex* vertices = m_vertices.begin();
    const Face& face = m_faces.begin()[faceIndex];
    const int count = face.m_numIndices;
    const hkUint8* masks = s_indexMask + (16 - count);
    const hkUint8* indices = m_indices.begin() + face.m_firstIndex;

    // The caller supplies separate output storage for the plane and vertices.
    hkVector4f* const __restrict planeOut = &plane;
    *planeOut = m_planes.begin()[faceIndex];

    // Padded lanes of the last batch repeat the first vertex.
    const hkcdVertex batch[4] = {
        vertices[indices[0]], vertices[indices[1]],
        vertices[indices[2 & masks[2]]], vertices[indices[3 & masks[3]]]
    };
    verticesOut[0] = batch[0];
    verticesOut[1] = batch[1];
    verticesOut[2] = batch[2];
    verticesOut[3] = batch[3];

    for (int i = 4; i < count; i += 4) {
        const hkcdVertex batch[4] = {
            vertices[indices[i]], vertices[indices[(i + 1) & masks[i + 1]]],
            vertices[indices[(i + 2) & masks[i + 2]]], vertices[indices[(i + 3) & masks[i + 3]]]
        };
        verticesOut[i] = batch[0];
        verticesOut[i + 1] = batch[1];
        verticesOut[i + 2] = batch[2];
        verticesOut[i + 3] = batch[3];
    }
    return count;
}
}   // namespace ns_hknpConvexPolytopeShape_getFaceVertices

// @f4 0x141655c40
namespace ns_hknpConvexPolytopeShape_calcMinAngleBetweenFaces {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern float real_3bc9d9b5;

struct FaceData
{
    uint8_t unknown000[0x10];
};

class PolytopeBase
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068(int faceIndex, FaceData* faceData, uint32_t* angle) const;
};

class hknpConvexPolytopeShape : public PolytopeBase
{
public:
    uint8_t unknown008[0x3c];
    uint16_t faceCount;

    float calcMinAngleBetweenFaces() const;
};

float hknpConvexPolytopeShape::calcMinAngleBetweenFaces() const
{
    int minAngle = 0xff;
    int faceTotal = faceCount;
    int faceIndex = 0;

    for (; faceIndex < faceTotal; ++faceIndex)
    {
        FaceData faceData;
        uint32_t angle;

        unknown068(faceIndex, &faceData, &angle);

        int angleValue = (int)angle;
        minAngle = (minAngle < angleValue) ? minAngle : angleValue;
    }

    return (float)(minAngle + minAngle) * real_3bc9d9b5;
}
}   // namespace ns_hknpConvexPolytopeShape_calcMinAngleBetweenFaces

// @f4 0x141655cd0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpConvexPolytopeShape_getSignedDistances {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?getSignedDistances@hknpConvexPolytopeShape@@UEBAXAEBUSdfQuery@hknpShape@@PEAUSdfContactPoint@3@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Collide/Shape/Convex/Polytope/hknpConvexPolytopeShape.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> class hkRelArray;
class hkRefCountedProperties;
class hkcdDistancePointConvex;
class hkcdVertex;
struct hknpCollisionDispatchType;
class hknpConvexPolytopeShape;
class hknpConvexShape;
class hknpShape;
template<class T0> class hkRelArray
{
public:
	const T0* begin() const { return reinterpret_cast<const T0*>(reinterpret_cast<const char*>(this) + m_offset); }
	int getSize() const { return m_size; }
	unsigned short m_size;
	unsigned short m_offset;
};
class hkcdVertex : public hkVector4f
{
public:
};
struct hknpCollisionDispatchType
{
	enum Enum {};
};
class hknpShape : public hkReferencedObject
{
public:
	struct SdfContactPoint;
	struct SdfQuery;
	enum FlagsEnum {};
	struct SdfQuery
	{
		const hkVector4f* m_sphereCenters;
		int m_numSpheres;
		float m_spheresRadius;
		float m_maxDistance;
		int m_levelOfDetail;
	};
	struct SdfContactPoint
	{
		hkVector4f m_position;
		hkVector4f m_normal;
		float m_distance;
		unsigned short m_vertexId;
		unsigned int m_queryShapeKey;
		unsigned int m_shapeKey;
		unsigned short m_shapeTag;
	};
	hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;
	unsigned char m_numShapeKeyBits;
	hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;
	float m_convexRadius;
	unsigned __int64 m_userData;
	hkRefCountedProperties* m_properties;
	unsigned char pad_0028[0x8];
};
class hknpConvexShape : public hknpShape
{
public:
	hkRelArray<hkcdVertex> m_vertices;
	unsigned char pad_0034[0xc];
};
class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
	struct Face;
	struct Face
	{
		unsigned short m_firstIndex;
		unsigned char m_numIndices;
		unsigned char m_minHalfAngle;
	};
	virtual void getSignedDistances(hknpShape::SdfQuery const & query, hknpShape::SdfContactPoint * contactsOut) const;
	hkRelArray<hkVector4f> m_planes;
	hkRelArray<hknpConvexPolytopeShape::Face> m_faces;
	hkRelArray<unsigned char> m_indices;
};
class hkcdDistancePointConvex
{
public:
private:
	friend void hknpConvexPolytopeShape::getSignedDistances(hknpShape::SdfQuery const & query, hknpShape::SdfContactPoint * contactsOut) const;
	static bool _hkcdPointConvex(hkVector4f const & point, hkVector4f const * __restrict planes, int numPlanes, hkSimdFloat32 const & maxDistanceSquared, int maxNumIterations, hkVector4f & pointOnSurface, hkVector4f & surfaceNormalOut, hkSimdFloat32 & signedDistanceOut, int & numIterationsOut);
public:
};

void hknpConvexPolytopeShape::getSignedDistances(hknpShape::SdfQuery const & query, hknpShape::SdfContactPoint * contactsOut) const
{
    for (int i = 0; i < query.m_numSpheres; i++)
    {
        const hkVector4f* planes = m_planes.begin();
        hknpShape::SdfContactPoint* __restrict cp = &contactsOut[i];
        hkVector4f pointOnSurface;
        hkSimdFloat32 distance;
        int numIterations;
        hkcdDistancePointConvex::_hkcdPointConvex(query.m_sphereCenters[i], planes, m_faces.getSize(), hkSimdFloat32::getConstant<HK_QUADREAL_MAX>(), 1, pointOnSurface, cp->m_normal, distance, numIterations);
        cp->m_vertexId = (unsigned short)i;
        hkSimdFloat32 radius; radius.setFromFloat(query.m_spheresRadius);
        hkSimdFloat32 convexRadius; convexRadius.setFromFloat(m_convexRadius);
        distance = distance - (convexRadius - radius);
        hkVector4f t;
        t.setMul(radius, cp->m_normal);
        cp->m_position.setAdd(t, pointOnSurface);
        cp->m_shapeKey = 0xffffffff;
        cp->m_shapeTag = 0xffff;
        distance.store<1>(&cp->m_distance);
    }
}
}   // namespace ns_hknpConvexPolytopeShape_getSignedDistances
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141655e00
namespace ns_hknpConvexPolytopeShape_checkConsistency {
class hknpConvexPolytopeShape
{
public:
    virtual void checkConsistency() const;
};

// src: PC_PDB_2019 0x141655e00
void hknpConvexPolytopeShape::checkConsistency() const
{
}
}   // namespace ns_hknpConvexPolytopeShape_checkConsistency

// @f4 0x141655e10
namespace ns_hknpConvexPolytopeShape_calcConvexPolytopeShapeSize {
static inline int align16(int value)
{
    return (value + 15) & ~15;
}

int hknpConvexPolytopeShape_calcConvexPolytopeShapeSize(int first, int second, int third, int fourth)
{
    return align16(
          align16(((second + 3) >> 2) * 64)
        + align16((first >> 2) * 64)
        + align16(second * 4)
        + align16(third)
        + align16(fourth));
}
}   // namespace ns_hknpConvexPolytopeShape_calcConvexPolytopeShapeSize
