// Functions of Havok/behavior/utilities/visualdebugger/client/hkbBehaviorClient in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include <new>
#include <stdint.h>
#include <cstdint>

// @f4 0x141f43da0
namespace ns_hkbBehaviorClient_ctor {
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    hkReferencedObject();

    unsigned int m_memSizeAndRefCount;
};

inline hkReferencedObject::hkReferencedObject() : m_memSizeAndRefCount(0xffff0001)
{
}

class hkRemoteObjectClientSideListener
{
public:
    virtual ~hkRemoteObjectClientSideListener();
    hkRemoteObjectClientSideListener(void (*sendFunc)(hkReferencedObject*));

    void (*m_sendFunc)(hkReferencedObject*);
};

inline hkRemoteObjectClientSideListener::hkRemoteObjectClientSideListener(
    void (*sendFunc)(hkReferencedObject*))
    : m_sendFunc(sendFunc)
{
}

template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray() : m_data(nullptr), m_size(0), m_capacityAndFlags(0x80000000) {}
};

template <class T>
class hkRefPtr
{
public:
    hkRefPtr() : m_pntr(nullptr) {}

private:
    T* m_pntr;
};

class hkbClientCharacterState;
class hkbLinkedSymbolInfo;

struct hkStringMapOperations {};
struct hkContainerHeapAllocator {};

template <class OPS, class ALLOC>
class hkCachedHashMap
{
public:
    hkCachedHashMap(OPS ops) throw();

    unsigned char m_storage[24];
};

template <class K, class ALLOC>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, ALLOC>
{
public:
    hkStringMap() : hkCachedHashMap<hkStringMapOperations, ALLOC>(hkStringMapOperations()) {}
};

class hkbBehaviorClient : public hkReferencedObject, public hkRemoteObjectClientSideListener
{
public:
    hkbBehaviorClient(void (*sendFunc)(hkReferencedObject*));

    hkArray<hkRefPtr<hkbClientCharacterState> > m_characters;
    hkArray<hkRemoteObjectClientSideListener*> m_listeners;
    hkRefPtr<const hkbLinkedSymbolInfo> m_linkedSymbolInfo;
    hkStringMap<int, hkContainerHeapAllocator> m_eventNameToIdMap;
    hkStringMap<int, hkContainerHeapAllocator> m_variableNameToIdMap;
    unsigned char m_simulationState;
    unsigned char m_padding79_80[0x80 - 0x79];
    unsigned long long m_selectedCharacterId;
};

// src: PC_PDB_2019 0x141f43da0
hkbBehaviorClient::hkbBehaviorClient(void (*sendFunc)(hkReferencedObject*))
    : hkReferencedObject(),
      hkRemoteObjectClientSideListener(sendFunc),
      m_simulationState(0),
      m_selectedCharacterId(0)
{
}
}   // namespace ns_hkbBehaviorClient_ctor

// @f4 0x141f43fc0
namespace ns_hkbBehaviorClient_playAll {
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

void hkbBehaviorClient_playAll(Object* apArg1)
{
    StackObj20 tmp;
    tmp.m8 = 0xffff0001;
    tmp.m10 = 0;
    tmp.m0 = hkbSimulationControlCommand_vftable;
    hkRemoteObjectClientSideListener_sendObject(&apArg1->m10, &tmp);
}
}   // namespace ns_hkbBehaviorClient_playAll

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

void hkStringPtr_ctor(StringHolder* holder);
void hkStringPtr_operator_assign_char(StringHolder* holder, void* name);
void hkStringPtr_dtor(void*);
void hkRemoteObjectClientSideListener_sendObject(CommandBuffer*,CommandData*);

