// Functions of shared/ai/ActorValue in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <type_traits>
#include <stdint.h>
#include <string.h>
#include <functional>
#include <vector>
#include <xmemory>
#include <memory>

// @f4 0x14069af40
namespace ns_ActorValue_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* ActorValue_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_ActorValue_lambda_3763db3e_ctor

// @f4 0x14069af60
namespace ns_ActorValue_lambda_3763db3e_operator_call {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool ActorValue_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::ActorValue_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_ActorValue_lambda_3763db3e_operator_call

// @f4 0x14069afa0
namespace ns_ActorValue_lambda_3917b636_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* ActorValue_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_ActorValue_lambda_3917b636_ctor

// @f4 0x14069afb0
namespace ns_ActorValue_lambda_3917b636_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool ActorValue_lambda_3917b636_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_ActorValue_lambda_3917b636_operator_call

// @f4 0x14069b000
namespace ns_ActorValue_lambda_4b841932_operator_call {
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

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool ActorValue_lambda_4b841932_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_ActorValue_lambda_4b841932_operator_call

// @f4 0x14069b050
namespace ns_ActorValue_ctor {
// The constructed object: two engine arrays, five pointers, then the arrays'
// helpers are initialised.  src: reasoned name
struct Constructed {
    char pad00[0x420];
    BSTArrayHeapAllocator firstAllocator;   // +0x420
    BSTArrayBase firstBase;                 // +0x430
    BSTArrayHeapAllocator secondAllocator;  // +0x438
    BSTArrayBase secondBase;                // +0x448
    void* field450;                         // +0x450
    void* field458;                         // +0x458
    void* field460;                         // +0x460
    void* field468;                         // +0x468
    void* field470;                         // +0x470
};

// The per-thread flag at TLS offset 0x9C0.  src: reasoned name
extern "C" __declspec(thread) uint32_t etMemContextS;

// Initialises one allocator.  src: BSTArray
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

// Initialises one element count.  src: BSTArray
extern "C" void BSTArrayBase_ctor(BSTArrayBase* base);

// Finishes the construction.  src: reasoned name
extern "C" void ActorValue_RegisterActorValues(Constructed* self);

// Builds the object with two empty arrays and five null pointers.
// src: reasoned name
Constructed* ActorValue_ctor(Constructed* self)
{
    BSTArrayHeapAllocator_ctor(&self->firstAllocator);
    BSTArrayBase_ctor(&self->firstBase);
    BSTArrayHeapAllocator_ctor(&self->secondAllocator);
    BSTArrayBase_ctor(&self->secondBase);

    uint32_t saved = etMemContextS;
    etMemContextS = 0x65;

    self->field450 = NULL;
    self->field458 = NULL;
    self->field460 = NULL;
    self->field468 = NULL;
    self->field470 = NULL;

    ActorValue_RegisterActorValues(self);

    etMemContextS = saved;
    return self;
}
}   // namespace ns_ActorValue_ctor

// @f4 0x14069b1b0
namespace ns_ActorValue_InitializeActorValues {
struct Form {
    uint8_t pad[0x16c];
    uint32_t flags;

    bool IsDisabled() const { return (flags >> 1) & 1; }
};

struct Manager;

extern Manager* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
uint32_t TESDataHandler_GetSizeOfFormList(Manager* mgr, uint8_t type);
Form* TESDataHandler_GetFormOfTypeAtIndex(Manager* mgr, uint8_t type, uint32_t index);
void TESForm_InitItem(Form* form);

void ActorValue_InitializeActorValues()
{
    uint32_t count = TESDataHandler_GetSizeOfFormList(BSTSingletonSDMBase_pinstanceS_TESDataHandler, 0x62);
    for (uint32_t i = 0; i < count; ++i) {
        Form* form = TESDataHandler_GetFormOfTypeAtIndex(BSTSingletonSDMBase_pinstanceS_TESDataHandler, 0x62, i);
        if (form && !form->IsDisabled())
            TESForm_InitItem(form);
    }
}
}   // namespace ns_ActorValue_InitializeActorValues

// @f4 0x14069b220
namespace ns_ActorValue_AddHardcodedActorValuesToDataHandler {
// ActorValue_AddHardcodedActorValuesToDataHandler
struct Manager;
extern Manager* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

struct Item;

struct ItemArray {
    Item** data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;

    Item** begin() { return size == 0 ? 0 : data; }
    Item** end() { return size == 0 ? 0 : data + size; }
};

struct Registry {
    char pad[0x420];
    ItemArray items;      // 0x420
};

Registry* BSTSingletonImplicit_ActorValue_QInstance();
void TESDataHandler_AddFormToDataHandler(Manager* manager, Item* item);

void ActorValue_AddHardcodedActorValuesToDataHandler()
{
    ItemArray& items = BSTSingletonImplicit_ActorValue_QInstance()->items;
    Item** it = items.begin();
    Item** last = items.end();
    for (; it != last; ++it)
        TESDataHandler_AddFormToDataHandler(BSTSingletonSDMBase_pinstanceS_TESDataHandler, *it);
}
}   // namespace ns_ActorValue_AddHardcodedActorValuesToDataHandler

// @f4 0x14069b280
namespace ns_ActorValue_FromFullCacheIndex {
namespace BSContainer
{
enum ForEachResult
{
    kForEachStop = 0,
    kForEachContinue = 1
};
}

template <class T>
class InfoArray
{
public:
    T* begin() { return size == 0 ? 0 : data; }
    T* end() { return size == 0 ? 0 : data + size; }

    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& functor)
    {
        for (T* item = begin(), * const last = end(); item != last; ++item) {
            if (functor(*item) == BSContainer::kForEachStop)
                return BSContainer::kForEachStop;
        }
        return BSContainer::kForEachContinue;
    }

    T* data;
    uint64_t capacity;
    unsigned int size;   // 0x10
};

enum CACHED_VALUE_KIND
{
    CACHED_VALUE = 0x10,
    CACHED_PERMANENT_VALUE = 0x20
};

class ActorValueInfo
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160;
    unsigned int unk168;
    unsigned int flags;   // 0x16c
    bool IsUnused() const { return ((flags >> 1) & 1) != 0; }
    unsigned int GetIndex(CACHED_VALUE_KIND kind) const { return kind == CACHED_VALUE ? cachedIndex : cachedPermanentIndex; }
    uint64_t unk170;
    unsigned int unk178;
    unsigned int cachedIndex;   // 0x17c
    unsigned int cachedPermanentIndex;   // 0x180
};

class TESDataHandler
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990;
    InfoArray<ActorValueInfo*> actorValues;   // 0x998
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;   // the data handler

// Looks through all actor values for the one with the given place in the list of cached values.
inline const ActorValueInfo* FindActorValueInfo(CACHED_VALUE_KIND kind, unsigned int index)
{
    const ActorValueInfo* found = 0;
    auto checkInfo = [&index, &kind, &found](const ActorValueInfo* info) -> BSContainer::ForEachResult {
        if (info && !info->IsUnused()) {
            if (info->GetIndex(kind) == index)
                found = info;
            return found == 0 ? BSContainer::kForEachContinue : BSContainer::kForEachStop;
        }
        return BSContainer::kForEachContinue;
    };
    auto visit = [&checkInfo](const ActorValueInfo* info) -> BSContainer::ForEachResult { return checkInfo(info); };
    BSTSingletonSDMBase_pinstanceS_TESDataHandler->actorValues.ForEach(visit);
    return found;
}

// src: reasoned name (CachedValues::SaveGame uses it to turn a place in its list into the actor value)
// Returns the actor value that belongs to a cached value, or null.
const ActorValueInfo* GetInfoOfCachedValue(unsigned int index)
{
    return FindActorValueInfo(CACHED_VALUE, index);
}
}   // namespace ns_ActorValue_FromFullCacheIndex

// @f4 0x14069b310
namespace ns_ActorValue_FromPermanentCacheIndex {
namespace BSContainer
{
enum ForEachResult
{
    kForEachStop = 0,
    kForEachContinue = 1
};
}

template <class T>
class InfoArray
{
public:
    T* begin() { return size == 0 ? 0 : data; }
    T* end() { return size == 0 ? 0 : data + size; }

    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& functor)
    {
        for (T* item = begin(), * const last = end(); item != last; ++item) {
            if (functor(*item) == BSContainer::kForEachStop)
                return BSContainer::kForEachStop;
        }
        return BSContainer::kForEachContinue;
    }

    T* data;
    uint64_t capacity;
    unsigned int size;   // 0x10
};

enum CACHED_VALUE_KIND
{
    CACHED_VALUE = 0x10,
    CACHED_PERMANENT_VALUE = 0x20
};

class ActorValueInfo
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160;
    unsigned int unk168;
    unsigned int flags;   // 0x16c
    bool IsUnused() const { return ((flags >> 1) & 1) != 0; }
    unsigned int GetIndex(CACHED_VALUE_KIND kind) const { return kind == CACHED_VALUE ? cachedIndex : cachedPermanentIndex; }
    uint64_t unk170;
    unsigned int unk178;
    unsigned int cachedIndex;   // 0x17c
    unsigned int cachedPermanentIndex;   // 0x180
};

class TESDataHandler
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990;
    InfoArray<ActorValueInfo*> actorValues;   // 0x998
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;   // the data handler

// Looks through all actor values for the one with the given place in the list of cached values.
inline const ActorValueInfo* FindActorValueInfo(CACHED_VALUE_KIND kind, unsigned int index)
{
    const ActorValueInfo* found = 0;
    auto checkInfo = [&index, &kind, &found](const ActorValueInfo* info) -> BSContainer::ForEachResult {
        if (info && !info->IsUnused()) {
            if (info->GetIndex(kind) == index)
                found = info;
            return found == 0 ? BSContainer::kForEachContinue : BSContainer::kForEachStop;
        }
        return BSContainer::kForEachContinue;
    };
    auto visit = [&checkInfo](const ActorValueInfo* info) -> BSContainer::ForEachResult { return checkInfo(info); };
    BSTSingletonSDMBase_pinstanceS_TESDataHandler->actorValues.ForEach(visit);
    return found;
}

// src: reasoned name (CachedValues::SaveGame uses it to turn a place in its list into the actor value)
// Returns the actor value that belongs to a cached permanent value, or null.
const ActorValueInfo* GetInfoOfCachedPermanentValue(unsigned int index)
{
    return FindActorValueInfo(CACHED_PERMANENT_VALUE, index);
}
}   // namespace ns_ActorValue_FromPermanentCacheIndex

// @f4 0x14069b3a0
namespace ns_ActorValue_RemapActorValueIndex {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult == BSContainer::Stop)
                break;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 (ActorValueInfo; fields this function reads)
class ActorValueInfo
{
public:
    char cTESForm[0x168];
    int iOldActorValue;
    unsigned int bHidden : 1;
    unsigned int bDisabled : 1;
    unsigned int uiFlags2 : 29;
    unsigned int bHasOldActorValue : 1;
    unsigned int eType;
    unsigned int uiPad174;
    unsigned int uiPad178;
    unsigned int uiFullCacheIndex;
    unsigned int uiPermanentCacheIndex;

    bool IsDisabled() const { return bDisabled; }
    bool HasOldActorValue() const { return bHasOldActorValue; }
};

// src: PC_PDB_2019 (TESDataHandler; the ActorValueInfo form array at 0x998)
class TESDataHandler
{
public:
    char cFormArrays[0x998];
    BSTArray<ActorValueInfo*> kActorValueInfos;
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;    // TESDataHandler::pinstanceS

// src: PC_PDB_2019 (BSTSingletonImplicit<T>::QInstance)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: PC_PDB_2019 (class ActorValue, 1144 bytes: the named actor value pointers, then the list at 0x438)
class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    enum AVType
    {
        AVT_SPECIAL = 5,
        AVT_ALL = 10,
    };

    template <class F>
    static void ForEachActorValue(const F& arFunctor, AVType aeType);
    static const ActorValueInfo* RemapActorValueIndex(int aiOldActorValue);

    ActorValueInfo* pNamed[0x87];
    BSTArray<ActorValueInfo*> kSpecialActorValues;
};

// Skips the empty entries of a list of actor values.
template <class F>
struct ActorValueVisitor
{
    BSContainer::ForEachResult operator()(ActorValueInfo* apInfo) const
    {
        if (apInfo)
            return rFunctor(apInfo);
        return BSContainer::Continue;
    }

    const F& rFunctor;
};

// Visits the enabled actor values of a type (or of every type).
template <class F>
struct ActorValueTypeVisitor
{
    BSContainer::ForEachResult operator()(ActorValueInfo* apInfo) const
    {
        if (apInfo && (eType == ActorValue::AVT_ALL || apInfo->eType == (unsigned int)eType) && !apInfo->IsDisabled())
            return rFunctor(apInfo);
        return BSContainer::Continue;
    }

    const F& rFunctor;
    ActorValue::AVType eType;
};

// src: PC_PDB_2019 (ActorValue::ForEachActorValue)
template <class F>
void ActorValue::ForEachActorValue(const F& arFunctor, AVType aeType)
{
    if (aeType == AVT_SPECIAL)
    {
        const ActorValueVisitor<F> kVisitor = { arFunctor };
        QInstance().kSpecialActorValues.ForEach(kVisitor);
    }
    else
    {
        const ActorValueTypeVisitor<F> kVisitor = { arFunctor, aeType };
        const BSTArray<ActorValueInfo*>& kList = BSTSingletonSDMBase_pinstanceS_TESDataHandler->kActorValueInfos;
        for (BSTArray<ActorValueInfo*>::const_iterator it = kList.begin(), itEnd = kList.end(); it != itEnd; ++it)
        {
            if (kVisitor(*it) == BSContainer::Stop)
                break;
        }
    }
}

// The lambda in ActorValue.cpp: keeps the actor value that had the old index.
class RemapActorValueFunctor
{
public:
    BSContainer::ForEachResult operator()(ActorValueInfo* apInfo) const
    {
        if (apInfo->HasOldActorValue() && apInfo->iOldActorValue == iOldActorValue)
            rpResult = apInfo;
        return rpResult ? BSContainer::Stop : BSContainer::Continue;
    }

    const ActorValueInfo*& rpResult;
    int iOldActorValue;
};

// The actor value that had an old (pre-1.0 save) index.
// src: PC_PDB_2019 0x14069b3a0
const ActorValueInfo* ActorValue::RemapActorValueIndex(int aiOldActorValue)
{
    const ActorValueInfo* presult = 0;
    if (aiOldActorValue >= 0)
    {
        const RemapActorValueFunctor func = { presult, aiOldActorValue };
        ForEachActorValue(func, AVT_ALL);
    }
    return presult;
}
}   // namespace ns_ActorValue_RemapActorValueIndex

// @f4 0x14069b440
namespace ns_ActorValue_GetAVTypeCount {
// src: reasoned name
struct Settings {
    char unknown000[0x450];
    uint32_t values[1];
};

Settings* BSTSingletonImplicit_ActorValue_QInstance();

// The current settings' value at the index.
uint32_t ActorValue_GetAVTypeCount(uint32_t index)
{
    return BSTSingletonImplicit_ActorValue_QInstance()->values[index];
}
}   // namespace ns_ActorValue_GetAVTypeCount

// @f4 0x14069b460
namespace ns_ActorValue_RegisterActorValues {
struct Actor;
struct ActorValueOwner;
struct ActorValueInfo;
struct CallbackStorage;

typedef void (*ChangeCallback)(Actor*, const ActorValueInfo&, float, float, Actor*);
typedef float (*DerivationCallback)(const ActorValueOwner*, const ActorValueInfo&);

struct CallbackDispatch {
    void* clone;
    void* move;
    void* invoke;
    void* targetType;
    void (*destroy)(CallbackStorage* callable, bool releaseStorage);
};

extern const CallbackDispatch std_Func_impl_vftable_ActorValueOwner;
extern const CallbackDispatch std_Func_impl_vftable_Actor;

struct CallbackStorage {
    const CallbackDispatch* dispatch;
    union {
        DerivationCallback derive;
        ChangeCallback change;
    };
    void* externalState;
    CallbackStorage* implementation;

    CallbackStorage* Empty()
    {
        implementation = nullptr;
        return this;
    }

