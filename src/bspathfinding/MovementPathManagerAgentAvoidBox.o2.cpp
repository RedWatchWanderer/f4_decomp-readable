// Functions of bspathfinding/MovementPathManagerAgentAvoidBox in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "IMovementInterface.h"
#include <DirectXMath.h>

// @f4 0x14254d020
namespace ns_SkipJumpNode_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void IMovementQueryPathFollowing_INodeVisitor_dtor(void*, int);

void* SkipJumpNode_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    IMovementQueryPathFollowing_INodeVisitor_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_SkipJumpNode_scalar_deleting_dtor

// @f4 0x14254d080
namespace ns_BSTCreateFactoryManager_unsigned_int_BSPathingLockData_64_Create {
class BSFixedString;
class FactoryManager;

class FactoryCreator
{
public:
    virtual ~FactoryCreator();
    virtual void* Create();
};

FactoryManager* BSTSingletonImplicit_QInstance_PathingLockData();
FactoryCreator* BSTFactoryManager_GetFactory_MovementPathManagerAgentAvoidBox(FactoryManager* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName(const BSFixedString& name)
{
    void* result = 0;
    FactoryCreator* creator = BSTFactoryManager_GetFactory_MovementPathManagerAgentAvoidBox(BSTSingletonImplicit_QInstance_PathingLockData(), name);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace ns_BSTCreateFactoryManager_unsigned_int_BSPathingLockData_64_Create

// @f4 0x14254d0c0
namespace ns_BSTDerivedCreator_MovementPathManagerAgentAvoidBox_MovementAgent_Create {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MovementAgent;

class MovementPathManagerAgentAvoidBox;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
MovementAgent* MovementPathManagerAgentAvoidBox_ctor(void* memory);  // MovementPathManagerAgentAvoidBox's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<MovementPathManagerAgentAvoidBox, MovementAgent>'s vtable, shared by the factory classes built on it). Makes a new MovementPathManagerAgentAvoidBox on the
// engine heap for this creator.
MovementAgent* Create(BSTDerivedCreator<MovementPathManagerAgentAvoidBox, MovementAgent>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb8, 0, false);
    if (memory) {
        return MovementPathManagerAgentAvoidBox_ctor(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_MovementPathManagerAgentAvoidBox_MovementAgent_Create

// @f4 0x14254d110
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_MovementPathManagerAgentAvoidBox_MovementAgent_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
class MovementAgent {
public:
    virtual ~MovementAgent();
};
#endif

void BSTDerivedCreator_MovementPathManagerAgentAvoidBox_MovementAgent_Destroy(void*, MovementAgent* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_MovementPathManagerAgentAvoidBox_MovementAgent_Destroy
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x14254d130
namespace ns_BSTHashMapBase_GetAt_u_int_IBSTCreator_BSPathingLockData {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_u_int_IBSTCreator_BSPathingLockData(void*);

void BSTHashMapBase_GetAt_u_int_IBSTCreator_BSPathingLockData(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_u_int_IBSTCreator_BSPathingLockData(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_u_int_IBSTCreator_BSPathingLockData

// @f4 0x14254d140
namespace ns_BSTScatterTableKernel_GetAt_MovementPathManagerAgentAvoidBox_2 {
// One entry of the hash map: key, value, chain link.
struct Entry {
    uint32_t key;            // 00
    void* value;             // 08
    Entry* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry* sentinel;   // 10 (end of chain)

    Entry* BSTScatterTableKernel_GetAt_MovementPathManagerAgentAvoidBox_2(Entry* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry* ScatterTable::BSTScatterTableKernel_GetAt_MovementPathManagerAgentAvoidBox_2(Entry* entries, uint32_t hash, const uint32_t& key)
{
    Entry* result = NULL;
    if (entries != NULL)
    {
        Entry* entry = &entries[hash & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_MovementPathManagerAgentAvoidBox_2

// @f4 0x14254d1a0
namespace ns_BSTScatterTableBase_GetAtImpl_u_int_IBSTCreator_BSPathingLockData {
extern "C" void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry { uint32_t key; void* value; Entry* next; };

struct Table {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry* sentinel;
    uint8_t pad18[0x600];
    Entry* entries;

    __forceinline Entry* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

// src: reasoned name (hash-table get: copies the mapped value out when the key is present)
bool ScatterTableGet(Table* table, const uint32_t& key, void*& value)
{
    Entry* entry = table->find(key);
    bool found = entry != 0;
    if (found)
        value = entry->value;
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_u_int_IBSTCreator_BSPathingLockData

// @f4 0x14254d240
namespace ns_BSTFactoryManager_GetFactory_MovementPathManagerAgentAvoidBox {
extern "C" void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);

struct ScatterEntry { uint32_t key; void* value; ScatterEntry* next; };

struct ScatterTable {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry* sentinel;
    uint8_t pad18[0x600];
    ScatterEntry* entries;

    __forceinline ScatterEntry* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x8];
    ScatterTable table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* self, const uint32_t& key)
{
    void* value = 0;
    ScatterEntry* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace ns_BSTFactoryManager_GetFactory_MovementPathManagerAgentAvoidBox

// @f4 0x14254d320
namespace ns_BSTPathingFactoryManager_Read_MovementPathManagerAgentAvoidBox {
struct BSStream {
    void (**vtbl)(void);
    __forceinline void ReadU32(uint32_t& out) {
        ((void (*)(BSStream*, uint32_t&))vtbl[4])(this, out);
    }
};

struct PathingObj {
    void (**vtbl)(void);
    volatile long refCount;

    __forceinline void Read(BSStream* stream) {
        ((void (*)(PathingObj*, BSStream*))vtbl[6])(this, stream);
    }
    __forceinline void Delete() {
        ((void (*)(PathingObj*, int32_t))vtbl[0])(this, 1);
    }
};

struct Creator {
    void (**vtbl)(void);
    __forceinline PathingObj* Create() {
        return ((PathingObj* (*)(Creator*))vtbl[1])(this);
    }
};

struct FactoryEntry {
    uint32_t key;
    uint32_t unk04;
    Creator* creator;
    FactoryEntry* next;
};

struct FactoryManager {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint8_t unk10[0x08];
    FactoryEntry* sentinel;
    uint8_t unk20[0x600];
    FactoryEntry* entries;

    __forceinline FactoryEntry* Find(uint32_t key, uint32_t hash) {
        FactoryEntry* found = 0;
        if (entries != 0) {
            FactoryEntry* e = &entries[hash & (capacity - 1)];
            if (e != 0 && e->next != 0) {
                do {
                    if (e->key == key) {
                        found = e;
                        break;
                    }
                    e = e->next;
                } while (e != 0 && e != sentinel);
            }
        }
        return found;
    }
};

struct SmartPtr {
    PathingObj* ptr;

    __forceinline void Assign(PathingObj* p) {
        PathingObj* old = ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old) {
                if (_InterlockedDecrement(&old->refCount) == 0) {
                    old->Delete();
                }
            }
        }
    }

    __forceinline void Clear() {
        if (ptr != 0) {
            PathingObj* old = ptr;
            ptr = 0;
            if (old && (_InterlockedExchangeAdd(&old->refCount, -1) - 1) == 0) {
                old->Delete();
            }
        }
    }
};

extern "C" {
FactoryManager& BSTSingletonImplicit_QInstance_PathingLockData();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t& outCrc, uint32_t val, uint32_t seed);
}

// src: PC_PDB_2019 0x14254d320
bool Read_14254d320(BSStream* stream, SmartPtr& outPtr) {
    uint32_t typeId;
    stream->ReadU32(typeId);
    if (typeId != 0) {
        PathingObj* created = 0;
        FactoryManager& mgr = BSTSingletonImplicit_QInstance_PathingLockData();
        uint32_t crc;
        BSCRC32_GenerateCRC_u_int_u_int_u_int(crc, typeId, 0);
        FactoryEntry* e = mgr.Find(typeId, crc);
        if (e != 0 && e->creator != 0) {
            created = e->creator->Create();
        }
        outPtr.Assign(created);
        outPtr.ptr->Read(stream);
    } else {
        outPtr.Clear();
    }
    return true;
}
}   // namespace ns_BSTPathingFactoryManager_Read_MovementPathManagerAgentAvoidBox

// @f4 0x14254d460
namespace ns_MovementAvoidBoxResultSignal_TryGet {
// A reference-counted object whose first virtual slot destroys it.  src: reasoned name
struct RefCounted {
    virtual void DeleteThis(uint32_t flags);
    int32_t refCount;   // +0x08
};

// A slot carrying a small id and a reference-counted object.  src: reasoned name
struct Slot {
    uint32_t id;            // +0x00
    uint32_t pad04;         // +0x04
    RefCounted* object;     // +0x08
};

// The source slot also owns the hand-off state word.  src: reasoned name
struct SourceSlot {
    uint32_t id;            // +0x00
    uint32_t pad04;         // +0x04
    RefCounted* object;     // +0x08
    uint32_t state;         // +0x10
};

// Copies the slot while its state word is free, returning whether it did.
// src: reasoned name
bool MovementAvoidBoxResultSignal_TryGet(SourceSlot* self, Slot* result)
{
    bool taken = _InterlockedCompareExchange((long*)&self->state, -1, 1) == 1;

    if (taken) {
        result->id = self->id;

        RefCounted* object = self->object;
        RefCounted* previous = result->object;
        if (object != previous) {
            if (object != NULL)
                _InterlockedIncrement((long*)&object->refCount);

            result->object = object;

            if (previous != NULL && _InterlockedDecrement((long*)&previous->refCount) == 0)
                previous->DeleteThis(1);
        }

        _InterlockedExchange((long*)&self->state, 0);
    }

    return taken;
}
}   // namespace ns_MovementAvoidBoxResultSignal_TryGet

// @f4 0x14254d630
namespace ns_BSTPathingFactoryManager_Write_MovementPathManagerAgentAvoidBox {
class Stream
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void WriteCount(uint32_t count);   // 0x20
    bool BSTPathingFactoryManager_Write_MovementPathManagerAgentAvoidBox(class Item** item);
};

class Item
{
public:
    virtual void v0();
    virtual uint32_t GetCount();               // 0x08
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void Save(Stream* stream);   // 0x28
};

bool Stream::BSTPathingFactoryManager_Write_MovementPathManagerAgentAvoidBox(Item** item)
{
    if (*item)
    {
        uint32_t count = (*item)->GetCount();
        WriteCount(count);
        (*item)->Save(this);
        return true;
    }
    WriteCount(0);
    return true;
}
}   // namespace ns_BSTPathingFactoryManager_Write_MovementPathManagerAgentAvoidBox
