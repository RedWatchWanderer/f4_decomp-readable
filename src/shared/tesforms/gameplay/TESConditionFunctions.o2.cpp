// Functions of shared/tesforms/gameplay/TESConditionFunctions in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Actor.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <cstdint>
#include "MemoryManager.h"
#include <windows.h>
#include <stdlib.h>

// @f4 0x1404da680
namespace ns_TESConditionFunctions_lambda_151a48a7_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TESConditionFunctions_lambda_151a48a7_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_TESConditionFunctions_lambda_151a48a7_operator_call

// @f4 0x1404da6a0
namespace ns_TESConditionFunctions_lambda_2fbf3144_operator_call {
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
int TESConditionFunctions_lambda_2fbf3144_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace ns_TESConditionFunctions_lambda_2fbf3144_operator_call

// @f4 0x1404da6d0
namespace ns_TESConditionFunctions_lambda_2fbf3144_helper_func_cdecl {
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
int TESConditionFunctions_lambda_2fbf3144_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace ns_TESConditionFunctions_lambda_2fbf3144_helper_func_cdecl

// @f4 0x1404da760
namespace ns_ScriptIsOrExtends {
struct Node
{
    virtual void* Dtor(unsigned int flags);
    volatile long refCount;
    uint32_t pad;
    uint64_t key;
    Node* next;
};

struct List
{
    Node* head;
};

static inline void Release(Node* p)
{
    if (p)
    {
        if (_InterlockedDecrement(&p->refCount) == 0)
            p->Dtor(1);
    }
}

bool ScriptIsOrExtends(List* list, uint64_t* key)
{
    bool found = false;
    Node* node = list->head;
    if (node)
        _InterlockedIncrement(&node->refCount);
    bool done = false;
    while (!done)
    {
        if (!node)
        {
            done = true;
        }
        else
        {
            found = node->key == *key;
            Node* next = node->next;
            if (next != node)
            {
                Node* old = node;
                node = next;
                if (next)
                    _InterlockedIncrement(&next->refCount);
                Release(old);
            }
            if (found)
            {
                Release(node);
                done = true;
            }
        }
    }
    return found;
}
}   // namespace ns_ScriptIsOrExtends

// @f4 0x1404dada0
namespace ns_ExtractFloatFromCFParam {
// src: copies the low four bytes of a machine word into a float.
float UnpackFloatFromWord(uintptr_t word)
{
    float value = 0.0f;
    memcpy_s(&value, sizeof(value), &word, sizeof(value));
    return value;
}
}   // namespace ns_ExtractFloatFromCFParam

// @f4 0x1404daef0
namespace ns_TESConditionFunctions_lambda_4e813d3c_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object4* m0;
    void** m8;
};

struct Object2
{
    void* m0;
};

struct Object3
{
    void* m0;
};

struct Object4
{
    float m0;
};

extern float real_3f800000;
extern "C" int BGSListForm_GetItemIndex(void*, void*);

unsigned int TESConditionFunctions_lambda_4e813d3c_operator_call(Object* apArg1, Object2* apArg2)
{
    void** list = apArg1->m8;
    void* form = apArg2->m0;
    void* item = *list;
    float value;
    if (BGSListForm_GetItemIndex(item, form) >= 0)
    {
        value = real_3f800000;
    }
    else
    {
        value = 0.0f;
    }
    apArg1->m0->m0 = value;
    return !(value > 0.0f);
}
}   // namespace ns_TESConditionFunctions_lambda_4e813d3c_operator_call

// @f4 0x1404db040
namespace ns_CompareRefFilteredEditorLocations {
struct TESObjectREFR;
struct BGSKeyword;
struct BGSLocation;

struct TESObjectREFR_Vtbl {
    uint8_t pad00[0x260];
    BGSLocation* (*GetEditorLocation)(TESObjectREFR* ref);
};

struct LocalTESObjectREFR {
    TESObjectREFR_Vtbl* vtable;
};

extern "C" BGSLocation* BGSLocation_FindLocationWithKeyword(BGSLocation* location, const BGSKeyword* filter);

namespace {

// src: PC_PDB_2019 0x1404db040
bool CompareRefFilteredEditorLocations(TESObjectREFR* apRef, TESObjectREFR* apCompRef, BGSKeyword* apFilter)
{
    bool result = false;
    if (apRef && apCompRef) {
        LocalTESObjectREFR* ref = (LocalTESObjectREFR*)apRef;
        BGSLocation* refLocation = ref->vtable->GetEditorLocation(apRef);
        if (refLocation) {
            BGSLocation* refFound = BGSLocation_FindLocationWithKeyword(refLocation, apFilter);
            if (refFound) {
                LocalTESObjectREFR* compRef = (LocalTESObjectREFR*)apCompRef;
                BGSLocation* compLocation = compRef->vtable->GetEditorLocation(apCompRef);
                if (compLocation) {
                    BGSLocation* compFound = BGSLocation_FindLocationWithKeyword(compLocation, apFilter);
                    result = refFound == compFound;
                }
            }
        }
    }
    return result;
}

}
}   // namespace ns_CompareRefFilteredEditorLocations

// @f4 0x1404db0e0
namespace ns_CompareRefFilteredCurrentLocations {
struct ActorBase;
struct ActorData;
struct Group;

ActorData* TESObjectREFR_GetCurrentLocation(ActorBase* a_actor);           // the actor's data
Group* BGSLocation_FindLocationWithKeyword(ActorData* a_data, void* a_key);   // the group for a key

// src: reasoned - true when both actors resolve to the same group for a_key.
bool CompareRefFilteredCurrentLocations(ActorBase* a_first, ActorBase* a_second, void* a_key)
{
	if (a_first && a_second) {
		ActorData* firstData = TESObjectREFR_GetCurrentLocation(a_first);
		if (firstData) {
			Group* group = BGSLocation_FindLocationWithKeyword(firstData, a_key);
			if (group) {
				ActorData* secondData = TESObjectREFR_GetCurrentLocation(a_second);
				if (secondData)
					return group == BGSLocation_FindLocationWithKeyword(secondData, a_key);
			}
			return false;
		}
	}
	return false;
}
}   // namespace ns_CompareRefFilteredCurrentLocations

// @f4 0x1404db240
namespace ns_TESConditionFunctions_lambda_090969b7_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESConditionFunctions_lambda_090969b7_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESConditionFunctions_lambda_090969b7_operator_call

// @f4 0x1404db2c0
namespace ns_TESConditionFunctions_lambda_cef0939b_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESConditionFunctions_lambda_cef0939b_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESConditionFunctions_lambda_cef0939b_operator_call

// @f4 0x1404db340
namespace ns_TESConditionFunctions_lambda_2f551e8f_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESConditionFunctions_lambda_2f551e8f_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESConditionFunctions_lambda_2f551e8f_operator_call

// @f4 0x1404db3c0
namespace ns_TESConditionFunctions_lambda_de7c09b8_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_Streamer_RescheduleEntry_NiTexture(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESConditionFunctions_lambda_de7c09b8_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_NiTexture(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSTextureDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESConditionFunctions_lambda_de7c09b8_operator_call

// @f4 0x1404db440
namespace ns_TESConditionFunctions_lambda_2fbe083c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;

void BSResource_Streamer_RescheduleEntry_BSShaderData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESConditionFunctions_lambda_2fbe083c_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSShaderData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSMaterialDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESConditionFunctions_lambda_2fbe083c_operator_call

// @f4 0x1404db4d0
namespace ns_TESConditionFunctions_lambda_569aee97_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESConditionFunctions_lambda_569aee97_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_TESConditionFunctions_lambda_569aee97_operator_call

// @f4 0x1404db4f0
namespace ns_TESConditionFunctions_lambda_569aee97_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TESConditionFunctions_lambda_569aee97_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_TESConditionFunctions_lambda_569aee97_helper_func_cdecl

// @f4 0x1404db540
namespace ns_TESConditionFunctions_lambda_97e0830f_operator_call {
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

bool TESConditionFunctions_lambda_97e0830f_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESConditionFunctions_lambda_97e0830f_operator_call

// @f4 0x1404db590
namespace ns_TESConditionFunctions_lambda_97e0830f_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESConditionFunctions_lambda_97e0830f_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_TESConditionFunctions_lambda_97e0830f_helper_func_cdecl

// @f4 0x1404db650
namespace ns_TESConditionFunctions_lambda_e6c5c329_operator_call {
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

bool TESConditionFunctions_lambda_e6c5c329_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESConditionFunctions_lambda_e6c5c329_operator_call

// @f4 0x1404db6a0
namespace ns_TESConditionFunctions_lambda_e6c5c329_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESConditionFunctions_lambda_e6c5c329_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_TESConditionFunctions_lambda_e6c5c329_helper_func_cdecl

// @f4 0x1404db700
namespace ns_TESConditionFunctions_lambda_15608b03_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool TESConditionFunctions_lambda_15608b03_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, handle);
    return true;
}
}   // namespace ns_TESConditionFunctions_lambda_15608b03_operator_call

// @f4 0x1404db720
namespace ns_TESConditionFunctions_lambda_15608b03_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool TESConditionFunctions_lambda_15608b03_helper_func_cdecl(void* object) {
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, object);
    return true;
}
}   // namespace ns_TESConditionFunctions_lambda_15608b03_helper_func_cdecl

// @f4 0x1404db750
namespace ns_TESConditionFunctions_lambda_705c8d2c_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool TESConditionFunctions_lambda_705c8d2c_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, handle);
    return true;
}
}   // namespace ns_TESConditionFunctions_lambda_705c8d2c_operator_call

// @f4 0x1404db770
namespace ns_TESConditionFunctions_lambda_705c8d2c_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool TESConditionFunctions_lambda_705c8d2c_helper_func_cdecl(void* object) {
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, object);
    return true;
}
}   // namespace ns_TESConditionFunctions_lambda_705c8d2c_helper_func_cdecl

// @f4 0x1404db810
namespace ns_TESConditionFunctions_lambda_a3bf751a_operator_call {
class TESForm;
class FormEntryArray;

struct FormEntry {
    TESForm* form;
};

struct FormTypeCollector {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormEntryArray* output, const FormEntry* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType(FormTypeCollector* collector, const FormEntry& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace ns_TESConditionFunctions_lambda_a3bf751a_operator_call

// @f4 0x1404db850
namespace ns_TESConditionFunctions_lambda_b214b5ef_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int TESConditionFunctions_lambda_b214b5ef_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_TESConditionFunctions_lambda_b214b5ef_operator_call

// @f4 0x1404db890
namespace ns_TESConditionFunctions_lambda_e89c6a3b_operator_call {
extern "C" int BGSInventoryItem_SumStackCounts(__int64, int, int, __int64);

bool Cond_1(unsigned int v1011, unsigned int v1012)
{
    return v1011 < v1012;
}

static __forceinline void Help_1(__int64& v1009, __int64& a0, unsigned int& v1011)
{
    v1009 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 8));
    v1011 = (unsigned int)((int)(-1));
}

static __forceinline void Help_2(unsigned int& v1011, __int64& v1006, __int64& v1015, __int64& v1013, unsigned int& v1014)
{
    v1011 = (unsigned int)(((__int64)*(__int64*)((char*)(v1006) + v1015) == v1013) ? v1014 : v1011);
    v1014 = (unsigned int)(v1014 + (unsigned int)1);
}

static __forceinline int Body(__int64 a0, __int64 a1)
{
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    unsigned int v1008;
    __int64 v1009;
    __int64 v1010;
    unsigned int v1011;
    unsigned int v1012;
    unsigned int v1014;
    __int64 v1013;
    __int64 v1015;
    unsigned int v1021;
    v1004 = (__int64)(*(__int64*)((unsigned char*)((__int64)(a0))));
    auto t1 = *(__int64*)((char*)((__int64)(a1)) + 8);
    v1005 = (__int64)(t1);
    v1006 = (unsigned int)(*(int*)((char*)((__int64)(a1))));
    *(__int64*)((char*)(v1004)) = (__int64)(v1005);
    {
      v1007 = (__int64)((*(__int64*)((char*)(v1004) + 8)));
    }
    v1008 = (unsigned int)((int)1);
    if (v1007 != (__int64)0) {
        v1006 = (unsigned int)(((unsigned int)(v1006) < v1008) ? v1008 : (unsigned int)(v1006));
        *(int*)((char*)(v1007) + 32) = (int)((unsigned int)(v1006));
    }
    v1010 = (__int64)(*(__int64*)((unsigned char*)((__int64)(a0))));
    Help_1(v1009, a0, v1011);
    v1012 = (unsigned int)(*(int*)((char*)(v1009) + 24));
    v1013 = (__int64)(*(__int64*)((char*)(v1010)));
    v1014 = (unsigned int)((unsigned int)0);
    if (v1012 != (unsigned int)0) {
        v1006 = (unsigned int)(v1014);
        LocalL:;
        if (v1011 == (unsigned int)(-1)) {
            v1015 = (__int64)(*(__int64*)((char*)(v1009) + 8));
            Help_2(v1011, v1006, v1015, v1013, v1014);
            v1006 = (__int64)(v1006 + (__int64)8);
            if (v1014 < v1012) goto LocalL;
        }
    }
    if (Cond_1(v1011, v1012)) {
        v1021 = (int)BGSInventoryItem_SumStackCounts((__int64)(v1010), (int)((int)(v1011)), (unsigned int)((int)(v1014)), (__int64)(v1006));
        *(int*)((char*)(v1009) + 32) += (int)(v1021);
    }
    return (int)v1008;
}

int TESConditionFunctions_lambda_e89c6a3b_operator_call(__int64 a0, __int64 a1)
{
    int ret_p2;
    if ((__int64)(a1) != (__int64)0) {
        ret_p2 = Body(a0, a1);
    } else {
        ret_p2 = 1;
    }
    return ret_p2;
}
}   // namespace ns_TESConditionFunctions_lambda_e89c6a3b_operator_call

// @f4 0x1404db950
namespace ns_TESConditionFunctions_lambda_b1f4adc9_operator_call {
extern "C" int BGSListForm_GetItemIndex(void* a1, void* a2);

struct Inner
{
    float* m_pValue;
    void* m_pKey;
};

struct Self
{
    Inner* m_p0;
};

int TESConditionFunctions_lambda_b1f4adc9_operator_call(Self* self, void** a2)
{
    Inner* p = self->m_p0;
    void* key = *(void**)p->m_pKey;
    int r = BGSListForm_GetItemIndex(key, *a2);
    float v = (r >= 0) ? 1.0f : 0.0f;
    *p->m_pValue = v;
    return !(v > 0.0f);
}
}   // namespace ns_TESConditionFunctions_lambda_b1f4adc9_operator_call

// @f4 0x1404dbaf0
namespace ns_TESConditionFunctions_lambda_5ccdec56_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int TESConditionFunctions_lambda_5ccdec56_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, slot);
    return 1;
}
}   // namespace ns_TESConditionFunctions_lambda_5ccdec56_operator_call

// @f4 0x1404dbd60
namespace ns_BSTThreadScrapFunction_ctor_lambda_f95be250 {
void BSCore_CreateThreadScrapFunction_lambda_f95be250(void* apThis);

void* BSTThreadScrapFunction_ctor_lambda_f95be250(void* apThis)
{
	BSCore_CreateThreadScrapFunction_lambda_f95be250(apThis);
	return apThis;
}
}   // namespace ns_BSTThreadScrapFunction_ctor_lambda_f95be250

// @f4 0x1404dbdb0
namespace ns_std_function_BSContainer_ForEachResult_cdecl_BSScript_Object_ctor_lambda_f95be250 {
void std_Func_class_Do_alloc_lambda_f95be250(void* object, uint64_t source, uint64_t* result);

void* std_function_BSContainer_ForEachResult_cdecl_BSScript_Object_ctor_lambda_f95be250(void* object, uint64_t context, uint64_t mode, uint64_t source)
{
    uint64_t result;
    std_Func_class_Do_alloc_lambda_f95be250(object, source, &result);
    return object;
}
}   // namespace ns_std_function_BSContainer_ForEachResult_cdecl_BSScript_Object_ctor_lambda_f95be250

