// Functions of game/interface/PipboyThrottleManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include <type_traits>
#include <stdint.h>
#include "shared/OwnedObject.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/ScatterEntry.h"
#include "fields/PipboyThrottleManager.h"
#include "shared/IPipboyThrottledValue.h"
#include "BSTScatterTable.h"
#include "BSTHashMap.h"

// @f4 0x140c46a80  game/interface/PipboyThrottleManager.cpp:17
namespace ns_PipboyThrottleManager_ctor {
class PipboyThrottleManager;
extern char BSTScatterTableKernel_deadbeef_IPipboyThrottledValue;

void* PipboyThrottleManager_ctor(PipboyThrottleManager* rcx)
{
    *(uint64_t*)((uint8_t*)rcx + 0x0c) = 0;
    ((fields::PipboyThrottleManager *)rcx)->ValueMap_uiLastFree = 0;
    *(void* *)&((fields::PipboyThrottleManager *)rcx)->ValueMap_pTerminator = (void*)&BSTScatterTableKernel_deadbeef_IPipboyThrottledValue;
    *(uint64_t *)&((fields::PipboyThrottleManager *)rcx)->ValueMap_pTable = 0;
    return rcx;
}
}   // namespace ns_PipboyThrottleManager_ctor

// @f4 0x140c46ab0  game/interface/PipboyThrottleManager.cpp:22
namespace ns_PipboyThrottleManager_dtor {
struct PipboyThrottleManager;

struct PipboyThrottleManager
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor_IPipboyThrottledValue(void*);

void PipboyThrottleManager_dtor(PipboyThrottleManager* apArg1)
{
    BSTScatterTableBase_dtor_IPipboyThrottledValue(&apArg1->m8);
}
}   // namespace ns_PipboyThrottleManager_dtor

// @f4 0x140c46ac0  game/interface/PipboyThrottleManager.cpp:29
namespace ns_PipboyThrottleManager_Register {
unsigned char BSTScatterTableKernel_SetAt_IPipboyThrottledValue_NoOpPreviousValueFunctor(__int64, __int64, int, __int64, __int64, __int64);
void BSTScatterTableBase_Rehash_IPipboyThrottledValue(__int64);
void BSCRC32_GenerateCRC_2(__int64, int, int);

void PipboyThrottleManager_Register(__int64 self, __int64 apValue, unsigned int aId)
{
    __int64 v1003;
    unsigned int v1004;
    __int64 v1005;
    unsigned int v1006;
    unsigned int v1020;
    int v_lh3;
    __int64 v1021;
    __int64 v1022;
    __int64 v1023;
    unsigned int v1024;
    __int64 v1025;
    __int64 v1026;
    unsigned char noOpPreviousValueFunctor;
    __int64 v1040;
    __int64 v1054;
    __int64 v1055;
    __int64 v1056;
    __int64 v1057;
    unsigned int v1058;
    __int64 v1059;
    unsigned char noOpPreviousValueFunctor2;
    char v_lh0;
    v1003 = (__int64)((__int64)(self) + (__int64)8);
    v1004 = (unsigned int)((unsigned int)(aId));
    v1005 = (__int64)((__int64)&v_lh3);
    v1006 = (unsigned int)((unsigned int)0);
    BSCRC32_GenerateCRC_2((__int64)(v1005), (int)((int)(v1004)), (int)((int)(v1006)));
    v1020 = (unsigned int)(v_lh3);
    v1021 = (__int64)(*(__int64*)((char*)(v1003) + 32));
    v1022 = (__int64)((__int64)&v_lh0);
    v1023 = (__int64)((__int64)&aId);
    v1024 = (unsigned int)(v1020);
    v1025 = (__int64)((__int64)&apValue);
    v1026 = (__int64)(v1003);
    noOpPreviousValueFunctor = (unsigned char)BSTScatterTableKernel_SetAt_IPipboyThrottledValue_NoOpPreviousValueFunctor((__int64)(v1026), (__int64)(v1021), (int)((int)(v1024)), (__int64)(v1023), (__int64)(v1025), (__int64)(v1022));
    if (noOpPreviousValueFunctor == (unsigned char)0) {
        do {
            v1040 = (__int64)(v1003);
            BSTScatterTableBase_Rehash_IPipboyThrottledValue((__int64)(v1040));
            v1054 = (__int64)(*(__int64*)((char*)(v1003) + 32));
            v1055 = (__int64)((__int64)&v_lh0);
            v1056 = (__int64)((__int64)&apValue);
            v1057 = (__int64)((__int64)&aId);
            v1058 = (unsigned int)(v1020);
            v1059 = (__int64)(v1003);
            noOpPreviousValueFunctor2 = (unsigned char)BSTScatterTableKernel_SetAt_IPipboyThrottledValue_NoOpPreviousValueFunctor((__int64)(v1059), (__int64)(v1054), (int)((int)(v1058)), (__int64)(v1057), (__int64)(v1056), (__int64)(v1055));
        } while (noOpPreviousValueFunctor2 == (unsigned char)0);
    }
    return;
}
}   // namespace ns_PipboyThrottleManager_Register