    CallbackStorage* BindDerivation(DerivationCallback callback)
    {
        dispatch = &std_Func_impl_vftable_ActorValueOwner;
        derive = callback;
        implementation = this;
        return this;
    }

    void BindChange(ChangeCallback callback)
    {
        dispatch = &std_Func_impl_vftable_Actor;
        change = callback;
        implementation = this;
    }

    void Destroy()
    {
        if (implementation)
            implementation->dispatch->destroy(implementation, implementation != this);
    }
};

struct ActorValueInfo {
    std::aligned_storage<0x48, 8>::type formComponents;
    CallbackStorage modified;
    const char* editorId;
    uint64_t editorIdState;
    ActorValueInfo* dependentValues[15];
    CallbackStorage derivation;
    const char* enumNames[10];
    const char* abbreviation;
    int32_t legacyId;
    uint32_t flags;
    uint32_t category;
    uint32_t dependentCount;
    uint32_t enumCount;

    void AddEnumName(const char* name)
    {
        if (enumCount + 1 < 10) {
            enumNames[enumCount] = name;
            ++enumCount;
        }
    }
};

struct ActorValueArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

enum class ActorValueKind : uint32_t {
    DerivedAttribute = 0,
    Attribute = 1,
    Skill = 2,
    AiAttribute = 3,
    Resistance = 4,
    Condition = 5,
    Charge = 6,
    Integer = 7,
    Variable = 8,
    Resource = 9
};

struct ActorValues {
    ActorValueInfo* absorbChance;
    ActorValueInfo* actionPoints;
    ActorValueInfo* aggression;
    ActorValueInfo* agility;
    ActorValueInfo* aimStability;
    ActorValueInfo* alchemy;
    ActorValueInfo* animationMult;
    ActorValueInfo* armorPerks;
    ActorValueInfo* assistance;
    ActorValueInfo* attackDamageMult;
    ActorValueInfo* blindness;
    ActorValueInfo* block;
    ActorValueInfo* bloodyMess;
    ActorValueInfo* bowSpeedBonus;
    ActorValueInfo* bowStaggerBonus;
    ActorValueInfo* brainCondition;
    ActorValueInfo* carryWeight;
    ActorValueInfo* charisma;
    ActorValueInfo* combatHealthRegenMult;
    ActorValueInfo* confidence;
    ActorValueInfo* critChance;
    ActorValueInfo* damageResist;
    ActorValueInfo* deafness;
    ActorValueInfo* enchanting;
    ActorValueInfo* endurance;
    ActorValueInfo* enduranceCondition;
    ActorValueInfo* experience;
    ActorValueInfo* health;
    ActorValueInfo* healRateMult;
    ActorValueInfo* idleChatterTimeMin;
    ActorValueInfo* idleChatterTimeMax;
    ActorValueInfo* ignoreCrippledLimbs;
    ActorValueInfo* intelligence;
    ActorValueInfo* invisibility;
    ActorValueInfo* kARMA;
    ActorValueInfo* leftAttackCondition;
    ActorValueInfo* leftItemCharge;
    ActorValueInfo* leftMobilityCondition;
    ActorValueInfo* leftWeaponSpeedMult;
    ActorValueInfo* lockpicking;
    ActorValueInfo* luck;
    ActorValueInfo* mass;
    ActorValueInfo* meleeDamage;
    ActorValueInfo* morality;
    ActorValueInfo* movementNoiseMult;
    ActorValueInfo* nightEye;
    ActorValueInfo* perception;
    ActorValueInfo* perceptionCondition;
    ActorValueInfo* pickpocket;
    ActorValueInfo* poisonResist;
    ActorValueInfo* powerArmorBattery;
    ActorValueInfo* powerArmorHeadCondition;
    ActorValueInfo* powerArmorTorsoCondition;
    ActorValueInfo* powerArmorLeftArmCondition;
    ActorValueInfo* powerArmorRightArmCondition;
    ActorValueInfo* powerArmorLeftLegCondition;
    ActorValueInfo* powerArmorRightLegCondition;
    ActorValueInfo* radHealthMax;
    ActorValueInfo* rads;
    ActorValueInfo* fatigueAPMax;
    ActorValueInfo* fatigue;
    ActorValueInfo* reflectDamage;
    ActorValueInfo* conditionRate;
    ActorValueInfo* rightAttackCondition;
    ActorValueInfo* rightItemCharge;
    ActorValueInfo* rightMobilityCondition;
    ActorValueInfo* rotationSpeedCondition;
    ActorValueInfo* shieldPerks;
    ActorValueInfo* shoutRecoveryMult;
    ActorValueInfo* sneak;
    ActorValueInfo* speechcraft;
    ActorValueInfo* speedMult;
    ActorValueInfo* unusedStamina;
    ActorValueInfo* strength;
    ActorValueInfo* suspicious;
    ActorValueInfo* telekinesis;
    ActorValueInfo* unarmedDamage;
    ActorValueInfo* vANSPerk;
    ActorValueInfo* wardPower;
    ActorValueInfo* waitingForPlayer;
    ActorValueInfo* waterBreathing;
    ActorValueInfo* waterWalking;
    ActorValueInfo* weaponSpeedMult;
    ActorValueInfo* weapReloadSpeedMult;
    ActorValueInfo* healRate;
    ActorValueInfo* actionPointsRate;
    ActorValueInfo* actionPointsRateMult;
    ActorValueInfo* radsRate;
    ActorValueInfo* radsRateMult;
    ActorValueInfo* fatigueRate;
    ActorValueInfo* fatigueRateMult;
    ActorValueInfo* conditionRateMult;
    ActorValueInfo* fireResist;
    ActorValueInfo* electricResist;
    ActorValueInfo* frostResist;
    ActorValueInfo* magicResist;
    ActorValueInfo* radResistIngestion;
    ActorValueInfo* radResistExposure;
    ActorValueInfo* energy;
    ActorValueInfo* energyResist;
    ActorValueInfo* paralysis;
    ActorValueInfo* attackConditionAlt1;
    ActorValueInfo* attackConditionAlt2;
    ActorValueInfo* attackConditionAlt3;
    ActorValueInfo* powerGenerated;
    ActorValueInfo* powerRadiation;
    ActorValueInfo* powerRequired;
    ActorValueInfo* food;
    ActorValueInfo* water;
    ActorValueInfo* safety;
    ActorValueInfo* resourceBed;
    ActorValueInfo* happiness;
    ActorValueInfo* artillery;
    ActorValueInfo* workshopItemOverlap;
    ActorValueInfo* workshopItemClampDirection;
    ActorValueInfo* workshopItemZOffset;
    ActorValueInfo* workshopPlayerOwned;
    ActorValueInfo* workshopActorWounded;
    ActorValueInfo* workshopStackableItem;
    ActorValueInfo* workshopSnapPointRadius;
    ActorValueInfo* workshopAnythingIsGround;
    ActorValueInfo* workshopMaxTriangles;
    ActorValueInfo* workshopMaxDraws;
    ActorValueInfo* workshopCurrentTriangles;
    ActorValueInfo* workshopCurrentDraws;
    ActorValueInfo* workshopIgnoreSimpleIntersections;
    ActorValueInfo* workshopAllowUnsupportedStacking;
    ActorValueInfo* workshopSnapTransmitsPower;
    ActorValueInfo* workshopPowerConnection;
    ActorValueInfo* logicOperation;
    ActorValueInfo* logicOutput;
    ActorValueInfo* ignorePlayerWhileFrenzied;
    ActorValueArray builtIn;
};

struct ConditionCallbackVisitor {};

extern bool bActorValuesRegistered;
extern const char* const cAggressionValues[];
extern const char* const cConfidenceValues[];
extern const char* const cMoralityValues[];
extern const char* const cAssistanceValues[];
extern const char* const cLogicOperationValues[];
float AiFormulas_AVDeriveFatigueAPMax(const ActorValueOwner* owner, const ActorValueInfo& value);
float AiFormulas_AVDeriveRadHealthMax(const ActorValueOwner* owner, const ActorValueInfo& value);
float AiFormulas_AVDeriveHealth(const ActorValueOwner* owner, const ActorValueInfo& value);
float AiFormulas_AVDeriveActionPoints(const ActorValueOwner* owner, const ActorValueInfo& value);
float AiFormulas_AVDeriveCarryWeight(const ActorValueOwner* owner, const ActorValueInfo& value);
float AiFormulas_AVDeriveMeleeDamage(const ActorValueOwner* owner, const ActorValueInfo& value);
float AiFormulas_AVDeriveUnarmedDamage(const ActorValueOwner* owner, const ActorValueInfo& value);
float AiFormulas_AVDeriveVoiceRate(const ActorValueOwner* owner, const ActorValueInfo& value);
float Actor_GetBaseDamageResistance(const ActorValueOwner* owner, const ActorValueInfo& value);
float AiFormulas_AVDeriveBowSpeedBonus(const ActorValueOwner* owner, const ActorValueInfo& value);
void Actor_APModifiedCallback(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void Actor_FatigueModifiedCallback(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void Actor_ItemChargeModifiedCallback(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void Actor_StaminaModifiedCallback(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void Actor_WardPowerModifiedCallback(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void Actor_RadsModifiedCallback(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void Actor_ExperienceModifiedCallback(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void Actor_InvisibilityModifiedCallback(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void Actor_ConfidenceModifiedCallback(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void Actor_DamageResistanceModifiedCallback(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void Actor_TelekinesisModifiedCallback(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void Actor_CombatHealthRegenMultModifiedCallback(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void Actor_ParalysisModifiedCallback(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void Actor_WeapReloadSpeedModifiedCallback(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void Actor_SPECIALModifiedCallback(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void Actor_DragonSoulsModifiedCallback(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void Actor_BlockFlyingModifiedCallback(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void PowerArmor_BatteryModifiedCallback(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void Actor_CarryWeightModifiedCallback(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void Actor_SpeedMultModifiedCallback(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void Actor_HealthModifiedCallback(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);

ActorValueInfo* ActorValue_RegisterActorValue(ActorValues* values, int32_t legacyId, const char* name, ActorValueKind kind,
                             uint32_t sortIndex, uint32_t flags, CallbackStorage* derive, uint32_t dependentCount, ...);
CallbackStorage* std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_ctor(CallbackStorage* storage, ChangeCallback callback);
void std_function_operator_assign_Actor(CallbackStorage* current, CallbackStorage* incoming);
void ActorValueInfo_SetModifiedCallback(ActorValueInfo* value, CallbackStorage* callback);
void BSTArray_ActorValueInfo_BSTArrayHeapAllocator_ForEach_lambda_c07e0742(ActorValueArray* values, ConditionCallbackVisitor* visitor);

inline void LoadEnumNames(ActorValueInfo*& value, const char* const* names)
{
    for (uint32_t index = 0; names[index]; ++index)
        value->AddEnumName(names[index]);
}

inline void SetInlineCallback(ActorValueInfo* value, CallbackStorage& storage, ChangeCallback callback)
{
    storage.BindChange(callback);
    std_function_operator_assign_Actor(&value->modified, &storage);
    storage.Destroy();
}

void ActorValue_RegisterActorValues(ActorValues* values)
{
    if (bActorValuesRegistered)
        return;

    bActorValuesRegistered = true;
    const uint32_t Unsorted = 99;
    CallbackStorage scratch;
    values->aggression = ActorValue_RegisterActorValue(values, 0, "Aggression", ActorValueKind::AiAttribute, Unsorted,
        0x1c, scratch.Empty(), 0);
    LoadEnumNames(values->aggression, cAggressionValues);
    values->confidence = ActorValue_RegisterActorValue(values, 1, "Confidence", ActorValueKind::AiAttribute, Unsorted,
        0xc, scratch.Empty(), 0);
    LoadEnumNames(values->confidence, cConfidenceValues);
    values->energy = ActorValue_RegisterActorValue(values, 2, "Energy", ActorValueKind::AiAttribute, Unsorted,
        0x0, scratch.Empty(), 0);
    values->morality = ActorValue_RegisterActorValue(values, 3, "Morality", ActorValueKind::AiAttribute, Unsorted,
        0x1c, scratch.Empty(), 0);
    LoadEnumNames(values->morality, cMoralityValues);
    values->assistance = ActorValue_RegisterActorValue(values, 5, "Assistance", ActorValueKind::AiAttribute, Unsorted,
        0x1c, scratch.Empty(), 0);
    LoadEnumNames(values->assistance, cAssistanceValues);
    values->fatigueAPMax = ActorValue_RegisterActorValue(values, 148, "FatigueAPMax", ActorValueKind::DerivedAttribute, Unsorted,
        0x8000, scratch.BindDerivation(AiFormulas_AVDeriveFatigueAPMax), 0);
    values->radHealthMax = ActorValue_RegisterActorValue(values, 50, "RadHealthMax", ActorValueKind::DerivedAttribute, Unsorted,
        0x8000, scratch.BindDerivation(AiFormulas_AVDeriveRadHealthMax), 0);
    values->health = ActorValue_RegisterActorValue(values, 24, "Health", ActorValueKind::DerivedAttribute, 7,
        0x8018030, scratch.BindDerivation(AiFormulas_AVDeriveHealth), 1, values->radHealthMax);
    values->actionPoints = ActorValue_RegisterActorValue(values, 25, "ActionPoints", ActorValueKind::DerivedAttribute, Unsorted,
        0xa018030, scratch.BindDerivation(AiFormulas_AVDeriveActionPoints), 1, values->fatigueAPMax);
    values->unusedStamina = ActorValue_RegisterActorValue(values, 26, "UnusedStamina", ActorValueKind::DerivedAttribute, Unsorted,
        0x2, scratch.Empty(), 0);
    values->healRate = ActorValue_RegisterActorValue(values, 27, "HealRate", ActorValueKind::DerivedAttribute, Unsorted,
        0x8010, scratch.Empty(), 0);
    values->actionPointsRate = ActorValue_RegisterActorValue(values, 28, "ActionPointsRate", ActorValueKind::DerivedAttribute, Unsorted,
        0x8010, scratch.Empty(), 0);
    values->conditionRate = ActorValue_RegisterActorValue(values, 29, "ConditionRate", ActorValueKind::DerivedAttribute, Unsorted,
        0x8010, scratch.Empty(), 0);
    values->radsRate = ActorValue_RegisterActorValue(values, 31, "RadsRate", ActorValueKind::DerivedAttribute, Unsorted,
        0x8010, scratch.Empty(), 0);
    values->fatigueRate = ActorValue_RegisterActorValue(values, 149, "FatigueRate", ActorValueKind::DerivedAttribute, Unsorted,
        0x8010, scratch.Empty(), 0);
    values->speedMult = ActorValue_RegisterActorValue(values, 30, "SpeedMult", ActorValueKind::DerivedAttribute, Unsorted,
        0x10, scratch.Empty(), 0);
    values->carryWeight = ActorValue_RegisterActorValue(values, 32, "CarryWeight", ActorValueKind::DerivedAttribute, Unsorted,
        0x8010, scratch.BindDerivation(AiFormulas_AVDeriveCarryWeight), 0);
    values->critChance = ActorValue_RegisterActorValue(values, 33, "CritChance", ActorValueKind::DerivedAttribute, Unsorted,
        0x8000, scratch.Empty(), 0);
    values->meleeDamage = ActorValue_RegisterActorValue(values, 34, "MeleeDamage", ActorValueKind::DerivedAttribute, Unsorted,
        0x8000, scratch.BindDerivation(AiFormulas_AVDeriveMeleeDamage), 0);
    values->unarmedDamage = ActorValue_RegisterActorValue(values, 35, "UnarmedDamage", ActorValueKind::DerivedAttribute, Unsorted,
        0x8000, scratch.BindDerivation(AiFormulas_AVDeriveUnarmedDamage), 0);
    values->mass = ActorValue_RegisterActorValue(values, 36, "Mass", ActorValueKind::DerivedAttribute, Unsorted,
        0x8000, scratch.Empty(), 0);
    values->fatigue = ActorValue_RegisterActorValue(values, 147, "Fatigue", ActorValueKind::DerivedAttribute, Unsorted,
        0x4000030, scratch.Empty(), 1, values->fatigueAPMax);
    values->rads = ActorValue_RegisterActorValue(values, 37, "Rads", ActorValueKind::DerivedAttribute, Unsorted,
        0x4000030, scratch.Empty(), 1, values->radHealthMax);
    ActorValue_RegisterActorValue(values, 38, "VoiceRate", ActorValueKind::DerivedAttribute, Unsorted,
        0x8010, scratch.BindDerivation(AiFormulas_AVDeriveVoiceRate), 0);
    values->strength = ActorValue_RegisterActorValue(values, 6, "Strength", ActorValueKind::Attribute, 0,
        0x2100040, scratch.Empty(), 3, values->carryWeight, values->meleeDamage, values->unarmedDamage);
    values->perception = ActorValue_RegisterActorValue(values, 7, "Perception", ActorValueKind::Attribute, 1,
        0x2100040, scratch.Empty(), 0);
    values->endurance = ActorValue_RegisterActorValue(values, 8, "Endurance", ActorValueKind::Attribute, 2,
        0x2100040, scratch.Empty(), 2, values->health, values->radHealthMax);
    values->charisma = ActorValue_RegisterActorValue(values, 9, "Charisma", ActorValueKind::Attribute, 3,
        0x2100040, scratch.Empty(), 0);
    values->intelligence = ActorValue_RegisterActorValue(values, 10, "Intelligence", ActorValueKind::Attribute, 4,
        0x2100040, scratch.Empty(), 0);
    values->agility = ActorValue_RegisterActorValue(values, 11, "Agility", ActorValueKind::Attribute, 5,
        0x2100040, scratch.Empty(), 2, values->actionPoints, values->fatigueAPMax);
    values->luck = ActorValue_RegisterActorValue(values, 12, "Luck", ActorValueKind::Attribute, 6,
        0x2100040, scratch.Empty(), 0);
    values->damageResist = ActorValue_RegisterActorValue(values, 39, "DamageResist", ActorValueKind::Resistance, 9,
        0x8000, scratch.BindDerivation(Actor_GetBaseDamageResistance), 0);
    values->poisonResist = ActorValue_RegisterActorValue(values, 40, "PoisonResist", ActorValueKind::Resistance, 10,
        0x430, scratch.Empty(), 0);
    values->fireResist = ActorValue_RegisterActorValue(values, 41, "FireResist", ActorValueKind::Resistance, 11,
        0x430, scratch.Empty(), 0);
    values->electricResist = ActorValue_RegisterActorValue(values, 42, "ElectricResist", ActorValueKind::Resistance, 12,
        0x430, scratch.Empty(), 0);
    values->frostResist = ActorValue_RegisterActorValue(values, 43, "FrostResist", ActorValueKind::Resistance, 13,
        0x430, scratch.Empty(), 0);
    values->magicResist = ActorValue_RegisterActorValue(values, 44, "MagicResist", ActorValueKind::Resistance, Unsorted,
        0x1000430, scratch.Empty(), 0);
    values->radResistIngestion = ActorValue_RegisterActorValue(values, 45, "RadResistIngestion", ActorValueKind::Resistance, 14,
        0x430, scratch.Empty(), 0);
    values->radResistExposure = ActorValue_RegisterActorValue(values, 46, "RadResistExposure", ActorValueKind::Resistance, 15,
        0x430, scratch.Empty(), 0);
    values->energyResist = ActorValue_RegisterActorValue(values, 47, "EnergyResist", ActorValueKind::Resistance, 16,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 186, "One Handed Weapons", ActorValueKind::Skill, Unsorted,
        0x400002, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 187, "Two Handed Weapons", ActorValueKind::Skill, Unsorted,
        0x400002, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 188, "Marksman", ActorValueKind::Skill, Unsorted,
        0x400002, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 193, "PickPocket", ActorValueKind::Skill, Unsorted,
        0x400002, scratch.Empty(), 0);
    values->lockpicking = ActorValue_RegisterActorValue(values, 194, "Lockpicking", ActorValueKind::Skill, Unsorted,
        0x400002, scratch.Empty(), 0);
    values->sneak = ActorValue_RegisterActorValue(values, 195, "Sneak", ActorValueKind::Skill, Unsorted,
        0x400002, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 190, "Smithing", ActorValueKind::Skill, Unsorted,
        0x400002, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 191, "Heavy Armor", ActorValueKind::Skill, Unsorted,
        0x400002, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 192, "Light Armor", ActorValueKind::Skill, Unsorted,
        0x400002, scratch.Empty(), 0);
    values->block = ActorValue_RegisterActorValue(values, 189, "Block", ActorValueKind::Skill, Unsorted,
        0x400002, scratch.Empty(), 0);
    values->alchemy = ActorValue_RegisterActorValue(values, 196, "Alchemy", ActorValueKind::Skill, Unsorted,
        0x400002, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 197, "Speechcraft", ActorValueKind::Skill, Unsorted,
        0x400002, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 198, "Alteration", ActorValueKind::Skill, Unsorted,
        0x400002, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 199, "Conjuration", ActorValueKind::Skill, Unsorted,
        0x400002, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 200, "Destruction", ActorValueKind::Skill, Unsorted,
        0x400002, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 201, "Illusion", ActorValueKind::Skill, Unsorted,
        0x400002, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 202, "Restoration", ActorValueKind::Skill, Unsorted,
        0x400002, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 203, "Enchanting", ActorValueKind::Skill, Unsorted,
        0x400002, scratch.Empty(), 0);
    values->experience = ActorValue_RegisterActorValue(values, 13, "Experience", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    values->bloodyMess = ActorValue_RegisterActorValue(values, 49, "BloodyMess", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    values->paralysis = ActorValue_RegisterActorValue(values, 54, "Paralysis", ActorValueKind::Integer, Unsorted,
        0x410, scratch.Empty(), 0);
    values->invisibility = ActorValue_RegisterActorValue(values, 55, "Invisibility", ActorValueKind::Integer, Unsorted,
        0x410, scratch.Empty(), 0);
    values->nightEye = ActorValue_RegisterActorValue(values, 56, "NightEye", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 57, "DetectLifeRange", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    values->waterBreathing = ActorValue_RegisterActorValue(values, 58, "WaterBreathing", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    values->waterWalking = ActorValue_RegisterActorValue(values, 59, "WaterWalking", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    values->idleChatterTimeMin = ActorValue_RegisterActorValue(values, 16, "IdleChatterTimeMin", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    values->idleChatterTimeMax = ActorValue_RegisterActorValue(values, 17, "IdleChatterTimeMax", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    values->ignoreCrippledLimbs = ActorValue_RegisterActorValue(values, 60, "IgnoreCrippledLimbs", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    values->telekinesis = ActorValue_RegisterActorValue(values, 89, "Telekinesis", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 61, "Fame", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 62, "Infamy", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 63, "JumpingBonus", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    values->wardPower = ActorValue_RegisterActorValue(values, 64, "WardPower", ActorValueKind::Variable, Unsorted,
        0x410, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 68, "WardDeflection", ActorValueKind::Variable, Unsorted,
        0x410, scratch.Empty(), 0);
    values->rightItemCharge = ActorValue_RegisterActorValue(values, 65, "RightItemCharge", ActorValueKind::Variable, Unsorted,
        0x8000010, scratch.Empty(), 0);
    values->leftItemCharge = ActorValue_RegisterActorValue(values, 83, "LeftItemCharge", ActorValueKind::Variable, Unsorted,
        0x8000010, scratch.Empty(), 0);
    values->armorPerks = ActorValue_RegisterActorValue(values, 66, "ArmorPerks", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    values->shieldPerks = ActorValue_RegisterActorValue(values, 67, "ShieldPerks", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    values->bowSpeedBonus = ActorValue_RegisterActorValue(values, 79, "BowSpeedBonus", ActorValueKind::Variable, Unsorted,
        0x8000, scratch.BindDerivation(AiFormulas_AVDeriveBowSpeedBonus), 0);
    values->bowStaggerBonus = ActorValue_RegisterActorValue(values, 88, "BowStaggerBonus", ActorValueKind::Variable, Unsorted,
        0x420, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 80, "FavorActive", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 81, "FavorsPerDay", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 82, "FavorsPerDayTimer", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    values->absorbChance = ActorValue_RegisterActorValue(values, 84, "AbsorbChance", ActorValueKind::Variable, Unsorted,
        0x410, scratch.Empty(), 0);
    values->blindness = ActorValue_RegisterActorValue(values, 85, "Blindness", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    values->deafness = ActorValue_RegisterActorValue(values, 113, "Deafness", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    values->weaponSpeedMult = ActorValue_RegisterActorValue(values, 86, "WeaponSpeedMult", ActorValueKind::Variable, Unsorted,
        0x410, scratch.Empty(), 0);
    values->weapReloadSpeedMult = ActorValue_RegisterActorValue(values, 23, "WeapReloadSpeedMult", ActorValueKind::Variable, Unsorted,
        0x410, scratch.Empty(), 0);
    values->leftWeaponSpeedMult = ActorValue_RegisterActorValue(values, 133, "LeftWeaponSpeedMult", ActorValueKind::Variable, Unsorted,
        0x410, scratch.Empty(), 0);
    values->shoutRecoveryMult = ActorValue_RegisterActorValue(values, 87, "ShoutRecoveryMult", ActorValueKind::Variable, Unsorted,
        0x4000800, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 90, "FavorPointsBonus", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 91, "LastBribedIntimidated", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 92, "LastFlattered", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    values->movementNoiseMult = ActorValue_RegisterActorValue(values, 93, "MovementNoiseMult", ActorValueKind::Variable, Unsorted,
        0x4000800, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 94, "BypassVendorStolenCheck", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 95, "BypassVendorKeywordCheck", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    values->waitingForPlayer = ActorValue_RegisterActorValue(values, 96, "WaitingForPlayer", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    values->suspicious = ActorValue_RegisterActorValue(values, 48, "Suspicious", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 69, "Variable01", ActorValueKind::Variable, Unsorted,
        0x0, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 70, "Variable02", ActorValueKind::Variable, Unsorted,
        0x0, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 71, "Variable03", ActorValueKind::Variable, Unsorted,
        0x0, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 72, "Variable04", ActorValueKind::Variable, Unsorted,
        0x0, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 73, "Variable05", ActorValueKind::Variable, Unsorted,
        0x0, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 74, "Variable06", ActorValueKind::Variable, Unsorted,
        0x0, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 75, "Variable07", ActorValueKind::Variable, Unsorted,
        0x0, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 76, "Variable08", ActorValueKind::Variable, Unsorted,
        0x0, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 77, "Variable09", ActorValueKind::Variable, Unsorted,
        0x0, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 78, "Variable10", ActorValueKind::Variable, Unsorted,
        0x0, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 97, "SkillMagAV01", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 98, "SkillMagAV02", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 99, "SkillMagAV03", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 100, "SkillMagAV04", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 101, "SkillMagAV05", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 102, "SkillMagAV06", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 103, "SkillMagAV07", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 104, "SkillMagAV08", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 105, "SkillMagAV09", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 106, "SkillMagAV10", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 107, "SkillMagAV11", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 108, "SkillMagAV12", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 109, "SkillMagAV13", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 110, "SkillMagAV14", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 111, "SkillMagAV15", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValueInfo* dragonSouls = ActorValue_RegisterActorValue(values, 134, "DragonSouls", ActorValueKind::Variable, Unsorted,
        0x402, scratch.Empty(), 0);
    values->combatHealthRegenMult = ActorValue_RegisterActorValue(values, 135, "CombatHealthRegenMult", ActorValueKind::Variable, Unsorted,
        0x800410, scratch.Empty(), 0);
    ActorValueInfo* dragonRend = ActorValue_RegisterActorValue(values, 154, "DragonRend", ActorValueKind::Variable, Unsorted,
        0x402, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 136, "FollowerState", ActorValueKind::Variable, Unsorted,
        0x800, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 137, "FollowerDistance", ActorValueKind::Variable, Unsorted,
        0x800, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 138, "FollowerStance", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 139, "FollowerStanceAllowCombatOverride", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    values->attackDamageMult = ActorValue_RegisterActorValue(values, 155, "AttackDamageMult", ActorValueKind::Variable, Unsorted,
        0x810, scratch.Empty(), 0);
    values->healRateMult = ActorValue_RegisterActorValue(values, 156, "HealRateMult", ActorValueKind::Variable, Unsorted,
        0x1010, scratch.Empty(), 0);
    values->actionPointsRateMult = ActorValue_RegisterActorValue(values, 157, "ActionPointsRateMult", ActorValueKind::Variable, Unsorted,
        0x1010, scratch.Empty(), 0);
    values->conditionRateMult = ActorValue_RegisterActorValue(values, 158, "ConditionRateMult", ActorValueKind::Variable, Unsorted,
        0x1010, scratch.Empty(), 0);
    values->fatigueRateMult = ActorValue_RegisterActorValue(values, 150, "FatigueRateMult", ActorValueKind::Variable, Unsorted,
        0x1010, scratch.Empty(), 0);
    values->radsRateMult = ActorValue_RegisterActorValue(values, 153, "RadsRateMult", ActorValueKind::Variable, Unsorted,
        0x1010, scratch.Empty(), 0);
    values->aimStability = ActorValue_RegisterActorValue(values, 159, "AimStability", ActorValueKind::Variable, Unsorted,
        0x2000, scratch.Empty(), 0);
    values->powerArmorBattery = ActorValue_RegisterActorValue(values, 160, "PowerArmorBattery", ActorValueKind::Variable, Unsorted,
        0x2000030, scratch.Empty(), 0);
    values->reflectDamage = ActorValue_RegisterActorValue(values, 163, "ReflectDamage", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    values->powerArmorHeadCondition = ActorValue_RegisterActorValue(values, 51, "PowerArmorHeadCondition", ActorValueKind::Condition, Unsorted,
        0x1a001000, scratch.Empty(), 0);
    values->powerArmorTorsoCondition = ActorValue_RegisterActorValue(values, 52, "PowerArmorTorsoCondition", ActorValueKind::Condition, Unsorted,
        0x1a001000, scratch.Empty(), 0);
    values->powerArmorLeftArmCondition = ActorValue_RegisterActorValue(values, 53, "PowerArmorLeftArmCondition", ActorValueKind::Condition, Unsorted,
        0x1a001000, scratch.Empty(), 0);
    values->powerArmorRightArmCondition = ActorValue_RegisterActorValue(values, 161, "PowerArmorRightArmCondition", ActorValueKind::Condition, Unsorted,
        0x1a001000, scratch.Empty(), 0);
    values->powerArmorLeftLegCondition = ActorValue_RegisterActorValue(values, 162, "PowerArmorLeftLegCondition", ActorValueKind::Condition, Unsorted,
        0x1a001000, scratch.Empty(), 0);
    values->powerArmorRightLegCondition = ActorValue_RegisterActorValue(values, 204, "PowerArmorRightLegCondition", ActorValueKind::Condition, Unsorted,
        0x1a001000, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 164, "CraftingAbilityGeneral", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 165, "CraftingAbilityExplosives", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 166, "CraftingAbilityGuns", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 167, "CraftingAbilityMechanics", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 168, "CraftingAbilityMedicine", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 169, "CraftingAbilityMelee", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 170, "CraftingAbilityScience", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 171, "CraftingAbilitySurvival", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 172, "ComponentUsageMultChemical", ActorValueKind::Variable, Unsorted,
        0x800, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 173, "ComponentUsageMultMetallic", ActorValueKind::Variable, Unsorted,
        0x800, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 174, "ComponentUsageMultOrganic", ActorValueKind::Variable, Unsorted,
        0x800, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 175, "ComponentUsageMultTechnical", ActorValueKind::Variable, Unsorted,
        0x800, scratch.Empty(), 0);
    values->perceptionCondition = ActorValue_RegisterActorValue(values, 176, "PerceptionCondition", ActorValueKind::Condition, Unsorted,
        0xa009000, scratch.Empty(), 0);
    values->enduranceCondition = ActorValue_RegisterActorValue(values, 177, "EnduranceCondition", ActorValueKind::Condition, Unsorted,
        0xa009000, scratch.Empty(), 0);
    values->leftAttackCondition = ActorValue_RegisterActorValue(values, 178, "LeftAttackCondition", ActorValueKind::Condition, Unsorted,
        0xa009000, scratch.Empty(), 0);
    values->rightAttackCondition = ActorValue_RegisterActorValue(values, 179, "RightAttackCondition", ActorValueKind::Condition, Unsorted,
        0xa009000, scratch.Empty(), 0);
    values->leftMobilityCondition = ActorValue_RegisterActorValue(values, 180, "LeftMobilityCondition", ActorValueKind::Condition, Unsorted,
        0xa009010, scratch.Empty(), 0);
    values->rightMobilityCondition = ActorValue_RegisterActorValue(values, 181, "RightMobilityCondition", ActorValueKind::Condition, Unsorted,
        0xa009010, scratch.Empty(), 0);
    values->rotationSpeedCondition = ActorValue_RegisterActorValue(values, 18, "RotationSpeedCondition", ActorValueKind::Condition, Unsorted,
        0xa009000, scratch.Empty(), 0);
    values->brainCondition = ActorValue_RegisterActorValue(values, 182, "BrainCondition", ActorValueKind::Condition, Unsorted,
        0xa009000, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 183, "AvailableCondition1", ActorValueKind::Condition, Unsorted,
        0x2009000, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 184, "AvailableCondition2", ActorValueKind::Condition, Unsorted,
        0x2009000, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 185, "AvailableCondition3", ActorValueKind::Condition, Unsorted,
        0x2009000, scratch.Empty(), 0);
    values->attackConditionAlt1 = ActorValue_RegisterActorValue(values, 14, "AttackConditionAlt1", ActorValueKind::Condition, Unsorted,
        0x2009000, scratch.Empty(), 0);
    values->attackConditionAlt2 = ActorValue_RegisterActorValue(values, 15, "AttackConditionAlt2", ActorValueKind::Condition, Unsorted,
        0x2009000, scratch.Empty(), 0);
    values->attackConditionAlt3 = ActorValue_RegisterActorValue(values, 19, "AttackConditionAlt3", ActorValueKind::Condition, Unsorted,
        0x2009000, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(values, 21, "WorkshopID", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    values->animationMult = ActorValue_RegisterActorValue(values, 22, "AnimationMult", ActorValueKind::Variable, Unsorted,
        0x1010, scratch.Empty(), 0);
    values->vANSPerk = ActorValue_RegisterActorValue(values, 205, "VANSPerk", ActorValueKind::Variable, Unsorted,
        0x10, scratch.Empty(), 0);
    values->kARMA = ActorValue_RegisterActorValue(values, 112, "KARMA", ActorValueKind::Variable, Unsorted,
        0x402, scratch.Empty(), 0);
    values->powerRadiation = ActorValue_RegisterActorValue(values, 115, "PowerRadiation", ActorValueKind::Resource, Unsorted,
        0x400, scratch.Empty(), 0);
    values->powerGenerated = ActorValue_RegisterActorValue(values, 114, "PowerGenerated", ActorValueKind::Resource, Unsorted,
        0x400, scratch.Empty(), 0);
    values->powerRequired = ActorValue_RegisterActorValue(values, 116, "PowerRequired", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    values->food = ActorValue_RegisterActorValue(values, 117, "Food", ActorValueKind::Resource, Unsorted,
        0x400, scratch.Empty(), 0);
    values->water = ActorValue_RegisterActorValue(values, 118, "Water", ActorValueKind::Resource, Unsorted,
        0x400, scratch.Empty(), 0);
    values->safety = ActorValue_RegisterActorValue(values, 119, "Safety", ActorValueKind::Resource, Unsorted,
        0x400, scratch.Empty(), 0);
    values->resourceBed = ActorValue_RegisterActorValue(values, 120, "Bed", ActorValueKind::Resource, Unsorted,
        0x400, scratch.Empty(), 0);
    values->happiness = ActorValue_RegisterActorValue(values, 121, "Happiness", ActorValueKind::Resource, Unsorted,
        0x400, scratch.Empty(), 0);
    values->artillery = ActorValue_RegisterActorValue(values, 122, "Artillery", ActorValueKind::Resource, Unsorted,
        0x400, scratch.Empty(), 0);
    values->workshopItemOverlap = ActorValue_RegisterActorValue(values, 123, "WorkshopItemOverlap", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    values->workshopItemClampDirection = ActorValue_RegisterActorValue(values, 125, "WorkshopItemClampDirection", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    values->workshopItemZOffset = ActorValue_RegisterActorValue(values, 126, "WorkshopItemZOffset", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    values->workshopActorWounded = ActorValue_RegisterActorValue(values, 127, "WorkshopActorWounded", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    values->workshopPlayerOwned = ActorValue_RegisterActorValue(values, 128, "WorkshopPlayerOwned", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    values->workshopStackableItem = ActorValue_RegisterActorValue(values, 129, "WorkshopStackableItem", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    values->workshopSnapPointRadius = ActorValue_RegisterActorValue(values, 130, "WorkshopSnapPointRadius", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    values->workshopAnythingIsGround = ActorValue_RegisterActorValue(values, 131, "WorkshopAnythingIsGround", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    values->workshopMaxTriangles = ActorValue_RegisterActorValue(values, 141, "WorkshopMaxTriangles", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    values->workshopMaxDraws = ActorValue_RegisterActorValue(values, 143, "WorkshopMaxDraws", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    values->workshopCurrentTriangles = ActorValue_RegisterActorValue(values, 140, "WorkshopCurrentTriangles", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    values->workshopCurrentDraws = ActorValue_RegisterActorValue(values, 142, "WorkshopCurrentDraws", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    values->workshopIgnoreSimpleIntersections = ActorValue_RegisterActorValue(values, 145, "WorkshopIgnoreSimpleIntersections", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    values->workshopAllowUnsupportedStacking = ActorValue_RegisterActorValue(values, 146, "WorkshopAllowUnsupportedStacking", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    values->workshopSnapTransmitsPower = ActorValue_RegisterActorValue(values, 152, "WorkshopSnapTransmitsPower", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    values->workshopPowerConnection = ActorValue_RegisterActorValue(values, 20, "WorkshopPowerConnection", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    values->logicOperation = ActorValue_RegisterActorValue(values, 124, "LogicOperation", ActorValueKind::Integer, Unsorted,
        0xc, scratch.Empty(), 0);
    LoadEnumNames(values->logicOperation, cLogicOperationValues);
    values->logicOutput = ActorValue_RegisterActorValue(values, 151, "LogicOutput", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    values->ignorePlayerWhileFrenzied = ActorValue_RegisterActorValue(values, 132, "IgnorePlayerWhileFrenzied", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);

    SetInlineCallback(values->carryWeight, scratch, Actor_CarryWeightModifiedCallback);
    SetInlineCallback(values->speedMult, scratch, Actor_SpeedMultModifiedCallback);
    SetInlineCallback(values->health, scratch, Actor_HealthModifiedCallback);
    ActorValueInfo_SetModifiedCallback(values->actionPoints, std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_ctor(&scratch, Actor_APModifiedCallback));
    ActorValueInfo_SetModifiedCallback(values->fatigue, std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_ctor(&scratch, Actor_FatigueModifiedCallback));
    ActorValueInfo_SetModifiedCallback(values->leftItemCharge, std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_ctor(&scratch, Actor_ItemChargeModifiedCallback));
    ActorValueInfo_SetModifiedCallback(values->rightItemCharge, std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_ctor(&scratch, Actor_ItemChargeModifiedCallback));
    CallbackStorage unusedStaminaChange;
    ActorValueInfo_SetModifiedCallback(values->unusedStamina, std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_ctor(&unusedStaminaChange, Actor_StaminaModifiedCallback));
    CallbackStorage wardPowerChange;
    ActorValueInfo_SetModifiedCallback(values->wardPower, std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_ctor(&wardPowerChange, Actor_WardPowerModifiedCallback));
    CallbackStorage radsChange;
    ActorValueInfo_SetModifiedCallback(values->rads, std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_ctor(&radsChange, Actor_RadsModifiedCallback));
    CallbackStorage experienceChange;
    ActorValueInfo_SetModifiedCallback(values->experience, std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_ctor(&experienceChange, Actor_ExperienceModifiedCallback));
    CallbackStorage invisibilityChange;
    ActorValueInfo_SetModifiedCallback(values->invisibility, std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_ctor(&invisibilityChange, Actor_InvisibilityModifiedCallback));
    CallbackStorage confidenceChange;
    ActorValueInfo_SetModifiedCallback(values->confidence, std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_ctor(&confidenceChange, Actor_ConfidenceModifiedCallback));
    CallbackStorage damageResistChange;
    ActorValueInfo_SetModifiedCallback(values->damageResist, std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_ctor(&damageResistChange, Actor_DamageResistanceModifiedCallback));
    CallbackStorage telekinesisChange;
    ActorValueInfo_SetModifiedCallback(values->telekinesis, std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_ctor(&telekinesisChange, Actor_TelekinesisModifiedCallback));
    CallbackStorage combatHealthRegenMultChange;
    ActorValueInfo_SetModifiedCallback(values->combatHealthRegenMult, std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_ctor(&combatHealthRegenMultChange, Actor_CombatHealthRegenMultModifiedCallback));
    CallbackStorage paralysisChange;
    ActorValueInfo_SetModifiedCallback(values->paralysis, std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_ctor(&paralysisChange, Actor_ParalysisModifiedCallback));
    CallbackStorage weapReloadSpeedMultChange;
    ActorValueInfo_SetModifiedCallback(values->weapReloadSpeedMult, std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_ctor(&weapReloadSpeedMultChange, Actor_WeapReloadSpeedModifiedCallback));
    CallbackStorage strengthChange;
    ActorValueInfo_SetModifiedCallback(values->strength, std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_ctor(&strengthChange, Actor_SPECIALModifiedCallback));
    CallbackStorage perceptionChange;
    ActorValueInfo_SetModifiedCallback(values->perception, std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_ctor(&perceptionChange, Actor_SPECIALModifiedCallback));
    CallbackStorage enduranceChange;
    ActorValueInfo_SetModifiedCallback(values->endurance, std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_ctor(&enduranceChange, Actor_SPECIALModifiedCallback));
    CallbackStorage charismaChange;
    ActorValueInfo_SetModifiedCallback(values->charisma, std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_ctor(&charismaChange, Actor_SPECIALModifiedCallback));
    CallbackStorage intelligenceChange;
    ActorValueInfo_SetModifiedCallback(values->intelligence, std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_ctor(&intelligenceChange, Actor_SPECIALModifiedCallback));
    CallbackStorage agilityChange;
    ActorValueInfo_SetModifiedCallback(values->agility, std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_ctor(&agilityChange, Actor_SPECIALModifiedCallback));
    CallbackStorage luckChange;
    ActorValueInfo_SetModifiedCallback(values->luck, std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_ctor(&luckChange, Actor_SPECIALModifiedCallback));
    CallbackStorage dragonSoulsChange;
    ActorValueInfo_SetModifiedCallback(dragonSouls, std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_ctor(&dragonSoulsChange, Actor_DragonSoulsModifiedCallback));
    CallbackStorage dragonRendChange;
    ActorValueInfo_SetModifiedCallback(dragonRend, std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_ctor(&dragonRendChange, Actor_BlockFlyingModifiedCallback));
    CallbackStorage powerArmorBatteryChange;
    ConditionCallbackVisitor conditionVisitor;
    BSTArray_ActorValueInfo_BSTArrayHeapAllocator_ForEach_lambda_c07e0742(&values->builtIn, &conditionVisitor);
    ActorValueInfo_SetModifiedCallback(values->powerArmorBattery, std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_ctor(&powerArmorBatteryChange, PowerArmor_BatteryModifiedCallback));
}
}   // namespace ns_ActorValue_RegisterActorValues

// @f4 0x14069efc0
namespace ns_ActorValue_FreeActorValues {
extern uint32_t ActorValue_iFullCacheIndexCounter;
extern uint32_t ActorValue_iPermanentCacheIndexCounter;
extern bool     bActorValuesRegistered;

// A BSTArray: allocator then base.
struct Array
{
    void Free() { if (allocator.data) { allocator.Deallocate(); base.size = 0; } }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase          base;
};

struct Object
{
    void ActorValue_FreeActorValues(); // clear

    uint8_t         unk000[0x420];
    Array array; // 0x420
};

void Object::ActorValue_FreeActorValues()
{
    array.Free();
    ActorValue_iFullCacheIndexCounter = 0;
    ActorValue_iPermanentCacheIndexCounter = 0;
    bActorValuesRegistered = false;
}
}   // namespace ns_ActorValue_FreeActorValues

// @f4 0x14069f010
namespace ns_ActorValue_AddConditionActorValue {
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
extern "C" void AddUnique_ActorValueInfo_BSTArrayHeapAllocator(void* self, void* out);

extern "C" void ActorValue_AddConditionActorValue(void* self)
{
    if (self == nullptr)
        return;
    if (*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x170) != 5)
        return;
    void* p = BSTSingletonImplicit_ActorValue_QInstance();
    AddUnique_ActorValueInfo_BSTArrayHeapAllocator(reinterpret_cast<uint8_t*>(p) + 0x438, &self);
}
}   // namespace ns_ActorValue_AddConditionActorValue

// @f4 0x14069f4b0
namespace ns_ActorValueInfo_dtor {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct ActorValueInfo;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct ActorValueInfo
{
    ~ActorValueInfo();
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
    unsigned char m28; // +0x28
    uint8_t pad29[0x7];
    void* m30; // +0x30
    uint8_t pad38[0x10];
    unsigned char m48; // +0x48
    uint8_t pad49[0x17];
    Object4* m60; // +0x60
    void* m68; // +0x68
    uint8_t pad70[0x80];
    unsigned char mf0; // +0xf0
    uint8_t padf1[0x6f];
    unsigned char m160; // +0x160
};

struct Object2
{
    uint8_t pad0[0x18];
    Object3* m18; // +0x18
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(bool);
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(bool);
};

struct Object5
{
    uint8_t pad0[0x18];
    Object6* m18; // +0x18
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(bool);
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BaseFormComponent_vftable[];
extern unsigned char ActorValueInfo_vftable_TESForm[];
extern unsigned char ActorValueInfo_vftable_TESFullName[];
extern unsigned char ActorValueInfo_vftable_TESDescription[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void TESForm_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedStringCS_dtor(void*);

// src: PC_PDB_2019 0x14069f4b0
ActorValueInfo::~ActorValueInfo()
{
    this->m0 = ActorValueInfo_vftable_TESForm;
    this->m20 = ActorValueInfo_vftable_TESFullName;
    this->m30 = ActorValueInfo_vftable_TESDescription;
    BSFixedStringCS_dtor(&this->m160);
    Object2* sub = (Object2*)&this->mf0;
    if (sub->m18 != 0)
    {
        sub->m18->vf4(((void*)sub->m18 != (void*)sub));
        sub->m18 = 0;
    }
    if (sub->m18 != 0)
    {
        sub->m18->vf4(((void*)sub->m18 != (void*)sub));
        sub->m18 = 0;
    }
    void* value9 = this->m68;
    if (this->m68 != 0)
    {
        void* value7 = this->m68;
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            void* value5 = this->m68;
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            value7 = value5;
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value7, 0);
        this->m68 = 0;
        value9 = value7;
    }
    Object5* value12 = (Object5*)&this->m48;
    if (this->m60 != 0)
    {
        this->m60->vf4(((void*)this->m60 != (void*)&this->m48));
        Object5* sub2 = (Object5*)&this->m48;
        sub2->m18 = 0;
        value12 = sub2;
    }
    if (value12->m18 != 0)
    {
        value12->m18->vf4(((void*)value12->m18 != (void*)value12));
        value12->m18 = 0;
    }
    this->m30 = BaseFormComponent_vftable;
    BSFixedStringCS_dtor(&this->m28);
    this->m20 = BaseFormComponent_vftable;
    TESForm_dtor(this);
}
}   // namespace ns_ActorValueInfo_dtor

// @f4 0x14069f5e0
namespace ns_ActorValueInfo_ClearData {
// src: RTTI .?AVActorValueInfo@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class ActorValueInfo {
public:
    virtual void ClearData();  // vtable slot 8
};

// Does nothing in this class.
void ActorValueInfo::ClearData()
{
}
}   // namespace ns_ActorValueInfo_ClearData

// @f4 0x14069f5f0
namespace ns_ActorValueInfo_AddEnumeration {
void ActorValueInfo_AddEnumeration(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x178);
    if (!(static_cast<uint32_t>(static_cast<uint64_t>(value1) + 0x1) >= 10)) {
        *reinterpret_cast<uint64_t*>(arg1 + (static_cast<uint64_t>(value1) * 8) + 0x110) = arg2;
        *reinterpret_cast<uint32_t*>(arg1 + 0x178) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x178) + 1);
    }
}
}   // namespace ns_ActorValueInfo_AddEnumeration

// @f4 0x14069f620
namespace ns_ActorValueInfo_GetActorValueName {
class NameSource {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual const char* GetName();
};

class NamedObject {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual const char* GetDefaultName();

    const char* ActorValueInfo_GetActorValueName();

    uint8_t unk08[0x18];
    NameSource name;
};

// Returns the custom name when set, else the default name.
const char* NamedObject::ActorValueInfo_GetActorValueName() {
    if (name.GetName() && strlen(name.GetName()) != 0) {
        return name.GetName();
    }
    return GetDefaultName();
}
}   // namespace ns_ActorValueInfo_GetActorValueName

// @f4 0x14069f720
namespace ns_ActorValueInfo_HasImplicitBaseValue {
struct ActorFlags
{
    uint8_t unk000[0x16C];
    uint32_t flags16C;
    uint8_t unk170[0x184 - 0x170];
    uint32_t value184;
};

bool ActorValueInfo_HasImplicitBaseValue(ActorFlags* actor, float* out)
{
    *out = 0.0f;

    uint32_t flags = actor->flags16C;

    if ((uint8_t)(flags >> 10) & 1)
    {
        *out = 0.0f;
        return true;
    }
    if ((uint8_t)(flags >> 11) & 1)
    {
        *out = 1.0f;
        return true;
    }
    if ((uint8_t)(flags >> 12) & 1)
    {
        *out = 100.0f;
        return true;
    }
    if ((uint8_t)(flags >> 13) & 1)
    {
        *(uint32_t*)out = actor->value184;
        return true;
    }
    return false;
}
}   // namespace ns_ActorValueInfo_HasImplicitBaseValue

// @f4 0x14069f790
namespace ns_ActorValueInfo_GetDerivedActorValue {
class CallbackQueryArgument;
class CallbackQueryContext;

// src: reasoned name from evaluating the optional callback and writing its float result.
bool EvaluateOptionalQueryCallback(CallbackQueryContext* context, CallbackQueryArgument* argument, float* output)
{
    bool evaluated = false;
    *output = 0.0f;
    const void* const* target = reinterpret_cast<void* const*>(
        reinterpret_cast<const unsigned char*>(context) + 0x108);
    if (*target) {
        typedef std::function<float(CallbackQueryArgument*, CallbackQueryContext&)> Callback;
        const Callback& callback = *reinterpret_cast<const Callback*>(
            reinterpret_cast<const unsigned char*>(context) + 0xf0);
        *output = callback(argument, *context);
        evaluated = true;
    }
    return evaluated;
}
}   // namespace ns_ActorValueInfo_GetDerivedActorValue

// @f4 0x14069f7f0
namespace ns_ActorValueInfo_QAbbreviation {
struct Object;

struct Object
{
    uint8_t pad0[0x160];
    unsigned char m8; // +0x8
};

void BGSLocalizedString_QString(void*);

void ActorValueInfo_QAbbreviation(Object* apArg1)
{
    BGSLocalizedString_QString(&apArg1->m8);
}
}   // namespace ns_ActorValueInfo_QAbbreviation

// @f4 0x14069f810
namespace ns_ActorValueInfo_Load {
// src: RTTI (ActorValueInfo, TESTexture). Loads an actor value record from
// the plugin file: reads every chunk, then fixes old editor IDs.

struct TESFile
{
    uint64_t unk000[86];
    uint16_t version;            // +0x2b0
    uint16_t unk2b2;
    uint32_t unk2b4;
    uint32_t chunkSize;          // +0x2b8
};

extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave
{
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct ScrapBuffer
{
    char* data;
};

class AVFormPart
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void LoadBounds(TESFile* file); virtual void V44();
    virtual void LoadPattern(TESFile* file); virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54();
    virtual void V55(); virtual void V56(); virtual void V57(); virtual const char* GetFormEditorID(); virtual bool SetFormEditorID(const char* id);
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63(); virtual void V64();
    virtual void V65(); virtual void V66(); virtual void V67(); virtual void* GetObjectTemplate();

    uint64_t unk08[3];
};

class AVFullName
{
public:
    virtual void Unk00();
    uint64_t name;
};

class AVDescription
{
public:
    virtual void Unk00();
    uint64_t unk08[3];
};

class TESTexture
{
public:
    virtual void Unk00();
};

class ActorValueInfo : public AVFormPart, public AVFullName, public AVDescription
{
public:
    bool Load(TESFile* file);

    uint64_t unk50[34];
    uint8_t  unk160[0x0c];       // +0x160
    uint32_t flags;              // +0x16c
    uint32_t unk170;             // +0x170
    uint32_t unk174[4];
    float    defaultValue;       // +0x184
};

uint8_t TESFile_GetTESForm(TESFile* file);
void    TESForm_LoadForm(ActorValueInfo* form, TESFile* file);
void    TESForm_SetInitialized(ActorValueInfo* form, uint32_t value);
int32_t TESFile_GetTESChunk(TESFile* file);
bool    TESFile_NextChunk(TESFile* file);
bool    TESFile_GetChunkData_uint(TESFile* file, void* buffer, uint32_t size);
void    TESDescription_LoadDescriptionData(AVDescription* description, TESFile* file);
void    TESForm_LoadVMData(ActorValueInfo* form, TESFile* file);
void    MemoryManager_AutoScrapBuffer_ctor_uint64(ScrapBuffer* buffer, uint32_t size, uint32_t align);
void    MemoryManager_AutoScrapBuffer_dtor(ScrapBuffer* buffer);
void    BGSLocalizedString_LoadChunk(void* list, TESFile* file);
void    TESFullName_LoadFullNameChunk(AVFullName* fullName, TESFile* file);
void    TESTexture_LoadTextureChunk(TESTexture* texture, TESFile* file);
void    BGSMod_Template_Items_Load(void* objectTemplate, TESFile* file);
void    TESForm_LoadSoundTagComponent(ActorValueInfo* form, TESFile* file);
int     FormatTextBuffer(char* buffer, uint64_t size, const char* format, ...);
extern "C" const char str_AV[];
extern "C" const char str_s[];

bool ActorValueInfo::Load(TESFile* file)
{
    if (TESFile_GetTESForm(file) != 0x62)
        return false;
    TESForm_LoadForm(this, file);
    TESForm_SetInitialized(this, 0);
    int32_t chunk = TESFile_GetTESChunk(file);
    while (chunk) {
        {
            switch (chunk) {
            case 'CSED':
                TESDescription_LoadDescriptionData(static_cast<AVDescription*>(this), file);
                break;
            case '1MAN':
                {
                    uint32_t value = 0;
                    TESFile_GetChunkData_uint(file, &value, 4);
                    unk170 = value;
                }
                break;
            case '0MAN':
                TESFile_GetChunkData_uint(file, &defaultValue, 4);
                if (file->version < 0x51) {
                    uint32_t f = flags;
                    if ((bool)((f >> 10) & 1))
                        defaultValue = 0.0f;
                    else if ((bool)((f >> 11) & 1))
                        defaultValue = 1.0f;
                    else if ((bool)((f >> 12) & 1))
                        defaultValue = 100.0f;
                }
                break;
            case 'DAMV':
                TESForm_LoadVMData(this, file);
                break;
            case 'LFVA':
                {
                    uint32_t value = 0;
                    TESFile_GetChunkData_uint(file, &value, 4);
                    if (!(bool)((flags >> 31) & 1))
                        flags = value;
                }
                break;
            case 'DIDE':
                {
                    ContextSave context(0x62);
                    ScrapBuffer buffer;
                    MemoryManager_AutoScrapBuffer_ctor_uint64(&buffer, file->chunkSize, 8);
                    char* text = buffer.data;
                    TESFile_GetChunkData_uint(file, text, file->chunkSize);
                    SetFormEditorID(text);
                    MemoryManager_AutoScrapBuffer_dtor(&buffer);
                    context.Restore();
                }
                break;
            case 'DNBO':
                LoadBounds(file);
                break;
            case 'ETBO':
            case 'LMBO':
            case 'TLBO':
                {
                    void* objectTemplate = GetObjectTemplate();
                    if (objectTemplate)
                        BGSMod_Template_Items_Load(objectTemplate, file);
                }
                break;
            case 'MANA':
                BGSLocalizedString_LoadChunk(unk160, file);
                break;
            case 'LLUF':
                TESFullName_LoadFullNameChunk(static_cast<AVFullName*>(this), file);
                break;
            case 'NOCI':
                TESTexture_LoadTextureChunk(dynamic_cast<TESTexture*>(this), file);
                break;
            case 'NRTP':
                LoadPattern(file);
                break;
            case 'PCTS':
                TESForm_LoadSoundTagComponent(this, file);
                break;
            }
        }
        if (!TESFile_NextChunk(file))
            break;
        chunk = TESFile_GetTESChunk(file);
    }
    if (file->version < 0x4f && !_strnicmp(GetFormEditorID(), str_AV, 2)) {
        char text[0x104];
        FormatTextBuffer(text, 0x104, str_s, GetFormEditorID() + 2);
        SetFormEditorID(text);
    }
    return true;
}
}   // namespace ns_ActorValueInfo_Load

// @f4 0x14069fd40
namespace ns_ActorValueInfo_CallModifiedCallback {
struct Owner;
typedef std::function<void(void*, Owner&, float, float, void*)> Callback;

struct Owner {
    void ActorValueInfo_CallModifiedCallback(void* a, float b, float c, void* d);

    uint8_t unk00[0x48];
    Callback callback;
};

// Invokes the callback when set.
void Owner::ActorValueInfo_CallModifiedCallback(void* a, float b, float c, void* d) {
    if (callback) {
        callback(a, *this, b, c, d);
    }
}
}   // namespace ns_ActorValueInfo_CallModifiedCallback

// @f4 0x14069ff90
namespace ns_ActorValue_lambda_c07e0742_helper_func_cdecl {
extern "C" void std_function_operator_assign_Actor(void* self, void* result);
extern "C" void Actor_ConditionModifiedCallback();
extern "C" char std_Func_impl_vftable_Actor;

struct Cls {
    uint8_t unk00[0x48];
    uint8_t callable[0x128];
    uint32_t unk170;
};

extern "C" int ActorValue_lambda_c07e0742_helper_func_cdecl(Cls* self)
{
    if (self != nullptr && self->unk170 == 5) {
        struct {
            void* vtable;
            void (*fn)();
            void* pad;
            void* bound;
        } obj;
        obj.vtable = &std_Func_impl_vftable_Actor;
        obj.fn = Actor_ConditionModifiedCallback;
        obj.bound = &obj;
        std_function_operator_assign_Actor(self->unk00 + 0x48, &obj);
        if (obj.bound != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(obj.bound);
            char dl = (obj.bound != &obj);
            reinterpret_cast<void(*)(void*, bool)>(vtbl[4])(obj.bound, dl != 0);
        }
    }
    return 1;
}
}   // namespace ns_ActorValue_lambda_c07e0742_helper_func_cdecl

// @f4 0x1406a0010
namespace ns_ActorValue_lambda_a71f1a11_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
void TESDataHandler_AddFormToDataHandler(void*);

int ActorValue_lambda_a71f1a11_operator_call()
{
    TESDataHandler_AddFormToDataHandler(BSTSingletonSDMBase_pinstanceS_TESDataHandler);
    return 1;
}
}   // namespace ns_ActorValue_lambda_a71f1a11_operator_call

// @f4 0x1406a0030
namespace ns_ActorValue_lambda_a71f1a11_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
void TESDataHandler_AddFormToDataHandler(void*, void*);

int ActorValue_lambda_a71f1a11_helper_func_cdecl(void* apArg1)
{
    TESDataHandler_AddFormToDataHandler(BSTSingletonSDMBase_pinstanceS_TESDataHandler, apArg1);
    return 1;
}
}   // namespace ns_ActorValue_lambda_a71f1a11_helper_func_cdecl

// @f4 0x1406a0080
namespace ns_ActorValue_lambda_fca0a2ee_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool ActorValue_lambda_fca0a2ee_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_ActorValue_lambda_fca0a2ee_operator_call

// @f4 0x1406a0100
namespace ns_ActorValue_lambda_edf36e9d_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool ActorValue_lambda_edf36e9d_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_ActorValue_lambda_edf36e9d_operator_call

// @f4 0x1406a0190
namespace ns_ActorValue_lambda_864dc756_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool ActorValue_lambda_864dc756_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_ActorValue_lambda_864dc756_operator_call

// @f4 0x1406a01b0
namespace ns_ActorValue_lambda_864dc756_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool ActorValue_lambda_864dc756_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_ActorValue_lambda_864dc756_helper_func_cdecl

// @f4 0x1406a0200
namespace ns_ActorValue_lambda_161c2771_operator_call {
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

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool ActorValue_lambda_161c2771_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_ActorValue_lambda_161c2771_operator_call

// @f4 0x1406a0250
namespace ns_ActorValue_lambda_161c2771_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ActorValue_lambda_161c2771_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_ActorValue_lambda_161c2771_helper_func_cdecl

// @f4 0x1406a0420
namespace ns_std_Func_impl_ctor_Callable_fun_float_ActorValueOwner_ActorValue {
extern const void* const std_Func_impl_vftable_ActorValueOwner[];

// src: REASONED sets the dispatch table identified by RTTI and initializes the supplied value.
uintptr_t* InitializeActorValueInfoCallableFromValueAt0(uintptr_t* fields, const uintptr_t* source) {
    fields[0] = reinterpret_cast<uintptr_t>(std_Func_impl_vftable_ActorValueOwner);
    fields[1] = source[0];
    return fields;
}
}   // namespace ns_std_Func_impl_ctor_Callable_fun_float_ActorValueOwner_ActorValue

// @f4 0x1406a0440
namespace ns_std_Func_impl_ctor_Callable_fun_Actor_ActorValueInfo_ActorValue {
struct Object
{
	void** pVtable;
	unsigned __int64 u8;
};

struct Source
{
	unsigned __int64 u0;
};

extern void* std_Func_impl_vftable_Actor[];

Object* std_Func_impl_ctor_Callable_fun_Actor_ActorValueInfo_ActorValue(Object* apThis, Source* apOther)
{
	apThis->pVtable = std_Func_impl_vftable_Actor;
	apThis->u8 = apOther->u0;
	return apThis;
}
}   // namespace ns_std_Func_impl_ctor_Callable_fun_Actor_ActorValueInfo_ActorValue

// @f4 0x1406a0460
namespace ns_std_Callable_base_float_cdecl_ActorValueOwner_ActorValueInfo_0_ctor {
struct Object
{
    Object& std_Callable_base_float_cdecl_ActorValueOwner_ActorValueInfo_0_ctor(const Object& other);

    void* value; // 0x00
};

// Assignment.
Object& Object::std_Callable_base_float_cdecl_ActorValueOwner_ActorValueInfo_0_ctor(const Object& other)
{
    value = other.value;
    return *this;
}
}   // namespace ns_std_Callable_base_float_cdecl_ActorValueOwner_ActorValueInfo_0_ctor

// @f4 0x1406a0470
namespace ns_std_Func_impl_ctor_Callable_fun_float_ActorValueOwner_ActorValue_2 {
extern const void* const std_Func_impl_vftable_ActorValueOwner[];

// src: REASONED sets the dispatch table identified by RTTI and initializes the supplied value.
uintptr_t* InitializeActorValueInfoCallableFromValueAt0(uintptr_t* fields, const uintptr_t* source) {
    fields[0] = reinterpret_cast<uintptr_t>(std_Func_impl_vftable_ActorValueOwner);
    fields[1] = source[0];
    return fields;
}
}   // namespace ns_std_Func_impl_ctor_Callable_fun_float_ActorValueOwner_ActorValue_2

// @f4 0x1406a0490
namespace ns_std_Callable_base_ctor {
struct Object
{
    Object& std_Callable_base_ctor(const Object& other);

    void* value; // 0x00
};

// Assignment.
Object& Object::std_Callable_base_ctor(const Object& other)
{
    value = other.value;
    return *this;
}
}   // namespace ns_std_Callable_base_ctor

// @f4 0x1406a04a0
namespace ns_std_Func_impl_ctor_Callable_fun_Actor_ActorValueInfo_ActorValue_2 {
struct Object
{
	void** pVtable;
	unsigned __int64 u8;
};

struct Source
{
	unsigned __int64 u0;
};

extern void* std_Func_impl_vftable_Actor[];

Object* std_Func_impl_ctor_Callable_fun_Actor_ActorValueInfo_ActorValue_2(Object* apThis, Source* apOther)
{
	apThis->pVtable = std_Func_impl_vftable_Actor;
	apThis->u8 = apOther->u0;
	return apThis;
}
}   // namespace ns_std_Func_impl_ctor_Callable_fun_Actor_ActorValueInfo_ActorValue_2

// @f4 0x1406a04c0
namespace ns_std_Func_impl_ctor_Callable_fun_float_ActorValueOwner_ActorValue_3 {
// Forward declarations

extern const void * const std_Func_impl_vftable_ActorValueOwner;

struct Callable_Object // src: PDB 1.10.155
{
    void *_Object;
};

struct Func_Impl_Base // src: PDB 1.10.155
{
    const void *__vftable;
    void *_Callee;
};

Func_Impl_Base * std_Func_impl_ctor_ActorValueOwner(Func_Impl_Base *pThis, const Callable_Object *_Val) // src: PDB 1.10.155
{
    pThis->__vftable = &std_Func_impl_vftable_ActorValueOwner;
    pThis->_Callee = _Val->_Object;
    return pThis;
}
}   // namespace ns_std_Func_impl_ctor_Callable_fun_float_ActorValueOwner_ActorValue_3

// @f4 0x1406a04e0
namespace ns_std_Func_impl_ctor_Callable_fun_Actor_ActorValueInfo_ActorValue_3 {
struct Object
{
	void** pVtable;
	unsigned __int64 u8;
};

struct Source
{
	unsigned __int64 u0;
};

extern void* std_Func_impl_vftable_Actor[];

Object* std_Func_impl_ctor_Callable_fun_Actor_ActorValueInfo_ActorValue_3(Object* apThis, Source* apOther)
{
	apThis->pVtable = std_Func_impl_vftable_Actor;
	apThis->u8 = apOther->u0;
	return apThis;
}
}   // namespace ns_std_Func_impl_ctor_Callable_fun_Actor_ActorValueInfo_ActorValue_3

// @f4 0x1406a0500
namespace ns_std_allocator_ctor_ActorValueOwner {
// Returns the object itself.
void* std_allocator_ctor_ActorValueOwner(void* self) { return self; }
}   // namespace ns_std_allocator_ctor_ActorValueOwner

// @f4 0x1406a0510
namespace ns_std_allocator_ctor_Actor {
// Returns the object itself.
void* std_allocator_ctor_Actor(void* self) { return self; }
}   // namespace ns_std_allocator_ctor_Actor

// @f4 0x1406a0520
namespace ns_AddUnique_ActorValueInfo_BSTArrayHeapAllocator {
struct Element;

// An engine array of pointers laid out as the engine's arrays are.
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends the element unless an equal pointer is already present; returns its index.
uint32_t AddUnique_ActorValueInfo_BSTArrayHeapAllocator(ElementArray* array, Element* const& element)
{
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<Element**>(array->allocator.data)[i] == element) {
            index = i;
        }
    }
    uint32_t result = index;
    if (index == 0xFFFFFFFF) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
        uint32_t slot = array->base.AddUninitialized(functor, array->allocator.capacity, sizeof(Element*));
        if (slot != 0xFFFFFFFF) {
            Element** entry = &static_cast<Element**>(array->allocator.data)[slot];
            if (entry) {
                *entry = element;
            }
        }
        result = slot;
    }
    return result;
}
}   // namespace ns_AddUnique_ActorValueInfo_BSTArrayHeapAllocator

// @f4 0x1406a0600
namespace ns_Find_ActorValueInfo {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_ActorValueInfo(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_ActorValueInfo

// @f4 0x1406a0650
namespace ns_Find_ActorValueInfo_BSTArrayHeapAllocator_ActorValueInfo {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_ActorValueInfo_BSTArrayHeapAllocator_ActorValueInfo(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_ActorValueInfo_BSTArrayHeapAllocator_ActorValueInfo

// @f4 0x1406a06a0
namespace ns_BSTArray_ActorValueInfo_BSTArrayHeapAllocator_ForEach_lambda_a71f1a11 {
class Item;
class ItemProcessor;

extern "C" void TESDataHandler_AddFormToDataHandler(ItemProcessor* processor, Item* item);

extern ItemProcessor* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

class ItemList
{
public:
    uint32_t BSTArray_ActorValueInfo_BSTArrayHeapAllocator_ForEach_lambda_a71f1a11();

    Item** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ItemList::BSTArray_ActorValueInfo_BSTArrayHeapAllocator_ForEach_lambda_a71f1a11()
{
    Item** begin = count == 0 ? 0 : items;
    Item** end = count == 0 ? 0 : items + count;
    for (; begin != end; ++begin)
    {
        TESDataHandler_AddFormToDataHandler(BSTSingletonSDMBase_pinstanceS_TESDataHandler, *begin);
    }
    return 1;
}
}   // namespace ns_BSTArray_ActorValueInfo_BSTArrayHeapAllocator_ForEach_lambda_a71f1a11

// @f4 0x1406a0700
namespace ns_BSTArray_ActorValueInfo_BSTArrayHeapAllocator_ForEach_lambda_c07e0742 {
// src: PC_PDB_2019 0x1406a0700

namespace BSContainer {
enum ForEachResult {
    STOP = 0,
    CONTINUE = 1
};
}

class Actor;
class ActorValueInfo;

class ActorValueInfo {
public:
    char pad00[0x48];
    std::function<void (Actor*, ActorValueInfo const&, float, float, Actor*)> callback;  // +0x48
    char pad68[0x108];
    unsigned int type;                                                                  // +0x170
};

class Actor {
public:
    static void ConditionModifiedCallback(Actor*, ActorValueInfo const&, float, float, Actor*);
};

struct IterRef {
    ActorValueInfo** p;
};

template <class T, class Allocator>
class BSTArrayT : public Allocator, public BSTArrayBase {
public:
    T* begin() const { return size == 0 ? 0 : (T*)data; }
    T* end() const { return size == 0 ? 0 : (T*)data + size; }
};

BSContainer::ForEachResult BSTArray_ActorValueInfo_BSTArrayHeapAllocator_ForEach_lambda_c07e0742(BSTArrayT<ActorValueInfo*, BSTArrayHeapAllocator> const* self) throw()
{
    IterRef it = { self->begin() };
    ActorValueInfo** last = self->end();
    for (; it.p != last; ++it.p) {
        ActorValueInfo* info = *it.p;
        if (info && info->type == 5) {
            std::function<void (Actor*, ActorValueInfo const&, float, float, Actor*)> cb;
            cb = &Actor::ConditionModifiedCallback;
            info->callback = cb;
        }
    }
    return BSContainer::CONTINUE;
}
}   // namespace ns_BSTArray_ActorValueInfo_BSTArrayHeapAllocator_ForEach_lambda_c07e0742

// @f4 0x1406a0820
namespace ns_ActorValue_ForEachActorValue_lambda_65c0172d {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult == BSContainer::Stop)
                break;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 (ActorValueInfo; fields this function reads)
class ActorValueInfo
{
public:
    char cTESForm[0x16c];
    unsigned int bHidden : 1;
    unsigned int bDisabled : 1;
    unsigned int uiPad16c : 30;
    unsigned int eType;
    unsigned int uiPad174;
    unsigned int uiPad178;
    unsigned int uiFullCacheIndex;
    unsigned int uiPermanentCacheIndex;

    bool IsDisabled() const { return bDisabled; }
};

// src: PC_PDB_2019 (TESDataHandler; the ActorValueInfo form array at 0x998)
class TESDataHandler
{
public:
    char cFormArrays[0x998];
    BSTArray<ActorValueInfo*> kActorValueInfos;
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;    // TESDataHandler::pinstanceS

// src: PC_PDB_2019 (BSTSingletonImplicit<T>::QInstance)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: PC_PDB_2019 (class ActorValue, 1144 bytes: the named actor value pointers, then the list at 0x438)
class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    enum AVType
    {
        AVT_SPECIAL = 5,
        AVT_ALL = 10,
    };

    ActorValueInfo* pNamed[0x87];
    BSTArray<ActorValueInfo*> kSpecialActorValues;
};

// Finds the actor value whose cache index matches; what the lambda in ActorValue.cpp captures, in order.
class lambda_65c0172ddb18be5e55824d96c346c9b4
{
public:
    BSContainer::ForEachResult operator()(ActorValueInfo* apInfo) const
    {
        const unsigned int uiIndex = (rCacheType == 0x10) ? apInfo->uiFullCacheIndex : apInfo->uiPermanentCacheIndex;
        if (uiIndex == ruiIndex)
            rpResult = apInfo;
        return rpResult ? BSContainer::Stop : BSContainer::Continue;
    }

    const int& rCacheType;
    const unsigned int& ruiIndex;
    ActorValueInfo*& rpResult;
};

// Skips the empty entries of a list of actor values.
template <class F>
struct ActorValueVisitor
{
    BSContainer::ForEachResult operator()(ActorValueInfo* apInfo) const
    {
        if (apInfo)
            return rFunctor(apInfo);
        return BSContainer::Continue;
    }

    const F& rFunctor;
};

// Visits the enabled actor values of a type (or of every type).
template <class F>
struct ActorValueTypeVisitor
{
    BSContainer::ForEachResult operator()(ActorValueInfo* apInfo) const
    {
        if (apInfo && (eType == ActorValue::AVT_ALL || apInfo->eType == (unsigned int)eType) && !apInfo->IsDisabled())
            return rFunctor(apInfo);
        return BSContainer::Continue;
    }

    const F& rFunctor;
    ActorValue::AVType eType;
};

// src: PC_PDB_2019 0x1406a0820
// ActorValue::ForEachActorValue<lambda_65c0172ddb18be5e55824d96c346c9b4>
void ActorValue_ForEachActorValue_lambda_65c0172d(const lambda_65c0172ddb18be5e55824d96c346c9b4& arFunctor, ActorValue::AVType aeType)
{
    if (aeType == ActorValue::AVT_SPECIAL)
    {
        const ActorValueVisitor<lambda_65c0172ddb18be5e55824d96c346c9b4> kVisitor = { arFunctor };
        ActorValue::QInstance().kSpecialActorValues.ForEach(kVisitor);
    }
    else
    {
        const ActorValueTypeVisitor<lambda_65c0172ddb18be5e55824d96c346c9b4> kVisitor = { arFunctor, aeType };
        const BSTArray<ActorValueInfo*>& kList = BSTSingletonSDMBase_pinstanceS_TESDataHandler->kActorValueInfos;
        for (BSTArray<ActorValueInfo*>::const_iterator it = kList.begin(), itEnd = kList.end(); it != itEnd; ++it)
        {
            if (kVisitor(*it) == BSContainer::Stop)
                break;
        }
    }
}
}   // namespace ns_ActorValue_ForEachActorValue_lambda_65c0172d

// @f4 0x1406a0970
namespace ns_ActorValue_ForEachActorValue_lambda_d6fbed78 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult == BSContainer::Stop)
                break;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 (ActorValueInfo; fields this function reads)
class ActorValueInfo
{
public:
    char cTESForm[0x168];
    int iOldActorValue;
    unsigned int bHidden : 1;
    unsigned int bDisabled : 1;
    unsigned int uiFlags2 : 29;
    unsigned int bHasOldActorValue : 1;
    unsigned int eType;
    unsigned int uiPad174;
    unsigned int uiPad178;
    unsigned int uiFullCacheIndex;
    unsigned int uiPermanentCacheIndex;

    bool IsDisabled() const { return bDisabled; }
    bool HasOldActorValue() const { return bHasOldActorValue; }
};

// src: PC_PDB_2019 (TESDataHandler; the ActorValueInfo form array at 0x998)
class TESDataHandler
{
public:
    char cFormArrays[0x998];
    BSTArray<ActorValueInfo*> kActorValueInfos;
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;    // TESDataHandler::pinstanceS

// src: PC_PDB_2019 (BSTSingletonImplicit<T>::QInstance)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: PC_PDB_2019 (class ActorValue, 1144 bytes: the named actor value pointers, then the list at 0x438)
class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    enum AVType
    {
        AVT_SPECIAL = 5,
        AVT_ALL = 10,
    };


    ActorValueInfo* pNamed[0x87];
    BSTArray<ActorValueInfo*> kSpecialActorValues;
};

// Skips the empty entries of a list of actor values.
template <class F>
struct ActorValueVisitor
{
    BSContainer::ForEachResult operator()(ActorValueInfo* apInfo) const
    {
        if (apInfo)
            return rFunctor(apInfo);
        return BSContainer::Continue;
    }

    const F& rFunctor;
};

// Visits the enabled actor values of a type (or of every type).
template <class F>
struct ActorValueTypeVisitor
{
    BSContainer::ForEachResult operator()(ActorValueInfo* apInfo) const
    {
        if (apInfo && (eType == ActorValue::AVT_ALL || apInfo->eType == (unsigned int)eType) && !apInfo->IsDisabled())
            return rFunctor(apInfo);
        return BSContainer::Continue;
    }

    const F& rFunctor;
    ActorValue::AVType eType;
};

// The lambda in ActorValue.cpp that finds the actor value with an old index: what it captures, in order.
class lambda_d6fbed786a58c8691e84ae8a74d831b7
{
public:
    BSContainer::ForEachResult operator()(ActorValueInfo* apInfo) const
    {
        if (apInfo->HasOldActorValue() && apInfo->iOldActorValue == riOldActorValue)
            rpResult = apInfo;
        return rpResult ? BSContainer::Stop : BSContainer::Continue;
    }

    const int& riOldActorValue;
    const ActorValueInfo*& rpResult;
};

// src: PC_PDB_2019 0x1406a0970
// ActorValue::ForEachActorValue<lambda_d6fbed786a58c8691e84ae8a74d831b7>
void ActorValue_ForEachActorValue_lambda_d6fbed78(const lambda_d6fbed786a58c8691e84ae8a74d831b7& arFunctor, ActorValue::AVType aeType)
{
    if (aeType == ActorValue::AVT_SPECIAL)
    {
        const ActorValueVisitor<lambda_d6fbed786a58c8691e84ae8a74d831b7> kVisitor = { arFunctor };
        ActorValue::QInstance().kSpecialActorValues.ForEach(kVisitor);
    }
    else
    {
        const ActorValueTypeVisitor<lambda_d6fbed786a58c8691e84ae8a74d831b7> kVisitor = { arFunctor, aeType };
        const BSTArray<ActorValueInfo*>& kList = BSTSingletonSDMBase_pinstanceS_TESDataHandler->kActorValueInfos;
        for (BSTArray<ActorValueInfo*>::const_iterator it = kList.begin(), itEnd = kList.end(); it != itEnd; ++it)
        {
            if (kVisitor(*it) == BSContainer::Stop)
                break;
        }
    }
}
}   // namespace ns_ActorValue_ForEachActorValue_lambda_d6fbed78

// @f4 0x1406a0c00
namespace ns_std_Allocate_ActorValueOwner {
// std_Allocate_ActorValueOwner: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_ActorValueOwner(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < a_count ||
               (block = HeapAllocate(a_count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_ActorValueOwner

// @f4 0x1406a0c70
namespace ns_std_Allocate_Actor {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(void);
}

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* cbuffer, unsigned* initFence);                        // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void* MemoryManager_Allocate(void* cbuffer, size_t size, unsigned int align, bool zeroed); // MemoryManager::Allocate     // src: PDB 1.10.155

// Allocates the heap block that backs a std::function wrapper around an
// actor-value member function pointer (three pointers per element).
void* std_Allocate_Actor(size_t count)
{
    void* result = nullptr;
    if (count != 0)
    {
        if (count > 0xAAAAAAAAAAAAAAALL)
            goto bad_alloc;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, count * 24, 0, false);
        if (result == nullptr)
        {
bad_alloc:
            std::_Xbad_alloc();
            __debugbreak();
        }
    }
    return result;
}
}   // namespace ns_std_Allocate_Actor

// @f4 0x1406a0cf0
namespace ns_std_Callable_fun_ApplyX {
typedef uint64_t (*HelperCallback_35)(uint64_t, uint64_t, float, float, uint64_t);

void std_Callable_fun_ApplyX(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6)
{
    const float value111 = *reinterpret_cast<const float*>(arg4);
    const uint64_t value191 = *reinterpret_cast<const uint64_t*>(arg6);
    const uint64_t value301 = *reinterpret_cast<const uint64_t*>(arg2);
    const float value411 = *reinterpret_cast<const float*>(arg5);
    const uint64_t value451 = *reinterpret_cast<const uint64_t*>(arg1);
    reinterpret_cast<HelperCallback_35>(value451)(value301, arg3, value111, value411, value191);
}
}   // namespace ns_std_Callable_fun_ApplyX

// @f4 0x1406a0f20
namespace ns_BSTArray_ActorValueInfo_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ActorValueInfo_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ActorValueInfo_BSTArrayHeapAllocator_ctor

// @f4 0x1406a0f50
namespace ns_ConcreteFormFactory_ActorValueInfo_98_ctor {
class TESForm;
class ActorValueInfo;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<ActorValueInfo, 98>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(98, this);
}
}   // namespace ns_ConcreteFormFactory_ActorValueInfo_98_ctor

// @f4 0x1406a10c0
namespace ns_BSTArray_ActorValueInfo_BSTArrayHeapAllocator_dtor {
struct ActorValueInfo;  // ActorValueInfo
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<ActorValueInfo*, BSTArrayHeapAllocator>
struct ActorValueInfoPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_ActorValueInfo_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void ActorValueInfoPtrArray::BSTArray_ActorValueInfo_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_ActorValueInfo_BSTArrayHeapAllocator_dtor

// @f4 0x1406a1110
namespace ns_ConcreteFormFactory_ActorValueInfo_98_dtor {
class TESForm;
class ActorValueInfo;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<ActorValueInfo, 98>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(98);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_ActorValueInfo_98_dtor

// @f4 0x1406a1140
namespace ns_ConcreteObjectFormFactory_ActorValueInfo_98_119_4_dtor {
extern char ConcreteFormFactory_ActorValueInfo_98_vftable;

void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(void* object);

struct ConcreteFormFactoryActorValueInfo {
    void* vtable;
};

void ConcreteObjectFormFactory_ActorValueInfo_98_119_4_dtor(ConcreteFormFactoryActorValueInfo* object) {
    object->vtable = &ConcreteFormFactory_ActorValueInfo_98_vftable;
    IFormFactory_UnregisterFormFactory(0x62);
    return IFormFactory_dtor(object);
}
}   // namespace ns_ConcreteObjectFormFactory_ActorValueInfo_98_119_4_dtor

// @f4 0x1406a1190
namespace ns_std_Func_class_dtor_ActorValueOwner {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_ActorValueOwner(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_ActorValueOwner

// @f4 0x1406a11c0
namespace ns_std_Func_class_dtor_Actor {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_Actor(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_Actor

// @f4 0x1406a1210
namespace ns_std_function_float_cdecl_ActorValueOwner_ActorValueInfo_dtor {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_float_cdecl_ActorValueOwner_ActorValueInfo_dtor();
};

void ObjectStub::std_function_float_cdecl_ActorValueOwner_ActorValueInfo_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_std_function_float_cdecl_ActorValueOwner_ActorValueInfo_dtor

// @f4 0x1406a1260
namespace ns_std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_dtor {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_dtor();
};

void ObjectStub::std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_dtor

// @f4 0x1406a12b0
namespace ns_std_function_float_cdecl_ActorValueOwner_ActorValueInfo_operator_assign {
class FuncImpl
{
public:
    virtual FuncImpl* Copy(void* where);
    virtual FuncImpl* Move(void* where);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Delete(bool dealloc);
};

class Function
{
public:
    char buffer[0x18];
    FuncImpl* impl;           // 0x18

    Function* std_function_float_cdecl_ActorValueOwner_ActorValueInfo_operator_assign(Function* other);
};

Function* Function::std_function_float_cdecl_ActorValueOwner_ActorValueInfo_operator_assign(Function* other)
{
    if (this != other)
    {
        if (impl)
        {
            impl->Delete(impl != (FuncImpl*)this);
            impl = 0;
        }
        FuncImpl* src = other->impl;
        if (src == 0)
            impl = 0;
        else if (src == (FuncImpl*)other)
            impl = src->Copy(this);
        else
            impl = src->Copy(0);
    }
    return this;
}
}   // namespace ns_std_function_float_cdecl_ActorValueOwner_ActorValueInfo_operator_assign

// @f4 0x1406a1320
namespace ns_std_function_operator_assign_Actor {
// The stored target of a callback, kept inline or on the heap.
struct CallbackImpl
{
    virtual CallbackImpl* Copy(void* where) = 0;
    virtual CallbackImpl* Move(void* where) = 0;
    virtual void Call() = 0;
    virtual const void* TargetType() const = 0;
    virtual void DeleteThis(bool freeMemory) = 0;
};

// A copyable callback: small targets live in the inline space, others on the heap.
struct Callback
{
    void* space[3];
    CallbackImpl* impl;  // 0x18

    bool IsLocal() const { return static_cast<void*>(impl) == static_cast<const void*>(space); }

    Callback& std_function_operator_assign_Actor(const Callback& other);
};

// Copy assignment: drops the current target, then copies the other's.
Callback& Callback::std_function_operator_assign_Actor(const Callback& other)
{
    if (this != &other) {
        if (impl != 0) {
            impl->DeleteThis(!IsLocal());
            impl = 0;
        }
        if (other.impl == 0)
            impl = 0;
        else if (other.IsLocal())
            impl = other.impl->Copy(space);
        else
            impl = other.impl->Copy(0);
    }
    return *this;
}
}   // namespace ns_std_function_operator_assign_Actor

// @f4 0x1406a13d0
namespace ns_std_Func_class_operator_call_ActorValueOwner {
// The callable's vtable: slot 2 takes the argument block.  src: reasoned name
struct CallableVtbl {
    void* m_pad00[2];
    void (*slot2)(void* self, void* pArgument);   // +0x10
};

// The callable stored by the functor.  src: reasoned name
struct Callable {
    CallableVtbl* m_pVtable;   // +0x00
};

// The functor that owns the callable.  src: reasoned name
struct Functor {
    uint8_t m_pad00[0x18];
    Callable* m_pCallable;     // +0x18
};

// Reports a call on an empty functor.  src: symbol (std::_Xbad_function_call)
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_function_call();
}

// Invokes the stored callable with the argument.  src: reasoned name
void std_Func_class_operator_call_ActorValueOwner(Functor* self, void* pArgument)
{
    Callable* pCallable = self->m_pCallable;
    if (pCallable == NULL)
        std::_Xbad_function_call();

    pCallable->m_pVtable->slot2(pCallable, &pArgument);
}
}   // namespace ns_std_Func_class_operator_call_ActorValueOwner

// @f4 0x1406a1400
namespace ns_std_Func_class_operator_call_Actor {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}

struct Target
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10(void* arg1, void* arg2, void* arg3, void* arg4, void* arg5) = 0;
};

struct Wrapper
{
    void* unk00;
    void* unk08;
    void* unk10;
    Target* target;
};

void std_Func_class_operator_call_Actor(Wrapper* wrapper, uint64_t arg2, void* arg3, float arg4, uint64_t arg5, uint64_t arg6)
{
    Target* target = wrapper->target;
    if (!target)
        std::_Xbad_function_call();
    target->unk10(&arg2, arg3, &arg4, &arg5, &arg6);
}
}   // namespace ns_std_Func_class_operator_call_Actor

// @f4 0x1406a1460
namespace ns_ConcreteFormFactory_ActorValueInfo_98_scalar_deleting_dtor {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const ConcreteFormFactory_ActorValueInfo_98_vftable[];
void IFormFactory_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteFormFactoryOfActorValueInfo; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteFormFactoryOfActorValueInfo(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = ConcreteFormFactory_ActorValueInfo_98_vftable;
    IFormFactory_UnregisterFormFactory(98);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_ActorValueInfo_98_scalar_deleting_dtor

// @f4 0x1406a14d0
namespace ns_ConcreteObjectFormFactory_ActorValueInfo_98_119_4_scalar_deleting_dtor {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const ConcreteFormFactory_ActorValueInfo_98_vftable[];
void IFormFactory_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfActorValueInfo; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfActorValueInfo(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = ConcreteFormFactory_ActorValueInfo_98_vftable;
    IFormFactory_UnregisterFormFactory(98);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_ActorValueInfo_98_119_4_scalar_deleting_dtor

// @f4 0x1406a1540
namespace ns_std_Func_base_scalar_deleting_dtor_ActorValueOwner {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_ActorValueOwner;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_base_scalar_deleting_dtor_ActorValueOwner(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_ActorValueOwner;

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
}   // namespace ns_std_Func_base_scalar_deleting_dtor_ActorValueOwner

// @f4 0x1406a1590
namespace ns_std_Func_base_scalar_deleting_dtor_Actor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_Actor;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_base_scalar_deleting_dtor_Actor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_Actor;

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
}   // namespace ns_std_Func_base_scalar_deleting_dtor_Actor

// @f4 0x1406a15e0
namespace ns_std_Func_impl_scalar_deleting_dtor_ActorValueOwner {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_ActorValueOwner;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_impl_scalar_deleting_dtor_ActorValueOwner(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_ActorValueOwner;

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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_ActorValueOwner

// @f4 0x1406a1630
namespace ns_std_Func_impl_scalar_deleting_dtor_Actor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_Actor;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_impl_scalar_deleting_dtor_Actor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_Actor;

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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_Actor

// @f4 0x1406a1680
namespace ns_ActorValueInfo_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void ActorValueInfo_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* ActorValueInfo_scalar_deleting_dtor(void* object, uint32_t flags)
{
    ActorValueInfo_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_ActorValueInfo_scalar_deleting_dtor

// @f4 0x1406a16e0
namespace ns_BSTArray_ActorValueInfo_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_ActorValueInfo_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_ActorValueInfo_BSTArrayHeapAllocator_Add

// @f4 0x1406a1740
namespace ns_BSTArray_ActorValueInfo_BSTArrayHeapAllocator_AddUninitialized {
struct ActorValueInfo;  // ActorValueInfo

// BSTArray<ActorValueInfo*, BSTArrayHeapAllocator>
struct ActorValueInfoPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ActorValueInfoPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(ActorValueInfo*));
}
}   // namespace ns_BSTArray_ActorValueInfo_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1406a1780
namespace ns_BSTArray_ActorValueInfo_BSTArrayHeapAllocator_Clear {
struct ActorValueInfo;  // ActorValueInfo

// BSTArray<ActorValueInfo*, BSTArrayHeapAllocator>
struct ActorValueInfoPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void ActorValueInfoPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_ActorValueInfo_BSTArrayHeapAllocator_Clear

// @f4 0x1406a17b0
namespace ns_ConcreteFormFactory_ActorValueInfo_98_Create {
struct MemoryManager;
struct ActorValueInfo;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
ActorValueInfo* ActorValueInfo_ctor(void* storage);

ActorValueInfo* ConcreteFormFactory_ActorValueInfo_98_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x190, 0, false);
    return storage ? ActorValueInfo_ctor(storage) : 0;
}
}   // namespace ns_ConcreteFormFactory_ActorValueInfo_98_Create

// @f4 0x1406a1810
namespace ns_ActorValueInfo_GetFormEditorID {
extern const char str_empty[]; // ""

// Reasoned: the name at 0x68, or "" when there is none.
struct ActorValueInfo_GetFormEditorID_Object
{
    const char* ActorValueInfo_GetFormEditorID() const;

    uint8_t     unk00[0x68];
    const char* name; // 0x68
};

const char* ActorValueInfo_GetFormEditorID_Object::ActorValueInfo_GetFormEditorID() const
{
    return (uintptr_t)name >= 1 ? name : str_empty;
}
}   // namespace ns_ActorValueInfo_GetFormEditorID

// @f4 0x1406a1830
namespace ns_ActorValueInfo_GetFormEditorIDLength {
// Reasoned: the name length (0x70), measured from the text (0x68) when not cached (0xffff).
struct ActorValueInfo_GetFormEditorIDLength_Name
{
    size_t ActorValueInfo_GetFormEditorIDLength() const;

    uint8_t     unk00[0x68];
    const char* text;   // 0x68
    uint16_t    length; // 0x70
};

size_t ActorValueInfo_GetFormEditorIDLength_Name::ActorValueInfo_GetFormEditorIDLength() const
{
    if (length == 0xffff)
        return strlen(text);
    return length;
}
}   // namespace ns_ActorValueInfo_GetFormEditorIDLength

// @f4 0x1406a1860
namespace ns_ConcreteFormFactory_ActorValueInfo_98_GetFormID {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class ActorValueInfo;

const ENUM_FORM_ID kAVIF = static_cast<ENUM_FORM_ID>(0x62);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<ActorValueInfo, kAVIF>*)
{
    return kAVIF;
}
}   // namespace ns_ConcreteFormFactory_ActorValueInfo_98_GetFormID

// @f4 0x1406a1870
namespace ns_ConcreteFormFactory_ActorValueInfo_98_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_ActorValueInfo_98_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_ActorValueInfo_98_GetFormName

// @f4 0x1406a1880
namespace ns_ConcreteObjectFormFactory_ActorValueInfo_98_119_4_GetObjectCategory {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class ActorValueInfo;

const OBJECT_CATEGORY_TYPE kActorValueInfoObjectCategory = static_cast<OBJECT_CATEGORY_TYPE>(4);
typedef ConcreteObjectFormFactory<
    ActorValueInfo, static_cast<ENUM_FORM_ID>(0x62),
    static_cast<OBJECT_TYPE>(119), kActorValueInfoObjectCategory> ActorValueInfoObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_CATEGORY_TYPE GetObjectCategory(const ActorValueInfoObjectFactory*)
{
    return kActorValueInfoObjectCategory;
}
}   // namespace ns_ConcreteObjectFormFactory_ActorValueInfo_98_119_4_GetObjectCategory

// @f4 0x1406a1890
namespace ns_ConcreteObjectFormFactory_ActorValueInfo_98_119_4_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_ActorValueInfo_98_119_4_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_ActorValueInfo_98_119_4_GetObjectName

// @f4 0x1406a18a0
namespace ns_ConcreteObjectFormFactory_ActorValueInfo_98_119_4_GetObjectType {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class ActorValueInfo;

const OBJECT_TYPE kActorValueInfoObjectType = static_cast<OBJECT_TYPE>(119);
typedef ConcreteObjectFormFactory<
    ActorValueInfo, static_cast<ENUM_FORM_ID>(0x62),
    kActorValueInfoObjectType, static_cast<OBJECT_CATEGORY_TYPE>(4)> ActorValueInfoObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const ActorValueInfoObjectFactory*)
{
    return kActorValueInfoObjectType;
}
}   // namespace ns_ConcreteObjectFormFactory_ActorValueInfo_98_119_4_GetObjectType

// @f4 0x1406a18b0
namespace ns_ActorValueInfo_QFullCacheIndex {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    long long unkc0;
    long long unkc8;
    long long unkd0;
    long long unkd8;
    long long unke0;
    long long unke8;
    long long unkf0;
    long long unkf8;
    long long unk100;
    long long unk108;
    long long unk110;
    long long unk118;
    long long unk120;
    long long unk128;
    long long unk130;
    long long unk138;
    long long unk140;
    long long unk148;
    long long unk150;
    long long unk158;
    long long unk160;
    long long unk168;
    long long unk170;
    unsigned char pad178;
    unsigned char pad179;
    unsigned char pad17a;
    unsigned char pad17b;
    unsigned int unk17c;
};

unsigned int ActorValueInfo_QFullCacheIndex(C* self)
{
    return self->unk17c;
}
}   // namespace ns_ActorValueInfo_QFullCacheIndex

// @f4 0x1406a18c0
namespace ns_ActorValueInfo_QPermanentCacheIndex {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    long long unkc0;
    long long unkc8;
    long long unkd0;
    long long unkd8;
    long long unke0;
    long long unke8;
    long long unkf0;
    long long unkf8;
    long long unk100;
    long long unk108;
    long long unk110;
    long long unk118;
    long long unk120;
    long long unk128;
    long long unk130;
    long long unk138;
    long long unk140;
    long long unk148;
    long long unk150;
    long long unk158;
    long long unk160;
    long long unk168;
    long long unk170;
    long long unk178;
    unsigned int unk180;
};

unsigned int ActorValueInfo_QPermanentCacheIndex(C* self)
{
    return self->unk180;
}
}   // namespace ns_ActorValueInfo_QPermanentCacheIndex

// @f4 0x1406a18d0
namespace ns_ActorValueInfo_SetFlag {
// An object with 32-bit flags at +0x16c.  src: reasoned name
struct Flags {
    char unknown000[0x16c];
    uint32_t bits;

    void ActorValueInfo_SetFlag(uint32_t mask, bool on);
};

// Sets or clears the masked flags.
void Flags::ActorValueInfo_SetFlag(uint32_t mask, bool on)
{
    if (on)
        bits |= mask;
    else
        bits &= ~mask;
}
}   // namespace ns_ActorValueInfo_SetFlag

// @f4 0x1406a18f0
namespace ns_ActorValueInfo_SetModifiedCallback {
extern "C" void std_function_operator_assign_Actor(void* self);

struct Cls {
    uint8_t unk00[0x18];
    void* ptr18;
};

extern "C" void ActorValueInfo_SetModifiedCallback(Cls* self, Cls* other)
{
    std_function_operator_assign_Actor(reinterpret_cast<uint8_t*>(self) + 0x48);
    void* p = other->ptr18;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        bool flag = (p != other);
        reinterpret_cast<void(*)(void*, bool)>(vt[4])(p, flag);
        other->ptr18 = nullptr;
    }
    void* q = other->ptr18;
    if (q != nullptr) {
        void** vt = *reinterpret_cast<void***>(q);
        bool flag = (q != other);
        reinterpret_cast<void(*)(void*, bool)>(vt[4])(q, flag);
        other->ptr18 = nullptr;
    }
}
}   // namespace ns_ActorValueInfo_SetModifiedCallback

// @f4 0x1406a1950
namespace ns_std_Func_impl_Copy_ActorValueOwner {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char std_Func_impl_vftable_ActorValueOwner;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Copy_ActorValueOwner(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &std_Func_impl_vftable_ActorValueOwner;
    where->payload = source->payload;
    return where;
}
}   // namespace ns_std_Func_impl_Copy_ActorValueOwner

// @f4 0x1406a19c0
namespace ns_std_Func_impl_Copy_Actor {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char std_Func_impl_vftable_Actor;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Copy_Actor(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &std_Func_impl_vftable_Actor;
    where->payload = source->payload;
    return where;
}
}   // namespace ns_std_Func_impl_Copy_Actor

// @f4 0x1406a1a30
namespace ns_std_Func_impl_Delete_this_ActorValueOwner {
// src: RTTI. std::_Func_impl<std::_Callable_fun<float (*)(const ActorValueOwner*, const ActorValueInfo&)>, std::allocator<std::function<float (const ActorValueOwner*, const ActorValueInfo&)>>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block
// through the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct ActorValueFunctionFuncImpl
{
    virtual ActorValueFunctionFuncImpl* _Copy(void* where) = 0;
    virtual ActorValueFunctionFuncImpl* _Move(void* where) = 0;
    virtual float _Do_call(const void* owner, const void* info) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~ActorValueFunctionFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void ActorValueFunctionFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_ActorValueOwner

// @f4 0x1406a1a90
namespace ns_std_Func_impl_Delete_this_Actor {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// std::function storage for a void(Actor*, const ActorValueInfo&, float, float, Actor*) callback.
class ActorValueCallbackImpl
{
public:
    virtual ActorValueCallbackImpl* _Copy(void* where) const;
    virtual void _Do_call(void* actor, const void* info, float oldValue, float delta, void* source);
    virtual const void* _Target_type() const;
    virtual const void* _Get() const;
    virtual void _Delete_this(bool deallocate);
    virtual ~ActorValueCallbackImpl();
};

// src: RTTI std::_Func_impl<...>, virtual slot 4 (_Delete_this)
void ActorValueCallbackImpl::_Delete_this(bool deallocate)
{
    this->~ActorValueCallbackImpl();
    if (deallocate) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
}
}   // namespace ns_std_Func_impl_Delete_this_Actor

// @f4 0x1406a1af0
namespace ns_std_Func_impl_Do_call_ActorValueOwner {
// Reasoned: a stored callback (function pointer at 0x08).
struct std_Func_impl_Do_call_ActorValueOwner_Callback
{
    void* unk00;
    void* (*function)(void* object, void* argument); // 0x08

    void* std_Func_impl_Do_call_ActorValueOwner(void* const* object, void* argument) const;
};

void* std_Func_impl_Do_call_ActorValueOwner_Callback::std_Func_impl_Do_call_ActorValueOwner(void* const* object, void* argument) const
{
    return function(*object, argument);
}
}   // namespace ns_std_Func_impl_Do_call_ActorValueOwner

// @f4 0x1406a1b00
namespace ns_std_Func_impl_Do_call_Actor {
typedef uint64_t (*HelperCallback_36)(uint64_t, uint64_t, float, float, uint64_t);

void std_Func_impl_Do_call_Actor(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6)
{
    const float value111 = *reinterpret_cast<const float*>(arg4);
    const uint64_t value191 = *reinterpret_cast<const uint64_t*>(arg6);
    const uint64_t value301 = *reinterpret_cast<const uint64_t*>(arg2);
    const float value411 = *reinterpret_cast<const float*>(arg5);
    const uint64_t value451 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    reinterpret_cast<HelperCallback_36>(value451)(value301, arg3, value111, value411, value191);
}
}   // namespace ns_std_Func_impl_Do_call_Actor

// @f4 0x1406a1b80
namespace ns_std_Func_impl_Get_ActorValueOwner {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_ActorValueOwner(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_ActorValueOwner

// @f4 0x1406a1b90
namespace ns_std_Func_impl_Get_Actor {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_Actor(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_Actor

// @f4 0x1406a1ba0
namespace ns_std_Func_class_Local_ActorValueOwner {
class NiPointer {
public:
    bool std_Func_class_Local_ActorValueOwner();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_ActorValueOwner()
{
    return pointer == this;
}
}   // namespace ns_std_Func_class_Local_ActorValueOwner

// @f4 0x1406a1bb0
namespace ns_std_Func_class_Local_Actor {
class NiPointer {
public:
    bool std_Func_class_Local_Actor();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_Actor()
{
    return pointer == this;
}
}   // namespace ns_std_Func_class_Local_Actor

// @f4 0x1406a1bc0
namespace ns_std_Func_impl_Move_ActorValueOwner {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char std_Func_impl_vftable_ActorValueOwner;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Move_ActorValueOwner(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &std_Func_impl_vftable_ActorValueOwner;
    where->payload = source->payload;
    return where;
}
}   // namespace ns_std_Func_impl_Move_ActorValueOwner

// @f4 0x1406a1c30
namespace ns_std_Func_impl_Move_Actor {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char std_Func_impl_vftable_Actor;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Move_Actor(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &std_Func_impl_vftable_Actor;
    where->payload = source->payload;
    return where;
}
}   // namespace ns_std_Func_impl_Move_Actor

// @f4 0x1406a1ca0
namespace ns_std_Func_class_Reset_ActorValueOwner {
struct Node
{
    virtual Node* unknown000(Node* other) = 0;
    uint8_t unknown008[0x10];
    Node* unknown018;
};

void std_Func_class_Reset_ActorValueOwner(Node* object, Node* source)
{
    Node* owner = source->unknown018;
    if (owner == NULL)
    {
        object->unknown018 = NULL;
        return;
    }
    if (owner == source)
        object->unknown018 = owner->unknown000(object);
    else
        object->unknown018 = owner->unknown000(NULL);
}
}   // namespace ns_std_Func_class_Reset_ActorValueOwner

// @f4 0x1406a1d00
namespace ns_std_Func_class_Reset_Actor {
struct Node
{
    virtual Node* unknown000(Node* other) = 0;
    uint8_t unknown008[0x10];
    Node* unknown018;
};

void std_Func_class_Reset_Actor(Node* object, Node* source)
{
    Node* owner = source->unknown018;
    if (owner == NULL)
    {
        object->unknown018 = NULL;
        return;
    }
    if (owner == source)
        object->unknown018 = owner->unknown000(object);
    else
        object->unknown018 = owner->unknown000(NULL);
}
}   // namespace ns_std_Func_class_Reset_Actor

// @f4 0x1406a1d80
namespace ns_std_Func_impl_Target_type_ActorValueOwner {
extern void* float_cdecl_ActorValueOwner_const_ptr64_ActorValueInfo_const_ptr64_RTTI_Type_Descriptor;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x143734890.
void* std_Func_impl_Target_type_ActorValueOwner()
{
    return &float_cdecl_ActorValueOwner_const_ptr64_ActorValueInfo_const_ptr64_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_ActorValueOwner

// @f4 0x1406a1d90
namespace ns_std_Func_impl_Target_type_Actor {
extern void* void_cdecl_Actor_ptr64_ActorValueInfo_const_ptr64_float_float_Actor_ptr64_RTTI_Type_Descriptor;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437348d8.
void* std_Func_impl_Target_type_Actor()
{
    return &void_cdecl_Actor_ptr64_ActorValueInfo_const_ptr64_float_float_Actor_ptr64_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_Actor

// @f4 0x1406a1da0
namespace ns_std_Func_class_Tidy_ActorValueOwner {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_ActorValueOwner(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_ActorValueOwner

// @f4 0x1406a1dd0
namespace ns_std_Func_class_Tidy_Actor {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_Actor(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_Actor

// @f4 0x1406a1e00
namespace ns_std_allocator_allocate_ActorValueOwner {
struct MemoryManager;
struct ListNode
{
    ListNode* next;
    ListNode* previous;
    void* value;
};
struct ListAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline ListNode* AllocateNodes(size_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return static_cast<ListNode*>(
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * sizeof(ListNode), 0, false));
}

ListNode* std_allocator_allocate_Callable_fun(ListAllocator*, size_t count)
{
    ListNode* nodes = 0;
    if (count)
    {
        if (count > size_t(-1) / sizeof(ListNode) || !(nodes = AllocateNodes(count)))
        {
            std::_Xbad_alloc();
        }
    }
    return nodes;
}
}   // namespace ns_std_allocator_allocate_ActorValueOwner

// @f4 0x1406a1e70
namespace ns_std_allocator_allocate_Actor {
class MemoryManager;
class GameAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements(GameAllocator*, size_t count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (count != 0) {
        if (count <= SIZE_MAX / elementSize) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace ns_std_allocator_allocate_Actor

// @f4 0x1406a1ee0
namespace ns_std_allocator_deallocate_ActorValueOwner {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_ActorValueOwner(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_allocator_deallocate_ActorValueOwner

// @f4 0x1406a1f20
namespace ns_std_allocator_deallocate_Actor {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_Actor(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_allocator_deallocate_Actor

// @f4 0x142a55900
namespace ns_init_DEG_15_ActorValue {
extern float DEG_1_ActorValue;
extern float real_41700000;
extern float DEG_15_ActorValue;

void init_DEG_15_ActorValue()
{
	DEG_15_ActorValue = real_41700000 * DEG_1_ActorValue;
}
}   // namespace ns_init_DEG_15_ActorValue

// @f4 0x142a55920
namespace ns_init_DEG_1_ActorValue {
extern float DEG_TO_RAD_ActorValue;
extern float DEG_1_ActorValue;

void init_DEG_1_ActorValue()
{
    DEG_1_ActorValue = DEG_TO_RAD_ActorValue;
}
}   // namespace ns_init_DEG_1_ActorValue

// @f4 0x142a55940
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_ActorValue {
extern unsigned char EmptyIdentifierSC_ActorValue[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_ActorValue()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_ActorValue, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_ActorValue

// @f4 0x142a55950
namespace ns_init_bhkConvert_fBS2HkScaleSC_ActorValue {
extern float fHk2BSScaleSC_ActorValue;
extern float fBS2HkScaleSC_ActorValue;

float init_bhkConvert_fBS2HkScaleSC_ActorValue()
{
    fBS2HkScaleSC_ActorValue = 1.0f / fHk2BSScaleSC_ActorValue;
    return 1.0f / fHk2BSScaleSC_ActorValue;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_ActorValue

// @f4 0x142a55970
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ActorValue {
extern float DEG_15_ActorValue;
extern float fMaxAngleToConsiderForwardC_ActorValue;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_ActorValue()
{
    fMaxAngleToConsiderForwardC_ActorValue = DEG_15_ActorValue;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ActorValue

// @f4 0x142a55990
namespace ns_init_Movement_Constants_fSmallAngleS_ActorValue {
extern float DEG_1_ActorValue;
extern float fSmallAngleS_ActorValue;

void init_Movement_Constants_fSmallAngleS_ActorValue()
{
    fSmallAngleS_ActorValue = DEG_1_ActorValue;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_ActorValue

// @f4 0x142a559b0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ActorValue {
extern float DEG_1_ActorValue;
extern float fSmallAngleSpeedS_ActorValue;

void init_Movement_Constants_fSmallAngleSpeedS_ActorValue()
{
    fSmallAngleSpeedS_ActorValue = DEG_1_ActorValue;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ActorValue

// @f4 0x142a559d0
namespace ns_init_sActorValueFormFactory {
extern void* sActorValueFormFactory;
extern void* ConcreteObjectFormFactory_ActorValueInfo_98_119_4_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sActorValueFormFactory();
int atexit_atonexit(void (*apFunc)());

void init_sActorValueFormFactory()
{
	IFormFactory_RegisterFormFactory(0x62, &sActorValueFormFactory);
	sActorValueFormFactory = ConcreteObjectFormFactory_ActorValueInfo_98_119_4_vftable;
	atexit_atonexit(atexit_sActorValueFormFactory);
}
}   // namespace ns_init_sActorValueFormFactory

// @f4 0x142a55a00
namespace ns_init_bhkConvert_vBS2HkScaleSC_ActorValue {
extern float fBS2HkScaleSC_ActorValue;
extern float vBS2HkScaleSC_ActorValue;
extern float vBS2HkScaleSC_m128_f32_1_ActorValue;
extern float vBS2HkScaleSC_m128_f32_2_ActorValue;

void init_bhkConvert_vBS2HkScaleSC_ActorValue()
{
	vBS2HkScaleSC_ActorValue = fBS2HkScaleSC_ActorValue;
	vBS2HkScaleSC_m128_f32_1_ActorValue = fBS2HkScaleSC_ActorValue;
	vBS2HkScaleSC_m128_f32_2_ActorValue = fBS2HkScaleSC_ActorValue;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_ActorValue

// @f4 0x142a55a30
namespace ns_init_bhkConvert_vHk2BSScaleSC_ActorValue {
extern float fHk2BSScaleSC_ActorValue;
extern float vHk2BSScaleSC_ActorValue;
extern float vHk2BSScaleSC_m128_f32_1_ActorValue;
extern float vHk2BSScaleSC_m128_f32_2_ActorValue;

void init_bhkConvert_vHk2BSScaleSC_ActorValue()
{
	vHk2BSScaleSC_ActorValue = fHk2BSScaleSC_ActorValue;
	vHk2BSScaleSC_m128_f32_1_ActorValue = fHk2BSScaleSC_ActorValue;
	vHk2BSScaleSC_m128_f32_2_ActorValue = fHk2BSScaleSC_ActorValue;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_ActorValue

// @f4 0x142bb8090
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorValue {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorValue
