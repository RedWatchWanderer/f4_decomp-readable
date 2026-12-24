// Functions of shared/pathfinding/pathing/PathingLockData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include <stdint.h>
#include <cstdint>

// @f4 0x140779c10
namespace ns_lambda_3917b636_operator_call_PathingLockData {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_operator_call_PathingLockData(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(&BSTSingletonSDMBase_pinstanceS_4->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_PathingLockData

// @f4 0x140779c60
namespace ns_lambda_4b841932_operator_call_PathingLockData {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_PathingLockData(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_PathingLockData

// @f4 0x140779cb0
namespace ns_PathingLockData_ctor_void {
struct Member18
{
	char data[0x28];
};

struct Object
{
	void** pVtable;
	volatile unsigned int u8;
	char pad0c[0x4];
	volatile unsigned int u10;
	char pad14[0x4];
	Member18 k18;
	volatile unsigned char u40;
};
extern void* PathingLockData_vftable[];
void ActorLockData_ctor_void(void* apThis);

Object* PathingLockData_ctor_void(Object* apThis)
{
	apThis->u8 = 0;
	apThis->pVtable = PathingLockData_vftable;
	apThis->u10 = 0;
	ActorLockData_ctor_void(&apThis->k18);
	apThis->u40 = 1;
	return apThis;
}
}   // namespace ns_PathingLockData_ctor_void

// @f4 0x140779cf0
namespace ns_PathingLockData_ctor_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_bool {
uint8_t* InitializeFields0And8And10And18And20(uint8_t* fields) throw();

struct RefHolder
{
    virtual void Dummy0();
    virtual void Destroy() throw();
    volatile long refCount;
};

struct Found
{
    uint8_t pad[0x20];
    RefHolder holder;     // 0x20
};

struct Temp_ActorLockData_dtor
{
    ~Temp_ActorLockData_dtor() throw();
    uint8_t data[0x30];
};

Temp_ActorLockData_dtor* ActorLockData_ctor_Actor(Temp_ActorLockData_dtor* self, Found* found) throw();
void ActorLockData_operator_assign(void* dest, Temp_ActorLockData_dtor* src) throw();
void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const uint32_t* id, Found** out) throw();

struct Head
{
    Head() throw() : field08(0) {}
    uint32_t field08;               // 0x08
};

class PathingLockData : public Head
{
public:
    PathingLockData(const uint32_t* id, bool locked) throw();
    virtual void Dummy0();

    uint32_t pad0c;
    uint32_t field10;               // 0x10
    uint32_t pad14;
    uint8_t fields18[0x28];         // 0x18
    bool locked;                    // 0x40
};

PathingLockData::PathingLockData(const uint32_t* id, bool lockedFlag) throw() : field10(*id)
{
    InitializeFields0And8And10And18And20(fields18);
    locked = lockedFlag;
    Found* found = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(id, &found);
    Found* f = found;
    if (f)
    {
        {
            Temp_ActorLockData_dtor tmp;
            ActorLockData_operator_assign(fields18, ActorLockData_ctor_Actor(&tmp, f));
        }
        RefHolder* h = &f->holder;
        if (((_InterlockedExchangeAdd(&h->refCount, -1) - 1) & 0x3ff) == 0)
            h->Destroy();
    }
}
}   // namespace ns_PathingLockData_ctor_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_bool

// @f4 0x140779db0
namespace ns_PathingLockData_dtor {
struct Member18
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	Member18 k18;
};
extern void* PathingLockData_vftable[];
void ActorLockData_dtor(void* apThis);
extern void* BSPathingLockData_vftable[];

void PathingLockData_dtor(Object* apThis)
{
	apThis->pVtable = PathingLockData_vftable;
	ActorLockData_dtor(&apThis->k18);
	apThis->pVtable = BSPathingLockData_vftable;
}
}   // namespace ns_PathingLockData_dtor

// @f4 0x140779df0
namespace ns_PathingLockData_GetType {
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* id, const char* name, void* a, void* b);

// Reasoned: the id registered for "PathingLockData".
uint32_t PathingLockData_GetType(void* unused)
{
    uint32_t id;
    BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&id, "PathingLockData", NULL, NULL);
    return id;
}
}   // namespace ns_PathingLockData_GetType

// @f4 0x140779e20
namespace ns_PathingLockData_GetClassType {
uint64_t BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char string_479[];

uint32_t PathingLockData_GetClassType()
{
    uint32_t outputValue1;
    BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(reinterpret_cast<uintptr_t>(&outputValue1), reinterpret_cast<uintptr_t>(string_479), 0, 0);
    const uint32_t value2 = outputValue1;
    return value2;
}
}   // namespace ns_PathingLockData_GetClassType

// @f4 0x140779e50
namespace ns_PathingLockData_Copy {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern char PathingLockData_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_Allocate(void*, size_t, int, bool);
void ActorLockData_ctor_void(void*);
void ActorLockData_operator_assign(void*, void*);

struct Source {
    uint8_t pad0[0x10];
    uint32_t value;
};

void* PathingLockData_Copy(Source* src)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    uint8_t* mem = (uint8_t*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x48, 0, false);
    uint8_t* obj;
    if (mem)
    {
        *(uint32_t*)(mem + 8) = 0;
        ((void**)mem)[0] = (void*)PathingLockData_vftable;
        *(uint32_t*)(mem + 0x10) = 0;
        ActorLockData_ctor_void(mem + 0x18);
        mem[0x40] = 1;
        obj = mem;
    }
    else
    {
        obj = nullptr;
    }
    *(uint32_t*)(obj + 0x10) = src->value;
    ActorLockData_operator_assign(obj + 0x18, (uint8_t*)src + 0x18);
    return obj;
}
}   // namespace ns_PathingLockData_Copy

// @f4 0x140779ef0
namespace ns_PathingLockData_CanTraverse_PathingLockData {
// Reasoned: calls the fourth virtual with a zero value.
class PathingLockData_CanTraverse_PathingLockData_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();    virtual void Apply(void* arg, float* value); // 0x18

    void PathingLockData_CanTraverse_PathingLockData(void* arg);
};

void PathingLockData_CanTraverse_PathingLockData_Object::PathingLockData_CanTraverse_PathingLockData(void* arg)
{
    float value = 0.0f;
    Apply(arg, &value);
}
}   // namespace ns_PathingLockData_CanTraverse_PathingLockData

// @f4 0x140779f20
namespace ns_PathingLockData_CanTraverse_PathingLockData_2 {
// Reasoned: virtual 0x10 with an output flag that starts false.
class PathingLockData_CanTraverse_PathingLockData_2_Object
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void* Query(void* a, void* b, bool* found); // 0x10

    void* PathingLockData_CanTraverse_PathingLockData_2(void* a, void* b);
};

void* PathingLockData_CanTraverse_PathingLockData_2_Object::PathingLockData_CanTraverse_PathingLockData_2(void* a, void* b)
{
    bool found = false;
    return Query(a, b, &found);
}
}   // namespace ns_PathingLockData_CanTraverse_PathingLockData_2

// @f4 0x14077a200
namespace ns_PathingLockData_Read {
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

struct Handle
{
    uint32_t value;
};

struct Object
{
    uint64_t unk00;
};

struct Record
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Block
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct Stream
{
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
    virtual void unk50(bool& value);
    virtual void unk58();
    virtual void unk60(uint32_t& value);
};

struct Part
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t hActor;
    uint32_t unk14;
    Block LockData;
    bool bRespectMinUse;

// src: PC_PDB_2019 0x14077a200
    void PathingLockData_Read(Stream* arStream);
};

Record* TESForm_GetFormByNumericID(uint32_t id);
Handle* Actor_GetActorHandle(Object* actor, Handle* handle);
Block* ActorLockData_ctor_void(Block* p);
void ActorLockData_operator_assign(void* dest, const void* src);
void ActorLockData_dtor(void* p);

