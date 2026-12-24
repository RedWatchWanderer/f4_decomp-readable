// Functions of game/interface/companionapp/PipboyCompanionService in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include "BSTArray.h"

// @f4 0x1409fd020
namespace ns_lambda_3917b636_operator_call_PipboyCompanionService {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_4;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_3917b636_operator_call_PipboyCompanionService(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_PipboyCompanionService

// @f4 0x1409fd070
namespace ns_lambda_4b841932_operator_call_PipboyCompanionService {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_4;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_operator_call_PipboyCompanionService(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_4;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_PipboyCompanionService

// @f4 0x1409fd130
namespace ns_PipboyCompanionService_KillSDM {
// src: reasoned name. A singleton with a virtual destructor in vtable slot 0.
struct ShutdownSingleton {
    virtual ~ShutdownSingleton();
};

extern ShutdownSingleton* BSTSingletonSDMBase_pinstanceS_122;  // the singleton

void BSCompanionService_PipboyCompanionService_Shutdown(ShutdownSingleton* singleton);  // stops it

// src: reasoned name (one instance of a teardown). Stops the singleton, destroys it (without freeing) and forgets
// it.
void PipboyCompanionService_KillSDM()
{
    BSCompanionService_PipboyCompanionService_Shutdown(BSTSingletonSDMBase_pinstanceS_122);
    if (BSTSingletonSDMBase_pinstanceS_122) {
        BSTSingletonSDMBase_pinstanceS_122->~ShutdownSingleton();
        BSTSingletonSDMBase_pinstanceS_122 = 0;
    }
}
}   // namespace ns_PipboyCompanionService_KillSDM

// @f4 0x1409fd170
namespace ns_PipboyCompanionService_Update {
extern void* BSTSingletonSDMBase_pinstanceS_40;
extern void* BSTSingletonSDMBase_pinstanceS_122;

void PipboyCompanionService_ReceiveCompanionCommands(void*);
void PipboyDataManager_Update(void*);

void PipboyCompanionService_Update()
{
    PipboyDataManager_Update(BSTSingletonSDMBase_pinstanceS_40);
    if (BSTSingletonSDMBase_pinstanceS_122 != 0) {
        PipboyCompanionService_ReceiveCompanionCommands(BSTSingletonSDMBase_pinstanceS_122);
    }
}
}   // namespace ns_PipboyCompanionService_Update

// @f4 0x1409fd1a0
namespace ns_PipboyCompanionService_ctor {
struct PipboyCompanionService;
struct Object2;
struct Object3;

struct PipboyCompanionService
{
    void* m0;
    uint8_t pad8[0x190];
    void* m198;
    void* m1a0;
    volatile bool bFullSyncDone;
    uint8_t pad1a9[0x3];
    volatile int UpdateSentThisFrame;
    unsigned char* pCachedMapData;
    unsigned int pCachedMapMemorySize;
    uint8_t pad1bc[0x4];
    Object3* spLocalMapTexture;
    unsigned char SerializationBuffer;
    PipboyCompanionService();
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8;
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

extern unsigned char PipboyCompanionService_vftable[];
extern unsigned char PipboyCompanionService_vftable_2[];
extern unsigned char PipboyCompanionService_vftable_3[];
extern float real_3fc00000;

void* PipboyCompanionService_InitializeSettings(void*);
void* BSCompanionService_PipboyCompanionService_ctor(void*);
void* LocalMapRendered_RegisterSink(void*);
void* LocalMapPostRendered_RegisterSink(void*);
void* BSByteBuffer_ctor(void*, int, float, void*);
void* BSFixedString_ctor_char(void*, const char*);
void* BSFixedString_dtor(void*);
Object2* NiTexture_CreateEmpty(void*, int, int);

PipboyCompanionService::PipboyCompanionService()
{
    int name;
    int name2;

    BSCompanionService_PipboyCompanionService_ctor(this);
    this->m0 = PipboyCompanionService_vftable;
    this->m198 = PipboyCompanionService_vftable_2;
    this->m1a0 = PipboyCompanionService_vftable_3;
    this->bFullSyncDone = false;
    this->UpdateSentThisFrame = 0;
    this->pCachedMapData = 0;
    this->pCachedMapMemorySize = 0;
    this->spLocalMapTexture = 0;

    void* serializationName = BSFixedString_ctor_char(&name, "CompanionSerializationBuffer");
    BSByteBuffer_ctor(&this->SerializationBuffer, 0x100000, real_3fc00000, serializationName);
    BSFixedString_dtor(&name);

    LocalMapRendered_RegisterSink(&this->m198);
    LocalMapPostRendered_RegisterSink(&this->m1a0);

    void* mapName = BSFixedString_ctor_char(&name2, "CompanionMap");
    Object2* newTexture = NiTexture_CreateEmpty(mapName, false, false);
    if (this->spLocalMapTexture != (Object3*)newTexture)
    {
        Object3* oldTexture = this->spLocalMapTexture;
        if (newTexture != 0)
        {
            _InterlockedIncrement((long*)&newTexture->m8);
        }
        this->spLocalMapTexture = (Object3*)newTexture;
        if (oldTexture != 0)
        {
            if (_InterlockedDecrement((long*)&oldTexture->m8) == 0)
            {
                oldTexture->vf1();
            }
        }
    }
    BSFixedString_dtor(&name2);
    PipboyCompanionService_InitializeSettings(this);
}
}   // namespace ns_PipboyCompanionService_ctor

// @f4 0x1409fd2d0
namespace ns_PipboyCompanionService_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x190];
    void* m198; // +0x198
    void* m1a0; // +0x1a0
    uint8_t pad1a8[0x18];
    Object3* m1c0; // +0x1c0
    unsigned char m1c8; // +0x1c8
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern unsigned char BSTEventSink_LocalMapRendered_Event_vftable[];
extern unsigned char BSTEventSink_LocalMapPostRendered_Event_vftable[];
extern unsigned char PipboyCompanionService_vftable[];
extern unsigned char PipboyCompanionService_vftable_2[];
extern unsigned char PipboyCompanionService_vftable_3[];
void BSCompanionService_PipboyCompanionService_dtor(void*);
void LocalMapRendered_UnregisterSink(Object2*);
void LocalMapPostRendered_UnregisterSink(void*);
void BSByteBuffer_dtor(void*);

void PipboyCompanionService_dtor(Object* apArg1)
{
    apArg1->m0 = PipboyCompanionService_vftable;
    Object2* sub = (Object2*)&apArg1->m198;
    sub->m0 = PipboyCompanionService_vftable_2;
    sub->m8 = PipboyCompanionService_vftable_3;
    LocalMapRendered_UnregisterSink(sub);
    LocalMapPostRendered_UnregisterSink(&apArg1->m1a0);
    BSByteBuffer_dtor(&apArg1->m1c8);
    if (apArg1->m1c0 != 0)
    {
        Object3* value5 = apArg1->m1c0;
        long count0 = _InterlockedDecrement((long*)&apArg1->m1c0->m8);
        if (count0 == 0)
        {
            value5->vf1();
        }
    }
    apArg1->m1a0 = BSTEventSink_LocalMapPostRendered_Event_vftable;
    apArg1->m198 = BSTEventSink_LocalMapRendered_Event_vftable;
    BSCompanionService_PipboyCompanionService_dtor(apArg1);
}
}   // namespace ns_PipboyCompanionService_dtor

// @f4 0x1409fd6f0
namespace ns_PipboyCompanionService_ProcessEvent_LocalMapRendered_Event_BSTEventSource_LocalMapRendered_Event {
extern "C" void* IRendererResourceManager_pInstance;
extern "C" char BSGraphics_gRenderTargetManager;
extern "C" void* BSGraphics_RenderTargetManager_SaveRenderTargetToTexture(void* a, int b, int c, int d, int e);

struct Cls {
    uint8_t unk00[0x28];
    void* ptr28;
};

extern "C" void* PipboyCompanionService_ProcessEvent(Cls* self)
{
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->ptr28) + 0x38);
    if (p != nullptr) {
        void* obj = IRendererResourceManager_pInstance;
        void** vtbl = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0x108 / 8])(obj, p);
    }
    void* q = self->ptr28;
    void* result = BSGraphics_RenderTargetManager_SaveRenderTargetToTexture(&BSGraphics_gRenderTargetManager, 0x14, 0, 0, 3);
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(q) + 0x38) = result;
    return nullptr;
}
}   // namespace ns_PipboyCompanionService_ProcessEvent_LocalMapRendered_Event_BSTEventSource_LocalMapRendered_Event

