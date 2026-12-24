// Functions of game/interface/CompanionListener in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <emmintrin.h>
#include "BSSpinLock.h"
#include "BSFixedString.h"

// @f4 0x1409ff850
namespace ns_CompanionListener_lambda_3917b636_operator_call {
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

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool CompanionListener_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CompanionListener_lambda_3917b636_operator_call

// @f4 0x1409ff8a0
namespace ns_CompanionListener_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool CompanionListener_lambda_4b841932_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_CompanionListener_lambda_4b841932_operator_call

// @f4 0x1409ff8f0
namespace ns_CompanionListener_UpdatePickRef {
class Actor;
enum COMMAND_TYPE {};
class ExtraDataList;
class PlayerCharacter;
class TBO_InstanceData;
class TESObjectREFR;
namespace UIUtils { char const * GetHUDTextForCommandOnTarget(COMMAND_TYPE, TESObjectREFR *); }
void CompanionListener_UpdatePickRef(uint8_t *self,uint8_t *a1);
class ExtraDataList {
public:
    TBO_InstanceData * GetInstanceData() const;
};
class PlayerCharacter {
public:
    Actor * GetActorDoingPlayerCommand();
    COMMAND_TYPE EvaluateForCommandType(Actor *, TESObjectREFR *) const;
    bool ObjectCloseEnoughToPickUp(TESObjectREFR const *) const;
};

extern uint64_t CompanionDisableMenuAllDO_SC_pForm;
extern uint8_t * BSTSingletonSDMBase_pinstanceS_ViewCaster;
extern char CompanionListener_CompanionModeActiveS;
extern uint32_t CompanionListener_CurrCompanion;
extern uint8_t * pPlayer_2;
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(uint8_t *, uint8_t *);

uint64_t GetAsActor_TESForm(uint8_t *);
uint8_t * ViewCasterBase_QActivatePickRef(uint8_t *, uint8_t *);
bool BSTValueEventSource_CompanionMenuEnabled_SetValueIfDifferent(uint8_t *, bool *);

inline bool bit_26(uint32_t f) { return (f >> 26) & 1; }

// Drops one reference of a reference-counted object and deletes it when none are left.
static __forceinline void DecRefCount(uint8_t *obj)
{
    if ((_InterlockedExchangeAdd((long *)(obj + 8), -1) - 1U & 0x3ff) == 0) {
        (*(void (**)(uint8_t *))(*(int64_t *)obj + 8))(obj);
    }
}

void CompanionListener_UpdatePickRef(uint8_t *self,uint8_t *a1)
{
    uint64_t v3;
    uint8_t *v4;
    bool v5;
    char v6;
    uint32_t CVar7;
    uint8_t *v8;
    uint8_t *v9;
    uint8_t *v10;
    uint8_t *v11;
    char *v12;
    bool home_18;
    uint64_t home_20;
    uint8_t *s28 [2];

    if (CompanionListener_CompanionModeActiveS == '\0') {
        return;
    }
    s28[0] = (uint8_t *)0x0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive((uint8_t *)&CompanionListener_CurrCompanion, (uint8_t *)s28);
    v4 = s28[0];
    v8 = (uint8_t *)GetAsActor_TESForm(s28[0]);
    v3 = CompanionDisableMenuAllDO_SC_pForm;
    v9 = ((uint8_t *)(((PlayerCharacter *)(pPlayer_2))->GetActorDoingPlayerCommand()));
    if ((((v8 != (uint8_t *)0x0) && (bit_26(*(uint32_t *)(v8 + 0x2d0)))) && (v8 == v9)) && (((v5 = ((PlayerCharacter *)(pPlayer_2))->ObjectCloseEnoughToPickUp((TESObjectREFR const *)(v4)), v5 && ((*(uint32_t *)(v8 + 0x130) & 0x1e0000) != 0xe0000)) && (v10 = ViewCasterBase_QActivatePickRef(BSTSingletonSDMBase_pinstanceS_ViewCaster,(uint8_t *)(&home_20)), *(int *)v10 == CompanionListener_CurrCompanion)))) {
        v11 = ((uint8_t *)(((ExtraDataList *)(*(uint8_t **)(v8 + 0x100)))->GetInstanceData()));
        v6 = (*(char (**)(uint8_t *, uint64_t, uint8_t *))(*(int64_t *)(v8 + 0x50) + 8))(v8 + 0x50,v3,v11);
        home_18 = true;
        if (v6 == '\0') goto LAB;
    }
    home_18 = false;
LAB:
    BSTValueEventSource_CompanionMenuEnabled_SetValueIfDifferent((uint8_t *)(self + 0x18),&home_18);
    if (self[0x20] != (uint8_t)0x0) {
        CVar7 = ((uint32_t)(((PlayerCharacter *)(pPlayer_2))->EvaluateForCommandType((Actor *)(v9), (TESObjectREFR *)(v4))));
        v12 = ((char *)(UIUtils::GetHUDTextForCommandOnTarget((COMMAND_TYPE)(CVar7), (TESObjectREFR *)(v4))));
        *(char **)(self + 0x10) = v12;
    }
    if (v4 != (uint8_t *)0x0) {
        DecRefCount(v4 + 0x20);
    }
    return;
}
}   // namespace ns_CompanionListener_UpdatePickRef

// @f4 0x1409ffd90
namespace ns_CompanionListener_EndCompanionCommandState {
struct BSHandleRefObject {
	virtual void Destroy();
	virtual void DeleteThis();
	volatile long refCount;
	void IncRef() { _InterlockedIncrement(&refCount); }
	void DecRef()
	{
		if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
			DeleteThis();
	}
};

struct TESObjectREFR {
	void* vtbl;
	unsigned long long formData0;
	unsigned long long formData1;
	unsigned short formFlags;
	unsigned char formType;
	unsigned char formPad[5];
	BSHandleRefObject refObject;
};

struct Actor : TESObjectREFR {
	void SetCommandState(bool state, bool force);
};

extern unsigned int CompanionListener_CurrCompanion;
__declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(unsigned int& handle, TESObjectREFR*& out);

class CompanionListener {
public:
	static void EndCompanionCommandState();
};

// src: PC_PDB_2019 0x1409ffd90
void CompanionListener::EndCompanionCommandState()
{
	TESObjectREFR* spref = 0;
	BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(CompanionListener_CurrCompanion, spref);
	if (!spref)
		return;
	Actor* actor = spref->formType == 0x41 ? static_cast<Actor*>(spref) : 0;
	if (actor) {
		spref->refObject.IncRef();
		Actor* held = static_cast<Actor*>(spref);
		held->SetCommandState(false, false);
		held->refObject.DecRef();
	}
	spref->refObject.DecRef();
}
}   // namespace ns_CompanionListener_EndCompanionCommandState

// @f4 0x1409ffe50
namespace ns_CompanionListener_lambda_331fc8b9_operator_call {
class VisitedItem;

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t CompanionListener_lambda_331fc8b9_operator_call(VisitedItem* const& item)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(item);
    return 1;
}
}   // namespace ns_CompanionListener_lambda_331fc8b9_operator_call