// @f4 0x140c46b60  game/interface/PipboyThrottleManager.cpp:37
namespace ns_PipboyThrottleManager_Unregister {
// src: PC_PDB_2019 0x140c46b60 (declaration types; members are read and written at byte offsets)

extern uint8_t* imp_memcpy_s;
void BSCRC32_GenerateCRC_2(uint8_t*, uint32_t, uint32_t);

void PipboyThrottleManager_Unregister(uint8_t* self, uint8_t* apValue, uint32_t aId)
{
    uint32_t h8;
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t t0;
    uint64_t t1;
    uint64_t t2;
    BSCRC32_GenerateCRC_2((uint8_t*)&h8, aId, 0);
    if ((*(uint64_t *)&((fields::PipboyThrottleManager *)self)->ValueMap_pTable != (uint64_t)0)) {
        if ((*(uint64_t*)(((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::PipboyThrottleManager *)self)->ValueMap_pTable + (((uint64_t)(((fields::PipboyThrottleManager *)self)->ValueMap_uiSize - 1) & (uint64_t)h8) + (((uint64_t)(((fields::PipboyThrottleManager *)self)->ValueMap_uiSize - 1) & (uint64_t)h8) * (uint64_t)2)) * 8) + 0x10) != (uint64_t)0)) {
            v0 = 0;
            v1 = (*(uint64_t *)&((fields::PipboyThrottleManager *)self)->ValueMap_pTable + ((((uint64_t)(((fields::PipboyThrottleManager *)self)->ValueMap_uiSize - 1) & (uint64_t)h8) + (((uint64_t)(((fields::PipboyThrottleManager *)self)->ValueMap_uiSize - 1) & (uint64_t)h8) * (uint64_t)2)) * (uint64_t)8));
            do {
                t0 = *(uint64_t*)((uint8_t*)(uint8_t*)v1 + 0x10);
                if ((*(uint32_t*)((uint8_t*)(uint8_t*)v1) == aId)) {
                    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)v1 + 0x10);
                    if ((t1 == *(uint64_t *)&((fields::PipboyThrottleManager *)self)->ValueMap_pTerminator)) {
                        if ((v0 != (uint64_t)0)) {
                            *(uint64_t*)((uint8_t*)(uint8_t*)v0 + 0x10) = *(uint64_t *)&((fields::PipboyThrottleManager *)self)->ValueMap_pTerminator;
                            v2 = v0;
                        } else {
                            v2 = (uint64_t)0;
                        }
                        *(uint64_t*)((uint8_t*)(uint8_t*)v1 + 0x10) = (uint64_t)0;
                        ((fields::PipboyThrottleManager *)self)->ValueMap_uiFree = (((fields::PipboyThrottleManager *)self)->ValueMap_uiFree + 1);
                        return;
                    } else {
                        *(uint64_t*)((uint8_t*)(uint8_t*)v1 + 0x10) = (uint64_t)0;
                        ((void (*)(uint64_t, uint32_t, uint64_t, uint32_t))imp_memcpy_s)(v1, 0x18, t1, 0x18);
                        *(uint64_t*)((uint8_t*)(uint8_t*)t1 + 0x10) = (uint64_t)0;
                        ((fields::PipboyThrottleManager *)self)->ValueMap_uiFree = (((fields::PipboyThrottleManager *)self)->ValueMap_uiFree + 1);
                        return;
                    }
                }
                v0 = v1;
                v1 = t0;
            } while ((v1 != *(uint64_t *)&((fields::PipboyThrottleManager *)self)->ValueMap_pTerminator));
            t2 = *(uint64_t *)&((fields::PipboyThrottleManager *)self)->ValueMap_pTerminator;
            return;
        } else {
            return;
        }
    } else {
        return;
    }
}
}   // namespace ns_PipboyThrottleManager_Unregister