// @f4 0x1409fd9f0
namespace ns_PipboyCompanionService_OnClientStarted {
struct Object
{
    void PipboyCompanionService_OnClientStarted();

    uint8_t unk00[0x1A8];
    uint8_t value; // 0x1A8
};

// Sets the field at 0x1A8 to 0.
void Object::PipboyCompanionService_OnClientStarted()
{
    value = 0;
}
}   // namespace ns_PipboyCompanionService_OnClientStarted

// @f4 0x1409fda00
namespace ns_PipboyCompanionService_WriteInt {
// src: reasoned name (the first parameter is the unused writer). Writes the 32-bit value little-endian at the
// offset in the buffer.
void PipboyCompanionService_WriteInt(void* writer, int32_t value, uint32_t offset, uint8_t* buffer)
{
    buffer[offset] = (uint8_t)value;
    value >>= 8;
    buffer[offset + 1] = (uint8_t)value;
    value >>= 8;
    buffer[offset + 2] = (uint8_t)value;
    value >>= 8;
    buffer[offset + 3] = (uint8_t)value;
}
}   // namespace ns_PipboyCompanionService_WriteInt

// @f4 0x1409fda30
namespace ns_PipboyCompanionService_WriteFloat {
// src: reasoned name (the first parameter is the unused writer). Writes the float's four bytes at the offset in the
// buffer.
void PipboyCompanionService_WriteFloat(void* writer, float value, uint32_t offset, uint8_t* buffer)
{
    const uint8_t* bytes = (const uint8_t*)&value;
    buffer[offset] = bytes[0];
    buffer[offset + 1] = bytes[1];
    buffer[offset + 2] = bytes[2];
    buffer[offset + 3] = bytes[3];
}
}   // namespace ns_PipboyCompanionService_WriteFloat

