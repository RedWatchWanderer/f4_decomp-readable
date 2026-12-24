// Functions of Havok/behavior/script/hkbScriptInternal in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdlib.h>
#include <ctype.h>
#include <pshpack1.h>
#include <poppack.h>
#include <math.h>

// @f4 0x141a0b080
namespace ns_hkbInternal_hks_obj_lessthan {
namespace hkbInternal {

struct lua_State;

namespace hks {
struct cclosure;
struct HksClosure;
struct UserData;
struct HashTable;
struct StructInst;
struct InternString;
}  // namespace hks

union HksValue {
	float number;
	hks::cclosure* cClosure;
	hks::HksClosure* closure;
	hks::UserData* userData;
	hks::HashTable* table;
	hks::StructInst* tstruct;
	hks::InternString* str;
	lua_State* thread;
	void* ptr;
	unsigned int native;
	int boolean;
};

struct HksObject {
	unsigned int t;
	HksValue v;
};

// Relational operators the script runtime resolves through metamethods.
enum HksRelOp {
	M_LT = 0xE  // src: reasoned, "<"
};

HksObject* hkbInternal_hks_getrelhandler(HksObject* result, lua_State* s, const HksObject* a, const HksObject* b, int op,
						 const char* name);
HksObject hkbInternal_hks_call_meta_two(lua_State* s, const HksObject* func, const HksObject* a, const HksObject* b);
int hkbInternal_hks_compareString(const char* a, const char* b);
int hks_obj_lessthan(lua_State* s, const HksObject* a, const HksObject* b);

}  // namespace hkbInternal

extern const unsigned char string_14[];

// src: PC_PDB_2019 0x141a0b080
// Orders two script values: numbers and strings directly, everything else
// through the relational handler the value's metatable supplies.
int hkbInternal::hks_obj_lessthan(hkbInternal::lua_State* s, const hkbInternal::HksObject* a,
								  const hkbInternal::HksObject* b)
{
	using namespace hkbInternal;

	unsigned int type = a->t & 0xF;
	if (type != (b->t & 0xF) || type == 0)
		return 0;

	switch (type) {
	case 3:
		return a->v.number < b->v.number;
	case 4:
		return hkbInternal_hks_compareString((const char*)a->v.str, (const char*)b->v.str) < 0;
	}

	HksObject relHandler;
	__declspec(align(16)) HksObject func;
	memcpy(&func, hkbInternal_hks_getrelhandler(&relHandler, s, a, b, M_LT, (const char*)string_14), sizeof(func));
	HksObject value = hkbInternal_hks_call_meta_two(s, &func, a, b);
	return (value.t & 0xF) != 0 && ((value.t & 0xF) != 1 || value.v.native != 0);
}
}   // namespace ns_hkbInternal_hks_obj_lessthan

// @f4 0x141a0b1b0
namespace ns_hkbInternal_hks_obj_equal {
namespace hkbInternal
{
struct lua_State;

union HksValue
{
    void* ptr;
    int b;
    float n;
};

struct HksObject
{
    unsigned int t;
    HksValue v;
};

enum
{
    TNIL = 0,
    TBOOLEAN = 1,
    TNUMBER = 3,
    TYPE_MASK = 15
};

namespace hks
{
enum Metamethod { MM_EQ = 13 };
HksObject getcomphandler(lua_State* s, const HksObject* a, const HksObject* b, Metamethod method);
HksObject call_meta_two(lua_State* s, HksObject handler, const HksObject* a, const HksObject* b);
}

// Inferred name for the by-value nil test.
static inline bool isNil(HksObject obj)
{
    return (obj.t & TYPE_MASK) == TNIL;
}

// src: PC_PDB_2019 0x141a0b1b0
int hks_obj_equal(lua_State* s, const HksObject* a, const HksObject* b)
{
    int equal = 0;
    unsigned int type = a->t & TYPE_MASK;
    if (type == (b->t & TYPE_MASK))
    {
        switch (type)
        {
        case TNIL:
            equal = 1;
            break;
        case TBOOLEAN:
            equal = a->v.b == b->v.b;
            break;
        case TNUMBER:
            equal = a->v.n == b->v.n;
            break;
        default:
            equal = a->v.ptr == b->v.ptr;
        }
    }
    if (equal)
        return 1;

    const HksObject handler = hks::getcomphandler(s, a, b, hks::MM_EQ);
    if (isNil(handler))
        return 0;

    HksObject result = hks::call_meta_two(s, handler, a, b);
    unsigned int resultType = result.t & TYPE_MASK;
    return resultType != TNIL && (resultType != TBOOLEAN || result.v.b);
}
}
}   // namespace ns_hkbInternal_hks_obj_equal

