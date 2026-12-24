// Functions of Havok/behavior/utilities/visualdebugger/client/hkbBehaviorClient in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x141f44000
namespace ns_hkbBehaviorClient_pauseAll {
struct StackObj20
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern unsigned char hkbSimulationControlCommand_vftable[];
void hkRemoteObjectClientSideListener_sendObject(void*, void*);

void hkbBehaviorClient_pauseAll(Object* apArg1)
{
    StackObj20 tmp;
    tmp.m8 = 0xffff0001;
    tmp.m10 = 1;
    tmp.m0 = hkbSimulationControlCommand_vftable;
    hkRemoteObjectClientSideListener_sendObject(&apArg1->m10, &tmp);
}
}   // namespace ns_hkbBehaviorClient_pauseAll

// @f4 0x141f44040
namespace ns_hkbBehaviorClient_stopAll {
struct StackObj20
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern unsigned char hkbSimulationControlCommand_vftable[];
void hkRemoteObjectClientSideListener_sendObject(void*, void*);

void hkbBehaviorClient_stopAll(Object* apArg1)
{
    StackObj20 tmp;
    tmp.m8 = 0xffff0001;
    tmp.m10 = 3;
    tmp.m0 = hkbSimulationControlCommand_vftable;
    hkRemoteObjectClientSideListener_sendObject(&apArg1->m10, &tmp);
}
}   // namespace ns_hkbBehaviorClient_stopAll

// @f4 0x141f44090
namespace ns_hkbBehaviorClient_accumulateMotionAll {
struct StackObj20
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern unsigned char hkbSimulationControlCommand_vftable[];
void hkRemoteObjectClientSideListener_sendObject(void*, void*);

void hkbBehaviorClient_accumulateMotionAll(Object* apArg1, unsigned char apArg2)
{
    StackObj20 tmp;
    tmp.m0 = hkbSimulationControlCommand_vftable;
    tmp.m8 = 0xffff0001;
    tmp.m10 = (apArg2 == 0) + 4;
    hkRemoteObjectClientSideListener_sendObject(&apArg1->m10, &tmp);
}
}   // namespace ns_hkbBehaviorClient_accumulateMotionAll

// @f4 0x141f440f0
namespace ns_hkbBehaviorClient_enqueueEvent {
struct StackObj20
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    unsigned char m18; // +0x18
    uint8_t pad19[0x3];
    int m1c; // +0x1c
};

struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern unsigned char hkbRaiseEventCommand_vftable[];
void hkRemoteObjectClientSideListener_sendObject(void*, void*, Object*);

void hkbBehaviorClient_enqueueEvent(Object2* apArg1, void* apArg2, Object* apArg3)
{
    StackObj20 tmp;
    tmp.m10 = apArg2;
    tmp.m0 = hkbRaiseEventCommand_vftable;
    int value = apArg3->m0;
    tmp.m8 = 0xffff0001;
    tmp.m18 = 0;
    tmp.m1c = value;
    hkRemoteObjectClientSideListener_sendObject(&apArg1->m10, &tmp, apArg3);
}
}   // namespace ns_hkbBehaviorClient_enqueueEvent

// @f4 0x141f44140
namespace ns_hkbBehaviorClient_enqueueEventForAll {
struct StackObj20
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    unsigned char m18; // +0x18
    uint8_t pad19[0x3];
    int m1c; // +0x1c
};

struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object2
{
    int m0; // +0x0
};

extern unsigned char hkbRaiseEventCommand_vftable[];
void hkRemoteObjectClientSideListener_sendObject(void*, void*);

void hkbBehaviorClient_enqueueEventForAll(Object* apArg1, Object2* apArg2)
{
    StackObj20 tmp;
    tmp.m8 = 0xffff0001;
    tmp.m0 = hkbRaiseEventCommand_vftable;
    int value = apArg2->m0;
    tmp.m10 = 0;
    tmp.m18 = 1;
    tmp.m1c = value;
    hkRemoteObjectClientSideListener_sendObject(&apArg1->m10, &tmp);
}
}   // namespace ns_hkbBehaviorClient_enqueueEventForAll

