// Functions of Havok/behavior/behavior/generator/script/lua/hkbLuaBase in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1419fe060
namespace ns_hkbLuaBase_hkVector4_isType {
void hkbLuaBase_isUserData(void*, void*, const char*);

void hkbLuaBase_hkVector4_isType(void* apArg1, void* apArg2)
{
    hkbLuaBase_isUserData(apArg1, apArg2, "Havok.hkVector4");
}
}   // namespace ns_hkbLuaBase_hkVector4_isType

// @f4 0x1419fe080
namespace ns_hkbLuaBase_hkVector4_gc {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern uint64_t hkbLuaBase_hkVector4_check(uint64_t, uint64_t);

uint64_t hkbLuaBase_hkVector4_gc(uint64_t argument1)
{
  int64_t value1;
  int64_t value2;

  value1 = hkbLuaBase_hkVector4_check((uint64_t)(argument1), (uint64_t)(1));
  if (value1 != 0) {
    value2 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value2 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value2 + 0x58)), (uint64_t)(value1), (uint64_t)(0x10));
  }
  return 0;
}
}   // namespace ns_hkbLuaBase_hkVector4_gc

// @f4 0x1419fe0d0
namespace ns_hkbLuaBase_hkVector4_tostring {
namespace hkbInternal { struct lua_State; const char* lua_pushfstring(lua_State* L, const char* fmt, ...); }
class hkVector4f { public: float operator()(int i) const { return m_f[i]; } float m_f[4]; };
class hkbLuaBase {
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int i);
    static int hkVector4___tostring(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fe0d0
int hkbLuaBase::hkVector4___tostring(hkbInternal::lua_State* L) {
    hkVector4f& v = hkVector4_check(L, 1);
    hkbInternal::lua_pushfstring(L, "%f %f %f %f", v(0), v(1), v(2), v(3));
    return 1;
}
}   // namespace ns_hkbLuaBase_hkVector4_tostring

// @f4 0x1419fe140
namespace ns_hkbLuaBase_hkVector4_index {
struct lua_State;

extern const char string_256[];
extern const char string_1667[];

void hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char(lua_State* L, int numArgs, const char* funcName);
float* hkbLuaBase_hkVector4_check(lua_State* L, int index);
int hkbInternal_lua_isnumber(lua_State* L, int index);
int hkbInternal_lua_tointeger(lua_State* L, int index);
int hkbLuaBase_hklua_error(lua_State* L, bool condition, const char* fmt, ...);
void hkbLuaBase_hkReal_push(lua_State* L, float value);
void hkbInternal_lua_getmetatable(lua_State* L, int index);
void hkbInternal_lua_replace(lua_State* L, int index);
void hkbInternal_lua_gettable(lua_State* L, int index);

int hkbLuaBase_hkVector4_index(lua_State* L)
{
    hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char(L, 2, string_256);
    float* vec = hkbLuaBase_hkVector4_check(L, 1);
    if (hkbInternal_lua_isnumber(L, 2))
    {
        int idx = hkbInternal_lua_tointeger(L, 2);
        hkbLuaBase_hklua_error(L, static_cast<uint32_t>(idx) <= 3, string_1667, idx);
        hkbLuaBase_hkReal_push(L, vec[idx]);
        return 1;
    }
    else
    {
        hkbInternal_lua_getmetatable(L, 1);
        hkbInternal_lua_replace(L, 1);
        hkbInternal_lua_gettable(L, 1);
        hkbInternal_lua_replace(L, 1);
        return 1;
    }
}
}   // namespace ns_hkbLuaBase_hkVector4_index

// @f4 0x1419fe220
namespace ns_hkbLuaBase_hkVector4_newindex {
namespace hkbInternal
{
    struct lua_State;
}

struct hkVector4f_9fe220
{
    float m_quad[4];
};

extern const char string_256[];
extern const char string_1667[];

void hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char(hkbInternal::lua_State* L, int count, const char* expected);
hkVector4f_9fe220& hkbLuaBase_hkVector4_check(hkbInternal::lua_State* L, int index);
int hkbInternal_luaL_checkinteger(hkbInternal::lua_State* L, int index);
int hkbLuaBase_hklua_error(hkbInternal::lua_State* L, bool condition, const char* message, ...);
float hkbLuaBase_hkReal_check(hkbInternal::lua_State* L, int index);

struct hkbLuaBase_9fe220
{
    static int hkVector4___newindex(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fe220
int hkbLuaBase_9fe220::hkVector4___newindex(hkbInternal::lua_State* L)
{
    hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char(L, 3, string_256);
    hkVector4f_9fe220& vec = hkbLuaBase_hkVector4_check(L, 1);
    int index = hkbInternal_luaL_checkinteger(L, 2);
    hkbLuaBase_hklua_error(L, (unsigned int)index <= 3, string_1667, index);
    float value = hkbLuaBase_hkReal_check(L, 3);
    vec.m_quad[index] = value;
    return 0;
}
}   // namespace ns_hkbLuaBase_hkVector4_newindex

// @f4 0x1419fe2b0
namespace ns_hkbLuaBase_hkVector4_open {
extern uint8_t hkVector4_lib_functions[];
extern uint8_t hkVector4_lib_members[];
extern void hkbInternal_luaL_newmetatable(uint64_t, uint64_t);
extern void hkbInternal_luaL_register(uint64_t, uint64_t, uint64_t);

uint64_t hkbLuaBase_hkVector4_open(uint64_t argument1)
{
  hkbInternal_luaL_newmetatable((uint64_t)(argument1), (uint64_t)("Havok.hkVector4"));
  hkbInternal_luaL_register((uint64_t)(argument1), (uint64_t)(0), (uint64_t)(hkVector4_lib_members));
  hkbInternal_luaL_register((uint64_t)(argument1), (uint64_t)("hkVector4"), (uint64_t)(hkVector4_lib_functions));
  return 1;
}
}   // namespace ns_hkbLuaBase_hkVector4_open

// @f4 0x1419fe300
namespace ns_hkbLuaBase_hkVector4_unm {
namespace hkbInternal { struct lua_State; }

struct hkVector4f { __m128 m_quad; };

extern "C" hkVector4f* hkbLuaBase_hkVector4_check(hkbInternal::lua_State* L, int index);
extern "C" void hkbLuaBase_hkVector4_push(hkbInternal::lua_State* L, const hkVector4f& value);

class hkbLuaBase {
public:
    static int hkVector4___unm(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fe300
int hkbLuaBase::hkVector4___unm(hkbInternal::lua_State* L)
{
    hkVector4f* v = hkbLuaBase_hkVector4_check(L, 1);
    __m128 signs = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    hkVector4f result;
    result.m_quad = _mm_xor_ps(v->m_quad, signs);
    hkbLuaBase_hkVector4_push(L, result);
    return 1;
}
}   // namespace ns_hkbLuaBase_hkVector4_unm

// @f4 0x1419fe350
namespace ns_hkbLuaBase_hkVector4_add {
struct Vector4;

struct Context;
void* hkbLuaBase_hkVector4_check(void*, int);
void hkbLuaBase_hkVector4_push(void*, Vector4*);

int hkbLuaBase_hkVector4_add(Context* context)
{
    __m128* first = reinterpret_cast<__m128*>(hkbLuaBase_hkVector4_check(context, 2));
    __m128* second = reinterpret_cast<__m128*>(hkbLuaBase_hkVector4_check(context, 1));
    __m128 sum = _mm_add_ps(*second, *first);
    hkbLuaBase_hkVector4_push(context, reinterpret_cast<Vector4*>(&sum));
    return 1;
}
}   // namespace ns_hkbLuaBase_hkVector4_add

// @f4 0x1419fe3b0
namespace ns_hkbLuaBase_hkVector4_sub {
struct Vector4
{
    float x;
    float y;
    float z;
    float w;
};
void* hkbLuaBase_hkVector4_check(void*, int);
void hkbLuaBase_hkVector4_push(void* context, Vector4* value);

int hkbLuaBase_hkVector4_sub(void* context)
{
    Vector4* second = reinterpret_cast<Vector4*>(hkbLuaBase_hkVector4_check(context, 2));
    Vector4* first = reinterpret_cast<Vector4*>(hkbLuaBase_hkVector4_check(context, 1));

    __m128 a = _mm_load_ps(&first->x);
    __m128 b = _mm_load_ps(&second->x);
    __m128 result = _mm_sub_ps(a, b);
    hkbLuaBase_hkVector4_push(context, reinterpret_cast<Vector4*>(&result));
    return 1;
}
}   // namespace ns_hkbLuaBase_hkVector4_sub

// @f4 0x1419fe410
namespace ns_hkbLuaBase_hkVector4_mul {
namespace hkbInternal {
struct lua_State;
}

struct hkVector4f_9fe410
{
    __m128 m_quad;
};

hkVector4f_9fe410* hkbLuaBase_hkVector4_check(hkbInternal::lua_State* L, int index);
hkVector4f_9fe410* hkbLuaBase_hkVector4_push(hkbInternal::lua_State* L, const hkVector4f_9fe410& value);

class hkbLuaBase_9fe410
{
public:
    static int hkVector4___mul(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fe410
int hkbLuaBase_9fe410::hkVector4___mul(hkbInternal::lua_State* L)
{
    hkVector4f_9fe410* rhs = hkbLuaBase_hkVector4_check(L, 2);
    hkVector4f_9fe410* lhs = hkbLuaBase_hkVector4_check(L, 1);
    hkVector4f_9fe410 tmp;
    tmp.m_quad = _mm_mul_ps(lhs->m_quad, rhs->m_quad);
    hkbLuaBase_hkVector4_push(L, tmp);
    return 1;
}
}   // namespace ns_hkbLuaBase_hkVector4_mul

// @f4 0x1419fe470
namespace ns_hkbLuaBase_hkVector4_div {
// Havok's four-float vector.
class hkVector4f {
public:
    float operator()(int i) const { return m_quad.m128_f32[i]; }

