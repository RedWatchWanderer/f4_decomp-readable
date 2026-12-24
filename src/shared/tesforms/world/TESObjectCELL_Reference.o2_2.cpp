// Functions of shared/tesforms/world/TESObjectCELL_Reference in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <string.h>

// @f4 0x1403df4a0
namespace ns_lambda_3917b636_operator_call_TESObjectCELL_Reference {
extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_operator_call_TESObjectCELL_Reference(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_TESObjectCELL_Reference

// @f4 0x1403df4f0
namespace ns_lambda_4b841932_operator_call_TESObjectCELL_Reference {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(DispatchSink* sink, Record* record);

bool lambda_4b841932_operator_call_TESObjectCELL_Reference(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_4;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_TESObjectCELL_Reference

// @f4 0x1403df540
namespace ns_TESObjectCELL_HasUndeletedReferences {
struct Cls {
    uint8_t unk00[0x70];
    void** items;
    uint8_t unk78[0x8];
    uint32_t count;
};

extern "C" uint8_t TESObjectCELL_HasUndeletedReferences(Cls* self)
{
    uint32_t n = self->count;
    uint8_t result = 0;
    uint32_t i = 0;
    uint32_t one = 1;
    do {
        if (i >= n) {
            break;
        }
        void* item = self->items[i];
        if (item != nullptr) {
            uint32_t flags = *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(item) + 0x10);
            uint8_t bit = static_cast<uint8_t>(flags >> 5);
            if ((static_cast<uint8_t>(one) & bit) == 0) {
                result = static_cast<uint8_t>(one);
            }
        }
        ++i;
    } while (result == 0);
    return result;
}
}   // namespace ns_TESObjectCELL_HasUndeletedReferences

// @f4 0x1403df5a0
namespace ns_TESObjectCELL_CollectRefCounts {
class TESObjectREFR;

struct HandleRefObject
{
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;         // 0x08

    void DecRef()
    {
        if (((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct TESObject
{
    char pad00[0x1a];
    uint8_t formType;               // 0x1a
};

class TESObjectREFR
{
public:
    char pad00[0x10];
    uint32_t flags;                 // 0x10
    char pad14[0x20 - 0x14];
    HandleRefObject handleRef;   // 0x20
    char pad30[0xe0 - 0x30];
    TESObject* pBaseObject;         // 0xe0

    bool IsDeleted() const { return (flags >> 5) & 1; }
    void IncRef() { _InterlockedIncrement(&handleRef.refCount); }
    void DecRef() { handleRef.DecRef(); }
};

void TESObjectCELL_CellRefLockEnter(void* cell) throw();
void TESObjectCELL_CellRefLockLeave(void* cell) throw();

class TESObjectCELL
{
public:
    char pad00[0x70];
    TESObjectREFR** items;              // 0x70
    char pad78[0x80 - 0x78];
    int count;                          // 0x80

    void CollectRefCounts(bool abCountDeleted, unsigned int& aiOutAll, unsigned int* const apOutCounts);
};

// src: PC_PDB_2019 0x1403df5a0
void TESObjectCELL::CollectRefCounts(bool abCountDeleted, unsigned int& aiOutAll, unsigned int* const apOutCounts)
{
    TESObjectCELL_CellRefLockEnter(this);
    aiOutAll = 0;
    memset(apOutCounts, 0, 0x27c);
    for (int i = count - 1; i >= 0; --i)
    {
        TESObjectREFR* ref = items[i];
        if (ref)
        {
            ref->IncRef();
            if (!ref->IsDeleted() || abCountDeleted)
            {
                ++aiOutAll;
                ++apOutCounts[ref->pBaseObject->formType];
            }
            ref->DecRef();
        }
    }
    TESObjectCELL_CellRefLockLeave(this);
}
}   // namespace ns_TESObjectCELL_CollectRefCounts