// @f4 0x140c46c30  game/interface/PipboyThrottleManager.cpp:43
namespace ns_PipboyThrottleManager_Update {
// addr: 0x140c46c30
// src: reasoned from PC_PDB_2019 0x140c46c30

struct IPipboyThrottledValue  // src: PDB 1.10.155
{
    virtual void Update() = 0;
};

struct BSTScatterTableEntry  // src: PDB 1.10.155
{
    unsigned int Key;                  // 0x00
    IPipboyThrottledValue* Value;      // 0x08
    BSTScatterTableEntry* pNext;       // 0x10
};  // size 0x18

struct BSTHashMap  // src: PDB 1.10.155
{
    char pad0[0x0c];                   // 0x00
    unsigned int uiSize;               // 0x0c
    char pad1[0x18];                   // 0x10
    BSTScatterTableEntry* pTable;      // 0x28
};  // size 0x30

struct PipboyThrottleManager  // src: PC_PDB_2019 0x140c46c30
{
    BSTHashMap ValueMap;               // 0x00
    void Update();
};

static inline bool IsSlotUnused(const BSTScatterTableEntry* cur, const BSTScatterTableEntry* end)
{
    return cur < end && cur->pNext == nullptr;
}

void PipboyThrottleManager::Update()  // src: PC_PDB_2019 0x140c46c30
{
    BSTScatterTableEntry* end = nullptr;
    BSTScatterTableEntry* current = nullptr;
    BSTScatterTableEntry* bound = nullptr;
    if (ValueMap.pTable != nullptr)
    {
        bound = &ValueMap.pTable[ValueMap.uiSize];
        current = ValueMap.pTable;
        while (IsSlotUnused(current, bound))
            ++current;
    }
    if (ValueMap.pTable != nullptr)
        end = &ValueMap.pTable[ValueMap.uiSize];
    while (current != end)
    {
        current->Value->Update();
        do
            ++current;
        while (current < bound && current->pNext == nullptr);
    }
}
}   // namespace ns_PipboyThrottleManager_Update

// @f4 0x140c46cc0  game/interface/PipboyThrottleManager.cpp:45
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t PipboyThrottleManager_lambda_e0892cdc_operator_call(void* self, void* parameter0, char* registeredValue)
{
    reinterpret_cast<IPipboyThrottledValue*>(registeredValue)->Update();
    return 1;
}

// @f4 0x140c46ce0  game/interface/PipboyThrottleManager.cpp:48
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t PipboyThrottleManager_lambda_e0892cdc_helper_func_cdecl(void* parameter0, char* registeredValue)
{
    reinterpret_cast<IPipboyThrottledValue*>(registeredValue)->Update();
    return 1;
}

// @f4 0x140c46d10  bscore/BSTScatterTable.h:606
template bool BSTDefaultScatterTable<unsigned int, IPipboyThrottledValue*>::TableKernel::ConditionalRemoveAt(BSTDefaultScatterTable<unsigned int, IPipboyThrottledValue*>::TableEntry*, unsigned int, const unsigned int&, BSTDefaultScatterTable<unsigned int, IPipboyThrottledValue*>::TableKernel::AlwaysMatchExtractValueFunctor&);

// @f4 0x140c46df0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_IPipboyThrottledValue {
struct Obj {
    void (**vtbl)(...);
    void Call0() {
        reinterpret_cast<void (*)(Obj*)>(vtbl[0])(this);
    }
};
struct Entry {
    uint64_t key;
    Obj* val;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;

