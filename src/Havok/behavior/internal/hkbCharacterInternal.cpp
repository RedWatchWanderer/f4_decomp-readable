// Functions of Havok/behavior/internal/hkbCharacterInternal in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <cstdint>
#include "shared/Scratch.h"
#include "layout/hkStringPtr.h"
#include "layout/hkbCharacter.h"

// @f4 0x14198c900  Havok/behavior/internal/hkbCharacterInternal.cpp:57
namespace ns_hkbCharacter_clearLuaState {
struct hkbCharacter;

struct hkbCharacter
{
    uint8_t pad0[0xc0];
    void* m_characterLuaState; // +0xc0
    void clearLuaState();
};

void hkbLuaBase_closeLua(void*);

void hkbCharacter::clearLuaState()
{
    if (m_characterLuaState != 0)
    {
        hkbLuaBase_closeLua(m_characterLuaState);
    }
    m_characterLuaState = 0;
}
}   // namespace ns_hkbCharacter_clearLuaState

// @f4 0x14198cba0  Havok/behavior/internal/hkbCharacterInternal.cpp:190
namespace ns_hkbCharacter_rebuildLuaScripts {
struct Object;
struct LocalObject;
struct Outer;

struct hkbContext
{
    uint8_t data[0x58];
};

struct hkbWorld
{
    uint8_t unk00[0xf0];
    uint64_t m_attachmentManager;
    uint64_t m_physicsInterface;
};

struct hkbBehaviorGraph
{
    virtual void unk00();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void collectBindables();
    virtual void copyVariablesToMembers();
    virtual void copyVariableToEnable();
    virtual void activate(void* context);
    virtual void update();
    virtual void handleEvent();
    virtual void deactivate(void* context);
    uint8_t pad08[0x1a2];
    uint8_t m_isActive;
};

struct hkbCharacter
{
    uint8_t unk00[0x80];
    hkbBehaviorGraph* m_behaviorGraph;
    uint8_t unk88[0x18];
    hkbWorld* m_world;
    uint8_t unka8[0x18];
    uint64_t m_characterLuaState;
    void rebuildLuaScripts();
};

void hkbContext_ctor_hkbCharacter(hkbContext* context, hkbCharacter* task, uint64_t arg3, uint64_t arg4);
void hkbContext_dtor(hkbContext* context);
bool hkbCharacter_isLuaDebuggerConnected(LocalObject*);
void hkbCharacter_disconnectLuaDebugger(Object*);
void hkbCharacter_clearLuaState(hkbCharacter* task);
uint64_t hkbLuaBase_initLua();
void hkbCharacter_initScriptFiles(hkbCharacter* task);
bool hkbCharacter_connectLuaDebugger(Outer*);

void hkbCharacter::rebuildLuaScripts()
{
    if (m_characterLuaState == 0)
        return;

    hkbContext context;

    uint64_t arg3 = 0;
    uint64_t arg4 = 0;
    hkbWorld* source = this->m_world;
    if (source != 0) {
        arg4 = source->m_attachmentManager;
        arg3 = source->m_physicsInterface;
    }
    hkbContext_ctor_hkbCharacter(&context, this, arg3, arg4);

    bool flag;
    hkbBehaviorGraph* listener = this->m_behaviorGraph;
    if (listener != 0 && listener->m_isActive != 0) {
        flag = true;
        listener->deactivate(&context);
    } else {
        flag = false;
    }

    bool changed = hkbCharacter_isLuaDebuggerConnected(reinterpret_cast<LocalObject*>(this));
    hkbCharacter_disconnectLuaDebugger(reinterpret_cast<Object*>(this));
    hkbCharacter_clearLuaState(this);
    m_characterLuaState = hkbLuaBase_initLua();
    hkbCharacter_initScriptFiles(this);

    if (changed)
        hkbCharacter_connectLuaDebugger(reinterpret_cast<Outer*>(this));

    if (flag)
        this->m_behaviorGraph->activate(&context);

    hkbContext_dtor(&context);
}
}   // namespace ns_hkbCharacter_rebuildLuaScripts