// @f4 0x141a0b2a0
namespace ns_hkbInternal_hks_obj_rawequal {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?hks_obj_rawequal@hkbInternal@@YAHPEAUlua_State@1@PEBUHksObject@1@1@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -Gd -TP
// source: Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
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
namespace hkbInternal {
	enum HksBytecodeEndianness {};
}
namespace hkbInternal {
	enum HksBytecodeSharingMode {};
}
namespace hkbInternal {
	enum HksError {};
}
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
namespace hkbInternal {
	int hks_obj_rawequal(hkbInternal::lua_State * s, hkbInternal::HksObject const * a, hkbInternal::HksObject const * b);
}
// ref: Lua 5.1.5 lapi.c lua_rawequal / luaO_rawequalObj (MIT), the base of Havok Script
namespace hkbInternal {
int hks_obj_rawequal(lua_State* s, const HksObject* a, const HksObject* b)
{
    int result;
    unsigned int ta = a->t & 0xf;
    if (ta != (b->t & 0xf))
        result = 0;
    else
    {
        switch (ta)
        {
        case 0:
            result = 1;
            break;
        case 1:
            result = a->v.boolean == b->v.boolean;
            break;
        case 3:
            if (a->v.number == b->v.number)
                result = 1;
            else
                result = 0;
            break;
        default:
            result = a->v.ptr == b->v.ptr;
            break;
        }
    }
    return result;
}
}
}   // namespace ns_hkbInternal_hks_obj_rawequal

// @f4 0x141a383e0
namespace ns_hkbInternal_hks_base_tonumber {
// src: PC_PDB_2019 0x141a383e0
// hkbInternal::hks::base_tonumber (lib-base.cpp), ref: Lua 5.1.5 lbaselib.c luaB_tonumber (MIT), the base of Havok Script
namespace hkbInternal {
    struct HksObject { unsigned int t; unsigned int pad; union { float number; void* ptr; } v; };
    struct ApiStack { HksObject* top; HksObject* base; HksObject* alloc_top; HksObject* bottom; };
    struct lua_State { char pad[0x48]; ApiStack m_apistack; };
    void luaL_checkany(hkbInternal::lua_State * s, int narg);
    int luaL_optinteger(hkbInternal::lua_State * s, int narg, int d);
    float hks_obj_tonumber(hkbInternal::lua_State * s, hkbInternal::HksObject const * obj);
    int hks_obj_isnumber(hkbInternal::lua_State * s, hkbInternal::HksObject const * x);
    char const * luaL_checklstring(hkbInternal::lua_State * s, int narg, unsigned __int64 * l);
    void luaL_argcheck(hkbInternal::lua_State * s, int cond, int narg, char const * extramsg);
}
namespace hkbInternal { namespace hks {
inline int hkl_type(lua_State* s)
{
    HksObject* o = s->m_apistack.base;
    if (o >= s->m_apistack.top)
        return -1;
    return o->t & 0xf;
}
inline float hkl_tonumber(lua_State* s)
{
    HksObject* o = s->m_apistack.base;
    if (o >= s->m_apistack.top)
        return 0.0f;
    return hks_obj_tonumber(s, o);
}
int base_tonumber(lua_State* s)
{
    luaL_checkany(s, 1);
    int base = luaL_optinteger(s, 2, 10);
    HksObject* newTop = s->m_apistack.base + 1;
    for (HksObject* t = s->m_apistack.top; t < newTop; ++t)
        t->t = 0;
    s->m_apistack.top = newTop;
    if (base == 10)
    {
        if (hkl_type(s) == 3)
            return 1;
        float n = hkl_tonumber(s);
        if (n == 0.0f)
        {
            if (!(s->m_apistack.base < s->m_apistack.top && hks_obj_isnumber(s, s->m_apistack.base)))
                goto pushnil;
        }
        {
            HksObject* top = s->m_apistack.top;
            top->v.number = n;
            top->t = 3;
            s->m_apistack.top = top + 1;
            return 1;
        }
    }
    else
    {
        const char* s1 = luaL_checklstring(s, 1, 0);
        luaL_argcheck(s, (unsigned)(base - 2) <= 34u, 2, "base out of range");
        char* s2;
        unsigned long n = strtoul(s1, &s2, base);
        if (s1 != s2)
        {
            while (isspace(*s2))
                s2++;
            if (*s2 == 0)
            {
                HksObject* top = s->m_apistack.top;
                top->t = 3;
                top->v.number = (float)n;
                s->m_apistack.top = top + 1;
                return 1;
            }
        }
    }
pushnil:
    HksObject* nilTop = s->m_apistack.top;
    nilTop->t = 0;
    s->m_apistack.top = nilTop + 1;
    return 1;
}
}}
}   // namespace ns_hkbInternal_hks_base_tonumber