// @f4 0x1409ffe80
namespace ns_CompanionListener_lambda_edcbb15f_operator_call {
class VisitedItem;

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t CompanionListener_lambda_edcbb15f_operator_call(VisitedItem* const& item)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(item);
    return 1;
}
}   // namespace ns_CompanionListener_lambda_edcbb15f_operator_call

// @f4 0x1409ffeb0
namespace ns_CompanionListener_lambda_77fb6308_operator_call {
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

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool CompanionListener_lambda_77fb6308_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CompanionListener_lambda_77fb6308_operator_call

// @f4 0x1409fff30
namespace ns_CompanionListener_lambda_7987a394_operator_call {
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

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool CompanionListener_lambda_7987a394_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CompanionListener_lambda_7987a394_operator_call

// @f4 0x1409fffb0
namespace ns_CompanionListener_lambda_ad8cf89e_operator_call {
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

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool CompanionListener_lambda_ad8cf89e_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CompanionListener_lambda_ad8cf89e_operator_call

// @f4 0x140a00030
namespace ns_CompanionListener_lambda_ea2a1052_operator_call {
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

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSTextureDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiTexture(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool CompanionListener_lambda_ea2a1052_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CompanionListener_lambda_ea2a1052_operator_call

// @f4 0x140a000b0
namespace ns_CompanionListener_lambda_fe98326c_operator_call {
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

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSShaderData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool CompanionListener_lambda_fe98326c_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSShaderData(BSTSingletonSDMBase_pinstanceS_BSMaterialDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CompanionListener_lambda_fe98326c_operator_call

// @f4 0x140a00140
namespace ns_CompanionListener_lambda_300d56f4_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool CompanionListener_lambda_300d56f4_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_CompanionListener_lambda_300d56f4_operator_call

// @f4 0x140a00190
namespace ns_CompanionListener_lambda_300d56f4_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CompanionListener_lambda_300d56f4_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_CompanionListener_lambda_300d56f4_helper_func_cdecl

// @f4 0x140a00210
namespace ns_CompanionListener_lambda_60618188_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CompanionListener_lambda_60618188_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_CompanionListener_lambda_60618188_operator_call

// @f4 0x140a00230
namespace ns_CompanionListener_lambda_60618188_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool CompanionListener_lambda_60618188_helper_func_cdecl(void* object) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, object);
    return true;
}
}   // namespace ns_CompanionListener_lambda_60618188_helper_func_cdecl

// @f4 0x140a00260
namespace ns_CompanionListener_lambda_8b5f5f1d_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool CompanionListener_lambda_8b5f5f1d_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_CompanionListener_lambda_8b5f5f1d_operator_call

// @f4 0x140a002b0
namespace ns_CompanionListener_lambda_8b5f5f1d_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CompanionListener_lambda_8b5f5f1d_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_CompanionListener_lambda_8b5f5f1d_helper_func_cdecl

// @f4 0x140a00310
namespace ns_CompanionListener_lambda_e1f8f28b_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool CompanionListener_lambda_e1f8f28b_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, handle);
    return true;
}
}   // namespace ns_CompanionListener_lambda_e1f8f28b_operator_call

// @f4 0x140a00330
namespace ns_CompanionListener_lambda_e1f8f28b_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool CompanionListener_lambda_e1f8f28b_helper_func_cdecl(void* object) {
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, object);
    return true;
}
}   // namespace ns_CompanionListener_lambda_e1f8f28b_helper_func_cdecl

