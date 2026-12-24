// Functions of game/interface/SubtitleManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <stdint.h>

// @f4 0x1412b2ed0
namespace ns_SubtitleManager_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool SubtitleManager_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_SubtitleManager_lambda_3917b636_operator_call

// @f4 0x1412b2f20
namespace ns_SubtitleManager_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool SubtitleManager_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_SubtitleManager_lambda_4b841932_operator_call

// @f4 0x1412b33e0
namespace ns_SubtitleManager_UpdateSubtitles {
// The growable array of entries kept by the registry.  src: reasoned name
struct EntryArray {
    void* data;         // +0x00
    char pad08[8];
    uint32_t count;     // +0x10
    char pad14[4];
};

// The registry guarded by the global lock.  src: reasoned name
struct Registry {
    char pad00[8];
    EntryArray array;   // +0x08
    uint32_t id;        // +0x20
    char pad24[4];
    void* field28;      // +0x28
};

// A stored copy of the registry id token.  src: reasoned name
struct IdSnapshot {
    uint32_t value;
};

extern "C" char nsSubtitleMgr_SubtitleLock[];
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;

extern "C" void BSReadWriteLock_LockForWrite(void* lock);
extern "C" void BSReadWriteLock_UnlockWrite(void* lock);
extern "C" void SubtitleManager_ApplyDistanceCheck(Registry* self);
extern "C" void QuickSort_SubtitleInfo_SubtitleManager_BSTArrayHeapAllocator(EntryArray* array, Registry* self);
extern "C" bool SubtitleManager_DisplayNextSubtitle(Registry* self);
extern "C" void BSTValueEventSource_HUDSubtitleDisplayEvent_ClearValueIfHasValue(void* field);

// Drops stale entries from the registry, then refreshes its current id.
// src: reasoned name
void SubtitleManager_UpdateSubtitles(Registry* self)
{
    BSReadWriteLock_LockForWrite(nsSubtitleMgr_SubtitleLock);

    if (self->array.count != 0) {
        IdSnapshot saved;
        saved.value = self->id;

        SubtitleManager_ApplyDistanceCheck(self);
        QuickSort_SubtitleInfo_SubtitleManager_BSTArrayHeapAllocator(&self->array, self);

        if (!SubtitleManager_DisplayNextSubtitle(self)) {
            uint32_t current = BSUntypedPointerHandle_21_5_hNull;
            if (saved.value != current || self->id != current)
                BSTValueEventSource_HUDSubtitleDisplayEvent_ClearValueIfHasValue(&self->field28);
        }
    }

    BSReadWriteLock_UnlockWrite(nsSubtitleMgr_SubtitleLock);
}
}   // namespace ns_SubtitleManager_UpdateSubtitles

// @f4 0x1412b3460
namespace ns_SubtitleManager_GetGeneralSubtitlesEnabled {
extern uint8_t bGeneralSubtitles_G_uValue_str;

uint32_t SubtitleManager_GetGeneralSubtitlesEnabled()
{
    return bGeneralSubtitles_G_uValue_str;
}
}   // namespace ns_SubtitleManager_GetGeneralSubtitlesEnabled

// @f4 0x1412b3470
namespace ns_SubtitleManager_GetDialogueSubtitlesEnabled {
extern uint8_t bDialogueSubtitles_G_uValue_str;

uint32_t SubtitleManager_GetDialogueSubtitlesEnabled()
{
    return bDialogueSubtitles_G_uValue_str;
}
}   // namespace ns_SubtitleManager_GetDialogueSubtitlesEnabled

// @f4 0x1412b3480
namespace ns_SubtitleManager_SetGeneralSubtitlesEnabled {
extern char bGeneralSubtitles_G;
extern uint8_t bGeneralSubtitles_G_uValue_str;
void SettingHandlerMap_SettingUpdated(void *object);

void SubtitleManager_SetGeneralSubtitlesEnabled(void *, uint8_t value) {
  void *global = &bGeneralSubtitles_G;
  bGeneralSubtitles_G_uValue_str = value;
  SettingHandlerMap_SettingUpdated(global);
}
}   // namespace ns_SubtitleManager_SetGeneralSubtitlesEnabled