    Iter(Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry* entries;

    Iter Begin() const {
        return Iter(entries, cap);
    }

    Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: PC_PDB_2019 0x140c46df0
void TraverseEntries(Table* table) {
    Iter it = table->Begin();
    Entry* end = table->End();
    while (it.cur != end) {
        it.cur->val->Call0();
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_IPipboyThrottledValue

// @f4 0x140c46e80  bscore/BSTScatterTable.h:962
template void BSTDefaultScatterTable<unsigned int, IPipboyThrottledValue*>::TableBase::KillTable(void (&)(const unsigned int&, IPipboyThrottledValue* const&), bool);

// @f4 0x140c46f40  bscore/BSTScatterTable.h:438
template bool BSTDefaultScatterTable<unsigned int, IPipboyThrottledValue*>::TableKernel::SetAt(BSTDefaultScatterTable<unsigned int, IPipboyThrottledValue*>::TableEntry*, unsigned int, const unsigned int&, IPipboyThrottledValue* const&, BSTDefaultScatterTable<unsigned int, IPipboyThrottledValue*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x140c470b0  bscore/BSTScatterTable.h:1058
template bool BSTDefaultScatterTable<unsigned int, IPipboyThrottledValue*>::TableBase::SetAtImpl(const unsigned int&, IPipboyThrottledValue* const&, BSTDefaultScatterTable<unsigned int, IPipboyThrottledValue*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x140c472a0  bscore/BSTScatterTable.h:1024
template BSTDefaultScatterTable<unsigned int, IPipboyThrottledValue*>::TableBase::~BSTScatterTableBase();

// @f4 0x140c473f0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_IPipboyThrottledValue {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_IPipboyThrottledValue(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_IPipboyThrottledValue

// @f4 0x140c47440  bscore/BSTScatterTable.h:1665
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);
template BSTScatterTableEntry<unsigned int, IPipboyThrottledValue*, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, IPipboyThrottledValue*, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x140c474f0  bscore/BSTScatterTable.h:1666
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, IPipboyThrottledValue*, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned int, IPipboyThrottledValue*, BSTScatterTableDefaultKVStorage>*) const;

// @f4 0x140c47570  bscore/BSTScatterTable.h:236
template BSTDefaultScatterTable<unsigned int, IPipboyThrottledValue*>::TableEntry* BSTDefaultScatterTable<unsigned int, IPipboyThrottledValue*>::TableKernel::GetNewEntry(BSTDefaultScatterTable<unsigned int, IPipboyThrottledValue*>::TableEntry*);

// @f4 0x140c47640  bscore/BSTScatterTable.h:148
template void BSTDefaultScatterTable<unsigned int, IPipboyThrottledValue*>::TableKernel::NoOpFunctor(const unsigned int&, IPipboyThrottledValue* const&);

// @f4 0x140c47650  bscore/BSTScatterTable.h:1615
template const unsigned int& BSTScatterTableDefaultKVStorage<unsigned int, IPipboyThrottledValue*>::QKey() const;

// @f4 0x140c47660  bscore/BSTScatterTable.h:77
template const unsigned int& BSTScatterTableEntry<unsigned int, IPipboyThrottledValue*, BSTScatterTableDefaultKVStorage>::QKey() const;

// @f4 0x140c47670  bscore/BSTScatterTable.h:163
template BSTDefaultScatterTable<unsigned int, IPipboyThrottledValue*>::TableEntry* BSTDefaultScatterTable<unsigned int, IPipboyThrottledValue*>::TableKernel::QTerminatorAddr();

// @f4 0x140c47680  bscore/BSTScatterTable.h:1616
template IPipboyThrottledValue* const& BSTScatterTableDefaultKVStorage<unsigned int, IPipboyThrottledValue*>::QValue() const;

// @f4 0x140c47690  bscore/BSTScatterTable.h:78
template IPipboyThrottledValue* const& BSTScatterTableEntry<unsigned int, IPipboyThrottledValue*, BSTScatterTableDefaultKVStorage>::QValue() const;

// @f4 0x140c476a0  bscore/BSTScatterTable.h:916
template void BSTDefaultScatterTable<unsigned int, IPipboyThrottledValue*>::TableBase::Rehash();

// @f4 0x140c477b0  bscore/bsthashmap.h:228
template bool BSTHashMap<unsigned int, IPipboyThrottledValue*>::MapBase::RemoveAt(const unsigned int&, IPipboyThrottledValue*&);

// @f4 0x140c47810  bscore/BSTScatterTable.h:681
template bool BSTDefaultScatterTable<unsigned int, IPipboyThrottledValue*>::TableKernel::RemoveAt(BSTDefaultScatterTable<unsigned int, IPipboyThrottledValue*>::TableEntry*, unsigned int, const unsigned int&, IPipboyThrottledValue*&);

// @f4 0x140c47840  bscore/BSTScatterTable.h:1150
template bool BSTDefaultScatterTable<unsigned int, IPipboyThrottledValue*>::TableBase::RemoveAtImpl(const unsigned int&, IPipboyThrottledValue*&);

// @f4 0x140c478b0  bscore/BSTScatterTable.h:370
template bool BSTDefaultScatterTable<unsigned int, IPipboyThrottledValue*>::TableKernel::SetAt(BSTDefaultScatterTable<unsigned int, IPipboyThrottledValue*>::TableEntry*, unsigned int, BSTDefaultScatterTable<unsigned int, IPipboyThrottledValue*>::TableEntry*);

// @f4 0x140c47a00  bscore/BSTScatterTable.h:1077
template bool BSTDefaultScatterTable<unsigned int, IPipboyThrottledValue*>::TableBase::SetAtImpl(const unsigned int&, IPipboyThrottledValue* const&);
