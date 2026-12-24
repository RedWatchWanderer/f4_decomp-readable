// Functions of Havok/behavior/behavior/generator/script/lua/hkbLuaBase in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141a01520
namespace ns_hkbLuaBase_hkQsTransform_pow {
namespace hkbInternal
{
    struct lua_State;
}

float hkbLuaBase_hkReal_check(hkbInternal::lua_State* state, int index);

class hkbLuaBase
{
    static hkQsTransformf& hkQsTransform_check(hkbInternal::lua_State* state, int index);
    static hkQsTransformf& hkQsTransform_push(hkbInternal::lua_State* state, const hkQsTransformf& value);
    static int hklua_error(hkbInternal::lua_State* state, bool condition, const char* format, ...);
    static int hkQsTransform___pow(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x141a01520
int hkbLuaBase::hkQsTransform___pow(hkbInternal::lua_State* L)
{
    const hkQsTransformf& transform = hkQsTransform_check(L, 1);
    const float exponent = hkbLuaBase_hkReal_check(L, 2);
    hklua_error(L, exponent == -1.0f,
        "QsTransform power operator can currently only handle the power -1.  Found %f instead.",
        exponent);

    hkQsTransformf tmp;
    tmp.setInverse(transform);
    hkQsTransform_push(L, tmp);
    return 1;
}
}   // namespace ns_hkbLuaBase_hkQsTransform_pow
