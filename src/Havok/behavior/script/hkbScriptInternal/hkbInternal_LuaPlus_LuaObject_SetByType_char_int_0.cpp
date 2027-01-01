#include "f4_common.h"
#include <string.h>

namespace hkbInternal {

struct HksObject {
    uint32_t t;
    uint32_t pad;
    union {
        uint64_t u64;
        float number;
    } v;
};

struct lua_State;

namespace hks {
struct CallStack {
    void growApiStack(lua_State* s, int n);
};
}

struct lua_State {
    uint64_t m_flags;
    uint64_t m_next;
    uint64_t m_global;
    hks::CallStack m_callStack;
    uint64_t m_callStack_m_lastrecord;
    uint64_t m_callStack_m_current;
    uint64_t m_callStack_m_current_lua_pc;
    uint64_t m_callStack_m_hook_return_addr;
    uint64_t unk40;
    HksObject* m_apistack_top;
    uint64_t m_apistack_base;
    HksObject* m_apistack_alloc_top;
};

void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);
void hks_obj_settable(lua_State* s, const HksObject* t, const HksObject* k, const HksObject* v);

namespace LuaPlus {

class LuaState {
public:
    lua_State m_state;
};

class LuaObject {
public:
    LuaState* m_state;
    HksObject m_object;
    LuaObject* m_next;
    LuaObject* m_prev;

    template <typename KeyType, typename ValType, int Raw>
    void SetByType(KeyType const key, ValType val);
};

// src: PC_PDB_2019 0x141a44b00
template <>
void LuaObject::SetByType<const char*, const int, 0>(const char* const key, const int val) {
    lua_State* L = &m_state->m_state;
    if (L->m_apistack_top + 3 > L->m_apistack_alloc_top) {
        L->m_callStack.growApiStack(L, 3);
    }

    HksObject* obj = L->m_apistack_top;
    *obj = m_object;
    L->m_apistack_top = obj + 1;

    if (!key) {
        HksObject* nilObj = L->m_apistack_top;
        nilObj->t = 0;
        L->m_apistack_top = nilObj + 1;
    } else {
        hksi_lua_pushlstring(L, key, strlen(key));
    }

    HksObject* top = L->m_apistack_top;
    top->t = 3;
    top->v.number = static_cast<float>(val);
    L->m_apistack_top = top + 1;

    HksObject* curTop = L->m_apistack_top;
    hks_obj_settable(L, curTop - 3, curTop - 2, curTop - 1);
    L->m_apistack_top -= 3;
}

}
}