// @f4 0x14198cca0  Havok/behavior/internal/hkbCharacterInternal.cpp:160
namespace ns_hkbCharacter_connectLuaDebugger {
struct hkbWorld
{
    uint8_t unk00[0x11c];
    uint32_t m_scriptDebuggerPort;
};

struct hkbCharacter
{
    uint8_t unk00[0xa0];
    hkbWorld* m_world;
    uint8_t unkA8[0x18];
    void* m_characterLuaState;
    bool connectLuaDebugger();
};

bool hkbLuaBase_initDebugger(void* target, uint32_t value);

bool hkbCharacter::connectLuaDebugger()
{
    void* target = this->m_characterLuaState;
    if (target)
    {
        hkbWorld* inner = this->m_world;
        uint32_t value = inner ? inner->m_scriptDebuggerPort : 0xffffffff;
        return hkbLuaBase_initDebugger(target, value);
    }
    return false;
}
}   // namespace ns_hkbCharacter_connectLuaDebugger

// @f4 0x14198cce0  Havok/behavior/internal/hkbCharacterInternal.cpp:172
namespace ns_hkbCharacter_disconnectLuaDebugger {
struct hkbCharacter {
    char pad00[0xc0];
    void* m_characterLuaState;
    void disconnectLuaDebugger();
};

void hkbLuaBase_closeLuaDebugger(hkbCharacter* object);

void hkbCharacter::disconnectLuaDebugger()
{
    hkbCharacter* target = (hkbCharacter*)m_characterLuaState;
    if (target != 0)
        hkbLuaBase_closeLuaDebugger(target);
}
}   // namespace ns_hkbCharacter_disconnectLuaDebugger

// @f4 0x14198cd00  Havok/behavior/internal/hkbCharacterInternal.cpp:180
namespace ns_hkbCharacter_isLuaDebuggerConnected {
struct hkbCharacter {
    char pad00[0xc0];
    void* m_characterLuaState;
    bool isLuaDebuggerConnected() const;
};

bool hkbLuaBase_isLuaDebuggerConnected(void* target);

bool hkbCharacter::isLuaDebuggerConnected() const
{
    void* target = m_characterLuaState;
    if (target != 0)
        return hkbLuaBase_isLuaDebuggerConnected(target);
    return false;
}
}   // namespace ns_hkbCharacter_isLuaDebuggerConnected

// @f4 0x14198cd20  Havok/behavior/internal/hkbCharacterInternal.cpp:291
extern void hkStringPtr_ctor(uint64_t);
extern void hkStringPtr_ctor_char(uint64_t, uint64_t);
extern void hkStringPtr_ctor_2(uint64_t, uint64_t);
extern void hkStringPtr_dtor(uint64_t);
extern uint64_t hkbLuaBase_getFileInfoFromFunction(uint64_t, uint64_t, uint64_t);

uint64_t hkbCharacter_getFilenameFromFunction(layout::hkbCharacter* argument1,uint64_t argument2,layout::hkStringPtr* argument3)
{
  int fileInfoFromFunction;
  uint8_t buffer18 [16];

  if (argument1->m_characterLuaState != 0) {
    hkStringPtr_ctor((uint64_t)(buffer18));
    fileInfoFromFunction = (int)hkbLuaBase_getFileInfoFromFunction((uint64_t)(argument1->m_characterLuaState), (uint64_t)(reinterpret_cast<uint64_t>(argument3->m_stringAndFlag) & 0xfffffffffffffffe), (uint64_t)(buffer18));
    if (fileInfoFromFunction != 0) {
      hkStringPtr_ctor_2((uint64_t)(argument2), (uint64_t)(buffer18));
      hkStringPtr_dtor((uint64_t)(buffer18));
      return argument2;
    }
    hkStringPtr_dtor((uint64_t)(buffer18));
  }
  hkStringPtr_ctor_char((uint64_t)(argument2), (uint64_t)(""));
  return argument2;
}