// @f4 0x1409fdd40
namespace ns_PipboyCompanionService_InitializeSettings {
// src: PC_PDB_2019 0x1409fdd40 (declaration types; members are read and written at byte offsets)

extern uint64_t sLanguage_uValue_str;
extern uint8_t Json_FastWriter_vftable[];
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t MemoryManager_Instance_uiinitFence[];
extern uint8_t PipboyCompanionService_SettingsVersionKeySC[];
extern uint8_t PipboyCompanionService_SettingsLangKeySC[];
uint8_t* BGSVersion_GetVersionNumber();
uint8_t* std_basic_string_operator_assign_PipboyCompanionService(uint8_t*, uint8_t*);
uint8_t* Json_FastWriter_ctor(uint8_t*);
uint8_t* Json_Value_ctor_char(uint8_t*, uint8_t*);
uint8_t* Json_Value_ctor_Json_ValueType(uint8_t*, int32_t);
uint8_t* Json_Value_operator_index_jsoncpp_2(uint8_t*, uint8_t*);
uint8_t* BSFixedStringCS_QString(uint8_t*);
void Json_Value_dtor(uint8_t*);
void Json_Writer_dtor(uint8_t*);
void Json_Value_operator_assign(uint8_t*, uint8_t*);
void MemoryManager_Deallocate(uint8_t*, uint8_t*, bool);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);