void hkbBehaviorClient_setVariableValueWordForAll(Target* target, void* name, const uint32_t* value, uint32_t flag)
{
    Object command;
    command.vtable = &hkbSetWordVariableCommand_vftable;
    command.flags = 0xffff0001;
    hkStringPtr_ctor(&command.variableName);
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
void hkStringPtr_ctor(StringHolder*);
void hkStringPtr_operator_assign_char(StringHolder*, void*);
void hkStringPtr_dtor(void*);
void hkRemoteObjectClientSideListener_sendObject(CommandBuffer*, CommandData*);

void hkbBehaviorClient_setVariableValueQuad(Target* target, void* variable, void* context, const __m128* data, uint8_t flag)
{
    Object command;
    hkStringPtr_ctor(reinterpret_cast<StringHolder*>(&command.sub));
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
extern "C" const char str_m_2[];
extern "C" void hkStringPtr_ctor(void* self);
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
    hkStringPtr_ctor(&cmd.m_nodeName);
    hkStringPtr_ctor(&cmd.m_propertyName);
    hkStringBuf_ctor_char(&trimmedPropertyName, propertyName);
    if (hkStringBuf_startsWith(&trimmedPropertyName, str_m_2))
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

struct CharacterControlCommand {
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

struct ControlCommandSource {
    char unk00[16];
    uint64_t unk10;
};

struct CommandDescriptor {
    void* vtable;
    int32_t type;
    void* target;
    bool enabled;
};

extern uint8_t hkbCharacterControlCommand_vftable;
void hkRemoteObjectClientSideListener_sendObject(CommandBuffer*,CommandData*);

void hkbBehaviorClient_showCharacter(ControlCommandSource* source, void* out)
{
    CommandDescriptor descriptor;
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

// @f4 0x141f45030
#pragma push_macro("g_vectorfConstants")
namespace ns_hkbBehaviorClient_computeWorldSpaceTransform {
#define g_vectorfConstants g_vectorfConstants_2

class hkbClientCharacterState : public hkReferencedObject {
public:
  char m_pad0[0xac];
  float m_elapsedSimulationTime;
  char m_pad1[0x10];
  hkQsTransformf m_worldFromModel;
  hkArray<hkQsTransformf> m_poseModelSpace;
  hkArray<hkQsTransformf> m_rigidAttachmentTransforms;
};

class hkbBehaviorClient : public hkReferencedObject {
public:
  hkbClientCharacterState *getCharacterStateById(hkUint64 id) const throw();
  void computeWorldSpaceTransform(hkUint64 characterId, unsigned short boneIndex, hkQsTransformf &out);
};

// src: PC_PDB_2019 0x141f45030
void hkbBehaviorClient::computeWorldSpaceTransform(hkUint64 characterId, unsigned short boneIndex, hkQsTransformf &out) {
  hkbClientCharacterState *state = getCharacterStateById(characterId);
  out.setIdentity();
  if (state && boneIndex < state->m_poseModelSpace.getSize())
    out.setMul(state->m_worldFromModel, state->m_poseModelSpace[boneIndex]);
}
}   // namespace ns_hkbBehaviorClient_computeWorldSpaceTransform
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141f451c0
namespace ns_hkbBehaviorClient_getNodeInternalState {
struct LookupResult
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
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    void* target;
};

LookupResult* hkbBehaviorClient_getCharacterStateById(void* context, void* parameter, uint16_t value, void* extra);

int hkMapBase_getWithDefault_uint64(void* target, uint32_t value, int flags);

int hkbBehaviorClient_getNodeInternalState(void* context, void* parameter, uint16_t value, void* extra)
{
    LookupResult* result = hkbBehaviorClient_getCharacterStateById(context, parameter, value, extra);
    if (result) {
        void* target = result->target;
        uint32_t arg = value;
        return hkMapBase_getWithDefault_uint64(target, arg, 0);
    }
    return 0;
}
}   // namespace ns_hkbBehaviorClient_getNodeInternalState

// @f4 0x141f45240
namespace ns_hkbBehaviorClient_aiControlCancelPath {
// src: PC_PDB_2019 0x141f45240 hkbBehaviorClient::aiControlCancelPath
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
class hkbAiControlCancelPathCommand : public hkReferencedObject {
public:
  virtual void vf0();
  unsigned long long m_id;
  hkbAiControlCancelPathCommand(unsigned long long id) : m_id(id) {}
};
class hkbBehaviorClient {
public:
  char pad[0x10];
  hkRemoteObjectClientSideListener m_listener; // 0x10
  void aiControlCancelPath(unsigned long long id);
};
void hkbBehaviorClient::aiControlCancelPath(unsigned long long id)
{
  hkbAiControlCancelPathCommand cmd(id);
  m_listener.sendObject(&cmd);
}
}   // namespace ns_hkbBehaviorClient_aiControlCancelPath

// @f4 0x141f45280
namespace ns_hkbBehaviorClient_receiveObjectCallback {
extern uint8_t hkbBehaviorEventsInfoClass[];
extern uint8_t hkbBehaviorGraphInternalStateInfoClass[];
extern uint8_t hkbBehaviorInfoClass[];
extern uint8_t hkbCharacterAddedInfoClass[];
extern uint8_t hkbCharacterInfoClass[];
extern uint8_t hkbCharacterSelectedInfoClass[];
extern uint8_t hkbCharacterSkinInfoClass[];
extern uint8_t hkbCharacterSteppedInfoClass[];
extern uint8_t hkbEventRaisedInfoClass[];
extern uint8_t hkbLinkedSymbolInfoClass[];
extern uint8_t hkbSimulationStateInfoClass[];
extern uint64_t hkClass_equals(uint64_t, uint64_t);
extern void hkbBehaviorClient_handleCharacterAddedInfo(uint64_t, uint64_t);
extern void hkbBehaviorClient_handleCharacterInfo(uint64_t, uint64_t);
extern void hkbBehaviorClient_handleCharacterSteppedInfo(uint64_t, uint64_t);
extern void hkbBehaviorClient_handleBehaviorInfo(uint64_t, uint64_t);
extern void hkbBehaviorClient_handleCharacterSkinInfo(uint64_t, uint64_t);
extern void hkbBehaviorClient_handleEventRaisedInfo(uint64_t, uint64_t);
extern void hkbBehaviorClient_handleBehaviorGraphInternalStateInfo(uint64_t, uint64_t);
extern void hkbBehaviorClient_handleSimulationStateInfo(uint64_t, uint64_t);
extern void hkbBehaviorClient_handleLinkedSymbolInfo(uint64_t, uint64_t);
extern void hkbBehaviorClient_handleBehaviorEventsInfo(uint64_t, uint64_t);
extern void hkbBehaviorClient_handleCharacterSelectedInfo(uint64_t, uint64_t);

void hkbBehaviorClient_receiveObjectCallback(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  char value1;

  value1 = (char)hkClass_equals((uint64_t)(hkbCharacterAddedInfoClass), (uint64_t)(argument3));
  if (value1 != '\0') {
    hkbBehaviorClient_handleCharacterAddedInfo((uint64_t)(argument1 + -0x10), (uint64_t)(argument2));
    return;
  }
  value1 = (char)hkClass_equals((uint64_t)(hkbCharacterInfoClass), (uint64_t)(argument3));
  if (value1 != '\0') {
    hkbBehaviorClient_handleCharacterInfo((uint64_t)(argument1 + -0x10), (uint64_t)(argument2));
    return;
  }
  value1 = (char)hkClass_equals((uint64_t)(hkbCharacterSteppedInfoClass), (uint64_t)(argument3));
  if (value1 != '\0') {
    hkbBehaviorClient_handleCharacterSteppedInfo((uint64_t)(argument1 + -0x10), (uint64_t)(argument2));
    return;
  }
  value1 = (char)hkClass_equals((uint64_t)(hkbBehaviorInfoClass), (uint64_t)(argument3));
  if (value1 != '\0') {
    hkbBehaviorClient_handleBehaviorInfo((uint64_t)(argument1 + -0x10), (uint64_t)(argument2));
    return;
  }
  value1 = (char)hkClass_equals((uint64_t)(hkbCharacterSkinInfoClass), (uint64_t)(argument3));
  if (value1 != '\0') {
    hkbBehaviorClient_handleCharacterSkinInfo((uint64_t)(argument1 + -0x10), (uint64_t)(argument2));
    return;
  }
  value1 = (char)hkClass_equals((uint64_t)(hkbEventRaisedInfoClass), (uint64_t)(argument3));
  if (value1 != '\0') {
    hkbBehaviorClient_handleEventRaisedInfo((uint64_t)(argument1 + -0x10), (uint64_t)(argument2));
    return;
  }
  value1 = (char)hkClass_equals((uint64_t)(hkbSimulationStateInfoClass), (uint64_t)(argument3));
  if (value1 != '\0') {
    hkbBehaviorClient_handleSimulationStateInfo((uint64_t)(argument1 + -0x10), (uint64_t)(argument2));
    return;
  }
  value1 = (char)hkClass_equals((uint64_t)(hkbLinkedSymbolInfoClass), (uint64_t)(argument3));
  if (value1 != '\0') {
    hkbBehaviorClient_handleLinkedSymbolInfo((uint64_t)(argument1 + -0x10), (uint64_t)(argument2));
    return;
  }
  value1 = (char)hkClass_equals((uint64_t)(hkbBehaviorGraphInternalStateInfoClass), (uint64_t)(argument3));
  if (value1 != '\0') {
    hkbBehaviorClient_handleBehaviorGraphInternalStateInfo((uint64_t)(argument1 + -0x10), (uint64_t)(argument2));
    return;
  }
  value1 = (char)hkClass_equals((uint64_t)(hkbBehaviorEventsInfoClass), (uint64_t)(argument3));
  if (value1 != '\0') {
    hkbBehaviorClient_handleBehaviorEventsInfo((uint64_t)(argument1 + -0x10), (uint64_t)(argument2));
    return;
  }
  value1 = (char)hkClass_equals((uint64_t)(hkbCharacterSelectedInfoClass), (uint64_t)(argument3));
  if (value1 != '\0') {
    hkbBehaviorClient_handleCharacterSelectedInfo((uint64_t)(argument1 + -0x10), (uint64_t)(argument2));
  }
  return;
}
}   // namespace ns_hkbBehaviorClient_receiveObjectCallback

// @f4 0x141f45c10
namespace ns_hkbBehaviorClient_handleCharacterSteppedInfo {
class hkbCharacterSteppedInfo : public hkReferencedObject {
public:
  hkUint64 m_characterId;
  float m_deltaTime;
  hkQsTransformf m_worldFromModel;
  hkArray<hkQsTransformf> m_poseModelSpace;
  hkArray<hkQsTransformf> m_rigidAttachmentTransforms;
};

class hkbClientCharacterState : public hkReferencedObject {
public:
  char m_pad0[0xac];
  float m_elapsedSimulationTime;
  char m_pad1[0x10];
  hkQsTransformf m_worldFromModel;
  hkArray<hkQsTransformf> m_poseModelSpace;
  hkArray<hkQsTransformf> m_rigidAttachmentTransforms;
};

class hkbBehaviorClient;
class hkbBehaviorClientListener {
public:
  virtual ~hkbBehaviorClientListener();
  virtual void onCharacterAdded(hkbBehaviorClient *, hkUint64, const char *);
  virtual void onCharacterRemoved(hkbBehaviorClient *, hkUint64, const char *);
  virtual void onCharacterHidden(hkbBehaviorClient *, hkUint64, const char *);
  virtual void onCharacterShown(hkbBehaviorClient *, hkUint64, const char *);
  virtual void onCharacterActivated(hkbBehaviorClient *, hkUint64, const char *);
  virtual void onCharacterDeactivated(hkbBehaviorClient *, hkUint64, const char *);
  virtual void onCharacterSkinChanged(hkbBehaviorClient *, hkUint64);
  virtual void onCharacterBehaviorChanged(hkbBehaviorClient *, hkUint64, const char *, const void *);
  virtual void OnCharacterStepped(hkbBehaviorClient *, hkUint64, float);
};

extern void hkString_memCpy(void *dst, const void *src, int n) throw();

class hkbBehaviorClient : public hkReferencedObject {
public:
  char m_pad[0x20];
  hkArray<hkbBehaviorClientListener *> m_listeners;
  hkbClientCharacterState *getCharacterStateById(hkUint64 id) const throw();
  void handleCharacterSteppedInfo(const hkbCharacterSteppedInfo &info);
};

// src: PC_PDB_2019 0x141f45c10
void hkbBehaviorClient::handleCharacterSteppedInfo(const hkbCharacterSteppedInfo &info) {
  hkbClientCharacterState *state = getCharacterStateById(info.m_characterId);
  if (state) {
    state->m_elapsedSimulationTime += info.m_deltaTime;
    state->m_worldFromModel = info.m_worldFromModel;
    state->m_poseModelSpace.setSize(info.m_poseModelSpace.getSize());
    hkString_memCpy(state->m_poseModelSpace.begin(), info.m_poseModelSpace.begin(), info.m_poseModelSpace.getSize() * 48);
    state->m_rigidAttachmentTransforms.setSize(info.m_rigidAttachmentTransforms.getSize());
    hkString_memCpy(state->m_rigidAttachmentTransforms.begin(), info.m_rigidAttachmentTransforms.begin(), info.m_rigidAttachmentTransforms.getSize() * 48);
    for (int i = 0; i < m_listeners.getSize(); ++i)
      m_listeners[i]->OnCharacterStepped(this, info.m_characterId, info.m_deltaTime);
  }
}
}   // namespace ns_hkbBehaviorClient_handleCharacterSteppedInfo

// @f4 0x141f46090
namespace ns_hkbBehaviorClient_handleCharacterSkinInfo {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator() = 0;
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint64_t hkContainerHeapAllocator_s_alloc;
extern void hkError_messageWarning(uint64_t, uint64_t, uint64_t, uint64_t);
extern void hkErrStream_ctor(uint64_t, uint64_t, uint64_t);
extern void hkErrStream_dtor(uint64_t);
extern void hkOstream_operator_shl_char_2(uint64_t, uint64_t);
extern uint64_t hkbBehaviorClient_getCharacterStateById(uint64_t, uint64_t);

void hkbBehaviorClient_handleCharacterSkinInfo(int64_t argument1,int64_t argument2)
{
  uint32_t value1;
  int value2;
  uint64_t *value3;
  int64_t *value4;
  int64_t value5;
  uint64_t value6;
  int64_t value7;
  int64_t value8;
  uint64_t *value9;
  int value10;
  int reqBytes;
  uint8_t buffer228 [32];
  uint8_t buffer208 [512];

  value5 = hkbBehaviorClient_getCharacterStateById((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument2 + 0x10)));
  if (value5 != 0) {
    value10 = 0;
    *(uint32_t *)(value5 + 0x18) = 0;
    *(uint32_t *)(value5 + 0x28) = 0;
    value1 = *(uint32_t *)(value5 + 0x1c);
    if ((int)(value1 & 0x3fffffff) < *(int *)(argument2 + 0x20)) {
      if ((value1 & 0x80000000) == 0) {
        ((hkMemoryAllocator *)&hkContainerHeapAllocator_s_alloc)->bufFree(*(void **)(value5 + 0x10), (int)((value1 & 0x3fffffff) * 8));
      }
      reqBytes = *(int *)(argument2 + 0x20) << 3;
      value6 = (uint64_t)((hkMemoryAllocator *)&hkContainerHeapAllocator_s_alloc)->bufAlloc(reqBytes);
      *(uint64_t *)(value5 + 0x10) = value6;
      *(int *)(value5 + 0x1c) = reqBytes / 8;
    }
    value2 = *(int *)(argument2 + 0x20);
    value7 = (int64_t)value2;
    value3 = *(uint64_t **)(value5 + 0x10);
    *(int *)(value5 + 0x18) = value2;
    value8 = *(int64_t *)(argument2 + 0x18);
    if (0 < value2) {
      value9 = value3;
      do {
        *value9 = *(uint64_t *)((value8 - (int64_t)value3) + (int64_t)value9);
        value7 = value7 + -1;
        value9 = value9 + 1;
      } while (value7 != 0);
    }
    value1 = *(uint32_t *)(value5 + 0x2c);
    if ((int)(value1 & 0x3fffffff) < *(int *)(argument2 + 0x30)) {
      if ((value1 & 0x80000000) == 0) {
        ((hkMemoryAllocator *)&hkContainerHeapAllocator_s_alloc)->bufFree(*(void **)(value5 + 0x20), (int)((value1 & 0x3fffffff) * 8));
      }
      reqBytes = *(int *)(argument2 + 0x30) << 3;
      value6 = (uint64_t)((hkMemoryAllocator *)&hkContainerHeapAllocator_s_alloc)->bufAlloc(reqBytes);
      *(uint64_t *)(value5 + 0x20) = value6;
      *(int *)(value5 + 0x2c) = reqBytes / 8;
    }
    value2 = *(int *)(argument2 + 0x30);
    value8 = (int64_t)value2;
    value3 = *(uint64_t **)(value5 + 0x20);
    *(int *)(value5 + 0x28) = value2;
    value5 = *(int64_t *)(argument2 + 0x28);
    if (0 < value2) {
      value9 = value3;
      do {
        *value9 = *(uint64_t *)((value5 - (int64_t)value3) + (int64_t)value9);
        value8 = value8 + -1;
        value9 = value9 + 1;
      } while (value8 != 0);
    }
    if (0 < *(int *)(argument1 + 0x38)) {
      value5 = 0;
      do {
        value4 = *(int64_t **)(value5 + *(int64_t *)(argument1 + 0x30));
        ((Callback3V)(*(uint64_t *)(*value4 + 0x38)))((uint64_t)(value4), (uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument2 + 0x10)));
        value10 = value10 + 1;
        value5 = value5 + 8;
      } while (value10 < *(int *)(argument1 + 0x38));
    }
  }
  else {
    hkErrStream_ctor((uint64_t)(buffer228), (uint64_t)(buffer208), (uint64_t)(0x200));
    hkOstream_operator_shl_char_2((uint64_t)(buffer228), (uint64_t)("Character does not exist in client."));
    hkError_messageWarning((uint64_t)(0x4fda0119), (uint64_t)(buffer208), (uint64_t)("VisualDebugger\\Client\\hkbBehaviorClient.cpp"), (uint64_t)(0x30d));
    hkErrStream_dtor((uint64_t)(buffer228));
  }
  return;
}
}   // namespace ns_hkbBehaviorClient_handleCharacterSkinInfo

// @f4 0x141f46f40
namespace ns_hkbBehaviorClient_handleSimulationStateInfo {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);

void hkbBehaviorClient_handleSimulationStateInfo(int64_t argument1,int64_t argument2)
{
  int64_t *value1;
  int64_t value2;
  int value3;

  value3 = 0;
  *(uint8_t *)(argument1 + 0x78) = *(uint8_t *)(argument2 + 0x10);
  if (0 < *(int *)(argument1 + 0x38)) {
    value2 = 0;
    do {
      value1 = *(int64_t **)(value2 + *(int64_t *)(argument1 + 0x30));
      ((Callback3V)(*(uint64_t *)(*value1 + 0x58)))((uint64_t)(value1), (uint64_t)(argument1), (uint64_t)(*(uint8_t *)(argument2 + 0x10)));
      value3 = value3 + 1;
      value2 = value2 + 8;
    } while (value3 < *(int *)(argument1 + 0x38));
  }
  return;
}
}   // namespace ns_hkbBehaviorClient_handleSimulationStateInfo