// @f4 0x141f441b0
namespace ns_hkbBehaviorClient_getVariableIdFromName {
struct hkbNameArrayData {
    char pad[0x30];
    hkStringPtr* m_data;
    int m_size;
};
struct hkbCharacterDataHolder {
    char pad[0x68];
    hkbNameArrayData* m_data;
};
class hkbClientCharacterState {
public:
    char pad[0xa0];
    hkbCharacterDataHolder* m_holder;
};
class hkbBehaviorClient {
public:
    hkbClientCharacterState* getCharacterStateById(hkUint64 id) const;
    int getVariableIdFromName(hkUint64 characterId, const char* variableName) const;
};

struct NamePtr {
    hkUint64 m_stringAndFlag;
    const char* cString() const { return (const char*)(m_stringAndFlag & ~(hkUint64)1); }
};

static inline int namesCompare(const char* a, const char* b)
{
    if (a) {
        if (!b) return 1;
        return hkString::strCmp(a, b);
    }
    return b ? -1 : 0;
}

// src: PC_PDB_2019 0x141f441b0
int hkbBehaviorClient::getVariableIdFromName(hkUint64 characterId, const char* variableName) const
{
    hkbClientCharacterState* state = getCharacterStateById(characterId);
    if (!state || !state->m_holder) return -1;
    for (int i = 0; i < state->m_holder->m_data->m_size; ++i) {
        const NamePtr* names = (const NamePtr*)state->m_holder->m_data->m_data;
        if (namesCompare(names[i].cString(), variableName) == 0) return i;
    }
    return -1;
}
}   // namespace ns_hkbBehaviorClient_getVariableIdFromName

// @f4 0x141f44300
namespace ns_hkbBehaviorClient_setVariableValueWordForAll {
struct CommandBuffer;
struct CommandData;

struct StringHolder
{
    void* unk00;
};

struct Object
{
    void* vtable;
    uint32_t flags;
    uint32_t unk0c;
    uint64_t unk10;
    StringHolder variableName;
    uint32_t value;
    uint32_t unk24;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t flag;
    uint8_t unk41;
};

struct Target
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t field10;
};

extern uint8_t hkbSetWordVariableCommand_vftable;

void hkStringPtr_ctor_void(StringHolder* holder);
void hkStringPtr_operator_assign_char(StringHolder* holder, void* name);
void hkStringPtr_dtor(void*);
void hkRemoteObjectClientSideListener_sendObject(CommandBuffer*,CommandData*);

void hkbBehaviorClient_setVariableValueWordForAll(Target* target, void* name, const uint32_t* value, uint32_t flag)
{
    Object command;
    command.vtable = &hkbSetWordVariableCommand_vftable;
    command.flags = 0xffff0001;
    hkStringPtr_ctor_void(&command.variableName);
    command.unk10 = 0;
    command.unk41 = 1;
    hkStringPtr_operator_assign_char(&command.variableName, name);
    command.value = *value;
    command.flag = (uint8_t)flag;
    hkRemoteObjectClientSideListener_sendObject((CommandBuffer*)&target->field10, (CommandData*)&command);
    hkStringPtr_dtor((void*)&command.variableName);
}
}   // namespace ns_hkbBehaviorClient_setVariableValueWordForAll