void PipboyCompanionService_InitializeSettings(uint8_t* self)
{
    uint64_t l88[5];
    uint64_t l60[6];
    uint64_t l30[5];
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* r0;
    uint8_t* r1;
    uint8_t* r2;
    uint8_t* r3;
    uint64_t t4;
    uint8_t* r5;
    uint8_t* r6;
    uint8_t* r7;
    uint8_t* r8;
    uint64_t t9;
    uint64_t r10;
    uint64_t t11;
    uint64_t t12;
    uint64_t t13;
    Json_Value_ctor_Json_ValueType(((uint8_t*)l30), 0);
    r0 = BSFixedStringCS_QString(PipboyCompanionService_SettingsVersionKeySC);
    r1 = BGSVersion_GetVersionNumber();
    r2 = Json_Value_ctor_char(((uint8_t*)l88), r1);
    r3 = Json_Value_operator_index_jsoncpp_2(((uint8_t*)l30), r0);
    Json_Value_operator_assign(r3, r2);
    t4 = sLanguage_uValue_str;
    r5 = BSFixedStringCS_QString(PipboyCompanionService_SettingsLangKeySC);
    r6 = Json_Value_ctor_char(((uint8_t*)l88), (uint8_t*)t4);
    r7 = Json_Value_operator_index_jsoncpp_2(((uint8_t*)l30), r5);
    Json_Value_operator_assign(r7, r6);
    r8 = Json_FastWriter_ctor(((uint8_t*)l60));
    t9 = *(uint64_t*)(r8);
    r10 = ((uint64_t (*)(uint8_t*, uint8_t*, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t9 + 0x8))(r8, ((uint8_t*)l88), ((uint8_t*)l30));
    std_basic_string_operator_assign_PipboyCompanionService((self + 0x20), (uint8_t*)r10);
    if ((*(uint64_t*)((uint8_t*)l88 + 0x18) >= (uint64_t)0x10)) {
        t11 = *(uint64_t*)((uint8_t*)l88);
        if ((*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, (uint8_t*)t11, false);
        v0 = (uint8_t*)t11;
    } else {
        v0 = r6;
    }
    t12 = *(uint64_t*)((uint8_t*)l60 + 0x20);
    *(uint64_t*)((uint8_t*)l88 + 0x18) = (uint64_t)0xf;
    *(uint64_t*)((uint8_t*)l88 + 0x10) = (uint64_t)0;
    *(uint8_t*)((uint8_t*)l88) = (uint8_t)0x0;
    *(uint64_t*)((uint8_t*)l60) = (uint64_t)Json_FastWriter_vftable;
    if ((t12 >= (uint64_t)0x10)) {
        t13 = *(uint64_t*)((uint8_t*)l60 + 0x8);
        if ((*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, (uint8_t*)t13, false);
        v1 = (uint8_t*)t13;
    } else {
        v1 = v0;
    }
    *(uint64_t*)((uint8_t*)l60 + 0x20) = (uint64_t)0xf;
    *(uint64_t*)((uint8_t*)l60 + 0x18) = (uint64_t)0;
    *(uint8_t*)((uint8_t*)l60 + 0x8) = (uint8_t)0x0;
    Json_Writer_dtor(((uint8_t*)l60));
    Json_Value_dtor(((uint8_t*)l30));
}
}   // namespace ns_PipboyCompanionService_InitializeSettings

// @f4 0x1409fdee0
namespace ns_PipboyCompanionService_SendCachedMapData {
struct UpdateLock
{
    long ownerThread;
    long depth;

    void Release()
    {
        long previous = depth;
        long remaining = previous - 1;
        if (remaining == 0)
        {
            ownerThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange(&depth, remaining, previous);
        }
        else
        {
            _InterlockedDecrement(&depth);
        }
    }
};

void BSSpinLock_Lock(UpdateLock* lock, uint32_t spinCount);
void BSCompanionConnection_QueueMessageNoCopy(void* destination, const void* source, size_t size, uint8_t alignment);

struct UpdateGuard
{
    UpdateLock* lock;

    void Enter(UpdateLock* target)
    {
        lock = target;
        BSSpinLock_Lock(lock, 0);
    }

    void Leave()
    {
        if (lock)
            lock->Release();
    }
};

struct BufferUpdate
{
    void* dispatch;
    uint32_t state;
    UpdateLock updateLock;
    void* destination;
    uint8_t destinationState[0x170];
    volatile bool updatesDisabled;
    uint8_t sourceState[0x1f];
    const void* source;
    uint32_t sourceSize;
};

void PipboyCompanionService_SendCachedMapData(BufferUpdate* update)
{
    if (update->source && update->sourceSize > 0)
    {
        UpdateGuard guard;
        guard.Enter(&update->updateLock);
        if (update->destination && !update->updatesDisabled)
            BSCompanionConnection_QueueMessageNoCopy(update->destination, update->source, update->sourceSize, 4);
        guard.Leave();
    }
}
}   // namespace ns_PipboyCompanionService_SendCachedMapData

// @f4 0x1409fdf80
namespace ns_lambda_b27fc86c_operator_call {
// src: reasoned name. An object whose virtual function at slot 6 is the one the walk calls.
class SlotSixObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Slot06();  // slot 6
};

// src: reasoned name (one instance of a visitor functor template). Calls the object's slot 6 virtual when there
// is an object, and asks for the next one; the functor itself is unused.
struct SlotSixVisitor {
    uint32_t lambda_b27fc86c_operator_call(SlotSixObject* object) const;
};

uint32_t SlotSixVisitor::lambda_b27fc86c_operator_call(SlotSixObject* object) const
{
    if (object) {
        object->Slot06();
    }
    return 1;
}
}   // namespace ns_lambda_b27fc86c_operator_call

// @f4 0x1409fdfb0
namespace ns_lambda_b27fc86c_helper_func_cdecl {
// src: reasoned name. An object whose virtual function at slot 6 is the one the walk calls.
class SlotSixObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Slot06();  // slot 6
};

// src: reasoned name (one instance of a visitor template). Calls the object's slot 6 virtual when there is an
// object, and asks for the next one.
uint32_t lambda_b27fc86c_helper_func_cdecl(SlotSixObject* object)
{
    if (object) {
        object->Slot06();
    }
    return 1;
}
}   // namespace ns_lambda_b27fc86c_helper_func_cdecl