// @f4 0x140a00360
namespace ns_CompanionListener_lambda_8c5f02ce_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool CompanionListener_lambda_8c5f02ce_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, handle);
    return true;
}
}   // namespace ns_CompanionListener_lambda_8c5f02ce_operator_call

// @f4 0x140a00380
namespace ns_CompanionListener_lambda_8c5f02ce_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool CompanionListener_lambda_8c5f02ce_helper_func_cdecl(void* object) {
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, object);
    return true;
}
}   // namespace ns_CompanionListener_lambda_8c5f02ce_helper_func_cdecl

// @f4 0x140a003f0
namespace ns_CompanionListener_lambda_8aeb0580_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int CompanionListener_lambda_8aeb0580_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, slot);
    return 1;
}
}   // namespace ns_CompanionListener_lambda_8aeb0580_operator_call

// @f4 0x140a00430
namespace ns_CompanionListener_lambda_85167c06_operator_call {
class VisitedItem;

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item its holder points at to the handler and
// asks for the next.
uint32_t CompanionListener_lambda_85167c06_operator_call(VisitedItem* const* const& holder)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*holder);
    return 1;
}
}   // namespace ns_CompanionListener_lambda_85167c06_operator_call

// @f4 0x140a00470
namespace ns_CompanionListener_lambda_92deb7ab_operator_call {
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
int CompanionListener_lambda_92deb7ab_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, slot);
    return 1;
}
}   // namespace ns_CompanionListener_lambda_92deb7ab_operator_call