    void setDiv(const hkVector4f& a, const hkVector4f& b)
    {
        m_quad = _mm_setr_ps(a(0) / b(0), a(1) / b(1), a(2) / b(2), a(3) / b(3));
    }

    __m128 m_quad;
};

namespace hkbInternal {
struct lua_State;
}

class hkbLuaBase {
public:
    static int hkVector4___div(hkbInternal::lua_State* L);

private:
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
    static hkVector4f& hkVector4_push(hkbInternal::lua_State* L, const hkVector4f& v);
};

// The Lua __div metamethod of a vector: the component-wise quotient.  src: PC_PDB_2019 0x1419fe470
int hkbLuaBase::hkVector4___div(hkbInternal::lua_State* L)
{
    hkVector4f a = hkVector4_check(L, 1);
    hkVector4f b = hkVector4_check(L, 2);
    hkVector4f c;
    c.setDiv(a, b);
    hkVector4_push(L, c);
    return 1;
}
}   // namespace ns_hkbLuaBase_hkVector4_div

// @f4 0x1419fe510
namespace ns_hkbLuaBase_hkQuaternion_set {
namespace hkbInternal {
struct lua_State;
} // namespace hkbInternal

class hkVector4f {
public:
    void set(float x, float y, float z, float w) { m_quad = _mm_setr_ps(x, y, z, w); }

