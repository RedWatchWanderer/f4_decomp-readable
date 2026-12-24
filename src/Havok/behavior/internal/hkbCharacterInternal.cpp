// Functions of Havok/behavior/internal/hkbCharacterInternal in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x14198c900
namespace ns_hkbCharacter_clearLuaState {
struct Object;

struct Object
{
    uint8_t pad0[0xc0];
    void* mc0; // +0xc0
};

void hkbLuaBase_closeLua(void*);

void hkbCharacter_clearLuaState(Object* apArg1)
{
    if (apArg1->mc0 != 0)
    {
        hkbLuaBase_closeLua(apArg1->mc0);
    }
    apArg1->mc0 = 0;
}
}   // namespace ns_hkbCharacter_clearLuaState

// @f4 0x14198cba0
namespace ns_hkbCharacter_rebuildLuaScripts {
struct Object_14198cce0;
struct Object_14198cd00;
struct Outer;

struct Context
{
    uint8_t data[0x58];
};

struct Source
{
    uint8_t unk00[0xf0];
    uint64_t field_f0;
    uint64_t field_f8;
};

struct Interface
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38(void* context);
    virtual void unk40();
    virtual void unk48();
    virtual void unk50(void* context);
    uint8_t pad08[0x1a2];
    uint8_t flag1aa;
};

struct Task
{
    uint8_t unk00[0x80];
    Interface* listener;
    uint8_t unk88[0x18];
    Source* source;
    uint8_t unka8[0x18];
    uint64_t handle;
};

void hkbContext_ctor_hkbCharacter_hkbPhysicsInterface_hkbAttachmentManager(Context* context, Task* task, uint64_t arg3, uint64_t arg4);
void hkbContext_dtor(Context* context);
bool hkbCharacter_isLuaDebuggerConnected(Object_14198cd00*);
void hkbCharacter_disconnectLuaDebugger(Object_14198cce0*);
void hkbCharacter_clearLuaState(Task* task);
uint64_t hkbLuaBase_initLua();
void hkbCharacter_initScriptFiles(Task* task);
bool hkbCharacter_connectLuaDebugger(Outer*);

void hkbCharacter_rebuildLuaScripts(Task* task)
{
    if (task->handle == 0)
        return;

    Context context;

    uint64_t arg3 = 0;
    uint64_t arg4 = 0;
    Source* source = task->source;
    if (source != 0) {
        arg4 = source->field_f0;
        arg3 = source->field_f8;
    }
    hkbContext_ctor_hkbCharacter_hkbPhysicsInterface_hkbAttachmentManager(&context, task, arg3, arg4);

    bool flag;
    Interface* listener = task->listener;
    if (listener != 0 && listener->flag1aa != 0) {
        flag = true;
        listener->unk50(&context);
    } else {
        flag = false;
    }

    bool changed = hkbCharacter_isLuaDebuggerConnected(reinterpret_cast<Object_14198cd00*>(task));
    hkbCharacter_disconnectLuaDebugger(reinterpret_cast<Object_14198cce0*>(task));
    hkbCharacter_clearLuaState(task);
    task->handle = hkbLuaBase_initLua();
    hkbCharacter_initScriptFiles(task);

    if (changed)
        hkbCharacter_connectLuaDebugger(reinterpret_cast<Outer*>(task));

    if (flag)
        task->listener->unk38(&context);

    hkbContext_dtor(&context);
}
}   // namespace ns_hkbCharacter_rebuildLuaScripts

// @f4 0x14198cca0
namespace ns_hkbCharacter_connectLuaDebugger {
struct Inner
{
    uint8_t unk00[0x11c];
    uint32_t value;
};

struct Outer
{
    uint8_t unk00[0xa0];
    Inner* inner;
    uint8_t unkA8[0x18];
    void* target;
};

bool hkbLuaBase_initDebugger(void* target, uint32_t value);

bool hkbCharacter_connectLuaDebugger(Outer* obj)
{
    void* target = obj->target;
    if (target)
    {
        Inner* inner = obj->inner;
        uint32_t value = inner ? inner->value : 0xffffffff;
        return hkbLuaBase_initDebugger(target, value);
    }
    return false;
}
}   // namespace ns_hkbCharacter_connectLuaDebugger