// @f4 0x14198cdd0  Havok/behavior/internal/hkbCharacterInternal.cpp:307
namespace ns_hkbCharacter_getLineNumberFromFunction {
struct hkbCharacter {
    uint8_t unk00[0xc0];
    void* m_characterLuaState;
    int getLineNumberFromFunction(layout::hkStringPtr* keyPtr);
};

struct hkbLuaBase_LuaFileInfo {
    uint8_t unk00[8];
    uint32_t m_lineNumber;
};

void hkStringPtr_ctor(hkbLuaBase_LuaFileInfo* result);
void hkStringPtr_dtor(hkbLuaBase_LuaFileInfo* result);
int hkbLuaBase_getFileInfoFromFunction(void* container, uint64_t key, hkbLuaBase_LuaFileInfo* result);

int hkbCharacter::getLineNumberFromFunction(layout::hkStringPtr* functionName)
{
    if (m_characterLuaState == 0)
        return -1;

    hkbLuaBase_LuaFileInfo nativeResultFileInfo;
    hkStringPtr_ctor(&nativeResultFileInfo);

    uint64_t key = reinterpret_cast<uint64_t>(functionName->m_stringAndFlag) & 0xfffffffffffffffe;
    if (hkbLuaBase_getFileInfoFromFunction(m_characterLuaState, key, &nativeResultFileInfo))
    {
        uint32_t value = nativeResultFileInfo.m_lineNumber;
        hkStringPtr_dtor(&nativeResultFileInfo);
        return (int)value;
    }

    hkStringPtr_dtor(&nativeResultFileInfo);
    return -1;
}
}   // namespace ns_hkbCharacter_getLineNumberFromFunction

// @f4 0x14198d0e0  Havok/behavior/internal/hkbCharacterInternal.cpp:22
namespace ns_hkbCharacter_activateInternal {
class hkbContext;
struct LookupResult;

struct hkbCharacter
{
    uint8_t unk00[0x78];
    void* m_setup;
    uint8_t unk80[0x8];
    void* m_projectData;
    uint8_t unk90[0x30];
    uint64_t m_characterLuaState;
    void activateInternal(void* argument);
};

struct ChainA
{
    uint8_t unk00[0x40];
    void* next;
};

struct ChainB
{
    uint8_t unk00[0xb0];
    void* next;
};

struct ChainC
{
    uint8_t unk00[0xc0];
    uint64_t taggedValue;
};

struct ChainD
{
    uint8_t unk00[0x20];
    void* next;
};

struct ChainE
{
    uint8_t unk00[0x68];
    uint64_t taggedValue;
};

struct EventData
{
    uint64_t first;
    uint64_t second;
    uint8_t unk10[0x28];
    uint32_t code;
    uint64_t third;
    uint8_t unk48[0x8];
};


void hkbCharacter_initializeLua(hkbCharacter* source, void* argument);
void hkbLuaBase_LuaOptions_ctor(EventData* data, void* argument);
uint64_t* hkbCharacter_getName(hkbCharacter* source, Scratch* scratch);
void hkStringPtr_dtor(LookupResult*);
void hkbLuaBase_callLua(EventData* data, uint32_t first, uint32_t second);

void hkbCharacter::activateInternal(void* context)
{
    hkbCharacter_initializeLua(this, context);
    if (m_characterLuaState == 0)
        return;

    EventData options;
    hkbLuaBase_LuaOptions_ctor(&options, context);

    uint64_t first = ((ChainC*)((ChainB*)((ChainA*)m_setup)->next)->next)->taggedValue;
    options.first = first & ~1ULL;

    ChainE* chain = (ChainE*)((ChainD*)m_projectData)->next;
    Scratch scratch;
    uint64_t second = chain->taggedValue;
    options.code = 0x7344ee80;
    options.second = second & ~1ULL;

    uint64_t* result = hkbCharacter_getName(this, &scratch);
    options.third = *result & ~1ULL;

    hkStringPtr_dtor((LookupResult*)&scratch);
    hkbLuaBase_callLua(&options, 0, 0);
}
}   // namespace ns_hkbCharacter_activateInternal