// @f4 0x1404dbec0
namespace ns_Find_TESConditionFunctions {
struct SearchValue
{
    void* value;
};

struct SearchArray
{
    uint32_t unknown000;
    uint8_t unknown004[4];
    void* data;
    uint8_t unknown010[0x60];
    uint32_t count;
};

int Find_TESConditionFunctions(SearchArray* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (; startIndex < count; ++startIndex)
    {
        if (result != -1)
            break;
        void** entries;
        if (object->unknown000 & 0x80000000)
            entries = (void**)&object->data;
        else
            entries = (void**)object->data;
        if (entries[startIndex] == target->value)
            result = startIndex;
    }
    return result;
}
}   // namespace ns_Find_TESConditionFunctions

// @f4 0x1404dbf20
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_25c4f3a6 {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_b389c64a_lambda_c8ef73ce(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_25c4f3a6(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_b389c64a_lambda_c8ef73ce(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_25c4f3a6

// @f4 0x1404dc040
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_a3bf751a {
struct Record
{
    uint8_t unknown000[0x1a];
    uint8_t unknown01a;
};

struct Element
{
    Record* record;
    uint8_t unknown008[0x20];
};

struct ElementArray
{
    Element* begin() const { return count == 0 ? 0 : data; }
    Element* end() const { return count == 0 ? 0 : data + count; }

    Element* data;
    uint8_t unknown008[8];
    uint32_t count;
};

struct Context
{
    const uint8_t* key;
    void** receiver;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* receiver, Element& element);

int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_a3bf751a(ElementArray* array, Context* context)
{
    for (Element& element : *array)
    {
        if (element.record->unknown01a == *context->key)
            BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*context->receiver, element);
    }
    return 1;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_a3bf751a

// @f4 0x1404dc290
namespace ns_BGSInventoryList_ForEach_lambda_d6a1dcb5 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_d6a1dcb5(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_d6a1dcb5(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_d6a1dcb5 on the items under the read lock.
void Collection::BGSInventoryList_ForEach_lambda_d6a1dcb5(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_d6a1dcb5(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_d6a1dcb5

// @f4 0x1404dc2e0
namespace ns_BSTArray_ForEach_GetItemCountFunctor {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A base object that can be placed in the world.  src: RTTI
class TESBoundObject;

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // BGSInventoryItem::SumStackCounts  // src: modding community (Buffout 4 PDB)
    int32_t BGSInventoryItem_SumStackCounts();

    TESBoundObject* object;
    void* stacks;
};

namespace {
// Counts the items whose object is in a list.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct GetItemCountFunctor {
    BSContainer::ForEachResult operator()(BGSInventoryItem& item)
    {
        TESBoundObject* object = item.object;
        uint32_t index = 0xFFFFFFFF;
        for (int32_t i = 0; static_cast<uint32_t>(i) < objects.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<TESBoundObject**>(objects.data)[i] == object) {
                index = i;
            }
        }
        if (index < objects.size) {
            count += item.BGSInventoryItem_SumStackCounts();
        }
        return BSContainer::kContinue;
    }

    uint8_t pad00[0x8];
    BSTArray<TESBoundObject*, BSTArrayHeapAllocator> objects;  // src: reasoned (+0x8)
    int32_t count;                                             // src: reasoned (+0x20)
};
}

// Calls the functor on each item until it says to stop.
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<GetItemCountFunctor>(GetItemCountFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BGSInventoryItem& item : *this) {
        result = functor(item);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_GetItemCountFunctor

// @f4 0x1404dc380
namespace ns_BGSInventoryList_ForEach_GetItemCountFunctor {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_GetItemCountFunctor(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_GetItemCountFunctor(void* items, void* argument) throw();

// Run BSTArray_ForEach_GetItemCountFunctor on the items under the read lock.
void Collection::BGSInventoryList_ForEach_GetItemCountFunctor(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_ForEach_GetItemCountFunctor(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_GetItemCountFunctor

// @f4 0x1404dc3d0
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_b389c64a_lambda_c8ef73ce {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_b389c64a_lambda_c8ef73ce(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = BGSEquipSlot_ForEachBaseSlot_lambda_b389c64a_lambda_c8ef73ce(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_b389c64a_lambda_c8ef73ce

// @f4 0x1404dc4a0
namespace ns_TESContainer_ForEachContainerObject_lambda_e89c6a3b {
struct Sub
{
    char pad00[0x20];
    uint32_t field20;               // 0x20
};

struct Entry
{
    void* head;                     // 0x00
    Sub* sub;             // 0x08
};

struct List
{
    char pad00[8];
    void** data;                    // 0x08
    char pad10[8];
    uint32_t count;                 // 0x18
    char pad1c[4];
    uint32_t total;                 // 0x20
};

struct Context
{
    Entry* entry;         // 0x00
    List* list;           // 0x08
};

struct Item
{
    uint32_t level;                 // 0x00
    char pad04[4];
    void* head;                     // 0x08
};

struct Items
{
    char pad00[8];
    Item** data;          // 0x08
    uint32_t count;                 // 0x10

    int TESContainer_ForEachContainerObject_lambda_e89c6a3b(Context* context);
};

uint32_t BGSInventoryItem_SumStackCounts(Entry* entry);

int Items::TESContainer_ForEachContainerObject_lambda_e89c6a3b(Context* context)
{
    for (uint32_t i = 0; i < count; ++i)
    {
        Item* item = data[i];
        if (!item)
            continue;
        uint32_t level = item->level;
        Entry* entry = context->entry;
        entry->head = item->head;
        if (entry->sub)
            entry->sub->field20 = level < 1 ? 1 : level;
        List* list = context->list;
        entry = context->entry;
        void* head = entry->head;
        uint32_t found = 0xffffffff;
        uint32_t listCount = list->count;
        for (uint32_t j = 0; j < listCount && found == 0xffffffff; ++j)
        {
            if (list->data[j] == head)
                found = j;
        }
        if (found < listCount)
            list->total += BGSInventoryItem_SumStackCounts(entry);
    }
    return 1;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_e89c6a3b

// @f4 0x1404dc670
namespace ns_AIProcess_ForEachEquippedItem_lambda_82386431 {
struct EntryTarget {
    char field_00[0x1a];
    uint8_t kind;
};

struct ListEntry {
    EntryTarget* target;
    char field_08[0x20];
};

// A BSTArray<ListEntry> laid out as the engine's arrays are.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ListEntry* begin() const {
        return base.size == 0 ? 0 : static_cast<ListEntry*>(allocator.data);
    }
    ListEntry* end() const {
        return base.size == 0 ? 0 : static_cast<ListEntry*>(allocator.data) + base.size;
    }
};

BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* container);
EntryArray* AIProcess_GetEquippedItemArray(void* container);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* target, ListEntry* entry);

int AIProcess_ForEachEquippedItem_lambda_82386431(void* container, uint8_t kind, void* const* context)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(container);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    EntryArray* entries = AIProcess_GetEquippedItemArray(container);
    if (entries) {
        for (ListEntry& entry : *entries) {
            if (entry.target->kind == kind) {
                BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*context, &entry);
            }
        }
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        uint32_t newCount = lockCount - 1;
        if (newCount == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
            return newCount + 1;
        }
        _InterlockedDecrement((long*)&lock->lockCount);
    }
    return 1;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_82386431

// @f4 0x1404dc750
namespace ns_TESObjectREFR_ForEachEquippedItem_lambda_b0a38f99 {
// TESObjectREFR_ForEachEquippedItem_lambda_b0a38f99: when the owner has its shared data, adds a_item to the data's list under the
// data's lock.

struct ReadWriteLock
{
    volatile long writerThread;
    volatile long lockValue;
};

void BSReadWriteLock_LockForRead(ReadWriteLock* a_lock) throw();
void BSReadWriteLock_UnlockRead(ReadWriteLock* a_lock) throw();

struct ScopedLock
{
    explicit ScopedLock(ReadWriteLock* a_lock) throw() : lock(a_lock)
    {
        BSReadWriteLock_LockForRead(lock);
    }

    ~ScopedLock() throw()
    {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }

    ReadWriteLock* lock;
};

struct ItemList
{
    void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_d6a1dcb5(void** a_item) throw();
};

struct SharedData
{
    unsigned char pad00[0x58];
    ItemList items;
    unsigned char pad59[0x1f];
    ReadWriteLock lock;
};

struct DataOwner
{
    void TESObjectREFR_ForEachEquippedItem_lambda_b0a38f99(void* a_item);

    unsigned char pad000[0xf8];
    SharedData* data;
};

void DataOwner::TESObjectREFR_ForEachEquippedItem_lambda_b0a38f99(void* a_item)
{
    SharedData* shared = data;
    if (shared) {
        void* item = a_item;
        ScopedLock locker(&shared->lock);
        shared->items.BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_d6a1dcb5(&item);
    }
}
}   // namespace ns_TESObjectREFR_ForEachEquippedItem_lambda_b0a38f99

// @f4 0x1404dc7a0
namespace ns_AIProcess_ForEachEquippedItem_lambda_b1f4adc9 {
struct EntryOwner;
struct EntryArray;
struct ConditionContext;

struct EntryCondition
{
    const uint8_t& formType;
    ConditionContext& context;
};

struct EntryLock
{
    uint32_t ownerThread;
    long recursionCount;

    void Leave()
    {
        const long count = recursionCount;
        if (count - 1 == 0)
        {
            ownerThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&recursionCount, 0, count);
        }
        else
        {
            _InterlockedDecrement(&recursionCount);
        }
    }
};

EntryLock* AIProcess_GetEquippedItemArrayLock(EntryOwner* owner);
EntryArray* AIProcess_GetEquippedItemArray(EntryOwner* owner);
void BSSpinLock_Lock(EntryLock* lock, uint32_t spinCount);
int32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_b85d3c7a(EntryArray* entries, const EntryCondition& condition);

int32_t AIProcess_ForEachEquippedItem_lambda_b1f4adc9(EntryOwner* owner, uint8_t formType, ConditionContext& context)
{
    EntryLock* lock = AIProcess_GetEquippedItemArrayLock(owner);
    if (lock)
        BSSpinLock_Lock(lock, 0);

    EntryArray* entries = AIProcess_GetEquippedItemArray(owner);
    int32_t result;
    if (entries)
    {
        const EntryCondition condition = { formType, context };
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_b85d3c7a(entries, condition);
    }

    else
    {
        result = 1;
    }

    if (lock)
        lock->Leave();
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_b1f4adc9

// @f4 0x1404dc850
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_092a8db5 {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_1d513bb3(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_092a8db5(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_1d513bb3(process, 0x2b, &slot);
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_092a8db5

// @f4 0x1404dc870
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_4e813d3c {
// Stand-in (Q5 flagged until include/ has the class).
class Rel {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* AIProcess_GetEquippedItemArrayLock(void*);
extern void BSSpinLock_Lock(void*, int);
extern void* AIProcess_GetEquippedItemArray(void*);
extern int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_b85d3c7a(void*, void**);

int AIProcess_ForEachEquippedWeapon_lambda_4e813d3c(Rel* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel* obj = (Rel*)AIProcess_GetEquippedItemArrayLock(self);
    if (obj) {
        BSSpinLock_Lock(obj, 0);
    }
    int res;
    void* t = AIProcess_GetEquippedItemArray(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_b85d3c7a(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_4e813d3c

// @f4 0x1404dc970
namespace ns_BGSListForm_ForEachInList_CheckIfItemIsEquippedFunctor {
struct Elem {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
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
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual bool Test();
};

struct Ctx {
    float value;
    uint32_t pad;
    void* target;
};

struct Holder {
    char pad[0x20];
    Elem** data;
    uint32_t pad2;
    uint32_t pad3;
    uint32_t size;

    Elem** begin() { return size == 0 ? 0 : data; }
    Elem** end() { return size == 0 ? 0 : data + size; }
};

bool TESObjectREFR_WearingObject(void* target, Elem* e, int flag);

void BGSListForm_ForEachInList_CheckIfItemIsEquippedFunctor(Holder* self, Ctx* ctx)
{
    Elem** it = self->begin();
    Elem** last = self->end();
    for (; it != last; ++it) {
        Elem* e = *it;
        if (e->Test() && TESObjectREFR_WearingObject(ctx->target, e, 0)) {
            ctx->value = 1.0f;
            break;
        }
    }
}
}   // namespace ns_BGSListForm_ForEachInList_CheckIfItemIsEquippedFunctor

// @f4 0x1404dca00
namespace ns_BGSListForm_ForEachInList_IsRefAtLocationFunctor {
// A form; formType is the byte at +0x1a.
struct FormEntry
{
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint16_t unk12;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;

    bool BGSLocation_IsRefAtLocation(void* target, bool useVirtualLookup);
};

// The array of forms checked against the query.
struct FormEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// The query: the object to look for and the result weight set when it is found.
struct FormQuery
{
    void* target;
    float weight;
};

struct FormEntryOwner
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    FormEntryArray entries;

    void BGSListForm_ForEachInList_IsRefAtLocationFunctor(FormQuery* query);
};

// Sets the query's weight to 1.0 when one of the type 0x6b entries matches its target.
void FormEntryOwner::BGSListForm_ForEachInList_IsRefAtLocationFunctor(FormQuery* query)
{
    FormEntry** it = NULL;
    if (entries.size)
        it = static_cast<FormEntry**>(entries.data);
    FormEntry** end = NULL;
    if (entries.size)
        end = static_cast<FormEntry**>(entries.data) + entries.size;
    for (; it != end; ++it) {
        FormEntry* entry = *it;
        if (entry->formType == 0x6b && entry->BGSLocation_IsRefAtLocation(query->target, false)) {
            query->weight = 1.0f;
            return;
        }
    }
}
}   // namespace ns_BGSListForm_ForEachInList_IsRefAtLocationFunctor

// @f4 0x1404dcb10
namespace ns_BGSListForm_ForEachInList_GetItemCountFunctor {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class Unknown_ScrapAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_ScrapAllocator* allocator;
};

// A form; virtual function 46 (0x170) tells whether it is the kind of form the caller collects.
class TESForm {
public:
    virtual ~TESForm();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0a();
    virtual void Unk0b();
    virtual void Unk0c();
    virtual void Unk0d();
    virtual void Unk0e();
    virtual void Unk0f();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1a();
    virtual void Unk1b();
    virtual void Unk1c();
    virtual void Unk1d();
    virtual void Unk1e();
    virtual void Unk1f();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2a();
    virtual void Unk2b();
    virtual void Unk2c();
    virtual void Unk2d();
    virtual bool Unk2e() const;

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

// The forms a container holds that the condition counts.  src: PC_PDB_2019 (anonymous namespace)::GetItemCountFunctor
struct Unknown_Count {
    void operator()(TESForm* apForm)
    {
        if (apForm && apForm->Unk2e()) {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
            functor.allocator = &kForms;
            uint32_t index = kFormsBase.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), kForms.uiAllocSize, sizeof(TESForm*));
            functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
            TESForm** slot = static_cast<TESForm**>(kForms.pBuffer) + index;
            if (slot) {
                *slot = apForm;
            }
        }
    }

    Unknown_ScrapAllocator kForms;
    BSTArrayBase kFormsBase;
};

// A position in a BSTArray.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(TESForm** item) : item(item) {}
    TESForm**& Get() { return item; }
    TESForm*& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    TESForm** item;
};

// A BSTArray<TESForm*> on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator begin()
    {
        TESForm** first = nullptr;
        if (size) {
            first = static_cast<TESForm**>(data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end()
    {
        TESForm** last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<TESForm**>(data) + size;
        }
        return Unknown_Iterator(last);
    }
};

// A list of forms.  src: PC_PDB_2019 (class BGSListForm: TESForm, then ArrayOfForms at 0x20)
class BGSListForm : public TESForm {
public:
    // Calls arFunc on every form of the list.  src: PC_PDB_2019 0x1404dcb10 (BGSListForm::ForEachInList<GetItemCountFunctor>)
    void ForEachInList(Unknown_Count& arFunc);

    Unknown_Array ArrayOfForms;
};

void BGSListForm::ForEachInList(Unknown_Count& arFunc)
{
    for (auto& pForm : ArrayOfForms) {
        arFunc(pForm);
    }
}
}   // namespace ns_BGSListForm_ForEachInList_GetItemCountFunctor

// @f4 0x1404dcc70
namespace ns_IsInArray_BSTSmartPointer_TESCameraState_BSTSmartPointerIntrusiveRefCount_ArrayEqualFunctor_TESConditionFunctions {
bool IsInArray_BSTSmartPointer_TESCameraState_BSTSmartPointerIntrusiveRefCount_ArrayEqualFunctor_TESConditionFunctions(uint8_t* arr, const uint64_t* key)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 112);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = 0; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint64_t* buf = (*reinterpret_cast<uint32_t*>(arr) & 0x80000000)
            ? reinterpret_cast<const uint64_t*>(arr + 8)
            : *reinterpret_cast<const uint64_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx != static_cast<uint32_t>(-1);
}
}   // namespace ns_IsInArray_BSTSmartPointer_TESCameraState_BSTSmartPointerIntrusiveRefCount_ArrayEqualFunctor_TESConditionFunctions

// @f4 0x1404dcce0
namespace ns_IsInArray_TESConditionFunctions {
bool IsInArray_TESConditionFunctions(uint8_t* arr, const uint64_t* key)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 112);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = 0; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint64_t* buf = (*reinterpret_cast<uint32_t*>(arr) & 0x80000000)
            ? reinterpret_cast<const uint64_t*>(arr + 8)
            : *reinterpret_cast<const uint64_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx != static_cast<uint32_t>(-1);
}
}   // namespace ns_IsInArray_TESConditionFunctions

// @f4 0x1404dce80
namespace ns_BSScrapArray_EquippedItem_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_EquippedItem_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_EquippedItem_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_EquippedItem_ctor

// @f4 0x1404dceb0
namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_EquippedItem_BSScrapArrayAllocator_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_EquippedItem_BSScrapArrayAllocator_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ctor

// @f4 0x1404dd010
namespace ns_FindAliasWithScript_ctor {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    void* m8;
    void* m10;
    unsigned char m18;
    uint8_t pad19[0x7];
    void* m20;
    int m28;
    unsigned char m2c;
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    uint8_t pad0[0x8];
    int m8;
};

struct Object4
{
    Object5* m0;
};

struct Object5
{
    uint8_t pad0[0x8];
    int m8;
};

extern unsigned char FindAliasWithScript_vftable[];
void BSFixedString_ctor_2(void*, void*, Object2*, void*);

Object* FindAliasWithScript_ctor(Object* apArg1, void* apArg2, Object2* apArg3, void* apArg4, Object4* apArg5)
{
    apArg1->m8 = apArg2;
    (&apArg1->m0)[0] = &FindAliasWithScript_vftable;
    apArg1->m10 = apArg3->m0;
    if (apArg3->m0 != 0)
    {
        _InterlockedIncrement((long*)&apArg3->m0->m8);
    }
    BSFixedString_ctor_2(&apArg1->m18, apArg4, apArg3, apArg4);
    apArg1->m20 = apArg5->m0;
    if (apArg5->m0 != 0)
    {
        _InterlockedIncrement((long*)&apArg5->m0->m8);
    }
    apArg1->m28 = 0;
    apArg1->m2c = 0;
    return apArg1;
}
}   // namespace ns_FindAliasWithScript_ctor

// @f4 0x1404dd080
namespace ns_MiscStatManager_FindStatByCRC_ctor {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	Member8_Object k8;
	unsigned int u10;
};

extern void* MiscStatManager_FindStatByCRC_vftable[];
void BSFixedString_ctor(void*);

Object* MiscStatManager_FindStatByCRC_ctor(Object* apThis, unsigned int auiArg1)
{
	apThis->pVtable = MiscStatManager_FindStatByCRC_vftable;
	BSFixedString_ctor(&apThis->k8);
	apThis->u10 = (unsigned int)auiArg1;
	return apThis;
}
}   // namespace ns_MiscStatManager_FindStatByCRC_ctor

// @f4 0x1404dd0c0
namespace ns_GetItemCountFunctor_ctor {
// The scrap-heap block of a BSScrapArray.  src: RTTI (BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(NULL), data(NULL), capacity(0) {}

    void* heap;
    void* data;
    uint32_t capacity;
};

// BSTArrayBase constructor (not declared in BSTArray.h yet).
void BSTArrayBase_ctor(BSTArrayBase* array);

// A form; slot 46 says whether it stands for itself (else a form list, type 0x5e, is expanded).
struct Form {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual bool IsSingleForm();  // 46
    char pad08[0x12];
    uint8_t formType;             // 1A
};

// A BSScrapArray of forms.
struct FormArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18
    char pad1c[4];
    uint32_t flags;                   // 20

    FormArray* GetItemCountFunctor_ctor(Form* form);
};
// Append every form of a form list.
void BGSListForm_ForEachInList_GetItemCountFunctor(Form* list, FormArray* array);

// Constructor: the forms `form` stands for (itself, or the contents of a form list).
FormArray* FormArray::GetItemCountFunctor_ctor(Form* form)
{
    allocator.heap = NULL;
    allocator.data = NULL;
    allocator.capacity = 0;
    BSTArrayBase_ctor(&base);
    flags = 0;
    if (form != NULL)
    {
        if (form->IsSingleForm())
        {
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
            uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(Form*));
            new (static_cast<Form**>(allocator.data) + index) Form*(form);
        }
        else if (form->formType == 0x5e)
        {
            BGSListForm_ForEachInList_GetItemCountFunctor(form, this);
        }
    }
    return this;
}
}   // namespace ns_GetItemCountFunctor_ctor

// @f4 0x1404dd1d0
namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_dtor {
// src: PC_PDB_2019 0x1404dd1d0
// BSTArray<EquippedItem, BSScrapArrayAllocator>::~BSTArray<EquippedItem, BSScrapArrayAllocator>
// Original source file: Shared/TESForms/Gameplay/TESConditionFunctions.cpp
//
// Releases the two handles every entry owns, frees the block through the scrap allocator, clears the
// count, then runs the shared base destructor. The deallocator and the base destructor are bound to
// their own addresses in the shared symbols, so they are called by their placeholder names as free
// functions taking the object pointer, as the shared header convention allows.

// The reference-counted head of every referred object: its own vtable pointer, the destroy routine at
// vtable slot 1, the deleting destructor at slot 0, and the reference count at 8.
class BSReferredObject
{
public:
	virtual ~BSReferredObject();
	virtual void Destroy();

	unsigned int uiReferenceCount;
};

class SettingStub : public BSReferredObject
{
};

class Form : public BSReferredObject
{
};

// What the player has equipped in one slot: the equipped form and the game setting that owns the slot.
class EquippedItem
{
public:
	Form* pForm;
	void* pPad0[2];
	SettingStub* pGameSetting;
	void* pPad1;
};

// The scrap allocator keeps an eight-byte block header in front of the entries.
class BSScrapBlock
{
public:
	void* pBlockHeader;
	EquippedItem items[1];
};

class BSScrapArrayAllocator
{
public:
	void* pAllocated;
	BSScrapBlock* pBlock;
	void* pPad;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	~BSTArray();
};

extern "C" void BSScrapArrayAllocator_Deallocate(void* pAllocator);   // BSScrapArrayAllocator::Deallocate
extern "C" void BSTArrayBase_dtor(void* pBase);        // BSTArrayBase::~BSTArrayBase

template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
	if (this->pBlock) {
		if (this->size) {
			EquippedItem* pItem = this->pBlock->items;
			size_t uiRemaining = this->size;
			do {
				SettingStub* pSetting = pItem->pGameSetting;
				if (pSetting) {
					long lCount = _InterlockedDecrement((long*)&pSetting->uiReferenceCount);
					if (lCount == 0) {
						pSetting->Destroy();
					}
				}
				Form* pForm = pItem->pForm;
				if (pForm) {
					long lFormCount = _InterlockedDecrement((long*)&pForm->uiReferenceCount);
					if (lFormCount == 0) {
						delete pForm;
					}
				}
				++pItem;
			} while (--uiRemaining > 0);
		}
		BSScrapArrayAllocator_Deallocate(this);
		this->size = 0;
	}
	BSTArrayBase_dtor(&this->size);
}

template class BSTArray<EquippedItem, BSScrapArrayAllocator>;
}   // namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_dtor

// @f4 0x1404dd260
namespace ns_BSTSmartPointer_BSScript_Object_BSTSmartPointerIntrusiveRefCount_dtor {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline MemoryManager* GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return &MemoryManager_Instance_cbuffer;
}

struct Resource;

int32_t BSScript_Object_DecRef(Resource* resource);
void BSScript_Object_dtor(Resource* resource);

// Destroys and frees the held resource once it reports it is no longer in use.
void BSTSmartPointer_BSScript_Object_BSTSmartPointerIntrusiveRefCount_dtor(Resource** holder)
{
    Resource* resource = *holder;
    if (resource && BSScript_Object_DecRef(resource) == 0) {
        BSScript_Object_dtor(resource);
        MemoryManager_Deallocate(GetMemoryManager(), resource, false);
    }
}
}   // namespace ns_BSTSmartPointer_BSScript_Object_BSTSmartPointerIntrusiveRefCount_dtor

// @f4 0x1404dd300
namespace ns_BSTThreadScrapFunction_dtor_BSContainer_ForEachResult {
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
    void BSTThreadScrapFunction_dtor_BSContainer_ForEachResult();
};

void ObjectStub::BSTThreadScrapFunction_dtor_BSContainer_ForEachResult()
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
}   // namespace ns_BSTThreadScrapFunction_dtor_BSContainer_ForEachResult

// @f4 0x1404dd370
namespace ns_std_Func_class_dtor_BSContainer_ForEachResult {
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
void std_Func_class_dtor_BSContainer_ForEachResult(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_BSContainer_ForEachResult

// @f4 0x1404dd3b0
namespace ns_std_function_BSContainer_ForEachResult_cdecl_BSScript_Object_dtor {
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
    void std_function_BSContainer_ForEachResult_cdecl_BSScript_Object_dtor();
};

void ObjectStub::std_function_BSContainer_ForEachResult_cdecl_BSScript_Object_dtor()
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
}   // namespace ns_std_function_BSContainer_ForEachResult_cdecl_BSScript_Object_dtor

// @f4 0x1404dd410
namespace ns_FindAliasWithScript_dtor {
struct FindAliasWithScript_dtor_RefObject {
    virtual void* Destroy(uint32_t flags);
    volatile long refCount;
};

struct FindAliasWithScript_dtor_Object {
    void** vtable;
    void* unused;
    FindAliasWithScript_dtor_RefObject* first;
    void* name;
    FindAliasWithScript_dtor_RefObject* second;
};

void BSFixedString_dtor(void* name);

extern void* TESObjectREFRDef_IAliasFunctor_vftable[];

// Destructor: releases the two reference-counted members and the name, then resets the vtable.
void FindAliasWithScript_dtor(FindAliasWithScript_dtor_Object* object)
{
    FindAliasWithScript_dtor_RefObject* second = object->second;
    if (second && _InterlockedDecrement(&second->refCount) == 0) {
        second->Destroy(1);
    }
    BSFixedString_dtor(&object->name);
    FindAliasWithScript_dtor_RefObject* first = object->first;
    if (first && _InterlockedDecrement(&first->refCount) == 0) {
        first->Destroy(1);
    }
    object->vtable = TESObjectREFRDef_IAliasFunctor_vftable;
}
}   // namespace ns_FindAliasWithScript_dtor

// @f4 0x1404dd480
namespace ns_GetItemCountFunctor_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void GetItemCountFunctor_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::GetItemCountFunctor_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_GetItemCountFunctor_dtor

// @f4 0x1404dd4d0
namespace ns_BSScript_Object_operator_delete {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* counter);

void BSScript_Object_operator_delete(void* memory)
{
    if (memory == NULL)
        return;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(memory, false);
}
}   // namespace ns_BSScript_Object_operator_delete

// @f4 0x1404dd520
namespace ns_BSTSmartPointer_operator_assign_TESConditionFunctions {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer {
    RefCounted* object;

    SmartPointer* BSTSmartPointer_operator_assign_TESConditionFunctions(const SmartPointer& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer* SmartPointer::BSTSmartPointer_operator_assign_TESConditionFunctions(const SmartPointer& other)
{
    RefCounted* newObject = other.object;
    RefCounted* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_TESConditionFunctions

// @f4 0x1404dd700
namespace ns_CheckIfItemIsEquippedFunctor_operator_call {
class Arg1;
struct Object;

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual unsigned char V46();
};

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
};

unsigned char TESObjectREFR_WearingObject(unsigned __int64, Arg1*, unsigned int);

unsigned int CheckIfItemIsEquippedFunctor_operator_call(Object* apThis, Arg1* apArg1)
{
	unsigned char r0 = apArg1->V46();
	if ((unsigned char)r0)
	{
	unsigned char r1 = TESObjectREFR_WearingObject(apThis->u8, apArg1, 0);
	unsigned __int64 v0 = r1;
	if ((unsigned char)v0)
	{
	apThis->u0 = 0x3f800000;
	return 0;
	}
	}
	return 1;
}
}   // namespace ns_CheckIfItemIsEquippedFunctor_operator_call

// @f4 0x1404dd760
namespace ns_FindAliasWithScript_operator_call {
class BSFixedString;
class MemoryManager;
namespace BSScript {
class Object;
}
int FindAliasWithScript_operator_call(int64_t a1,int64_t a2);
namespace BSScript {
class Object {
public:
    unsigned int DecRef();
};
}
class BSFixedString {
public:
    char const * QString() const;
    unsigned int QLength() const;
};
class MemoryManager {
    friend int FindAliasWithScript_operator_call(int64_t a1,int64_t a2);
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
uint8_t FindAndConvertPapyrusVariableValue(uint64_t, int64_t, int64_t, uint64_t, int64_t);

void BSScript_Object_dtor(uint8_t *);

int FindAliasWithScript_operator_call(int64_t a1,int64_t a2)
{
    uint8_t *self;
    uint8_t v1;
    char v2;
    uint32_t v3;
    int64_t *v4;
    uint64_t v5;
    char *v6;
    uint8_t *home_8;

    if (*(int64_t *)(a2 + 0x10) == *(int64_t *)(a1 + 8)) {
        v4 = (int64_t *)(*(uint64_t (**)(int64_t *))(**(int64_t **)(a1 + 0x20) + 0x198))(*(int64_t **)(a1 + 0x20));
        v5 = (*(uint64_t (**)(int64_t *, uint64_t, int64_t))(*v4 + 0x38))(v4,0xa1,a2);
        v3 = ((BSFixedString *)((uint8_t *)(a1 + 0x18)))->QLength();
        if (v3 != 0) {
            v1 = FindAndConvertPapyrusVariableValue(v5,a1 + 0x10,a1 + 0x18,*(uint64_t *)(a1 + 0x20), a1 + 0x28);
            *(uint8_t *)(a1 + 0x2c) = v1;
        }
        else {
            v4 = *(int64_t **)(a1 + 0x20);
            home_8 = (uint8_t *)0x0;
            v6 = ((char *)(((BSFixedString *)((uint8_t *)(*(int64_t *)(a1 + 0x10) + 0x10)))->QString()));
            v2 = (*(char (**)(int64_t *, uint64_t, char *, bool, uint8_t * *, uint8_t))(*v4 + 0xf8))(v4,v5,v6,true,&home_8,0);
            self = home_8;
            *(uint8_t *)(a1 + 0x2c) = ((v2 == '\0') || (v1 = 1, home_8 == (uint8_t *)0x0) ? 0 : v1);
            if ((home_8 != (uint8_t *)0x0) && (v3 = ((BSScript::Object *)(home_8))->DecRef(), v3 == 0)) {
                BSScript_Object_dtor(self);
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
                }
                ((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Deallocate((void *)(self), false);
            }
        }
    }
    return *(char *)(a1 + 0x2c) == '\0';
}
}   // namespace ns_FindAliasWithScript_operator_call

// @f4 0x1404dd8a0
namespace ns_GetItemCountFunctor_operator_call_BGSInventoryItem {
struct TrackedObject;

// BSTArray<TrackedObject*>: the shared heap block followed by the element count.
struct ObjectArray : BSTArrayHeapAllocator, BSTArrayBase
{
    TrackedObject** items() const { return static_cast<TrackedObject**>(data); }

    // Index of the first slot holding object, or 0xffffffff.
    uint32_t IndexOf(TrackedObject* const& object) const
    {
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < size && index == 0xffffffff; ++i)
        {
            if (items()[i] == object)
                index = i;
        }
        return index;
    }
};

// Keeps a running total over a set of tracked objects.
struct ObjectTally
{
    void* vtable;
    ObjectArray objects;  // 0x08
    uint32_t total;       // 0x20

    int GetItemCountFunctor_operator_call_BGSInventoryItem(TrackedObject* const& object);
};

int BGSInventoryItem_SumStackCounts(TrackedObject* const& object);

// Adds the object's amount to the total when it is one of the tracked objects.
int ObjectTally::GetItemCountFunctor_operator_call_BGSInventoryItem(TrackedObject* const& object)
{
    TrackedObject* key = object;
    ObjectArray& list = objects;
    if (list.IndexOf(key) < list.size)
        total += BGSInventoryItem_SumStackCounts(object);
    return 1;
}
}   // namespace ns_GetItemCountFunctor_operator_call_BGSInventoryItem

// @f4 0x1404dd900
namespace ns_GetItemCountFunctor_operator_call_TESForm {
class BSScrapArrayAllocator {
public:
    void* data;
    uint32_t capacity;
};

struct Item {
    void* vtbl;
};

struct Container {
    void* owner;
    void* data;
    uint32_t capacity;
    uint32_t reserved;
    BSTArrayBase base;
};

typedef bool (*ItemFn)(Item*);

int GetItemCountFunctor_operator_call_TESForm(Container* self, Item* item)
{
    if (item)
    {
        if ((*(ItemFn**)item)[0x170 / 8](item))
        {
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor((BSScrapArrayAllocator*)self);
            uint32_t idx = self->base.AddUninitialized(functor, self->capacity, 8);
            void** slot = (void**)((uint8_t*)self->data + (uint64_t)idx * 8);
            if (slot)
                *slot = item;
        }
    }
    return 1;
}
}   // namespace ns_GetItemCountFunctor_operator_call_TESForm

// @f4 0x1404dd980
namespace ns_IsRefAtLocationFunctor_operator_call {
extern "C" bool BGSLocation_IsRefAtLocation(void* self, void* a, uint32_t b);

struct Obj {
    uint64_t unk00;
    uint32_t unk08;
};

struct Arg {
    uint8_t unk00[0x1A];
    uint8_t unk1A;
};

extern "C" uint32_t IsRefAtLocationFunctor_operator_call(Obj* self, Arg* arg)
{
    if (arg->unk1A == 0x6B) {
        if (BGSLocation_IsRefAtLocation(arg, reinterpret_cast<void*>(self->unk00), 0)) {
            self->unk08 = 0x3F800000;
            return 0;
        }
    }
    return 1;
}
}   // namespace ns_IsRefAtLocationFunctor_operator_call

// @f4 0x1404dd9c0
namespace ns_std_Func_base_scalar_deleting_dtor_BSContainer_ForEachResult_Object {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_BSContainer_ForEachResult;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_base_scalar_deleting_dtor_BSContainer_ForEachResult_Object(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_BSContainer_ForEachResult;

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
}   // namespace ns_std_Func_base_scalar_deleting_dtor_BSContainer_ForEachResult_Object

// @f4 0x1404dda10
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_f95be250 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_BSContainer_ForEachResult;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_impl_scalar_deleting_dtor_lambda_f95be250(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_BSContainer_ForEachResult;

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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_f95be250

// @f4 0x1404dda60
namespace ns_EquippedItem_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    uint8_t pad10[0x10];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0(int);
    int m8; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* EquippedItem_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->m20 != 0)
    {
        Object2* value = apArg1->m20;
        long count0 = _InterlockedDecrement((long*)&apArg1->m20->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    if (apArg1->m8 != 0)
    {
        Object3* value2 = apArg1->m8;
        if (_InterlockedDecrement((long*)&apArg1->m8->m8) == 0)
        {
            value2->vf0(1);
        }
    }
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
}   // namespace ns_EquippedItem_scalar_deleting_dtor

// @f4 0x1404ddaf0
namespace ns_FindAliasWithScript_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object3* m10; // +0x10
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char TESObjectREFRDef_IAliasFunctor_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

void* FindAliasWithScript_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->m20 != 0)
    {
        Object2* value = apArg1->m20;
        if (_InterlockedDecrement((long*)&apArg1->m20->m8) == 0)
        {
            value->vf0(1);
        }
    }
    BSFixedString_dtor(&apArg1->m18);
    if (apArg1->m10 != 0)
    {
        Object3* value4 = apArg1->m10;
        if (_InterlockedDecrement((long*)&apArg1->m10->m8) == 0)
        {
            value4->vf0(1);
        }
    }
    apArg1->m0 = TESObjectREFRDef_IAliasFunctor_vftable;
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
}   // namespace ns_FindAliasWithScript_scalar_deleting_dtor

// @f4 0x1404ddb90
namespace ns_IVisitProcedures_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IVisitProcedures_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* IVisitProcedures_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IVisitProcedures_vftable;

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
}   // namespace ns_IVisitProcedures_scalar_deleting_dtor

// @f4 0x1404ddbe0
namespace ns_BSScript_Object_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_Object_dtor(void*, int);

void* BSScript_Object_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_Object_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (apArg1 != 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
        }
    }
    return apArg1;
}
}   // namespace ns_BSScript_Object_scalar_deleting_dtor

// @f4 0x1404ddc50
namespace ns_BSScript_Variable_AsBool {
struct SomeObject {
    void* unk00;
    uint64_t target;
};

int BSScript_TypeInfo_GetRawType(SomeObject* object);

bool BSScript_Variable_AsBool(SomeObject* object)
{
    bool result = false;
    if (BSScript_TypeInfo_GetRawType(object) == 5)
        result = object->target != 0;
    return result;
}
}   // namespace ns_BSScript_Variable_AsBool

// @f4 0x1404ddc80
namespace ns_BSScript_Variable_AsFloat {
extern "C" {
    int32_t BSScript_TypeInfo_GetRawType(void* self);
}

struct TargetObject {
    uint64_t unk_field_0;
    float unk_field_8;
};

float BSScript_Variable_AsFloat(TargetObject* self) {
    if (BSScript_TypeInfo_GetRawType(self) == 4) {
        return self->unk_field_8;
    }
    return 0.0f;
}
}   // namespace ns_BSScript_Variable_AsFloat

// @f4 0x1404ddcb0
namespace ns_BSScript_Variable_AsInt {
extern "C" {
    int32_t BSScript_TypeInfo_GetRawType(void* self);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint32_t unk_field_2;
    uint32_t unk_field_3;
    uint32_t unk_field_4;
    uint32_t unk_field_5;
    uint32_t unk_field_6;
    uint32_t unk_field_7;
    uint32_t unk_field_8;
};

int32_t BSScript_Variable_AsInt(TargetObject* self) {
    if (BSScript_TypeInfo_GetRawType(self) == 3) {
        return (int32_t)self->unk_field_2;
    }
    return 0;
}
}   // namespace ns_BSScript_Variable_AsInt

// @f4 0x1404ddce0
namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_Clear {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    uint8_t pad10[0x8];
    int m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object3
{
    Object5* m0; // +0x0
    uint8_t pad8[0x10];
    Object4* m18; // +0x18
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0(int);
    int m8; // +0x8
};


void BSScrapArrayAllocator_Deallocate(Object*);

void BSTArray_EquippedItem_BSScrapArrayAllocator_Clear(Object* apArg1, unsigned char apArg2)
{
    Object3* value8 = (Object3*)apArg1->m8;
    if (apArg1->m8 != 0)
    {
        Object3* value7 = (Object3*)apArg1->m8;
        if (apArg1->m18 != 0)
        {
            void* value = &apArg1->m8->m8;
            int value2 = apArg1->m18;
            Object3* cur = (Object3*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m18 != 0)
                {
                    Object4* value5 = cur->m18;
                    long count0 = _InterlockedDecrement((long*)&cur->m18->m8);
                    if (count0 == 0)
                    {
                        value5->vf1();
                    }
                }
                if (cur->m0 != 0)
                {
                    Object5* value6 = cur->m0;
                    if (_InterlockedDecrement((long*)&cur->m0->m8) == 0)
                    {
                        value6->vf0(1);
                    }
                }
                cur = (Object3*)((uint8_t*)cur + 0x28);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value7 = cur;
        }
        if (apArg2 != 0)
        {
            BSScrapArrayAllocator_Deallocate(apArg1);
        }
        apArg1->m18 = 0;
        value8 = value7;
    }
}
}   // namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_Clear

// @f4 0x1404ddd70
namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_DestructItems {
struct Ref1
{
    virtual void* Delete(uint32_t flags);
    volatile long refCount;         // 0x08
};

struct Ref2
{
    virtual void Dummy0();
    virtual void Destroy();
    volatile long refCount;         // 0x08
};

struct Element
{
    uint8_t pad00[8];
    Ref1* first;          // 0x08
    uint8_t pad10[0x10];
    Ref2* second;         // 0x20

    ~Element() throw()
    {
        Ref2* b = second;
        if (b && _InterlockedDecrement(&b->refCount) == 0)
            b->Destroy();
        Ref1* a = first;
        if (a && _InterlockedDecrement(&a->refCount) == 0)
            a->Delete(1);
    }
};

struct Array
{
    uint8_t pad00[8];
    Element* data;        // 0x08

    void BSTArray_EquippedItem_BSScrapArrayAllocator_DestructItems(uint32_t first, uint32_t count);
};

void Array::BSTArray_EquippedItem_BSScrapArrayAllocator_DestructItems(uint32_t first, uint32_t count)
{
    Element* e = &data[first];
    for (uint32_t i = 0; i < count; ++i)
        e[i].~Element();
}
}   // namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_DestructItems

// @f4 0x1404dddf0
namespace ns_BSScript_TypeTraits_int_ExtractFromVariable {
extern "C" {
    int32_t BSScript_TypeInfo_GetRawType(void* self);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint32_t unk_field_2;
    uint32_t unk_field_3;
    uint32_t unk_field_4;
    uint32_t unk_field_5;
    uint32_t unk_field_6;
    uint32_t unk_field_7;
    uint32_t unk_field_8;
};

int32_t BSScript_TypeTraits_int_ExtractFromVariable(TargetObject* self) {
    if (BSScript_TypeInfo_GetRawType(self) == 3) {
        return (int32_t)self->unk_field_2;
    }
    return 0;
}
}   // namespace ns_BSScript_TypeTraits_int_ExtractFromVariable

// @f4 0x1404dde20
namespace ns_BSScript_TypeTraits_float_ExtractFromVariable {
extern "C" {
    int32_t BSScript_TypeInfo_GetRawType(void* self);
}

struct TargetObject {
    uint64_t unk_field_0;
    float unk_field_8;
};

float BSScript_TypeTraits_float_ExtractFromVariable(TargetObject* self) {
    if (BSScript_TypeInfo_GetRawType(self) == 4) {
        return self->unk_field_8;
    }
    return 0.0f;
}
}   // namespace ns_BSScript_TypeTraits_float_ExtractFromVariable

// @f4 0x1404dde50
namespace ns_BSScript_TypeTraits_bool_ExtractFromVariable {
namespace BSScript {

// The type of a script value.  src: modding community (Buffout 4 PDB)
class TypeInfo {
public:
    // The raw type codes.  src: reasoned (int 3 and bool 5, read from the code)
    enum RawType { kNone = 0, kObject = 1, kString = 2, kInt = 3, kFloat = 4, kBool = 5 };

    // BSScript::TypeInfo::GetRawType  // src: modding community (Buffout 4 PDB)
    RawType BSScript_TypeInfo_GetRawType() const;

    uint64_t data;
};

// A script value: its type and the value.  src: modding community (Buffout 4 PDB)
class Variable {
public:
    TypeInfo varType;
    union {
        int i;
        uint32_t u;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

// src: RTTI (class key)
class IVirtualMachine;

// Moves values between C++ and scripts.  src: modding community (Buffout 4 PDB)
template <class T>
struct TypeTraits {
    static T ExtractFromVariable(Variable& var, IVirtualMachine& vm);
};

// The script value as a bool; false when it is not one.  src: modding community (Buffout 4 PDB)
template <>
bool TypeTraits<bool>::ExtractFromVariable(Variable& var, IVirtualMachine& vm)
{
    bool result = false;
    if (var.varType.BSScript_TypeInfo_GetRawType() == TypeInfo::kBool) {
        result = var.value.p != 0;
    }
    return result;
}

}
}   // namespace ns_BSScript_TypeTraits_bool_ExtractFromVariable

// @f4 0x1404ddf60
namespace ns_AIProcess_GetEquippedItems_uchar {
uint64_t AIProcess_ForEachEquippedItem_lambda_82386431(uint64_t, uint64_t, uint64_t);

uint32_t AIProcess_GetEquippedItems_uchar(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint64_t outputValue1;
    outputValue1 = arg3;
    AIProcess_ForEachEquippedItem_lambda_82386431(arg1, arg2, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg3 + 0x18);
    return value3;
}
}   // namespace ns_AIProcess_GetEquippedItems_uchar

// @f4 0x1404ddf90
namespace ns_ActorState_GetFlyState {
struct Record
{
    unsigned char unknown[8];
    unsigned value;
};

unsigned ActorState_GetFlyState(const Record* self)
{
    return (self->value >> 0xe) & 7;
}
}   // namespace ns_ActorState_GetFlyState

// @f4 0x1404ddfa0
namespace ns_ActorState_GetFlying {
// Same code as 0x140dc3af0 (matched). Original name unknown.

struct TargetStruct
{
    uint8_t unk00[8];
    uint32_t unk08;
};

extern "C" bool ActorState_GetFlying(TargetStruct* self)
{
    uint32_t val = self->unk08;
    uint32_t extracted = (val >> 14) & 7;

    if (extracted != 0 && extracted != 5)
    {
        return true;
    }

    return false;
}
}   // namespace ns_ActorState_GetFlying

// @f4 0x1404de1a0
namespace ns_BSScript_TypeInfo_GetRawType {
struct vc0 {
    virtual void s0();
    virtual int s1(__int64, int);
};

static __forceinline bool Cond_1(unsigned int v1003)
{
    return v1003 > (unsigned int)6u;
}

static __forceinline void Help_1(unsigned char& v1023, int& v1008, int& v1025, unsigned int& v1014)
{
    v1023 = (unsigned char)(-(unsigned char)(v1008));
    v1025 = (unsigned int)(v1014);
}

static __forceinline void Help_2(unsigned int& v1026, int v1008, unsigned int& v1027, unsigned int& v1028, int v1025)
{
    v1026 = (unsigned int)(((unsigned char)(v1008) != (unsigned char)0) ? (unsigned int)(-1) : (unsigned int)0);
    v1027 = (unsigned int)(v1026 & (int)10);
    v1028 = (int)(v1027 + v1025);
}

static __forceinline bool Cond_2(unsigned int v1007)
{
    return v1007 > (unsigned int)6u;
}

unsigned int BSScript_TypeInfo_GetRawType(__int64 a0)
{
    unsigned int v1003;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    int v1008;
    __int64 v1009;
    unsigned int v1007;
    unsigned int v1014;
    unsigned char v1023;
    unsigned int v1026;
    int v1025;
    unsigned int v1028;
    unsigned char t6;
    unsigned int v1029;
    unsigned int v1002 = (int)(*(int*)((char*)((__int64)(a0))));
    unsigned char t3;
    if (v1002 >= (unsigned int)18) {
        unsigned int v1027;
        v1003 = (unsigned int)(v1002 + (int)(-11));
        if (Cond_1(v1003)) {
            v1004 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
            t3 = (unsigned char)((unsigned char)(v1004) & (unsigned char)1);
            if (t3 == (unsigned char)0) {
                v1005 = (__int64)(v1004);
                goto LocalL;
            }
        }
        v1004 = (*(__int64*)((char*)((__int64)(a0))));
        v1006 = (__int64)(v1004);
        v1005 = (__int64)(v1006 & (__int64)(-2));
        LocalL:;
        v1007 = (unsigned int)(*(int*)((char*)((__int64)(a0))) + (int)(-11));
        if (Cond_2(v1007)) {
            t6 = (unsigned char)((unsigned char)(v1004) & (bool)1u);
            if (t6 == (unsigned char)0) {
                v1008 = (unsigned int)((unsigned int)0);
                goto LCopy;
            }
        }
        v1008 = (unsigned int)((int)1);
        LCopy:;
        v1009 = (__int64)(*(__int64*)((char*)(v1005)));
        v1014 = (int)((vc0*)(v1005))->s1((__int64)(v1004), (int)((unsigned int)(v1002)));
        {
            unsigned char& v1023_in1 = v1023;
            int& v1008_in1 = v1008;
            int& v1025_in1 = v1025;
            unsigned int& v1014_in1 = v1014;
            v1023_in1 = (unsigned char)(-(unsigned char)(v1008_in1));
            v1025_in1 = (unsigned int)(v1014_in1);
            Help_2(v1026, v1008, v1027, v1028, v1025);
        }
        return ((int)(v1028));
    } else {
        v1029 = (unsigned int)(v1002);
        return (int)((int)(v1029));
    }
}
}   // namespace ns_BSScript_TypeInfo_GetRawType

// @f4 0x1404de270
namespace ns_PlayerCharacter_GetTotalPlayingTime {
extern "C" __declspec(dllimport) unsigned long long __stdcall GetTickCount64();

struct Cls {
    uint8_t unk00[0xc08];
    uint64_t f0c08;
    uint64_t f0c10;
    uint8_t unk0c18[0x1ea];
    uint8_t f0e02;
};

extern "C" uint64_t PlayerCharacter_GetTotalPlayingTime(Cls* self)
{
    if ((self->f0e02 & 0x20) == 0) {
        uint64_t now = GetTickCount64();
        self->f0c10 += now - self->f0c08;
    }
    if ((self->f0e02 & 0x20) == 0) {
        self->f0c08 = GetTickCount64();
    }
    return self->f0c10;
}
}   // namespace ns_PlayerCharacter_GetTotalPlayingTime

// @f4 0x1404de2c0
namespace ns_PlayerCamera_GetVATSReturnsTo1stPerson {
unsigned char PlayerCamera_QCameraEquals(void*, int);
void* PlayerCamera_QCameraState(void*, int);

unsigned char PlayerCamera_GetVATSReturnsTo1stPerson(void* self)
{
    uint32_t ret_p2;
    if (PlayerCamera_QCameraEquals(self, 2) != 0)
    {
        void* state = PlayerCamera_QCameraState(self, 0);
        uint32_t count = *(uint32_t*)((uint8_t*)self + 0xd8);
        int32_t found = -1;
        uint32_t index = 0;
        if (count != 0)
        {
            uint64_t offset = 0;
            do
            {
                if (((found) != -0x1))
                    break;
                uint64_t* base;
                if ((*(uint32_t*)((uint8_t*)self + 0x68) & 0x80000000u) != 0)
                    base = (uint64_t*)((uint8_t*)self + 0x70);
                else
                    base = *(uint64_t**)((uint8_t*)self + 0x70);
                if (*(base + offset) == (uint64_t)state)
                    found = (int32_t)index;
                ++offset;
                ++index;

            } while (index < count);
        }
        if (found != -1)
            { ret_p2 = 1; goto exit_p2;
    }

}
    ret_p2 = 0;
    exit_p2:
    return ret_p2;
}
}   // namespace ns_PlayerCamera_GetVATSReturnsTo1stPerson

// @f4 0x1404de4b0
namespace ns_TESObjectREFR_IsInWater {
extern "C" {
    float TESObjectREFR_GetRelevantWaterHeight(void* self);
}

struct TargetObject {
    uint8_t unk00[0xd8];
    float threshold;
};

bool TESObjectREFR_IsInWater(void* self) {
    float val = TESObjectREFR_GetRelevantWaterHeight(self);
    return val > ((TargetObject*)self)->threshold;
}
}   // namespace ns_TESObjectREFR_IsInWater

// @f4 0x1404de5d0
namespace ns_ActorState_IsRecoiling {
// src: REASONED tests whether any selected bits of the field are set.
bool ByteAtCHasMaskBitsWithC0(const uint8_t* fields) {
    return (fields[12] & 0xc0) != 0;
}
}   // namespace ns_ActorState_IsRecoiling

// @f4 0x1404de5e0
namespace ns_Actor_IsSeatedOnMount {
// The object owning the block pointer at +0x100.  src: reasoned name
struct Owner {
    char pad00[0x100];
    void* block;        // +0x100
    char pad108[0x2c];
    uint32_t flags;     // +0x134
};

void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);
bool BaseExtraList_HasExtra(void* table, uint8_t type);

// Holds a lock that is acquired on construction.  src: reasoned name
struct LockGuard {
    void* lock;

    explicit LockGuard(void* lock) : lock(lock)
    {
        BSReadWriteLock_LockForRead(lock);
    }

    void Release()
    {
        if (lock != NULL)
            BSReadWriteLock_UnlockRead(lock);
    }
};

// Checks the flag and runs the guarded lookup.  src: reasoned name
bool Actor_IsSeatedOnMount(Owner* self)
{
    if ((self->flags & 0xc0000) == 0x80000) {
        char* block = (char*)self->block;
        LockGuard guard(block + 0x20);

        bool found = BaseExtraList_HasExtra(block + 8, 0xa9);
        guard.Release();

        if (found)
            return true;
    }

    return false;
}
}   // namespace ns_Actor_IsSeatedOnMount

// @f4 0x1404de6f0
namespace ns_ActorState_IsStaggered {
struct Object
{
    uint32_t ActorState_IsStaggered() const;

    uint8_t unk00[0xC];
    uint32_t unkBits : 9; // 0x0C
    uint32_t flag : 1;    // bit 9
};

// Returns flag bit 9.
uint32_t Object::ActorState_IsStaggered() const
{
    return flag;
}
}   // namespace ns_ActorState_IsStaggered

// @f4 0x1404de700
namespace ns_TESObjectWEAP_IsTwoHandedWeapon_TESConditionFunctions {
// The object whose signed state byte sits at +0x2cf.  src: reasoned name
struct StateOwner {
    char unknown000[0x2cf];
    signed char state;

    bool TESObjectWEAP_IsTwoHandedWeapon_TESConditionFunctions();
};

// True while the state is 5, 6 or 7.
bool StateOwner::TESObjectWEAP_IsTwoHandedWeapon_TESConditionFunctions()
{
    int s = state;
    bool result = false;
    switch (s) {
    case 5: case 6: case 7:
        result = true;
        break;
    }
    return result;
}
}   // namespace ns_TESObjectWEAP_IsTwoHandedWeapon_TESConditionFunctions

// @f4 0x1404de720
namespace ns_TESObjectWEAP_IsTwoHandedWeapon_WEAPON_TYPE {
// Reasoned: whether a value is in 5..7.
bool TESObjectWEAP_IsTwoHandedWeapon_WEAPON_TYPE(int32_t value)
{
    bool result = false;
    if (value >= 5 && value <= 7)
        result = true;
    return result;
}
}   // namespace ns_TESObjectWEAP_IsTwoHandedWeapon_WEAPON_TYPE

// @f4 0x1404de740
namespace ns_BSScript_TypeInfo_MakeNone {
// 8-byte zero-initializer: two stores of the same zero to the same offset,
// one 64-bit wide and one 32-bit wide.
void BSScript_TypeInfo_MakeNone(uint64_t* p)
{
    *p = 0;
    *(uint32_t*)p = 0;
}
}   // namespace ns_BSScript_TypeInfo_MakeNone

// @f4 0x1404de780
namespace ns_ActionInput_QActionData {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint8_t unk24;
};

void* ActionInput_QActionData(UnkObject* self) {
    return &self->unk24;
}
}   // namespace ns_ActionInput_QActionData

// @f4 0x1404de790
namespace ns_BGSRelationship_QAssociationType {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void* BGSRelationship_QAssociationType(UnkObject* self) {
    return self->unk30;
}
}   // namespace ns_BGSRelationship_QAssociationType

// @f4 0x1404de7a0
namespace ns_BGSAttackData_QAttackType {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
};

void* BGSAttackData_QAttackType(UnkObject* self) {
    return self->unk38;
}
}   // namespace ns_BGSAttackData_QAttackType

// @f4 0x1404de7b0
namespace ns_FixedStrings_QBip01Spine {
// src: reasoned name

extern unsigned char FixedStrings_strBip01Spine[];

void* FixedStrings_QBip01Spine()
{
    return FixedStrings_strBip01Spine;
}
}   // namespace ns_FixedStrings_QBip01Spine

// @f4 0x1404de7c0
namespace ns_BSTSmallArrayHeapAllocator_104_QBuffer {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    uint32_t f00;           // +0x00 flag word (0x80000000 = embedded form)
    uint32_t unk04;         // +0x04 (Q4 debt)
    void* f08;              // +0x08 embedded base or pointer

    void* BSTSmallArrayHeapAllocator_104_QBuffer();
};

void* Cls::BSTSmallArrayHeapAllocator_104_QBuffer()
{
    if (f00 & 0x80000000u) {
        return &f08;
    }
    return f08;
}
}   // namespace ns_BSTSmallArrayHeapAllocator_104_QBuffer

// @f4 0x1404de7e0
namespace ns_Actor_QCheckAddEffectDualCast {
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned __int64 unkc0;
    unsigned __int64 unkc8;
    unsigned __int64 unkd0;
    unsigned __int64 unkd8;
    unsigned __int64 unke0;
    unsigned __int64 unke8;
    unsigned __int64 unkf0;
    unsigned __int64 unkf8;
    unsigned __int64 unk100;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 unk118;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned __int64 unk130;
    unsigned __int64 unk138;
    unsigned __int64 unk140;
    unsigned __int64 unk148;
    unsigned __int64 unk150;
    unsigned __int64 unk158;
    unsigned __int64 unk160;
    unsigned __int64 unk168;
    unsigned __int64 unk170;
    unsigned __int64 unk178;
    unsigned __int64 unk180;
    unsigned __int64 unk188;
    unsigned __int64 unk190;
    unsigned __int64 unk198;
    unsigned __int64 unk1a0;
    unsigned __int64 unk1a8;
    unsigned __int64 unk1b0;
    unsigned __int64 unk1b8;
    unsigned __int64 unk1c0;
    unsigned __int64 unk1c8;
    unsigned __int64 unk1d0;
    unsigned __int64 unk1d8;
    unsigned __int64 unk1e0;
    unsigned __int64 unk1e8;
    unsigned __int64 unk1f0;
    unsigned __int64 unk1f8;
    unsigned __int64 unk200;
    unsigned __int64 unk208;
    unsigned __int64 unk210;
    unsigned __int64 unk218;
    unsigned __int64 unk220;
    unsigned __int64 unk228;
    unsigned __int64 unk230;
    unsigned __int64 unk238;
    unsigned __int64 unk240;
    unsigned __int64 unk248;
    unsigned __int64 unk250;
    unsigned __int64 unk258;
    unsigned __int64 unk260;
    unsigned __int64 unk268;
    unsigned __int64 unk270;
    unsigned __int64 unk278;
    unsigned __int64 unk280;
    unsigned __int64 unk288;
    unsigned __int64 unk290;
    unsigned __int64 unk298;
    unsigned __int64 unk2a0;
    unsigned __int64 unk2a8;
    unsigned __int64 unk2b0;
    unsigned __int64 unk2b8;
    unsigned __int64 unk2c0;
    unsigned __int64 unk2c8;
    unsigned __int64 unk2d0;
    unsigned __int64 unk2d8;
    unsigned __int64 unk2e0;
    unsigned __int64 unk2e8;
    unsigned __int64 unk2f0;
    unsigned __int64 unk2f8;
    unsigned __int64 unk300;
    unsigned __int64 unk308;
    unsigned __int64 unk310;
    unsigned __int64 unk318;
    unsigned __int64 unk320;
    unsigned __int64 unk328;
    unsigned __int64 unk330;
    unsigned __int64 unk338;
    unsigned __int64 unk340;
    unsigned __int64 unk348;
    unsigned __int64 unk350;
    unsigned __int64 unk358;
    unsigned __int64 unk360;
    unsigned __int64 unk368;
    unsigned __int64 unk370;
    unsigned __int64 unk378;
    unsigned __int64 unk380;
    unsigned __int64 unk388;
    unsigned __int64 unk390;
    unsigned __int64 unk398;
    unsigned __int64 unk3a0;
    unsigned __int64 unk3a8;
    unsigned __int64 unk3b0;
    unsigned __int64 unk3b8;
    unsigned __int64 unk3c0;
    unsigned __int64 unk3c8;
    unsigned __int64 unk3d0;
    unsigned __int64 unk3d8;
    unsigned __int64 unk3e0;
    unsigned __int64 unk3e8;
    unsigned __int64 unk3f0;
    unsigned __int64 unk3f8;
    unsigned __int64 unk400;
    unsigned __int64 unk408;
    unsigned __int64 unk410;
    unsigned __int64 unk418;
    unsigned __int64 unk420;
    unsigned __int64 unk428;
    unsigned __int64 unk430;
    unsigned int unk438;
    unsigned int flags;
};
unsigned char Actor_QCheckAddEffectDualCast(const Record* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 30);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_Actor_QCheckAddEffectDualCast

// @f4 0x1404de7f0
namespace ns_PlayerCharacter_QCommandWaitMarker {
// PlayerCharacter_QCommandWaitMarker: returns the 32-bit handle at +0x6C4 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle {
    Handle(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t unk4A0;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t unk4B8;  // 4B8
    uint64_t unk4C0;  // 4C0
    uint64_t unk4C8;  // 4C8
    uint64_t unk4D0;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t unk4E0;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t unk4F0;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t unk508;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t unk528;  // 528
    uint64_t unk530;  // 530
    uint64_t unk538;  // 538
    uint64_t unk540;  // 540
    uint64_t unk548;  // 548
    uint64_t unk550;  // 550
    uint64_t unk558;  // 558
    uint64_t unk560;  // 560
    uint64_t unk568;  // 568
    uint64_t unk570;  // 570
    uint64_t unk578;  // 578
    uint64_t unk580;  // 580
    uint64_t unk588;  // 588
    uint64_t unk590;  // 590
    uint64_t unk598;  // 598
    uint64_t unk5A0;  // 5A0
    uint64_t unk5A8;  // 5A8
    uint64_t unk5B0;  // 5B0
    uint64_t unk5B8;  // 5B8
    uint64_t unk5C0;  // 5C0
    uint64_t unk5C8;  // 5C8
    uint64_t unk5D0;  // 5D0
    uint64_t unk5D8;  // 5D8
    uint64_t unk5E0;  // 5E0
    uint64_t unk5E8;  // 5E8
    uint64_t unk5F0;  // 5F0
    uint64_t unk5F8;  // 5F8
    uint64_t unk600;  // 600
    uint64_t unk608;  // 608
    uint64_t unk610;  // 610
    uint64_t unk618;  // 618
    uint64_t unk620;  // 620
    uint64_t unk628;  // 628
    uint64_t unk630;  // 630
    uint64_t unk638;  // 638
    uint64_t unk640;  // 640
    uint64_t unk648;  // 648
    uint64_t unk650;  // 650
    uint64_t unk658;  // 658
    uint64_t unk660;  // 660
    uint64_t unk668;  // 668
    uint64_t unk670;  // 670
    uint64_t unk678;  // 678
    uint64_t unk680;  // 680
    uint64_t unk688;  // 688
    uint64_t unk690;  // 690
    uint64_t unk698;  // 698
    uint64_t unk6A0;  // 6A0
    uint64_t unk6A8;  // 6A8
    uint64_t unk6B0;  // 6B0
    uint64_t unk6B8;  // 6B8
    uint32_t unk6C0;  // 6C0
    uint32_t handle;  // 6C4

    Handle PlayerCharacter_QCommandWaitMarker();
};

Handle Object::PlayerCharacter_QCommandWaitMarker()
{
    return Handle(handle);
}
}   // namespace ns_PlayerCharacter_QCommandWaitMarker

// @f4 0x1404de800
namespace ns_BSScript_TypeInfo_QComplexTypePtr {
// BSScript::TypeInfo::QComplexTypePtr  // src: PDB 1.10.155

namespace BSScript
{
	class IComplexType;

	// Array type codes; ARRAY_TYPE_MAX is the first code that stores a complex type pointer.  // src: PDB 1.10.155
	enum
	{
		ARRAY_TYPE_FIRST = 11,
		ARRAY_TYPE_LAST = 17,
		ARRAY_TYPE_MAX = 18,
	};

	// A type code below ARRAY_TYPE_MAX names a plain value type, which has no complex type behind it.
	class TypeInfo
	{
	public:
		union TypeData
		{
			uint32_t eRawType;
			uintptr_t pComplexTypeInfo;
		};

		IComplexType* QComplexTypePtr();  // src: PDB 1.10.155

		TypeData uData;
	};

	IComplexType* TypeInfo::QComplexTypePtr()
	{
		if (uData.eRawType >= ARRAY_TYPE_MAX)
		{
			// An array code, or a pointer whose low bit marks it as a value type to be cleared.
			if (uData.eRawType - ARRAY_TYPE_FIRST <= ARRAY_TYPE_LAST - ARRAY_TYPE_FIRST ||
			    (uData.pComplexTypeInfo & 1) != 0)
				return (IComplexType*)(uData.pComplexTypeInfo & ~(uintptr_t)1);

			return (IComplexType*)uData.pComplexTypeInfo;
		}
		return nullptr;
	}
}
}   // namespace ns_BSScript_TypeInfo_QComplexTypePtr

// @f4 0x1404de830
namespace ns_GetItemCountFunctor_QCount {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[32];
    int value;
};

// Reads the value through argument 1.
int GetItemCountFunctor_QCount(Owner* p) { return p->value; }
}   // namespace ns_GetItemCountFunctor_QCount

// @f4 0x1404de840
namespace ns_TESIdleManager_QCurrentActionData {
// The per-thread pointer at .tls offset 0x8a0.  src: reasoned name
extern "C" __declspec(thread) void* TESIdleManager_pCurrentActionData;

// Returns the thread's current value.
// src: reasoned name
void* TESIdleManager_QCurrentActionData()
{
    return TESIdleManager_pCurrentActionData;
}
}   // namespace ns_TESIdleManager_QCurrentActionData

// @f4 0x1404de860
namespace ns_PlayerCharacter_QCurrentAlchemyEffect {
struct Obj {
    char m_pad_0x0[0xd18];
    void* m_value;
};

void* PlayerCharacter_QCurrentAlchemyEffect(Obj* self) { return self->m_value; }
}   // namespace ns_PlayerCharacter_QCurrentAlchemyEffect

// @f4 0x1404de870
namespace ns_PlayerCharacter_QCurrentAlchemyIsPoison {
struct Flags
{
	char pad00[0xdff];
	unsigned char ucLow : 3;
	unsigned char ucField : 1;
};

bool PlayerCharacter_QCurrentAlchemyIsPoison(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace ns_PlayerCharacter_QCurrentAlchemyIsPoison

// @f4 0x1404de880
namespace ns_HitData_QDamageLimb {
struct Obj {
    char m_pad[0xd0];
    int m_value;
};

int HitData_QDamageLimb(Obj* self) { return self->m_value; }
}   // namespace ns_HitData_QDamageLimb

// @f4 0x1404de890
namespace ns_ActorState_QGunSighted {
// Reasoned: whether the 4-bit mode in bits 14-17 of the flags at 0x0c is 6 or 8.
struct ActorState_QGunSighted_Object
{
    bool ActorState_QGunSighted() const;

    uint8_t  unk00[0xc];
    uint32_t unkLow : 14; // 0x0c
    uint32_t mode : 4;    // bits 14-17
    uint32_t unkHigh : 14;
};

bool ActorState_QGunSighted_Object::ActorState_QGunSighted() const
{
    return mode == 6 || mode == 8;
}
}   // namespace ns_ActorState_QGunSighted

// @f4 0x1404de8b0
namespace ns_ActorState_QGunState {
// An object with packed flags at +0xc.  src: reasoned name
struct Flags {
    char unknown000[0xc];
    uint32_t bits;

    uint32_t ActorState_QGunState() const;
};

// The 4-bit field at bit 14.
uint32_t Flags::ActorState_QGunState() const
{
    return (bits >> 14) & 15;
}
}   // namespace ns_ActorState_QGunState

// @f4 0x1404de8c0
namespace ns_TESObjectWEAP_QHoldInputToPower {
struct TESObjectWEAP_QHoldInputToPower_Other
{
    bool IsSet() const { return flag ? true : false; }
    uint8_t  unk00[0x110];
    uint32_t unkLow : 11;
    uint32_t flag   : 1;
    uint32_t unkHigh : 20;
};

// Reasoned: the flag of the given object (bit 11 at 0x110), or this object's own (bit 11 at 0x2a8).
struct TESObjectWEAP_QHoldInputToPower_Object
{
    bool TESObjectWEAP_QHoldInputToPower(const TESObjectWEAP_QHoldInputToPower_Other* other) const;
    bool IsSet() const { return flag ? true : false; }

    uint8_t  unk00[0x2a8];
    uint32_t unkLow : 11;
    uint32_t flag   : 1;
    uint32_t unkHigh : 20;
};

bool TESObjectWEAP_QHoldInputToPower_Object::TESObjectWEAP_QHoldInputToPower(const TESObjectWEAP_QHoldInputToPower_Other* other) const
{
    if (other)
        return other->IsSet();
    return IsSet();
}
}   // namespace ns_TESObjectWEAP_QHoldInputToPower

// @f4 0x1404de8e0
namespace ns_TESCameraState_QID {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[32];
    int value;
};

// Reads the value through argument 1.
int TESCameraState_QID(Owner* p) { return p->value; }
}   // namespace ns_TESCameraState_QID

// @f4 0x1404de8f0
namespace ns_BSTSingletonSDM_CombatManager_BSTSingletonSDMOpStaticBuffer_QInstance {
extern void* BSTSingletonSDMBase_pinstanceS_CombatManager;

void* BSTSingletonSDM_CombatManager_BSTSingletonSDMOpStaticBuffer_QInstance()
{
    return BSTSingletonSDMBase_pinstanceS_CombatManager;
}
}   // namespace ns_BSTSingletonSDM_CombatManager_BSTSingletonSDMOpStaticBuffer_QInstance

// @f4 0x1404de900
namespace ns_BSTSingletonSDM_PipboyManager_BSTSingletonSDMOpStaticBuffer_QInstance {
extern void* BSTSingletonSDMBase_pinstanceS_PipboyManager;

void* BSTSingletonSDM_PipboyManager_BSTSingletonSDMOpStaticBuffer_QInstance()
{
    return BSTSingletonSDMBase_pinstanceS_PipboyManager;
}
}   // namespace ns_BSTSingletonSDM_PipboyManager_BSTSingletonSDMOpStaticBuffer_QInstance

// @f4 0x1404de910
namespace ns_BSTSingletonSDMBase_QInstance_CombatManager {
extern void* BSTSingletonSDMBase_pinstanceS_CombatManager;

void* BSTSingletonSDMBase_QInstance_CombatManager()
{
    return BSTSingletonSDMBase_pinstanceS_CombatManager;
}
}   // namespace ns_BSTSingletonSDMBase_QInstance_CombatManager

// @f4 0x1404de920
namespace ns_BSTSingletonSDMBase_QInstance_PipboyManager {
extern void* BSTSingletonSDMBase_pinstanceS_PipboyManager;

void* BSTSingletonSDMBase_QInstance_PipboyManager()
{
    return BSTSingletonSDMBase_pinstanceS_PipboyManager;
}
}   // namespace ns_BSTSingletonSDMBase_QInstance_PipboyManager

// @f4 0x1404de930
namespace ns_BSTSingletonSDMBase_QInstancePtr_CombatManager {
// src: reasoned name

extern unsigned char BSTSingletonSDMBase_pinstanceS_CombatManager[];

void* BSTSingletonSDMBase_QInstancePtr_CombatManager()
{
    return BSTSingletonSDMBase_pinstanceS_CombatManager;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_CombatManager

// @f4 0x1404de940
namespace ns_BSTSingletonSDMBase_QInstancePtr_PipboyManager {
// src: reasoned name

extern unsigned char BSTSingletonSDMBase_pinstanceS_PipboyManager[];

void* BSTSingletonSDMBase_QInstancePtr_PipboyManager()
{
    return BSTSingletonSDMBase_pinstanceS_PipboyManager;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_PipboyManager

// @f4 0x1404de950
namespace ns_BSScript_TypeInfo_QIsArrayType {
// Reasoned: whether a kind is 11-17, or an odd kind from 18 on.
struct BSScript_TypeInfo_QIsArrayType_Object
{
    bool BSScript_TypeInfo_QIsArrayType() const;
    uint32_t kind; // 0x00
};

bool BSScript_TypeInfo_QIsArrayType_Object::BSScript_TypeInfo_QIsArrayType() const
{
    uint32_t k = kind;
    if (k - 11 <= 6 || (k >= 18 && (k & 1)))
        return true;
    return false;
}
}   // namespace ns_BSScript_TypeInfo_QIsArrayType

// @f4 0x1404de970
namespace ns_BSScript_TypeInfo_QIsTypePtr {
bool BSScript_TypeInfo_QIsTypePtr(const unsigned int* value)
{
    return *value >= 0x12u;
}
}   // namespace ns_BSScript_TypeInfo_QIsTypePtr

// @f4 0x1404de980
namespace ns_BGSMod_Template_Item_QKeywordCount {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
    uint8_t unk34;
};

unsigned int BGSMod_Template_Item_QKeywordCount(UnkObject* self) {
    return self->unk34;
}
}   // namespace ns_BGSMod_Template_Item_QKeywordCount

// @f4 0x1404de990
namespace ns_BGSLocation_QLoaded {
// Reasoned: whether the count at 0x108 is positive.
struct BGSLocation_QLoaded_Object
{
    bool BGSLocation_QLoaded() const;

    uint8_t          unk000[0x108];
    volatile int32_t count; // 0x108, updated by other threads
};

bool BGSLocation_QLoaded_Object::BGSLocation_QLoaded() const
{
    return count > 0;
}
}   // namespace ns_BGSLocation_QLoaded

// @f4 0x1404de9a0
namespace ns_BSScript_ObjectTypeInfo_QName {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* BSScript_ObjectTypeInfo_QName(UnkObject* self) {
    return &self->unk10;
}
}   // namespace ns_BSScript_ObjectTypeInfo_QName

// @f4 0x1404de9b0
namespace ns_Actor_QNoBleedoutRecovery {
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned __int64 unkc0;
    unsigned __int64 unkc8;
    unsigned __int64 unkd0;
    unsigned __int64 unkd8;
    unsigned __int64 unke0;
    unsigned __int64 unke8;
    unsigned __int64 unkf0;
    unsigned __int64 unkf8;
    unsigned __int64 unk100;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 unk118;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned __int64 unk130;
    unsigned __int64 unk138;
    unsigned __int64 unk140;
    unsigned __int64 unk148;
    unsigned __int64 unk150;
    unsigned __int64 unk158;
    unsigned __int64 unk160;
    unsigned __int64 unk168;
    unsigned __int64 unk170;
    unsigned __int64 unk178;
    unsigned __int64 unk180;
    unsigned __int64 unk188;
    unsigned __int64 unk190;
    unsigned __int64 unk198;
    unsigned __int64 unk1a0;
    unsigned __int64 unk1a8;
    unsigned __int64 unk1b0;
    unsigned __int64 unk1b8;
    unsigned __int64 unk1c0;
    unsigned __int64 unk1c8;
    unsigned __int64 unk1d0;
    unsigned __int64 unk1d8;
    unsigned __int64 unk1e0;
    unsigned __int64 unk1e8;
    unsigned __int64 unk1f0;
    unsigned __int64 unk1f8;
    unsigned __int64 unk200;
    unsigned __int64 unk208;
    unsigned __int64 unk210;
    unsigned __int64 unk218;
    unsigned __int64 unk220;
    unsigned __int64 unk228;
    unsigned __int64 unk230;
    unsigned __int64 unk238;
    unsigned __int64 unk240;
    unsigned __int64 unk248;
    unsigned __int64 unk250;
    unsigned __int64 unk258;
    unsigned __int64 unk260;
    unsigned __int64 unk268;
    unsigned __int64 unk270;
    unsigned __int64 unk278;
    unsigned __int64 unk280;
    unsigned __int64 unk288;
    unsigned __int64 unk290;
    unsigned __int64 unk298;
    unsigned __int64 unk2a0;
    unsigned __int64 unk2a8;
    unsigned __int64 unk2b0;
    unsigned __int64 unk2b8;
    unsigned __int64 unk2c0;
    unsigned __int64 unk2c8;
    unsigned __int64 unk2d0;
    unsigned __int64 unk2d8;
    unsigned __int64 unk2e0;
    unsigned __int64 unk2e8;
    unsigned __int64 unk2f0;
    unsigned __int64 unk2f8;
    unsigned __int64 unk300;
    unsigned __int64 unk308;
    unsigned __int64 unk310;
    unsigned __int64 unk318;
    unsigned __int64 unk320;
    unsigned __int64 unk328;
    unsigned __int64 unk330;
    unsigned __int64 unk338;
    unsigned __int64 unk340;
    unsigned __int64 unk348;
    unsigned __int64 unk350;
    unsigned __int64 unk358;
    unsigned __int64 unk360;
    unsigned __int64 unk368;
    unsigned __int64 unk370;
    unsigned __int64 unk378;
    unsigned __int64 unk380;
    unsigned __int64 unk388;
    unsigned __int64 unk390;
    unsigned __int64 unk398;
    unsigned __int64 unk3a0;
    unsigned __int64 unk3a8;
    unsigned __int64 unk3b0;
    unsigned __int64 unk3b8;
    unsigned __int64 unk3c0;
    unsigned __int64 unk3c8;
    unsigned __int64 unk3d0;
    unsigned __int64 unk3d8;
    unsigned __int64 unk3e0;
    unsigned __int64 unk3e8;
    unsigned __int64 unk3f0;
    unsigned __int64 unk3f8;
    unsigned __int64 unk400;
    unsigned __int64 unk408;
    unsigned __int64 unk410;
    unsigned __int64 unk418;
    unsigned __int64 unk420;
    unsigned __int64 unk428;
    unsigned __int64 unk430;
    unsigned int unk438;
    unsigned int flags;
};
unsigned char Actor_QNoBleedoutRecovery(const Record* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 5);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_Actor_QNoBleedoutRecovery

// @f4 0x1404de9c0
namespace ns_BSScript_Object_QObjectType {
class NiRefObject {
public:
  virtual ~NiRefObject();
  long refCount;
};
struct CapturedNiPointer {
  uint64_t unknown00;
  NiRefObject *value;
};
// src: reasoned assignment of a captured intrusive reference.
void AssignCapturedNiPointer(const CapturedNiPointer *capture,
                             NiRefObject **destination) {
  NiRefObject *value = capture->value;
  NiRefObject *previous = *destination;
  if (value != previous) {
    if (value)
      _InterlockedIncrement(&value->refCount);
    *destination = value;
    if (previous && !_InterlockedDecrement(&previous->refCount))
      delete previous;
  }
}
}   // namespace ns_BSScript_Object_QObjectType

// @f4 0x1404de9f0
namespace ns_bhkCharacterController_QOutVelocity {
void* bhkCharacterController_QOutVelocity(void* a)
{
    return (uint8_t*)a + 0x160;
}
}   // namespace ns_bhkCharacterController_QOutVelocity

// @f4 0x1404dea00
namespace ns_BSScript_ObjectTypeInfo_QParent {
struct RefObject {
    virtual void* Destroy(unsigned int flags);

    volatile long refCount;
    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0)
            Destroy(1);
    }
};

struct Source {
    char pad[0x18];
    RefObject* target;
};

void BSScript_ObjectTypeInfo_QParent(Source* self, RefObject** slot) {
    RefObject* incoming = self->target;
    RefObject* old = *slot;
    if (incoming != old) {
        if (incoming)
            incoming->IncRef();
        *slot = incoming;
        if (old)
            old->DecRef();
    }
}

float GetValue(Source* self) {
    return *(float*)((char*)self + 0xc0);
}
}   // namespace ns_BSScript_ObjectTypeInfo_QParent

// @f4 0x1404dea30
namespace ns_VATS_QPlaybackTimer {
struct Obj {
    char m_pad_0x0[0xc0];
    float m_value;
};

float VATS_QPlaybackTimer(Obj* self) { return self->m_value; }
}   // namespace ns_VATS_QPlaybackTimer

// @f4 0x1404dea40
namespace ns_Actor_QProtected {
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned __int64 unkc0;
    unsigned __int64 unkc8;
    unsigned __int64 unkd0;
    unsigned __int64 unkd8;
    unsigned __int64 unke0;
    unsigned __int64 unke8;
    unsigned __int64 unkf0;
    unsigned __int64 unkf8;
    unsigned __int64 unk100;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 unk118;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned __int64 unk130;
    unsigned __int64 unk138;
    unsigned __int64 unk140;
    unsigned __int64 unk148;
    unsigned __int64 unk150;
    unsigned __int64 unk158;
    unsigned __int64 unk160;
    unsigned __int64 unk168;
    unsigned __int64 unk170;
    unsigned __int64 unk178;
    unsigned __int64 unk180;
    unsigned __int64 unk188;
    unsigned __int64 unk190;
    unsigned __int64 unk198;
    unsigned __int64 unk1a0;
    unsigned __int64 unk1a8;
    unsigned __int64 unk1b0;
    unsigned __int64 unk1b8;
    unsigned __int64 unk1c0;
    unsigned __int64 unk1c8;
    unsigned __int64 unk1d0;
    unsigned __int64 unk1d8;
    unsigned __int64 unk1e0;
    unsigned __int64 unk1e8;
    unsigned __int64 unk1f0;
    unsigned __int64 unk1f8;
    unsigned __int64 unk200;
    unsigned __int64 unk208;
    unsigned __int64 unk210;
    unsigned __int64 unk218;
    unsigned __int64 unk220;
    unsigned __int64 unk228;
    unsigned __int64 unk230;
    unsigned __int64 unk238;
    unsigned __int64 unk240;
    unsigned __int64 unk248;
    unsigned __int64 unk250;
    unsigned __int64 unk258;
    unsigned __int64 unk260;
    unsigned __int64 unk268;
    unsigned __int64 unk270;
    unsigned __int64 unk278;
    unsigned __int64 unk280;
    unsigned __int64 unk288;
    unsigned __int64 unk290;
    unsigned __int64 unk298;
    unsigned __int64 unk2a0;
    unsigned __int64 unk2a8;
    unsigned __int64 unk2b0;
    unsigned __int64 unk2b8;
    unsigned __int64 unk2c0;
    unsigned __int64 unk2c8;
    unsigned __int64 unk2d0;
    unsigned __int64 unk2d8;
    unsigned __int64 unk2e0;
    unsigned __int64 unk2e8;
    unsigned __int64 unk2f0;
    unsigned __int64 unk2f8;
    unsigned __int64 unk300;
    unsigned __int64 unk308;
    unsigned __int64 unk310;
    unsigned __int64 unk318;
    unsigned __int64 unk320;
    unsigned __int64 unk328;
    unsigned __int64 unk330;
    unsigned __int64 unk338;
    unsigned __int64 unk340;
    unsigned __int64 unk348;
    unsigned __int64 unk350;
    unsigned __int64 unk358;
    unsigned __int64 unk360;
    unsigned __int64 unk368;
    unsigned __int64 unk370;
    unsigned __int64 unk378;
    unsigned __int64 unk380;
    unsigned __int64 unk388;
    unsigned __int64 unk390;
    unsigned __int64 unk398;
    unsigned __int64 unk3a0;
    unsigned __int64 unk3a8;
    unsigned __int64 unk3b0;
    unsigned __int64 unk3b8;
    unsigned __int64 unk3c0;
    unsigned __int64 unk3c8;
    unsigned __int64 unk3d0;
    unsigned __int64 unk3d8;
    unsigned __int64 unk3e0;
    unsigned __int64 unk3e8;
    unsigned __int64 unk3f0;
    unsigned __int64 unk3f8;
    unsigned __int64 unk400;
    unsigned __int64 unk408;
    unsigned __int64 unk410;
    unsigned __int64 unk418;
    unsigned __int64 unk420;
    unsigned __int64 unk428;
    unsigned __int64 unk430;
    unsigned int unk438;
    unsigned int flags;
};
unsigned char Actor_QProtected(const Record* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 19);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_Actor_QProtected

// @f4 0x1404dea50
namespace ns_PipboyManager_QRadioController {
struct Obj { char m_pad[1]; };
Obj* PipboyManager_QRadioController(Obj* self) { return (Obj*)((char*)self + 0x1ac); }
}   // namespace ns_PipboyManager_QRadioController

// @f4 0x1404dea60
namespace ns_PipboyRadioController_QRadioTargetFreq {
struct UnkObject {
    float unk00;
};

float PipboyRadioController_QRadioTargetFreq(UnkObject* self) {
    return self->unk00;
}
}   // namespace ns_PipboyRadioController_QRadioTargetFreq

// @f4 0x1404dea70
namespace ns_BGSVisitProceduresCheckGuardWarnTarget_QResult {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

unsigned int BGSVisitProceduresCheckGuardWarnTarget_QResult(UnkObject* self) {
    return self->unk10;
}
}   // namespace ns_BGSVisitProceduresCheckGuardWarnTarget_QResult

// @f4 0x1404dea80
namespace ns_MiscStatManager_FindStatByCRC_QResult {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* MiscStatManager_FindStatByCRC_QResult(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_MiscStatManager_FindStatByCRC_QResult

// @f4 0x1404dea90
namespace ns_Actor_QRunningScenePackage {
struct Object
{
    bool Actor_QRunningScenePackage() const;

    uint8_t unk00[0x43C];
    bool flag : 1; // 0x43C, bit 0
};

// Whether flag bit 0 is set.
bool Object::Actor_QRunningScenePackage() const
{
    return flag;
}
}   // namespace ns_Actor_QRunningScenePackage

// @f4 0x1404deaa0
namespace ns_DetectionLevels_QSoundDetectionLevel {
struct UnkObject {
    uint16_t unk00;
    int16_t unk02;
};

int DetectionLevels_QSoundDetectionLevel(UnkObject* self) {
    return self->unk02;
}
}   // namespace ns_DetectionLevels_QSoundDetectionLevel

// @f4 0x1404deab0
namespace ns_DetectionState_QSoundDetectionLevel {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint32_t unk48;
    uint16_t unk4C;
    int16_t unk4E;
};

int DetectionState_QSoundDetectionLevel(UnkObject* self) {
    return self->unk4E;
}
}   // namespace ns_DetectionState_QSoundDetectionLevel

// @f4 0x1404deac0
namespace ns_TESCustomPackageData_QTemplateParent {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void* TESCustomPackageData_QTemplateParent(UnkObject* self) {
    return self->unk30;
}
}   // namespace ns_TESCustomPackageData_QTemplateParent

// @f4 0x1404dead0
namespace ns_BSScript_Variable_QType {
// Returns the object itself.
void* BSScript_Variable_QType(void* self) { return self; }
}   // namespace ns_BSScript_Variable_QType

// @f4 0x1404deae0
namespace ns_Actor_QUnderWater {
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned __int64 unkc0;
    unsigned __int64 unkc8;
    unsigned __int64 unkd0;
    unsigned __int64 unkd8;
    unsigned __int64 unke0;
    unsigned __int64 unke8;
    unsigned __int64 unkf0;
    unsigned __int64 unkf8;
    unsigned __int64 unk100;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 unk118;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned __int64 unk130;
    unsigned __int64 unk138;
    unsigned __int64 unk140;
    unsigned __int64 unk148;
    unsigned __int64 unk150;
    unsigned __int64 unk158;
    unsigned __int64 unk160;
    unsigned __int64 unk168;
    unsigned __int64 unk170;
    unsigned __int64 unk178;
    unsigned __int64 unk180;
    unsigned __int64 unk188;
    unsigned __int64 unk190;
    unsigned __int64 unk198;
    unsigned __int64 unk1a0;
    unsigned __int64 unk1a8;
    unsigned __int64 unk1b0;
    unsigned __int64 unk1b8;
    unsigned __int64 unk1c0;
    unsigned __int64 unk1c8;
    unsigned __int64 unk1d0;
    unsigned __int64 unk1d8;
    unsigned __int64 unk1e0;
    unsigned __int64 unk1e8;
    unsigned __int64 unk1f0;
    unsigned __int64 unk1f8;
    unsigned __int64 unk200;
    unsigned __int64 unk208;
    unsigned __int64 unk210;
    unsigned __int64 unk218;
    unsigned __int64 unk220;
    unsigned __int64 unk228;
    unsigned __int64 unk230;
    unsigned __int64 unk238;
    unsigned __int64 unk240;
    unsigned __int64 unk248;
    unsigned __int64 unk250;
    unsigned __int64 unk258;
    unsigned __int64 unk260;
    unsigned __int64 unk268;
    unsigned __int64 unk270;
    unsigned __int64 unk278;
    unsigned __int64 unk280;
    unsigned __int64 unk288;
    unsigned __int64 unk290;
    unsigned __int64 unk298;
    unsigned __int64 unk2a0;
    unsigned __int64 unk2a8;
    unsigned __int64 unk2b0;
    unsigned __int64 unk2b8;
    unsigned __int64 unk2c0;
    unsigned __int64 unk2c8;
    unsigned __int64 unk2d0;
    unsigned __int64 unk2d8;
    unsigned __int64 unk2e0;
    unsigned __int64 unk2e8;
    unsigned __int64 unk2f0;
    unsigned __int64 unk2f8;
    unsigned __int64 unk300;
    unsigned __int64 unk308;
    unsigned __int64 unk310;
    unsigned __int64 unk318;
    unsigned __int64 unk320;
    unsigned __int64 unk328;
    unsigned __int64 unk330;
    unsigned __int64 unk338;
    unsigned __int64 unk340;
    unsigned __int64 unk348;
    unsigned __int64 unk350;
    unsigned __int64 unk358;
    unsigned __int64 unk360;
    unsigned __int64 unk368;
    unsigned __int64 unk370;
    unsigned __int64 unk378;
    unsigned __int64 unk380;
    unsigned __int64 unk388;
    unsigned __int64 unk390;
    unsigned __int64 unk398;
    unsigned __int64 unk3a0;
    unsigned __int64 unk3a8;
    unsigned __int64 unk3b0;
    unsigned __int64 unk3b8;
    unsigned __int64 unk3c0;
    unsigned __int64 unk3c8;
    unsigned __int64 unk3d0;
    unsigned __int64 unk3d8;
    unsigned __int64 unk3e0;
    unsigned __int64 unk3e8;
    unsigned __int64 unk3f0;
    unsigned __int64 unk3f8;
    unsigned __int64 unk400;
    unsigned __int64 unk408;
    unsigned __int64 unk410;
    unsigned __int64 unk418;
    unsigned __int64 unk420;
    unsigned __int64 unk428;
    unsigned __int64 unk430;
    unsigned int unk438;
    unsigned int flags;
};
unsigned char Actor_QUnderWater(const Record* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 31);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_Actor_QUnderWater

// @f4 0x1404deaf0
namespace ns_TESActorBaseData_QUnique {
struct Record
{
    unsigned __int64 unk00;
    unsigned int flags;
};
unsigned char TESActorBaseData_QUnique(const Record* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 5);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_TESActorBaseData_QUnique

// @f4 0x1404deb00
namespace ns_DetectionLevels_QVisualDetectionLevel {
// Stand-in for the owner class until include/ defines it.
struct Owner {
    int16_t value;
};

// Reads the object's signed 16-bit field.
int DetectionLevels_QVisualDetectionLevel(Owner* p)
{
    return p->value;
}
}   // namespace ns_DetectionLevels_QVisualDetectionLevel

// @f4 0x1404deb10
namespace ns_DetectionState_QVisualDetectionLevel {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint32_t unk48;
    int16_t unk4C;
};

int DetectionState_QVisualDetectionLevel(UnkObject* self) {
    return self->unk4C;
}
}   // namespace ns_DetectionState_QVisualDetectionLevel

// @f4 0x1404deb20
namespace ns_Actor_QVoiceTimer {
float Actor_QVoiceTimer(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0x38c);
}
}   // namespace ns_Actor_QVoiceTimer

// @f4 0x1404deb30
namespace ns_ActorValue_QWORKSHOP_PLAYER_OWNED {
// ActorValue_QWORKSHOP_PLAYER_OWNED: the pointer at +0x3A0 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    void*    value;  // 3A0
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QWORKSHOP_PLAYER_OWNED()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QWORKSHOP_PLAYER_OWNED

// @f4 0x1404deb70
namespace ns_BSTSmartPointerIntrusiveRefCount_BSScript_Object_Release {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_Object_dtor(void*);
uint32_t BSScript_Object_DecRef(void*);

void BSTSmartPointerIntrusiveRefCount_BSScript_Object_Release(void* object)
{
    if (object != 0) {
        if (BSScript_Object_DecRef(object) == 0) {
            BSScript_Object_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
        }
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_BSScript_Object_Release

// @f4 0x1404debf0
namespace ns_PlayerCharacter_ResetLastPlayingTimeUpdate {
void PlayerCharacter_ResetLastPlayingTimeUpdate(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0xe02);
    if ((value1 & 0x20) != 0) {
        return;
    }
    const uint64_t callResult1 = GetTickCount64();
    *reinterpret_cast<uint64_t*>(arg1 + 0xc08) = callResult1;
    return;
}
}   // namespace ns_PlayerCharacter_ResetLastPlayingTimeUpdate

// @f4 0x1404dec20
namespace ns_PlayerCharacter_UpdateTotalPlayingTime {
extern "C" __declspec(dllimport) unsigned long long __stdcall GetTickCount64(void);

struct PlayerCharacter_UpdateTotalPlayingTime_Struct {
    uint8_t unk0000[0xc08];
    uint64_t unk0c08;
    uint64_t unk0c10;
    uint8_t unk0c18[0x1ea];
    uint8_t unk0e02;
};

extern "C" void PlayerCharacter_UpdateTotalPlayingTime(PlayerCharacter_UpdateTotalPlayingTime_Struct* self)
{
    if ((self->unk0e02 & 0x20) == 0) {
        unsigned long long now = GetTickCount64();
        self->unk0c10 += now - self->unk0c08;
    }
    if ((self->unk0e02 & 0x20) == 0) {
        self->unk0c08 = GetTickCount64();
    }
}
}   // namespace ns_PlayerCharacter_UpdateTotalPlayingTime

// @f4 0x1404dec70
namespace ns_std_Func_impl_Copy_lambda_f95be250 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_f95be250;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's five captures.
struct ScriptArrayCallbackImpl5 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    void* capture4;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_f95be250e8271d8ad375030edbfb2dd7>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl5* ThreadScrapFunction_f95be250_Copy(const ScriptArrayCallbackImpl5* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl5* copy = static_cast<ScriptArrayCallbackImpl5*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl5*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl5)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_f95be250;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
        copy->capture4 = impl->capture4;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_f95be250

// @f4 0x1404ded10
namespace ns_std_Func_impl_Delete_this_lambda_f95be250 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_f95be250...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdaf95be250FuncImpl
{
    virtual Lambdaf95be250FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaf95be250FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaf95be250FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaf95be250FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_f95be250

// @f4 0x1404ded70
namespace ns_std_Func_impl_Do_call_lambda_f95be250 {
void TESConditionFunctions_lambda_f95be250_operator_call(void*, void*);

void std_Func_impl_Do_call_lambda_f95be250(void* rcx, void* rdx)
{
    rdx = *(void**)rdx;
    rcx = (void*)((uintptr_t)rcx + 8);
    TESConditionFunctions_lambda_f95be250_operator_call(rcx, rdx);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_f95be250

// @f4 0x1404ded80
namespace ns_std_Callable_base_lambda_f95be250_0_Get_TESConditionFunctions {
// Returns the object itself.
void* std_Callable_base_lambda_f95be250_0_Get_TESConditionFunctions(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_f95be250_0_Get_TESConditionFunctions

// @f4 0x1404ded90
namespace ns_std_Callable_base_lambda_f95be250_0_Get_TESConditionFunctions_2 {
// Returns the object itself.
void* std_Callable_base_lambda_f95be250_0_Get_TESConditionFunctions_2(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_f95be250_0_Get_TESConditionFunctions_2

// @f4 0x1404deda0
namespace ns_std_Func_impl_Get_lambda_f95be250 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_f95be250(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_f95be250

// @f4 0x1404dedb0
namespace ns_std_Func_class_Local_BSContainer_ForEachResult {
struct ObjectWithPointer18 {
  void *unk00;
  void *unk08;
  void *unk10;
  void *pointer18;
};

bool std_Func_class_Local_BSContainer_ForEachResult(ObjectWithPointer18 *object) {
  return object->pointer18 == static_cast<void *>(object);
}
}   // namespace ns_std_Func_class_Local_BSContainer_ForEachResult

// @f4 0x1404dedc0
namespace ns_std_Func_impl_Move_lambda_f95be250 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_f95be250;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's five captures.
struct ScriptArrayCallbackImpl5 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    void* capture4;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_f95be250e8271d8ad375030edbfb2dd7>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl5* ThreadScrapFunction_f95be250_Move(const ScriptArrayCallbackImpl5* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl5* copy = static_cast<ScriptArrayCallbackImpl5*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl5*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl5)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_f95be250;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
        copy->capture4 = impl->capture4;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_f95be250

// @f4 0x1404dee70
namespace ns_std_Func_impl_Target_type_lambda_f95be250 {
// src: reasoned name

extern unsigned char lambda_f95be250_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_f95be250()
{
    return lambda_f95be250_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_lambda_f95be250

// @f4 0x1404dee80
namespace ns_std_Func_class_Tidy_BSContainer_ForEachResult {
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
void std_Func_class_Tidy_BSContainer_ForEachResult(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_BSContainer_ForEachResult

// @f4 0x1404deec0
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_f95be250 {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initializationState);
class ScrapHeap;
ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, size_t alignment);

// src: thread scrap heap allocation with a 56-byte element stride and 8-byte alignment.
void* AllocateScrapRecords(void*, size_t count)
{
    const size_t recordSize = 56;
    const size_t bytes = count * recordSize;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_f95be250

// @f4 0x1404def10
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_f95be250 {
class MemoryManager;
class ScrapHeap;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initializationState);
ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
void ScrapHeap_Deallocate(ScrapHeap* heap, void* allocation);

// src: thread scrap heap lookup followed by deallocation through the returned heap.
void FreeScrapRecords(void*, void* allocation)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, allocation);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_f95be250

// @f4 0x1429d0dd0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESConditionFunctions {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESConditionFunctions();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESConditionFunctions() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESConditionFunctions);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESConditionFunctions

// @f4 0x1429d0e00
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESConditionFunctions {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESConditionFunctions()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESConditionFunctions

// @f4 0x1429d0e10
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_TESConditionFunctions {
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
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_TESConditionFunctions

// @f4 0x1429d0e60
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESConditionFunctions {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESConditionFunctions();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESConditionFunctions()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESConditionFunctions);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESConditionFunctions

// @f4 0x1429d0e70
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESConditionFunctions {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESConditionFunctions();

void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESConditionFunctions()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESConditionFunctions);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESConditionFunctions

// @f4 0x1429d0e80
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESConditionFunctions {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESConditionFunctions();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESConditionFunctions()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESConditionFunctions);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESConditionFunctions

// @f4 0x1429d0e90
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TESConditionFunctions {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TESConditionFunctions();

void init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TESConditionFunctions()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TESConditionFunctions);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TESConditionFunctions

// @f4 0x1429d0ea0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESConditionFunctions {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESConditionFunctions();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESConditionFunctions()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESConditionFunctions);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESConditionFunctions

// @f4 0x1429d0eb0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESConditionFunctions {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESConditionFunctions();

void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESConditionFunctions()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESConditionFunctions);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESConditionFunctions

// @f4 0x1429d0ec0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TESConditionFunctions {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TESConditionFunctions();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TESConditionFunctions()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TESConditionFunctions);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TESConditionFunctions

// @f4 0x1429d0ed0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TESConditionFunctions {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TESConditionFunctions();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TESConditionFunctions()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TESConditionFunctions);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TESConditionFunctions

// @f4 0x1429d0ee0
namespace ns_init_BSAttachTechniques_AttachTechniqueM_TESConditionFunctions {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_atonexit(void (*)());
void atexit_BSAttachTechniques_AttachTechniqueM_TESConditionFunctions();

void init_BSAttachTechniques_AttachTechniqueM_TESConditionFunctions()
{
    atexit_atonexit(atexit_BSAttachTechniques_AttachTechniqueM_TESConditionFunctions);
}
}   // namespace ns_init_BSAttachTechniques_AttachTechniqueM_TESConditionFunctions

// @f4 0x1429d0ef0
namespace ns_init_DEG_15_TESConditionFunctions {
extern float DEG_1_TESConditionFunctions;
extern float real_41700000;
extern float DEG_15_TESConditionFunctions;

void init_DEG_15_TESConditionFunctions()
{
	DEG_15_TESConditionFunctions = real_41700000 * DEG_1_TESConditionFunctions;
}
}   // namespace ns_init_DEG_15_TESConditionFunctions

// @f4 0x1429d0f10
namespace ns_init_DEG_180_TESConditionFunctions {
extern float DEG_1_TESConditionFunctions;
extern float real_43340000;
extern float DEG_180_TESConditionFunctions;

void init_DEG_180_TESConditionFunctions()
{
	DEG_180_TESConditionFunctions = real_43340000 * DEG_1_TESConditionFunctions;
}
}   // namespace ns_init_DEG_180_TESConditionFunctions

// @f4 0x1429d0f30
namespace ns_init_DEG_1_TESConditionFunctions {
extern float DEG_TO_RAD_TESConditionFunctions;
extern float DEG_1_TESConditionFunctions;

void init_DEG_1_TESConditionFunctions()
{
    DEG_1_TESConditionFunctions = DEG_TO_RAD_TESConditionFunctions;
}
}   // namespace ns_init_DEG_1_TESConditionFunctions

// @f4 0x1429d0f50
namespace ns_init_DEG_270_TESConditionFunctions {
extern float DEG_1_TESConditionFunctions;
extern float real_43870000;
extern float DEG_270_TESConditionFunctions;

void init_DEG_270_TESConditionFunctions()
{
	DEG_270_TESConditionFunctions = real_43870000 * DEG_1_TESConditionFunctions;
}
}   // namespace ns_init_DEG_270_TESConditionFunctions

// @f4 0x1429d0f70
namespace ns_init_DEG_360_TESConditionFunctions {
extern float DEG_1_TESConditionFunctions;
extern float real_43b40000;
extern float DEG_360_TESConditionFunctions;

void init_DEG_360_TESConditionFunctions()
{
	DEG_360_TESConditionFunctions = real_43b40000 * DEG_1_TESConditionFunctions;
}
}   // namespace ns_init_DEG_360_TESConditionFunctions

// @f4 0x1429d0f90
namespace ns_init_DEG_45_TESConditionFunctions {
// dynamic initializer for DEG_45  // src: PDB 1.10.155
extern const float real_42340000;
extern float DEG_1_TESConditionFunctions;
extern float DEG_45_TESConditionFunctions;

void init_DEG_45_TESConditionFunctions()
{
    DEG_45_TESConditionFunctions = real_42340000 * DEG_1_TESConditionFunctions;
}
}   // namespace ns_init_DEG_45_TESConditionFunctions

// @f4 0x1429d0fb0
namespace ns_init_DEG_90_TESConditionFunctions {
extern float DEG_1_TESConditionFunctions;
extern float real_42b40000;
extern float DEG_90_TESConditionFunctions;

void init_DEG_90_TESConditionFunctions()
{
	DEG_90_TESConditionFunctions = real_42b40000 * DEG_1_TESConditionFunctions;
}
}   // namespace ns_init_DEG_90_TESConditionFunctions

// @f4 0x1429d0fd0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESConditionFunctions {
extern unsigned char EmptyIdentifierSC_TESConditionFunctions[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESConditionFunctions()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESConditionFunctions, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESConditionFunctions

// @f4 0x1429d1040
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESConditionFunctions {
extern float fHk2BSScaleSC_TESConditionFunctions;
extern float fBS2HkScaleSC_TESConditionFunctions;

float init_bhkConvert_fBS2HkScaleSC_TESConditionFunctions()
{
    fBS2HkScaleSC_TESConditionFunctions = 1.0f / fHk2BSScaleSC_TESConditionFunctions;
    return 1.0f / fHk2BSScaleSC_TESConditionFunctions;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESConditionFunctions

// @f4 0x1429d1060
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESConditionFunctions {
extern float DEG_15_TESConditionFunctions;
extern float fMaxAngleToConsiderForwardC_TESConditionFunctions;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESConditionFunctions()
{
    fMaxAngleToConsiderForwardC_TESConditionFunctions = DEG_15_TESConditionFunctions;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESConditionFunctions

// @f4 0x1429d1080
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESConditionFunctions {
extern float DEG_15_TESConditionFunctions;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESConditionFunctions;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESConditionFunctions()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESConditionFunctions = DEG_15_TESConditionFunctions;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESConditionFunctions

// @f4 0x1429d10a0
namespace ns_init_Movement_Constants_fSmallAngleS_TESConditionFunctions {
extern float DEG_1_TESConditionFunctions;
extern float fSmallAngleS_TESConditionFunctions;

void init_Movement_Constants_fSmallAngleS_TESConditionFunctions()
{
    fSmallAngleS_TESConditionFunctions = DEG_1_TESConditionFunctions;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESConditionFunctions

// @f4 0x1429d10c0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESConditionFunctions {
extern float DEG_1_TESConditionFunctions;
extern float fSmallAngleSpeedS_TESConditionFunctions;

void init_Movement_Constants_fSmallAngleSpeedS_TESConditionFunctions()
{
    fSmallAngleSpeedS_TESConditionFunctions = DEG_1_TESConditionFunctions;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESConditionFunctions

// @f4 0x1429d10e0
namespace ns_init_BSScript_Constants_sBaseObjectNameC_TESConditionFunctions {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_TESConditionFunctions;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_TESConditionFunctions();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_TESConditionFunctions()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_TESConditionFunctions, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_TESConditionFunctions);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_TESConditionFunctions

// @f4 0x1429d1110
namespace ns_init_BSScript_Constants_sEmptyStateNameC_TESConditionFunctions {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_TESConditionFunctions[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_TESConditionFunctions();

void init_BSScript_Constants_sEmptyStateNameC_TESConditionFunctions()
{
    BSFixedString_ctor_char(sEmptyStateNameC_TESConditionFunctions, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_TESConditionFunctions);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_TESConditionFunctions

// @f4 0x1429d1140
namespace ns_init_BSScript_Constants_sSelfVarNameC_TESConditionFunctions {
class BSFixedString;

extern BSFixedString sSelfVarNameC_TESConditionFunctions;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_TESConditionFunctions();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_TESConditionFunctions()
{
    BSFixedString_ctor_char(&sSelfVarNameC_TESConditionFunctions, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_TESConditionFunctions);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_TESConditionFunctions

// @f4 0x1429d1170
namespace ns_init_BSScript_Constants_sStateVarNameC_TESConditionFunctions {
class BSFixedString;

extern BSFixedString sStateVarNameC_TESConditionFunctions;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_TESConditionFunctions();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_TESConditionFunctions()
{
    BSFixedString_ctor_char(&sStateVarNameC_TESConditionFunctions, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_TESConditionFunctions);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_TESConditionFunctions

// @f4 0x1429d11a0
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_TESConditionFunctions {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_TESConditionFunctions[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_TESConditionFunctions();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_TESConditionFunctions()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_TESConditionFunctions, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_TESConditionFunctions);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_TESConditionFunctions

// @f4 0x1429d11d0
namespace ns_init_ScriptShared_sUserFlagConditional_TESConditionFunctions {
class BSFixedString;

extern BSFixedString sUserFlagConditional_TESConditionFunctions;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_ScriptShared_sUserFlagConditional_TESConditionFunctions();
extern int atexit_atonexit(void (*cleanup)());

void init_ScriptShared_sUserFlagConditional_TESConditionFunctions()
{
    BSFixedString_ctor_char(&sUserFlagConditional_TESConditionFunctions, "conditional");
    atexit_atonexit(atexit_ScriptShared_sUserFlagConditional_TESConditionFunctions);
}
}   // namespace ns_init_ScriptShared_sUserFlagConditional_TESConditionFunctions

// @f4 0x1429d1200
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESConditionFunctions {
extern "C" float fBS2HkScaleSC_TESConditionFunctions;
extern "C" float vBS2HkScaleSC_TESConditionFunctions;
extern "C" float vBS2HkScaleSC_m128_f32_1_TESConditionFunctions;
extern "C" float vBS2HkScaleSC_m128_f32_2_TESConditionFunctions;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_TESConditionFunctions()
{
    float v = fBS2HkScaleSC_TESConditionFunctions;
    vBS2HkScaleSC_TESConditionFunctions = v;
    vBS2HkScaleSC_m128_f32_1_TESConditionFunctions = v;
    vBS2HkScaleSC_m128_f32_2_TESConditionFunctions = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESConditionFunctions

// @f4 0x1429d1230
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESConditionFunctions {
extern "C" float fHk2BSScaleSC_TESConditionFunctions;
extern "C" float vHk2BSScaleSC_TESConditionFunctions;
extern "C" float vHk2BSScaleSC_m128_f32_1_TESConditionFunctions;
extern "C" float vHk2BSScaleSC_m128_f32_2_TESConditionFunctions;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_TESConditionFunctions()
{
    float v = fHk2BSScaleSC_TESConditionFunctions;
    vHk2BSScaleSC_TESConditionFunctions = v;
    vHk2BSScaleSC_m128_f32_1_TESConditionFunctions = v;
    vHk2BSScaleSC_m128_f32_2_TESConditionFunctions = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESConditionFunctions

// @f4 0x142b6c1c0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESConditionFunctions {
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
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESConditionFunctions()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESConditionFunctions

// @f4 0x142b6c220
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESConditionFunctions {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESConditionFunctions()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESConditionFunctions

// @f4 0x142b6c230
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESConditionFunctions {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESConditionFunctions()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESConditionFunctions

// @f4 0x142b6c240
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESConditionFunctions {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESConditionFunctions()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESConditionFunctions

// @f4 0x142b6c250
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TESConditionFunctions {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TESConditionFunctions()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TESConditionFunctions

// @f4 0x142b6c260
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESConditionFunctions {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESConditionFunctions()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESConditionFunctions

// @f4 0x142b6c270
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESConditionFunctions {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESConditionFunctions()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESConditionFunctions

// @f4 0x142b6c280
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TESConditionFunctions {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TESConditionFunctions()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TESConditionFunctions

// @f4 0x142b6c290
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TESConditionFunctions {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TESConditionFunctions()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TESConditionFunctions

// @f4 0x142b6c2a0
namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_TESConditionFunctions {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AttachTechniqueM_at_8_TESConditionFunctions;
void BSTScatterTableBase_dtor_BSAttachTechniques(void *object);

void atexit_BSAttachTechniques_AttachTechniqueM_TESConditionFunctions() { BSTScatterTableBase_dtor_BSAttachTechniques(&AttachTechniqueM_at_8_TESConditionFunctions); }
}   // namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_TESConditionFunctions

// @f4 0x142b6c2f0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_TESConditionFunctions {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_TESConditionFunctions;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_TESConditionFunctions() { BSFixedString_dtor(&sBaseObjectNameC_TESConditionFunctions); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_TESConditionFunctions

// @f4 0x142b6c300
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_TESConditionFunctions {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_TESConditionFunctions;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_TESConditionFunctions() { BSFixedString_dtor(&sEmptyStateNameC_TESConditionFunctions); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_TESConditionFunctions

// @f4 0x142b6c310
namespace ns_atexit_anonymous_namespace_FindPapyrusObjectOnRef_sObjRefTypeC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sObjRefTypeC;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_FindPapyrusObjectOnRef_sObjRefTypeC() { BSFixedString_dtor(&sObjRefTypeC); }
}   // namespace ns_atexit_anonymous_namespace_FindPapyrusObjectOnRef_sObjRefTypeC

// @f4 0x142b6c320
namespace ns_atexit_anonymous_namespace_FindPapyrusObjectOnRef_sRefAliasTypeC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sRefAliasTypeC;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_FindPapyrusObjectOnRef_sRefAliasTypeC() { BSFixedString_dtor(&sRefAliasTypeC); }
}   // namespace ns_atexit_anonymous_namespace_FindPapyrusObjectOnRef_sRefAliasTypeC

// @f4 0x142b6c330
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_TESConditionFunctions {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_TESConditionFunctions;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_TESConditionFunctions() { BSFixedString_dtor(&sSelfVarNameC_TESConditionFunctions); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_TESConditionFunctions

// @f4 0x142b6c340
namespace ns_atexit_BSScript_Constants_sStateVarNameC_TESConditionFunctions {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_TESConditionFunctions;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_TESConditionFunctions() { BSFixedString_dtor(&sStateVarNameC_TESConditionFunctions); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_TESConditionFunctions

// @f4 0x142b6c350
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_TESConditionFunctions {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_TESConditionFunctions;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_TESConditionFunctions() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_TESConditionFunctions); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_TESConditionFunctions

// @f4 0x142b6c360
namespace ns_atexit_ScriptShared_sUserFlagConditional_TESConditionFunctions {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_TESConditionFunctions;
void BSFixedString_dtor(void *object);

void atexit_ScriptShared_sUserFlagConditional_TESConditionFunctions() { BSFixedString_dtor(&sUserFlagConditional_TESConditionFunctions); }
}   // namespace ns_atexit_ScriptShared_sUserFlagConditional_TESConditionFunctions