// @f4 0x1412b34a0
namespace ns_SubtitleManager_SetDialogueSubtitlesEnabled {
void SettingHandlerMap_SettingUpdated(char*);
extern char bDialogueSubtitles_G[];
extern uint8_t bDialogueSubtitles_G_uValue_str;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void SubtitleManager_SetDialogueSubtitlesEnabled(void* p0, uint8_t p1)
{
    bDialogueSubtitles_G_uValue_str = p1;
    SettingHandlerMap_SettingUpdated(bDialogueSubtitles_G);
}
}   // namespace ns_SubtitleManager_SetDialogueSubtitlesEnabled

// @f4 0x1412b3900
namespace ns_SubtitleManager_lambda_e9c973e3_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int SubtitleManager_lambda_e9c973e3_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_SubtitleManager_lambda_e9c973e3_operator_call

// @f4 0x1412b3930
namespace ns_SubtitleManager_lambda_108e8e09_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int SubtitleManager_lambda_108e8e09_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_SubtitleManager_lambda_108e8e09_operator_call

// @f4 0x1412b3950
namespace ns_SubtitleManager_lambda_bbd91feb_operator_call {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int SubtitleManager_lambda_bbd91feb_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace ns_SubtitleManager_lambda_bbd91feb_operator_call

// @f4 0x1412b3980
namespace ns_SubtitleManager_lambda_bbd91feb_helper_func_cdecl {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int SubtitleManager_lambda_bbd91feb_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace ns_SubtitleManager_lambda_bbd91feb_helper_func_cdecl

// @f4 0x1412b39d0
namespace ns_SubtitleManager_lambda_28f16390_operator_call {
extern "C" {
void* TESQuest_GetAliasedRef(void* object, void* result, unsigned int arg);
}

// The leading value of the record produced by the lookup.
struct LookupResult {
    int code;
};

// Holds the object the lookup runs against.
struct LookupHolder {
    void* object;
};

// Caches the last comparison alongside the inputs that produced it.
struct LookupContext {
    bool* matched;
    LookupHolder* holder;
    int* expected;
};

bool SubtitleManager_lambda_28f16390_operator_call(LookupContext* self, unsigned int arg)
{
    LookupResult result;
    int* expected = self->expected;
    int* found = (int*)TESQuest_GetAliasedRef(self->holder->object, &result, arg);
    *self->matched = (*found == *expected);
    return *self->matched == false;
}
}   // namespace ns_SubtitleManager_lambda_28f16390_operator_call

// @f4 0x1412b3a80
namespace ns_SubtitleManager_lambda_a9ed18cf_operator_call {
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const uint32_t& handle, NiPointer<TESObjectREFR>& ref) throw();  // look up a reference by its handle

// Visits stored reference handles: a handle counts as found when it is the wanted one,
// or when it no longer resolves to a live reference.  src: reasoned name
struct StaleOrMatchingHandleFunctor
{
    const uint32_t* wanted;

    uint32_t operator()(const uint32_t& handle, bool& found) const;
};

uint32_t StaleOrMatchingHandleFunctor::operator()(const uint32_t& handle, bool& found) const
{
    found = handle == *wanted;
    if (!found)
    {
        NiPointer<TESObjectREFR> ref;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, ref);
        found = ref == 0;
    }
    return 1;
}
}   // namespace ns_SubtitleManager_lambda_a9ed18cf_operator_call

// @f4 0x1412b3b00
namespace ns_SubtitleManager_lambda_11fe2e82_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool SubtitleManager_lambda_11fe2e82_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_SubtitleManager_lambda_11fe2e82_operator_call

// @f4 0x1412b3b80
namespace ns_SubtitleManager_lambda_a765fed2_operator_call {
struct BSResource_Entry;

struct BSResource_RHandleType
{
    uint32_t pEntry; // src: PDB 1.10.155
};

extern void *BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void *streamer, BSResource_Entry *entry, uint32_t pEntry);

bool SubtitleManager_lambda_a765fed2_operator_call(BSResource_RHandleType *aHandle, BSResource_Entry **a2)
{
    BSResource_Entry *v2 = *a2;
    if (v2 != nullptr) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char *)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, v2, aHandle->pEntry);
    }
    return false;
}
}   // namespace ns_SubtitleManager_lambda_a765fed2_operator_call