// @f4 0x141f46fb0
namespace ns_hkbBehaviorClient_handleLinkedSymbolInfo {
struct hkStringMapOperations {};

template <typename Operations, typename Allocator>
class hkCachedHashMap {
public:
    void clear();
    void insert(unsigned __int64 key, unsigned __int64 val);
    char m_storage[24];
};


class hkbLinkedSymbolInfo : public hkReferencedObject {
public:
    hkArray<hkStringPtr> m_eventNames;
    hkArray<hkStringPtr> m_variableNames;
};

class hkbBehaviorClient {
public:
    void handleLinkedSymbolInfo(const hkbLinkedSymbolInfo& info) throw();
private:
    char m_pad[0x40];
    hkRefPtr<const hkbLinkedSymbolInfo> m_linkedSymbolInfo;
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_eventNameToIdMap;
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_variableNameToIdMap;
};

// src: PC_PDB_2019 0x141f46fb0
void hkbBehaviorClient::handleLinkedSymbolInfo(const hkbLinkedSymbolInfo& info)
{
    (m_eventNameToIdMap.clear)();
    (m_variableNameToIdMap.clear)();
    m_linkedSymbolInfo = &info;
    int eventIndex = 0;
    const int long numEvents = (&m_linkedSymbolInfo->m_eventNames)[0].getSize();
    for (long long i = 0; i < numEvents; ++i, ++eventIndex)
    {
        m_eventNameToIdMap.insert(reinterpret_cast<unsigned __int64>(m_linkedSymbolInfo->m_eventNames.begin()[i].cString()), eventIndex);
    }
    int variableIndex = 0;
    const long long numVariables = m_linkedSymbolInfo->m_variableNames.getSize();
    for (long long i = 0; i < numVariables; ++i, ++variableIndex)
    {
        m_variableNameToIdMap.insert(reinterpret_cast<unsigned __int64>(m_linkedSymbolInfo->m_variableNames.begin()[i].cString()), variableIndex);
    }
}
}   // namespace ns_hkbBehaviorClient_handleLinkedSymbolInfo