// @f4 0x141f443a0
namespace ns_hkbBehaviorClient_setVariableValueQuad {
struct CommandBuffer;
struct CommandData;
struct StringHolder;

extern uint8_t hkbSetWordVariableCommand_vftable;

struct Target
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct Sub
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct Object
{
    void* vtable;
    uint32_t flags;
    uint32_t unk0c;
    void* variable;
    Sub sub;
    __m128 data;
    uint8_t flag40;
    uint8_t flag41;

    Object() : vtable(reinterpret_cast<uint8_t*>(&hkbSetWordVariableCommand_vftable)), flags(0xffff0001) {}
};
void hkStringPtr_ctor_void(StringHolder*);
void hkStringPtr_operator_assign_char(StringHolder*, void*);
void hkStringPtr_dtor(void*);
void hkRemoteObjectClientSideListener_sendObject(CommandBuffer*, CommandData*);

void hkbBehaviorClient_setVariableValueQuad(Target* target, void* variable, void* context, const __m128* data, uint8_t flag)
{
    Object command;
    hkStringPtr_ctor_void(reinterpret_cast<StringHolder*>(&command.sub));
    command.variable = variable;
    command.flag41 = 0;
    hkStringPtr_operator_assign_char(reinterpret_cast<StringHolder*>(&command.sub), context);
    command.data = *data;
    command.flag40 = flag;
    hkRemoteObjectClientSideListener_sendObject(reinterpret_cast<CommandBuffer*>(&target->unk10), reinterpret_cast<CommandData*>(&command));
    hkStringPtr_dtor(&command.sub);
}
}   // namespace ns_hkbBehaviorClient_setVariableValueQuad

// @f4 0x141f449a0
namespace ns_hkbBehaviorClient_setLocalTimeOfClipGenerator {
struct CommandBuffer
{
    uint64_t unk00;
    uint64_t unk08;
};

struct CommandData
{
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    void* generator;
    float time;
    uint16_t clipIndex;
    uint16_t unk1e;
};

extern void* hkbSetLocalTimeOfClipGeneratorCommand_vftable;

void hkRemoteObjectClientSideListener_sendObject(CommandBuffer* buffer, CommandData* data);

void hkbBehaviorClient_setLocalTimeOfClipGenerator(CommandBuffer* buffer, void* generator, uint16_t clipIndex, float time)
{
    CommandData data;
    data.vtable = &hkbSetLocalTimeOfClipGeneratorCommand_vftable;
    data.unk08 = 0xffff0001;
    data.generator = generator;
    data.time = time;
    data.clipIndex = clipIndex;
    hkRemoteObjectClientSideListener_sendObject(buffer + 1, &data);
}
}   // namespace ns_hkbBehaviorClient_setLocalTimeOfClipGenerator

// @f4 0x141f449f0
namespace ns_hkbBehaviorClient_setNodeProperty {
// src: PC_PDB_2019 0x141f449f0 (hkbBehaviorClient::setNodeProperty, 2019 development symbols).
// src: executable data/rtti: 0x142e66958 (command vftable), 0x142ea27c0 ("m_"), 0x14382a4c8 (temp allocator).
extern "C" char hkbSetNodePropertyCommand_vftable[];
extern "C" const char string_2345[];
extern "C" void hkStringPtr_ctor_void(void* self);
extern "C" void hkStringPtr_dtor(void* self);
extern "C" void hkStringPtr_operator_assign_char(void* self, char const* text);
extern "C" void hkStringBuf_ctor_char(void* self, char const* text);
extern "C" unsigned int hkStringBuf_startsWith(void* self, char const* prefix);
extern "C" void hkStringBuf_chompStart(void* self, int count);
extern "C" void hkRemoteObjectClientSideListener_sendObject(void* self, void* object);

class hkbVariableValue {
public:
    int m_value;
};

struct StringBufStorage {
    char* m_data;
    int m_size;
    int m_capacityAndFlags;
    unsigned char m_inline[0x80];
};

struct TempAllocatorVTable {
    void* reserved[4];
    void (*bufFree)(void* self, void* block, int size);
};

struct TempAllocatorObject {
    TempAllocatorVTable* vtable;
};

extern "C" TempAllocatorObject hkContainerTempAllocator_s_alloc;

struct CommandStorage {
    void* m_vtable;
    unsigned int m_refCount;
    unsigned __int64 m_characterId;
    void* m_nodeName;
    void* m_propertyName;
    int m_propertyValue;
};

struct ListenerSlot {
    unsigned char m_unused;
};

class hkbBehaviorClient {
public:
    // src: PC_PDB_2019 0x141f449f0
    void setNodeProperty(unsigned __int64 characterId, char const* nodeName, char const* propertyName, hkbVariableValue propertyValue);

private:
    unsigned char m_padding[0x10];
    ListenerSlot m_listener;
};

void hkbBehaviorClient::setNodeProperty(unsigned __int64 characterId, char const* nodeName, char const* propertyName, hkbVariableValue propertyValue)
{
    CommandStorage cmd;
    cmd.m_vtable = hkbSetNodePropertyCommand_vftable;
    cmd.m_refCount = 0xffff0001u;

    StringBufStorage trimmedPropertyName;
    hkStringPtr_ctor_void(&cmd.m_nodeName);
    hkStringPtr_ctor_void(&cmd.m_propertyName);
    hkStringBuf_ctor_char(&trimmedPropertyName, propertyName);
    if (hkStringBuf_startsWith(&trimmedPropertyName, string_2345))
        hkStringBuf_chompStart(&trimmedPropertyName, 2);

    cmd.m_characterId = characterId;
    hkStringPtr_operator_assign_char(&cmd.m_nodeName, nodeName);
    hkStringPtr_operator_assign_char(&cmd.m_propertyName, trimmedPropertyName.m_data);
    int trimmedCapacity = trimmedPropertyName.m_capacityAndFlags;
    cmd.m_propertyValue = propertyValue.m_value;
    trimmedPropertyName.m_size = 0;
    if (trimmedCapacity >= 0)
        hkContainerTempAllocator_s_alloc.vtable->bufFree(&hkContainerTempAllocator_s_alloc, trimmedPropertyName.m_data, trimmedCapacity & 0x3fffffff);

    hkRemoteObjectClientSideListener_sendObject(&m_listener, &cmd);
    hkStringPtr_dtor(&cmd.m_propertyName);
    hkStringPtr_dtor(&cmd.m_nodeName);
}
}   // namespace ns_hkbBehaviorClient_setNodeProperty