// @f4 0x1412b3c10
namespace ns_SubtitleManager_lambda_f6db2dd7_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool SubtitleManager_lambda_f6db2dd7_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_SubtitleManager_lambda_f6db2dd7_operator_call

// @f4 0x1412b3c60
namespace ns_SubtitleManager_lambda_f6db2dd7_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool SubtitleManager_lambda_f6db2dd7_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_SubtitleManager_lambda_f6db2dd7_helper_func_cdecl

// @f4 0x1412b3ce0
namespace ns_SubtitleManager_lambda_8d40e1aa_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool SubtitleManager_lambda_8d40e1aa_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_SubtitleManager_lambda_8d40e1aa_operator_call

// @f4 0x1412b3d00
namespace ns_SubtitleManager_lambda_8d40e1aa_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool SubtitleManager_lambda_8d40e1aa_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_SubtitleManager_lambda_8d40e1aa_helper_func_cdecl

// @f4 0x1412b3d70
namespace ns_SubtitleManager_lambda_f03a75bb_operator_call {
struct EntryFilter { const uint8_t* acceptedType; void** receiver; };
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* receiver, const void* const* entry);

int SubtitleManager_lambda_f03a75bb_operator_call(const EntryFilter* self, const void* const* entry)
{
    const void* incoming = *entry;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*self->receiver, entry);
    }
    return 1;
}
}   // namespace ns_SubtitleManager_lambda_f03a75bb_operator_call

// @f4 0x1412b3db0
namespace ns_SubtitleManager_lambda_2ce740c6_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int SubtitleManager_lambda_2ce740c6_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_SubtitleManager_lambda_2ce740c6_operator_call