// @f4 0x141f47290
namespace ns_hkbBehaviorClient_handleCharacterSelectedInfo {
typedef void (*Callback4V)(uint64_t, uint64_t, uint64_t, uint64_t);

void hkbBehaviorClient_handleCharacterSelectedInfo(int64_t argument1,int64_t argument2)
{
  int64_t *value1;
  int64_t value2;
  int value3;

  value3 = 0;
  *(uint64_t *)(argument1 + 0x80) = *(uint64_t *)(argument2 + 0x10);
  if (0 < *(int *)(argument1 + 0x38)) {
    value2 = 0;
    do {
      value1 = *(int64_t **)(value2 + *(int64_t *)(argument1 + 0x30));
      ((Callback4V)(*(uint64_t *)(*value1 + 0x50)))((uint64_t)(value1), (uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument2 + 0x10)), (uint64_t)(*(uint32_t *)(argument2 + 0x18)));
      value3 = value3 + 1;
      value2 = value2 + 8;
    } while (value3 < *(int *)(argument1 + 0x38));
  }
  return;
}
}   // namespace ns_hkbBehaviorClient_handleCharacterSelectedInfo

// @f4 0x141f47330
namespace ns_hkArrayUtil_constructWithArray_hkRefPtr_hkbAuxiliaryNodeInfo {
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    void addReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            long oldValue;
            long newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                const unsigned long value = static_cast<unsigned long>(oldValue);
                newValue = static_cast<long>((value & 0xffff0000UL) | ((value + 1) & 0xffffUL));
            } while (_InterlockedCompareExchange(
                         &m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

private:
    union
    {
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        mutable volatile long m_memSizeAndRefCount;
    };
};

class hkbAuxiliaryNodeInfo : public hkReferencedObject
{
};

template <class T>
class hkRefPtr
{
public:
    hkRefPtr(const hkRefPtr& other)
    {
        if (other.m_pntr)
            other.m_pntr->addReference();
        m_pntr = other.m_pntr;
    }

private:
    T* m_pntr;
};

namespace hkTrait
{
template <int Value>
struct TraitBool {};
}

class hkArrayUtil
{
public:
    template <class T>
    static void constructWithArray(T* t, int n, const T* tcopy, hkTrait::TraitBool<0>);
};

// src: PC_PDB_2019 0x141f47330
template <>
void hkArrayUtil::constructWithArray<hkRefPtr<hkbAuxiliaryNodeInfo>>(
    hkRefPtr<hkbAuxiliaryNodeInfo>* t, int n,
    const hkRefPtr<hkbAuxiliaryNodeInfo>* tcopy, hkTrait::TraitBool<0>)
{
    for (int i = 0; i < n; ++i)
        new (t + i) hkRefPtr<hkbAuxiliaryNodeInfo>(tcopy[i]);
}
}   // namespace ns_hkArrayUtil_constructWithArray_hkRefPtr_hkbAuxiliaryNodeInfo