// @f4 0x141f44b10
namespace ns_hkbBehaviorClient_addListener {
struct PtrArray {
    void** data;
    uint32_t size;
    uint32_t capacity;
};

struct PtrArrayOwner {
    uint8_t unk00[0x30];
    PtrArray array;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, PtrArray* array, uint32_t allocatorTag);

void hkbBehaviorClient_addListener(PtrArrayOwner* owner, void* value)
{
    PtrArray* array = &owner->array;

    if (array->size == (array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 8);

    array->data[(int64_t)(int32_t)array->size] = value;
    array->size++;
}
}   // namespace ns_hkbBehaviorClient_addListener

// @f4 0x141f44be0
namespace ns_hkbBehaviorClient_getCharacterStateByIndex {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkbClientCharacterState;

class hkbBehaviorClient
{
public:
    hkbClientCharacterState* hkbBehaviorClient_getCharacterStateByIndex(int index) const;

    uint8_t unknown000[0x20];
    hkbClientCharacterState** characterStates;
    int characterStateCount;
};

hkbClientCharacterState* hkbBehaviorClient::hkbBehaviorClient_getCharacterStateByIndex(int index) const
{
    if (characterStateCount > index)
        return characterStates[index];
    return nullptr;
}
}   // namespace ns_hkbBehaviorClient_getCharacterStateByIndex

// @f4 0x141f44c00
namespace ns_hkbBehaviorClient_getCharacterStateById {
struct Object {
    uint8_t unk00[0x70];
    void* key;
};

struct Table {
    uint8_t unk00[0x20];
    Object** entries;
    int32_t count;
};

Object* hkbBehaviorClient_getCharacterStateById(Table* table, void* key)
{
    int64_t count = table->count;
    int32_t index = 0;
    int64_t i = 0;
    if (count > 0)
    {
        Object** entry = table->entries;
        do
        {
            if ((*entry)->key == key)
                return table->entries[index];
            ++i;
            ++index;
            ++entry;
        } while (i < count);
    }
    return 0;
}
}   // namespace ns_hkbBehaviorClient_getCharacterStateById

// @f4 0x141f44c40
namespace ns_hkbBehaviorClient_clearCharacters {
struct HkRefObject {
    void* vtable;
    uint32_t refCount;
    uint32_t reserved;
};

struct HkCharacter {
    void* vtable;
    uint32_t refCount;
    uint32_t reserved;
    unsigned char pad[0x70 - 0x10];
    uint64_t characterId;
    uint64_t selectedId;
};

struct HkListener {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void characterRemoved(void* client, uint64_t id, uint64_t selected) = 0;
    virtual void slot3() = 0;
};

class hkbBehaviorClient {
public:
    void clearCharacters();
private:
    unsigned char base[0x20];
    HkCharacter** m_characters;
    int m_charCount;
    int m_charCapacity;
    HkListener** m_listeners;
    int m_listenerCount;
    int m_listenerCapacity;
    unsigned char tail[0x88 - 0x40];
};

// src: PC_PDB_2019 0x141f44c40
void hkbBehaviorClient::clearCharacters()
{
    const intptr_t numCharacters = m_charCount;
    intptr_t i;
    int j;
    HkCharacter* character;
    HkListener* listener;

    for (i = 0; i < numCharacters; ++i) {
        character = m_characters[i];
        int* const countPtr = &m_listenerCount;
        for (j = 0; j < *countPtr; ++j) {
            listener = m_listeners[j];
            listener->characterRemoved(this, character->characterId, character->selectedId & ~1ull);
        }
    }

    HkCharacter** const slots = m_characters;
    const int lastIndex = m_charCount - 1;
    intptr_t k = lastIndex;
    for (; k >= 0; --k) {
        HkCharacter** const slot = &slots[k];
        character = *slot;
        if (character != nullptr && *(uint16_t*)((char*)character + 0xA) != 0) {
            uint32_t oldValue;
            uint32_t newValue;
            do {
                oldValue = *(uint32_t*)&character->refCount;
                newValue = (oldValue & 0xFFFF0000u) | ((oldValue - 1u) & 0xFFFFu);
            } while ((uint32_t)_InterlockedCompareExchange((long*)&character->refCount,
                                                          (long)newValue, (long)oldValue) != oldValue);
            if ((uint16_t)newValue == 0) {
                void** vtable = *(void***)character;
                ((void (*)(void*))vtable[3])(character);
            }
        }
        *slot = nullptr;
    }
    m_charCount = 0;
}
}   // namespace ns_hkbBehaviorClient_clearCharacters

// @f4 0x141f44d60
namespace ns_hkbBehaviorClient_showCharacter {
struct CommandBuffer;
struct CommandData;

struct CharacterControlCommand_141f44d60 {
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
};

struct ControlCommandSource_141f44d60 {
    char unk00[16];
    uint64_t unk10;
};

struct CommandDescriptor_141f44d60 {
    void* vtable;
    int32_t type;
    void* target;
    bool enabled;
};

extern uint8_t hkbCharacterControlCommand_vftable;
void hkRemoteObjectClientSideListener_sendObject(CommandBuffer*,CommandData*);

void hkbBehaviorClient_showCharacter(ControlCommandSource_141f44d60* source, void* out)
{
    CommandDescriptor_141f44d60 descriptor;
    descriptor.vtable = &hkbCharacterControlCommand_vftable;
    descriptor.type = -65535;
    descriptor.target = out;
    descriptor.enabled = true;
    hkRemoteObjectClientSideListener_sendObject((CommandBuffer*)&source->unk10, (CommandData*)&descriptor);
}
}   // namespace ns_hkbBehaviorClient_showCharacter

// @f4 0x141f44da0
namespace ns_hkbBehaviorClient_hideCharacter {
struct CommandBuffer;
struct CommandData;

struct CommandObject {
    char pad00[0x10];
    void* unk10;
};

extern uint8_t hkbCharacterControlCommand_vftable;
void hkRemoteObjectClientSideListener_sendObject(CommandBuffer*,CommandData*);

void hkbBehaviorClient_hideCharacter(CommandObject* obj, void* arg)
{
    struct Local {
        void* vtable;
        uint32_t field08;
        uint32_t field0c;
        void* arg;
        uint8_t field18;
    } local;

    local.vtable = &hkbCharacterControlCommand_vftable;
    local.field08 = 0xffff0001;
    local.arg = arg;
    local.field18 = 0;

    void* target = (char*)obj + 0x10;
    hkRemoteObjectClientSideListener_sendObject((CommandBuffer*)target, (CommandData*)&local);
}
}   // namespace ns_hkbBehaviorClient_hideCharacter

// @f4 0x141f44de0
namespace ns_hkbBehaviorClient_selectCharacter {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkReferencedObject
{
public:
    virtual void unknown000();
};

class hkbSetSelectedCharacterCommand : public hkReferencedObject
{
public:
    uint32_t unknown008;
    uint8_t unknown00c[0x4];
    uint64_t characterId;
};

class hkRemoteObjectClientSideListener
{
public:
    uint8_t unknown000[0x10];
    void sendObject(hkReferencedObject* object);
};

class hkbBehaviorClient
{
public:
    uint8_t unknown000[0x10];
    hkRemoteObjectClientSideListener listener;
};

void hkbBehaviorClient_selectCharacter(hkbBehaviorClient* object, uint64_t characterId)
{
    hkbSetSelectedCharacterCommand command;
    command.unknown008 = 0xffff0001;
    command.characterId = characterId;
    object->listener.sendObject(&command);
}
}   // namespace ns_hkbBehaviorClient_selectCharacter

// @f4 0x141f44e20
namespace ns_hkbBehaviorClient_rebuildScriptsAll {
extern uint64_t hkbBehaviorClient_getCharacterStateByIndex(uint64_t, uint32_t);
extern void hkbBehaviorClient_rebuildScripts(uint64_t, uint64_t);

void hkbBehaviorClient_rebuildScriptsAll(int64_t argument1)
{
  int64_t value1;
  int value2;

  value2 = 0;
  if (0 < *(int *)(argument1 + 0x28)) {
    do {
      value1 = hkbBehaviorClient_getCharacterStateByIndex((uint64_t)(argument1), (uint32_t)(value2));
      hkbBehaviorClient_rebuildScripts((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(value1 + 0x70)));
      value2 = value2 + 1;
    } while (value2 < *(int *)(argument1 + 0x28));
  }
  return;
}
}   // namespace ns_hkbBehaviorClient_rebuildScriptsAll

// @f4 0x141f44e70
namespace ns_hkbBehaviorClient_rebuildScripts {
// src: PC_PDB_2019 0x141f44e70 hkbBehaviorClient::rebuildScripts
class hkReferencedObject {
public:
  virtual void vf0();
  unsigned int m_memSizeAndRefCount;
  hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}
};
class hkRemoteObjectClientSideListener {
public:
  void sendObject(hkReferencedObject* obj);
};
class hkbRebuildScriptsCommand : public hkReferencedObject {
public:
  virtual void vf0();
  unsigned long long m_characterId;
  hkbRebuildScriptsCommand(unsigned long long id) : m_characterId(id) {}
};
class hkbBehaviorClient {
public:
  char pad[0x10];
  hkRemoteObjectClientSideListener m_listener; // 0x10
  void rebuildScripts(unsigned long long characterId);
};
void hkbBehaviorClient::rebuildScripts(unsigned long long characterId)
{
  hkbRebuildScriptsCommand cmd(characterId);
  m_listener.sendObject(&cmd);
}
}   // namespace ns_hkbBehaviorClient_rebuildScripts