void Part::PathingLockData_Read(Stream* arStream)
{
    hActor = BSUntypedPointerHandle_21_5_hNull;
    ((Part*)this)[0].bRespectMinUse = true;

    bool bhasActor = false;
    arStream->unk50(bhasActor);
    if (bhasActor)
    {
        uint32_t uiactorID = 0;
        arStream->unk60(uiactorID);

        Record* form = TESForm_GetFormByNumericID(uiactorID);
        if (form != 0)
        {
            Object* actor = (form->formType == 0x41) ? (Object*)form : 0;
            if (actor != 0)
            {
                Handle handle;
                hActor = Actor_GetActorHandle(actor, &handle)->value;

                Block lockData;
                Block* lockDataPtr = ActorLockData_ctor_void(&lockData);
                ActorLockData_operator_assign(&LockData, lockDataPtr);
                ActorLockData_dtor(&lockData);
            }
        }
        arStream->unk50(bRespectMinUse);
    }
}
}   // namespace ns_PathingLockData_Read

// @f4 0x14077a2e0
namespace ns_lambda_e0750475_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_e0750475_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(&BSTSingletonSDMBase_pinstanceS->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_e0750475_operator_call

// @f4 0x14077a360
namespace ns_lambda_c8071656_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_c8071656_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(&BSTSingletonSDMBase_pinstanceS_2->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_c8071656_operator_call

// @f4 0x14077a410
namespace ns_lambda_c93e1ada_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c93e1ada_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_c93e1ada_operator_call

// @f4 0x14077a460
namespace ns_lambda_c93e1ada_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c93e1ada_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_c93e1ada_helper_func_cdecl

// @f4 0x14077a4e0
namespace ns_lambda_b8eaf45b_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_b8eaf45b_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_b8eaf45b_operator_call

// @f4 0x14077a500
namespace ns_lambda_b8eaf45b_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_b8eaf45b_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, item);
    return true;
}
}   // namespace ns_lambda_b8eaf45b_helper_func_cdecl