// @f4 0x141f47490
namespace ns_hkArrayUtil_destruct_hkRefPtr_hkbClientCharacterState {
// hkArrayUtil_destruct_hkRefPtr_hkbClientCharacterState: destroys a run of reference-counted object pointers from the last to the first, releasing each
// reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for hkRefPtr elements).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkBaseObject.h
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);

            if ((newVal & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t m_memSizeAndRefCount;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkRefPtr.h and .inl
template <class TYPE>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    TYPE* m_pntr;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void hkArrayUtil_destruct_hkRefPtr_hkbClientCharacterState(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

template void hkArrayUtil::hkArrayUtil_destruct_hkRefPtr_hkbClientCharacterState<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace ns_hkArrayUtil_destruct_hkRefPtr_hkbClientCharacterState

// @f4 0x141f478f0
namespace ns_hkbSetNodePropertyCommand_ctor_hkbBehaviorClient {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0xc];
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    unsigned char m20; // +0x20
};

extern unsigned char hkbSetNodePropertyCommand_vftable[];
void hkStringPtr_ctor(void*);

void* hkbSetNodePropertyCommand_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hkbSetNodePropertyCommand_vftable;
    hkStringPtr_ctor(&apArg1->m18);
    hkStringPtr_ctor(&apArg1->m20);
    return apArg1;
}
}   // namespace ns_hkbSetNodePropertyCommand_ctor_hkbBehaviorClient

// @f4 0x141f47950
namespace ns_hkbSetWordVariableCommand_ctor_hkbBehaviorClient {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0xc];
    unsigned char m18; // +0x18
};

extern unsigned char hkbSetWordVariableCommand_vftable[];
void hkStringPtr_ctor(void*);

void* hkbSetWordVariableCommand_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hkbSetWordVariableCommand_vftable;
    hkStringPtr_ctor(&apArg1->m18);
    return apArg1;
}
}   // namespace ns_hkbSetWordVariableCommand_ctor_hkbBehaviorClient

// @f4 0x141f479a0
namespace ns_hkArray_hkbBehaviorClientListener_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141f479a0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkbBehaviorClientListener_hkContainerHeapAllocator_dtor

// @f4 0x141f47a00
namespace ns_hkArray_hkRefPtr_hkbClientCharacterState_hkContainerHeapAllocator_dtor {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject() const;

    void removeReference() const
    {
        if ((m_memSizeAndRefCount >> 16) & 0xffff)
        {
            long expected;
            long desired;
            do
            {
                expected = m_memSizeAndRefCount;
                desired = (expected & ~0xffff) | ((expected - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, desired, expected) != expected);
            if ((desired & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    mutable long m_memSizeAndRefCount;
};

template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// A reference to any referenced object (it also keeps its class, not used here).
class hkRefVariant : public hkRefPtr<hkReferencedObject>
{
};

namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hkbClientCharacterState : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x141f47a00
template <>
hkArray<hkRefPtr<hkbClientCharacterState>, hkContainerHeapAllocator>::~hkArray()
{
    clearAndDeallocate();
}
}   // namespace ns_hkArray_hkRefPtr_hkbClientCharacterState_hkContainerHeapAllocator_dtor

// @f4 0x141f47af0
namespace ns_hkPointerMap_dtor_ushort_hkReferencedObject {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_dtor_ushort_hkReferencedObject(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}
}   // namespace ns_hkPointerMap_dtor_ushort_hkReferencedObject

// @f4 0x141f47b20
namespace ns_hkRefPtr_hkbLinkedSymbolInfo_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hkbLinkedSymbolInfo_dtor

// @f4 0x141f47b80
namespace ns_hkRefPtr_hkbClientCharacterState_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hkbClientCharacterState_dtor

// @f4 0x141f47bf0
namespace ns_hkPointerMap_operator_new_ushort {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

void* hkPointerMap_operator_new_ushort()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace ns_hkPointerMap_operator_new_ushort

// @f4 0x141f47c20
namespace ns_hkbClientCharacterState_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkbClientCharacterState_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbClientCharacterState_operator_new

// @f4 0x141f47c50
namespace ns_hkPointerMap_operator_delete_hkReferencedObject {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkPointerMap_operator_delete_hkReferencedObject(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkPointerMap_operator_delete_hkReferencedObject

// @f4 0x141f47ca0
namespace ns_hkRemoteObjectClientSideListener_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkRemoteObjectClientSideListener_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkRemoteObjectClientSideListener_operator_delete

// @f4 0x141f47ce0
namespace ns_hkbBehaviorClient_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbBehaviorClient_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbBehaviorClient_operator_delete

// @f4 0x141f47d30
namespace ns_hkbClientCharacterState_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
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
    hkMemoryAllocator* m_heap;   // 58
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    uint16_t m_referenceCount;    // 08
    uint16_t m_memSizeAndFlags;   // 0a
    uint32_t m_pad;
};
class hkbClientCharacterState : public hkReferencedObject {
public:
    static void operator delete(void* p, size_t nbytes);
};

// src: PC_PDB_2019 0x141f47d30 (HK_DECLARE_CLASS_ALLOCATOR sized delete)
void hkbClientCharacterState::operator delete(void* p, size_t nbytes) {
    hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
    hkMemoryRouter::getInstance().heap().blockFree(p, (b->m_memSizeAndFlags == 0xffff) ? static_cast<int>(nbytes) : b->m_memSizeAndFlags);
}
}   // namespace ns_hkbClientCharacterState_operator_delete

// @f4 0x141f47d80
namespace ns_hkArray_operator_assign_hkbAuxiliaryNodeInfo {
typedef volatile long* hkAtomicLongPtr;

// A reference-counted object.  A zero memSizeAndFlags disables counting for
// objects that are not heap allocated.
class hkReferencedObject
{
public:
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void onLastReference() = 0;

    __forceinline void addReference()
    {
        if (m_memSizeAndFlags == 0)
        {
            return;
        }
        long oldValue;
        long newValue;
        do
        {
            oldValue = *reinterpret_cast<hkAtomicLongPtr>(&m_referenceCount);
            newValue = static_cast<long>((static_cast<unsigned long>(oldValue) & 0xffff0000ul) |
                                         ((static_cast<unsigned long>(oldValue) + 1ul) & 0xfffful));
        } while (_InterlockedCompareExchange(reinterpret_cast<hkAtomicLongPtr>(&m_referenceCount),
                                             newValue, oldValue) != oldValue);
    }

    __forceinline void removeReference()
    {
        if (m_memSizeAndFlags == 0)
        {
            return;
        }
        long oldValue;
        long newValue;
        do
        {
            oldValue = *reinterpret_cast<hkAtomicLongPtr>(&m_referenceCount);
            newValue = static_cast<long>((static_cast<unsigned long>(oldValue) & 0xffff0000ul) |
                                         ((static_cast<unsigned long>(oldValue) - 1ul) & 0xfffful));
        } while (_InterlockedCompareExchange(reinterpret_cast<hkAtomicLongPtr>(&m_referenceCount),
                                             newValue, oldValue) != oldValue);
        if ((newValue & 0xffff) == 0)
        {
            onLastReference();
        }
    }

    volatile unsigned short m_referenceCount;   // +8, low half of the atomic word
    unsigned short m_memSizeAndFlags;           // +0xa, high half
};

class hkbAuxiliaryNodeInfo : public hkReferencedObject
{
};

template <class T>
class hkRefPtr
{
public:
    __forceinline hkRefPtr() : m_pntr(0) {}
    __forceinline hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
        {
            rp.m_pntr->addReference();
        }
        m_pntr = rp.m_pntr;
    }
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }
    __forceinline void operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
        {
            rp.m_pntr->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }

    T* m_pntr;
};

struct hkTypeIsClass
{
};

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    __forceinline hkResult() {}
    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
};

struct hkArrayUtil
{
    template <class T>
    __forceinline static void destruct(T* t, int n, hkTypeIsClass)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template <class T>
    __forceinline static void constructWithArray(T* t, int n, const T* src, hkTypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(src[i]);
        }
    }

    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int reqElem, int sizeElem);
};

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get(const void*);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

__forceinline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template <class T>
class hkArrayBase
{
public:
    __forceinline int getSize() const { return m_size; }
    __forceinline int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    __forceinline hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            const int cap2 = 2 * capacity;
            const int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
        return hkResult();
    }