// @f4 0x141f44eb0
namespace ns_hkbBehaviorClient_computeAabb {
// Havok types used by this function. The shared headers do not define them yet.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern "C" unsigned long hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter slot

struct hkVector4f
{
    __m128 m_quad;

    hkVector4f& operator=(const hkVector4f& v)
    {
        m_quad = v.m_quad;
        return *this;
    }

    void setNeg4(const hkVector4f& v)
    {
        __m128i mask = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 0x1);
        mask = _mm_shuffle_epi32(mask, _MM_SHUFFLE(0, 0, 0, 0));
        m_quad = _mm_xor_ps(v.m_quad, _mm_castsi128_ps(mask));
    }

    void setMin(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_min_ps(a.m_quad, b.m_quad); }
    void setMax(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_max_ps(a.m_quad, b.m_quad); }
};

// Largest positive float in every lane.
extern "C" const hkVector4f g_vectorfConstants_33_m128_f32_0;

class hkQsTransformf
{
public:
    hkVector4f m_translation;
    __m128 m_rotation;
    hkVector4f m_scale;
};

class hkAabb
{
public:
    hkVector4f m_min;
    hkVector4f m_max;

    void setEmpty()
    {
        m_min = g_vectorfConstants_33_m128_f32_0;
        m_max.setNeg4(m_min);
    }