// @f4 0x141a3c680
namespace ns_hkbInternal_hks_math_random {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkbInternal::hks::math_random (0x141a3c680, 395 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?math_random@hks@hkbInternal@@YAHPEAUlua_State@2@@Z
// signature:  int __cdecl hkbInternal::hks::math_random(struct hkbInternal::lua_State *)
// params:     hkbInternal::lua_State * s
// locals:     (none)  (names only: the PDB facts carry no local types)
// inlined:    (none recorded)
// callee:     0x141a0f620 hkbInternal::luaL_checkinteger
// callee:     0x141a0f440 hkbInternal::luaL_argcheck
// lines:      22 statement groups from the dev PDB line table (1.10.155 rva 0x1a3c670, relocations only)
//   +0x00..+0x0d lib-math.cpp:223  4 ins  INLINED from lib-math.cpp
//   +0x0e..+0x13 lib-math.cpp:227  1 ins  calls qword ptr [rip -> __imp_rand]  INLINED from lib-math.cpp
//   +0x14..+0x17 lib-math.cpp:229  1 ins  INLINED from lib-math.cpp
//   +0x18..+0x25 lib-math.cpp:227  4 ins  INLINED from lib-math.cpp
//   +0x26..+0x2c lib-math.cpp:229  2 ins  INLINED from lib-math.cpp
//   +0x2d..+0x32 lib-math.cpp:227  2 ins  INLINED from lib-math.cpp
//   +0x33..+0x36 lib-math.cpp:229  1 ins  INLINED from lib-math.cpp
//   +0x37..+0x56 lib-math.cpp:227  7 ins  INLINED from lib-math.cpp
//   +0x57..+0x5a lib-math.cpp:231  2 ins  INLINED from lib-math.cpp
//   +0x5b..+0x6d lib-math.cpp:233  4 ins  INLINED from lib-math.cpp
//   +0x6e..+0x72 lib-math.cpp:250  1 ins  INLINED from lib-math.cpp
//   +0x73..+0x88 lib-math.cpp:251  5 ins  INLINED from lib-math.cpp
//   +0x89..+0x8d lib-math.cpp:235  2 ins  INLINED from lib-math.cpp
//   +0x8e..+0x97 lib-math.cpp:237  3 ins  calls ?luaL_checkinteger@hkbInternal@@YAHPEAUlua_State@1@H@Z  INLINED from lib-math.cpp
//   +0x98..+0xc5 lib-math.cpp:238  10 ins  calls ?luaL_argcheck@hkbInternal@@YAXPEAUlua_State@1@HHPEBD@Z  INLINED from lib-math.cpp
//   +0xc6..+0xc7 lib-math.cpp:239  1 ins  INLINED from lib-math.cpp
//   +0xc8..+0xd0 lib-math.cpp:241  2 ins  INLINED from lib-math.cpp
//   +0xd1..+0xdd lib-math.cpp:243  3 ins  calls ?luaL_checkinteger@hkbInternal@@YAHPEAUlua_State@1@H@Z  INLINED from lib-math.cpp
//   +0xde..+0xf3 lib-math.cpp:244  5 ins  calls ?luaL_checkinteger@hkbInternal@@YAHPEAUlua_State@1@H@Z  INLINED from lib-math.cpp
//   +0xf4..+0x118 lib-math.cpp:246  9 ins  calls ?luaL_argcheck@hkbInternal@@YAXPEAUlua_State@1@HHPEBD@Z  INLINED from lib-math.cpp
//   +0x119..+0x17a lib-math.cpp:247  24 ins  INLINED from lib-math.cpp
//   +0x17b..+0x18a lib-math.cpp:251  5 ins  INLINED from lib-math.cpp
// statement order: 223 227 229 227 229 227 229 227 231 233 250 251 235 237 238 239 241 243 244 246 247 251
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkbScriptInternal.obj  (module hkbScriptInternal.obj, compiler 17.0.60610.1, build_diff relocations only, tier high)
// source:     Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH _UNICODE UNICODE
// types:      34 defined here, 9 forward-declared, 7 enums
// packed:     hkbInternal::hks::HksClosure::MethodCache (pshpack1.h, library L0769)
// enums:      hkbInternal::HksBytecodeEndianness, hkbInternal::HksBytecodeSharingMode, hkbInternal::HksCompilerSettings::BytecodeSharingFormat, hkbInternal::HksCompilerSettings::IntLiteralOptions, hkbInternal::HksError, hkbInternal::hks::MemoryManager::ChunkColor, hkbInternal::lua_State::Status (no class record: taken as enums, 4 bytes; enumerators not in the facts)
// Every field below is at its PDB offset; the checks at the end generate no code.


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
namespace hkbInternal {
    enum HksBytecodeEndianness {};   // enumerators are not in the PDB facts
}
namespace hkbInternal {
    enum HksBytecodeSharingMode {};   // enumerators are not in the PDB facts
}
namespace hkbInternal {
    enum HksError {};   // enumerators are not in the PDB facts
}
namespace hkbInternal {
    // Havok/script/vm/virtualmachine/vm-types.h:241  (size 0x8)
    union HksValue
    {
        union   // fields that share offset 0x0 in the PDB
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
    // Havok/script/vm/virtualmachine/vm-types.h:268  (size 0x10)
    struct HksObject
    {
        unsigned int t;   // 0x0
        hkbInternal::HksValue v;   // 0x8
    };
}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/state.h:64  (size 0x20)
    struct ApiStack
    {
        hkbInternal::HksObject* top;   // 0x0
        hkbInternal::HksObject* base;   // 0x8
        hkbInternal::HksObject* alloc_top;   // 0x10
        hkbInternal::HksObject* bottom;   // 0x18
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/kernel/callstack.h:16  (size 0x30)
    class CallStack
    {
    public:
        struct ActivationRecord;
        // Havok/script/vm/virtualmachine/kernel/callstack.h:33  (size 0x18)
        struct ActivationRecord
        {
            hkbInternal::HksObject* m_base;   // 0x0
            const hkbInternal::hksInstruction* m_returnAddress;   // 0x8
            short m_tailCallDepth;   // 0x10
            short m_numVarargs;   // 0x12
            int m_numExpectedReturns;   // 0x14
        };
        hkbInternal::hks::CallStack::ActivationRecord* m_records;   // 0x0
        hkbInternal::hks::CallStack::ActivationRecord* m_lastrecord;   // 0x8
        hkbInternal::hks::CallStack::ActivationRecord* m_current;   // 0x10
        const hkbInternal::hksInstruction* m_current_lua_pc;   // 0x18
        const hkbInternal::hksInstruction* m_hook_return_addr;   // 0x20
        int m_hook_level;   // 0x28
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/memory/memorychunk.h:23  (size 0x8)
    class GenericChunkHeader
    {
    public:
        unsigned __int64 m_flags;   // 0x0
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/memory/memorychunk.h:93  (size 0x10)
    class ChunkHeader : public hkbInternal::hks::GenericChunkHeader
    {
    public:
        hkbInternal::hks::ChunkHeader* m_next;   // 0x8
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/state.h:93  (size 0x20)
    struct DebugHook
    {
        void* m_callback;   // 0x0; function pointer of unrecorded signature
        int m_mask;   // 0x8
        int m_count;   // 0xc
        int m_counter;   // 0x10
        bool m_inuse;   // 0x14
        const hkbInternal::hksInstruction* m_prevPC;   // 0x18
    };
}}
namespace hkbInternal {
    // Havok/script/vm/virtualmachine/state.h:273  (size 0xe8)
    struct lua_State : public hkbInternal::hks::ChunkHeader
    {
        enum Status {};   // enumerators are not in the PDB facts
        hkbInternal::hks::HksGlobal* m_global;   // 0x10
        hkbInternal::hks::CallStack m_callStack;   // 0x18
        hkbInternal::hks::ApiStack m_apistack;   // 0x48
        hkbInternal::hks::UpValue* pending;   // 0x68
        hkbInternal::HksObject globals;   // 0x70
        hkbInternal::HksObject m_cEnv;   // 0x80
        hkbInternal::hks::CallSite* m_callsites;   // 0x90
        int m_numberOfCCalls;   // 0x98
        void* m_context;   // 0xa0
        hkbInternal::hks::InternString* m_name;   // 0xa8
        hkbInternal::lua_State* m_next;   // 0xb0
        hkbInternal::lua_State* m_nextStateStack;   // 0xb8
        hkbInternal::lua_State::Status m_status;   // 0xc0
        hkbInternal::HksError m_error;   // 0xc4
        hkbInternal::hks::DebugHook m_debugHook;   // 0xc8
    };
}
namespace hkbInternal {
    // Havok/script/vm/virtualmachine/hksextendedapi.h:123  (size 0x28)
    struct HksCompilerSettings
    {
        enum BytecodeSharingFormat {};   // enumerators are not in the PDB facts
        enum IntLiteralOptions {};   // enumerators are not in the PDB facts
        int m_emitStructCode;   // 0x0
        const char** m_stripNames;   // 0x8
        int m_emitGlobalMemoization;   // 0x10
        int _m_isHksGlobalMemoTestingMode;   // 0x14
        hkbInternal::HksCompilerSettings::BytecodeSharingFormat m_bytecodeSharingFormat;   // 0x18
        hkbInternal::HksCompilerSettings::IntLiteralOptions m_enableIntLiterals;   // 0x1c
        void* m_debugMap;   // 0x20; function pointer of unrecorded signature
    };
}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/memory/memorychunk.h:113  (size 0x10)
    class ChunkList
    {
    public:
        hkbInternal::hks::ChunkHeader m_head;   // 0x0
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/memory/garbagecollectorweights.h:50  (size 0x30)
    struct HksGcWeights
    {
        int m_removeString;   // 0x0
        int m_finalizeUserdataNoMM;   // 0x4
        int m_finalizeUserdataGcMM;   // 0x8
        int m_cleanCoroutine;   // 0xc
        int m_removeWeak;   // 0x10
        int m_markObject;   // 0x14
        int m_traverseString;   // 0x18
        int m_traverseUserdata;   // 0x1c
        int m_traverseCoroutine;   // 0x20
        int m_traverseWeakTable;   // 0x24
        int m_freeChunk;   // 0x28
        int m_sweepTraverse;   // 0x2c
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/memory/garbagecollector.h:209  (size 0x150)
    class GarbageCollector
    {
    public:
        struct GreyStack;
        struct RemarkStack;
        struct ResumeStack;
        struct WeakStack;
        // Havok/script/vm/virtualmachine/memory/garbagecollector.h:230  (size 0x10)
        struct ResumeStack
        {
            hkbInternal::hks::ResumeData_Entry* m_storage;   // 0x0
            int m_numEntries;   // 0x8
            unsigned int m_numAllocated;   // 0xc
        };
        // Havok/script/vm/virtualmachine/memory/garbagecollector.h:245  (size 0x18)
        struct GreyStack
        {
            hkbInternal::HksObject* m_storage;   // 0x0
            unsigned __int64 m_numEntries;   // 0x8
            unsigned __int64 m_numAllocated;   // 0x10
        };
        // Havok/script/vm/virtualmachine/memory/garbagecollector.h:258  (size 0x18)
        struct RemarkStack
        {
            hkbInternal::hks::HashTable** m_storage;   // 0x0
            unsigned __int64 m_numAllocated;   // 0x8
            unsigned __int64 m_numEntries;   // 0x10
        };
        // Havok/script/vm/virtualmachine/memory/garbagecollector.h:219  (size 0x10)
        struct WeakStack
        {
            hkbInternal::hks::WeakStack_Entry* m_storage;   // 0x0
            int m_numEntries;   // 0x8
            unsigned int m_numAllocated;   // 0xc
        };
        int m_target;   // 0x0
        int m_stepsLeft;   // 0x4
        int m_stepLimit;   // 0x8
        hkbInternal::hks::HksGcWeights m_costs;   // 0xc
        int m_unit;   // 0x3c
        _SETJMP_FLOAT128 (*m_jumpPoint)[16];   // 0x40
        hkbInternal::lua_State* m_mainState;   // 0x48
        hkbInternal::lua_State* m_finalizerState;   // 0x50
        hkbInternal::hks::MemoryManager* m_memory;   // 0x58
        int m_phase;   // 0x60
        hkbInternal::hks::GarbageCollector::ResumeStack m_resumeStack;   // 0x68
        hkbInternal::hks::GarbageCollector::GreyStack m_greyStack;   // 0x78
        hkbInternal::hks::GarbageCollector::RemarkStack m_remarkStack;   // 0x90
        hkbInternal::hks::GarbageCollector::WeakStack m_weakStack;   // 0xa8
        int m_finalizing;   // 0xb8
        hkbInternal::HksObject m_safeTableValue;   // 0xc0
        hkbInternal::lua_State* m_startOfStateStackList;   // 0xd0
        hkbInternal::lua_State* m_endOfStateStackList;   // 0xd8
        hkbInternal::lua_State* m_currentState;   // 0xe0
        hkbInternal::HksObject m_safeValue;   // 0xe8
        void* m_compiler;   // 0xf8
        void* m_bytecodeReader;   // 0x100
        void* m_bytecodeWriter;   // 0x108
        int m_pauseMultiplier;   // 0x110
        int m_stepMultiplier;   // 0x114
        bool m_stopped;   // 0x118
        void* m_gcPolicy;   // 0x120; function pointer of unrecorded signature
        unsigned __int64 m_pauseTriggerMemoryUsage;   // 0x128
        int m_stepTriggerCountdown;   // 0x130
        unsigned int m_stringTableIndex;   // 0x134
        unsigned int m_stringTableSize;   // 0x138
        hkbInternal::hks::UserData* m_lastBlackUD;   // 0x140
        hkbInternal::hks::UserData* m_activeUD;   // 0x148
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/memory/memorymanager.h:24  (size 0x58)
    class MemoryManager
    {
    public:
        enum ChunkColor {};   // enumerators are not in the PDB facts
        void* m_allocator;   // 0x0; function pointer of unrecorded signature
        void* m_allocatorUd;   // 0x8
        hkbInternal::hks::MemoryManager::ChunkColor m_chunkColor;   // 0x10
        unsigned __int64 m_used;   // 0x18
        unsigned __int64 m_highwatermark;   // 0x20
        hkbInternal::hks::ChunkList m_allocationList;   // 0x28
        hkbInternal::hks::ChunkList m_sweepList;   // 0x38
        hkbInternal::hks::ChunkHeader* m_lastKeptChunk;   // 0x48
        hkbInternal::lua_State* m_state;   // 0x50
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/state.h:168  (size 0x10)
    struct ProtoList
    {
        hkbInternal::hks::StructProto** m_protoList;   // 0x0
        unsigned short m_protoSize;   // 0x8
        unsigned short m_protoAllocSize;   // 0xa
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/state.h:121  (size 0xb0)
    struct RuntimeProfileData
    {
        struct Stats;
        // Havok/script/vm/virtualmachine/state.h:123  (size 0x50)
        struct Stats
        {
            unsigned __int64 hksTime;   // 0x0
            unsigned __int64 callbackTime;   // 0x8
            unsigned __int64 gcTime;   // 0x10
            unsigned __int64 cFinalizerTime;   // 0x18
            unsigned __int64 compilerTime;   // 0x20
            unsigned int hkssTimeSamples;   // 0x28
            unsigned int callbackTimeSamples;   // 0x2c
            unsigned int gcTimeSamples;   // 0x30
            unsigned int compilerTimeSamples;   // 0x34
            unsigned int num_newuserdata;   // 0x38
            unsigned int num_tablerehash;   // 0x3c
            unsigned int num_pushstring;   // 0x40
            unsigned int num_pushcfunction;   // 0x44
            unsigned int num_newtables;   // 0x48
        };
        __int64 stackDepth;   // 0x0
        __int64 callbackDepth;   // 0x8
        unsigned __int64 lastTimer;   // 0x10
        hkbInternal::hks::RuntimeProfileData::Stats frameStats;   // 0x18
        unsigned __int64 gcStartTime;   // 0x68
        unsigned __int64 finalizerStartTime;   // 0x70
        unsigned __int64 compilerStartTime;   // 0x78
        unsigned __int64 compilerStartGCTime;   // 0x80
        unsigned __int64 compilerStartGCFinalizerTime;   // 0x88
        unsigned __int64 compilerCallbackStartTime;   // 0x90
        __int64 compilerDepth;   // 0x98
        void* outFile;   // 0xa0
        hkbInternal::lua_State* rootState;   // 0xa8
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/string/staticstring.h:76  (size 0x290)
    class StaticStringCache
    {
    public:
        hkbInternal::HksObject m_objects[41];   // 0x0
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/string/internstring.h:158  (size 0x18)
    class StringTable
    {
    public:
        hkbInternal::hks::InternString** m_data;   // 0x0
        unsigned int m_count;   // 0x8
        unsigned int m_mask;   // 0xc
        hkbInternal::hks::StringPinner* m_pinnedStrings;   // 0x10
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/state.h:176  (size 0x5a8)
    struct HksGlobal
    {
        hkbInternal::hks::MemoryManager m_memory;   // 0x0
        hkbInternal::hks::GarbageCollector m_collector;   // 0x58
        hkbInternal::hks::StringTable m_stringTable;   // 0x1a8
        hkbInternal::HksBytecodeSharingMode m_bytecodeSharingMode;   // 0x1c0
        unsigned int m_tableVersionInitializer;   // 0x1c4
        hkbInternal::HksObject m_registry;   // 0x1c8
        hkbInternal::hks::ProtoList m_protoList;   // 0x1d8
        hkbInternal::hks::HashTable* m_structProtoByName;   // 0x1e8
        hkbInternal::hks::ChunkList m_userDataList;   // 0x1f0
        hkbInternal::lua_State* m_root;   // 0x200
        hkbInternal::hks::StaticStringCache m_staticStringCache;   // 0x208
        hkbInternal::hks::DebugInstance* m_debugger;   // 0x498
        void* m_profiler;   // 0x4a0
        hkbInternal::hks::RuntimeProfileData m_runProfilerData;   // 0x4a8
        hkbInternal::HksCompilerSettings m_compilerSettings;   // 0x558
        void* m_panicFunction;   // 0x580; function pointer of unrecorded signature
        hkbInternal::LuaPlus::LuaObject* m_luaplusObjectList;   // 0x588
        int m_heapAssertionFrequency;   // 0x590
        int m_heapAssertionCount;   // 0x594
        void* m_logFunction;   // 0x598; function pointer of unrecorded signature
        hkbInternal::HksBytecodeEndianness m_bytecodeDumpEndianness;   // 0x5a0
    };
}}
namespace hkbInternal {
    // Havok/script/vm/virtualmachine/vm-types.h:167  (size 0x4)
    struct hksInstruction
    {
        unsigned int code;   // 0x0
    };
}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/kernel/upvalue.h:13  (size 0x30)
    class UpValue : public hkbInternal::hks::ChunkHeader
    {
    public:
        hkbInternal::HksObject m_storage;   // 0x10
        hkbInternal::HksObject* loc;   // 0x20
        hkbInternal::hks::UpValue* m_next;   // 0x28
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/kernel/closure.h:17  (size 0x40)
    struct cclosure : public hkbInternal::hks::ChunkHeader
    {
        void* m_function;   // 0x10; function pointer of unrecorded signature
        hkbInternal::hks::HashTable* m_env;   // 0x18
        short m_numUpvalues;   // 0x20
        short m_flags;   // 0x22
        hkbInternal::hks::InternString* m_name;   // 0x28
        hkbInternal::HksObject m_upvalues[1];   // 0x30
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/kernel/closure.h:112  (size 0x40)
    struct HksClosure : public hkbInternal::hks::ChunkHeader
    {
        struct MethodCache;
        // Havok/script/vm/virtualmachine/kernel/closure.h:137  (size 0x14)
        struct MethodCache
        {
            const hkbInternal::HksObject* consts;   // 0x0
            const hkbInternal::hksInstruction* inst;   // 0x8
            unsigned short m_numRegisters;   // 0x10
            unsigned char m_flags;   // 0x12
            unsigned char num_params;   // 0x13
        };
        hkbInternal::hks::Method* m_method;   // 0x10
        hkbInternal::hks::HashTable* m_env;   // 0x18
        unsigned char m_mayHaveUpvalues;   // 0x20
        hkbInternal::hks::HksClosure::MethodCache m_cache;   // 0x21
        hkbInternal::hks::UpValue* m_upvalues[1];   // 0x38
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/userdata.h:26  (size 0x28)
    struct UserData : public hkbInternal::hks::ChunkHeader
    {
        hkbInternal::hks::HashTable* m_env;   // 0x10
        hkbInternal::hks::Metatable* m_meta;   // 0x18
        char m_data[8];   // 0x20
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/kstable/table.h:19  (size 0x48)
    struct HashTable : public hkbInternal::hks::ChunkHeader
    {
        class Node;
        hkbInternal::hks::Metatable* m_meta;   // 0x10
        unsigned int m_version;   // 0x18
        unsigned int m_mask;   // 0x1c
        hkbInternal::hks::HashTable::Node* m_hashPart;   // 0x20
        hkbInternal::HksObject* m_arrayPart;   // 0x28
        unsigned int m_arraySize;   // 0x30
        hkbInternal::hks::HashTable::Node* m_freeNode;   // 0x38
        hkbInternal::hks::HashTable::Node* m_lastNode;   // 0x40
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/hksstruct.h:380  (size 0x20)
    class StructInst : public hkbInternal::hks::ChunkHeader
    {
    public:
        hkbInternal::HksValue m_slotStorage[2];   // 0x10
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/string/internstring.h:39  (size 0x38)
    class InternString : public hkbInternal::hks::GenericChunkHeader
    {
    public:
        unsigned __int64 m_lengthbits;   // 0x8
        unsigned int m_hash;   // 0x10
        char m_data[30];   // 0x14
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/state.h:33  (size 0x110)
    struct CallSite
    {
        _SETJMP_FLOAT128 m_jumpBuffer[16];   // 0x0
        hkbInternal::hks::CallSite* m_prev;   // 0x100
        unsigned char pad_0108[0x8];
    };
}}
namespace hkbInternal { namespace hks {
    int math_random(hkbInternal::lua_State * s);   // the target
}}
namespace hkbInternal {
    int luaL_checkinteger(hkbInternal::lua_State * s, int narg);   // callee 0x141a0f620
}
namespace hkbInternal {
    void luaL_argcheck(hkbInternal::lua_State * s, int cond, int narg, char const * extramsg);   // callee 0x141a0f440
}


namespace hkbInternal { namespace hks {
inline void hksPushNumber(hkbInternal::lua_State * s, float v)
{
    HksObject* t = s->m_apistack.top;
    t->v.number = v;
    t->t = 3;
    s->m_apistack.top = t + 1;
}
int math_random(hkbInternal::lua_State * s)
{
    float r = (float)(rand() % 32767) * (1.0f / 32767.0f);
    int n = (int)(s->m_apistack.top - s->m_apistack.base);
    if (n == 0)
    {
        hksPushNumber(s, r);
    }
    else if (n == 1)
    {
        float u = (float)luaL_checkinteger(s, 1);
        luaL_argcheck(s, 1.0f <= u, 1, "interval is empty");
        hksPushNumber(s, floorf(r * u) + 1.0f);
    }
    else if (n >= 2)
    {
        float l = (float)luaL_checkinteger(s, 1);
        float u = (float)luaL_checkinteger(s, 2);
        luaL_argcheck(s, l <= u, 2, "interval is empty");
        hksPushNumber(s, floorf(r * (u - l + 1.0f)) + l);
    }
    return 1;
}
}}
}   // namespace ns_hkbInternal_hks_math_random

// @f4 0x141a3c850
namespace ns_hkbInternal_hks_math_abs {
// src: PC_PDB_2019 0x141a3c850
struct TValue { int type; int pad; float n; int pad2; };
struct lua_State { char pad[0x48]; TValue* top; };
float hkbInternal_luaL_checknumber(lua_State* L, int idx);
int hkbInternal_hks_math_abs(lua_State* L) {
    float x = hkbInternal_luaL_checknumber(L, 1);
    TValue* t = L->top;
    t->type = 3;
    t->n = fabsf(x);
    L->top = t + 1;
    return 1;
}
}   // namespace ns_hkbInternal_hks_math_abs

// @f4 0x141a3c9c0
namespace ns_hkbInternal_hks_math_ceil {
namespace hkbInternal {

struct TValue
{
    int tt;                 // 0x00
    int pad04;
    float number;           // 0x08
    int pad0c;
};

struct lua_State
{
    char pad00[0x48];
    TValue* top;            // 0x48
};

float luaL_checknumber(lua_State* L, int narg);

// src: PC_PDB_2019 0x141a3c9c0
int math_ceil(lua_State* s)
{
    float value = ceilf(luaL_checknumber(s, 1));
    TValue* top = s->top;
    top->tt = 3;
    top->number = value;
    s->top = top + 1;
    return 1;
}

}
}   // namespace ns_hkbInternal_hks_math_ceil

// @f4 0x141a3caf0
namespace ns_hkbInternal_hks_math_floor {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal {

struct StackValue
{
    uint32_t type;
    uint8_t unknown004[4];
    float number;
    uint8_t unknown00c[4];
};

struct lua_State
{
    uint8_t unknown000[0x48];
    StackValue* stack;
};

float luaL_checknumber(lua_State* state, int index);

}

int hkbInternal_hks_math_floor(hkbInternal::lua_State* state)
{
    float value = hkbInternal::luaL_checknumber(state, 1);
    float pushed = floorf(value);
    hkbInternal::StackValue* stack = state->stack;
    stack->type = 3;
    stack->number = pushed;
    state->stack = stack + 1;
    return 1;
}
}   // namespace ns_hkbInternal_hks_math_floor

// @f4 0x141a3cd20
namespace ns_hkbInternal_hks_math_sqrt {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)


namespace hkbInternal
{
struct StackValue
{
    uint32_t type;
    uint8_t unknown004[4];
    float number;
    uint8_t unknown00c[4];
};

struct lua_State
{
    uint8_t unknown000[0x48];
    StackValue* stack;
};

float luaL_checknumber(lua_State* state, int index);
}

int hkbInternal_hks_math_sqrt(hkbInternal::lua_State* state)
{
    float number = sqrtf(hkbInternal::luaL_checknumber(state, 1));
    hkbInternal::StackValue* stack = state->stack;
    stack->type = 3;
    stack->number = number;
    state->stack = stack + 1;
    return 1;
}
}   // namespace ns_hkbInternal_hks_math_sqrt

// @f4 0x141a45e20
namespace ns_hkbInternal_hks_operator_cast_outofline_hkbInternal_hks_OpcodeMod {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ??$operator_outofline@UOpcodeMod@hks@hkbInternal@@@hks@hkbInternal@@YA?AUHksObject@1@PEAUlua_State@1@U21@1PEBUhksInstruction@1@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -Gd -TP
// source: Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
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
namespace hkbInternal {
	enum HksBytecodeEndianness {};
}
namespace hkbInternal {
	enum HksBytecodeSharingMode {};
}
namespace hkbInternal {
	enum HksError {};
}
namespace hkbInternal { namespace hks {
	enum Metamethod {};
}}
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
	class InternString : public hkbInternal::hks::GenericChunkHeader
	{
	public:
		unsigned __int64 m_lengthbits;
		unsigned int m_hash;
		char m_data[30];
	};
}}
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
		void growApiStack(hkbInternal::lua_State * s, int extra);
		hkbInternal::hks::CallStack::ActivationRecord* m_records;
		hkbInternal::hks::CallStack::ActivationRecord* m_lastrecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_current;
		const hkbInternal::hksInstruction* m_current_lua_pc;
		const hkbInternal::hksInstruction* m_hook_return_addr;
		int m_hook_level;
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
namespace hkbInternal {
	struct hksInstruction
	{
		unsigned int code;
	};
}
namespace hkbInternal { namespace hks {
	int stringToNumber(char const * strptr, unsigned __int64 len, float & dd);
}}
namespace hkbInternal { namespace hks {
	void callBinaryHandler(hkbInternal::lua_State * s, hkbInternal::HksObject const * bv, hkbInternal::HksObject const * cv, hkbInternal::hks::Metamethod event, char const * op, hkbInternal::hksInstruction const * pc);
}}
namespace hkbInternal { namespace hks {
    inline HksObject hksx_number(float f)
    {
        HksObject r;
        r.v.number = f;
        r.t = 3;
        return r;
    }
    struct OpcodeMod {};
    extern const char* hkbInternal_hks_OpcodeMod_name;

    template<class Op>
    HksObject operator_outofline(lua_State* s, HksObject left, HksObject right, const hksInstruction* PC);

    template<class Op>
    HksObject operator_outofline(lua_State* s, HksObject left, HksObject right, const hksInstruction* PC)
    {
        float a;
        float b;
        float t1;
        if ((left.t & 0xf) == 3) {
            a = left.v.number;
        } else if ((left.t & 0xf) == 4 && stringToNumber(left.v.str->m_data, left.v.str->m_lengthbits & 0x3fffffffffffffffULL, t1)) {
            a = t1;
        } else {
            goto slow;
        }
        if ((right.t & 0xf) == 3) {
            b = right.v.number;
        } else if ((right.t & 0xf) == 4 && stringToNumber(right.v.str->m_data, right.v.str->m_lengthbits & 0x3fffffffffffffffULL, t1)) {
            b = t1;
        } else {
            goto slow;
        }
        {
            return hksx_number(a - floorf(a / b) * b);
        }
    slow:
        if (s->m_apistack.top + 3 > s->m_apistack.alloc_top)
            s->m_callStack.growApiStack(s, 3);
        callBinaryHandler(s, &left, &right, (Metamethod)7, hkbInternal_hks_OpcodeMod_name, PC);
        {
            HksObject r = s->m_apistack.top[-1];
            s->m_apistack.top = s->m_apistack.top - 1;
            return r;
        }
    }

    template HksObject operator_outofline<OpcodeMod>(lua_State* s, HksObject left, HksObject right, const hksInstruction* PC);
}}
}   // namespace ns_hkbInternal_hks_operator_cast_outofline_hkbInternal_hks_OpcodeMod
