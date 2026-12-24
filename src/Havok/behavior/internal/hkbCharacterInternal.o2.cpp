// Functions of Havok/behavior/internal/hkbCharacterInternal in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x14198d0e0
namespace ns_hkbCharacter_activateInternal {
struct LookupResult;

struct Object
{
    uint8_t unk00[0x78];
    void* linkA;
    uint8_t unk80[0x8];
    void* linkB;
    uint8_t unk90[0x30];
    uint64_t active;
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

struct Scratch
{
    uint64_t result;
};

void hkbCharacter_initializeLua(Object* source, void* argument);
void hkbLuaBase_LuaOptions_ctor_hkbContext(EventData* data, void* argument);
uint64_t* hkbCharacter_getName(Object* source, Scratch* scratch);
void hkStringPtr_dtor(LookupResult*);
void hkbLuaBase_callLua(EventData* data, uint32_t first, uint32_t second);

void hkbCharacter_activateInternal(Object* source, void* argument)
{
    hkbCharacter_initializeLua(source, argument);
    if (source->active == 0)
        return;

    EventData data;
    hkbLuaBase_LuaOptions_ctor_hkbContext(&data, argument);

    uint64_t first = ((ChainC*)((ChainB*)((ChainA*)source->linkA)->next)->next)->taggedValue;
    data.first = first & ~1ULL;

    ChainE* chain = (ChainE*)((ChainD*)source->linkB)->next;
    Scratch scratch;
    uint64_t second = chain->taggedValue;
    data.code = 0x7344ee80;
    data.second = second & ~1ULL;

    uint64_t* result = hkbCharacter_getName(source, &scratch);
    data.third = *result & ~1ULL;

    hkStringPtr_dtor((LookupResult*)&scratch);
    hkbLuaBase_callLua(&data, 0, 0);
}
}   // namespace ns_hkbCharacter_activateInternal

// @f4 0x14198d1a0
namespace ns_hkbCharacter_deactivateInternal {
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
struct hkbCharacterStringDataX { char pad[0xc8]; hkStringPtr m_script; };
struct hkbCharacterDataX { char pad[0xb0]; hkbCharacterStringDataX *m_stringData; };
struct hkbCharacterSetupX { char pad[0x40]; hkbCharacterDataX *m_data; };
struct hkbRoot2X { char pad[0x68]; hkStringPtr m_root; };
struct hkbBehaviorGraphX { char pad[0x20]; hkbRoot2X *m_next; };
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
        options.m_script = m_setup->m_data->m_stringData->m_script.cString();
        options.m_rootPath = m_graph->m_next->m_root.cString();
        options.m_internalData = 0x7344ee80;
        options.m_callerName = getName().cString();
        hkbLuaBase::callLua(&options, false, 0);
    }
}
}   // namespace ns_hkbCharacter_deactivateInternal

// @f4 0x14198d250
namespace ns_hkbCharacter_hasScriptConditional {
struct Element {
    uint8_t unk00[0x28];
    void* unk28;
    uint8_t unk30[0x48 - 0x30];
};

struct ElementOwner {
    Element* items;
    int32_t count;
};

struct Checkable {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual bool unk28();
};

bool hkbCharacter_hasScriptConditional_hkbCharacterInternal(ElementOwner* owner)
{
    if (owner == 0)
        return false;

    int index = 0;
    if (owner->count > 0)
    {
        do
        {
            Checkable* item = (Checkable*)owner->items[index].unk28;
            if (item != 0 && item->unk28())
                return true;
            ++index;
        } while (index < owner->count);
    }
    return false;
}
}   // namespace ns_hkbCharacter_hasScriptConditional

// @f4 0x14198d2d0
namespace ns_hkbLuaBase_LuaFileInfo_ctor {
void hkStringPtr_ctor_void(void*);

void* hkbLuaBase_LuaFileInfo_ctor(void* apArg1)
{
    hkStringPtr_ctor_void(apArg1);
    return apArg1;
}
}   // namespace ns_hkbLuaBase_LuaFileInfo_ctor

// @f4 0x14198d340
namespace ns_hkStringMap_hasKey {
extern uint64_t hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_findKey(uint64_t, uint64_t);
extern void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(uint64_t, uint64_t, uint64_t);

uint64_t hkStringMap_hasKey(uint64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint64_t value1;

  value1 = hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_findKey((uint64_t)(argument1), (uint64_t)(argument3));
  hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(value1));
  return argument2;
}
}   // namespace ns_hkStringMap_hasKey