    __forceinline static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }

    __forceinline hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTypeIsClass)
    {
        int oldSize = m_size;
        int newSize = a.getSize();
        int copiedSize = newSize > oldSize ? oldSize : newSize;

        _reserve(alloc, newSize);
        hkArrayUtil::destruct(m_data + newSize, oldSize - newSize, hkTypeIsClass());
        copy(m_data, a.m_data, copiedSize);
        hkArrayUtil::constructWithArray(m_data + copiedSize, newSize - copiedSize,
                                        a.m_data + copiedSize, hkTypeIsClass());
        m_size = newSize;
        return *this;
    }

    T* m_data;                    // +0
    int m_size;                   // +8
    int m_capacityAndFlags;       // +0xc
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    __forceinline hkArray& operator=(const hkArray& a)
    {
        hkArrayBase<T>::copyFromArray(Allocator::get(this), a, hkTypeIsClass());
        return *this;
    }
};

// src: PC_PDB_2019 0x141f47d80
template hkArray<hkRefPtr<hkbAuxiliaryNodeInfo>, hkContainerHeapAllocator>&
hkArray<hkRefPtr<hkbAuxiliaryNodeInfo>, hkContainerHeapAllocator>::operator=(
    const hkArray<hkRefPtr<hkbAuxiliaryNodeInfo>, hkContainerHeapAllocator>& a);
}   // namespace ns_hkArray_operator_assign_hkbAuxiliaryNodeInfo

