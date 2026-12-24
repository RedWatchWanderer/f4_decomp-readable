// Functions of Havok/behavior/behavior/generator/script/lua/hkbLuaBase in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "havok_base.h"
#include <emmintrin.h>

// @f4 0x1419fd020
namespace ns_hkbLuaBase_hkVector4_horizontalAdd3 {
extern char string_1660[];

void hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char(void*, int, const char*);
void* hkbLuaBase_hkVector4_check(void*, int);
void hkbLuaBase_hkReal_push(void*, float);

int hkbLuaBase_hkVector4_horizontalAdd3(void* L)
{
    hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char(L, 1, string_1660);
    __m128 v = *(__m128*)hkbLuaBase_hkVector4_check(L, 1);
    __m128 x1 = v;
    __m128 x0 = v;
    x1 = _mm_shuffle_ps(x1, v, 0x55);
    x0 = _mm_shuffle_ps(x0, v, 0x00);
    v = _mm_shuffle_ps(v, v, 0xaa);
    x1 = _mm_add_ps(x1, x0);
    x1 = _mm_add_ps(x1, v);
    x1 = x1;
    hkbLuaBase_hkReal_push(L, _mm_cvtss_f32(x1));
    return 1;
}
}   // namespace ns_hkbLuaBase_hkVector4_horizontalAdd3