    void includePoint(const hkVector4f& point)
    {
        m_min.setMin(m_min, point);
        m_max.setMax(m_max, point);
    }
};

template <typename T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Slab allocator behind the thread local memory router; the two slow paths are
// out of line in the shipped build.
class hkLifoAllocator
{
public:
    void* fastBlockAlloc(int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        char* next = (char*)m_cur + numBytes;
        if (numBytes <= m_slabSize && next <= (char*)m_end)
        {
            void* oldCur = m_cur;
            m_cur = next;
            return oldCur;
        }
        return allocateFromNewSlab(numBytes);
    }

    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char*)p + numBytes == (char*)m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }

protected:
    void* allocateFromNewSlab(int nbytes);
    void slowBlockFree(void* p, int numBytesIn);

private:
    void* m_vtable;
    void* m_impl;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
    void* m_cachedEmptySlab;
    void* m_slabAllocator;
    void* m_largeAllocator;
    void* m_internalAllocator;
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter* getInstancePtr() { return (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }

    hkLifoAllocator& stack() { return m_stack; }

    hkLifoAllocator m_stack;
};

template <typename T>
T* hkAllocateStack(int numObjects)
{
    hkMemoryRouter* memoryRouter = hkMemoryRouter::getInstancePtr();
    return (T*)memoryRouter->stack().fastBlockAlloc(((numObjects * (int)sizeof(T)) + 127) & ~127);
}

