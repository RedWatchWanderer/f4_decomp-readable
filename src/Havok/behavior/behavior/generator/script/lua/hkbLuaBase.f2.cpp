// Functions of Havok/behavior/behavior/generator/script/lua/hkbLuaBase in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>

// @f4 0x1419ff520
namespace ns_hkbLuaBase_hkQuaternion_pow {
namespace hkbInternal
{
    struct lua_State;
}

class hkVector4f
{
public:
    // Negates x, y and z.
    void setNeg3(const hkVector4f& v)
    {
        __m128i mask = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 0x1);
        mask = _mm_shuffle_epi32(mask, _MM_SHUFFLE(1, 0, 0, 0));
        m_quad = _mm_xor_ps(v.m_quad, _mm_castsi128_ps(mask));
    }

    __m128 m_quad;
};

class hkQuaternionf
{
public:
    // The inverse of a unit quaternion is its conjugate.
    void setInverse(const hkQuaternionf& q) { m_vec.setNeg3(q.m_vec); }

    hkVector4f m_vec;
};

// hkbInternal::luaL_checknumber, read as a float.
float hkbLuaBase_hkReal_check(hkbInternal::lua_State* L, int narg);

class hkbLuaBase
{
private:
    static int hklua_error(hkbInternal::lua_State* L, bool condition, const char* format, ...);
    static hkQuaternionf& hkQuaternion_check(hkbInternal::lua_State* L, int index);
    static hkQuaternionf& hkQuaternion_push(hkbInternal::lua_State* L, const hkQuaternionf& q);
    static int hkQuaternion___pow(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419ff520
int hkbLuaBase::hkQuaternion___pow(hkbInternal::lua_State* L)
{
    hkQuaternionf& q = hkQuaternion_check(L, 1);
    float power = hkbLuaBase_hkReal_check(L, 2);
    hklua_error(L, power == -1.0f, "Quaternion power operator can currently only handle the power -1.  Found %f instead.", power);

    hkQuaternionf tmp;
    tmp.setInverse(q);
    hkQuaternion_push(L, tmp);
    return 1;
}
}   // namespace ns_hkbLuaBase_hkQuaternion_pow