// @f4 0x141f47fc0
namespace ns_hkRefPtr_hkbLinkedSymbolInfo_operator_assign {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141f47fc0
template <>
void hkRefPtr<Obj>::operator=(Obj* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkbLinkedSymbolInfo_operator_assign

// @f4 0x141f48050
namespace ns_hkRefPtr_hkaSkeleton_operator_assign_hkbBehaviorClient {
// src: PC_PDB_2019 0x14165cd30 (twin 0x141f48050)

struct hkRefObj {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr {
    const hkRefObj* m_pntr;

    void hkRefPtr_hkaSkeleton_operator_assign_hkbBehaviorClient(const hkRefPtr& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call(hkRefPtr* a, const hkRefPtr& b) {
    a->hkRefPtr_hkaSkeleton_operator_assign_hkbBehaviorClient(b);
}
}   // namespace ns_hkRefPtr_hkaSkeleton_operator_assign_hkbBehaviorClient

// @f4 0x141f480f0
namespace ns_hkRefPtr_hkbAuxiliaryNodeInfo_operator_assign {
// src: PC_PDB_2019 0x14165cd30 (twin 0x141f480f0)

struct hkRefObj {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr {
    const hkRefObj* m_pntr;

    void hkRefPtr_hkbAuxiliaryNodeInfo_operator_assign(const hkRefPtr& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call(hkRefPtr* a, const hkRefPtr& b) {
    a->hkRefPtr_hkbAuxiliaryNodeInfo_operator_assign(b);
}
}   // namespace ns_hkRefPtr_hkbAuxiliaryNodeInfo_operator_assign

// @f4 0x141f48190
namespace ns_hkRefPtr_hkbBehaviorGraphData_operator_assign_hkbBehaviorClient {
// src: PC_PDB_2019 0x14165cd30 (twin 0x141f48190)

struct hkRefObj {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr {
    const hkRefObj* m_pntr;

    void hkRefPtr_hkbBehaviorGraphData_operator_assign(const hkRefPtr& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call(hkRefPtr* a, const hkRefPtr& b) {
    a->hkRefPtr_hkbBehaviorGraphData_operator_assign(b);
}
}   // namespace ns_hkRefPtr_hkbBehaviorGraphData_operator_assign_hkbBehaviorClient

// @f4 0x141f48230
namespace ns_hkRefPtr_hkbBehaviorGraphInternalState_operator_assign_hkbBehaviorClient {
// src: PC_PDB_2019 0x14165cd30 (twin 0x141f48230)

struct hkRefObj {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr {
    const hkRefObj* m_pntr;

    void hkRefPtr_hkbBehaviorGraphInternalState_operator_assign(const hkRefPtr& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call(hkRefPtr* a, const hkRefPtr& b) {
    a->hkRefPtr_hkbBehaviorGraphInternalState_operator_assign(b);
}
}   // namespace ns_hkRefPtr_hkbBehaviorGraphInternalState_operator_assign_hkbBehaviorClient

// @f4 0x141f482d0
namespace ns_hkRefPtr_hkbBehaviorGraphInternalState_operator_assign_hkbBehaviorClient_2 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141f482d0
template <>
void hkRefPtr<Obj>::operator=(Obj* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkbBehaviorGraphInternalState_operator_assign_hkbBehaviorClient_2

// @f4 0x141f48460
namespace ns_hkPointerMap_scalar_deleting_dtor_hkReferencedObject {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkContainerHeapAllocator_s_alloc[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkMapBase_dtor_uint64(uint64_t);
extern void hkMapBase_clearAndDeallocate_uint64(uint64_t, uint64_t);

int64_t hkPointerMap_scalar_deleting_dtor_hkReferencedObject(int64_t argument1,uint32_t argument2)
{
  int64_t value1;

  hkMapBase_clearAndDeallocate_uint64((uint64_t)(argument1), (uint64_t)(hkContainerHeapAllocator_s_alloc));
  hkMapBase_dtor_uint64((uint64_t)(argument1));
  if (((argument2 & 1) != 0) && (argument1 != 0)) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x10));
  }
  return argument1;
}
}   // namespace ns_hkPointerMap_scalar_deleting_dtor_hkReferencedObject

// @f4 0x141f484c0
namespace ns_hkRefPtr_hkbClientCharacterState_scalar_deleting_dtor {
// src: PC_PDB_2019 0x141f484c0

struct hkRefObj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void destroy();
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        long combined;
    };

    void removeReference() {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = combined;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal - 1) & 0xFFFF);
                if (_InterlockedCompareExchange(&combined, newVal, oldVal) == oldVal) {
                    if (static_cast<uint16_t>(newVal) == 0) {
                        destroy();
                    }
                    break;
                }
            }
        }
    }
};

struct hkRefPtr {
    hkRefObj* m_pntr;
};

hkRefPtr* target(hkRefPtr* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
    return self;
}
}   // namespace ns_hkRefPtr_hkbClientCharacterState_scalar_deleting_dtor

// @f4 0x141f48530
namespace ns_hkRemoteObjectClientSideListener_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkRemoteObjectClientSideListener_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkRemoteObjectClientSideListener_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkRemoteObjectClientSideListener_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x10));
  }
  return argument1;
}
}   // namespace ns_hkRemoteObjectClientSideListener_scalar_deleting_dtor

// @f4 0x141f48570
namespace ns_hkbBehaviorClient_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbBehaviorClient_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkbBehaviorClient_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x88 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbBehaviorClient_scalar_deleting_dtor

// @f4 0x141f485d0
namespace ns_hkbClientCharacterState_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbClientCharacterState_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkbClientCharacterState_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x120 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbClientCharacterState_scalar_deleting_dtor

// @f4 0x141f486e0
namespace ns_hkArrayBase_hkbBehaviorClientListener_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_hkbBehaviorClientListener_clearAndDeallocate(ValueBuffer* buffer, Allocator* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkbBehaviorClientListener_clearAndDeallocate

// @f4 0x141f48740
namespace ns_hkArrayBase_hkRefPtr_hkbClientCharacterState_clearAndDeallocate {
struct hkReferencedObject {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr {
    const hkReferencedObject* m_pntr;
    ~hkRefPtr() {
        const hkReferencedObject* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkMemoryAllocator {
    virtual void f00() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void f18() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkArrayBase {
    hkRefPtr* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141f48740
void hkArrayBase::_clearAndDeallocate(hkMemoryAllocator& alloc) {
    hkRefPtr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkRefPtr));
    }
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkbClientCharacterState_clearAndDeallocate

// @f4 0x141f48810
namespace ns_hkArrayBase_hkbBehaviorClientListener_pushBack {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hkbBehaviorClientListener;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141f48810
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkbBehaviorClientListener*>::_pushBack(hkMemoryAllocator& alloc, hkbBehaviorClientListener* const& t);
}   // namespace ns_hkArrayBase_hkbBehaviorClientListener_pushBack

// @f4 0x141f48860
namespace ns_hkArrayBase_hkRefPtr_hkbBehaviorGraph_pushBack {
// src: PC_PDB_2019 0x141f48860
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkReferencedObject
{
public:
	void* m_vtable;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void addReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old + 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
				break;
		}
	}
};

class hkbBehaviorGraph : public hkReferencedObject
{
};

template <typename T>
class hkRefPtr
{
public:
	T* m_pntr;

	hkRefPtr& operator=(const hkRefPtr& rhs)
	{
		if (rhs.m_pntr)
			rhs.m_pntr->addReference();
		m_pntr = rhs.m_pntr;
		return *this;
	}
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _pushBack(hkMemoryAllocator& alloc, const T& t);
};

template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T* p = &m_data[m_size];
	if (p)
		*p = t;
	++m_size;
}

template class hkArrayBase<hkRefPtr<hkbBehaviorGraph>>;
}   // namespace ns_hkArrayBase_hkRefPtr_hkbBehaviorGraph_pushBack

// @f4 0x141f488f0
namespace ns_hkArrayBase_hkRefPtr_hkbClientCharacterState_pushBack {
// src: PC_PDB_2019 0x141f488f0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkReferencedObject
{
public:
	void* m_vtable;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void addReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old + 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
				break;
		}
	}
};

class hkbClientCharacterState : public hkReferencedObject
{
};

template <typename T>
class hkRefPtr
{
public:
	T* m_pntr;

	hkRefPtr& operator=(const hkRefPtr& rhs)
	{
		if (rhs.m_pntr)
			rhs.m_pntr->addReference();
		m_pntr = rhs.m_pntr;
		return *this;
	}
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _pushBack(hkMemoryAllocator& alloc, const T& t);
};

template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T* p = &m_data[m_size];
	if (p)
		*p = t;
	++m_size;
}

template class hkArrayBase<hkRefPtr<hkbClientCharacterState>>;
}   // namespace ns_hkArrayBase_hkRefPtr_hkbClientCharacterState_pushBack

// @f4 0x141f48980
namespace ns_hkArrayBase_hkRefPtr_hkbAuxiliaryNodeInfo_reserve {
struct HashSlot
{
    uint32_t value;
};

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_hkRefPtr_hkbAuxiliaryNodeInfo_reserve(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkbAuxiliaryNodeInfo_reserve

// @f4 0x141f48a00
namespace ns_hkArrayBase_hkRefPtr_hkbClientCharacterState_clear {
struct hkReferencedObject {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr {
    const hkReferencedObject* m_pntr;
    ~hkRefPtr() {
        const hkReferencedObject* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkArrayBase {
    hkRefPtr* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

// src: PC_PDB_2019 0x141f48a00
void hkArrayBase::clear() {
    hkRefPtr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr();
    }
    m_size = 0;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkbClientCharacterState_clear

// @f4 0x141f48ac0
namespace ns_hkArray_clearAndDeallocate_hkbBehaviorClientListener {
// src: PC_PDB_2019 0x140060630 (twin 0x141f48ac0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hkbBehaviorClientListener

// @f4 0x141f48b20
namespace ns_hkArray_clearAndDeallocate_hkbClientCharacterState {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject() const;

    void removeReference() const
    {
        if ((m_memSizeAndRefCount >> 16) & 0xffff)
        {
            long expected;
            long desired;
            do
            {
                expected = m_memSizeAndRefCount;
                desired = (expected & ~0xffff) | ((expected - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, desired, expected) != expected);
            if ((desired & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    mutable long m_memSizeAndRefCount;
};

template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// A reference to any referenced object (it also keeps its class, not used here).
class hkRefVariant : public hkRefPtr<hkReferencedObject>
{
};

namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hkbClientCharacterState : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x141f48b20
template <>
void hkArray<hkRefPtr<hkbClientCharacterState>, hkContainerHeapAllocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkRefPtr<hkbClientCharacterState>));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkbClientCharacterState

// @f4 0x141f48bf0
namespace ns_hkArrayBase_hkRefPtr_hkbAuxiliaryNodeInfo_copy {
// src: PC_PDB_2019 0x141f48bf0

struct hkRefObj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void destroy();
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        long combined;
    };

    void addReference() const {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = combined;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal + 1) & 0xFFFF);
                if (_InterlockedCompareExchange(const_cast<long*>(&combined), newVal, oldVal) == oldVal) {
                    break;
                }
            }
        }
    }

    void removeReference() const {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = combined;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal - 1) & 0xFFFF);
                if (_InterlockedCompareExchange(const_cast<long*>(&combined), newVal, oldVal) == oldVal) {
                    if (static_cast<uint16_t>(newVal) == 0) {
                        const_cast<hkRefObj*>(this)->destroy();
                    }
                    break;
                }
            }
        }
    }
};

struct hkRefPtr {
    const hkRefObj* m_pntr;
    void operator=(const hkRefPtr& other) {
        if (other.m_pntr) {
            other.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = other.m_pntr;
    }
};

void target(hkRefPtr* dst, const hkRefPtr* src, int32_t num) {
    for (int32_t i = 0; i < num; ++i) {
        dst[i] = src[i];
    }
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkbAuxiliaryNodeInfo_copy

// @f4 0x141f48cb0
namespace ns_hkArrayBase_hkRefPtr_hkbAuxiliaryNodeInfo_copyFromArray {
struct hkResult {
    int32_t m_enum;
};

struct hkReferencedObject {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr {
    const hkReferencedObject* m_pntr;

    __forceinline hkRefPtr(const hkRefPtr& rp) {
        const hkReferencedObject* p = rp.m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal + 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
        }
        m_pntr = rp.m_pntr;
    }

    __forceinline ~hkRefPtr() {
        const hkReferencedObject* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((int16_t)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }

    __forceinline void operator=(const hkRefPtr& rp) {
        const hkReferencedObject* p = rp.m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal + 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
        }
        const hkReferencedObject* old = m_pntr;
        if (old && old->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = old->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&old->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((int16_t)nextVal == 0) {
                old->deleteThis();
            }
        }
        m_pntr = rp.m_pntr;
    }
};

struct hkMemoryAllocator {
    void* vtbl;
};

extern "C" void hkArrayUtil_reserve(hkResult* outRes, hkMemoryAllocator& alloc, void* arr, int32_t numElem, int32_t sizeElem);

struct hkArrayBase {
    hkRefPtr* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& other);
};

// src: PC_PDB_2019 0x141f48cb0
hkArrayBase& hkArrayBase::copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& other) {
    int32_t oldSize = m_size;
    int32_t newSize = other.m_size;
    int32_t minSize = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t doubled = cap + cap;
        int32_t req = (newSize < doubled) ? doubled : newSize;
        hkResult res;
        hkArrayUtil_reserve(&res, alloc, this, req, (int32_t)sizeof(hkRefPtr));
    }
    hkRefPtr* destroyBase = m_data + newSize;
    for (int32_t i = oldSize - newSize - 1; i >= 0; --i) {
        destroyBase[i].~hkRefPtr();
    }
    const hkRefPtr* srcAssign = other.m_data;
    hkRefPtr* dstAssign = m_data;
    for (int32_t i = 0; i < minSize; ++i) {
        dstAssign[i] = srcAssign[i];
    }
    const hkRefPtr* src = other.m_data + minSize;
    hkRefPtr* dst = m_data + minSize;
    int32_t extra = newSize - minSize;
    for (int32_t i = 0; i < extra; ++i) {
        new (dst + i) hkRefPtr(src[i]);
    }
    m_size = newSize;
    return *this;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkbAuxiliaryNodeInfo_copyFromArray

// @f4 0x141f48fe0
namespace ns_hkArray_hkbBehaviorClientListener_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hkbBehaviorClientListener_hkContainerHeapAllocator_pushBack

// @f4 0x141f49040
namespace ns_hkArray_hkRefPtr_hkbBehaviorGraph_hkContainerHeapAllocator_pushBack {
// src: PC_PDB_2019 0x141f49040
class hkReferencedObject
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void addReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old + 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
				break;
		}
	}
};

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
};

class hkContainerTempAllocator : public hkMemoryAllocator
{
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;

class hkbBehaviorGraph : public hkReferencedObject
{
};

template <typename T>
class hkRefPtr
{
public:
	T* m_pntr;

