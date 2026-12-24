// Functions of Havok/behavior/script/hkbScriptInternal in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <setjmp.h>
#include <intrin.h>

// @f4 0x141a51e00
namespace ns_hkbInternal_hksi_lua_isnil {
// src: PC_PDB_2019 0x141a51e00

namespace hkbInternal {

struct HksObject {
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct CClosure {
    uint8_t pad00[0x18];
    void* m_env;
    uint8_t pad20[0x10];
    HksObject m_upvalues[1];
};

struct HksGlobal {
    uint8_t pad00[0x1c8];
    HksObject m_registry;
};

struct ApiStack {
    HksObject* top;
    HksObject* base;
    uint8_t pad10[0x10];
};

struct lua_State {
    uint8_t pad00[0x10];
    HksGlobal* m_global;
    uint8_t pad18[0x30];
    ApiStack m_apistack;
    void* pending;
    HksObject globals;
    HksObject m_cEnv;
};

int hksi_lua_isnil(lua_State* s, int index) {
    HksObject* o;
    if (index > -10000) {
        if (index > 0) {
            o = s->m_apistack.base + index - 1;
            if (o >= s->m_apistack.top) {
                goto invalid;
            }
        } else if (index < 0) {
            o = s->m_apistack.top + index;
            if (o < s->m_apistack.base) {
                goto invalid;
            }
        } else {
        invalid:
            return 0;
        }
    } else if (index == -10000) {
        o = &s->m_global->m_registry;
    } else if (index == -10002) {
        o = &s->globals;
    } else if (index == -10001) {
        CClosure* cl = reinterpret_cast<CClosure*>(s->m_apistack.base[-1].v);
        void* env = cl->m_env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        o = &s->m_cEnv;
    } else {
        CClosure* cl = reinterpret_cast<CClosure*>(s->m_apistack.base[-1].v);
        o = &cl->m_upvalues[-10003 - index];
    }
    return (o->t & 0xF) == 0;
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hksi_lua_isnil

// @f4 0x141a51ee0
namespace ns_hkbInternal_hksi_lua_isnone {
namespace hkbInternal {
namespace hks {
struct Table;

struct Closure {
    char header[0x18];
    Table* m_environment;
};
}

struct HksObject {
    enum Type {
        TTable = 5
    };

    Type t;
    union {
        hks::Closure* closure;
        hks::Table* table;
    } v;
};

namespace hks {
struct ApiStack {
    HksObject* top;
    HksObject* base;
    HksObject* allocBase;
    HksObject* allocEnd;
};
}

struct lua_State {
    char statePrefix[0x48];
    hks::ApiStack m_apistack;
    char stateObjectsPrefix[0x18];
    HksObject m_cEnv;
};

enum {
    RegistryIndex = -10000,
    EnvironmentIndex = -10001
};

// src: PC_PDB_2019 0x141a51ee0
int hksi_lua_isnone(lua_State* s, int index) {
    int none;
    if (index > RegistryIndex) {
        if (index > 0) {
            none = s->m_apistack.base - 1 + index >= s->m_apistack.top;
        } else if (index < 0) {
            none = s->m_apistack.top + index < s->m_apistack.base;
        } else {
            none = 1;
        }
    } else {
        none = 0;
        if (index == EnvironmentIndex) {
            hks::Table* environment = s->m_apistack.base[-1].v.closure->m_environment;
            s->m_cEnv.t = HksObject::TTable;
            s->m_cEnv.v.table = environment;
        }
    }
    return none;
}
}
}   // namespace ns_hkbInternal_hksi_lua_isnone

// @f4 0x141a51f60
namespace ns_hkbInternal_hksi_lua_isnumber {
// src: PC_PDB_2019 0x141a51f60

namespace hkbInternal {

struct HksObject {
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct CClosure {
    uint8_t pad00[0x18];
    void* m_env;
    uint8_t pad20[0x10];
    HksObject m_upvalues[1];
};

struct HksGlobal {
    uint8_t pad00[0x1c8];
    HksObject m_registry;
};

struct ApiStack {
    HksObject* top;
    HksObject* base;
    uint8_t pad10[0x10];
};

struct lua_State {
    uint8_t pad00[0x10];
    HksGlobal* m_global;
    uint8_t pad18[0x30];
    ApiStack m_apistack;
    void* pending;
    HksObject globals;
    HksObject m_cEnv;
};

extern "C" int hkbInternal_hks_obj_isnumber(void* s, void* o);

int hksi_lua_isnumber(lua_State* s, int index) {
    HksObject* o;
    if (index > -10000) {
        if (index > 0) {
            o = s->m_apistack.base + index - 1;
            if (o >= s->m_apistack.top) {
                goto invalid;
            }
        } else if (index < 0) {
            o = s->m_apistack.top + index;
            if (o < s->m_apistack.base) {
                goto invalid;
            }
        } else {
        invalid:
            return 0;
        }
    } else if (index == -10000) {
        o = &s->m_global->m_registry;
    } else if (index == -10002) {
        o = &s->globals;
    } else if (index == -10001) {
        CClosure* cl = reinterpret_cast<CClosure*>(s->m_apistack.base[-1].v);
        void* env = cl->m_env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        o = &s->m_cEnv;
    } else {
        CClosure* cl = reinterpret_cast<CClosure*>(s->m_apistack.base[-1].v);
        o = &cl->m_upvalues[-10003 - index];
    }
    return hkbInternal_hks_obj_isnumber(s, o);
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hksi_lua_isnumber

// @f4 0x141a530b0
namespace ns_hkbInternal_hksi_lua_rawgeti {
// Stand-in types: only the members this function touches.
namespace hkbInternal
{
    struct HksObject
    {
        unsigned int t;
        union
        {
            void* ptr;
            struct HksTable* table;
        } v;
    };

    namespace hks
    {
        struct HksGlobal
        {
            char pad0[0x1c8];
            HksObject m_registry;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
        };

        struct cclosure
        {
            char pad0[0x18];
            HksTable* m_env;
            char pad20[0x10];
            HksObject m_upvalues[1];
        };
    }

    struct lua_State
    {
        char pad0[0x10];
        hks::HksGlobal* m_global;
        char pad18[0x30];
        hks::ApiStack m_apistack;
        char pad58[0x18];
        HksObject globals;
        HksObject m_cEnv;
    };

    void hks_obj_rawgeti(lua_State* s, const HksObject* t, int n, HksObject* result);

    // src: PC_PDB_2019 0x141a530b0
    // Pushes t[n] for the table at the given stack or pseudo index, without metamethods.
    void hksi_lua_rawgeti(lua_State* s, int index, int n)
    {
        const HksObject* t;
        if (index > -10000)
        {
            if (index > 0)
                t = s->m_apistack.base + index - 1;
            else
                t = s->m_apistack.top + index;
        }
        else if (index == -10000)
        {
            t = &s->m_global->m_registry;
        }
        else if (index == -10002)
        {
            t = &s->globals;
        }
        else if (index == -10001)
        {
            HksTable* pEnv = ((hks::cclosure*)s->m_apistack.base[-1].v.ptr)->m_env;
            s->m_cEnv.t = 5;
            s->m_cEnv.v.table = pEnv;
            t = &s->m_cEnv;
        }
        else
        {
            hks::cclosure* pFunc = (hks::cclosure*)s->m_apistack.base[-1].v.ptr;
            t = &pFunc->m_upvalues[-10003 - index];
        }
        HksObject* top = s->m_apistack.top;
        hks_obj_rawgeti(s, t, n, top);
        s->m_apistack.top = top + 1;
    }
}
}   // namespace ns_hkbInternal_hksi_lua_rawgeti

// @f4 0x141a53170
namespace ns_hkbInternal_hksi_lua_rawlength {
// src: PC_PDB_2019 0x141a53170

namespace hkbInternal {

struct HksObject {
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct CClosure {
    uint8_t pad00[0x18];
    void* m_env;
    uint8_t pad20[0x10];
    HksObject m_upvalues[1];
};

struct HksGlobal {
    uint8_t pad00[0x1c8];
    HksObject m_registry;
};

struct ApiStack {
    HksObject* top;
    HksObject* base;
    uint8_t pad10[0x10];
};

struct lua_State {
    uint8_t pad00[0x10];
    HksGlobal* m_global;
    uint8_t pad18[0x30];
    ApiStack m_apistack;
    void* pending;
    HksObject globals;
    HksObject m_cEnv;
};

extern "C" size_t hkbInternal_hks_obj_rawlength(void* s, void* o);

size_t hksi_lua_rawlength(lua_State* s, int index) {
    HksObject* o;
    if (index > -10000) {
        if (index > 0) {
            o = s->m_apistack.base + index - 1;
        } else {
            o = s->m_apistack.top + index;
        }
    } else if (index == -10000) {
        o = &s->m_global->m_registry;
    } else if (index == -10002) {
        o = &s->globals;
    } else if (index == -10001) {
        CClosure* cl = reinterpret_cast<CClosure*>(s->m_apistack.base[-1].v);
        void* env = cl->m_env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        o = &s->m_cEnv;
    } else {
        CClosure* cl = reinterpret_cast<CClosure*>(s->m_apistack.base[-1].v);
        o = &cl->m_upvalues[-10003 - index];
    }
    return hkbInternal_hks_obj_rawlength(s, o);
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hksi_lua_rawlength

// @f4 0x141a53220
namespace ns_hkbInternal_hksi_lua_rawset {
namespace hkbInternal {

struct HksObject
{
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct HksGlobal
{
    char pad[0x1c8];
    HksObject registry;     // 0x1c8
};

struct Closure
{
    char pad[0x18];
    void* env;              // 0x18
};

struct lua_State
{
    char header[0x10];
    HksGlobal* m_global;    // 0x10
    char callStack[0x48 - 0x18];
    HksObject* top;         // 0x48
    HksObject* base;        // 0x50
    char pad[0x70 - 0x58];
    HksObject globals;      // 0x70
    HksObject m_cEnv;       // 0x80
};

void hks_obj_rawset(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

// src: PC_PDB_2019 0x141a53220
void hksi_lua_rawset(lua_State* s, int index)
{
    HksObject* t;
    if (index > -10000)
    {
        if (index > 0)
            t = s->base + index - 1;
        else
            t = s->top + index;
    }
    else if (index == -10000)
        t = &s->m_global->registry;
    else if (index == -10002)
        t = &s->globals;
    else if (index == -10001)
    {
        Closure* c = (Closure*)s->base[-1].v;
        void* env = c->env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        t = &s->m_cEnv;
    }
    else
        {
        int n = -10003 - index;
        t = (HksObject*)s->base[-1].v + n + 3;
    }
    hks_obj_rawset(s, t, s->top - 2, s->top - 1);
    s->top -= 2;
}

}
}   // namespace ns_hkbInternal_hksi_lua_rawset

// @f4 0x141a532d0
namespace ns_hkbInternal_hksi_lua_rawset_array {
namespace hkbInternal {

struct HksObject
{
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct HksGlobal
{
    char pad[0x1c8];
    HksObject registry;     // 0x1c8
};

struct Closure
{
    char pad[0x18];
    void* env;              // 0x18
};

struct lua_State
{
    char header[0x10];
    HksGlobal* m_global;    // 0x10
    char callStack[0x48 - 0x18];
    HksObject* top;         // 0x48
    HksObject* base;        // 0x50
    char pad[0x70 - 0x58];
    HksObject globals;      // 0x70
    HksObject m_cEnv;       // 0x80
};

void hks_obj_rawset_array(lua_State* s, const HksObject* table, int arrayIndex, const HksObject* value);

// src: PC_PDB_2019 0x141a532d0
void hksi_lua_rawset_array(lua_State* s, int index, int arrayIndex)
{
    HksObject* t;
    if (index > -10000)
    {
        if (index > 0)
            t = s->base + index - 1;
        else
            t = s->top + index;
    }
    else if (index == -10000)
        t = &s->m_global->registry;
    else if (index == -10002)
        t = &s->globals;
    else if (index == -10001)
    {
        Closure* c = (Closure*)s->base[-1].v;
        void* env = c->env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        t = &s->m_cEnv;
    }
    else
        {
        int n = -10003 - index;
        t = (HksObject*)s->base[-1].v + n + 3;
    }
    hks_obj_rawset_array(s, t, arrayIndex, s->top - 1);
    s->top -= 1;
}

}
}   // namespace ns_hkbInternal_hksi_lua_rawset_array

// @f4 0x141a53380
namespace ns_hkbInternal_hksi_lua_rawset_array_lud {
// src: PC_PDB_2019 (Havok Script internals). Stand-in types: only the members this function touches.
namespace hkbInternal
{
    struct HksObject
    {
        unsigned int t;
        union
        {
            void* ptr;
            struct HksTable* table;
        } v;
    };

    namespace hks
    {
        struct HksGlobal
        {
            char pad0[0x1c8];
            HksObject m_registry;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
        };

        struct cclosure
        {
            char pad0[0x18];
            HksTable* m_env;
            char pad20[0x10];
            HksObject m_upvalues[1];
        };
    }

    struct lua_State
    {
        char pad0[0x10];
        hks::HksGlobal* m_global;
        char pad18[0x30];
        hks::ApiStack m_apistack;
        char pad58[0x18];
        HksObject globals;
        HksObject m_cEnv;
    };

    void hks_obj_rawset_array(lua_State* s, const HksObject* t, int n, const HksObject* v);

    // src: PC_PDB_2019 (hkbInternal::hksi_lua_rawset_array_lud)
    // Stores a light userdata as t[n] in the array part of the table at the given stack or pseudo index, without
    // metamethods.
    void hksi_lua_rawset_array_lud(lua_State* s, int index, int n, void* p)
    {
        const HksObject* t;
        if (index > -10000)
        {
            if (index > 0)
                t = s->m_apistack.base + index - 1;
            else
                t = s->m_apistack.top + index;
        }
        else if (index == -10000)
        {
            t = &s->m_global->m_registry;
        }
        else if (index == -10002)
        {
            t = &s->globals;
        }
        else if (index == -10001)
        {
            HksTable* pEnv = ((hks::cclosure*)s->m_apistack.base[-1].v.ptr)->m_env;
            s->m_cEnv.t = 5;
            s->m_cEnv.v.table = pEnv;
            t = &s->m_cEnv;
        }
        else
        {
            hks::cclosure* pFunc = (hks::cclosure*)s->m_apistack.base[-1].v.ptr;
            t = &pFunc->m_upvalues[-10003 - index];
        }
        HksObject value;
        value.t = 2;
        value.v.ptr = p;
        hks_obj_rawset_array(s, t, n, &value);
    }
}
}   // namespace ns_hkbInternal_hksi_lua_rawset_array_lud

// @f4 0x141a53430
namespace ns_hkbInternal_hksi_lua_rawseti {
namespace hkbInternal {

struct HksObject
{
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct HksGlobal
{
    char pad[0x1c8];
    HksObject registry;     // 0x1c8
};

struct Closure
{
    char pad[0x18];
    void* env;              // 0x18
};

struct lua_State
{
    char header[0x10];
    HksGlobal* m_global;    // 0x10
    char callStack[0x48 - 0x18];
    HksObject* top;         // 0x48
    HksObject* base;        // 0x50
    char pad[0x70 - 0x58];
    HksObject globals;      // 0x70
    HksObject m_cEnv;       // 0x80
};

void hks_obj_rawseti(lua_State* s, const HksObject* table, int n, const HksObject* value);

// src: PC_PDB_2019 0x141a53430
void hksi_lua_rawseti(lua_State* s, int index, int n)
{
    HksObject* t;
    if (index > -10000)
    {
        if (index > 0)
            t = s->base + index - 1;
        else
            t = s->top + index;
    }
    else if (index == -10000)
        t = &s->m_global->registry;
    else if (index == -10002)
        t = &s->globals;
    else if (index == -10001)
    {
        Closure* c = (Closure*)s->base[-1].v;
        void* env = c->env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        t = &s->m_cEnv;
    }
    else
        {
        int n = -10003 - index;
        t = (HksObject*)s->base[-1].v + n + 3;
    }
    hks_obj_rawseti(s, t, n, s->top - 1);
    s->top -= 1;
}

}
}   // namespace ns_hkbInternal_hksi_lua_rawseti

// @f4 0x141a534e0
namespace ns_hkbInternal_hksi_lua_remove {
namespace hkbInternal
{
struct hksInstruction;

union HksValue
{
    void* ptr;
};

struct HksObject
{
    unsigned t;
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

struct HksGlobal;

class CallStack
{
public:
    struct ActivationRecord;
    ActivationRecord* m_records;
    ActivationRecord* m_lastrecord;
    ActivationRecord* m_current;
    const hksInstruction* m_current_lua_pc;
    const hksInstruction* m_hook_return_addr;
    int m_hook_level;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
};
}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

// Inferred helper name. A depth of one denotes the topmost value.
static inline int stackDepthAtIndex(lua_State* s, int index)
{
    if (index > 0)
        index = index - static_cast<int>(s->m_apistack.top - s->m_apistack.base) - 1;
    return -index;
}

// src: PC_PDB_2019 0x141a534e0
void hksi_lua_remove(lua_State* s, int index)
{
    HksObject* top = s->m_apistack.top;
    const int depth = stackDepthAtIndex(s, index);
    for (ptrdiff_t i = -depth; i < 0; ++i)
        top[i] = top[i + 1];
    s->m_apistack.top = top - 1;
}
}
}   // namespace ns_hkbInternal_hksi_lua_remove

// @f4 0x141a53550
namespace ns_hkbInternal_hksi_lua_replace {
// src: PC_PDB_2019 0x141a53550

struct lua_State;
struct GCObject;
struct Table;

struct TValue {
    int tt;
    int pad;
    union {
        GCObject* gc;
        void* p;
        double n;
        int b;
    } value;
};

struct CClosure {
    uint64_t unk00[3];
    Table* env;          // +0x18
    uint64_t unk20[2];
    TValue upvalue[1];   // +0x30
};

struct CallInfo {
    uint64_t unk00[3];   // 24 bytes (0x18)
};

struct global_State {
    uint64_t unk00[57];
    TValue l_registry;   // +0x1c8
    uint64_t unk1d8[5];
    Table* gt_unused;    // +0x200 (actually mainthread or something at +0x200)
};

struct lua_State {
    uint64_t unk00[2];
    global_State* l_G;   // +0x10
    CallInfo* base_ci;   // +0x18
    uint64_t unk20;
    CallInfo* ci;        // +0x28
    uint64_t unk30[3];
    TValue* top;         // +0x48
    TValue* base;        // +0x50
    uint64_t unk58[3];
    TValue l_gt;         // +0x70
    TValue env;          // +0x80
};

void hkbInternal_hksi_lua_pushlstring(lua_State* L, const char* msg, int len);
void hkbInternal_hksi_lua_error(lua_State* L);
void hkbInternal_hks_obj_gc_write_barrier(lua_State* L, void* p, TValue* top);

void hkbInternal_hksi_lua_replace(lua_State* L, int idx) {
    TValue* o;
    if (idx == -10001) {
        if ((int)(L->ci - L->base_ci) < 0) {
            hkbInternal_hksi_lua_pushlstring(L, "no calling environment", 0x16);
            hkbInternal_hksi_lua_error(L);
        }
        CClosure* func = reinterpret_cast<CClosure*>(L->base[-1].value.gc);
        Table* env = func->env;
        o = &L->env;
        o->tt = 5;
        L->env.value.gc = reinterpret_cast<GCObject*>(env);
    } else if (idx > -10000) {
        if (idx > 0) {
            o = L->base + idx - 1;
        } else {
            o = L->top + idx;
        }
    } else if (idx == -10000) {
        o = &L->l_G->l_registry;
    } else if (idx == -10002) {
        o = &L->l_gt;
    } else {
        CClosure* func = reinterpret_cast<CClosure*>(L->base[-1].value.gc);
        o = &func->upvalue[(-10002 - idx) - 1];
    }

    TValue* top = L->top - 1;
    *o = *top;
    if (idx <= -10000) {
        if (idx == -10000) {
            hkbInternal_hks_obj_gc_write_barrier(L, reinterpret_cast<void*>(L->l_G->gt_unused), top);
        } else if (idx == -10002) {
            hkbInternal_hks_obj_gc_write_barrier(L, L, top);
        } else if (idx == -10001) {
            CClosure* func = reinterpret_cast<CClosure*>(L->base[-1].value.gc);
            func->env = reinterpret_cast<Table*>(top->value.gc);
            hkbInternal_hks_obj_gc_write_barrier(L, func, top);
        } else {
            hkbInternal_hks_obj_gc_write_barrier(L, L->base[-1].value.gc, top);
        }
    }
    L->top = top;
}
}   // namespace ns_hkbInternal_hksi_lua_replace

// @f4 0x141a536b0
namespace ns_hkbInternal_hksi_lua_setfenv {
namespace hkbInternal
{
struct lua_State;

namespace hks
{
struct cclosure;
struct HashTable;
class UpValue;
}

enum HksObjectType
{
    HKS_TTABLE = 5  // src: reasoned from the environment table tag
};

union HksValue
{
    hks::cclosure* cClosure;
    hks::HashTable* table;
};

struct HksObject
{
    HksObjectType type;
    HksValue value;
};

namespace hks
{
class ChunkHeader
{
    uint64_t m_unknown00;
    uint64_t m_unknown08;
};

struct cclosure : ChunkHeader
{
    int (*function)(lua_State*);
    HashTable* environment;
    const char* name;
    unsigned int upvalueCount;
    HksObject upvalues[1];
};

struct HksGlobal
{
    // src: registry position inferred from pseudo-index access
    uint64_t m_unknown000;
    uint64_t m_unknown008;
    uint64_t m_unknown010;
    uint64_t m_unknown018;
    uint64_t m_unknown020;
    uint64_t m_unknown028;
    uint64_t m_unknown030;
    uint64_t m_unknown038;
    uint64_t m_unknown040;
    uint64_t m_unknown048;
    uint64_t m_unknown050;
    uint64_t m_unknown058;
    uint64_t m_unknown060;
    uint64_t m_unknown068;
    uint64_t m_unknown070;
    uint64_t m_unknown078;
    uint64_t m_unknown080;
    uint64_t m_unknown088;
    uint64_t m_unknown090;
    uint64_t m_unknown098;
    uint64_t m_unknown0a0;
    uint64_t m_unknown0a8;
    uint64_t m_unknown0b0;
    uint64_t m_unknown0b8;
    uint64_t m_unknown0c0;
    uint64_t m_unknown0c8;
    uint64_t m_unknown0d0;
    uint64_t m_unknown0d8;
    uint64_t m_unknown0e0;
    uint64_t m_unknown0e8;
    uint64_t m_unknown0f0;
    uint64_t m_unknown0f8;
    uint64_t m_unknown100;
    uint64_t m_unknown108;
    uint64_t m_unknown110;
    uint64_t m_unknown118;
    uint64_t m_unknown120;
    uint64_t m_unknown128;
    uint64_t m_unknown130;
    uint64_t m_unknown138;
    uint64_t m_unknown140;
    uint64_t m_unknown148;
    uint64_t m_unknown150;
    uint64_t m_unknown158;
    uint64_t m_unknown160;
    uint64_t m_unknown168;
    uint64_t m_unknown170;
    uint64_t m_unknown178;
    uint64_t m_unknown180;
    uint64_t m_unknown188;
    uint64_t m_unknown190;
    uint64_t m_unknown198;
    uint64_t m_unknown1a0;
    uint64_t m_unknown1a8;
    uint64_t m_unknown1b0;
    uint64_t m_unknown1b8;
    uint64_t m_unknown1c0;
    HksObject registry;
};

class CallStack
{
    uint64_t m_unknown00;
    uint64_t m_unknown08;
    uint64_t m_unknown10;
    uint64_t m_unknown18;
    uint64_t m_unknown20;
    uint64_t m_unknown28;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* limit;
    HksObject* stack;
};
}

struct lua_State : hks::ChunkHeader  // src: PC_PDB_2019 0x141a536b0
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
    hks::UpValue* pending;
    HksObject globals;
    HksObject m_cEnv;
};

enum LuaPseudoIndex
{
    LUA_REGISTRYINDEX = -10000,
    LUA_ENVIRONINDEX = -10001,
    LUA_GLOBALSINDEX = -10002,
    LUA_FIRSTUPVALUEINDEX = LUA_GLOBALSINDEX - 1
};

int hks_obj_setfenv(lua_State* s, const HksObject* object, const HksObject* environment);
int hksi_lua_setfenv(lua_State* s, int index);
}

// src: PC_PDB_2019 0x141a536b0
int hkbInternal::hksi_lua_setfenv(lua_State* s, int index)
{
    const HksObject* object;
    int result;
    if (index > LUA_REGISTRYINDEX) {
        if (index > 0) {
            object = s->m_apistack.base + (static_cast<ptrdiff_t>(index) - 1);
            if (object >= s->m_apistack.top)
                goto invalidIndex;
            goto setEnvironment;
        }
        if (index < 0) {
            object = s->m_apistack.top + index;
            if (object >= s->m_apistack.base)
                goto setEnvironment;
        }

    invalidIndex:
        result = 0;
        goto popEnvironment;
    }

    if (index == LUA_REGISTRYINDEX) {
        object = &s->m_global->registry;
    } else if (index == LUA_GLOBALSINDEX) {
        object = &s->globals;
    } else if (index == LUA_ENVIRONINDEX) {
        HksObject* base = s->m_apistack.base;
        hks::HashTable* table = base[-1].value.cClosure->environment;
        s->m_cEnv.type = HKS_TTABLE;
        s->m_cEnv.value.table = table;
        object = &s->m_cEnv;
    } else {
        int upvalue = LUA_FIRSTUPVALUEINDEX - index;
        object = &s->m_apistack.base[-1].value.cClosure->upvalues[upvalue];
    }

setEnvironment:
    result = hks_obj_setfenv(s, object, s->m_apistack.top - 1);
popEnvironment:
    --s->m_apistack.top;
    return result;
}
}   // namespace ns_hkbInternal_hksi_lua_setfenv

// @f4 0x141a53780
namespace ns_hkbInternal_hksi_lua_setfield {
// src: PC_PDB_2019 0x141a53780
namespace hkbInternal {

struct lua_State;

struct HksObject
{
    unsigned int t;
    unsigned int pad04;
    void* v;
};

namespace hks {
struct CallStack
{
    void growApiStack(lua_State* s, int size);
    char data[0x30];
};
}

struct lua_State
{
    char pad00[0x18];
    hks::CallStack m_callStack;    // +0x18
    HksObject* m_top;              // +0x48
    HksObject* m_base;             // +0x50
    HksObject* m_alloc_top;        // +0x58
};

void hksi_lua_pushlstring(lua_State* s, const char* str, size_t l);
void hksi_lua_settable(lua_State* s, int index);

enum { LUA_REGISTRYINDEX = -10000 };

void hksi_lua_setfield(lua_State* s, int index, const char* k)
{
    if (s->m_top + 2 > s->m_alloc_top)
        s->m_callStack.growApiStack(s, 2);
    if (k == 0)
    {
        HksObject* top = s->m_top;
        top->t = 0;
        s->m_top = top + 1;
    }
    else
        hksi_lua_pushlstring(s, k, strlen(k));
    HksObject* top = s->m_top;
    HksObject* p = top - 1;
    HksObject tmp = *p;
    *p = p[-1];
    p[-1] = tmp;
    s->m_top = top;
    hksi_lua_settable(s, index - (index > LUA_REGISTRYINDEX && index < 0));
}

}
}   // namespace ns_hkbInternal_hksi_lua_setfield

// @f4 0x141a53850
namespace ns_hkbInternal_hksi_lua_setmetatable {
struct Frame
{
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint8_t* stackTop;
    uint8_t* stackEnd;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t item70;
    uint64_t item78;
    uint32_t type80;
    uint32_t unk84;
    uint64_t value88;
};

void hkbInternal_hks_obj_setmetatable(Frame* frame, const void* source, void* destination);

int hkbInternal_hksi_lua_setmetatable(Frame* frame, int index)
{
    const uint8_t* item;

    if (index > -10000)
    {
        if (index > 0)
        {
            uint8_t* address = frame->stackEnd + (int64_t)index * 16 - 16;
            if (address < frame->stackTop)
                item = address;
            else
                return 1;
        }
        else if (index < 0)
        {
            uint8_t* address = frame->stackTop + (int64_t)index * 16;
            if (address >= frame->stackEnd)
                item = address;
            else
                return 1;
        }
        else
        {
            return 1;
        }
    }
    else if (index == -10000)
    {
        item = frame->unk10 + 0x1c8;
    }
    else if (index == -10002)
    {
        item = (const uint8_t*)&frame->item70;
    }
    else if (index == -10001)
    {
        uint8_t* end = frame->stackEnd;
        uint64_t value = *(uint64_t*)((uint8_t*)(*(void**)(end - 8)) + 0x18);
        item = (const uint8_t*)&frame->type80;
        frame->type80 = 5;
        frame->value88 = value;
    }
    else
    {
        int offset = -10003 - index;
        int64_t wideOffset = (int64_t)offset;
        uint8_t* end = frame->stackEnd;
        item = *(uint8_t**)(end - 8) + (wideOffset + 3) * 16;
    }

    hkbInternal_hks_obj_setmetatable(frame, item, frame->stackTop - 16);
    frame->stackTop += -16;
    return 1;
}
}   // namespace ns_hkbInternal_hksi_lua_setmetatable

// @f4 0x141a53930
namespace ns_hkbInternal_hksi_lua_settable {
namespace hkbInternal {

struct HksObject
{
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct HksGlobal
{
    char pad[0x1c8];
    HksObject registry;     // 0x1c8
};

struct Closure
{
    char pad[0x18];
    void* env;              // 0x18
};

struct lua_State
{
    char header[0x10];
    HksGlobal* m_global;    // 0x10
    char callStack[0x48 - 0x18];
    HksObject* top;         // 0x48
    HksObject* base;        // 0x50
    char pad[0x70 - 0x58];
    HksObject globals;      // 0x70
    HksObject m_cEnv;       // 0x80
};

void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

// src: PC_PDB_2019 0x141a53930
void hksi_lua_settable(lua_State* s, int index)
{
    HksObject* t;
    if (index > -10000)
    {
        if (index > 0)
            t = s->base + index - 1;
        else
            t = s->top + index;
    }
    else if (index == -10000)
        t = &s->m_global->registry;
    else if (index == -10002)
        t = &s->globals;
    else if (index == -10001)
    {
        Closure* c = (Closure*)s->base[-1].v;
        void* env = c->env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        t = &s->m_cEnv;
    }
    else
        {
        int n = -10003 - index;
        t = (HksObject*)s->base[-1].v + n + 3;
    }
    hks_obj_settable(s, t, s->top - 2, s->top - 1);
    s->top -= 2;
}

}
}   // namespace ns_hkbInternal_hksi_lua_settable

// @f4 0x141a539e0
namespace ns_hkbInternal_hksi_lua_settop {
struct HksObject
{
    unsigned int type;     // 0x00: 0 is nil
    unsigned int unk04;
    uint64_t value;        // 0x08
};

namespace hkbInternal
{

struct lua_State
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40;
    HksObject* top;      // 0x48: first free slot of the stack
    HksObject* base;     // 0x50: first slot of the running function
};

// src: reasoned name (the same code as hkbInternal::lua_settop, named like its neighbours hksi_lua_settable and hksi_lua_setfield)
// Sets the top of the stack like lua_settop of Lua 5.1: new slots become nil, a negative index counts from the top.
void hksi_lua_settop(lua_State* state, int index)
{
    if (index >= 0)
    {
        HksObject* newTop = state->base + index;
        for (HksObject* slot = state->top; slot < newTop; ++slot)
            slot->type = 0;
        state->top = newTop;
    }
    else
        state->top += index + 1;
}

}
}   // namespace ns_hkbInternal_hksi_lua_settop

// @f4 0x141a53a50
namespace ns_hkbInternal_hksi_lua_toboolean {
struct Object
{
    uint32_t flags;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
};

struct Large
{
    uint8_t unk00[0x1c8];
    Object entry;
};

struct Owner
{
    uint8_t unk00[0x18];
    uint64_t unk18;
};

struct Prefix
{
    Object* owner;
};

struct Context
{
    uint8_t unk00[0x10];
    Large* large;
    uint8_t unk18[0x30];
    Object* end;
    Object* firstEntry;
    uint8_t unk58[0x18];
    Object inlineEntry;
    uint32_t field80;
    uint32_t unk84;
    uint64_t field88;
};

static inline Object* getOwner(Object* firstEntry)
{
    return ((Prefix*)firstEntry)[-1].owner;
}

int hkbInternal_hksi_lua_toboolean(Context* self, int index)
{
    Object* entry;

    if (index > -10000)
    {
        if (index > 0)
        {
            entry = self->firstEntry - 1;
            entry += index;
            if (entry >= self->end)
                return false;
        }
        else if (index < 0)
        {
            entry = self->end + index;
            if (entry < self->firstEntry)
                return false;
        }
        else
        {
            return false;
        }
    }
    else
    {
        if (index == -10000)
        {
            entry = &self->large->entry;
        }
        else if (index == -10002)
        {
            entry = &self->inlineEntry;
        }
        else if (index == -10001)
        {
            uint64_t value = ((Owner*)getOwner(self->firstEntry))->unk18;
            entry = (Object*)&self->field80;
            entry->flags = 5;
            self->field88 = value;
        }
        else
        {
            int64_t slot = -10003 - index;
            entry = &getOwner(self->firstEntry)[slot + 3];
        }
    }

    uint32_t kind = entry->flags & 0xf;
    if (kind == 0)
        return false;
    if (kind == 1)
    {
        if (entry->unk08 == 0)
            return false;
    }
    return true;
}
}   // namespace ns_hkbInternal_hksi_lua_toboolean

// @f4 0x141a53b20
namespace ns_hkbInternal_hksi_lua_tointeger {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?hksi_lua_tointeger@hkbInternal@@YAHPEAUlua_State@1@H@Z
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
	struct HksCompilerSettings
	{
		enum BytecodeSharingFormat {};
		enum IntLiteralOptions {};
		int m_emitStructCode;
		const char** m_stripNames;
		int m_emitGlobalMemoization;
		int _m_isHksGlobalMemoTestingMode;
		hkbInternal::HksCompilerSettings::BytecodeSharingFormat m_bytecodeSharingFormat;
		hkbInternal::HksCompilerSettings::IntLiteralOptions m_enableIntLiterals;
		void* m_debugMap;
	};
}
namespace hkbInternal { namespace hks {
	class ChunkList
	{
	public:
		hkbInternal::hks::ChunkHeader m_head;
	};
}}
namespace hkbInternal { namespace hks {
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
}}
namespace hkbInternal { namespace hks {
	class GarbageCollector
	{
	public:
		struct GreyStack;
		struct RemarkStack;
		struct ResumeStack;
		struct WeakStack;
		struct ResumeStack
		{
			hkbInternal::hks::ResumeData_Entry* m_storage;
			int m_numEntries;
			unsigned int m_numAllocated;
		};
		struct GreyStack
		{
			hkbInternal::HksObject* m_storage;
			unsigned __int64 m_numEntries;
			unsigned __int64 m_numAllocated;
		};
		struct RemarkStack
		{
			hkbInternal::hks::HashTable** m_storage;
			unsigned __int64 m_numAllocated;
			unsigned __int64 m_numEntries;
		};
		struct WeakStack
		{
			hkbInternal::hks::WeakStack_Entry* m_storage;
			int m_numEntries;
			unsigned int m_numAllocated;
		};
		int m_target;
		int m_stepsLeft;
		int m_stepLimit;
		hkbInternal::hks::HksGcWeights m_costs;
		int m_unit;
		_SETJMP_FLOAT128 (*m_jumpPoint)[16];
		hkbInternal::lua_State* m_mainState;
		hkbInternal::lua_State* m_finalizerState;
		hkbInternal::hks::MemoryManager* m_memory;
		int m_phase;
		hkbInternal::hks::GarbageCollector::ResumeStack m_resumeStack;
		hkbInternal::hks::GarbageCollector::GreyStack m_greyStack;
		hkbInternal::hks::GarbageCollector::RemarkStack m_remarkStack;
		hkbInternal::hks::GarbageCollector::WeakStack m_weakStack;
		int m_finalizing;
		hkbInternal::HksObject m_safeTableValue;
		hkbInternal::lua_State* m_startOfStateStackList;
		hkbInternal::lua_State* m_endOfStateStackList;
		hkbInternal::lua_State* m_currentState;
		hkbInternal::HksObject m_safeValue;
		void* m_compiler;
		void* m_bytecodeReader;
		void* m_bytecodeWriter;
		int m_pauseMultiplier;
		int m_stepMultiplier;
		bool m_stopped;
		void* m_gcPolicy;
		unsigned __int64 m_pauseTriggerMemoryUsage;
		int m_stepTriggerCountdown;
		unsigned int m_stringTableIndex;
		unsigned int m_stringTableSize;
		hkbInternal::hks::UserData* m_lastBlackUD;
		hkbInternal::hks::UserData* m_activeUD;
	};
}}
namespace hkbInternal { namespace hks {
	class MemoryManager
	{
	public:
		enum ChunkColor {};
		void* m_allocator;
		void* m_allocatorUd;
		hkbInternal::hks::MemoryManager::ChunkColor m_chunkColor;
		unsigned __int64 m_used;
		unsigned __int64 m_highwatermark;
		hkbInternal::hks::ChunkList m_allocationList;
		hkbInternal::hks::ChunkHeader* m_lastKeptChunk;
		hkbInternal::hks::ChunkList m_sweepList;
		hkbInternal::lua_State* m_state;
	};
}}
namespace hkbInternal { namespace hks {
	struct ProtoList
	{
		hkbInternal::hks::StructProto** m_protoList;
		unsigned short m_protoSize;
		unsigned short m_protoAllocSize;
	};
}}
namespace hkbInternal { namespace hks {
	struct RuntimeProfileData
	{
		struct Stats;
		struct Stats
		{
			unsigned __int64 hksTime;
			unsigned __int64 callbackTime;
			unsigned __int64 gcTime;
			unsigned __int64 cFinalizerTime;
			unsigned __int64 compilerTime;
			unsigned int hkssTimeSamples;
			unsigned int callbackTimeSamples;
			unsigned int gcTimeSamples;
			unsigned int compilerTimeSamples;
			unsigned int num_newuserdata;
			unsigned int num_tablerehash;
			unsigned int num_pushstring;
			unsigned int num_pushcfunction;
			unsigned int num_newtables;
		};
		__int64 stackDepth;
		__int64 callbackDepth;
		unsigned __int64 lastTimer;
		hkbInternal::hks::RuntimeProfileData::Stats frameStats;
		unsigned __int64 gcStartTime;
		unsigned __int64 finalizerStartTime;
		unsigned __int64 compilerStartTime;
		unsigned __int64 compilerStartGCTime;
		unsigned __int64 compilerStartGCFinalizerTime;
		unsigned __int64 compilerCallbackStartTime;
		__int64 compilerDepth;
		void* outFile;
		hkbInternal::lua_State* rootState;
	};
}}
namespace hkbInternal { namespace hks {
	class StaticStringCache
	{
	public:
		hkbInternal::HksObject m_objects[41];
	};
}}
namespace hkbInternal { namespace hks {
	class StringTable
	{
	public:
		hkbInternal::hks::InternString** m_data;
		unsigned int m_count;
		unsigned int m_mask;
		hkbInternal::hks::StringPinner* m_pinnedStrings;
	};
}}
namespace hkbInternal { namespace hks {
	struct HksGlobal
	{
		hkbInternal::hks::MemoryManager m_memory;
		hkbInternal::hks::GarbageCollector m_collector;
		hkbInternal::hks::StringTable m_stringTable;
		hkbInternal::HksBytecodeSharingMode m_bytecodeSharingMode;
		unsigned int m_tableVersionInitializer;
		hkbInternal::HksObject m_registry;
		hkbInternal::hks::ProtoList m_protoList;
		hkbInternal::hks::HashTable* m_structProtoByName;
		hkbInternal::hks::ChunkList m_userDataList;
		hkbInternal::lua_State* m_root;
		hkbInternal::hks::StaticStringCache m_staticStringCache;
		hkbInternal::hks::DebugInstance* m_debugger;
		void* m_profiler;
		hkbInternal::hks::RuntimeProfileData m_runProfilerData;
		hkbInternal::HksCompilerSettings m_compilerSettings;
		void* m_panicFunction;
		hkbInternal::LuaPlus::LuaObject* m_luaplusObjectList;
		int m_heapAssertionFrequency;
		int m_heapAssertionCount;
		void* m_logFunction;
		hkbInternal::HksBytecodeEndianness m_bytecodeDumpEndianness;
	};
}}
namespace hkbInternal {
	int hksi_lua_tointeger(hkbInternal::lua_State * s, int index);
}
namespace hkbInternal {
	float hks_obj_tonumber(hkbInternal::lua_State * s, hkbInternal::HksObject const * obj);
}
// ref: Lua 5.1.5 lapi.c index2adr / lua_tointeger (MIT), the base of Havok Script
namespace hkbInternal {
int hksi_lua_tointeger(lua_State* s, int index)
{
    const HksObject* o;
    if (index > -10000)
    {
        if (0 < index)
        {
            const HksObject* p = s->m_apistack.base + ((__int64)index - 1);
            return p < s->m_apistack.top ? (int)hks_obj_tonumber(s, p) : 0;
        }
        else if (index < 0)
        {
            o = s->m_apistack.top + index;
            if (o < s->m_apistack.base)
                return 0;
        }
        else
        {
            return 0;
        }
    }
    else if (index == -10000)
    {
        o = (const HksObject*)((char*)s->m_global + 0x1c8);
    }
    else if (index == -10002)
    {
        o = &s->globals;
    }
    else if (index == -10001)
    {
        void* env = *(void**)((char*)s->m_apistack.base[-1].v.ptr + 0x18);
        s->m_cEnv.t = 5;
        s->m_cEnv.v.ptr = env;
        o = &s->m_cEnv;
    }
    else
    {
        int n = -10003 - index;
        o = (const HksObject*)s->m_apistack.base[-1].v.ptr + ((__int64)n + 3);
    }
    return (int)hks_obj_tonumber(s, o);
}
}
}   // namespace ns_hkbInternal_hksi_lua_tointeger

// @f4 0x141a53c20
namespace ns_hkbInternal_hksi_lua_tolstring {
// src: PC_PDB_2019 0x141a53c20

namespace hkbInternal {

struct HksObject {
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct CClosure {
    uint8_t pad00[0x18];
    void* m_env;
    uint8_t pad20[0x10];
    HksObject m_upvalues[1];
};

struct HksGlobal {
    uint8_t pad00[0x1c8];
    HksObject m_registry;
};

struct ApiStack {
    HksObject* top;
    HksObject* base;
    uint8_t pad10[0x10];
};

struct lua_State {
    uint8_t pad00[0x10];
    HksGlobal* m_global;
    uint8_t pad18[0x30];
    ApiStack m_apistack;
    void* pending;
    HksObject globals;
    HksObject m_cEnv;
};

extern "C" const char* hkbInternal_hks_obj_tolstring(void* s, void* o, size_t* len);

const char* hksi_lua_tolstring(lua_State* s, int index, size_t* len) {
    HksObject* o;
    if (index > -10000) {
        if (index > 0) {
            o = s->m_apistack.base + index - 1;
            if (o >= s->m_apistack.top) {
                goto invalid;
            }
        } else if (index < 0) {
            o = s->m_apistack.top + index;
            if (o < s->m_apistack.base) {
                goto invalid;
            }
        } else {
        invalid:
            return nullptr;
        }
    } else if (index == -10000) {
        o = &s->m_global->m_registry;
    } else if (index == -10002) {
        o = &s->globals;
    } else if (index == -10001) {
        CClosure* cl = reinterpret_cast<CClosure*>(s->m_apistack.base[-1].v);
        void* env = cl->m_env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        o = &s->m_cEnv;
    } else {
        CClosure* cl = reinterpret_cast<CClosure*>(s->m_apistack.base[-1].v);
        o = &cl->m_upvalues[-10003 - index];
    }
    return hkbInternal_hks_obj_tolstring(s, o, len);
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hksi_lua_tolstring

// @f4 0x141a53ce0
namespace ns_hkbInternal_hksi_lua_tonumber {
// src: PC_PDB_2019 0x141a53ce0

namespace hkbInternal {

struct HksObject {
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct CClosure {
    uint8_t pad00[0x18];
    void* m_env;
    uint8_t pad20[0x10];
    HksObject m_upvalues[1];
};

struct HksGlobal {
    uint8_t pad00[0x1c8];
    HksObject m_registry;
};

struct ApiStack {
    HksObject* top;
    HksObject* base;
    uint8_t pad10[0x10];
};

struct lua_State {
    uint8_t pad00[0x10];
    HksGlobal* m_global;
    uint8_t pad18[0x30];
    ApiStack m_apistack;
    void* pending;
    HksObject globals;
    HksObject m_cEnv;
};

extern "C" float hkbInternal_hks_obj_tonumber(void* s, void* o);

float hksi_lua_tonumber(lua_State* s, int index) {
    HksObject* o;
    if (index > -10000) {
        if (index > 0) {
            o = s->m_apistack.base + index - 1;
            if (o >= s->m_apistack.top) {
                goto invalid;
            }
        } else if (index < 0) {
            o = s->m_apistack.top + index;
            if (o < s->m_apistack.base) {
                goto invalid;
            }
        } else {
        invalid:
            return 0.0f;
        }
    } else if (index == -10000) {
        o = &s->m_global->m_registry;
    } else if (index == -10002) {
        o = &s->globals;
    } else if (index == -10001) {
        CClosure* cl = reinterpret_cast<CClosure*>(s->m_apistack.base[-1].v);
        void* env = cl->m_env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        o = &s->m_cEnv;
    } else {
        CClosure* cl = reinterpret_cast<CClosure*>(s->m_apistack.base[-1].v);
        o = &cl->m_upvalues[-10003 - index];
    }
    return hkbInternal_hks_obj_tonumber(s, o);
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hksi_lua_tonumber

// @f4 0x141a53da0
namespace ns_hkbInternal_hksi_lua_topointer {
namespace hkbInternal {

struct HksObject {
    int type;
    void* value;
};

struct Closure {
    char header[0x18];
    HksObject* env;
    char header2[0x10];
    HksObject upvalues[1];
};

struct HksGlobal {
    char header[0x1c8];
    HksObject registry;
};

struct ApiStack {
    HksObject* m_top;
    HksObject* m_bottom;
};

struct lua_State {
    char header[0x10];
    HksGlobal* m_global;
    char callStack[0x30];
    ApiStack m_apistack;
    char pad[0x18];
    HksObject globals;
    HksObject m_cEnv;
};

}

const void* hkbInternal_hks_obj_topointer(hkbInternal::HksObject* obj);

namespace hkbInternal {

// src: PC_PDB_2019 0x141a53da0
const void* hksi_lua_topointer(lua_State* s, int index)
{
    HksObject* obj;
    if (index > -10000) {
        if (index > 0) {
            obj = s->m_apistack.m_bottom - 1 + index;
            return obj < s->m_apistack.m_top ? hkbInternal_hks_obj_topointer(obj) : 0;
        }
        if (index >= 0)
            return 0;
        obj = s->m_apistack.m_top + index;
        if (obj < s->m_apistack.m_bottom)
            return 0;
    } else if (index == -10000) {
        return hkbInternal_hks_obj_topointer(&s->m_global->registry);
    } else if (index == -10002) {
        return hkbInternal_hks_obj_topointer(&s->globals);
    } else if (index == -10001) {
        Closure* closure = (Closure*)s->m_apistack.m_bottom[-1].value;
        HksObject* env = closure->env;
        s->m_cEnv.type = 5;
        s->m_cEnv.value = env;
        return hkbInternal_hks_obj_topointer(&s->m_cEnv);
    } else {
        Closure* closure = (Closure*)s->m_apistack.m_bottom[-1].value;
        obj = &closure->upvalues[-10003 - index];
    }
    return hkbInternal_hks_obj_topointer(obj);
}

}
}   // namespace ns_hkbInternal_hksi_lua_topointer

// @f4 0x141a53e60
namespace ns_hkbInternal_hksi_lua_tostring {
// src: PC_PDB_2019 0x141a53e60

namespace hkbInternal {

struct HksObject {
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct CClosure {
    uint8_t pad00[0x18];
    void* m_env;
    uint8_t pad20[0x10];
    HksObject m_upvalues[1];
};

struct HksGlobal {
    uint8_t pad00[0x1c8];
    HksObject m_registry;
};

struct ApiStack {
    HksObject* top;
    HksObject* base;
    uint8_t pad10[0x10];
};

struct lua_State {
    uint8_t pad00[0x10];
    HksGlobal* m_global;
    uint8_t pad18[0x30];
    ApiStack m_apistack;
    void* pending;
    HksObject globals;
    HksObject m_cEnv;
};

extern "C" const char* hkbInternal_hks_obj_tolstring(void* s, void* o, size_t* len);

const char* hksi_lua_tostring(lua_State* s, int index) {
    HksObject* o;
    if (index > -10000) {
        if (index > 0) {
            o = s->m_apistack.base + index - 1;
            if (o >= s->m_apistack.top) {
                goto invalid;
            }
        } else if (index < 0) {
            o = s->m_apistack.top + index;
            if (o < s->m_apistack.base) {
                goto invalid;
            }
        } else {
        invalid:
            return nullptr;
        }
    } else if (index == -10000) {
        o = &s->m_global->m_registry;
    } else if (index == -10002) {
        o = &s->globals;
    } else if (index == -10001) {
        CClosure* cl = reinterpret_cast<CClosure*>(s->m_apistack.base[-1].v);
        void* env = cl->m_env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        o = &s->m_cEnv;
    } else {
        CClosure* cl = reinterpret_cast<CClosure*>(s->m_apistack.base[-1].v);
        o = &cl->m_upvalues[-10003 - index];
    }
    return hkbInternal_hks_obj_tolstring(s, o, nullptr);
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hksi_lua_tostring

// @f4 0x141a53f30
namespace ns_hkbInternal_hksi_lua_tothread {
// src: PC_PDB_2019 0x141a53f30
namespace hkbInternal {

struct lua_State;

struct HksObject
{
    unsigned int t;
    unsigned int pad04;
    union
    {
        void* ptr;
        lua_State* thread;
    } v;
};

namespace hks {
struct HksGlobal
{
    char pad[0x1c8];
    HksObject m_registry;          // +0x1c8
};
struct HksClosure
{
    char pad[0x18];
    void* m_env;                   // +0x18
    char pad20[0x10];
    HksObject m_upvals[1];         // +0x30
};
}

struct lua_State
{
    char pad00[0x10];
    hks::HksGlobal* m_global;      // +0x10
    char pad18[0x30];
    HksObject* m_top;              // +0x48 (m_apistack.top)
    HksObject* m_base;             // +0x50 (m_apistack.base)
    char pad58[0x18];
    HksObject globals;             // +0x70
    HksObject m_cEnv;              // +0x80
};

enum { LUA_REGISTRYINDEX = -10000, LUA_ENVIRONINDEX = -10001, LUA_GLOBALSINDEX = -10002, TTABLE = 5, TTHREAD = 8 };

lua_State* hksi_lua_tothread(lua_State* s, int index)
{
    HksObject* o;
    if (index > LUA_REGISTRYINDEX)
    {
        if (index > 0)
        {
            o = s->m_base - 1 + index;
            if (o >= s->m_top)
                return 0;
        }
        else
        {
            if (index >= 0)
                return 0;
            o = s->m_top + index;
            if (o < s->m_base)
                return 0;
        }
    }
    else if (index == LUA_REGISTRYINDEX)
        o = &s->m_global->m_registry;
    else if (index == LUA_GLOBALSINDEX)
        o = &s->globals;
    else if (index == LUA_ENVIRONINDEX)
    {
        void* pEnv = ((hks::HksClosure*)(s->m_base - 1)->v.ptr)->m_env;
        o = &s->m_cEnv;
        o->t = TTABLE;
        s->m_cEnv.v.ptr = pEnv;
    }
    else
        o = &((hks::HksClosure*)(s->m_base - 1)->v.ptr)->m_upvals[LUA_GLOBALSINDEX - 1 - index];
    if ((o->t & 0xf) != TTHREAD)
        return 0;
    return o->v.thread;
}

}
}   // namespace ns_hkbInternal_hksi_lua_tothread

// @f4 0x141a53ff0
namespace ns_hkbInternal_hksi_lua_touserdata {
// hkbInternal::hksi_lua_touserdata(lua_State*, int)
// src: PC_PDB_2019 0x141a53ff0 (Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp)
// Returns the block of a full userdata or the pointer of a light userdata at a stack or pseudo index, else 0.

namespace hkbInternal
{
    // src: Havok Script (object type tags, low 4 bits of HksObject::t)
    enum HksObjectType
    {
        TLIGHTUSERDATA = 2,
        TTABLE = 5,
        TUSERDATA = 7
    };

    // src: Havok Script (pseudo indices, as in Lua 5.1)
    enum
    {
        LUA_REGISTRYINDEX = -10000,
        LUA_ENVIRONINDEX = -10001,
        LUA_GLOBALSINDEX = -10002
    };

    struct HksObject
    {
        unsigned int t;
        void* v;
    };

namespace hks
{
    // src: Havok Script (ChunkHeader, the GC header every collectable starts with)
    struct ChunkHeader
    {
        void* m_next;              // 00
        unsigned int m_flags;      // 08
    };

    // src: Havok Script (UserData: header, then the user block at +0x20)
    struct UserData : ChunkHeader
    {
        void* m_env;               // 10
        size_t m_size;             // 18
        char m_data[8];            // 20
    };

    // src: Havok Script (cclosure, reduced)
    struct cclosure : ChunkHeader
    {
        void* m_function;          // 10
        void* m_env;               // 18
        void* m_name;              // 20
        int m_numUpvalues;         // 28
        HksObject m_upvalues[1];   // 30
    };

    // src: Havok Script (HksGlobal, reduced: the registry slot)
    struct HksGlobal
    {
        char m_memory[0x1c8];
        HksObject m_registry;      // 1c8
    };

    // src: Havok Script (CallStack)
    struct CallStack
    {
        void* m_records;           // 00
        void* m_lastrecord;        // 08
        void* m_current;           // 10
        void* m_current_lua_pc;    // 18
        void* m_hook_return_addr;  // 20
        int m_hook_level;          // 28
    };

    // src: Havok Script (ApiStack)
    struct ApiStack
    {
        HksObject* top;            // 00
        HksObject* base;           // 08
        HksObject* alloc_top;      // 10
        HksObject* bottom;         // 18
    };
}

    struct lua_State : hks::ChunkHeader
    {
        hks::HksGlobal* m_global;  // 10
        hks::CallStack m_callStack; // 18
        hks::ApiStack m_apistack;  // 48
        void* pending;             // 68
        HksObject globals;         // 70
        HksObject m_cEnv;          // 80
    };

    void* hksi_lua_touserdata(lua_State* s, int index)
    {
        const HksObject* o;
        if (index > LUA_REGISTRYINDEX)
        {
            if (index > 0)
            {
                o = s->m_apistack.base + index - 1;
                if (o >= s->m_apistack.top)
                    return 0;
            }
            else if (index < 0)
            {
                o = s->m_apistack.top + index;
                if (o < s->m_apistack.base)
                    return 0;
            }
            else
            {
                return 0;
            }
        }
        else if (index == LUA_REGISTRYINDEX)
        {
            o = &s->m_global->m_registry;
        }
        else if (index == LUA_GLOBALSINDEX)
        {
            o = &s->globals;
        }
        else if (index == LUA_ENVIRONINDEX)
        {
            void* pEnv = ((hks::cclosure*)s->m_apistack.base[-1].v)->m_env;
            s->m_cEnv.t = TTABLE;
            s->m_cEnv.v = pEnv;
            o = &s->m_cEnv;
        }
        else
        {
            hks::cclosure* pFunc = (hks::cclosure*)s->m_apistack.base[-1].v;
            o = &pFunc->m_upvalues[LUA_GLOBALSINDEX - 1 - index];
        }

        unsigned int type = o->t & 0xf;
        if (type == TUSERDATA)
            return ((hks::UserData*)o->v)->m_data;
        if (type == TLIGHTUSERDATA)
            return o->v;
        return 0;
    }
}
}   // namespace ns_hkbInternal_hksi_lua_touserdata

// @f4 0x141a5c000
namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_UpValue {
struct Obj
{
    void hkbInternal_hks_Visitor_pre_hkbInternal_hks_UpValue();
};

void Obj::hkbInternal_hks_Visitor_pre_hkbInternal_hks_UpValue()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_hkbInternal_hks_UpValue

// @f4 0x141a5c010
namespace ns_hkbInternal_hks_HksDynamicVector_iterator_prev_hkbScriptInternal {
struct BlockState_141a5c010 {
    int m_breakList;              // 00
    int m_hasUpvals;              // 04
    int m_isBreakable;            // 08
    unsigned short m_numActVars;  // 0c
};

struct Node {
    BlockState_141a5c010 m_items[16];  // 000
    BlockState_141a5c010* m_begin;     // 100
    Node* m_next;            // 108
    Node* m_prev;            // 110
};

struct Iterator {
    void* m_container;                // 00
    Node* m_iterNode;       // 08
    BlockState_141a5c010* m_iterPos;  // 10
    unsigned int m_index;             // 18
};

// src: PC_PDB_2019 0x141a5c010 (hkbInternal::hks::HksDynamicVector<CodeGenerator::BlockState,16,2>::iterator::prev)
// Steps back one element, to the last element of the previous node at a node's start; null past the beginning.
BlockState_141a5c010* hkbInternal_hks_HksDynamicVector_iterator_prev_hkbScriptInternal(Iterator* it)
{
    if (!it->m_iterPos) {
        return 0;
    }
    if (it->m_iterPos == it->m_iterNode->m_begin) {
        Node* prev = it->m_iterNode->m_prev;
        if (prev) {
            it->m_iterNode = prev;
            BlockState_141a5c010* last = prev->m_begin + 15;
            it->m_index--;
            it->m_iterPos = last;
        } else {
            it->m_iterNode = prev;
            it->m_iterPos = 0;
        }
    } else {
        it->m_index--;
        it->m_iterPos--;
    }
    return it->m_iterPos;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_iterator_prev_hkbScriptInternal

// @f4 0x141a5c070
namespace ns_hkbInternal_hks_HksDynamicVector_iterator_prev_hkbScriptInternal_2 {
namespace hkbInternal {
namespace hks {

class CodeGenerator {
public:
    class ExpDescription {
    public:
        uint8_t pad[112];
    };
};

template <typename T, int N1, int N2>
class HksDynamicVector {
public:
    struct Node {
        T m_elements[N1];
        T* m_begin;
        Node* m_next;
        Node* m_prev;
    };

    class iterator {
    public:
        T* prev();

        HksDynamicVector* m_container;
        Node* m_iterNode;
        T* m_iterPos;
        unsigned int m_index;
    };
};

// src: PC_PDB_2019 0x141a5c070
template <>
CodeGenerator::ExpDescription*
HksDynamicVector<CodeGenerator::ExpDescription, 4, 2>::iterator::prev() {
    if (!m_iterPos) {
        return nullptr;
    }
    if (m_iterPos == m_iterNode->m_begin) {
        Node* prevNode = m_iterNode->m_prev;
        if (prevNode) {
            m_iterNode = prevNode;
            m_iterPos = prevNode->m_begin + 3;
            --m_index;
        } else {
            m_iterNode = nullptr;
            m_iterPos = nullptr;
        }
    } else {
        --m_index;
        --m_iterPos;
    }
    return m_iterPos;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_HksDynamicVector_iterator_prev_hkbScriptInternal_2

// @f4 0x141a5c0d0
namespace ns_hkbInternal_hks_HksDynamicVector_iterator_prev_hkbScriptInternal_3 {
struct Node;

struct Container
{
    uint64_t unk00;
    Node* unk08;
    Node* current;
    int32_t index;
};

struct Node
{
    uint8_t unk0000[0x1e10];
    Node* owner;
    uint8_t unk1e18[0x7840 - 0x1e18];
    Node* first;
    uint8_t unk7848[0x7850 - 0x7848];
    Node* next;
};

Node* hkbInternal_hks_HksDynamicVector_iterator_prev_hkbScriptInternal_2(Container* container)
{
    Node* node = container->current;
    if (node == 0)
        return node;

    Node* owner = container->unk08;
    if (node == owner->first)
    {
        Node* next = owner->next;
        if (next != 0)
        {
            container->unk08 = next;
            Node* result = (Node*)((uint8_t*)next->first + 0x5a30);
            container->index--;
            container->current = result;
            return result;
        }
        container->unk08 = next;
        container->current = next;
        return next;
    }
    container->index--;
    Node* result = (Node*)((uint8_t*)node - 0x1e10);
    container->current = result;
    return result;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_iterator_prev_hkbScriptInternal_3

// @f4 0x141a5c130
namespace ns_hkbInternal_hks_HksDynamicVector_iterator_prev_hkbScriptInternal_4 {
// hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo* hkbInternal::hks::HksDynamicVector<TypeInfo,4,2>::iterator::prev()
// src: PC_PDB_2019 0x141a5c130
struct TypeInfo_141a5c130
{
    int m_type;
    const void* m_proto;
    int m_isStaticType;
};

struct Node
{
    char storage[0x60];
    TypeInfo_141a5c130* m_items;
    Node* m_next;
    Node* m_prev;
};

struct Iterator
{
    void* m_container;
    Node* m_iterNode;
    TypeInfo_141a5c130* m_iterPos;
    unsigned int m_index;
    TypeInfo_141a5c130* hkbInternal_hks_HksDynamicVector_iterator_prev_hkbScriptInternal_3();
};

TypeInfo_141a5c130* Iterator::hkbInternal_hks_HksDynamicVector_iterator_prev_hkbScriptInternal_3()
{
    if (!m_iterPos)
        return m_iterPos;
    if (m_iterPos == m_iterNode->m_items)
    {
        Node* p = m_iterNode->m_prev;
        if (p)
        {
            m_iterNode = p;
            TypeInfo_141a5c130* pos = p->m_items + 3;
            --m_index;
            m_iterPos = pos;
            return pos;
        }
        m_iterNode = p;
        m_iterPos = 0;
        return 0;
    }
    --m_index;
    return --m_iterPos;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_iterator_prev_hkbScriptInternal_4

// @f4 0x141a5c180
namespace ns_hkbInternal_hks_FrequencyProfiler_profile {
// src: PC_PDB_2019 0x141a5c180
namespace hkbInternal { struct HksObject; }
namespace hkbInternal { struct lua_State; }
namespace hkbInternal {
namespace hks {
class FrequencyProfiler {
public:
    virtual void profile(struct hkbInternal::lua_State *, struct hkbInternal::HksObject const *, struct hkbInternal::HksObject *, unsigned int);
};
}
}

void hkbInternal::hks::FrequencyProfiler::profile(struct hkbInternal::lua_State *, struct hkbInternal::HksObject const *, struct hkbInternal::HksObject *, unsigned int)
{
    ++*reinterpret_cast<__int64*>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x10);
}
}   // namespace ns_hkbInternal_hks_FrequencyProfiler_profile

// @f4 0x141a5c190
namespace ns_hkbInternal_hks_GettableProfiler_profile {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?profile@GettableProfiler@hks@hkbInternal@@UEAAXPEAUlua_State@3@PEBUHksObject@3@PEAU53@I@Z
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
	class GettableProfiler;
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
	class IProfiler;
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
	class IProfiler
	{
	public:
		virtual ~IProfiler();
		const char* m_opcodeName;
	};
}}
namespace hkbInternal { namespace hks {
	class GettableProfiler : public hkbInternal::hks::IProfiler
	{
	public:
		class NodeB;
		class NodeC;
		class NodeB
		{
		public:
			void inc(hkbInternal::lua_State * s, unsigned int b, bool hasMt, unsigned int c);
			hkbInternal::hks::GettableProfiler::NodeC* m_children[14];
			unsigned __int64 m_mtFreq[14];
		};
		virtual void profile(hkbInternal::lua_State * s, hkbInternal::HksObject const * consts, hkbInternal::HksObject * fp, unsigned int instruction);
		hkbInternal::hks::GettableProfiler::NodeB m_operandTypeFreq;
	};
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
	int hks_obj_getmetatable(hkbInternal::lua_State * s, hkbInternal::HksObject const * obj, hkbInternal::HksObject * ret);
}
namespace hkbInternal { namespace hks {
static inline int getMetatable(lua_State* s, int index)
{
    HksObject* top = s->m_apistack.top;
    HksObject* obj = top + index;
    if (obj >= s->m_apistack.base && hks_obj_getmetatable(s, obj, top))
    {
        s->m_apistack.top = top + 1;
        return 1;
    }
    return 0;
}

void GettableProfiler::profile(lua_State* s, const HksObject* consts, HksObject* fp, unsigned int instruction)
{
    bool hasMt = false;
    const HksObject& objB = fp[(instruction >> 17) & 0xff];
    unsigned int typeB1 = (objB.t & 0xf) + 1;
    HksObject* top = s->m_apistack.top;
    *top++ = objB;
    s->m_apistack.top = top;
    if (getMetatable(s, -1))
    {
        hasMt = true;
        s->m_apistack.top--;
    }
    int c = (instruction >> 8) & 0x1ff;
    const HksObject* objC = c >= 0x100 ? &consts[c & 0xff] : &fp[c];
    unsigned int typeC = objC->t & 0xf;
    m_operandTypeFreq.inc(s, typeB1, hasMt, typeC + 1);
}
}}
}   // namespace ns_hkbInternal_hks_GettableProfiler_profile

// @f4 0x141a5c280
namespace ns_hkbInternal_hks_HksDynamicVector_unsigned_int_256_2_push {
extern void hkbInternal_hks_HksDynamicVector_unsigned_int_256_2_increment(void);

int hkbInternal_hks_HksDynamicVector_unsigned_int_256_2_push(int64_t argument1,uint32_t *argument2)
{
  **(uint32_t **)(argument1 + 0x438) = *argument2;
  hkbInternal_hks_HksDynamicVector_unsigned_int_256_2_increment();
  return *(int *)(argument1 + 0x440) + -1;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_unsigned_int_256_2_push

// @f4 0x141a5c2b0
namespace ns_hkbInternal_hks_HksDynamicVector_hkbInternal_hks_Method_8_2_push {
extern void hkbInternal_hks_HksDynamicVector_hkbInternal_hks_Method_8_2_increment(void);

int hkbInternal_hks_HksDynamicVector_hkbInternal_hks_Method_8_2_push(int64_t argument1,uint64_t *argument2)
{
  **(uint64_t **)(argument1 + 0x78) = *argument2;
  hkbInternal_hks_HksDynamicVector_hkbInternal_hks_Method_8_2_increment();
  return *(int *)(argument1 + 0x80) + -1;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_hkbInternal_hks_Method_8_2_push

// @f4 0x141a5c2e0
namespace ns_hkbInternal_hks_HksDynamicVector_push_hkbInternal_hks_Preprocessor_Action {
extern void hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal(void);

int hkbInternal_hks_HksDynamicVector_push_hkbInternal_hks_Preprocessor_Action(int64_t argument1,uint64_t *argument2)
{
  uint64_t *value1;

  value1 = *(uint64_t **)(argument1 + 0x638);
  *value1 = *argument2;
  value1[1] = argument2[1];
  value1[2] = argument2[2];
  value1[3] = argument2[3];
  value1[4] = argument2[4];
  value1[5] = argument2[5];
  hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal();
  return *(int *)(argument1 + 0x640) + -1;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_push_hkbInternal_hks_Preprocessor_Action

// @f4 0x141a5c340
namespace ns_hkbInternal_hks_HksDynamicVector_hkbInternal_HksObject_32_2_push {
struct SourcePair {
    uint64_t first;
    uint64_t second;
};

struct OwnerObject {
    uint64_t unk00[71];
    SourcePair* destination;
    uint32_t count;
};

void hkbInternal_hks_HksDynamicVector_hkbInternal_HksObject_32_2_increment(OwnerObject* self);

uint32_t hkbInternal_hks_HksDynamicVector_hkbInternal_HksObject_32_2_push(OwnerObject* self, const SourcePair* source)
{
    SourcePair* destination = self->destination;
    destination->first = source->first;
    destination->second = source->second;
    hkbInternal_hks_HksDynamicVector_hkbInternal_HksObject_32_2_increment(self);
    return self->count - 1;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_hkbInternal_HksObject_32_2_push

// @f4 0x141a5c380
namespace ns_hkbInternal_hks_HksDynamicVector_push_hkbInternal_hks_CodeGenerator_ExpDescription {
extern void hkbInternal_hks_CodeGenerator_ExpDescription_operator_assign(uint64_t);
extern void hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal_6(uint64_t);

int hkbInternal_hks_HksDynamicVector_push_hkbInternal_hks_CodeGenerator_ExpDescription(int64_t argument1)
{
  hkbInternal_hks_CodeGenerator_ExpDescription_operator_assign((uint64_t)(*(uint64_t *)(argument1 + 0x1f8)));
  hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal_6((uint64_t)(argument1));
  return *(int *)(argument1 + 0x200) + -1;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_push_hkbInternal_hks_CodeGenerator_ExpDescription

// @f4 0x141a5c3b0
namespace ns_hkbInternal_hks_HksDynamicVector_push_hkbScriptInternal {
extern void hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal_11(void);

int hkbInternal_hks_HksDynamicVector_push_hkbScriptInternal(int64_t argument1,uint64_t *argument2)
{
  uint64_t *value1;

  value1 = *(uint64_t **)(argument1 + 0x98);
  *value1 = *argument2;
  value1[1] = argument2[1];
  value1[2] = argument2[2];
  hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal_11();
  return *(int *)(argument1 + 0xa0) + -1;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_push_hkbScriptInternal

// @f4 0x141a5c470
namespace ns_hkbInternal_hks_CallStack_pushRecord {
namespace hkbInternal {

struct lua_State;

namespace hks {

class CallStack
{
public:
    struct ActivationRecord
    {
        void* m_base;                   // 0x00
        const void* m_returnAddress;    // 0x08
        short m_tailCallDepth;          // 0x10
        short m_numVarargs;             // 0x12
        int m_numExpectedReturns;       // 0x14
    };

private:
    void grow(lua_State* s);
    ActivationRecord& pushRecord(lua_State* s);

    ActivationRecord* m_records;        // 0x00
    ActivationRecord* m_lastrecord;     // 0x08
    ActivationRecord* m_current;        // 0x10
};

// src: PC_PDB_2019 0x141a5c470
CallStack::ActivationRecord& CallStack::pushRecord(lua_State* s)
{
    ActivationRecord* next = m_current + 1;
    if (next == m_lastrecord)
    {
        grow(s);
        next = m_current + 1;
    }
    m_current = next;
    return *next;
}

} }
}   // namespace ns_hkbInternal_hks_CallStack_pushRecord

// @f4 0x141a5c4b0
namespace ns_hkbInternal_hks_GarbageCollector_pushVisitStack {
namespace hkbInternal {

struct lua_State;

namespace hks {

enum AllocTypes { ALLOC_RESUME_STACK = 0x17 };

class MemoryManager
{
public:
    void* allocateNoHeader(size_t size, AllocTypes type);
    void release(void* ptr, size_t size, AllocTypes type);
};

int OutOfMemoryError(lua_State* apState, size_t size);

union ResumeData_Entry
{
    char bytes[32];
};

} // namespace hks

struct lua_State
{
    char pad00[0x10];
    hks::MemoryManager* m_memory;       // 0x10
};

namespace hks {

class GarbageCollector
{
private:
    ResumeData_Entry* pushVisitStack(int numExtraElements);

    char pad00[0x48];
    lua_State* m_mainState;             // 0x48
    char pad50[8];
    MemoryManager* m_memory;            // 0x58
    char pad60[8];
    ResumeData_Entry* m_resumeData;     // 0x68
    int m_resumeSize;                   // 0x70
    int m_resumeCapacity;               // 0x74
};

// src: PC_PDB_2019 0x141a5c4b0
ResumeData_Entry* GarbageCollector::pushVisitStack(int numExtraElements)
{
    int oldSize = m_resumeSize;
    int oldCapacity = m_resumeCapacity;
    m_resumeSize = oldSize + numExtraElements;
    if (m_resumeSize > oldCapacity)
    {
        int newCapacity = m_resumeSize + 8;
        size_t newBytes = (size_t)newCapacity * sizeof(ResumeData_Entry);
        void* newData = m_memory->allocateNoHeader(newBytes, ALLOC_RESUME_STACK);
        while (!newData)
        {
            OutOfMemoryError(m_mainState, newBytes);
            newData = m_memory->allocateNoHeader(newBytes, ALLOC_RESUME_STACK);
        }
        memcpy(newData, m_resumeData, (size_t)oldSize * sizeof(ResumeData_Entry));
        m_mainState->m_memory->release(m_resumeData, (size_t)oldCapacity * sizeof(ResumeData_Entry), ALLOC_RESUME_STACK);
        m_resumeData = (ResumeData_Entry*)newData;
        m_resumeCapacity = newCapacity;
    }
    return m_resumeData + oldSize;
}

} }
}   // namespace ns_hkbInternal_hks_GarbageCollector_pushVisitStack

// @f4 0x141a5c5a0
namespace ns_hkbInternal_hks_Serializer_readInt {
struct Reader {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t* base;
    uint64_t limit;
    uint64_t position;
};

void hkbInternal_hks_Serializer_read(Reader* reader, uint32_t* out, uint32_t size);

uint32_t hkbInternal_hks_Serializer_readInt(Reader* reader)
{
    uint64_t position = reader->position;
    if (position + 4 <= reader->limit) {
        reader->position = position + 4;
        return *reinterpret_cast<uint32_t*>(reader->base + position);
    }

    uint32_t value;
    hkbInternal_hks_Serializer_read(reader, &value, 4);
    return value;
}
}   // namespace ns_hkbInternal_hks_Serializer_readInt

// @f4 0x141a5c5e0
namespace ns_hkbInternal_hks_Serializer_readKsSize {
// src: PC_PDB_2019 0x141a5c5e0

namespace hkbInternal {
struct lua_State;

namespace hks {

class Serializer {
    lua_State* m_state;
    void* m_reader;
    void* m_writer;
    void* m_readerData;
    void* m_writerData;
    unsigned __int64 m_reference;
    const char* m_buffer;
    unsigned __int64 m_bufferSize;
    unsigned __int64 m_bufferPos;

    void read(void* dst, unsigned __int64 size);
    unsigned __int64 readKsSize();
};

unsigned __int64 Serializer::readKsSize() {
    unsigned __int64 ret;
    if (m_bufferPos + sizeof(ret) <= m_bufferSize) {
        unsigned __int64 pos = m_bufferPos;
        m_bufferPos += sizeof(ret);
        ret = *reinterpret_cast<const unsigned __int64*>(m_buffer + pos);
    } else {
        read(&ret, sizeof(ret));
    }
    return ret;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_Serializer_readKsSize

// @f4 0x141a5c680
namespace ns_hkbInternal_hks_HksDynamicVector_reset_hkbScriptInternal {
// hkbInternal::hks::HksDynamicVector<CodeGenerator::NamePart, 4, 2>::reset
// src: PC_PDB_2019 0x141a5c680

namespace hkbInternal {

namespace hks {

enum AllocTypes { ALLOC_DYNAMIC_VECTOR = 0x21 };

class MemoryManager {
public:
    void release(void* ptr, size_t size, AllocTypes type);
};

}  // namespace hks

struct lua_State {
    void* m_pad00[2];             // 00
    hks::MemoryManager* m_memory;  // 10
};

namespace hks {

class CodeGenerator {
public:
    struct NamePart {
        void* m_data[2];
    };
};

template <typename T, unsigned int CHUNK_SIZE, unsigned int NUM_SPARE>
class HksDynamicVector {
public:
    struct Chunk {
        T m_data[CHUNK_SIZE];
        T* m_begin;
        Chunk* m_next;
        Chunk* m_prev;
    };

    void reset()
    {
        unsigned int numKept = 0;
        unsigned int i = 0;
        Chunk* chunk = m_first;
        while (chunk) {
            Chunk* current = chunk;
            chunk = chunk->m_next;
            if (i == NUM_SPARE - 1) {
                current->m_next = 0;
                numKept = i + 1;
            } else if (i >= NUM_SPARE) {
                m_L->m_memory->release(current, sizeof(Chunk), ALLOC_DYNAMIC_VECTOR);
            } else {
                ++numKept;
            }
            ++i;
        }
        m_current = &m_inlineChunk;
        m_size = 0;
        m_top = m_current->m_begin;
        m_last = 0;
        m_capacity = numKept * CHUNK_SIZE;
    }

    lua_State* m_L;
    Chunk m_inlineChunk;
    Chunk* m_first;
    Chunk* m_current;
    T* m_last;
    T* m_top;
    unsigned int m_size;
    unsigned int m_capacity;
};

typedef CodeGenerator::NamePart ElementType;
typedef HksDynamicVector<ElementType, 4, 2> VectorType;

template void VectorType::reset();

}  // namespace hks
}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_HksDynamicVector_reset_hkbScriptInternal

// @f4 0x141a5c740
namespace ns_hkbInternal_hks_HksDynamicVector_reset_hkbScriptInternal_2 {
struct Owner
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

struct Node
{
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
    Node* next;
};

struct Inner
{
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
};

struct Object
{
    Owner* unk00;
    Inner unk08;
    Node* listHead;
    void* unk88;
    void* unk90;
    void* unk98;
    uint32_t unkA0;
    uint32_t unkA4;
};

void hkbInternal_hks_MemoryManager_release(void* owner, Node* node, uint32_t first, uint32_t second);

void hkbInternal_hks_HksDynamicVector_reset(Object* object)
{
    Node* node = object->listHead;
    uint32_t count = 0;
    uint32_t index = 0;

    while (node != 0) {
        Node* current = node;
        node = node->next;
        if (index == 1) {
            current->next = 0;
            count = index + 1;
        } else if (index >= 2) {
            hkbInternal_hks_MemoryManager_release(object->unk00->unk10, current, 0x78, 0x21);
        } else {
            ++count;
        }
        ++index;
    }

    Inner* inner = &object->unk08;
    object->unk88 = inner;
    object->unkA0 = 0;
    object->unk98 = inner->unk60;
    object->unkA4 = count * 4;
    object->unk90 = 0;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_reset_hkbScriptInternal_2

// @f4 0x141a5c820
namespace ns_hkbInternal_hks_runProtected {
// src: PC_PDB_2019 0x141a5c820
namespace hkbInternal {

struct hksInstruction;

namespace hks {
struct CallSite
{
    jmp_buf m_jumpBuffer;
    CallSite* m_prev;
};
}

struct lua_State
{
    char pad[0x90];
    hks::CallSite* m_callsite;   // +0x90
    char pad98[0x2c];
    int m_errorStatus;           // +0xc4
};

namespace hks {

int runProtected(lua_State* s, void (*func)(lua_State*, void*, int, const hksInstruction*), void* arg, int numResults)
{
    CallSite callsite;
    callsite.m_prev = s->m_callsite;
    s->m_callsite = &callsite;
    int status = setjmp(callsite.m_jumpBuffer);
    if (status == 0)
        func(s, arg, numResults, 0);
    else
        s->m_errorStatus = 0;
    s->m_callsite = s->m_callsite->m_prev;
    return status;
}

}
}
}   // namespace ns_hkbInternal_hks_runProtected

// @f4 0x141a5ca60
namespace ns_hkbInternal_hks_StructInst_setHksObject {
struct Object
{
    uint8_t unk00[8];
    uint64_t value;
};

struct Source
{
    uint8_t unk00[0x11];
    uint8_t index;
};

struct Container
{
    uint8_t unk00[0x10];
    uint64_t slots[1];
};

struct Owner
{
    uint8_t unk00[0x10];
    uint8_t* inner;
};

void hkbInternal_hks_GarbageCollector_writeBarrier(void* target, void* self, void* source);

void hkbInternal_hks_StructInst_setHksObject(void* self, Owner* owner, Source* source, Object* entry)
{
    uint8_t index = source->index;
    uint8_t low = index & 7;
    uint64_t high = index & 0xFFFFFFFFFFFFFFF8;
    uint8_t tag = *(uint8_t*)entry & 0xF;
    *(uint8_t*)((uint8_t*)self + low + high * 8 + 0x10) = tag;

    uint8_t index2 = source->index;
    *(uint64_t*)((uint8_t*)self + index2 * 8 + 0x10) = entry->value;

    uint8_t* inner = owner->inner + 0x58;
    if (*(uint32_t*)(inner + 0x60) == 1)
        hkbInternal_hks_GarbageCollector_writeBarrier(inner, self, entry);
}
}   // namespace ns_hkbInternal_hks_StructInst_setHksObject

// @f4 0x141a5caf0
namespace ns_hkbInternal_hks_Preprocessor_PreprocessorStateProxy_setLexer {
// src: PC_PDB_2019 0x141a5caf0
namespace hkbInternal { namespace hks { class CompilerLexer; } }
namespace hkbInternal {
namespace hks {
class SimpleCompilerState {
public:
    virtual void setLexer(class hkbInternal::hks::CompilerLexer *);
};
}
}

void hkbInternal::hks::SimpleCompilerState::setLexer(class hkbInternal::hks::CompilerLexer * value)
{
    *reinterpret_cast<class hkbInternal::hks::CompilerLexer **>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x10) = value;
}
}   // namespace ns_hkbInternal_hks_Preprocessor_PreprocessorStateProxy_setLexer

// @f4 0x141a5cb00
namespace ns_hkbInternal_hks_SimpleCompilerState_setLexer {
struct Obj
{
    char pad[16];
    __int64 f;
    void hkbInternal_hks_SimpleCompilerState_setLexer(__int64 v);
};

void Obj::hkbInternal_hks_SimpleCompilerState_setLexer(__int64 v)
{
    f = v;
}
}   // namespace ns_hkbInternal_hks_SimpleCompilerState_setLexer

// @f4 0x141a5cb10
namespace ns_hkbInternal_hks_ChunkList_setList {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace hkbInternal {
namespace hks {

struct ChunkHeader
{
    uint8_t unknown000[0x8];
    uint64_t unknown008;
};

class ChunkList
{
public:
    ChunkHeader m_head;
};

}
}

void hkbInternal_hks_ChunkList_setList(hkbInternal::hks::ChunkList* object, hkbInternal::hks::ChunkList& other)
{
    object->m_head.unknown008 = other.m_head.unknown008;
    other.m_head.unknown008 = 0;
}
}   // namespace ns_hkbInternal_hks_ChunkList_setList

// @f4 0x141a5cb30
namespace ns_hkbInternal_hks_MemoryManager_setNewAllocations {
// src: PC_PDB_2019 0x141a5cb30  void hkbInternal::hks::MemoryManager::setNewAllocations(hkbInternal::hks::MemoryManager::ChunkColor color)
struct hkbInternal_hks_MemoryManager_setNewAllocations
{
    uint8_t pad0[0x10];   // 0x00
    int value;                // 0x10
    void set(int v);
};

void hkbInternal_hks_MemoryManager_setNewAllocations::set(int v)
{
    value = v;
}
}   // namespace ns_hkbInternal_hks_MemoryManager_setNewAllocations

// @f4 0x141a5cb40
namespace ns_hkbInternal_hks_Breakpoint_setNext {
struct Object;

struct Object
{
    uint8_t pad0[0x400];
    void* m400; // +0x400
};


void hkbInternal_hks_Breakpoint_setNext(Object* apArg1, void* apArg2)
{
    apArg1->m400 = apArg2;
}
}   // namespace ns_hkbInternal_hks_Breakpoint_setNext

// @f4 0x141a5cb50
namespace ns_hkbInternal_hks_ChunkHeader_setNext {
// src: PC_PDB_2019 0x141a5cb50
namespace hkbInternal {
namespace hks {
class ChunkHeader {
public:
    void setNext(class hkbInternal::hks::ChunkHeader *);
};
}
}

void hkbInternal::hks::ChunkHeader::setNext(class hkbInternal::hks::ChunkHeader * value)
{
    *reinterpret_cast<class hkbInternal::hks::ChunkHeader **>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x8) = value;
}
}   // namespace ns_hkbInternal_hks_ChunkHeader_setNext

// @f4 0x141a5cb60
namespace ns_hkbInternal_hks_Breakpoint_setNextInChain {
struct Object;

struct Object
{
    uint8_t pad0[0x408];
    void* m408; // +0x408
};


void hkbInternal_hks_Breakpoint_setNextInChain(Object* apArg1, void* apArg2)
{
    apArg1->m408 = apArg2;
}
}   // namespace ns_hkbInternal_hks_Breakpoint_setNextInChain

// @f4 0x141a5cb70
namespace ns_hkbInternal_hks_HashTable_setNextIterNode {
struct Container
{
    uint8_t unk00[0x1c];
    uint32_t count;
    void* data;
};

void hkbInternal_hks_HashTable_setNextIterNode(Container* container, void* pos, void* value)
{
    char* data = (char*)container->data;
    int64_t byteDiff = (char*)pos - data;
    int64_t index = byteDiff >> 5;
    index += (int64_t)(container->count + 1);
    char* dest = data - (index * 8);
    *(void**)(dest - 8) = value;
}
}   // namespace ns_hkbInternal_hks_HashTable_setNextIterNode

// @f4 0x141a5cb90
namespace ns_hkbInternal_hks_HashTable_setNextNodeInChain {
namespace hkbInternal { namespace hks {

struct HashTable
{
    struct Node
    {
        int m_unused;
    };
    void setNextNodeInChain(const Node* node, Node* next);
};

void HashTable::setNextNodeInChain(const Node* node, Node* next)
{
    char* base = *(char**)((char*)this + 0x20);
    __int64 index = ((__int64)(const char*)node - (__int64)base) >> 5;
    char* slot = base - (index * 8 + 8);
    *(Node**)slot = next;
}

} }
}   // namespace ns_hkbInternal_hks_HashTable_setNextNodeInChain

// @f4 0x141a5cbb0
namespace ns_hkbInternal_hks_CodeGenerator_ExpDescription_setNumericValue {
namespace hkbInternal {
namespace hks {
namespace CodeGenerator {

class ExpDescription {
public:
    int m_kind;       // ExpressionKind at offset 0
    int unk04;        // padding to align m_data at offset 8
    float m_number;   // unnamed m_data union at offset 8
    void setNumericValue(float number);
};

} // namespace CodeGenerator
} // namespace hks
} // namespace hkbInternal

// src: PC_PDB_2019 0x141a5cbb0
void hkbInternal::hks::CodeGenerator::ExpDescription::setNumericValue(float number)
{
    m_number = number;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_ExpDescription_setNumericValue

// @f4 0x141a5cbc0
namespace ns_hkbInternal_hks_Preprocessor_PreprocessorStateProxy_setOwner {
namespace hkbInternal { namespace hks {
class Preprocessor { public:
 class PreprocessorStateProxy { public:
  unsigned __int64 baseState[4]; Preprocessor* m_owner;
  void setOwner(Preprocessor* owner);
 };
};
// src: PC_PDB_2019 0x141a5cbc0
void Preprocessor::PreprocessorStateProxy::setOwner(Preprocessor* owner) { m_owner = owner; }
} }
}   // namespace ns_hkbInternal_hks_Preprocessor_PreprocessorStateProxy_setOwner

// @f4 0x141a5cbd0
namespace ns_hkbInternal_hks_GarbageCollector_setPause {
struct Object;

struct Object
{
    uint8_t pad0[0x110];
    int m110; // +0x110
};


int hkbInternal_hks_GarbageCollector_setPause(Object* apArg1, int apArg2)
{
    int value = apArg1->m110;
    apArg1->m110 = apArg2;
    return value;
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_setPause

// @f4 0x141a5cbe0
namespace ns_hkbInternal_hks_HashTable_setPrevIterNode {
struct Container
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t count;
    uint64_t* data;
};

void hkbInternal_hks_HashTable_setPrevIterNode(Container* container, uint64_t index, uint64_t value)
{
    uint64_t* data = container->data;
    int64_t delta = (int64_t)(index - (uint64_t)data) >> 5;
    uint64_t offset = (uint64_t)(container->count * 2 + 2) + (uint64_t)delta;
    data[-(int64_t)offset - 1] = value;
}
}   // namespace ns_hkbInternal_hks_HashTable_setPrevIterNode

// @f4 0x141a5cc10
namespace ns_hkbInternal_hks_CodeGenerator_ExpDescription_setProto {
struct Obj
{
    char pad[16];
    __int64 f;
};

void hkbInternal_hks_CodeGenerator_ExpDescription_setProto(Obj* p, __int64 v)
{
    p->f = v;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_ExpDescription_setProto

// @f4 0x141a5cc20
namespace ns_hkbInternal_hks_StructSlot_setProtoIndex {
// src: PC_PDB_2019 0x141a5cc20
namespace hkbInternal {
namespace hks {
class StructSlot {
public:
    void setProtoIndex(unsigned short);
};
}
}

void hkbInternal::hks::StructSlot::setProtoIndex(unsigned short value)
{
    *reinterpret_cast<unsigned short*>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x8) = value;
}
}   // namespace ns_hkbInternal_hks_StructSlot_setProtoIndex

// @f4 0x141a5cc30
namespace ns_hkbInternal_hks_CodeGenerator_setStateInterface {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};


void* hkbInternal_hks_CodeGenerator_setStateInterface(Object* apArg1, void* apArg2)
{
    void* value = apArg1->m20;
    apArg1->m20 = apArg2;
    return value;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_setStateInterface

// @f4 0x141a5cc40
namespace ns_hkbInternal_hks_CodeGenerator_ExpDescription_setStructIndex {
struct Pair
{
    uint64_t first;
    uint64_t second;
};

struct Target
{
    uint8_t unknown000[0x18];
    uint64_t first;
    uint64_t second;
};

void hkbInternal_hks_CodeGenerator_ExpDescription_setStructIndex(Target* object, const Pair* source)
{
    object->first = source->first;
    object->second = source->second;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_ExpDescription_setStructIndex

// @f4 0x141a5cc50
namespace ns_hkbInternal_hks_HashTable_Node_setValue {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace hkbInternal {

struct HksObject
{
    uint64_t unknown000;
    uint64_t unknown008;
};

namespace hks {

class HashTable
{
public:
    class Node
    {
    public:
        HksObject m_key;
        HksObject m_value;
    };
};

}

}

void hkbInternal_hks_HashTable_Node_setValue(hkbInternal::hks::HashTable::Node* object, const hkbInternal::HksObject reg)
{
    object->m_value.unknown000 = reg.unknown000;
    object->m_value.unknown008 = reg.unknown008;
}
}   // namespace ns_hkbInternal_hks_HashTable_Node_setValue

// @f4 0x141a5cc60
namespace ns_hkbInternal_hks_StructInst_setValue {
struct SlotTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t slots[1];
};

struct SlotIndex
{
    uint8_t unk00[0x11];
    uint8_t index;
};

void hkbInternal_hks_StructInst_setValue(SlotTable* table, SlotIndex* key, uint64_t value)
{
    table->slots[key->index] = value;
}
}   // namespace ns_hkbInternal_hks_StructInst_setValue

// @f4 0x141a5cc70
namespace ns_hkbInternal_hks_HashTable_Node_setValueObject {
// addr: 0x141a5cc70
// src: REASONED: copies the 16-byte pair a neighbour stores at +0x10; the address is
// unnamed in the symbol map.

struct Pair
{
    const void* pFirst;
    const void* pSecond;
};

struct Holder
{
    unsigned char m_reserved00[0x10];
    Pair m_value;
};

void hkbInternal_hks_HashTable_Node_setValueObject(Holder* self, const Pair& v)
{
    Pair tmp = v;
    self->m_value = tmp;
}
}   // namespace ns_hkbInternal_hks_HashTable_Node_setValueObject

// @f4 0x141a5cc80
namespace ns_hkbInternal_hks_StructInst_setValuePosOffset {
// An object holding a table of pointers at offset 0x10.
class PointerTable {
public:
    void hkbInternal_hks_StructInst_setValuePosOffset(unsigned int index, void* value);

    uint8_t unk00[0x10];
    void* entries[1];   // 10
};

// Stores the pointer in the given slot of the table.
void PointerTable::hkbInternal_hks_StructInst_setValuePosOffset(unsigned int index, void* value)
{
    entries[index] = value;
}
}   // namespace ns_hkbInternal_hks_StructInst_setValuePosOffset

// @f4 0x141a5cc90
namespace ns_hkbInternal_hks_StructInst_setValueType {
struct Slot {
    void* m_name;                       // +0x00
    unsigned short m_protoIndex;        // +0x08
    unsigned char m_type;               // +0x0A
    int m_specialSlot;                  // +0x0C
    unsigned char m_slotIndex;          // +0x10
    unsigned char m_slotPosIndex;       // +0x11
};

struct Inst {
    void* unk00;                        // +0x00
    void* unk08;                        // +0x08
    unsigned char m_slotStorage[128];   // +0x10
};

// src: PC_PDB_2019 0x141a5cc90
void hkbInternal_hks_StructInst_setValueType(Inst* self, Slot const* slot, int type)
{
    unsigned int pos = slot->m_slotPosIndex;
    unsigned long long low = pos & 7;
    unsigned long long high = pos & 0xfffffffffffffff8ULL;
    self->m_slotStorage[high * 8 + low] = (unsigned char)type;
}
}   // namespace ns_hkbInternal_hks_StructInst_setValueType

// @f4 0x141a5ccb0
namespace ns_hkbInternal_hks_StructInst_setValueTypePosOffset {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace hkbInternal
{
    enum HksObjectType
    {
    };

    namespace hks
    {
        struct ChunkHeader
        {
            uint8_t unknown000[0x10];
        };

        struct HksValue
        {
            uint8_t unknown000[8];
        };

        struct StructInst
        {
            ChunkHeader header;
            HksValue unknown010[2];
        };
    }
}

void hkbInternal_hks_StructInst_setValueTypePosOffset(hkbInternal::hks::StructInst* object, uint32_t offset, hkbInternal::HksObjectType type)
{
    uint64_t slot = offset & 7;
    uint64_t index = (uint64_t)offset & 0xfffffffffffffff8ULL;
    object->unknown010[index].unknown000[slot] = (uint8_t)type;
}
}   // namespace ns_hkbInternal_hks_StructInst_setValueTypePosOffset

// @f4 0x141a5ccd0
namespace ns_hkbInternal_hks_GenericChunkHeader_setWhite {
struct Obj { unsigned __int64 f; void hkbInternal_hks_GenericChunkHeader_setWhite(); };
void Obj::hkbInternal_hks_GenericChunkHeader_setWhite() { f &= ~1ull; }
}   // namespace ns_hkbInternal_hks_GenericChunkHeader_setWhite

// @f4 0x141a5cce0
namespace ns_hkbInternal_hks_settable_event {
namespace hkbInternal {

struct lua_State;
struct hksInstruction;

namespace hks {
struct HashTable;
struct StructInst;
}

union HksValue
{
    hks::HashTable* table;
    hks::StructInst* instance;
    uint64_t bits;
};

struct HksObject
{
    unsigned int t;
    HksValue v;
};

namespace hks {

struct HashTable
{
    void* nodes;
    uint32_t nodeCount;
    uint32_t nodeCapacity;
    HashTable* m_meta;

    void tableInsert(lua_State* state, const HksObject* key, const HksObject* value);
};

struct StructInst
{
    void* type;
    void* values;
    uint64_t fieldState;
    uint64_t objectState;
    HashTable* m_flags;

    void insert(lua_State* state, const HksObject* key, const HksObject* value);
};

enum HksType
{
    HKS_TYPE_TABLE = 5,
    HKS_TYPE_STRUCT = 12
};

inline unsigned int getType(HksObject object)
{
    return object.t & 0xf;
}

inline HashTable* getTable(HksObject object)
{
    return object.v.table;
}

inline StructInst* getStruct(HksObject object)
{
    return object.v.instance;
}

void settable_event_outofline(lua_State* s, HksObject table, const HksObject* key,
                             const HksObject* value, const hksInstruction* PC, unsigned int counter);

// src: PC_PDB_2019 0x141a5cce0
void settable_event(lua_State* s, HksObject table, const HksObject* key,
                   const HksObject* value, const hksInstruction* PC, unsigned int counter)
{
    if (getType(table) == HKS_TYPE_TABLE) {
        HashTable* hash = getTable(table);
        if (hash->m_meta == 0)
            return hash->tableInsert(s, key, value);
    } else if (getType(table) == HKS_TYPE_STRUCT) {
        StructInst* instance = getStruct(table);
        if (instance->m_flags == 0)
            return instance->insert(s, key, value);
    }
    settable_event_outofline(s, table, key, value, PC, counter);
}

}}
}   // namespace ns_hkbInternal_hks_settable_event

// @f4 0x141a5cd70
namespace ns_hkbInternal_hks_settable_event_number {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?settable_event_number@hks@hkbInternal@@YAXPEAUlua_State@2@UHksObject@2@MPEBU42@PEBUhksInstruction@2@I@Z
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
	struct hksInstruction
	{
		unsigned int code;
	};
}
namespace hkbInternal { namespace hks {
	struct HashTable : public hkbInternal::hks::ChunkHeader
	{
		class Node;
		void insertNumber(hkbInternal::lua_State * s, float key, hkbInternal::HksObject const * value);
		hkbInternal::hks::Metatable* m_meta;
		unsigned int m_version;
		unsigned int m_mask;
		hkbInternal::hks::HashTable::Node* m_hashPart;
		hkbInternal::HksObject* m_arrayPart;
		unsigned int m_arraySize;
		hkbInternal::hks::HashTable::Node* m_freeNode;
		hkbInternal::hks::HashTable::Node* m_lastNode;
	};
}}
namespace hkbInternal { namespace hks {
	class StructInst : public hkbInternal::hks::ChunkHeader
	{
	public:
		hkbInternal::hks::HashTable * ensureBackTableForNumberInsert(hkbInternal::lua_State * s, unsigned int arraySize, unsigned int hashSize, float key);
		hkbInternal::HksValue m_slotStorage[2];
	};
}}
namespace hkbInternal { namespace hks {
	struct Metatable
	{
	};
}}
namespace hkbInternal { namespace hks {
	void settable_event_number(hkbInternal::lua_State * s, hkbInternal::HksObject table, float key, hkbInternal::HksObject const * value, hkbInternal::hksInstruction const * PC, unsigned int counter);
}}
namespace hkbInternal { namespace hks {
	void settable_event_outofline_number(hkbInternal::lua_State * s, hkbInternal::HksObject table, float key, hkbInternal::HksObject const * value, hkbInternal::hksInstruction const * PC, unsigned int counter);
}}
namespace hkbInternal { namespace hks {
inline unsigned hksTypeOf(HksObject o) { return o.t & 0xf; }
inline HashTable* hksTableOf(HksObject o) { return o.v.table; }
inline StructInst* hksStructOf(HksObject o) { return o.v.tstruct; }
void settable_event_number(lua_State* s, HksObject table, float key, const HksObject* value, const hksInstruction* PC, unsigned int counter)
{
    if (hksTypeOf(table) == 5)
    {
        HashTable* t = hksTableOf(table);
        if (t->m_meta == 0)
        {
            t->insertNumber(s, key, value);
            return;
        }
    }
    else if (hksTypeOf(table) == 12)
    {
        StructInst* st = hksStructOf(table);
        if (st->m_slotStorage[2].ptr == 0)
        {
            HashTable* back = st->ensureBackTableForNumberInsert(s, 0, 0, key);
            back->insertNumber(s, key, value);
            return;
        }
    }
    settable_event_outofline_number(s, table, key, value, PC, counter);
}
}}
}   // namespace ns_hkbInternal_hks_settable_event_number

// @f4 0x141a5ce60
namespace ns_hkbInternal_hks_settable_event_string {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace hkbInternal {

struct lua_State;
struct hksInstruction;

namespace hks {
struct HashTable;
struct StructInst;
}

union HksValue
{
    hks::HashTable* table;
    hks::StructInst* instance;
    uint64_t bits;
};

struct HksObject
{
    unsigned int t;
    HksValue v;
};

namespace hks {

struct HashTable
{
    void* nodes;
    uint32_t nodeCount;
    uint32_t nodeCapacity;
    HashTable* m_meta;
};

struct StructInst
{
    void* type;
    void* values;
    uint64_t fieldState;
    uint64_t objectState;
    HashTable* m_flags;
};

enum HksType
{
    HKS_TYPE_TABLE = 5,
    HKS_TYPE_STRUCT = 12
};

inline unsigned int getType(HksObject object)
{
    return object.t & 0xf;
}

inline HashTable* getTable(HksObject object)
{
    return object.v.table;
}

inline StructInst* getStruct(HksObject object)
{
    return object.v.instance;
}

void hkbInternal_hks_HashTable_insertString(HashTable* hash, lua_State* state, const HksObject* key, const HksObject* value);
void hkbInternal_hks_StructInst_insertString(StructInst* instance, lua_State* state, const HksObject* key, const HksObject* value);
void settable_event_outofline_string(lua_State* s, HksObject table, const HksObject* key,
                   const HksObject* value, const hksInstruction* PC, unsigned int counter);

// src: PC_PDB_2019 0x141a5ce60
void settable_event(lua_State* s, HksObject table, const HksObject* key,
                   const HksObject* value, const hksInstruction* PC, unsigned int counter)
{
    if (getType(table) == HKS_TYPE_TABLE) {
        HashTable* hash = getTable(table);
        if (hash->m_meta == 0)
            return hkbInternal_hks_HashTable_insertString(hash, s, key, value);
    } else if (getType(table) == HKS_TYPE_STRUCT) {
        StructInst* instance = getStruct(table);
        if (instance->m_flags == 0)
            return hkbInternal_hks_StructInst_insertString(instance, s, key, value);
    }
    settable_event_outofline_string(s, table, key, value, PC, counter);
}

}}
}   // namespace ns_hkbInternal_hks_settable_event_string

// @f4 0x141a5cf10
namespace ns_hkbInternal_hks_Preprocessor_PreprocessorStateProxy_signalError_char {
typedef uint64_t (*Callback0R)(void);
extern void hkbInternal_hks_SimpleCompilerState_signalError_char_hkbInternal_hks_CompilerToken(uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_Preprocessor_PreprocessorStateProxy_signalError_char(int64_t *argument1,uint64_t argument2)
{
  uint64_t value1;

  value1 = ((Callback0R)(*(uint64_t *)(*argument1 + 0x38)))();
  hkbInternal_hks_SimpleCompilerState_signalError_char_hkbInternal_hks_CompilerToken((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(value1));
  return;
}
}   // namespace ns_hkbInternal_hks_Preprocessor_PreprocessorStateProxy_signalError_char

// @f4 0x141a5cf40
namespace ns_hkbInternal_hks_Preprocessor_PreprocessorStateProxy_signalError_char_hkbInternal_hks_CompilerToken {
void hkbInternal_hks_SimpleCompilerState_signalError_char_hkbInternal_hks_CompilerToken();

void hkbInternal_hks_Preprocessor_PreprocessorStateProxy_signalError_char_hkbInternal_hks_CompilerToken(void)
{
    hkbInternal_hks_SimpleCompilerState_signalError_char_hkbInternal_hks_CompilerToken();
    return;
}
}   // namespace ns_hkbInternal_hks_Preprocessor_PreprocessorStateProxy_signalError_char_hkbInternal_hks_CompilerToken

// @f4 0x141a5cf50
namespace ns_sinh {
void sinhf_2();

void sinh(void)
{
    sinhf_2();
    return;
}
}   // namespace ns_sinh

// @f4 0x141a5cf60
namespace ns_hkbInternal_hks_ApiStack_size {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

int64_t hkbInternal_hks_ApiStack_size(UnkObject* obj)
{
    return (int64_t)(obj->unk10 - obj->unk18) >> 4;
}
}   // namespace ns_hkbInternal_hks_ApiStack_size

// @f4 0x141a5cf70
namespace ns_hkbInternal_hks_Method_sizeofDebugInfo {
namespace hkbInternal { namespace hks {

struct Method
{
    struct DebugInfo
    {
        int m_first;
        int m_field8;
        int m_fieldC;
        int m_field10;
        int m_field14;
        int m_field18;
        int m_field1C;
        int m_field20;
        int m_field24;
        int m_field28;
        int m_field2C;
        int m_field30;
        int m_field34;
        int m_field38;
        int m_field3C;
    };
    static unsigned __int64 sizeofDebugInfo(const DebugInfo* info);
};

unsigned __int64 Method::sizeofDebugInfo(const DebugInfo* info)
{
    unsigned __int64 a = (unsigned int)info->m_fieldC;
    unsigned __int64 b = (unsigned int)info->m_field1C;
    unsigned __int64 c = (unsigned int)info->m_field3C;
    return (a + 2 * (b + 2 * c) + 0x12) * 4;
}

} }
}   // namespace ns_hkbInternal_hks_Method_sizeofDebugInfo

// @f4 0x141a5cf90
namespace ns_hkbInternal_hks_StructUtil_slotIndexToPosIndex {
// addr: 0x141a5cf90
// src: reasoned name
int64_t hkbInternal_hks_StructUtil_slotIndexToPosIndex(uint32_t value)
{
    uint64_t r8 = value;
    uint64_t rcx = value;
    uint64_t rdx;
    _umul128(r8, 0x2492492492492493ull, &rdx);
    rcx -= rdx;
    rcx >>= 1;
    rcx += rdx;
    rcx >>= 2;
    uint64_t rax = rcx * 7;
    r8 -= rax;
    rax = (rcx << 3) + 1;
    return rax + r8;
}
}   // namespace ns_hkbInternal_hks_StructUtil_slotIndexToPosIndex

// @f4 0x141a5cfd0
namespace ns_hkbInternal_hks_stateCheckStack {
struct Container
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
    uint64_t data;
    uint64_t unk50;
    uint64_t end;
};

bool hkbInternal_hks_stateCheckStack(Container* self, int index)
{
    uint64_t address = (uint64_t)(int64_t)index * 16 + self->data;
    return address > self->end;
}
}   // namespace ns_hkbInternal_hks_stateCheckStack

// @f4 0x141a5cff0
namespace ns_hkbInternal_hks_stateCheckStackPtr {
struct Object;

struct Object
{
    uint8_t pad0[0x58];
    void* m58; // +0x58
};


bool hkbInternal_hks_stateCheckStackPtr(Object* apArg1, void* apArg2)
{
    return (apArg2 > apArg1->m58);
}
}   // namespace ns_hkbInternal_hks_stateCheckStackPtr