// @f4 0x1409fdff0
namespace ns_lambda_1e69911c_operator_call {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_2;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_1e69911c_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_lambda_1e69911c_operator_call

// @f4 0x1409ff0a0
namespace ns_std_basic_string_char_std_char_traits_char_std_allocator_char_Assign_rv {
// A small-string-optimised text buffer: 16 inline bytes, a size and a
// capacity.  src: reasoned name
struct TextBuffer {
    union {
        char inlineText[0x10];  // +0x00
        char* heapText;         // +0x00
    };
    size_t size;      // +0x10
    size_t capacity;  // +0x18
};

// Moves the contents of one buffer into another, leaving the source empty.
// src: reasoned name
void MoveText(TextBuffer* destination, TextBuffer* source)
{
    if (source->capacity < 0x10) {
        size_t count = source->size + 1;
        if (count != 0)
            memmove(destination, source, count);
    } else {
        if (destination != NULL)
            destination->heapText = source->heapText;
        source->heapText = NULL;
    }

    destination->size = source->size;
    destination->capacity = source->capacity;
    source->capacity = 0xF;
    source->size = 0;
    source->inlineText[0] = 0;
}
}   // namespace ns_std_basic_string_char_std_char_traits_char_std_allocator_char_Assign_rv

// @f4 0x142a77270
namespace ns_init_PipboyCompanionService_CommandArgumentsKeySC {
class BSFixedString;

extern BSFixedString PipboyCompanionService_CommandArgumentsKeySC;
extern void BSFixedStringCS_ctor_char(BSFixedString* value, const char* text);
extern void atexit_PipboyCompanionService_CommandArgumentsKeySC();
extern int atexit_atonexit(void (*cleanup)());

void init_PipboyCompanionService_CommandArgumentsKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyCompanionService_CommandArgumentsKeySC, "args");
    atexit_atonexit(atexit_PipboyCompanionService_CommandArgumentsKeySC);
}
}   // namespace ns_init_PipboyCompanionService_CommandArgumentsKeySC

// @f4 0x142a772a0
namespace ns_init_PipboyCompanionService_CommandIdKeySC {
extern unsigned char PipboyCompanionService_CommandIdKeySC[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_PipboyCompanionService_CommandIdKeySC();

void init_PipboyCompanionService_CommandIdKeySC()
{
    BSFixedStringCS_ctor_char(PipboyCompanionService_CommandIdKeySC, "id");
    atexit_atonexit(atexit_PipboyCompanionService_CommandIdKeySC);
}
}   // namespace ns_init_PipboyCompanionService_CommandIdKeySC

// @f4 0x142a772d0
namespace ns_init_PipboyCompanionService_CommandTypeKeySC {
class BSFixedString;

extern BSFixedString PipboyCompanionService_CommandTypeKeySC;
extern void BSFixedStringCS_ctor_char(BSFixedString* value, const char* text);
extern void atexit_PipboyCompanionService_CommandTypeKeySC();
extern int atexit_atonexit(void (*cleanup)());

void init_PipboyCompanionService_CommandTypeKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyCompanionService_CommandTypeKeySC, "type");
    atexit_atonexit(atexit_PipboyCompanionService_CommandTypeKeySC);
}
}   // namespace ns_init_PipboyCompanionService_CommandTypeKeySC