// @f4 0x140a004e0
namespace ns_Find_CompanionMenuEnabled_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_CompanionMenuEnabled_ArrayEqualFunctor(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_CompanionMenuEnabled_ArrayEqualFunctor

// @f4 0x140a00530
namespace ns_Find_BSTEventSink_CompanionMenuEnabled {
struct ListEntry;

struct EntryList
{
    ListEntry** entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    int32_t Find_BSTEventSink_CompanionMenuEnabled(ListEntry* const& entry) const;
};

int32_t EntryList::Find_BSTEventSink_CompanionMenuEnabled(ListEntry* const& entry) const
{
    int32_t foundIndex = -1;
    for (uint32_t index = 0; index < count; ++index)
    {
        if (foundIndex != -1)
        {
            break;
        }
        if (entries[index] == entry)
        {
            foundIndex = index;
        }
    }
    return foundIndex;
}
}   // namespace ns_Find_BSTEventSink_CompanionMenuEnabled

// @f4 0x140a00580
namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_CompanionMenuEnabled {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_CompanionMenuEnabled_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CompanionMenuEnabled;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_EventSource_CompanionMenuEnabled;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_BSTGlobalEvent_CompanionMenuEnabled(LazyArgument* argument)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_CompanionMenuEnabled) {
        BSTSingletonSDMBase_pinstanceS_EventSource_CompanionMenuEnabled = BSTGlobalEvent_EventSource_CompanionMenuEnabled_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CompanionMenuEnabled, argument);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_CompanionMenuEnabled

// @f4 0x140a005b0
namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_CompanionMenuEnabled {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_CompanionMenuEnabled_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CompanionMenuEnabled;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_EventSource_CompanionMenuEnabled;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_EventSource_CompanionMenuEnabled(LazyArgument* argument)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_CompanionMenuEnabled) {
        BSTSingletonSDMBase_pinstanceS_EventSource_CompanionMenuEnabled = BSTGlobalEvent_EventSource_CompanionMenuEnabled_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CompanionMenuEnabled, argument);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_CompanionMenuEnabled

// @f4 0x140a005e0
namespace ns_IsInArray_CompanionMenuEnabled_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_CompanionMenuEnabled_ArrayEqualFunctor(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_CompanionMenuEnabled_ArrayEqualFunctor

// @f4 0x140a00640
namespace ns_IsInArray_BSTEventSink_CompanionMenuEnabled {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_BSTEventSink_CompanionMenuEnabled(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_CompanionMenuEnabled

// @f4 0x140a006a0
namespace ns_BSTGlobalEvent_Notify_CompanionMenuEnabled {
// 0x140a006a0: lazy singleton accessor; stand-ins bind data by DAT_ symbols (L1/L10).
extern "C" void* BSTSingletonSDMBase_pinstanceS_EventSource_CompanionMenuEnabled;
extern "C" char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CompanionMenuEnabled;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern "C" void* BSTGlobalEvent_EventSource_CompanionMenuEnabled_ctor(void*, void*);
extern "C" void BSTEventSource_CompanionMenuEnabled_Notify(void*, void*);

void BSTGlobalEvent_Notify_CompanionMenuEnabled(void* self) {
    void* p = BSTSingletonSDMBase_pinstanceS_EventSource_CompanionMenuEnabled;
    if (!p) {
        p = BSTGlobalEvent_EventSource_CompanionMenuEnabled_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CompanionMenuEnabled, (char*)BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_CompanionMenuEnabled = p;
    }
    BSTEventSource_CompanionMenuEnabled_Notify((char*)p + 0x10, self);
}
}   // namespace ns_BSTGlobalEvent_Notify_CompanionMenuEnabled

// @f4 0x140a006f0
namespace ns_BSTArray_BSTEventSink_CompanionMenuEnabled_BSTArrayHeapAllocator_ctor {
// BSTArrayHeapAllocator and BSTArrayBase constructors (not declared in BSTArray.h yet).  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// An array: the heap block first, then the element count.  src: modding community (BSTArray layout)
struct ArrayHolder {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    ArrayHolder* BSTArray_BSTEventSink_CompanionMenuEnabled_BSTArrayHeapAllocator_ctor();
};

// Constructs an empty array.
ArrayHolder* ArrayHolder::BSTArray_BSTEventSink_CompanionMenuEnabled_BSTArrayHeapAllocator_ctor()
{
    BSTArrayHeapAllocator_ctor(&heap);
    BSTArrayBase_ctor(&base);
    return this;
}
}   // namespace ns_BSTArray_BSTEventSink_CompanionMenuEnabled_BSTArrayHeapAllocator_ctor

// @f4 0x140a00730
namespace ns_BSTEventSource_CompanionMenuEnabled_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A00730 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A00730();
};

// Starts unlocked with empty lists.
LockedLists140A00730::LockedLists140A00730() : flag(false)
{
}
}   // namespace ns_BSTEventSource_CompanionMenuEnabled_ctor

// @f4 0x140a00940
namespace ns_BSTArray_BSTEventSink_CompanionMenuEnabled_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkCompanionMenuEnabled;  // BSTEventSink<CompanionMenuEnabled>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<CompanionMenuEnabled>*, BSTArrayHeapAllocator>
struct BSTEventSinkCompanionMenuEnabledPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_CompanionMenuEnabled_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkCompanionMenuEnabledPtrArray::BSTArray_BSTEventSink_CompanionMenuEnabled_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_CompanionMenuEnabled_BSTArrayHeapAllocator_dtor

// @f4 0x140a009a0
namespace ns_BSTEventSource_CompanionMenuEnabled_dtor {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
};

void BSTArrayHeapAllocator_Deallocate(ArrayStorage* storage) throw();
void BSTArrayBase_dtor(uint32_t* count) throw();
void BSTArrayHeapAllocator_dtor(ArrayStorage* storage) throw();

struct ManagedArray
{
    ArrayStorage storage;
    uint32_t count;

    __forceinline ~ManagedArray() throw()
    {
        if (storage.entries)
        {
            BSTArrayHeapAllocator_Deallocate(&storage);
            count = 0;
        }
        BSTArrayBase_dtor(&count);
        BSTArrayHeapAllocator_dtor(&storage);
    }
};

struct ArrayBundle
{
    void* owner;
    ManagedArray primary;
    ManagedArray secondary;
    ManagedArray deferred;

    __forceinline ~ArrayBundle() throw() {}
    void BSTEventSource_CompanionMenuEnabled_dtor();
};

void ArrayBundle::BSTEventSource_CompanionMenuEnabled_dtor()
{
    this->ArrayBundle::~ArrayBundle();
}
}   // namespace ns_BSTEventSource_CompanionMenuEnabled_dtor

// @f4 0x140a00a70
namespace ns_BSTGlobalEvent_EventSource_CompanionMenuEnabled_dtor {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_CompanionMenuEnabled;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_CompanionMenuEnabled_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_CompanionMenuEnabled_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void LocalEventSource::BSTGlobalEvent_EventSource_CompanionMenuEnabled_dtor()
{
    BSTEventSource_CompanionMenuEnabled_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_CompanionMenuEnabled = NULL;
}
}   // namespace ns_BSTGlobalEvent_EventSource_CompanionMenuEnabled_dtor

// @f4 0x140a00b00
namespace ns_BSTGlobalEvent_EventSource_CompanionMenuEnabled_scalar_deleting_dtor {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_CompanionMenuEnabled;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    LocalEventSource* BSTGlobalEvent_EventSource_CompanionMenuEnabled_scalar_deleting_dtor(uint32_t flags);
};
// BSTEventSource destructor.
void BSTEventSource_CompanionMenuEnabled_dtor(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
LocalEventSource* LocalEventSource::BSTGlobalEvent_EventSource_CompanionMenuEnabled_scalar_deleting_dtor(uint32_t flags)
{
    BSTEventSource_CompanionMenuEnabled_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_CompanionMenuEnabled = NULL;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTGlobalEvent_EventSource_CompanionMenuEnabled_scalar_deleting_dtor

// @f4 0x140a00b70
namespace ns_BSTArray_BSTEventSink_CompanionMenuEnabled_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_CompanionMenuEnabled_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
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
}   // namespace ns_BSTArray_BSTEventSink_CompanionMenuEnabled_BSTArrayHeapAllocator_Add

// @f4 0x140a00bd0
namespace ns_BSTArray_AddUninitialized_BSTEventSink_CompanionMenuEnabled {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_CompanionMenuEnabled(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSink_CompanionMenuEnabled

// @f4 0x140a00c10
namespace ns_BSTValueEventSource_CompanionMenuEnabled_BroadcastEvent {
struct SpinLock
{
    uint32_t owner;
    volatile long depth;

    void Release()
    {
        const long previousDepth = depth;
        const long remaining = previousDepth - 1;
        if (remaining == 0)
        {
            owner = remaining;
            _mm_mfence();
            _InterlockedCompareExchange(&depth, remaining, previousDepth);
        }
        else
        {
            _InterlockedDecrement(&depth);
        }
    }
};

void BSSpinLock_Lock(SpinLock* lock, uint32_t spinCount);

struct LockScope
{
    SpinLock* lock;

    void Enter(SpinLock* target)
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

struct StateChange
{
    uint8_t state;
    bool hasState;

    StateChange() : hasState(false) {}
    explicit StateChange(uint8_t state) : state(state), hasState(true) {}
};

struct EventSource;

struct GlobalEventSource
{
    void* sinkVtable;
    void* registration;
    EventSource* Source() { return reinterpret_cast<EventSource*>(this + 1); }
};

struct EventRegistry
{
    void* registryVtable;
    void* registration;
    uint8_t sinks;
};

extern GlobalEventSource* BSTSingletonSDMBase_pinstanceS_EventSource_CompanionMenuEnabled;
extern GlobalEventSource BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CompanionMenuEnabled;
extern EventRegistry* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

GlobalEventSource* BSTGlobalEvent_EventSource_CompanionMenuEnabled_ctor(GlobalEventSource* source, void* sinks);
void BSTEventSource_CompanionMenuEnabled_Notify(EventSource* source, const StateChange& change);

inline GlobalEventSource* GetEventSource()
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_CompanionMenuEnabled)
        BSTSingletonSDMBase_pinstanceS_EventSource_CompanionMenuEnabled = BSTGlobalEvent_EventSource_CompanionMenuEnabled_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CompanionMenuEnabled, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->sinks);
    return BSTSingletonSDMBase_pinstanceS_EventSource_CompanionMenuEnabled;
}

struct StatePublisher
{
    void* dispatch;
    uint8_t state;
    bool hasState;
    SpinLock lock;

    void BSTValueEventSource_CompanionMenuEnabled_BroadcastEvent();
};

void StatePublisher::BSTValueEventSource_CompanionMenuEnabled_BroadcastEvent()
{
    LockScope guard;
    guard.Enter(&lock);
    if (hasState)
    {
        StateChange change(state);
        BSTEventSource_CompanionMenuEnabled_Notify(GetEventSource()->Source(), change);
    }
    else
    {
        StateChange change;
        BSTEventSource_CompanionMenuEnabled_Notify(GetEventSource()->Source(), change);
    }
    guard.Leave();
}
}   // namespace ns_BSTValueEventSource_CompanionMenuEnabled_BroadcastEvent

// @f4 0x140a00ce0
namespace ns_BSTArray_BSTEventSink_CompanionMenuEnabled_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkCompanionMenuEnabled;  // BSTEventSink<CompanionMenuEnabled>

// BSTArray<BSTEventSink<CompanionMenuEnabled>*, BSTArrayHeapAllocator>
struct BSTEventSinkCompanionMenuEnabledPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkCompanionMenuEnabledPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_CompanionMenuEnabled_BSTArrayHeapAllocator_Clear

// @f4 0x140a00d60
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_CompanionMenuEnabled {
// BSTGlobalEvent::EventSource<CompanionMenuEnabled>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceCompanionMenuEnabled {
public:
    virtual ~BSTGlobalEvent_EventSourceCompanionMenuEnabled();
};

extern BSTGlobalEvent_EventSourceCompanionMenuEnabled* BSTSingletonSDMBase_pinstanceS_EventSource_CompanionMenuEnabled_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<CompanionMenuEnabled>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceCompanionMenuEnabledSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceCompanionMenuEnabledSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_CompanionMenuEnabled_global) {
        BSTSingletonSDMBase_pinstanceS_EventSource_CompanionMenuEnabled_global->~BSTGlobalEvent_EventSourceCompanionMenuEnabled();
        BSTSingletonSDMBase_pinstanceS_EventSource_CompanionMenuEnabled_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_CompanionMenuEnabled

// @f4 0x140a00d90
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_CompanionMenuEnabled {
// BSTGlobalEvent::EventSource<CompanionMenuEnabled>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceCompanionMenuEnabled {
public:
    virtual ~BSTGlobalEvent_EventSourceCompanionMenuEnabled();
};

extern BSTGlobalEvent_EventSourceCompanionMenuEnabled* BSTSingletonSDMBase_pinstanceS_EventSource_CompanionMenuEnabled_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CompanionMenuEnabled>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CompanionMenuEnabled>>>>
struct BSTGlobalEvent_EventSourceCompanionMenuEnabledSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceCompanionMenuEnabledSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_CompanionMenuEnabled_global) {
        BSTSingletonSDMBase_pinstanceS_EventSource_CompanionMenuEnabled_global->~BSTGlobalEvent_EventSourceCompanionMenuEnabled();
        BSTSingletonSDMBase_pinstanceS_EventSource_CompanionMenuEnabled_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_CompanionMenuEnabled

// @f4 0x140a00dc0
namespace ns_BSTArray_MoveItems_BSTEventSink_CompanionMenuEnabled {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems_CompanionMenuEnabled(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace ns_BSTArray_MoveItems_BSTEventSink_CompanionMenuEnabled

// @f4 0x140a00df0
namespace ns_BSTEventSource_CompanionMenuEnabled_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_CompanionMenuEnabled_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_CompanionMenuEnabled_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_CompanionMenuEnabled_Notify

// @f4 0x140a010f0
namespace ns_BSTGlobalEvent_EventSource_CompanionMenuEnabled_ProcessEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

struct CompanionMenuEnabled;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<CompanionMenuEnabled >* BSTSingletonSDMBase_pinstanceS_EventSource_CompanionMenuEnabled;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<CompanionMenuEnabled >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_EventSource_CompanionMenuEnabled) {
        BSTSingletonSDMBase_pinstanceS_EventSource_CompanionMenuEnabled->~EventSource();
        BSTSingletonSDMBase_pinstanceS_EventSource_CompanionMenuEnabled = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_CompanionMenuEnabled_ProcessEvent

// @f4 0x140a011b0
namespace ns_BSTArray_RemoveFast_BSTEventSink_CompanionMenuEnabled {
void BSTArray_RemoveFast_BSTEventSink_CompanionMenuEnabled(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_BSTEventSink_CompanionMenuEnabled

// @f4 0x140a01280
namespace ns_BSTValueEventSource_CompanionMenuEnabled_SetValueIfDifferent {
struct SpinLock
{
    long ownerThread;
    long lockCount;

    void Unlock()
    {
        const long count = lockCount;
        const long remaining = count - 1;
        if (remaining == 0)
        {
            ownerThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&lockCount, 0, count);
        }
        else
        {
            _InterlockedDecrement(&lockCount);
        }
    }
};

void BSSpinLock_Lock(SpinLock* lock, uint32_t spins);

struct LockScope
{
    SpinLock* lock;

    void Enter(SpinLock* target)
    {
        lock = target;
        BSSpinLock_Lock(lock, 0);
    }

    void Leave()
    {
        if (lock)
            lock->Unlock();
    }
};

struct CachedByte
{
    const void* dispatch;
    uint8_t value;
    bool initialized;
    SpinLock lock;

    bool BSTValueEventSource_CompanionMenuEnabled_SetValueIfDifferent(const uint8_t& incoming);
};

void BSTValueEventSource_CompanionMenuEnabled_BroadcastEvent(CachedByte* value);

bool CachedByte::BSTValueEventSource_CompanionMenuEnabled_SetValueIfDifferent(const uint8_t& incoming)
{
    LockScope scope;
    scope.Enter(&lock);
    const uint32_t unchanged = initialized && value == incoming ? 1u : 0u;
    const bool changed = !static_cast<uint8_t>(unchanged);
    if (changed)
    {
        value = incoming;
        if (!initialized)
            initialized = true;
        BSTValueEventSource_CompanionMenuEnabled_BroadcastEvent(this);
    }
    scope.Leave();
    return changed;
}
}   // namespace ns_BSTValueEventSource_CompanionMenuEnabled_SetValueIfDifferent

// @f4 0x142a77550
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CompanionListener {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CompanionListener();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CompanionListener() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CompanionListener);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CompanionListener

// @f4 0x142a77580
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CompanionListener {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CompanionListener()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CompanionListener

// @f4 0x142a77590
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_CompanionListener {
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
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_CompanionListener

// @f4 0x142a775e0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CompanionListener {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CompanionListener;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CompanionListener()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CompanionListener);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CompanionListener

// @f4 0x142a775f0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CompanionListener {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CompanionListener;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CompanionListener()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CompanionListener);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CompanionListener

// @f4 0x142a77600
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_CompanionListener {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_CompanionListener;

void init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_CompanionListener()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_CompanionListener);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_CompanionListener

// @f4 0x142a77610
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CompanionListener {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CompanionListener;

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CompanionListener()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CompanionListener);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CompanionListener

// @f4 0x142a77620
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_CompanionListener {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_CompanionListener;

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_CompanionListener()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_CompanionListener);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_CompanionListener

// @f4 0x142a77630
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_CompanionListener {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_CompanionListener;

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_CompanionListener()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_CompanionListener);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_CompanionListener

// @f4 0x142a77640
namespace ns_init_DEG_15_CompanionListener {
extern float DEG_1_CompanionListener;
extern float real_41700000;
extern float DEG_15_CompanionListener;

void init_DEG_15_CompanionListener()
{
	DEG_15_CompanionListener = real_41700000 * DEG_1_CompanionListener;
}
}   // namespace ns_init_DEG_15_CompanionListener

// @f4 0x142a77660
namespace ns_init_DEG_1_CompanionListener {
extern float DEG_TO_RAD_CompanionListener;
extern float DEG_1_CompanionListener;

void init_DEG_1_CompanionListener()
{
    DEG_1_CompanionListener = DEG_TO_RAD_CompanionListener;
}
}   // namespace ns_init_DEG_1_CompanionListener

// @f4 0x142a77680
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CompanionListener {
extern unsigned char EmptyIdentifierSC_CompanionListener[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CompanionListener()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CompanionListener, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CompanionListener

// @f4 0x142a77690
namespace ns_init_bhkConvert_fBS2HkScaleSC_CompanionListener {
extern float fHk2BSScaleSC_CompanionListener;
extern float fBS2HkScaleSC_CompanionListener;

float init_bhkConvert_fBS2HkScaleSC_CompanionListener()
{
    fBS2HkScaleSC_CompanionListener = 1.0f / fHk2BSScaleSC_CompanionListener;
    return 1.0f / fHk2BSScaleSC_CompanionListener;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CompanionListener

// @f4 0x142a776b0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CompanionListener {
extern float DEG_15_CompanionListener;
extern float fMaxAngleToConsiderForwardC_CompanionListener;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CompanionListener()
{
    fMaxAngleToConsiderForwardC_CompanionListener = DEG_15_CompanionListener;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CompanionListener

// @f4 0x142a776d0
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CompanionListener {
extern float DEG_15_CompanionListener;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_CompanionListener;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CompanionListener()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_CompanionListener = DEG_15_CompanionListener;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CompanionListener

// @f4 0x142a776f0
namespace ns_init_Movement_Constants_fSmallAngleS_CompanionListener {
extern float DEG_1_CompanionListener;
extern float fSmallAngleS_CompanionListener;

void init_Movement_Constants_fSmallAngleS_CompanionListener()
{
    fSmallAngleS_CompanionListener = DEG_1_CompanionListener;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CompanionListener

// @f4 0x142a77710
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CompanionListener {
extern float DEG_1_CompanionListener;
extern float fSmallAngleSpeedS_CompanionListener;

void init_Movement_Constants_fSmallAngleSpeedS_CompanionListener()
{
    fSmallAngleSpeedS_CompanionListener = DEG_1_CompanionListener;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CompanionListener

// @f4 0x142a77730
namespace ns_init_bhkConvert_vBS2HkScaleSC_CompanionListener {
extern float fBS2HkScaleSC_CompanionListener;
extern float vBS2HkScaleSC_CompanionListener;
extern float vBS2HkScaleSC_m128_f32_1_CompanionListener;
extern float vBS2HkScaleSC_m128_f32_2_CompanionListener;

void init_bhkConvert_vBS2HkScaleSC_CompanionListener()
{
	vBS2HkScaleSC_CompanionListener = fBS2HkScaleSC_CompanionListener;
	vBS2HkScaleSC_m128_f32_1_CompanionListener = fBS2HkScaleSC_CompanionListener;
	vBS2HkScaleSC_m128_f32_2_CompanionListener = fBS2HkScaleSC_CompanionListener;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CompanionListener

// @f4 0x142a77760
namespace ns_init_bhkConvert_vHk2BSScaleSC_CompanionListener {
extern float fHk2BSScaleSC_CompanionListener;
extern float vHk2BSScaleSC_CompanionListener;
extern float vHk2BSScaleSC_m128_f32_1_CompanionListener;
extern float vHk2BSScaleSC_m128_f32_2_CompanionListener;

void init_bhkConvert_vHk2BSScaleSC_CompanionListener()
{
    const float component = fHk2BSScaleSC_CompanionListener;
    vHk2BSScaleSC_CompanionListener = component;
    vHk2BSScaleSC_m128_f32_1_CompanionListener = component;
    vHk2BSScaleSC_m128_f32_2_CompanionListener = component;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CompanionListener

// @f4 0x142bc7a30
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CompanionListener {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CompanionListener

// @f4 0x142bc7a90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CompanionListener {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CompanionListener()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CompanionListener

// @f4 0x142bc7aa0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CompanionListener {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CompanionListener()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CompanionListener

// @f4 0x142bc7ab0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_CompanionListener {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_CompanionListener()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_CompanionListener

// @f4 0x142bc7ac0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CompanionListener {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CompanionListener()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CompanionListener

// @f4 0x142bc7ad0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_CompanionListener {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_CompanionListener()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_CompanionListener

// @f4 0x142bc7ae0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_CompanionListener {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_CompanionListener()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_CompanionListener