// @f4 0x14077a530
namespace ns_BSTScatterTableBase_KillTable_void_u_int_IBSTCreator_BSPathingLockData_bool {
typedef void (*VisitFn)(void* key, void* val);

void BSTScatterTableBase_KillTable_void_u_int_IBSTCreator_BSPathingLockData_bool(void* self, VisitFn fn, bool resetCount)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* entries = *reinterpret_cast<uint8_t**>(base + 0x618);
    if (entries != nullptr) {
        uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
        while (cap != 0) {
            --cap;
            if (*reinterpret_cast<void**>(entries + 0x10) != nullptr) {
                fn(entries, entries + 0x8);
                *reinterpret_cast<void**>(entries + 0x10) = nullptr;
            }
            entries += 0x18;
        }
        if (resetCount) {
            *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
            *reinterpret_cast<void**>(base + 0x618) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
    }
    uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
    *reinterpret_cast<uint32_t*>(base + 0x8) = cap;
    *reinterpret_cast<uint32_t*>(base + 0xc) = cap;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_u_int_IBSTCreator_BSPathingLockData_bool

// @f4 0x14077a5c0
namespace ns_BSTScatterTableKernel_SetAt_PathingLockData {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_PathingLockData(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_PathingLockData(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_PathingLockData(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_PathingLockData

// @f4 0x14077a730
namespace ns_BSTScatterTableBase_SetAtImpl_PathingLockData {
void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt_PathingLockData(char* map, void* entries, unsigned int hash, unsigned int* key, void* value, bool* inserted);
void BSTScatterTableBase_Rehash_PathingLockData(char* map);

// Inserts a key/value pair into the hash map, growing the table until the
// insert succeeds.
void BSTScatterTableBase_SetAtImpl_PathingLockData(char* map, unsigned int* key, void* value, bool* inserted)
{
    unsigned int hashOut;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hashOut, *key, 0);
    const unsigned int hash = hashOut;
    while (!BSTScatterTableKernel_SetAt_PathingLockData(map, *(void**)(map + 0x618), hash, key, value, inserted))
    {
        BSTScatterTableBase_Rehash_PathingLockData(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_PathingLockData

// @f4 0x14077a7e0
namespace ns_AutoRegisterCreator_ctor_PathingLockData {
class BSPathingLockData;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingLockData;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_BSPathingLockData(uint32_t& key, IBSTCreator<BSPathingLockData>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_PathingLockData();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<PathingLockData, BSPathingLockData >, BSTSmartPointerPathingFactoryManager<BSPathingLockData, 64 > > : public BSTDerivedCreator<PathingLockData, BSPathingLockData > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<BSPathingLockData>* creator = this;
        BSTSingletonImplicit_QInstance_PathingLockData()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_BSPathingLockData(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<PathingLockData, BSTSmartPointerPathingFactoryManager<BSPathingLockData, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<PathingLockData, BSPathingLockData >, BSTSmartPointerPathingFactoryManager<BSPathingLockData, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<PathingLockData, BSTSmartPointerPathingFactoryManager<BSPathingLockData, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<PathingLockData, BSPathingLockData >, BSTSmartPointerPathingFactoryManager<BSPathingLockData, 64 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_PathingLockData

// @f4 0x14077a830
namespace ns_AutoRegisterFactory_ctor_PathingLockData {
class BSPathingLockData;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingLockData;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_BSPathingLockData(uint32_t& key, IBSTCreator<BSPathingLockData>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_PathingLockData();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<PathingLockData, BSPathingLockData >, BSTSmartPointerPathingFactoryManager<BSPathingLockData, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingLockData>* creator = this;
    BSTSingletonImplicit_QInstance_PathingLockData()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_BSPathingLockData(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_PathingLockData

// @f4 0x14077aa70
namespace ns_BSTScatterTableBase_dtor_PathingLockData {
void BSTScatterTableKernel_NoOpFunctor_u_int_IBSTCreator_BSPathingLockData(char* entry, void** value);

// Destroys every occupied entry and resets the hash map to empty.
void BSTScatterTableBase_dtor_PathingLockData(char* map)
{
    char* entry = *(char**)(map + 0x618);
    if (entry)
    {
        unsigned int count = *(unsigned int*)(map + 4);
        while (count)
        {
            --count;
            if (*(void**)(entry + 0x10))
            {
                BSTScatterTableKernel_NoOpFunctor_u_int_IBSTCreator_BSPathingLockData(entry, (void**)(entry + 8));
                *(void**)(entry + 0x10) = 0;
            }
            entry += 0x18;
        }
        *(unsigned int*)(map + 4) = 0;
        *(unsigned int*)(map + 8) = 0;
        *(char**)(map + 0x618) = 0;
        *(unsigned int*)(map + 0xc) = 0;
    }
    else
    {
        *(unsigned int*)(map + 4) = 0;
        *(unsigned int*)(map + 8) = 0;
        *(unsigned int*)(map + 0xc) = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_PathingLockData

// @f4 0x14077abb0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_PathingLockData {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingLockData_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCreator_scalar_deleting_dtor_PathingLockData(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_BSPathingLockData_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_PathingLockData

// @f4 0x14077ac00
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_PathingLockData {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingLockData_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_PathingLockData(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_BSPathingLockData_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_PathingLockData

// @f4 0x14077ac50
namespace ns_BSTDerivedCreator_PathingLockData_BSPathingLockData_scalar_deleting_dtor {
class BSPathingLockData;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<PathingLockData, BSPathingLockData>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingLockData>* BSTDerivedCreator_PathingLockData_BSPathingLockData_ScalarDeletingDestructor(IBSTCreator<BSPathingLockData>* object, uint32_t flags)
{
    object->IBSTCreator<BSPathingLockData>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_PathingLockData_BSPathingLockData_scalar_deleting_dtor

// @f4 0x14077aca0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_PathingLockData {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_PathingLockData(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_PathingLockData

// @f4 0x14077acf0
namespace ns_IBSTCreator_BSPathingLockData_scalar_deleting_dtor {
class BSPathingLockData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI (IBSTCreator<BSPathingLockData> vtable slot 0, the scalar deleting destructor)
IBSTCreator<BSPathingLockData>* IBSTCreator_BSPathingLockData_ScalarDeletingDestructor(IBSTCreator<BSPathingLockData>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingLockData>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_IBSTCreator_BSPathingLockData_scalar_deleting_dtor

// @f4 0x14077ad40
namespace ns_BSPathingLockData_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSPathingLockData_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSPathingLockData_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSPathingLockData_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BSPathingLockData_scalar_deleting_dtor

// @f4 0x14077ad90
namespace ns_PathingLockData_scalar_deleting_dtor {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

struct PathingLockList;

void ActorLockData_dtor(PathingLockList* list) throw();

// Container of lock entries released by its destructor.
struct PathingLockList
{
    uint8_t data[0x10];

    ~PathingLockList() { ActorLockData_dtor(this); }
};

// Base of pathing lock data.
class BSPathingLockData
{
public:
    virtual ~BSPathingLockData() {}

    uint8_t pad08[0x10];
};

// Pathing lock data owning a list of locks.
class PathingLockData : public BSPathingLockData
{
public:
    ~PathingLockData() throw() {}

    PathingLockData* PathingLockData_scalar_deleting_dtor(uint32_t flags);

    PathingLockList locks;  // 0x18
};

// Deleting destructor: destroys the object and frees it when asked to.
PathingLockData* PathingLockData::PathingLockData_scalar_deleting_dtor(uint32_t flags)
{
    this->PathingLockData::~PathingLockData();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_PathingLockData_scalar_deleting_dtor

// @f4 0x14077ae30
namespace ns_BSTDerivedCreator_PathingLockData_BSPathingLockData_Create {
struct MemoryManager;
struct PathingLockStorage;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void ActorLockData_ctor_void(PathingLockStorage* storage) throw();

struct PathingLockStorage
{
    void* entries;
    uint64_t capacity;
    void* pendingEntries;
    uint64_t pendingCapacity;
    uint32_t count;

    PathingLockStorage() throw() { ActorLockData_ctor_void(this); }
};

struct RefCountedPathingData
{
    virtual void DeleteThis();
    uint32_t referenceCount;

    RefCountedPathingData() throw() : referenceCount(0) {}
};

struct PathingLockData : RefCountedPathingData
{
    virtual void DeleteThis();
    uint32_t ownerThread;
    PathingLockStorage storage;
    bool enabled;

    PathingLockData() throw() : ownerThread(0), enabled(true) {}
};

PathingLockData* BSTDerivedCreator_PathingLockData_BSPathingLockData_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(PathingLockData), 0, false);
    return new (memory) PathingLockData;
}
}   // namespace ns_BSTDerivedCreator_PathingLockData_BSPathingLockData_Create

// @f4 0x14077aec0
#pragma push_macro("BSPathingLockData_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_PathingLockData_BSPathingLockData_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingLockData_DESTRUCTOR_DECLARED
#define BSPathingLockData_DESTRUCTOR_DECLARED
class BSPathingLockData {
public:
    virtual ~BSPathingLockData();
};
#endif

void BSTDerivedCreator_PathingLockData_BSPathingLockData_Destroy(void*, BSPathingLockData* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_PathingLockData_BSPathingLockData_Destroy
#pragma pop_macro("BSPathingLockData_DESTRUCTOR_DECLARED")

// @f4 0x14077aee0
namespace ns_BSTScatterTableKernel_DestructEntry_PathingLockData {
void BSTScatterTableKernel_DestructEntry_PathingLockData(void* rcx)
{
    *(void**)((char*)rcx + 0x10) = nullptr;
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_PathingLockData

// @f4 0x14077aef0
namespace ns_BSTScatterTableKernel_GetNewEntry_PathingLockData {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_PathingLockData(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_PathingLockData

// @f4 0x14077afa0
namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int_IBSTCreator_BSPathingLockData {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_u_int_IBSTCreator_BSPathingLockData()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int_IBSTCreator_BSPathingLockData

// @f4 0x14077afb0
namespace ns_BSTSingletonImplicit_QInstance_PathingLockData {
// src: PC_PDB_2019 0x14077afb0
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<BSPathingLockData>,64,BSTSingletonImplicit> >::QInstance


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class BSPathingLockData;
// src: PC_PDB_2019 (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, const Creator*>)
template <class Key, class Creator>
struct FactoryMapEntry
{
    Key key;                            // 00
    const Creator* value;               // 08
    FactoryMapEntry* next;              // 10
};

// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char BSTScatterTableKernel_deadbeef_160;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&BSTScatterTableKernel_deadbeef_160), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[(N<=8?8:N<=16?16:N<=32?32:N<=64?64:N<=128?128:N<=256?256:N<=512?512:1024)];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<BSPathingLockData>, 64, BSTSingletonImplicit> FactoryInstance;

extern unsigned int BSTSingletonImplicit_initBarrier_17;
extern uint32_t BSTSingletonImplicit_local_static_guard_21;
extern FactoryInstance BSTSingletonImplicit_instance_17;
void atexit_BSTSingletonImplicit_instance_PathingLockData();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = BSTSingletonImplicit_initBarrier_17;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&BSTSingletonImplicit_initBarrier_17, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = BSTSingletonImplicit_initBarrier_17;
            } while (uiBarrier == 1);
        }
    }

    if (!(BSTSingletonImplicit_local_static_guard_21 & 1))
    {
        BSTSingletonImplicit_local_static_guard_21 |= 1;
        new (&BSTSingletonImplicit_instance_17) FactoryInstance;
        atexit(atexit_BSTSingletonImplicit_instance_PathingLockData);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_17 = 2;
    }
    return BSTSingletonImplicit_instance_17;
}
}   // namespace ns_BSTSingletonImplicit_QInstance_PathingLockData

// @f4 0x142a65860
namespace ns_init_DEG_15_PathingLockData {
extern float DEG_1_PathingLockData;
extern float DEG_15_PathingLockData;

// Derives one global setting from another at startup.
void init_DEG_15_PathingLockData()
{
    DEG_15_PathingLockData = DEG_1_PathingLockData * 15.0f;
}
}   // namespace ns_init_DEG_15_PathingLockData

// @f4 0x142a65880
namespace ns_init_DEG_1_PathingLockData {
extern float DEG_TO_RAD_PathingLockData;
extern float DEG_1_PathingLockData;

void init_DEG_1_PathingLockData()
{
    DEG_1_PathingLockData = DEG_TO_RAD_PathingLockData;
}
}   // namespace ns_init_DEG_1_PathingLockData

// @f4 0x142a658a0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_PathingLockData {
extern unsigned char EmptyIdentifierSC_PathingLockData[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PathingLockData()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_PathingLockData, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_PathingLockData

// @f4 0x142a658b0
namespace ns_init_bhkConvert_fBS2HkScaleSC_PathingLockData {
extern float fHk2BSScaleSC_PathingLockData;
extern float fBS2HkScaleSC_PathingLockData;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_PathingLockData()
{
    fBS2HkScaleSC_PathingLockData = 1.0f / fHk2BSScaleSC_PathingLockData;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_PathingLockData

// @f4 0x142a658d0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PathingLockData {
extern float DEG_15_PathingLockData;
extern float fMaxAngleToConsiderForwardC_PathingLockData;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PathingLockData()
{
    fMaxAngleToConsiderForwardC_PathingLockData = DEG_15_PathingLockData;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PathingLockData

// @f4 0x142a658f0
namespace ns_init_Movement_Constants_fSmallAngleS_PathingLockData {
extern float DEG_1_PathingLockData;
extern float fSmallAngleS_PathingLockData;

void init_Movement_Constants_fSmallAngleS_PathingLockData()
{
    fSmallAngleS_PathingLockData = DEG_1_PathingLockData;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PathingLockData

// @f4 0x142a65910
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PathingLockData {
extern float DEG_1_PathingLockData;
extern float fSmallAngleSpeedS_PathingLockData;

void init_Movement_Constants_fSmallAngleSpeedS_PathingLockData()
{
    fSmallAngleSpeedS_PathingLockData = DEG_1_PathingLockData;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PathingLockData

// @f4 0x142a65930
namespace ns_init_registerPathingLockData {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x618];
    void* m618; // +0x618
};

extern unsigned char AutoRegisterFactory_vftable_103[];
extern unsigned char AutoRegisterCreator_vftable_80[];
extern void* registerPathingLockData;
unsigned char BSTScatterTableKernel_SetAt_PathingLockData(Object2*, void*, int, void*, void*, void*);
Object* BSTSingletonImplicit_QInstance_PathingLockData();
void* BSTScatterTableBase_Rehash_PathingLockData(Object2*);
void* BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(void*, const char*, int, int);
void* BSCRC32_GenerateCRC_u_int_u_int_u_int(void*, int, int);
void atexit_atonexit(void (*)());
void atexit_registerPathingLockData();

void init_registerPathingLockData()
{
    {
        int tmp;
        int tmp2;
        void* tmp3;
        int tmp4;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&tmp, "PathingLockData", 0, 0);
        tmp2 = tmp;
        registerPathingLockData = AutoRegisterFactory_vftable_103;
        tmp3 = &registerPathingLockData;
        Object* result2 = (Object*)BSTSingletonImplicit_QInstance_PathingLockData();
        Object2* __restrict sub = (Object2*)&result2->m8;
        BSCRC32_GenerateCRC_u_int_u_int_u_int(&tmp4, tmp2, 0);
        int value5 = tmp4;
        unsigned char result4 = BSTScatterTableKernel_SetAt_PathingLockData(sub, (&sub->m618)[0], tmp4, &tmp2, &tmp3, &tmp);
        if (result4 == 0)
        {
            unsigned char result6;
            do
            {
                BSTScatterTableBase_Rehash_PathingLockData(sub);
                result6 = BSTScatterTableKernel_SetAt_PathingLockData(sub, sub->m618, value5, &tmp2, &tmp3, &tmp);
            } while (result6 == 0);
        }
    }
    registerPathingLockData = AutoRegisterCreator_vftable_80;
    atexit_atonexit(atexit_registerPathingLockData);
}
}   // namespace ns_init_registerPathingLockData

// @f4 0x142a65a20
namespace ns_init_bhkConvert_vBS2HkScaleSC_PathingLockData {
extern float fBS2HkScaleSC_PathingLockData;
extern float vBS2HkScaleSC_PathingLockData;
extern float vBS2HkScaleSC_m128_f32_1_PathingLockData;
extern float vBS2HkScaleSC_m128_f32_2_PathingLockData;

void init_bhkConvert_vBS2HkScaleSC_PathingLockData()
{
    const float defaultValue = fBS2HkScaleSC_PathingLockData;
    vBS2HkScaleSC_PathingLockData = defaultValue;
    vBS2HkScaleSC_m128_f32_1_PathingLockData = defaultValue;
    vBS2HkScaleSC_m128_f32_2_PathingLockData = defaultValue;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_PathingLockData

// @f4 0x142a65a50
namespace ns_init_bhkConvert_vHk2BSScaleSC_PathingLockData {
extern float fHk2BSScaleSC_PathingLockData;
extern float vHk2BSScaleSC_PathingLockData;
extern float vHk2BSScaleSC_m128_f32_1_PathingLockData;
extern float vHk2BSScaleSC_m128_f32_2_PathingLockData;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_PathingLockData()
{
    vHk2BSScaleSC_PathingLockData = fHk2BSScaleSC_PathingLockData;
    vHk2BSScaleSC_m128_f32_1_PathingLockData = fHk2BSScaleSC_PathingLockData;
    vHk2BSScaleSC_m128_f32_2_PathingLockData = fHk2BSScaleSC_PathingLockData;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_PathingLockData

// @f4 0x142bbe170
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PathingLockData {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PathingLockData

// @f4 0x142bbe210
namespace ns_atexit_BSTSingletonImplicit_instance_PathingLockData {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char instance_at_8_PathingLockData;
void BSTScatterTableBase_dtor_PathingLockData(void *object);

void atexit_BSTSingletonImplicit_instance_PathingLockData() { BSTScatterTableBase_dtor_PathingLockData(&instance_at_8_PathingLockData); }
}   // namespace ns_atexit_BSTSingletonImplicit_instance_PathingLockData

// @f4 0x142bbe220
namespace ns_atexit_registerPathingLockData {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_BSPathingLockData_vftable;
extern void* registerPathingLockData;

void atexit_registerPathingLockData()
{
    registerPathingLockData = &IBSTCreator_BSPathingLockData_vftable;
}
}   // namespace ns_atexit_registerPathingLockData