    __m128 m_quad;
};

class hkQuaternionf {
public:
    void set(float x, float y, float z, float w) { m_vec.set(x, y, z, w); }

    hkVector4f m_vec;
};

// Reads argument idx of the Lua stack as a number.
float hkbLuaBase_hkReal_check(hkbInternal::lua_State* L, int idx);

class hkbLuaBase {
private:
    static void checkNumArgs(hkbInternal::lua_State* L, int numArgs, const char* funcName);
    static hkQuaternionf& hkQuaternion_check(hkbInternal::lua_State* L, int idx);
    static int hkQuaternion_set(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fe510
int hkbLuaBase::hkQuaternion_set(hkbInternal::lua_State* L) {
    checkNumArgs(L, 5, "hkQuaternion:set");
    hkQuaternion_check(L, 1).set(hkbLuaBase_hkReal_check(L, 2), hkbLuaBase_hkReal_check(L, 3), hkbLuaBase_hkReal_check(L, 4), hkbLuaBase_hkReal_check(L, 5));
    return 0;
}
}   // namespace ns_hkbLuaBase_hkQuaternion_set

// @f4 0x1419fe5d0
namespace ns_hkbLuaBase_hkQuaternion_setIdentity {
extern const char string_1675[];
extern __m128 g_vectorfConstants_32_m128_f32_0;

struct Quaternion_1419fe5d0 {
    __m128 data;
};
void* hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char(void*,int,const char*);
Quaternion_1419fe5d0* hkbLuaBase_hkQuaternion_check(void* self, int count);

int hkbLuaBase_hkQuaternion_setIdentity(void* self)
{
    hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char(self, 1, string_1675);
    Quaternion_1419fe5d0* result = hkbLuaBase_hkQuaternion_check(self, 1);
    result->data = g_vectorfConstants_32_m128_f32_0;
    return 0;
}
}   // namespace ns_hkbLuaBase_hkQuaternion_setIdentity

// @f4 0x1419fe610
namespace ns_hkbLuaBase_hkQuaternion_setInverse {
struct Quaternion_1419fe5d0;

struct Vector4
{
    float x;
    float y;
    float z;
    float w;
};

extern char string_1676;
void* hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char(void*, int, const char*);
Quaternion_1419fe5d0* hkbLuaBase_hkQuaternion_check(void*, int);

int hkbLuaBase_hkQuaternion_setInverse(void* context)
{
    hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char(context, 2, &string_1676);
    Vector4* src = reinterpret_cast<Vector4*>(reinterpret_cast<void*>(hkbLuaBase_hkQuaternion_check(context, 2)));
    Vector4* dst = reinterpret_cast<Vector4*>(reinterpret_cast<void*>(hkbLuaBase_hkQuaternion_check(context, 1)));

    __m128i sign = _mm_setzero_si128();
    sign = _mm_insert_epi16(sign, 0x8000, 1);
    sign = _mm_shuffle_epi32(sign, 0x40);
    __m128 value = _mm_xor_ps(_mm_castsi128_ps(sign), *(__m128*)src);
    *(__m128*)dst = value;

    return 0;
}
}   // namespace ns_hkbLuaBase_hkQuaternion_setInverse

// @f4 0x1419fe680
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkbLuaBase_hkQuaternion_normalize {
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatThree hkMath_hkSse_floatThree

namespace hkbInternal
{
struct lua_State;
}

class hkbLuaBase
{
    static void checkNumArgs(hkbInternal::lua_State* state, int expected, const char* name);
    static hkQuaternionf& hkQuaternion_check(hkbInternal::lua_State* state, int index);
    static int hkQuaternion_normalize(hkbInternal::lua_State* state);
};

// src: PC_PDB_2019 0x1419fe680
int hkbLuaBase::hkQuaternion_normalize(hkbInternal::lua_State* state)
{
    checkNumArgs(state, 1, "hkQuaternion:normalize");
    hkQuaternion_check(state, 1).normalize();
    return 0;
}
}   // namespace ns_hkbLuaBase_hkQuaternion_normalize
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1419fe700
namespace ns_hkbLuaBase_hkQuaternion_addMul {
namespace hkbInternal {
struct lua_State;
}

struct hkQuaternionf
{
    __m128 m_quad;
};

void hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char(hkbInternal::lua_State*, int, const char*);
float hkbLuaBase_hkReal_check(hkbInternal::lua_State*, int);
hkQuaternionf* hkbLuaBase_hkQuaternion_check(hkbInternal::lua_State*, int);

class hkbLuaBase_9fe700
{
public:
    static int hkQuaternion_addMul(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fe700
int hkbLuaBase_9fe700::hkQuaternion_addMul(hkbInternal::lua_State* L)
{
    hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char(L, 3, "hkQuaternion:addMul");
    float scale = hkbLuaBase_hkReal_check(L, 2);
    const hkQuaternionf* rhs = hkbLuaBase_hkQuaternion_check(L, 3);
    hkQuaternionf* lhs = hkbLuaBase_hkQuaternion_check(L, 1);
    __m128 factor = _mm_set1_ps(scale);
    lhs->m_quad = _mm_add_ps(_mm_mul_ps(factor, rhs->m_quad), lhs->m_quad);
    return 0;
}
}   // namespace ns_hkbLuaBase_hkQuaternion_addMul

// @f4 0x1419fe780
namespace ns_hkbLuaBase_hkQuaternion_setMul {
namespace hkbInternal
{
struct lua_State;
}

class hkbLuaBase
{
    static void checkNumArgs(hkbInternal::lua_State* state, int expected, const char* name);
    static hkQuaternionf& hkQuaternion_check(hkbInternal::lua_State* state, int index);
    static int hkQuaternion_setMul(hkbInternal::lua_State* state);
};

// src: PC_PDB_2019 0x1419fe780
int hkbLuaBase::hkQuaternion_setMul(hkbInternal::lua_State* state)
{
    checkNumArgs(state, 3, "hkQuaternion:setMul");
    const hkQuaternionf& right = hkQuaternion_check(state, 3);
    const hkQuaternionf& left = hkQuaternion_check(state, 2);
    hkQuaternionf& output = hkQuaternion_check(state, 1);
    output.setMul(left, right);
    return 0;
}
}   // namespace ns_hkbLuaBase_hkQuaternion_setMul

// @f4 0x1419fe870
namespace ns_hkbLuaBase_hkQuaternion_mul_hkbLuaBase {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?hkQuaternion_mul@hkbLuaBase@@CAHPEAUlua_State@hkbInternal@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuBehavior/Behavior/hkbBehavior.h -Gd -TP
// source: Havok/Behavior/Behavior/Generator/Script/Lua/hkbLuaBase.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
namespace hkbInternal {
	struct HksCompilerSettings;
}
namespace hkbInternal {
	struct HksObject;
}
namespace hkbInternal {
	union HksValue;
}
namespace hkbInternal { namespace LuaPlus {
	class LuaObject;
}}
namespace hkbInternal { namespace hks {
	struct ApiStack;
}}
namespace hkbInternal { namespace hks {
	struct CallSite;
}}
namespace hkbInternal { namespace hks {
	class CallStack;
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader;
}}
namespace hkbInternal { namespace hks {
	class ChunkList;
}}
namespace hkbInternal { namespace hks {
	struct DebugHook;
}}
namespace hkbInternal { namespace hks {
	class DebugInstance;
}}
namespace hkbInternal { namespace hks {
	class GarbageCollector;
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader;
}}
namespace hkbInternal { namespace hks {
	struct HashTable;
}}
namespace hkbInternal { namespace hks {
	struct HksClosure;
}}
namespace hkbInternal { namespace hks {
	struct HksGcWeights;
}}
namespace hkbInternal { namespace hks {
	struct HksGlobal;
}}
namespace hkbInternal { namespace hks {
	class InternString;
}}
namespace hkbInternal { namespace hks {
	class MemoryManager;
}}
namespace hkbInternal { namespace hks {
	struct Metatable;
}}
namespace hkbInternal { namespace hks {
	struct Method;
}}
namespace hkbInternal { namespace hks {
	struct ProtoList;
}}
namespace hkbInternal { namespace hks {
	union ResumeData_Entry;
}}
namespace hkbInternal { namespace hks {
	struct RuntimeProfileData;
}}
namespace hkbInternal { namespace hks {
	class StaticStringCache;
}}
namespace hkbInternal { namespace hks {
	class StringPinner;
}}
namespace hkbInternal { namespace hks {
	class StringTable;
}}
namespace hkbInternal { namespace hks {
	class StructInst;
}}
namespace hkbInternal { namespace hks {
	class StructProto;
}}
namespace hkbInternal { namespace hks {
	class UpValue;
}}
namespace hkbInternal { namespace hks {
	struct UserData;
}}
namespace hkbInternal { namespace hks {
	struct WeakStack_Entry;
}}
namespace hkbInternal { namespace hks {
	struct cclosure;
}}
namespace hkbInternal {
	struct hksInstruction;
}
namespace hkbInternal {
	struct lua_State;
}
class hkbLuaBase;
namespace hkbInternal {
	enum HksBytecodeEndianness {};
}
namespace hkbInternal {
	enum HksBytecodeSharingMode {};
}
namespace hkbInternal {
	enum HksError {};
}
class hkbLuaBase
{
public:
private:
	static int hkQuaternion_mul(hkbInternal::lua_State * L);
	static void checkNumArgs(hkbInternal::lua_State * L, int numArgsExpected, char const * name);
	static hkQuaternionf & hkQuaternion_check(hkbInternal::lua_State * L, int i);
public:
};
namespace hkbInternal {
	union HksValue
	{
		union
		{
			hkbInternal::hks::cclosure* cClosure;
			hkbInternal::hks::HksClosure* closure;
			hkbInternal::hks::UserData* userData;
			hkbInternal::hks::HashTable* table;
			hkbInternal::hks::StructInst* tstruct;
			hkbInternal::hks::InternString* str;
			hkbInternal::lua_State* thread;
			void* ptr;
			float number;
			unsigned int native;
			int boolean;
		};
	};
}
namespace hkbInternal {
	struct HksObject
	{
		unsigned int t;
		hkbInternal::HksValue v;
	};
}
namespace hkbInternal { namespace hks {
	struct ApiStack
	{
		hkbInternal::HksObject* top;
		hkbInternal::HksObject* base;
		hkbInternal::HksObject* alloc_top;
		hkbInternal::HksObject* bottom;
	};
}}
namespace hkbInternal { namespace hks {
	class CallStack
	{
	public:
		struct ActivationRecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_records;
		hkbInternal::hks::CallStack::ActivationRecord* m_lastrecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_current;
		const hkbInternal::hksInstruction* m_current_lua_pc;
		const hkbInternal::hksInstruction* m_hook_return_addr;
		int m_hook_level;
	};
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader
	{
	public:
		unsigned __int64 m_flags;
	};
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader : public hkbInternal::hks::GenericChunkHeader
	{
	public:
		hkbInternal::hks::ChunkHeader* m_next;
	};
}}
namespace hkbInternal { namespace hks {
	struct DebugHook
	{
		void* m_callback;
		int m_mask;
		int m_count;
		int m_counter;
		bool m_inuse;
		const hkbInternal::hksInstruction* m_prevPC;
	};
}}
namespace hkbInternal {
	struct lua_State : public hkbInternal::hks::ChunkHeader
	{
		enum Status {};
		hkbInternal::hks::HksGlobal* m_global;
		hkbInternal::hks::CallStack m_callStack;
		hkbInternal::hks::ApiStack m_apistack;
		hkbInternal::hks::UpValue* pending;
		hkbInternal::HksObject globals;
		hkbInternal::HksObject m_cEnv;
		hkbInternal::hks::CallSite* m_callsites;
		int m_numberOfCCalls;
		void* m_context;
		hkbInternal::hks::InternString* m_name;
		hkbInternal::lua_State* m_next;
		hkbInternal::lua_State* m_nextStateStack;
		hkbInternal::lua_State::Status m_status;
		hkbInternal::HksError m_error;
		hkbInternal::hks::DebugHook m_debugHook;
	};
}
int hkbLuaBase::hkQuaternion_mul(hkbInternal::lua_State * L)
{
    checkNumArgs(L, 2, "hkQuaternion:mul");
    hkQuaternionf& b = hkQuaternion_check(L, 2);
    hkQuaternionf& a = hkQuaternion_check(L, 1);
    a.setMul(a, b);
    return 0;
}
}   // namespace ns_hkbLuaBase_hkQuaternion_mul_hkbLuaBase

// @f4 0x1419fe940
namespace ns_hkbLuaBase_hkQuaternion_setMulInverse {
namespace hkbInternal {
struct lua_State;
}

struct hkQuaternionf
{
    __m128 m_quad;
};


extern "C" void hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char(hkbInternal::lua_State*, int, const char*);
extern "C" hkQuaternionf* hkbLuaBase_hkQuaternion_check(hkbInternal::lua_State*, int);

class hkbLuaBase_9fe940
{
public:
    static int hkQuaternion_setMulInverse(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fe940
int hkbLuaBase_9fe940::hkQuaternion_setMulInverse(hkbInternal::lua_State* L)
{
    hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char(L, 3, "hkQuaternion:setMulInverse");
    hkQuaternionf* q2 = hkbLuaBase_hkQuaternion_check(L, 3);
    hkQuaternionf* q1 = hkbLuaBase_hkQuaternion_check(L, 2);
    hkQuaternionf* out = hkbLuaBase_hkQuaternion_check(L, 1);

    __m128 a = q1->m_quad;
    __m128 b = q2->m_quad;

    __m128 x = _mm_shuffle_ps(b, b, 0xc9);
    __m128 y = _mm_shuffle_ps(a, a, 0xc9);
    x = _mm_mul_ps(x, a);
    y = _mm_mul_ps(y, b);
    y = _mm_sub_ps(y, x);

    x = _mm_shuffle_ps(a, a, 0xff);
    y = _mm_shuffle_ps(y, y, 0xc9);
    x = _mm_mul_ps(x, b);
    y = _mm_sub_ps(y, x);

    x = _mm_shuffle_ps(b, b, 0xff);
    x = _mm_mul_ps(x, a);
    a = _mm_mul_ps(a, b);
    y = _mm_add_ps(y, x);

    x = _mm_shuffle_ps(a, a, 0x4e);
    x = _mm_add_ps(x, a);
    b = _mm_shuffle_ps(x, x, 0xb1);
    b = _mm_add_ps(b, x);

    __m128 r = _mm_unpackhi_ps(y, b);
    r = _mm_shuffle_ps(y, r, 0xc4);

    out->m_quad = r;
    return 0;
}
}   // namespace ns_hkbLuaBase_hkQuaternion_setMulInverse

// @f4 0x1419fea10
namespace ns_hkbLuaBase_hkQuaternion_setInverseMul {
struct Quaternion_1419fe5d0;
void* hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char(void*, int, const char*);
Quaternion_1419fe5d0* hkbLuaBase_hkQuaternion_check(void*, int);

int hkbLuaBase_hkQuaternion_setInverseMul(void* context)
{
    hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char(context, 3, "hkQuaternion:setInverseMul");
    float* a = reinterpret_cast<float*>(hkbLuaBase_hkQuaternion_check(context, 3));
    float* b = reinterpret_cast<float*>(hkbLuaBase_hkQuaternion_check(context, 2));
    float* out = reinterpret_cast<float*>(hkbLuaBase_hkQuaternion_check(context, 1));

    __m128 t0, t1, va, t2, vb;
    vb = _mm_load_ps(b);
    va = _mm_load_ps(a);
    t1 = vb;
    t2 = vb;
    t0 = va;

    t0 = _mm_shuffle_ps(t0, va, 0xC9);
    t1 = _mm_shuffle_ps(t1, vb, 0xC9);
    t2 = _mm_shuffle_ps(t2, vb, 0xFF);
    t0 = _mm_mul_ps(t0, vb);
    t1 = _mm_mul_ps(t1, va);
    t2 = _mm_mul_ps(t2, va);
    t1 = _mm_sub_ps(t1, t0);
    t0 = va;
    t0 = _mm_shuffle_ps(t0, va, 0xFF);
    t1 = _mm_shuffle_ps(t1, t1, 0xC9);
    t2 = _mm_add_ps(t2, t1);
    t0 = _mm_mul_ps(t0, vb);
    vb = _mm_mul_ps(vb, va);
    t2 = _mm_sub_ps(t2, t0);
    t0 = vb;
    t0 = _mm_shuffle_ps(t0, vb, 0x4E);
    t0 = _mm_add_ps(t0, vb);
    t1 = t0;
    t1 = _mm_shuffle_ps(t1, t0, 0xB1);
    t1 = _mm_add_ps(t1, t0);
    t0 = t2;
    t0 = _mm_unpackhi_ps(t0, t1);
    t2 = _mm_shuffle_ps(t2, t0, 0xC4);
    _mm_store_ps(out, t2);

    return 0;
}
}   // namespace ns_hkbLuaBase_hkQuaternion_setInverseMul

// @f4 0x1419feae0
namespace ns_hkbLuaBase_hkQuaternion_setAxisAngle {
struct Quaternion_1419fe5d0;

struct Quaternion_1419feae0;
void* hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char(void*,int,const char*);
float hkbLuaBase_hkReal_check(Quaternion_1419feae0* self, int axis);
void* hkbLuaBase_hkVector4_check(void*,int);
Quaternion_1419fe5d0* hkbLuaBase_hkQuaternion_check(void*,int);
void hkQuaternionf_setAxisAngle_hkVector4f_float(void* a, void* b, float angle);

int hkbLuaBase_hkQuaternion_setAxisAngle(Quaternion_1419feae0* self)
{
    hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char((void*)self, 3, "hkQuaternion:setAxisAngle");
    float angle = hkbLuaBase_hkReal_check(self, 3);
    void* axis = hkbLuaBase_hkVector4_check((void*)self, 2);
    void* out = hkbLuaBase_hkQuaternion_check((void*)self, 1);
    hkQuaternionf_setAxisAngle_hkVector4f_float(out, axis, angle);
    return 0;
}
}   // namespace ns_hkbLuaBase_hkQuaternion_setAxisAngle

// @f4 0x1419feb60
namespace ns_hkbLuaBase_hkQuaternion_removeAxisComponent {
void hkQuaternionf_removeAxisComponent(void*, void*);
void hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char(void*, int, const char*);
void* hkbLuaBase_hkVector4_check(void*, int);
void* hkbLuaBase_hkQuaternion_check(void*, int);

int hkbLuaBase_hkQuaternion_removeAxisComponent(void* apArg1)
{
    hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char(apArg1, 2, "hkQuaternion:removeAxisComponent");
    void* result2 = hkbLuaBase_hkVector4_check(apArg1, 2);
    void* result3 = hkbLuaBase_hkQuaternion_check(apArg1, 1);
    hkQuaternionf_removeAxisComponent(result3, result2);
    return 0;
}
}   // namespace ns_hkbLuaBase_hkQuaternion_removeAxisComponent

// @f4 0x1419febc0
namespace ns_hkbLuaBase_hkQuaternion_setSlerp {
struct Quaternion_1419fe5d0;
struct Quaternion_1419feae0;

struct ScriptRegistrar;
void* hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char(void*,int,const char*);
float hkbLuaBase_hkReal_check(Quaternion_1419feae0*,int);
Quaternion_1419fe5d0* hkbLuaBase_hkQuaternion_check(void*,int);
void hkQuaternionf_setSlerp(void* first, void* second, void* third, const __m128* values);

int hkbLuaBase_hkQuaternion_setSlerp(ScriptRegistrar* registrar)
{
    hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char((void*)registrar, 4, "hkQuaternion:setSlerp");
    float scalar = hkbLuaBase_hkReal_check((Quaternion_1419feae0*)registrar, 4);
    __m128 broadcast = _mm_set1_ps(scalar);
    void* third = hkbLuaBase_hkQuaternion_check((void*)registrar, 3);
    void* second = hkbLuaBase_hkQuaternion_check((void*)registrar, 2);
    void* first = hkbLuaBase_hkQuaternion_check((void*)registrar, 1);
    hkQuaternionf_setSlerp(first, second, third, &broadcast);
    return 0;
}
}   // namespace ns_hkbLuaBase_hkQuaternion_setSlerp

// @f4 0x1419fec60
namespace ns_hkbLuaBase_hkQuaternion_setReal {
struct Quaternion_1419fe5d0;
struct Quaternion_1419feae0;

struct Quaternion_1419fec60
{
    float x;
    float y;
    float z;
    float w;
};
void* hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char(void*, int, const char*);
float hkbLuaBase_hkReal_check(Quaternion_1419feae0*, int);
Quaternion_1419fe5d0* hkbLuaBase_hkQuaternion_check(void*, int);

int hkbLuaBase_hkQuaternion_setReal(void* self)
{
    hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char(self, 2, "hkQuaternion:setReal");
    float real = hkbLuaBase_hkReal_check(reinterpret_cast<Quaternion_1419feae0*>(self), 2);
    Quaternion_1419fec60* quat = reinterpret_cast<Quaternion_1419fec60*>(hkbLuaBase_hkQuaternion_check(self, 1));
    quat->w = real;
    return 0;
}
}   // namespace ns_hkbLuaBase_hkQuaternion_setReal

// @f4 0x1419fecc0
namespace ns_hkbLuaBase_hkQuaternion_getReal {
struct Object;

struct Object
{
    uint8_t pad0[0xc];
    float mc; // +0xc
};

void hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char(void*, int, const char*);
void hkbLuaBase_hkReal_push(void*, float);
Object* hkbLuaBase_hkQuaternion_check(void*, int);

int hkbLuaBase_hkQuaternion_getReal(void* apArg1)
{
    hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char(apArg1, 1, "hkQuaternion:getReal");
    hkbLuaBase_hkReal_push(apArg1, (hkbLuaBase_hkQuaternion_check(apArg1, 1))->mc);
    return 1;
}
}   // namespace ns_hkbLuaBase_hkQuaternion_getReal

// @f4 0x1419fed10
namespace ns_hkbLuaBase_hkQuaternion_setImag {
namespace hkbInternal {
struct lua_State;
}

struct hkVector4f_9fed10
{
    __m128 m_quad;
};

struct hkQuaternionf
{
    __m128 m_quad;
};

void* hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char(hkbInternal::lua_State*, int, const char*);
hkVector4f_9fed10* hkbLuaBase_hkVector4_check(hkbInternal::lua_State*, int);
hkQuaternionf* hkbLuaBase_hkQuaternion_check(hkbInternal::lua_State*, int);

class hkbLuaBase_9fed10
{
public:
    static int hkQuaternion_setImag(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fed10
int hkbLuaBase_9fed10::hkQuaternion_setImag(hkbInternal::lua_State* L)
{
    hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char(L, 2, "hkQuaternion:setImag");
    const hkVector4f_9fed10* imag = hkbLuaBase_hkVector4_check(L, 2);
    hkQuaternionf* quat = hkbLuaBase_hkQuaternion_check(L, 1);
    __m128 v = imag->m_quad;
    __m128 q = quat->m_quad;
    __m128 merged = _mm_unpackhi_ps(v, q);
    quat->m_quad = _mm_shuffle_ps(v, merged, 0xc4);
    return 0;
}
}   // namespace ns_hkbLuaBase_hkQuaternion_setImag

// @f4 0x1419fed70
namespace ns_hkbLuaBase_hkQuaternion_getAngle {
namespace hkbInternal {
struct lua_State;
}

class hkbLuaBase {
    static int hkQuaternion_getAngle(hkbInternal::lua_State* L);
};

void hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char(hkbInternal::lua_State* L, int count, const char* name);
hkQuaternionf* hkbLuaBase_hkQuaternion_check(hkbInternal::lua_State* L, int index);
hkSimdFloat32* hkQuaternionf_getAngleSr(hkQuaternionf* quaternion, hkSimdFloat32* result);
void hkbLuaBase_hkReal_push(hkbInternal::lua_State* L, float value);

extern const char string_1678[];

// src: PC_PDB_2019 0x1419fed70
int hkbLuaBase::hkQuaternion_getAngle(hkbInternal::lua_State* L)
{
    hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char(L, 1, string_1678);
    hkQuaternionf* quaternion = hkbLuaBase_hkQuaternion_check(L, 1);
    hkSimdFloat32 angle;
    hkSimdFloat32* result = hkQuaternionf_getAngleSr(quaternion, &angle);
    hkbLuaBase_hkReal_push(L, result->getReal());
    return 1;
}
}   // namespace ns_hkbLuaBase_hkQuaternion_getAngle

// @f4 0x1419fedc0
namespace ns_hkbLuaBase_hkQuaternion_hasValidAxis {
namespace hkbInternal {
struct lua_State;
}

struct hkQuaternionf
{
    __m128 m_quad;
};

extern "C" void hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char(hkbInternal::lua_State*, int, const char*);
extern "C" hkQuaternionf* hkbLuaBase_hkQuaternion_check(hkbInternal::lua_State*, int);
extern "C" void hkbLuaBase_bool_push(hkbInternal::lua_State*, bool);

extern float g_vectorfConstants_36_m128_f32_0;
extern char string_1679;

class hkbLuaBase_9fedc0
{
public:
    static int hkQuaternion_hasValidAxis(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fedc0
int hkbLuaBase_9fedc0::hkQuaternion_hasValidAxis(hkbInternal::lua_State* L)
{
    hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char(L, 1, &string_1679);
    const hkQuaternionf* q = hkbLuaBase_hkQuaternion_check(L, 1);
    __m128 v = _mm_mul_ps(q->m_quad, q->m_quad);
    __m128 a = _mm_shuffle_ps(v, v, 0x55);
    __m128 b = _mm_shuffle_ps(v, v, 0x00);
    __m128 c = _mm_shuffle_ps(v, v, 0xaa);
    a = _mm_add_ps(a, b);
    a = _mm_add_ps(a, c);
    hkbLuaBase_bool_push(L, _mm_ucomigt_ss(a, *reinterpret_cast<const __m128*>(&g_vectorfConstants_36_m128_f32_0)) != 0);
    return 1;
}
}   // namespace ns_hkbLuaBase_hkQuaternion_hasValidAxis

// @f4 0x1419fee30
namespace ns_hkbLuaBase_hkQuaternion_isOk {
struct Quaternion_1419fe5d0;

extern "C" float real_3a83126f;
extern "C" const char string_1680[];
void* hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char(void*,int,const char*);
Quaternion_1419fe5d0* hkbLuaBase_hkQuaternion_check(void*,int);
int hkQuaternionf_isOk(void* quaternion, float tolerance);
void hkbLuaBase_bool_push(void* context, bool valid);

int hkbLuaBase_hkQuaternion_isOk(void* context)
{
    hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char(context, 1, string_1680);
    void* quaternion = hkbLuaBase_hkQuaternion_check(context, 1);
    int valid = hkQuaternionf_isOk(quaternion, real_3a83126f);
    hkbLuaBase_bool_push(context, valid != 0);
    return 1;
}
}   // namespace ns_hkbLuaBase_hkQuaternion_isOk

// @f4 0x1419fee90
namespace ns_hkbLuaBase_hkQuaternion_push {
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

void* hkbLuaBase_hkQuaternion_push(void* apArg1, Object3* apArg2)
{
    Object5* result = (Object5*)(hkbInternal_lua_newuserdata(apArg1, 8));
    Object* result2 = (Object*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Object4* result3 = (Object4*)result2->m58->vf1(0x10);
    if (result3 != 0)
    {
        result3->m0 = apArg2->m0;
    }
    result->m0 = result3;
    hkbInternal_luaL_getmetatable(apArg1, "Havok.hkQuaternion");
    hkbInternal_lua_setmetatable(apArg1, 0xfffffffe);
    return result->m0;
}
}   // namespace ns_hkbLuaBase_hkQuaternion_push

// @f4 0x1419fef20
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkbLuaBase_hkQuaternion_new {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatThree
#undef hkSse_floatHalf

namespace hkbInternal
{
    struct lua_State;
    int lua_gettop(lua_State* L);
    float luaL_checknumber(lua_State* L, int index);
    int luaL_error(lua_State* L, const char* format, ...);
}
float hkbLuaBase_hkReal_check(hkbInternal::lua_State* L, int index);

class hkbLuaBase
{
    static hkQuaternionf& hkQuaternion_push(hkbInternal::lua_State* L, const hkQuaternionf& value);
    static hkQuaternionf& hkQuaternion_check(hkbInternal::lua_State* L, int index);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
    static int hkQuaternion_new(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fef20
int hkbLuaBase::hkQuaternion_new(hkbInternal::lua_State* L)
{
    const int count = hkbInternal::lua_gettop(L);
    if (count == 0)
    {
        hkQuaternion_push(L, hkQuaternionf::getIdentity());
    }
    else if (count == 1)
    {
        hkQuaternion_push(L, hkQuaternion_check(L, 1));
    }
    else if (count == 2)
    {
        hkVector4f axis = hkVector4_check(L, 1);
        const float angle = hkbLuaBase_hkReal_check(L, 2);
        axis.normalize<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
        hkQuaternionf tmp;
        tmp.setAxisAngle(axis, angle);
        hkQuaternion_push(L, tmp);
    }
    else if (count == 4)
    {
        const float x = hkbInternal::luaL_checknumber(L, 1);
        const float y = hkbInternal::luaL_checknumber(L, 2);
        const float z = hkbInternal::luaL_checknumber(L, 3);
        const float w = hkbInternal::luaL_checknumber(L, 4);
        hkQuaternionf tmp;
        tmp.m_vec.set(x, y, z, w);
        hkQuaternion_push(L, tmp);
    }
    else
    {
        hkbInternal::luaL_error(L, "Error: %s expected %s arguments, found %d.",
                               "hkQuaternion.new", "0, 1, 2 or 4", hkbInternal::lua_gettop(L));
    }
    return 1;
}
}   // namespace ns_hkbLuaBase_hkQuaternion_new
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