// @f4 0x1419fd080
namespace ns_hkbLuaBase_hkVector4_horizontalAdd4 {
namespace hkbInternal {
struct lua_State;
}

void hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char(hkbInternal::lua_State*, int, const char*);
hkVector4f* hkbLuaBase_hkVector4_check(hkbInternal::lua_State*, int);
void hkbLuaBase_hkReal_push(hkbInternal::lua_State*, float);

class hkbLuaBase_9fd080
{
public:
    static int hkVector4_horizontalAdd4(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fd080
int hkbLuaBase_9fd080::hkVector4_horizontalAdd4(hkbInternal::lua_State* L)
{
    hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char(L, 1, "hkVector4:horizontalAdd4");
    const hkVector4f* vec = hkbLuaBase_hkVector4_check(L, 1);
    __m128 value = vec->m_quad;
    __m128 swapped = _mm_shuffle_ps(value, value, 0x4e);
    swapped = _mm_add_ps(swapped, value);
    __m128 paired = _mm_shuffle_ps(swapped, swapped, 0xb1);
    swapped = _mm_add_ps(swapped, paired);
    hkbLuaBase_hkReal_push(L, _mm_cvtss_f32(swapped));
    return 1;
}
}   // namespace ns_hkbLuaBase_hkVector4_horizontalAdd4

// @f4 0x1419fd0e0
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkbLuaBase_hkVector4_length3 {
// This unit has its own copy of the reciprocal square root constants.
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatHalf
#undef hkSse_floatThree

namespace hkbInternal
{
    struct lua_State;
}

void hkbLuaBase_hkReal_push(hkbInternal::lua_State* state, float value);

class hkbLuaBase
{
    static void checkNumArgs(hkbInternal::lua_State* state, int count, const char* function);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* state, int index);
    static int hkVector4_length3(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fd0e0
int hkbLuaBase::hkVector4_length3(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 1, "hkVector4:length3");
    const hkVector4f& vector = hkVector4_check(L, 1);
    const hkSimdFloat32 length = vector.length<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
    hkbLuaBase_hkReal_push(L, length.getReal());
    return 1;
}


}   // namespace ns_hkbLuaBase_hkVector4_length3
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1419fd180
namespace ns_hkbLuaBase_hkVector4_lengthSquared3 {
// src: PC_PDB_2019 0x1419fd180

namespace hkbInternal {
struct lua_State;
}

struct hkVector4f {
    __m128 m_quad;
};

extern void hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char(hkbInternal::lua_State* L, int32_t numArgs, const char* funcName);
extern hkVector4f& hkbLuaBase_hkVector4_check(hkbInternal::lua_State* L, int32_t index);
extern void hkbLuaBase_hkReal_push(hkbInternal::lua_State* L, float value);

class hkbLuaBase {
public:
    static int hkVector4_lengthSquared3(hkbInternal::lua_State* L);
};

int hkbLuaBase::hkVector4_lengthSquared3(hkbInternal::lua_State* L) {
    hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char(L, 1, "hkVector4:lengthSquared3");
    hkVector4f& v = hkbLuaBase_hkVector4_check(L, 1);
    __m128 sq = _mm_mul_ps(v.m_quad, v.m_quad);
    __m128 y = _mm_shuffle_ps(sq, sq, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 x = _mm_shuffle_ps(sq, sq, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 z = _mm_shuffle_ps(sq, sq, _MM_SHUFFLE(2, 2, 2, 2));
    __m128 dot = _mm_add_ps(_mm_add_ps(y, x), z);
    hkbLuaBase_hkReal_push(L, _mm_cvtss_f32(dot));
    return 1;
}
}   // namespace ns_hkbLuaBase_hkVector4_lengthSquared3

// @f4 0x1419fd1f0
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkbLuaBase_hkVector4_lengthInverse3 {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatThree
#undef hkSse_floatHalf

namespace hkbInternal
{
struct lua_State;
}

void hkbLuaBase_hkReal_push(hkbInternal::lua_State* L, float value);

class hkbLuaBase
{
    static void checkNumArgs(hkbInternal::lua_State* L, int count, const char* name);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
    static int hkVector4_lengthInverse3(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fd1f0
int hkbLuaBase::hkVector4_lengthInverse3(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 1, "hkVector4:lengthInverse3");
    const hkVector4f& vector = hkVector4_check(L, 1);
    hkbLuaBase_hkReal_push(L, vector.lengthInverse<3>().getReal());
    return 1;
}
}   // namespace ns_hkbLuaBase_hkVector4_lengthInverse3
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1419fd280
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkbLuaBase_hkVector4_length4 {
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatThree hkMath_hkSse_floatThree

namespace hkbInternal
{
struct lua_State;
}

void hkbLuaBase_hkReal_push(hkbInternal::lua_State* state, float value);

class hkbLuaBase
{
    static void checkNumArgs(hkbInternal::lua_State* state, int expected, const char* name);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* state, int index);
    static int hkVector4_length4(hkbInternal::lua_State* state);
};

// src: PC_PDB_2019 0x1419fd280
int hkbLuaBase::hkVector4_length4(hkbInternal::lua_State* state)
{
    checkNumArgs(state, 1, "hkVector4:length4");
    const hkVector4f& vector = hkVector4_check(state, 1);
    hkbLuaBase_hkReal_push(state, vector.length<4>().getReal());
    return 1;
}
}   // namespace ns_hkbLuaBase_hkVector4_length4
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1419fd310
namespace ns_hkbLuaBase_hkVector4_lengthSquared4 {
namespace hkbInternal
{
struct lua_State;
}

void hkbLuaBase_hkReal_push(hkbInternal::lua_State* L, hkReal value);

class hkbLuaBase
{
private:
    static void checkNumArgs(hkbInternal::lua_State* L, int numArgs, const char* funcName);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
    static int hkVector4_lengthSquared4(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fd310
int hkbLuaBase::hkVector4_lengthSquared4(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 1, "hkVector4:lengthSquared4");
    const hkVector4f& v = hkVector4_check(L, 1);
    hkbLuaBase_hkReal_push(L, v.lengthSquared<4>().getReal());
    return 1;
}
}   // namespace ns_hkbLuaBase_hkVector4_lengthSquared4

// @f4 0x1419fd370
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkbLuaBase_hkVector4_lengthInverse4 {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatThree
#undef hkSse_floatHalf

namespace hkbInternal
{
struct lua_State;
}

void hkbLuaBase_hkReal_push(hkbInternal::lua_State* L, float value);

class hkbLuaBase
{
    static void checkNumArgs(hkbInternal::lua_State* L, int count, const char* name);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
    static int hkVector4_lengthInverse4(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fd370
int hkbLuaBase::hkVector4_lengthInverse4(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 1, "hkVector4:lengthInverse4");
    const hkVector4f& vector = hkVector4_check(L, 1);
    hkbLuaBase_hkReal_push(L, vector.lengthInverse<4>().getReal());
    return 1;
}
}   // namespace ns_hkbLuaBase_hkVector4_lengthInverse4
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1419fd400
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkbLuaBase_hkVector4_normalize3 {
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatThree hkMath_hkSse_floatThree

namespace hkbInternal
{
struct lua_State;
}

class hkbLuaBase
{
    static void checkNumArgs(hkbInternal::lua_State* state, int expected, const char* name);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* state, int index);
    static int hkVector4_normalize3(hkbInternal::lua_State* state);
};

// src: PC_PDB_2019 0x1419fd400
int hkbLuaBase::hkVector4_normalize3(hkbInternal::lua_State* state)
{
    checkNumArgs(state, 1, "hkVector4:normalize3");
    hkVector4_check(state, 1).normalize<3>();
    return 0;
}
}   // namespace ns_hkbLuaBase_hkVector4_normalize3
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1419fd490
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkbLuaBase_hkVector4_normalizeWithLength3 {
// The Havok SSE constants this unit reads live in the executable's read-only data. The linker names of those copies
// are not recorded, so they are referred to by address here, as the rest of the unit's external data is.
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf


namespace hkbInternal
{
struct lua_State;
}

class hkbLuaBase
{
public:
    static int hkVector4_normalizeWithLength3(hkbInternal::lua_State* L);
};

void hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char(hkbInternal::lua_State* L, int count, const char* name);
hkVector4f& hkbLuaBase_hkVector4_check(hkbInternal::lua_State* L, int index);
void hkbLuaBase_hkReal_push(hkbInternal::lua_State* L, float length);

extern const char string_1661[];

// src: PC_PDB_2019 0x1419fd490
int hkbLuaBase::hkVector4_normalizeWithLength3(hkbInternal::lua_State* L)
{
    hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char(L, 1, string_1661);
    hkVector4f& vec = hkbLuaBase_hkVector4_check(L, 1);
    hkSimdFloat32 len = vec.normalizeWithLength3();
    hkbLuaBase_hkReal_push(L, len);
    return 1;
}
}   // namespace ns_hkbLuaBase_hkVector4_normalizeWithLength3
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1419fd530
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkbLuaBase_hkVector4_normalize4 {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatThree
#undef hkSse_floatHalf

namespace hkbInternal
{
struct lua_State;
}

class hkbLuaBase
{
    static void checkNumArgs(hkbInternal::lua_State* L, int count, const char* name);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
    static int hkVector4_normalize4(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fd530
int hkbLuaBase::hkVector4_normalize4(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 1, "hkVector4:normalize4");
    hkVector4_check(L, 1).normalize<4>();
    return 0;
}
}   // namespace ns_hkbLuaBase_hkVector4_normalize4
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1419fd5c0
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkbLuaBase_hkVector4_normalizeWithLength4 {
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatThree hkMath_hkSse_floatThree

namespace hkbInternal
{
struct lua_State;
}

void hkbLuaBase_hkReal_push(hkbInternal::lua_State* state, float value);

class hkbLuaBase
{
    static void checkNumArgs(hkbInternal::lua_State* state, int expected, const char* name);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* state, int index);
    static int hkVector4_normalizeWithLength4(hkbInternal::lua_State* state);
};

// src: PC_PDB_2019 0x1419fd5c0
int hkbLuaBase::hkVector4_normalizeWithLength4(hkbInternal::lua_State* state)
{
    checkNumArgs(state, 1, "hkVector4:normalizeWithLength4");
    hkVector4f& vector = hkVector4_check(state, 1);
    const hkSimdFloat32 length = vector.normalizeWithLength<4>();
    hkbLuaBase_hkReal_push(state, length.getReal());
    return 1;
}
}   // namespace ns_hkbLuaBase_hkVector4_normalizeWithLength4
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1419fd660
namespace ns_hkbLuaBase_hkVector4_fastNormalize3 {
namespace hkbInternal {
    struct lua_State;
}

class hkVector4f
{
public:
    __m128 m_quad;

    __forceinline void fastNormalize3()
    {
        __m128 p = _mm_mul_ps(m_quad, m_quad);
        __m128 y = _mm_shuffle_ps(p, p, 0x55);
        __m128 x = _mm_shuffle_ps(p, p, 0x00);
        __m128 z = _mm_shuffle_ps(p, p, 0xaa);
        __m128 s = _mm_add_ps(_mm_add_ps(y, x), z);

        __m128 mask = _mm_cmple_ps(s, _mm_setzero_ps());
        __m128& s_ref = s;
        s_ref = _mm_rsqrt_ps(s_ref);
        m_quad = _mm_mul_ps(_mm_andnot_ps(mask, s), m_quad);
    }
};

class hkbLuaBase
{
private:
    static void checkNumArgs(hkbInternal::lua_State* L, int numArgs, char const* name);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
    static int hkVector4_fastNormalize3(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fd660
int hkbLuaBase::hkVector4_fastNormalize3(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 1, "hkVector4:fastNormalize3");
    hkVector4f& v = hkVector4_check(L, 1);
    v.fastNormalize3();
    return 0;
}
}   // namespace ns_hkbLuaBase_hkVector4_fastNormalize3

// @f4 0x1419fd6d0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkbLuaBase_hkVector4_fastNormalizeWithLength3 {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkbInternal {
struct lua_State;
}

void hkbLuaBase_hkReal_push(hkbInternal::lua_State* L, float value);

class hkbLuaBase {
    static void checkNumArgs(hkbInternal::lua_State* L, int count, const char* name);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
    static int hkVector4_fastNormalizeWithLength3(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fd6d0
int hkbLuaBase::hkVector4_fastNormalizeWithLength3(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 1, "hkVector4:fastNormalizeWithLength3");
    hkVector4f& vector = hkVector4_check(L, 1);
    const hkSimdFloat32 length = vector.fastNormalizeWithLength3();
    hkbLuaBase_hkReal_push(L, length.getReal());
    return 1;
}
}   // namespace ns_hkbLuaBase_hkVector4_fastNormalizeWithLength3
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419fd750
namespace ns_hkbLuaBase_hkVector4_fastNormalize3NonZero {
void* hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char(void*, int, const char*);
void* hkbLuaBase_hkVector4_check(void*, int);

int hkbLuaBase_hkVector4_fastNormalize3NonZero(void* object)
{
    hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char(object, 1, "hkVector4:fastNormalize3NonZero");
    float* data = reinterpret_cast<float*>(hkbLuaBase_hkVector4_check(object, 1));

    __m128 regs[4];
    regs[3] = _mm_load_ps(data);
    regs[2] = _mm_mul_ps(regs[3], regs[3]);
    regs[1] = _mm_shuffle_ps(regs[2], regs[2], _MM_SHUFFLE(1, 1, 1, 1));
    regs[0] = _mm_shuffle_ps(regs[2], regs[2], _MM_SHUFFLE(0, 0, 0, 0));
    regs[2] = _mm_shuffle_ps(regs[2], regs[2], _MM_SHUFFLE(2, 2, 2, 2));
    regs[1] = _mm_add_ps(regs[1], regs[0]);
    regs[1] = _mm_add_ps(regs[1], regs[2]);
    regs[0] = _mm_rsqrt_ps(regs[1]);
    regs[3] = _mm_mul_ps(regs[3], regs[0]);
    _mm_store_ps(data, regs[3]);

    return 0;
}
}   // namespace ns_hkbLuaBase_hkVector4_fastNormalize3NonZero

// @f4 0x1419fd7b0
namespace ns_hkbLuaBase_hkVector4_setXYZW {
namespace hkbInternal
{
	struct lua_State;
}

// Stand-in for the 16-byte SIMD vector used by hkVector4f.
class hkVector4f
{
public:
	union
	{
		__m128 m_quad;
		struct
		{
			float x;
			float y;
			float z;
			float w;
		};
	};
};

class hkbLuaBase
{
private:
	static void checkNumArgs(hkbInternal::lua_State* L, int count, const char* signature);
	static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
	static int hkVector4_setXYZW(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fd7b0
int hkbLuaBase::hkVector4_setXYZW(hkbInternal::lua_State* L)
{
	checkNumArgs(L, 3, "hkVector4:setXYZW");
	const hkVector4f& w = hkVector4_check(L, 3);
	const hkVector4f& xyz = hkVector4_check(L, 2);
	hkVector4f& result = hkVector4_check(L, 1);
	result.m_quad = _mm_shuffle_ps(xyz.m_quad, _mm_unpackhi_ps(xyz.m_quad, w.m_quad), 0xC4);
	return 0;
}
}   // namespace ns_hkbLuaBase_hkVector4_setXYZW

// @f4 0x1419fd830
namespace ns_hkbLuaBase_hkVector4_setW {
struct Object {
    __m128 values;
};

extern char string_1662[];
void* hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char(void*, int, const char*);
void* hkbLuaBase_hkVector4_check(void*, int);

int hkbLuaBase_hkVector4_setW(void* context)
{
    hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char(context, 2, string_1662);
    Object* wSource = reinterpret_cast<Object*>(hkbLuaBase_hkVector4_check(context, 2));
    Object* target = reinterpret_cast<Object*>(hkbLuaBase_hkVector4_check(context, 1));

    __m128 targetVec = target->values;
    __m128 combined = _mm_unpackhi_ps(targetVec, wSource->values);
    target->values = _mm_shuffle_ps(targetVec, combined, 0xc4);

    return 0;
}
}   // namespace ns_hkbLuaBase_hkVector4_setW

// @f4 0x1419fd890
namespace ns_hkbLuaBase_hkVector4_setXYZ {
void* hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char(void*,int,const char*);
void* hkbLuaBase_hkVector4_check(void* self, int index);

int hkbLuaBase_hkVector4_setXYZ(void* self)
{
    hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char(self, 2, "hkVector4:setXYZ");

    void* a = hkbLuaBase_hkVector4_check(self, 2);
    void* b = hkbLuaBase_hkVector4_check(self, 1);

    __m128 va = *(__m128*)a;
    __m128 vb = *(__m128*)b;

    __m128 hi = _mm_unpackhi_ps(va, vb);
    __m128 result = _mm_shuffle_ps(va, hi, 0xC4);
    *(__m128*)b = result;

    return 0;
}
}   // namespace ns_hkbLuaBase_hkVector4_setXYZ

// @f4 0x1419fd8f0
namespace ns_hkbLuaBase_hkVector4_setXYZ0 {
namespace hkbInternal { struct lua_State; }

class __declspec(align(16)) hkVector4f
{
public:
    __m128 m_quad;
    void setXYZ_0(const hkVector4f& v)
    {
        m_quad = _mm_castsi128_ps(_mm_srli_si128(_mm_slli_si128(_mm_castps_si128(v.m_quad), 4), 4));
    }
};

class hkbLuaBase
{
public:
    static int hkVector4_setXYZ0(hkbInternal::lua_State* L);
private:
    static void checkNumArgs(hkbInternal::lua_State* L, int n, const char* name);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
};

// src: PC_PDB_2019 0x1419fd8f0
int hkbLuaBase::hkVector4_setXYZ0(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 2, "hkVector4:setXYZ0");
    const hkVector4f& v = hkVector4_check(L, 2);
    hkVector4f& self = hkVector4_check(L, 1);
    self.setXYZ_0(v);
    return 0;
}
}   // namespace ns_hkbLuaBase_hkVector4_setXYZ0

// @f4 0x1419fd950
namespace ns_hkbLuaBase_hkVector4_setReciprocal4 {
class hkbLuaBase;
namespace hkbInternal {
struct lua_State;
}
class hkbLuaBase {
private:
    static void checkNumArgs(hkbInternal::lua_State *, int, char const *);
    static int hkVector4_setReciprocal4(hkbInternal::lua_State * L);
};

extern __m128 hkMath_hkSse_floatTwo;

uint8_t * hkbLuaBase_hkVector4_check(uint8_t *, int);

// src: PC_PDB_2019 0x1419fd950
int hkbLuaBase::hkVector4_setReciprocal4(hkbInternal::lua_State * L)
{
    uint8_t * a1 = (uint8_t *)L;
    uint8_t *v1;
    uint8_t *v2;
    __m128 v3;
    __m128 v4;

    hkbLuaBase::checkNumArgs((hkbInternal::lua_State *)(a1), 2, (char const *)("hkVector4:setReciprocal4"));
    v1 = hkbLuaBase_hkVector4_check(a1,2);
    v2 = hkbLuaBase_hkVector4_check(a1,1);
    v4 = _mm_rcp_ps(*(__m128 *)v1);
    v3 = _mm_mul_ps(*(__m128 *)v1, v4);
    v3 = _mm_sub_ps(hkMath_hkSse_floatTwo, v3);
    v3 = _mm_mul_ps(v3, v4);
    *(__m128 *)v2 = v3;
    return 0;
}
}   // namespace ns_hkbLuaBase_hkVector4_setReciprocal4

// @f4 0x1419fd9c0
namespace ns_hkbLuaBase_hkVector4_setReciprocal3 {
namespace hkbInternal { struct lua_State; }
extern const __m128 hkMath_hkSse_floatTwo;   // hkQuadReal 2
extern const __m128 g_vectorfConstants_3_m128_f32_0;   // g_vectorfConstants[HK_QUADREAL_1]
class hkVector4f {
public:
    void setReciprocal(const hkVector4f& a) {
        const __m128 r = _mm_rcp_ps(a.m_quad);
        m_quad = _mm_mul_ps(_mm_sub_ps(hkMath_hkSse_floatTwo, _mm_mul_ps(a.m_quad, r)), r);
    }
    void setW(const __m128 w) { m_quad = _mm_shuffle_ps(m_quad, _mm_unpackhi_ps(m_quad, w), _MM_SHUFFLE(3, 0, 1, 0)); }
    __m128 m_quad;
};
class hkbLuaBase {
    static void checkNumArgs(hkbInternal::lua_State* L, int n, const char* name);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int i);
    static int hkVector4_setReciprocal3(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fd9c0
int hkbLuaBase::hkVector4_setReciprocal3(hkbInternal::lua_State* L) {
    checkNumArgs(L, 2, "hkVector4:setReciprocal3");
    hkVector4f& v = hkVector4_check(L, 2);
    hkVector4f& self = hkVector4_check(L, 1);
    self.setReciprocal(v);
    self.setW(g_vectorfConstants_3_m128_f32_0);
    return 0;
}
}   // namespace ns_hkbLuaBase_hkVector4_setReciprocal3

// @f4 0x1419fda40
namespace ns_hkbLuaBase_hkVector4_setSqrtInverse4 {
extern const __m128 hkMath_hkSse_floatThree;
extern const __m128 hkMath_hkSse_floatHalf;

namespace hkbInternal {
    struct lua_State;
}

class hkVector4f
{
public:
    __m128 m_quad;

    __forceinline void setSqrtInverse4(const hkVector4f& vec)
    {
        const __m128 approx = _mm_rsqrt_ps(vec.m_quad);
        const __m128 refined = _mm_mul_ps(
            _mm_sub_ps(hkMath_hkSse_floatThree, _mm_mul_ps(_mm_mul_ps(vec.m_quad, approx), approx)),
            _mm_mul_ps(hkMath_hkSse_floatHalf, approx));
        m_quad = refined;
    }
};

class hkbLuaBase
{
private:
    static void checkNumArgs(hkbInternal::lua_State* L, int numArgs, char const* name);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
    static int hkVector4_setSqrtInverse4(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fda40
int hkbLuaBase::hkVector4_setSqrtInverse4(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 2, "hkVector4:setSqrtInverse4");
    hkVector4f& v2 = hkVector4_check(L, 2);
    hkVector4f& v1 = hkVector4_check(L, 1);
    v1.setSqrtInverse4(v2);
    return 0;
}
}   // namespace ns_hkbLuaBase_hkVector4_setSqrtInverse4

// @f4 0x1419fdac0
namespace ns_hkbLuaBase_hkVector4_isOk3 {
struct Vector4 {
    float x;
    float y;
    float z;
    float w;
};

extern const char string_1663[];
void* hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char(void*, int, const char*);
void* hkbLuaBase_hkVector4_check(void*, int);
void hkbLuaBase_bool_push(void* self, bool ok);

int hkbLuaBase_hkVector4_isOk3(void* self)
{
    hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char(self, 1, string_1663);

    Vector4* v = reinterpret_cast<Vector4*>(hkbLuaBase_hkVector4_check(self, 1));

    __m128 vec = _mm_load_ps(&v->x);
    __m128 cmp = _mm_cmpord_ps(vec, vec);
    int mask = _mm_movemask_ps(cmp) & 7;
    bool ok = (mask == 7);

    hkbLuaBase_bool_push(self, ok);

    return 1;
}
}   // namespace ns_hkbLuaBase_hkVector4_isOk3

// @f4 0x1419fdb20
namespace ns_hkbLuaBase_hkVector4_isOk4 {
extern char string_1664[];

struct Vector4 {
    float x;
    float y;
    float z;
    float w;
};

struct Object;

extern "C" void hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char(Object* self, int a2, const char* name);
extern "C" Vector4* hkbLuaBase_hkVector4_check(Object* self, int a2);
extern "C" void hkbLuaBase_bool_push(Object* self, bool ok);

int hkbLuaBase_hkVector4_isOk4(Object* self)
{
    Object* saved = self;
    hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char(self, 1, string_1664);
    Vector4* value = hkbLuaBase_hkVector4_check(self, 1);
    __m128 v = _mm_load_ps(reinterpret_cast<const float*>(value));
    int mask = _mm_movemask_ps(_mm_cmpord_ps(v, v));
    bool ok = (mask == 0xf);
    hkbLuaBase_bool_push(saved, ok);
    return 1;
}
}   // namespace ns_hkbLuaBase_hkVector4_isOk4

// @f4 0x1419fdb70
namespace ns_hkbLuaBase_hkVector4_isNormalized3 {
namespace hkbInternal
{
struct lua_State;
}

float hkbLuaBase_hkReal_check(hkbInternal::lua_State* L, int index);

class hkbLuaBase
{
    static void checkNumArgs(hkbInternal::lua_State* L, int count, const char* name);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
    static void bool_push(hkbInternal::lua_State* L, bool value);
    static int hkVector4_isNormalized3(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fdb70
int hkbLuaBase::hkVector4_isNormalized3(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 2, "hkVector4:isNormalized3");
    const float epsilon = hkbLuaBase_hkReal_check(L, 2);
    const hkVector4f& vector = hkVector4_check(L, 1);
    const hkBool normalized = vector.isNormalized<3>(epsilon);
    bool_push(L, normalized);
    return 1;
}
}   // namespace ns_hkbLuaBase_hkVector4_isNormalized3

// @f4 0x1419fdc30
namespace ns_hkbLuaBase_hkVector4_isNormalized4 {
namespace hkbInternal
{
struct lua_State;
}

float hkbLuaBase_hkReal_check(hkbInternal::lua_State* L, int index);

class hkbLuaBase
{
    static void checkNumArgs(hkbInternal::lua_State* L, int count, const char* name);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
    static void bool_push(hkbInternal::lua_State* L, bool value);
    static int hkVector4_isNormalized4(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fdc30
int hkbLuaBase::hkVector4_isNormalized4(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 2, "hkVector4:isNormalized4");
    const float epsilon = hkbLuaBase_hkReal_check(L, 2);
    const hkVector4f& vector = hkVector4_check(L, 1);
    const hkBool normalized = vector.isNormalized<4>(epsilon);
    bool_push(L, normalized);
    return 1;
}
}   // namespace ns_hkbLuaBase_hkVector4_isNormalized4

// @f4 0x1419fdcf0
namespace ns_hkbLuaBase_hkVector4_getMajorAxis3 {
namespace hkbInternal
{
    struct lua_State;
}

class hkVector4f
{
public:
    __m128 m_quad;
};

class hkbLuaBase
{
private:
    static void checkNumArgs(hkbInternal::lua_State* L, int count, const char* signature);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
    static void int_push(hkbInternal::lua_State* L, int value);
    static int hkVector4_getMajorAxis3(hkbInternal::lua_State* L);
};

extern const char string_1665[];
extern const __m128 hkVector4fComparison_maskToComparison_28_hkbLuaBase;
extern const unsigned char hkVector4Comparison_maskToLastIndex_2[];

// src: PC_PDB_2019 0x1419fdcf0
int hkbLuaBase::hkVector4_getMajorAxis3(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 1, string_1665);
    __m128i raw = _mm_load_si128(reinterpret_cast<const __m128i*>(&hkVector4_check(L, 1)));
    __m128 absValues = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(raw, 1), 1));
    __m128 axes[3] = {
        _mm_shuffle_ps(absValues, absValues, 0x55),
        _mm_shuffle_ps(absValues, absValues, 0x00),
        _mm_shuffle_ps(absValues, absValues, 0xaa)
    };
    __m128 largest = _mm_max_ps(axes[0], axes[1]);
    largest = _mm_max_ps(axes[2], largest);
    __m128 major = _mm_and_ps(_mm_cmple_ps(largest, absValues), hkVector4fComparison_maskToComparison_28_hkbLuaBase);
    int index = _mm_movemask_ps(major);
    int_push(L, hkVector4Comparison_maskToLastIndex_2[index]);
    return 1;
}
}   // namespace ns_hkbLuaBase_hkVector4_getMajorAxis3

// @f4 0x1419fdd80
namespace ns_hkbLuaBase_hkVector4_push {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x58];
    Object2* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual Object4* vf1(int);
};

struct Object3
{
    __m128 m0; // +0x0
};

struct Object4
{
    __m128 m0; // +0x0
};

struct Object5
{
    void* m0; // +0x0
};


extern int hkMemoryRouter_s_memoryRouter;
Object5* hkbInternal_lua_newuserdata(void*, int);
void* hkbInternal_luaL_getmetatable(void*, const char*);
void* hkbInternal_lua_setmetatable(void*, unsigned int);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

void* hkbLuaBase_hkVector4_push(void* L, Object3* vv)
{
    Object5* result = (Object5*)(hkbInternal_lua_newuserdata(L, 8));
    Object* result2 = (Object*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Object4* result3 = (Object4*)result2->m58->vf1(0x10);
    if (result3 != 0)
    {
        result3->m0 = vv->m0;
    }
    result->m0 = result3;
    hkbInternal_luaL_getmetatable(L, "Havok.hkVector4");
    hkbInternal_lua_setmetatable(L, 0xfffffffe);
    return result->m0;
}
}   // namespace ns_hkbLuaBase_hkVector4_push

// @f4 0x1419fde10
namespace ns_hkbLuaBase_hkVector4_new {
// src: PC_PDB_2019 0x1419fde10

namespace hkbInternal
{
    struct lua_State;
    int lua_gettop(lua_State* L);
    float luaL_checknumber(lua_State* L, int idx);
    int luaL_error(lua_State* L, const char* fmt, ...);
}

class hkbLuaBase
{
    static int hkVector4_new(hkbInternal::lua_State* L);
    static hkVector4f& hkVector4_push(hkbInternal::lua_State* L, hkVector4f const& value);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int idx);
};

extern hkVector4f g_vectorfConstants_2_m128_f32_0;

int hkbLuaBase::hkVector4_new(hkbInternal::lua_State* L)
{
    switch (hkbInternal::lua_gettop(L))
    {
    case 0:
        hkVector4_push(L, g_vectorfConstants_2_m128_f32_0);
        return 1;
    case 1:
        hkVector4_push(L, hkVector4_check(L, 1));
        return 1;
    case 3:
        {
            float a = hkbInternal::luaL_checknumber(L, 1);
            float b = hkbInternal::luaL_checknumber(L, 2);
            float c = hkbInternal::luaL_checknumber(L, 3);
            hkVector4f value(a, b, c);
            hkVector4_push(L, value);
            return 1;
        }
    case 4:
        {
            float a = hkbInternal::luaL_checknumber(L, 1);
            float b = hkbInternal::luaL_checknumber(L, 2);
            float c = hkbInternal::luaL_checknumber(L, 3);
            float d = hkbInternal::luaL_checknumber(L, 4);
            hkVector4f value(a, b, c, d);
            hkVector4_push(L, value);
            return 1;
        }
    default:
        hkbInternal::luaL_error(L, "Error: %s expected %s arguments, found %d.",
                                "hkVector4.new", "0, 1, 2 or 4", hkbInternal::lua_gettop(L));
        return 1;
    }
}
}   // namespace ns_hkbLuaBase_hkVector4_new

// @f4 0x1419fdf90
namespace ns_hkbLuaBase_hkVector4_check {
struct FloatQuad
{
    __m128 data;
};

extern uint32_t S1_hkbLuaBase;
extern uint8_t unreachableCode;

bool hkbLuaBase_hkVector4_isType(void* object, uint32_t type);
void** hkbInternal_lua_touserdata(void* object, uint32_t type);
uint32_t hkbInternal_lua_isnumber(void* object, uint32_t type);
float hkbInternal_lua_tonumber(void* object, uint32_t type);
void* hkbLuaBase_hkVector4_push(void* object, FloatQuad* value);
void hkbInternal_lua_replace(void* object, uint32_t type);
void hkbInternal_luaL_argcheck(void* object, int code, uint32_t type, const char* message);

void* hkbLuaBase_hkVector4_check(void* object, uint32_t type)
{
    if (hkbLuaBase_hkVector4_isType(object, type))
        return *hkbInternal_lua_touserdata(object, type);

    if (hkbInternal_lua_isnumber(object, type))
    {
        float value = hkbInternal_lua_tonumber(object, type);
        FloatQuad quad;
        quad.data = _mm_set_ps(value, value, value, value);
        void* result = hkbLuaBase_hkVector4_push(object, &quad);
        hkbInternal_lua_replace(object, type);
        return result;
    }

    hkbInternal_luaL_argcheck(object, 0, type, "Unexpected type found");
    if ((S1_hkbLuaBase & 1) == 0)
        S1_hkbLuaBase |= 1;
    return &unreachableCode;
}
}   // namespace ns_hkbLuaBase_hkVector4_check
