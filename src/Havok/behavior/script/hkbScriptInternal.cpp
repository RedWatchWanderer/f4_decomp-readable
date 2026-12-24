// Functions of Havok/behavior/script/hkbScriptInternal in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <setjmp.h>
#include <stddef.h>
#include <limits.h>
#include <stdlib.h>
#include <new>
#include <stdarg.h>
#include <stdio.h>
#include <cstddef>
#include <cstdint>
#include <ctype.h>
#include <locale.h>

// @f4 0x141a02b20
namespace ns_hkbLuaBase_openLua {
extern "C" void hkbInternal_HksStateSettings_ctor(void* self);
extern "C" void* hkbInternal_hks_newstate(void* settings);
extern "C" char hkLuaMemoryCallback;

class hkbLuaBase
{
public:
    static void* openLua();
};

struct HksStateSettings
{
    char m_pad[8];
    void* m_callback;
    char m_rest[0x80];
};

// src: PC_PDB_2019 0x141a02b20
void* hkbLuaBase::openLua()
{
    HksStateSettings settings;
    hkbInternal_HksStateSettings_ctor(&settings);
    settings.m_callback = &hkLuaMemoryCallback;
    return hkbInternal_hks_newstate(&settings);
}
}   // namespace ns_hkbLuaBase_openLua

// @f4 0x141a02b60
namespace ns_hkbLuaBase_initDebugger {
class hkbLuaBase
{
public:
    static bool isLuaDebuggerConnected(void* vL);
};

// src: PC_PDB_2019 0x141a02b60
bool hkbLuaBase::isLuaDebuggerConnected(void* vL)
{
    return false;
}
}   // namespace ns_hkbLuaBase_initDebugger

// @f4 0x141a02b70
namespace ns_hkbLuaBase_closeLuaDebugger {
// src: PC_PDB_2019 0x141a02b70
struct hkbLuaBase
{
    static void closeLuaDebugger(void* vL);
};

// Closes the debugger session attached to the Lua state vL.
void hkbLuaBase::closeLuaDebugger(void* vL)
{
}
}   // namespace ns_hkbLuaBase_closeLuaDebugger

// @f4 0x141a02b80
namespace ns_hkbLuaBase_isLuaDebuggerConnected {
bool hkbLuaBase_isLuaDebuggerConnected()
{
    return false;
}
}   // namespace ns_hkbLuaBase_isLuaDebuggerConnected

// @f4 0x141a02b90
namespace ns_hkbLuaBase_getFileInfoFromFunction {
struct HksObject
{
    uint32_t type;
    uint32_t unk04;
    uint64_t value;
};

struct LuaState
{
    uint8_t unk00[0x48];
    HksObject* stack;
    uint8_t unk50[0x20];
    HksObject global;
};

struct LuaDebug
{
    uint8_t unk00[0x20];
    const char* source;
    uint8_t unk28[0x10];
    int line;
    uint8_t unk3c[0x214];
};

struct StringPtr
{
    void* data;
};

struct FileInfo
{
    StringPtr file;
    int line;
};

LuaState* hkbLuaBase_convertToLuaState(void* vL);
void hkbInternal_hksi_lua_pushlstring(LuaState* state, const char* text, uint64_t length);
HksObject hkbInternal_hks_obj_getfield(LuaState* state, HksObject object, HksObject key);
int hkbInternal_lua_getinfo(LuaState* state, const int32_t& level, LuaDebug* debug);
void hkStringPtr_operator_assign_char(StringPtr* destination, const char* source);

extern int32_t string_1730;

// src: PC_PDB_2019 0x141a02b90
int hkbLuaBase_getFileInfoFromFunction(void* vL, const char* functionName, FileInfo* result)
{
    LuaState* state = hkbLuaBase_convertToLuaState(vL);
    HksObject global = state->global;

    if (functionName == 0)
    {
        HksObject* top = state->stack;
        HksObject* newTop = top + 1;
        top->type = (uint32_t)(uintptr_t)functionName;
        state->stack = newTop;
    }
    else
    {
        hkbInternal_hksi_lua_pushlstring(state, functionName, strlen(functionName));
    }

    HksObject* stack = state->stack;
    HksObject key = stack[-1];
    HksObject field = hkbInternal_hks_obj_getfield(state, global, key);
    stack = state->stack;
    stack[-1] = field;

    LuaDebug debug;
    state->stack = stack;
    int status = hkbInternal_lua_getinfo(state, string_1730, &debug);
    if (status != 0)
    {
        hkStringPtr_operator_assign_char(&result->file, debug.source);
        result->line = debug.line;
    }
    return status;
}
}   // namespace ns_hkbLuaBase_getFileInfoFromFunction

// @f4 0x141a02c80
namespace ns_hkbLuaBase_convertToLuaState {
// src: PC_PDB_2019 0x141a02c80  static hkbInternal::lua_State* hkbLuaBase::convertToLuaState(void* luaState)
struct hkbLuaBase_convertToLuaState
{
    hkbLuaBase_convertToLuaState();
};

hkbLuaBase_convertToLuaState::hkbLuaBase_convertToLuaState()
{
}
}   // namespace ns_hkbLuaBase_convertToLuaState

// @f4 0x141a02c90
namespace ns_hkbLuaInterpreterCheck {
namespace hkbInternal {

enum HksObjectType
{
    TANY = -2,
    TNONE = -1,
    TNIL = 0,
    TBOOLEAN = 1,
    TLIGHTUSERDATA = 2,
    TNUMBER = 3,
    TSTRING = 4,
    TTABLE = 5,
    TFUNCTION = 6,
    TUSERDATA = 7,
    TTHREAD = 8,
    TIFUNCTION = 9,
    TCFUNCTION = 10,
    TUI64 = 11,
    TSTRUCT = 12,
    NUM_TYPE_OBJECTS = 14
};

struct lua_State;

namespace hks {
struct cclosure;
struct HksClosure;
struct HksGlobal;
struct HashTable;
struct InternString;
struct Metatable;
struct StructInst;
struct UpValue;
struct UserData;
}

union HksValue
{
    hks::cclosure* cClosure;
    hks::HksClosure* closure;
    hks::UserData* userData;
    hks::HashTable* table;
    hks::StructInst* tstruct;
    hks::InternString* str;
    lua_State* thread;
    void* ptr;
    float number;
    unsigned int native;
    int boolean;
};

struct HksObject
{
    unsigned int t;
    HksValue v;
};

namespace hks {

struct GenericChunkHeader
{
    unsigned __int64 m_flags;
};

struct ChunkHeader : GenericChunkHeader
{
    ChunkHeader* m_next;
};

struct UserData : ChunkHeader
{
    HashTable* m_env;
    Metatable* m_meta;
    char m_data[8];
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;
};

struct CallStack
{
    struct ActivationRecord;

    ActivationRecord* m_records;
    ActivationRecord* m_lastrecord;
    ActivationRecord* m_current;
    const void* m_current_lua_pc;
    const void* m_hook_return_addr;
    int m_hook_level;
};

}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
    hks::UpValue* pending;
    HksObject globals;
};

void hksi_lua_pushlstring(lua_State* s, const char* str, unsigned __int64 len);
HksObject hks_obj_getfield(lua_State* s, const HksObject object, const HksObject key);
int hksi_lua_error(lua_State* s);

}

namespace hkbLuaBase {

struct LuaOptions
{
    const char* m_functionName;
    const void* m_skeleton;
    const void* m_context;
    const void* m_handleEvent;
    void* m_generatorOutput;
    void* m_spatialQueryInterface;
    float m_timestep;
    int m_functionRef;
    unsigned int m_interpreterMagic;
};

}

static inline int isTopUserdata(hkbInternal::lua_State* s)
{
    const hkbInternal::HksObject* obj = s->m_apistack.top - 1;
    if (obj < s->m_apistack.base)
        return 0;
    unsigned int type = obj->t & 0xf;
    return type == hkbInternal::TUSERDATA || type == hkbInternal::TLIGHTUSERDATA;
}

static inline void* toTopUserdata(hkbInternal::lua_State* s)
{
    const hkbInternal::HksObject* obj = s->m_apistack.top - 1;
    if (obj < s->m_apistack.base)
        return 0;
    unsigned int type = obj->t & 0xf;
    if (type == hkbInternal::TUSERDATA)
        return obj->v.userData->m_data;
    if (type == hkbInternal::TLIGHTUSERDATA)
        return obj->v.ptr;
    return 0;
}

// src: PC_PDB_2019 0x141a02c90
void hkbLuaInterpreterCheck(hkbInternal::lua_State* s)
{
    using namespace hkbInternal;

    // Inlined hksi_lua_getglobal(s, "hkbSelf")
    HksObject globals = s->globals;
    hksi_lua_pushlstring(s, "hkbSelf", sizeof("hkbSelf") - 1);
    HksObject value = hks_obj_getfield(s, globals, *(s->m_apistack.top - 1));

    // Q14: __restrict on the popped stack pointer preserves the pop/push arithmetic in rax
    HksObject* __restrict popped = s->m_apistack.top;
    s->m_apistack.top = popped - 1;
    HksObject* dst = s->m_apistack.top;
    *dst = value;
    s->m_apistack.top = dst + 1;

    if (!isTopUserdata(s) || static_cast<const hkbLuaBase::LuaOptions*>(toTopUserdata(s))->m_interpreterMagic != 0x7344ee80u)
    {
        hksi_lua_pushlstring(s, "Cannot execute Lua here", sizeof("Cannot execute Lua here") - 1);
        hksi_lua_error(s);
    }

    --s->m_apistack.top;
}
}   // namespace ns_hkbLuaInterpreterCheck

// @f4 0x141a02d80
namespace ns_hkbInternal_HksCompilerSettings_ctor {
// src: PC_PDB_2019 0x141a02d80 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class function;

extern char hkbInternal_hks_identity_map[];

struct hkbInternal_HksCompilerSettings_BytecodeSharingF_8f57
{
    hkbInternal_HksCompilerSettings_BytecodeSharingF_8f57() : unk00(0) {}

    uint32_t unk00;   // 00
};

struct hkbInternal_HksCompilerSettings_IntLiteralOption_a585
{
    hkbInternal_HksCompilerSettings_IntLiteralOption_a585() : unk00(0) {}

    uint32_t unk00;   // 00
};

namespace hkbInternal {
class HksCompilerSettings
{
public:
    HksCompilerSettings();

    int m_emitStructCode;   // 00
    void* m_stripNames;   // 08 const char**
    int m_emitGlobalMemoization;   // 10
    int _m_isHksGlobalMemoTestingMode;   // 14
    hkbInternal_HksCompilerSettings_BytecodeSharingF_8f57 m_bytecodeSharingFormat;   // 18 hkbInternal::HksCompilerSettings::BytecodeSharingFormat
    hkbInternal_HksCompilerSettings_IntLiteralOption_a585 m_enableIntLiterals;   // 1C hkbInternal::HksCompilerSettings::IntLiteralOptions
    function* m_debugMap;   // 20
};
}


hkbInternal::HksCompilerSettings::HksCompilerSettings()
    : m_emitStructCode((int)0x1), m_stripNames(0), m_emitGlobalMemoization((int)0x1), _m_isHksGlobalMemoTestingMode(0), m_bytecodeSharingFormat(), m_enableIntLiterals(), m_debugMap((function*)hkbInternal_hks_identity_map)
{
}
}   // namespace ns_hkbInternal_HksCompilerSettings_ctor

// @f4 0x141a02db0
namespace ns_hkbInternal_HksCompilerSettings_setStrip {
// src: PC_PDB_2019 0x141a02db0
namespace hkbInternal {
class HksCompilerSettings {
public:
    void setStrip(char const * *);
};
}

void hkbInternal::HksCompilerSettings::setStrip(char const * * value)
{
    *reinterpret_cast<char const * **>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x8) = value;
}
}   // namespace ns_hkbInternal_HksCompilerSettings_setStrip

// @f4 0x141a02dc0
namespace ns_hkbInternal_HksCompilerSettings_getStripSize {
int64_t hkbInternal_HksCompilerSettings_getStripSize(int64_t argument1)
{
  int64_t *value1;
  int64_t value2;
  int64_t value3;

  value1 = *(int64_t **)(argument1 + 8);
  if (value1 == (int64_t *)0x0) {
    return 0;
  }
  value3 = 0;
  value2 = *value1;
  while (value2 != 0) {
    value1 = value1 + 1;
    value3 = value3 + 1;
    value2 = *value1;
  }
  return value3;
}
}   // namespace ns_hkbInternal_HksCompilerSettings_getStripSize

// @f4 0x141a02df0
namespace ns_hkbInternal_HksStateSettings_ctor {
struct Allocator;
void hkbInternal_HksCompilerSettings_ctor(Allocator* allocator) throw();
const Allocator* hkbInternal_HksStateSettings_getDefaultCompilerSettings() throw();
void hkbInternal_hks_defaultAllocator();
void hkbInternal_hksDefaultPanic();
// src: reasoned name
extern char hkbInternal_hksDefaultLogger[];

// src: reasoned name
struct Allocator {
    void* unknown000[5];
    Allocator() { hkbInternal_HksCompilerSettings_ctor(this); }
};

// A script state's settings.  src: string "Main State"
struct StateSettings {
    int32_t stackSize;
    int32_t callDepth;
    void (*allocate)();
    void* allocateContext;
    void (*free)();
    void* panic;
    const char* name;
    int32_t unknown030;
    int32_t unknown034;
    int32_t unknown038;
    char unknown03c[4];
    Allocator allocator;
    void* unknown068;
    int32_t unknown070;
    char unknown074[4];
    void* unknown078;
    int32_t unknown080;
    int32_t unknown084;
    int32_t unknown088;

    StateSettings();
};

StateSettings::StateSettings()
{
    allocate = hkbInternal_hks_defaultAllocator;
    allocateContext = 0;
    free = hkbInternal_hksDefaultPanic;
    stackSize = 100;
    panic = hkbInternal_hksDefaultLogger;
    callDepth = 10;
    unknown030 = 8;
    unknown034 = 8;
    unknown038 = 0x80;
    name = "Main State";
    unknown070 = -1;
    unknown068 = 0;
    allocator = *hkbInternal_HksStateSettings_getDefaultCompilerSettings();
    unknown078 = 0;
    unknown080 = 0;
    unknown084 = 1;
    unknown088 = 0x20;
}
}   // namespace ns_hkbInternal_HksStateSettings_ctor

// @f4 0x141a02ed0
namespace ns_hkbInternal_HksStateSettings_setDefaultCompilerSettings {
extern uint64_t hkbInternal_HksStateSettings_getDefaultCompilerSettings(void);

void hkbInternal_HksStateSettings_setDefaultCompilerSettings(uint64_t *argument1)
{
  uint64_t *value1;

  value1 = (uint64_t *)hkbInternal_HksStateSettings_getDefaultCompilerSettings();
  *value1 = *argument1;
  value1[1] = argument1[1];
  value1[2] = argument1[2];
  value1[3] = argument1[3];
  value1[4] = argument1[4];
  return;
}
}   // namespace ns_hkbInternal_HksStateSettings_setDefaultCompilerSettings

// @f4 0x141a02f10
namespace ns_hkbInternal_HksStateSettings_getDefaultCompilerSettings {
extern unsigned char s_defaultCompilerSettings[];

void* hkbInternal_HksStateSettings_getDefaultCompilerSettings()
{
    return s_defaultCompilerSettings;
}
}   // namespace ns_hkbInternal_HksStateSettings_getDefaultCompilerSettings

// @f4 0x141a02f20
namespace ns_hkbInternal_hks_seterrorfunction {
extern void* hksErrorFunction;

void hkbInternal_hks_seterrorfunction(void* apArg1)
{
    hksErrorFunction = apArg1;
}
}   // namespace ns_hkbInternal_hks_seterrorfunction

// @f4 0x141a02f30
namespace ns_hkbInternal_hks_geterrorfunction {
extern void* hksErrorFunction;

void* hkbInternal_hks_geterrorfunction()
{
    return hksErrorFunction;
}
}   // namespace ns_hkbInternal_hks_geterrorfunction

// @f4 0x141a02f40
namespace ns_hkbInternal_HksFixedHeapSettings_ctor {
extern void hkbInternal_hks_defaultAllocator();
extern uint8_t hkbInternal_hks_defaultOutOfMemory;
extern uint8_t hkbInternal_hks_defaultLowWarn;

struct InitObject
{
    uint64_t unk00;
    void* unk08;
    uint64_t unk10;
    void* unk18;
    uint32_t unk20;
    uint32_t unk24;
    void* unk28;
};

InitObject* hkbInternal_HksFixedHeapSettings_ctor(InitObject* object)
{
    object->unk00 = 0x200000;
    object->unk10 = 0;
    object->unk08 = (void*)&hkbInternal_hks_defaultAllocator;
    object->unk20 = 0x64;
    object->unk18 = &hkbInternal_hks_defaultOutOfMemory;
    object->unk28 = &hkbInternal_hks_defaultLowWarn;
    return object;
}
}   // namespace ns_hkbInternal_HksFixedHeapSettings_ctor

// @f4 0x141a02f90
namespace ns_hkbInternal_hks_fixedheapcreate {
typedef uint64_t (*Callback4R)(uint64_t, uint64_t, uint64_t, uint64_t);
extern uint64_t hkbInternal_hks_dlmalloc_hks_create_mspace_with_base(uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_fixedheapcreate(uint64_t *argument1)
{
  uint64_t value1;
  uint64_t value2;
  int64_t value3;

  value2 = ((Callback4R)(argument1[1]))((uint64_t)(argument1[2]), (uint64_t)(0), (uint64_t)(0), (uint64_t)(*argument1));
  value3 = hkbInternal_hks_dlmalloc_hks_create_mspace_with_base((uint64_t)(value2), (uint64_t)(*argument1), (uint64_t)(0));
  *(uint64_t *)(value3 + 0x390) = argument1[1];
  value1 = argument1[2];
  *(uint64_t *)(value3 + 0x3a0) = value2;
  *(uint64_t *)(value3 + 0x398) = value1;
  *(uint64_t *)(value3 + 0x3b8) = argument1[3];
  *(uint32_t *)(value3 + 0x3c0) = *(uint32_t *)(argument1 + 4);
  *(uint64_t *)(value3 + 0x3c8) = argument1[5];
  return;
}
}   // namespace ns_hkbInternal_hks_fixedheapcreate

// @f4 0x141a080b0
namespace ns_hkbInternal_hks_GarbageCollector_processInternList {
namespace hkbInternal {

struct HksObject
{
    unsigned int t;
    union { void* ptr; double n; } v;
};

namespace hks {

struct VisitData_Header;
struct StringEntry
{
    unsigned __int64 m_flags;       // 0x00
    unsigned __int64 m_header;      // 0x08

    bool IsFlagged() const { return ((unsigned int)m_flags & 1) != 0; }
    bool IsMarkedBit() const { return (m_header >> 62) & 1; }
};

struct StringTable;
}

struct lua_State;

namespace hks {

struct StringTable
{
    StringEntry** m_table;          // 0x00
    char pad08[4];
    unsigned int m_mask;            // 0x0c
    unsigned int removeItem(lua_State* L, unsigned int index);
};

}

struct GlobalState
{
    char pad00[0x1a8];
    hks::StringTable m_stringTable; // 0x1a8
};

struct lua_State
{
    char pad00[0x10];
    GlobalState* m_global;          // 0x10
};

namespace hks {

struct HksGcWeights
{
    int w0;                         // 0x0c
    char pad[0x18 - 4];
    int w6;                         // 0x24
    char pad2[0x30 - 0x18 - 4];
};

class GarbageCollector
{
public:
    void processInternList();
private:
    __declspec(noreturn) void yield(VisitData_Header* h);

    int m_target;                   // 0x00
    int m_stepsLeft;                // 0x04
    int m_stepLimit;                // 0x08
    HksGcWeights m_costs;           // 0x0c
    int m_unit;                     // 0x3c
    char pad40[8];
    lua_State* m_mainState;         // 0x48
    char pad50[0x134 - 0x50];
    unsigned int m_stringTableIndex;// 0x134
    unsigned int m_stringTableSize; // 0x138
};

// src: PC_PDB_2019 0x141a080b0
void GarbageCollector::processInternList()
{
    lua_State* L = m_mainState;
    StringTable& table = L->m_global->m_stringTable;
    unsigned int size = table.m_mask + 1;
    if (size != m_stringTableSize)
    {
        m_stringTableSize = size;
        m_stringTableIndex = 0;
    }
    unsigned int index = m_stringTableIndex;
    int stepsLeft = m_stepsLeft;
    while (index < size)
    {
        StringEntry* e = table.m_table[table.m_mask & index];
        if (!e || (e->m_header & 0x8000000000000000ULL))
        {
            index++;
            continue;
        }
        if (!e->IsFlagged() && !e->IsMarkedBit())
        {
            index = table.removeItem(L, index);
            stepsLeft -= m_costs.w0;
        }
        else
        {
            e->m_flags &= ~1ULL;
            index++;
        }
        stepsLeft -= m_costs.w6;
        m_stringTableIndex = index;
        if (stepsLeft < m_target)
            yield(0);
    }
    m_stepsLeft = stepsLeft;
    m_stringTableIndex = 0;
}

}
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_processInternList

// @f4 0x141a081b0
namespace ns_hkbInternal_hks_GarbageCollector_finalize {
namespace hkbInternal {

struct HksObject
{
    unsigned int t;         // 0x00
    union
    {
        void* ptr;
        double n;
    } v;                    // 0x08
};

struct lua_State;

namespace hks {

struct Metatable;
enum Metamethod { MM_GC = 15 };

struct ChunkHeader { char pad[16]; };

struct UserData : public ChunkHeader
{
    void* m_env;            // 0x10
    Metatable* m_meta;      // 0x18
    char m_data[8];         // 0x20
};

struct ApiStack
{
    HksObject* m_top;       // 0x00
    char pad08[0x20 - 8];
};

HksObject HKS_METATABLE_GET(const lua_State* s, Metatable* mt, Metamethod mm);

struct HksGcWeights
{
    int w0;
    int w1;
    int w2;
    char pad[48 - 12];
};

class GarbageCollector
{
public:
    int finalize(lua_State* s, UserData* ud);

    int m_target;           // 0x00
    int m_stepsLeft;        // 0x04
    int m_stepLimit;        // 0x08
    HksGcWeights m_costs;   // 0x0c
    int m_unit;             // 0x3c
    char pad40[8];          // 0x40
    lua_State* m_mainState; // 0x48
};

}

struct lua_State : public hks::ChunkHeader
{
    char pad10[8];
    char pad18[0x48 - 0x18];
    hks::ApiStack m_apistack;   // 0x48
};

void hksi_lua_call(lua_State* s, int nargs, int nresults);

inline bool isNil(HksObject o) { return (o.t & 0xf) == 0; }

// src: PC_PDB_2019 0x141a081b0
int hks::GarbageCollector::finalize(lua_State* s, UserData* ud)
{
    if (ud->m_meta)
    {
        HksObject gc = HKS_METATABLE_GET(m_mainState, ud->m_meta, MM_GC);
        if (!isNil(gc))
        {
            HksObject* top = s->m_apistack.m_top;
            top[0] = gc;
            HksObject self;
            self.t = 7;
            self.v.ptr = ud;
            top[1] = self;
            s->m_apistack.m_top = top + 2;
            hksi_lua_call(s, 1, 0);
            return m_costs.w2;
        }
    }
    return m_costs.w1;
}

}
}   // namespace ns_hkbInternal_hks_GarbageCollector_finalize

// @f4 0x141a08260
namespace ns_hkbInternal_hks_GarbageCollector_markMethod {
// src: PC_PDB_2019 0x141a08260  hkbInternal::hks::GarbageCollector::markMethod
namespace hkbInternal {
struct HksObject { unsigned int t; unsigned int pad; void* v; };
namespace hks {
class InternString;
struct LocalName { InternString* name; unsigned __int64 range; };
struct DebugInfo {
    char pad0[0x18];
    unsigned int nUpvals;
    InternString** upvals;
    InternString* source;
    InternString* name;
    unsigned int nLocals;
    LocalName* locals;
};
class Method;
class GarbageCollector {
public:
    static int markMethod(Method* m);
private:
    static int markInternString(InternString* s);
};
class Method {
public:
    unsigned __int64 flags;
    char pad0[0x28 - 8];
    unsigned int nConst;
    HksObject* consts;
    unsigned int nChildren;
    Method** children;
    DebugInfo* debug;
};
int GarbageCollector::markMethod(Method* m)
{
    m->flags |= 1;
    int r = 1;
    unsigned int i;
    if (m->debug) {
        if (m->debug->source) { markInternString(m->debug->source); r = 2; }
        if (m->debug->name) { markInternString(m->debug->name); ++r; }
        for (i = 0; i < m->debug->nLocals; ++i)
            markInternString(m->debug->locals[i].name);
        r += m->debug->nLocals;
        for (i = 0; i < m->debug->nUpvals; ++i)
            markInternString(m->debug->upvals[i]);
        r += m->debug->nUpvals;
    }
    for (i = 0; i < m->nConst; ++i) {
        HksObject* o = &m->consts[i];
        if ((o->t & 0xf) == 4) {
            markInternString((InternString*)o->v);
            ++r;
        }
    }
    for (i = 0; i < m->nChildren; ++i)
        r += markMethod(m->children[i]);
    return r;
}
}
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_markMethod

// @f4 0x141a08390
namespace ns_hkbInternal_hks_GarbageCollector_markGreyStack {
struct Item {
    uint64_t first;
    uint64_t* flags;
};

struct Manager {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    Item* items;
    uint64_t itemCount;
    uint64_t unk88;
    uint64_t** sorted;
    uint64_t unk98;
    uint64_t sortedCount;
};

extern "C" int hkbInternal_hks_remarkStackCompare(const void* a, const void* b);
extern "C" void (__cdecl *imp_qsort)(void* base, size_t count, size_t size, int (__cdecl *compare)(const void*, const void*));

void hkbInternal_hks_GarbageCollector_markTObject(Manager* self, Item* entry, int index, uint64_t param);
void hkbInternal_hks_GarbageCollector_markTable_extend(Manager* self, uint64_t* key, int index, uint64_t param);

void hkbInternal_hks_GarbageCollector_markGreyStack(Manager* self, uint64_t arg2)
{
    if (self->items != nullptr)
    {
        Item* item = self->items + self->itemCount - 1;
        while (item >= self->items)
        {
            Item entry;
            entry.first = item->first;
            uint64_t* flags = item->flags;
            *flags &= ~1ULL;
            --self->itemCount;
            entry.flags = flags;
            --item;
            hkbInternal_hks_GarbageCollector_markTObject(self, &entry, 0, arg2 - 1);
        }
    }

    if (self->sorted != nullptr && self->unk98 > 0)
    {
        imp_qsort(self->sorted, self->sortedCount, 8, hkbInternal_hks_remarkStackCompare);
        uint64_t** p = self->sorted + self->sortedCount - 1;
        while (p >= self->sorted)
        {
            uint64_t* key = *p;
            do
            {
                --self->sortedCount;
                --p;
            } while (p >= self->sorted && *p == key);
            *key &= ~1ULL;
            hkbInternal_hks_GarbageCollector_markTable_extend(self, key, 0, arg2 - 1);
        }
    }
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_markGreyStack

// @f4 0x141a084c0
namespace ns_hkbInternal_hks_GarbageCollector_markInternString {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal
{
namespace hks
{
struct InternString
{
    uint64_t unknown000;
    uint64_t unknown008;
};
}
}

int hkbInternal_hks_GarbageCollector_markInternString(hkbInternal::hks::InternString* object)
{
    if ((object->unknown008 & 0x8000000000000000ull) == 0)
    {
        uint32_t wasUnmarked = ~(uint32_t)object->unknown000 & 1;
        object->unknown000 |= 1;
        return wasUnmarked;
    }
    return 0;
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_markInternString

// @f4 0x141a084f0
namespace ns_hkbInternal_hks_GarbageCollector_markUserdata_extend {
namespace hkbInternal {
namespace hks {

struct HashTable;
struct Metatable;

struct ChunkHeader {
    union {
        uint64_t m_flags;
        struct {
            uint8_t m_marked : 1;
        };
    };
    uint64_t m_unk08;
};

struct UserData : ChunkHeader {
    HashTable* m_env;
    Metatable* m_meta;
    char m_data[8];
};

struct VisitData_Header {
    VisitData_Header* m_prev;
};

struct VisitData_Userdata : VisitData_Header {
    int m_type;
    UserData* m_userdata;
};

struct HksGcWeights {
    int m_weights[12];
};

class GarbageCollector {
public:
    void checkDepth(unsigned __int64 depthCount, VisitData_Header* visitData);

private:
    void markUserdata_extend(UserData* data, VisitData_Header* prev, unsigned __int64 depthCount);
    void markUserdata_common(UserData* data, VisitData_Userdata* visitData, unsigned __int64 depthCount);
    void markTable_extend(HashTable* table, VisitData_Header* prev, unsigned __int64 depthCount);
    __declspec(noreturn) void yield(VisitData_Header* visitData);

    int m_target;
    int m_stepsLeft;
    int m_stepLimit;
    HksGcWeights m_costs;
    int m_unit;
};

} // namespace hks
} // namespace hkbInternal

// src: PC_PDB_2019 0x141a084f0
void hkbInternal::hks::GarbageCollector::markUserdata_extend(UserData* data, VisitData_Header* prev, unsigned __int64 depthCount)
{
    if (!data->m_marked) {
        data->m_flags |= 1;
        m_stepsLeft -= m_costs.m_weights[5];
        VisitData_Userdata visitData;
        visitData.m_prev = prev;
        visitData.m_type = 7;
        visitData.m_userdata = data;
        if (data->m_env != NULL) {
            markTable_extend(data->m_env, &visitData, depthCount - 1);
        }
        if (m_stepsLeft < m_target) {
            yield(&visitData);
        }
        checkDepth(depthCount, &visitData);
        markUserdata_common(data, &visitData, depthCount);
    }
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_markUserdata_extend

// @f4 0x141a08590
namespace ns_hkbInternal_hks_GarbageCollector_markUserdata_common {
// src: PC_PDB_2019 0x141a08590

namespace hkbInternal
{
namespace hks
{
    struct HashTable;
    class StructInst;
    struct Metatable;
    struct VisitData_Header;
    struct VisitData_Userdata;

    // The allocation header every collectable userdata block starts with.
    struct ChunkHeader
    {
        uint64_t m_flags;   // 0x00
        uint64_t m_size;    // 0x08
    };

    // A userdata block: the header, its environment table, its metatable and the payload.
    struct UserData : ChunkHeader
    {
        HashTable* m_env;    // 0x10
        Metatable* m_meta;   // 0x18
        char m_data[8];      // 0x20
    };

    class GarbageCollector
    {
    private:
        void markUserdata_common(UserData* data, VisitData_Userdata* visitData, unsigned __int64 depthCount);
        void markTable_extend(HashTable* table, VisitData_Header* visitData, unsigned __int64 depthCount);
        void markStruct_extend(StructInst* inst, VisitData_Header* visitData, unsigned __int64 depthCount);
    };

    // Marks one userdata. The metatable pointer carries a tag in its low bit: a set bit means the
    // userdata's metatable is a struct instance, a clear bit means it is a hash table.
    void GarbageCollector::markUserdata_common(UserData* data, VisitData_Userdata* visitData, unsigned __int64 depthCount)
    {
        Metatable* meta = data->m_meta;
        if (!meta)
            return;

        --depthCount;

        if ((uintptr_t)meta & 1)
            markStruct_extend((StructInst*)((uintptr_t)meta & ~(uintptr_t)1), (VisitData_Header*)visitData, depthCount);
        else
            markTable_extend((HashTable*)meta, (VisitData_Header*)visitData, depthCount);
    }
}
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_markUserdata_common

// @f4 0x141a085c0
namespace ns_hkbInternal_hks_GarbageCollector_markState_extend {
struct State {
    union { uintptr_t markBits; unsigned char markByte; };
    char stackAndGlobals[0x60];
    void* pending;
    char environment[0x38];
    void* name;
    void* owner;
    State* next;
};
struct VisitHeader { VisitHeader* previous; };
struct StateVisit : VisitHeader {
    int type;
    State* state;
    int stage;
    void* pending;
};
void hkbInternal_hks_GarbageCollector_markInternString(void* name);
struct GarbageCollector {
    int target, stepsLeft;
    char costTable[0x18];
    int stateCost;
    char collectorState[0xac];
    State* head;
    State* tail;
    void hkbInternal_hks_GarbageCollector_checkDepth(size_t depth, VisitHeader*);
    void hkbInternal_hks_GarbageCollector_markState_common(State*, StateVisit*, size_t);
    __declspec(noreturn) void hkbInternal_hks_GarbageCollector_yield(VisitHeader*);
    void hkbInternal_hks_GarbageCollector_markState_extend(State*, VisitHeader*, size_t);
};
void GarbageCollector::hkbInternal_hks_GarbageCollector_markState_extend(State* state, VisitHeader* previous, size_t depth) {
    if (state->markByte & 1)
        return;
    state->markBits |= 1;
    StateVisit visit;
    visit.previous = previous;
    visit.type = 8;
    visit.state = state;
    visit.stage = 0;
    visit.pending = state->pending;
    stepsLeft -= stateCost;
    if (state->name) {
        hkbInternal_hks_GarbageCollector_markInternString(state->name);
        stepsLeft -= stateCost;
    }
    state->next = 0;
    if (head)
        tail->next = state;
    else
        head = state;
    tail = state;
    if (stepsLeft < target)
        hkbInternal_hks_GarbageCollector_yield(&visit);
    hkbInternal_hks_GarbageCollector_checkDepth(depth, &visit);
    hkbInternal_hks_GarbageCollector_markState_common(state, &visit, depth);
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_markState_extend

// @f4 0x141a086b0
namespace ns_hkbInternal_hks_GarbageCollector_markState_common {
typedef uint64_t code_t(...);


void hkbInternal_hks_GarbageCollector_markState_extend(int *a1,uint64_t * __restrict a2,uint64_t a3,int64_t a4);
void hkbInternal_hks_GarbageCollector_markTable_extend(uint64_t, uint64_t, uint64_t, uint64_t);
void hkbInternal_hks_GarbageCollector_markTObject(int *a1, uint32_t *a2, uint64_t, uint64_t);

void hkbInternal_hks_GarbageCollector_markState_common(int64_t a1,int64_t a2,int64_t a3,uint64_t a4)
{
  uint64_t *pu1;

  switch(*(int *)(0x18 + a3)) {
  case 0:
    pu1 = *(uint64_t **)(a3 + 0x20);
    while (pu1 != (uint64_t *)0x0) {
      *pu1 = *pu1 | 1;
      *(int *)(a1 + 4) = *(int *)(a1 + 4) - *(int32_t *)(a1 + 0x20);
      hkbInternal_hks_GarbageCollector_markTObject((int *)(a1),(uint32_t *)(pu1[4]),a3,-2 + a4);
      pu1 = (uint64_t *)pu1[5];
      *(uint64_t **)(0x20 + a3) = pu1;
    }
    *(uint32_t *)(a3 + 0x18) = 1;
  case 1:
    *(int32_t *)(a3 + 0x18) = 2;
    hkbInternal_hks_GarbageCollector_markTable_extend(a1,*(uint64_t *)(a2 + 0x78),a3,a4 + -1);
switchD_caseD_2:
    if (*(uint64_t *)(*(int64_t *)(a2 + 0x10) + 0x200) == a2) {
      *(uint32_t *)(a3 + 0x18) = 3;
      hkbInternal_hks_GarbageCollector_markTable_extend(a1,*(uint64_t *)(*(int64_t *)(0x10 + a2) + 0x1d0u),a3, a4 + -1);
switchD_caseD_3:
      *(uint32_t *)(a3 + 0x18) = 4;
      hkbInternal_hks_GarbageCollector_markTable_extend(a1,*(uint64_t *)(*(int64_t *)(0x10 + a2) + 0x1e8),a3, a4 + -1);
      goto switchD_caseD_4;
    }
    break;
  case 2:
    goto switchD_caseD_2;
  case 3:
    goto switchD_caseD_3;
  case 4:
switchD_caseD_4:
    *(uint32_t *)(0x18 + a3) = 5;
  case 5:
    if (*(int64_t *)(a1 + 0x50) != 0) {
      hkbInternal_hks_GarbageCollector_markState_extend((int *)(a1),(uint64_t *)(*(int64_t *)(a1 + 0x50)),a3,a4);
    }
    break;
  default:
    break;
  }
  return;
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_markState_common

// @f4 0x141a087f0
namespace ns_hkbInternal_hks_GarbageCollector_markStructProto {
struct Item {
    void* target;
    void* unk08;
    void* unk10;
};

struct Object {
    uint64_t count;
    uint64_t unk08;
    uint64_t unk10;
    void* first;
    Item items[1];
};

void hkbInternal_hks_GarbageCollector_markInternString(void* target);

void hkbInternal_hks_GarbageCollector_markStructProto(void* unused, Object* object)
{
    hkbInternal_hks_GarbageCollector_markInternString(object->first);
    for (uint64_t i = 0; i < object->count; ++i) {
        uint8_t index = (uint8_t)i;
        hkbInternal_hks_GarbageCollector_markInternString(object->items[index].target);
    }
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_markStructProto

// @f4 0x141a08840
namespace ns_hkbInternal_hks_GarbageCollector_markCClosure_extend {
struct GarbageCollector {
    int m_target;
    int m_stepsLeft;
    uint8_t unk08[0x18];
    int unk20;
};

struct CClosure {
    union {
        uint64_t flags;
        uint8_t mark;
    };
    uint8_t unk08[0x18];
    int16_t unk20;
};

struct VisitData {
    void* prev;
    uint32_t unk08;
    CClosure* cc;
    int32_t unk18;
};

void hkbInternal_hks_GarbageCollector_checkDepth(GarbageCollector* collector, uint64_t depthCount, VisitData* visitData);
void hkbInternal_hks_GarbageCollector_markCClosure_common(GarbageCollector* collector, CClosure* cc, VisitData* visitData, uint64_t depthCount);
__declspec(noreturn) void hkbInternal_hks_GarbageCollector_yield(GarbageCollector* collector, VisitData* visitData);

// src: PC_PDB_2019 0x141a08840
void hkbInternal_hks_GarbageCollector_markCClosure_extend(GarbageCollector* collector, CClosure* cc, void* prev, uint64_t depthCount)
{
    if (cc->mark & 1)
        return;

    cc->flags |= 1;

    int16_t count = cc->unk20;
    VisitData visitData;
    (&visitData.prev)[0] = prev;
    visitData.unk18 = count;
    int stepsLeft = collector->m_stepsLeft;
    (&visitData.unk08)[0] = 10;
    stepsLeft -= collector->unk20;
    (&visitData.cc)[0] = cc;

    if (stepsLeft < collector->m_target) {
        hkbInternal_hks_GarbageCollector_yield(collector, &visitData);
    } else {
        collector->m_stepsLeft = stepsLeft;
        hkbInternal_hks_GarbageCollector_checkDepth(collector, depthCount, &visitData);
        hkbInternal_hks_GarbageCollector_markCClosure_common(collector, cc, &visitData, depthCount);
    }
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_markCClosure_extend

// @f4 0x141a088d0
namespace ns_hkbInternal_hks_GarbageCollector_markCClosure_common {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
    uint8_t pad20[0x8];
    void* m28; // +0x28
};

void hkbInternal_hks_GarbageCollector_markInternString(void*);
void hkbInternal_hks_GarbageCollector_markTable_extend(void*, void*, Object*, void*);
void hkbInternal_hks_GarbageCollector_markTObject(void*, void*, Object*, void*);

void hkbInternal_hks_GarbageCollector_markCClosure_common(void* apArg1, Object2* apArg2, Object* apArg3, void* apArg4)
{
    int value5 = apArg3->m18;
    if (apArg3->m18 != 0)
    {
        int value = apArg3->m18;
        int value2 = apArg3->m18 - 1;
        int cur = value;
        int cur2 = value2;
        do
        {
            apArg3->m18 = cur2;
            hkbInternal_hks_GarbageCollector_markTObject(apArg1, (uint8_t*)apArg2 + (((__int64)cur2 + 3) << 4), apArg3, (uint8_t*)apArg4 - 1);
            cur = cur - 1;
            cur2 = cur2 - 1;
        } while ((cur) != 0);
        value5 = cur;
    }
    if (apArg2->m28 != 0)
    {
        hkbInternal_hks_GarbageCollector_markInternString(apArg2->m28);
    }
    if (apArg2->m18 != 0)
    {
        hkbInternal_hks_GarbageCollector_markTable_extend(apArg1, apArg2->m18, apArg3, (uint8_t*)apArg4 - 1);
    }
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_markCClosure_common

// @f4 0x141a08980
namespace ns_hkbInternal_hks_GarbageCollector_markTable_extend {
namespace hkbInternal
{
struct lua_State;

// src: PC_PDB_2019 (hkbInternal::HksObject, 16 bytes: the type tag and the value)
struct HksObject
{
    unsigned int t;
    union
    {
        void* ptr;
        float number;
        int boolean;
    } v;
};

namespace hks
{
// src: reasoned name (the low four bits of the tag are the basic type; 4 = string)
enum
{
    TSTRING = 4
};

// src: reasoned name (metamethod index; 0 = __mode)
enum Metamethod
{
    HKS_METAMETHOD_MODE = 0
};

struct Metatable;
class StructInst;

// src: PC_PDB_2019 (hkbInternal::hks::InternString; the length keeps two flag bits on top)
struct InternString
{
    void* m_next;                         // 00
    unsigned __int64 m_lengthbits;        // 08
    unsigned int m_hash;                  // 10
    char m_data[1];                       // 14

    unsigned __int64 getLength() const { return m_lengthbits & 0x3FFFFFFFFFFFFFFFull; }
    const char* getData() const { return m_data; }
};

// src: PC_PDB_2019 (hkbInternal::hks::ChunkHeader)
struct ChunkHeader
{
    unsigned __int64 m_flags;             // 00: bit 0 = marked
    ChunkHeader* m_next;                  // 08
};

// src: PC_PDB_2019 (hkbInternal::hks::HashTable, 0x48; only the metatable is read here)
struct HashTable : public ChunkHeader
{
    Metatable* m_meta;                    // 10
};

// src: PC_PDB_2019 (hkbInternal::hks::VisitData_Header, 8 bytes)
struct VisitData_Header
{
    VisitData_Header* m_prev;             // 00
};

// src: reasoned name (resume point of a table walk: kind, table, array index, hash index and the weak mode bits)
struct ResumeData_Table
{
    int m_type;                           // 08
    HashTable* m_table;                   // 10
    unsigned int m_arrayIndex;            // 18
    unsigned int m_hashIndex;             // 1c
    int m_weakMode;                       // 20: bit 0 weak values, bit 1 weak keys
};

// src: PC_PDB_2019 (hkbInternal::hks::VisitData_Table, 0x28)
struct VisitData_Table
{
    VisitData_Header h2;
    ResumeData_Table m_data;
};

// src: PC_PDB_2019 (hkbInternal::hks::HksGcWeights)
struct HksGcWeights
{
    int m_removeString;
    int m_finalizeUserdataNoMM;
    int m_finalizeUserdataGcMM;
    int m_cleanCoroutine;
    int m_removeWeak;
    int m_markObject;
    int m_traverseString;
    int m_traverseUserdata;
    int m_traverseCoroutine;
    int m_traverseWeakTable;
    int m_freeChunk;
    int m_sweepTraverse;
};

HksObject HKS_METATABLE_GET(const lua_State* s, Metatable* meta, Metamethod method);

class GarbageCollector
{
public:
    void checkDepth(unsigned __int64 depthCount, VisitData_Header* prev);

private:
    void markTable_extend(HashTable* t, VisitData_Header* prev, unsigned __int64 depthCount);
    void markTable_common(HashTable* t, VisitData_Table* visitData, unsigned __int64 depthCount);
    void markWeakTable(HashTable* t, VisitData_Table* visitData, unsigned __int64 depthCount);
    void markStruct_extend(StructInst* s, VisitData_Header* prev, unsigned __int64 depthCount);
    void pushWeakTable(HashTable* t, int weakMode);
    __declspec(noreturn) void yield(VisitData_Header* resume);   // jumps back to m_jumpPoint

    int m_target;                         // 00
    int m_stepsLeft;                      // 04
    int m_stepLimit;                      // 08
    HksGcWeights m_costs;                 // 0C
    int m_unit;                           // 3C
    void* m_jumpPoint;                    // 40
    lua_State* m_mainState;               // 48
};

// src: reasoned name (basic type of a value, read from a copy)
// Q14: both accessors take the object by value: the game copies all 16 bytes (movups) and reads the tag and the
// pointer from that copy.
inline unsigned int getBasicType(HksObject obj)
{
    return obj.t & 0xf;
}

// src: reasoned name (the string a value holds)
inline const InternString* getString(HksObject obj)
{
    return (const InternString*)obj.v.ptr;
}

// src: PC_PDB_2019 0x141a08980
void GarbageCollector::markTable_extend(HashTable* t, VisitData_Header* prev, unsigned __int64 depthCount)
{
    if (t->m_flags & 1)
        return;

    int weakMode = 0;
    if (t->m_meta)
    {
        const HksObject mode = HKS_METATABLE_GET(m_mainState, t->m_meta, HKS_METAMETHOD_MODE);
        if (getBasicType(mode) == TSTRING)
        {
            const InternString* str = getString(mode);
            const unsigned __int64 len = str->getLength();
            const char* p = str->getData();
            for (unsigned __int64 i = 0; i < len; ++i)
            {
                if (p[i] == 'k')
                    weakMode |= 2;
                else if (p[i] == 'v')
                    weakMode |= 1;
            }
        }
    }

    VisitData_Table visitData;
    visitData.h2.m_prev = prev;
    visitData.m_data.m_type = 5;
    visitData.m_data.m_table = t;
    visitData.m_data.m_arrayIndex = 0;
    visitData.m_data.m_hashIndex = 0;
    visitData.m_data.m_weakMode = weakMode;

    if (weakMode)
        pushWeakTable(t, weakMode);
    t->m_flags |= 1;

    Metatable* meta = t->m_meta;
    if (meta)
    {
        if ((unsigned __int64)meta & 1)
            markStruct_extend((StructInst*)((unsigned __int64)meta & ~1ull), &visitData.h2, depthCount - 1);
        else
            markTable_extend((HashTable*)meta, &visitData.h2, depthCount - 1);
    }

    const int stepsLeft = m_stepsLeft - m_costs.m_markObject;
    if (stepsLeft < m_target)
        yield(&visitData.h2);
    m_stepsLeft = stepsLeft;

    checkDepth(depthCount, &visitData.h2);
    if (weakMode)
        markWeakTable(t, &visitData, depthCount - 1);
    else
        markTable_common(t, &visitData, depthCount);
}
}
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_markTable_extend

// @f4 0x141a08ae0
namespace ns_hkbInternal_hks_GarbageCollector_markTable_common {
namespace hkbInternal {

struct HksObject {
    unsigned int m_type;
    unsigned int m_pad;
    unsigned __int64 m_value;
};

namespace hks {

struct Metatable;
struct VisitData_Header {
    unsigned __int64 m_flags;
};

struct ResumeData_Table {
    unsigned __int64 m_field0;
    unsigned __int64 m_field8;
    unsigned int m_arrayIndex;
    unsigned int m_hashIndex;
    unsigned __int64 m_field24;
};

struct VisitData_Table {
    VisitData_Header h2;
    ResumeData_Table m_data;
};

struct Node;

struct HashTable {
    unsigned __int64 m_chunk0;
    unsigned __int64 m_chunk8;
    Metatable* m_meta;
    unsigned int m_version;
    unsigned int m_mask;
    Node* m_hashPart;
    HksObject* m_arrayPart;
    unsigned int m_arraySize;
    unsigned int m_pad48;
    Node* m_freeNode;
    Node* m_lastNode;
};

struct Node {
    HksObject m_value;
    HksObject m_key;
};

inline unsigned int objectType(HksObject obj) { return obj.m_type & 0xF; }

class GarbageCollector {
    void markTRegister(HksObject value, VisitData_Header* visitData, unsigned __int64 depthCount);

    // src: PC_PDB_2019 0x141a08ae0
    void markTable_common(HashTable* t, VisitData_Table* visitData, unsigned __int64 depthCount);
};

void GarbageCollector::markTable_common(HashTable* t, VisitData_Table* visitData, unsigned __int64 depthCount)
{
    unsigned int arrayIndex = visitData->m_data.m_arrayIndex;
    unsigned int arraySize = t->m_arraySize;

    while (arrayIndex < arraySize) {
        HksObject* array = t->m_arrayPart;
        markTRegister(array[arrayIndex], &visitData->h2, depthCount - 1);
        visitData->m_data.m_arrayIndex = ++arrayIndex;
    }

    unsigned int hashIndex = visitData->m_data.m_hashIndex;
    unsigned int hashEnd = t->m_mask + 1;
    Node* nodes = t->m_hashPart;

    while (hashIndex < hashEnd) {
        Node& node = nodes[hashIndex];
        if (objectType(node.m_key) != 0) {
            markTRegister(node.m_value, &visitData->h2, depthCount - 1);
            markTRegister(node.m_key, &visitData->h2, depthCount - 1);
        }
        ++hashIndex;
        visitData->m_data.m_hashIndex = hashIndex;
    }
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_GarbageCollector_markTable_common

// @f4 0x141a08bf0
namespace ns_hkbInternal_hks_GarbageCollector_markWeakTable {
namespace hkbInternal
{
// src: PC_PDB_2019 (hkbInternal::HksObject, 16 bytes: the type tag and the value)
struct HksObject
{
    unsigned int t;
    union
    {
        void* ptr;
        float number;
        int boolean;
    } v;
};

namespace hks
{
// src: reasoned name (the low four bits of the tag are the basic type; 4 = string)
enum
{
    TNIL = 0,
    TSTRING = 4
};

// src: reasoned name (basic type of a value, read from a copy)
// Q14: the object is taken by value: the game copies all 16 bytes (movups) before reading the tag.
inline unsigned int getBasicType(HksObject obj)
{
    return obj.t & 0xf;
}

// src: PC_PDB_2019 (hkbInternal::hks::ChunkHeader; not read here)
struct ChunkHeader
{
    void* m_next;
    unsigned __int64 m_flags;
};

struct Metatable;

// src: PC_PDB_2019 (hkbInternal::hks::HashTable, 0x48)
struct HashTable : ChunkHeader
{
    // src: reasoned name (a hash node: key, then value)
    struct Node
    {
        HksObject m_key;
        HksObject m_value;
    };

    Metatable* m_meta;          // 0x10
    unsigned int m_version;     // 0x18
    unsigned int m_mask;        // 0x1c
    Node* m_hashPart;           // 0x20
    HksObject* m_arrayPart;     // 0x28
    unsigned int m_arraySize;   // 0x30
    Node* m_freeNode;           // 0x38
    Node* m_lastNode;           // 0x40
};

// src: PC_PDB_2019 (hkbInternal::hks::VisitData_Header, 8 bytes; not read here)
struct VisitData_Header
{
    unsigned __int64 m_header;
};

// src: reasoned name (resume point of a table walk: array index, hash index and the weak mode bits)
struct ResumeData_Table
{
    unsigned __int64 m_unk00;
    unsigned __int64 m_unk08;
    unsigned int m_arrayIndex;  // 0x10
    unsigned int m_hashIndex;   // 0x14
    unsigned int m_weakMode;    // 0x18: bit 0 weak values, bit 1 weak keys
    unsigned int m_pad1c;
};

// src: PC_PDB_2019 (hkbInternal::hks::VisitData_Table, 0x28)
struct VisitData_Table
{
    VisitData_Header h2;
    ResumeData_Table m_data;
};

class GarbageCollector
{
private:
    void markWeakTable(HashTable* h, VisitData_Table* visitData, unsigned __int64 depthCount);
    void markTRegister(HksObject obj, VisitData_Header* visitData, unsigned __int64 depthCount);
};

// src: PC_PDB_2019 0x141a08bf0
void GarbageCollector::markWeakTable(HashTable* h, VisitData_Table* visitData, unsigned __int64 depthCount)
{
    // Q14: keys' flag declared before the values' flag (the order sets the game's register choice).
    const int markKeys = !((visitData->m_data.m_weakMode >> 1) & 1);
    const int markValues = !(visitData->m_data.m_weakMode & 1);

    unsigned int arrayIndex = visitData->m_data.m_arrayIndex;
    const unsigned int arraySize = h->m_arraySize;
    while (arrayIndex < arraySize)
    {
        HksObject* obj = &h->m_arrayPart[arrayIndex];   // Q14: one array-part load per entry, as the game
        if (markValues || getBasicType(*obj) == TSTRING)
            markTRegister(*obj, &visitData->h2, depthCount - 1);
        ++arrayIndex;
        visitData->m_data.m_arrayIndex = arrayIndex;
    }

    const unsigned int hashSize = h->m_mask + 1;
    unsigned int hashIndex = visitData->m_data.m_hashIndex;
    HashTable::Node* nodes = h->m_hashPart;
    while (hashIndex < hashSize)
    {
        HashTable::Node* n = &nodes[hashIndex];
        if (getBasicType(n->m_value) != TNIL)
        {
            if (markKeys || getBasicType(n->m_key) == TSTRING)
                markTRegister(n->m_key, &visitData->h2, depthCount - 1);
            if (markValues || getBasicType(n->m_value) == TSTRING)
                markTRegister(n->m_value, &visitData->h2, depthCount - 1);
        }
        ++hashIndex;
        visitData->m_data.m_hashIndex = hashIndex;
    }
}
}
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_markWeakTable

// @f4 0x141a08d50
namespace ns_hkbInternal_hks_GarbageCollector_markStruct_extend {
struct Writer
{
    int limit;
    int position;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int start;
};

struct Record
{
    void* item;
    uint32_t unk08;
    uint64_t* state;
    uint32_t unk18;
};

struct FlagByte
{
    uint8_t flag;
};

extern "C" void hkbInternal_hks_GarbageCollector_checkDepth(Writer* writer, void* arg, Record* record);
extern "C" void hkbInternal_hks_GarbageCollector_markStruct_common(Writer* writer, uint64_t* state, Record* record, void* arg);
extern "C" __declspec(noreturn) void hkbInternal_hks_GarbageCollector_yield(Writer* writer, Record* record);

void hkbInternal_hks_GarbageCollector_markStruct_extend(Writer* writer, uint64_t* state, void* item, void* arg)
{
    if ((((FlagByte*)state)->flag & 1) == 0)
    {
        *state |= 1;
        int available = writer->position - writer->start;
        Record record = { item, 12, state, 0 };
        if (available >= writer->limit)
        {
            writer->position = available;
            hkbInternal_hks_GarbageCollector_checkDepth(writer, arg, &record);
            hkbInternal_hks_GarbageCollector_markStruct_common(writer, state, &record, arg);
        }
        else
        {
            hkbInternal_hks_GarbageCollector_yield(writer, &record);
        }
    }
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_markStruct_extend

// @f4 0x141a08de0
namespace ns_hkbInternal_hks_GarbageCollector_markStruct_common {
// src: PC_PDB_2019 0x141a08de0 (function name, parameter names)

namespace hkbInternal
{

enum HksObjectType
{
    TANY = -2,
    TNONE = -1,
    TNIL = 0,
    TBOOLEAN = 1,
    TLIGHTUSERDATA = 2,
    TNUMBER = 3,
    TSTRING = 4,
    TTABLE = 5,
    TFUNCTION = 6,
    TUSERDATA = 7,
    TTHREAD = 8,
    TIFUNCTION = 9,
    TCFUNCTION = 10,
    TUI64 = 11,
    TSTRUCT = 12,
    NUM_TYPE_OBJECTS = 14
};

struct lua_State;

namespace hks
{

class InternString;
struct HashTable;
struct HksClosure;
struct UserData;
struct cclosure;
class StructInst;
class StructProto;
class StructSlot;

} // namespace hks

// src: PDB 1.10.155 (union, the size, 0x8)
union HksValue
{
    hks::cclosure* cClosure;
    hks::HksClosure* closure;
    hks::UserData* userData;
    hks::HashTable* table;
    hks::StructInst* tstruct;
    hks::InternString* str;
    lua_State* thread;
    void* ptr;
    float number;
    unsigned int native;
    int boolean;
};

// src: PDB 1.10.155 (struct, members at their offsets, the size, 0x10)
struct HksObject
{
    unsigned int t;
    unsigned int unknown004;
    HksValue v;
};

namespace hks
{

enum StructSlotType
{
    HKS_SLOT_NORMAL = 0,
    HKS_SLOT_META = 1,
    HKS_SLOT_BACKING = 2,
    HKS_SLOT_PADDING = 3
};

// src: PDB 1.10.155 (class, member, the size, 0x8)
class GenericChunkHeader
{
public:
    unsigned __int64 m_flags;
};

// src: PDB 1.10.155 (class, base, member, the size, 0x10)
class ChunkHeader : public GenericChunkHeader
{
public:
    ChunkHeader* m_next;
};

// src: PDB 1.10.155 (class, members at their offsets, the size, 0x18)
class StructSlot
{
public:
    InternString* m_name;
    unsigned short m_protoIndex;
    unsigned char m_type;
    unsigned char unknown00b;
    StructSlotType m_specialSlot;
    unsigned char m_slotIndex;
    unsigned char m_slotPosIndex;
    unsigned char unknown012[6];
};

// src: PDB 1.10.155 (class, members at their offsets, the size, 0x38)
class StructProto
{
public:
    StructSlot* getSlotMaleable(unsigned int index);

    unsigned __int64 m_slotsSize;
    int m_hasMeta;
    int m_hasBacking;
    int m_isForward;
    unsigned short m_protoIndex;
    unsigned short unknown016;
    InternString* m_name;
    StructSlot m_slots[1];
};

// src: PDB 1.10.155 (class, base, members at their offsets, the size, 0x20)
class StructInst : public ChunkHeader
{
public:
    const StructProto* getProto() const { return reinterpret_cast<const StructProto*>(m_slotStorage[1].ptr); }
    HksObjectType getValueTypePosOffset(const unsigned int offset) const
    {
        unsigned __int64 slot = offset & 7;
        unsigned __int64 index = static_cast<unsigned __int64>(offset) & 0xfffffffffffffff8ULL;
        return static_cast<HksObjectType>(reinterpret_cast<const unsigned char*>(m_slotStorage + index)[slot]);
    }
    HksValue getValuePosOffset(const unsigned int offset) const { return m_slotStorage[offset]; }

    HksValue m_slotStorage[2];
};

// src: PDB 1.10.155 (struct, member, the size, 0x8)
struct VisitData_Header
{
    VisitData_Header* m_prev;
};

// src: PDB 1.10.155 (struct, member, the size, 0x4)
struct ResumeData_Header
{
    HksObjectType m_type;
    unsigned int unknown004;
};

// src: PDB 1.10.155 (struct, members at their offsets, the size, 0x18)
struct ResumeData_StructInst
{
    ResumeData_Header h;
    StructInst* m_struct;
    unsigned int m_slotIndex;
    unsigned int unknown014;
};

// src: PDB 1.10.155 (struct, base member and data member, the size, 0x20)
struct VisitData_StructInst
{
    VisitData_Header h2;
    ResumeData_StructInst m_data;
};

// src: PDB 1.10.155 (class, the size, 0x150)
class GarbageCollector
{
private:
    void markTRegister(HksObject obj, VisitData_Header* prev, unsigned __int64 depthCount);
    void markStruct_extend(StructInst* t, VisitData_Header* prev, unsigned __int64 depthCount);
    void markTable_extend(HashTable* t, VisitData_Header* prev, unsigned __int64 depthCount);
    void markStruct_common(StructInst* t, VisitData_StructInst* visitData, unsigned __int64 depthCount);

    unsigned char unknown000[0x150];
};

} // namespace hks
} // namespace hkbInternal

// src: PC_PDB_2019 0x141a08de0
void hkbInternal::hks::GarbageCollector::markStruct_common(StructInst* t, VisitData_StructInst* visitData,
                                                           unsigned __int64 depthCount)
{
    const StructProto* proto = t->getProto();
    unsigned __int64 slotsSize = proto->m_slotsSize;
    unsigned int slotIndex = visitData->m_data.m_slotIndex;
    while (slotIndex < slotsSize)
    {
        const StructSlot* slot = &proto->m_slots[slotIndex];
        if (slot->m_specialSlot == HKS_SLOT_NORMAL)
        {
            if (t->getValueTypePosOffset(slot->m_slotPosIndex) != TNIL)
            {
                HksObject obj;
                obj.t = t->getValueTypePosOffset(slot->m_slotPosIndex) & 0xf;
                obj.v = t->getValuePosOffset(slot->m_slotPosIndex);
                markTRegister(obj, &visitData->h2, depthCount - 1);
            }
        }
        else if (slot->m_specialSlot == HKS_SLOT_META)
        {
            void* ptr = t->m_slotStorage[2].ptr;
            if (ptr)
            {
                if (reinterpret_cast<unsigned __int64>(ptr) & 1)
                    markStruct_extend(reinterpret_cast<StructInst*>(reinterpret_cast<unsigned __int64>(ptr) & ~1ULL),
                                      &visitData->h2, depthCount - 1);
                else
                    markTable_extend(static_cast<HashTable*>(ptr), &visitData->h2, depthCount - 1);
            }
        }
        else if (slot->m_specialSlot == HKS_SLOT_BACKING)
        {
            HashTable* table = t->m_slotStorage[slot->m_slotPosIndex].table;
            if (table)
                markTable_extend(table, &visitData->h2, depthCount - 1);
        }
        visitData->m_data.m_slotIndex = ++slotIndex;
    }
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_markStruct_common

// @f4 0x141a08f20
namespace ns_hkbInternal_hks_GarbageCollector_markClosure_extend {
namespace hkbInternal {

struct lua_State;

namespace hks {

struct ChunkHeader
{
    uint64_t m_flags;       // 0x00
    uint64_t m_extra;       // 0x08
    bool isMarked() const { return (m_flags & 1) != 0; }
    void mark() { m_flags |= 1; }
};

struct HksClosure : public ChunkHeader
{
    char pad10[64 - 16];
};

struct VisitData_Header
{
    VisitData_Header* m_prev;       // 0x00
};

struct VisitData_Closure : public VisitData_Header
{
    int m_type;                     // 0x08
    HksClosure* m_closure;          // 0x10
    int m_state;                    // 0x18
};

struct HksGcWeights
{
    int w0;
    int w1;
    int w2;
    int w3;
    int w4;
    int w5;
    char pad[48 - 24];
};

class GarbageCollector
{
public:
    void checkDepth(uint64_t depthCount, VisitData_Header* visitData);

    int m_target;           // 0x00
    int m_stepsLeft;        // 0x04
    int m_stepLimit;        // 0x08
    HksGcWeights m_costs;   // 0x0c
    char pad3c[336 - 0x3c];

private:
    void markClosure_common(HksClosure* c, VisitData_Closure* visitData, uint64_t depthCount);
    void markClosure_extend(HksClosure* c, VisitData_Header* prev, uint64_t depthCount);
    __declspec(noreturn) void yield(VisitData_Header* visitData);
};

// src: PC_PDB_2019 0x141a08f20
void GarbageCollector::markClosure_extend(HksClosure* c, VisitData_Header* prev, uint64_t depthCount)
{
    if (!c->isMarked())
    {
        c->mark();
        VisitData_Closure visitData;
        visitData.m_prev = prev;
        visitData.m_type = 9;
        visitData.m_closure = c;
        visitData.m_state = -2;
        int stepsLeft = m_stepsLeft - m_costs.w5;
        if (stepsLeft < m_target)
            yield(&visitData);
        m_stepsLeft = stepsLeft;
        checkDepth(depthCount, &visitData);
        markClosure_common(c, &visitData, depthCount);
    }
}

}}
}   // namespace ns_hkbInternal_hks_GarbageCollector_markClosure_extend

// @f4 0x141a09090
namespace ns_hkbInternal_hks_GarbageCollector_pushGreyStack {
// src: PC_PDB_2019 0x141a09090  hkbInternal::hks::GarbageCollector::pushGreyStack
namespace hkbInternal {
namespace hks {
class MemoryManager;
}
struct lua_State {
    char pad[0x10];
    hks::MemoryManager* m_mem;
};
struct HksObject {
    unsigned __int64 t;
    unsigned __int64 v;
};
namespace hks {
enum AllocTypes { ALLOC0 };
class MemoryManager {
public:
    void* allocateNoHeader(size_t size, AllocTypes type);
    void release(void* p, size_t size, AllocTypes type);
};
int OutOfMemoryError(lua_State* L, size_t size);

class GarbageCollector {
public:
    void pushGreyStack(const HksObject* obj);
    char pad0[0x48];
    lua_State* m_mainState;
    char pad1[0x58 - 0x50];
    MemoryManager* m_memory;
    char pad2[0x78 - 0x60];
    HksObject* m_grey;
    size_t m_greyCount;
    size_t m_greyCap;
};

void GarbageCollector::pushGreyStack(const HksObject* obj)
{
    if (m_greyCount == m_greyCap) {
        size_t newCap = 0x20;
        if (m_greyCap) newCap = m_greyCap * 2;
        HksObject* old = m_grey;
        size_t bytes = newCap << 4;
        void* p = m_memory->allocateNoHeader(bytes, (AllocTypes)0x19);
        m_grey = (HksObject*)p;
        if (!m_grey) {
            do {
                OutOfMemoryError(m_mainState, bytes);
                p = m_memory->allocateNoHeader(bytes, (AllocTypes)0x19);
                m_grey = (HksObject*)p;
            } while (!m_grey);
        }
        if (old) {
            memcpy(m_grey, old, m_greyCount << 4);
            m_mainState->m_mem->release(old, m_greyCap << 4, (AllocTypes)0x19);
        }
        m_greyCap = newCap;
    }
    m_grey[m_greyCount] = *obj;
    ++m_greyCount;
}
}
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_pushGreyStack

// @f4 0x141a091b0
namespace ns_hkbInternal_hks_GarbageCollector_pushTableRehashStack {
// Havok Script garbage collector: pushes a table onto the rehash stack, doubling the stack when full.

namespace hkbInternal
{
    namespace hks
    {
        struct HashTable;

        enum AllocTypes
        {
            kAllocGCStack = 0x1A
        };

        class MemoryManager
        {
        public:
            // src: PC_PDB_2019 0x141a06180
            void* allocateNoHeader(size_t size, AllocTypes type);
            // src: PC_PDB_2019 0x141a064d0
            void release(void* memory, size_t size, AllocTypes type);
        };
    }

    struct lua_State
    {
        uint64_t unk00;
        uint64_t unk08;
        hks::MemoryManager* memoryManager;
    };

    namespace hks
    {
        // src: PC_PDB_2019 0x141a1b330
        int OutOfMemoryError(lua_State* state, size_t size);

        class GarbageCollector
        {
        private:
            // src: PC_PDB_2019 0x141a091b0
            void pushTableRehashStack(HashTable* table);

            uint64_t unk00;
            uint64_t unk08;
            uint64_t unk10;
            uint64_t unk18;
            uint64_t unk20;
            uint64_t unk28;
            uint64_t unk30;
            uint64_t unk38;
            uint64_t unk40;
            lua_State* state;
            uint64_t unk50;
            MemoryManager* memoryManager;
            uint64_t unk60;
            uint64_t unk68;
            uint64_t unk70;
            uint64_t unk78;
            uint64_t unk80;
            uint64_t unk88;
            HashTable** rehashStack;
            size_t rehashCapacity;
            size_t rehashCount;
        };

        // src: PC_PDB_2019 0x141a091b0
        void GarbageCollector::pushTableRehashStack(HashTable* table)
        {
            if (rehashCount == rehashCapacity)
            {
                size_t newCapacity = 8;
                if (rehashCapacity)
                    newCapacity = rehashCapacity * 2;

                HashTable** oldStack = rehashStack;
                size_t newSize = newCapacity * sizeof(HashTable*);
                while ((rehashStack = (HashTable**)memoryManager->allocateNoHeader(newSize, kAllocGCStack)) == 0)
                    OutOfMemoryError(state, newSize);

                if (oldStack)
                {
                    memcpy(rehashStack, oldStack, rehashCount * sizeof(HashTable*));
                    state->memoryManager->release(oldStack, rehashCapacity * sizeof(HashTable*), kAllocGCStack);
                }
                rehashCapacity = newCapacity;
            }
            rehashStack[rehashCount] = table;
            ++rehashCount;
        }
    }
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_pushTableRehashStack

// @f4 0x141a092d0
namespace ns_hkbInternal_hks_GarbageCollector_pushWeakTable {
namespace hkbInternal {

namespace hks {
enum AllocTypes { HKS_MEMCAT_WEAKSTACK = 24 };   // type name from the callee symbol; enumerator named here, value from the call

struct HashTable;

// The memory manager of a Lua runtime.
class MemoryManager {
public:
    void* allocateNoHeader(unsigned __int64 size, AllocTypes type);
    void release(void* p, unsigned __int64 size, AllocTypes type);
};

// The state shared by every thread of a Lua runtime; its memory manager comes first.
struct HksGlobal {
    MemoryManager m_memory;
};
}

struct lua_State {
    char unk000[0x10];
    hks::HksGlobal* m_global;
};

namespace hks {

int OutOfMemoryError(lua_State* L, unsigned __int64 size);

// The collector of a Lua runtime (layout from the pack's PDB types; only the members this function uses are named).
// src: PC_PDB_2019
class GarbageCollector {
public:
    // One weak table waiting for the collector, with its weakness mode.
    struct WeakEntry {
        int m_weakness;
        HashTable* m_table;
    };

    // A growable array of weak tables.
    struct WeakStack {
        WeakEntry* m_entries;
        int m_size;
        int m_capacity;
    };

private:
    void pushWeakTable(HashTable* t, int weakness);

    char unk000[0x48];
    lua_State* m_mainState;
    lua_State* m_finalizerState;
    MemoryManager* m_memory;
    char unk060[0x48];
    WeakStack m_weakStack;
    char unk0b8[0x98];
};

// Pushes a weak table onto the weak stack, doubling the stack (out of the collector's memory) when it is full.
// src: PC_PDB_2019 0x141a092d0
void GarbageCollector::pushWeakTable(HashTable* t, int weakness)
{
    int index = m_weakStack.m_size;
    int capacity = m_weakStack.m_capacity;
    m_weakStack.m_size = index + 1;
    if (index + 1 > capacity) {
        unsigned __int64 newBytes = (__int64)(capacity * 2) * sizeof(WeakEntry);
        WeakEntry* entries = static_cast<WeakEntry*>(m_memory->allocateNoHeader(newBytes, HKS_MEMCAT_WEAKSTACK));
        while (entries == 0) {
            OutOfMemoryError(m_mainState, newBytes);
            entries = static_cast<WeakEntry*>(m_memory->allocateNoHeader(newBytes, HKS_MEMCAT_WEAKSTACK));
        }
        memcpy(entries, m_weakStack.m_entries, (__int64)index * sizeof(WeakEntry));
        m_mainState->m_global->m_memory.release(m_weakStack.m_entries, (__int64)capacity * sizeof(WeakEntry), HKS_MEMCAT_WEAKSTACK);
        m_weakStack.m_entries = entries;
        m_weakStack.m_capacity = capacity * 2;
    }
    WeakEntry* entry = &m_weakStack.m_entries[index];
    entry->m_table = t;
    entry->m_weakness = weakness;
}

}
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_pushWeakTable

// @f4 0x141a093f0
namespace ns_hkbInternal_hks_GarbageCollector_markTObject {
// src: PDB 1.10.155 GarbageCollector::markTObject

namespace hkbInternal {

struct lua_State;

namespace hks {

struct VisitData_Header;
struct HashTable;
struct UserData;
struct HksClosure;
struct cclosure;
class InternString;
class StructInst;
struct TObject;

class GarbageCollector
{
public:
    void markTObject(TObject* object, VisitData_Header* data, unsigned __int64 work);

private:
    static int markInternString(InternString* string);

    void markState_extend(lua_State* state, VisitData_Header* data, unsigned __int64 work);
    void markTable_extend(HashTable* table, VisitData_Header* data, unsigned __int64 work);
    void markUserdata_extend(UserData* userdata, VisitData_Header* data, unsigned __int64 work);
    void markClosure_extend(HksClosure* closure, VisitData_Header* data, unsigned __int64 work);
    void markCClosure_extend(cclosure* closure, VisitData_Header* data, unsigned __int64 work);
    void markStruct_extend(StructInst* instance, VisitData_Header* data, unsigned __int64 work);
    __declspec(noreturn) void yield(VisitData_Header* data);

    int32_t m_yieldThreshold;  // +0x00
    int32_t m_workRemaining;   // +0x04
    uint8_t m_padding[0x18];   // +0x08
    int32_t m_stringCost;      // +0x20
};

struct TObject
{
    int32_t type;   // +0x00
    uint32_t unk04; // +0x04
    void* data;     // +0x08
};

void GarbageCollector::markTObject(TObject* object, VisitData_Header* data, unsigned __int64 work)
{
    switch (object->type & 0xF)
    {
    case 4:
        if (!markInternString(static_cast<InternString*>(object->data)))
            return;

        {
            int32_t remaining = m_workRemaining - m_stringCost;

            if (remaining < m_yieldThreshold)
                yield(data);
            else
                m_workRemaining = remaining;
        }
        return;
    case 8:
        markState_extend(static_cast<lua_State*>(object->data), data, work);
        return;
    case 5:
        markTable_extend(static_cast<HashTable*>(object->data), data, work);
        return;
    case 7:
        markUserdata_extend(static_cast<UserData*>(object->data), data, work);
        return;
    case 9:
        markClosure_extend(static_cast<HksClosure*>(object->data), data, work);
        return;
    case 10:
        markCClosure_extend(static_cast<cclosure*>(object->data), data, work);
        return;
    case 12:
        markStruct_extend(static_cast<StructInst*>(object->data), data, work);
        return;
    case 6:
    case 11:
        break;
    }
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_GarbageCollector_markTObject

// @f4 0x141a09520
namespace ns_hkbInternal_hks_GarbageCollector_markTRegister {
namespace hkbInternal
{
struct lua_State;

// src: PC_PDB_2019 (hkbInternal::HksObject, 16 bytes: the type tag and the value)
struct HksObject
{
    unsigned int t;
    union
    {
        void* ptr;
        float number;
        int boolean;
    } v;
};

namespace hks
{
// src: reasoned name (the low four bits of the tag are the basic type)
enum
{
    TSTRING = 4,
    TTABLE = 5,
    TUSERDATA = 7,
    TTHREAD = 8,
    TIFUNCTION = 9,
    TCFUNCTION = 10,
    TSTRUCT = 12
};

struct UserData;
struct HksClosure;
struct cclosure;
class StructInst;
class InternString;
struct HashTable;

// src: PC_PDB_2019 (hkbInternal::hks::VisitData_Header, 8 bytes)
struct VisitData_Header
{
    VisitData_Header* m_prev;             // 00
};

// src: PC_PDB_2019 (hkbInternal::hks::HksGcWeights)
struct HksGcWeights
{
    int m_removeString;
    int m_finalizeUserdataNoMM;
    int m_finalizeUserdataGcMM;
    int m_cleanCoroutine;
    int m_removeWeak;
    int m_markObject;
    int m_traverseString;
    int m_traverseUserdata;
    int m_traverseCoroutine;
    int m_traverseWeakTable;
    int m_freeChunk;
    int m_sweepTraverse;
};

class GarbageCollector
{
private:
    static int markInternString(InternString* s);
    void markTRegister(HksObject obj, VisitData_Header* prev, unsigned __int64 depthCount);
    void markUserdata_extend(UserData* u, VisitData_Header* prev, unsigned __int64 depthCount);
    void markState_extend(lua_State* s, VisitData_Header* prev, unsigned __int64 depthCount);
    void markCClosure_extend(cclosure* c, VisitData_Header* prev, unsigned __int64 depthCount);
    void markTable_extend(HashTable* t, VisitData_Header* prev, unsigned __int64 depthCount);
    void markStruct_extend(StructInst* s, VisitData_Header* prev, unsigned __int64 depthCount);
    void markClosure_extend(HksClosure* c, VisitData_Header* prev, unsigned __int64 depthCount);
    __declspec(noreturn) void yield(VisitData_Header* resume);   // jumps back to m_jumpPoint

    int m_target;                         // 00
    int m_stepsLeft;                      // 04
    int m_stepLimit;                      // 08
    HksGcWeights m_costs;                 // 0C
};

// src: reasoned name (basic type of a value, read from a copy; an int, so the switch index is sign-extended as in the game)
// Q14: the accessors take the object by value: the game copies all 16 bytes (movups) and reads the tag and the
// pointer from that copy, as in the verified markTable_extend 0x141a08980.
inline int getBasicType(HksObject obj)
{
    return obj.t & 0xf;
}

// src: reasoned name (the collectable object a value points to)
inline void* getPointer(HksObject obj)
{
    return obj.v.ptr;
}

// src: PC_PDB_2019 0x141a09520
void GarbageCollector::markTRegister(HksObject obj, VisitData_Header* prev, unsigned __int64 depthCount)
{
    switch (getBasicType(obj))
    {
    case TSTRING:
        if (markInternString(static_cast<InternString*>(getPointer(obj))))
        {
            const int stepsLeft = m_stepsLeft - m_costs.m_markObject;
            if (stepsLeft < m_target)
                yield(prev);
            m_stepsLeft = stepsLeft;
        }
        break;
    case TTHREAD:
        markState_extend(static_cast<hkbInternal::lua_State*>(getPointer(obj)), prev, depthCount);
        break;
    case TTABLE:
        markTable_extend(static_cast<HashTable*>(getPointer(obj)), prev, depthCount);
        break;
    case TUSERDATA:
        markUserdata_extend(static_cast<UserData*>(getPointer(obj)), prev, depthCount);
        break;
    case TIFUNCTION:
        markClosure_extend(static_cast<HksClosure*>(getPointer(obj)), prev, depthCount);
        break;
    case TCFUNCTION:
        markCClosure_extend(static_cast<cclosure*>(getPointer(obj)), prev, depthCount);
        break;
    case TSTRUCT:
        markStruct_extend(static_cast<StructInst*>(getPointer(obj)), prev, depthCount);
        break;
    }
}
}
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_markTRegister

// @f4 0x141a096a0
namespace ns_hkbInternal_hks_GarbageCollector_markStateStacks {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xd0];
    void* md0;
    uint8_t padd8[0x8];
    void* me0;
};

struct Object2
{
    unsigned char m0;
    uint8_t pad1[0x47];
    void* m48;
    uint8_t pad50[0x8];
    void* m58;
    void* m60;
    uint8_t pad68[0x50];
    void* mb8;
};

struct Slot
{
    uint8_t pad0[0x10];
};

void hkbInternal_hks_GarbageCollector_markTObject(Object*, void*, int, unsigned __int64);

void hkbInternal_hks_GarbageCollector_markStateStacks(Object* apArg1, unsigned __int64 apArg2)
{
    if (apArg1->md0 != 0)
    {
        void* value = apArg1->md0;
        Object2* cur = (Object2*)value;
        do
        {
            apArg1->me0 = cur;
            if ((cur->m0 & 1) != 0)
            {
                if (cur->m48 != 0)
                {
                    __int64 count = ((Slot*)((uint8_t*)cur->m58 + 0x50) - (Slot*)cur->m48) - 1;
                    memset(cur->m48, 0, count * sizeof(Slot));
                }
                void* value5 = cur->m60;
                if ((void*)cur->m60 < (void*)(*(void**)&cur->m48))
                {
                    void* value3 = cur->m60;
                    void* cur2 = value3;
                    do
                    {
                        hkbInternal_hks_GarbageCollector_markTObject(apArg1, cur2, 0, apArg2 - 1);
                        cur2 = (uint8_t*)cur2 + 0x10;
                    } while (((void*)(cur2)) < (void*)(*(void**)&cur->m48));
                    value5 = cur2;
                }
            }
            cur = (Object2*)cur->mb8;
        } while (cur != 0);
        apArg1->me0 = cur;
        return;
    }
    apArg1->me0 = 0;
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_markStateStacks

// @f4 0x141a09780
namespace ns_hkbInternal_hks_GarbageCollector_increment {
namespace hkbInternal {
namespace hks { struct HksGlobal; }
struct lua_State { void *chunk[2]; hks::HksGlobal *m_global; };
struct HksObject { unsigned t; void *v; };

namespace hks {
struct Method;
struct HashTable;
struct UserData;
struct HksClosure;
struct cclosure;
class StructInst;
class StructProto;
struct UpValue;
enum GC_Call_Type : int;
struct ResumeData_Header { int m_type; };
struct ResumeData_State { ResumeData_Header h; lua_State *m_state; int m_phase; UpValue *m_pending; };
struct ResumeData_Table { ResumeData_Header h; HashTable *m_table; unsigned m_arrayIndex, m_hashIndex; int m_weakness; };
struct ResumeData_Userdata { ResumeData_Header h; UserData *m_data; };
struct ResumeData_Closure { ResumeData_Header h; HksClosure *m_closure; int m_index; };
struct ResumeData_CClosure { ResumeData_Header h; cclosure *m_cclosure; int m_upvalueIndex; };
struct ResumeData_StructInst { ResumeData_Header h; StructInst *m_struct; unsigned m_slotIndex; };
union ResumeData_Entry {
    ResumeData_State State;
    ResumeData_Table Table;
    ResumeData_Userdata Userdata;
    ResumeData_Closure Closure;
    ResumeData_CClosure CClosure;
    ResumeData_StructInst Struct;
};
struct VisitData_Header { VisitData_Header *m_prev; };
struct VisitData_State { VisitData_Header h2; ResumeData_State m_data; };
struct VisitData_Table { VisitData_Header h2; ResumeData_Table m_data; };
struct VisitData_Userdata { VisitData_Header h2; ResumeData_Userdata m_data; };
struct VisitData_Closure { VisitData_Header h2; ResumeData_Closure m_data; };
struct VisitData_CClosure { VisitData_Header h2; ResumeData_CClosure m_data; };
struct VisitData_StructInst { VisitData_Header h2; ResumeData_StructInst m_data; };
struct CodeGenerator {
    void *compilerBase[2];
    lua_State *m_state;
    CodeGenerator *m_next;
    void markMethods(void (*mark)(lua_State *, Method *));
};
class BytecodeReader {
public:
    lua_State *m_state;
    BytecodeReader *m_next;
    Method *getReadMethod();
};
class BytecodeWriter;
// The returned pointer is the table passed to markTable_extend.
extern HashTable *hkbInternal_hks_BytecodeWriter_getGcTable(BytecodeWriter *);
extern BytecodeWriter *hkbInternal_hks_BytecodeWriter_getGcPrev(BytecodeWriter *);
extern void methodAndChildrenMarker(lua_State *, Method *);
struct LuaObject { void *owner; HksObject value; LuaObject *next; };
struct HksGlobal {
    char runtimeAndRegistry[472];
    StructProto **m_protoList;
    unsigned short m_protoSize, m_protoAllocSize;
    HashTable *m_structProtoByName;
    struct { size_t flags; UserData *m_next; } m_userDataList;
    char stateAndCompiler[1416 - 512];
    LuaObject *m_luaplusObjectList;
};
class MemoryManager {
public:
    void *m_allocator, *m_allocatorUd;
    int m_chunkColor;
    size_t m_used;
    void initializeSweep();
    int sweep(int, int, int, int);
};
class GarbageCollector {
    int m_target, m_stepsLeft, m_stepLimit;
    struct { int markCosts[10], m_freeChunk, m_sweepTraverse; } m_costs;
    int m_unit;
    jmp_buf *m_jumpPoint;
    lua_State *m_mainState, *m_finalizerState;
    MemoryManager *m_memory;
    int m_phase;
    struct { ResumeData_Entry *m_storage; int m_numEntries; unsigned m_numAllocated; } m_resumeStack;
    char markingStacks[72];
    HksObject m_safeTableValue;
    lua_State *m_startOfStateStackList, *m_endOfStateStackList, *m_currentState;
    HksObject m_safeValue;
    CodeGenerator *m_compiler;
    BytecodeReader *m_bytecodeReader;
    BytecodeWriter *m_bytecodeWriter;
    int m_pauseMultiplier, m_stepMultiplier;
    bool m_stopped;
    void *m_gcPolicy;
    size_t m_pauseTriggerMemoryUsage;
    int m_stepTriggerCountdown;
    unsigned m_stringTableIndex, m_stringTableSize;
    UserData *m_lastBlackUD, *m_activeUD;

    void markState_extend(lua_State *, VisitData_Header *, size_t);
    void markState_common(lua_State *, VisitData_State *, size_t);
    void markWeakTable(HashTable *, VisitData_Table *, size_t);
    void markTable_common(HashTable *, VisitData_Table *, size_t);
    void markUserdata_common(UserData *, VisitData_Userdata *, size_t);
    void markClosure_common(HksClosure *, VisitData_Closure *, size_t);
    void markCClosure_common(cclosure *, VisitData_CClosure *, size_t);
    void markStruct_common(StructInst *, VisitData_StructInst *, size_t);
    void markGreyStack(size_t);
    void markTObject(HksObject *, VisitData_Header *, size_t);
    void markStateStacks(size_t);
    void markTable_extend(HashTable *, VisitData_Header *, size_t);
    void markStructProto(const StructProto *);
    void processAllCoroutines();
    void cleanWeakTables();
    void finalizeUserdata(lua_State *);
    void processInternList();
    __declspec(noreturn) void yield(VisitData_Header *);
    int increment(lua_State *, GC_Call_Type, int);
};

// src: PC_PDB_2019 0x141a09780
int GarbageCollector::increment(lua_State *callingState, GC_Call_Type callType, int size)
{
    if (m_jumpPoint)
        return 0;
    jmp_buf jumpBuffer;
    m_jumpPoint = &jumpBuffer;
    int result = 0;
    do {
        if (setjmp(jumpBuffer)) {
            m_stepsLeft = m_stepLimit;
        } else {
            switch (m_phase) {
            case 0:
                m_resumeStack.m_numEntries = 0;
                m_startOfStateStackList = 0;
                m_endOfStateStackList = 0;
                m_currentState = 0;
                m_phase = 1;
                markState_extend(m_mainState, 0, 300);
            case 1:
                while (m_resumeStack.m_numEntries > 0) {
                    ResumeData_Entry &entry = m_resumeStack.m_storage[--m_resumeStack.m_numEntries];
                    switch (entry.State.h.m_type) {
                    case 8: {
                        lua_State *state = entry.State.m_state;
                        VisitData_State visit = {0, entry.State};
                        markState_common(state, &visit, 300);
                        break;
                    }
                    case 5: {
                        VisitData_Table visit = {0, entry.Table};
                        if (entry.Table.m_weakness)
                            markWeakTable(entry.Table.m_table, &visit, 299);
                        else
                            markTable_common(entry.Table.m_table, &visit, 300);
                        break;
                    }
                    case 7: {
                        VisitData_Userdata visit = {0, entry.Userdata};
                        markUserdata_common(visit.m_data.m_data, &visit, 300);
                        break;
                    }
                    case 9: {
                        VisitData_Closure visit = {0, entry.Closure};
                        markClosure_common(entry.Closure.m_closure, &visit, 300);
                        break;
                    }
                    case 10: {
                        VisitData_CClosure visit = {0, entry.CClosure};
                        markCClosure_common(entry.CClosure.m_cclosure, &visit, 300);
                        break;
                    }
                    case 12: {
                        VisitData_StructInst visit = {0, entry.Struct};
                        markStruct_common(entry.Struct.m_struct, &visit, 300);
                        break;
                    }
                    }
                }
                markGreyStack(300);
                if (m_safeTableValue.t & 15)
                    markTObject(&m_safeTableValue, 0, 300);
                if (m_safeValue.t & 15)
                    markTObject(&m_safeValue, 0, 300);
                for (LuaObject *obj = m_mainState->m_global->m_luaplusObjectList; obj; obj = obj->next)
                    markTObject(&obj->value, 0, 300);
                markStateStacks(300);
                for (CodeGenerator *gen = m_compiler; gen; gen = gen->m_next)
                    gen->markMethods(methodAndChildrenMarker);
                for (BytecodeReader *r = m_bytecodeReader; r; r = r->m_next)
                    if (Method *method = r->getReadMethod())
                        methodAndChildrenMarker(0, method);
                for (BytecodeWriter *w = m_bytecodeWriter; w; w = hkbInternal_hks_BytecodeWriter_getGcPrev(w))
                    markTable_extend(hkbInternal_hks_BytecodeWriter_getGcTable(w), 0, 300);
                for (size_t i = 0; i < m_mainState->m_global->m_protoSize; ++i)
                    markStructProto(m_mainState->m_global->m_protoList[i]);
                m_memory->m_chunkColor = 1;
                m_phase = 2;
            case 2:
                processAllCoroutines();
                cleanWeakTables();
                m_phase = 3;
                m_lastBlackUD = reinterpret_cast<UserData *>(&m_mainState->m_global->m_userDataList);
                m_activeUD = m_mainState->m_global->m_userDataList.m_next;
            case 3:
                finalizeUserdata(callingState);
                m_phase = 4;
            case 4:
                processInternList();
                m_memory->m_chunkColor = 0;
                m_memory->initializeSweep();
                m_phase = 5;
            case 5:
                m_stepsLeft = m_memory->sweep(m_stepsLeft, m_costs.m_freeChunk, m_costs.m_sweepTraverse, m_target);
                if (m_stepsLeft < m_target)
                    yield(0);
                m_phase = 6;
            case 6:
                double pause = static_cast<double>(m_pauseMultiplier);
                pause *= 0.01;
                double used = static_cast<double>(m_memory->m_used);
                m_pauseTriggerMemoryUsage = static_cast<size_t>(used * pause);
                m_phase = 0;
            }
            result = 1;
        }
    } while (!result && m_target == INT_MIN);
    m_jumpPoint = 0;
    return result;
}
}
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_increment

// @f4 0x141a09cf0
namespace ns_hkbInternal_hks_GarbageCollector_createFinalizerState {
struct Context {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t counter;
};

struct AllocatedObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    void* unkA8;
};

struct FunctionState {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    Context* context;
    AllocatedObject* object;
};

extern "C" uint8_t hkbInternal_hks_StaticStringCache_s_strings_22_m_flags;
extern "C" uint8_t string_1789;
extern "C" uint8_t hkbInternal_hks_GarbageCollector_luaWrapper_finalizeUserdata_address;

AllocatedObject* hkbInternal_hksi_lua_newthread(Context* context);
void hkbInternal_hksi_hks_pushnamedcclosure(AllocatedObject* object, void* callback, int arg, void* name, int flags);

void hkbInternal_hks_GarbageCollector_createFinalizerState(FunctionState* state)
{
    AllocatedObject* object = hkbInternal_hksi_lua_newthread(state->context);
    state->object = object;
    object->unkA8 = &hkbInternal_hks_StaticStringCache_s_strings_22_m_flags;
    hkbInternal_hksi_hks_pushnamedcclosure(state->object, &hkbInternal_hks_GarbageCollector_luaWrapper_finalizeUserdata_address, 0, &string_1789, 0);
    state->context->counter += (uint64_t)-16;
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_createFinalizerState

// @f4 0x141a09d50
namespace ns_hkbInternal_hks_GarbageCollector_finalizeUserdata {
// src: PC_PDB_2019 0x141a09d50

namespace hkbInternal {

struct HksObject {
    unsigned int type;
    unsigned int aux;
    unsigned __int64 value;
};

struct lua_State {
    char pad0[0x10];
    void* m_global;
    char pad1[0x48 - 0x18];
    HksObject* m_top;
    HksObject* m_base;
};

namespace hks {

struct State;

enum AllocTypes { ALLOC_USERDATA = 0x1b };

class MemoryManager {
public:
    void release(void* ptr, unsigned __int64 size, AllocTypes type);
};

struct UserData {
    unsigned __int64 header;
    UserData* next;
};

struct VisitData_Header;

void swap_state_contents(State* a, State* b);

class GarbageCollector {
private:
    void finalizeUserdata(lua_State* callingState);
    void createFinalizerState();
    __declspec(noreturn) void yield(VisitData_Header* visit);

    char pad0[0x48];
    lua_State* m_mainState;
    lua_State* m_finalizerState;
    char pad1[0xb8 - 0x58];
    int m_finalizing;
    char pad3[0x148 - 0xbc];
    UserData* m_activeUD;
};

}

int hksi_lua_pcall(lua_State* L, int nargs, int nresults, int errfunc);
float hks_obj_tonumber(lua_State* L, const HksObject* obj);

}

using namespace hkbInternal;
using namespace hkbInternal::hks;

static __forceinline void PushCopyOfTop(lua_State* L)
{
    HksObject* top = L->m_top;
    top[0] = top[-1];
    L->m_top = top + 1;
}

static __forceinline void ClearToLimit(lua_State* L)
{
    HksObject* limit = L->m_base + 1;
    for (HksObject* p = L->m_top; p < limit; ++p)
        p->type = 0;
    L->m_top = limit;
}

void GarbageCollector::finalizeUserdata(lua_State* callingState)
{
    m_finalizing = 1;
    if (!m_finalizerState)
        createFinalizerState();
    swap_state_contents(reinterpret_cast<State*>(callingState), reinterpret_cast<State*>(m_finalizerState));
    PushCopyOfTop(callingState);
    int err = hksi_lua_pcall(callingState, 0, 1, 0);
    while (err != 0) {
        UserData* next = m_activeUD->next;
        ClearToLimit(callingState);
        MemoryManager* memory = static_cast<MemoryManager*>(m_mainState->m_global);
        memory->release(m_activeUD, m_activeUD->header >> 10, ALLOC_USERDATA);
        m_activeUD = next;
        PushCopyOfTop(callingState);
        err = hksi_lua_pcall(callingState, 0, 1, 0);
    }
    int result = 0;
    if (callingState->m_base + 1 >= callingState->m_top)
        result = 0;
    else
        result = static_cast<int>(hks_obj_tonumber(callingState, callingState->m_base + 1));
    ClearToLimit(callingState);
    swap_state_contents(reinterpret_cast<State*>(callingState), reinterpret_cast<State*>(m_finalizerState));
    m_finalizing = 0;
    if (result)
        return;
    yield(0);
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_finalizeUserdata

// @f4 0x141a09ee0
namespace ns_hkbInternal_hks_GarbageCollector_luaWrapper_finalizeUserdata {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x58];
    unsigned char m58; // +0x58
    uint8_t pad59[0x3f];
    void* m98; // +0x98
};

void hkbInternal_hks_GarbageCollector_finalizeUserdataWorker(void*, void*);
void hkbInternal_hks_GarbageCollector_finalizeALLUserdataWorker(void*, void*);

int hkbInternal_hks_GarbageCollector_luaWrapper_finalizeUserdata(Object* apArg1)
{
    if ((unsigned __int64)apArg1->m10->m98 != -1)
    {
        hkbInternal_hks_GarbageCollector_finalizeUserdataWorker(&apArg1->m10->m58, apArg1);
        return 1;
    }
    hkbInternal_hks_GarbageCollector_finalizeALLUserdataWorker(&apArg1->m10->m58, apArg1);
    return 1;
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_luaWrapper_finalizeUserdata

// @f4 0x141a09f30
namespace ns_hkbInternal_hks_GarbageCollector_finalizeUserdataWorker {
// src: PC_PDB_2019 0x141a09f30

namespace hkbInternal {

struct lua_State;

namespace hks {

struct UserData {
    unsigned __int64 m_header;
    void* m_payload;
};

struct GlobalHolder {
    char pad[0x10];
    void* releaseTarget;
};

struct GarbageCollector {
    int m_target;
    int m_stepsLeft;
    char pad0[0x20];
    int m_stepLimit2;
    char pad1[0x1c];
    void* m_holder;
    char pad2[0xf0];
    void* m_lastBlackUD;
    void* m_activeUD;

private:
    void finalizeUserdataWorker(lua_State*);
};

} // namespace hks

struct lua_State {
    char pad0[0x10];
    void* m_global;
    char pad1[0x30];
    void* m_finalizerStack;
    char pad2[0x08];
    int m_status;
};

} // namespace hkbInternal

extern "C" {
    int hkbInternal_hks_GarbageCollector_finalize(hkbInternal::hks::GarbageCollector*, hkbInternal::lua_State*, hkbInternal::hks::UserData*);
    void hkbInternal_hks_MemoryManager_release(void*, hkbInternal::hks::UserData*, unsigned __int64, unsigned int);
}

void hkbInternal::hks::GarbageCollector::finalizeUserdataWorker(lua_State* callingState)
{
    UserData* ud = (UserData*)m_activeUD;
    void* stack;
    if (!ud) goto tail;

    for (;;)
    {
        void* next = ud->m_payload;
        int stepsLeft;
        if ((ud->m_header & 1) == 0)
        {
            UserData* last = (UserData*)m_lastBlackUD;
            last->m_payload = next;
            m_activeUD = ud;
            int steps = hkbInternal_hks_GarbageCollector_finalize(this, callingState, ud);
            GlobalHolder* holder = (GlobalHolder*)m_holder;
            next = ud->m_payload;
            unsigned __int64 size = ud->m_header >> 10;
            hkbInternal_hks_MemoryManager_release(holder->releaseTarget, ud, size, 0x1b);
            stepsLeft = m_stepsLeft - steps;
        }
        else
        {
            m_lastBlackUD = ud;
            ud->m_header &= ~1ull;
            stepsLeft = m_stepsLeft - m_stepLimit2;
        }
        m_activeUD = next;
        if (stepsLeft < m_target) goto finish;
        m_stepsLeft = stepsLeft;
        ud = (UserData*)next;
        if (next) continue;
        goto tail;

    finish:
        stack = callingState->m_finalizerStack;
        *(unsigned int*)((char*)stack + 8) = 0;
        goto common;
    }

tail:
    m_lastBlackUD = (void*)((char*)callingState->m_global + 0x1f0);
    stack = callingState->m_finalizerStack;
    *(float*)((char*)stack + 8) = 1.0f;

common:
    *(unsigned int*)stack = 3;
    callingState->m_finalizerStack = (void*)((char*)stack + 0x10);
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_finalizeUserdataWorker

// @f4 0x141a0a040
namespace ns_hkbInternal_hks_GarbageCollector_finalizeALLUserdataWorker {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        struct UserData
        {
            void* field0;
            UserData* field8;
        };

        enum AllocTypes : unsigned int
        {
            ALLOC_USERDATA = 0x1b
        };

        struct HksGlobal
        {
            int field0;
            float field4;
            float field8;
        };

        class GarbageCollector
        {
        public:
            void finalizeALLUserdataWorker(lua_State* callingState);

        private:
            uint8_t pad0[0xb8];
            int m_finalizing;
            uint8_t padBC[0x8c];
            void* m_memory;
            uint8_t pad148[8];
            UserData* m_activeUD;
        };
    }

    struct lua_State
    {
        uint8_t pad0[0x48];
        hks::HksGlobal* m_global;
    };
}

extern "C" int hkbInternal_hks_GarbageCollector_finalize(hkbInternal::hks::GarbageCollector* collector, hkbInternal::lua_State* state, hkbInternal::hks::UserData* userData);
extern "C" void hkbInternal_hks_MemoryManager_release(void* memory, void* ptr, uint64_t size, unsigned int type);

// src: PC_PDB_2019 0x141a0a040
void hkbInternal::hks::GarbageCollector::finalizeALLUserdataWorker(hkbInternal::lua_State* callingState)
{
    UserData* current = *(UserData**)((uint8_t*)this + 0x148);
    hkbInternal::lua_State* state = callingState;
    GarbageCollector* collector = this;
    m_finalizing = 1;
    while (current != 0)
    {
        UserData* next = current->field8;
        *(UserData**)((uint8_t*)this + 0x148) = current;
        hkbInternal_hks_GarbageCollector_finalize(collector, state, current);
        void* memory = *(void**)((uint8_t*)this + 0x48);
        void* manager = *(void**)((uint8_t*)memory + 0x10);
        uint64_t size = (uint64_t)current->field0 >> 10;
        hkbInternal_hks_MemoryManager_release(manager, current, size, 0x1b);
        current = next;
    }
    m_finalizing = 0;
    HksGlobal* global = state->m_global;
    global->field8 = 1.0f;
    global->field0 = 3;
    state->m_global = (HksGlobal*)((uint8_t*)global + 0x10);
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_finalizeALLUserdataWorker

// @f4 0x141a0a0f0
namespace ns_hkbInternal_hks_GarbageCollector_initVisitStack {
struct Stream;

void* hkbInternal_hks_MemoryManager_allocateNoHeader(Stream* allocator, uint64_t size, uint32_t type);
int hkbInternal_hks_OutOfMemoryError(void* state, uint64_t size);

struct Allocator
{
    uint8_t unk00[0x48];
    void* unk48;
    uint8_t unk50[0x8];
    Stream* unk58;
    uint8_t unk60[0x8];
    void* buffer;
    uint32_t unk70;
    uint32_t unk74;
};

// src: PC_PDB_2019 0x141a0a0f0
void hkbInternal_hks_GarbageCollector_initVisitStack(Allocator* self)
{
    void* buffer;
    for (;;)
    {
        buffer = hkbInternal_hks_MemoryManager_allocateNoHeader(self->unk58, 0x400, 0x17);
        self->buffer = buffer;
        if (buffer != 0)
            break;
        hkbInternal_hks_OutOfMemoryError(self->unk48, 0x400);
    }
    memset(self->buffer, 0, 0x400);
    self->unk70 = 0;
    self->unk74 = 0x20;
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_initVisitStack

// @f4 0x141a0a180
namespace ns_hkbInternal_hks_GarbageCollector_initWeakStack {
// src: PC_PDB_2019 0x141a0a180 (declaration types; members are read and written at byte offsets)

int32_t hkbInternal_hks_OutOfMemoryError(uint8_t*, uint64_t);
uint8_t* hkbInternal_hks_MemoryManager_allocateNoHeader(uint8_t*, uint64_t, int32_t);
void memset_2(uint64_t, uint32_t, uint64_t);

void hkbInternal_hks_GarbageCollector_initWeakStack(uint8_t* self, int32_t a1)
{
    uint8_t* v0;
    uint64_t t0;
    uint8_t* r1;
    uint64_t t2;
    uint8_t* r3;
    t0 = *(uint64_t*)(self + 0x58);
    r1 = hkbInternal_hks_MemoryManager_allocateNoHeader((uint8_t*)t0, ((uint64_t)(int64_t)a1 << (uint8_t)0x4), 0x18);
    *(uint64_t*)(self + 0xa8) = (uint64_t)r1;
    if (((uint64_t)r1 == (uint64_t)0)) {
        do {
            hkbInternal_hks_OutOfMemoryError((uint8_t*)*(uint64_t*)(self + 0x48), ((uint64_t)(int64_t)a1 << (uint8_t)0x4));
            t2 = *(uint64_t*)(self + 0x58);
            r3 = hkbInternal_hks_MemoryManager_allocateNoHeader((uint8_t*)t2, ((uint64_t)(int64_t)a1 << (uint8_t)0x4), 0x18);
            *(uint64_t*)(self + 0xa8) = (uint64_t)r3;
        } while (((uint64_t)r3 == (uint64_t)0));
        v0 = r3;
    } else {
        v0 = r1;
    }
    memset_2(*(uint64_t*)(self + 0xa8), 0, ((uint64_t)(int64_t)a1 << (uint8_t)0x4));
    *(uint32_t*)(self + 0xb4) = (uint32_t)a1;
    *(uint32_t*)(self + 0xb0) = 0;
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_initWeakStack

// @f4 0x141a0a230
namespace ns_hkbInternal_hks_GarbageCollector_shutdown {
// src: PC_PDB_2019 0x141a0a230

extern "C" void hkbInternal_hks_MemoryManager_release(void* memory, void* data, unsigned __int64 size, int allocType);
extern "C" void hkbInternal_hks_GarbageCollector_finalizeUserdata(void* collector, void* state);

namespace hkbInternal {

struct GlobalState;
struct _SETJMP_FLOAT128;

// One tracked user data block: its allocated size and the next block of the list.
struct UserData
{
    unsigned __int64 m_size;  // 0x00
    UserData*        m_next;  // 0x08
};

struct lua_State
{
    lua_State*   m_nextState;    // 0x00
    lua_State*   m_prevState;    // 0x08
    GlobalState* m_globalState;  // 0x10
};

// The shared state of a script context; the list of live user data blocks
// starts with a sentinel object at its end.
struct GlobalState
{
    unsigned char m_shared[0x1F0];  // 0x000
    UserData      m_udHead;         // 0x1F0
};

struct HksObject
{
    void* m_object;  // 0x00
    int   m_type;    // 0x08
    int   m_meta;    // 0x0C
};

namespace hks {

// Allocation categories of the collector's work lists.
enum AllocTypes
{
    ALLOC_RESUME_STACK = 23,
    ALLOC_WEAK_STACK   = 24,
    ALLOC_GREY_STACK   = 25,
    ALLOC_REMARK_STACK = 26
};

struct HksGcWeights
{
    unsigned int m_weight[12];  // 0x00
};

struct ResumeEntry
{
    lua_State* m_state;        // 0x00
    HksObject  m_value;        // 0x08
    int        m_stepCount;    // 0x18
    int        m_resumeCount;  // 0x1C
};

struct WeakEntry
{
    UserData* m_userData;  // 0x00
    int       m_kind;      // 0x08
    int       m_flags;     // 0x0C
};

struct GreyEntry
{
    UserData* m_userData;  // 0x00
    int       m_state;     // 0x08
    int       m_flags;     // 0x0C
};

struct ResumeStack
{
    ResumeEntry* m_data;      // 0x00
    unsigned int m_size;      // 0x08
    unsigned int m_capacity;  // 0x0C
};

struct WeakStack
{
    WeakEntry* m_data;      // 0x00
    unsigned int m_size;      // 0x08
    unsigned int m_capacity;  // 0x0C
};

struct GreyStack
{
    GreyEntry*        m_data;      // 0x00
    unsigned __int64  m_size;      // 0x08
    unsigned __int64  m_capacity;  // 0x10
};

struct RemarkStack
{
    UserData**        m_data;      // 0x00
    unsigned __int64  m_size;      // 0x08
    unsigned __int64  m_capacity;  // 0x10
};

class GarbageCollector
{
public:
    void shutdown();

private:
    int          m_target;                        // 0x000
    int          m_stepsLeft;                     // 0x004
    int          m_stepLimit;                     // 0x008
    HksGcWeights m_costs;                         // 0x00C
    int          m_unit;                          // 0x03C
    _SETJMP_FLOAT128* m_jumpPoint;                // 0x040
    lua_State*   m_mainState;                     // 0x048
    lua_State*   m_finalizerState;                // 0x050
    void*        m_memory;                        // 0x058
    int          m_phase;                         // 0x060
    ResumeStack  m_resumeStack;                   // 0x068
    GreyStack    m_greyStack;                     // 0x078
    RemarkStack  m_remarkStack;                   // 0x090
    WeakStack    m_weakStack;                     // 0x0A8
    int          m_finalizing;                    // 0x0B8
    HksObject    m_safeTableValue;                // 0x0C0
    lua_State*   m_startOfStateStackList;         // 0x0D0
    lua_State*   m_endOfStateStackList;           // 0x0D8
    lua_State*   m_currentState;                  // 0x0E0
    HksObject    m_safeValue;                     // 0x0E8
    void*        m_compiler;                      // 0x0F8
    void*        m_bytecodeReader;                // 0x100
    void*        m_bytecodeWriter;                // 0x108
    int          m_pauseMultiplier;               // 0x110
    int          m_stepMultiplier;                // 0x114
    bool         m_stopped;                       // 0x118
    void*        m_gcPolicy;                      // 0x120
    unsigned __int64 m_pauseTriggerMemoryUsage;   // 0x128
    int          m_stepTriggerCountdown;          // 0x130
    unsigned int m_stringTableIndex;              // 0x134
    unsigned int m_stringTableSize;               // 0x138
    UserData*    m_lastBlackUD;                   // 0x140
    UserData*    m_activeUD;                      // 0x148
};

void GarbageCollector::shutdown()
{
    m_jumpPoint = (_SETJMP_FLOAT128*)-1;
    m_stepsLeft = 1;
    m_target = (int)0x80000000u;

    m_lastBlackUD = &m_mainState->m_globalState->m_udHead;
    m_activeUD = m_mainState->m_globalState->m_udHead.m_next;

    hkbInternal_hks_GarbageCollector_finalizeUserdata(this, m_mainState);

    m_mainState->m_globalState->m_udHead.m_next = 0;
    m_finalizerState = 0;

    if (m_greyStack.m_data)
        hkbInternal_hks_MemoryManager_release(m_mainState->m_globalState, m_greyStack.m_data,
                      m_greyStack.m_capacity * sizeof(GreyEntry), ALLOC_GREY_STACK);

    if (m_remarkStack.m_data)
        hkbInternal_hks_MemoryManager_release(m_mainState->m_globalState, m_remarkStack.m_data,
                      m_remarkStack.m_size * sizeof(UserData*), ALLOC_REMARK_STACK);

    if (m_resumeStack.m_data)
        hkbInternal_hks_MemoryManager_release(m_mainState->m_globalState, m_resumeStack.m_data,
                      m_resumeStack.m_capacity * sizeof(ResumeEntry), ALLOC_RESUME_STACK);

    if (m_weakStack.m_data)
        hkbInternal_hks_MemoryManager_release(m_mainState->m_globalState, m_weakStack.m_data,
                      m_weakStack.m_capacity * sizeof(WeakEntry), ALLOC_WEAK_STACK);
}

}}
}   // namespace ns_hkbInternal_hks_GarbageCollector_shutdown

// @f4 0x141a0a340
namespace ns_hkbInternal_hks_GarbageCollector_saveTableValue {
void hkbInternal_hks_GarbageCollector_saveTableValue(int64_t argument1,uint64_t *argument2)
{
  if (*(int64_t *)(argument1 + 0x40) == 0) {
    *(uint64_t *)(argument1 + 0xc0) = *argument2;
    *(uint64_t *)(argument1 + 200) = argument2[1];
  }
  return;
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_saveTableValue

// @f4 0x141a0a370
namespace ns_hkbInternal_hks_GarbageCollector_getAllocatedSize {
int64_t hkbInternal_hks_GarbageCollector_getAllocatedSize(int64_t argument1)
{
  return (*(int64_t *)(argument1 + 0x98) +
         ((uint64_t)*(uint32_t *)(argument1 + 0xb4) + (uint64_t)*(uint32_t *)(argument1 + 0x74) * 2 +
         *(int64_t *)(argument1 + 0x88)) * 2) * 8;
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_getAllocatedSize

// @f4 0x141a0a3a0
namespace ns_hkbInternal_hks_GarbageCollector_profileDumpAllocations {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::GarbageCollector), 336 bytes
class GarbageCollector {
public:
    void profileDumpAllocations() const;
};

}
}

// Allocation profiling is not compiled in.
// src: PC_PDB_2019 0x141a0a3a0
void hkbInternal::hks::GarbageCollector::profileDumpAllocations() const
{
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_profileDumpAllocations

// @f4 0x141a0a3b0
namespace ns_hkbInternal_hks_GarbageCollector_clearTableValue {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace hkbInternal
{
namespace hks
{
struct GarbageCollector
{
    uint8_t unknown000[0x40];
    void* jumpPoint;
    uint8_t unknown048[0x78];
    uint32_t safeTableValue;
};
}
}

void hkbInternal_hks_GarbageCollector_clearTableValue(hkbInternal::hks::GarbageCollector* object)
{
    if (object->jumpPoint == 0)
        object->safeTableValue = 0;
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_clearTableValue

// @f4 0x141a0a3d0
namespace ns_hkbInternal_hks_GarbageCollector_saveValue {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace hkbInternal {
namespace hks {

struct HashTable;

class GarbageCollector
{
public:
    uint8_t unknown000[0xe8];
    uint32_t unknown0e8;
    uint8_t unknown0ec[0x4];
    const HashTable* unknown0f0;
};

class HksObject
{
public:
    uint32_t type;
    uint8_t unknown004[0x4];
    void* value;
};

}
}

void hkbInternal_hks_GarbageCollector_saveValue(hkbInternal::hks::GarbageCollector* object, const hkbInternal::hks::HashTable* value)
{
    object->unknown0f0 = value;
    object->unknown0e8 = 5;
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_saveValue

// @f4 0x141a0a3f0
namespace ns_hkbInternal_hks_GarbageCollector_clearValue {
struct Object
{
    uint8_t unk000[0xe8];
    uint32_t unk0e8;
};

void hkbInternal_hks_GarbageCollector_clearValue(Object* object)
{
    object->unk0e8 = 0;
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_clearValue

// @f4 0x141a0a410
namespace ns_hkbInternal_hks_GarbageCollector_checkStep {
struct Object_141a0a570;

struct Stream {
    uint8_t unk00[4];
    uint32_t unk04;
    uint8_t unk08[0x34];
    uint32_t unk3c;
    uint8_t unk40[8];
    void* unk48;
    uint8_t unk50[8];
    struct Object_141a0a410* unk58;
    uint8_t unk60[0xb4];
    uint32_t unk114;
    uint8_t unk118;
    uint8_t unk119[7];
    int (__fastcall* unk120)(void*);
    uint64_t unk128;
    int32_t unk130;
};

struct Object_141a0a410 {
    uint8_t unk00[0x18];
    uint64_t unk18;
};
int hkbInternal_hks_GarbageCollector_increment(Object_141a0a570*,void*,int,int);

void hkbInternal_hks_GarbageCollector_checkStep(Stream* stream, void* data, uint32_t amount)
{
    stream->unk130 -= amount;
    Object_141a0a410* buffer = stream->unk58;
    if (buffer->unk18 > stream->unk128)
    {
        if (stream->unk130 <= 0)
        {
            if (stream->unk118 == 0)
            {
                int (__fastcall* callback)(void*) = stream->unk120;
                stream->unk130 = 0x13d;
                if (callback == 0 || callback(stream->unk48) == 0)
                {
                    stream->unk04 = stream->unk114 * stream->unk3c * 0x13d;
                    hkbInternal_hks_GarbageCollector_increment((Object_141a0a570*)stream, data, 0, 0);
                }
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_checkStep

// @f4 0x141a0a4a0
namespace ns_hkbInternal_hks_GarbageCollector_writeBarrier {
namespace hkbInternal {

struct ChunkBits
{
    union
    {
        uint64_t m_flags;   // 0x00
        uint8_t m_flagsLow;
    };
    uint64_t m_extra;       // 0x08
};

struct HksObject
{
    uint32_t t;             // 0x00
    ChunkBits* p;           // 0x08
};

namespace hks {

struct GenericChunkHeader
{
    uint64_t m_flags;
};

class GarbageCollector
{
public:
    void writeBarrier(const GenericChunkHeader* to, const HksObject* from);
private:
    void pushGreyStack(const HksObject* obj);
};

// src: PC_PDB_2019 0x141a0a4a0
void GarbageCollector::writeBarrier(const GenericChunkHeader* to, const HksObject* from)
{
    uint32_t type = from->t & 0xf;
    if ((type >= 4 && type <= 10) || type == 12)
    {
        if (to->m_flags & 1)
        {
            if (type == 4 && (from->p->m_extra & 0x8000000000000000ULL))
                return;
            ChunkBits* chunk = from->p;
            if (!(chunk->m_flagsLow & 1))
            {
                chunk->m_flags |= 1;
                if (type != 4)
                    pushGreyStack(from);
            }
        }
    }
}

}}
}   // namespace ns_hkbInternal_hks_GarbageCollector_writeBarrier

// @f4 0x141a0a500
namespace ns_hkbInternal_hks_GarbageCollector_tableRehashBarrier {
void hkbInternal_hks_GarbageCollector_pushTableRehashStack(void* a, void* b);

void hkbInternal_hks_GarbageCollector_tableRehashBarrier(void* a, uint8_t* flags)
{
    if (*flags & 1)
        hkbInternal_hks_GarbageCollector_pushTableRehashStack(a, flags);
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_tableRehashBarrier

// @f4 0x141a0a520
namespace ns_hkbInternal_hks_GarbageCollector_setStepMul {
struct State
{
    int32_t unk00;
    int32_t unk04;
    int32_t unk08;
    uint8_t unk0c[0x30];
    int32_t unk3c;
    uint8_t unk40[0xd4];
    int32_t unk114;
};

int32_t hkbInternal_hks_GarbageCollector_setStepMul(State* state, int32_t count)
{
    int32_t previous = state->unk114;

    if (count > 0)
    {
        int32_t stride = state->unk3c;
        state->unk114 = count;
        state->unk00 = 1;
        int32_t total = stride * count;
        state->unk08 = total;
        state->unk04 = total;
    }
    else
    {
        int32_t stride = state->unk3c;
        state->unk114 = 1;
        state->unk00 = (int32_t)0x80000000;
        state->unk08 = stride;
        state->unk04 = stride;
    }

    return previous;
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_setStepMul

// @f4 0x141a0a570
namespace ns_hkbInternal_hks_GarbageCollector_stepNonIncremental {
struct Object_141a0a570
{
    int flags;
    uint8_t unk04[0x44];
    void* unk48;
    uint8_t unk50[0xd0];
    int (*callback)(void*);
};

int hkbInternal_hks_GarbageCollector_increment(Object_141a0a570* object, void* arg, int count, int flags);

int hkbInternal_hks_GarbageCollector_stepNonIncremental(Object_141a0a570* object, void* arg, int count)
{
    if (object->callback != 0)
    {
        if (object->callback(object->unk48))
            return 0;
    }

    int savedFlags = object->flags;
    object->flags = 0x80000000;
    int result = hkbInternal_hks_GarbageCollector_increment(object, arg, count, -1);
    object->flags = savedFlags;
    return result;
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_stepNonIncremental

// @f4 0x141a0a5f0
namespace ns_hkbInternal_hks_GarbageCollector_stepIncremental {
// src: PC_PDB_2019 0x141a0a5f0

namespace hkbInternal
{

struct lua_State;

namespace hks
{

enum GC_Call_Type
{
    GC_CALL_NONE = 0
};

class MemoryManager;

// One cost weight per garbage collection step.
class HksGcWeights
{
public:
    int m_weight[12];
};

// A stack of states visited by one collection phase.
template <int N>
class StateStack
{
public:
    lua_State* m_states[N];
};

// A script value: the type tag followed by the value itself.
class HksObject
{
public:
    unsigned int m_type;
    union
    {
        void* p;
        double n;
        bool b;
    } m_value;
};

class GarbageCollector
{
public:
    int stepIncremental(lua_State* callingState, GC_Call_Type callType, int size);

private:
    int increment(lua_State* callingState, GC_Call_Type callType, int size);

public:
    int m_target;                              // 0x00
    int m_stepsLeft;                           // 0x04
    int m_stepLimit;                           // 0x08
    HksGcWeights m_costs;                      // 0x0c
    int m_unit;                                // 0x3c
    void* m_jumpPoint;                         // 0x40
    lua_State* m_mainState;                    // 0x48
    lua_State* m_finalizerState;               // 0x50
    MemoryManager* m_memory;                   // 0x58
    int m_phase;                               // 0x60
    StateStack<2> m_resumeStack;               // 0x68
    StateStack<3> m_greyStack;                 // 0x78
    StateStack<3> m_remarkStack;               // 0x90
    StateStack<2> m_weakStack;                 // 0xa8
    int m_finalizing;                          // 0xb8
    HksObject m_safeTableValue;                // 0xc0
    lua_State* m_startOfStateStackList;        // 0xd0
    lua_State* m_endOfStateStackList;          // 0xd8
    lua_State* m_currentState;                 // 0xe0
    HksObject m_safeValue;                     // 0xe8
    void* m_compiler;                          // 0xf8
    void* m_bytecodeReader;                    // 0x100
    void* m_bytecodeWriter;                    // 0x108
    int m_pauseMultiplier;                     // 0x110
    int m_stepMultiplier;                      // 0x114
    bool m_stopped;                            // 0x118
    int (*m_gcPolicy)(lua_State*);             // 0x120
};

int GarbageCollector::stepIncremental(lua_State* callingState, GC_Call_Type callType, int size)
{
    if (m_gcPolicy && m_gcPolicy(m_mainState))
        return 0;

    if (size)
        m_stepLimit = m_unit * size;

    int previousTarget = m_target;
    m_stepsLeft = m_stepLimit;
    m_target = 1;

    int result = increment(callingState, callType, size);
    m_target = previousTarget;
    return result;
}

} // namespace hks

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_GarbageCollector_stepIncremental

// @f4 0x141a0a680
namespace ns_hkbInternal_hks_GarbageCollector_initialize {
// Resets the garbage collector and sets up its weights, thresholds and work stacks for a new state.

namespace hkbInternal
{
    namespace hks
    {
        // src: reasoned name
        struct GlobalState
        {
            uint64_t unk000;
            uint64_t unk008;
            uint64_t unk010;
            uint64_t unk018;
            uint64_t unk020;
            uint64_t unk028;
            uint64_t unk030;
            uint64_t unk038;
            uint64_t unk040;
            uint64_t unk048;
            uint64_t unk050;
            uint64_t unk058;
            uint64_t unk060;
            uint64_t unk068;
            uint64_t unk070;
            uint64_t unk078;
            uint64_t unk080;
            uint64_t unk088;
            uint64_t unk090;
            uint64_t unk098;
            uint64_t unk0A0;
            uint64_t unk0A8;
            uint64_t unk0B0;
            uint64_t unk0B8;
            uint64_t unk0C0;
            uint64_t unk0C8;
            uint64_t unk0D0;
            uint64_t unk0D8;
            uint64_t unk0E0;
            uint64_t unk0E8;
            uint64_t unk0F0;
            uint64_t unk0F8;
            uint64_t unk100;
            uint64_t unk108;
            uint64_t unk110;
            uint64_t unk118;
            uint64_t unk120;
            uint64_t unk128;
            uint64_t unk130;
            uint64_t unk138;
            uint64_t unk140;
            uint64_t unk148;
            uint64_t unk150;
            uint64_t unk158;
            uint64_t unk160;
            uint64_t unk168;
            uint64_t unk170;
            uint64_t unk178;
            uint64_t unk180;
            uint64_t unk188;
            uint64_t unk190;
            uint64_t unk198;
            uint64_t unk1A0;
            uint64_t unk1A8;
            uint64_t unk1B0;
            uint64_t unk1B8;
            uint64_t unk1C0;
            uint64_t unk1C8;
            uint64_t unk1D0;
            uint64_t unk1D8;
            uint64_t unk1E0;
            uint64_t unk1E8;
            uint64_t unk1F0;
        };
    }

    struct lua_State
    {
        uint64_t unk000;
        uint64_t unk008;
        hks::GlobalState* global;
    };

    namespace hks
    {
        class HksGcWeights
        {
        public:
            void initialize();
            int calculateScale();

            int unk00;
            int unk04;
            int unk08;
            int unk0C;
            int unk10;
            int unk14;
            int unk18;
            int unk1C;
            int unk20;
            int unk24;
            int unk28;
            int unk2C;
        };

        class GarbageCollector
        {
        public:
            void initialize(lua_State* s, int pauseValue, int stepSize, int (*callback)(lua_State*), int weakStackSize);

        private:
            void initVisitStack();
            void initWeakStack(int size);

            uint32_t mode;
            int threshold;
            int debt;
            HksGcWeights weights;
            int scale;
            uint64_t unk040;
            lua_State* state;
            uint64_t unk050;
            GlobalState* global;
            int phase;
            int unk064;
            uint64_t unk068;
            uint64_t unk070;
            uint64_t unk078;
            uint64_t unk080;
            uint64_t unk088;
            uint64_t unk090;
            uint64_t unk098;
            uint64_t unk0A0;
            uint64_t unk0A8;
            uint64_t unk0B0;
            uint64_t unk0B8;
            uint64_t unk0C0;
            uint64_t unk0C8;
            uint64_t unk0D0;
            uint64_t unk0D8;
            uint64_t unk0E0;
            uint64_t unk0E8;
            uint64_t unk0F0;
            uint64_t unk0F8;
            uint64_t unk100;
            uint64_t unk108;
            int pauseValue;
            int stepSize;
            bool enabled;
            int (*callback)(lua_State*);
            uint64_t unk128;
            int unk130;
            int unk134;
            uint64_t unk138;
            uint64_t* globalEntry;
            uint64_t unk148;
        };

        // src: PC_PDB_2019 0x141a0a680
        void GarbageCollector::initialize(lua_State* s, int pauseValue, int stepSize, int (*callback)(lua_State*), int weakStackSize)
        {
            memset(this, 0, sizeof(*this));
            weights.initialize();
            scale = weights.calculateScale();
            mode = stepSize > 0 ? 1 : 0x80000000;
            state = s;
            global = s->global;
            enabled = true;
            threshold = scale * stepSize;
            debt = scale * stepSize;
            this->callback = callback;
            phase = 6;
            this->pauseValue = pauseValue;
            this->stepSize = stepSize;
            unk130 = 0x13d;
            globalEntry = &s->global->unk1F0;
            initVisitStack();
            initWeakStack(weakStackSize);
        }
    }
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_initialize

// @f4 0x141a0a770
namespace ns_hkbInternal_hks_GarbageCollector_checkDepth {
// src: PC_PDB_2019 0x141a0a770

namespace hkbInternal
{
namespace hks
{

struct VisitData_Header
{
};

// The collector hands its depth to the visitor; only what this check touches is declared here.
class GarbageCollector
{
public:
    void checkDepth(unsigned __int64 depth, VisitData_Header* data);

private:
    __declspec(noreturn) void yield(VisitData_Header* data);

    unsigned char m_unk000[0x100];  // 0x000
};

void GarbageCollector::checkDepth(unsigned __int64 depth, VisitData_Header* data)
{
    if (depth > 300)
        yield(data);
}

}  // namespace hks
}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_GarbageCollector_checkDepth

// @f4 0x141a0a7a0
namespace ns_hkbInternal_hks_GarbageCollector_setWeights {
namespace hkbInternal
{
	namespace hks
	{
		struct HksGcWeights
		{
			int calculateScale();

			int m_initialTimeMs;
			int m_maxTimeMs;
			int m_incrementalWorkUnits;
			int m_workUnitsPerMs;
			int m_maxWorkUnits;
			int m_stepMultiplier;
			int m_pauseMultiplier;
			int m_stringWeight;
			int m_userdataWeight;
			int m_tableWeight;
			int m_closureWeight;
			int m_otherWeight;
		};

		class GarbageCollector
		{
		public:
			void setWeights(const HksGcWeights& weights);

			uint8_t unk00[0xC];
			HksGcWeights m_weights;  // 0C
			int m_scale;             // 3C
		};

		// src: PC_PDB_2019 0x141a0a7a0
		void GarbageCollector::setWeights(const HksGcWeights& weights)
		{
			m_weights = weights;
			m_scale = m_weights.calculateScale();
		}
	}
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_setWeights

// @f4 0x141a0a810
namespace ns_hkbInternal_hks_GarbageCollector_yield {
namespace hkbInternal
{
namespace hks
{
class MemoryManager;

enum AllocTypes
{
    ALLOC_RESUME_STACK = 23  // guessed name; only the value is known
};

class MemoryManager
{
public:
    void* allocateNoHeader(size_t size, AllocTypes type);
    void release(void* memory, size_t size, AllocTypes type);
};

struct HksGlobal
{
    MemoryManager memory;  // field name inferred: the global's memory manager is its first member
};
}

union HksValue
{
    void* ptr;  // other members not used here
};

struct HksObject
{
    unsigned int t;
    HksValue v;
};

namespace hks
{
struct GenericChunkHeader
{
    uintptr_t flags;
};

struct ChunkHeader : GenericChunkHeader
{
    ChunkHeader* next;
};

struct UpValue;
struct CallSite;
struct InternString;

// Layouts not used here (sizes from the lua_State offsets).
struct CallStack
{
    uint64_t uiUnknown00;
    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
    uint64_t uiUnknown20;
    uint64_t uiUnknown28;
};

struct ApiStack
{
    uint64_t uiUnknown00;
    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
};
}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
    hks::UpValue* pending;
    HksObject globals;
    HksObject m_cEnv;
    hks::CallSite* m_callsites;
    int m_numberOfCCalls;
    void* m_context;
    hks::InternString* m_name;
    lua_State* m_next;
    lua_State* m_nextStateStack;
};

namespace hks
{
int OutOfMemoryError(lua_State* s, size_t size);

struct VisitData_Header
{
    VisitData_Header* m_prev;
};

// A resumable visit step: 32 bytes kept after the list header (field meanings unknown).
struct ResumeEntry
{
    uint64_t uiUnknown00;
    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
};

struct ResumeVisitData : VisitData_Header
{
    ResumeEntry entry;
};

class GarbageCollector
{
public:
    struct ResumeStack
    {
        ResumeEntry* data;  // guessed names
        int size;
        int capacity;
    };

    int m_target;
    int m_stepsLeft;
    int m_stepLimit;
    int uiUnknown0C;  // HksGcWeights m_costs, not used here
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
    uint64_t uiUnknown20;
    uint64_t uiUnknown28;
    uint64_t uiUnknown30;
    int uiUnknown38;
    int m_unit;
    jmp_buf* m_jumpPoint;
    lua_State* m_mainState;
    lua_State* m_finalizerState;
    MemoryManager* m_memory;
    int m_phase;
    ResumeStack m_resumeStack;
    uint64_t uiUnknown78;  // m_greyStack (24 bytes), layout unknown
    uint64_t uiUnknown80;
    uint64_t uiUnknown88;
    uint64_t uiUnknown90;  // m_remarkStack (24 bytes), layout unknown
    uint64_t uiUnknown98;
    uint64_t uiUnknownA0;
    uint64_t uiUnknownA8;  // m_weakStack (16 bytes), layout unknown
    uint64_t uiUnknownB0;
    int m_finalizing;
    HksObject m_safeTableValue;
    lua_State* m_startOfStateStackList;
    lua_State* m_endOfStateStackList;
    lua_State* m_currentState;

private:
    void yield(VisitData_Header* endOfVisitDataList);
};

// src: PC_PDB_2019 0x141a0a810
void GarbageCollector::yield(VisitData_Header* endOfVisitDataList)
{
    // Rotate the state stack list so the current state comes first.
    lua_State* current = m_currentState;
    if (current)
    {
        if (current != m_endOfStateStackList)
        {
            lua_State* start = m_startOfStateStackList;
            m_startOfStateStackList = current->m_nextStateStack;
            current->m_nextStateStack = 0;
            m_endOfStateStackList->m_nextStateStack = start;
            m_endOfStateStackList = m_currentState;
        }
        m_currentState = 0;
    }

    if (endOfVisitDataList)
    {
        // Reverse the visit list and count it.
        int count = 0;
        VisitData_Header* first = 0;
        VisitData_Header* node = endOfVisitDataList;
        do
        {
            VisitData_Header* prev = node->m_prev;
            node->m_prev = first;
            first = node;
            node = prev;
            ++count;
        } while (node);

        const int oldSize = m_resumeStack.size;
        const int oldCapacity = m_resumeStack.capacity;
        const int newSize = oldSize + count;
        m_resumeStack.size = newSize;
        if (newSize > oldCapacity)
        {
            const int newCapacity = newSize + 8;
            const size_t bytes = newCapacity * sizeof(ResumeEntry);
            void* data = m_memory->allocateNoHeader(bytes, ALLOC_RESUME_STACK);
            while (!data)
            {
                OutOfMemoryError(m_mainState, bytes);
                data = m_memory->allocateNoHeader(bytes, ALLOC_RESUME_STACK);
            }
            memcpy(data, m_resumeStack.data, oldSize * sizeof(ResumeEntry));
            m_mainState->m_global->memory.release(m_resumeStack.data, oldCapacity * sizeof(ResumeEntry), ALLOC_RESUME_STACK);
            m_resumeStack.data = static_cast<ResumeEntry*>(data);
            m_resumeStack.capacity = newCapacity;
        }

        ResumeEntry* entry = m_resumeStack.data + oldSize;
        VisitData_Header* visit = first;
        do
        {
            *entry++ = static_cast<ResumeVisitData*>(visit)->entry;
            visit = visit->m_prev;
        } while (visit);
    }

    longjmp(*m_jumpPoint, 1);
}
}
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_yield

// @f4 0x141a0a9d0
namespace ns_hkbInternal_hks_fillInShortSource {
extern "C" char string_1782[];
extern "C" char string_1783[];
extern "C" char string_1784[];
extern "C" char string_1785[];
extern "C" char string_595[];
extern "C" size_t (*imp_strcspn)(const char*, const char*);

extern "C" void hkbInternal_hkss_stringCopy(char* dest, uint64_t count, const char* src);
extern "C" int hkbInternal_hkss_stringPrint(char* dest, uint64_t count, const char* format, ...);

// src: PC_PDB_2019 0x141a0a9d0
void hkbInternal_hks_fillInShortSource(char* dest, uint64_t destSize, const char* sourcename)
{
    if (!sourcename)
    {
        hkbInternal_hkss_stringPrint(dest, destSize, string_1784, string_1782, string_1783);
        return;
    }

    if (sourcename[0] == '@')
    {
        uint64_t nameLength = strlen(sourcename);
        if (nameLength > destSize - 7)
        {
            hkbInternal_hkss_stringCopy(dest, 4, string_595);
            hkbInternal_hkss_stringCopy(dest + 3, destSize - 3, sourcename + 8 + (nameLength - destSize));
        }
        else
        {
            hkbInternal_hkss_stringCopy(dest, destSize, sourcename + 1);
        }
    }
    else if (sourcename[0] == '=')
    {
        uint64_t nameLength = strlen(sourcename);
        if (nameLength > destSize)
            nameLength = destSize;
        hkbInternal_hkss_stringCopy(dest, nameLength, sourcename + 1);
    }
    else
    {
        hkbInternal_hkss_stringCopy(dest, 10, string_1782);
        uint64_t split = imp_strcspn(sourcename, string_1785);
        if (split > destSize - 17)
        {
            split = destSize - 14;
            hkbInternal_hkss_stringCopy(dest + 9, split + 1, sourcename);
            hkbInternal_hkss_stringCopy(dest + 6 + split, 4, string_595);
        }
        else
        {
            uint64_t nameLength = strlen(sourcename);
            if (split < nameLength)
            {
                hkbInternal_hkss_stringCopy(dest + 9, split + 1, sourcename);
                hkbInternal_hkss_stringCopy(dest + 9 + split, 4, string_595);
                split += 3;
            }
            else
            {
                hkbInternal_hkss_stringCopy(dest + 9, split + 1, sourcename);
            }
        }
        hkbInternal_hkss_stringCopy(dest + 9 + split, 3, string_1783);
    }
}
}   // namespace ns_hkbInternal_hks_fillInShortSource

// @f4 0x141a0ac20
namespace ns_hkbInternal_hks_obj_isnumber {
namespace hkbInternal
{
    // Value slot of the Havok Script VM: type tag (low 4 bits) + payload.
    struct HksObject
    {
        unsigned int t;
        union
        {
            void* ptr;
            float number;
            int boolean;
        } v;
    };

    struct lua_State;

    namespace hks
    {
        enum
        {
            TNIL = 0,
            TBOOLEAN = 1,
            TLIGHTUSERDATA = 2,
            TNUMBER = 3,
            TSTRING = 4,
            TTABLE = 5
        };

        inline int typeOf(const HksObject* o) { return o->t & 0xf; }

        class HashTable
        {
        public:
            HksObject getValue(const HksObject* key) const;
            HksObject getNext(HksObject* key);
        };

        class StructInst
        {
        public:
            HksObject getValue(const HksObject* key) const;
            HksObject getNext(HksObject* key) const;
        };

        class InternString
        {
        public:
            enum
            {
                LENGTH_MASK_HI = 0x3fffffff
            };

            size_t getLength() const { return m_lengthbits & ((size_t(LENGTH_MASK_HI) << 32) | 0xffffffff); }

            InternString* m_next;
            size_t m_lengthbits;
            unsigned int m_hash;
            char m_data[1];
        };

        int stringToNumber(const char* str, size_t length, float& result);
    }

    // 0 on success: n = the object's value as a number (numbers, and strings that parse as one).
    inline int hks_tonumber(const HksObject* x, float& n)
    {
        const int type = hks::typeOf(x);
        if (type == hks::TNUMBER)
        {
            n = x->v.number;
            return 0;
        }
        if (type == hks::TSTRING)
        {
            const hks::InternString* str = static_cast<const hks::InternString*>(x->v.ptr);
            if (hks::stringToNumber(str->m_data, str->getLength(), n))
            {
                return 0;
            }
        }
        return 1;
    }

    // True for numbers and strings convertible to numbers.
    // src: PC_PDB_2019 0x141a0ac20
    int hks_obj_isnumber(lua_State* s, const HksObject* x)
    {
        float n;
        return hks_tonumber(x, n) == 0;
    }
}
}   // namespace ns_hkbInternal_hks_obj_isnumber

// @f4 0x141a0ac90
namespace ns_hkbInternal_hks_obj_newlstringhashed {
// src: PC_PDB_2019 0x141a0ac90
struct InternString;
struct HksGlobal { char pad[0x1a8]; char stringTable; };
struct lua_State { char pad[0x10]; HksGlobal* m_global; };
struct HksObject { int type; int pad; void* value; };
InternString* hkbInternal_hks_StringTable_internHashed(void* table, lua_State* s, const char* str, unsigned long long l, unsigned int hash);
HksObject hkbInternal_hks_obj_newlstringhashed(lua_State* s, const char* str, unsigned long long l, unsigned int hashcode)
{
  HksObject tmp;
  tmp.type = 4;
  tmp.value = hkbInternal_hks_StringTable_internHashed(&s->m_global->stringTable, s, str, l, hashcode);
  HksObject obj;
  obj = tmp;
  return obj;
}
}   // namespace ns_hkbInternal_hks_obj_newlstringhashed

// @f4 0x141a0ace0
namespace ns_hkbInternal_hks_obj_tonumber {
struct ValueNode {
    uint32_t flags;
    uint32_t unk04;
    float floatValue;
};

struct RefNode {
    uint64_t unk00;
    uint64_t refBits;
    uint32_t unk10;
    uint32_t unk14;
};

int hkbInternal_hks_stringToNumber(void* data, uint64_t bits, float* out);

float hkbInternal_hks_obj_tonumber(void* unused, ValueNode* node)
{
    uint32_t kind = node->flags & 0xf;

    if (kind == 3)
        return node->floatValue;

    if (kind == 4) {
        RefNode* ref = *(RefNode**)((char*)node + 8);
        float result;
        if (hkbInternal_hks_stringToNumber((char*)ref + 0x14, ref->refBits & 0x3fffffffffffffffULL, &result))
            return result;
    }

    return 0.0f;
}
}   // namespace ns_hkbInternal_hks_obj_tonumber

// @f4 0x141a0ad40
#pragma push_macro("hks_final")
#pragma push_macro("hks_mix")
#pragma push_macro("hks_rot")
namespace ns_hkbInternal_hks_obj_tolstring {
extern const char string_1731[];

namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString
        {
        public:
            uint8_t pad00[8];
            uint64_t m_lengthbits;
            uint32_t m_hash;
            char m_data[1];

            uint64_t getLength() const { return m_lengthbits & 0x3fffffffffffffffULL; }
            const char* getData() const { return m_data; }
        };

        unsigned int hashString(const char* str, uint64_t length);

        class StringTable
        {
        public:
            InternString* internHashed(lua_State* s, const char* str, uint64_t len, unsigned int hash);
            InternString* intern(lua_State* s, const char* str, uint64_t len);
        };

        class HksGlobal
        {
        public:
            uint8_t pad000[0x1a8];
            StringTable m_stringTable;
        };
    }

    union HksValue
    {
        float number;
        hks::InternString* str;
    };

    struct HksObject
    {
        unsigned int t;
        HksValue v;
    };

    struct lua_State
    {
        uint8_t pad00[0x10];
        hks::HksGlobal* m_global;
    };

    int hkss_stringPrint(char* buffer, uint64_t size, const char* format, ...);

#define hks_rot(x, k) (((x) << (k)) | ((x) >> (32 - (k))))

#define hks_mix(a, b, c) { a -= c; a ^= hks_rot(c, 4); c += b; b -= a; b ^= hks_rot(a, 6); a += c; c -= b; c ^= hks_rot(b, 8); b += a; a -= c; a ^= hks_rot(c, 16); c += b; b -= a; b ^= hks_rot(a, 19); a += c; c -= b; c ^= hks_rot(b, 4); b += a; }

#define hks_final(a, b, c) { c ^= b; c -= hks_rot(b, 14); a ^= c; a -= hks_rot(c, 11); b ^= a; b -= hks_rot(a, 25); c ^= b; c -= hks_rot(b, 16); a ^= c; a -= hks_rot(c, 4); b ^= a; b -= hks_rot(a, 14); c ^= b; c -= hks_rot(b, 24); }

    __forceinline unsigned int hks::hashString(const char* str, uint64_t length)
    {
        unsigned int a, b, c;
        a = b = c = 0x6b6f7265 + (unsigned int)length;
        uint64_t remaining = length < 31 ? length : 31;
        const unsigned int* k = (const unsigned int*)str;
        if (remaining > 12)
        {
            a += k[0];
            b += k[1];
            c += k[2];
            hks_mix(a, b, c);
            remaining -= 12;
            k += 3;
            if (remaining > 12)
            {
                a += k[0];
                b += k[1];
                c += k[2];
                hks_mix(a, b, c);
                remaining -= 12;
                k += 3;
            }
        }
        const unsigned char* k8 = (const unsigned char*)k;
        switch (remaining)
        {
        case 12: c += k[2]; b += k[1]; a += k[0]; break;
        case 11: c += ((unsigned int)k8[10]) << 8;
        case 10: c += ((unsigned int)k8[9]) << 16;
        case 9:  c += ((unsigned int)k8[8]) << 24;
        case 8:  b += k[1]; a += k[0]; break;
        case 7:  b += ((unsigned int)k8[6]) << 8;
        case 6:  b += ((unsigned int)k8[5]) << 16;
        case 5:  b += ((unsigned int)k8[4]) << 24;
        case 4:  a += k[0]; break;
        case 3:  a += ((unsigned int)k8[2]) << 8;
        case 2:  a += ((unsigned int)k8[1]) << 16;
        case 1:  a += ((unsigned int)k8[0]) << 24; break;
        case 0:  return c;
        }
        hks_final(a, b, c);
        return c;
    }

    __forceinline hks::InternString* hks::StringTable::intern(lua_State* s, const char* str, uint64_t len)
    {
        return internHashed(s, str, len, hashString(str, len));
    }

    // src: PC_PDB_2019 0x141a0ad40
    const char* hks_obj_tolstring(lua_State* s, HksObject* obj, uint64_t* len)
    {
        int type = obj->t & 0xf;
        switch (type)
        {
        case 3:
        {
            char buff[256];
            uint64_t l = hkss_stringPrint(buff, sizeof(buff), string_1731, (double)obj->v.number);
            hks::InternString* str = s->m_global->m_stringTable.intern(s, buff, l);
            if (len)
                *len = str->getLength();
            obj->v.str = str;
            obj->t = 4;
            return str->getData();
        }
        case 4:
        {
            hks::InternString* str = obj->v.str;
            if (len)
                *len = str->getLength();
            return str->getData();
        }
        default:
            if (len)
                *len = 0;
            return 0;
        }
    }
}
}   // namespace ns_hkbInternal_hks_obj_tolstring
#pragma pop_macro("hks_final")
#pragma pop_macro("hks_mix")
#pragma pop_macro("hks_rot")

// @f4 0x141a0c060
namespace ns_hkbInternal_hks_StructSlot_getUserFriendlyName {
struct Object
{
    uint8_t* data;
    uint32_t unk08;
    uint32_t kind;
};

const char* hkbInternal_hks_StructSlot_getUserFriendlyName(Object* obj)
{
    switch (obj->kind)
    {
    case 0:
        return (const char*)(obj->data + 0x14);
    case 1:
        return "meta";
    case 2:
        return "proxytable";
    case 3:
        return "__structure_internals__";
    default:
        return 0;
    }
}
}   // namespace ns_hkbInternal_hks_StructSlot_getUserFriendlyName

// @f4 0x141a0c0a0
namespace ns_hkbInternal_hks_StructSlot_ctor {
// src: PC_PDB_2019 0x141a0c0a0
namespace hkbInternal {
namespace hks {
struct InternString;
struct StructSlot {
  InternString* m_name;
  unsigned short m_protoIndex;
  unsigned char m_type;
  int m_specialSlot;
  unsigned char m_slotIndex;
  unsigned char m_slotPosIndex;
  StructSlot(InternString* name, unsigned short protoIndex, unsigned int type, unsigned int slotIndex);
};
StructSlot::StructSlot(InternString* name, unsigned short protoIndex, unsigned int type, unsigned int slotIndex)
{
  m_name = name;
  m_protoIndex = protoIndex;
  m_type = (unsigned char)type;
  m_slotIndex = (unsigned char)slotIndex;
  m_slotPosIndex = (unsigned char)((unsigned long long)slotIndex / 7 * 8 + 1 + (unsigned long long)slotIndex % 7);
}
}
}
}   // namespace ns_hkbInternal_hks_StructSlot_ctor

// @f4 0x141a0c100
namespace ns_hkbInternal_hks_StructProto_ctor {
namespace hkbInternal {struct lua_State;enum HksObjectType {TNIL=0};namespace hks {
class InternString;
extern "C" InternString hkbInternal_hks_StaticStringCache_s_strings_25_m_flags;
enum StructSlotType {SLOT_DEFAULT=3};
struct StructSlot {InternString* m_name;unsigned short m_protoIndex;unsigned char m_type;StructSlotType m_specialSlot;unsigned char m_slotIndex,m_slotPosIndex;
 StructSlot(){memset(this,0,sizeof(*this));m_slotPosIndex=0;m_name=&hkbInternal_hks_StaticStringCache_s_strings_25_m_flags;m_specialSlot=SLOT_DEFAULT;}
};
class StructProto {public:unsigned __int64 m_slotsSize;int m_hasMeta,m_hasBacking,m_isForward;unsigned short m_protoIndex;InternString* m_name;StructSlot m_slots[1];
 StructProto(lua_State*,InternString*);protected:void addMeta(lua_State*,HksObjectType,const StructProto*);void addBacking(lua_State*);
};
}}
extern "C" hkbInternal::hks::InternString hkbInternal_hks_StaticStringCache_s_strings_25_m_flags;
// src: PC_PDB_2019 0x141a0c100
hkbInternal::hks::StructProto::StructProto(lua_State* s,InternString* name):m_slotsSize(0),m_hasMeta(0),m_hasBacking(0),m_isForward(0),m_protoIndex(1023),m_name(name){
 ++m_slotsSize;addMeta(s,TNIL,0);addBacking(s);m_hasMeta=0;m_hasBacking=0;
}
}   // namespace ns_hkbInternal_hks_StructProto_ctor

// @f4 0x141a0c190
namespace ns_hkbInternal_hks_StructProto_canAddSlot {
struct Object;

struct Object
{
    void* __restrict m0; // +0x0
};


uint32_t hkbInternal_hks_StructProto_canAddSlot(Object* __restrict apArg1)
{
    auto t1 = apArg1->m0;
    return ((unsigned __int64)(((((((((t1))))))))) < 0xe0);
}
}   // namespace ns_hkbInternal_hks_StructProto_canAddSlot

// @f4 0x141a0c1b0
namespace ns_hkbInternal_hks_StructProto_checkNewSlotName {
uint64_t hkbInternal_hks_StructProto_checkNewSlotName(uint64_t *argument1,uint64_t argument2)
{
  uint64_t *value1;
  uint64_t value2;

  value2 = 0;
  if (*argument1 != 0) {
    value1 = argument1 + 4;
    do {
      if (*value1 == argument2) {
        return 0;
      }
      value2 = value2 + 1;
      value1 = value1 + 3;
    } while (value2 < *argument1);
  }
  return 1;
}
}   // namespace ns_hkbInternal_hks_StructProto_checkNewSlotName

// @f4 0x141a0c1e0
namespace ns_hkbInternal_hks_StructProto_addSlot_hkbInternal_hks_InternString {
void hkbInternal_hks_StructProto_addSlotImpl(void*, void*, int, int);

void hkbInternal_hks_StructProto_addSlot_hkbInternal_hks_InternString(void* apArg1, void* apArg2)
{
    hkbInternal_hks_StructProto_addSlotImpl(apArg1, apArg2, 0, 0xffff);
}
}   // namespace ns_hkbInternal_hks_StructProto_addSlot_hkbInternal_hks_InternString

// @f4 0x141a0c200
namespace ns_hkbInternal_hks_StructProto_addSlot_hkbInternal_hks_InternString_hkbInternal_HksObjectType {
void hkbInternal_hks_StructProto_addSlotImpl(void*, void*, void*, int);

void hkbInternal_hks_StructProto_addSlot_hkbInternal_hks_InternString_hkbInternal_HksObjectType(void* apArg1, void* apArg2, void* apArg3)
{
    hkbInternal_hks_StructProto_addSlotImpl(apArg1, apArg2, apArg3, 0xffff);
}
}   // namespace ns_hkbInternal_hks_StructProto_addSlot_hkbInternal_hks_InternString_hkbInternal_HksObjectType

// @f4 0x141a0c220
namespace ns_hkbInternal_hks_StructProto_addSlot_hkbInternal_hks_InternString_hkbInternal_hks_StructProto {
struct Object;

struct Object
{
    uint8_t pad0[0x14];
    unsigned short m14; // +0x14
};

void hkbInternal_hks_StructProto_addSlotImpl(void*, void*, int, int);

void hkbInternal_hks_StructProto_addSlot_hkbInternal_hks_InternString_hkbInternal_hks_StructProto(void* apArg1, void* apArg2, Object* apArg3)
{
    hkbInternal_hks_StructProto_addSlotImpl(apArg1, apArg2, 0xc, apArg3->m14);
}
}   // namespace ns_hkbInternal_hks_StructProto_addSlot_hkbInternal_hks_InternString_hkbInternal_hks_StructProto

// @f4 0x141a0c240
namespace ns_hkbInternal_hks_StructProto_enableBacking {
struct Object;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};


void hkbInternal_hks_StructProto_enableBacking(Object* apArg1)
{
    apArg1->mc = 1;
}
}   // namespace ns_hkbInternal_hks_StructProto_enableBacking

// @f4 0x141a0c250
namespace ns_hkbInternal_hks_StructProto_enableMeta_hkbInternal_hks_StructProto {
struct Object;
struct Object2;

struct Object
{
    bool pad0[0x8];
    int m8; // +0x8
    char padc[0x34];
    unsigned short m40; // +0x40
    unsigned char m42; // +0x42
    int hkbInternal_hks_StructProto_enableMeta(Object2* apArg2) throw();
};

struct Object2
{
    uint8_t pad0[20];
    unsigned short m14; // +0x14
};


int Object::hkbInternal_hks_StructProto_enableMeta(Object2* apArg2)
{
    this->m8 = 1;
    this->m42 = 0xc;
    auto t1 = apArg2->m14;
    this->m40 = apArg2->m14;
    return (((t1)));
}
}   // namespace ns_hkbInternal_hks_StructProto_enableMeta_hkbInternal_hks_StructProto

// @f4 0x141a0c270
namespace ns_hkbInternal_hks_StructProto_enableMeta_hkbInternal_HksObjectType {
// src: PC_PDB_2019 0x141a0c270
namespace hkbInternal
{
enum HksObjectType
{
    TYPE_NONE = 0,
    TYPE_STRUCT = 1
};

namespace hks
{

struct InternString;

struct StructSlot
{
    unsigned __int64 unk00;
    unsigned short f08;
    unsigned char f0a;
    unsigned char unk0b;
    void* unk10;
};

class StructProto
{
public:
    unsigned __int64 m_slotsSize;
    int m_hasMeta;
    int m_hasBacking;
    int m_isForward;
    unsigned short m_protoIndex;
    InternString* m_name;
    StructSlot m_slots[2];
    void enableMeta(HksObjectType eType);
};

}}

void hkbInternal::hks::StructProto::enableMeta(hkbInternal::HksObjectType eType)
{
    m_hasMeta = 1;
    m_slots[1].f0a = (unsigned char)eType;
    m_slots[1].f08 = 0;
}
}   // namespace ns_hkbInternal_hks_StructProto_enableMeta_hkbInternal_HksObjectType

// @f4 0x141a0c290
namespace ns_hkbInternal_hks_StructProto_isEqual {
namespace hkbInternal { namespace hks {

struct InternString { char dummy; };
struct StructSlot
{
    unsigned __int64 m_a;
    unsigned short m_b;
    unsigned char m_c;
    unsigned int m_d;
    unsigned char m_e;
    unsigned char m_f;
    char m_pad[6];
};

inline bool slotsEqual(const StructSlot& a, const StructSlot& b)
{
    return b.m_a == a.m_a && b.m_b == a.m_b && b.m_c == a.m_c &&
           b.m_d == a.m_d && b.m_e == a.m_e && b.m_f == a.m_f;
}

class StructProto
{
public:
    int isEqual(const StructProto* other) const;
    unsigned __int64 m_slotsSize;
    int m_hasMeta;
    int m_hasBacking;
    int m_isForward;
    unsigned short m_protoIndex;
    InternString* m_name;
    StructSlot m_slots[1];
};

// src: PC_PDB_2019 0x141a0c290
int StructProto::isEqual(const StructProto* other) const
{
    if (m_name != other->m_name)
        return 0;
    if (m_slotsSize != other->m_slotsSize)
        return 0;
    if (m_hasMeta != other->m_hasMeta)
        return 0;
    if (m_hasBacking != other->m_hasBacking)
        return 0;
    for (unsigned __int64 i = 0; i < m_slotsSize; ++i)
        if (!slotsEqual(other->m_slots[i], m_slots[i]))
            return 0;
    return 1;
}

}}
}   // namespace ns_hkbInternal_hks_StructProto_isEqual

// @f4 0x141a0c320
namespace ns_hkbInternal_hks_StructProto_isEqualForLoading {
extern const char *hkbInternal_hks_s_compilerTypeName[];

namespace hkbInternal {
struct lua_State;
const char *hksi_lua_pushfstring(lua_State *, const char *, ...);
namespace hks {
class InternString {
  public:
    void *m_next;
    size_t m_lengthbits;
    unsigned m_hash;
    char m_data[30];
};
class StructSlot {
  public:
    InternString *m_name;
    unsigned short m_protoIndex;
    unsigned char m_type;
    int m_specialSlot;
    unsigned char m_slotIndex, m_slotPosIndex;
    const char *getUserFriendlyName() const;
};
class StructProto {
  public:
    size_t m_slotsSize;
    int m_hasMeta, m_hasBacking, m_isForward;
    unsigned short m_protoIndex;
    InternString *m_name;
    StructSlot m_slots[1];
    static InternString *getLoadedSlotName(lua_State *, int, const StructSlot *);
    static int isEqualForLoading(lua_State *, int, const StructProto *, const StructProto *);
};
namespace StructUtil {
const StructProto *findProto(lua_State *, unsigned);
}
// src: PC_PDB_2019 0x141a0c320
int StructProto::isEqualForLoading(lua_State *s, int storagePlace, const StructProto *vmProto,
                                   const StructProto *loadedProto) {
    if (!vmProto)
        return 1;
    if (vmProto->m_slotsSize != loadedProto->m_slotsSize) {
        hksi_lua_pushfstring(s,
                             "Conflict when loading structure prototype '%s': %i slots in the "
                             "loaded version, but %i slots in the VM",
                             vmProto->m_name->m_data, loadedProto->m_slotsSize - 3,
                             vmProto->m_slotsSize - 3);
        return 0;
    }
    if (vmProto->m_hasMeta != loadedProto->m_hasMeta) {
        hksi_lua_pushfstring(s,
                             "Conflict when loading structure prototype '%s': meta slot exists in "
                             "the %s, but not in the %s",
                             vmProto->m_name->m_data, vmProto->m_hasMeta ? "VM" : "loaded version",
                             vmProto->m_hasMeta ? "loaded version" : "VM");
        return 0;
    }
    if (vmProto->m_hasBacking != loadedProto->m_hasBacking) {
        hksi_lua_pushfstring(s,
                             "Conflict when loading structure prototype '%s': proxytable option "
                             "defined in the %s, but not in the %s",
                             vmProto->m_name->m_data,
                             vmProto->m_hasBacking ? "VM" : "loaded version",
                             vmProto->m_hasBacking ? "loaded version" : "VM");
        return 0;
    }
    for (size_t i = 0; i < vmProto->m_slotsSize; ++i) {
        const StructSlot &vm = vmProto->m_slots[i], &loaded = loadedProto->m_slots[i];
        if (vm.m_name != loaded.m_name) {
            hksi_lua_pushfstring(s,
                                 "Conflict when loading structure prototype '%s': name or slot "
                                 "order conflict; VM slot is '%s', loaded slot is '%s'",
                                 vmProto->m_name->m_data, vm.getUserFriendlyName(),
                                 loaded.getUserFriendlyName());
            return 0;
        }
        if (vm.m_type != loaded.m_type) {
            const char *loadedType, *vmType;
            if (!loaded.m_type) {
                loadedType = vmType = hkbInternal_hks_s_compilerTypeName[0];
            } else {
                loadedType = loaded.m_type != 12
                                 ? hkbInternal_hks_s_compilerTypeName[loaded.m_type + 2]
                                 : getLoadedSlotName(s, storagePlace, &loaded)->m_data;
                vmType = hkbInternal_hks_s_compilerTypeName[0];
            }
            if (vm.m_type)
                vmType = vm.m_type != 12
                             ? hkbInternal_hks_s_compilerTypeName[vm.m_type + 2]
                             : StructUtil::findProto(s, vm.m_protoIndex)->m_name->m_data;
            hksi_lua_pushfstring(
                s,
                "Conflict when loading structure prototype '%s': slot '%s' defined with type '%s' "
                "in the VM, but with type '%s' in the loaded version",
                vmProto->m_name->m_data, vm.getUserFriendlyName(), vmType, loadedType);
            return 0;
        }
        if (vm.m_specialSlot != loaded.m_specialSlot) {
            hksi_lua_pushfstring(
                s,
                "Conflict when loading structure prototype '%s': slot '%s' differs in internal "
                "definition. Are you using a different Havok Script VM package?",
                vmProto->m_name->m_data, vm.getUserFriendlyName());
            return 0;
        }
        if (vm.m_slotPosIndex != loaded.m_slotPosIndex) {
            hksi_lua_pushfstring(
                s,
                "Conflict when loading structure prototype '%s': structure layout differs on slot "
                "'%s'. Are you using a different Havok Script VM package?",
                vmProto->m_name->m_data, vm.getUserFriendlyName());
            return 0;
        }
        if (vm.m_type == 12) {
            InternString *vmName = StructUtil::findProto(s, vm.m_protoIndex)->m_name;
            InternString *loadedName = getLoadedSlotName(s, storagePlace, &loaded);
            if (vmName != loadedName) {
                hksi_lua_pushfstring(s,
                                     "Conflict when loading structure prototype '%s': slot '%s' "
                                     "listed as containing structure '%s' in the VM, and structure "
                                     "'%s' in the loaded version.",
                                     vmProto->m_name->m_data, vm.getUserFriendlyName(),
                                     vmName->m_data, loadedName->m_data);
                return 0;
            }
        }
    }
    return 1;
}
}
}
}   // namespace ns_hkbInternal_hks_StructProto_isEqualForLoading

// @f4 0x141a0c660
namespace ns_hkbInternal_hks_StructProto_getLoadedSlotName {
namespace hkbInternal {

struct HksObject {
    int m_type;
    int m_padding;
    unsigned __int64 m_value;
};

struct lua_State;

namespace hks {

struct InternString {
    unsigned __int64 m_chunkHeader;
    unsigned __int64 m_lengthbits;
    unsigned int m_hash;
    char m_data[30];
};

struct StructSlot {
    InternString* m_name;
    unsigned short m_protoIndex;
    unsigned char m_type;
    int m_specialSlot;
    unsigned char m_slotIndex;
    unsigned char m_slotPosIndex;
};

}

struct HksGlobal {
    char m_padding[0x1c8];
    HksObject m_loadedSlotNames;
};

struct lua_State {
    char m_chunkHeader[0x10];
    HksGlobal* m_global;
    char m_callStack[0x30];
    HksObject* m_apistack;
    HksObject* m_apistackBase;
    char m_padding[0x18];
    HksObject m_globals;
    HksObject m_cEnv;
};

void hks_obj_rawget(lua_State* s, const HksObject* table, const HksObject* key, HksObject* result);

namespace hks {

struct StructProto {
    unsigned __int64 m_slotsSize;
    int m_hasMeta;
    int m_hasBacking;
    int m_isForward;
    unsigned short m_protoIndex;
    InternString* m_name;
    StructSlot m_slots[1];

    static InternString* getLoadedSlotName(lua_State* s, int storagePlace, const StructSlot* slot);
};

}
}

hkbInternal::hks::InternString* hkbInternal_hks_obj_topointer(hkbInternal::HksObject* object);

// src: PC_PDB_2019 0x141a0c660
hkbInternal::hks::InternString* hkbInternal::hks::StructProto::getLoadedSlotName(
    hkbInternal::lua_State* s, int storagePlace, const hkbInternal::hks::StructSlot* slot)
{
    HksObject* top = s->m_apistack;
    top->m_value = slot->m_protoIndex;
    top->m_type = 2;
    HksObject* newTop = top + 1;
    s->m_apistack = newTop;

    HksObject* table;
    if (storagePlace > -10000) {
        if (storagePlace > 0) {
            table = s->m_apistackBase - 1 + storagePlace;
        } else {
            table = &newTop[storagePlace];
        }
    } else if (storagePlace == -10000) {
        table = (HksObject*)((char*)s->m_global + 0x1c8);
    } else if (storagePlace == -10002) {
        table = &s->m_globals;
    } else if (storagePlace == -10001) {
        HksObject* objects = *(HksObject**)((char*)s->m_apistackBase - 8);
        unsigned __int64 value = *(unsigned __int64*)((char*)objects + 0x18);
        s->m_cEnv.m_type = 5;
        s->m_cEnv.m_value = value;
        table = &s->m_cEnv;
    } else {
        HksObject* objects = *(HksObject**)((char*)s->m_apistackBase - 8);
        table = (HksObject*)((char*)objects + ((size_t)(-10003 - storagePlace) + 3) * 16);
    }

    hks_obj_rawget(s, table, newTop - 1, newTop - 1);

    HksObject* stackTop = &s->m_apistack[-1];
    InternString* result = *(InternString**)((char*)(((uintptr_t)stackTop < (uintptr_t)s->m_apistackBase)
                                                         ? (void*)0
                                                         : hkbInternal_hks_obj_topointer(&s->m_apistack[-1])) + 0x18);
    s->m_apistack = stackTop;
    return result;
}
}   // namespace ns_hkbInternal_hks_StructProto_getLoadedSlotName

// @f4 0x141a0c770
namespace ns_hkbInternal_hks_StructProto_dumpPrototypes {
struct SearchState
{
    uint32_t status;
    uint32_t unk04;
    uint32_t value;
};

struct ResultState
{
    uint32_t status;
    uint32_t unk04;
    void* object;
};

struct SourceData
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t count;

    void hkbInternal_hks_HashTable_tableInsert(void* context, SearchState* search, ResultState* result);
    void hkbInternal_hks_HashTable_getNext(ResultState* result, SearchState* search);
};

struct Context
{
    void* hkbInternal_hks_HashTable_Create(uint32_t first, uint32_t count);
    void* hkbInternal_hks_StructUtil_findProto_hkbInternal_lua_State_u_int(uint16_t value);
    void hkbInternal_hks_StructProto_dumpPrototype(void* item, void* target, void* found);
};

struct Target
{
    void hkbInternal_hks_BytecodeWriter_dumpInt(uint32_t flags);
    void hkbInternal_hks_BytecodeWriter_dumpString(uint32_t flags);
};

void hkbInternal_hks_StructProto_dumpPrototypes(Context* context, SourceData* source, Target* target, uint32_t enabled)
{
    target->hkbInternal_hks_BytecodeWriter_dumpInt(1);

    if (enabled != 0)
    {
        void* item = context->hkbInternal_hks_HashTable_Create(0, source->count + 1);

        SearchState search;
        ResultState result;
        search.value = 1;
        result.object = item;
        search.status = 1;
        result.status = 5;

        source->hkbInternal_hks_HashTable_tableInsert(context, &search, &result);

        search.status = 0;
        source->hkbInternal_hks_HashTable_getNext(&result, &search);

        while ((result.status & 0xf) != 0)
        {
            if ((search.status & 0xf) == 2)
            {
                void* found = context->hkbInternal_hks_StructUtil_findProto_hkbInternal_lua_State_u_int(search.value);
                context->hkbInternal_hks_StructProto_dumpPrototype(item, target, found);
            }
            source->hkbInternal_hks_HashTable_getNext(&result, &search);
        }
    }

    target->hkbInternal_hks_BytecodeWriter_dumpString(0);
}
}   // namespace ns_hkbInternal_hks_StructProto_dumpPrototypes

// @f4 0x141a0d8b0
namespace ns_hkbInternal_hks_StructProto_dumpPrototype {
// src: PC_PDB_2019 0x141a0d8b0 hkbInternal::hks::StructProto::dumpPrototype
namespace hkbInternal {
struct HksObject { unsigned int t; union { unsigned long long v; int b; }; };
struct lua_State;
namespace hks {
struct InternString;
struct StructSlot {                                                            // src: reasoned
  InternString* m_name; unsigned short m_structId; unsigned char m_type; char pad0b;
  int m_flags; char pad10; unsigned char m_position; char pad12[6];
};
struct StructProto {                                                           // src: reasoned
  unsigned long long m_numSlots; int m_8; int m_c; char pad10[4]; unsigned short m_typeId; char pad16[2];
  InternString* m_name; StructSlot m_slots[1];
};
struct HashTable;
struct BytecodeWriter;
HksObject* hkbInternal_hks_HashTable_getValue(const HashTable* t, HksObject* ret, const HksObject* key);            // HashTable::getValue
void hkbInternal_hks_HashTable_tableInsert(HashTable* t, lua_State* s, const HksObject* key, const HksObject* value);   // HashTable::tableInsert
void hkbInternal_hks_BytecodeWriter_dumpString(BytecodeWriter* w, InternString* str);                                     // BytecodeWriter::dumpString
void hkbInternal_hks_BytecodeWriter_dumpSize(BytecodeWriter* w, unsigned long long n);                                  // BytecodeWriter::dumpSize
void hkbInternal_hks_BytecodeWriter_dumpInt(BytecodeWriter* w, int n);                                                 // BytecodeWriter::dumpInt
const StructProto* hkbInternal_hks_StructUtil_findProto_hkbInternal_lua_State_u_int(lua_State* s, unsigned short id);                            // StructUtil::findProto
void hkbInternal_hks_StructProto_dumpPrototype(lua_State* s, HashTable* dumped, BytecodeWriter* w, const StructProto* p)
{
  HksObject key;
  key.t = 2;
  key.v = p->m_typeId;
  HksObject found;
  hkbInternal_hks_HashTable_getValue(dumped, &found, &key);
  if ((found.t & 0xf) == 0) {
    found.t = 2;
    found.v = p->m_typeId;
    key.b = 1;
    key.t = 1;
    hkbInternal_hks_HashTable_tableInsert(dumped, s, &found, &key);
    hkbInternal_hks_BytecodeWriter_dumpString(w, p->m_name);
    hkbInternal_hks_BytecodeWriter_dumpSize(w, p->m_typeId);
    hkbInternal_hks_BytecodeWriter_dumpInt(w, p->m_8);
    hkbInternal_hks_BytecodeWriter_dumpInt(w, p->m_c);
    hkbInternal_hks_BytecodeWriter_dumpSize(w, p->m_numSlots);
    for (unsigned long long i = 0; i < p->m_numSlots; i++) {
      const StructSlot& slot = p->m_slots[i];
      hkbInternal_hks_BytecodeWriter_dumpString(w, slot.m_name);
      hkbInternal_hks_BytecodeWriter_dumpSize(w, slot.m_structId);
      hkbInternal_hks_BytecodeWriter_dumpInt(w, slot.m_type);
      hkbInternal_hks_BytecodeWriter_dumpInt(w, slot.m_flags);
      hkbInternal_hks_BytecodeWriter_dumpSize(w, slot.m_position);
    }
    for (unsigned long long i = 0; i < p->m_numSlots; i++) {
      const StructSlot& slot = p->m_slots[i];
      if (slot.m_type == 0xc)
        hkbInternal_hks_StructProto_dumpPrototype(s, dumped, w, hkbInternal_hks_StructUtil_findProto_hkbInternal_lua_State_u_int(s, slot.m_structId));
    }
  }
}
}
}
}   // namespace ns_hkbInternal_hks_StructProto_dumpPrototype

// @f4 0x141a0da20
namespace ns_hkbInternal_hks_StructProto_addSlotImpl {
namespace hkbInternal {

enum HksObjectType { HKS_TYPE_NIL };

namespace hks {

class InternString;

class StructSlot
{
protected:
    friend class StructProto;
    StructSlot(InternString* name, unsigned short protoIndex, HksObjectType type, unsigned int index) throw();

public:
    char data[24];
};

class StructProto
{
public:
    unsigned char addSlotImpl(InternString* name, HksObjectType type, unsigned short protoIndex);

    unsigned __int64 m_slotsSize;       // 0x00
    int m_hasMeta;                      // 0x08
    int m_hasBacking;                   // 0x0c
    int m_isForward;                    // 0x10
    unsigned short m_protoIndex;        // 0x14
    InternString* m_name;               // 0x18
    StructSlot m_slots[1];              // 0x20
};

// src: PC_PDB_2019 0x141a0da20
unsigned char StructProto::addSlotImpl(InternString* name, HksObjectType type, unsigned short protoIndex)
{
    new (&m_slots[m_slotsSize]) StructSlot(name, protoIndex, type, (unsigned char)m_slotsSize);
    unsigned char index = (unsigned char)m_slotsSize;
    m_slotsSize++;
    return index;
}

}}
}   // namespace ns_hkbInternal_hks_StructProto_addSlotImpl

// @f4 0x141a0da70
namespace ns_hkbInternal_hks_StructProto_addMeta {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal {

struct lua_State;

enum HksObjectType
{
};

namespace hks {

class InternString;

class StructProto
{
public:
    void addMeta(lua_State* state, HksObjectType type, const StructProto* source);

protected:
    unsigned char addSlotImpl(InternString* name, HksObjectType type, uint16_t size);

    struct Slot
    {
        uint32_t unknown000;
        uint8_t unknown004[0x14];
    };

    uint8_t unknown000[0x08];
    uint32_t unknown008;
    uint8_t unknown00c[0x08];
    uint16_t size;
    uint8_t unknown016[0x16];
    Slot slots[1];
};

}

}

extern hkbInternal::hks::InternString hkbInternal_hks_StaticStringCache_s_strings_23_m_flags;

void hkbInternal::hks::StructProto::addMeta(hkbInternal::lua_State* state, hkbInternal::HksObjectType type, const hkbInternal::hks::StructProto* source)
{
    uint16_t slotSize = 0;
    if (source != NULL)
        slotSize = source->size;
    uint32_t slot = addSlotImpl(&hkbInternal_hks_StaticStringCache_s_strings_23_m_flags, type, slotSize);
    slots[slot].unknown000 = 1;
    unknown008 = 1;
}
}   // namespace ns_hkbInternal_hks_StructProto_addMeta

// @f4 0x141a0dac0
namespace ns_hkbInternal_hks_StructProto_addBacking {
extern uint8_t hkbInternal_hks_StaticStringCache_s_strings_24_m_flags;

struct Object {
    uint8_t unk00[0x0c];
    uint32_t state;
    uint8_t unk10[0x1c];
    uint32_t entries[1];
};

uint8_t hkbInternal_hks_StructProto_addSlotImpl(Object* self, const void* table, int a3, int a4);

void hkbInternal_hks_StructProto_addBacking(Object* self)
{
    uint8_t index = hkbInternal_hks_StructProto_addSlotImpl(self, &hkbInternal_hks_StaticStringCache_s_strings_24_m_flags, 5, 0xffff);
    self->entries[index * 6] = 2;
    self->state = 1;
}
}   // namespace ns_hkbInternal_hks_StructProto_addBacking

// @f4 0x141a0db10
namespace ns_hkbInternal_hks_StructInst_setMetaSlot {
extern "C" {
extern uint8_t string_1810;
extern uint8_t string_1811;
}

struct NameHolder {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint8_t name;
};

struct Node {
    uint64_t unk00;
    uint16_t id;
    uint8_t kind;
};

struct Context {
    uint64_t unk00;
    uint32_t count;
    uint32_t unk0c;
    uint64_t unk10;
    NameHolder* nameHolder;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    Node node;
};

struct Extra {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint16_t code;
};

struct SourceObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Extra* extra;
};

struct Argument {
    uint32_t type;
    uint32_t unk04;
    SourceObject* object;
};

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Context* context;
    void* result;
};

extern "C" {
void hkbInternal_hksi_luaL_error(void* arg2, void* data, void* name);
void hkbInternal_hks_StructUtil_throwTypeError_hkbScriptInternal_2(void* arg2, Node* node, Argument* arg3, void* data, void* name);
}

void hkbInternal_hks_StructInst_setMetaSlot(Owner* owner, void* arg2, Argument* arg3)
{
    if (owner->context->count == 0)
        hkbInternal_hksi_luaL_error(arg2, &string_1810, &owner->context->nameHolder->name);

    Node* node = &owner->context->node;
    uint32_t selector = arg3->type & 0xf;

    if (selector != 0) {
        uint8_t kind = node->kind;
        if (kind != 0) {
            if (selector != kind || (kind == 0xc && arg3->object->extra->code != node->id))
                hkbInternal_hks_StructUtil_throwTypeError_hkbScriptInternal_2(arg2, node, arg3, &string_1811, &owner->context->nameHolder->name);
        }
    }

    if ((arg3->type & 0xf) == 0) {
        owner->result = 0;
    } else {
        owner->result = ((arg3->type & 0xf) == 0xc)
            ? (void*)((uintptr_t)arg3->object | 1)
            : arg3->object;
    }
}
}   // namespace ns_hkbInternal_hks_StructInst_setMetaSlot

// @f4 0x141a0dbf0
namespace ns_hkbInternal_hks_StructInst_getNext {
namespace hkbInternal {

union HksValue {
    void*    ptr;
    unsigned long long bits;
};

struct HksObject {
    unsigned int t;
    HksValue     v;
};

namespace hks {

struct ProtoEntry {
    void*         name;
    unsigned int  reserved;
    unsigned int  hidden;
    unsigned char ordinal;
    unsigned char slot;
    unsigned char pad[6];
};

struct StructProto {
    unsigned long long count;
    unsigned long long reserved[3];
    ProtoEntry         entries[1];
};

struct HashTable {
    HksObject getNext(HksObject* key);
};

struct ChunkHeader {
    void* link;
    void* owner;
};

struct StructInst : ChunkHeader {
    HksValue     m_slotStorage[1];
    StructProto* m_proto;
    HksValue     m_slotExtra;
    HashTable*   m_hash;

    unsigned char slotType(unsigned int slot) const
    {
        const unsigned char* types = (const unsigned char*)m_slotStorage + (slot & 7);
        return types[(slot & ~7ull) * 8];
    }

    HksObject getNext(HksObject* key) const;
};

} // namespace hks
} // namespace hkbInternal

extern hkbInternal::HksObject hkbInternal_hks_NilValue;

namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 0x141a0dbf0
HksObject StructInst::getNext(HksObject* key) const
{
    const StructProto* proto = m_proto;
    unsigned long long index;
    unsigned int type = key->t & 0xf;

    if (type == 0) {
        index = 0;
    } else {
        if (type != 4)
            goto tryHash;
        const ProtoEntry* found = 0;
        for (unsigned long long i = 0; i < proto->count; ++i) {
            if (proto->entries[i].name == key->v.ptr) {
                found = &proto->entries[i];
                break;
            }
        }
        if (!found)
            goto tryHash;
        index = (unsigned int)(found->ordinal + 1);
    }

    for (; index < proto->count; ++index) {
        const ProtoEntry& e = proto->entries[(unsigned char)index];
        if (e.hidden == 0) {
            if (slotType(e.slot) != 0) {
                HksObject result;
                void* name = e.name;
                key->t = 4;
                key->v.ptr = name;
                result.t = slotType(e.slot) & 0xf;
                result.v.bits = m_slotStorage[e.slot].bits;
                return result;
            }
        }
    }
    key->t = 0;

tryHash:
    if (m_hash)
        return m_hash->getNext(key);
    return hkbInternal_hks_NilValue;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_StructInst_getNext

// @f4 0x141a0dd60
namespace ns_hkbInternal_hks_StructInst_struct_next_implementation {
// src: PC_PDB_2019 0x141a0dd60
// hkbInternal::hks::StructInst::struct_next_implementation

namespace hkbInternal {

union HksValue
{
    unsigned long long m_i;
    double             m_n;
    void*              m_p;
};

struct HksObject
{
    unsigned int t;
    HksValue     v;
};

namespace hks {

// One element of a struct definition. Each element is 0x38 bytes with the
// assigned-object value at +0x00, its status at +0x2c and the slot index at
// +0x31.
struct SlotView
{
    unsigned long long m_object;
    unsigned int       m_unk08;
    int                m_status;
    unsigned char      m_unk10;
    unsigned char      m_typeByte;
    unsigned char      m_pad12[6];
};

// The struct definition: slot count first, then the slot array.
struct ProtoView
{
    unsigned long long m_count;
    unsigned char      m_pad08[0x18];
    SlotView           m_slots[1];
};

struct HashTable
{
    void hksNext(HksObject& it, HksObject& key, HksObject& val) const;
};

class StructInst
{
public:
    unsigned char m_pad00[0x10];
    HksValue      m_slotStorage[1];
    void*         m_pDef;
    void*         m_pad20;
    HashTable*    m_pHash;
    void struct_next_implementation(HksObject& it, HksObject& key, HksObject& val) const;
};

// Walks the definition's slots for the next assigned member and reports it in
// `key`/`val`; once the slots are exhausted, iteration continues into the
// hash part of the table, or ends.
void StructInst::struct_next_implementation(HksObject& it, HksObject& key, HksObject& val) const
{
    const ProtoView* def = (const ProtoView*)m_pDef;
    unsigned long long index;

    if ((it.t & 0xf) == 0)
        index = 0x40000000;
    else
    {
        index = it.v.m_i;
        if (index - 0x40000000 > 0x3fffffff)
            goto hashPart;
    }

    {
        const unsigned long long n = def->m_count;
        index = (index & 0xbfffffff) + 1;

        for (; index < n; ++index)
        {
            const SlotView& e = def->m_slots[(unsigned int)index];
            if (e.m_status != 0)
                continue;

            // A slot counts as assigned when its storage byte is set; the byte
            // is addressed as (index & 7) plus its group of eight.
            const unsigned int slot = e.m_typeByte;
            if (*((const unsigned char*)this + 0x10 + (slot & 7) + (slot & ~7ULL) * 8) == 0)
                continue;

            it.t = 2;
            it.v.m_i = index | 0x40000000;
            key.v.m_i = e.m_object;
            key.t = 4;

            HksObject o;
            o.t = *((const unsigned char*)this + 0x10 + (e.m_typeByte & 7) + (e.m_typeByte & ~7ULL) * 8) & 0xf;
            o.v.m_i = *(const unsigned long long*)((const char*)this + e.m_typeByte * 8 + 0x10);
            val = o;
            return;
        }
    }

    it.v.m_i = 0;
    it.t = 2;

hashPart:
    if (m_pHash)
        m_pHash->hksNext(it, key, val);
    else
        it.t = 0;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_StructInst_struct_next_implementation

// @f4 0x141a0dea0
namespace ns_hkbInternal_hks_StructUtil_findProto_hkbInternal_lua_State_hkbInternal_hks_InternString {
struct Variant
{
    uint32_t type;
    uint32_t unk04;
    void* payload;
};

struct Holder
{
    uint8_t unk00[0x10];
    void* inner;
};

struct Inner
{
    uint8_t unk00[0x1e8];
    void* target;
};

void hkbInternal_hks_HashTable_getByString(void* target, Variant* out, Variant* in);

void* hkbInternal_hks_StructUtil_findProto_hkbInternal_lua_State_hkbInternal_hks_InternString(Holder* holder, void* payload)
{
    Inner* inner = (Inner*)holder->inner;

    Variant input;
    input.type = 4;
    input.payload = payload;

    Variant output;
    output = input;

    hkbInternal_hks_HashTable_getByString(inner->target, &input, &output);

    if ((input.type & 0xf) == 7)
        return (uint8_t*)input.payload + 0x20;
    return 0;
}
}   // namespace ns_hkbInternal_hks_StructUtil_findProto_hkbInternal_lua_State_hkbInternal_hks_InternString

// @f4 0x141a0df00
namespace ns_hkbInternal_hks_StructUtil_findProto_hkbInternal_lua_State_u_int {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal {
namespace hks {

class StructProto;

struct ProtoTable {
    uint8_t unknown000[0x1d8];
    StructProto const** prototypes;
};

}

struct lua_State {
    uint8_t unknown000[0x10];
    hks::ProtoTable* unknown010;
};

namespace hks {

StructProto const* hkbInternal_hks_StructUtil_findProto_hkbInternal_lua_State_u_int(lua_State* state, unsigned int index)
{
    return state->unknown010->prototypes[index - 1];
}

}
}
}   // namespace ns_hkbInternal_hks_StructUtil_findProto_hkbInternal_lua_State_u_int

// @f4 0x141a0df20
namespace ns_hkbInternal_hks_StructUtil_findProtoSafe {
struct EntryArray
{
    char pad00[0x1d8];
    void** entries;
    uint16_t count;
};

struct Owner
{
    char pad00[0x10];
    EntryArray* array;
};

void* hkbInternal_hks_StructUtil_findProtoSafe(Owner* owner, uint32_t index)
{
    if (index != 0)
    {
        EntryArray* array = owner->array;
        if (index <= array->count)
            return array->entries[index - 1];
    }
    return 0;
}
}   // namespace ns_hkbInternal_hks_StructUtil_findProtoSafe

// @f4 0x141a0df50
namespace ns_hkbInternal_hks_StructUtil_newStructProto {
// src: PC_PDB_2019 0x141a0df50 hkbInternal::hks::StructUtil::newStructProto
extern char string_1813[];
namespace hkbInternal {
struct HksObject { unsigned int t; unsigned long long v; };
namespace hks {
struct StructSlot { char pad0[8]; unsigned short m_structId; char pad0a[14]; };                 // src: reasoned
struct StructProto { unsigned long long m_numSlots; char pad8[0xc]; unsigned short m_typeId; char pad16[2]; unsigned long long m_name; StructSlot m_slots[1]; }; // src: reasoned
struct MemoryManager { char pad[1]; };
struct GlobalState {                                                                              // src: reasoned
  char pad0[0x1d8]; StructProto** m_structs; unsigned short m_numStructs; unsigned short m_structCapacity;
  char pad1e4[4]; unsigned long long m_structTable;
};
struct CallStack { char pad[1]; };
}
struct lua_State {
  char pad0[0x10]; hks::GlobalState* m_global; hks::CallStack m_callStack; char pad19[0x2f];
  HksObject* m_top; HksObject* m_base; HksObject* m_stackLast;
};
int hkbInternal_hksi_luaL_error(lua_State* s, const char* fmt, ...);                                  // hksi_luaL_error
void* hksi_lua_newuserdata(lua_State* s, unsigned long long size);                              // hksi_lua_newuserdata
void hks_obj_settable(lua_State* s, const HksObject* t, const HksObject* k, const HksObject* v); // hks_obj_settable
namespace hks {
void hkbInternal_hks_CallStack_growApiStack(CallStack* cs, lua_State* s, int n);                                  // CallStack::growApiStack
void* getMemoryNoHeader(lua_State* s, unsigned long long size, int type);                   // getMemoryNoHeader
void hkbInternal_hks_MemoryManager_release(GlobalState* mm, void* p, unsigned long long size, int type);        // MemoryManager::release
static inline void pushObject(lua_State* s, unsigned int t, unsigned long long v)
{
  HksObject o;
  o.v = v;
  o.t = t;
  HksObject* top = s->m_top;
  *top = o;
  s->m_top = top + 1;
}
StructProto* hkbInternal_hks_StructUtil_newStructProto(lua_State* s, const StructProto* src)
{
  unsigned short id = s->m_global->m_numStructs + 1;
  if (id >= 0x400)
    hkbInternal_hksi_luaL_error(s, string_1813);
  if (s->m_top + 3 > s->m_stackLast)
    hkbInternal_hks_CallStack_growApiStack(&s->m_callStack, s, 3);
  pushObject(s, 5, s->m_global->m_structTable);
  pushObject(s, 4, src->m_name);
  unsigned long long size = (src->m_numSlots - 1) * sizeof(StructSlot) + sizeof(StructProto);
  StructProto* p = (StructProto*)hksi_lua_newuserdata(s, size);
  memcpy(p, src, size);
  hks_obj_settable(s, s->m_top - 3, s->m_top - 2, s->m_top - 1);
  HksObject** ptop = &s->m_top;
  *ptop -= 3;
  GlobalState* g = s->m_global;
  if (g->m_structCapacity == g->m_numStructs) {
    StructProto** arr = (StructProto**)getMemoryNoHeader(s, sizeof(StructProto*) * (g->m_structCapacity * 2), 0x13);
    memcpy(arr, s->m_global->m_structs, s->m_global->m_structCapacity * sizeof(StructProto*));
    hkbInternal_hks_MemoryManager_release(s->m_global, s->m_global->m_structs, s->m_global->m_structCapacity * sizeof(StructProto*), 0x13);
    s->m_global->m_structCapacity = s->m_global->m_structCapacity * 2;
    s->m_global->m_structs = arr;
  }
  p->m_typeId = id;
  s->m_global->m_structs[s->m_global->m_numStructs] = p;
  s->m_global->m_numStructs++;
  for (unsigned char i = 0; i < p->m_numSlots; ++i)
    if (p->m_slots[i].m_structId == 0x3ff)
      p->m_slots[i].m_structId = id;
  return p;
}
}
}
}   // namespace ns_hkbInternal_hks_StructUtil_newStructProto

// @f4 0x141a0e150
namespace ns_hkbInternal_hks_StructUtil_canAddAnotherProto {
// src: PC_PDB_2019 0x141a0e150

namespace hkbInternal
{
namespace hks
{
struct ChunkHeader
{
    unsigned __int64 m_header[2];
};

struct HksGlobal
{
    // The script-global layout is engine-internal and not part of the shared include set; only
    // the prototype counter that StructUtil bounds-checks is modelled.
    unsigned __int64 m_internals[0x3c];
    unsigned short m_numProtos;
};
}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
};

namespace hks
{
namespace StructUtil
{
int canAddAnotherProto(lua_State* s)
{
    unsigned short numProtos = s->m_global->m_numProtos;
    ++numProtos;
    return numProtos < 0x400;
}
}
}
}
}   // namespace ns_hkbInternal_hks_StructUtil_canAddAnotherProto

// @f4 0x141a0e180
namespace ns_hkbInternal_hks_StructUtil_newInstance_hkbScriptInternal {
struct SubObject
{
    uint8_t unk00[0x58];
    uint64_t unk58;
};

struct Context
{
    uint8_t unk00[0x10];
    SubObject* sub;
};

struct Element
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02[0x16];
};

struct Param
{
    uint64_t index;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x08];
    Element elements[1];
};

struct Result
{
    uint8_t unk00[0x10];
    void* unk10;
    Param* unk18;
    uint8_t unk20[0x08];
    void* unk28;
};

extern "C" {
extern uint8_t string_1814;

void* hkbInternal_hks_StructUtil_newInstance_hkbInternal_lua_State_hkbInternal_hks_StructProto(Context* context, Param* param, uint32_t arg3, uint32_t arg4);
void hkbInternal_hksi_luaL_error(Context* context, void* message);
void* hkbInternal_hks_HashTable_Create(Context* context, uint32_t arg3, uint32_t arg4);
void hkbInternal_hks_GarbageCollector_saveValue(void* slot, void* value);
Result* hkbInternal_hks_getMemory(Context* context, uint64_t size, uint32_t flags);
void hkbInternal_hks_GarbageCollector_clearValue(void* slot);
}

void* hkbInternal_hks_StructUtil_newInstance_hkbScriptInternal(Context* context, Param* param, uint32_t arg3, uint32_t arg4)
{
    if (arg3 == 0 && arg4 == 0)
        return hkbInternal_hks_StructUtil_newInstance_hkbInternal_lua_State_hkbInternal_hks_StructProto(context, param, arg3, arg4);

    if (param->unk0c == 0)
        hkbInternal_hksi_luaL_error(context, &string_1814);

    void* value = hkbInternal_hks_HashTable_Create(context, arg3, arg4);
    hkbInternal_hks_GarbageCollector_saveValue(&context->sub->unk58, value);

    uint64_t index = param->index;
    uint32_t code = param->elements[index].unk01;
    uint64_t size = (uint64_t)code * 8 + 0x18;
    Result* result = hkbInternal_hks_getMemory(context, size, 20);
    if (result != 0)
    {
        result->unk10 = 0;
        result->unk18 = param;
    }
    else
    {
        result = 0;
    }
    memset(&result->unk20, 0, size - 0x20);
    result->unk28 = value;
    hkbInternal_hks_GarbageCollector_clearValue(&context->sub->unk58);
    return result;
}
}   // namespace ns_hkbInternal_hks_StructUtil_newInstance_hkbScriptInternal

// @f4 0x141a0e270
namespace ns_hkbInternal_hks_StructUtil_newInstance_hkbInternal_lua_State_hkbInternal_hks_StructProto {
struct Source {
    uint64_t count;
    uint8_t unk08[0x11];
    uint8_t field19;
};

struct Result {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Source* source;
};

void* hkbInternal_hks_getMemory(void* allocator, uint64_t size, uint32_t align);

Result* hkbInternal_hks_StructUtil_newInstance_hkbInternal_lua_State_hkbInternal_hks_StructProto(void* allocator, Source* source)
{
    uint64_t index = source->count;
    uint64_t extra = index * 3;
    uint8_t field = *(uint8_t*)((uint8_t*)source + extra * 8 + 0x19);
    uint64_t size = (uint64_t)field * 8 + 0x18;

    Result* result = (Result*)hkbInternal_hks_getMemory(allocator, size, 0x14);
    if (result)
    {
        result->unk10 = 0;
        result->source = source;
    }
    else
    {
        result = 0;
    }

    memset((uint8_t*)result + 0x20, 0, size - 0x20);
    return result;
}
}   // namespace ns_hkbInternal_hks_StructUtil_newInstance_hkbInternal_lua_State_hkbInternal_hks_StructProto

// @f4 0x141a0e2f0
namespace ns_hkbInternal_hks_StructUtil_resolveType {
extern const char* const hkbInternal_hks_s_compilerTypeName[15];

namespace hkbInternal
{
enum HksObjectType : int;

namespace hks
{
class InternString {
public:
    const char* Data() const {
        // The string characters follow the chunk header, length, and hash.
        return reinterpret_cast<const char*>(this) + 0x14;
    }
};

namespace StructUtil
{
// src: PC_PDB_2019 0x141a0e2f0
HksObjectType resolveType(InternString* name)
{
    size_t index = 0;
    const char* text = name->Data();
    for (; index < _countof(hkbInternal_hks_s_compilerTypeName); ++index) {
        if (strcmp(hkbInternal_hks_s_compilerTypeName[index], text) == 0)
            return static_cast<HksObjectType>(index - 2);
    }
    return static_cast<HksObjectType>(-1);
}
}
}
}
}   // namespace ns_hkbInternal_hks_StructUtil_resolveType

// @f4 0x141a0e340
namespace ns_hkbInternal_hks_StructUtil_throwTypeError_hkbScriptInternal_2 {
namespace hkbInternal {

struct lua_State;
enum HksObjectType { HKS_TYPE_STRUCT = 12 };

struct HksObject
{
    unsigned int t;
    union { void* p; unsigned char* b; } v;
};

namespace hks {

class StructProto;

void hkbInternal_hks_StructUtil_throwTypeError_hkbScriptInternal(lua_State* s, HksObjectType expectedType, const StructProto* expectedProto, HksObjectType actualType, const StructProto* actualProto, const char* fmt, va_list args);

namespace StructUtil {

// src: PC_PDB_2019 0x141a0e340
void throwTypeError(lua_State* s, HksObjectType expectedType, const StructProto* expectedProto, const HksObject* actual, const char* fmt, ...);

}

}}

using namespace hkbInternal;
using namespace hkbInternal::hks;

void StructUtil::throwTypeError(lua_State* s, HksObjectType expectedType, const StructProto* expectedProto, const HksObject* actual, const char* fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    HksObjectType actualType = (HksObjectType)(actual->t & 0xf);
    const StructProto* actualProto;
    if (actualType == HKS_TYPE_STRUCT)
        actualProto = *(const StructProto**)(*(unsigned char**)&actual->v + 0x18);
    else
        actualProto = 0;
    hkbInternal_hks_StructUtil_throwTypeError_hkbScriptInternal(s, expectedType, expectedProto, actualType, actualProto, fmt, args);
}
}   // namespace ns_hkbInternal_hks_StructUtil_throwTypeError_hkbScriptInternal_2

// @f4 0x141a0e390
namespace ns_hkbInternal_hks_StructUtil_throwTypeError_hkbScriptInternal_3 {
extern "C" __int64 hkbInternal_hks_StructUtil_findProto_hkbInternal_lua_State_u_int(__int64, uint32_t);
extern "C" int hkbInternal_hks_StructUtil_throwTypeError_hkbScriptInternal(__int64, int, __int64, int, __int64, __int64, __int64);

__forceinline void Help_1(__int64 slot, __int64& proto1, __int64 state)
{
    uint32_t arg = *(uint16_t*)((char*)slot + 8);
    proto1 = hkbInternal_hks_StructUtil_findProto_hkbInternal_lua_State_u_int(state, arg);
}

static inline void Help_2(uint8_t& valueType, __int64& slot, __int64& proto1, __int64& state, uint32_t& slotType, __int64& proto2, __int64& fmt, va_list& args)
{
    if ((valueType & valueType) == 12)
    {
        Help_1(slot, proto1, state);
    }
    hkbInternal_hks_StructUtil_throwTypeError_hkbScriptInternal(state, valueType, proto1, (int)slotType, proto2, fmt, (__int64)args);
}

static __forceinline void Help_3(va_list& args)
{
    va_end(args);
}

void hkbInternal_hks_StructUtil_throwTypeError_hkbScriptInternal_2(__int64 state, __int64 slot, __int64 object, __int64 format, ...)
{
    __int64 fmt;
    fmt = format;
    va_list args;
    va_start(args, format);
    {
      uint32_t slotType = *(uint32_t*)object & 0xf;

      __int64 proto2;
      __int64 proto = 0;
      if (slotType == 12)
      {
          __int64 holder = *(__int64*)((char*)object + 8);
          proto2 = *(__int64*)((char*)holder + 0x18);
      }
      else
      {
          proto2 = proto;
      }
      auto t1 = (char*)slot;
      uint8_t valueType = *(uint8_t*)(t1 + 0xa);
      Help_2(valueType, slot, (proto), state, slotType, proto2, fmt, args);
    }
    Help_3(args);
}
}   // namespace ns_hkbInternal_hks_StructUtil_throwTypeError_hkbScriptInternal_3

// @f4 0x141a0e420
namespace ns_hkbInternal_luaopen_base {
// src: PC_PDB_2019 0x141a0e420

namespace hkbInternal {

struct HksValue {
    uint64_t u;
};

struct HksObject {
    uint32_t t;
    HksValue v;
};

struct lua_State;
struct HksGlobal;
struct UpValue;

namespace hks {

struct ApiStack {
    HksObject* m_top;     // +0x00
    HksObject* m_base;    // +0x08
    HksObject* m_end;     // +0x10
    HksObject* m_bottom;  // +0x18
    void push(const HksObject& o) { HksObject* t = m_top; *t = o; m_top = t + 1; }
};

struct CallStack {
    void*             m_records;           // +0x00
    void*             m_lastrecord;        // +0x08
    void*             m_current;           // +0x10
    const void*       m_current_lua_pc;    // +0x18
    const void*       m_hook_return_addr;  // +0x20
    int               m_hook_level;        // +0x28
};                                          // size 48

} // namespace hks

struct ChunkHeader {
    uint64_t m_tag;   // +0x00
    uint64_t m_size;  // +0x08
};

struct lua_State {
    ChunkHeader        m_header;     // +0x00
    HksGlobal*         m_global;     // +0x10
    hks::CallStack     m_callStack;  // +0x18 (48 bytes) -> +0x48
    hks::ApiStack      m_apistack;   // +0x48 (32 bytes) -> +0x68
    UpValue*           pending;      // +0x68
    HksObject          globals;      // +0x70
};

struct luaL_Reg {
    const char* m_name;
    int (*m_func)(lua_State*);
};

void hksL_register(lua_State* s, const char* name, const luaL_Reg* reg, int n);
HksObject hks_obj_newlstringhashed(lua_State* s, const char* str, uint64_t len, uint32_t hash);
void hks_obj_settable(lua_State* s, const HksObject* tbl, const HksObject* key, const HksObject* value);

int vm_intern_next(lua_State* s);
int vm_intern_inext(lua_State* s);

int luaopen_base(lua_State* s);

} // namespace hkbInternal

extern const hkbInternal::luaL_Reg base_functions[];
extern const char string_1823[];
extern int hkbInternal_hks_base_pairs(hkbInternal::lua_State* s);
extern int hkbInternal_hks_base_ipairs(hkbInternal::lua_State* s);
extern int hkbInternal_hks_base_hpairs(hkbInternal::lua_State* s);
extern int hkbInternal_hks_next_placeholder(hkbInternal::lua_State* s);
extern int hkbInternal_hks_registerGlobalFunctionWithClosure(hkbInternal::lua_State* s, int (*cfunc)(hkbInternal::lua_State*),
                          const char* name, int (*intern)(hkbInternal::lua_State*), const char* helper);
extern int hkbInternal_luaopen_coroutine(hkbInternal::lua_State* s);

int hkbInternal::luaopen_base(hkbInternal::lua_State* s)
{
    s->m_apistack.push(s->globals);
    hkbInternal::hksL_register(s, 0, base_functions, 1);

    hkbInternal_hks_registerGlobalFunctionWithClosure(s, hkbInternal_hks_base_pairs, "pairs", &hkbInternal::vm_intern_next, "pairs helper");
    hkbInternal_hks_registerGlobalFunctionWithClosure(s, hkbInternal_hks_base_ipairs, "ipairs", &hkbInternal::vm_intern_inext, "ipairs helper");
    hkbInternal_hks_registerGlobalFunctionWithClosure(s, hkbInternal_hks_base_hpairs, "hpairs", hkbInternal_hks_next_placeholder, "next helper");

    hkbInternal::HksObject gkey = hkbInternal::hks_obj_newlstringhashed(s, string_1823, 2, 0x29090168u);
    s->m_apistack.push(gkey);
    s->m_apistack.push(s->globals);
    hkbInternal::hks_obj_settable(s, &s->globals, &s->m_apistack.m_top[-2], &s->m_apistack.m_top[-1]);
    s->m_apistack.m_top -= 2;

    hkbInternal::HksObject vkey = hkbInternal::hks_obj_newlstringhashed(s, "_VERSION", 8, 0x6a79c2f4u);
    s->m_apistack.push(vkey);
    hkbInternal::HksObject vval = hkbInternal::hks_obj_newlstringhashed(s, "$release r$build", 16, 0xc0fdaf83u);
    s->m_apistack.push(vval);
    hkbInternal::hks_obj_settable(s, &s->globals, &s->m_apistack.m_top[-2], &s->m_apistack.m_top[-1]);
    s->m_apistack.m_top -= 2;

    hkbInternal_luaopen_coroutine(s);
    return 2;
}
}   // namespace ns_hkbInternal_luaopen_base

// @f4 0x141a0e600
namespace ns_hkbInternal_luaopen_coroutine {
extern unsigned char coroutine_functions[];
void hkbInternal_hksL_register(void*, const char*, void*, int);

int hkbInternal_luaopen_coroutine(void* apArg1)
{
    hkbInternal_hksL_register(apArg1, "coroutine", coroutine_functions, 1);
    return 1;
}
}   // namespace ns_hkbInternal_luaopen_coroutine

// @f4 0x141a0e630
namespace ns_hkbInternal_luaopen_table {
extern unsigned char table_functions[];
void hkbInternal_hksL_register(void*, const char*, void*, int);

int hkbInternal_luaopen_table(void* apArg1)
{
    hkbInternal_hksL_register(apArg1, "table", table_functions, 1);
    return 1;
}
}   // namespace ns_hkbInternal_luaopen_table

// @f4 0x141a0e660
namespace ns_hkbInternal_luaopen_struct {
extern unsigned char struct_functions[];
void hkbInternal_hksL_register(void*, const char*, void*, int);

int hkbInternal_luaopen_struct(void* apArg1)
{
    hkbInternal_hksL_register(apArg1, "struct", struct_functions, 1);
    return 1;
}
}   // namespace ns_hkbInternal_luaopen_struct

// @f4 0x141a0e690
namespace ns_hkbInternal_luaopen_io {
namespace hkbInternal
{
struct lua_State;
struct HksFile;
struct _iobuf;
struct luaL_Reg;
struct HashTable;

namespace hks
{
// src: reasoned names for the garbage collector's chunk links and flags
class ChunkHeader
{
public:
    ChunkHeader* next;
    unsigned int flags;
};

struct HksGlobal;
struct UpValue;
}

// src: reasoned names for a closure and its environment table
struct HksClosure : hks::ChunkHeader
{
    void* function;
    HashTable* environment;
};

// src: reasoned names for the tagged values on the Lua stack
enum HksType
{
    HKS_TTABLE = 5
};

struct HksObject
{
    HksType type;
    union
    {
        HashTable* table;
        HksClosure* closure;
    } value;
};

namespace hks
{
// src: reasoned names for the call records and stack boundaries
class CallStack
{
public:
    struct ActivationRecord
    {
        HksObject* base;
        HksObject* top;
        const void* returnAddress;
    };

    ActivationRecord* base;
    ActivationRecord* limit;
    ActivationRecord* current;
    HksObject* stack;
    HksObject* stackLimit;
    HksObject* stackTop;

    // src: PC_PDB_2019 0x141a4f920
    int getLevel() const
    {
        return static_cast<int>(current - base);
    }
};

// src: reasoned names for the API stack pointers
struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* limit;
    HksObject* storage;
};
}

// src: PC_PDB_2019 0x141a0e690
struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
    hks::UpValue* pending;
    HksObject globals;
    HksObject m_cEnv;
};

typedef void* (*lua_Alloc)(void*, void*, size_t, size_t);

int luaL_newmetatable(lua_State* s, const char* name);
HksObject hks_obj_newlstringhashed(lua_State* s, const char* text, size_t length, unsigned int hash);
void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);
void hksL_register(lua_State* s, const char* name, const luaL_Reg* functions, int upvalues);
HksFile* hksf_wrapFileHandle(_iobuf* stream, lua_Alloc allocator, void* allocatorUD);
void hks_obj_rawseti(lua_State* s, const HksObject* table, int index, const HksObject* value);
void hks_obj_rawgeti(lua_State* s, const HksObject* table, int index, HksObject* value);
void hksi_lua_pushlstring(lua_State* s, const char* text, size_t length);
int hksi_lua_error(lua_State* s);
void hks_obj_gc_write_barrier(lua_State* s, hks::ChunkHeader* object, const HksObject* value);
void hksi_lua_setfield(lua_State* s, int tableIndex, const char* key);

namespace hks
{
void createFileHandle(lua_State* s, void* file, int handleType);
}

int luaopen_io(lua_State* s);
}

extern void hkbInternal_lua_createtable(hkbInternal::lua_State* s, int arrayCapacity, int hashCapacity);
extern hkbInternal::lua_Alloc hkbInternal_lua_getallocf(hkbInternal::lua_State* s, void** allocatorUD);
extern const hkbInternal::luaL_Reg helpers_hkbScriptInternal[];
extern const hkbInternal::luaL_Reg io_functions[];
extern const char string_1724[];

// src: PC_PDB_2019 0x141a0e690
int hkbInternal::luaopen_io(lua_State* s)
{
    luaL_newmetatable(s, "FILE*");

    HksObject indexName = hks_obj_newlstringhashed(s, "__index", 7, 0xf6fa1f49);
    HksObject* indexSlot = s->m_apistack.top;
    *indexSlot = indexName;
    s->m_apistack.top = indexSlot + 1;

    HksObject* top = s->m_apistack.top;
    *top = top[-2];
    s->m_apistack.top = ++top;
    hks_obj_settable(s, top - 3, top - 2, top - 1);
    s->m_apistack.top -= 2;
    hksL_register(s, NULL, helpers_hkbScriptInternal, 1);
    --s->m_apistack.top;

    hkbInternal_lua_createtable(s, 3, 0);
    void* allocatorUD;
    lua_Alloc allocator = hkbInternal_lua_getallocf(s, &allocatorUD);

    FILE* output = stdout;
    void* allocatorContext = allocatorUD;
    hks::createFileHandle(s, hksf_wrapFileHandle(reinterpret_cast<_iobuf*>(output), allocator, allocatorContext), 2);
    top = s->m_apistack.top;
    hks_obj_rawseti(s, top - 2, 2, top - 1);
    --s->m_apistack.top;

    hks::createFileHandle(s, hksf_wrapFileHandle(reinterpret_cast<_iobuf*>(stdin), allocator, allocatorContext), 2);
    top = s->m_apistack.top;
    hks_obj_rawseti(s, top - 2, 1, top - 1);
    --s->m_apistack.top;

    hks::createFileHandle(s, hksf_wrapFileHandle(reinterpret_cast<_iobuf*>(stderr), allocator, allocatorContext), 2);
    top = s->m_apistack.top;
    hks_obj_rawseti(s, top - 2, 3, top - 1);
    --s->m_apistack.top;

    if (s->m_callStack.getLevel() < 0)
    {
        hksi_lua_pushlstring(s, "no calling environment", sizeof("no calling environment") - 1);
        hksi_lua_error(s);
    }

    HksObject* base = s->m_apistack.base;
    top = s->m_apistack.top;
    HksObject* environment = &s->m_cEnv;
    HksClosure* caller = base[-1].value.closure;
    HksObject* newEnvironment = top - 1;
    HashTable* callerEnvironment = caller->environment;
    s->m_cEnv.type = HKS_TTABLE;
    s->m_cEnv.value.table = callerEnvironment;
    *environment = *newEnvironment;
    HksClosure* closure = s->m_apistack.base[-1].value.closure;
    closure->environment = newEnvironment->value.table;
    hks_obj_gc_write_barrier(s, closure, newEnvironment);
    s->m_apistack.top = newEnvironment;

    hksL_register(s, string_1724, io_functions, 1);

    caller = s->m_apistack.base[-1].value.closure;
    top = s->m_apistack.top;
    callerEnvironment = caller->environment;
    s->m_cEnv.type = HKS_TTABLE;
    s->m_cEnv.value.table = callerEnvironment;
    hks_obj_rawgeti(s, environment, 2, top);
    s->m_apistack.top = top + 1;
    hksi_lua_setfield(s, -2, "stdout");

    base = s->m_apistack.base;
    top = s->m_apistack.top;
    callerEnvironment = base[-1].value.closure->environment;
    s->m_cEnv.value.table = callerEnvironment;
    s->m_cEnv.type = HKS_TTABLE;
    hks_obj_rawgeti(s, environment, 1, top);
    s->m_apistack.top = top + 1;
    hksi_lua_setfield(s, -2, "stdin");

    base = s->m_apistack.base;
    top = s->m_apistack.top;
    callerEnvironment = base[-1].value.closure->environment;
    s->m_cEnv.type = HKS_TTABLE;
    s->m_cEnv.value.table = callerEnvironment;
    hks_obj_rawgeti(s, environment, 3, top);
    s->m_apistack.top = top + 1;
    hksi_lua_setfield(s, -2, "stderr");

    return 1;
}
}   // namespace ns_hkbInternal_luaopen_io

// @f4 0x141a0e9e0
namespace ns_hkbInternal_luaopen_os {
extern unsigned char os_functions[];
void hkbInternal_hksL_register(void*, const char*, void*, int);

int hkbInternal_luaopen_os(void* apArg1)
{
    hkbInternal_hksL_register(apArg1, "os", os_functions, 1);
    return 1;
}
}   // namespace ns_hkbInternal_luaopen_os

// @f4 0x141a0ea10
namespace ns_hkbInternal_luaopen_string {
// Havok Script (hks) string library: luaopen_string, as Lua 5.1's lstrlib.c, with hks's precompiled
// string.format pattern and its stack inlines.
namespace hkbInternal
{
    struct lua_State;
    typedef int (*lua_CFunction)(lua_State* L);

    struct HksObject
    {
        uint32_t t;
        uint32_t pad;
        void* v;
    };

    struct luaL_Reg
    {
        const char* name;
        lua_CFunction func;
    };

    struct lua_State
    {
        uint8_t pad0000[0x48];
        HksObject* m_top;    // 0x48
        HksObject* m_base;   // 0x50
    };

    namespace hks
    {
        struct rg_state;
        rg_state* parse_pattern(lua_State* L, const char* pattern, size_t len, int flags, char* error);
    }

    void hksL_register(lua_State* L, const char* libname, const luaL_Reg* l, int nup);
    void hksi_lua_pushlstring(lua_State* L, const char* s, size_t l);
    void hks_pushcclosure(lua_State* L, lua_CFunction fn, int n, const char* name, int treatAsStatic, int unk);
    void hks_obj_settable(lua_State* L, const HksObject* t, const HksObject* k, const HksObject* v);
    int hks_obj_setmetatable(lua_State* L, const HksObject* obj, const HksObject* mt);
    void lua_createtable(lua_State* L, int narr, int nrec);
}

extern const hkbInternal::luaL_Reg string_functions[];   // strlib
extern const char* s_pattern;                     // the pattern string.format scans its format strings with
int hkbInternal_hks_string_format(hkbInternal::lua_State* L);         // str_format

namespace hkbInternal
{
    __forceinline void hksi_lua_pushvalue(lua_State* L, int idx)
    {
        HksObject* top = L->m_top;
        *top = top[idx];
        L->m_top = top + 1;
    }

    // t[k] = v for t at idx, k and v the two top values; pops k and v
    __forceinline void hksi_lua_settable(lua_State* L, int idx)
    {
        HksObject* top = L->m_top;
        hks_obj_settable(L, top + idx, top - 2, top - 1);
        L->m_top -= 2;
    }

    __forceinline void hksi_lua_setmetatable(lua_State* L, int objindex)
    {
        HksObject* const& top = L->m_top;
        const HksObject* obj = top + objindex;
        if (obj >= L->m_base)
        {
            hks_obj_setmetatable(L, obj, L->m_top - 1);
            L->m_top -= 1;
        }
    }

    __forceinline void hksi_lua_pop(lua_State* L, int n)
    {
        L->m_top -= n;
    }

    __forceinline void createmetatable(lua_State* L)
    {
        hksi_lua_pushlstring(L, "__index", sizeof("__index") - 1);
        lua_createtable(L, 0, 1);   // create metatable for strings
        hksi_lua_pushvalue(L, -2);   // a dummy string
        hksi_lua_pushvalue(L, -4);   // string library...
        hksi_lua_settable(L, -3);   // ...is the __index metamethod
        hksi_lua_setmetatable(L, -2);   // set the string metatable
        hksi_lua_pop(L, 1);   // pop dummy string
    }

    // src: PC_PDB_2019 0x141a0ea10
    int luaopen_string(lua_State* L)
    {
        hksL_register(L, "string", string_functions, 1);
        hksi_lua_pushlstring(L, "format", sizeof("format") - 1);
        hks::parse_pattern(L, s_pattern, strlen(s_pattern), 0, 0);   // precompiled format pattern, the upvalue
        hks_pushcclosure(L, hkbInternal_hks_string_format, 1, "string.format", 1, 0);
        hksi_lua_settable(L, -3);   // string.format
        createmetatable(L);
        return 1;
    }
}
}   // namespace ns_hkbInternal_luaopen_string

// @f4 0x141a0eb60
namespace ns_hkbInternal_luaopen_math {
namespace hkbInternal {

struct lua_State;

struct HksObject {
    int type;
    union {
        float number;
        double real;
        void* pointer;
    } value;
};

struct luaL_Reg {
    const char* name;
    void* func;
};

namespace hks {
struct ChunkHeader { char data[16]; };
struct ApiStack { HksObject* top; };
}

struct lua_State {
    hks::ChunkHeader header;
    void* m_global;
    char m_callStack[48];
    hks::ApiStack m_apistack;
    char rest[128];
};

void hksL_register(lua_State* s, const char* name, const luaL_Reg* reg, int nup);
void hksi_lua_setfield(lua_State* s, int idx, const char* name);
void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);
HksObject hks_obj_getfield(lua_State* s, HksObject obj, HksObject key);

}

extern const hkbInternal::luaL_Reg math_functions[];
extern const char string_1719[];
extern const char string_1718[];
extern const char string_1834[];
extern const char string_1835[];
extern const char string_1836[];
extern double* imp_HUGE;

// src: PC_PDB_2019 0x141a0eb60
namespace hkbInternal {
int luaopen_math(lua_State* s)
{
    hksL_register(s, string_1719, math_functions, 1);

    HksObject* t = s->m_apistack.top;
    t->value.number = 3.14159265358979323846f;
    t->type = 3;
    s->m_apistack.top = t + 1;
    hksi_lua_setfield(s, -2, string_1834);

    t = s->m_apistack.top;
    t->value.number = static_cast<float>(*imp_HUGE);
    t->type = 3;
    s->m_apistack.top = t + 1;
    hksi_lua_setfield(s, -2, string_1835);

    HksObject table = s->m_apistack.top[-1];
    hksi_lua_pushlstring(s, string_1718, 4);
    HksObject key = s->m_apistack.top[-1];
    HksObject fmod = hks_obj_getfield(s, table, key);
    HksObject* t2 = s->m_apistack.top;
    t2[-1] = fmod;
    s->m_apistack.top = t2;
    hksi_lua_setfield(s, -2, string_1836);
    return 1;
}
}
}   // namespace ns_hkbInternal_luaopen_math

// @f4 0x141a0ec80
namespace ns_hkbInternal_luaopen_debug {
extern unsigned char debug_functions[];
void hkbInternal_hksL_register(void*, const char*, void*, int);

int hkbInternal_luaopen_debug(void* apArg1)
{
    hkbInternal_hksL_register(apArg1, "debug", debug_functions, 1);
    return 1;
}
}   // namespace ns_hkbInternal_luaopen_debug

// @f4 0x141a0ecb0
namespace ns_hkbInternal_luaopen_profile {
extern unsigned char profile_functions[];
void hkbInternal_hksL_register(void*, const char*, void*, int);

int hkbInternal_luaopen_profile(void* apArg1)
{
    hkbInternal_hksL_register(apArg1, "profile", profile_functions, 1);
    return 1;
}
}   // namespace ns_hkbInternal_luaopen_profile

// @f4 0x141a0ece0
namespace ns_hkbInternal_luaopen_package {
// src: PC_PDB_2019 0x141a0ece0 hkbInternal::luaopen_package
namespace hkbInternal {
struct HksObject { unsigned int t; unsigned long long v; };
struct lua_State;
typedef int (*lua_CFunction)(lua_State*);
struct luaL_Reg { const char* name; lua_CFunction func; };
namespace hks {
struct ChunkHeader { char pad[0x10]; };
struct HksGlobal;
struct CallStack { char pad[0x30]; };
struct ApiStack { HksObject* top; HksObject* base; HksObject* alloc_top; HksObject* bottom; };
}
struct lua_State : hks::ChunkHeader {
  hks::HksGlobal* m_global;
  hks::CallStack m_callStack;
  hks::ApiStack m_apistack;
  void* pending;
  HksObject globals;
  HksObject m_cEnv;
};
void hksL_register(lua_State* s, const char* libname, const luaL_Reg* l, int nup);
void hks_pushcclosure(lua_State* s, lua_CFunction fn, int n, const char* name, int a, int b);
void hks_obj_rawseti(lua_State* s, const HksObject* t, int n, const HksObject* v);
void hks_obj_rawset(lua_State* s, const HksObject* t, const HksObject* k, const HksObject* v);
void hksi_lua_setfield(lua_State* s, int idx, const char* k);
const char* luaL_findtable(lua_State* s, int idx, const char* fname, int szhint);
HksObject hks_obj_newlstringhashed(lua_State* s, const char* str, unsigned long long l, unsigned int hash);
}
int hkbInternal_lua_createtable(hkbInternal::lua_State* s, int narr, int nrec);
extern const hkbInternal::luaL_Reg pkg_gbl_fxns[];
extern const hkbInternal::luaL_Reg pkgs_fnregs[];
extern const hkbInternal::luaL_Reg pkg_loaders[];
namespace hkbInternal {
static inline void PushString(lua_State* s, const char* str, unsigned long long l, unsigned int h)
{
  HksObject o = hks_obj_newlstringhashed(s, str, l, h);
  HksObject* t = s->m_apistack.top;
  *t = o;
  s->m_apistack.top = t + 1;
}
int luaopen_package(lua_State* s)
{
  HksObject* t = s->m_apistack.top;
  *t = s->globals;
  s->m_apistack.top = t + 1;
  hksL_register(s, 0, pkg_gbl_fxns, 1);
  s->m_apistack.top -= 1;
  hksL_register(s, "package", pkgs_fnregs, 1);
  hkbInternal_lua_createtable(s, 4, 0);
  for (int i = 0; pkg_loaders[i].func; i++) {
    hks_pushcclosure(s, pkg_loaders[i].func, 0, pkg_loaders[i].name, 1, 0);
    hks_obj_rawseti(s, s->m_apistack.top - 2, i + 1, s->m_apistack.top - 1);
    s->m_apistack.top -= 1;
  }
  hksi_lua_setfield(s, -2, "loaders");
  luaL_findtable(s, -10000, "_LOADED", 2);
  hksi_lua_setfield(s, -2, "loaded");
  PushString(s, "preload", 7, 0x4f73d2f3);
  hkbInternal_lua_createtable(s, 0, 1);
  hks_obj_rawset(s, s->m_apistack.top - 3, s->m_apistack.top - 2, s->m_apistack.top - 1);
  s->m_apistack.top -= 2;
  PushString(s, "path", 4, 0x3658f3c4);
  PushString(s, ".\\?.lua;!\\?.lua;!\\init.lua;", 0x1b, 0x36f295cb);
  hks_obj_rawset(s, s->m_apistack.top - 3, s->m_apistack.top - 2, s->m_apistack.top - 1);
  s->m_apistack.top -= 2;
  PushString(s, "cpath", 5, 0xc7ffc163);
  PushString(s, ".\\?.dll;!\\?.dll;!\\loadall.dll;", 0x1e, 0x4bde614a);
  hks_obj_rawset(s, s->m_apistack.top - 3, s->m_apistack.top - 2, s->m_apistack.top - 1);
  s->m_apistack.top -= 2;
  return 1;
}
}
}   // namespace ns_hkbInternal_luaopen_package

// @f4 0x141a0efd0
namespace ns_hkbInternal_luaopen_hks {
extern unsigned char hks_functions[];
void hkbInternal_hksL_register(void*, const char*, void*, int);

int hkbInternal_luaopen_hks(void* apArg1)
{
    hkbInternal_hksL_register(apArg1, "havokscript", hks_functions, 1);
    return 1;
}
}   // namespace ns_hkbInternal_luaopen_hks

// @f4 0x141a0f000
namespace ns_hkbInternal_luaopen_serialize {
extern unsigned char serialize_functions[];
void hkbInternal_hksL_register(void*, const char*, void*, int);

int hkbInternal_luaopen_serialize(void* apArg1)
{
    hkbInternal_hksL_register(apArg1, "serialize", serialize_functions, 1);
    return 1;
}
}   // namespace ns_hkbInternal_luaopen_serialize

// @f4 0x141a0f030
namespace ns_hkbInternal_hks_persist {
extern void hkbInternal_hks_Serializer_persist(uint64_t);

void hkbInternal_hks_persist(uint64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint64_t frame58[9];

  frame58[1] = 0;
  frame58[3] = 0;
  frame58[5] = 0;
  frame58[6] = 0;
  frame58[7] = 0;
  frame58[8] = 0;
  frame58[0] = argument1;
  frame58[2] = argument2;
  frame58[4] = argument3;
  hkbInternal_hks_Serializer_persist((uint64_t)(frame58));
  return;
}
}   // namespace ns_hkbInternal_hks_persist

// @f4 0x141a0f080
namespace ns_hkbInternal_hks_unpersist {
namespace hkbInternal {

struct lua_State;

typedef const char* (*lua_Reader)(lua_State* L, void* ud, unsigned __int64* size);
typedef int (*lua_Writer)(lua_State* L, const void* p, unsigned __int64 size, void* ud);

namespace hks {

// Saves or restores a Lua state through a reader or writer callback.  src: PC_PDB_2019
class Serializer {
public:
    Serializer(lua_State* L, lua_Reader reader, void* ud)
        : m_state(L), m_reader(reader), m_writer(0), m_userData(ud), m_buffer(0), m_bufferSize(0), m_position(0),
          m_objects(0), m_numObjects(0)
    {
    }

    void unpersist();

    lua_State* m_state;
    lua_Reader m_reader;
    lua_Writer m_writer;
    void* m_userData;
    const char* m_buffer;
    unsigned __int64 m_bufferSize;
    unsigned __int64 m_position;
    void* m_objects;
    unsigned __int64 m_numObjects;
};

}

// Restores a state saved by hks_persist.  src: PC_PDB_2019 0x141a0f080
void hks_unpersist(lua_State* L, lua_Reader reader, void* ud)
{
    hks::Serializer serialize(L, reader, ud);
    serialize.unpersist();
}

}
}   // namespace ns_hkbInternal_hks_unpersist

// @f4 0x141a0f0d0
namespace ns_hkbInternal_luaL_openlibs {
namespace hkbInternal
{
    struct lua_State;

    typedef int (*lua_CFunction)(lua_State*);

    struct luaL_Reg
    {
        const char* name;
        lua_CFunction func;
    };

    // lualibs: the standard libraries to open, terminated by a null name
    extern const luaL_Reg libs[];

    // hks_pushnamedcclosure / lua_call: one-jump API thunks to hksi_hks_pushnamedcclosure / hksi_lua_call (no symbols)
    void hks_pushnamedcclosure(lua_State* s, lua_CFunction fn, int n, const char* functionName, int treatClosureAsFunc);
    void hkbInternal_lua_call(lua_State* s, int nargs, int nresults);

    // Opens every standard library: calls each library's opener as a named C function.
    // src: PC_PDB_2019 0x141a0f0d0
    void luaL_openlibs(lua_State* s)
    {
        for (int i = 0; libs[i].name; ++i)
        {
            hks_pushnamedcclosure(s, libs[i].func, 0, libs[i].name, 0);
            hkbInternal_lua_call(s, 0, 0);
        }
    }
}
}   // namespace ns_hkbInternal_luaL_openlibs

// @f4 0x141a0f160
namespace ns_hkbInternal_luaL_addchar {
namespace hkbInternal
{
    struct luaL_Buffer;
    void hksi_luaL_addchar(luaL_Buffer* buffer, char c);

    // src: PC_PDB_2019 0x141a0f160
    void luaL_addchar(luaL_Buffer* buffer, char c)
    {
        hksi_luaL_addchar(buffer, c);
    }
}
}   // namespace ns_hkbInternal_luaL_addchar

// @f4 0x141a0f170
namespace ns_hkbInternal_hksi_luaL_addchar {
struct ByteWriter {
    uint8_t* cursor;
};

void hkbInternal_hksi_bufferToStack();

void hkbInternal_hksi_luaL_addchar(ByteWriter* writer, uint8_t value)
{
    if ((uint64_t)((uint8_t*)writer - writer->cursor + 0x218) < 1)
        hkbInternal_hksi_bufferToStack();
    *writer->cursor = value;
    ++writer->cursor;
}
}   // namespace ns_hkbInternal_hksi_luaL_addchar

// @f4 0x141a0f1c0
namespace ns_hkbInternal_luaL_addlstring {
namespace hkbInternal
{
    struct luaL_Buffer;
    void hksi_luaL_addlstring(luaL_Buffer* buffer, const char* s, size_t len);

    // src: PC_PDB_2019 0x141a0f1c0
    void luaL_addlstring(luaL_Buffer* buffer, const char* s, size_t len)
    {
        hksi_luaL_addlstring(buffer, s, len);
    }
}
}   // namespace ns_hkbInternal_luaL_addlstring

// @f4 0x141a0f1d0
namespace ns_hkbInternal_hksi_luaL_addlstring {
namespace hkbInternal
{
struct lua_State;

struct luaL_Buffer
{
    char* p;
    int lvl;
    lua_State* L;
    char buffer[512];
};

void hksi_luaL_addlstring(luaL_Buffer* buffer, char const* s, unsigned __int64 len);
}

void hkbInternal_hksi_bufferToStack(hkbInternal::luaL_Buffer* buffer);

// src: PC_PDB_2019 0x141a0f1d0
void hkbInternal::hksi_luaL_addlstring(luaL_Buffer* buffer, char const* s, unsigned __int64 len)
{
    if (len == 0)
        return;

    unsigned __int64 remaining = len;
    char const* src = s;
    luaL_Buffer* state = buffer;

    do
    {
        unsigned __int64 available = (unsigned __int64)state - (unsigned __int64)state->p + 0x218;
        unsigned __int64 chunk = available;
        if (chunk > remaining)
            chunk = remaining;

        if (chunk != 0)
        {
            memcpy(state->p, src, chunk);
            state->p += chunk;
            src += chunk;
            remaining -= chunk;
        }
        else
        {
            hkbInternal_hksi_bufferToStack(state);
        }
    } while (remaining != 0);
}
}   // namespace ns_hkbInternal_hksi_luaL_addlstring

// @f4 0x141a0f260
namespace ns_hkbInternal_luaL_addsize {
// src: PC_PDB_2019 0x141a0f260  void hkbInternal::luaL_addsize(hkbInternal::luaL_Buffer* buffer, unsigned __int64 n)
struct hkbInternal_luaL_addsize
{
    uint64_t value;           // 0x00
    void add(uint64_t v);
};

void hkbInternal_luaL_addsize::add(uint64_t v)
{
    value += v;
}
}   // namespace ns_hkbInternal_luaL_addsize

// @f4 0x141a0f270
namespace ns_hkbInternal_luaL_addstring {
namespace hkbInternal
{
    struct luaL_Buffer;
    void hksi_luaL_addstring(luaL_Buffer* b, const char* s);

    // src: PC_PDB_2019 0x141a0f270
    void luaL_addstring(luaL_Buffer* b, const char* s)
    {
        hksi_luaL_addstring(b, s);
    }
}
}   // namespace ns_hkbInternal_luaL_addstring

// @f4 0x141a0f280
namespace ns_hkbInternal_hksi_luaL_addstring {
// src: PC_PDB_2019 0x141a0f280

namespace hkbInternal
{

class lua_State;

struct luaL_Buffer
{
    char* p;           // 0x000
    int lvl;           // 0x008
    lua_State* L;      // 0x010
    char buffer[512];  // 0x018
};

void hksi_luaL_addlstring(luaL_Buffer* b, const char* s, size_t length);

void hksi_luaL_addstring(luaL_Buffer* b, const char* s)
{
    hksi_luaL_addlstring(b, s, strlen(s));
}

}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hksi_luaL_addstring

// @f4 0x141a0f2a0
namespace ns_hkbInternal_luaL_addvalue {
namespace hkbInternal
{
    struct luaL_Buffer;
    void hksi_luaL_addvalue(luaL_Buffer* buffer);

    // src: PC_PDB_2019 0x141a0f2a0
    void luaL_addvalue(luaL_Buffer* buffer)
    {
        hksi_luaL_addvalue(buffer);
    }
}
}   // namespace ns_hkbInternal_luaL_addvalue

// @f4 0x141a0f2b0
namespace ns_hkbInternal_hksi_luaL_addvalue {
namespace hkbInternal {

struct HksObject {
    uint64_t t;
    uint64_t v;
};

struct ApiStackStub {
    HksObject* top;
    HksObject* base;
    uint8_t unk10[0x10];
};

struct lua_State {
    uint8_t unk00[0x48];
    ApiStackStub m_apistack;     // +0x48
    uint8_t unk68[0xe8 - 0x68];
};

struct luaL_Buffer {
    char* p;
    int lvl;
    lua_State* L;
    char buffer[512];
};

const char* hks_obj_tolstring(lua_State* L, HksObject* obj, size_t* len);
struct HksBuffer;
void hksi_bufferToStack(HksBuffer* B);
void hksi_luaL_addlstring(luaL_Buffer* B, const char* s, size_t l);

__forceinline const char* lua_tolstring(lua_State* L, size_t* len)
{
    HksObject* o = L->m_apistack.top - 1;
    if (o < L->m_apistack.base)
        return 0;
    return hks_obj_tolstring(L, o, len);
}

__forceinline int lua_gettop(lua_State* L)
{
    return (int)(L->m_apistack.top - L->m_apistack.base);
}

__forceinline void lua_insert(lua_State* L, int idx)
{
    HksObject* top = L->m_apistack.top;
    int c = idx > 0 ? lua_gettop(L) - idx + 1 : -idx;
    __int64 count = c;
    HksObject value = top[-1];
    for (__int64 i = 1; i < count; ++i)
        top[-i] = top[-i - 1];
    top[-count] = value;
    L->m_apistack.top = top;
}

__forceinline void lua_remove(lua_State* L, int idx)
{
    HksObject* top = L->m_apistack.top;
    int r = idx;
    if (idx > 0)
        r = idx - (int)(top - L->m_apistack.base) - 1;
    __int64 rel = r;
    if (rel < 0) {
        for (__int64 i = rel; i < 0; ++i)
            top[i] = top[i + 1];
    }
    L->m_apistack.top = top - 1;
}

// src: PC_PDB_2019 0x141a0f2b0
void hksi_luaL_addvalue(luaL_Buffer* buffer)
{
    size_t length;
    const char* s = lua_tolstring(buffer->L, &length);
    size_t room = (size_t)(buffer->buffer + 512 - buffer->p);
    size_t remaining = length;
    size_t n = room > remaining ? remaining : room;
    if (n) {
        memcpy(buffer->p, s, n);
        buffer->p += n;
        s += n;
        remaining -= n;
    }
    if (remaining == 0) {
        buffer->L->m_apistack.top--;
        return;
    }
    int idx = lua_gettop(buffer->L) - buffer->lvl - 1;
    lua_insert(buffer->L, idx);
    hksi_bufferToStack((HksBuffer*)buffer);
    hksi_luaL_addlstring(buffer, s, remaining);
    lua_remove(buffer->L, idx);
}

}
}   // namespace ns_hkbInternal_hksi_luaL_addvalue

// @f4 0x141a0f440
namespace ns_hkbInternal_luaL_argcheck {
void hkbInternal_luaL_argerror(void* self, uint32_t index, void* value);

void hkbInternal_luaL_argcheck(void* self, uint32_t index, uint32_t count, void* value)
{
    if (index == 0)
        hkbInternal_luaL_argerror(self, count, value);
}
}   // namespace ns_hkbInternal_luaL_argcheck

// @f4 0x141a0f460
namespace ns_hkbInternal_luaL_argerror {
namespace hkbInternal
{
    struct lua_State;
    int hksi_luaL_argerror(lua_State* s, int narg, const char* extramsg);

    // src: PC_PDB_2019 0x141a0f460
    int luaL_argerror(lua_State* s, int narg, const char* extramsg)
    {
        return hksi_luaL_argerror(s, narg, extramsg);
    }
}
}   // namespace ns_hkbInternal_luaL_argerror

// @f4 0x141a0f470
namespace ns_hkbInternal_hksi_luaL_argerror {
namespace hkbInternal {

struct lua_State;

struct lua_Debug
{
    int event;                  // 0x00
    const char* name;           // 0x08
    char pad[0x250 - 0x10];
};

int hksi_lua_getstack(lua_State* s, int level, lua_Debug* ar);
int hksi_lua_getinfo(lua_State* s, const char* what, lua_Debug* ar);
int hksi_luaL_error(lua_State* s, const char* fmt, ...);

// src: PC_PDB_2019 0x141a0f470
int hksi_luaL_argerror(lua_State* s, int narg, const char* extramsg)
{
    lua_Debug ar;
    if (!hksi_lua_getstack(s, 0, &ar))
        return hksi_luaL_error(s, "bad argument #%d (%s)", narg, extramsg);
    hksi_lua_getinfo(s, "n", &ar);
    if (ar.name == 0)
        ar.name = "?";
    else if (strcmp(ar.name, "method") == 0)
        narg--;
    return hksi_luaL_error(s, "bad argument #%d to '%s' (%s)", narg, ar.name, extramsg);
}

}
}   // namespace ns_hkbInternal_hksi_luaL_argerror

// @f4 0x141a0f540
namespace ns_hkbInternal_luaL_buffinit {
namespace hkbInternal
{
    struct lua_State;
    struct luaL_Buffer;
    void hksi_luaL_buffinit(lua_State* s, luaL_Buffer* b);

    // src: PC_PDB_2019 0x141a0f540
    void luaL_buffinit(lua_State* s, luaL_Buffer* b)
    {
        hksi_luaL_buffinit(s, b);
    }
}
}   // namespace ns_hkbInternal_luaL_buffinit

// @f4 0x141a0f550
namespace ns_hkbInternal_hksi_luaL_buffinit {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    unsigned char m18; // +0x18
};


void* hkbInternal_hksi_luaL_buffinit(void* apArg1, Object* apArg2)
{
    apArg2->m10 = apArg1;
    apArg2->m8 = 0;
    apArg2->m0 = &apArg2->m18;
    return &apArg2->m18;
}
}   // namespace ns_hkbInternal_hksi_luaL_buffinit

// @f4 0x141a0f570
namespace ns_hkbInternal_luaL_callmeta {
namespace hkbInternal {

struct HksObject {
    uint32_t m_type;
    uint32_t m_pad;
    uint64_t m_value;
};

namespace hks {

struct ApiStack {
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;
};

} // namespace hks

struct lua_State {
    uint8_t m_pad00[72];
    hks::ApiStack m_apistack;
    uint8_t m_pad68[232 - 104];
};

int luaL_getmetafield(lua_State* s, int obj, const char* e);
void hksi_lua_pushvalue(lua_State* s, int index);

} // namespace hkbInternal

extern "C" void hkbInternal_lua_call(hkbInternal::lua_State* s, int nargs, int nresults);

namespace hkbInternal {

// src: PC_PDB_2019 0x141a0f570
int luaL_callmeta(lua_State* s, int obj, const char* e) {
    if (obj <= 0) {
        obj += static_cast<int>(s->m_apistack.top - s->m_apistack.base) + 1;
    }
    if (luaL_getmetafield(s, obj, e)) {
        hksi_lua_pushvalue(s, obj);
        hkbInternal_lua_call(s, 1, 1);
        return 1;
    }
    return 0;
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_luaL_callmeta

// @f4 0x141a0f5e0
namespace ns_hkbInternal_luaL_checkany {
void hkbInternal_luaL_argerror(void*, int, const char*);
int hkbInternal_hksi_lua_type(void*, int);

void hkbInternal_luaL_checkany(void* apArg1, int apArg2)
{
    if (hkbInternal_hksi_lua_type(apArg1, apArg2) == -1)
    {
        hkbInternal_luaL_argerror(apArg1, apArg2, "value expected");
    }
}
}   // namespace ns_hkbInternal_luaL_checkany

// @f4 0x141a0f620
namespace ns_hkbInternal_luaL_checkinteger {
void hkbInternal_luaL_typerror(void*, int, const char*);
int hkbInternal_hksi_lua_isnumber(void*, int);
int hkbInternal_hksi_lua_tointeger(void*, int);

int hkbInternal_luaL_checkinteger(void* apArg1, int apArg2)
{
    int result = hkbInternal_hksi_lua_tointeger(apArg1, apArg2);
    if (result == 0)
    {
        int result2 = hkbInternal_hksi_lua_isnumber(apArg1, apArg2);
        if (result2 == 0)
        {
            hkbInternal_luaL_typerror(apArg1, apArg2, "integer");
        }
    }
    return result;
}
}   // namespace ns_hkbInternal_luaL_checkinteger

// @f4 0x141a0f680
namespace ns_hkbInternal_luaL_checklstring {
namespace hkbInternal
{
    struct lua_State;
    const char* hksi_luaL_checklstring(lua_State* s, int narg, size_t* len);

    // src: PC_PDB_2019 0x141a0f680
    const char* luaL_checklstring(lua_State* s, int narg, size_t* len)
    {
        return hksi_luaL_checklstring(s, narg, len);
    }
}
}   // namespace ns_hkbInternal_luaL_checklstring

// @f4 0x141a0f690
namespace ns_hkbInternal_hksi_luaL_checklstring {
extern void hkbInternal_hksi_luaL_typerror(uint64_t, uint64_t, uint64_t);
extern uint64_t hkbInternal_hksi_lua_tolstring(void);

int64_t hkbInternal_hksi_luaL_checklstring(uint64_t argument1,uint32_t argument2)
{
  int64_t value1;

  value1 = hkbInternal_hksi_lua_tolstring();
  if (value1 == 0) {
    hkbInternal_hksi_luaL_typerror((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)("string"));
  }
  return value1;
}
}   // namespace ns_hkbInternal_hksi_luaL_checklstring

// @f4 0x141a0f740
namespace ns_hkbInternal_luaL_checkoption {
namespace hkbInternal {

struct lua_State;

int hkss_stringPrint(char* buf, size_t size, const char* fmt, ...);
int luaL_argerror(lua_State* s, int narg, const char* extramsg);
const char* luaL_optlstring(lua_State* s, int narg, const char* def, size_t* len);
int luaL_typerror(lua_State* s, int narg, const char* tname);

}

namespace hkbInternal {
// src: PC_PDB_2019 0x141a0f740
int luaL_checkoption(lua_State* s, int narg, const char* def, const char* const* const lst)
{
    int i = 0;
    const char* name = luaL_optlstring(s, narg, 0, 0);
    if (!name) {
        if (!def)
            return luaL_typerror(s, narg, "string");
        name = def;
    }
    while (lst[i]) {
        if (strcmp(lst[i], name) == 0)
            break;
        ++i;
    }
    if (!lst[i]) {
        char buffer[64];
        hkss_stringPrint(buffer, 64, "invalid option '%s'", name);
        luaL_argerror(s, narg, buffer);
        return 0;
    }
    return i;
}
}
}   // namespace ns_hkbInternal_luaL_checkoption

// @f4 0x141a0f830
namespace ns_hkbInternal_luaL_checkstack {
namespace hkbInternal
{
    struct lua_State;
    void hksi_luaL_checkstack(lua_State* s, int sz, const char* msg);

    // src: PC_PDB_2019 0x141a0f830
    void luaL_checkstack(lua_State* s, int sz, const char* msg)
    {
        hksi_luaL_checkstack(s, sz, msg);
    }
}
}   // namespace ns_hkbInternal_luaL_checkstack

// @f4 0x141a0f840
namespace ns_hkbInternal_hksi_luaL_checkstack {
namespace hkbInternal {

struct lua_State;

struct HksObject {
    char m_data[16];
};

namespace hks {

struct ApiStack {
    HksObject* m_top;    // +0x00 of ApiStack (lua_State +0x48)
    void*      m_pad;    // +0x08
    HksObject* m_last;   // +0x10 of ApiStack (lua_State +0x58)
};

struct CallStack {
    char m_data[48];     // lua_State +0x18 .. +0x48
    void growApiStack(lua_State* s, int n);
};

} // namespace hks

struct lua_State {
    char                 m_chunk[0x18];   // +0x00 ChunkHeader and m_global
    hks::CallStack       m_callStack;      // +0x18
    hks::ApiStack        m_apistack;       // +0x48
    char                 m_rest[232 - 0x68];
};

void hksi_luaL_checkstack(lua_State* s, int sz, char const* msg);

} // namespace hkbInternal

// src: PC_PDB_2019 0x141a0f840
void hkbInternal::hksi_luaL_checkstack(hkbInternal::lua_State* s, int sz, char const* msg)
{
    if (sz > 0 && s->m_apistack.m_top + sz > s->m_apistack.m_last)
        s->m_callStack.growApiStack(s, sz);
}
}   // namespace ns_hkbInternal_hksi_luaL_checkstack

// @f4 0x141a0f870
namespace ns_hkbInternal_luaL_checktype {
namespace hkbInternal
{
    struct lua_State;
    void hksi_luaL_checktype(lua_State* s, int narg, int t);

    // src: PC_PDB_2019 0x141a0f870
    void luaL_checktype(lua_State* s, int narg, int t)
    {
        hksi_luaL_checktype(s, narg, t);
    }
}
}   // namespace ns_hkbInternal_luaL_checktype

// @f4 0x141a0f880
namespace ns_hkbInternal_hksi_luaL_checktype {
uint32_t hkbInternal_hksi_lua_type(void* self);
void* hkbInternal_hksi_lua_typename(void* self, uint32_t index);
void hkbInternal_hksi_luaL_typerror(void* self, uint32_t index, void* value);

void hkbInternal_hksi_luaL_checktype(void* self, uint32_t arg2, uint32_t arg3)
{
    if (hkbInternal_hksi_lua_type(self) != arg3)
    {
        void* value = hkbInternal_hksi_lua_typename(self, arg3);
        hkbInternal_hksi_luaL_typerror(self, arg2, value);
    }
}
}   // namespace ns_hkbInternal_hksi_luaL_checktype

// @f4 0x141a0f8d0
namespace ns_hkbInternal_luaL_checkudata {
// Havok Script (hks) auxiliary library: luaL_checkudata, as Lua 5.1's lauxlib.c, with the hks stack inlines.
namespace hkbInternal
{
    struct HksObject
    {
        uint32_t t;
        uint32_t pad;
        void* v;
    };

    struct lua_State
    {
        uint8_t pad0000[0x48];
        HksObject* m_top;     // 0x48
        HksObject* m_base;    // 0x50
    };

    int hksi_lua_isuserdata(lua_State* L, int idx);
    int hksi_lua_getmetatable(lua_State* L, int idx);
    void* hksi_lua_touserdata(lua_State* L, int idx);
    void luaL_getmetatable(lua_State* L, const char* tname);
    int luaL_typerror(lua_State* L, int narg, const char* tname);
    int hks_obj_rawequal(lua_State* L, const HksObject* t1, const HksObject* t2);

    inline const HksObject* hks_stackslot(lua_State* L, int idx, int& invalid)
    {
        const HksObject* o = L->m_top + idx;
        if (o >= L->m_base)
        {
            invalid = 0;
            return o;
        }
        invalid = 1;
        return 0;
    }

    inline int hksi_lua_rawequal(lua_State* L, int idx1, int idx2)
    {
        int bad1, bad2;
        const HksObject* o1 = hks_stackslot(L, idx1, bad1);
        const HksObject* o2 = hks_stackslot(L, idx2, bad2);
        int result = 0;
        if (!bad1 && !bad2)
            result = hks_obj_rawequal(L, o1, o2);
        return result;
    }

    inline void hksi_lua_pop(lua_State* L, int n)
    {
        L->m_top -= n;
    }

    // src: PC_PDB_2019 0x141a0f8d0
    void* luaL_checkudata(lua_State* L, int ud, const char* tname)
    {
        if (hksi_lua_isuserdata(L, ud))
        {
            if (hksi_lua_getmetatable(L, ud))   // does it have a metatable?
            {
                luaL_getmetatable(L, tname);   // get correct metatable
                HksObject* top = L->m_top;
                int equal = hksi_lua_rawequal(L, -1, -2);
                L->m_top = top - 2;   // remove both metatables
                if (equal)   // does it have the correct mt?
                    return hksi_lua_touserdata(L, ud);
            }
        }
        luaL_typerror(L, ud, tname);   // else error
        return 0;   // to avoid warnings
    }
}
}   // namespace ns_hkbInternal_luaL_checkudata

// @f4 0x141a0f9b0
namespace ns_hkbInternal_luaL_error {
// addr: 0x141a0f9b0
// src: reasoned

void hkbInternal_hks_prepareLError(void* self, const char* fmt, const char* extra, char* buf);
void hkbInternal_lua_error(void* self);

void hkbInternal_luaL_error(void* self, const char* fmt, ...)
{
    hkbInternal_hks_prepareLError(self, fmt, 0, (char*)((char**)&fmt + 1));
    hkbInternal_lua_error(self);
}
}   // namespace ns_hkbInternal_luaL_error

// @f4 0x141a0f9f0
namespace ns_hkbInternal_hksi_luaL_error {
namespace hkbInternal
{
    struct lua_State;
    enum HksError { HKS_ERRRUN = -100 };

    namespace hks
    {
        void hksi_prepareLError(lua_State* s, const char* fmt, const char* file, char* args);
    }

    int hksi_hks_error(lua_State* s, HksError error);

    // src: PC_PDB_2019 0x141a0f9f0
    int hksi_luaL_error(lua_State* s, const char* fmt, ...)
    {
        va_list args;
        va_start(args, fmt);
        hks::hksi_prepareLError(s, fmt, 0, args);
        return hksi_hks_error(s, HKS_ERRRUN);
    }
}
}   // namespace ns_hkbInternal_hksi_luaL_error

// @f4 0x141a0fa30
namespace ns_hkbInternal_luaL_getmetafield {
namespace hkbInternal
{
    struct lua_State;
    int hksi_luaL_getmetafield(lua_State* s, int obj, const char* e);

    // src: PC_PDB_2019 0x141a0fa30
    int luaL_getmetafield(lua_State* s, int obj, const char* e)
    {
        return hksi_luaL_getmetafield(s, obj, e);
    }
}
}   // namespace ns_hkbInternal_luaL_getmetafield

// @f4 0x141a0fa40
namespace ns_hkbInternal_hksi_luaL_getmetafield {
// src: PC_PDB_2019 0x141a0fa40
namespace hkbInternal {

struct HksObject {
    uint32_t t;
    uint32_t pad;
    void* value;
};

struct lua_State {
    char unknown00[0x48];
    HksObject* m_top;   // 0x48
    HksObject* m_base;  // 0x50
};

int hksi_lua_getmetatable(lua_State* s, int obj);
void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);
void hks_obj_rawget(lua_State* s, const HksObject* table, const HksObject* key, HksObject* result);

int hksi_luaL_getmetafield(lua_State* s, int obj, const char* e)
{
    if (!hksi_lua_getmetatable(s, obj))
        return 0;
    if (e == 0) {
        HksObject* top = s->m_top;
        top->t = 0;
        s->m_top = top + 1;
    } else {
        hksi_lua_pushlstring(s, e, strlen(e));
    }
    hks_obj_rawget(s, s->m_top - 2, s->m_top - 1, s->m_top - 1);
    const HksObject* field = s->m_top - 1;
    if (field >= s->m_base && (field->t & 0xf) == 0) {
        s->m_top -= 2;
        return 0;
    }
    HksObject* top = s->m_top;
    for (int i = -2; i < 0; ++i)
        top[i] = top[i + 1];
    s->m_top = top - 1;
    return 1;
}

}
}   // namespace ns_hkbInternal_hksi_luaL_getmetafield

// @f4 0x141a0fb10
namespace ns_hkbInternal_luaL_getmetatable {
namespace hkbInternal {

struct HksObject
{
    uint32_t t;
    uint32_t pad;
    void* value;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* alloced;
    HksObject* bottom;
};

namespace hks {

struct HksGlobal
{
    char pad[0x1c8];
    HksObject m_registry;       // 0x1c8
};

}

struct lua_State
{
    char header[0x10];
    hks::HksGlobal* m_global;   // 0x10
    char callStack[0x30];
    ApiStack m_apistack;        // 0x48
};

void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);
HksObject hks_obj_getfield(lua_State* s, HksObject obj, HksObject key);

// src: PC_PDB_2019 0x141a0fb10
void luaL_getmetatable(lua_State* s, const char* tname)
{
    HksObject registry = s->m_global->m_registry;
    if (!tname)
    {
        HksObject* top = s->m_apistack.top;
        top->t = 0;
        s->m_apistack.top = top + 1;
    }
    else
    {
        hksi_lua_pushlstring(s, tname, strlen(tname));
    }
    HksObject* top = s->m_apistack.top;
    HksObject result = hks_obj_getfield(s, registry, top[-1]);
    top = s->m_apistack.top;
    top[-1] = result;
    s->m_apistack.top = top;
}

}
}   // namespace ns_hkbInternal_luaL_getmetatable

// @f4 0x141a0fbb0
namespace ns_hkbInternal_luaL_findtable {
namespace hkbInternal {

struct HksObject {
	uint32_t t;
	uint64_t v;
};

struct ApiStack {
	HksObject* top;
	HksObject* base;
};

struct lua_State {
	uint8_t pad_00[0x48];
	ApiStack m_apistack;
};

void hksi_lua_pushvalue(lua_State* s, int idx);
void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);
void hks_obj_rawget(lua_State* s, const HksObject* table, const HksObject* key, HksObject* dest);
void lua_createtable(lua_State* s, int narr, int nrec);
void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* val);

// src: PDB 1.10.155
const char* luaL_findtable(lua_State* s, int idx, const char* fname, int szhint)
{
	hksi_lua_pushvalue(s, idx);
	const char* e;
	do
	{
		e = strchr(fname, '.');
		if (e == 0)
		{
			e = fname + strlen(fname);
		}
		hksi_lua_pushlstring(s, fname, e - fname);
		hks_obj_rawget(s, s->m_apistack.top - 2, s->m_apistack.top - 1, s->m_apistack.top - 1);
		if (s->m_apistack.top - 1 >= s->m_apistack.base && ((s->m_apistack.top - 1)->t & 0xf) == 0)
		{
			s->m_apistack.top -= 1;
			lua_createtable(s, 0, *e == '.' ? 1 : szhint);
			hksi_lua_pushlstring(s, fname, e - fname);
			HksObject* t0 = s->m_apistack.top;
			*t0++ = t0[-2];
			s->m_apistack.top = t0;
			hks_obj_settable(s, t0 - 4, t0 - 2, t0 - 1);
			s->m_apistack.top -= 2;
		}
		else if (s->m_apistack.top - 1 < s->m_apistack.base || (((s->m_apistack.top - 1)->t & 0xf) != 5 && ((s->m_apistack.top - 1)->t & 0xf) != 0xc))
		{
			s->m_apistack.top -= 2;
			return fname;
		}
		HksObject* __restrict tp = s->m_apistack.top;
		fname = e + 1;
		tp[-2] = tp[-1];
		tp[-1] = tp[0];
		s->m_apistack.top -= 1;
	}
	while (*e == '.');
	return 0;
}

}
}   // namespace ns_hkbInternal_luaL_findtable

// @f4 0x141a0fd30
namespace ns_hkbInternal_luaL_gsub {
extern char* (*imp_strstr)(const char* text, const char* needle);

struct StringStore
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
};

struct StringBuilder
{
    char data[0x200];
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
};

void hkbInternal_luaL_buffinit(StringStore* store, StringBuilder* builder);
void hkbInternal_luaL_addlstring(StringBuilder* builder, const char* text, size_t length);
void hkbInternal_luaL_addstring(StringBuilder* builder, const char* text);
void hkbInternal_luaL_pushresult(StringBuilder* builder);
void* hkbInternal_hks_obj_tolstring(StringStore* store, uint64_t size, uint32_t flags);

void* hkbInternal_luaL_gsub(StringStore* store, const char* text, const char* needle, const char* replacement)
{
    size_t needleLength = strlen(needle);
    const char* found = imp_strstr(text, needle);

    StringBuilder builder;
    hkbInternal_luaL_buffinit(store, &builder);

    const char* current = text;
    while (found != 0 && needleLength != 0)
    {
        hkbInternal_luaL_addlstring(&builder, current, found - current);
        hkbInternal_luaL_addstring(&builder, replacement);
        current = found + needleLength;
        found = imp_strstr(current, needle);
    }
    hkbInternal_luaL_addstring(&builder, current);
    hkbInternal_luaL_pushresult(&builder);

    uint64_t size = store->unk48 - 0x10;
    if (size < store->unk50)
        return 0;
    return hkbInternal_hks_obj_tolstring(store, size, 0);
}
}   // namespace ns_hkbInternal_luaL_gsub

// @f4 0x141a0fe30
namespace ns_hkbInternal_luaL_loadbuffer {
namespace hkbInternal
{
    struct lua_State;
    int hksi_luaL_loadbuffer(lua_State* s, const char* buff, size_t sz, const char* name);

    // src: PC_PDB_2019 0x141a0fe30
    int luaL_loadbuffer(lua_State* s, const char* buff, size_t sz, const char* name)
    {
        return hksi_luaL_loadbuffer(s, buff, sz, name);
    }
}
}   // namespace ns_hkbInternal_luaL_loadbuffer

// @f4 0x141a0fe40
namespace ns_hkbInternal_hksi_luaL_loadbuffer {
extern void hkbInternal_hksi_hksL_loadbuffer(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hkbInternal_hksi_luaL_loadbuffer(int64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4)
{
  hkbInternal_hksi_hksL_loadbuffer((uint64_t)(argument1), (uint64_t)(*(int64_t *)(argument1 + 0x10) + 0x558), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(argument4));
  return;
}
}   // namespace ns_hkbInternal_hksi_luaL_loadbuffer

// @f4 0x141a0fe70
namespace ns_hkbInternal_luaL_loadfile {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x558];
    unsigned char m558; // +0x558
};

void hkbInternal_hksL_loadfile(Object*, void*, void*);

void hkbInternal_luaL_loadfile(Object* apArg1, void* apArg2)
{
    hkbInternal_hksL_loadfile(apArg1, &apArg1->m10->m558, apArg2);
}
}   // namespace ns_hkbInternal_luaL_loadfile

// @f4 0x141a0fe90
namespace ns_hkbInternal_luaL_loadstring {
void hkbInternal_hksi_luaL_loadstring();

void hkbInternal_luaL_loadstring(void)
{
    hkbInternal_hksi_luaL_loadstring();
    return;
}
}   // namespace ns_hkbInternal_luaL_loadstring

// @f4 0x141a0fea0
namespace ns_hkbInternal_hksi_luaL_loadstring {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x558];
    unsigned char m558; // +0x558
};

void hkbInternal_hksi_hksL_loadstring(Object*, void*, void*);

void hkbInternal_hksi_luaL_loadstring(Object* apArg1, void* apArg2)
{
    hkbInternal_hksi_hksL_loadstring(apArg1, &apArg1->m10->m558, apArg2);
}
}   // namespace ns_hkbInternal_hksi_luaL_loadstring

// @f4 0x141a0fec0
namespace ns_hkbInternal_luaL_newmetatable {
namespace hkbInternal
{
struct lua_State;


struct HksObject
{
    unsigned int typeTag;
    union
    {
        void* ptr;
        float number;
        bool boolean;
    } v;
};

namespace hks
{

struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;
};


struct HksGlobal
{
    char unk000[0x1c8];
    HksObject m_registry;
};
}


struct lua_State
{
    char unk00[0x10];
    hks::HksGlobal* m_global;
    char unk18[0x30];
    hks::ApiStack m_apistack;
    char unk68[0xe8 - 0x68];
};

void hksi_lua_pushlstring(lua_State* s, const char* str, unsigned __int64 len);
void hksi_lua_setfield(lua_State* s, int index, const char* k);
HksObject hks_obj_getfield(lua_State* s, HksObject t, HksObject k);
void lua_createtable(lua_State* s, int narr, int nrec);

int luaL_newmetatable(lua_State* s, const char* tname);
}


int hkbInternal::luaL_newmetatable(lua_State* s, const char* tname)
{

    HksObject registry = s->m_global->m_registry;
    if (!tname)
    {
        hks::ApiStack& a = s->m_apistack;
        HksObject* slot = a.top;
        slot->typeTag = 0;
        a.top = slot + 1;
    }
    else
        hksi_lua_pushlstring(s, tname, strlen(tname));
    HksObject result = hks_obj_getfield(s, registry, s->m_apistack.top[-1]);
    HksObject* top = s->m_apistack.top;
    s->m_apistack.top = top - 1;
    top--;
    *top++ = result;
    s->m_apistack.top = top;


    HksObject* value = s->m_apistack.top - 1;
    if (value < s->m_apistack.base || (value->typeTag & 0xf) != 0)
        return 0;
    s->m_apistack.top = value;

    lua_createtable(s, 0, 0);
    HksObject* newTop = s->m_apistack.top;
    newTop[0] = newTop[-1];
    s->m_apistack.top = newTop + 1;
    hksi_lua_setfield(s, -10000, tname);
    return 1;
}
}   // namespace ns_hkbInternal_luaL_newmetatable

// @f4 0x141a0ffd0
namespace ns_hkbInternal_luaL_newstate {
// src: PC_PDB_2019 0x141a0ffd0
// hkbInternal::luaL_newstate

namespace hkbInternal {

class lua_State;

class HksStateSettings
{
public:
    unsigned char m_state[0x88];
};

extern "C" void hkbInternal_HksStateSettings_ctor(HksStateSettings* self);
extern "C" lua_State* hkbInternal_hks_newstate(const HksStateSettings& settings);

lua_State* luaL_newstate();

lua_State* luaL_newstate()
{
    HksStateSettings settings;
    hkbInternal_HksStateSettings_ctor(&settings);
    return hkbInternal_hks_newstate(settings);
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_luaL_newstate

// @f4 0x141a11040
namespace ns_hkbInternal_hks_BreakpointList_Add {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal { namespace hks {

struct Breakpoint
{
    uint8_t unknown000[0x400];
    Breakpoint* unknown400;
    Breakpoint* unknown408;
    uint8_t unknown410[0x10];
    int32_t unknown420;
    uint8_t unknown424[4];
    uint32_t unknown428;
};

struct BreakpointList
{
    Breakpoint* unknown000[128];
    uint8_t unknown400[8];
    Breakpoint* unknown408;
};

}}

void hkbInternal_hks_BreakpointList_Add(hkbInternal::hks::BreakpointList* object, hkbInternal::hks::Breakpoint* breakpoint)
{
    int32_t index = breakpoint->unknown420 % 128;
    hkbInternal::hks::Breakpoint** slot = &object->unknown000[index];
    breakpoint->unknown400 = *slot;
    *slot = breakpoint;
    breakpoint->unknown428 = 1;
    hkbInternal::hks::Breakpoint* next = object->unknown408;
    object->unknown408 = breakpoint;
    breakpoint->unknown408 = next;
}
}   // namespace ns_hkbInternal_hks_BreakpointList_Add

// @f4 0x141a11090
namespace ns_hkbInternal_hks_BreakpointList_Remove {
// src: PC_PDB_2019 0x141a11090
namespace hkbInternal { namespace hks {

class Debugger;

class Breakpoint
{
public:
    char m_data[0x400];
    Breakpoint* m_next;     // +0x400
    char pad408[0x18];
    int m_line;             // +0x420
    void Destroy(Debugger* debugger);
};

class BreakpointList
{
public:
    Breakpoint* m_buckets[128];
    Debugger* m_debugger;   // +0x400
    void Remove(Breakpoint* bp);
private:
    int RemoveFromList(Breakpoint* bp);
};

void BreakpointList::Remove(Breakpoint* bp)
{
    RemoveFromList(bp);
    Breakpoint** bucket = &m_buckets[bp->m_line % 128];
    Breakpoint* prev = 0;
    for (Breakpoint* cur = *bucket; cur; prev = cur, cur = cur->m_next)
    {
        if (cur == bp)
        {
            if (prev)
                prev->m_next = cur->m_next;
            if (*bucket == cur)
                *bucket = cur->m_next;
            cur->Destroy(m_debugger);
            return;
        }
    }
}

} }
}   // namespace ns_hkbInternal_hks_BreakpointList_Remove

// @f4 0x141a11130
namespace ns_hkbInternal_hks_BreakpointList_DeleteAll {
extern void hkbInternal_hks_Breakpoint_Destroy(uint64_t, uint64_t);

void hkbInternal_hks_BreakpointList_DeleteAll(int64_t argument1)
{
  int64_t value1;
  int64_t value2;
  int64_t value3;

  value3 = 0;
  do {
    value2 = *(int64_t *)(argument1 + value3 * 8);
    while (value2 != 0) {
      value1 = *(int64_t *)(value2 + 0x400);
      hkbInternal_hks_Breakpoint_Destroy((uint64_t)(value2), (uint64_t)(*(uint64_t *)(argument1 + 0x400)));
      value2 = value1;
    }
    *(uint64_t *)(argument1 + value3 * 8) = 0;
    value3 = value3 + 1;
  } while (value3 < 0x80);
  *(uint64_t *)(argument1 + 0x408) = 0;
  return;
}
}   // namespace ns_hkbInternal_hks_BreakpointList_DeleteAll

// @f4 0x141a111b0
namespace ns_hkbInternal_hks_BreakpointList_Find {
extern uint64_t hkbInternal_hks_Breakpoint_SameFileAs(uint64_t, uint64_t);

int64_t hkbInternal_hks_BreakpointList_Find(int64_t argument1,uint64_t argument2,uint32_t argument3)
{
  int64_t value1;
  char value2;
  uint32_t value3;

  value3 = argument3 & 0x8000007f;
  if ((int)value3 < 0) {
    value3 = (value3 - 1 | 0xffffff80) + 1;
  }
  value1 = *(int64_t *)(argument1 + (int64_t)(int)value3 * 8);
  while( true ) {
    if (value1 == 0) {
      return 0;
    }
    if ((argument3 == *(uint32_t *)(value1 + 0x420)) &&
       (value2 = (char)hkbInternal_hks_Breakpoint_SameFileAs((uint64_t)(value1), (uint64_t)(argument2)), value2 != '\0')) break;
    value1 = *(int64_t *)(value1 + 0x400);
  }
  return value1;
}
}   // namespace ns_hkbInternal_hks_BreakpointList_Find

// @f4 0x141a11250
namespace ns_hkbInternal_hks_BreakpointList_ValidateContainedBreakpoints {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x400];
    Object3* m400;
    void* m408;
};

struct Object2
{
    uint8_t pad0[0x408];
    void* m408;
    uint8_t pad410[0x14];
    int m424;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16(void*, int);
};

extern "C" int hkbInternal_hks_Breakpoint_containedInMethod(void*, void*);

int hkbInternal_hks_BreakpointList_ValidateContainedBreakpoints(Object* apArg1, unsigned char apArg2, void* apArg3)
{
    int value6 = 0;
    unsigned char value2 = apArg2;
    Object2* value5 = (Object2*)apArg1->m408;
    while (value5 != 0)
    {
        if (hkbInternal_hks_Breakpoint_containedInMethod(value5, apArg3) != 0)
        {
            if (value2 != 0)
            {
                ++value5->m424;
                apArg1->m400->vf16(value5, value2);
                value6 = 1;
            }
            else
            {
                if (value5->m424 > 0)
                {
                    --value5->m424;
                }
                if (value5->m424 > 0)
                {
                    value6 = 1;
                }
                else
                {
                    apArg1->m400->vf16(value5, 0);
                    value6 = 1;
                }
            }
        }
        value5 = (Object2*)value5->m408;
    }
    return value6;
}
}   // namespace ns_hkbInternal_hks_BreakpointList_ValidateContainedBreakpoints

// @f4 0x141a11380
namespace ns_hkbInternal_hks_Method_setName {
extern void hkbInternal_hks_GarbageCollector_writeBarrier(uint64_t, uint64_t);

void hkbInternal_hks_Method_setName(int64_t argument1,int64_t argument2,int64_t argument3)
{
  *(uint64_t *)(*(int64_t *)(argument1 + 0x48) + 0x30) = *(uint64_t *)(argument3 + 8);
  if (*(int *)(argument2 + 0x60) == 1) {
    hkbInternal_hks_GarbageCollector_writeBarrier((uint64_t)(argument2), (uint64_t)(argument1));
    return;
  }
  return;
}
}   // namespace ns_hkbInternal_hks_Method_setName

// @f4 0x141a113b0
namespace ns_hkbInternal_hks_DebugInstance_Poll {
extern void hkbInternal_hks_DebugInstance_SaveStateForDebugging(uint64_t, uint64_t, uint64_t);
extern void hkbInternal_hks_DebugInstance_RestoreStateAfterDebugging(uint64_t, uint64_t);
extern uint64_t hkbInternal_hks_Debugger_OnPoll(uint64_t, uint64_t);
extern void hkbInternal_hks_Debugger_OnPaused(uint64_t, uint64_t);

void hkbInternal_hks_DebugInstance_Poll(int64_t argument1,int64_t argument2,uint64_t argument3,uint64_t *argument4)
{
  int value1;

  if (*(int *)(argument1 + 0x20) == 0) {
    *(int64_t *)(argument1 + 8) = argument2;
    *(uint32_t *)(argument1 + 0x20) = 1;
    *(uint64_t *)(argument1 + 0x48) = argument3;
    value1 = (int)hkbInternal_hks_Debugger_OnPoll((uint64_t)(*(uint64_t *)(argument1 + 0x18)), (uint64_t)(argument1));
    if (value1 != 0) {
      hkbInternal_hks_DebugInstance_SaveStateForDebugging((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument3));
      hkbInternal_hks_Debugger_OnPaused((uint64_t)(*(uint64_t *)(argument1 + 0x18)), (uint64_t)(argument1));
      hkbInternal_hks_DebugInstance_RestoreStateAfterDebugging((uint64_t)(argument1), (uint64_t)(argument2));
      *argument4 = *(uint64_t *)(argument2 + 0x50);
    }
    *(int *)(argument1 + 0x20) = *(int *)(argument1 + 0x20) + -1;
    *(uint64_t *)(argument1 + 8) = 0;
  }
  return;
}
}   // namespace ns_hkbInternal_hks_DebugInstance_Poll

// @f4 0x141a11450
namespace ns_hkbInternal_hks_DebugInstance_SteppingTest {
namespace hkbInternal {
struct lua_State;

namespace hks {

class Debugger {
public:
    enum CallBackActions { Continue, StepInto, StepOut, StepOver };

    char prefix[0x10];
    CallBackActions stepMode;
    int stepDepth;
    lua_State* stepThread;
};

class DebugInstance {
public:
    bool SteppingTest(lua_State* state, int line);

private:
    char prefix[0x18];
    Debugger* debugger;
    char debugState[0x18];
    int stepStartLine;
};

// src: PC_PDB_2019 0x141a11450
bool DebugInstance::SteppingTest(lua_State* state, int line)
{
    switch (debugger->stepMode) {
    case Debugger::StepInto:
        return true;
    case Debugger::StepOut:
        if (debugger->stepDepth <= 0 && (!debugger->stepThread || debugger->stepThread == state))
            return true;
        break;
    case Debugger::StepOver:
        if (debugger->stepDepth <= 0 && (!debugger->stepThread || debugger->stepThread == state) && line != stepStartLine)
            return true;
        break;
    default:
        break;
    }
    return false;
}

}
}
}   // namespace ns_hkbInternal_hks_DebugInstance_SteppingTest

// @f4 0x141a114b0
namespace ns_hkbInternal_hks_DebugInstance_CFunctionCall {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
    int m20; // +0x20
};

void hkbInternal_hks_DebugInstance_SaveStateForDebugging(Object*, void*, void*);
void hkbInternal_hks_DebugInstance_RestoreStateAfterDebugging(Object*, void*);
void hkbInternal_hks_DebugInstance_SteppingCallHandler(Object*, void*, void*, void*);
int hkbInternal_hks_Debugger_OnCFunctionCall(void*, Object*, void*);
void hkbInternal_hks_Debugger_OnPaused(void*, Object*);

void hkbInternal_hks_DebugInstance_CFunctionCall(Object* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if (apArg1->m20 == 0)
    {
        hkbInternal_hks_DebugInstance_SteppingCallHandler(apArg1, apArg2, apArg3, apArg4);
        void* value = apArg1->m18;
        ++apArg1->m20;
        apArg1->m8 = apArg2;
        if ((hkbInternal_hks_Debugger_OnCFunctionCall(value, apArg1, apArg4)) != 0)
        {
            hkbInternal_hks_DebugInstance_SaveStateForDebugging(apArg1, apArg2, apArg3);
            hkbInternal_hks_Debugger_OnPaused(apArg1->m18, apArg1);
            hkbInternal_hks_DebugInstance_RestoreStateAfterDebugging(apArg1, apArg2);
        }
        --apArg1->m20;
        apArg1->m8 = 0;
    }
}
}   // namespace ns_hkbInternal_hks_DebugInstance_CFunctionCall

// @f4 0x141a11560
namespace ns_hkbInternal_hks_DebugInstance_Return {
// src: PC_PDB_2019 0x141a11560

namespace hkbInternal {

namespace hks {

struct ActivationRecord {
    uint8_t data[24];
};

struct CallStack {
    ActivationRecord* m_records;
    ActivationRecord* m_lastrecord;
    ActivationRecord* m_current;
};

} // namespace hks

struct lua_State {
    uint8_t pad_00[0x18];
    hks::CallStack m_callStack;
};

namespace hks {

class Debugger {
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08();
    virtual void vfunc_09();
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual void vfunc_14();
    virtual void vfunc_15();
    virtual void vfunc_16();
    virtual void vfunc_17();
    virtual void vfunc_18();
    virtual int IsActive();

    uint8_t pad_08[0x08];
    int m_stepping;
    int m_stepDepth;
    lua_State* m_stepState;
    int m_callLines[64];
};

class DebugInstance {
public:
    uint8_t pad_00[0x18];
    Debugger* m_owner;
    int m_DebuggerLevel;

    void Return(lua_State* s, bool isYield);
};

void DebugInstance::Return(lua_State* s, bool isYield) {
    if (m_DebuggerLevel != 0) {
        return;
    }
    if (!m_owner->IsActive()) {
        return;
    }
    if (m_owner->m_stepping == 0) {
        return;
    }
    int depth = static_cast<int>(s->m_callStack.m_current - s->m_callStack.m_records);
    if (depth != 0) {
        int idx = (depth - 1) % 64;
        m_owner->m_callLines[idx] = -m_owner->m_callLines[idx];
    }
    if (m_owner->m_stepState == 0 || s == m_owner->m_stepState) {
        --m_owner->m_stepDepth;
        if (m_owner->m_stepDepth < 0 && !isYield) {
            m_owner->m_stepState = 0;
        }
    }
}

} // namespace hks

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_DebugInstance_Return

// @f4 0x141a117d0
namespace ns_hkbInternal_hks_DebugInstance_Assertion {
namespace hkbInternal {

struct hksInstruction;
struct lua_State;

namespace hks {

class CallStack
{
public:
    bool containsAnyLua(lua_State* s) const;

    char pad00[0x30];
};

class Debugger;

class DebugInstance
{
public:
    bool Assertion(lua_State* s, const char* errorMessage);
    void SaveStateForDebugging(lua_State* s, const hksInstruction* pc);
    void RestoreStateAfterDebugging(lua_State* s);

    int m_savedObjects;
    int m_keepAliveObjects;
    lua_State* m_activeState;       // 0x08
    lua_State* m_mainState;         // 0x10
    Debugger* m_owner;              // 0x18
    int m_DebuggerLevel;            // 0x20
};

class Debugger
{
public:
    enum RunMode { RUN_NONE = 0, RUN_STOP = 1 };
    friend class DebugInstance;

    void* vptr;
    const hksInstruction* m_entryPC;    // 0x08
    RunMode m_runMode;                  // 0x10

private:
    void OnLuaAssertion(DebugInstance* instance, const char* message);
};

}

struct lua_State
{
    char pad00[0x18];
    hks::CallStack m_callStack;     // 0x18
};

}

// src: PC_PDB_2019 0x141a117d0
bool hkbInternal::hks::DebugInstance::Assertion(lua_State* s, const char* errorMessage)
{
    if (m_DebuggerLevel == 0)
    {
        if (s->m_callStack.containsAnyLua(s))
        {
            m_DebuggerLevel = 1;
            m_activeState = s;
            SaveStateForDebugging(s, 0);
            m_owner->OnLuaAssertion(this, errorMessage);
            RestoreStateAfterDebugging(s);
            if (m_owner->m_runMode == Debugger::RUN_STOP)
            {
                m_activeState = 0;
                m_DebuggerLevel--;
                return false;
            }
            m_activeState = 0;
            m_DebuggerLevel--;
        }
        return true;
    }
    return false;
}
}   // namespace ns_hkbInternal_hks_DebugInstance_Assertion

// @f4 0x141a11870
namespace ns_hkbInternal_hks_DebugInstance_Exception {
extern uint64_t hkbInternal_hks_CallStack_containsAnyLua(uint64_t);
extern void hkbInternal_hks_DebugInstance_SaveStateForDebugging(uint64_t, uint64_t, uint64_t);
extern void hkbInternal_hks_DebugInstance_RestoreStateAfterDebugging(uint64_t, uint64_t);
extern void hkbInternal_hks_Debugger_OnLuaException(uint64_t, uint64_t, uint32_t, uint64_t);

void hkbInternal_hks_DebugInstance_Exception(int64_t argument1,int64_t argument2,uint32_t argument3,uint64_t argument4)
{
  char value1;

  if (*(int *)(argument1 + 0x20) == 0) {
    value1 = (char)hkbInternal_hks_CallStack_containsAnyLua((uint64_t)(argument2 + 0x18));
    if (value1 != '\0') {
      *(uint32_t *)(argument1 + 0x20) = 1;
      *(int64_t *)(argument1 + 8) = argument2;
      hkbInternal_hks_DebugInstance_SaveStateForDebugging((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(0));
      hkbInternal_hks_Debugger_OnLuaException((uint64_t)(*(uint64_t *)(argument1 + 0x18)), (uint64_t)(argument1), (uint32_t)(argument3), (uint64_t)(argument4));
      hkbInternal_hks_DebugInstance_RestoreStateAfterDebugging((uint64_t)(argument1), (uint64_t)(argument2));
      *(int *)(argument1 + 0x20) = *(int *)(argument1 + 0x20) + -1;
      *(uint64_t *)(argument1 + 8) = 0;
    }
  }
  return;
}
}   // namespace ns_hkbInternal_hks_DebugInstance_Exception

// @f4 0x141a11900
namespace ns_hkbInternal_hks_DebugInstance_SendRuntimeProfileStats {
struct Record
{
    int32_t elapsed0;
    int32_t elapsed1;
    int32_t elapsed2;
    int32_t elapsed3;
    uint64_t marker;
    uint64_t value0;
    uint64_t value1;
};

struct Counters
{
    uint8_t unk00[0x18];
    uint64_t counter0;
    uint64_t counter1;
    uint64_t counter2;
    uint64_t counter3;
    uint8_t unk38[0x18];
    uint32_t value0;
    uint8_t unk54[0x04];
    uint32_t value1;
};

struct Inner
{
    uint8_t unk00[0x18];
    uint64_t marker;
    uint8_t unk20[0x488];
    Counters counters;
};

struct Source
{
    uint8_t unk00[0x10];
    Inner* inner;
};

struct Context
{
    uint8_t unk00[0x08];
    void* current;
    uint8_t unk10[0x08];
    void* callback;
    int32_t guard;
    uint8_t unk24[0x2c];
    int32_t count;
    uint8_t unk54[0x04];
    Record records[30];
};

void hkbInternal_hks_Debugger_OnRuntimeProfileStats(void* callback, Context* context, Record* records);
double hkbInternal_hks_calculateFrequency();

static inline double UnsignedToDouble(uint64_t value)
{
    return (double)value;
}

void hkbInternal_hks_DebugInstance_SendRuntimeProfileStats(Context* context, Source* source)
{
    if (context->guard != 0)
        return;

    context->current = source;

    if (context->count == 30)
    {
        context->guard = 1;
        hkbInternal_hks_Debugger_OnRuntimeProfileStats(context->callback, context, context->records);
        --context->guard;
        context->count = 0;
    }

    Counters* counters = &source->inner->counters;
    double frequency = hkbInternal_hks_calculateFrequency();
    uint64_t first = counters->counter0;
    double scale = 1.0 / frequency;

    context->records[context->count].elapsed0 = (int32_t)(UnsignedToDouble(first) * scale * 1000.0);
    context->records[context->count].elapsed1 = (int32_t)(UnsignedToDouble(counters->counter1) * scale * 1000.0);
    context->records[context->count].elapsed2 = (int32_t)(UnsignedToDouble(counters->counter2) * scale * 1000.0);
    context->records[context->count].elapsed3 = (int32_t)(UnsignedToDouble(counters->counter3) * scale * 1000.0);

    context->records[context->count].marker = source->inner->marker;
    context->records[context->count].value0 = counters->value0;
    context->records[context->count].value1 = counters->value1;

    ++context->count;
    context->current = 0;
}
}   // namespace ns_hkbInternal_hks_DebugInstance_SendRuntimeProfileStats

// @f4 0x141a11a90
namespace ns_hkbInternal_hks_DebugInstance_FileLoadEvent {
struct Holder {
    uint64_t unk00;
    void* value;
    uint64_t unk10;
    void* target;
    int depth;
};

void hkbInternal_hks_Debugger_OnFileLoad(void* target, Holder* holder);

void hkbInternal_hks_DebugInstance_FileLoadEvent(Holder* holder, void* value) {
    int depth = holder->depth;
    if (depth <= 0) {
        holder->value = value;
        holder->depth = depth + 1;
        hkbInternal_hks_Debugger_OnFileLoad(holder->target, holder);
        --holder->depth;
        holder->value = 0;
    }
}
}   // namespace ns_hkbInternal_hks_DebugInstance_FileLoadEvent

// @f4 0x141a11ad0
namespace ns_hkbInternal_hks_DebugInstance_loadNamedString {
extern void hkbInternal_hks_Debugger_OnLoadNamedString(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_DebugInstance_loadNamedString(int64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4, uint64_t argument5,uint64_t argument6,uint64_t argument7)
{
  int *value1;

  *(int *)(argument1 + 0x20) = *(int *)(argument1 + 0x20) + 1;
  if (*(int *)(argument1 + 0x20) == 1) {
    *(uint64_t *)(argument1 + 8) = argument2;
  }
  hkbInternal_hks_Debugger_OnLoadNamedString((uint64_t)(*(uint64_t *)(argument1 + 0x18)), (uint64_t)(argument1), (uint64_t)(argument3), (uint64_t)(argument4), (uint64_t)(argument5), (uint64_t)(argument6), (uint64_t)(argument7));
  value1 = (int *)(argument1 + 0x20);
  *value1 = *value1 + -1;
  if (*value1 == 0) {
    *(uint64_t *)(argument1 + 8) = 0;
  }
  return;
}
}   // namespace ns_hkbInternal_hks_DebugInstance_loadNamedString

// @f4 0x141a11b30
namespace ns_hkbInternal_hks_DebugInstance_Tick {
typedef void (*Callback2V)(uint64_t, uint64_t);

void hkbInternal_hks_DebugInstance_Tick(int64_t argument1,uint64_t argument2)
{
  if (*(int *)(argument1 + 0x20) == 0) {
    *(uint64_t *)(argument1 + 8) = argument2;
    *(uint32_t *)(argument1 + 0x20) = 1;
    ((Callback2V)(*(uint64_t *)(**(int64_t **)(argument1 + 0x18) + 0x18)))((uint64_t)(*(int64_t **)(argument1 + 0x18)), (uint64_t)(argument1));
    *(int *)(argument1 + 0x20) = *(int *)(argument1 + 0x20) + -1;
    *(uint64_t *)(argument1 + 8) = 0;
  }
  return;
}
}   // namespace ns_hkbInternal_hks_DebugInstance_Tick

// @f4 0x141a11b70
namespace ns_hkbInternal_hks_DebugInstance_OnRegister {
struct Handler {
    virtual void unk00(void* arg);
};

struct Dispatcher {
    int64_t unk00;
    void* current;
    int64_t unk10;
    Handler* handler;
    uint32_t depth;
};

void hkbInternal_hks_DebugInstance_OnRegister(Dispatcher* self, void* arg)
{
    ++self->depth;
    self->current = arg;
    self->handler->unk00(self);
    --self->depth;
    self->current = 0;
}
}   // namespace ns_hkbInternal_hks_DebugInstance_OnRegister

// @f4 0x141a11bd0
namespace ns_hkbInternal_hks_DebugInstance_MethodCreated {
struct LuaState { unsigned long long opaque; };
struct Method { unsigned long long opaque; };
struct DebugInstance;

// Debugger virtual interface; the released callback is vtable slot 13 (0x68).
class Debugger {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13(DebugInstance* instance, LuaState* s, Method* method);
};

struct DebugInstance {
    unsigned char pad00[0x18];   // +0x00 .. +0x17
    Debugger* m_owner;           // +0x18
    int m_DebuggerLevel;         // +0x20
};

// src: PC_PDB_2019 0x141a11bd0
void hkbInternal_hks_DebugInstance_MethodCreated(DebugInstance* self, LuaState* s, Method* method)
{
    ++self->m_DebuggerLevel;
    self->m_owner->v13(self, s, method);
    --self->m_DebuggerLevel;
}
}   // namespace ns_hkbInternal_hks_DebugInstance_MethodCreated

// @f4 0x141a11c00
namespace ns_hkbInternal_hks_DebugInstance_MethodReleased {
typedef void (*Callback4V)(uint64_t, uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_DebugInstance_MethodReleased(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  *(int *)(argument1 + 0x20) = *(int *)(argument1 + 0x20) + 1;
  ((Callback4V)(*(uint64_t *)(**(int64_t **)(argument1 + 0x18) + 0x70)))((uint64_t)(*(int64_t **)(argument1 + 0x18)), (uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument3));
  *(int *)(argument1 + 0x20) = *(int *)(argument1 + 0x20) + -1;
  return;
}
}   // namespace ns_hkbInternal_hks_DebugInstance_MethodReleased

// @f4 0x141a11c30
namespace ns_hkbInternal_hks_DebugInstance_DebugPrintEvent {
void hkbInternal_hks_Debugger_OnPrint(void* target, void* source);

struct Waiter
{
    uint64_t unk00;
    void* callback;
    uint64_t unk10;
    void* target;
    uint32_t depth;
};

void hkbInternal_hks_DebugInstance_DebugPrintEvent(Waiter* self, void* callback)
{
    uint32_t oldDepth = self->depth;
    int nested = (oldDepth != 0) ? 1 : 0;

    if (!nested)
        self->callback = callback;

    self->depth = oldDepth + 1;
    hkbInternal_hks_Debugger_OnPrint(self->target, self);
    --self->depth;

    if (!nested)
        self->callback = 0;
}
}   // namespace ns_hkbInternal_hks_DebugInstance_DebugPrintEvent

// @f4 0x141a120a0
namespace ns_hkbInternal_hks_DebugInstance_SaveStateForDebugging {
namespace hkbInternal
{

struct hksInstruction
{
    unsigned int code;
};

struct lua_State;

namespace hks
{

struct CallStack
{
    char* m_records;
    char pad08[8];
    char* m_current;
    char pad18[8];
    const hkbInternal::hksInstruction* m_hook_return_addr;
    int m_hook_level;

    const hkbInternal::hksInstruction* getPC(hkbInternal::lua_State* s, int level) const;
};

struct DebugHook
{
    char pad00[20];
    bool m_inuse;
};

class DebugInstance
{
public:
    char pad00[32];
    int m_DebuggerLevel;
    int stored_Hook_level;
    bool m_clearHook;
    char pad29[7];
    const hkbInternal::hksInstruction* stored_Hook_return_addr;

    // src: PC_PDB_2019 0x141a120a0
    void SaveStateForDebugging(hkbInternal::lua_State* s, const hkbInternal::hksInstruction* PC);
};

}

struct lua_State
{
    char pad00[24];
    hks::CallStack m_callStack;
    char pad48[128];
    hks::DebugHook m_debugHook;
};

namespace hks
{

// src: PC_PDB_2019 0x141a120a0
void DebugInstance::SaveStateForDebugging(hkbInternal::lua_State* s, const hkbInternal::hksInstruction* PC)
{
    hks::CallStack* callStack = &s->m_callStack;
    if (callStack->m_hook_level != -2)
    {
        stored_Hook_return_addr = callStack->m_hook_return_addr;
        stored_Hook_level = callStack->m_hook_level;
        callStack->m_hook_return_addr = 0;
        callStack->m_hook_level = -2;
    }
    if (!s->m_debugHook.m_inuse)
    {
        m_clearHook = true;
        s->m_debugHook.m_inuse = true;
    }
    if (PC == 0)
    {
        __int64 level = (callStack->m_current - callStack->m_records) / 24;
        if ((int)level > -1)
        {
            PC = callStack->getPC(s, (int)level);
        }
    }
    __int64 level = (callStack->m_current - callStack->m_records) / 24;
    callStack->m_hook_return_addr = PC;
    callStack->m_hook_level = (int)level;
    ++m_DebuggerLevel;
}

}
}
}   // namespace ns_hkbInternal_hks_DebugInstance_SaveStateForDebugging

// @f4 0x141a12170
namespace ns_hkbInternal_hks_DebugInstance_RestoreStateAfterDebugging {
extern void hkbInternal_hksi_luaL_unref(uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_DebugInstance_RestoreStateAfterDebugging(uint32_t *argument1,int64_t argument2)
{
  *(uint32_t *)(argument2 + 0x40) = 0xfffffffe;
  *(uint64_t *)(argument2 + 0x38) = 0;
  if (argument1[9] != -2) {
    *(uint64_t *)(argument2 + 0x38) = *(uint64_t *)(argument1 + 0xc);
    *(uint32_t *)(argument2 + 0x40) = argument1[9];
    argument1[9] = 0xfffffffe;
    *(uint64_t *)(argument1 + 0xc) = 0;
  }
  if (*(char *)(argument1 + 10) != '\0') {
    *(uint8_t *)(argument1 + 10) = 0;
    *(uint8_t *)(argument2 + 0xdc) = 0;
  }
  hkbInternal_hksi_luaL_unref((uint64_t)(argument2), (uint64_t)(0xffffd8f0), (uint64_t)(*argument1));
  argument1[8] = argument1[8] + -1;
  *argument1 = 0xfffffffe;
  return;
}
}   // namespace ns_hkbInternal_hks_DebugInstance_RestoreStateAfterDebugging

// @f4 0x141a121e0
namespace ns_hkbInternal_hks_DebugInstance_SteppingCallHandler {
void hkbInternal_hks_DebugInstance_SteppingCallHandler(int64_t argument1,int64_t argument2)
{
  int64_t value1;
  uint32_t value2;

  value2 = (uint32_t)((*(int64_t *)(argument2 + 0x28) - *(int64_t *)(argument2 + 0x18)) / 0x18) &
          0x8000003f;
  if ((int)value2 < 0) {
    value2 = (value2 - 1 | 0xffffffc0) + 1;
  }
  *(uint32_t *)(*(int64_t *)(argument1 + 0x18) + 0x20 + (int64_t)(int)value2 * 4) = 0;
  if (((*(int *)(argument1 + 0x20) == 0) &&
      (value1 = *(int64_t *)(argument1 + 0x18), *(int *)(value1 + 0x10) != 0)) &&
     ((*(int64_t *)(value1 + 0x18) == 0 || (argument2 == *(int64_t *)(value1 + 0x18))))) {
    *(int *)(value1 + 0x14) = *(int *)(value1 + 0x14) + 1;
  }
  return;
}
}   // namespace ns_hkbInternal_hks_DebugInstance_SteppingCallHandler

// @f4 0x141a12260
namespace ns_hkbInternal_hks_DebugInstance_ctor {
namespace hkbInternal {
struct lua_State;
void hksi_lua_createtable(lua_State* L, int narr, int nrec);
int hksi_luaL_ref(lua_State* L, int t);
namespace hks {
class Debugger;
class DebugInstance {
    DebugInstance(Debugger* parent, lua_State* state);
public:
    int m_breakpointsRef;    // 00
    int m_tableRef;          // 04
    void* m_currentFrame;    // 08
    lua_State* m_state;      // 10
    Debugger* m_parent;      // 18
    int m_stepDepth;         // 20
    int m_callbackRef;       // 24
    bool m_paused;           // 28
    void* m_hook;            // 30
    int m_lastLine;          // 38
    int m_lastLinePad;       // 3c
    uint64_t m_unk40, m_unk48;
    int m_unk50;             // 50
};
}}

using namespace hkbInternal;

// src: PC_PDB_2019 0x141a12260
hks::DebugInstance::DebugInstance(Debugger* parent, lua_State* state)
    : m_breakpointsRef(-2), m_currentFrame(0), m_state(state), m_parent(parent), m_stepDepth(0), m_callbackRef(-2), m_paused(false), m_hook(0), m_lastLine(-1), m_unk50(0) {
    hksi_lua_createtable(state, 0, 1);
    m_tableRef = hksi_luaL_ref(state, -10000);
}
}   // namespace ns_hkbInternal_hks_DebugInstance_ctor

// @f4 0x141a122e0
namespace ns_hkbInternal_hks_DebugInstance_dtor {
extern void hkbInternal_hksi_luaL_unref(uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_DebugInstance_dtor(int64_t argument1)
{
  if (*(int64_t *)(argument1 + 0x10) == 0) {
    return;
  }
  hkbInternal_hksi_luaL_unref((uint64_t)(*(int64_t *)(argument1 + 0x10)), (uint64_t)(0xffffd8f0), (uint64_t)(*(uint32_t *)(argument1 + 4)));
  return;
}
}   // namespace ns_hkbInternal_hks_DebugInstance_dtor

// @f4 0x141a12310
namespace ns_hkbInternal_hks_Debugger_Init {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    int m10; // +0x10
    unsigned int m14; // +0x14
    void* m18; // +0x18
    unsigned char m20; // +0x20
    uint8_t pad21[0xff];
    void* m120; // +0x120
    void* m128; // +0x128
    void* m130; // +0x130
    unsigned char m138; // +0x138
    uint8_t pad139[0x40f];
    void* m548; // +0x548
    void* m550; // +0x550
    void* m558; // +0x558
    int m560; // +0x560
};

void hkbInternal_hks_BreakpointList_Init(void*, void*, void*);
void memset_2(void*, int, int);

void hkbInternal_hks_Debugger_Init(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m120 = apArg2;
    apArg1->m128 = apArg3;
    apArg1->m14 = 0xffffffff;
    apArg1->m548 = 0;
    apArg1->m18 = 0;
    apArg1->m558 = 0;
    apArg1->m130 = 0;
    apArg1->m10 = 0;
    apArg1->m560 = 0;
    apArg1->m8 = 0;
    apArg1->m550 = 0;
    hkbInternal_hks_BreakpointList_Init(&apArg1->m138, apArg1, apArg3);
    memset_2(&apArg1->m20, 0, 0x100);
}
}   // namespace ns_hkbInternal_hks_Debugger_Init

// @f4 0x141a12400
namespace ns_hkbInternal_hks_Debugger_UnRegister {
struct Node
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Node* next;
};

struct Owner
{
    virtual void unk00();
    virtual void unk08();

    uint64_t unk08_data[0x548 / 8 - 1];
    Node* head;
};

struct Inner
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

struct Target
{
    uint64_t unk00;
    uint64_t unk08;
    Inner* unk10;
};

void hkbInternal_hks_DebugInstance_dtor(Node* node);
void hkbInternal_hks_Debugger_Allocate(void*,void*,void*,int);

void hkbInternal_hks_Debugger_UnRegister(Owner* owner, Target* target)
{
    owner->unk08();

    Node** link = &owner->head;
    Node* node = *link;
    while (node != 0) {
        if (node == (Node*)target) {
            *link = node->next;
            void* inner = target->unk10;
            void* slot = *(void**)((uint8_t*)inner + 0x10);
            *(uint64_t*)((uint8_t*)slot + 0x498) = 0;
            hkbInternal_hks_DebugInstance_dtor(node);
            hkbInternal_hks_Debugger_Allocate((void*)owner, (void*)node, (void*)0x508, 0);
            return;
        }
        link = &node->next;
        node = node->next;
    }
}
}   // namespace ns_hkbInternal_hks_Debugger_UnRegister

// @f4 0x141a124a0
namespace ns_hkbInternal_hks_Debugger_AddBreakpoint {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x138];
    unsigned char m138; // +0x138
};

struct Object2
{
    uint8_t pad0[0x428];
    int m428; // +0x428
};

void hkbInternal_hks_BreakpointList_Add(void*, void*);

void hkbInternal_hks_Debugger_AddBreakpoint(Object* apArg1, Object2* apArg2)
{
    hkbInternal_hks_BreakpointList_Add(&apArg1->m138, apArg2);
    apArg2->m428 = 2;
}
}   // namespace ns_hkbInternal_hks_Debugger_AddBreakpoint

// @f4 0x141a12540
namespace ns_hkbInternal_hks_Debugger_FindBreakpoint {
struct Object;

struct Object
{
    uint8_t pad0[0x138];
    unsigned char m138; // +0x138
};

void hkbInternal_hks_BreakpointList_Find(void*);

void hkbInternal_hks_Debugger_FindBreakpoint(Object* apArg1)
{
    hkbInternal_hks_BreakpointList_Find(&apArg1->m138);
}
}   // namespace ns_hkbInternal_hks_Debugger_FindBreakpoint

// @f4 0x141a12560
namespace ns_hkbInternal_hks_Debugger_RemoveAllBreakpoints {
struct Object;

struct Object
{
    uint8_t pad0[0x138];
    unsigned char m138; // +0x138
};

void hkbInternal_hks_BreakpointList_DeleteAll(void*);

void hkbInternal_hks_Debugger_RemoveAllBreakpoints(Object* apArg1)
{
    hkbInternal_hks_BreakpointList_DeleteAll(&apArg1->m138);
}
}   // namespace ns_hkbInternal_hks_Debugger_RemoveAllBreakpoints

// @f4 0x141a12580
namespace ns_hkbInternal_hks_Debugger_CountRegisteredStates {
int hkbInternal_hks_Debugger_CountRegisteredStates(int64_t argument1)
{
  int64_t value1;
  int value2;

  value2 = 0;
  for (value1 = *(int64_t *)(argument1 + 0x548); value1 != 0; value1 = *(int64_t *)(value1 + 0x40)) {
    value2 = value2 + 1;
  }
  return value2;
}
}   // namespace ns_hkbInternal_hks_Debugger_CountRegisteredStates

// @f4 0x141a125b0
namespace ns_hkbInternal_hks_Debugger_pushBuildInfo {
namespace hkbInternal {

struct lua_State;

union HksValue {
    int boolean;
    float number;
    void* ptr;
};

struct HksObject {
    unsigned int t;
    unsigned int unk04;
    HksValue v;
};

struct lua_State {
    uint8_t unk00[0x48];
    HksObject* top;
};

void hksi_lua_createtable(lua_State* s, int narr, int nrec);
void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);
void hksi_lua_setfield(lua_State* s, int index, const char* k);

static __forceinline void hksi_lua_pushnumber_inline(lua_State* s, float n) {
    HksObject* top = s->top;
    top->v.number = n;
    top->t = 3;
    s->top = top + 1;
}

static __forceinline void hksi_lua_pushboolean_inline(lua_State* s, int b) {
    HksObject* top = s->top;
    top->v.boolean = b;
    top->t = 1;
    s->top = top + 1;
}

namespace hks {

struct Debugger {
    static void pushBuildInfo(lua_State* s);
};

// src: PC_PDB_2019 0x141a125b0
void Debugger::pushBuildInfo(lua_State* s) {
    hksi_lua_createtable(s, 0, 0);

    hksi_lua_pushlstring(s, "win64", 5);
    hksi_lua_setfield(s, -2, "Platform");

    hksi_lua_pushnumber_inline(s, 1.0f);
    hksi_lua_setfield(s, -2, "Endianness");

    hksi_lua_pushboolean_inline(s, 0);
    hksi_lua_setfield(s, -2, "Hks Number Integral");

    hksi_lua_pushnumber_inline(s, 8.0f);
    hksi_lua_setfield(s, -2, "void*");

    hksi_lua_pushnumber_inline(s, 4.0f);
    hksi_lua_setfield(s, -2, "HksNumber");

    hksi_lua_pushnumber_inline(s, 4.0f);
    hksi_lua_setfield(s, -2, "HksInteger");

    hksi_lua_pushnumber_inline(s, 16.0f);
    hksi_lua_setfield(s, -2, "HksObject");

    hksi_lua_pushnumber_inline(s, 4.0f);
    hksi_lua_setfield(s, -2, "hksInstruction");

    hksi_lua_pushnumber_inline(s, 8.0f);
    hksi_lua_setfield(s, -2, "HksValue");

    hksi_lua_pushlstring(s, "release", 7);
    hksi_lua_setfield(s, -2, "Build Config");

    hksi_lua_pushlstring(s, "$release", 8);
    hksi_lua_setfield(s, -2, "HKS_VERSION");

    hksi_lua_pushlstring(s, "$build", 6);
    hksi_lua_setfield(s, -2, "HKS_BUILDNO");

    hksi_lua_pushboolean_inline(s, 0);
    hksi_lua_setfield(s, -2, "HKS_SELF");

    hksi_lua_pushboolean_inline(s, 0);
    hksi_lua_setfield(s, -2, "HKS_UI64API");

    hksi_lua_pushboolean_inline(s, 0);
    hksi_lua_setfield(s, -2, "HKS_WITHDOUBLES");

    hksi_lua_pushboolean_inline(s, 1);
    hksi_lua_setfield(s, -2, "HKS_LUAPLUS");

    hksi_lua_pushboolean_inline(s, 1);
    hksi_lua_setfield(s, -2, "LUA_COMPAT_VARARG");

    hksi_lua_pushboolean_inline(s, 0);
    hksi_lua_setfield(s, -2, "HKS_INSTRUCTION_PROFILE");

    hksi_lua_pushboolean_inline(s, 0);
    hksi_lua_setfield(s, -2, "HKS_INSTRUCTION_DISPATCH_PROFILE");

    hksi_lua_pushboolean_inline(s, 1);
    hksi_lua_setfield(s, -2, "HKS_GETGLOBAL_MEMOIZATION");

    hksi_lua_pushboolean_inline(s, 0);
    hksi_lua_setfield(s, -2, "HKS_WITHASSERTS");

    hksi_lua_pushboolean_inline(s, 0);
    hksi_lua_setfield(s, -2, "HKS_ASSERT_OPCODES");

    hksi_lua_pushboolean_inline(s, 0);
    hksi_lua_setfield(s, -2, "HKS_WITHAPIASSERTS");

    hksi_lua_pushboolean_inline(s, 1);
    hksi_lua_setfield(s, -2, "HKS_STRUCTURE_EXTENSION_ON");

    hksi_lua_pushboolean_inline(s, 0);
    hksi_lua_setfield(s, -2, "HKS_DEBUG_HOOKS");

    hksi_lua_pushboolean_inline(s, 0);
    hksi_lua_setfield(s, -2, "HKS_DEBUGGER");

    hksi_lua_pushboolean_inline(s, 0);
    hksi_lua_setfield(s, -2, "HKS_SCRUB_MEMORY");

    hksi_lua_pushboolean_inline(s, 0);
    hksi_lua_setfield(s, -2, "HKS_SCRIPT_PROFILER");

    hksi_lua_pushboolean_inline(s, 0);
    hksi_lua_setfield(s, -2, "HKS_RUNTIME_PROFILER");

    hksi_lua_pushboolean_inline(s, 0);
    hksi_lua_setfield(s, -2, "HKS_PROFILER");

    hksi_lua_pushboolean_inline(s, 0);
    hksi_lua_setfield(s, -2, "HKS_HEAP_ASSERTIONS");
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_Debugger_pushBuildInfo

// @f4 0x141a12ac0
namespace ns_hkbInternal_hks_Debugger_Allocate {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal { namespace hks {

struct Debugger
{
    uint8_t unknown000[0x120];
    void* (*unknown120)(void*, void*, uint64_t, uint64_t);
    void* unknown128;
    uint64_t unknown130;
};

}}

void* hkbInternal_hks_Debugger_Allocate(hkbInternal::hks::Debugger* object, void* memory, uint64_t second, uint64_t third)
{
    object->unknown130 += third - second;
    return object->unknown120(object->unknown128, memory, second, third);
}
}   // namespace ns_hkbInternal_hks_Debugger_Allocate

// @f4 0x141a12af0
namespace ns_hkbInternal_hks_Debugger_Release {
void hkbInternal_hks_Debugger_RemoveAllBreakpoints();

void hkbInternal_hks_Debugger_Release(void)
{
    hkbInternal_hks_Debugger_RemoveAllBreakpoints();
    return;
}
}   // namespace ns_hkbInternal_hks_Debugger_Release

// @f4 0x141a12b00
namespace ns_hkbInternal_hks_Debugger_OnLoadNamedString {
class IForwarder
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Forward(void* a0, void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, int a7);
};

void hkbInternal_hks_Debugger_OnLoadNamedString(void* pThis, void* a0, void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, int a7)
{
    ((IForwarder*)pThis)->Forward(a0, a1, a2, a3, a4, a5, a6, a7);
}
}   // namespace ns_hkbInternal_hks_Debugger_OnLoadNamedString

// @f4 0x141a12b10
namespace ns_hkbInternal_hks_Debugger_OnFileLoad {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
};


void hkbInternal_hks_Debugger_OnFileLoad(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s4();
    return;
}
}   // namespace ns_hkbInternal_hks_Debugger_OnFileLoad

// @f4 0x141a12b20
namespace ns_hkbInternal_hks_Debugger_OnPrint {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual unsigned char vf6();
};


int hkbInternal_hks_Debugger_OnPrint(Object* apArg1)
{
    return apArg1->vf6();
}
}   // namespace ns_hkbInternal_hks_Debugger_OnPrint

// @f4 0x141a12b40
namespace ns_hkbInternal_hks_Debugger_OnPoll {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual unsigned char vf2();
};


int hkbInternal_hks_Debugger_OnPoll(Object* apArg1)
{
    return apArg1->vf2();
}
}   // namespace ns_hkbInternal_hks_Debugger_OnPoll

// @f4 0x141a12c30
namespace ns_hkbInternal_hks_Debugger_OnPaused {
// Havok Script (hks) debugger: the private hook the interpreter calls when a state paused. The hks types are not in
// the shared headers yet; the stand-ins below carry the offsets the code needs.

namespace hkbInternal
{
struct hksInstruction;
struct lua_State;

// Debug information about one active function (filled by hksi_lua_getinfo).
struct lua_Debug
{
    int event;                 // 0x00
    const char* name;          // 0x08
    const char* namewhat;      // 0x10
    const char* what;          // 0x18
    const char* source;        // 0x20
    int currentline;           // 0x28
    int nups;                  // 0x2C
    int nparams;               // 0x30
    int ishksfunc;             // 0x34
    int linedefined;           // 0x38
    int lastlinedefined;       // 0x3C
    char short_src[512];       // 0x40
    int callstack_level;       // 0x240
    int is_tail_call;          // 0x244
};

int hksi_lua_getstack(lua_State* s, int level, lua_Debug* ar);
int hksi_lua_getinfo(lua_State* s, const char* what, lua_Debug* ar);

namespace hks
{
class Debugger;
class DebugInstance;

// The interpreter's call stack: 24-byte records from m_records up to m_current.
class CallStack
{
public:
    struct ActivationRecord
    {
        void* m_base;
        const hksInstruction* m_returnAddress;
        int m_tailCallDepth;
        int m_numVarargs;
    };

    const hksInstruction* getPC(lua_State* s, int level) const;
    ptrdiff_t getLevel() const { return m_current - m_records; }

    ActivationRecord* m_records;   // 0x00
    ActivationRecord* m_last;      // 0x08
    ActivationRecord* m_current;   // 0x10
};
}

struct lua_State
{
    char m_pad0[0x18];
    hks::CallStack m_callStack;    // 0x18
};

namespace hks
{
class DebugInstance
{
public:
    int m_savedObjects;            // 0x00
    int m_keepAliveObjects;        // 0x04
    lua_State* m_activeState;      // 0x08
    lua_State* m_mainState;        // 0x10
    Debugger* m_owner;             // 0x18
};

class Debugger
{
public:
    enum CallBackActions { CALLBACK_CONTINUE };

    virtual ~Debugger();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual CallBackActions OnPausedCallback(DebugInstance* instance, const char* source, int line);  // 0x38
    virtual void unk48();
    virtual void unk50();
    virtual CallBackActions OnException(DebugInstance* instance, const char* source, int line, int errorCode, const char* errorMessage);  // 0x58

    const hksInstruction* m_entryPC;   // 0x08

private:
    void HandleCallBackAction(DebugInstance* instance, CallBackActions action);
    void OnPaused(DebugInstance* instance);
};

// Records the entry pc for the duration of a callback if none is recorded yet; Restore() clears it again.
// Q14: the scope is closed by an explicit Restore() call: a destructor would need an exception frame here.
class Debugger_manageEntryPC
{
public:
    Debugger_manageEntryPC(Debugger* debugger, lua_State* s);
    void Restore();
    Debugger* m_debugger;
};

Debugger_manageEntryPC::Debugger_manageEntryPC(Debugger* debugger, lua_State* s)
{
    if (!debugger->m_entryPC)
    {
        m_debugger = debugger;
        const hksInstruction* pc = 0;
        // Q14: the level is kept as a 64-bit value and cut to int where it is used; an int variable
        // puts the call-stack difference in another register.
        ptrdiff_t level = s->m_callStack.getLevel();
        if ((int)level >= 0)
            pc = s->m_callStack.getPC(s, (int)level);
        debugger->m_entryPC = pc == 0 ? (const hksInstruction*)-1 : pc;
    }
    else
    {
        m_debugger = 0;
    }
}

void Debugger_manageEntryPC::Restore()
{
    if (m_debugger)
        m_debugger->m_entryPC = 0;
}

// src: PC_PDB_2019 0x141a12c30
void Debugger::OnPaused(DebugInstance* instance)
{
    lua_State* s = instance->m_activeState;
    // Q14: the scope is handed the member expression, not the local.
    Debugger_manageEntryPC scope(this, instance->m_activeState);
    lua_Debug record;
    hksi_lua_getstack(s, 0, &record);
    hksi_lua_getinfo(s, "nSlu", &record);
    HandleCallBackAction(instance, OnPausedCallback(instance, record.short_src, record.currentline));
    scope.Restore();
}
}
}
}   // namespace ns_hkbInternal_hks_Debugger_OnPaused

// @f4 0x141a12d20
namespace ns_hkbInternal_hks_Debugger_OnStepping {
// Havok Script (hks) debugger: private hook invoked by the interpreter while stepping.
// The hks types are not in the shared headers yet; the stand-ins below carry the offsets the code needs.

namespace hkbInternal
{
struct hksInstruction;
struct lua_State;

// Debug information about one active function (filled by hksi_lua_getinfo).
struct lua_Debug
{
    int event;                 // 0x00
    const char* name;          // 0x08
    const char* namewhat;      // 0x10
    const char* what;          // 0x18
    const char* source;        // 0x20
    int currentline;           // 0x28
    int nups;                  // 0x2C
    int nparams;               // 0x30
    int ishksfunc;             // 0x34
    int linedefined;           // 0x38
    int lastlinedefined;       // 0x3C
    char short_src[512];       // 0x40
    int callstack_level;       // 0x240
    int is_tail_call;          // 0x244
};

int hksi_lua_getstack(lua_State* s, int level, lua_Debug* ar);
int hksi_lua_getinfo(lua_State* s, const char* what, lua_Debug* ar);

namespace hks
{
class Debugger;
class DebugInstance;

// The interpreter's call stack: 24-byte records from m_records up to m_current.
class CallStack
{
public:
    struct ActivationRecord
    {
        void* m_base;
        const hksInstruction* m_returnAddress;
        int m_tailCallDepth;
        int m_numVarargs;
    };

    const hksInstruction* getPC(lua_State* s, int level) const;
    ptrdiff_t getLevel() const { return m_current - m_records; }

    ActivationRecord* m_records;   // 0x00
    ActivationRecord* m_last;      // 0x08
    ActivationRecord* m_current;   // 0x10
};
}

struct lua_State
{
    char m_pad0[0x18];
    hks::CallStack m_callStack;    // 0x18
};

namespace hks
{
class DebugInstance
{
public:
    int m_savedObjects;            // 0x00
    int m_keepAliveObjects;        // 0x04
    lua_State* m_activeState;      // 0x08
    lua_State* m_mainState;        // 0x10
    Debugger* m_owner;             // 0x18
};

class Debugger
{
public:
    enum CallBackActions { CALLBACK_CONTINUE };

    virtual ~Debugger();
    virtual void OnBreakpointHit();
    virtual void OnBreakpointAdded();
    virtual void OnBreakpointRemoved();
    virtual void OnDebugInstanceCreated();
    virtual void OnDebugInstanceDestroyed();
    virtual void OnStateChanged();
    virtual CallBackActions OnPausedCallback(DebugInstance* instance, const char* source, int line);    // 0x38
    virtual CallBackActions OnSteppingCallback(DebugInstance* instance, const char* source, int line);  // 0x40
    virtual void OnScriptLoaded();
    virtual void OnScriptUnloaded();
    virtual CallBackActions OnException(DebugInstance* instance, const char* source, int line, int errorCode, const char* errorMessage);  // 0x58

    const hksInstruction* m_entryPC;   // 0x08

private:
    void HandleCallBackAction(DebugInstance* instance, CallBackActions action);
    void OnStepping(DebugInstance* instance);
};

// Records the entry pc for the duration of a callback if none is recorded yet; Restore() clears it again.
// Q14: the scope is closed by an explicit Restore() call: a destructor would need an exception frame here.
class Debugger_manageEntryPC
{
public:
    Debugger_manageEntryPC(Debugger* debugger, lua_State* s);
    void Restore();
    Debugger* m_debugger;
};

Debugger_manageEntryPC::Debugger_manageEntryPC(Debugger* debugger, lua_State* s)
{
    if (!debugger->m_entryPC)
    {
        m_debugger = debugger;
        const hksInstruction* pc = 0;
        // Q14: the level is kept as a 64-bit value and cut to int where it is used; an int variable
        // puts the call-stack difference in another register.
        ptrdiff_t level = s->m_callStack.getLevel();
        if ((int)level >= 0)
            pc = s->m_callStack.getPC(s, (int)level);
        debugger->m_entryPC = pc == 0 ? (const hksInstruction*)-1 : pc;
    }
    else
    {
        m_debugger = 0;
    }
}

void Debugger_manageEntryPC::Restore()
{
    if (m_debugger)
        m_debugger->m_entryPC = 0;
}

// src: PC_PDB_2019 0x141a12d20
void Debugger::OnStepping(DebugInstance* instance)
{
    lua_State* s = instance->m_activeState;
    // Q14: the scope is handed the member expression, not the local.
    Debugger_manageEntryPC scope(this, instance->m_activeState);
    lua_Debug record;
    hksi_lua_getstack(s, 0, &record);
    hksi_lua_getinfo(s, "nSlu", &record);
    HandleCallBackAction(instance, OnSteppingCallback(instance, record.short_src, record.currentline));
    scope.Restore();
}
}
}
}   // namespace ns_hkbInternal_hks_Debugger_OnStepping

// @f4 0x141a12e10
namespace ns_hkbInternal_hks_Debugger_OnBreakpoint {
namespace hkbInternal {
struct lua_State;
int hksi_lua_toboolean(lua_State* state, int index);

struct hksInstruction {
	unsigned int code;
};

struct HksObject {
	unsigned int t;
	unsigned int reserved;
	unsigned __int64 value;
};

namespace hks {
struct ActivationRecord {
	HksObject* m_base;
	const hksInstruction* m_returnAddress;
	short m_tailCallDepth;
	short m_numVarargs;
	int m_numExpectedReturns;
};

struct CallStack {
	ActivationRecord* m_records;
	ActivationRecord* m_lastrecord;
	ActivationRecord* m_current;
	const hksInstruction* m_current_lua_pc;
	const hksInstruction* m_hook_return_addr;
	int m_hook_level;
	const hksInstruction* getPC(lua_State* state, int index) const;
};

struct ApiStack {
	HksObject* top;
	HksObject* base;
	HksObject* alloc_top;
	HksObject* bottom;
};
}

struct lua_State {
	unsigned char reserved[0x18];
	hks::CallStack m_callStack;
	hks::ApiStack m_apistack;
};

// src: PC_PDB_2019 0x141a526e0
inline void hksi_lua_pop(lua_State* state, int count)
{
	state->m_apistack.top -= count;
}

namespace hks {
class DebugInstance;
class Breakpoint;
class cclosure;

class Debugger {
	public:
	enum CallBackActions { ACTION_CONTINUE = 0 };

	const hksInstruction* m_entryPC;
	virtual void OnRegisterCallBack(DebugInstance* instance) = 0;
	virtual void OnUnRegisterCallBack(DebugInstance* instance) = 0;
	virtual bool OnPollCallback(DebugInstance* instance) = 0;
	virtual void OnTick(DebugInstance* instance) = 0;
	virtual void OnFileLoadCallback(DebugInstance* instance, const char* fileName) = 0;
	virtual void OnLoadNamedStringCallback(DebugInstance* instance, const char* name, unsigned __int64 length,
		const char* source, char* destination, unsigned __int64 destinationLength) = 0;
	virtual bool OnPrintCallBack(DebugInstance* instance, int value) = 0;
	virtual CallBackActions OnPausedCallBack(DebugInstance* instance, const char* fileName, int line) = 0;
	virtual CallBackActions OnSteppingCallBack(DebugInstance* instance, const char* fileName, int line) = 0;
	virtual bool OnCFunctionCallBack(DebugInstance* instance, const cclosure* function) = 0;
	virtual CallBackActions OnBreakpointCallBack(DebugInstance* instance, const Breakpoint* breakpoint) = 0;

	private:
	int OnBreakpoint(DebugInstance* instance, Breakpoint* bp);
	void HandleCallBackAction(DebugInstance* instance, CallBackActions action);
};

class DebugInstance {
	public:
	int m_savedObjects;
	int m_keepAliveObjects;
	lua_State* m_activeState;
	int Evaluate(const char* expression, int& numRets, int, int);
};

class Breakpoint {
	public:
	char m_file[512];
	char m_expression[512];
	Breakpoint* m_next;
	Breakpoint* m_nextInChain;
	lua_State* m_coroutine;
	int m_targetHitCount;
	int m_hitCount;
	int m_line;
	int m_refCount;
	int m_bpState;
	int m_hitCountExpression;
	int hitCountMatch();

	bool recordHit()
	{
		++m_hitCount;
		return hitCountMatch() != 0;
	}

	const char* expression() const
	{
		const char* condition = m_expression;
		if (!m_expression[0])
			condition = nullptr;
		return condition;
	}
};

// src: PC_PDB_2019 0x141a487c0
class Debugger_manageEntryPC {
	Debugger* debugger;

public:
	Debugger_manageEntryPC(Debugger* owner, lua_State* activeState)
	{
		if (!owner->m_entryPC) {
			debugger = owner;
			const hksInstruction* pc = nullptr;
			CallStack* callStack = &activeState->m_callStack;
			const int level = static_cast<int>(callStack->m_current - callStack->m_records);
			if (level >= 0)
				pc = callStack->getPC(activeState, level);
			owner->m_entryPC = pc == nullptr ? reinterpret_cast<const hksInstruction*>(-1LL) : pc;
		} else {
			debugger = nullptr;
		}
	}

	// Q14: Explicit cleanup keeps the default /EHsc build free of an unwind frame.
	void restore()
	{
		if (debugger)
			debugger->m_entryPC = nullptr;
	}
};

// src: PC_PDB_2019 0x141a12e10
int Debugger::OnBreakpoint(DebugInstance* instance, Breakpoint* bp)
{
	Debugger_manageEntryPC entryPC(this, instance->m_activeState);
	lua_State* coroutine = bp->m_coroutine;
	int result = 0;
	if (coroutine == nullptr || coroutine == instance->m_activeState) {
		bool shouldHit = !bp->expression();
		if (!shouldHit) {
			int status;
			int numRets;
			// Q14: Limit the output reference's lifetime to Evaluate.
			{
				int count;
				status = instance->Evaluate(bp->expression(), count, 0, 0);
				numRets = count;
			}
			if (status == 0 && numRets >= 1)
				shouldHit = hksi_lua_toboolean(instance->m_activeState, -numRets) != 0;
			hksi_lua_pop(instance->m_activeState, numRets);
		}
		if (shouldHit && bp->recordHit()) {
			CallBackActions action = OnBreakpointCallBack(instance, bp);
			HandleCallBackAction(instance, action);
			result = 1;
		}
	}
	entryPC.restore();
	return result;
}
}
}
}   // namespace ns_hkbInternal_hks_Debugger_OnBreakpoint

// @f4 0x141a12f90
namespace ns_hkbInternal_hks_Debugger_OnLuaException {
namespace hkbInternal
{
struct hksInstruction;
struct lua_State;

// Debug information about one active function (filled by hksi_lua_getinfo).
struct lua_Debug
{
    int event;                 // 0x00
    const char* name;          // 0x08
    const char* namewhat;      // 0x10
    const char* what;          // 0x18
    const char* source;        // 0x20
    int currentline;           // 0x28
    int nups;                  // 0x2C
    int nparams;               // 0x30
    int ishksfunc;             // 0x34
    int linedefined;           // 0x38
    int lastlinedefined;       // 0x3C
    char short_src[512];       // 0x40
    int callstack_level;       // 0x240
    int is_tail_call;          // 0x244
};

int hksi_lua_getstack(lua_State* s, int level, lua_Debug* ar);
int hksi_lua_getinfo(lua_State* s, const char* what, lua_Debug* ar);

namespace hks
{
class Debugger;
class DebugInstance;

// The interpreter's call stack: 24-byte records from m_records up to m_current.
class CallStack
{
public:
    struct ActivationRecord
    {
        void* m_base;
        const hksInstruction* m_returnAddress;
        int m_tailCallDepth;
        int m_numVarargs;
    };

    const hksInstruction* getPC(lua_State* s, int level) const;
    int getLevel() const { return (int)(m_current - m_records); }

    ActivationRecord* m_records;   // 0x00
    ActivationRecord* m_last;      // 0x08
    ActivationRecord* m_current;   // 0x10
};
}

struct lua_State
{
    char m_pad0[0x18];
    hks::CallStack m_callStack;    // 0x18
};

namespace hks
{
class DebugInstance
{
public:
    int m_savedObjects;            // 0x00
    int m_keepAliveObjects;        // 0x04
    lua_State* m_activeState;      // 0x08
    lua_State* m_mainState;        // 0x10
    Debugger* m_owner;             // 0x18
};

class Debugger
{
public:
    enum RunMode { RUN_MODE_RUN };
    enum CallBackActions { CALLBACK_CONTINUE };

    virtual ~Debugger();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual CallBackActions OnException(DebugInstance* instance, const char* source, int line, int errorCode, const char* errorMessage);  // 0x58

private:
    // Records the entry pc for the duration of a callback if none is recorded yet.
    class EntryPCScope
    {
    public:
        EntryPCScope(Debugger* debugger, lua_State* s)
        {
            if (!debugger->m_entryPC)
            {
                m_debugger = debugger;
                const hksInstruction* pc = 0;
                int level = s->m_callStack.getLevel();
                if (level >= 0)
                    pc = s->m_callStack.getPC(s, level);
                debugger->m_entryPC = pc == 0 ? (const hksInstruction*)-1 : pc;
            }
            else
            {
                m_debugger = 0;
            }
        }
        void Restore()
        {
            if (m_debugger)
                m_debugger->m_entryPC = 0;
        }
        Debugger* m_debugger;
    };

    void HandleCallBackAction(DebugInstance* instance, CallBackActions action);
    void OnLuaException(DebugInstance* instance, int errorCode, const char* errorMessage);

    const hksInstruction* m_entryPC;   // 0x08
};

// src: PC_PDB_2019 0x141a12f90
void Debugger::OnLuaException(DebugInstance* instance, int errorCode, const char* errorMessage)
{
    lua_State* s = instance->m_activeState;
    EntryPCScope scope(this, s);
    lua_Debug record;
    hksi_lua_getstack(s, 0, &record);
    hksi_lua_getinfo(s, "nSlu", &record);
    HandleCallBackAction(instance, OnException(instance, record.short_src, record.currentline, errorCode, errorMessage));
    scope.Restore();
}
}
}
}   // namespace ns_hkbInternal_hks_Debugger_OnLuaException

// @f4 0x141a15010
namespace ns_hkbInternal_LuaPlus_LuaState_DumpGlobals_char_u_int_u_int {
struct Object;

struct Ctx {
    uint8_t data[0x20];
};

void hkbInternal_LuaPlus_LuaStateOutFile_ctor_void(Ctx* ctx);
bool hkbInternal_LuaPlus_LuaStateOutFile_Open(Object*, void*, void*);
bool hkbInternal_LuaPlus_LuaState_DumpGlobals_hkbInternal_LuaPlus_LuaStateOutFile_u_int_u_int(void* owner, Ctx* ctx, uint32_t a, uint32_t b);
void hkbInternal_LuaPlus_LuaStateOutFile_dtor(Ctx* ctx);

bool hkbInternal_LuaPlus_LuaState_DumpGlobals_char_u_int_u_int(void* owner, void* arg, uint32_t a, uint32_t b)
{
    Ctx ctx;
    hkbInternal_LuaPlus_LuaStateOutFile_ctor_void(&ctx);

    bool result;
    if (!hkbInternal_LuaPlus_LuaStateOutFile_Open(reinterpret_cast<Object*>(&ctx), owner, arg))
        result = false;
    else
        result = hkbInternal_LuaPlus_LuaState_DumpGlobals_hkbInternal_LuaPlus_LuaStateOutFile_u_int_u_int(owner, &ctx, a, b);

    hkbInternal_LuaPlus_LuaStateOutFile_dtor(&ctx);
    return result;
}
}   // namespace ns_hkbInternal_LuaPlus_LuaState_DumpGlobals_char_u_int_u_int

// @f4 0x141a15090
namespace ns_hkbInternal_LuaPlus_LuaState_DumpGlobals_hkbInternal_LuaPlus_LuaStateOutFile_u_int_u_int {
int hkbInternal_LuaPlus_LuaState_Equal(__int64, __int64, __int64);
void hkbInternal_LuaPlus_LuaState_DumpObject(__int64, __int64, __int64, __int64, int, int, int);
void hkbInternal_LuaPlus_LuaObject_ctor_hkbInternal_LuaPlus_LuaState(__int64, __int64);
void hkbInternal_LuaPlus_LuaObject_ctor_hkbInternal_LuaPlus_LuaStackObject(__int64, __int64);
void hkbInternal_LuaPlus_LuaObject_ctor_hkbInternal_LuaPlus_LuaObject(__int64, __int64);
unsigned char hkbInternal_LuaPlus_LuaObject_dtor(__int64);
void hkbInternal_LuaPlus_LuaObject_AssignNil(__int64, __int64);
void hkbInternal_LuaPlus_LuaTableIterator_Next(__int64);

unsigned char hkbInternal_LuaPlus_LuaState_DumpGlobals_hkbInternal_LuaPlus_LuaStateOutFile_u_int_u_int(__int64 value, __int64 value2, int value3, int value4)
{
    struct Locals {
        __int64 first;
        int second;
        int third;
        __int64 fourth;
        __int64 fifth;
        __int64 sixth;
        __int64 seventh;
        __int64 eighth;
        __int64 ninth;
        __int64 tenth;
        __int64 eleventh;
        __int64 twelfth;
        __int64 item13;
        __int64 item14;
        __int64 item15;
        __int64 item16;
        __int64 item17;
        __int64 item18;
        __int64 item19;
        __int64 item20;
        __int64 item21;
        __int64 item22;
        __int64 item23;
        __int64 item24;
        unsigned char item25;
        char item26;
        char item27;
        char item28;
        int item29;
    } locals;
    locals.first = value;
    __int64 value5 = (__int64)&locals;
    __int64 value6 = (__int64)&locals.fourth;
    locals.second = -10002;
    hkbInternal_LuaPlus_LuaObject_ctor_hkbInternal_LuaPlus_LuaStackObject(value6, value5);
    hkbInternal_LuaPlus_LuaObject_ctor_hkbInternal_LuaPlus_LuaObject((__int64)&locals.tenth, (__int64)&locals.fourth);
    hkbInternal_LuaPlus_LuaObject_ctor_hkbInternal_LuaPlus_LuaState((__int64)&locals.item15, (__int64)locals.fourth);
    hkbInternal_LuaPlus_LuaObject_ctor_hkbInternal_LuaPlus_LuaState((__int64)&locals.item20, (__int64)locals.fourth);
    __int64 value7 = locals.tenth;
    __int64 value8 = (__int64)&locals.item15;
    locals.item25 = 0;
    hkbInternal_LuaPlus_LuaObject_AssignNil(value8, value7);
    hkbInternal_LuaPlus_LuaTableIterator_Next((__int64)&locals.tenth);
    if (locals.item25 != 0) {
        do {
            if ((unsigned int)hkbInternal_LuaPlus_LuaState_Equal((__int64)locals.item20, (__int64)&locals.item20, (__int64)&locals.fourth) == 0) {
                hkbInternal_LuaPlus_LuaState_DumpObject(value, value2, (__int64)&locals.item15, (__int64)&locals.item20, (unsigned int)value3, 0, (unsigned int)value4);
            }
            hkbInternal_LuaPlus_LuaTableIterator_Next((__int64)&locals.tenth);
        } while (locals.item25 != (unsigned char)0);
    }
    hkbInternal_LuaPlus_LuaObject_dtor((__int64)&locals.item20);
    hkbInternal_LuaPlus_LuaObject_dtor((__int64)&locals.item15);
    hkbInternal_LuaPlus_LuaObject_dtor((__int64)&locals.tenth);
    hkbInternal_LuaPlus_LuaObject_dtor((__int64)&locals.fourth);
    return 1;
}
}   // namespace ns_hkbInternal_LuaPlus_LuaState_DumpGlobals_hkbInternal_LuaPlus_LuaStateOutFile_u_int_u_int

// @f4 0x141a15b20
namespace ns_hkbInternal_LuaPlus_LuaObject_ctor_hkbInternal_LuaPlus_LuaState {
extern void hkbInternal_LuaPlus_LuaObject_AddToLinkedList(void);

uint64_t * hkbInternal_LuaPlus_LuaObject_ctor_hkbInternal_LuaPlus_LuaState(uint64_t *argument1)
{
  *argument1 = 0;
  argument1[3] = 0;
  hkbInternal_LuaPlus_LuaObject_AddToLinkedList();
  *(uint32_t *)(argument1 + 1) = 0;
  *(uint32_t *)(argument1 + 2) = 0;
  return argument1;
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_ctor_hkbInternal_LuaPlus_LuaState

// @f4 0x141a15b60
namespace ns_hkbInternal_LuaPlus_LuaObject_ctor_hkbInternal_LuaPlus_LuaStackObject {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    void* m18; // +0x18
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
};

void hkbInternal_LuaPlus_LuaObject_AddToLinkedList(Object*, void*);
void hkbInternal_hks_obj_getstack(void*, int, void*);

void* hkbInternal_LuaPlus_LuaObject_ctor_hkbInternal_LuaPlus_LuaStackObject(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = 0;
    apArg1->m18 = 0;
    hkbInternal_LuaPlus_LuaObject_AddToLinkedList(apArg1, apArg2->m0);
    hkbInternal_hks_obj_getstack(apArg2->m0, apArg2->m8, &apArg1->m8);
    return apArg1;
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_ctor_hkbInternal_LuaPlus_LuaStackObject

// @f4 0x141a15bb0
namespace ns_hkbInternal_LuaPlus_LuaObject_ctor_hkbInternal_LuaPlus_LuaState_int {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    void* m18; // +0x18
};

void hkbInternal_LuaPlus_LuaObject_AddToLinkedList(Object*, void*, int);
void hkbInternal_hks_obj_getstack(void*, int, void*);

Object* hkbInternal_LuaPlus_LuaObject_ctor_hkbInternal_LuaPlus_LuaState_int(Object* apArg1, void* apArg2, int apArg3)
{
    apArg1->m0 = 0;
    apArg1->m18 = 0;
    hkbInternal_LuaPlus_LuaObject_AddToLinkedList(apArg1, apArg2, apArg3);
    hkbInternal_hks_obj_getstack(apArg2, apArg3, &apArg1->m8);
    return apArg1;
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_ctor_hkbInternal_LuaPlus_LuaState_int

// @f4 0x141a15c00
namespace ns_hkbInternal_LuaPlus_LuaObject_ctor_hkbInternal_LuaPlus_LuaObject {
extern void hkbInternal_LuaPlus_LuaObject_AddToLinkedList(uint64_t, uint64_t);

int64_t * hkbInternal_LuaPlus_LuaObject_ctor_hkbInternal_LuaPlus_LuaObject(int64_t *argument1,int64_t *argument2)
{
  int64_t value1;

  *argument1 = 0;
  argument1[3] = 0;
  value1 = *argument2;
  *argument1 = value1;
  if (value1 != 0) {
    hkbInternal_LuaPlus_LuaObject_AddToLinkedList((uint64_t)(argument1), (uint64_t)(*argument2));
  }
  argument1[1] = argument2[1];
  argument1[2] = argument2[2];
  return argument1;
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_ctor_hkbInternal_LuaPlus_LuaObject

// @f4 0x141a15c50
namespace ns_hkbInternal_LuaPlus_LuaObject_dtor {
void hkbInternal_LuaPlus_LuaObject_RemoveFromLinkedList();

void hkbInternal_LuaPlus_LuaObject_dtor(void)
{
    hkbInternal_LuaPlus_LuaObject_RemoveFromLinkedList();
    return;
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_dtor

// @f4 0x141a15c60
namespace ns_hkbInternal_LuaPlus_LuaObject_operator_assign {
namespace hkbInternal {
struct HksObject {
    uint64_t a;
    uint64_t b;
};
namespace LuaPlus {
class LuaState;
class LuaObject {
public:
    LuaObject& operator=(const LuaObject& src);
    void AddToLinkedList(LuaState* state);
    void RemoveFromLinkedList();

    LuaState* m_state;
    HksObject m_object;
    LuaObject* m_next;
    LuaObject* m_prev;
};

// src: PC_PDB_2019 0x141a15c60
LuaObject& LuaObject::operator=(const LuaObject& src)
{
    RemoveFromLinkedList();
    m_state = src.m_state;
    m_object = src.m_object;
    if (m_state)
        AddToLinkedList(m_state);
    return *this;
}
}}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_operator_assign

// @f4 0x141a15cb0
namespace ns_hkbInternal_LuaPlus_LuaObject_GetByName {
void hkbInternal_LuaPlus_LuaObject_GetByType_char_0(void*, void*);

void* hkbInternal_LuaPlus_LuaObject_GetByName(void* apArg1, void* apArg2)
{
    hkbInternal_LuaPlus_LuaObject_GetByType_char_0(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_GetByName

// @f4 0x141a15cd0
namespace ns_hkbInternal_LuaPlus_LuaObject_GetByIndex {
void hkbInternal_LuaPlus_LuaObject_GetByType_int_0(void*, void*);

void* hkbInternal_LuaPlus_LuaObject_GetByIndex(void* apArg1, void* apArg2)
{
    hkbInternal_LuaPlus_LuaObject_GetByType_int_0(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_GetByIndex

// @f4 0x141a15cf0
namespace ns_hkbInternal_LuaPlus_LuaObject_GetByObject {
void hkbInternal_LuaPlus_LuaObject_GetByType_hkbInternal_LuaPlus_LuaObject_0(void*, void*);

void* hkbInternal_LuaPlus_LuaObject_GetByObject(void* apArg1, void* apArg2)
{
    hkbInternal_LuaPlus_LuaObject_GetByType_hkbInternal_LuaPlus_LuaObject_0(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_GetByObject

// @f4 0x141a15d10
namespace ns_hkbInternal_LuaPlus_LuaObject_RawGetByName {
void hkbInternal_LuaPlus_LuaObject_GetByType_char_1(void*, void*);

void* hkbInternal_LuaPlus_LuaObject_RawGetByName(void* apArg1, void* apArg2)
{
    hkbInternal_LuaPlus_LuaObject_GetByType_char_1(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_RawGetByName

// @f4 0x141a15d30
namespace ns_hkbInternal_LuaPlus_LuaObject_RawGetByIndex {
void hkbInternal_LuaPlus_LuaObject_GetByType_int_1(void*, void*);

void* hkbInternal_LuaPlus_LuaObject_RawGetByIndex(void* apArg1, void* apArg2)
{
    hkbInternal_LuaPlus_LuaObject_GetByType_int_1(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_RawGetByIndex

// @f4 0x141a15d50
namespace ns_hkbInternal_LuaPlus_LuaObject_RawGetByObject {
void hkbInternal_LuaPlus_LuaObject_GetByType_hkbInternal_LuaPlus_LuaObject_1(void*, void*);

void* hkbInternal_LuaPlus_LuaObject_RawGetByObject(void* apArg1, void* apArg2)
{
    hkbInternal_LuaPlus_LuaObject_GetByType_hkbInternal_LuaPlus_LuaObject_1(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_RawGetByObject

// @f4 0x141a15d90
namespace ns_hkbInternal_LuaPlus_LuaObject_operator_index_int {
void hkbInternal_LuaPlus_LuaObject_GetByType_int_1(void*, void*);

void* hkbInternal_LuaPlus_LuaObject_operator_index_int(void* apArg1, void* apArg2)
{
    hkbInternal_LuaPlus_LuaObject_GetByType_int_1(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_operator_index_int

// @f4 0x141a15db0
namespace ns_hkbInternal_LuaPlus_LuaObject_operator_index_hkbInternal_LuaPlus_LuaObject {
void hkbInternal_LuaPlus_LuaObject_GetByType_hkbInternal_LuaPlus_LuaObject_1(void*, void*);

void* hkbInternal_LuaPlus_LuaObject_operator_index_hkbInternal_LuaPlus_LuaObject(void* apArg1, void* apArg2)
{
    hkbInternal_LuaPlus_LuaObject_GetByType_hkbInternal_LuaPlus_LuaObject_1(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_operator_index_hkbInternal_LuaPlus_LuaObject

// @f4 0x141a15dd0
namespace ns_hkbInternal_LuaPlus_LuaObject_Lookup {
namespace hkbInternal {
struct HksObject {
    unsigned t;
    union { void* pointer; float number; } v;
};
struct lua_State {
    char stateHeader[0x48];
    struct ApiStack { HksObject* top; HksObject* base; } m_apistack;
};
void hksi_lua_pushlstring(lua_State*, const char*, size_t);
int hks_obj_isnumber(lua_State*, const HksObject*);
float hks_obj_tonumber(lua_State*, const HksObject*);
void hks_obj_rawget(lua_State*, const HksObject*, const HksObject*, HksObject*);

static __forceinline bool IsTable(lua_State* state, int index) {
    HksObject* value = state->m_apistack.top + index;
    return value >= state->m_apistack.base && ((value->t & 15) == 5 || (value->t & 15) == 12);
}
static __forceinline void Remove(lua_State* state, int index) {
    HksObject* top = state->m_apistack.top;
    for (int i = index; i < 0; ++i)
        top[i] = top[i + 1];
    state->m_apistack.top = top - 1;
}

namespace LuaPlus {
class LuaState {
public:
    lua_State* GetCState() { return reinterpret_cast<lua_State*>(this); }
};
class LuaObject {
public:
    LuaState* m_state;
    HksObject m_object;
    LuaObject* m_next;
    LuaObject* m_prev;
    LuaObject(LuaState*, int);
    LuaObject Lookup(const char* path) const;
};

LuaObject LuaObject::Lookup(const char* path) const {
    lua_State* state = m_state->GetCState();
    lua_State::ApiStack& stack = state->m_apistack;
    HksObject* top = stack.top;
    *top = m_object;
    stack.top = top + 1;
    const char* end;
    do {
        end = strchr(path, '.');
        if (!end)
            end = path + strlen(path);
        hksi_lua_pushlstring(state, path, end - path);
        HksObject* key = stack.top - 1;
        if (key >= stack.base && hks_obj_isnumber(state, key)) {
            key = stack.top - 1;
            float number = key < stack.base ? 0.0f : hks_obj_tonumber(state, key);
            HksObject* slot = stack.top;
            slot->v.number = number;
            slot->t = 3;
            stack.top = slot + 1;
            HksObject* top = stack.top;
            HksObject* replacement = top - 1;
            top[-2] = *replacement;
            stack.top = replacement;
        }
        hks_obj_rawget(state, stack.top - 2, stack.top - 1, stack.top - 1);
        if (!IsTable(state, -1)) {
            Remove(state, -2);
            break;
        }
        Remove(state, -2);
        path = end + 1;
    } while (*end == '.');
    LuaObject result(m_state, -1);
    --stack.top;
    return result;
}
}
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_Lookup

// @f4 0x141a15f80
namespace ns_hkbInternal_LuaPlus_LuaObject_Insert_hkbInternal_LuaPlus_LuaObject {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct LuaObject;

struct LuaObject
{
    void Insert(void* obj);
    void* m0; // +0x0
};

struct StackObj20
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

void* hkbInternal_LuaPlus_LuaObject_ctor_hkbInternal_LuaPlus_LuaStackObject(void*, void*);
void* hkbInternal_LuaPlus_LuaObject_ctor_hkbInternal_LuaPlus_LuaObject(void*, void*);
void* hkbInternal_LuaPlus_LuaObject_dtor(void*);
void* hkbInternal_LuaPlus_LuaObject_operator_index_char(void*, void*, const char*);
void* hkbInternal_LuaPlus_LuaFunction_void_operator_call_hkbInternal_LuaPlus_LuaObject_hkbInternal_LuaPlus_LuaObject(void*, void*, void*);

// src: PC_PDB_2019 0x141a15f80
void LuaObject::Insert(void* obj)
{
    StackObj20 tmp;
    unsigned char tmp2[40];
    unsigned char tmp3[40];
    unsigned char tmp4[40];
    unsigned char tmp5[40];
    unsigned char tmp6[48];
    void* value = this->m0;
    tmp.m8 = 0xffffd8ee;
    tmp.m0 = value;
    hkbInternal_LuaPlus_LuaObject_ctor_hkbInternal_LuaPlus_LuaStackObject(tmp2, &tmp);
    hkbInternal_LuaPlus_LuaObject_operator_index_char(tmp2, tmp3, "table");
    hkbInternal_LuaPlus_LuaObject_dtor(tmp2);
    hkbInternal_LuaPlus_LuaObject_operator_index_char(tmp3, tmp4, "insert");
    hkbInternal_LuaPlus_LuaObject_ctor_hkbInternal_LuaPlus_LuaObject(tmp5, tmp4);
    void* result6 = hkbInternal_LuaPlus_LuaObject_ctor_hkbInternal_LuaPlus_LuaObject(tmp2, obj);
    void* result7 = hkbInternal_LuaPlus_LuaObject_ctor_hkbInternal_LuaPlus_LuaObject(tmp6, this);
    hkbInternal_LuaPlus_LuaFunction_void_operator_call_hkbInternal_LuaPlus_LuaObject_hkbInternal_LuaPlus_LuaObject(tmp5, result7, result6);
    hkbInternal_LuaPlus_LuaObject_dtor(tmp5);
    hkbInternal_LuaPlus_LuaObject_dtor(tmp4);
    hkbInternal_LuaPlus_LuaObject_dtor(tmp3);
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_Insert_hkbInternal_LuaPlus_LuaObject

// @f4 0x141a18000
namespace ns_hkbInternal_hks_dlmalloc_segment_holding {
struct RangeNode {
    uint64_t start;
    uint64_t length;
    RangeNode* next;
};

struct Object {
    char pad00[0x370];
    RangeNode root;
};

void hkbInternal_hks_dlmalloc_segment_holding(Object* object, uint64_t value)
{
    RangeNode* node = &object->root;
    for (;;) {
        if (value >= node->start && value < node->start + node->length)
            return;
        node = node->next;
        if (node == 0)
            return;
    }
}
}   // namespace ns_hkbInternal_hks_dlmalloc_segment_holding

// @f4 0x141a18030
namespace ns_hkbInternal_hks_dlmalloc_has_segment_link {
struct RangeNode
{
    uint64_t unk00;
    uint64_t unk08;
    RangeNode* next;
};

struct RangeQuery
{
    uint64_t start;
    uint64_t length;
};

int hkbInternal_hks_dlmalloc_has_segment_link(RangeNode* node, RangeQuery* query)
{
    uint64_t start = query->start;
    RangeNode* current = (RangeNode*)((char*)node + 0x370);

    for (;;)
    {
        if ((uint64_t)current >= start)
        {
            uint64_t end = query->length + start;
            if ((uint64_t)current < end)
                return 1;
        }

        current = current->next;
        if (current == 0)
            return 0;
    }
}
}   // namespace ns_hkbInternal_hks_dlmalloc_has_segment_link

// @f4 0x141a18070
namespace ns_hkbInternal_hks_dlmalloc_init_mparams {
// src: PC_PDB_2019 0x141a18070
struct SYSTEM_INFO
{
    unsigned int dwOemId;
    unsigned int dwPageSize;
    void* lpMinimumApplicationAddress;
    void* lpMaximumApplicationAddress;
    unsigned __int64 dwActiveProcessorMask;
    unsigned int dwNumberOfProcessors;
    unsigned int dwProcessorType;
    unsigned int dwAllocationGranularity;
    unsigned short wProcessorLevel;
    unsigned short wProcessorRevision;
};
extern "C" __declspec(dllimport) void __stdcall GetSystemInfo(SYSTEM_INFO* lpSystemInfo);

namespace hkbInternal { namespace hks { namespace dlmalloc {

struct malloc_params
{
    volatile unsigned __int64 magic;
    unsigned __int64 page_size;
    unsigned __int64 granularity;
    unsigned __int64 mmap_threshold;
    unsigned __int64 trim_threshold;
    unsigned int default_mflags;
};

} } }

extern hkbInternal::hks::dlmalloc::malloc_params mparams_hkbScriptInternal; // mparams

namespace hkbInternal { namespace hks { namespace dlmalloc {

int init_mparams()
{
    if (mparams_hkbScriptInternal.magic == 0)
    {
        SYSTEM_INFO system_info;
        GetSystemInfo(&system_info);
        unsigned __int64 psize = system_info.dwPageSize;
        unsigned __int64 gsize = system_info.dwAllocationGranularity;
        if ((gsize & (gsize - 1)) != 0 || (psize & (psize - 1)) != 0)
            __debugbreak();
        mparams_hkbScriptInternal.granularity = gsize;
        mparams_hkbScriptInternal.page_size = psize;
        mparams_hkbScriptInternal.mmap_threshold = 0x40000;
        mparams_hkbScriptInternal.trim_threshold = 0x200000;
        mparams_hkbScriptInternal.default_mflags = 5;
        unsigned __int64 s = __rdtsc() ^ 0x5555555555555555ull;
        s |= 8;
        s &= ~(unsigned __int64)7;
        mparams_hkbScriptInternal.magic = s;
    }
    return 1;
}

} } }
}   // namespace ns_hkbInternal_hks_dlmalloc_init_mparams

// @f4 0x141a18110
namespace ns_hkbInternal_hks_dlmalloc_mmap_alloc {
// src: dlmalloc mstate (Havok's copy)
struct malloc_state {
    char unknown000[0x18];
    char* least_addr;
    char unknown020[0x358 - 0x20];
    size_t footprint;
    size_t max_footprint;
};

// src: dlmalloc malloc_chunk
struct malloc_chunk {
    size_t prev_foot;
    size_t head;
};

// src: dlmalloc mparams.page_size
extern size_t mparams_granularity;

char* hkbInternal_hks_dlmalloc_hks_mmap(malloc_state* m, size_t size);

// src: dlmalloc mmap_alloc
void* hkbInternal_hks_dlmalloc_mmap_alloc(malloc_state* m, size_t nb)
{
    size_t mmsize = (nb + 6 * sizeof(size_t) + 7 + (mparams_granularity - 1)) & ~(mparams_granularity - 1);
    if (mmsize > nb) {
        char* mm = hkbInternal_hks_dlmalloc_hks_mmap(m, mmsize);
        if (mm != (char*)~(size_t)0) {
            size_t offset = ((size_t)(mm + 16) & 7) == 0 ? 0 : ((8 - ((size_t)(mm + 16) & 7)) & 7);
            size_t psize = mmsize - offset - 0x20;
            malloc_chunk* p = (malloc_chunk*)(mm + offset);
            p->prev_foot = offset;
            p->head = psize;
            ((malloc_chunk*)((char*)p + psize))->head = 0xb;
            ((malloc_chunk*)((char*)p + psize + sizeof(size_t)))->head = 0;
            if (m->least_addr == 0 || mm < m->least_addr)
                m->least_addr = mm;
            if ((m->footprint += mmsize) > m->max_footprint)
                m->max_footprint = m->footprint;
            return (char*)p + 16;
        }
    }
    return 0;
}
}   // namespace ns_hkbInternal_hks_dlmalloc_mmap_alloc

// @f4 0x141a181e0
namespace ns_hkbInternal_hks_dlmalloc_mmap_resize {
extern uint64_t mparams_granularity;

struct Block {
    uint64_t unk00;
    uint64_t field08;
};

Block* hkbInternal_hks_dlmalloc_mmap_resize(Block* unused, Block* block, uint64_t ptr)
{
    uint64_t blockAddr = block->field08 & ~(uint64_t)7;
    uint64_t alignedPtr = ptr & ~(uint64_t)7;

    if (alignedPtr < 0x100)
        goto fail;
    if (blockAddr < ptr + 8)
        goto fail;
    if (blockAddr - ptr > mparams_granularity * 2)
        goto fail;
    return block;
fail:
    return 0;
}
}   // namespace ns_hkbInternal_hks_dlmalloc_mmap_resize

// @f4 0x141a18220
namespace ns_hkbInternal_hks_dlmalloc_init_top {
struct AllocBlock
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

extern uint64_t mparams_trim_threshold;

void hkbInternal_hks_dlmalloc_init_top(AllocBlock* block, uint64_t address, uint64_t size)
{
    uint64_t align = address & 7;
    if (align == 0)
        align = 0;
    else
        align = (uint64_t)(-(int64_t)align) & 7;

    address += align;
    size -= align;

    block->unk28 = address;
    block->unk10 = size;

    *(uint64_t*)(address + 8) = size | 1;
    uint64_t marker = mparams_trim_threshold;
    *(uint64_t*)(address + size + 8) = 0x48;
    block->unk30 = marker;
}
}   // namespace ns_hkbInternal_hks_dlmalloc_init_top

// @f4 0x141a18270
namespace ns_hkbInternal_hks_dlmalloc_init_bins {
struct malloc_chunk {
    malloc_chunk* prev_foot;
    size_t head;
    malloc_chunk* fd;
    malloc_chunk* bk;
};

struct malloc_state {
    uint32_t smallmap;
    uint32_t treemap;
    size_t dvsize;
    size_t topsize;
    char* least_addr;
    malloc_chunk* dv;
    malloc_chunk* top;
    size_t trim_check;
    size_t release_checks;
    size_t magic;
    malloc_chunk* smallbins[66];
};

void hkbInternal_hks_dlmalloc_init_bins(malloc_state* m)
{
    for (uint32_t i = 0; i < 32; ++i) {
        malloc_chunk* bin = (malloc_chunk*)&m->smallbins[i << 1];
        bin->fd = bin->bk = bin;
    }
}
}   // namespace ns_hkbInternal_hks_dlmalloc_init_bins

// @f4 0x141a182a0
namespace ns_hkbInternal_hks_dlmalloc_prepend_alloc {
namespace hkbInternal {
namespace hks {
namespace dlmalloc {

struct malloc_chunk {
    size_t prev_foot;
    size_t head;
    malloc_chunk* fd;
    malloc_chunk* bk;
};

struct malloc_tree_chunk {
    size_t prev_foot;
    size_t head;
    malloc_tree_chunk* fd;
    malloc_tree_chunk* bk;
    malloc_tree_chunk* child[2];
    malloc_tree_chunk* parent;
    uint32_t index;
};

struct malloc_segment {
    char* base;
    size_t size;
    malloc_segment* next;
    uint32_t sflags;
};

struct malloc_state {
    uint32_t smallmap;
    uint32_t treemap;
    size_t dvsize;
    size_t topsize;
    char* least_addr;
    malloc_chunk* dv;
    malloc_chunk* top;
    size_t trim_check;
    size_t release_checks;
    size_t magic;
    malloc_chunk* smallbins[66];
    malloc_tree_chunk* treebins[32];
    size_t footprint;
    size_t max_footprint;
    uint32_t mflags;
    malloc_segment seg;
};

static inline uint32_t compute_tree_index(size_t S) {
    size_t X = S >> 8;
    if (X == 0) {
        return 0;
    } else if (X > 0xffff) {
        return 31;
    } else {
        unsigned long K;
        _BitScanReverse(&K, static_cast<unsigned long>(X));
        return static_cast<uint32_t>((K << 1) + ((S >> (K + 7)) & 1));
    }
}

static inline malloc_chunk* align_as_chunk(char* A) {
    size_t a = reinterpret_cast<size_t>(A);
    size_t off = (a & 7) == 0 ? 0 : ((8 - (a & 7)) & 7);
    return reinterpret_cast<malloc_chunk*>(A + off);
}

// src: PC_PDB_2019 0x141a182a0
void* prepend_alloc(malloc_state* m, char* newbase, char* oldbase, size_t nb) {
    malloc_chunk* p = align_as_chunk(newbase);
    malloc_chunk* oldfirst = align_as_chunk(oldbase);
    size_t psize = static_cast<size_t>(reinterpret_cast<char*>(oldfirst) - reinterpret_cast<char*>(p));
    malloc_chunk* q = reinterpret_cast<malloc_chunk*>(reinterpret_cast<char*>(p) + nb);
    size_t qsize = psize - nb;
    p->head = nb | 3;

    if (oldfirst == m->top) {
        size_t tsize = m->topsize += qsize;
        m->top = q;
        q->head = tsize | 1;
    } else if (oldfirst == m->dv) {
        size_t dsize = m->dvsize += qsize;
        m->dv = q;
        q->head = dsize | 1;
        reinterpret_cast<malloc_chunk*>(reinterpret_cast<char*>(q) + dsize)->prev_foot = dsize;
    } else {
        if ((oldfirst->head & 3) == 1) {
            size_t nsize = oldfirst->head & ~static_cast<size_t>(7);
            if ((nsize >> 3) < 32) {
                uint32_t idx = static_cast<uint32_t>(nsize >> 3);
                malloc_chunk* f = oldfirst->fd;
                malloc_chunk* b = oldfirst->bk;
                if (f == b) {
                    m->smallmap &= ~(1u << idx);
                } else {
                    f->bk = b;
                    b->fd = f;
                }
            } else {
                malloc_tree_chunk* tp = reinterpret_cast<malloc_tree_chunk*>(oldfirst);
                malloc_tree_chunk* xp = tp->parent;
                malloc_tree_chunk* r;
                if (tp->bk != tp) {
                    malloc_tree_chunk* f = tp->fd;
                    r = tp->bk;
                    f->bk = r;
                    r->fd = f;
                } else {
                    malloc_tree_chunk** rp;
                    if ((r = *(rp = &(tp->child[1]))) != 0 || (r = *(rp = &(tp->child[0]))) != 0) {
                        malloc_tree_chunk** cp;
                        while ((*(cp = &(r->child[1])) != 0) || (*(cp = &(r->child[0])) != 0)) {
                            r = *(rp = cp);
                        }
                        *rp = 0;
                    }
                }
                if (xp != 0) {
                    malloc_tree_chunk** h = &m->treebins[tp->index];
                    if (tp == *h) {
                        if ((*h = r) == 0) {
                            m->treemap &= ~(1u << tp->index);
                        }
                    } else {
                        if (xp->child[0] == tp) {
                            xp->child[0] = r;
                        } else {
                            xp->child[1] = r;
                        }
                    }
                    if (r != 0) {
                        r->parent = xp;
                        malloc_tree_chunk* c0;
                        malloc_tree_chunk* c1;
                        if ((c0 = tp->child[0]) != 0) {
                            r->child[0] = c0;
                            c0->parent = r;
                        }
                        if ((c1 = tp->child[1]) != 0) {
                            r->child[1] = c1;
                            c1->parent = r;
                        }
                    }
                }
            }
            oldfirst = reinterpret_cast<malloc_chunk*>(reinterpret_cast<char*>(oldfirst) + nsize);
            qsize += nsize;
        }
        oldfirst->head &= ~static_cast<size_t>(1);
        q->head = qsize | 1;
        reinterpret_cast<malloc_chunk*>(reinterpret_cast<char*>(q) + qsize)->prev_foot = qsize;
        if ((qsize >> 3) < 32) {
            uint32_t sidx = static_cast<uint32_t>(qsize >> 3);
            malloc_chunk* b = reinterpret_cast<malloc_chunk*>(&m->smallbins[sidx << 1]);
            malloc_chunk* f = b;
            if ((m->smallmap & (1u << sidx)) == 0) {
                m->smallmap |= (1u << sidx);
            } else {
                f = b->fd;
            }
            b->fd = q;
            f->bk = q;
            q->fd = f;
            q->bk = b;
        } else {
            malloc_tree_chunk* tp = reinterpret_cast<malloc_tree_chunk*>(q);
            uint32_t tidx = compute_tree_index(qsize);
            tp->index = tidx;
            tp->child[0] = tp->child[1] = 0;
            malloc_tree_chunk** h = &m->treebins[tidx];
            if ((m->treemap & (1u << tidx)) == 0) {
                m->treemap |= (1u << tidx);
                *h = tp;
                tp->parent = reinterpret_cast<malloc_tree_chunk*>(h);
                tp->fd = tp->bk = tp;
            } else {
                malloc_tree_chunk* cur = *h;
                size_t k = qsize << ((tidx == 31) ? 0 : (static_cast<size_t>(63) - ((tidx >> 1) + 6)));
                for (;;) {
                    if ((cur->head & ~static_cast<size_t>(7)) != qsize) {
                        malloc_tree_chunk** c = &(cur->child[(k >> 63) & 1]);
                        k <<= 1;
                        if (*c != 0) {
                            cur = *c;
                        } else {
                            *c = tp;
                            tp->parent = cur;
                            tp->fd = tp->bk = tp;
                            break;
                        }
                    } else {
                        malloc_tree_chunk* f = cur->fd;
                        cur->fd = f->bk = tp;
                        tp->fd = f;
                        tp->bk = cur;
                        tp->parent = 0;
                        break;
                    }
                }
            }
        }
    }
    return &p->fd;
}

}  // namespace dlmalloc
}  // namespace hks
}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_dlmalloc_prepend_alloc

// @f4 0x141a18ae0
namespace ns_hkbInternal_hks_dlmalloc_release_unused_segments {
namespace hkbInternal {
namespace hks {
namespace dlmalloc {

struct malloc_chunk {
    size_t prev_foot;
    size_t head;
    malloc_chunk* fd;
    malloc_chunk* bk;
};

struct malloc_tree_chunk {
    size_t prev_foot;
    size_t head;
    malloc_tree_chunk* fd;
    malloc_tree_chunk* bk;
    malloc_tree_chunk* child[2];
    malloc_tree_chunk* parent;
    uint32_t index;
};

struct malloc_segment {
    char* base;
    size_t size;
    malloc_segment* next;
    uint32_t sflags;
};

struct malloc_state {
    uint32_t smallmap;
    uint32_t treemap;
    size_t dvsize;
    size_t topsize;
    char* least_addr;
    malloc_chunk* dv;
    malloc_chunk* top;
    size_t trim_check;
    size_t release_checks;
    size_t magic;
    malloc_chunk* smallbins[66];
    malloc_tree_chunk* treebins[32];
    size_t footprint;
    size_t max_footprint;
    uint32_t mflags;
    malloc_segment seg;
};

int hks_unmap(malloc_state* m, void* ptr, size_t size);

static inline uint32_t compute_tree_index(size_t S) {
    size_t X = S >> 8;
    if (X == 0) {
        return 0;
    } else if (X > 0xffff) {
        return 31;
    } else {
        unsigned long K;
        _BitScanReverse(&K, static_cast<unsigned long>(X));
        return static_cast<uint32_t>((K << 1) + ((S >> (K + 7)) & 1));
    }
}

// src: PC_PDB_2019 0x141a18ae0
size_t release_unused_segments(malloc_state* m) {
    size_t released = 0;
    int nsegs = 0;
    malloc_segment* pred = &m->seg;
    malloc_segment* sp = pred->next;
    while (sp != 0) {
        char* base = sp->base;
        size_t size = sp->size;
        malloc_segment* next = sp->next;
        ++nsegs;
        if ((sp->sflags & 1) != 0 && (sp->sflags & 8) == 0) {
            size_t align = (reinterpret_cast<size_t>(base) & 7) == 0
                ? 0
                : ((8 - (reinterpret_cast<size_t>(base) & 7)) & 7);
            malloc_chunk* p = reinterpret_cast<malloc_chunk*>(base + align);
            size_t psize = p->head & ~static_cast<size_t>(7);
            if ((p->head & 3) == 1 && reinterpret_cast<char*>(p) + psize >= base + size - 0x48) {
                malloc_tree_chunk* tp = reinterpret_cast<malloc_tree_chunk*>(p);
                if (p == m->dv) {
                    m->dv = 0;
                    m->dvsize = 0;
                } else {
                    malloc_tree_chunk* xp = tp->parent;
                    malloc_tree_chunk* r;
                    if (tp->bk != tp) {
                        malloc_tree_chunk* f = tp->fd;
                        r = tp->bk;
                        f->bk = r;
                        r->fd = f;
                    } else {
                        malloc_tree_chunk** rp;
                        if ((r = *(rp = &(tp->child[1]))) != 0 || (r = *(rp = &(tp->child[0]))) != 0) {
                            malloc_tree_chunk** cp;
                            while ((*(cp = &(r->child[1])) != 0) || (*(cp = &(r->child[0])) != 0)) {
                                r = *(rp = cp);
                            }
                            *rp = 0;
                        }
                    }
                    if (xp != 0) {
                        malloc_tree_chunk** h = &m->treebins[tp->index];
                        if (tp == *h) {
                            if ((*h = r) == 0) {
                                m->treemap &= ~(1u << tp->index);
                            }
                        } else {
                            if (xp->child[0] == tp) {
                                xp->child[0] = r;
                            } else {
                                xp->child[1] = r;
                            }
                        }
                        if (r != 0) {
                            r->parent = xp;
                            malloc_tree_chunk* c0;
                            malloc_tree_chunk* c1;
                            if ((c0 = tp->child[0]) != 0) {
                                r->child[0] = c0;
                                c0->parent = r;
                            }
                            if ((c1 = tp->child[1]) != 0) {
                                r->child[1] = c1;
                                c1->parent = r;
                            }
                        }
                    }
                }
                if (hks_unmap(m, base, size) == 0) {
                    released += size;
                    m->footprint -= size;
                    sp = pred;
                    sp->next = next;
                } else {
                    uint32_t idx = compute_tree_index(psize);
                    tp->index = idx;
                    tp->child[0] = tp->child[1] = 0;
                    malloc_tree_chunk** h = &m->treebins[idx];
                    if ((m->treemap & (1u << idx)) == 0) {
                        m->treemap |= (1u << idx);
                        *h = tp;
                        tp->parent = reinterpret_cast<malloc_tree_chunk*>(h);
                        tp->fd = tp->bk = tp;
                    } else {
                        malloc_tree_chunk* t = *h;
                        size_t k = psize << ((idx == 31) ? 0 : (static_cast<size_t>(63) - ((idx >> 1) + 6)));
                        for (;;) {
                            if ((t->head & ~static_cast<size_t>(7)) != psize) {
                                malloc_tree_chunk** c = &(t->child[(k >> 63) & 1]);
                                k <<= 1;
                                if (*c != 0) {
                                    t = *c;
                                } else {
                                    *c = tp;
                                    tp->parent = t;
                                    tp->fd = tp->bk = tp;
                                    break;
                                }
                            } else {
                                malloc_tree_chunk* f = t->fd;
                                t->fd = f->bk = tp;
                                tp->fd = f;
                                tp->bk = t;
                                tp->parent = 0;
                                break;
                            }
                        }
                    }
                }
            }
        }
        pred = sp;
        sp = next;
    }
    m->release_checks = (nsegs > 0xfff) ? nsegs : 0xfff;
    return released;
}

}  // namespace dlmalloc
}  // namespace hks
}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_dlmalloc_release_unused_segments

// @f4 0x141a18f30
namespace ns_hkbInternal_hks_dlmalloc_tmalloc_large {
namespace hkbInternal {
namespace hks {
namespace dlmalloc {

struct malloc_chunk {
    size_t prev_foot;
    size_t head;
    malloc_chunk* fd;
    malloc_chunk* bk;
};

struct malloc_tree_chunk {
    size_t prev_foot;
    size_t head;
    malloc_tree_chunk* fd;
    malloc_tree_chunk* bk;
    malloc_tree_chunk* child[2];
    malloc_tree_chunk* parent;
    uint32_t index;
};

struct malloc_segment {
    char* base;
    size_t size;
    malloc_segment* next;
    uint32_t sflags;
};

struct malloc_state {
    uint32_t smallmap;
    uint32_t treemap;
    size_t dvsize;
    size_t topsize;
    char* least_addr;
    malloc_chunk* dv;
    malloc_chunk* top;
    size_t trim_check;
    size_t release_checks;
    size_t magic;
    malloc_chunk* smallbins[66];
    malloc_tree_chunk* treebins[32];
    size_t footprint;
    size_t max_footprint;
    uint32_t mflags;
    malloc_segment seg;
};

static inline uint32_t compute_tree_index(size_t S) {
    size_t X = S >> 8;
    if (X == 0) {
        return 0;
    } else if (X > 0xffff) {
        return 31;
    } else {
        unsigned long K;
        _BitScanReverse(&K, static_cast<unsigned long>(X));
        return static_cast<uint32_t>((K << 1) + ((S >> (K + 7)) & 1));
    }
}

// src: PC_PDB_2019 0x141a18f30
void* tmalloc_large(malloc_state* m, size_t nb) {
    malloc_tree_chunk* v = 0;
    size_t rsize = 0 - nb;
    malloc_tree_chunk* t;
    uint32_t idx = compute_tree_index(nb);

    if ((t = m->treebins[idx]) != 0) {
        size_t sizebits = nb << ((idx == 31) ? 0 : (static_cast<size_t>(63) - ((idx >> 1) + 6)));
        malloc_tree_chunk* rst = 0;
        for (;;) {
            size_t trem = (t->head & ~static_cast<size_t>(7)) - nb;
            if (trem < rsize) {
                v = t;
                if ((rsize = trem) == 0) {
                    break;
                }
            }
            malloc_tree_chunk* rt = t->child[1];
            t = t->child[(sizebits >> 63) & 1];
            if (rt != 0 && rt != t) {
                rst = rt;
            }
            if (t == 0) {
                t = rst;
                break;
            }
            sizebits <<= 1;
        }
    }

    if (t == 0 && v == 0) {
        uint32_t leftbits = ((~static_cast<uint32_t>(0) << idx) << 1) & m->treemap;
        if (leftbits != 0) {
            uint32_t leastbit = leftbits & (0u - leftbits);
            unsigned long i;
            _BitScanForward(&i, leastbit);
            t = m->treebins[i];
        }
    }

    while (t != 0) {
        size_t trem = (t->head & ~static_cast<size_t>(7)) - nb;
        if (trem < rsize) {
            rsize = trem;
            v = t;
        }
        t = (t->child[0] != 0) ? t->child[0] : t->child[1];
    }

    if (v != 0 && rsize < m->dvsize - nb) {
        malloc_chunk* r = reinterpret_cast<malloc_chunk*>(reinterpret_cast<char*>(v) + nb);
        {
            malloc_tree_chunk* xp = v->parent;
            malloc_tree_chunk* rep;
            if (v->bk != v) {
                malloc_tree_chunk* f = v->fd;
                rep = v->bk;
                f->bk = rep;
                rep->fd = f;
            } else {
                malloc_tree_chunk** rp;
                if ((rep = *(rp = &(v->child[1]))) != 0 || (rep = *(rp = &(v->child[0]))) != 0) {
                    malloc_tree_chunk** cp;
                    while ((*(cp = &(rep->child[1])) != 0) || (*(cp = &(rep->child[0])) != 0)) {
                        rep = *(rp = cp);
                    }
                    *rp = 0;
                }
            }
            if (xp != 0) {
                malloc_tree_chunk** h = &m->treebins[v->index];
                if (v == *h) {
                    if ((*h = rep) == 0) {
                        m->treemap &= ~(1u << v->index);
                    }
                } else {
                    if (xp->child[0] == v) {
                        xp->child[0] = rep;
                    } else {
                        xp->child[1] = rep;
                    }
                }
                if (rep != 0) {
                    rep->parent = xp;
                    malloc_tree_chunk* c0;
                    malloc_tree_chunk* c1;
                    if ((c0 = v->child[0]) != 0) {
                        rep->child[0] = c0;
                        c0->parent = rep;
                    }
                    if ((c1 = v->child[1]) != 0) {
                        rep->child[1] = c1;
                        c1->parent = rep;
                    }
                }
            }
        }
        if (rsize < 0x20) {
            v->head = (rsize + nb) | 3;
            reinterpret_cast<malloc_chunk*>(reinterpret_cast<char*>(v) + rsize + nb)->head |= 1;
        } else {
            v->head = nb | 3;
            r->head = rsize | 1;
            reinterpret_cast<malloc_chunk*>(reinterpret_cast<char*>(r) + rsize)->prev_foot = rsize;
            if ((rsize >> 3) < 32) {
                uint32_t sidx = static_cast<uint32_t>(rsize >> 3);
                malloc_chunk* b = reinterpret_cast<malloc_chunk*>(&m->smallbins[sidx << 1]);
                malloc_chunk* f = b;
                if ((m->smallmap & (1u << sidx)) == 0) {
                    m->smallmap |= (1u << sidx);
                } else {
                    f = b->fd;
                }
                b->fd = r;
                f->bk = r;
                r->fd = f;
                r->bk = b;
            } else {
                malloc_tree_chunk* tp = reinterpret_cast<malloc_tree_chunk*>(r);
                uint32_t tidx = compute_tree_index(rsize);
                tp->index = tidx;
                tp->child[0] = tp->child[1] = 0;
                malloc_tree_chunk** h = &m->treebins[tidx];
                if ((m->treemap & (1u << tidx)) == 0) {
                    m->treemap |= (1u << tidx);
                    *h = tp;
                    tp->parent = reinterpret_cast<malloc_tree_chunk*>(h);
                    tp->fd = tp->bk = tp;
                } else {
                    malloc_tree_chunk* cur = *h;
                    size_t k = rsize << ((tidx == 31) ? 0 : (static_cast<size_t>(63) - ((tidx >> 1) + 6)));
                    for (;;) {
                        if ((cur->head & ~static_cast<size_t>(7)) != rsize) {
                            malloc_tree_chunk** c = &(cur->child[(k >> 63) & 1]);
                            k <<= 1;
                            if (*c != 0) {
                                cur = *c;
                            } else {
                                *c = tp;
                                tp->parent = cur;
                                tp->fd = tp->bk = tp;
                                break;
                            }
                        } else {
                            malloc_tree_chunk* f = cur->fd;
                            cur->fd = f->bk = tp;
                            tp->fd = f;
                            tp->bk = cur;
                            tp->parent = 0;
                            break;
                        }
                    }
                }
            }
        }
        return &v->fd;
    }
    return 0;
}

}  // namespace dlmalloc
}  // namespace hks
}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_dlmalloc_tmalloc_large

// @f4 0x141a19300
namespace ns_hkbInternal_hks_dlmalloc_tmalloc_small {
// src: PC_PDB_2019 0x141a19300

namespace hkbInternal {
namespace hks {
namespace dlmalloc {

struct mchunk {
    uint64_t prev_foot;
    uint64_t head;
    mchunk* fd;
    mchunk* bk;
};

struct tchunk {
    uint64_t prev_foot;
    uint64_t head;
    tchunk* fd;
    tchunk* bk;
    tchunk* child[2];
    tchunk* parent;
    uint32_t index;
    uint32_t pad;
};

struct mstate {
    uint32_t smallmap;
    uint32_t treemap;
    uint64_t dvsize;
    uint64_t topsize;
    uint8_t* least_addr;
    mchunk* dv;
    uint8_t unk28[0x20];
    mchunk* smallbins[66];
    tchunk* treebins[32];
};

static inline void insert_small_chunk(mstate* m, mchunk* p, uint64_t s) {
    uint32_t i = static_cast<uint32_t>(s >> 3);
    mchunk* b = reinterpret_cast<mchunk*>(&m->smallbins[i * 2]);
    mchunk* f = b;
    uint32_t bit = 1u << i;
    if ((m->smallmap & bit) == 0) {
        m->smallmap |= bit;
    } else {
        f = b->fd;
    }
    b->fd = p;
    f->bk = p;
    p->fd = f;
    p->bk = b;
}

void* tmalloc_small(mstate* m, uint64_t nb) {
    tchunk* t;
    tchunk* v;
    uint64_t rsize;
    unsigned long i;
    uint32_t leastbit = m->treemap & static_cast<uint32_t>(-static_cast<int32_t>(m->treemap));
    _BitScanForward(&i, leastbit);
    v = t = m->treebins[i];
    rsize = (t->head & ~7ULL) - nb;

    while ((t = t->child[0] ? t->child[0] : t->child[1]) != nullptr) {
        uint64_t trem = (t->head & ~7ULL) - nb;
        if (trem < rsize) {
            rsize = trem;
            v = t;
        }
    }

    tchunk* r = reinterpret_cast<tchunk*>(reinterpret_cast<uint8_t*>(v) + nb);
    tchunk* x = v->bk;
    tchunk* xp = v->parent;
    if (x != v) {
        tchunk* f = v->fd;
        f->bk = x;
        x->fd = f;
    } else {
        tchunk** rp = &v->child[1];
        if ((x = *rp) != nullptr || (rp = &v->child[0], (x = *rp) != nullptr)) {
            tchunk** cp;
            tchunk* c;
            for (;;) {
                cp = &x->child[1];
                c = *cp;
                if (c == nullptr) {
                    cp = &x->child[0];
                    c = *cp;
                    if (c == nullptr) {
                        break;
                    }
                }
                rp = cp;
                x = c;
            }
            *rp = nullptr;
        }
    }
    if (xp != nullptr) {
        if (v == m->treebins[v->index]) {
            m->treebins[v->index] = x;
            if (x == nullptr) {
                m->treemap &= ~(1u << v->index);
            }
        } else {
            if (xp->child[0] == v) {
                xp->child[0] = x;
            } else {
                xp->child[1] = x;
            }
        }
        if (x != nullptr) {
            tchunk* f;
            x->parent = xp;
            if ((f = v->child[0]) != nullptr) {
                x->child[0] = f;
                f->parent = x;
            }
            if ((f = v->child[1]) != nullptr) {
                x->child[1] = f;
                f->parent = x;
            }
        }
    }

    if (rsize < 0x20) {
        v->head = (rsize + nb) | 3ULL;
        reinterpret_cast<mchunk*>(reinterpret_cast<uint8_t*>(v) + rsize + nb)->head |= 1ULL;
    } else {
        v->head = nb | 3ULL;
        r->head = rsize | 1ULL;
        reinterpret_cast<mchunk*>(reinterpret_cast<uint8_t*>(r) + rsize)->prev_foot = rsize;
        if (m->dvsize != 0) {
            insert_small_chunk(m, m->dv, m->dvsize);
        }
        m->dvsize = rsize;
        m->dv = reinterpret_cast<mchunk*>(r);
    }
    return reinterpret_cast<uint8_t*>(v) + 0x10;
}

}  // namespace dlmalloc
}  // namespace hks
}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_dlmalloc_tmalloc_small

// @f4 0x141a197d0
namespace ns_hkbInternal_hks_defaultOutOfMemory {
// Same code as 0x1416dcfd0 (matched). Original name unknown.
int hkbInternal_hks_defaultOutOfMemory()
{
    return 0;
}
}   // namespace ns_hkbInternal_hks_defaultOutOfMemory

// @f4 0x141a197e0
namespace ns_hkbInternal_hks_defaultLowWarn {
// Same code as 0x140043a30 (matched). Original name unknown.

void hkbInternal_hks_defaultLowWarn()
{
}
}   // namespace ns_hkbInternal_hks_defaultLowWarn

// @f4 0x141a197f0
namespace ns_hkbInternal_hks_pushCompatibilityErrorString {
namespace hkbInternal {
    struct lua_State;
}

namespace hkbInternal { namespace hks {
    void pushCompatibilityErrorString(hkbInternal::lua_State*, char);
}}

namespace hkbInternal {
    // src: PC_PDB_2019 0x141a52750
    void hksi_lua_pushlstring(hkbInternal::lua_State*, const char*, unsigned __int64);

    // src: PC_PDB_2019 0x141a036c0
    void hksi_lua_concat(hkbInternal::lua_State*, int);
}

// src: PC_PDB_2019 0x141a197f0 (function name)
// src: PDB 1.10.155 (parameter names)
void hkbInternal::hks::pushCompatibilityErrorString(hkbInternal::lua_State* s, char bits)
{
    int value;

    hkbInternal::hksi_lua_pushlstring(s, "Header mismatch when loading bytecode. The following build settings differ:", 0x4b);
    value = 1;
    if ((bits & 1U) == 0)
    {
        hkbInternal::hksi_lua_pushlstring(s, " HKS_GETGLOBAL_MEMOIZATION", 0x1a);
        value = 2;
    }
    if ((bits & 2U) == 0)
    {
        hkbInternal::hksi_lua_pushlstring(s, " HKS_STRUCTURE_EXTENSION_ON", 0x1b);
        value = value + 1;
    }
    if ((bits & 4U) != 0)
    {
        hkbInternal::hksi_lua_pushlstring(s, " HKS_SELF", 9);
        value = value + 1;
    }
    if ((bits & 8U) != 0)
    {
        hkbInternal::hksi_lua_pushlstring(s, " HKS_WITHDOUBLES", 0x10);
        value = value + 1;
    }
    if ((bits & 0x10U) != 0)
    {
        hkbInternal::hksi_lua_pushlstring(s, " HKS_WITHNATIVEINT", 0x12);
        value = value + 1;
    }
    hkbInternal::hksi_lua_concat(s, value);
}
}   // namespace ns_hkbInternal_hks_pushCompatibilityErrorString

// @f4 0x141a198d0
namespace ns_hkbInternal_hks_BytecodeReader_ctor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0;
    void* m8;
    void* m10;
    uint8_t pad18[0x50];
    int m68;
    uint8_t pad6c[0xc];
    void* m78;
    void* m80;
    unsigned char m88;
    uint8_t pad89[0x3];
    int m8c;
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10;
};

struct Object3
{
    uint8_t pad0[0x158];
    void* m158;
};

void hkbInternal_hks_BytecodeReader_Reader_ctor(void*, void*, void*, void*, void*, void*);

void* hkbInternal_hks_BytecodeReader_ctor(Object* apArg1, Object2* apArg2, void* apArg3, void* apArg4, void* apArg5, void* apArg6, void* apArg7)
{
    apArg1->m0 = apArg2;
    hkbInternal_hks_BytecodeReader_Reader_ctor(&apArg1->m10, apArg2, apArg3, apArg4, apArg5, apArg6);
    apArg1->m68 = 0;
    apArg1->m80 = apArg7;
    apArg1->m78 = 0;
    apArg1->m88 = 0;
    apArg1->m8c = 0;
    apArg1->m8 = apArg2->m10->m158;
    apArg2->m10->m158 = apArg1;
    apArg1->m10 = apArg1;
    return apArg1;
}
}   // namespace ns_hkbInternal_hks_BytecodeReader_ctor

// @f4 0x141a19960
namespace ns_hkbInternal_hks_BytecodeReader_dtor {
// src: PC_PDB_2019 0x141a19960

namespace hkbInternal
{
class HksCompilerSettings;

namespace hks
{
class BytecodeReader;
class Method;

class HksGlobal
{
public:
    unsigned char m_reserved[0x158];
    BytecodeReader* m_bytecodeReader;
};

struct lua_State
{
    unsigned char m_reserved[16];
    HksGlobal* m_global;
};

class BytecodeReader
{
public:
    class Reader
    {
    public:
        void hkbInternal_hks_BytecodeReader_Reader_dtor();

    private:
        unsigned char m_reserved[88];
    };

    ~BytecodeReader();

private:
    lua_State* m_state;
    BytecodeReader* m_next;
    Reader m_reader;
    unsigned int m_ccallDepth;
    const char* m_chunkName;
    Method* m_method;
    const HksCompilerSettings* m_compilerSettings;
    char m_formatVersion;
    int m_prototypesDataPlace;
};

BytecodeReader::~BytecodeReader()
{
    m_state->m_global->m_bytecodeReader = m_next;
    m_reader.hkbInternal_hks_BytecodeReader_Reader_dtor();
}
}
}
}   // namespace ns_hkbInternal_hks_BytecodeReader_dtor

// @f4 0x141a19990
namespace ns_hkbInternal_hks_BytecodeReader_readBytecode {
namespace hkbInternal
{
struct HksObject
{
    int t;
    void* value;
};
struct lua_State
{
    char stateHeader[0x48];
    struct ApiStack
    {
        HksObject* top;
        HksObject* base;
    } m_apistack;
};
void hksi_lua_createtable(lua_State*, int, int);
void hksi_lua_pushlstring(lua_State*, const char*, size_t);
const void* hksi_lua_topointer(lua_State*, int);
namespace hks
{
extern const char string_1735[], HKS_DUMP_SIGNATURE[], string_1736[], string_1737[], string_1738[],
    string_1741[];
void pushCompatibilityErrorString(lua_State*, char);
enum AllocTypes
{
    ALLOC_METHOD = 5
};
void* getMemoryNoSweep(lua_State*, size_t, AllocTypes);
class InternString;
struct Method
{
    char gcHeader[16];
    char body[64];
};
class BytecodeReader;
struct StructProto
{
    static int undumpPrototypes(lua_State*, int, BytecodeReader*);
};
struct HashTable
{
    char tableHeader[0x1c];
    unsigned lastIndex;
};
struct HksCompilerSettings
{
    char options[24];
    unsigned sharingMode;
};
struct BytecodeHeader
{
    char signature[4];
    char version, format, endian, intSize, sizeTSize, instructionSize, numberSize, integral, compatibility,
        shared;
};
// This specialization reads exactly four bytes into a signed integer.
extern int hkbInternal_hks_BytecodeReader_Reader_readInt(void*, int&);
class BytecodeReader
{
  public:
    int readBytecode(const char* name);

  protected:
    class Reader
    {
        friend class BytecodeReader;

      protected:
        template <int width> int readBytes(char*, size_t);
        char input[0x34];
        int swapEndian;
        int sizeTSize;
        char bufferState[0x1c];
        __forceinline int checkInt(int ok, int& value, int expected)
        {
            value = 0;
            return ok && hkbInternal_hks_BytecodeReader_Reader_readInt(this, value) && value == expected;
        }
        __forceinline int checkType(int ok, int& value, int tag, const char* expected)
        {
            ok = checkInt(ok, value, tag);
            value = 0;
            if (!ok || !hkbInternal_hks_BytecodeReader_Reader_readInt(this, value))
                return 0;
            const int length = value;
            char typeName[32];
            return readBytes<1>(typeName, length) && !typeName[length - 1] && !strcmp(typeName, expected);
        }
    };
    lua_State* m_state;
    void* m_input;
    Reader m_reader;
    unsigned m_depth;
    const char* m_name;
    Method* m_function;
    HksCompilerSettings* m_settings;
    char m_format;
    int m_storagePlace;
    int readFunction(Method*, InternString*);
    int updateStructBytecodes(Method*);
};

// src: PC_PDB_2019 0x141a19990
int BytecodeReader::readBytecode(const char* name)
{
    hksi_lua_createtable(m_state, 0, 0);
    m_storagePlace = int(m_state->m_apistack.top - m_state->m_apistack.base);
    m_name = name == HKS_DUMP_SIGNATURE ? string_1735 : name;
    BytecodeHeader header;
    int ok = m_reader.readBytes<1>(reinterpret_cast<char*>(&header), sizeof(header));
    if (ok)
    {
        ok = !memcmp(header.signature, HKS_DUMP_SIGNATURE, 4) && header.version == 0x51;
        m_format = header.format;
        ok = ok && m_format == 14;
        m_reader.swapEndian = header.endian != 1;
        ok = ok && header.intSize == 4 && (header.sizeTSize == 4 || header.sizeTSize == 8);
        m_reader.sizeTSize = header.sizeTSize;
        ok = ok && header.instructionSize == 4 && header.numberSize == 4 && !header.integral;
        if (ok)
        {
            if (header.compatibility != 3)
            {
                pushCompatibilityErrorString(m_state, header.compatibility);
                return 0;
            }
            if (m_settings->sharingMode == 2)
            {
                if (header.shared != 1)
                {
                    hksi_lua_pushlstring(m_state, string_1736, 64);
                    return 0;
                }
            }
            else if (m_settings->sharingMode <= 1)
            {
                if (header.shared)
                {
                    hksi_lua_pushlstring(m_state, string_1737, 55);
                    return 0;
                }
                if (m_settings->sharingMode == 1 && m_reader.swapEndian)
                {
                    hksi_lua_pushlstring(m_state, string_1738, 64);
                    return 0;
                }
            }
        }
        int value;
        ok = m_reader.checkInt(ok, value, 13);
        ok = m_reader.checkType(ok, value, 0, "TNIL");
        ok = m_reader.checkType(ok, value, 1, "TBOOLEAN");
        ok = m_reader.checkType(ok, value, 2, "TLIGHTUSERDATA");
        ok = m_reader.checkType(ok, value, 3, "TNUMBER");
        ok = m_reader.checkType(ok, value, 4, "TSTRING");
        ok = m_reader.checkType(ok, value, 5, "TTABLE");
        ok = m_reader.checkType(ok, value, 6, "TFUNCTION");
        ok = m_reader.checkType(ok, value, 7, "TUSERDATA");
        ok = m_reader.checkType(ok, value, 8, "TTHREAD");
        ok = m_reader.checkType(ok, value, 9, "TIFUNCTION");
        ok = m_reader.checkType(ok, value, 10, "TCFUNCTION");
        ok = m_reader.checkType(ok, value, 11, "TUI64");
        ok = m_reader.checkType(ok, value, 12, "TSTRUCT");
    }
    if (!ok)
    {
        hksi_lua_pushlstring(m_state, "Header mismatch when loading bytecode.", 38);
    }
    else
    {
        m_function = static_cast<Method*>(getMemoryNoSweep(m_state, sizeof(Method), ALLOC_METHOD));
        memset(m_function->body, 0, sizeof(m_function->body));
        ok = readFunction(m_function, 0) && StructProto::undumpPrototypes(m_state, m_storagePlace, this);
        const HashTable* table = static_cast<const HashTable*>(hksi_lua_topointer(m_state, m_storagePlace));
        if (table->lastIndex + 1)
        {
            if (m_settings->sharingMode == 0)
                ok = ok && updateStructBytecodes(m_function);
            else
            {
                hksi_lua_pushlstring(m_state, string_1741, 83);
                return 0;
            }
        }
    }
    return ok;
}
}
}
}   // namespace ns_hkbInternal_hks_BytecodeReader_readBytecode

// @f4 0x141a1a320
namespace ns_hkbInternal_hks_BytecodeReader_getReadMethod {
// Stand-in for the class that owns hkbInternal_hks_BytecodeReader_getReadMethod; its layout is not yet in the
// shared headers. Only the slot this getter reads is meaningful here.
class Unk {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;

    void* hkbInternal_hks_BytecodeReader_getReadMethod();
};

// Returns the pointer stored at offset 0x78.
void* Unk::hkbInternal_hks_BytecodeReader_getReadMethod()
{
    return unk78;
}
}   // namespace ns_hkbInternal_hks_BytecodeReader_getReadMethod

// @f4 0x141a1a330
namespace ns_hkbInternal_hks_BytecodeReader_readFunction {
extern int hkbInternal_hks_BytecodeReader_Reader_readInt(void *, int &);
namespace hkbInternal {
struct lua_State;
struct HksCompilerSettings {
  char config[24];
  int sharing;
};
namespace hks {
class InternString;
enum AllocTypes {
  MethodAllocation = 5,
  InstructionAllocation = 10,
  ChildAllocation = 11
};
void *getMemoryNoHeader(lua_State *, size_t, AllocTypes);
void *getMemoryNoSweep(lua_State *, size_t, AllocTypes);
struct Method {
  struct DebugInfo {
    char lineData[40];
    InternString *source;
  };
  template <class T> struct Array {
    unsigned size;
    T *data;
  };
  char gcHeader[16];
  unsigned short num_upvals, m_numRegisters;
  unsigned char num_params, m_flags;
  Array<const unsigned> instructions;
  Array<void *> constants;
  Array<Method *> children;
  DebugInfo *m_debug;
  static void *operator new(size_t n, lua_State *state) {
    Method *fun =
        static_cast<Method *>(getMemoryNoSweep(state, n, MethodAllocation));
    memset(&fun->num_upvals, 0, sizeof(Method) - sizeof(fun->gcHeader));
    return fun;
  }
};
class BytecodeReader {
  class Reader {
    char streamState[88];
    friend class BytecodeReader;

  protected:
    int readByte(unsigned char &);
    int readSize(size_t &);
    int readVars(char *, size_t, size_t);
    void readAlignmentBytes();
    void *getNextReadPos();
    template <int Mode> int readBytes(char *, size_t);
  };
  lua_State *m_state;
  BytecodeReader *m_next;
  Reader m_reader;
  unsigned m_ccallDepth;
  const char *m_chunkName;
  Method *m_method;
  const HksCompilerSettings *m_compilerSettings;

protected:
  void signalError(const char *);
  int readConstants(Method *);
  int readDebug(Method::DebugInfo **, InternString *);
  int readFunction(Method *, InternString *);
};
// src: PC_PDB_2019 0x141a1a330
int BytecodeReader::readFunction(Method *fun, InternString *parent_name) {
  if (++m_ccallDepth > 128) {
    signalError("code too deep");
    return 0;
  }
  int success;
  {
    int tempVal = 0;
    success = hkbInternal_hks_BytecodeReader_Reader_readInt(&m_reader, tempVal) != 0;
    fun->num_upvals = static_cast<unsigned short>(tempVal);
    success = success && hkbInternal_hks_BytecodeReader_Reader_readInt(&m_reader, tempVal);
    fun->num_params = static_cast<unsigned char>(tempVal);
    success = success && m_reader.readByte(fun->m_flags);
    if (m_compilerSettings->sharing == 1)
      fun->m_flags |= 8;
    else if (m_compilerSettings->sharing == 2)
      fun->m_flags |= 24;
    success = success && hkbInternal_hks_BytecodeReader_Reader_readInt(&m_reader, tempVal);
    fun->m_numRegisters = static_cast<unsigned short>(tempVal);
  }
  {
    size_t sz = 0;
    success = success && m_reader.readSize(sz);
    fun->instructions.size = static_cast<unsigned>(sz);
  }
  fun->instructions.data = 0;
  if (success && fun->instructions.size) {
    if (m_compilerSettings->sharing == 0) {
      fun->instructions.data = static_cast<unsigned *>(getMemoryNoHeader(
          m_state, size_t(fun->instructions.size) * sizeof(unsigned),
          InstructionAllocation));
      m_reader.readAlignmentBytes();
      success =
          success &&
          m_reader.readVars(reinterpret_cast<char *>(
                                const_cast<unsigned *>(fun->instructions.data)),
                            size_t(fun->instructions.size) * sizeof(unsigned),
                            sizeof(unsigned)) != 0;
    } else if (m_compilerSettings->sharing == 1) {
      m_reader.readAlignmentBytes();
      const unsigned *inBytecode =
          static_cast<unsigned *>(m_reader.getNextReadPos());
      success =
          success && m_reader.readBytes<0>(0, size_t(fun->instructions.size) *
                                                  sizeof(unsigned)) != 0;
      if (success)
        fun->instructions.data = inBytecode;
      success = success && fun->instructions.data;
    } else if (m_compilerSettings->sharing == 2) {
      size_t lsz = 0;
      success = success && m_reader.readSize(lsz) != 0;
      if (success)
        fun->instructions.data = reinterpret_cast<const unsigned *>(lsz);
      success = success && fun->instructions.data;
    }
  }
  success = success && readConstants(fun);
  {
    int hasDebug;
    hkbInternal_hks_BytecodeReader_Reader_readInt(&m_reader, hasDebug);
    if (hasDebug)
      success = success && readDebug(&fun->m_debug, parent_name);
  }
  {
    int numChildren = 0;
    success = success && hkbInternal_hks_BytecodeReader_Reader_readInt(&m_reader, numChildren);
    if (success && numChildren > 0) {
      size_t bytes = sizeof(Method *) * numChildren;
      fun->children.data = static_cast<Method **>(
          getMemoryNoHeader(m_state, bytes, ChildAllocation));
      memset(fun->children.data, 0, bytes);
      for (int i = 0; success && i < numChildren; ++i) {
        Method *child = new (m_state) Method;
        fun->children.data[i] = child;
        fun->children.size = i + 1;
        success = success &&
                  readFunction(child, !fun->m_debug ? 0 : fun->m_debug->source);
      }
    }
  }
  --m_ccallDepth;
  return success;
}
} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_BytecodeReader_readFunction

// @f4 0x141a1a6a0
namespace ns_hkbInternal_hks_BytecodeReader_signalError {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x68];
    void* m70; // +0x70
};

void hkbInternal_hksi_lua_pushfstring(void*, const char*, void*, void*);

void hkbInternal_hks_BytecodeReader_signalError(Object* apArg1, void* apArg2)
{
    hkbInternal_hksi_lua_pushfstring(apArg1->m0, "%s: %s in precompiled chunk", apArg1->m70, apArg2);
}
}   // namespace ns_hkbInternal_hks_BytecodeReader_signalError

// @f4 0x141a1a6c0
namespace ns_hkbInternal_hks_BytecodeReader_readConstants {
extern const char string_1734[];
extern int hkbInternal_hks_BytecodeReader_Reader_readInt(void *, unsigned &);
namespace hkbInternal {
struct lua_State;
struct HksCompilerSettings {
  char config[24];
  int sharing;
  unsigned m_enableIntLiterals;
};
namespace hks {
class InternString;
enum AllocTypes { ConstantAllocation = 6 };
void *getMemoryNoHeader(lua_State *, size_t, AllocTypes);
struct Object {
  int type;
  union {
    InternString *string;
    size_t userdata;
    int boolean;
    float number;
  } value;
};
struct Method {
  struct DebugInfo {
    char lineData[40];
    InternString *source;
  };
  template <class T> struct Array {
    unsigned size;
    T *data;
  };
  char gcHeader[16];
  unsigned short num_upvals, m_numRegisters;
  unsigned char num_params, m_flags;
  Array<const unsigned> instructions;
  Array<Object> constants;
  Array<Method *> children;
  DebugInfo *m_debug;
};
class BytecodeReader {
  class Reader {
    char streamState[88];
    friend class BytecodeReader;

  protected:
    int readByte(unsigned char &);
    int readNumber(float &);
    int readString(InternString *&);
    int readSize(size_t &);
  };
  lua_State *m_state;
  BytecodeReader *m_next;
  Reader m_reader;
  unsigned m_ccallDepth;
  const char *m_chunkName;
  Method *m_method;
  const HksCompilerSettings *m_compilerSettings;

protected:
  void signalError(const char *);
  int readConstants(Method *);
};

// src: PC_PDB_2019 0x141a1a6c0
int BytecodeReader::readConstants(Method *fun) {
  unsigned count;
  int success;
  {
    unsigned numConsts = 0;
    success = hkbInternal_hks_BytecodeReader_Reader_readInt(&m_reader, numConsts);
    count = numConsts;
  }
  fun->constants.size = count;
  if (success && count) {
    fun->constants.data = static_cast<Object *>(getMemoryNoHeader(
        m_state, size_t(count) * sizeof(Object), ConstantAllocation));
    memset(fun->constants.data, 0,
           size_t(fun->constants.size) * sizeof(Object));
    for (unsigned i = 0; success && i < fun->constants.size; ++i) {
      Object &t = fun->constants.data[i];
      unsigned char oType;
      {
        unsigned char type = 14;
        success = success && m_reader.readByte(type);
        oType = type;
      }
      switch (oType) {
      case 0:
        t.type = 0;
        break;
      case 1: {
        unsigned char value = 0;
        success = success && m_reader.readByte(value);
        t.type = 1;
        t.value.boolean = value;
        break;
      }
      case 2: {
        if (m_compilerSettings->m_enableIntLiterals & 1) {
          size_t uData = 0;
          success = success && m_reader.readSize(uData);
          t.type = 2;
          t.value.userdata = uData;
        } else
          signalError(string_1734);
        break;
      }
      case 3: {
        float value = 0;
        success = success && m_reader.readNumber(value);
        t.type = 3;
        t.value.number = value;
        break;
      }
      case 4: {
        InternString *value = 0;
        success = success && m_reader.readString(value);
        t.type = 4;
        t.value.string = value;
        break;
      }
      default:
        signalError("bad constant");
        return 0;
      }
    }
  } else
    fun->constants.data = 0;
  return success;
}
} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_BytecodeReader_readConstants

// @f4 0x141a1a8e0
namespace ns_hkbInternal_hks_BytecodeReader_readDebug {
extern int hkbInternal_hks_BytecodeReader_Reader_readInt(void *, unsigned &);
namespace hkbInternal {
namespace hks {
class StringTable;
}
struct GlobalState;
struct lua_State {
  char header[16];
  GlobalState *m_global;
};
namespace hks {
class InternString;
enum AllocTypes { DebugInfoAllocation = 37 };
void *getMemoryNoHeader(lua_State *, size_t, AllocTypes);
class StringTable {
public:
  InternString *internPinned(lua_State *, const char *, size_t);
};
} // namespace hks
struct GlobalState {
  char state[0x1a8];
  hks::StringTable m_stringTable;
};
namespace hks {
class Method {
public:
  template <class T> struct Array {
    unsigned size;
    T *data;
  };
  struct LocalInfo {
    InternString *name;
    unsigned start_pc, end_pc;
  };
  struct DebugInfo {
    unsigned line_defined, last_line_defined;
    Array<unsigned> lineInfo;
    Array<InternString *> upvalInfo;
    InternString *source, *name;
    Array<LocalInfo> localInfo;
  };
};
class BytecodeReader {
  class Reader {
    char streamState[88];
    friend class BytecodeReader;

  protected:
    int readString(InternString *&);
    int readVars(char *, size_t, size_t);
    int readWord(unsigned &value) { return hkbInternal_hks_BytecodeReader_Reader_readInt(this, value); }
  };
  lua_State *m_state;
  BytecodeReader *m_next;
  Reader m_reader;

protected:
  int readDebug(Method::DebugInfo **debug, InternString *parent_name);
};
// src: PC_PDB_2019 0x141a1a8e0
int BytecodeReader::readDebug(Method::DebugInfo **debug,
                              InternString *parent_name) {
  int success = 1;
  unsigned numLineInfo;
  {
    unsigned count = 0;
    success = success && m_reader.readWord(count);
    numLineInfo = count;
  }
  unsigned numLocals;
  {
    unsigned count = 0;
    success = success && m_reader.readWord(count);
    numLocals = count;
  }
  unsigned numupvalues;
  {
    unsigned count = 0;
    success = success && m_reader.readWord(count);
    numupvalues = count;
  }
  Method::DebugInfo *info = static_cast<Method::DebugInfo *>(getMemoryNoHeader(
      m_state,
      sizeof(Method::DebugInfo) + sizeof(unsigned) * size_t(numLineInfo) +
          sizeof(Method::LocalInfo) * size_t(numLocals) +
          sizeof(InternString *) * size_t(numupvalues),
      DebugInfoAllocation));
  *debug = info;
  info->localInfo.size = numLocals;
  info->upvalInfo.size = numupvalues;
  info->lineInfo.size = numLineInfo;
  {
    unsigned tempVal = 0;
    success = success && m_reader.readWord(tempVal);
    info->line_defined = tempVal;
    success = success && m_reader.readWord(tempVal);
    info->last_line_defined = tempVal;
  }
  success = success && m_reader.readString(info->source);
  if (success) {
    if (!info->source) {
      if (parent_name)
        info->source = parent_name;
      else
        info->source =
            m_state->m_global->m_stringTable.internPinned(m_state, "=?", 2);
    }
    success = success && m_reader.readString(info->name);
  }
  if (success && numLineInfo) {
    info->lineInfo.data = reinterpret_cast<unsigned *>(info + 1);
    success = success &&
              m_reader.readVars(reinterpret_cast<char *>(info->lineInfo.data),
                                sizeof(unsigned) * info->lineInfo.size,
                                sizeof(unsigned));
  }
  if (success && numLocals) {
    info->localInfo.data = reinterpret_cast<Method::LocalInfo *>(
        reinterpret_cast<unsigned *>(info + 1) + info->lineInfo.size);
    for (unsigned i = 0; success && i < info->localInfo.size; ++i) {
      Method::LocalInfo &local = info->localInfo.data[i];
      success = success && m_reader.readString(local.name) &&
                m_reader.readWord(local.start_pc) &&
                m_reader.readWord(local.end_pc);
    }
  }
  if (success && static_cast<int>(numupvalues) > 0) {
    info->upvalInfo.data = reinterpret_cast<InternString **>(
        reinterpret_cast<Method::LocalInfo *>(
            reinterpret_cast<unsigned *>(info + 1) + info->lineInfo.size) +
        info->localInfo.size);
    for (unsigned i = 0; success && i < info->upvalInfo.size; ++i)
      success = success && m_reader.readString(info->upvalInfo.data[i]);
  }
  return success;
}
} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_BytecodeReader_readDebug

// @f4 0x141a1ab80
namespace ns_hkbInternal_hks_BytecodeReader_updateStructBytecodes {
namespace hkbInternal {
extern const char string_1742[];
struct lua_State;
struct HksCompilerSettings;
const void *hksi_lua_topointer(lua_State *, int);
void hksi_lua_pushlstring(lua_State *, const char *, size_t);

namespace hks {
struct HashTable;

struct Method {
  template <class T> struct Array {
    unsigned size;
    T *data;
  };
  char gcHeader[16];
  unsigned short num_upvals, m_numRegisters;
  unsigned char num_params, m_flags;
  Array<const unsigned> instructions;
  Array<void *> constants;
  Array<Method *> children;
};

enum Opcode {
  HKS_OPCODE_NEWSTRUCT = 75,
  HKS_OPCODE_SETSLOTS = 80,
  HKS_OPCODE_SETSLOTMT = 81,
  HKS_OPCODE_CHECKTYPES = 83,
  HKS_OPCODE_CHECKTYPE_D = 89
};

class BytecodeReader {
  lua_State *m_state;
  BytecodeReader *m_next;
  char m_reader[88];
  unsigned m_ccallDepth;
  const char *m_chunkName;
  Method *m_method;
  const HksCompilerSettings *m_compilerSettings;
  char m_formatVersion;
  int m_prototypesDataPlace;

protected:
  int convertLoadedProtoIdToNewId(HashTable *, unsigned, unsigned short &);
  int updateStructBytecodes(Method *fun);
};

// src: PC_PDB_2019 0x141a1ab80
int BytecodeReader::updateStructBytecodes(Method *fun) {
  HashTable *protoData = static_cast<HashTable *>(
      const_cast<void *>(hksi_lua_topointer(m_state, m_prototypesDataPlace)));
  int success = 1;
  for (unsigned *pc = const_cast<unsigned *>(fun->instructions.data);
       success && pc < fun->instructions.data + fun->instructions.size; ++pc) {
    unsigned short newProtoId;
    size_t opcode = static_cast<signed char>(*pc >> 25) & size_t(0x7f);
    if (opcode == HKS_OPCODE_NEWSTRUCT || opcode == HKS_OPCODE_SETSLOTS) {
      unsigned *payload;
      if (pc + 1 < fun->instructions.data + fun->instructions.size) {
        payload = pc + 1;
      } else {
        hksi_lua_pushlstring(m_state, string_1742, 25);
        success = 0;
        payload = 0;
      }
      newProtoId = 0;
      if (success && convertLoadedProtoIdToNewId(
                         protoData, (*payload >> 8) & 0x1ffff, newProtoId)) {
        success = 1;
        *payload &= ~0x1ffff00u;
        *payload |= (size_t(newProtoId) << 8) & 0x1ffff00;
      } else
        success = 0;
    } else if (opcode == HKS_OPCODE_SETSLOTMT) {
      if (((*pc >> 21) & 15) != 12)
        continue;
      unsigned *payload;
      if (pc + 1 < fun->instructions.data + fun->instructions.size) {
        payload = pc + 1;
      } else {
        hksi_lua_pushlstring(m_state, string_1742, 25);
        success = 0;
        payload = 0;
      }
      newProtoId = 0;
      if (success && convertLoadedProtoIdToNewId(
                         protoData, (*payload >> 8) & 0x1ffff, newProtoId)) {
        success = 1;
        *payload &= ~0x1ffff00u;
        *payload |= (size_t(newProtoId) << 8) & 0x1ffff00;
      } else
        success = 0;
    } else if (opcode == HKS_OPCODE_CHECKTYPES ||
               opcode == HKS_OPCODE_CHECKTYPE_D) {
      newProtoId = 0;
      if (success && convertLoadedProtoIdToNewId(
                         protoData, (*pc >> 8) & 0x1ffff, newProtoId)) {
        success = 1;
        *pc &= ~0x1ffff00u;
        *pc |= (size_t(newProtoId) << 8) & 0x1ffff00;
      } else
        success = 0;
    }
  }
  for (size_t i = 0; i < fun->children.size; ++i)
    success = success && updateStructBytecodes(fun->children.data[i]);
  return success;
}
} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_BytecodeReader_updateStructBytecodes

// @f4 0x141a1ad60
namespace ns_hkbInternal_hks_BytecodeReader_convertLoadedProtoIdToNewId {
namespace hkbInternal
{
	struct HksObject
	{
		unsigned int t;
		unsigned int pad;
		union { void* ptr; unsigned __int64 native; } v;
	};

	extern const char string_1743[];  // error message

	namespace hks
	{
		struct HashTable
		{
			HksObject getValue(const HksObject* key) const;
		};

		class BytecodeReader
		{
		public:
			int convertLoadedProtoIdToNewId(HashTable* protoData, unsigned int loadedId, unsigned short& newId);
		protected:
			void signalError(const char* msg);
		};

		// src: PC_PDB_2019 0x141a1ad60
		int BytecodeReader::convertLoadedProtoIdToNewId(HashTable* protoData, unsigned int loadedId, unsigned short& newId)
		{
			HksObject key;
			key.v.native = loadedId;
			key.t = 2;
			HksObject value = protoData->getValue(&key);
			if ((value.t & 0xF) != 2) {
				signalError(string_1743);
				return 0;
			}
			newId = static_cast<unsigned short>(value.v.native);
			return 1;
		}
	}
}
}   // namespace ns_hkbInternal_hks_BytecodeReader_convertLoadedProtoIdToNewId

// @f4 0x141a1ade0
namespace ns_hkbInternal_hks_BytecodeReader_Reader_ctor {
// addr: 0x141a1ade0
// src: reasoned from class layout in this build

struct Reader
{
    void* m00;          // 00
    void* m08;          // 08
    void* m10;          // 10
    void* m18;          // 18
    uint64_t m20;       // 20
    void* m28;          // 28
    uint32_t m30;       // 30
    char pad34[4];      // 34
    uint32_t m38;       // 38
    char pad3c[4];      // 3c
    uint64_t m40;       // 40
    uint64_t m48;       // 48
    uint64_t m50;       // 50
};

Reader* hkbInternal_hks_BytecodeReader_Reader_ctor(Reader* self, void* a2, void* a3, void* a4, void* a5, uint64_t a6)
{
    self->m00 = 0;
    self->m08 = a2;
    self->m10 = a3;
    self->m18 = a4;
    self->m20 = a6;
    self->m28 = a5;
    self->m30 = 0;
    self->m38 = 0;
    self->m40 = 0;
    self->m48 = 0;
    self->m50 = 0;
    return self;
}
}   // namespace ns_hkbInternal_hks_BytecodeReader_Reader_ctor

// @f4 0x141a1ae30
namespace ns_hkbInternal_hks_BytecodeReader_Reader_dtor {
extern void hkbInternal_hks_MemoryManager_release(uint64_t, uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_BytecodeReader_Reader_dtor(int64_t argument1)
{
  if (*(int64_t *)(argument1 + 0x40) == 0) {
    return;
  }
  hkbInternal_hks_MemoryManager_release((uint64_t)(*(uint64_t *)(*(int64_t *)(argument1 + 8) + 0x10)), (uint64_t)(*(int64_t *)(argument1 + 0x40)), (uint64_t)(*(uint64_t *)(argument1 + 0x48)), (uint64_t)(0xc));
  return;
}
}   // namespace ns_hkbInternal_hks_BytecodeReader_Reader_dtor

// @f4 0x141a1ae60
namespace ns_hkbInternal_hks_BytecodeReader_Reader_readVars {
namespace hkbInternal { namespace hks {

class BytecodeReader
{
public:
    class Reader
    {
    protected:
        enum StreamState { };

        int readVars(char* destination, unsigned __int64 byteCount, unsigned __int64 varSize);
        template <int N>
        int readBytes(char* destination, unsigned __int64 byteCount);
        void signalError(const char* message);

        BytecodeReader* m_owner;                    // +0
        void*           m_state;                    // +8
        void*           m_reader;                   // +16
        void*           m_readerData;               // +24
        unsigned __int64 m_bytesRemaining;          // +32
        const char*     m_bufferPos;                // +40
        StreamState     m_streamState;              // +48
        int             m_endianSwap;               // +52
        unsigned int    m_sizeTSize;                // +56
        char*           m_stringbuffer;             // +64
        unsigned __int64 m_stringbuffersize;        // +72
        unsigned __int64 m_offset;                  // +80
    };
};

}}

extern const char string_1733[];

// src: PC_PDB_2019 0x141a1ae60
int hkbInternal::hks::BytecodeReader::Reader::readVars(char* destination, unsigned __int64 byteCount, unsigned __int64 varSize)
{
    int result = 0;

    if (readBytes<1>(destination, byteCount)) {
        if (m_endianSwap != 0) {
            uint8_t* p = reinterpret_cast<uint8_t*>(destination);

            switch (varSize) {
            case 1:
                result = 1;
                break;
            case 2:
                if (byteCount != 0) {
                    unsigned __int64 count = (byteCount - 1) / 2 + 1;
                    do {
                        uint8_t tmp = p[0];
                        p[0] = p[1];
                        p[1] = tmp;
                        p += 2;
                    } while (--count);
                }
                result = 1;
                break;
            case 4:
                if (byteCount != 0) {
                    uint8_t* q = p + 1;
                    unsigned __int64 count = (byteCount - 1) / 4 + 1;
                    do {
                        uint8_t tmp = q[-1];
                        q[-1] = q[2];
                        q[2] = tmp;
                        tmp = q[0];
                        q[0] = q[1];
                        q[1] = tmp;
                        q += 4;
                    } while (--count);
                }
                result = 1;
                break;
            case 8:
                if (byteCount != 0) {
                    uint8_t* q = p + 1;
                    byteCount = (byteCount - 1) / 8 + 1;
                    do {
                        uint8_t tmp = q[-1];
                        q[-1] = q[6];
                        q[6] = tmp;
                        tmp = q[0];
                        q[0] = q[5];
                        q[5] = tmp;
                        tmp = q[1];
                        q[1] = q[4];
                        q[4] = tmp;
                        tmp = q[2];
                        q[2] = q[3];
                        q[3] = tmp;
                        q += 8;
                    } while (--byteCount);
                }
                result = 1;
                break;
            default:
                signalError(string_1733);
                result = 0;
                break;
            }
        } else {
            result = 1;
        }
    }

    return result;
}
}   // namespace ns_hkbInternal_hks_BytecodeReader_Reader_readVars

// @f4 0x141a1afc0
namespace ns_hkbInternal_hks_BytecodeReader_Reader_readInt {
void hkbInternal_hks_BytecodeReader_Reader_readVars(void*, void*, int, int);

void hkbInternal_hks_BytecodeReader_Reader_readInt(void* apArg1, void* apArg2)
{
    hkbInternal_hks_BytecodeReader_Reader_readVars(apArg1, apArg2, 4, 4);
}
}   // namespace ns_hkbInternal_hks_BytecodeReader_Reader_readInt

// @f4 0x141a1afe0
namespace ns_hkbInternal_hks_BytecodeReader_Reader_readUint64 {
void hkbInternal_hks_BytecodeReader_Reader_readVars(void*, void*, int, int);

void hkbInternal_hks_BytecodeReader_Reader_readUint64(void* apArg1, void* apArg2)
{
    hkbInternal_hks_BytecodeReader_Reader_readVars(apArg1, apArg2, 8, 8);
}
}   // namespace ns_hkbInternal_hks_BytecodeReader_Reader_readUint64

// @f4 0x141a1b000
namespace ns_hkbInternal_hks_BytecodeReader_Reader_readSize {
struct ReadState
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t size;
};

uint32_t hkbInternal_hks_BytecodeReader_Reader_readVars(ReadState* state, void* value, uint64_t length, uint64_t capacity);

uint32_t hkbInternal_hks_BytecodeReader_Reader_readSize(ReadState* state, uint64_t* output)
{
    uint32_t size = state->size;

    if (size == 4)
    {
        uint32_t value;
        uint32_t result = hkbInternal_hks_BytecodeReader_Reader_readVars(state, &value, 4, 4);
        *output = value;
        return result;
    }
    else
    {
        uint64_t value;
        uint32_t result = hkbInternal_hks_BytecodeReader_Reader_readVars(state, &value, size, size);
        *output = value;
        return result;
    }
}
}   // namespace ns_hkbInternal_hks_BytecodeReader_Reader_readSize

// @f4 0x141a1b060
namespace ns_hkbInternal_hks_BytecodeReader_Reader_readNumber {
void hkbInternal_hks_BytecodeReader_Reader_readVars(void*, void*, int, int);

void hkbInternal_hks_BytecodeReader_Reader_readNumber(void* apArg1, void* apArg2)
{
    hkbInternal_hks_BytecodeReader_Reader_readVars(apArg1, apArg2, 4, 4);
}
}   // namespace ns_hkbInternal_hks_BytecodeReader_Reader_readNumber

// @f4 0x141a1b080
namespace ns_hkbInternal_hks_BytecodeReader_Reader_readString {
void hkbInternal_hks_MemoryManager_release(__int64, __int64, __int64, int);
__int64 hkbInternal_hks_StringTable_internPinned(__int64, __int64, __int64, __int64);
int hkbInternal_hks_BytecodeReader_Reader_readSize(__int64, __int64);
__int64 hkbInternal_hks_getMemoryNoHeader(__int64, __int64, int);
int hkbInternal_hks_BytecodeReader_Reader_readBytes_1(__int64, __int64, __int64);

int hkbInternal_hks_BytecodeReader_Reader_readString(__int64 obj, __int64 obj2)
{
    unsigned int value;
    __int64 value2;
    __int64 value3;
    unsigned int value4;
    unsigned int result;
    __int64 value5;
    __int64 value6;
    __int64 value7;
    __int64 value8;
    __int64 ptr;
    __int64 value9;
    __int64 value10;
    __int64 value11;
    value = hkbInternal_hks_BytecodeReader_Reader_readSize(obj, (__int64)&value3);
    value2 = value3;
    value4 = value;
    if (value != 0) {
        if (value2 == 0) {
            result = (unsigned int)value2 + 1;
            *(__int64*)obj2 = 0;
            goto done2;
        }
    }
    value5 = *(__int64*)((char*)obj + 0x48);
    if ((unsigned __int64)value2 > (unsigned __int64)value5) {
        value6 = *(__int64*)((char*)obj + 0x40);
        if (value6 != 0) {
            hkbInternal_hks_MemoryManager_release(*(__int64*)((char*)*(__int64*)((char*)obj + 8) + 0x10), value6, value5, 12);
        }
        value7 = *(__int64*)((char*)obj + 8);
        value8 = value2 + 16;
        *(__int64*)((char*)obj + 0x48) = value8;
        *(__int64*)((char*)obj + 0x40) = hkbInternal_hks_getMemoryNoHeader(value7, value8, 12);
    }
    if (value4 != 0) {
        if ((unsigned int)hkbInternal_hks_BytecodeReader_Reader_readBytes_1(obj, *(__int64*)((char*)obj + 0x40), value2) != 0) {
            ptr = *(__int64*)((char*)obj + 8);
            value9 = *(__int64*)((char*)obj + 0x40);
            value10 = value2 + -1;
            value11 = *(__int64*)((char*)ptr + 0x10);
            value4 = 1;
            *(__int64*)obj2 = hkbInternal_hks_StringTable_internPinned(value11 + 424, ptr, value9, value10);
            goto done;
        }
        value4 = 0;
    }
    done:
    result = value4;
    done2:
    return result;
}
}   // namespace ns_hkbInternal_hks_BytecodeReader_Reader_readString

// @f4 0x141a1b160
namespace ns_hkbInternal_hks_BytecodeReader_Reader_readByte {
void hkbInternal_hks_BytecodeReader_Reader_readVars(void*, void*, int, int);

void hkbInternal_hks_BytecodeReader_Reader_readByte(void* apArg1, void* apArg2)
{
    hkbInternal_hks_BytecodeReader_Reader_readVars(apArg1, apArg2, 1, 1);
}
}   // namespace ns_hkbInternal_hks_BytecodeReader_Reader_readByte

// @f4 0x141a1b180
namespace ns_hkbInternal_hks_BytecodeReader_Reader_getNextReadPos {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
    void* m28; // +0x28
    int m30; // +0x30
};

void hkbInternal_hks_BytecodeReader_Reader_getMore(Object*);
void hkbInternal_hks_BytecodeReader_Reader_signalError(Object*, const char*);

void* hkbInternal_hks_BytecodeReader_Reader_getNextReadPos(Object* apArg1)
{
    if (apArg1->m20 > 0)
    {
        return apArg1->m28;
    }
    hkbInternal_hks_BytecodeReader_Reader_getMore(apArg1);
    if (apArg1->m30 == 1)
    {
        hkbInternal_hks_BytecodeReader_Reader_signalError(apArg1, "unexpected end");
        return 0;
    }
    return apArg1->m28;
}
}   // namespace ns_hkbInternal_hks_BytecodeReader_Reader_getNextReadPos

// @f4 0x141a1b1d0
namespace ns_hkbInternal_hks_BytecodeReader_Reader_readAlignmentBytes {
// src: PC_PDB_2019 0x141a1b1d0
// hkbInternal::hks::BytecodeReader::Reader::readAlignmentBytes

extern "C" int hkbInternal_hks_BytecodeReader_Reader_readBytes_1(void* self, char* data, unsigned __int64 size);

namespace hkbInternal { namespace hks {

class BytecodeReader
{
public:
    class Reader
    {
    public:
        void readAlignmentBytes();

    private:
        unsigned char m_state[0x50];    // 0x00
        unsigned __int64 m_offset;      // 0x50
    };
};

} } // namespace hkbInternal::hks

void hkbInternal::hks::BytecodeReader::Reader::readAlignmentBytes()
{
    char buffer[4];
    hkbInternal_hks_BytecodeReader_Reader_readBytes_1(this, buffer, ((m_offset + 3) & ~static_cast<unsigned __int64>(3)) - m_offset);
}
}   // namespace ns_hkbInternal_hks_BytecodeReader_Reader_readAlignmentBytes

// @f4 0x141a1b200
namespace ns_hkbInternal_hks_BytecodeReader_Reader_getMore {
struct Loader
{
    uint64_t unk00;
    void* context;
    void* (*load)(void* context, void* arg, void** out);
    void* arg;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
};

void hkbInternal_hks_BytecodeReader_Reader_getMore(Loader* loader)
{
    void* out;
    void* result = loader->load(loader->context, loader->arg, &out);
    if (result != 0 && out != 0)
    {
        loader->unk20 = (uint64_t)out;
        loader->unk28 = (uint64_t)result;
    }
    else
    {
        loader->unk30 = 1;
    }
}
}   // namespace ns_hkbInternal_hks_BytecodeReader_Reader_getMore

// @f4 0x141a1b250
namespace ns_hkbInternal_hks_BytecodeReader_Reader_signalError {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void hkbInternal_hks_BytecodeReader_signalError(void*);

void hkbInternal_hks_BytecodeReader_Reader_signalError(Object* apArg1)
{
    hkbInternal_hks_BytecodeReader_signalError(apArg1->m0);
}
}   // namespace ns_hkbInternal_hks_BytecodeReader_Reader_signalError

// @f4 0x141a1b260
namespace ns_hkbInternal_hks_LookaheadReader_ctor {
struct Holder
{
    void* unk00;
    void* unk08;
    void* unk10;
    uint32_t unk18;
    uint32_t unk1c;
    void* unk20;
    uint8_t unk28;
};

typedef void* (*Callback)(void* a, void* b, void* out);

Holder* hkbInternal_hks_LookaheadReader_ctor(Holder* self, void* a, void* b, void* c)
{
    self->unk08 = b;
    self->unk00 = a;
    self->unk10 = c;
    self->unk18 = 1;
    Callback callback = (Callback)b;
    self->unk20 = callback(a, c, &self->unk28);
    return self;
}
}   // namespace ns_hkbInternal_hks_LookaheadReader_ctor

// @f4 0x141a1b2b0
namespace ns_hkbInternal_hks_LookaheadReader_reader {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace hkbInternal {
struct lua_State;
namespace hks {
class LookaheadReader
{
public:
    lua_State* const m_state;
    const char* (* const m_reader)(lua_State*, void*, unsigned __int64*);
    void* const m_userData;
    int m_read;
    const char* m_lastReadData;
    unsigned __int64 m_lastReadSize;
};
}
}

const char* hkbInternal_hks_LookaheadReader_reader(hkbInternal::lua_State* s, void* userData, unsigned __int64* size)
{
    hkbInternal::hks::LookaheadReader* reader = static_cast<hkbInternal::hks::LookaheadReader*>(userData);
    if (reader->m_read == 0)
    {
        reader->m_lastReadData = reader->m_reader(reader->m_state, reader->m_userData, &reader->m_lastReadSize);
    }
    *size = reader->m_lastReadSize;
    const char* data = reader->m_lastReadData;
    reader->m_read = 0;
    return data;
}
}   // namespace ns_hkbInternal_hks_LookaheadReader_reader

// @f4 0x141a1b300
namespace ns_hkbInternal_hks_LookaheadReader_hasNextByte {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
    void* m28; // +0x28
};


int hkbInternal_hks_LookaheadReader_hasNextByte(Object* apArg1)
{
    if (apArg1->m20 != 0)
    {
        if (apArg1->m28 > 0)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace ns_hkbInternal_hks_LookaheadReader_hasNextByte

// @f4 0x141a1b320
namespace ns_hkbInternal_hks_LookaheadReader_peekNextByte {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    unsigned char m0; // +0x0
};


int hkbInternal_hks_LookaheadReader_peekNextByte(Object* apArg1)
{
    return apArg1->m20->m0;
}
}   // namespace ns_hkbInternal_hks_LookaheadReader_peekNextByte

// @f4 0x141a1b330
namespace ns_hkbInternal_hks_OutOfMemoryError {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace hkbInternal {
struct HksObject
{
    void* t; // type tag (unsigned int) and padding
    void* v;
};

namespace hks {
struct HksGlobal
{
    uint8_t pad0[0x58];
    unsigned char m_collector; // GarbageCollector
    uint8_t pad59[0x2ff];
    HksObject staticStringEntry; // an entry of m_staticStringCache
};

struct ApiStack
{
    HksObject* top;
};
}

struct lua_State
{
    uint8_t pad0[0x10];
    hks::HksGlobal* m_global;
    uint8_t pad18[0x30];
    hks::ApiStack m_apistack;
};
}

void hkbInternal_hksi_hks_error(void*, unsigned int, void*);
void hkbInternal_hks_GarbageCollector_clearValue(void*);

namespace hkbInternal {
namespace hks {
// src: PC_PDB_2019 0x141a1b330
int OutOfMemoryError(lua_State* s, unsigned __int64 request)
{
    hkbInternal_hks_GarbageCollector_clearValue(&s->m_global->m_collector);
    HksObject* top = s->m_apistack.top;
    HksGlobal* global = s->m_global;
    s->m_apistack.top->t = s->m_global->staticStringEntry.t;
    top->v = global->staticStringEntry.v;
    s->m_apistack.top = top + 1;
    hkbInternal_hksi_hks_error(s, 0xffffff38, global);
    return 0;
}
}
}
}   // namespace ns_hkbInternal_hks_OutOfMemoryError

// @f4 0x141a1b390
namespace ns_hkbInternal_hks_getMemory {
void hkbInternal_hks_getMemoryGeneric_hkbInternal_hks_getMemoryAllocator_1();

void hkbInternal_hks_getMemory(void)
{
    hkbInternal_hks_getMemoryGeneric_hkbInternal_hks_getMemoryAllocator_1();
    return;
}
}   // namespace ns_hkbInternal_hks_getMemory

// @f4 0x141a1b3a0
namespace ns_hkbInternal_hks_getMemoryNoHeader {
void hkbInternal_hks_getMemoryGeneric_hkbScriptInternal();

void hkbInternal_hks_getMemoryNoHeader(void)
{
    hkbInternal_hks_getMemoryGeneric_hkbScriptInternal();
    return;
}
}   // namespace ns_hkbInternal_hks_getMemoryNoHeader

// @f4 0x141a1b3b0
namespace ns_hkbInternal_hks_getMemoryNoSweep {
void hkbInternal_hks_getMemoryGeneric_hkbScriptInternal_3();

void hkbInternal_hks_getMemoryNoSweep(void)
{
    hkbInternal_hks_getMemoryGeneric_hkbScriptInternal_3();
    return;
}
}   // namespace ns_hkbInternal_hks_getMemoryNoSweep

// @f4 0x141a1b3c0
namespace ns_hkbInternal_hks_tryGetMemoryNoHeader {
void hkbInternal_hks_getMemoryGeneric_hkbScriptInternal_2();

void hkbInternal_hks_tryGetMemoryNoHeader(void)
{
    hkbInternal_hks_getMemoryGeneric_hkbScriptInternal_2();
    return;
}
}   // namespace ns_hkbInternal_hks_tryGetMemoryNoHeader

// @f4 0x141a1b3d0
namespace ns_hkbInternal_hks_getTableMemory {
__int64 hkbInternal_hks_MemoryManager_allocate(__int64, __int64, int);
__int64 hkbInternal_hks_MemoryManager_allocateNoHeader(__int64, __int64, int);
void hkbInternal_hks_MemoryManager_release(__int64, __int64, __int64, int);
__int64 hkbInternal_hks_GarbageCollector_checkStep(__int64, __int64, int);
void hkbInternal_hks_GarbageCollector_stepNonIncremental(__int64, __int64, int);
void hkbInternal_hks_OutOfMemoryError(__int64, __int64);
void memset_2(__int64, int, __int64);

void hkbInternal_hks_getTableMemory(__int64 obj, __int64 value, __int64 value2, __int64 value3, __int64 obj2)
{
    __int64 value4;
    __int64 value5;
    __int64 value6;
    __int64 value7;
    __int64 value8;
    unsigned int index;
    __int64 value9;
    unsigned int value10;
    __int64 value11;
    __int64 value12;
    __int64 value13;
    __int64 value14;
    __int64 value15;
    value4 = *(__int64*)((char*)obj + 0x10);
    value5 = value + value2 + value3;
    value6 = value4 + 88;
    value7 = value5;
    hkbInternal_hks_GarbageCollector_checkStep(value6, obj, 3);
    value8 = 0;
    again:
    index = (unsigned int)value8;
    again2:
    value9 = hkbInternal_hks_MemoryManager_allocate(value4, value, 0);
    *(__int64*)obj2 = value9;
    value10 = (unsigned int)(unsigned char)(value9 != 0) & 1;
    if (value2 != 0) {
        value11 = hkbInternal_hks_MemoryManager_allocateNoHeader(value4, value2, 1);
        *(__int64*)((char*)obj2 + 8) = value11;
        value10 &= (unsigned char)(value11 != 0);
    }
    if (value3 != 0) {
        value12 = hkbInternal_hks_MemoryManager_allocateNoHeader(value4, value3, 2);
        *(__int64*)((char*)obj2 + 0x10) = value12;
        value10 &= (unsigned char)(value12 != 0);
    }
    if (value10 == 0) {
        value13 = *(__int64*)obj2;
        if (value13 != 0) {
            memset_2(value13 + 16, 0, value + -16);
            *(__int64*)*(__int64*)obj2 &= (__int64)-2;
            value8 = 0;
            *(__int64*)obj2 = value8;
        } else {
            value8 = 0;
        }
        value14 = *(__int64*)((char*)obj2 + 8);
        if (value14 != 0) {
            hkbInternal_hks_MemoryManager_release(*(__int64*)((char*)obj + 0x10), value14, value2, 1);
            *(__int64*)((char*)obj2 + 8) = value8;
        }
        value15 = *(__int64*)((char*)obj2 + 0x10);
        if (value15 != 0) {
            hkbInternal_hks_MemoryManager_release(*(__int64*)((char*)obj + 0x10), value15, value3, 2);
            *(__int64*)((char*)obj2 + 0x10) = value8;
        }
        hkbInternal_hks_GarbageCollector_stepNonIncremental(*(__int64*)((char*)obj + 0x10) + 88, obj, 2);
        ++index;
        if ((int)index < 3) goto again2;
        hkbInternal_hks_OutOfMemoryError(obj, value7);
        goto again;
    }
}
}   // namespace ns_hkbInternal_hks_getTableMemory

// @f4 0x141a1b560
namespace ns_hkbInternal_hks_HashTable_Create {
// src: PC_PDB_2019 0x141a1b560

extern "C" const unsigned char s_log_2[];

namespace hkbInternal {

struct HksObject {
    uint64_t m_raw[2];
};

namespace hks {
struct ChunkHeader {
    uint64_t m_header[2];
};
struct HksGlobal {
    char m_pad[0x1c4];
    unsigned int m_tableVersion;
};
struct Metatable;
}

struct lua_State : hks::ChunkHeader {
    hks::HksGlobal* m_global;
};

namespace hks {

class HashTable : ChunkHeader {
public:
    class Node {
    public:
        HksObject m_key;
        HksObject m_value;
    };

    Metatable* m_meta;
    unsigned int m_version;
    unsigned int m_mask;
    Node* m_hashPart;
    HksObject* m_arrayPart;
    unsigned int m_arraySize;
    Node* m_freeNode;
    Node* m_lastNode;

    static HashTable* Create(lua_State* s, unsigned int arraySize, unsigned int hashSize);
    static uint64_t getHashPartBytes(unsigned int hashSize);

protected:
    Node* hashPartAllocationToNodes(void* allocation) const;
};

void getTableMemory(lua_State* s, uint64_t tableBytes, uint64_t hashPartBytes,
                    uint64_t arrayPartBytes, void** allocations);

HashTable* HashTable::Create(lua_State* s, unsigned int arraySize, unsigned int hashSize)
{
    unsigned int nodeCount;
    if (hashSize != 0) {
        unsigned int v = hashSize - 1;
        unsigned int lg = 0;
        while (v >= 0x100) {
            v >>= 8;
            lg += 8;
        }
        nodeCount = 1u << (s_log_2[v] + lg);
    } else {
        nodeCount = 0;
    }

    uint64_t hashPartBytes = getHashPartBytes(nodeCount);
    unsigned int arrayPartBytes = arraySize << 4;

    void* allocations[3] = { 0 };
    getTableMemory(s, 0x48, hashPartBytes, arrayPartBytes, allocations);

    HashTable* __restrict t = (HashTable*)allocations[0];
    memset(&t->m_meta, 0, 0x38);

    s->m_global->m_tableVersion += 2;
    t->m_version = s->m_global->m_tableVersion << 4;
    t->m_mask = nodeCount - 1;

    void* hashAllocation = allocations[1];
    if (hashAllocation) {
        memset(hashAllocation, 0, (size_t)hashPartBytes);
        t->m_hashPart = t->hashPartAllocationToNodes(hashAllocation);
        t->m_freeNode = t->m_hashPart + (t->m_mask + 1);
    } else {
        t->m_hashPart = 0;
        t->m_freeNode = 0;
    }

    HksObject* arrayPart = (HksObject*)allocations[2];
    t->m_lastNode = 0;
    t->m_arrayPart = arrayPart;
    if (arrayPart && arrayPartBytes)
        memset(arrayPart, 0, arrayPartBytes);

    t->m_arraySize = arraySize;
    return t;
}

}
}
}   // namespace ns_hkbInternal_hks_HashTable_Create

// @f4 0x141a1b6f0
namespace ns_hkbInternal_hks_HashTable_insert {
namespace hkbInternal {

struct HksValue {
    unsigned __int64 m_bits;
};

struct HksObject {
    unsigned int t;
    HksValue v;
};

namespace hks {

class GenericChunkHeader { public:
    unsigned __int64 m_reserved[2];
};

struct ChunkHeader : GenericChunkHeader {
};

struct GarbageCollector {
    unsigned __int64 m_reserved[12];
    unsigned int m_phase;

    void writeBarrier(GenericChunkHeader const* parent, HksObject const* child);
};

struct HksGlobal {
    unsigned __int64 m_reserved[11];
    GarbageCollector m_gc;
};

struct HashTable;

} // namespace hks

struct lua_State {
    hks::ChunkHeader m_chunkHeader;
    hks::HksGlobal* m_global;
    unsigned __int64 m_reserved[25];
};

int hksi_luaL_error(lua_State* s, char const* message, ...);

namespace hks {

struct HashTable : ChunkHeader {
    class Node { public:
        HksObject m_key;
        HksObject m_value;
    };

    void* m_meta;
    unsigned int m_version;
    unsigned int m_mask;
    Node* m_hashPart;
    HksObject* m_arrayPart;
    unsigned int m_arraySize;
    unsigned int m_reserved;
    Node* m_freeNode;
    Node* m_lastNode;

protected:
    Node* findKeyPosition(HksObject const* key) const;
    Node* insertNewKey(lua_State* s, HksObject const* key, HksObject const* value, int& newArrayIndex);

private:
    void insert(lua_State* s, HksObject const* key, HksObject const* value);
};

} // namespace hks
} // namespace hkbInternal

inline bool isNilValue(hkbInternal::HksObject o) { return (o.t & 0xfu) == 0; }

// src: PC_PDB_2019 0x141a1b6f0
void hkbInternal::hks::HashTable::insert(hkbInternal::lua_State* s,
                                         hkbInternal::HksObject const* key,
                                         hkbInternal::HksObject const* value)
{
    if ((key->t & 0xfu) == 0) {
        hkbInternal::hksi_luaL_error(s, "table index is nil");
    }

    Node* node = findKeyPosition(key);
    if (node) {
        if (isNilValue(node->m_value)) {
            hkbInternal::hks::GarbageCollector* gc = &s->m_global->m_gc;
            if (gc->m_phase == 1) {
                gc->writeBarrier(this, key);
            }
        }
        HksObject const newValue = *value;
        node->m_value = newValue;
        unsigned int const v = m_version;
        m_version = (((v << 2) ^ v) & 0xffffffc0u) << 25 | ((v >> 1) & 0x7ffffff0u);
    } else {
        int newArrayIndex;
        node = insertNewKey(s, key, value, newArrayIndex);
        if (!node) {
            m_arrayPart[(unsigned int)newArrayIndex] = *value;
        } else {
            hkbInternal::hks::GarbageCollector* gc = &s->m_global->m_gc;
            if (gc->m_phase == 1) {
                gc->writeBarrier(this, key);
            }
            HksObject const newValue = *value;
            node->m_value = newValue;
        }
    }
}
}   // namespace ns_hkbInternal_hks_HashTable_insert

// @f4 0x141a1b810
namespace ns_hkbInternal_hks_HashTable_insertString {
// The script engine's interned-string hash table.

namespace hkbInternal
{
    union HksValue
    {
        void* p;
        __int64 i;
        double n;
    };

    struct HksObject
    {
        unsigned int t;  // 0x00 value type
        HksValue v;      // 0x08 value
    };

    enum HksObjectType
    {
        HKS_OBJECT_STRING = 4
    };

    struct lua_State;

    namespace hks
    {
        class GenericChunkHeader
        {
        public:
            void* m_memBlock;  // 0x00
        };

        struct ChunkHeader : GenericChunkHeader
        {
            void* m_allocator;  // 0x08
        };

        class Metatable;

        class InternString : public GenericChunkHeader
        {
        public:
            unsigned __int64 m_lengthbits;  // 0x08
            unsigned int m_hash;            // 0x10
            char m_data[30];                // 0x14
        };

        class GarbageCollector
        {
        public:
            void writeBarrier(GenericChunkHeader const* chunk, HksObject const* obj);
            unsigned char m_unused[0x60];
            int m_state;  // 0x60
        };

        struct HksGlobal
        {
            unsigned char m_unused[0x58];
            GarbageCollector m_gc;  // 0x58
        };
    }

    struct lua_State : hks::ChunkHeader
    {
        hks::HksGlobal* m_global;  // 0x10
    };

    namespace hks
    {
        class HashTable : public ChunkHeader
        {
        public:
            class Node
            {
            public:
                Node* m_next;           // 0x00
                InternString* m_key;    // 0x08
                HksObject m_value;      // 0x10
            };

            void insertString(lua_State* s, InternString* key, HksObject const* value);

            // True while the slot holds no value yet.
            static bool isEmptyObject(HksObject obj)
            {
                return (obj.t & 0x0F) == 0;
            }

            // Tells the collector about a reference the table now holds.
            static void writeBarrierFor(lua_State* s, HashTable* table, HksObject const* obj)
            {
                GarbageCollector& gc = s->m_global->m_gc;
                if (gc.m_state == 1)
                    gc.writeBarrier(table, obj);
            }

        protected:
            Node* findKeyStringPosition(InternString* const key) const;
            Node* insertNewKey(lua_State* s, HksObject const* key, HksObject const* value, int& newArrayIndex);

        public:
            Metatable* m_meta;         // 0x10
            unsigned int m_version;    // 0x18
            unsigned int m_mask;       // 0x1C
            Node* m_hashPart;          // 0x20
            HksObject* m_arrayPart;    // 0x28
            unsigned int m_arraySize;  // 0x30
            Node* m_freeNode;          // 0x38
            Node* m_lastNode;          // 0x40
        };

        // src: PC_PDB_2019 0x141a1b810
        void HashTable::insertString(lua_State* s, InternString* key, HksObject const* value)
        {
            int newArrayIndex;
            HksObject objKey;

            Node* node = findKeyStringPosition(key);
            if (node != 0)
            {
                if (isEmptyObject(node->m_value))
                {
                    HksObject keyObj;
                    keyObj.v.p = key;
                    keyObj.t = HKS_OBJECT_STRING;
                    writeBarrierFor(s, this, &keyObj);
                }
            }
            else
            {
                objKey.v.p = key;
                objKey.t = HKS_OBJECT_STRING;
                node = insertNewKey(s, &objKey, value, newArrayIndex);
                writeBarrierFor(s, this, &objKey);

                HksObject objValue = *value;
                node->m_value = objValue;
                writeBarrierFor(s, this, value);
                return;
            }

            HksObject objValue = *value;
            node->m_value = objValue;
            writeBarrierFor(s, this, value);

            unsigned int version = m_version;
            m_version = ((((version << 2) ^ version) & 0xFFFFFFC0u) << 25) | ((version >> 1) & 0x7FFFFFF0u);
        }
    }
}
}   // namespace ns_hkbInternal_hks_HashTable_insertString

// @f4 0x141a1ba10
namespace ns_hkbInternal_hks_HashTable_insertInteger {
struct Object {
    uint64_t first;
    uint64_t second;
};

struct State {
    uint8_t unk00[0x28];
    Object* entries;
    uint32_t count;
};

struct Message {
    uint32_t kind;
    uint32_t unk04;
    float value;
    uint32_t unk0c;
};

struct SubObject {
    uint8_t unk00[0x60];
    uint32_t flag;
};

struct Parent {
    uint8_t unk00[0x58];
    SubObject sub;
};

struct Context {
    uint8_t unk00[0x10];
    Parent* parent;
};

void hkbInternal_hks_HashTable_insert(State* state, Context* context, Message* message);
void hkbInternal_hks_GarbageCollector_writeBarrier(SubObject* sub, State* state, Object* value);

void hkbInternal_hks_HashTable_insertInteger(State* state, Context* context, int indexPlusOne, Object* value)
{
    uint32_t index = (uint32_t)(indexPlusOne - 1);

    if (index < state->count)
    {
        state->entries[index] = *value;
    }
    else
    {
        Message message;
        message.kind = 3;
        message.value = (float)indexPlusOne;
        hkbInternal_hks_HashTable_insert(state, context, &message);
    }

    SubObject* sub = &context->parent->sub;
    if (sub->flag == 1)
        hkbInternal_hks_GarbageCollector_writeBarrier(sub, state, value);
}
}   // namespace ns_hkbInternal_hks_HashTable_insertInteger

// @f4 0x141a1bc60
namespace ns_hkbInternal_hks_HashTable_getValue {
struct HksObject {
    union {
        uint64_t m0;
        uint32_t m0lo;
    };
    uint64_t m8;
};

struct Node {
    uint8_t pad0[0x10];
    uint64_t m10;
    uint64_t m18;
};

struct HashTable;

extern uint64_t hkbInternal_hks_NilValue;
extern uint64_t hkbInternal_hks_NilValue_v_cClosure;

void hkbInternal_hks_HashTable_getByString(HashTable* apThis, HksObject* result, HksObject value);
void hkbInternal_hks_HashTable_getByNumber(HashTable* apThis, HksObject* result, float value);
Node* hkbInternal_hks_HashTable_findKeyPosition(HashTable* apThis, HksObject const* key);

HksObject* hkbInternal_hks_HashTable_getValue(HashTable* apThis, HksObject* result, HksObject const* key) {
    uint32_t type = key->m0lo & 0xf;
    if (type == 4) {
        hkbInternal_hks_HashTable_getByString(apThis, result, *key);
        return result;
    }
    if (type == 3) {
        hkbInternal_hks_HashTable_getByNumber(apThis, result, *(float*)&key->m8);
        return result;
    }
    Node* node = hkbInternal_hks_HashTable_findKeyPosition(apThis, key);
    if (node != 0) {
        result->m0 = node->m10;
        result->m8 = node->m18;
        return result;
    }
    result->m0 = hkbInternal_hks_NilValue;
    result->m8 = hkbInternal_hks_NilValue_v_cClosure;
    return result;
}
}   // namespace ns_hkbInternal_hks_HashTable_getValue

// @f4 0x141a1bd00
namespace ns_hkbInternal_hks_HashTable_arrayInserts {
// src: PC_PDB_2019 0x141a1bd00
namespace hkbInternal {

struct HksObject
{
    unsigned __int64 t;
    void* v;
};

namespace hks {

class GenericChunkHeader
{
public:
    unsigned __int64 m_flags;
};

struct ChunkHeader : public GenericChunkHeader
{
    void* m_next;
};

class GarbageCollector
{
public:
    void writeBarrier(const GenericChunkHeader* object, const HksObject* value);
    char pad[0x60];
    int m_gcState; // +0x60
};

struct HksGlobal
{
    char pad[0x58];
    GarbageCollector m_collector; // +0x58
};

}

struct lua_State : public hks::ChunkHeader
{
    hks::HksGlobal* m_global; // +0x10
};

namespace hks {

struct HashTable : public ChunkHeader
{
    char pad10[0x18];
    HksObject* m_array;         // +0x28
    unsigned int m_arraySize;   // +0x30
    void setArraySize(lua_State* s, unsigned int size);
    void arrayInserts(lua_State* s, unsigned int from, unsigned int to, HksObject* src);
};

void HashTable::arrayInserts(lua_State* s, unsigned int from, unsigned int to, HksObject* src)
{
    if (m_arraySize < to)
        setArraySize(s, to + 1);
    for (unsigned int i = 0; i < to - from + 1; ++i, ++src)
    {
        m_array[from - 1 + i] = *src;
        GarbageCollector& gc = s->m_global->m_collector;
        if (gc.m_gcState == 1)
            gc.writeBarrier(this, src);
    }
}

}}
}   // namespace ns_hkbInternal_hks_HashTable_arrayInserts

// @f4 0x141a1bdb0
namespace ns_hkbInternal_hks_HashTable_contiguousArraySize {
struct HksObject {
    __m128 v;
};

struct Node {
    uint8_t pad[0x10];
    HksObject val;
};

struct HashTable {
    uint8_t pad0[0x1c];
    unsigned int m_mask;
    uint8_t pad20[0x8];
    HksObject* m_arrayPart;
    unsigned int m_arraySize;

    unsigned int contiguousArraySize() const;
};

const Node* hkbInternal_hks_HashTable_findKeyIntegerPosition(const HashTable* self, int key);

static inline bool isNil(const HksObject* obj)
{
    __m128 v = _mm_loadu_ps((const float*)obj);
    int t = _mm_cvtsi128_si32(_mm_castps_si128(v));
    return (t & 0xf) == 0;
}

unsigned int HashTable::contiguousArraySize() const
{
    if (m_arraySize != 0 && isNil(&m_arrayPart[m_arraySize - 1])) {
        unsigned int upper = m_arraySize;
        unsigned int lower = 0;
        while (upper - lower > 1) {
            unsigned int mid = (lower + upper) >> 1;
            if (isNil(&m_arrayPart[mid - 1])) {
                upper = mid;
            } else {
                lower = mid;
            }
        }
        return lower;
    }

    unsigned int arraySize = m_arraySize;
    if (m_mask + 1 < 1) {
        return arraySize;
    }

    unsigned int lower = arraySize;
    unsigned int upper = arraySize + 1;
    const Node* node = hkbInternal_hks_HashTable_findKeyIntegerPosition(this, (int)upper);
    while (node != 0 && !isNil(&node->val)) {
        lower = upper;
        upper += upper;
        if (upper > 0x7fffffff) {
            unsigned int i = 1;
            if (i <= arraySize) {
                HksObject* arrayPart = m_arrayPart;
                do {
                    if (isNil(&arrayPart[i - 1])) {
                        return i - 1;
                    }
                    ++i;
                } while (i <= arraySize);
            }
            while (hkbInternal_hks_HashTable_findKeyIntegerPosition(this, (int)i) != 0) {
                ++i;
            }
            return i - 1;
        }
        node = hkbInternal_hks_HashTable_findKeyIntegerPosition(this, (int)upper);
    }

    while (upper - lower > 1) {
        unsigned int mid = (upper + lower) >> 1;
        const Node* mnode = hkbInternal_hks_HashTable_findKeyIntegerPosition(this, (int)mid);
        if (mnode != 0 && !isNil(&mnode->val)) {
            lower = mid;
        } else {
            upper = mid;
        }
    }
    return lower;
}
}   // namespace ns_hkbInternal_hks_HashTable_contiguousArraySize

// @f4 0x141a1bf50
namespace ns_hkbInternal_hks_HashTable_setArraySize {
namespace hkbInternal {
struct lua_State;

namespace hks {
struct HashTable;

struct GarbageCollector {
    uint8_t pad00[0x60];
    int m_phase;

    void tableRehashBarrier(HashTable* table);
};

struct HksGlobal {
    uint8_t pad00[0x58];
    GarbageCollector m_collector;
};

struct HashTable {
    uint8_t pad00[0x1c];
    unsigned int m_mask;
    uint8_t pad20[0x10];
    unsigned int m_arraySize;

    void setArraySize(hkbInternal::lua_State* s, unsigned int arraySize);

protected:
    void resize(hkbInternal::lua_State* s, unsigned int arraySize, unsigned int hashSize);
};
} // namespace hks

struct lua_State {
    uint8_t pad00[0x10];
    hks::HksGlobal* m_global;
};
} // namespace hkbInternal

// src: PC_PDB_2019 0x141a1bf50
void hkbInternal::hks::HashTable::setArraySize(hkbInternal::lua_State* s, unsigned int arraySize) {
    if (arraySize > m_arraySize) {
        resize(s, arraySize, m_mask + 1);
        hks::GarbageCollector& gc = s->m_global->m_collector;
        if (gc.m_phase == 1) {
            gc.tableRehashBarrier(this);
        }
    }
}
}   // namespace ns_hkbInternal_hks_HashTable_setArraySize

// @f4 0x141a1c000
namespace ns_hkbInternal_hks_HashTable_hksNext {
namespace hkbInternal
{
// src: PC_PDB_2019 (hkbInternal::HksObject, 16 bytes: the type tag and the value)
struct HksObject
{
    unsigned int t;
    union
    {
        void* ptr;
        float number;
        int boolean;
        unsigned __int64 native;
    } v;
};

namespace hks
{
// src: reasoned name (the low four bits of the tag are the basic type)
enum
{
    TNIL = 0,
    TLIGHTUSERDATA = 2,
    TNUMBER = 3
};

// src: reasoned name (basic type of a value, read from a copy)
// Q14: the object is taken by value: the game copies all 16 bytes (movups) before reading the tag.
inline unsigned int getBasicType(HksObject obj)
{
    return obj.t & 0xf;
}

// src: reasoned name (copy of a value, as Lua's setobj)
// Q14: the source is taken by value: the game copies the key through one 16-byte register (movups load and store).
inline void setobj(HksObject& dst, HksObject src)
{
    dst = src;
}

struct Metatable;

// src: PC_PDB_2019 (hkbInternal::hks::ChunkHeader)
struct ChunkHeader
{
    unsigned __int64 m_flags;
    ChunkHeader* m_next;
};

// src: PC_PDB_2019 (hkbInternal::hks::HashTable, 0x48)
struct HashTable : public ChunkHeader
{
    // src: reasoned name (a hash node: key, then value)
    struct Node
    {
        HksObject m_key;
        HksObject m_value;
    };

    void hksNext(HksObject& it, HksObject& key, HksObject& val) const;

    // src: reasoned name (an iterator value with the top bit clear is an array index; set, a node pointer >> 1)
    static bool isArrayIterator(unsigned __int64 pos) { return (pos & 0x8000000000000000ull) == 0; }

    // src: reasoned name (the chain links are kept below the hash part, one per node, in reverse order)
    Node* getNextNode(const Node* n) const
    {
        return *(reinterpret_cast<Node* const*>(m_hashPart) - ((n - m_hashPart) + (m_mask + 1)) - 1);
    }

    Metatable* m_meta;          // 0x10
    unsigned int m_version;     // 0x18
    unsigned int m_mask;        // 0x1c
    Node* m_hashPart;           // 0x20
    HksObject* m_arrayPart;     // 0x28
    unsigned int m_arraySize;   // 0x30
    Node* m_freeNode;           // 0x38
    Node* m_lastNode;           // 0x40
};

// src: PC_PDB_2019 0x141a1c000
void HashTable::hksNext(HksObject& it, HksObject& key, HksObject& val) const
{
    const unsigned __int64 pos = it.v.native;
    // Q14: the iterator kind is kept in a bool and both starting values chosen from it (the game materializes the
    // bool with sete before one branch).
    const bool bArray = isArrayIterator(pos);
    unsigned __int64 index = bArray ? pos & 0x7fffffffffffffffull : m_arraySize;
    Node* node = bArray ? m_lastNode : reinterpret_cast<Node*>(pos << 1);

    val.t = TNIL;
    while (index < m_arraySize || node)
    {
        if (index < m_arraySize)
        {
            if (getBasicType(m_arrayPart[static_cast<unsigned int>(index)]) != TNIL)
            {
                key.v.number = static_cast<float>(index + 1);
                key.t = TNUMBER;
                // Q14: the element is copied through a local (both halves loaded before the stores, as the game).
                const HksObject obj = m_arrayPart[static_cast<unsigned int>(index)];
                val = obj;
            }
            ++index;
        }
        else
        {
            // Q14: the value is copied through a local (both halves loaded before the stores, as the game).
            const HksObject value = node->m_value;
            val = value;
            setobj(key, node->m_key);
            node = getNextNode(node);
        }
        if ((val.t & 0xf) != TNIL)
            break;
    }

    if ((val.t & 0xf) != TNIL)
    {
        // Q14: the tag is set in each branch (the game reads m_arraySize before storing it).
        if (index < m_arraySize)
        {
            it.t = TLIGHTUSERDATA;
            it.v.native = index;
        }
        else
        {
            it.t = TLIGHTUSERDATA;
            it.v.native = (reinterpret_cast<unsigned __int64>(node) >> 1) | 0x8000000000000000ull;
        }
    }
    else
    {
        it.t = TNIL;
    }
}
}
}
}   // namespace ns_hkbInternal_hks_HashTable_hksNext

// @f4 0x141a1c240
namespace ns_hkbInternal_hks_HashTable_getHashPartBytes {
namespace hkbInternal { namespace hks {
class HashTable { public: static unsigned __int64 getHashPartBytes(unsigned int nodeCount); };
// src: PC_PDB_2019 0x141a1c240
unsigned __int64 HashTable::getHashPartBytes(unsigned int nodeCount) { return static_cast<unsigned __int64>(nodeCount) * 56; }
} }
}   // namespace ns_hkbInternal_hks_HashTable_getHashPartBytes

// @f4 0x141a1c250
namespace ns_hkbInternal_hks_HashTable_isUsedForReffing {
// src: PC_PDB_2019 0x141a1c250
// A table prepared for reffing carries a marker in its first array slot: a
// light-userdata value pointing at the static marker object. A table with an
// empty array part, or with anything else in slot zero, is not a reffing table.

namespace hkbInternal {

struct lua_State;

enum
{
    HKS_TMASK = 0xf,
    HKS_TLIGHTUSERDATA = 4
};

union HksValue
{
    void* p;
    double n;
};

struct HksObject
{
    unsigned int t;
    HksValue v;
};

namespace hks {

struct ChunkHeader
{
    unsigned int m_magic;
    unsigned int m_flags;
    void* m_allocator;
};

struct HashTable : ChunkHeader
{
    void* m_meta;
    unsigned int m_version;
    unsigned int m_mask;
    void* m_hashPart;
    HksObject* m_arrayPart;
    unsigned int m_arraySize;
    void* m_freeNode;
    void* m_lastNode;

    bool isUsedForReffing(lua_State* s) const;
};

} // namespace hks
} // namespace hkbInternal

extern hkbInternal::HksObject const hkbInternal_hks_StaticStringCache_s_strings_40_m_flags;

bool hkbInternal::hks::HashTable::isUsedForReffing(lua_State* s) const
{
    (void)s;
    if (m_arraySize == 0)
        return false;
    HksObject const marker = m_arrayPart[0];
    return marker.v.p == &hkbInternal_hks_StaticStringCache_s_strings_40_m_flags && (marker.t & HKS_TMASK) == HKS_TLIGHTUSERDATA;
}
}   // namespace ns_hkbInternal_hks_HashTable_isUsedForReffing

// @f4 0x141a1c290
namespace ns_hkbInternal_hks_HashTable_assertCanUseForReffing {
struct Obj
{
    void hkbInternal_hks_HashTable_assertCanUseForReffing();
};

void Obj::hkbInternal_hks_HashTable_assertCanUseForReffing()
{
}
}   // namespace ns_hkbInternal_hks_HashTable_assertCanUseForReffing

// @f4 0x141a1c2a0
namespace ns_hkbInternal_hks_HashTable_prepareForReffing {
// src: PC_PDB_2019 0x141a1c2a0
// Marks a hash table as a reffing table and lays a reference chain over its
// array part: slot zero gets the marker value, and every slot after it points
// at the index that follows, with the last slot ending the chain.

namespace hkbInternal {

struct lua_State;

enum
{
    HKS_TMASK = 0xf,
    HKS_TINT = 2,
    HKS_TLIGHTUSERDATA = 4
};

union HksValue
{
    void* p;
    double n;
    long long i;
    unsigned int u;
};

struct HksObject
{
    unsigned int t;
    HksValue v;
};

} // namespace hkbInternal

extern hkbInternal::HksObject const hkbInternal_hks_StaticStringCache_s_strings_40_m_flags;

namespace hkbInternal {

// The two halves of the reffing marker: a light-userdata value that points at
// the static marker object.
inline bool isMarkerValue(HksObject marker)
{
    return marker.v.p == &hkbInternal_hks_StaticStringCache_s_strings_40_m_flags;
}

inline int refIndex(HksObject marker)
{
    return (int)marker.v.i;
}

inline bool isMarkerType(HksObject marker)
{
    return (marker.t & HKS_TMASK) == HKS_TLIGHTUSERDATA;
}

namespace hks {

struct ChunkHeader
{
    unsigned int m_magic;
    unsigned int m_flags;
    void* m_allocator;
};

struct HashTable : ChunkHeader
{
    void* m_meta;
    unsigned int m_version;
    unsigned int m_mask;
    void* m_hashPart;
    HksObject* m_arrayPart;
    unsigned int m_arraySize;
    void* m_freeNode;
    void* m_lastNode;

    void setArraySize(lua_State* s, unsigned int newSize);
    int prepareForReffing(lua_State* s);
};

} // namespace hks
} // namespace hkbInternal

int hkbInternal::hks::HashTable::prepareForReffing(lua_State* s)
{
    setArraySize(s, 4);

    if (isMarkerValue(m_arrayPart[0]) || isMarkerType(m_arrayPart[0]))
        return refIndex(m_arrayPart[1]);

    HksObject o;
    o.t = HKS_TLIGHTUSERDATA;
    o.v.p = (void*)&hkbInternal_hks_StaticStringCache_s_strings_40_m_flags;
    m_arrayPart[0] = o;

    unsigned int firstRef = HKS_TINT;
    o.t = HKS_TINT;
    o.v.i = firstRef;
    m_arrayPart[1] = o;

    for (unsigned int i = firstRef; i < m_arraySize - 1; ++i)
    {
        o.t = HKS_TINT;
        o.v.i = i + 1;
        m_arrayPart[i] = o;
    }

    o.t = HKS_TINT;
    o.v.i = 0;
    m_arrayPart[m_arraySize - 1] = o;

    return (int)firstRef;
}
}   // namespace ns_hkbInternal_hks_HashTable_prepareForReffing

// @f4 0x141a1c3b0
namespace ns_hkbInternal_hks_HashTable_findFreePlace {
namespace hkbInternal
{
    // Value slot of the Havok Script VM: type tag (low 4 bits) + payload.
    struct HksObject
    {
        unsigned int t;
        union
        {
            void* ptr;
            float number;
            int boolean;
        } v;
    };

    struct lua_State;

    namespace hks
    {
        enum
        {
            TNIL = 0
        };

        inline int typeOf(HksObject o) { return o.t & 0xf; }

        class HashTable
        {
        public:
            struct Node
            {
                HksObject m_key;
                HksObject m_value;
            };

            Node* findFreePlace();

            void* m_next;
            size_t m_flags;
            void* m_meta;
            unsigned int m_version;
            unsigned int m_mask;
            Node* m_hashPart;
            HksObject* m_arrayPart;
            unsigned int m_arraySize;
            Node* m_freeNode;
            Node* m_lastNode;
        };

        // Walks the free pointer down to the next node with a nil key; null when the hash part is full.
        // src: PC_PDB_2019 0x141a1c3b0
        HashTable::Node* HashTable::findFreePlace()
        {
            while (m_freeNode > m_hashPart)
            {
                m_freeNode--;
                if (typeOf(m_freeNode->m_key) == TNIL)
                {
                    return m_freeNode;
                }
            }
            return 0;
        }
    }
}
}   // namespace ns_hkbInternal_hks_HashTable_findFreePlace

// @f4 0x141a1cfc0
namespace ns_hkbInternal_hks_HashTable_computeNewArraySize {
uint32_t hkbInternal_hks_HashTable_computeNewArraySize(uint32_t unused, const uint32_t* weights, uint32_t* count)
{
    uint32_t total = *count;
    uint32_t sum = 0;
    uint32_t bestSum = 0;
    uint32_t bestIndex = 0;
    uint32_t index = 0;
    uint32_t threshold = 1;

    if (total != 0)
    {
        do
        {
            uint32_t weight = weights[index];
            if (weight != 0)
            {
                sum += weight;
                if (sum > (threshold >> 1))
                {
                    bestIndex = threshold;
                    bestSum = sum;
                }
            }
            if (sum == total)
                break;
            threshold *= 2;
            ++index;
        } while ((threshold >> 1) < total);
    }

    *count = bestIndex;
    return bestSum;
}
}   // namespace ns_hkbInternal_hks_HashTable_computeNewArraySize

// @f4 0x141a1f340
namespace ns_hkbInternal_hks_CompilerLexer_advanceAndSave {
extern char string_1753[];

struct ErrorInfo
{
    int status;
    uint32_t unk04;
    uint64_t unk08;
};

struct Reporter
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(const char* message, ErrorInfo* info);
};

struct ParserState
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    Reporter* unk88;
};

bool hkbInternal_hks_CompilerReader_getNext(uint64_t* state);
int hkbInternal_hks_HksCharacterBuffer_push(uint64_t* state, bool flag);

bool hkbInternal_hks_CompilerLexer_advanceAndSave(ParserState* parser)
{
    bool flag = hkbInternal_hks_CompilerReader_getNext(&parser->unk28);
    int status = hkbInternal_hks_HksCharacterBuffer_push(&parser->unk08, flag);
    if (status == 0)
    {
        ErrorInfo info;
        info.status = status;
        parser->unk88->unk10(string_1753, &info);
    }
    return flag;
}
}   // namespace ns_hkbInternal_hks_CompilerLexer_advanceAndSave

// @f4 0x141a1f3a0
namespace ns_hkbInternal_hks_CompilerLexer_skipStringSeparator {
struct ParserState;

struct Stream {
    uint64_t unk00;
};

struct Parser {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Stream stream;
};

static inline Stream* streamOf(Parser* parser)
{
    return &parser->stream;
}

int hkbInternal_hks_CompilerReader_hasMore(Stream* stream);
uint8_t hkbInternal_hks_CompilerReader_peekNext(Stream* stream);
bool hkbInternal_hks_CompilerLexer_advanceAndSave(ParserState*);

int hkbInternal_hks_CompilerLexer_skipStringSeparator(Parser* parser, uint8_t expected)
{
    int count = 0;

    if (hkbInternal_hks_CompilerReader_hasMore(streamOf(parser))) {
        do {
            if (hkbInternal_hks_CompilerReader_peekNext(streamOf(parser)) != 0x3d)
                break;
            ++count;
            hkbInternal_hks_CompilerLexer_advanceAndSave(reinterpret_cast<ParserState*>(parser));
        } while (hkbInternal_hks_CompilerReader_hasMore(streamOf(parser)));
    }

    uint8_t current = hkbInternal_hks_CompilerReader_hasMore(streamOf(parser))
        ? hkbInternal_hks_CompilerReader_peekNext(streamOf(parser)) : 0;

    if (current == expected)
        return count;
    return -1 - count;
}
}   // namespace ns_hkbInternal_hks_CompilerLexer_skipStringSeparator

// @f4 0x141a1f4e0
namespace ns_hkbInternal_hks_CompilerLexer_readTwoCharToken {
extern void hkbInternal_hks_CompilerReader_skipNext(uint64_t);
extern uint64_t hkbInternal_hks_CompilerReader_peekNext(uint64_t);
extern uint64_t hkbInternal_hks_CompilerReader_hasMore(uint64_t);

int * hkbInternal_hks_CompilerLexer_readTwoCharToken(int64_t argument1,int *argument2,char argument3,char argument4,int argument5)
{
  char value1;
  int value2;

  argument1 = argument1 + 0x28;
  value2 = (int)hkbInternal_hks_CompilerReader_hasMore((uint64_t)(argument1));
  if (value2 != 0) {
    value1 = (char)hkbInternal_hks_CompilerReader_peekNext((uint64_t)(argument1));
    if (value1 == argument4) {
      hkbInternal_hks_CompilerReader_skipNext((uint64_t)(argument1));
      goto finish;
    }
  }
  argument5 = (int)argument3;
finish:
  *argument2 = argument5;
  return argument2;
}
}   // namespace ns_hkbInternal_hks_CompilerLexer_readTwoCharToken

// @f4 0x141a1f550
namespace ns_hkbInternal_hks_CompilerLexer_readLongString {
// src: PC_PDB_2019 0x141a1f550 (Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp)
// hkbInternal::hks::CompilerLexer::readLongString: reads a [[...]] / [==[...]==] long string or comment body.

namespace hkbInternal
{
    struct lua_State;

namespace hks
{
    class InternString;

    // src: Havok Script (CompilerToken)
    class CompilerToken
    {
    public:
        CompilerToken(int id) : m_id(id) {}

        int m_id;   // 00
        union
        {
            float m_number;
            InternString* m_string;
            unsigned __int64 m_literalInt;
        };          // 08
    };

    // src: Havok Script (CompilerStateInterface, reduced)
    class CompilerStateInterface
    {
    public:
        virtual void unk00();
        virtual void unk08();
        virtual void signalError(const char* message, const CompilerToken& token);   // 10
    };

    // src: PC_PDB_2019 (HksCharacterBuffer, reduced)
    class HksCharacterBuffer
    {
    public:
        void reset();
        int push(char c);
        size_t hkbInternal_hks_HksCharacterBuffer_getDataLen();
        void setDataLen(size_t len);

        lua_State* m_state;     // 00
        char* m_data;           // 08
        size_t m_capacity;      // 10
        size_t m_dataLen;       // 18
    };

    // src: PC_PDB_2019 (CompilerReader, reduced)
    class CompilerReader
    {
    public:
        char getNext();
        void skipNext();
        char peekNext() const;
        int hasMore() const;

        lua_State* m_state;     // 00 (Lua ZIO layout)
        void* m_reader;         // 08
        void* m_userData;       // 10
        const char* m_current;  // 18
        size_t m_remaining;     // 20
        int m_eof;              // 28
    };

    struct CompilerTokens {};

    // src: PC_PDB_2019 (hkbInternal::hks::CompilerLexer, reduced)
    class CompilerLexer : public CompilerTokens
    {
    public:
        enum { TK_EOS = 0x400024 };

    protected:
        static int isNewline(char c);
        char advanceAndSave();
        int skipStringSeparator(char c);
        void skipNewline(char c);
        void readLongString(int sepLevel, int collect);

        lua_State* m_state;                         // 00
        HksCharacterBuffer m_currentBuffer;         // 08
        CompilerReader m_reader;                    // 28
        unsigned int m_lineNumber;                  // 58
        unsigned int m_lastLineNumber;              // 5c
        CompilerToken m_curToken;                   // 60
        CompilerToken m_nextToken;                  // 70
        const char* m_sourceName;                   // 80
        CompilerStateInterface* m_compilerState;    // 88
    };

    void CompilerLexer::readLongString(int sepLevel, int collect)
    {
        // skip a first newline
        if (m_reader.hasMore() && isNewline(m_reader.peekNext()))
            skipNewline(m_reader.getNext());

        while (m_reader.hasMore())
        {
            switch (m_reader.peekNext())
            {
            case '[':
                if (skipStringSeparator(advanceAndSave()) == sepLevel)
                {
                    if (sepLevel == 0)
                        m_compilerState->signalError("nesting of [[...]] is deprecated", CompilerToken('['));
                    advanceAndSave();
                }
                break;
            case ']':
                {
                    size_t len = m_currentBuffer.hkbInternal_hks_HksCharacterBuffer_getDataLen();
                    if (skipStringSeparator(advanceAndSave()) == sepLevel)
                    {
                        m_reader.skipNext();
                        if (collect)
                            m_currentBuffer.setDataLen(len);
                        return;
                    }
                }
                break;
            case '\n':
            case '\r':
                {
                    char c = m_reader.peekNext();
                    m_currentBuffer.push('\n');
                    m_reader.skipNext();
                    skipNewline(c);
                    if (!collect)
                        m_currentBuffer.reset();
                }
                break;
            default:
                advanceAndSave();
                break;
            }
        }
        m_compilerState->signalError(collect ? "unfinished long string" : "unfinished long comment", CompilerToken(TK_EOS));
    }
}
}
}   // namespace ns_hkbInternal_hks_CompilerLexer_readLongString

// @f4 0x141a1f720
namespace ns_hkbInternal_hks_CompilerLexer_readString {
namespace hkbInternal {
struct lua_State;

namespace hks {

// src: reasoned layout from the buffer operations and lexer member sizes
class HksCharacterBuffer {
public:
    int push(char character);

private:
    lua_State* m_state;
    char* m_buffer;
    size_t m_length;
    size_t m_capacity;
};

// src: reasoned layout from the reader callback signature and lexer member sizes
class CompilerReader {
public:
    char getNext();
    char peekNext() const;
    int hasMore() const;

private:
    lua_State* m_state;
    const char* (*m_read)(lua_State*, void*, size_t*);
    void* m_context;
    const char* m_current;
    const char* m_end;
    char m_previous;
};

// src: reasoned names for the lexer diagnostics
class CompilerTokens {
protected:
    enum TokenType {
        TOKEN_UNFINISHED_STRING = 0x400023,
        TOKEN_END_OF_INPUT = 0x400024
    };
};

// src: reasoned layout from the token diagnostics and lexer member sizes
class CompilerToken {
public:
    explicit CompilerToken(int type) : m_type(type) {}

private:
    int m_type;
    union {
        double m_number;
        const char* m_text;
    };
};

// src: reasoned virtual interface from the compiler-state overrides
class CompilerStateInterface {
public:
    virtual ~CompilerStateInterface();
    virtual void signalError(const char* message, const CompilerToken& token) = 0;
    virtual void signalError(const char* message) = 0;
};

// src: PC_PDB_2019 0x141a1f720
class CompilerLexer : public CompilerTokens {
protected:
    void readString(char quote);
    void skipNewline(char newline);

private:
    enum TextModes { TEXT_MODE_DEFAULT };

    lua_State* m_state;
    HksCharacterBuffer m_currentBuffer;
    CompilerReader m_reader;
    unsigned int m_lineNumber;
    unsigned int m_lastLineNumber;
    CompilerToken m_curToken;
    CompilerToken m_nextToken;
    const char* m_sourceName;
    CompilerStateInterface* m_compilerState;
    char m_localeDecPoint;
    TextModes m_textMode;
};

// src: PC_PDB_2019 0x141a1f720
void CompilerLexer::readString(char quote)
{
    while (m_reader.hasMore()) {
        char character = m_reader.getNext();
        if (character == quote)
            return;

        if (character == '\n' || character == '\r') {
            m_compilerState->signalError("unfinished string", CompilerToken(TOKEN_UNFINISHED_STRING));
        } else if (character != '\\') {
            m_currentBuffer.push(character);
        } else if (m_reader.hasMore()) {
            char escaped = m_reader.getNext();
            int decoded;
            switch (escaped) {
            case 'a':
                decoded = '\a';
                break;
            case 'b':
                decoded = '\b';
                break;
            case 'f':
                decoded = '\f';
                break;
            case 'n':
                decoded = '\n';
                break;
            case 'r':
                decoded = '\r';
                break;
            case 't':
                decoded = '\t';
                break;
            case 'v':
                decoded = '\v';
                break;
            case '\n':
            case '\r':
                m_currentBuffer.push('\n');
                skipNewline(escaped);
                continue;
            default:
                if (!isdigit(static_cast<unsigned char>(escaped))) {
                    m_currentBuffer.push(escaped);
                } else {
                    int digits = 0;
                    unsigned int value = 0;
                    do {
                        value = 10 * value + (escaped - '0');
                        if (digits >= 2 || !m_reader.hasMore() ||
                            !isdigit(static_cast<unsigned char>(m_reader.peekNext())))
                            break;
                        escaped = m_reader.getNext();
                        ++digits;
                    } while (digits < 3);

                    if (value > 255)
                        m_compilerState->signalError("escape sequence too large", CompilerToken(TOKEN_UNFINISHED_STRING));
                    else
                        m_currentBuffer.push(static_cast<char>(value));
                }
                continue;
            }
            m_currentBuffer.push(static_cast<char>(decoded));
        }
    }

    m_compilerState->signalError("unfinished string", CompilerToken(TOKEN_END_OF_INPUT));
}

}
}
}   // namespace ns_hkbInternal_hks_CompilerLexer_readString

// @f4 0x141a1fa50
namespace ns_hkbInternal_hks_CompilerLexer_readNumeral {
namespace hkbInternal {
namespace hks {
class HksCharacterBuffer {
  char storage[32];

public:
  int push(char);
  const char *getBuffer() const;
  void pop();
  size_t hkbInternal_hks_HksCharacterBuffer_getDataLen() const;
  void replaceChar(char, char);
};
class CompilerReader {
  char state[96];

public:
  int hasMore() const;
  char peekNext() const;
};
enum TokenType { Number = 0x40001f, Int64Literal, Error = 0x400024 };
class CompilerToken {
public:
  TokenType type;
  union {
    float number;
    unsigned __int64 integer;
  };
  explicit CompilerToken(TokenType kind) : type(kind) {}
  CompilerToken(TokenType kind, float f) : type(kind), number(f) {}
  CompilerToken(TokenType kind, unsigned __int64 i) : type(kind), integer(i) {}
};
class ErrorHandler {
public:
  virtual ~ErrorHandler();
  virtual void report(const char *);
  virtual void error(const char *, const CompilerToken &);
};
int stringToNumber(const char *, size_t, float &);
class CompilerLexer {
  void *state;
  HksCharacterBuffer buffer;
  CompilerReader reader;
  ErrorHandler *handler;
  char decimalPoint;

protected:
  char advanceAndSave();
  int bufferLiteralType();
  void error(const char *message, TokenType kind) {
    // Drop the trailing terminator before reporting the token.
    buffer.pop();
    handler->error(message, CompilerToken(kind));
  }
  bool nextIs(char a, char b) const {
    if (!reader.hasMore())
      return false;
    char c = reader.peekNext();
    return c == a || c == b;
  }

protected:
  CompilerToken readNumeral(char);
};
CompilerToken CompilerLexer::readNumeral(char first) {
  buffer.push(first);
  while (reader.hasMore() &&
         (isdigit(static_cast<unsigned char>(reader.peekNext())) ||
          reader.peekNext() == '.'))
    advanceAndSave();
  if (nextIs('e', 'E')) {
    advanceAndSave();
    if (nextIs('+', '-'))
      advanceAndSave();
  }
  while (reader.hasMore() &&
         (isalnum(static_cast<unsigned char>(reader.peekNext())) ||
          reader.peekNext() == '_'))
    advanceAndSave();
  buffer.push(0);
  buffer.replaceChar('.', decimalPoint);
  TokenType kind = static_cast<TokenType>(bufferLiteralType());
  if (kind == Number) {
    float value;
    if (!stringToNumber(buffer.getBuffer(), buffer.hkbInternal_hks_HksCharacterBuffer_getDataLen() - 1,
                        value)) {
      const lconv *locale = localeconv();
      char oldPoint = decimalPoint;
      decimalPoint = locale ? *locale->decimal_point : '.';
      buffer.replaceChar(oldPoint, decimalPoint);
      if (!stringToNumber(buffer.getBuffer(), buffer.hkbInternal_hks_HksCharacterBuffer_getDataLen() - 1,
                          value)) {
        buffer.replaceChar(decimalPoint, '.');
        error("malformed number", kind);
        return CompilerToken(Error);
      }
    }
    return CompilerToken(kind, value);
  } else {
    char *end;
    const char *digits = buffer.getBuffer() + 2;
    unsigned __int64 value = _strtoui64(digits, &end, 16);
    if (end == digits || digits + (buffer.hkbInternal_hks_HksCharacterBuffer_getDataLen() - 5) != end)
      error("malformed int literal", kind);
    if (kind == Int64Literal) {
      return CompilerToken(Int64Literal, value);
    }
    if (!(value & 15)) {
      return CompilerToken(kind, value);
    }
    error("60-bit literal must have lowest 4 bits zero", kind);
    return CompilerToken(kind, value);
  }
}
} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_CompilerLexer_readNumeral

// @f4 0x141a1fd50
namespace ns_hkbInternal_hks_CompilerLexer_isNewline {
int hkbInternal_hks_CompilerLexer_isNewline(unsigned char apArg1)
{
    if (apArg1 != 0xd)
    {
        if (apArg1 != 0xa)
        {
            return 0;
        }
    }
    return 1;
}
}   // namespace ns_hkbInternal_hks_CompilerLexer_isNewline

// @f4 0x141a1fd70
namespace ns_hkbInternal_hks_CompilerLexer_bufferLiteralType {
extern int (*imp_tolower)(int);

struct Object2 {
    uint64_t unk00;
};

struct Object {
    uint64_t unk00;
    Object2 text;
};

const char* hkbInternal_hks_HksCharacterBuffer_getBuffer(const Object2* text);
uint64_t hkbInternal_hks_HksCharacterBuffer_getDataLen(const Object2* text);

int hkbInternal_hks_CompilerLexer_bufferLiteralType(const Object* object)
{
    const Object2* text = &object->text;
    const char* data = hkbInternal_hks_HksCharacterBuffer_getBuffer(text);
    uint64_t length = hkbInternal_hks_HksCharacterBuffer_getDataLen(text);

    if (length >= 6) {
        if (data[0] == '0') {
            if (imp_tolower(data[1] != 'x') == 0) {
                if (imp_tolower(data[length - 3]) == 'h') {
                    if (imp_tolower(data[length - 2]) == 'i')
                        return 0x400020;
                    return imp_tolower(data[length - 2]) == 'l' ? 0x400021 : 0x40001f;
                }
            }
        }
    }
    return 0x40001f;
}
}   // namespace ns_hkbInternal_hks_CompilerLexer_bufferLiteralType

// @f4 0x141a1fe20
namespace ns_hkbInternal_hks_CompilerLexer_readBOM {
struct Object
{
    uint8_t pad0[0x28];
    uint8_t m28;
};

struct Object2
{
    int m0;
};

extern "C" uint8_t hkbInternal_hks_CompilerReader_getNext(void*);
extern "C" uint8_t hkbInternal_hks_CompilerReader_peekNext(void*);

extern "C" void* hkbInternal_hks_CompilerLexer_readBOM(Object* lexer, Object2* token)
{
    uint8_t c = hkbInternal_hks_CompilerReader_getNext(&lexer->m28);
    if (c != 0xef)
    {
        if (c != 0xfe)
        {
            if (c != 0xff)
            {
                if (c == 0)
                {
                    if (hkbInternal_hks_CompilerReader_getNext(&lexer->m28) == 0)
                    {
                        if (hkbInternal_hks_CompilerReader_getNext(&lexer->m28) == 0xfe)
                        {
                            if (hkbInternal_hks_CompilerReader_getNext(&lexer->m28) == 0xff)
                            {
                                (&token->m0)[0] = 0x40002a;
                                return token;
                            }
                        }
                    }
                }
            }
            else
            {
                if (hkbInternal_hks_CompilerReader_getNext(&lexer->m28) == 0xfe)
                {
                    (&token->m0)[0] = 0x400027;
                    return token;
                }
            }
        }
        else
        {
            if (hkbInternal_hks_CompilerReader_getNext(&lexer->m28) == 0xff)
            {
                if (hkbInternal_hks_CompilerReader_peekNext(&lexer->m28) != 0)
                {
                    (&token->m0)[0] = 0x400028;
                    return token;
                }
                hkbInternal_hks_CompilerReader_getNext(&lexer->m28);
                if (hkbInternal_hks_CompilerReader_peekNext(&lexer->m28) == 0)
                {
                    (&token->m0)[0] = 0x400029;
                    return token;
                }
            }
        }
    }
    else
    {
        if (hkbInternal_hks_CompilerReader_getNext(&lexer->m28) == 0xbb)
        {
            if (hkbInternal_hks_CompilerReader_getNext(&lexer->m28) == 0xbf)
            {
                (&token->m0)[0] = 0x400026;
                return token;
            }
        }
    }
    (&token->m0)[0] = 0x400025;
    return token;
}
}   // namespace ns_hkbInternal_hks_CompilerLexer_readBOM

// @f4 0x141a1ff60
namespace ns_hkbInternal_hks_Parser_ctor {
int64_t hkbInternal_hks_Parser_ctor(int64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4, uint64_t argument5)
{
  *(uint64_t *)(argument1 + 8) = argument2;
  *(uint64_t *)(argument1 + 0x18) = argument3;
  *(uint64_t *)(argument1 + 0x10) = argument5;
  *(uint64_t *)(argument1 + 0x20) = argument4;
  *(uint32_t *)(argument1 + 0x28) = 0;
  *(uint64_t *)(argument1 + 0x30) = 0;
  return argument1;
}
}   // namespace ns_hkbInternal_hks_Parser_ctor

// @f4 0x141a1ff90
namespace ns_hkbInternal_hks_Parser_dtor {
struct Obj
{
    void hkbInternal_hks_Parser_dtor();
};

void Obj::hkbInternal_hks_Parser_dtor()
{
}
}   // namespace ns_hkbInternal_hks_Parser_dtor

// @f4 0x141a1ffa0
namespace ns_hkbInternal_hks_Parser_parse {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x141a1ffa0 (declaration types; members are read and written at byte offsets)

extern uint8_t string_1757[];
uint64_t hkbInternal_hks_CompilerLexer_getCurrentToken(uint64_t);
void hkbInternal_hks_CompilerLexer_readToken(uint8_t*);
void hkbInternal_hks_CompilerLexer_readFirstToken(uint8_t*);
void hkbInternal_hks_CompilerLexer_setTextMode(uint8_t*, int32_t);
void hkbInternal_hks_Parser_signalError(uint8_t*, uint8_t*);
void hkbInternal_hks_Parser_parseChunk(uint8_t*);
void hkbInternal_hks_Parser_checkExpectedToken(uint8_t*, int32_t);

struct Vol_0_uint32_t
{
    uint32_t volatile f;
};

void hkbInternal_hks_Parser_parse(uint8_t* self)
{
    uint64_t t0;
    uint64_t r1;
    hkbInternal_hks_CompilerLexer_readFirstToken((uint8_t*)*(uint64_t*)(self + 0x18));
    t0 = *(uint64_t*)(self + 0x18);
    r1 = hkbInternal_hks_CompilerLexer_getCurrentToken(t0);
    if ((*(uint32_t*)((uint8_t*)(uint8_t*)r1) == 0x400026)) {
        hkbInternal_hks_CompilerLexer_setTextMode((uint8_t*)*(uint64_t*)(self + 0x18), 1);
        hkbInternal_hks_CompilerLexer_readToken((uint8_t*)*(uint64_t*)(self + 0x18));
    } else {
        if (((((Vol_0_uint32_t*)((uint8_t*)(uint8_t*)r1))->f - 0x400025) <= 5)) {
            hkbInternal_hks_Parser_signalError(self, string_1757);
        }
    }
    ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x20)) + 0x8))(*(uint64_t*)(self + 0x20));
    hkbInternal_hks_Parser_parseChunk(self);
    ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x20)) + 0x10))(*(uint64_t*)(self + 0x20));
    hkbInternal_hks_Parser_checkExpectedToken(self, 0x400024);
}
}   // namespace ns_hkbInternal_hks_Parser_parse

// @f4 0x141a20030
namespace ns_hkbInternal_hks_Parser_signalError {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
};


void hkbInternal_hks_Parser_signalError(Object* apArg1)
{
    apArg1->m10->vf1();
}
}   // namespace ns_hkbInternal_hks_Parser_signalError

// @f4 0x141a20050
namespace ns_hkbInternal_hks_Parser_parseChunk {
// src: PC_PDB_2019 0x141a20050
class CompilerParseAcceptor {
public:
  virtual void VSlot0();
  virtual void VSlot1();
  virtual void VSlot2();
  virtual void VSlot3();
  virtual void VSlot4();
  virtual void VSlot5();
  virtual void VSlot6();
  virtual void VSlot7();
  virtual void VSlot8();
  virtual void VSlot9();
  virtual void VSlot10();
  virtual void VSlot11();
  virtual void VSlot12();
  virtual void VSlot13();
  virtual void VSlot14();
  virtual void VSlot15();
  virtual void VSlot16();
  virtual void VSlot17();
  virtual void VSlot18();
  virtual void VSlot19();
  virtual void VSlot20();
  virtual void VSlot21();
  virtual void VSlot22();
  virtual void VSlot23();
  virtual void VSlot24();
  virtual void VSlot25();
  virtual void VSlot26();
  virtual void VSlot27();
  virtual void VSlot28();
  virtual void VSlot29();
  virtual void VSlot30();
  virtual void VSlot31();
  virtual void VSlot32();
  virtual void VSlot33();
  virtual void VSlot34();
  virtual void VSlot35();
  virtual void VSlot36();
  virtual void VSlot37();
  virtual void VSlot38();
  virtual void VSlot39();
  virtual void VSlot40();
  virtual void VSlot41();
  virtual void VSlot42();
  virtual void VSlot43();
  virtual void VSlot44();
  virtual void VSlot45();
  virtual void VSlot46();
  virtual void VSlot47();
  virtual void VSlot48();
  virtual void VSlot49();
  virtual void VSlot50();
  virtual void VSlot51();
  virtual void VSlot52();
  virtual void VSlot53();
  virtual void VSlot54();
  virtual void VSlot55();
  virtual void VSlot56();
  virtual void VSlot57();
  virtual void VSlot58();
  virtual void VSlot59();
  virtual void VSlot60();
  virtual void VSlot61();
  virtual void VSlot62();
  virtual void VSlot63();
  virtual void VSlot64();
  virtual void VSlot65();
  virtual void VSlot66();
  virtual void VSlot67();
  virtual void VSlot68();
  virtual void VSlot69();
  virtual void VSlot70();
  virtual void VSlot71();
  virtual void VSlot72();
  virtual void VSlot73();
  virtual void VSlot74();
  virtual void VSlot75();
  virtual void VSlot76();
  virtual void VSlot77();
  virtual void VSlot78();
  virtual void VSlot79();
  virtual void VSlot80();
  virtual void VSlot81();
  virtual void VSlot82();
  virtual void VSlot83();
  virtual void VSlot84();
  virtual void VSlot85();
  virtual void VSlot86();
  virtual void VSlot87();
  virtual void VSlot88();
  virtual void VSlot89();
  virtual void VSlot90();
  virtual void VSlot91();
  virtual void VSlot92();
  virtual void VSlot93();
  virtual void VSlot94();
  virtual void VSlot95();
  virtual void VSlot96();
  virtual void VSlot97();
  virtual void VSlot98();
  virtual void VSlot99();
  virtual void VSlot100();
  virtual void VSlot101();
  virtual void VSlot102();
  virtual void VSlot103();
  virtual void VSlot104();
  virtual void VSlot105();
  virtual void VSlot106();
  virtual void VSlot107();
  virtual void VSlot108();
  virtual void VSlot109();
  virtual void VSlot110();
  virtual void VSlot111();
  virtual void VSlot112();
  virtual void VSlot113();
  virtual void VSlot114();
  virtual void VSlot115();
  virtual void VSlot116();
  virtual void VSlot117();
  virtual void VSlot118();
  virtual void VSlot119();
  virtual void VSlot120();
  virtual void VSlot121();
  virtual void VSlot122();
  virtual void VSlot123();
  virtual void VSlot124();
  virtual void VSlot125();
  virtual void VSlot126();
  virtual void VSlot127();
  virtual void BeginStatement();
  virtual void EndStatement();
};
struct Parser {
  char pad[8]; void* m_state; void* m_compilerState; void* m_lexer; CompilerParseAcceptor* m_acceptor;
};
void hkbInternal_hks_Parser_enterLevel(Parser* p);
int hkbInternal_hks_Parser_isFollowBlock(const Parser* p);
int hkbInternal_hks_Parser_parseStatement(Parser* p);
void hkbInternal_hks_Parser_skipOptionalToken(Parser* p, int tok);
void hkbInternal_hks_Parser_leaveLevel(Parser* p);
void hkbInternal_hks_Parser_parseChunk(Parser* self)
{
  hkbInternal_hks_Parser_enterLevel(self);
  int last = 0;
  while (!last) {
    if (hkbInternal_hks_Parser_isFollowBlock(self)) break;
    self->m_acceptor->BeginStatement();
    last = hkbInternal_hks_Parser_parseStatement(self);
    hkbInternal_hks_Parser_skipOptionalToken(self, 0x3b);
    self->m_acceptor->EndStatement();
  }
  hkbInternal_hks_Parser_leaveLevel(self);
}
}   // namespace ns_hkbInternal_hks_Parser_parseChunk

// @f4 0x141a200c0
namespace ns_hkbInternal_hks_Parser_parseConditional {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
};

void hkbInternal_hks_Parser_parseExpression(void*);

void hkbInternal_hks_Parser_parseConditional(Object* apArg1)
{
    apArg1->m20->vf133();
    hkbInternal_hks_Parser_parseExpression(apArg1);
    apArg1->m20->vf134();
}
}   // namespace ns_hkbInternal_hks_Parser_parseConditional

// @f4 0x141a20100
namespace ns_hkbInternal_hks_Parser_parseBlock {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3(int);
    virtual void vf4();
};

void hkbInternal_hks_Parser_parseChunk(void*);

void hkbInternal_hks_Parser_parseBlock(Object* apArg1)
{
    apArg1->m20->vf3(0);
    hkbInternal_hks_Parser_parseChunk(apArg1);
    apArg1->m20->vf4();
}
}   // namespace ns_hkbInternal_hks_Parser_parseBlock

// @f4 0x141a20140
namespace ns_hkbInternal_hks_Parser_parseIfTestThen {
struct Node
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
};

struct Context
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    Node* node;
};

void hkbInternal_hks_CompilerLexer_readToken(void* self);
void hkbInternal_hks_Parser_parseConditional(void* self);
void hkbInternal_hks_Parser_checkExpectedToken(void* self, int flags);
void hkbInternal_hks_Parser_parseBlock(void* self);

void hkbInternal_hks_Parser_parseIfTestThen(Context* self)
{
    self->node->unk28();
    hkbInternal_hks_CompilerLexer_readToken(self->unk18);
    hkbInternal_hks_Parser_parseConditional(self);
    hkbInternal_hks_Parser_checkExpectedToken(self, 0x400012);
    self->node->unk30();
    hkbInternal_hks_Parser_parseBlock(self);
    self->node->unk38();
}
}   // namespace ns_hkbInternal_hks_Parser_parseIfTestThen

// @f4 0x141a201a0
namespace ns_hkbInternal_hks_Parser_parseIf {
namespace hkbInternal { namespace hks {

struct CompilerToken { uint32_t type; };

class CompilerLexer
{
public:
    void readToken();
};

class CompilerParseAcceptor
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
};

class CompilerStateInterface;
class lua_State;

class Parser
{
public:
protected:
    void parseIf(unsigned int firstLine);
    void parseBlock();
    void parseIfTestThen();
    void checkExectedClosing(int a, int b, unsigned int line);
    void* m_pad; lua_State* m_state_;
    CompilerStateInterface* m_compilerState;
    CompilerLexer* m_lexer;
    CompilerParseAcceptor* m_acceptor;
};

} }

hkbInternal::hks::CompilerToken* hkbInternal_hks_CompilerLexer_getCurrentToken(hkbInternal::hks::CompilerLexer* lexer);

// src: PC_PDB_2019 0x141a201a0
void hkbInternal::hks::Parser::parseIf(unsigned int firstLine)
{
    m_acceptor->v8();
    parseIfTestThen();
    while (hkbInternal_hks_CompilerLexer_getCurrentToken(m_lexer)->type == 0x400005)
    {
        m_acceptor->v9();
        parseIfTestThen();
    }
    if (hkbInternal_hks_CompilerLexer_getCurrentToken(m_lexer)->type == 0x400004)
    {
        m_acceptor->v10();
        m_lexer->readToken();
        parseBlock();
        m_acceptor->v11();
    }
    else
    {
        m_acceptor->v12();
    }
    checkExectedClosing(0x40000a, 0x400006, firstLine);
}
}   // namespace ns_hkbInternal_hks_Parser_parseIf

// @f4 0x141a20260
namespace ns_hkbInternal_hks_Parser_parseWhile {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13(int);
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
};

void hkbInternal_hks_CompilerLexer_readToken(void*);
void hkbInternal_hks_Parser_parseConditional(void*);
void hkbInternal_hks_Parser_parseBlock(void*);
void hkbInternal_hks_Parser_checkExpectedToken(void*, int);
void hkbInternal_hks_Parser_checkExectedClosing(void*, int, int, int);

void hkbInternal_hks_Parser_parseWhile(Object* apArg1, int apArg2)
{
    apArg1->m20->vf13(apArg2);
    hkbInternal_hks_CompilerLexer_readToken(apArg1->m18);
    apArg1->m20->vf15();
    hkbInternal_hks_Parser_parseConditional(apArg1);
    apArg1->m20->vf16();
    apArg1->m20->vf17();
    hkbInternal_hks_Parser_checkExpectedToken(apArg1, 0x400003);
    hkbInternal_hks_Parser_parseBlock(apArg1);
    apArg1->m20->vf18();
    hkbInternal_hks_Parser_checkExectedClosing(apArg1, 0x400015, 0x400015 - 0xf, apArg2);
    apArg1->m20->vf14();
}
}   // namespace ns_hkbInternal_hks_Parser_parseWhile

// @f4 0x141a20300
namespace ns_hkbInternal_hks_Parser_parseForBody {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
};

void hkbInternal_hks_Parser_parseBlock(void*);
void hkbInternal_hks_Parser_checkExpectedToken(void*, int);

void hkbInternal_hks_Parser_parseForBody(Object* apArg1)
{
    apArg1->m20->vf21();
    hkbInternal_hks_Parser_checkExpectedToken(apArg1, 0x400003);
    apArg1->m20->vf22();
    hkbInternal_hks_Parser_parseBlock(apArg1);
    apArg1->m20->vf23();
}
}   // namespace ns_hkbInternal_hks_Parser_parseForBody

// @f4 0x141a20360
namespace ns_hkbInternal_hks_Parser_parseForNumeric {
// src: PC_PDB_2019 0x141a20360
namespace hkbInternal {
namespace hks {
struct InternString;
struct Token { int type; int pad; void* value; };
class CompilerLexer { public: void readToken(); };
}
}
extern "C" hkbInternal::hks::Token* hkbInternal_hks_CompilerLexer_getCurrentToken(hkbInternal::hks::CompilerLexer* lexer);
namespace hkbInternal {
namespace hks {
class CompilerParseAcceptor {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void s24(unsigned int line);
    virtual void v25();
    virtual void s26(void* it);
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void s135(void* it, void* ty);
};
class lua_State;
class CompilerStateInterface;
class Parser {
protected:
    void parseForNumeric(InternString* firstIterator, InternString* firstIteratorType, unsigned int firstLine);
    void checkExpectedToken(int token);
    void parseSingleExpression();
    void parseForBody();
private:
    char pad0[8];
    lua_State* m_state;
    CompilerStateInterface* m_compilerState;
    CompilerLexer* m_lexer;
    CompilerParseAcceptor* m_acceptor;
    unsigned int m_numLevels;
    InternString* m_internedSource;
};
void Parser::parseForNumeric(InternString* firstIterator, InternString* firstIteratorType, unsigned int firstLine)
{
    m_acceptor->s24(firstLine);
    if (firstIteratorType) m_acceptor->s135(firstIterator, firstIteratorType);
    else m_acceptor->s26(firstIterator);
    checkExpectedToken(0x3d);
    m_acceptor->v27();
    parseSingleExpression();
    m_acceptor->v28();
    checkExpectedToken(0x2c);
    m_acceptor->v29();
    parseSingleExpression();
    m_acceptor->v30();
    CompilerLexer* lx = m_lexer;
    if (hkbInternal_hks_CompilerLexer_getCurrentToken(lx)->type == 0x2c) {
        lx->readToken();
        m_acceptor->v31();
        parseSingleExpression();
        m_acceptor->v32();
    } else {
        m_acceptor->v33();
    }
    parseForBody();
    m_acceptor->v25();
}
}
}
}   // namespace ns_hkbInternal_hks_Parser_parseForNumeric

// @f4 0x141a20480
namespace ns_hkbInternal_hks_Parser_parseForList {
typedef uint64_t vfunc_t(...);

namespace hkbInternal {
namespace hks {
class CompilerLexer;
class CompilerToken;
class InternString;
class Parser;
}
}
namespace hkbInternal {
namespace hks {
class CompilerLexer {
public:
    void readToken();
    hkbInternal::hks::CompilerToken const & peekNextToken();
};
class Parser {
protected:
    void parseForBody();
    void parseForList(hkbInternal::hks::InternString * firstIterator, hkbInternal::hks::InternString * firstIteratorType);
    unsigned int parseExpressionList();
    void signalTokenExpectedError(int);
    void checkExpectedToken(int);
    void checkCurrentToken(int);
};
}
}

uint64_t hkbInternal_hks_CompilerLexer_getCurrentToken(uint8_t *);

// src: PC_PDB_2019 0x141a20480
void hkbInternal::hks::Parser::parseForList(hkbInternal::hks::InternString * firstIterator, hkbInternal::hks::InternString * firstIteratorType)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)firstIterator;
    uint8_t * a2 = (uint8_t *)firstIteratorType;
    int v1;
    int64_t *v2;
    uint8_t *this_00;
    uint64_t v3;
    uint32_t v4;
    int *v5;
    int64_t v6;
    uint8_t *v7;
    int64_t v8;

    (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(self + 0x20) + 0x110)))(*(int64_t **)(self + 0x20));
    (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(self + 0x20) + 0x120)))(*(int64_t **)(self + 0x20));
    v2 = *(int64_t **)(self + 0x20);
    if (a2 != (uint8_t *)0x0) {
        (*(vfunc_t *)(*(vfunc_t **)(*v2 + 0x440)))(v2,a1,a2);
    }
    else {
        (*(vfunc_t *)(*(vfunc_t **)(*v2 + 0x130)))(v2,a1);
    }
    this_00 = *(uint8_t **)(self + 0x18);
    v5 = (int *)hkbInternal_hks_CompilerLexer_getCurrentToken(this_00);
    v1 = *v5;
    while (v1 == 0x2c) {
        ((hkbInternal::hks::CompilerLexer *)(this_00))->readToken();
        v5 = (int *)hkbInternal_hks_CompilerLexer_getCurrentToken((uint8_t *)(*(uint64_t *)(self + 0x18)));
        if (*v5 != 0x400022) {
            ((hkbInternal::hks::Parser *)(self))->signalTokenExpectedError(0x400022);
        }
        v6 = hkbInternal_hks_CompilerLexer_getCurrentToken((uint8_t *)(*(uint64_t *)(self + 0x18)));
        v3 = *(uint64_t *)(v6 + 8);
        v7 = ((uint8_t *)&(((hkbInternal::hks::CompilerLexer *)(*(uint8_t **)(self + 0x18)))->peekNextToken()));
        if (*(int *)v7 == 0x3a) {
            ((hkbInternal::hks::CompilerLexer *)(*(uint8_t **)(self + 0x18)))->readToken();
            ((hkbInternal::hks::CompilerLexer *)(*(uint8_t **)(self + 0x18)))->readToken();
            ((hkbInternal::hks::Parser *)(self))->checkCurrentToken(0x400022);
            v2 = *(int64_t **)(self + 0x20);
            v6 = *v2;
            v8 = hkbInternal_hks_CompilerLexer_getCurrentToken((uint8_t *)(*(uint64_t *)(self + 0x18)));
            (*(vfunc_t *)(*(vfunc_t **)(v6 + 0x440)))(v2,v3,*(uint64_t *)(v8 + 8));
        }
        else {
            (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(self + 0x20) + 0x130)))(*(int64_t **)(self + 0x20),v3);
        }
        ((hkbInternal::hks::CompilerLexer *)(*(uint8_t **)(self + 0x18)))->readToken();
        this_00 = *(uint8_t **)(self + 0x18);
        v5 = (int *)hkbInternal_hks_CompilerLexer_getCurrentToken(this_00);
        v1 = *v5;
    }
    (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(self + 0x20) + 0x128)))(*(int64_t **)(self + 0x20));
    ((hkbInternal::hks::Parser *)(self))->checkExpectedToken(0x40000b);
    (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(self + 0x20) + 0x138)))(*(int64_t **)(self + 0x20));
    v6 = **(int64_t **)(self + 0x20);
    v4 = ((hkbInternal::hks::Parser *)(self))->parseExpressionList();
    (*(vfunc_t *)(*(vfunc_t **)(v6 + 0x140)))(*(uint64_t *)(self + 0x20),v4);
    ((hkbInternal::hks::Parser *)(self))->parseForBody();

    (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(self + 0x20) + 0x118)))(*(int64_t **)(self + 0x20));
    return;
}
}   // namespace ns_hkbInternal_hks_Parser_parseForList

// @f4 0x141a20620
namespace ns_hkbInternal_hks_Parser_parseFor {
// src: PC_PDB_2019 0x141a20620
namespace hkbInternal {
namespace hks {
class InternString;
struct Token { int type; int pad; void* value; };
class CompilerLexer { public: void readToken(); unsigned int getLineNumber() const; };
}
}
extern "C" void hkbInternal_hks_CompilerLexer_readToken(hkbInternal::hks::CompilerLexer* lexer);
extern "C" hkbInternal::hks::Token* hkbInternal_hks_CompilerLexer_getCurrentToken(hkbInternal::hks::CompilerLexer* lexer);
extern "C" const char string_1756[];
extern "C" void hkbInternal_hks_Parser_signalError(void*, const char*);
extern "C" void hkbInternal_hks_Parser_parseForList(void*, void*, void*);
extern "C" void hkbInternal_hks_Parser_parseForNumeric(void*, void*, void*, unsigned int);
extern "C" void hkbInternal_hks_Parser_checkExectedClosing(void*, unsigned int, unsigned int, unsigned int);
extern "C" void hkbInternal_hks_Parser_checkCurrentToken(void*, int);
namespace hkbInternal {
namespace hks {
class CompilerParseAcceptor {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void s19();
    virtual void s20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void s24(unsigned int line); virtual void v25(); virtual void s26(void* it);
    virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30();
    virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38();
    virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42();
    virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46();
    virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50();
    virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58();
    virtual void v59(); virtual void v60(); virtual void v61(); virtual void v62();
    virtual void v63(); virtual void v64(); virtual void v65(); virtual void v66();
    virtual void v67(); virtual void v68(); virtual void v69(); virtual void v70();
    virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74();
    virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78();
    virtual void v79(); virtual void v80(); virtual void v81(); virtual void v82();
    virtual void v83(); virtual void v84(); virtual void v85(); virtual void v86();
    virtual void v87(); virtual void v88(); virtual void v89(); virtual void v90();
    virtual void v91(); virtual void v92(); virtual void v93(); virtual void v94();
    virtual void v95(); virtual void v96(); virtual void v97(); virtual void v98();
    virtual void v99(); virtual void v100(); virtual void v101(); virtual void v102();
    virtual void v103(); virtual void v104(); virtual void v105(); virtual void v106();
    virtual void v107(); virtual void v108(); virtual void v109(); virtual void v110();
    virtual void v111(); virtual void v112(); virtual void v113(); virtual void v114();
    virtual void v115(); virtual void v116(); virtual void v117(); virtual void v118();
    virtual void v119(); virtual void v120(); virtual void v121(); virtual void v122();
    virtual void v123(); virtual void v124(); virtual void v125(); virtual void v126();
    virtual void v127(); virtual void v128(); virtual void v129(); virtual void v130();
    virtual void v131(); virtual void v132(); virtual void v133(); virtual void v134();
    virtual void s135(void* it, void* ty);
};
class lua_State;
class CompilerStateInterface;
class Parser {
public:
    void signalError(const char* msg);
protected:
    void parseFor(unsigned int firstLine);
    void checkCurrentToken(int token);
    void parseForList(InternString* a, InternString* b);
    void checkExectedClosing(int a, int b, unsigned int line);
    void parseForNumeric(InternString* firstIterator, InternString* firstIteratorType, unsigned int firstLine);
    void checkExpectedToken(int token);
    void parseSingleExpression();
    void parseForBody();
private:
    char pad0[8];
    lua_State* m_state;
    CompilerStateInterface* m_compilerState;
    CompilerLexer* m_lexer;
    CompilerParseAcceptor* m_acceptor;
    unsigned int m_numLevels;
    InternString* m_internedSource;
};
struct Wlx { CompilerLexer* p; };
void Parser::parseFor(unsigned int firstLine)
{
    unsigned int line = this->m_lexer->getLineNumber();
    this->m_acceptor->s19();
    this->m_lexer->readToken();
    checkCurrentToken(0x400022);
    InternString* it = (InternString*)hkbInternal_hks_CompilerLexer_getCurrentToken(this->m_lexer)->value;
    this->m_lexer->readToken();
    Wlx wlx = { this->m_lexer };
    InternString* ty = 0;
    if (hkbInternal_hks_CompilerLexer_getCurrentToken(wlx.p)->type == 0x3a) {
        wlx.p->readToken();
        checkCurrentToken(0x400022);
        ty = (InternString*)hkbInternal_hks_CompilerLexer_getCurrentToken(this->m_lexer)->value;
        hkbInternal_hks_CompilerLexer_readToken(this->m_lexer);
    }
    int t = hkbInternal_hks_CompilerLexer_getCurrentToken(this->m_lexer)->type;
    switch (t) {
    case 0x2c:
        goto list_case;
    case 0x3d:
        hkbInternal_hks_Parser_parseForNumeric(this, it, ty, line);
        goto done;
    case 0x40000b:
        goto list_case;
    default:
        hkbInternal_hks_Parser_signalError(this, string_1756);
        goto done;
    }
list_case:
    hkbInternal_hks_Parser_parseForList(this, it, ty);
done:
    checkExectedClosing(0x400008, 0x400006, firstLine);
    this->m_acceptor->s20();
}
}
}
}   // namespace ns_hkbInternal_hks_Parser_parseFor

// @f4 0x141a20760
namespace ns_hkbInternal_hks_Parser_parseRepeat {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41(int);
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
};

void hkbInternal_hks_CompilerLexer_readToken(void*);
void hkbInternal_hks_Parser_parseChunk(void*);
void hkbInternal_hks_Parser_parseConditional(void*);
void hkbInternal_hks_Parser_checkExectedClosing(void*, int, int, int);

void hkbInternal_hks_Parser_parseRepeat(Object* apArg1, int apArg2)
{
    apArg1->m20->vf41(apArg2);
    hkbInternal_hks_CompilerLexer_readToken(apArg1->m18);
    apArg1->m20->vf43();
    hkbInternal_hks_Parser_parseChunk(apArg1);
    apArg1->m20->vf44();
    hkbInternal_hks_Parser_checkExectedClosing(apArg1, 0x400010, 0x400010 + 4, apArg2);
    apArg1->m20->vf45();
    hkbInternal_hks_Parser_parseConditional(apArg1);
    apArg1->m20->vf46();
    apArg1->m20->vf42();
}
}   // namespace ns_hkbInternal_hks_Parser_parseRepeat

// @f4 0x141a20800
namespace ns_hkbInternal_hks_Parser_parseFunctionName {
typedef uint64_t code_t(...);

void hkbInternal_hks_CompilerLexer_readToken(uint64_t);
int64_t hkbInternal_hks_CompilerLexer_getCurrentToken(int64_t a1);
void hkbInternal_hks_Parser_checkCurrentToken(int64_t a1,int a2);

uint64_t hkbInternal_hks_Parser_parseFunctionName(int64_t a1)
{
  int32_t i1;
  int64_t *pl2;
  int64_t l3;
  uint64_t u4;
  int64_t l5;
  int * __restrict pi6;
  uint64_t res;

  hkbInternal_hks_Parser_checkCurrentToken(a1,0x400022);
  l3 = **(int64_t **)(a1 + 0x20);
  pl2 = *(int64_t **)(a1 + 0x20);
  l5 = hkbInternal_hks_CompilerLexer_getCurrentToken(*(uint64_t *)(a1 + 0x18));
  (**(code_t **)(l3 + 0x188))(pl2,*(uint64_t *)(l5 + 8));
  hkbInternal_hks_CompilerLexer_readToken(*(uint64_t *)(a1 + 0x18));
  u4 = *(uint64_t *)(a1 + 0x18);
  pi6 = (int *)hkbInternal_hks_CompilerLexer_getCurrentToken(u4);
  i1 = *pi6;
  while (i1 == 0x2e) {
    hkbInternal_hks_CompilerLexer_readToken(u4);
    hkbInternal_hks_Parser_checkCurrentToken(a1,0x400022);
    pl2 = *(int64_t **)(a1 + 0x20);
    l3 = *pl2;
    l5 = hkbInternal_hks_CompilerLexer_getCurrentToken(*(uint64_t *)(a1 + 0x18));
    (**(code_t **)(l3 + 400))(pl2,*(uint64_t *)(l5 + 8));
    hkbInternal_hks_CompilerLexer_readToken(*(uint64_t *)(a1 + 0x18));
    u4 = *(uint64_t *)(a1 + 0x18);
    pi6 = (int *)hkbInternal_hks_CompilerLexer_getCurrentToken(u4);
    i1 = *pi6;
  }
  u4 = *(uint64_t *)(a1 + 0x18);
  pi6 = (int *)hkbInternal_hks_CompilerLexer_getCurrentToken(u4);
  res = 0;
  if (*pi6 == 0x3a) {
    hkbInternal_hks_CompilerLexer_readToken(u4);
    hkbInternal_hks_Parser_checkCurrentToken(a1,0x400022);
    pl2 = *(int64_t **)(0x20 + a1);
    l3 = *pl2;
    l5 = hkbInternal_hks_CompilerLexer_getCurrentToken(*(uint64_t *)(0x18 + a1));
    (**(code_t **)(l3 + 0x198))(pl2,*(uint64_t *)(l5 + 8));
    hkbInternal_hks_CompilerLexer_readToken(*(uint64_t *)(0x18 + a1));
    res = 1;
  }
  return res;
}
}   // namespace ns_hkbInternal_hks_Parser_parseFunctionName

// @f4 0x141a20920
namespace ns_hkbInternal_hks_Parser_parseFunctionBody {
namespace hkbInternal
{
    struct lua_State;
}
namespace hkbInternal { namespace hks
{
    class CompilerLexer;
    class CompilerParseAcceptor;
    class CompilerStateInterface;
    class CompilerToken;
    class InternString;
    class HksCharacterBuffer;
    class CompilerReader;
    struct Method;
}}


namespace hkbInternal { namespace hks
{
    class CompilerTokens
    {
    public:
        static const int c_firstTokenId;
    };
}}


namespace hkbInternal { namespace hks
{
    class BinOperatorEnum
    {
    };
}}


namespace hkbInternal { namespace hks
{
    class UnOperatorEnum
    {
    };
}}


namespace hkbInternal { namespace hks
{
    class CompilerToken
    {
    public:
        CompilerToken(int id, unsigned __int64 literal);
        CompilerToken(int id, float number);
        CompilerToken(int tokId);
        CompilerToken(hkbInternal::lua_State* s, int tokenId, const hkbInternal::hks::HksCharacterBuffer& buffer);
        CompilerToken(char n);
        CompilerToken();

        int m_id;
        unsigned char unknown004[0x4];
        union
        {
            float m_number;
            hkbInternal::hks::InternString* m_string;
            unsigned __int64 m_literalInt;
        };
    };
}}


namespace hkbInternal { namespace hks
{
    class CompilerParseAcceptor
    {
    public:
        virtual ~CompilerParseAcceptor();
        virtual void onParseStart() = 0;
        virtual void onParseEnd() = 0;
        virtual void onEnterBlock(const int) = 0;
        virtual void onLeaveBlock() = 0;
        virtual void onIfBranch() = 0;
        virtual void onIfThenStart() = 0;
        virtual void onIfThenEnd() = 0;
        virtual void onIfStart() = 0;
        virtual void onElseifStart() = 0;
        virtual void onElseStart() = 0;
        virtual void onElseEnd() = 0;
        virtual void onIfEnd() = 0;
        virtual void onWhileStart() = 0;
        virtual void onWhileEnd() = 0;
        virtual void onWhileConditionStart() = 0;
        virtual void onWhileConditionEnd() = 0;
        virtual void onWhileBodyStart() = 0;
        virtual void onWhileBodyEnd() = 0;
        virtual void onForStart() = 0;
        virtual void onForEnd() = 0;
        virtual void onForBody() = 0;
        virtual void onForBodyStart() = 0;
        virtual void onForBodyEnd() = 0;
        virtual void onForNumericStart(const unsigned int) = 0;
        virtual void onForNumericEnd() = 0;
        virtual void onForNumericIterator(hkbInternal::hks::InternString*) = 0;
        virtual void onForNumericInitValueStart() = 0;
        virtual void onForNumericInitValueEnd() = 0;
        virtual void onForNumericLimitValueStart() = 0;
        virtual void onForNumericLimitValueEnd() = 0;
        virtual void onForNumericStepValueStart() = 0;
        virtual void onForNumericStepValueEnd() = 0;
        virtual void onForNumericDefaultStep() = 0;
        virtual void onForListStart() = 0;
        virtual void onForListEnd() = 0;
        virtual void onForListIteratorsStart() = 0;
        virtual void onForListIteratorsEnd() = 0;
        virtual void onForListIterator(hkbInternal::hks::InternString*) = 0;
        virtual void onForListIterSourceStart() = 0;
        virtual void onForListIterSourceEnd(const unsigned int) = 0;
        virtual void onRepeatStart() = 0;
        virtual void onRepeatEnd() = 0;
        virtual void onRepeatBodyStart() = 0;
        virtual void onRepeatBodyEnd() = 0;
        virtual void onRepeatConditionalStart() = 0;
        virtual void onRepeatConditionalEnd() = 0;
        virtual void onFunctionStart() = 0;
        virtual void onFunctionEnd(const unsigned int) = 0;
        virtual void onFunctionFirstName(hkbInternal::hks::InternString*) = 0;
        virtual void onFunctionNameField(hkbInternal::hks::InternString*) = 0;
        virtual void onFunctionNeedsSelf(hkbInternal::hks::InternString*) = 0;
        virtual void onFunctionArglistStart() = 0;
        virtual void onFunctionArglistEnd() = 0;
        virtual void onFunctionParam(hkbInternal::hks::InternString*) = 0;
        virtual void onFunctionParamVararg() = 0;
        virtual void onFunctionArglistEmpty() = 0;
        virtual void onFunctionBodyStart() = 0;
        virtual void onFunctionBodyEnd() = 0;
        virtual void onFunctionCall() = 0;
        virtual void onLocalFunctionStart() = 0;
        virtual void onLocalFunctionName(hkbInternal::hks::InternString*) = 0;
        virtual void onLocalFunctionEnd() = 0;
        virtual void onLocalDefStart() = 0;
        virtual void onLocalDefEnd() = 0;
        virtual void onLocalDefined(hkbInternal::hks::InternString*) = 0;
        virtual void onLocalDefAssignmentStart() = 0;
        virtual void onLocalDefAssignmentEnd(const unsigned int) = 0;
        virtual void onLocalDefNoAssignment() = 0;
        virtual void onReturnEmpty() = 0;
        virtual void onReturnListStart() = 0;
        virtual void onReturnListEnd(const unsigned int) = 0;
        virtual void onBreak() = 0;
        virtual void onPrefixSubExpressionStart() = 0;
        virtual void onPrefixSubExpressionEnd() = 0;
        virtual void onPrefixIdent(hkbInternal::hks::InternString*) = 0;
        virtual void onFieldSeparator() = 0;
        virtual void onField(hkbInternal::hks::InternString*) = 0;
        virtual void onIndexStart() = 0;
        virtual void onIndexEnd() = 0;
        virtual void onFunctionArgumentsStart() = 0;
        virtual void onFunctionArgumentsEnd(const unsigned int) = 0;
        virtual void onFunctionArgumentsEmpty() = 0;
        virtual void onFunctionArgumentsTable() = 0;
        virtual void onFunctionArgumentsLiteral(hkbInternal::hks::InternString*) = 0;
        virtual void onFunctionArgumentsListStart() = 0;
        virtual void onFunctionArgumentsListEnd() = 0;
        virtual void onFunctionBodystatStart(const int, const unsigned int) = 0;
        virtual void onFunctionBodystatEnd() = 0;
        virtual void onFunctionNameParsed() = 0;
        virtual void onConstructorStart() = 0;
        virtual void onConstructorEnd() = 0;
        virtual void onConstructorNextField() = 0;
        virtual void onConstructorListFieldStart() = 0;
        virtual void onConstructorListFieldEnd() = 0;
        virtual void onRecordFieldStart() = 0;
        virtual void onRecordFieldEnd() = 0;
        virtual void onRecordFieldIdent(hkbInternal::hks::InternString*) = 0;
        virtual void onRecordFieldAssignment() = 0;
        virtual void onExpressionStart() = 0;
        virtual void onExpressionEnd() = 0;
        virtual void onExpressionNumber(const float) = 0;
        virtual void onExpressionString(hkbInternal::hks::InternString*) = 0;
        virtual void onExpressionIntLiteral(const unsigned __int64, const int) = 0;
        virtual void onExpressionNil() = 0;
        virtual void onExpressionTrue() = 0;
        virtual void onExpressionFalse() = 0;
        virtual void onExpressionDots() = 0;
        virtual void onExpressionListNext() = 0;
        virtual void onSingleExpressionStart() = 0;
        virtual void onSingleExpressionEnd() = 0;
        virtual void onSubexpressionStart() = 0;
        virtual void onUnaryOperatorStart(const unsigned int) = 0;
        virtual void onUnaryOperatorEnd(const unsigned int) = 0;
        virtual void onInfixOperatorStart(const unsigned int) = 0;
        virtual void onInfixOperatorEnd(const unsigned int) = 0;
        virtual void onSubexpressionEnd() = 0;
        virtual void onExpressionIndexStart() = 0;
        virtual void onExpressionIndexEnd() = 0;
        virtual void onPrimaryExpressionStart() = 0;
        virtual void onPrimaryExpressionEnd() = 0;
        virtual void onSelfCall(hkbInternal::hks::InternString*) = 0;
        virtual void onAssignmentStart(const unsigned int) = 0;
        virtual void onAssignmentEnd(const unsigned int) = 0;
        virtual void onAssignmentNextStart() = 0;
        virtual void onAssignmentNextEnd() = 0;
        virtual void onAssignmentBodyStart() = 0;
        virtual void onAssignmentBodyEnd(const unsigned int) = 0;
        virtual void onStatementStart() = 0;
        virtual void onStatementEnd() = 0;
        virtual void onSimpleStatementStart() = 0;
        virtual void onSimpleStatementEnd() = 0;
        virtual void onSimpleStatementFuncall() = 0;
        virtual void onConditionalStart() = 0;
        virtual void onConditionalEnd() = 0;
        virtual void onForNumericIteratorTyped(hkbInternal::hks::InternString*, hkbInternal::hks::InternString*) = 0;
        virtual void onForListIteratorTyped(hkbInternal::hks::InternString*, hkbInternal::hks::InternString*) = 0;
        virtual void onFunctionParamTyped(hkbInternal::hks::InternString*, hkbInternal::hks::InternString*) = 0;
        virtual void onLocalDefinedTyped(hkbInternal::hks::InternString*, hkbInternal::hks::InternString*) = 0;
        virtual void onDefstruct(hkbInternal::hks::InternString*) = 0;
        virtual void onDefstructBacktable() = 0;
        virtual void onDefstructMetaslot(hkbInternal::hks::InternString*) = 0;
        virtual void onDefstructDefSlot(hkbInternal::hks::InternString*, hkbInternal::hks::InternString*) = 0;
        virtual void onDefstructEnd() = 0;
        virtual void onMkStructStart(hkbInternal::hks::InternString*) = 0;
        virtual void onMkStructEnd() = 0;
        virtual hkbInternal::hks::Method* getCompiledFunction() = 0;
        virtual hkbInternal::hks::CompilerStateInterface* setStateInterface(hkbInternal::hks::CompilerStateInterface*) = 0;
    };
}}


namespace hkbInternal { namespace hks
{
    class CompilerLexer : public hkbInternal::hks::CompilerTokens
    {
    public:
        CompilerLexer(hkbInternal::lua_State* s, hkbInternal::hks::CompilerReader reader, const char* sourceName, hkbInternal::hks::CompilerStateInterface* stateInterface);

        void readToken();
        const hkbInternal::hks::CompilerToken& peekNextToken();

        const hkbInternal::hks::CompilerToken& hkbInternal_hks_CompilerLexer_getCurrentToken() const;

        static const unsigned __int64 c_maxKeywordLen;
        static const char* const c_tokenNames[0];
        static const unsigned __int64 c_numKeywordTokens;

        hkbInternal::lua_State* const m_state;
        unsigned char unknown008[0x90];
    };
}}


namespace hkbInternal { namespace hks
{
    class Parser : public hkbInternal::hks::CompilerTokens, public hkbInternal::hks::BinOperatorEnum, public hkbInternal::hks::UnOperatorEnum
    {
    public:
        struct OperatorPriorityDesc;

        void operator=(const hkbInternal::hks::Parser&);
        Parser(hkbInternal::lua_State* state, hkbInternal::hks::CompilerLexer* lexer, hkbInternal::hks::CompilerParseAcceptor* acceptor, hkbInternal::hks::CompilerStateInterface* stateInterface);
        ~Parser();

        void signalError(const char* message);
    protected:
        void parseChunk();
        void parseFunctionBody(const int needsSelf, const unsigned int lineNumber);
        void checkExpectedToken(const int expected);
        void checkCurrentToken(const int expected);
        void checkExectedClosing(const int openToken, const int expectedClose, const unsigned int lineStarted);

    public:
        static const unsigned int c_unaryPriority;
        static const hkbInternal::hks::Parser::OperatorPriorityDesc c_opPriority[0];

        hkbInternal::lua_State* const m_state;
        hkbInternal::hks::CompilerStateInterface* const m_compilerState;
        hkbInternal::hks::CompilerLexer* const m_lexer;
        hkbInternal::hks::CompilerParseAcceptor* const m_acceptor;
        unsigned int m_numLevels;
        unsigned int unknown02c;
        hkbInternal::hks::InternString* m_internedSource;
    };
}}

// src: PC_PDB_2019 0x141a20920
void hkbInternal::hks::Parser::parseFunctionBody(const int needsSelf, const unsigned int lineNumber)
{
    m_acceptor->onFunctionBodystatStart(needsSelf, lineNumber);
    checkExpectedToken(0x28);
    if (m_lexer->hkbInternal_hks_CompilerLexer_getCurrentToken().m_id != 0x29)
    {
        m_acceptor->onFunctionArglistStart();
        while (true)
        {
            CompilerLexer* lexer = m_lexer;
            const CompilerToken& token = lexer->hkbInternal_hks_CompilerLexer_getCurrentToken();
            switch (token.m_id)
            {
            case 0x40001a:
                m_acceptor->onFunctionParamVararg();
                m_lexer->readToken();
                goto exitLoop;
            case 0x400022:
            {
                InternString* param = token.m_string;
                if (lexer->peekNextToken().m_id == 0x3a)
                {
                    m_lexer->readToken();
                    m_lexer->readToken();
                    checkCurrentToken(0x400022);
                    CompilerParseAcceptor* acceptor = m_acceptor;
                    acceptor->onFunctionParamTyped(param, m_lexer->hkbInternal_hks_CompilerLexer_getCurrentToken().m_string);
                }
                else
                {
                    m_acceptor->onFunctionParam(param);
                }
                m_lexer->readToken();
                break;
            }
            default:
                signalError("<name> or \"...\" expected");
                break;
            }

            CompilerLexer* tailLexer = m_lexer;
            if (tailLexer->hkbInternal_hks_CompilerLexer_getCurrentToken().m_id != 0x2c)
                break;
            tailLexer->readToken();
        }
    exitLoop:
        m_acceptor->onFunctionArglistEnd();
    }
    else
    {
        m_acceptor->onFunctionArglistEmpty();
    }

    checkExpectedToken(0x29);
    m_acceptor->onFunctionBodyStart();
    parseChunk();
    m_acceptor->onFunctionBodyEnd();
    checkExectedClosing(0x400009, 0x400006, lineNumber);
    m_acceptor->onFunctionBodystatEnd();
}
}   // namespace ns_hkbInternal_hks_Parser_parseFunctionBody

// @f4 0x141a20ae0
namespace ns_hkbInternal_hks_Parser_parseExpressionList {
// src: PC_PDB_2019 0x141a20ae0
class CompilerParseAcceptor {
public:
  virtual void VSlot0();
  virtual void VSlot1();
  virtual void VSlot2();
  virtual void VSlot3();
  virtual void VSlot4();
  virtual void VSlot5();
  virtual void VSlot6();
  virtual void VSlot7();
  virtual void VSlot8();
  virtual void VSlot9();
  virtual void VSlot10();
  virtual void VSlot11();
  virtual void VSlot12();
  virtual void VSlot13();
  virtual void VSlot14();
  virtual void VSlot15();
  virtual void VSlot16();
  virtual void VSlot17();
  virtual void VSlot18();
  virtual void VSlot19();
  virtual void VSlot20();
  virtual void VSlot21();
  virtual void VSlot22();
  virtual void VSlot23();
  virtual void VSlot24();
  virtual void VSlot25();
  virtual void VSlot26();
  virtual void VSlot27();
  virtual void VSlot28();
  virtual void VSlot29();
  virtual void VSlot30();
  virtual void VSlot31();
  virtual void VSlot32();
  virtual void VSlot33();
  virtual void VSlot34();
  virtual void VSlot35();
  virtual void VSlot36();
  virtual void VSlot37();
  virtual void VSlot38();
  virtual void VSlot39();
  virtual void VSlot40();
  virtual void VSlot41();
  virtual void VSlot42();
  virtual void VSlot43();
  virtual void VSlot44();
  virtual void VSlot45();
  virtual void VSlot46();
  virtual void VSlot47();
  virtual void VSlot48();
  virtual void VSlot49();
  virtual void VSlot50();
  virtual void VSlot51();
  virtual void VSlot52();
  virtual void VSlot53();
  virtual void VSlot54();
  virtual void VSlot55();
  virtual void VSlot56();
  virtual void VSlot57();
  virtual void VSlot58();
  virtual void VSlot59();
  virtual void VSlot60();
  virtual void VSlot61();
  virtual void VSlot62();
  virtual void VSlot63();
  virtual void VSlot64();
  virtual void VSlot65();
  virtual void VSlot66();
  virtual void VSlot67();
  virtual void VSlot68();
  virtual void VSlot69();
  virtual void VSlot70();
  virtual void VSlot71();
  virtual void VSlot72();
  virtual void VSlot73();
  virtual void VSlot74();
  virtual void VSlot75();
  virtual void VSlot76();
  virtual void VSlot77();
  virtual void VSlot78();
  virtual void VSlot79();
  virtual void VSlot80();
  virtual void VSlot81();
  virtual void VSlot82();
  virtual void VSlot83();
  virtual void VSlot84();
  virtual void VSlot85();
  virtual void VSlot86();
  virtual void VSlot87();
  virtual void VSlot88();
  virtual void VSlot89();
  virtual void VSlot90();
  virtual void VSlot91();
  virtual void VSlot92();
  virtual void VSlot93();
  virtual void VSlot94();
  virtual void VSlot95();
  virtual void VSlot96();
  virtual void VSlot97();
  virtual void VSlot98();
  virtual void VSlot99();
  virtual void VSlot100();
  virtual void VSlot101();
  virtual void VSlot102();
  virtual void VSlot103();
  virtual void VSlot104();
  virtual void VSlot105();
  virtual void VSlot106();
  virtual void VSlot107();
  virtual void OnComma();
};
struct CompilerToken { int type; };
struct Parser {
  char pad[8]; void* m_state; void* m_compilerState; void* m_lexer; CompilerParseAcceptor* m_acceptor;
};
void hkbInternal_hks_CompilerLexer_readToken(void* lexer);
void hkbInternal_hks_Parser_parseExpression(Parser* p);
CompilerToken* hkbInternal_hks_CompilerLexer_getCurrentToken(void* lexer);
unsigned int hkbInternal_hks_Parser_parseExpressionList(Parser* self)
{
  unsigned int count = 1;
  hkbInternal_hks_Parser_parseExpression(self);
  void* lexer = self->m_lexer;
  while (hkbInternal_hks_CompilerLexer_getCurrentToken(lexer)->type == 0x2c) {
    hkbInternal_hks_CompilerLexer_readToken(lexer);
    self->m_acceptor->OnComma();
    hkbInternal_hks_Parser_parseExpression(self);
    lexer = self->m_lexer;
    count++;
  }
  return count;
}
}   // namespace ns_hkbInternal_hks_Parser_parseExpressionList

// @f4 0x141a20b60
namespace ns_hkbInternal_hks_Parser_parseFunction {
struct Vtbl
{
    uint8_t unk00[0x178];
    void (*slot178)(void* self);
    void (*slot180)(void* self, int value);
    uint8_t unk188[0x140];
    void (*slot2c8)(void* self);
};

struct Sub
{
    Vtbl* vtbl;
};

struct Object
{
    uint8_t unk00[0x18];
    void* unk18;
    Sub* unk20;
};

void hkbInternal_hks_CompilerLexer_readToken(void* obj);
int hkbInternal_hks_Parser_parseFunctionName(Object* self);
void hkbInternal_hks_Parser_parseFunctionBody(Object* self, int a, int b);

void hkbInternal_hks_Parser_parseFunction(Object* self, int value)
{
    Sub* sub = self->unk20;
    sub->vtbl->slot178(sub);

    hkbInternal_hks_CompilerLexer_readToken(self->unk18);
    int result = hkbInternal_hks_Parser_parseFunctionName(self);

    Sub* sub2 = self->unk20;
    sub2->vtbl->slot2c8(sub2);

    hkbInternal_hks_Parser_parseFunctionBody(self, result, value);

    Sub* sub3 = self->unk20;
    sub3->vtbl->slot180(sub3, value);
}
}   // namespace ns_hkbInternal_hks_Parser_parseFunction

// @f4 0x141a20be0
namespace ns_hkbInternal_hks_Parser_parseLocalFunction {
namespace hkbInternal
{
namespace hks
{

struct CompilerLexer;
struct CompilerParseAcceptor;

struct Parser
{
    uint8_t unknown00[0x18];
    CompilerLexer* m_lexer;
    CompilerParseAcceptor* m_acceptor;
    uint8_t unknown28[0x10];

    void parseLocalFunction();
    void checkCurrentToken(int token);
    void parseFunctionBody(int flags, unsigned int line);
};

}
}

namespace hkbInternal
{
namespace hks
{

struct CompilerParseAcceptorVTable
{
    uint8_t pad00[0x1e0];
    void (*unk1e0)(CompilerParseAcceptor* acceptor);
    void (*unk1e8)(CompilerParseAcceptor* acceptor, void* value);
    void (*unk1f0)(CompilerParseAcceptor* acceptor);
};

struct CompilerParseAcceptor
{
    CompilerParseAcceptorVTable* vtable;
};

struct CompilerToken
{
    uint8_t pad00[8];
    void* value;
};

void hkbInternal_hks_CompilerLexer_readToken(CompilerLexer* lexer);
unsigned int hkbInternal_hks_CompilerLexer_getLineNumber(const CompilerLexer* lexer);
CompilerToken* hkbInternal_hks_CompilerLexer_getCurrentToken(CompilerLexer* lexer);
void hkbInternal_hks_Parser_checkCurrentToken(Parser* parser, int token);
void hkbInternal_hks_Parser_parseFunctionBody(Parser* parser, int flags, unsigned int line);

// src: PC_PDB_2019 0x141a20be0
void Parser::parseLocalFunction()
{
    hkbInternal_hks_CompilerLexer_readToken(m_lexer);
    hkbInternal_hks_Parser_checkCurrentToken(this, 0x400022);

    CompilerParseAcceptor* acceptor = m_acceptor;
    CompilerParseAcceptorVTable* vtable = acceptor->vtable;
    vtable->unk1e0(acceptor);

    CompilerParseAcceptor* acceptor2 = m_acceptor;
    CompilerParseAcceptorVTable* vtable2 = acceptor2->vtable;
    CompilerToken* token = hkbInternal_hks_CompilerLexer_getCurrentToken(m_lexer);
    vtable2->unk1e8(acceptor2, token->value);

    hkbInternal_hks_CompilerLexer_readToken(m_lexer);
    unsigned int line = hkbInternal_hks_CompilerLexer_getLineNumber(m_lexer);
    hkbInternal_hks_Parser_parseFunctionBody(this, 0, line);

    CompilerParseAcceptor* acceptor3 = m_acceptor;
    CompilerParseAcceptorVTable* vtable3 = acceptor3->vtable;
    vtable3->unk1f0(acceptor3);
}

}
}
}   // namespace ns_hkbInternal_hks_Parser_parseLocalFunction

// @f4 0x141a20c80
namespace ns_hkbInternal_hks_Parser_parseLocalDefinition {
typedef uint64_t vfunc_t(...);

namespace hkbInternal {
namespace hks {
class CompilerLexer;
class CompilerToken;
class Parser;
}
}
namespace hkbInternal {
namespace hks {
class CompilerLexer {
public:
    void readToken();
    hkbInternal::hks::CompilerToken const & peekNextToken();
};
class Parser {
protected:
    unsigned int parseExpressionList();
    void parseLocalDefinition();
    void signalTokenExpectedError(int);
    void checkCurrentToken(int);
};
}
}

uint8_t * hkbInternal_hks_CompilerLexer_getCurrentToken(uint8_t *);

// src: PC_PDB_2019 0x141a20c80
void hkbInternal::hks::Parser::parseLocalDefinition()
{
    uint8_t *self = (uint8_t *)this;
    uint64_t v1;
    int64_t *v2;
    uint8_t *this_00;
    uint32_t v3;
    int *v4;
    uint8_t *v5;
    uint8_t *v6;
    uint8_t *v7;

    (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(self + 0x20) + 0x1f8)))(*(int64_t **)(self + 0x20));
    while(true) {
        v4 = (int *)hkbInternal_hks_CompilerLexer_getCurrentToken(*(uint8_t **)(self + 0x18));
        if (*v4 != 0x400022) {
            ((hkbInternal::hks::Parser *)(self))->signalTokenExpectedError(0x400022);
        }
        v5 = hkbInternal_hks_CompilerLexer_getCurrentToken(*(uint8_t **)(self + 0x18));
        v1 = *(uint64_t *)(v5 + 8);
        v6 = ((uint8_t *)&(((hkbInternal::hks::CompilerLexer *)(*(uint8_t **)(self + 0x18)))->peekNextToken()));
        if (*(int *)v6 == 0x3a) {
            ((hkbInternal::hks::CompilerLexer *)(*(uint8_t **)(self + 0x18)))->readToken();
            ((hkbInternal::hks::CompilerLexer *)(*(uint8_t **)(self + 0x18)))->readToken();
            ((hkbInternal::hks::Parser *)(self))->checkCurrentToken(0x400022);
            v2 = *(int64_t **)(self + 0x20);
            v5 = (uint8_t *)*v2;
            v7 = hkbInternal_hks_CompilerLexer_getCurrentToken(*(uint8_t **)(self + 0x18));
            (*(vfunc_t *)(*(vfunc_t **)(v5 + 0x450)))(v2,v1,*(uint64_t *)(v7 + 8));
        }
        else {
            (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(self + 0x20) + 0x208)))(*(int64_t **)(self + 0x20),v1);
        }
        ((hkbInternal::hks::CompilerLexer *)(*(uint8_t **)(self + 0x18)))->readToken();
        this_00 = *(uint8_t **)(self + 0x18);
        v4 = (int *)hkbInternal_hks_CompilerLexer_getCurrentToken(this_00);
        if (*v4 != 0x2c) break;
        ((hkbInternal::hks::CompilerLexer *)(this_00))->readToken();
    }
    v4 = (int *)hkbInternal_hks_CompilerLexer_getCurrentToken(this_00);
    if (*v4 == 0x3d) {
        ((hkbInternal::hks::CompilerLexer *)(this_00))->readToken();
        (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(self + 0x20) + 0x210)))(*(int64_t **)(self + 0x20));
        v3 = ((hkbInternal::hks::Parser *)(self))->parseExpressionList();
        (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(self + 0x20) + 0x218)))(*(int64_t **)(self + 0x20),v3);
    }
    else {
        (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(self + 0x20) + 0x220)))(*(int64_t **)(self + 0x20));
    }

    (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(self + 0x20) + 0x200)))(*(int64_t **)(self + 0x20));
    return;
}
}   // namespace ns_hkbInternal_hks_Parser_parseLocalDefinition

// @f4 0x141a20dd0
namespace ns_hkbInternal_hks_Parser_parseReturn {
// src: PC_PDB_2019 0x141a20dd0
class CompilerParseAcceptor {
public:
  virtual void VSlot0();
  virtual void VSlot1();
  virtual void VSlot2();
  virtual void VSlot3();
  virtual void VSlot4();
  virtual void VSlot5();
  virtual void VSlot6();
  virtual void VSlot7();
  virtual void VSlot8();
  virtual void VSlot9();
  virtual void VSlot10();
  virtual void VSlot11();
  virtual void VSlot12();
  virtual void VSlot13();
  virtual void VSlot14();
  virtual void VSlot15();
  virtual void VSlot16();
  virtual void VSlot17();
  virtual void VSlot18();
  virtual void VSlot19();
  virtual void VSlot20();
  virtual void VSlot21();
  virtual void VSlot22();
  virtual void VSlot23();
  virtual void VSlot24();
  virtual void VSlot25();
  virtual void VSlot26();
  virtual void VSlot27();
  virtual void VSlot28();
  virtual void VSlot29();
  virtual void VSlot30();
  virtual void VSlot31();
  virtual void VSlot32();
  virtual void VSlot33();
  virtual void VSlot34();
  virtual void VSlot35();
  virtual void VSlot36();
  virtual void VSlot37();
  virtual void VSlot38();
  virtual void VSlot39();
  virtual void VSlot40();
  virtual void VSlot41();
  virtual void VSlot42();
  virtual void VSlot43();
  virtual void VSlot44();
  virtual void VSlot45();
  virtual void VSlot46();
  virtual void VSlot47();
  virtual void VSlot48();
  virtual void VSlot49();
  virtual void VSlot50();
  virtual void VSlot51();
  virtual void VSlot52();
  virtual void VSlot53();
  virtual void VSlot54();
  virtual void VSlot55();
  virtual void VSlot56();
  virtual void VSlot57();
  virtual void VSlot58();
  virtual void VSlot59();
  virtual void VSlot60();
  virtual void VSlot61();
  virtual void VSlot62();
  virtual void VSlot63();
  virtual void VSlot64();
  virtual void VSlot65();
  virtual void VSlot66();
  virtual void VSlot67();
  virtual void VSlot68();
  virtual void ReturnEmpty();
  virtual void BeginReturn();
  virtual void EndReturn(int n);
};
struct CompilerToken { int type; };
struct Parser {
  char pad[8]; void* m_state; void* m_compilerState; void* m_lexer; CompilerParseAcceptor* m_acceptor;
};
void hkbInternal_hks_CompilerLexer_readToken(void* lexer);
int hkbInternal_hks_Parser_isFollowBlock(const Parser* p);
CompilerToken* hkbInternal_hks_CompilerLexer_getCurrentToken(void* lexer);
int hkbInternal_hks_Parser_parseExpressionList(Parser* p);
void hkbInternal_hks_Parser_parseReturn(Parser* self)
{
  hkbInternal_hks_CompilerLexer_readToken(self->m_lexer);
  if (hkbInternal_hks_Parser_isFollowBlock(self) || hkbInternal_hks_CompilerLexer_getCurrentToken(self->m_lexer)->type == 0x3b) {
    self->m_acceptor->ReturnEmpty();
  } else {
    self->m_acceptor->BeginReturn();
    int n = hkbInternal_hks_Parser_parseExpressionList(self);
    self->m_acceptor->EndReturn(n);
  }
}
}   // namespace ns_hkbInternal_hks_Parser_parseReturn

// @f4 0x141a20e40
namespace ns_hkbInternal_hks_Parser_parseBreak {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
};


void hkbInternal_hks_Parser_parseBreak(Object* apArg1)
{
    apArg1->m20->vf72();
}
}   // namespace ns_hkbInternal_hks_Parser_parseBreak

// @f4 0x141a20e60
namespace ns_hkbInternal_hks_Parser_parseStructConstructor {
struct Self;

struct Vtbl
{
    uint8_t unk00[0x480];
    void (*unk480)(void* self, void* arg);
    void (*unk488)(void* self);
};

struct Object
{
    Vtbl* vtbl;
};

struct Owner
{
    uint8_t unk00[0x18];
    void* unk18;
    Object* unk20;
};

void hkbInternal_hks_CompilerLexer_readToken(void* p);
void hkbInternal_hks_Parser_checkCurrentToken(Self*,int);
void* hkbInternal_hks_CompilerLexer_getCurrentToken(void* p);
void hkbInternal_hks_Parser_parseConstructor(Owner* self);

void hkbInternal_hks_Parser_parseStructConstructor(Owner* self)
{
    hkbInternal_hks_CompilerLexer_readToken(self->unk18);
    hkbInternal_hks_Parser_checkCurrentToken((Self*)self, 0x400022);

    Object* obj = self->unk20;
    Vtbl* vtbl = obj->vtbl;
    void* arg = *(void**)((uint8_t*)hkbInternal_hks_CompilerLexer_getCurrentToken(self->unk18) + 8);
    vtbl->unk480(obj, arg);

    hkbInternal_hks_CompilerLexer_readToken(self->unk18);
    hkbInternal_hks_Parser_parseConstructor(self);

    Object* obj2 = self->unk20;
    Vtbl* vtbl2 = obj2->vtbl;
    vtbl2->unk488(obj2);
}
}   // namespace ns_hkbInternal_hks_Parser_parseStructConstructor

// @f4 0x141a20ee0
namespace ns_hkbInternal_hks_Parser_parseDefstruct {
namespace hkbInternal {

struct lua_State;

namespace hks {

struct CompilerTokens {
    enum TokenType {
        TK_END = 0x400006,
        TK_NAME = 0x400022
    };
};

struct BinOperatorEnum {};
struct UnOperatorEnum {};

class CompilerStateInterface;

struct InternString {
    uint8_t pad0[0x14];
    char m_data[1];
};

struct Token {
    int m_type;
    uint32_t pad4;
    InternString* m_string;
};

class CompilerLexer;

} // namespace hks
} // namespace hkbInternal

extern "C" hkbInternal::hks::Token* hkbInternal_hks_CompilerLexer_getCurrentToken(hkbInternal::hks::CompilerLexer* lexer);

namespace hkbInternal {
namespace hks {

class CompilerLexer {
public:
    void readToken();

    bool testNext(int token) {
        if (hkbInternal_hks_CompilerLexer_getCurrentToken(this)->m_type == token) {
            readToken();
            return true;
        }
        return false;
    }
};

class CompilerParseAcceptor {
public:
    virtual void vfunc_000();
    virtual void vfunc_001();
    virtual void vfunc_002();
    virtual void vfunc_003();
    virtual void vfunc_004();
    virtual void vfunc_005();
    virtual void vfunc_006();
    virtual void vfunc_007();
    virtual void vfunc_008();
    virtual void vfunc_009();
    virtual void vfunc_010();
    virtual void vfunc_011();
    virtual void vfunc_012();
    virtual void vfunc_013();
    virtual void vfunc_014();
    virtual void vfunc_015();
    virtual void vfunc_016();
    virtual void vfunc_017();
    virtual void vfunc_018();
    virtual void vfunc_019();
    virtual void vfunc_020();
    virtual void vfunc_021();
    virtual void vfunc_022();
    virtual void vfunc_023();
    virtual void vfunc_024();
    virtual void vfunc_025();
    virtual void vfunc_026();
    virtual void vfunc_027();
    virtual void vfunc_028();
    virtual void vfunc_029();
    virtual void vfunc_030();
    virtual void vfunc_031();
    virtual void vfunc_032();
    virtual void vfunc_033();
    virtual void vfunc_034();
    virtual void vfunc_035();
    virtual void vfunc_036();
    virtual void vfunc_037();
    virtual void vfunc_038();
    virtual void vfunc_039();
    virtual void vfunc_040();
    virtual void vfunc_041();
    virtual void vfunc_042();
    virtual void vfunc_043();
    virtual void vfunc_044();
    virtual void vfunc_045();
    virtual void vfunc_046();
    virtual void vfunc_047();
    virtual void vfunc_048();
    virtual void vfunc_049();
    virtual void vfunc_050();
    virtual void vfunc_051();
    virtual void vfunc_052();
    virtual void vfunc_053();
    virtual void vfunc_054();
    virtual void vfunc_055();
    virtual void vfunc_056();
    virtual void vfunc_057();
    virtual void vfunc_058();
    virtual void vfunc_059();
    virtual void vfunc_060();
    virtual void vfunc_061();
    virtual void vfunc_062();
    virtual void vfunc_063();
    virtual void vfunc_064();
    virtual void vfunc_065();
    virtual void vfunc_066();
    virtual void vfunc_067();
    virtual void vfunc_068();
    virtual void vfunc_069();
    virtual void vfunc_070();
    virtual void vfunc_071();
    virtual void vfunc_072();
    virtual void vfunc_073();
    virtual void vfunc_074();
    virtual void vfunc_075();
    virtual void vfunc_076();
    virtual void vfunc_077();
    virtual void vfunc_078();
    virtual void vfunc_079();
    virtual void vfunc_080();
    virtual void vfunc_081();
    virtual void vfunc_082();
    virtual void vfunc_083();
    virtual void vfunc_084();
    virtual void vfunc_085();
    virtual void vfunc_086();
    virtual void vfunc_087();
    virtual void vfunc_088();
    virtual void vfunc_089();
    virtual void vfunc_090();
    virtual void vfunc_091();
    virtual void vfunc_092();
    virtual void vfunc_093();
    virtual void vfunc_094();
    virtual void vfunc_095();
    virtual void vfunc_096();
    virtual void vfunc_097();
    virtual void vfunc_098();
    virtual void vfunc_099();
    virtual void vfunc_100();
    virtual void vfunc_101();
    virtual void vfunc_102();
    virtual void vfunc_103();
    virtual void vfunc_104();
    virtual void vfunc_105();
    virtual void vfunc_106();
    virtual void vfunc_107();
    virtual void vfunc_108();
    virtual void vfunc_109();
    virtual void vfunc_110();
    virtual void vfunc_111();
    virtual void vfunc_112();
    virtual void vfunc_113();
    virtual void vfunc_114();
    virtual void vfunc_115();
    virtual void vfunc_116();
    virtual void vfunc_117();
    virtual void vfunc_118();
    virtual void vfunc_119();
    virtual void vfunc_120();
    virtual void vfunc_121();
    virtual void vfunc_122();
    virtual void vfunc_123();
    virtual void vfunc_124();
    virtual void vfunc_125();
    virtual void vfunc_126();
    virtual void vfunc_127();
    virtual void vfunc_128();
    virtual void vfunc_129();
    virtual void vfunc_130();
    virtual void vfunc_131();
    virtual void vfunc_132();
    virtual void vfunc_133();
    virtual void vfunc_134();
    virtual void vfunc_135();
    virtual void vfunc_136();
    virtual void vfunc_137();
    virtual void vfunc_138();
    virtual void beginDefstruct(InternString* name);
    virtual void acceptProxytable();
    virtual void acceptMeta(InternString* name);
    virtual void acceptStructField(InternString* name, InternString* typeName);
    virtual void endDefstruct();
};

class Parser : public CompilerTokens, public BinOperatorEnum, public UnOperatorEnum {
public:
    void signalError(const char* msg);

protected:
    void checkExpectedToken(int token);
    void checkCurrentToken(int token);
    void parseDefstruct();

    CompilerParseAcceptor* getAcceptor() { return m_acceptor; }
    CompilerLexer* getLexer() { return m_lexer; }

    lua_State* m_state;
    CompilerStateInterface* m_compilerState;
    CompilerLexer* m_lexer;
    CompilerParseAcceptor* m_acceptor;
    unsigned int m_numLevels;
    InternString* m_internedSource;
};

} // namespace hks
} // namespace hkbInternal

// Parses a defstruct block, handling optional leading proxytable/meta directives and typed fields.
// src: PC_PDB_2019 0x141a20ee0
void hkbInternal::hks::Parser::parseDefstruct() {
    checkCurrentToken(TK_NAME);
    // Q14: getLexer() preserves the rdi/rbx register assignment at the opening acceptor call.
    getAcceptor()->beginDefstruct(hkbInternal_hks_CompilerLexer_getCurrentToken(getLexer())->m_string);
    m_lexer->readToken();

    int seenField = 0;
    while (hkbInternal_hks_CompilerLexer_getCurrentToken(m_lexer)->m_type != TK_END) {
        checkCurrentToken(TK_NAME);
        InternString* name = hkbInternal_hks_CompilerLexer_getCurrentToken(m_lexer)->m_string;
        m_lexer->readToken();

        if (strcmp(name->m_data, "proxytable") == 0) {
            if (seenField) {
                signalError("proxytable/meta definition must be at the start of the struct.");
            }
            getAcceptor()->acceptProxytable();
        } else if (strcmp(name->m_data, "meta") == 0) {
            if (seenField) {
                signalError("proxytable/meta definition must be at the start of the struct.");
            }
            checkExpectedToken(':');
            checkCurrentToken(TK_NAME);
            getAcceptor()->acceptMeta(hkbInternal_hks_CompilerLexer_getCurrentToken(m_lexer)->m_string);
            m_lexer->readToken();
        } else {
            seenField = 1;
            checkExpectedToken(':');
            checkCurrentToken(TK_NAME);
            getAcceptor()->acceptStructField(name, hkbInternal_hks_CompilerLexer_getCurrentToken(m_lexer)->m_string);
            m_lexer->readToken();
        }

        m_lexer->testNext(';');
    }

    getAcceptor()->endDefstruct();
    m_lexer->readToken();
}
}   // namespace ns_hkbInternal_hks_Parser_parseDefstruct

// @f4 0x141a210c0
namespace ns_hkbInternal_hks_Parser_parsePrefixExpression {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
    Object3* m20; // +0x20
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75(void*);
};

void hkbInternal_hks_CompilerLexer_readToken(void*);
Object2* hkbInternal_hks_CompilerLexer_getCurrentToken(void*);
int hkbInternal_hks_CompilerLexer_getLineNumber(void*, Object2*);
void hkbInternal_hks_Parser_signalError(void*, const char*);
void hkbInternal_hks_Parser_parseExpression(void*);
void hkbInternal_hks_Parser_checkExectedClosing(void*, int, int, int);

void hkbInternal_hks_Parser_parsePrefixExpression(Object* apArg1)
{
    Object2* result = (Object2*)hkbInternal_hks_CompilerLexer_getCurrentToken(apArg1->m18);
    if (result->m0 != 0x28)
    {
        if (result->m0 != 0x400022)
        {
            hkbInternal_hks_Parser_signalError(apArg1, "unexpected symbol");
            return;
        }
        apArg1->m20->vf75(result->m8);
        hkbInternal_hks_CompilerLexer_readToken(apArg1->m18);
        return;
    }
    int result3 = hkbInternal_hks_CompilerLexer_getLineNumber(apArg1->m18, result);
    hkbInternal_hks_CompilerLexer_readToken(apArg1->m18);
    apArg1->m20->vf73();
    hkbInternal_hks_Parser_parseExpression(apArg1);
    apArg1->m20->vf74();
    hkbInternal_hks_Parser_checkExectedClosing(apArg1, 0x28, 0x28 + 1, result3);
}
}   // namespace ns_hkbInternal_hks_Parser_parsePrefixExpression

// @f4 0x141a21180
namespace ns_hkbInternal_hks_Parser_parseField {
struct Vtbl
{
    uint8_t unk00[0x260];
    void (*unk260)(void* self);
    void (*unk268)(void* self, void* arg);
};

struct Self
{
    uint8_t unk00[0x18];
    void* unk18;
    void* unk20;
};

void hkbInternal_hks_CompilerLexer_readToken(void* p);
void* hkbInternal_hks_CompilerLexer_getCurrentToken(void* p);
void hkbInternal_hks_Parser_checkCurrentToken(Self* self, int flags);

void hkbInternal_hks_Parser_parseField(Self* self)
{
    void* handle = self->unk20;
    (*(Vtbl**)handle)->unk260(handle);

    hkbInternal_hks_CompilerLexer_readToken(self->unk18);

    hkbInternal_hks_Parser_checkCurrentToken(self, 0x400022);

    void* handle2 = self->unk20;
    Vtbl* vtbl = *(Vtbl**)handle2;
    void* result = hkbInternal_hks_CompilerLexer_getCurrentToken(self->unk18);
    vtbl->unk268(handle2, *(void**)((uint8_t*)result + 8));

    hkbInternal_hks_CompilerLexer_readToken(self->unk18);
}
}   // namespace ns_hkbInternal_hks_Parser_parseField

// @f4 0x141a211f0
namespace ns_hkbInternal_hks_Parser_parseIndex {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    void* m18;
    Object2* m20;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
};

extern "C" int hkbInternal_hks_CompilerLexer_getLineNumber(void*);
extern "C" void hkbInternal_hks_CompilerLexer_readToken(void*);
extern "C" void hkbInternal_hks_Parser_parseExpression(void*);
extern "C" void hkbInternal_hks_Parser_checkExectedClosing(void*, int, int, int);

void hkbInternal_hks_Parser_parseIndex(Object* apArg1)
{
    Object* __restrict parser = apArg1;
    unsigned int lineNumber = hkbInternal_hks_CompilerLexer_getLineNumber((&parser->m18)[0]);
    hkbInternal_hks_CompilerLexer_readToken(parser->m18);
    parser->m20->vf78();
    hkbInternal_hks_Parser_parseExpression(parser);
    parser->m20->vf79();
    hkbInternal_hks_Parser_checkExectedClosing(parser, 0x5b, 0x5d, lineNumber);
}
}   // namespace ns_hkbInternal_hks_Parser_parseIndex

// @f4 0x141a21260
namespace ns_hkbInternal_hks_Parser_parseFunctionArguments {
// src: PC_PDB_2019 0x141a21260
namespace hkbInternal {
namespace hks {
class InternString;
struct Token { int type; int pad; void* value; };
class CompilerLexer { public: void readToken(); unsigned int getLineNumber() const; char pad[0x5c]; unsigned int m_prevLine; };
}
}
extern "C" hkbInternal::hks::Token* hkbInternal_hks_CompilerLexer_getCurrentToken(hkbInternal::hks::CompilerLexer* lexer);
namespace hkbInternal {
namespace hks {
class CompilerParseAcceptor {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void s80();
    virtual void s81(unsigned int line);
    virtual void s82();
    virtual void s83();
    virtual void s84(void* name);
    virtual void s85();
    virtual void s86();
};
class lua_State;
class CompilerStateInterface;
class Parser {
public:
    void signalError(const char* msg);
protected:
    void parseFunctionArguments();
    void parseConstructor();
    unsigned int parseExpressionList();
    void checkExectedClosing(int a, int b, unsigned int line);
private:
    char pad0[8];
    lua_State* m_state;
    CompilerStateInterface* m_compilerState;
    CompilerLexer* m_lexer;
    CompilerParseAcceptor* m_acceptor;
    unsigned int m_numLevels;
    InternString* m_internedSource;
};
void Parser::parseFunctionArguments()
{
    unsigned int line = m_lexer->getLineNumber();
    m_acceptor->s80();
    CompilerLexer* lx = m_lexer;
    Token* t = hkbInternal_hks_CompilerLexer_getCurrentToken(lx);
    int type = t->type;
    switch (type) {
    case 0x28:
        if (lx->getLineNumber() != lx->m_prevLine)
            signalError("ambiguous syntax (function call x new statement)");
        m_lexer->readToken();
        if (hkbInternal_hks_CompilerLexer_getCurrentToken(m_lexer)->type == 0x29) {
            m_acceptor->s82();
        } else {
            m_acceptor->s85();
            parseExpressionList();
            m_acceptor->s86();
        }
        checkExectedClosing(0x28, 0x29, line);
        break;
    case 0x7b:
        m_acceptor->s83();
        parseConstructor();
        break;
    case 0x400023:
        m_acceptor->s84(t->value);
        m_lexer->readToken();
        break;
    default:
        signalError("function arguments expected");
        break;
    }
    m_acceptor->s81(line);
}
}
}
}   // namespace ns_hkbInternal_hks_Parser_parseFunctionArguments

// @f4 0x141a21390
namespace ns_hkbInternal_hks_Parser_parseAssignment {
struct TokenStream;

struct Token {
    int type;
};

struct Local {
    uint64_t unk00;
};

struct State {
    virtual void unk000();
    virtual void unk008();
    virtual void unk010();
    virtual void unk018();
    virtual void unk020();
    virtual void unk028();
    virtual void unk030();
    virtual void unk038();
    virtual void unk040();
    virtual void unk048();
    virtual void unk050();
    virtual void unk058();
    virtual void unk060();
    virtual void unk068();
    virtual void unk070();
    virtual void unk078();
    virtual void unk080();
    virtual void unk088();
    virtual void unk090();
    virtual void unk098();
    virtual void unk0a0();
    virtual void unk0a8();
    virtual void unk0b0();
    virtual void unk0b8();
    virtual void unk0c0();
    virtual void unk0c8();
    virtual void unk0d0();
    virtual void unk0d8();
    virtual void unk0e0();
    virtual void unk0e8();
    virtual void unk0f0();
    virtual void unk0f8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual void unk2b8();
    virtual void unk2c0();
    virtual void unk2c8();
    virtual void unk2d0();
    virtual void unk2d8();
    virtual void unk2e0();
    virtual void unk2e8();
    virtual void unk2f0();
    virtual void unk2f8();
    virtual void unk300();
    virtual void unk308();
    virtual void unk310();
    virtual void unk318();
    virtual void unk320();
    virtual void unk328();
    virtual void unk330();
    virtual void unk338();
    virtual void unk340();
    virtual void unk348();
    virtual void unk350();
    virtual void unk358();
    virtual void unk360();
    virtual void unk368();
    virtual void unk370();
    virtual void unk378();
    virtual void unk380();
    virtual void unk388();
    virtual void unk390();
    virtual void unk398();
    virtual void unk3a0();
    virtual void unk3a8();
    virtual void unk3b0();
    virtual void unk3b8();
    virtual void unk3c0();
    virtual void unk3c8();
    virtual void unk3d0();
    virtual void unk3d8(uint32_t count);
    virtual void unk3e0();
    virtual void unk3e8();
    virtual void unk3f0();
    virtual void unk3f8(int value);
};

struct Parser {
    uint8_t unk00[0x18];
    TokenStream* token;
    State* state;
    uint32_t varCount;
};
void* hkbInternal_hks_CompilerLexer_getCurrentToken(void*);
void hkbInternal_hks_CompilerLexer_readToken(void*);
void hkbInternal_hks_Parser_parsePrimaryExpression(Parser* parser, Local* local);
void hkbInternal_hks_Parser_signalError(void*, const char*);
void hkbInternal_hks_Parser_checkExpectedToken(void*, int);
int hkbInternal_hks_Parser_parseExpressionList(Parser* parser);

void hkbInternal_hks_Parser_parseAssignment(Parser* parser, uint32_t count)
{
    parser->state->unk3d0();
    if (reinterpret_cast<Token*>(hkbInternal_hks_CompilerLexer_getCurrentToken(parser->token))->type == 0x2c) {
        hkbInternal_hks_CompilerLexer_readToken(parser->token);
        parser->state->unk3e0();
        Local local;
        hkbInternal_hks_Parser_parsePrimaryExpression(parser, &local);
        if (parser->varCount + count > 0x80)
            hkbInternal_hks_Parser_signalError(parser, "too many variables in an assignment");
        parser->state->unk3e8();
        hkbInternal_hks_Parser_parseAssignment(parser, count + 1);
    } else {
        parser->state->unk3f0();
        hkbInternal_hks_Parser_checkExpectedToken(parser, 0x3d);
        int value = hkbInternal_hks_Parser_parseExpressionList(parser);
        parser->state->unk3f8(value);
    }
    parser->state->unk3d8(count);
}
}   // namespace ns_hkbInternal_hks_Parser_parseAssignment

// @f4 0x141a21470
namespace ns_hkbInternal_hks_Parser_parseSimpleStatement {
// src: PC_PDB_2019 0x141a21470
class CompilerParseAcceptor {
public:
  virtual void VSlot0();
  virtual void VSlot1();
  virtual void VSlot2();
  virtual void VSlot3();
  virtual void VSlot4();
  virtual void VSlot5();
  virtual void VSlot6();
  virtual void VSlot7();
  virtual void VSlot8();
  virtual void VSlot9();
  virtual void VSlot10();
  virtual void VSlot11();
  virtual void VSlot12();
  virtual void VSlot13();
  virtual void VSlot14();
  virtual void VSlot15();
  virtual void VSlot16();
  virtual void VSlot17();
  virtual void VSlot18();
  virtual void VSlot19();
  virtual void VSlot20();
  virtual void VSlot21();
  virtual void VSlot22();
  virtual void VSlot23();
  virtual void VSlot24();
  virtual void VSlot25();
  virtual void VSlot26();
  virtual void VSlot27();
  virtual void VSlot28();
  virtual void VSlot29();
  virtual void VSlot30();
  virtual void VSlot31();
  virtual void VSlot32();
  virtual void VSlot33();
  virtual void VSlot34();
  virtual void VSlot35();
  virtual void VSlot36();
  virtual void VSlot37();
  virtual void VSlot38();
  virtual void VSlot39();
  virtual void VSlot40();
  virtual void VSlot41();
  virtual void VSlot42();
  virtual void VSlot43();
  virtual void VSlot44();
  virtual void VSlot45();
  virtual void VSlot46();
  virtual void VSlot47();
  virtual void VSlot48();
  virtual void VSlot49();
  virtual void VSlot50();
  virtual void VSlot51();
  virtual void VSlot52();
  virtual void VSlot53();
  virtual void VSlot54();
  virtual void VSlot55();
  virtual void VSlot56();
  virtual void VSlot57();
  virtual void VSlot58();
  virtual void VSlot59();
  virtual void VSlot60();
  virtual void VSlot61();
  virtual void VSlot62();
  virtual void VSlot63();
  virtual void VSlot64();
  virtual void VSlot65();
  virtual void VSlot66();
  virtual void VSlot67();
  virtual void VSlot68();
  virtual void VSlot69();
  virtual void VSlot70();
  virtual void VSlot71();
  virtual void VSlot72();
  virtual void VSlot73();
  virtual void VSlot74();
  virtual void VSlot75();
  virtual void VSlot76();
  virtual void VSlot77();
  virtual void VSlot78();
  virtual void VSlot79();
  virtual void VSlot80();
  virtual void VSlot81();
  virtual void VSlot82();
  virtual void VSlot83();
  virtual void VSlot84();
  virtual void VSlot85();
  virtual void VSlot86();
  virtual void VSlot87();
  virtual void VSlot88();
  virtual void VSlot89();
  virtual void VSlot90();
  virtual void VSlot91();
  virtual void VSlot92();
  virtual void VSlot93();
  virtual void VSlot94();
  virtual void VSlot95();
  virtual void VSlot96();
  virtual void VSlot97();
  virtual void VSlot98();
  virtual void VSlot99();
  virtual void VSlot100();
  virtual void VSlot101();
  virtual void VSlot102();
  virtual void VSlot103();
  virtual void VSlot104();
  virtual void VSlot105();
  virtual void VSlot106();
  virtual void VSlot107();
  virtual void VSlot108();
  virtual void VSlot109();
  virtual void VSlot110();
  virtual void VSlot111();
  virtual void VSlot112();
  virtual void VSlot113();
  virtual void VSlot114();
  virtual void VSlot115();
  virtual void VSlot116();
  virtual void VSlot117();
  virtual void VSlot118();
  virtual void VSlot119();
  virtual void VSlot120();
  virtual void VSlot121();
  virtual void VSlot122();
  virtual void VSlot123();
  virtual void VSlot124();
  virtual void VSlot125();
  virtual void VSlot126();
  virtual void VSlot127();
  virtual void VSlot128();
  virtual void VSlot129();
  virtual void BeginStatementExpr();
  virtual int EndStatementExpr();
  virtual void FunctionCallStatement();
};
struct Parser {
  char pad[8]; void* m_state; void* m_compilerState; void* m_lexer; CompilerParseAcceptor* m_acceptor;
};
void hkbInternal_hks_Parser_parsePrimaryExpression(Parser* p, int& isCall);
void hkbInternal_hks_Parser_parseAssignment(Parser* p, unsigned int n);
int hkbInternal_hks_Parser_parseSimpleStatement(Parser* self)
{
  self->m_acceptor->BeginStatementExpr();
  bool isAssign;
  {
    int isCall = 0;
    hkbInternal_hks_Parser_parsePrimaryExpression(self, isCall);
    isAssign = (isCall == 0);
  }
  if (isAssign) {
    hkbInternal_hks_Parser_parseAssignment(self, 1);
    return self->m_acceptor->EndStatementExpr();
  }
  self->m_acceptor->FunctionCallStatement();
  return self->m_acceptor->EndStatementExpr();
}
}   // namespace ns_hkbInternal_hks_Parser_parseSimpleStatement

// @f4 0x141a214f0
namespace ns_hkbInternal_hks_Parser_parseSimpleExpression {
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts and virtual slots of the stand-in types; gaps named by their offset)
namespace hkbInternal
{
    struct lua_State;
}
namespace hkbInternal { namespace hks
{
    struct Method;
    class InternString;
    class CompilerStateInterface;
}}

// src: PDB 1.10.155 (static members, the size, 0x1, gaps named by their offset)
namespace hkbInternal { namespace hks
{
    class CompilerTokens
    {
    public:
        static const int c_firstTokenId;

        unsigned char unknown000[0x1];
    };
}}

// src: PDB 1.10.155 (the size, 0x1, gaps named by their offset)
namespace hkbInternal { namespace hks
{
    class BinOperatorEnum
    {
    public:
        unsigned char unknown000[0x1];
    };
}}

// src: PDB 1.10.155 (the size, 0x1, gaps named by their offset)
namespace hkbInternal { namespace hks
{
    class UnOperatorEnum
    {
    public:
        unsigned char unknown000[0x1];
    };
}}

// src: PDB 1.10.155 (the destructor, the constructor, methods operator=, parameter names, members at their offsets, the size, 0x20)
namespace hkbInternal { namespace hks
{
    class HksCharacterBuffer
    {
    public:
        HksCharacterBuffer(hkbInternal::lua_State* s, unsigned __int64 initSize);
        ~HksCharacterBuffer();
        void operator=(const hkbInternal::hks::HksCharacterBuffer&);

        hkbInternal::lua_State* const m_state;
        char* m_buffer;
        unsigned __int64 m_bufferSize;
        unsigned __int64 m_dataLen;
    };
}}

// src: PDB 1.10.155 (the destructor, the constructor, methods char*, operator=, parameter names, members at their offsets, the size, 0x30)
namespace hkbInternal { namespace hks
{
    class CompilerReader
    {
    public:
        enum StreamState;

        CompilerReader(hkbInternal::lua_State* s, const char* (* reader)(hkbInternal::lua_State*, void*, unsigned __int64*), void* udata);
        ~CompilerReader();
        void operator=(const hkbInternal::hks::CompilerReader&);

        hkbInternal::lua_State* const m_state;
        const char* (* const m_reader)(hkbInternal::lua_State*, void*, unsigned __int64*);
        void* const m_userData;
        unsigned __int64 m_bytesRemaining;
        const char* m_bufferPos;
        hkbInternal::hks::CompilerReader::StreamState m_streamState;
        char m_currentByte;
        char m_lastByte;
    };
}}

// src: PDB 1.10.155 (the constructors, parameter names, the members used, at their offsets, the size, 0x10, gaps named by their offset)
namespace hkbInternal { namespace hks
{
    class CompilerToken
    {
    public:
        CompilerToken(int id, unsigned __int64 literal);
        CompilerToken(int id, float number);
        CompilerToken(int tokId);
        CompilerToken(hkbInternal::lua_State* s, int tokenId, const hkbInternal::hks::HksCharacterBuffer& buffer);
        CompilerToken(char n);
        CompilerToken();

        int m_id;
        unsigned char unknown004[0x4];
        union
        {
            float m_number;
            hkbInternal::hks::InternString* m_string;
            unsigned __int64 m_literalInt;
        };
    };
}}

// src: PDB 1.10.155 (base, the constructor, methods getCurrentToken, getLineNumber, readToken, parameter names, the members used, at their offsets, static members, the size, 0x98)
namespace hkbInternal { namespace hks
{
    class CompilerLexer : public hkbInternal::hks::CompilerTokens
    {
    public:
        enum TextModes;

        CompilerLexer(hkbInternal::lua_State* s, hkbInternal::hks::CompilerReader reader, const char* sourceName, hkbInternal::hks::CompilerStateInterface* stateInterface);

        void readToken();
        // CompilerLexer::getCurrentToken (src: PDB 1.10.155): the shared map has no name at this address.
        const hkbInternal::hks::CompilerToken& hkbInternal_hks_CompilerLexer_getCurrentToken() const;
        unsigned int getLineNumber() const;

        static const unsigned __int64 c_maxKeywordLen;
        static const char* const c_tokenNames[0];
        static const unsigned __int64 c_numKeywordTokens;

        hkbInternal::lua_State* const m_state;
        hkbInternal::hks::HksCharacterBuffer m_currentBuffer;
        hkbInternal::hks::CompilerReader m_reader;
        unsigned int m_lineNumber;
        unsigned int m_lastLineNumber;
        hkbInternal::hks::CompilerToken m_curToken;
        hkbInternal::hks::CompilerToken m_nextToken;
        const char* const m_sourceName;
        hkbInternal::hks::CompilerStateInterface* const m_compilerState;
        char m_localeDecPoint;
        hkbInternal::hks::CompilerLexer::TextModes m_textMode;
    };
}}

// src: PDB 1.10.155 (the destructor, virtual slots 1 to 147 (overload groups in descending slot order), parameter names, the size, 0x8)
namespace hkbInternal { namespace hks
{
    class CompilerParseAcceptor
    {
    public:
        virtual ~CompilerParseAcceptor();
        virtual void onParseStart() = 0;
        virtual void onParseEnd() = 0;
        virtual void onEnterBlock(const int) = 0;
        virtual void onLeaveBlock() = 0;
        virtual void onIfBranch() = 0;
        virtual void onIfThenStart() = 0;
        virtual void onIfThenEnd() = 0;
        virtual void onIfStart() = 0;
        virtual void onElseifStart() = 0;
        virtual void onElseStart() = 0;
        virtual void onElseEnd() = 0;
        virtual void onIfEnd() = 0;
        virtual void onWhileStart() = 0;
        virtual void onWhileEnd() = 0;
        virtual void onWhileConditionStart() = 0;
        virtual void onWhileConditionEnd() = 0;
        virtual void onWhileBodyStart() = 0;
        virtual void onWhileBodyEnd() = 0;
        virtual void onForStart() = 0;
        virtual void onForEnd() = 0;
        virtual void onForBody() = 0;
        virtual void onForBodyStart() = 0;
        virtual void onForBodyEnd() = 0;
        virtual void onForNumericStart(const unsigned int) = 0;
        virtual void onForNumericEnd() = 0;
        virtual void onForNumericIterator(hkbInternal::hks::InternString*) = 0;
        virtual void onForNumericInitValueStart() = 0;
        virtual void onForNumericInitValueEnd() = 0;
        virtual void onForNumericLimitValueStart() = 0;
        virtual void onForNumericLimitValueEnd() = 0;
        virtual void onForNumericStepValueStart() = 0;
        virtual void onForNumericStepValueEnd() = 0;
        virtual void onForNumericDefaultStep() = 0;
        virtual void onForListStart() = 0;
        virtual void onForListEnd() = 0;
        virtual void onForListIteratorsStart() = 0;
        virtual void onForListIteratorsEnd() = 0;
        virtual void onForListIterator(hkbInternal::hks::InternString*) = 0;
        virtual void onForListIterSourceStart() = 0;
        virtual void onForListIterSourceEnd(const unsigned int) = 0;
        virtual void onRepeatStart() = 0;
        virtual void onRepeatEnd() = 0;
        virtual void onRepeatBodyStart() = 0;
        virtual void onRepeatBodyEnd() = 0;
        virtual void onRepeatConditionalStart() = 0;
        virtual void onRepeatConditionalEnd() = 0;
        virtual void onFunctionStart() = 0;
        virtual void onFunctionEnd(const unsigned int) = 0;
        virtual void onFunctionFirstName(hkbInternal::hks::InternString*) = 0;
        virtual void onFunctionNameField(hkbInternal::hks::InternString*) = 0;
        virtual void onFunctionNeedsSelf(hkbInternal::hks::InternString*) = 0;
        virtual void onFunctionArglistStart() = 0;
        virtual void onFunctionArglistEnd() = 0;
        virtual void onFunctionParam(hkbInternal::hks::InternString*) = 0;
        virtual void onFunctionParamVararg() = 0;
        virtual void onFunctionArglistEmpty() = 0;
        virtual void onFunctionBodyStart() = 0;
        virtual void onFunctionBodyEnd() = 0;
        virtual void onFunctionCall() = 0;
        virtual void onLocalFunctionStart() = 0;
        virtual void onLocalFunctionName(hkbInternal::hks::InternString*) = 0;
        virtual void onLocalFunctionEnd() = 0;
        virtual void onLocalDefStart() = 0;
        virtual void onLocalDefEnd() = 0;
        virtual void onLocalDefined(hkbInternal::hks::InternString*) = 0;
        virtual void onLocalDefAssignmentStart() = 0;
        virtual void onLocalDefAssignmentEnd(const unsigned int) = 0;
        virtual void onLocalDefNoAssignment() = 0;
        virtual void onReturnEmpty() = 0;
        virtual void onReturnListStart() = 0;
        virtual void onReturnListEnd(const unsigned int) = 0;
        virtual void onBreak() = 0;
        virtual void onPrefixSubExpressionStart() = 0;
        virtual void onPrefixSubExpressionEnd() = 0;
        virtual void onPrefixIdent(hkbInternal::hks::InternString*) = 0;
        virtual void onFieldSeparator() = 0;
        virtual void onField(hkbInternal::hks::InternString*) = 0;
        virtual void onIndexStart() = 0;
        virtual void onIndexEnd() = 0;
        virtual void onFunctionArgumentsStart() = 0;
        virtual void onFunctionArgumentsEnd(const unsigned int) = 0;
        virtual void onFunctionArgumentsEmpty() = 0;
        virtual void onFunctionArgumentsTable() = 0;
        virtual void onFunctionArgumentsLiteral(hkbInternal::hks::InternString*) = 0;
        virtual void onFunctionArgumentsListStart() = 0;
        virtual void onFunctionArgumentsListEnd() = 0;
        virtual void onFunctionBodystatStart(const int, const unsigned int) = 0;
        virtual void onFunctionBodystatEnd() = 0;
        virtual void onFunctionNameParsed() = 0;
        virtual void onConstructorStart() = 0;
        virtual void onConstructorEnd() = 0;
        virtual void onConstructorNextField() = 0;
        virtual void onConstructorListFieldStart() = 0;
        virtual void onConstructorListFieldEnd() = 0;
        virtual void onRecordFieldStart() = 0;
        virtual void onRecordFieldEnd() = 0;
        virtual void onRecordFieldIdent(hkbInternal::hks::InternString*) = 0;
        virtual void onRecordFieldAssignment() = 0;
        virtual void onExpressionStart() = 0;
        virtual void onExpressionEnd() = 0;
        virtual void onExpressionNumber(const float) = 0;
        virtual void onExpressionString(hkbInternal::hks::InternString*) = 0;
        virtual void onExpressionIntLiteral(const unsigned __int64, const int) = 0;
        virtual void onExpressionNil() = 0;
        virtual void onExpressionTrue() = 0;
        virtual void onExpressionFalse() = 0;
        virtual void onExpressionDots() = 0;
        virtual void onExpressionListNext() = 0;
        virtual void onSingleExpressionStart() = 0;
        virtual void onSingleExpressionEnd() = 0;
        virtual void onSubexpressionStart() = 0;
        virtual void onUnaryOperatorStart(const unsigned int) = 0;
        virtual void onUnaryOperatorEnd(const unsigned int) = 0;
        virtual void onInfixOperatorStart(const unsigned int) = 0;
        virtual void onInfixOperatorEnd(const unsigned int) = 0;
        virtual void onSubexpressionEnd() = 0;
        virtual void onExpressionIndexStart() = 0;
        virtual void onExpressionIndexEnd() = 0;
        virtual void onPrimaryExpressionStart() = 0;
        virtual void onPrimaryExpressionEnd() = 0;
        virtual void onSelfCall(hkbInternal::hks::InternString*) = 0;
        virtual void onAssignmentStart(const unsigned int) = 0;
        virtual void onAssignmentEnd(const unsigned int) = 0;
        virtual void onAssignmentNextStart() = 0;
        virtual void onAssignmentNextEnd() = 0;
        virtual void onAssignmentBodyStart() = 0;
        virtual void onAssignmentBodyEnd(const unsigned int) = 0;
        virtual void onStatementStart() = 0;
        virtual void onStatementEnd() = 0;
        virtual void onSimpleStatementStart() = 0;
        virtual void onSimpleStatementEnd() = 0;
        virtual void onSimpleStatementFuncall() = 0;
        virtual void onConditionalStart() = 0;
        virtual void onConditionalEnd() = 0;
        virtual void onForNumericIteratorTyped(hkbInternal::hks::InternString*, hkbInternal::hks::InternString*) = 0;
        virtual void onForListIteratorTyped(hkbInternal::hks::InternString*, hkbInternal::hks::InternString*) = 0;
        virtual void onFunctionParamTyped(hkbInternal::hks::InternString*, hkbInternal::hks::InternString*) = 0;
        virtual void onLocalDefinedTyped(hkbInternal::hks::InternString*, hkbInternal::hks::InternString*) = 0;
        virtual void onDefstruct(hkbInternal::hks::InternString*) = 0;
        virtual void onDefstructBacktable() = 0;
        virtual void onDefstructMetaslot(hkbInternal::hks::InternString*) = 0;
        virtual void onDefstructDefSlot(hkbInternal::hks::InternString*, hkbInternal::hks::InternString*) = 0;
        virtual void onDefstructEnd() = 0;
        virtual void onMkStructStart(hkbInternal::hks::InternString*) = 0;
        virtual void onMkStructEnd() = 0;
        virtual hkbInternal::hks::Method* getCompiledFunction() = 0;
        virtual hkbInternal::hks::CompilerStateInterface* setStateInterface(hkbInternal::hks::CompilerStateInterface*) = 0;
    };
}}

// src: PDB 1.10.155 (bases, the destructor, the constructor, methods operator=, parseConstructor, parseFunctionBody, parsePrimaryExpression, parseSimpleExpression, parseStructConstructor, parameter names, the members used, at their offsets, static members, the size, 0x38, gaps named by their offset)
namespace hkbInternal { namespace hks
{
    class Parser : public hkbInternal::hks::CompilerTokens, public hkbInternal::hks::BinOperatorEnum, public hkbInternal::hks::UnOperatorEnum
    {
    public:
        struct OperatorPriorityDesc;

        void operator=(const hkbInternal::hks::Parser&);
        Parser(hkbInternal::lua_State* state, hkbInternal::hks::CompilerLexer* lexer, hkbInternal::hks::CompilerParseAcceptor* acceptor, hkbInternal::hks::CompilerStateInterface* stateInterface);
        ~Parser();

    protected:
        void parseFunctionBody(const int needsSelf, const unsigned int lineNumber);
        void parseStructConstructor();
        void parseSimpleExpression();
        void parsePrimaryExpression(int& isExpressionCall);
        void parseConstructor();

    public:
        static const unsigned int c_unaryPriority;
        static const hkbInternal::hks::Parser::OperatorPriorityDesc c_opPriority[0];

        hkbInternal::lua_State* const m_state;
        hkbInternal::hks::CompilerStateInterface* const m_compilerState;
        hkbInternal::hks::CompilerLexer* const m_lexer;
        hkbInternal::hks::CompilerParseAcceptor* const m_acceptor;
        unsigned int m_numLevels;
        hkbInternal::hks::InternString* m_internedSource;
    };
}}


namespace hkbInternal { namespace hks
{
    // src: PC_PDB_2019 0x141a214f0
    void Parser::parseSimpleExpression()
    {
        const CompilerToken& token = m_lexer->hkbInternal_hks_CompilerLexer_getCurrentToken();

        switch (token.m_id)
        {
        case 0x7b:
            return parseConstructor();
        case 0x400007:
            m_acceptor->onExpressionFalse();
            break;
        case 0x400009:
            m_lexer->readToken();
            return parseFunctionBody(0, m_lexer->getLineNumber());
        case 0x40000d:
            m_acceptor->onExpressionNil();
            break;
        case 0x400013:
            m_acceptor->onExpressionTrue();
            break;
        case 0x400017:
            return parseStructConstructor();
        case 0x40001a:
            m_acceptor->onExpressionDots();
            break;
        case 0x40001f:
            m_acceptor->onExpressionNumber(token.m_number);
            break;
        case 0x400020:
        case 0x400021:
            m_acceptor->onExpressionIntLiteral(token.m_literalInt, token.m_id);
            break;
        case 0x400023:
            m_acceptor->onExpressionString(token.m_string);
            break;
        default:
        {
            int isExpressionCallIgnored;
            parsePrimaryExpression(isExpressionCallIgnored);
            return;
        }
        }

        m_lexer->readToken();
    }
}}
}   // namespace ns_hkbInternal_hks_Parser_parseSimpleExpression

// @f4 0x141a21690
namespace ns_hkbInternal_hks_Parser_parseListField {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
};

void hkbInternal_hks_Parser_parseExpression(void*);

void hkbInternal_hks_Parser_parseListField(Object* apArg1)
{
    apArg1->m20->vf93();
    hkbInternal_hks_Parser_parseExpression(apArg1);
    apArg1->m20->vf94();
}
}   // namespace ns_hkbInternal_hks_Parser_parseListField

// @f4 0x141a216d0
namespace ns_hkbInternal_hks_Parser_parseRecordField {
struct Interface {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual void unk2b8();
    virtual void unk2c0();
    virtual void unk2c8();
    virtual void unk2d0();
    virtual void unk2d8();
    virtual void unk2e0();
    virtual void unk2e8();
    virtual void unk2f0();
    virtual void unk2f8();
    virtual void unk300();
    virtual void HandleMessage(void* message);
    virtual void unk308();
    virtual void unk318();
};

struct Message {
    uint32_t type;
    void* data;
};

struct Context {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* other;
    Interface* interface;
    void* result;
};

void* hkbInternal_hks_CompilerLexer_getCurrentToken(void* other);
void hkbInternal_hks_CompilerLexer_readToken(void* other);
void hkbInternal_hks_Parser_parseIndex(Context* context);
void hkbInternal_hks_Parser_checkExpectedToken(void*,int);
void hkbInternal_hks_Parser_parseExpression(Context* context);

void hkbInternal_hks_Parser_parseRecordField(Context* context)
{
    context->interface->unk2f8();

    Message* message = (Message*)hkbInternal_hks_CompilerLexer_getCurrentToken(context->other);
    if (message->type == 0x400022) {
        context->interface->HandleMessage(message->data);
        hkbInternal_hks_CompilerLexer_readToken(context->other);
    } else {
        hkbInternal_hks_Parser_parseIndex(context);
    }

    hkbInternal_hks_Parser_checkExpectedToken((void*)context, 0x3d);
    context->interface->unk308();
    hkbInternal_hks_Parser_parseExpression(context);
    context->interface->unk300();
}
}   // namespace ns_hkbInternal_hks_Parser_parseRecordField

// @f4 0x141a218c0
namespace ns_hkbInternal_hks_Parser_parseConstructor {
// src: PC_PDB_2019 0x141a218c0

namespace hkbInternal {
namespace hks {

class CompilerToken {
public:
    int32_t m_type;
};

class CompilerLexer {
public:
    uint32_t getLineNumber() const;
    const CompilerToken& peekNextToken();
    void readToken();
};

class CompilerParseAcceptor {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64();
    virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69();
    virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74();
    virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79();
    virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83(); virtual void v84();
    virtual void v85(); virtual void v86(); virtual void v87(); virtual void v88(); virtual void v89();
    virtual void beginConstructor();      // +0x2d0 (90)
    virtual void endConstructor();        // +0x2d8 (91)
    virtual void beginConstructorField(); // +0x2e0 (92)
};

class Parser {
public:
    uint8_t unk00[0x18];
    CompilerLexer* m_lexer;            // +0x18
    CompilerParseAcceptor* m_acceptor; // +0x20

protected:
    void checkExpectedToken(int tok);
    void checkExectedClosing(int openTok, int closeTok, uint32_t line);
    void parseListField();
    void parseRecordField();
    void parseConstructor();
};

} // namespace hks
} // namespace hkbInternal

extern const hkbInternal::hks::CompilerToken& hkbInternal_hks_CompilerLexer_getCurrentToken(hkbInternal::hks::CompilerLexer* lexer);

void hkbInternal::hks::Parser::parseConstructor()
{
    uint32_t line = m_lexer->getLineNumber();
    m_acceptor->beginConstructor();
    checkExpectedToken('{');
    if (hkbInternal_hks_CompilerLexer_getCurrentToken(m_lexer).m_type != '}') {
        do {
            m_acceptor->beginConstructorField();
            CompilerLexer* lexer = m_lexer;
            int tok = hkbInternal_hks_CompilerLexer_getCurrentToken(lexer).m_type;
            switch (tok) {
            case '[':
                parseRecordField();
                break;
            case 0x400022:
                if (lexer->peekNextToken().m_type == '=') {
                    parseRecordField();
                } else {
                    parseListField();
                }
                break;
            default:
                parseListField();
                break;
            }
            CompilerLexer* lexer2 = m_lexer;
            int sep = hkbInternal_hks_CompilerLexer_getCurrentToken(lexer2).m_type;
            if (sep != ',' && sep != ';') {
                break;
            }
            lexer2->readToken();
        } while (hkbInternal_hks_CompilerLexer_getCurrentToken(m_lexer).m_type != '}');
    }
    checkExectedClosing('{', '}', line);
    m_acceptor->endConstructor();
}
}   // namespace ns_hkbInternal_hks_Parser_parseConstructor

// @f4 0x141a219d0
namespace ns_hkbInternal_hks_Parser_resolveUnOperator {
int hkbInternal_hks_Parser_resolveUnOperator(void* unused, const int* value)
{
    int code = *value;
    switch (code)
    {
    case 0x23:
        return 2;
    case 0x2d:
        return 0;
    case 0x40000e:
        return 1;
    default:
        return 3;
    }
}
}   // namespace ns_hkbInternal_hks_Parser_resolveUnOperator

// @f4 0x141a21a00
namespace ns_hkbInternal_hks_Parser_resolveBinOperator {
// src: PC_PDB_2019 0x141a21a00
int fn_141a21a00(void*, const int* tok) {
    switch (*tok) {
    case 0x2b:
        return 0;
    case 0x2d:
        return 1;
    case 0x2a:
        return 2;
    case 0x2f:
        return 3;
    case 0x25:
        return 4;
    case 0x5e:
        return 5;
    case 0x400019:
        return 6;
    case 0x40001e:
        return 7;
    case 0x40001b:
        return 8;
    case 0x3c:
        return 9;
    case 0x40001d:
        return 10;
    case 0x3e:
        return 11;
    case 0x40001c:
        return 12;
    case 0x400001:
        return 13;
    case 0x40000f:
        return 14;
    default:
        return 15;
    }
}
}   // namespace ns_hkbInternal_hks_Parser_resolveBinOperator

// @f4 0x141a21b40
namespace ns_hkbInternal_hks_Parser_parseSubexpression {
// src: PC_PDB_2019 0x141a21b40
namespace hkbInternal {
namespace hks {
class InternString;
class CompilerToken { public: int type; int pad; void* value; };
class CompilerLexer { public: void readToken(); };
}
}
extern "C" hkbInternal::hks::CompilerToken* hkbInternal_hks_CompilerLexer_getCurrentToken(hkbInternal::hks::CompilerLexer* lexer);
extern "C" const unsigned char hkbInternal_hks_Parser_c_opPriority[];
namespace hkbInternal {
namespace hks {
class CompilerParseAcceptor {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void sl0();
    virtual void sl1(unsigned int op);
    virtual void sl2(unsigned int op);
    virtual void sl3(unsigned int op);
    virtual void sl4(unsigned int op);
    virtual void sl5();
};
class lua_State;
class CompilerStateInterface;
class Parser {
protected:
    unsigned int parseSubexpression(int limit);
    void enterLevel();
    void leaveLevel();
    unsigned int resolveUnOperator(const CompilerToken& t) const;
    unsigned int resolveBinOperator(const CompilerToken& t) const;
    void parseSimpleExpression();
private:
    char pad0[8];
    lua_State* m_state;
    CompilerStateInterface* m_compilerState;
    CompilerLexer* m_lexer;
    CompilerParseAcceptor* m_acceptor;
    unsigned int m_numLevels;
    InternString* m_internedSource;
};
unsigned int Parser::parseSubexpression(int limit)
{
    enterLevel();
    m_acceptor->sl0();
    unsigned int op = resolveUnOperator(*hkbInternal_hks_CompilerLexer_getCurrentToken(m_lexer));
    if (op != 3) {
        m_acceptor->sl1(op);
        m_lexer->readToken();
        parseSubexpression(8);
        m_acceptor->sl2(op);
    } else {
        parseSimpleExpression();
    }
    unsigned int bin = resolveBinOperator(*hkbInternal_hks_CompilerLexer_getCurrentToken(m_lexer));
    while (bin != 0xf && (int)hkbInternal_hks_Parser_c_opPriority[(unsigned __int64)bin * 2] > limit) {
        m_lexer->readToken();
        m_acceptor->sl3(bin);
        unsigned int next = parseSubexpression(hkbInternal_hks_Parser_c_opPriority[(unsigned __int64)bin * 2 + 1]);
        m_acceptor->sl4(bin);
        bin = next;
    }
    m_acceptor->sl5();
    leaveLevel();
    return bin;
}
}
}
}   // namespace ns_hkbInternal_hks_Parser_parseSubexpression

// @f4 0x141a21c80
namespace ns_hkbInternal_hks_Parser_parseExpression {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
};

void hkbInternal_hks_Parser_parseSubexpression(void*, int);

void hkbInternal_hks_Parser_parseExpression(Object* apArg1)
{
    apArg1->m20->vf99();
    hkbInternal_hks_Parser_parseSubexpression(apArg1, 0);
    apArg1->m20->vf100();
}
}   // namespace ns_hkbInternal_hks_Parser_parseExpression

// @f4 0x141a21cc0
namespace ns_hkbInternal_hks_Parser_parseSingleExpression {
// addr: 0x141a21cc0
// src: reasoned name

struct Task {
    char pad00[0x20];
    void* object;
};

struct Vtable {
    char pad00[0x368];
    void (*fn368)(void* self);
    void (*fn370)(void* self);
};

extern void hkbInternal_hks_Parser_parseExpression(void* self);

void hkbInternal_hks_Parser_parseSingleExpression(Task* task)
{
    void* object = task->object;
    Vtable* vt = *(Vtable**)object;
    vt->fn368(object);
    hkbInternal_hks_Parser_parseExpression(task);
    object = task->object;
    vt = *(Vtable**)object;
    vt->fn370(object);
}
}   // namespace ns_hkbInternal_hks_Parser_parseSingleExpression

// @f4 0x141a21d00
namespace ns_hkbInternal_hks_Parser_parseStatement {
// src: PC_PDB_2019 0x141a21d00 hkbInternal::hks::Parser::parseStatement
struct CompilerToken { int type; };
struct Parser {
  char pad[8]; void* m_state; void* m_compilerState; void* m_lexer; void* m_acceptor;
  unsigned int m_numLevels; void* m_internedSource;
};
void hkbInternal_hks_CompilerLexer_readToken(void* lexer);                 // CompilerLexer::readToken
unsigned int hkbInternal_hks_CompilerLexer_getLineNumber(const void* lexer);   // CompilerLexer::getLineNumber
CompilerToken* hkbInternal_hks_CompilerLexer_getCurrentToken(void* lexer);       // current token
void hkbInternal_hks_Parser_parseBlock(Parser* p);                   // parseBlock
void hkbInternal_hks_Parser_parseIf(Parser* p, unsigned int line); // parseIf
void hkbInternal_hks_Parser_parseWhile(Parser* p, unsigned int line); // parseWhile
void hkbInternal_hks_Parser_parseFor(Parser* p, unsigned int line); // parseFor
void hkbInternal_hks_Parser_parseRepeat(Parser* p, unsigned int line); // parseRepeat
void hkbInternal_hks_Parser_parseFunction(Parser* p, unsigned int line); // parseFunction
void hkbInternal_hks_Parser_parseLocalFunction(Parser* p);                   // parseLocalFunction
void hkbInternal_hks_Parser_parseLocalDefinition(Parser* p);                   // parseLocalDefinition
void hkbInternal_hks_Parser_parseReturn(Parser* p);                   // parseReturn
void hkbInternal_hks_Parser_parseBreak(Parser* p);                   // parseBreak
void hkbInternal_hks_Parser_parseDefstruct(Parser* p);                   // parseDefstruct
void hkbInternal_hks_Parser_parseSimpleStatement(Parser* p);                   // parseSimpleStatement
void hkbInternal_hks_Parser_checkExectedClosing(Parser* p, int what, int who, unsigned int line); // checkExectedClosing

int hkbInternal_hks_Parser_parseStatement(Parser* self)
{
  void* lexer = self->m_lexer;
  unsigned int line = hkbInternal_hks_CompilerLexer_getLineNumber(lexer);
  switch (hkbInternal_hks_CompilerLexer_getCurrentToken(lexer)->type) {
  case 0x40000a:  // if
    hkbInternal_hks_Parser_parseIf(self, line);
    return 0;
  case 0x400015:  // while
    hkbInternal_hks_Parser_parseWhile(self, line);
    return 0;
  case 0x400003:  // do
    hkbInternal_hks_CompilerLexer_readToken(lexer);
    hkbInternal_hks_Parser_parseBlock(self);
    hkbInternal_hks_Parser_checkExectedClosing(self, 0x400003, 0x400006, line);
    return 0;
  case 0x400008:  // for
    hkbInternal_hks_Parser_parseFor(self, line);
    return 0;
  case 0x400010:  // repeat
    hkbInternal_hks_Parser_parseRepeat(self, line);
    return 0;
  case 0x400009:  // function
    hkbInternal_hks_Parser_parseFunction(self, line);
    return 0;
  case 0x40000c:  // local
    hkbInternal_hks_CompilerLexer_readToken(lexer);
    if (hkbInternal_hks_CompilerLexer_getCurrentToken(self->m_lexer)->type == 0x400009)
      hkbInternal_hks_Parser_parseLocalFunction(self);
    else
      hkbInternal_hks_Parser_parseLocalDefinition(self);
    return 0;
  case 0x400011:  // return
    hkbInternal_hks_Parser_parseReturn(self);
    return 1;
  case 0x400002:  // break
    hkbInternal_hks_CompilerLexer_readToken(lexer);
    hkbInternal_hks_Parser_parseBreak(self);
    return 1;
  case 0x400016:  // defstruct
    hkbInternal_hks_CompilerLexer_readToken(lexer);
    hkbInternal_hks_Parser_parseDefstruct(self);
    return 0;
  default:
    hkbInternal_hks_Parser_parseSimpleStatement(self);
    return 0;
  }
}
}   // namespace ns_hkbInternal_hks_Parser_parseStatement

// @f4 0x141a21f40
namespace ns_hkbInternal_hks_Parser_isFollowBlock {
// int hkbInternal::hks::Parser::isFollowBlock() const
// src: PC_PDB_2019 0x141a21f40
struct Token
{
    int token;
};

struct Lexer
{
    const Token* hkbInternal_hks_CompilerLexer_getCurrentToken(); // the current token
};

struct Parser_141a21f40
{
    char pad[0x18];
    Lexer* m_lexer;
    int hkbInternal_hks_Parser_isFollowBlock() const;
};

int Parser_141a21f40::hkbInternal_hks_Parser_isFollowBlock() const
{
    switch (m_lexer->hkbInternal_hks_CompilerLexer_getCurrentToken()->token)
    {
    case 0x400004:
    case 0x400005:
    case 0x400006:
    case 0x400014:
    case 0x400024:
        return 1;
    default:
        return 0;
    }
}
}   // namespace ns_hkbInternal_hks_Parser_isFollowBlock

// @f4 0x141a21f90
namespace ns_hkbInternal_hks_Parser_signalTokenExpectedError {
extern void hkbInternal_hkss_stringPrint(uint64_t, uint64_t, uint64_t, uint64_t);
extern void hkbInternal_hks_CompilerToken_toString(uint64_t, uint64_t, uint64_t);
extern void hkbInternal_hks_Parser_signalError(uint64_t, uint64_t);

void hkbInternal_hks_Parser_signalTokenExpectedError(uint64_t argument1,uint32_t argument2)
{
  uint32_t buffer118 [4];
  uint8_t buffer108 [128];
  uint8_t buffer88 [128];

  buffer118[0] = argument2;
  hkbInternal_hks_CompilerToken_toString((uint64_t)(buffer118), (uint64_t)(buffer108), (uint64_t)(0x80));
  hkbInternal_hkss_stringPrint((uint64_t)(buffer88), (uint64_t)(0x80), (uint64_t)("%s expected"), (uint64_t)(buffer108));
  hkbInternal_hks_Parser_signalError((uint64_t)(argument1), (uint64_t)(buffer88));
  return;
}
}   // namespace ns_hkbInternal_hks_Parser_signalTokenExpectedError

// @f4 0x141a22000
namespace ns_hkbInternal_hks_Parser_checkExpectedToken {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void hkbInternal_hks_CompilerLexer_readToken(void*);
void hkbInternal_hks_Parser_checkCurrentToken(void*);

void hkbInternal_hks_Parser_checkExpectedToken(Object* apArg1)
{
    hkbInternal_hks_Parser_checkCurrentToken(apArg1);
    hkbInternal_hks_CompilerLexer_readToken(apArg1->m18);
}
}   // namespace ns_hkbInternal_hks_Parser_checkExpectedToken

// @f4 0x141a22030
namespace ns_hkbInternal_hks_Parser_checkCurrentToken {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

struct Object2
{
    int m0; // +0x0
};

Object2* hkbInternal_hks_CompilerLexer_getCurrentToken(void*, int);
void hkbInternal_hks_Parser_signalTokenExpectedError(void*, int);

void hkbInternal_hks_Parser_checkCurrentToken(Object* apArg1, int apArg2)
{
    if ((hkbInternal_hks_CompilerLexer_getCurrentToken(apArg1->m18, apArg2))->m0 != apArg2)
    {
        hkbInternal_hks_Parser_signalTokenExpectedError(apArg1, apArg2);
    }
}
}   // namespace ns_hkbInternal_hks_Parser_checkCurrentToken

// @f4 0x141a22070
namespace ns_hkbInternal_hks_Parser_checkExectedClosing {
extern const char string_1755[]; // src: STRING "%s expected (to close %s at line %i)"

namespace hkbInternal
{
struct lua_State;

// src: PC_PDB_2019 0x141a05f50
int hkss_stringPrint(char* buffer, size_t capacity, const char* format, ...);

namespace hks
{
class CompilerStateInterface;
class CompilerParseAcceptor;
class InternString;

// src: PC_PDB_2019, Parser base classes
class CompilerTokens {};
class BinOperatorEnum {};
class UnOperatorEnum {};

// src: PC_PDB_2019 0x141a1e8d0
class CompilerToken
{
public:
    explicit CompilerToken(int tokenType) : type(tokenType) {}
    bool operator!=(int tokenType) const { return type != tokenType; } // src: PC_PDB_2019 0x141a4ae00

    int type; // src: reasoned name for the token discriminator

    // src: reasoned token payload for number and string literals
    union
    {
        double number;
        InternString* string;
    } value;

    void toString(char* buffer, size_t capacity) const;
};

// src: PC_PDB_2019 0x141a1ec80, 0x141a1ed10
class CompilerLexer
{
public:
    const CompilerToken& hkbInternal_hks_CompilerLexer_getCurrentToken();
    void readToken();
    unsigned int getLineNumber() const;
};

// src: PC_PDB_2019 0x141a22070
class Parser : public CompilerTokens, public BinOperatorEnum, public UnOperatorEnum
{
public:
    void signalError(const char* message); // src: PC_PDB_2019 0x141a20030

protected:
    void signalTokenExpectedError(int expected); // src: PC_PDB_2019 0x141a21f90
    void checkExectedClosing(int openToken, int expectedClose, unsigned int lineStarted);

private:
    lua_State* m_state;
    CompilerStateInterface* m_compilerState;
    CompilerLexer* m_lexer;
    CompilerParseAcceptor* m_acceptor;
    unsigned int m_numLevels;
    InternString* m_internedSource;
};
}
}

// src: PC_PDB_2019 0x141a22070
void hkbInternal::hks::Parser::checkExectedClosing(
    int openToken, int expectedClose, unsigned int lineStarted)
{
    Parser* __restrict parser = this;
    const CompilerToken& currentToken = parser->m_lexer->hkbInternal_hks_CompilerLexer_getCurrentToken();
    CompilerLexer& lexer = *parser->m_lexer;
    if (currentToken != expectedClose)
    {
        const unsigned int currentLine = lexer.getLineNumber();
        if (currentLine == lineStarted)
        {
            parser->signalTokenExpectedError(expectedClose);
            return;
        }

        char errorMessage[256];
        char openTokenStr[128];
        char closeTokenStr[128];
        CompilerToken(openToken).toString(openTokenStr, sizeof openTokenStr);
        CompilerToken(expectedClose).toString(closeTokenStr, sizeof closeTokenStr);
        hkss_stringPrint(errorMessage, sizeof errorMessage,
            string_1755, closeTokenStr, openTokenStr, static_cast<int>(lineStarted));
        parser->signalError(errorMessage);
        return;
    }

    lexer.readToken();
}
}   // namespace ns_hkbInternal_hks_Parser_checkExectedClosing

// @f4 0x141a22160
namespace ns_hkbInternal_hks_Parser_skipOptionalToken {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

struct Object2
{
    int m0; // +0x0
};

void hkbInternal_hks_CompilerLexer_readToken(void*);
Object2* hkbInternal_hks_CompilerLexer_getCurrentToken(void*, int);

void hkbInternal_hks_Parser_skipOptionalToken(Object* apArg1, int apArg2)
{
    void* value = apArg1->m18;
    if ((hkbInternal_hks_CompilerLexer_getCurrentToken(apArg1->m18, apArg2))->m0 == apArg2)
    {
        hkbInternal_hks_CompilerLexer_readToken(value);
    }
}
}   // namespace ns_hkbInternal_hks_Parser_skipOptionalToken

// @f4 0x141a221a0
namespace ns_hkbInternal_hks_Parser_enterLevel {
void hkbInternal_hks_Parser_signalError(void* context, const char* message);

struct SyntaxLevel
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t level;
};

void hkbInternal_hks_Parser_enterLevel(SyntaxLevel* context)
{
    if (context->level > 0x7f)
        hkbInternal_hks_Parser_signalError(context, "chunk has too many syntax levels");
    context->level++;
}
}   // namespace ns_hkbInternal_hks_Parser_enterLevel

// @f4 0x141a221e0
namespace ns_hkbInternal_hks_Parser_leaveLevel {
// src: PC_PDB_2019 0x141a221e0  void hkbInternal::hks::Parser::leaveLevel()
struct hkbInternal_hks_Parser_leaveLevel
{
    uint8_t pad0[0x28];   // 0x00
    int value;                // 0x28
    void dec();
};

void hkbInternal_hks_Parser_leaveLevel::dec()
{
    --value;
}
}   // namespace ns_hkbInternal_hks_Parser_leaveLevel

// @f4 0x141a221f0
namespace ns_hkbInternal_hks_CodeGenerator_ctor {
namespace hkbInternal {
namespace hks {class CodeGenerator;class HksGlobal;class InternString;class Method;}
struct lua_State {uint64_t chunkHeader[2];hks::HksGlobal* m_global;};
struct HksCompilerSettings {int m_emitStructCode;const char** m_stripNames;int m_emitGlobalMemoization,_m_isHksGlobalMemoTestingMode,m_bytecodeSharingFormat,m_enableIntLiterals;void* m_debugMap;};
namespace hks {
class HksGlobal {public:unsigned char globalState[0x150];CodeGenerator* m_codeGenerator;};
class CompilerStateInterface;
class __declspec(novtable) CompilerParseAcceptor {public:virtual ~CompilerParseAcceptor();};
class BinOperatorEnum {};class UnOperatorEnum {};
struct StructSlot {StructSlot():m_name(0),m_protoIndex(0),m_type(0),m_specialSlot(0){}InternString* m_name;unsigned short m_protoIndex;unsigned char m_type;int m_specialSlot;unsigned char m_slotIndex,m_slotPosIndex;};
struct StructProto {uint64_t m_slotsSize;int m_hasMeta,m_hasBacking,m_isForward;unsigned short m_protoIndex;InternString* m_name;StructSlot m_slots[1];};
template<class T,int Initial,int Growth> class HksDynamicVector {
public:
    struct Node {
        Node():m_buffer(reinterpret_cast<T*>(m_bufferStorage)),m_nextNode(0),m_prevNode(0){}
        uint64_t m_bufferStorage[sizeof(T)*Initial/8];
        T* m_buffer;
        Node* m_nextNode;Node* m_prevNode;
    };
    HksDynamicVector(lua_State* state):m_state(state),m_firstNode(0),m_currentNode(0),m_bufferCurrentPlace(0),m_bufferNextPlace(0),m_size(0),m_storageSize(0) {m_firstNode=&m_stackNode;m_currentNode=m_firstNode;m_bufferNextPlace=m_currentNode->m_buffer;m_storageSize=Initial;}
    lua_State* m_state;
    Node m_stackNode;
    Node *m_firstNode,*m_currentNode;
    T *m_bufferCurrentPlace,*m_bufferNextPlace;
    unsigned int m_size,m_storageSize;
};
template<class T,int Initial,int Growth> class HksDynamicDestructVector : public HksDynamicVector<T,Initial,Growth> {public:HksDynamicDestructVector(lua_State* state):HksDynamicVector<T,Initial,Growth>(state){}};
class CodeGenerator : public CompilerParseAcceptor,public BinOperatorEnum,public UnOperatorEnum {
public:
    struct ConstructorState {uint64_t stateStorage[34];};
    struct NamePart {InternString* m_name;int m_type;};
    struct FunctionGenerationState {uint64_t stateStorage[962];};
    CodeGenerator(lua_State*,CompilerStateInterface*,const HksCompilerSettings&);
    virtual ~CodeGenerator();
    lua_State* m_state;
    CodeGenerator* m_next;
    CompilerStateInterface* m_stateInterface;
    HksCompilerSettings m_settings;
    HksDynamicDestructVector<ConstructorState,4,2> m_tableConstructors;
    HksDynamicVector<NamePart,4,2> m_functionNameStack;
    HksDynamicDestructVector<FunctionGenerationState,4,4> m_fungenStack;
    int m_assignmentSkipStore;
    unsigned int m_assignmentNumExpressions;
    Method* m_parseResult;
    StructProto m_structProto;
    StructSlot m_dummySlots[223];
    const StructProto* m_mkStructProto;
};
// src: PC_PDB_2019 0x141a221f0
CodeGenerator::CodeGenerator(lua_State* s,CompilerStateInterface* stateInterface,const HksCompilerSettings& settings):m_state(s),m_stateInterface(stateInterface),m_settings(settings),m_tableConstructors(m_state),m_functionNameStack(m_state),m_fungenStack(m_state),m_parseResult(0),m_mkStructProto(0) {
    m_next=s->m_global->m_codeGenerator;
    s->m_global->m_codeGenerator=this;
}
}}
}   // namespace ns_hkbInternal_hks_CodeGenerator_ctor

// @f4 0x141a223c0
namespace ns_hkbInternal_hks_CodeGenerator_dtor {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
    void* m18; // +0x18
    uint8_t pad20[0x30];
    unsigned char m50; // +0x50
    uint8_t pad51[0x487];
    Object6* m4d8; // +0x4d8
    uint8_t pad4e0[0x58];
    Object4* m538; // +0x538
    uint8_t pad540[0x20];
    unsigned char m560; // +0x560
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x150];
    void* m150; // +0x150
};

struct Object4
{
    uint8_t pad0[0x48];
    void* m48; // +0x48
};

struct Object5
{
    uint8_t pad0[0x48];
    void* m48; // +0x48
};

struct Object6
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

extern unsigned char hkbInternal_hks_CompilerParseAcceptor_vftable[];
extern unsigned char hkbInternal_hks_CodeGenerator_vftable[];
void hkbInternal_hks_MemoryManager_release(void*, void*, int, int);
void hkbInternal_hks_HksDynamicDestructVector_dtor_hkbScriptInternal_4(void*);
void hkbInternal_hks_HksDynamicDestructVector_dtor_hkbScriptInternal_8(void*, void*);

void* hkbInternal_hks_CodeGenerator_dtor(Object* apArg1)
{
    apArg1->m0 = hkbInternal_hks_CodeGenerator_vftable;
    void* value = apArg1->m10->m10;
    apArg1->m10->m10->m150 = apArg1->m18;
    hkbInternal_hks_HksDynamicDestructVector_dtor_hkbScriptInternal_8(&apArg1->m560, value);
    if (apArg1->m538->m48 != 0)
    {
        void* value3 = apArg1->m538->m48;
        Object5* cur = (Object5*)value3;
        void* value5;
        do
        {
            value5 = cur->m48;
            hkbInternal_hks_MemoryManager_release(apArg1->m4d8->m10, cur, 0x21 + 0x37, 0x21);
            cur = (Object5*)value5;
        } while (cur != 0);
    }
    hkbInternal_hks_HksDynamicDestructVector_dtor_hkbScriptInternal_4(&apArg1->m50);
    apArg1->m0 = hkbInternal_hks_CompilerParseAcceptor_vftable;
    return hkbInternal_hks_CompilerParseAcceptor_vftable;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_dtor

// @f4 0x141a22460
namespace ns_hkbInternal_hks_CodeGenerator_markMethods {
typedef void (*Callback)(__int64, __int64);
void hkbInternal_hks_CodeGenerator_markMethods(__int64 obj, __int64 value)
{
    __int64 value2;
    __int64 ptr;
    __int64 cursor;
    __int64 value3;
    __int64 ptr2;
    __int64 ptr3;
    __int64 cursor2;
    value2 = *(__int64*)((char*)obj + 0x7df0);
    if (value2 != 0) {
        ((Callback)value)(*(__int64*)((char*)obj + 0x10), value2);
        return;
    }
    if (*(__int64*)((char*)obj + 0x7dd0) != 0) {
        ptr = *(__int64*)((char*)obj + 0x7dc0);
        cursor = *(__int64*)((char*)ptr + 0x7840);
        if (cursor != 0) {
            again:
            value3 = *(__int64*)((char*)cursor + 8);
            if (value3 != 0) {
                ((Callback)value)(*(__int64*)((char*)obj + 0x10), value3);
            }
            ptr2 = *(__int64*)((char*)cursor + 8);
            if (ptr2 != 0) {
                if (*(__int64*)((char*)ptr2 + 0x40) != 0) goto done2;
            }
            if (*(__int64*)((char*)cursor + 0xcc0) != 0) {
                ptr3 = *(__int64*)((char*)cursor + 0xcb0);
                cursor2 = *(__int64*)((char*)ptr3 + 0x40);
                if (cursor2 != 0) {
                    again2:
                    ((Callback)value)(*(__int64*)((char*)obj + 0x10), *(__int64*)cursor2);
                    if (cursor2 == *(__int64*)((char*)ptr3 + 0x40) + 56) {
                        ptr3 = *(__int64*)((char*)ptr3 + 0x48);
                        if (ptr3 != 0) {
                            cursor2 = *(__int64*)((char*)ptr3 + 0x40);
                            goto done;
                        }
                        cursor2 = 0;
                        ptr3 = 0;
                        goto done;
                    }
                    cursor2 += 8;
                    done:
                    if (cursor2 != *(__int64*)((char*)cursor + 0xcc8)) {
                        if (cursor2 != 0) goto again2;
                    }
                }
            }
            done2:
            if (cursor == *(__int64*)((char*)ptr + 0x7840) + 23088) {
                ptr = *(__int64*)((char*)ptr + 0x7848);
                if (ptr != 0) {
                    cursor = *(__int64*)((char*)ptr + 0x7840);
                    goto done3;
                }
                cursor = 0;
                ptr = 0;
                goto done3;
            }
            cursor += 7696;
            done3:
            if (cursor != *(__int64*)((char*)obj + 0x7dd8)) {
                if (cursor != 0) goto again;
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_markMethods

// @f4 0x141a225b0
namespace ns_hkbInternal_hks_CodeGenerator_onParseStart {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
    uint8_t pad18[0x24];
    int m3c; // +0x3c
    uint8_t pad40[0x520];
    unsigned char m560; // +0x560
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x1a8];
    unsigned char m1a8; // +0x1a8
};

struct Object4
{
    uint8_t pad0[0xf58];
    unsigned char mf58; // +0xf58
};

void* hkbInternal_hks_StringTable_internPinned(void*, void*, const char*, int);
void hkbInternal_hks_CodeGenerator_FunctionGenerationState_ctor(void*, void*, Object*, void*);
void hkbInternal_hks_CodeGenerator_FunctionGenerationState_pushConstantsHash(Object4*);
Object4* hkbInternal_hks_CodeGenerator_getTopFun(Object*);
void hkbInternal_hks_CodeGenerator_appendCodeABC(Object*, int, int, int, int);
void* hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal_9(void*);

void hkbInternal_hks_CodeGenerator_onParseStart(Object* apArg1)
{
    void* result = hkbInternal_hks_StringTable_internPinned(&apArg1->m10->m10->m1a8, apArg1->m10, "(main chunk)", 0xc);
    void* result2 = hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal_9(&apArg1->m560);
    if (result2 != 0)
    {
        hkbInternal_hks_CodeGenerator_FunctionGenerationState_ctor(result2, apArg1->m10, apArg1, result);
    }
    Object4* result4 = (Object4*)hkbInternal_hks_CodeGenerator_getTopFun(apArg1);
    result4->mf58 = 2;
    Object4* result5 = (Object4*)hkbInternal_hks_CodeGenerator_getTopFun(apArg1);
    hkbInternal_hks_CodeGenerator_FunctionGenerationState_pushConstantsHash(result5);
    if (apArg1->m3c != 0)
    {
        hkbInternal_hks_CodeGenerator_appendCodeABC(apArg1, 1 + 8, 0, 1, 0);
    }
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onParseStart

// @f4 0x141a22660
namespace ns_hkbInternal_hks_CodeGenerator_onParseEnd {
namespace hkbInternal {
namespace hks {

struct Method;

template <class T, unsigned int BlockSize, unsigned int RetainedBlocks>
class HksDynamicVector {
public:
    void decrement();

    void popBack()
    {
        const size_t topOffset = 0x7870;
        T* finished = *reinterpret_cast<T**>(reinterpret_cast<unsigned char*>(this) + topOffset);
        decrement();
        finished->~T();
    }
};

class CodeGenerator {
public:
    virtual void onParseEnd();

protected:
    class FunctionGenerationState {
    public:
        ~FunctionGenerationState();
        void popConstantsHash();
    };

    FunctionGenerationState& getTopFun() const;
    void closeFunction();
};

// src: PC_PDB_2019 0x141a22660
void CodeGenerator::onParseEnd()
{
    const size_t methodOffset = 0x8;
    const size_t functionsOffset = 0x560;
    const size_t resultOffset = 0x7df0;
    typedef HksDynamicVector<FunctionGenerationState, 4, 4> FunctionStack;

    closeFunction();
    unsigned char* generator = reinterpret_cast<unsigned char*>(this);
    const unsigned char* state = reinterpret_cast<const unsigned char*>(&getTopFun());
    *reinterpret_cast<Method**>(generator + resultOffset) = *reinterpret_cast<Method* const*>(state + methodOffset);
    getTopFun().popConstantsHash();

    reinterpret_cast<FunctionStack*>(generator + functionsOffset)->popBack();
}

}
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onParseEnd

// @f4 0x141a226c0
namespace ns_hkbInternal_hks_CodeGenerator_onEnterBlock {
void hkbInternal_hks_CodeGenerator_enterBlock();

void hkbInternal_hks_CodeGenerator_onEnterBlock(void)
{
    hkbInternal_hks_CodeGenerator_enterBlock();
    return;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onEnterBlock

// @f4 0x141a226d0
namespace ns_hkbInternal_hks_CodeGenerator_onLeaveBlock {
void hkbInternal_hks_CodeGenerator_leaveBlock();

void hkbInternal_hks_CodeGenerator_onLeaveBlock(void)
{
    hkbInternal_hks_CodeGenerator_leaveBlock();
    return;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onLeaveBlock

// @f4 0x141a226e0
namespace ns_hkbInternal_hks_CodeGenerator_onIfBranch {
struct Obj
{
    void hkbInternal_hks_CodeGenerator_onIfBranch();
};

void Obj::hkbInternal_hks_CodeGenerator_onIfBranch()
{
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onIfBranch

// @f4 0x141a226f0
namespace ns_hkbInternal_hks_CodeGenerator_onIfThenStart {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x1798];
    Object2* m1798; // +0x1798
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x8];
    int m14; // +0x14
};

Object* hkbInternal_hks_CodeGenerator_getTopFun(void*);

void hkbInternal_hks_CodeGenerator_onIfThenStart(void* apArg1)
{
    Object2* value = hkbInternal_hks_CodeGenerator_getTopFun(apArg1)->m1798;
    hkbInternal_hks_CodeGenerator_getTopFun(apArg1)->m1798->m8 = value->m14;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onIfThenStart

// @f4 0x141a22730
namespace ns_hkbInternal_hks_CodeGenerator_onIfThenEnd {
struct Obj
{
    void hkbInternal_hks_CodeGenerator_onIfThenEnd();
};

void Obj::hkbInternal_hks_CodeGenerator_onIfThenEnd()
{
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onIfThenEnd

// @f4 0x141a22740
namespace ns_hkbInternal_hks_CodeGenerator_onIfStart {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x1708];
    unsigned char m1708; // +0x1708
    uint8_t pad1709[0x8f];
    Object3* m1798; // +0x1798
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x10];
    unsigned int m14; // +0x14
};

struct Object3
{
    uint8_t pad0[0x4];
    unsigned int m4; // +0x4
};

Object* hkbInternal_hks_CodeGenerator_getTopFun(void*);
Object2* hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal_10(void*);

Object* hkbInternal_hks_CodeGenerator_onIfStart(void* apArg1)
{
    Object* result = hkbInternal_hks_CodeGenerator_getTopFun(apArg1);
    Object2* result2 = hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal_10(&result->m1708);
    if (result2 != 0)
    {
        result2->m0 = 3;
        result2->m14 = 0xffffffff;
    }
    Object* result3 = hkbInternal_hks_CodeGenerator_getTopFun(apArg1);
    result3->m1798->m4 = 0xffffffff;
    return result3;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onIfStart

// @f4 0x141a22790
namespace ns_hkbInternal_hks_CodeGenerator_onElseifStart {
struct Target;

struct Inner
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct Outer
{
    uint8_t unk00[0x1798];
    Inner* inner;
};
Target* hkbInternal_hks_CodeGenerator_getTopFun(Target*);
uint32_t hkbInternal_hks_CodeGenerator_appendCodeJump(void* self);
void hkbInternal_hks_CodeGenerator_concatJumpLists(void* self, uint32_t* ptr, uint32_t value);
void hkbInternal_hks_CodeGenerator_patchJumpsToHere(void* self, uint32_t value);

void hkbInternal_hks_CodeGenerator_onElseifStart(void* self)
{
    Outer* outer = (Outer*)hkbInternal_hks_CodeGenerator_getTopFun((Target*)self);
    Inner* inner = outer->inner;
    uint32_t value = hkbInternal_hks_CodeGenerator_appendCodeJump(self);
    hkbInternal_hks_CodeGenerator_concatJumpLists(self, &inner->unk04, value);

    Outer* outer2 = (Outer*)hkbInternal_hks_CodeGenerator_getTopFun((Target*)self);
    hkbInternal_hks_CodeGenerator_patchJumpsToHere(self, outer2->inner->unk08);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onElseifStart

// @f4 0x141a227f0
namespace ns_hkbInternal_hks_CodeGenerator_onElseStart {
struct Target;

struct Inner
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct Outer
{
    uint8_t unk00[0x1798];
    Inner* inner;
};
Target* hkbInternal_hks_CodeGenerator_getTopFun(Target*);
uint32_t hkbInternal_hks_CodeGenerator_appendCodeJump(void* self);
void hkbInternal_hks_CodeGenerator_concatJumpLists(void* self, uint32_t* ptr, uint32_t value);
void hkbInternal_hks_CodeGenerator_patchJumpsToHere(void* self, uint32_t value);

void hkbInternal_hks_CodeGenerator_onElseStart(void* self)
{
    Outer* outer = (Outer*)hkbInternal_hks_CodeGenerator_getTopFun((Target*)self);
    Inner* inner = outer->inner;
    uint32_t value = hkbInternal_hks_CodeGenerator_appendCodeJump(self);
    hkbInternal_hks_CodeGenerator_concatJumpLists(self, &inner->unk04, value);

    Outer* outer2 = (Outer*)hkbInternal_hks_CodeGenerator_getTopFun((Target*)self);
    hkbInternal_hks_CodeGenerator_patchJumpsToHere(self, outer2->inner->unk08);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onElseStart

// @f4 0x141a22850
namespace ns_hkbInternal_hks_CodeGenerator_onElseEnd {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x1708];
    unsigned char m1708; // +0x1708
    uint8_t pad1709[0x8f];
    Object2* m1798; // +0x1798
};

struct Object2
{
    uint8_t pad0[0x4];
    int m4; // +0x4
};

Object* hkbInternal_hks_CodeGenerator_getTopFun(void*);
void hkbInternal_hks_CodeGenerator_patchJumpsToHere(void*, int);
void hkbInternal_hks_HksDynamicVector_decrement_hkbScriptInternal_7(void*);

void hkbInternal_hks_CodeGenerator_onElseEnd(void* apArg1)
{
    hkbInternal_hks_CodeGenerator_patchJumpsToHere(apArg1, hkbInternal_hks_CodeGenerator_getTopFun(apArg1)->m1798->m4);
    hkbInternal_hks_HksDynamicVector_decrement_hkbScriptInternal_7(&hkbInternal_hks_CodeGenerator_getTopFun(apArg1)->m1708);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onElseEnd

// @f4 0x141a22890
namespace ns_hkbInternal_hks_CodeGenerator_onIfEnd {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x1708];
    unsigned char m1708; // +0x1708
    uint8_t pad1709[0x8f];
    Object2* m1798; // +0x1798
};

struct Object2
{
    uint8_t pad0[0x4];
    int m4; // +0x4
    int m8; // +0x8
};

Object* hkbInternal_hks_CodeGenerator_getTopFun(void*);
void* hkbInternal_hks_CodeGenerator_concatJumpLists(void*, void*, int);
void* hkbInternal_hks_CodeGenerator_patchJumpsToHere(void*, int);
void hkbInternal_hks_HksDynamicVector_decrement_hkbScriptInternal_7(void*);

void hkbInternal_hks_CodeGenerator_onIfEnd(void* apArg1)
{
    Object* result = (Object*)hkbInternal_hks_CodeGenerator_getTopFun(apArg1);
    Object2* value2 = result->m1798;
    Object* result2 = (Object*)hkbInternal_hks_CodeGenerator_getTopFun(apArg1);
    hkbInternal_hks_CodeGenerator_concatJumpLists(apArg1, &result2->m1798->m4, value2->m8);
    Object* result4 = (Object*)hkbInternal_hks_CodeGenerator_getTopFun(apArg1);
    hkbInternal_hks_CodeGenerator_patchJumpsToHere(apArg1, result4->m1798->m4);
    Object* result6 = (Object*)hkbInternal_hks_CodeGenerator_getTopFun(apArg1);
    hkbInternal_hks_HksDynamicVector_decrement_hkbScriptInternal_7(&result6->m1708);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onIfEnd

// @f4 0x141a22910
namespace ns_hkbInternal_hks_CodeGenerator_onWhileStart {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x1708];
    unsigned char m1708; // +0x1708
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x10];
    unsigned int m14; // +0x14
};

Object* hkbInternal_hks_CodeGenerator_getTopFun();
Object2* hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal_10(void*);

Object2* hkbInternal_hks_CodeGenerator_onWhileStart()
{
    Object* result = hkbInternal_hks_CodeGenerator_getTopFun();
    Object2* result2 = hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal_10(&result->m1708);
    if (result2 != 0)
    {
        result2->m0 = 1;
        result2->m14 = 0xffffffff;
    }
    return result2;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onWhileStart

// @f4 0x141a22950
namespace ns_hkbInternal_hks_CodeGenerator_onWhileEnd {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x1708];
    unsigned char m1708; // +0x1708
    uint8_t pad1709[0x8f];
    Object2* m1798; // +0x1798
};

struct Object2
{
    uint8_t pad0[0x14];
    int m14; // +0x14
};

Object* hkbInternal_hks_CodeGenerator_getTopFun(void*);
void hkbInternal_hks_CodeGenerator_leaveBlock(void*);
void hkbInternal_hks_CodeGenerator_patchJumpsToHere(void*, int);
void hkbInternal_hks_HksDynamicVector_decrement_hkbScriptInternal_7(void*);

void hkbInternal_hks_CodeGenerator_onWhileEnd(void* apArg1)
{
    hkbInternal_hks_CodeGenerator_leaveBlock(apArg1);
    hkbInternal_hks_CodeGenerator_patchJumpsToHere(apArg1, hkbInternal_hks_CodeGenerator_getTopFun(apArg1)->m1798->m14);
    hkbInternal_hks_HksDynamicVector_decrement_hkbScriptInternal_7(&hkbInternal_hks_CodeGenerator_getTopFun(apArg1)->m1708);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onWhileEnd

// @f4 0x141a229a0
namespace ns_hkbInternal_hks_CodeGenerator_onWhileConditionStart {
struct Target;

struct Stats {
    int32_t unk00;
    int32_t value4;
    int32_t value8;
};

struct GlobalState {
    uint8_t unk00[0x1798];
    Stats* stats;
};

struct VirtualObject {
    virtual int32_t unk00();
    virtual int32_t unk08();
    virtual int32_t unk10();
    virtual int32_t unk18();
};

struct Self {
    uint8_t unk00[0x20];
    VirtualObject* subObject;
};
Target* hkbInternal_hks_CodeGenerator_getTopFun(Target*);
int32_t hkbInternal_hks_CodeGenerator_emitCurrentLabel(Self* self);

void hkbInternal_hks_CodeGenerator_onWhileConditionStart(Self* self)
{
    Stats* stats = reinterpret_cast<GlobalState*>(hkbInternal_hks_CodeGenerator_getTopFun(reinterpret_cast<Target*>(self)))->stats;
    stats->value8 = hkbInternal_hks_CodeGenerator_emitCurrentLabel(self);
    stats = reinterpret_cast<GlobalState*>(hkbInternal_hks_CodeGenerator_getTopFun(reinterpret_cast<Target*>(self)))->stats;
    stats->value4 = self->subObject->unk18();
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onWhileConditionStart

// @f4 0x141a22a00
namespace ns_hkbInternal_hks_CodeGenerator_onWhileConditionEnd {
void hkbInternal_hks_CodeGenerator_enterBlock(void*, int);

void hkbInternal_hks_CodeGenerator_onWhileConditionEnd(void* apArg1)
{
    hkbInternal_hks_CodeGenerator_enterBlock(apArg1, 1);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onWhileConditionEnd

// @f4 0x141a22a10
namespace ns_hkbInternal_hks_CodeGenerator_onWhileBodyStart {
struct Obj
{
    void hkbInternal_hks_CodeGenerator_onWhileBodyStart();
};

void Obj::hkbInternal_hks_CodeGenerator_onWhileBodyStart()
{
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onWhileBodyStart

// @f4 0x141a22a20
namespace ns_hkbInternal_hks_CodeGenerator_onWhileBodyEnd {
struct Object;
struct Target;

struct Inner {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct Outer {
    uint8_t unk00[0x1798];
    Inner* inner;
};
Target* hkbInternal_hks_CodeGenerator_getTopFun(Target*);
uint32_t hkbInternal_hks_CodeGenerator_appendCodeJump(void*);
void hkbInternal_hks_CodeGenerator_patchJumpList(Object*, int, int);
void hkbInternal_hks_CodeGenerator_setLastInstructionLine(void* self, uint32_t value);

void hkbInternal_hks_CodeGenerator_onWhileBodyEnd(void* self)
{
    Outer* outer = reinterpret_cast<Outer*>(hkbInternal_hks_CodeGenerator_getTopFun(reinterpret_cast<Target*>(self)));
    Inner* inner = outer->inner;

    int value = hkbInternal_hks_CodeGenerator_appendCodeJump(self);
    hkbInternal_hks_CodeGenerator_patchJumpList(reinterpret_cast<Object*>(self), value, inner->unk08);

    Outer* outer2 = reinterpret_cast<Outer*>(hkbInternal_hks_CodeGenerator_getTopFun(reinterpret_cast<Target*>(self)));
    hkbInternal_hks_CodeGenerator_setLastInstructionLine(self, outer2->inner->unk04);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onWhileBodyEnd

// @f4 0x141a22a80
namespace ns_hkbInternal_hks_CodeGenerator_onForStart {
void hkbInternal_hks_CodeGenerator_enterBlock(void*, int);

void hkbInternal_hks_CodeGenerator_onForStart(void* apArg1)
{
    hkbInternal_hks_CodeGenerator_enterBlock(apArg1, 1);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onForStart

// @f4 0x141a22a90
namespace ns_hkbInternal_hks_CodeGenerator_onForEnd {
void hkbInternal_hks_CodeGenerator_leaveBlock();

void hkbInternal_hks_CodeGenerator_onForEnd(void)
{
    hkbInternal_hks_CodeGenerator_leaveBlock();
    return;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onForEnd

// @f4 0x141a22aa0
namespace ns_hkbInternal_hks_CodeGenerator_onForBody {
void hkbInternal_hks_CodeGenerator_updateBlockVars(void*, int);

void hkbInternal_hks_CodeGenerator_onForBody(void* apArg1)
{
    hkbInternal_hks_CodeGenerator_updateBlockVars(apArg1, 3);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onForBody

// @f4 0x141a22ab0
namespace ns_hkbInternal_hks_CodeGenerator_onForBodyStart {
namespace hkbInternal {
namespace hks {

struct StructProto;
struct lua_State;

enum HksObjectType {
    HKS_OBJECT_TYPE_NONE
};

enum Opcode {
    HKS_OPCODE_FORPREP = 62
};

struct TypeInfo {
    HksObjectType m_type;
    const StructProto* m_proto;
    int m_isStaticType;
};

template <typename T, unsigned int N>
struct DynamicVectorNode {
    unsigned __int64 m_bufferStorage[N * sizeof(T) / 8];
    T* m_buffer;
    DynamicVectorNode* m_nextNode;
    DynamicVectorNode* m_prevNode;
};

template <typename T, unsigned int N>
struct DynamicVector {
    lua_State* const m_state;
    DynamicVectorNode<T, N> m_stackNode;
    DynamicVectorNode<T, N>* m_firstNode;
    DynamicVectorNode<T, N>* m_currentNode;
    T* m_bufferCurrentPlace;
    T* m_bufferNextPlace;
    unsigned int m_size;
    unsigned int m_storageSize;

    const T& operator[](unsigned int index) const {
        unsigned int nodeIndex = index >> 4;
        unsigned int elementIndex = index & 0xF;
        if (m_size >> 4 == nodeIndex)
            return m_currentNode->m_buffer[elementIndex];
        DynamicVectorNode<T, N>* node = m_firstNode;
        for (unsigned int i = 0; i < nodeIndex; ++i)
            node = node->m_nextNode;
        return node->m_buffer[elementIndex];
    }
};

struct ForData {
    unsigned int m_firstLine;
    unsigned int m_prepInstructionPC;
    unsigned __int16 m_firstRegister;
    unsigned __int16 m_numVars;
    int m_isNumeric;
};

struct LoopState {
    int m_kind;
    ForData m_fordata;
    int m_conditionalFalseJump;
};

class CodeGenerator;

struct FunctionGenerationState {
    unsigned __int8 m_reserved000[0xE88];
    unsigned int m_numActiveLocals;
    unsigned __int8 m_reservedE8C[0xF70 - 0xE8C];
    DynamicVector<TypeInfo, 16> m_localVarsTyping;
    unsigned __int8 m_reserved1138[0x1708 - 0x1138];
    DynamicVector<LoopState, 4> m_loopStack;
    unsigned int m_localsLHSCount;
    CodeGenerator* m_owner;
};

class CodeGenerator {
public:
    virtual void onForBodyStart();
};

}  // namespace hks
}  // namespace hkbInternal

extern "C" {
hkbInternal::hks::FunctionGenerationState* hkbInternal_hks_CodeGenerator_getTopFun(hkbInternal::hks::CodeGenerator* self);
void hkbInternal_hks_CodeGenerator_enterBlock(hkbInternal::hks::CodeGenerator* self, int isFunc);
unsigned int hkbInternal_hks_CodeGenerator_appendCodeAsBx(hkbInternal::hks::CodeGenerator* self, int op, unsigned int firstRegister, int sBx);
void hkbInternal_hks_CodeGenerator_emitTypeCheck(hkbInternal::hks::CodeGenerator* self, const hkbInternal::hks::TypeInfo* info, unsigned int reg);
void hkbInternal_hks_CodeGenerator_updateBlockVars(hkbInternal::hks::CodeGenerator* self, unsigned __int16 numVars);
void hkbInternal_hks_CodeGenerator_growStack(hkbInternal::hks::CodeGenerator* self, unsigned __int16 numVars);
unsigned int hkbInternal_hks_CodeGenerator_appendCodeJump(hkbInternal::hks::CodeGenerator* self);
}

namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 0x141a22ab0
void CodeGenerator::onForBodyStart() {
    LoopState* forData = hkbInternal_hks_CodeGenerator_getTopFun(this)->m_loopStack.m_bufferCurrentPlace;
    if (forData->m_fordata.m_isNumeric != 0)
        forData->m_fordata.m_prepInstructionPC = hkbInternal_hks_CodeGenerator_appendCodeAsBx(this, HKS_OPCODE_FORPREP, forData->m_fordata.m_firstRegister, -1);
    else
        forData->m_fordata.m_prepInstructionPC = hkbInternal_hks_CodeGenerator_appendCodeJump(this);
    hkbInternal_hks_CodeGenerator_enterBlock(this, 0);
    hkbInternal_hks_CodeGenerator_updateBlockVars(this, forData->m_fordata.m_numVars);
    hkbInternal_hks_CodeGenerator_growStack(this, forData->m_fordata.m_numVars);

    FunctionGenerationState* topFun = hkbInternal_hks_CodeGenerator_getTopFun(this);
    FunctionGenerationState* func = hkbInternal_hks_CodeGenerator_getTopFun(this);
    unsigned __int64 count = 0;
    int localIndex = func->m_numActiveLocals - 1;

    for (; count < forData->m_fordata.m_numVars; ++count) {
        hkbInternal_hks_CodeGenerator_emitTypeCheck(this, &topFun->m_localVarsTyping[localIndex], localIndex);
        --localIndex;
    }
}

}  // namespace hks
}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_CodeGenerator_onForBodyStart

// @f4 0x141a22bf0
namespace ns_hkbInternal_hks_CodeGenerator_onForBodyEnd {
namespace hkbInternal
{
enum HksObjectType
{
    HKS_OBJECT_ANY = -1
};

namespace hks
{
class StructProto;

enum Opcode { OP_FOR_LOOP_GENERIC = 0x0e, OP_FOR_LOOP_NUMERIC = 0x3f };

class CodeGenerator
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void onForBodyEnd();

protected:
    class FunctionState
    {
    public:
        char pad00[4];
        unsigned int m_line;            // 0x04
        int m_jumpList;                 // 0x08
        uint16_t m_baseRegister;        // 0x0c
        uint16_t m_numVars;             // 0x0e
        int m_isNumeric;                // 0x10
    };

    class FunctionGenerationState
    {
    public:
        char pad00[0x1798];
        FunctionState* m_fs;            // 0x1798
    };

    FunctionGenerationState& getTopFun() const;
    void leaveBlock();
    unsigned int appendCodeABC(Opcode op, int a, int b, int c);
    unsigned int appendCodeAsBx(Opcode op, int a, int sbx);
    unsigned int appendCodeJump();
    void setLastInstructionLine(unsigned int line);
    void patchJumpList(int list, int target);
    void patchJumpsToHere(int list);
};

// src: PC_PDB_2019 0x141a22bf0
void CodeGenerator::onForBodyEnd()
{
    FunctionState* fs = getTopFun().m_fs;
    leaveBlock();
    patchJumpsToHere(fs->m_jumpList);
    unsigned int pc;
    if (fs->m_isNumeric)
        pc = appendCodeAsBx(OP_FOR_LOOP_NUMERIC, fs->m_baseRegister, -1);
    else
        pc = appendCodeABC(OP_FOR_LOOP_GENERIC, fs->m_baseRegister, 0, fs->m_numVars);
    setLastInstructionLine(fs->m_line);
    if (!fs->m_isNumeric)
        pc = appendCodeJump();
    patchJumpList(pc, fs->m_jumpList + 1);
}
}
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onForBodyEnd

// @f4 0x141a22ca0
namespace ns_hkbInternal_hks_CodeGenerator_onForNumericStart {
namespace hkbInternal
{
    // src: PC_PDB_2019 (hkbInternal::HksObjectType)
    enum HksObjectType
    {
        TANY = -2,
        TNONE = -1,
        TNIL = 0,
        TBOOLEAN = 1,
        TLIGHTUSERDATA = 2,
        TNUMBER = 3
    };

    namespace hks
    {
        class StructProto;

        // src: PC_PDB_2019 (hkbInternal::hks::HksDynamicVector<T, N, G>)
        template <class T, int N, int G>
        class HksDynamicVector
        {
        public:
            T& increment();
        };

        // src: PC_PDB_2019 (hkbInternal::hks::CompilerParseAcceptor)
        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
        };

        // src: PC_PDB_2019 (hkbInternal::hks::CodeGenerator, the parts used here)
        class CodeGenerator : public CompilerParseAcceptor
        {
        public:
            // One open loop of the function being generated.
            class LoopState
            {
            public:
                LoopState() : m_breakJumps(0), m_continueLabel(-1) {}

                int            m_breakJumps;     // 00
                unsigned int   m_firstLine;      // 04
                int            m_unk08;          // 08
                unsigned short m_firstRegister;  // 0c
                int            m_loopType;       // 10
                int            m_continueLabel;  // 14
            };

            class FunctionGenerationState
            {
            public:
                char                                 m_unk0000[0xc44];
                unsigned short                       m_numActiveVariables;  // c44
                char                                 m_unk0c46[0x1708 - 0xc46];
                HksDynamicVector<LoopState, 4, 2>    m_loops;               // 1708
            };

            virtual void onForNumericStart(unsigned int firstLine);

        protected:
            FunctionGenerationState& getTopFun() const;
            void createLocalVariable(const char* name, unsigned int index, HksObjectType type, const StructProto* structProto);
        };

        // src: PC_PDB_2019 0x141a22ca0
        void CodeGenerator::onForNumericStart(unsigned int firstLine)
        {
            LoopState* loop = new (&getTopFun().m_loops.increment()) LoopState;
            loop->m_firstRegister = getTopFun().m_numActiveVariables;
            loop->m_firstLine = firstLine;
            loop->m_loopType = 1;
            createLocalVariable("(for index)", 0, TNUMBER, 0);
            createLocalVariable("(for limit)", 1, TNUMBER, 0);
            createLocalVariable("(for step)", 2, TNUMBER, 0);
        }
    }
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onForNumericStart

// @f4 0x141a22d80
namespace ns_hkbInternal_hks_CodeGenerator_onForNumericEnd {
struct Object;

struct Object
{
    uint8_t pad0[0x1708];
    unsigned char m1708; // +0x1708
};

Object* hkbInternal_hks_CodeGenerator_getTopFun();
void hkbInternal_hks_HksDynamicVector_decrement_hkbScriptInternal_7(void*);

void hkbInternal_hks_CodeGenerator_onForNumericEnd()
{
    hkbInternal_hks_HksDynamicVector_decrement_hkbScriptInternal_7(&hkbInternal_hks_CodeGenerator_getTopFun()->m1708);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onForNumericEnd

// @f4 0x141a22da0
namespace ns_hkbInternal_hks_CodeGenerator_onForNumericIterator {
void hkbInternal_hks_CodeGenerator_createLocalVariable_hkbScriptInternal_2(void* owner, void* arg2, int arg3, int arg4, void* arg5);

void hkbInternal_hks_CodeGenerator_onForNumericIterator(void* owner, void* arg2)
{
    hkbInternal_hks_CodeGenerator_createLocalVariable_hkbScriptInternal_2(owner, arg2, 3, -1, 0);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onForNumericIterator

// @f4 0x141a22dd0
namespace ns_hkbInternal_hks_CodeGenerator_onForNumericInitValueStart {
struct Obj
{
    void hkbInternal_hks_CodeGenerator_onForNumericInitValueStart();
};

void Obj::hkbInternal_hks_CodeGenerator_onForNumericInitValueStart()
{
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onForNumericInitValueStart

// @f4 0x141a22de0
namespace ns_hkbInternal_hks_CodeGenerator_onForNumericInitValueEnd {
struct Obj
{
    void hkbInternal_hks_CodeGenerator_onForNumericInitValueEnd();
};

void Obj::hkbInternal_hks_CodeGenerator_onForNumericInitValueEnd()
{
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onForNumericInitValueEnd

// @f4 0x141a22df0
namespace ns_hkbInternal_hks_CodeGenerator_onForNumericLimitValueStart {
struct Obj
{
    void hkbInternal_hks_CodeGenerator_onForNumericLimitValueStart();
};

void Obj::hkbInternal_hks_CodeGenerator_onForNumericLimitValueStart()
{
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onForNumericLimitValueStart

// @f4 0x141a22e00
namespace ns_hkbInternal_hks_CodeGenerator_onForNumericLimitValueEnd {
struct Obj
{
    void hkbInternal_hks_CodeGenerator_onForNumericLimitValueEnd();
};

void Obj::hkbInternal_hks_CodeGenerator_onForNumericLimitValueEnd()
{
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onForNumericLimitValueEnd

// @f4 0x141a22e10
namespace ns_hkbInternal_hks_CodeGenerator_onForNumericStepValueStart {
struct Obj
{
    void hkbInternal_hks_CodeGenerator_onForNumericStepValueStart();
};

void Obj::hkbInternal_hks_CodeGenerator_onForNumericStepValueStart()
{
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onForNumericStepValueStart

// @f4 0x141a22e20
namespace ns_hkbInternal_hks_CodeGenerator_onForNumericStepValueEnd {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x1798];
    Object2* m1798; // +0x1798
};

struct Object2
{
    uint8_t pad0[0xe];
    unsigned short me; // +0xe
};

Object* hkbInternal_hks_CodeGenerator_getTopFun();

int hkbInternal_hks_CodeGenerator_onForNumericStepValueEnd()
{
    hkbInternal_hks_CodeGenerator_getTopFun()->m1798->me = 1;
    return 1;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onForNumericStepValueEnd

// @f4 0x141a22e50
namespace ns_hkbInternal_hks_CodeGenerator_onForNumericDefaultStep {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xc44];
    int mc44; // +0xc44
    uint8_t padc48[0xb50];
    Object2* m1798; // +0x1798
};

struct Object2
{
    uint8_t pad0[0xe];
    unsigned short me; // +0xe
};

Object* hkbInternal_hks_CodeGenerator_getTopFun(void*);
void hkbInternal_hks_CodeGenerator_appendCodeABx(void*, int, int, int);
int hkbInternal_hks_CodeGenerator_resolveConstant_float(void*, float);
void hkbInternal_hks_CodeGenerator_growStack(void*, int);

Object* hkbInternal_hks_CodeGenerator_onForNumericDefaultStep(void* apArg1)
{
    int result = hkbInternal_hks_CodeGenerator_resolveConstant_float(apArg1, 1.0f);
    Object* result2 = hkbInternal_hks_CodeGenerator_getTopFun(apArg1);
    hkbInternal_hks_CodeGenerator_appendCodeABx(apArg1, 0x19, result2->mc44, result);
    hkbInternal_hks_CodeGenerator_growStack(apArg1, 1);
    Object* result5 = hkbInternal_hks_CodeGenerator_getTopFun(apArg1);
    result5->m1798->me = 1;
    return result5;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onForNumericDefaultStep

// @f4 0x141a22ec0
namespace ns_hkbInternal_hks_CodeGenerator_onForListStart {
namespace hkbInternal {
namespace hks {

struct LoopState
{
    int m_kind;                      // +0x00
    char pad0[8];                    // +0x04
    unsigned short m_firstRegister;  // +0x0c
    char pad1[2];                    // +0x0e
    int m_isNumeric;                 // +0x10
    int m_conditionalFalseJump;      // +0x14
};

struct LoopStackVector {};

struct FunctionGenerationState
{
    char pad0[0xc44];
    unsigned short m_firstFreeReg;   // +0xc44
    char pad1[0x1708 - 0xc44 - 2];
    LoopStackVector m_loopStack;     // +0x1708
};

class CodeGenerator
{
public:
    virtual void onForListStart();
};

extern "C" {
FunctionGenerationState* hkbInternal_hks_CodeGenerator_getTopFun(void* self);
LoopState* hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal_10(LoopStackVector* stack);
}

// src: PC_PDB_2019 0x141a22ec0
void CodeGenerator::onForListStart()
{
    FunctionGenerationState* topFun = hkbInternal_hks_CodeGenerator_getTopFun(this);
    LoopState* v3 = hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal_10(&topFun->m_loopStack);
    LoopState* v4;
    if (v3 != nullptr)
    {
        v4 = v3;
        v3->m_kind = 0;
        v3->m_conditionalFalseJump = -1;
    }
    else
    {
        v4 = nullptr;
    }
    unsigned short firstReg = hkbInternal_hks_CodeGenerator_getTopFun(this)->m_firstFreeReg;
    v4->m_isNumeric = 0;
    v4->m_firstRegister = firstReg;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_CodeGenerator_onForListStart

// @f4 0x141a22f30
namespace ns_hkbInternal_hks_CodeGenerator_onForListEnd {
struct Object;

struct Object
{
    uint8_t pad0[0x1708];
    unsigned char m1708; // +0x1708
};

Object* hkbInternal_hks_CodeGenerator_getTopFun();
void hkbInternal_hks_HksDynamicVector_decrement_hkbScriptInternal_7(void*);

void hkbInternal_hks_CodeGenerator_onForListEnd()
{
    hkbInternal_hks_HksDynamicVector_decrement_hkbScriptInternal_7(&hkbInternal_hks_CodeGenerator_getTopFun()->m1708);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onForListEnd

// @f4 0x141a22f50
namespace ns_hkbInternal_hks_CodeGenerator_onForListIteratorsStart {
namespace hkbInternal
{
enum HksObjectType
{
    HKS_OBJECT_ANY = -1
};

namespace hks
{
class StructProto;

class CodeGenerator
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void onForListIteratorsStart();

protected:
    class FunctionState
    {
    public:
        char pad00[0xe];
        uint16_t m_numRegisters;    // 0x0e
    };

    class FunctionGenerationState
    {
    public:
        char pad00[0x1798];
        FunctionState* m_fs;        // 0x1798
    };

    FunctionGenerationState& getTopFun() const;
    void createLocalVariable(const char* name, unsigned int reg, HksObjectType type, const StructProto* proto);
};

// src: PC_PDB_2019 0x141a22f50
void CodeGenerator::onForListIteratorsStart()
{
    FunctionState* fs = getTopFun().m_fs;
    fs->m_numRegisters = 0;
    createLocalVariable("(for generator)", fs->m_numRegisters++, HKS_OBJECT_ANY, 0);
    createLocalVariable("(for state)", fs->m_numRegisters++, HKS_OBJECT_ANY, 0);
    createLocalVariable("(for control)", fs->m_numRegisters++, HKS_OBJECT_ANY, 0);
}
}
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onForListIteratorsStart

// @f4 0x141a23000
namespace ns_hkbInternal_hks_CodeGenerator_onForListIteratorsEnd {
struct Obj
{
    void hkbInternal_hks_CodeGenerator_onForListIteratorsEnd();
};

void Obj::hkbInternal_hks_CodeGenerator_onForListIteratorsEnd()
{
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onForListIteratorsEnd

// @f4 0x141a23010
namespace ns_hkbInternal_hks_CodeGenerator_onForListIterator {
struct Target;

struct CounterHolder
{
    uint8_t unk00[0xe];
    uint16_t counter;
};

struct Manager
{
    uint8_t unk00[0x1798];
    CounterHolder* holder;
};
Target* hkbInternal_hks_CodeGenerator_getTopFun(Target*);
void hkbInternal_hks_CodeGenerator_createLocalVariable_hkbScriptInternal_2(void*, void*, int, int, void*);

void hkbInternal_hks_CodeGenerator_onForListIterator(void* self, void* arg)
{
    Manager* manager = reinterpret_cast<Manager*>(hkbInternal_hks_CodeGenerator_getTopFun(reinterpret_cast<Target*>(self)));
    CounterHolder* holder = manager->holder;
    uint16_t count = holder->counter;
    holder->counter = (uint16_t)(count + 1);
    hkbInternal_hks_CodeGenerator_createLocalVariable_hkbScriptInternal_2(self, arg, count, -1, 0);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onForListIterator

// @f4 0x141a23070
namespace ns_hkbInternal_hks_CodeGenerator_onForListIterSourceStart {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    uint8_t pad18[0x8];
    Object3* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x1798];
    Object4* m1798; // +0x1798
    uint8_t pad17a0[0x20];
    unsigned char m17c0; // +0x17c0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual int vf3();
};

struct Object4
{
    uint8_t pad0[0x4];
    int m4; // +0x4
};

void* hkbInternal_hks_CodeGenerator_getExpStack(void*);
Object2* hkbInternal_hks_CodeGenerator_getTopFun(void*);
void hkbInternal_hks_CodeGenerator_FunctionGenerationState_ExpListEntry_ctor(void*, void*);
void hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal_7(void*);
void* hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal_8(void*);

void hkbInternal_hks_CodeGenerator_onForListIterSourceStart(Object* apArg1)
{
    Object2* result = hkbInternal_hks_CodeGenerator_getTopFun(apArg1);
    Object4* value2 = result->m1798;
    int result2 = apArg1->m20->vf3();
    value2->m4 = result2;
    void* result3 = hkbInternal_hks_CodeGenerator_getExpStack(apArg1);
    hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal_7(result3);
    Object2* result5 = hkbInternal_hks_CodeGenerator_getTopFun(apArg1);
    void* result6 = hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal_8(&result5->m17c0);
    if (result6 != 0)
    {
        hkbInternal_hks_CodeGenerator_FunctionGenerationState_ExpListEntry_ctor(result6, apArg1->m10);
    }
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onForListIterSourceStart

// @f4 0x141a230e0
namespace ns_hkbInternal_hks_CodeGenerator_onForListIterSourceEnd {
struct Object;
struct Target;

void hkbInternal_hks_CodeGenerator_fixExpressionForAssignment(void* self, int mode, int value);
void hkbInternal_hks_CodeGenerator_checkStackGrownBy(void* self, int mode);
Target* hkbInternal_hks_CodeGenerator_getTopFun(Target*);
Object* hkbInternal_hks_CodeGenerator_getExpStack(void*);
void hkbInternal_hks_HksDynamicVector_decrement_hkbScriptInternal_4(Object*);
void hkbInternal_hks_HksDynamicVector_decrement_hkbScriptInternal_5(void* self);
void hkbInternal_hks_CodeGenerator_FunctionGenerationState_ExpListEntry_dtor(void* self);

struct World
{
    uint8_t unk0000[0x1798];
    uint16_t* unk1798;
    uint8_t unk17A0[0x17C0 - 0x17A0];
    uint8_t unk17C0;
    uint8_t unk17C1[0x1D50 - 0x17C1];
    void* unk1D50;
};

void hkbInternal_hks_CodeGenerator_onForListIterSourceEnd(void* self, int value)
{
    hkbInternal_hks_CodeGenerator_fixExpressionForAssignment(self, 3, value);
    hkbInternal_hks_CodeGenerator_checkStackGrownBy(self, 3);

    World* world = (World*)hkbInternal_hks_CodeGenerator_getTopFun((Target*)self);
    uint16_t* field = world->unk1798;
    field[7] = (uint16_t)(field[7] + 0xFFFD);

    hkbInternal_hks_HksDynamicVector_decrement_hkbScriptInternal_4((Object*)(hkbInternal_hks_CodeGenerator_getExpStack(self)));

    World* world2 = (World*)hkbInternal_hks_CodeGenerator_getTopFun((Target*)self);
    void* target = world2->unk1D50;
    hkbInternal_hks_HksDynamicVector_decrement_hkbScriptInternal_5(&world2->unk17C0);
    hkbInternal_hks_CodeGenerator_FunctionGenerationState_ExpListEntry_dtor(target);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onForListIterSourceEnd

// @f4 0x141a23160
namespace ns_hkbInternal_hks_CodeGenerator_onRepeatStart {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x1708];
    unsigned char m1708; // +0x1708
    uint8_t pad1709[0x8f];
    Object3* m1798; // +0x1798
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x10];
    unsigned int m14; // +0x14
};

struct Object3
{
    uint8_t pad0[0x4];
    int m4; // +0x4
};

Object* hkbInternal_hks_CodeGenerator_getTopFun(void*);
void hkbInternal_hks_CodeGenerator_enterBlock(void*, int);
int hkbInternal_hks_CodeGenerator_emitCurrentLabel(void*);
Object2* hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal_10(void*);

void hkbInternal_hks_CodeGenerator_onRepeatStart(void* apArg1)
{
    Object* result = hkbInternal_hks_CodeGenerator_getTopFun(apArg1);
    Object2* result2 = hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal_10(&result->m1708);
    if (result2 != 0)
    {
        result2->m0 = 2;
        result2->m14 = 0xffffffff;
    }
    Object* result3 = hkbInternal_hks_CodeGenerator_getTopFun(apArg1);
    Object3* value4 = result3->m1798;
    int result4 = hkbInternal_hks_CodeGenerator_emitCurrentLabel(apArg1);
    value4->m4 = result4;
    hkbInternal_hks_CodeGenerator_enterBlock(apArg1, 1);
    hkbInternal_hks_CodeGenerator_enterBlock(apArg1, 0);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onRepeatStart

// @f4 0x141a231e0
namespace ns_hkbInternal_hks_CodeGenerator_onRepeatEnd {
// src: PC_PDB_2019 0x141a231e0

class CodeGeneratorVTable {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
};

extern void* hkbInternal_hks_CodeGenerator_getTopFun(void* self);
extern void* hkbInternal_hks_CodeGenerator_getTopBlock(void* self);
extern void hkbInternal_hks_CodeGenerator_leaveBlock(void* self);
extern void hkbInternal_hks_CodeGenerator_patchJumpList(void* self, int first, int second);
extern void hkbInternal_hks_CodeGenerator_patchJumpsToHere(void* self, int value);
extern unsigned int hkbInternal_hks_CodeGenerator_appendCodeJump(void* self);
extern void hkbInternal_hks_HksDynamicVector_decrement_hkbScriptInternal_7(void* self);

void hkbInternal_hks_CodeGenerator_onRepeatEnd(void* self) {
    char* block = static_cast<char*>(hkbInternal_hks_CodeGenerator_getTopBlock(self));
    if (*reinterpret_cast<int*>(block + 4) == 0) {
        hkbInternal_hks_CodeGenerator_leaveBlock(self);
        char* functionA = static_cast<char*>(hkbInternal_hks_CodeGenerator_getTopFun(self));
        char* loopA = *reinterpret_cast<char**>(functionA + 0x1798);
        char* functionB = static_cast<char*>(hkbInternal_hks_CodeGenerator_getTopFun(self));
        char* loopB = *reinterpret_cast<char**>(functionB + 0x1798);
        hkbInternal_hks_CodeGenerator_patchJumpList(self, *reinterpret_cast<int*>(loopB + 0x14),
            *reinterpret_cast<int*>(loopA + 4));
    } else {
        reinterpret_cast<CodeGeneratorVTable*>(self)->Slot72();
        char* functionC = static_cast<char*>(hkbInternal_hks_CodeGenerator_getTopFun(self));
        char* loopC = *reinterpret_cast<char**>(functionC + 0x1798);
        hkbInternal_hks_CodeGenerator_patchJumpsToHere(self, *reinterpret_cast<int*>(loopC + 0x14));
        hkbInternal_hks_CodeGenerator_leaveBlock(self);
        char* functionD = static_cast<char*>(hkbInternal_hks_CodeGenerator_getTopFun(self));
        char* loopD = *reinterpret_cast<char**>(functionD + 0x1798);
        int jump = static_cast<int>(hkbInternal_hks_CodeGenerator_appendCodeJump(self));
        hkbInternal_hks_CodeGenerator_patchJumpList(self, jump, *reinterpret_cast<int*>(loopD + 4));
    }
    hkbInternal_hks_CodeGenerator_leaveBlock(self);
    char* functionE = static_cast<char*>(hkbInternal_hks_CodeGenerator_getTopFun(self));
    hkbInternal_hks_HksDynamicVector_decrement_hkbScriptInternal_7(functionE + 0x1708);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onRepeatEnd

// @f4 0x141a232a0
namespace ns_hkbInternal_hks_CodeGenerator_onRepeatBodyStart {
struct Obj
{
    void hkbInternal_hks_CodeGenerator_onRepeatBodyStart();
};

void Obj::hkbInternal_hks_CodeGenerator_onRepeatBodyStart()
{
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onRepeatBodyStart

// @f4 0x141a232b0
namespace ns_hkbInternal_hks_CodeGenerator_onRepeatBodyEnd {
// src: PC_PDB_2019 0x141a232b0
class hkBaseObject { public: virtual void hkbInternal_hks_CodeGenerator_onRepeatBodyEnd(); };
void hkBaseObject::hkbInternal_hks_CodeGenerator_onRepeatBodyEnd() {}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onRepeatBodyEnd

// @f4 0x141a232c0
namespace ns_hkbInternal_hks_CodeGenerator_onRepeatConditionalStart {
struct Obj
{
    void hkbInternal_hks_CodeGenerator_onRepeatConditionalStart();
};

void Obj::hkbInternal_hks_CodeGenerator_onRepeatConditionalStart()
{
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onRepeatConditionalStart

// @f4 0x141a232d0
namespace ns_hkbInternal_hks_CodeGenerator_onRepeatConditionalEnd {
// src: PC_PDB_2019 0x141a232d0
namespace hkbInternal {
namespace hks {
class CodeGenerator {
public:
    virtual void onRepeatConditionalEnd();
};
}
}

void hkbInternal::hks::CodeGenerator::onRepeatConditionalEnd()
{
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onRepeatConditionalEnd

// @f4 0x141a232e0
namespace ns_hkbInternal_hks_CodeGenerator_onFunctionStart {
extern uint64_t hkbInternal_hks_CodeGenerator_getExpStack(void);
extern void hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal_7(uint64_t);

void hkbInternal_hks_CodeGenerator_onFunctionStart(void)
{
  uint64_t value1;

  value1 = hkbInternal_hks_CodeGenerator_getExpStack();
  hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal_7((uint64_t)(value1));
  return;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onFunctionStart

// @f4 0x141a23300
namespace ns_hkbInternal_hks_CodeGenerator_onFunctionEnd {
namespace hkbInternal { namespace hks {

class CodeGenerator;

template <class T, int N, int M>
class HksDynamicVector
{
public:
    void decrement();
    T& last() { return *m_bufferCurrentPlace; }

    char pad00[0x3b0];
    T* m_bufferCurrentPlace;        // 0x3b0
};

template <class T, int N, int M>
class HksDynamicDestructVector : public HksDynamicVector<T, N, M>
{
};

class CompilerParseAcceptor
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void onFunctionEnd(unsigned int lineNumber);
};

class CodeGenerator : public CompilerParseAcceptor
{
public:
    class ExpDescription
    {
    public:
        char data[0x40];
    };

    virtual void onFunctionEnd(unsigned int lineNumber);

protected:
    HksDynamicDestructVector<ExpDescription, 8, 2>& getExpStack() const;
    void storeVariable(ExpDescription& target, ExpDescription& value);
    void setLastInstructionLine(unsigned int lineNumber);
};

// src: PC_PDB_2019 0x141a23300
void CodeGenerator::onFunctionEnd(unsigned int lineNumber)
{
    HksDynamicDestructVector<ExpDescription, 8, 2>& stack = getExpStack();
    ExpDescription& value = stack.last();
    stack.decrement();
    storeVariable(getExpStack().last(), value);
    setLastInstructionLine(lineNumber);
    getExpStack().decrement();
}


} }
}   // namespace ns_hkbInternal_hks_CodeGenerator_onFunctionEnd

// @f4 0x141a23380
namespace ns_hkbInternal_hks_CodeGenerator_onFunctionFirstName {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x4d8];
    unsigned char m4d8; // +0x4d8
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
};

void* hkbInternal_hks_CodeGenerator_getTopExp(void*);
void hkbInternal_hks_CodeGenerator_resolveVariable(void*, void*, void*);
Object2* hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal_2(void*, void*);

void hkbInternal_hks_CodeGenerator_onFunctionFirstName(Object* apArg1, void* apArg2)
{
    Object2* result = hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal_2(&apArg1->m4d8, apArg2);
    if (result != 0)
    {
        result->m0 = apArg2;
        result->m8 = 0;
    }
    void* result2 = hkbInternal_hks_CodeGenerator_getTopExp(apArg1);
    hkbInternal_hks_CodeGenerator_resolveVariable(apArg1, apArg2, result2);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onFunctionFirstName

// @f4 0x141a233e0
namespace ns_hkbInternal_hks_CodeGenerator_onFunctionNameField {
extern uint64_t hkbInternal_hks_CodeGenerator_getTopExp(uint64_t);
extern void hkbInternal_hks_CodeGenerator_generateField(uint64_t, uint64_t, uint64_t);
extern uint64_t hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal_2(uint64_t);

void hkbInternal_hks_CodeGenerator_onFunctionNameField(int64_t argument1,uint64_t argument2)
{
  uint64_t *value1;
  uint64_t value2;

  value1 = (uint64_t *)hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal_2((uint64_t)(argument1 + 0x4d8));
  if (value1 != (uint64_t *)0x0) {
    *value1 = argument2;
    *(uint32_t *)(value1 + 1) = 1;
  }
  value2 = hkbInternal_hks_CodeGenerator_getTopExp((uint64_t)(argument1));
  hkbInternal_hks_CodeGenerator_generateField((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(value2));
  return;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onFunctionNameField

// @f4 0x141a23440
namespace ns_hkbInternal_hks_CodeGenerator_onFunctionNameParsed {
extern uint64_t hkbInternal_hks_CodeGenerator_getExpStack(void);
extern void hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal_7(uint64_t);

void hkbInternal_hks_CodeGenerator_onFunctionNameParsed(void)
{
  uint64_t value1;

  value1 = hkbInternal_hks_CodeGenerator_getExpStack();
  hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal_7((uint64_t)(value1));
  return;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onFunctionNameParsed

// @f4 0x141a23460
namespace ns_hkbInternal_hks_CodeGenerator_onFunctionNeedsSelf {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x4d8];
    unsigned char m4d8; // +0x4d8
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
};

void* hkbInternal_hks_CodeGenerator_getTopExp(void*);
void hkbInternal_hks_CodeGenerator_generateField(void*, void*, void*);
Object2* hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal_2(void*, void*);

void hkbInternal_hks_CodeGenerator_onFunctionNeedsSelf(Object* apArg1, void* apArg2)
{
    Object2* result = hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal_2(&apArg1->m4d8, apArg2);
    if (result != 0)
    {
        result->m0 = apArg2;
        result->m8 = 2;
    }
    void* result2 = hkbInternal_hks_CodeGenerator_getTopExp(apArg1);
    hkbInternal_hks_CodeGenerator_generateField(apArg1, apArg2, result2);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onFunctionNeedsSelf

// @f4 0x141a234c0
namespace ns_hkbInternal_hks_CodeGenerator_onFunctionArglistStart {
struct Object;

struct Object
{
    uint8_t pad0[0xf58];
    unsigned char mf58; // +0xf58
    uint8_t padf59[0x7];
    int mf60; // +0xf60
};

Object* hkbInternal_hks_CodeGenerator_getTopFun(void*);

void hkbInternal_hks_CodeGenerator_onFunctionArglistStart(void* apArg1)
{
    hkbInternal_hks_CodeGenerator_getTopFun(apArg1)->mf58 = 0;
    hkbInternal_hks_CodeGenerator_getTopFun(apArg1)->mf60 = 0;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onFunctionArglistStart

// @f4 0x141a23500
namespace ns_hkbInternal_hks_CodeGenerator_onFunctionArglistEnd {
struct Target;

struct State {
    uint8_t unk00[0xe88];
    uint32_t valueE88;
    uint8_t unkE8C[0xcc];
    uint8_t flagF58;
    uint8_t unkF59[0x7];
    uint32_t valueF60;
};
Target* hkbInternal_hks_CodeGenerator_getTopFun(Target*);
void hkbInternal_hks_CodeGenerator_updateBlockVars(void* self, uint32_t value);
void hkbInternal_hks_CodeGenerator_growStack(void* self, uint32_t value);

void hkbInternal_hks_CodeGenerator_onFunctionArglistEnd(void* self)
{
    hkbInternal_hks_CodeGenerator_updateBlockVars(self, reinterpret_cast<State*>(hkbInternal_hks_CodeGenerator_getTopFun(reinterpret_cast<Target*>(self)))->valueF60);

    uint32_t flag = reinterpret_cast<State*>(hkbInternal_hks_CodeGenerator_getTopFun(reinterpret_cast<Target*>(self)))->flagF58 & 1;
    uint32_t diff = reinterpret_cast<State*>(hkbInternal_hks_CodeGenerator_getTopFun(reinterpret_cast<Target*>(self)))->valueE88 - flag;
    reinterpret_cast<State*>(hkbInternal_hks_CodeGenerator_getTopFun(reinterpret_cast<Target*>(self)))->valueF60 = diff;

    hkbInternal_hks_CodeGenerator_growStack(self, reinterpret_cast<State*>(hkbInternal_hks_CodeGenerator_getTopFun(reinterpret_cast<Target*>(self)))->valueE88);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onFunctionArglistEnd

// @f4 0x141a23580
namespace ns_hkbInternal_hks_CodeGenerator_onFunctionParam {
struct Target;

struct Context;

struct State
{
    uint8_t unk00[0xf60];
    uint32_t counter;
};
Target* hkbInternal_hks_CodeGenerator_getTopFun(Target*);
void hkbInternal_hks_CodeGenerator_createLocalVariable_hkbScriptInternal_2(void*, void*, int, int, void*);

void hkbInternal_hks_CodeGenerator_onFunctionParam(Context* context, void* arg)
{
    State* state = reinterpret_cast<State*>(hkbInternal_hks_CodeGenerator_getTopFun(reinterpret_cast<Target*>(context)));
    uint32_t counter = state->counter;
    hkbInternal_hks_CodeGenerator_createLocalVariable_hkbScriptInternal_2(context, arg, counter, -1, 0);
    state = reinterpret_cast<State*>(hkbInternal_hks_CodeGenerator_getTopFun(reinterpret_cast<Target*>(context)));
    ++state->counter;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onFunctionParam

// @f4 0x141a235e0
namespace ns_hkbInternal_hks_CodeGenerator_onFunctionParamVararg {
struct Target;

struct StateBlock
{
    uint8_t unk00[0xf58];
    uint8_t unkF58;
    uint8_t unkF59[7];
    uint32_t unkF60;
};

struct Owner
{
    uint8_t unk00[0x10];
};

extern uint8_t string_1760;
Target* hkbInternal_hks_CodeGenerator_getTopFun(Target*);
void hkbInternal_hks_CodeGenerator_createLocalVariable_hkbScriptInternal(Owner* owner, uint8_t* data, uint32_t count, int index, uint64_t extra);

void hkbInternal_hks_CodeGenerator_onFunctionParamVararg(Owner* owner)
{
    StateBlock* state = reinterpret_cast<StateBlock*>(hkbInternal_hks_CodeGenerator_getTopFun(reinterpret_cast<Target*>(owner)));
    uint32_t count = state->unkF60;

    hkbInternal_hks_CodeGenerator_createLocalVariable_hkbScriptInternal(owner, &string_1760, count, -1, 0);

    state = reinterpret_cast<StateBlock*>(hkbInternal_hks_CodeGenerator_getTopFun(reinterpret_cast<Target*>(owner)));
    ++state->unkF60;

    state = reinterpret_cast<StateBlock*>(hkbInternal_hks_CodeGenerator_getTopFun(reinterpret_cast<Target*>(owner)));
    state->unkF58 = 7;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onFunctionParamVararg

// @f4 0x141a23640
namespace ns_hkbInternal_hks_CodeGenerator_onFunctionArglistEmpty {
struct Target;

struct State {
    uint8_t unk0000[0xe88];
    uint32_t unk0e88;
    uint8_t unk0e8c[0xf58 - 0xe8c];
    uint8_t unk0f58;
    uint8_t unk0f59[0xf60 - 0xf59];
    uint32_t unk0f60;
};
void hkbInternal_hks_CodeGenerator_updateBlockVars(void*, uint32_t);
Target* hkbInternal_hks_CodeGenerator_getTopFun(Target*);
void hkbInternal_hks_CodeGenerator_growStack(void* obj, uint32_t value);

void hkbInternal_hks_CodeGenerator_onFunctionArglistEmpty(void* obj)
{
    void* self = obj;
    hkbInternal_hks_CodeGenerator_updateBlockVars(self, 0);

    uint32_t flag = reinterpret_cast<State*>(hkbInternal_hks_CodeGenerator_getTopFun(reinterpret_cast<Target*>(self)))->unk0f58 & 1;
    uint32_t count = reinterpret_cast<State*>(hkbInternal_hks_CodeGenerator_getTopFun(reinterpret_cast<Target*>(self)))->unk0e88;
    uint32_t value = count - flag;
    reinterpret_cast<State*>(hkbInternal_hks_CodeGenerator_getTopFun(reinterpret_cast<Target*>(self)))->unk0f60 = value;
    uint32_t total = reinterpret_cast<State*>(hkbInternal_hks_CodeGenerator_getTopFun(reinterpret_cast<Target*>(self)))->unk0e88;
    hkbInternal_hks_CodeGenerator_growStack(self, total);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onFunctionArglistEmpty

// @f4 0x141a236c0
namespace ns_hkbInternal_hks_CodeGenerator_onFunctionBodyStart {
namespace hkbInternal {
namespace hks {

struct TypeInfo {
    uint8_t data[0x18];
};

struct TypeList {
    uint8_t pad00[0x180];
    TypeInfo* begin;
    TypeList* next;
};

struct FunctionGenerationState {
    uint8_t pad00[0x1110];
    TypeList* typeList;
    uint8_t pad1118[8];
    TypeInfo* endMarker;
    TypeInfo* end;
};

enum Opcode {
    OPCODE_141A236C0_9 = 9
};

class CodeGenerator_a236c0 {
public:
    virtual void onFunctionBodyStart();

private:
    uint8_t pad08[0x34];
    int field3C;
};

extern "C" FunctionGenerationState* hkbInternal_hks_CodeGenerator_getTopFun(const CodeGenerator_a236c0* obj) throw();
extern "C" void hkbInternal_hks_CodeGenerator_emitTypeCheck(CodeGenerator_a236c0* obj, const TypeInfo* type, uint32_t index) throw();
extern "C" void hkbInternal_hks_CodeGenerator_appendCodeABC(CodeGenerator_a236c0* obj, Opcode opcode, int a, int b, int c) throw();

// src: PC_PDB_2019 0x141a236c0
void CodeGenerator_a236c0::onFunctionBodyStart()
{
    uint32_t index = 0;
    FunctionGenerationState* state = hkbInternal_hks_CodeGenerator_getTopFun(this);
    if (state->endMarker) {
        TypeList* list = state->typeList;
        TypeInfo* current = list->begin;
        if (current) {
            do {
                hkbInternal_hks_CodeGenerator_emitTypeCheck(this, current, index);
                ++index;
                TypeInfo* blockBegin = list->begin;
                TypeInfo* blockEnd = blockBegin + 0x168 / 0x18;
                if (current == blockEnd) {
                    list = list->next;
                    if (list)
                        current = list->begin;
                    else {
                        current = 0;
                        list = 0;
                    }
                } else {
                    current += 1;
                }
            } while (current != state->end && current);
        }
    }
    if (field3C)
        hkbInternal_hks_CodeGenerator_appendCodeABC(this, OPCODE_141A236C0_9, 0, 1, 0);
}

}
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onFunctionBodyStart

// @f4 0x141a237b0
namespace ns_hkbInternal_hks_CodeGenerator_onFunctionBodyEnd {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual int vf3();
};

struct Object3
{
    uint8_t pad0[0xf64];
    int mf64; // +0xf64
};

Object3* hkbInternal_hks_CodeGenerator_getTopFun(void*);

Object3* hkbInternal_hks_CodeGenerator_onFunctionBodyEnd(Object* apArg1)
{
    int result = apArg1->m20->vf3();
    Object3* result2 = hkbInternal_hks_CodeGenerator_getTopFun(apArg1);
    result2->mf64 = result;
    return result2;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onFunctionBodyEnd