	hkRefPtr& operator=(const hkRefPtr& rhs)
	{
		if (rhs.m_pntr != 0)
			rhs.m_pntr->addReference();
		m_pntr = rhs.m_pntr;
		return *this;
	}
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void pushBack(const T& t);
};

// src: PC_PDB_2019 0x141f49040
template <typename T, typename A>
void hkArray<T, A>::pushBack(const T& t)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
	T* p = &m_data[m_size];
	if (p)
		*p = t;
	++m_size;
}

template class hkArray<hkRefPtr<hkbBehaviorGraph>, hkContainerHeapAllocator>;
}   // namespace ns_hkArray_hkRefPtr_hkbBehaviorGraph_hkContainerHeapAllocator_pushBack

// @f4 0x141f490d0
namespace ns_hkArray_pushBack_hkbClientCharacterState {
// src: PC_PDB_2019 0x141f490d0
class hkReferencedObject
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void addReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old + 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
				break;
		}
	}
};

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
};

class hkContainerTempAllocator : public hkMemoryAllocator
{
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;

class hkbClientCharacterState : public hkReferencedObject
{
};

template <typename T>
class hkRefPtr
{
public:
	T* m_pntr;

	hkRefPtr& operator=(const hkRefPtr& rhs)
	{
		if (rhs.m_pntr != 0)
			rhs.m_pntr->addReference();
		m_pntr = rhs.m_pntr;
		return *this;
	}
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void pushBack(const T& t);
};

// src: PC_PDB_2019 0x141f490d0
template <typename T, typename A>
void hkArray<T, A>::pushBack(const T& t)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
	T* p = &m_data[m_size];
	if (p)
		*p = t;
	++m_size;
}

template class hkArray<hkRefPtr<hkbClientCharacterState>, hkContainerHeapAllocator>;
}   // namespace ns_hkArray_pushBack_hkbClientCharacterState

// @f4 0x141f49190
namespace ns_hkArrayBase_hkRefPtr_hkbClientCharacterState_removeAt {
// The base of Havok's reference-counted objects.
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    void removeReference() const
    {
        if (m_memSizeAndFlags != 0) {
            uint32_t oldValue;
            uint32_t newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while ((uint32_t)_InterlockedCompareExchange((long*)&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        mutable uint32_t m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

class hkbClientCharacterState : public hkReferencedObject {};

template <class T>
class hkRefPtr {
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

namespace hkMemUtil {
// Copies one element of the given size and alignment.
template <int SIZE, int ALIGN>
inline void memCpyOneAligned(void* dst, const void* src)
{
    typedef uint64_t CopyType;
    for (unsigned int i = 0; i < SIZE / sizeof(CopyType); ++i)
        static_cast<CopyType*>(dst)[i] = static_cast<const CopyType*>(src)[i];
}
}

template <class T>
class hkArrayBase {
public:
    void removeAt(int index);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Removes the element at index, moving the last element into its place.  src: PC_PDB_2019 0x141f49190
template <class T>
void hkArrayBase<T>::removeAt(int index)
{
    m_data[index].~T();
    m_size--;
    if (m_size != index)
        hkMemUtil::memCpyOneAligned<sizeof(T), 8>(m_data + index, m_data + m_size);
}

template void hkArrayBase<hkRefPtr<hkbClientCharacterState> >::removeAt(int index);
}   // namespace ns_hkArrayBase_hkRefPtr_hkbClientCharacterState_removeAt