// @f4 0x142a773c0
namespace ns_init_PipboyCompanionService_SettingsLangKeySC {
class BSFixedString;

extern BSFixedString PipboyCompanionService_SettingsLangKeySC;
extern void BSFixedStringCS_ctor_char(BSFixedString* value, const char* text);
extern void atexit_PipboyCompanionService_SettingsLangKeySC();
extern int atexit_atonexit(void (*cleanup)());

void init_PipboyCompanionService_SettingsLangKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyCompanionService_SettingsLangKeySC, "lang");
    atexit_atonexit(atexit_PipboyCompanionService_SettingsLangKeySC);
}
}   // namespace ns_init_PipboyCompanionService_SettingsLangKeySC

// @f4 0x142a773f0
namespace ns_init_PipboyCompanionService_SettingsVersionKeySC {
class BSFixedString;

extern BSFixedString PipboyCompanionService_SettingsVersionKeySC;
extern void BSFixedStringCS_ctor_char(BSFixedString* value, const char* text);
extern void atexit_PipboyCompanionService_SettingsVersionKeySC();
extern int atexit_atonexit(void (*cleanup)());

void init_PipboyCompanionService_SettingsVersionKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyCompanionService_SettingsVersionKeySC, "version");
    atexit_atonexit(atexit_PipboyCompanionService_SettingsVersionKeySC);
}
}   // namespace ns_init_PipboyCompanionService_SettingsVersionKeySC

// @f4 0x142a77420
namespace ns_init_DEG_15_PipboyCompanionService {
extern float DEG_1_PipboyCompanionService;
extern float real_41700000;
extern float DEG_15_PipboyCompanionService;

void init_DEG_15_PipboyCompanionService()
{
	DEG_15_PipboyCompanionService = real_41700000 * DEG_1_PipboyCompanionService;
}
}   // namespace ns_init_DEG_15_PipboyCompanionService

// @f4 0x142a77440
namespace ns_init_DEG_1_PipboyCompanionService {
extern float DEG_TO_RAD_PipboyCompanionService;
extern float DEG_1_PipboyCompanionService;

void init_DEG_1_PipboyCompanionService()
{
    DEG_1_PipboyCompanionService = DEG_TO_RAD_PipboyCompanionService;
}
}   // namespace ns_init_DEG_1_PipboyCompanionService

