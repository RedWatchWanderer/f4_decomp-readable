// Functions of Havok/physics/physics/collide/shape/composite/compound/hknpCompoundShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include <xmmintrin.h>
#include <cstdint>

// @f4 0x14165c240
namespace ns_hkArray_reserveExactly_hknpCompoundShape {
struct HashSlot;
struct HashTable;

struct SourceStruct
{
    uint64_t unk00;
    uint32_t unk08;
    int field;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

uint32_t* hkArray_reserveExactly_hknpCompoundShape(SourceStruct* src, uint32_t* out, int value)
{
    if ((src->field & 0x3fffffff) < value)
        hkArrayUtil_reserve((HashSlot*)out, (void*)&hkContainerHeapAllocator_s_alloc, (HashTable*)src, value, 0x80);
    else
        *out = 0;
    return out;
}
}   // namespace ns_hkArray_reserveExactly_hknpCompoundShape

// @f4 0x14165c360
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpShapeInstance_setEmpty {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?setEmpty@hknpShapeInstance@@SAXAEAU1@I@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Collide/Shape/Composite/Compound/hknpCompoundShape.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
class hkRefCountedProperties;
struct hknpCollisionDispatchType;
class hknpShape;
struct hknpShapeInstance;
struct hknpShapeInstance
{
	static void setEmpty(hknpShapeInstance & shapeInstance, unsigned int next);
	hkTransformf m_transform;
	hkVector4f m_scale;
	hkRefPtr<hknpShape const > m_shape;
	unsigned short m_shapeTag;
	unsigned short m_destructionTag;
	unsigned char m_padding[30];
};
struct hknpCollisionDispatchType
{
	enum Enum {};
};
class hknpShape : public hkReferencedObject
{
public:
	enum FlagsEnum {};
	hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;
	unsigned char m_numShapeKeyBits;
	hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;
	float m_convexRadius;
	unsigned __int64 m_userData;
	hkRefCountedProperties* m_properties;
	unsigned char pad_0028[0x8];
};
extern "C" int hkString_memSet(void const * buf1, void const * buf2, int n);
extern __declspec(align(16)) const hkVector4f g_vectorfConstants_29_m128_f32_0;
extern __declspec(align(16)) const hkVector4f g_vectorfConstants_30_m128_f32_0;
extern __declspec(align(16)) const hkVector4f g_vectorfConstants_31_m128_f32_0;
extern __declspec(align(16)) const hkVector4f g_vectorfConstants_32_m128_f32_0;
extern __declspec(align(16)) const hkVector4f g_vectorfConstants_3_m128_f32_0;

void hknpShapeInstance::setEmpty(hknpShapeInstance& shapeInstance, unsigned int next)
{
    hknpShapeInstance* p = &shapeInstance;
    if (p)
    {
        _mm_storeu_ps((float*)p, g_vectorfConstants_29_m128_f32_0.m_quad);
        _mm_storeu_ps((float*)p + 4, g_vectorfConstants_30_m128_f32_0.m_quad);
        _mm_storeu_ps((float*)p + 8, g_vectorfConstants_31_m128_f32_0.m_quad);
        _mm_storeu_ps((float*)p + 12, g_vectorfConstants_32_m128_f32_0.m_quad);
        _mm_storeu_ps((float*)p + 16, g_vectorfConstants_3_m128_f32_0.m_quad);
        *(void**)&p->m_shape = 0;
        p->m_shapeTag = 0xffff;
        p->m_destructionTag = 0xffff;
        ((hkVector4f*)p)->m_quad.m128_u32[3] = 0x3f000040;
        hkString_memSet(p->m_padding, 0, 30);
    }
    p->m_padding[4] = 0xff;
    *(unsigned int*)p->m_padding = next;
}
}   // namespace ns_hknpShapeInstance_setEmpty
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