template <typename T>
void hkDeallocateStack(T* p, int numObjects)
{
    hkMemoryRouter::getInstancePtr()->stack().fastBlockFree(p, ((numObjects * (int)sizeof(T)) + 127) & ~127);
}

class hkaSkeletonUtils
{
public:
    static void transformModelPoseToWorldPose(int numTransforms, const hkQsTransformf& worldFromModel,
                                              const hkQsTransformf* __restrict poseModelSpace,
                                              hkQsTransformf* __restrict poseWorldSpace);
};

class hkbClientCharacterState
{
public:
    // State this call does not look at, up to the transform block.
    char m_unusedState[0xd0];

    hkQsTransformf m_worldFromModel;
    hkArray<hkQsTransformf> m_poseModelSpace;
};

class hkbBehaviorClient
{
public:
    void computeAabb(unsigned __int64 id, hkAabb& aabb);
    hkbClientCharacterState* getCharacterStateById(unsigned __int64 id) const;
};

// Bounds of the character's pose in world space.
// src: PC_PDB_2019 0x141f44eb0
void hkbBehaviorClient::computeAabb(unsigned __int64 id, hkAabb& aabb)
{
    hkbClientCharacterState* characterState = getCharacterStateById(id);

    aabb.setEmpty();
    if (characterState != nullptr)
    {
        aabb.includePoint(characterState->m_worldFromModel.m_translation);

        const int numTransforms = characterState->m_poseModelSpace.m_size;
        hkQsTransformf* poseWorldSpace = hkAllocateStack<hkQsTransformf>(numTransforms);

        hkaSkeletonUtils::transformModelPoseToWorldPose(characterState->m_poseModelSpace.m_size,
                                                        characterState->m_worldFromModel,
                                                        characterState->m_poseModelSpace.m_data,
                                                        poseWorldSpace);

        for (int i = 0; i < characterState->m_poseModelSpace.m_size; ++i)
            aabb.includePoint(poseWorldSpace[i].m_translation);

        hkDeallocateStack(poseWorldSpace, numTransforms);
    }
}
}   // namespace ns_hkbBehaviorClient_computeAabb