// @f4 0x142a77460
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_PipboyCompanionService {
extern unsigned char EmptyIdentifierSC_PipboyCompanionService[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PipboyCompanionService()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_PipboyCompanionService, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_PipboyCompanionService

// @f4 0x142a77470
namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyCompanionService {
extern float fHk2BSScaleSC_PipboyCompanionService;
extern float fBS2HkScaleSC_PipboyCompanionService;

float init_bhkConvert_fBS2HkScaleSC_PipboyCompanionService()
{
    fBS2HkScaleSC_PipboyCompanionService = 1.0f / fHk2BSScaleSC_PipboyCompanionService;
    return 1.0f / fHk2BSScaleSC_PipboyCompanionService;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyCompanionService

// @f4 0x142a77490
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyCompanionService {
extern float DEG_15_PipboyCompanionService;
extern float fMaxAngleToConsiderForwardC_PipboyCompanionService;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyCompanionService()
{
    fMaxAngleToConsiderForwardC_PipboyCompanionService = DEG_15_PipboyCompanionService;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyCompanionService

// @f4 0x142a774b0
namespace ns_init_Movement_Constants_fSmallAngleS_PipboyCompanionService {
extern float DEG_1_PipboyCompanionService;
extern float fSmallAngleS_PipboyCompanionService;

void init_Movement_Constants_fSmallAngleS_PipboyCompanionService()
{
    fSmallAngleS_PipboyCompanionService = DEG_1_PipboyCompanionService;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PipboyCompanionService

// @f4 0x142a774d0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyCompanionService {
extern float DEG_1_PipboyCompanionService;
extern float fSmallAngleSpeedS_PipboyCompanionService;

void init_Movement_Constants_fSmallAngleSpeedS_PipboyCompanionService()
{
    fSmallAngleSpeedS_PipboyCompanionService = DEG_1_PipboyCompanionService;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyCompanionService

// @f4 0x142a774f0
namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboyCompanionService {
extern float fBS2HkScaleSC_PipboyCompanionService;
extern float vBS2HkScaleSC_PipboyCompanionService;
extern float vBS2HkScaleSC_m128_f32_1_PipboyCompanionService;
extern float vBS2HkScaleSC_m128_f32_2_PipboyCompanionService;

void init_bhkConvert_vBS2HkScaleSC_PipboyCompanionService()
{
	vBS2HkScaleSC_PipboyCompanionService = fBS2HkScaleSC_PipboyCompanionService;
	vBS2HkScaleSC_m128_f32_1_PipboyCompanionService = fBS2HkScaleSC_PipboyCompanionService;
	vBS2HkScaleSC_m128_f32_2_PipboyCompanionService = fBS2HkScaleSC_PipboyCompanionService;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboyCompanionService

// @f4 0x142a77520
namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboyCompanionService {
extern float fHk2BSScaleSC_PipboyCompanionService;
extern float vHk2BSScaleSC_PipboyCompanionService;
extern float vHk2BSScaleSC_m128_f32_1_PipboyCompanionService;
extern float vHk2BSScaleSC_m128_f32_2_PipboyCompanionService;

void init_bhkConvert_vHk2BSScaleSC_PipboyCompanionService()
{
	vHk2BSScaleSC_PipboyCompanionService = fHk2BSScaleSC_PipboyCompanionService;
	vHk2BSScaleSC_m128_f32_1_PipboyCompanionService = fHk2BSScaleSC_PipboyCompanionService;
	vHk2BSScaleSC_m128_f32_2_PipboyCompanionService = fHk2BSScaleSC_PipboyCompanionService;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboyCompanionService

// @f4 0x142bc7950
namespace ns_atexit_PipboyCompanionService_CommandArgumentsKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyCompanionService_CommandArgumentsKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyCompanionService_CommandArgumentsKeySC() { BSFixedStringCS_dtor(&PipboyCompanionService_CommandArgumentsKeySC); }
}   // namespace ns_atexit_PipboyCompanionService_CommandArgumentsKeySC

// @f4 0x142bc7960
namespace ns_atexit_PipboyCompanionService_CommandIdKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyCompanionService_CommandIdKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyCompanionService_CommandIdKeySC() { BSFixedStringCS_dtor(&PipboyCompanionService_CommandIdKeySC); }
}   // namespace ns_atexit_PipboyCompanionService_CommandIdKeySC

// @f4 0x142bc7970
namespace ns_atexit_PipboyCompanionService_CommandTypeKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyCompanionService_CommandTypeKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyCompanionService_CommandTypeKeySC() { BSFixedStringCS_dtor(&PipboyCompanionService_CommandTypeKeySC); }
}   // namespace ns_atexit_PipboyCompanionService_CommandTypeKeySC

// @f4 0x142bc7980
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyCompanionService {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_3[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_3;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyCompanionService

// @f4 0x142bc7a10
namespace ns_atexit_PipboyCompanionService_SettingsLangKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyCompanionService_SettingsLangKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyCompanionService_SettingsLangKeySC() { BSFixedStringCS_dtor(&PipboyCompanionService_SettingsLangKeySC); }
}   // namespace ns_atexit_PipboyCompanionService_SettingsLangKeySC

// @f4 0x142bc7a20
namespace ns_atexit_PipboyCompanionService_SettingsVersionKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyCompanionService_SettingsVersionKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyCompanionService_SettingsVersionKeySC() { BSFixedStringCS_dtor(&PipboyCompanionService_SettingsVersionKeySC); }
}   // namespace ns_atexit_PipboyCompanionService_SettingsVersionKeySC