// @f4 0x1412b3df0
namespace ns_SubtitleManager_lambda_4b61fa80_operator_call {
struct Form
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector
{
    void* unk00;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t SubtitleManager_lambda_4b61fa80_operator_call(Functor* self, Form** form)
{
    return (*self)(form);
}
}   // namespace ns_SubtitleManager_lambda_4b61fa80_operator_call

// @f4 0x1412b3f90
namespace ns_ArrayQuickSortRecursive_SubtitleInfo {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int ArrayPartitionRecursive_SubtitleInfo(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_SubtitleInfo(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = ArrayPartitionRecursive_SubtitleInfo(range, items, low, high);
        if (split != 0) {
            ArrayQuickSortRecursive_SubtitleInfo(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace ns_ArrayQuickSortRecursive_SubtitleInfo

// @f4 0x1412b4380
namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_ForEach_lambda_28f16390 {
// BSTArray<unsigned int,BSTArrayHeapAllocator>::ForEach<<lambda_28f1639018a5d2e442513a87856fbc6f> >
// src: PC_PDB_2019 0x1412b4380
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

class TESObjectREFR;
template <int A, int B> class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
    bool operator==(const BSUntypedPointerHandle& o) const { return uiHandle == o.uiHandle; }
};
template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& o) : H(o) {}
};

class TESQuest
{
public:
    BSPointerHandle<TESObjectREFR> GetAliasedRef(unsigned int auiAliasID) const;
};

template <class T> class Array : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T* begin() const { return size == 0 ? NULL : (T*)data; }
    T* end() const { return size == 0 ? NULL : (T*)data + size; }
    template <class F> BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (T* it = begin(), *last = end(); it != last; ++it)
        {
            result = functor(*it);
            if (result != BSContainer::kContinue)
                break;
        }
        return result;
    }
};

struct Lambda
{
    bool* pbFound;
    TESQuest** ppQuest;
    const BSPointerHandle<TESObjectREFR>* phTarget;
    BSContainer::ForEachResult operator()(const unsigned int& auiAliasID) const
    {
        *pbFound = (*ppQuest)->GetAliasedRef(auiAliasID) == *phTarget;
        return (BSContainer::ForEachResult)(*pbFound == false);
    }
};

template BSContainer::ForEachResult Array<unsigned int>::ForEach<Lambda>(const Lambda&) const;
}   // namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_ForEach_lambda_28f16390

// @f4 0x1412b4430
namespace ns_QuickSort_SubtitleInfo_SubtitleManager_BSTArrayHeapAllocator {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_SubtitleInfo(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_SubtitleInfo(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_SubtitleInfo_SubtitleManager_BSTArrayHeapAllocator(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_SubtitleInfo(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_SubtitleInfo(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_SubtitleInfo(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace ns_QuickSort_SubtitleInfo_SubtitleManager_BSTArrayHeapAllocator

// @f4 0x1412b44f0
namespace ns_HUDSubtitleDisplayData_ctor_char {
void BSFixedStringCS_ctor_char(char*);
void BSFixedStringCS_ctor_2(char*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* HUDSubtitleDisplayData_ctor_char(char* p0, void* p1, void* p2)
{
    BSFixedStringCS_ctor_char(p0);
    BSFixedStringCS_ctor_2((p0 + 0x8), p2);
    return p0;
}
}   // namespace ns_HUDSubtitleDisplayData_ctor_char

// @f4 0x1412b4520
namespace ns_SubtitleInfo_ctor_SubtitleManager {
void BSFixedStringCS_ctor_2(char*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* SubtitleInfo_ctor_SubtitleManager(char* p0, char* p1)
{
    uint32_t v1 = *reinterpret_cast<uint32_t*>(p1);
    *reinterpret_cast<uint32_t*>(p0) = v1;
    BSFixedStringCS_ctor_2((p0 + 0x8), (p1 + 0x8));
    char* v3 = *reinterpret_cast<char**>((p1 + 0x10));
    *reinterpret_cast<char**>((p0 + 0x10)) = v3;
    uint32_t v4 = *reinterpret_cast<uint32_t*>((p1 + 0x18));
    *reinterpret_cast<uint32_t*>((p0 + 0x18)) = v4;
    uint32_t v5 = *reinterpret_cast<uint32_t*>((p1 + 0x1C));
    *reinterpret_cast<uint32_t*>((p0 + 0x1C)) = v5;
    return p0;
}
}   // namespace ns_SubtitleInfo_ctor_SubtitleManager

// @f4 0x1412b4570
namespace ns_SubtitleInfo_ctor_BSPointerHandle {
uint64_t BSFixedStringCS_ctor_2(uint64_t, uint64_t);

uint64_t SubtitleInfo_ctor_BSPointerHandle(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, float arg6)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>((arg1 + 8) - 0x8) = value1;
    BSFixedStringCS_ctor_2((arg1 + 8), arg3);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg4;
    *reinterpret_cast<float*>(arg1 + 0x1c) = arg6;
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = static_cast<uint32_t>(arg5);
    return arg1;
}
}   // namespace ns_SubtitleInfo_ctor_BSPointerHandle

// @f4 0x1412b4700
namespace ns_BSTArray_SubtitleInfo_BSTArrayHeapAllocator_AddUninitialized {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_SubtitleInfo_BSTArrayHeapAllocator_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_SubtitleInfo_BSTArrayHeapAllocator_AddUninitialized()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 32);
}
}   // namespace ns_BSTArray_SubtitleInfo_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1412b47f0
namespace ns_BSTArray_SubtitleInfo_BSTArrayHeapAllocator_MoveItems {
void BSTArrayBase_MoveItems(char*, char*, uint32_t, uint32_t, uint32_t, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BSTArray_SubtitleInfo_BSTArrayHeapAllocator_MoveItems(char* p0, uint32_t p1, uint32_t p2, uint32_t p3)
{
    char* v1 = *reinterpret_cast<char**>(p0);
    BSTArrayBase_MoveItems((p0 + 0x10), v1, p1, p2, p3, 0x20);
}
}   // namespace ns_BSTArray_SubtitleInfo_BSTArrayHeapAllocator_MoveItems

// @f4 0x1412b4820
namespace ns_BSTArray_SubtitleInfo_BSTArrayHeapAllocator_Remove {
struct Member
{
    char pad[0x18];
};

void BSFixedStringCS_dtor(Member* m) throw();

struct Element
{
    uint64_t pad00;
    Member member;
};

class ElementArray
{
public:
    Element* data;
    uint64_t capacity;
    BSTArrayBase base;

    void BSTArray_SubtitleInfo_BSTArrayHeapAllocator_Remove(uint32_t index, uint32_t count);
};

void ElementArray::BSTArray_SubtitleInfo_BSTArrayHeapAllocator_Remove(uint32_t index, uint32_t count)
{
    if (count == base.size)
    {
        Element* e = data;
        if (e)
        {
            uint32_t size = base.size;
            for (uint32_t i = 0; i < size; ++i)
                BSFixedStringCS_dtor(&e[i].member);
            base.size = 0;
        }
        return;
    }
    Element* e = data + index;
    for (uint32_t i = 0; i < count; ++i)
        BSFixedStringCS_dtor(&e[i].member);
    base.MoveItems(data, index, index + count, base.size - index - count, sizeof(Element));
    base.size -= count;
}
}   // namespace ns_BSTArray_SubtitleInfo_BSTArrayHeapAllocator_Remove

// @f4 0x1412b48f0
namespace ns_BSTArray_SubtitleInfo_BSTArrayHeapAllocator_RemoveAt {
// An element of the array; its fields are not identified yet.  src: PC_PDB_2019 (class name)
struct SubtitleInfo
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x1412b48f0
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<SubtitleInfo> BSTArray<SubtitleInfo, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<SubtitleInfo>);
}   // namespace ns_BSTArray_SubtitleInfo_BSTArrayHeapAllocator_RemoveAt

// @f4 0x1412b4960
namespace ns_BSTArray_SubtitleInfo_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator {
// An element of the array; its fields are not identified yet.  src: PC_PDB_2019 (struct name)
struct SubtitleInfo
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void RemoveFast(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x1412b4960
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveFast(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    RemoveFast(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<SubtitleInfo> BSTArray<SubtitleInfo, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<SubtitleInfo>);
}   // namespace ns_BSTArray_SubtitleInfo_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator

// @f4 0x1412b49d0
namespace ns_BSTArray_SubtitleInfo_BSTArrayHeapAllocator_RemoveFast_uint {
class BSFixedStringCS;
extern void BSFixedStringCS_dtor(BSFixedStringCS*);

class BSFixedStringCS {
    const char* data;
public:
    ~BSFixedStringCS() { BSFixedStringCS_dtor(this); }
};

struct SubtitleInfo {
    unsigned char speakerData[8];
    BSFixedStringCS subtitle;
    unsigned char subtitleData[16];
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void RemoveFast(unsigned aiIndex, unsigned aiHowMany);
};

template<>
// src: PC_PDB_2019 0x1412b49d0
void BSTArray<SubtitleInfo, BSTArrayHeapAllocator>::RemoveFast(unsigned aiIndex, unsigned aiHowMany)
{
    unsigned remaining = size - aiIndex - aiHowMany;
    unsigned moved = remaining < aiHowMany ? remaining : aiHowMany;
    SubtitleInfo* first = static_cast<SubtitleInfo*>(data) + aiIndex;
    for (unsigned i = 0; i < aiHowMany; ++i)
        first[i].~SubtitleInfo();
    MoveItems(data, aiIndex, size - moved, moved, sizeof(SubtitleInfo));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_SubtitleInfo_BSTArrayHeapAllocator_RemoveFast_uint

// @f4 0x1412b4a80
namespace ns_BSTOptional_HUDSubtitleDisplayData_SetValueIfDifferent {
struct Handle {
    uint64_t value;
};

struct Pair {
    Handle first;       // 00
    Handle second;      // 08
};

struct Optional {
    Handle first;       // 00
    Handle second;      // 08
    bool hasValue;      // 10
};

void BSFixedStringCS_operator_assign(Handle* dest, const Handle* src) throw();
void BSFixedStringCS_ctor_2(Handle* dest, const Handle* src) throw();

static inline bool Equal(Optional* self, const Pair* other)
{
    return self->hasValue && self->first.value == other->first.value && self->second.value == other->second.value;
}

bool BSTOptional_HUDSubtitleDisplayData_SetValueIfDifferent(Optional* self, const Pair* other)
{
    bool changed = !Equal(self, other);
    if (changed) {
        if (self->hasValue) {
            BSFixedStringCS_operator_assign(&self->first, &other->first);
            BSFixedStringCS_operator_assign(&self->second, &other->second);
        } else {
            BSFixedStringCS_ctor_2(&self->first, &other->first);
            BSFixedStringCS_ctor_2(&self->second, &other->second);
            self->hasValue = true;
        }
    }
    return changed;
}
}   // namespace ns_BSTOptional_HUDSubtitleDisplayData_SetValueIfDifferent

// @f4 0x1412b4bb0
namespace ns_BSTArray_SubtitleInfo_BSTArrayHeapAllocator_Swap {
// Copies or compares one element.  src: traced callee
extern "C" void BSTArrayInternal_SwapElements(void* pFirst, void* pSecond, void* pBuffer,
                              int iSize);

// The 0x20-byte element.  src: reasoned name
struct Element {
    uint8_t m_pad00[0x20];
};

// The object holding the element array.  src: reasoned name
struct Self {
    void* m_pField00;   // +0x00
};

// Runs the element operation for the two indices.  src: reasoned name
//
// The unsigned indices make cl zero-extend and use the game's 64-bit
// `shl r10,5` / `shl rcx,5` instead of `shl r8d,5` plus `movsxd`.
void BSTArray_SubtitleInfo_BSTArrayHeapAllocator_Swap(Self* self, uint32_t uFirst, uint32_t uSecond)
{
    Element* pArray = (Element*)self->m_pField00;
    Element kBuffer;

    BSTArrayInternal_SwapElements(&pArray[uFirst], &pArray[uSecond], &kBuffer, 0x20);
}
}   // namespace ns_BSTArray_SubtitleInfo_BSTArrayHeapAllocator_Swap

// @f4 0x1412b4bf0
namespace ns_BSTArrayInternal_SwapItems_SubtitleInfo_32_Swap {
// BSTArrayInternal::SwapItems<SubtitleInfo,32>::Swap  // src: PDB 1.10.155
// Swaps two elements by copying one through the caller's scratch buffer.
extern "C" void BSTArrayInternal_SwapElements(void* apItem1, void* apItem2, void* tempBuffer, unsigned int byteCount);

void BSTArrayInternal_SwapItems_SubtitleInfo_32_Swap(void* apItem1, void* apItem2)
{
    char tempBuffer[32];
    BSTArrayInternal_SwapElements(apItem1, apItem2, tempBuffer, 32);
}
}   // namespace ns_BSTArrayInternal_SwapItems_SubtitleInfo_32_Swap

// @f4 0x142acef30
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SubtitleManager {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SubtitleManager();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SubtitleManager() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SubtitleManager);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SubtitleManager

// @f4 0x142acef60
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_SubtitleManager {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_SubtitleManager()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_SubtitleManager

// @f4 0x142acef70
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_SubtitleManager {
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_SubtitleManager

// @f4 0x142acefc0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SubtitleManager {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SubtitleManager();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SubtitleManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SubtitleManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SubtitleManager

// @f4 0x142acefd0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SubtitleManager {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SubtitleManager();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SubtitleManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SubtitleManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SubtitleManager

// @f4 0x142acefe0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_SubtitleManager {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_SubtitleManager();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_SubtitleManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_SubtitleManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_SubtitleManager

// @f4 0x142aceff0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SubtitleManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SubtitleManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SubtitleManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SubtitleManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SubtitleManager

// @f4 0x142acf000
namespace ns_init_DEG_15_SubtitleManager {
extern float DEG_1_SubtitleManager;
extern float real_41700000;
extern float DEG_15_SubtitleManager;

void init_DEG_15_SubtitleManager()
{
	DEG_15_SubtitleManager = real_41700000 * DEG_1_SubtitleManager;
}
}   // namespace ns_init_DEG_15_SubtitleManager

// @f4 0x142acf020
namespace ns_init_DEG_1_SubtitleManager {
extern float DEG_TO_RAD_SubtitleManager;
extern float DEG_1_SubtitleManager;

void init_DEG_1_SubtitleManager()
{
    DEG_1_SubtitleManager = DEG_TO_RAD_SubtitleManager;
}
}   // namespace ns_init_DEG_1_SubtitleManager

// @f4 0x142acf040
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_SubtitleManager {
extern unsigned char EmptyIdentifierSC_SubtitleManager[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_SubtitleManager()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_SubtitleManager, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_SubtitleManager

// @f4 0x142acf050
namespace ns_init_nsSubtitleMgr_SubtitleLock {
extern unsigned char nsSubtitleMgr_SubtitleLock[];
void BSReadWriteLock_ctor(void*);

void init_nsSubtitleMgr_SubtitleLock()
{
    BSReadWriteLock_ctor(nsSubtitleMgr_SubtitleLock);
}
}   // namespace ns_init_nsSubtitleMgr_SubtitleLock

// @f4 0x142acf120
namespace ns_init_bhkConvert_fBS2HkScaleSC_SubtitleManager {
extern float fHk2BSScaleSC_SubtitleManager;
extern float fBS2HkScaleSC_SubtitleManager;

float init_bhkConvert_fBS2HkScaleSC_SubtitleManager()
{
    fBS2HkScaleSC_SubtitleManager = 1.0f / fHk2BSScaleSC_SubtitleManager;
    return 1.0f / fHk2BSScaleSC_SubtitleManager;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_SubtitleManager

// @f4 0x142acf140
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_SubtitleManager {
extern float DEG_15_SubtitleManager;
extern float fMaxAngleToConsiderForwardC_SubtitleManager;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_SubtitleManager()
{
    fMaxAngleToConsiderForwardC_SubtitleManager = DEG_15_SubtitleManager;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_SubtitleManager

// @f4 0x142acf160
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_SubtitleManager {
extern float DEG_15_SubtitleManager;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_SubtitleManager;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_SubtitleManager()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_SubtitleManager = DEG_15_SubtitleManager;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_SubtitleManager

// @f4 0x142acf1f0
namespace ns_init_Movement_Constants_fSmallAngleS_SubtitleManager {
extern float DEG_1_SubtitleManager;
extern float fSmallAngleS_SubtitleManager;

void init_Movement_Constants_fSmallAngleS_SubtitleManager()
{
    fSmallAngleS_SubtitleManager = DEG_1_SubtitleManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_SubtitleManager

// @f4 0x142acf210
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_SubtitleManager {
extern float DEG_1_SubtitleManager;
extern float fSmallAngleSpeedS_SubtitleManager;

void init_Movement_Constants_fSmallAngleSpeedS_SubtitleManager()
{
    fSmallAngleSpeedS_SubtitleManager = DEG_1_SubtitleManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_SubtitleManager

// @f4 0x142acf230
namespace ns_init_bhkConvert_vBS2HkScaleSC_SubtitleManager {
extern float fBS2HkScaleSC_SubtitleManager;
extern float vBS2HkScaleSC_SubtitleManager;
extern float vBS2HkScaleSC_m128_f32_1_SubtitleManager;
extern float vBS2HkScaleSC_m128_f32_2_SubtitleManager;

void init_bhkConvert_vBS2HkScaleSC_SubtitleManager()
{
	vBS2HkScaleSC_SubtitleManager = fBS2HkScaleSC_SubtitleManager;
	vBS2HkScaleSC_m128_f32_1_SubtitleManager = fBS2HkScaleSC_SubtitleManager;
	vBS2HkScaleSC_m128_f32_2_SubtitleManager = fBS2HkScaleSC_SubtitleManager;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_SubtitleManager

// @f4 0x142acf260
namespace ns_init_bhkConvert_vHk2BSScaleSC_SubtitleManager {
extern float fHk2BSScaleSC_SubtitleManager;
extern float vHk2BSScaleSC_SubtitleManager;
extern float vHk2BSScaleSC_m128_f32_1_SubtitleManager;
extern float vHk2BSScaleSC_m128_f32_2_SubtitleManager;

void init_bhkConvert_vHk2BSScaleSC_SubtitleManager()
{
	vHk2BSScaleSC_SubtitleManager = fHk2BSScaleSC_SubtitleManager;
	vHk2BSScaleSC_m128_f32_1_SubtitleManager = fHk2BSScaleSC_SubtitleManager;
	vHk2BSScaleSC_m128_f32_2_SubtitleManager = fHk2BSScaleSC_SubtitleManager;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_SubtitleManager

// @f4 0x142bf5540
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SubtitleManager {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SubtitleManager()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SubtitleManager

// @f4 0x142bf55a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SubtitleManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SubtitleManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SubtitleManager

// @f4 0x142bf55b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SubtitleManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SubtitleManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SubtitleManager

// @f4 0x142bf55c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_SubtitleManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_SubtitleManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_SubtitleManager

// @f4 0x142bf55d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SubtitleManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SubtitleManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SubtitleManager