// @f4 0x14198cce0
namespace ns_hkbCharacter_disconnectLuaDebugger {
struct Object_14198cce0 {
    char pad00[0xc0];
    void* pTarget;
};

void hkbLuaBase_closeLuaDebugger(Object_14198cce0* object);

void hkbCharacter_disconnectLuaDebugger(Object_14198cce0* object)
{
    Object_14198cce0* target = (Object_14198cce0*)object->pTarget;
    if (target != 0)
        hkbLuaBase_closeLuaDebugger(target);
}
}   // namespace ns_hkbCharacter_disconnectLuaDebugger

// @f4 0x14198cd00
namespace ns_hkbCharacter_isLuaDebuggerConnected {
struct Object_14198cd00 {
    char pad00[0xc0];
    void* pTarget;
};

bool hkbLuaBase_isLuaDebuggerConnected(void* target);

bool hkbCharacter_isLuaDebuggerConnected(Object_14198cd00* object)
{
    void* target = object->pTarget;
    if (target != 0)
        return hkbLuaBase_isLuaDebuggerConnected(target);
    return false;
}
}   // namespace ns_hkbCharacter_isLuaDebuggerConnected

// @f4 0x14198cd20
namespace ns_hkbCharacter_getFilenameFromFunction {
extern uint8_t string_2[];
extern void hkStringPtr_ctor_void(uint64_t);
extern void hkStringPtr_ctor_char(uint64_t, uint64_t);
extern void hkStringPtr_ctor_hkStringPtr(uint64_t, uint64_t);
extern void hkStringPtr_dtor(uint64_t);
extern uint64_t hkbLuaBase_getFileInfoFromFunction(uint64_t, uint64_t, uint64_t);

uint64_t hkbCharacter_getFilenameFromFunction(int64_t argument1,uint64_t argument2,uint64_t *argument3)
{
  int value1;
  uint8_t buffer18 [16];

  if (*(int64_t *)(argument1 + 0xc0) != 0) {
    hkStringPtr_ctor_void((uint64_t)(buffer18));
    value1 = (int)hkbLuaBase_getFileInfoFromFunction((uint64_t)(*(uint64_t *)(argument1 + 0xc0)), (uint64_t)(*argument3 & 0xfffffffffffffffe), (uint64_t)(buffer18));
    if (value1 != 0) {
      hkStringPtr_ctor_hkStringPtr((uint64_t)(argument2), (uint64_t)(buffer18));
      hkStringPtr_dtor((uint64_t)(buffer18));
      return argument2;
    }
    hkStringPtr_dtor((uint64_t)(buffer18));
  }
  hkStringPtr_ctor_char((uint64_t)(argument2), (uint64_t)(string_2));
  return argument2;
}
}   // namespace ns_hkbCharacter_getFilenameFromFunction

// @f4 0x14198cdd0
namespace ns_hkbCharacter_getLineNumberFromFunction {
struct LookupContext {
    uint8_t unk00[0xc0];
    void* container;
};

struct LookupResult {
    uint8_t unk00[8];
    uint32_t value08;
};

void hkStringPtr_ctor_void(LookupResult* result);
void hkStringPtr_dtor(LookupResult* result);
int hkbLuaBase_getFileInfoFromFunction(void* container, uint64_t key, LookupResult* result);

int hkbCharacter_getLineNumberFromFunction(LookupContext* context, uint64_t* keyPtr)
{
    if (context->container == 0)
        return -1;

    LookupResult result;
    hkStringPtr_ctor_void(&result);

    uint64_t key = *keyPtr & 0xfffffffffffffffe;
    if (hkbLuaBase_getFileInfoFromFunction(context->container, key, &result))
    {
        uint32_t value = result.value08;
        hkStringPtr_dtor(&result);
        return (int)value;
    }

    hkStringPtr_dtor(&result);
    return -1;
}
}   // namespace ns_hkbCharacter_getLineNumberFromFunction