// @f4 0x14198d1a0  Havok/behavior/internal/hkbCharacterInternal.cpp:40
class hkbContext;
class hkbEvent;
class hkbGeneratorOutput;
class hkbLuaBase {
public:
    class LuaOptions {
    public:
        const char *m_script, *m_rootPath;
        const hkbContext *m_context;
        hkbGeneratorOutput *m_output;
        const hkbEvent *m_event;
        void *m_queryInterface;
        float m_timestep;
        int m_refId;
        unsigned m_internalData;
        const char *m_callerName;
        LuaOptions(const hkbContext *);
    };
    static int callLua(const LuaOptions *, bool, bool *);
};
struct hkbCharacterStringDataX { char pad[0xc8]; hkStringPtr m_luaScriptOnCharacterDeactivated; };
struct hkbCharacterDataX { char pad[0xb0]; hkbCharacterStringDataX *m_stringData; };
struct hkbCharacterSetupX { char pad[0x40]; hkbCharacterDataX *m_data; };
struct hkbRoot2X { char pad[0x68]; hkStringPtr m_scriptsPath; };
struct hkbBehaviorGraphX { char pad[0x20]; hkbRoot2X *m_stringData; };
class hkbCharacter {
public:
    char pad0[0x78];
    hkbCharacterSetupX *m_setup;
    char pad1[0x8];
    hkbBehaviorGraphX *m_graph;
    char pad2[0x30];
    void *m_world;
    hkStringPtr getName() const;
    void deactivateInternal(const hkbContext *context);
};

// src: PC_PDB_2019 0x14198d1a0
void hkbCharacter::deactivateInternal(const hkbContext *context)
{
    if (m_world) {
        hkbLuaBase::LuaOptions options(context);
        options.m_script = m_setup->m_data->m_stringData->m_luaScriptOnCharacterDeactivated.cString();
        options.m_rootPath = m_graph->m_stringData->m_scriptsPath.cString();
        options.m_internalData = 0x7344ee80;
        options.m_callerName = getName().cString();
        hkbLuaBase::callLua(&options, false, 0);
    }
}

// @f4 0x14198d250  Havok/behavior/internal/hkbCharacterInternal.cpp:67
struct Element {
    uint8_t unk00[0x28];
    void* unk28;
    uint8_t unk30[0x48 - 0x30];
};

struct ElementOwner {
    Element* m_data;
    int32_t m_size;
};

struct Checkable {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual bool unk28();
};

bool hkbCharacter_hasScriptConditional(ElementOwner* owner)
{
    if (owner == 0)
        return false;

    int index = 0;
    if (owner->m_size > 0)
    {
        do
        {
            Checkable* item = (Checkable*)owner->m_data[index].unk28;
            if (item != 0 && item->unk28())
                return true;
            ++index;
        } while (index < owner->m_size);
    }
    return false;
}

// @f4 0x14198d2d0
void hkStringPtr_ctor(void*);

void* hkbLuaBase_LuaFileInfo_ctor(void* apArg1)
{
    hkStringPtr_ctor(apArg1);
    return apArg1;
}

// @f4 0x14198d340  Havok/common/base/container/stringmap/hkstringmap.h:75
extern uint64_t hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_findKey(uint64_t, uint64_t);
extern void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(uint64_t, uint64_t, uint64_t);

uint64_t hkStringMap_hasKey(uint64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint64_t findKey;

  findKey = hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_findKey((uint64_t)(argument1), (uint64_t)(argument3));
  hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(findKey));
  return argument2;
}
