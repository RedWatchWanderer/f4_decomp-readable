// Functions of game/interface/menus/VertibirdMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"

// @f4 0x140be9460
namespace ns_lambda_3917b636_operator_call_VertibirdMenu {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_3917b636_operator_call_VertibirdMenu(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper((char*)BSTSingletonSDMBase_pinstanceS_4 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_VertibirdMenu

// @f4 0x140be94b0
namespace ns_lambda_4b841932_operator_call_VertibirdMenu {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_VertibirdMenu(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_4b841932_operator_call_VertibirdMenu

// @f4 0x140be9740
namespace ns_VertibirdMenu_MapCodeObjectFunctions {
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(void* target, const char* name, int argument);

// Calls SWFToCodeFunctionHandler_MapCodeMethodToASFunction on target with the name "Land" and 0.  src: STRING "Land"
void CallLand(void* target)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(target, "Land", 0);
}
}   // namespace ns_VertibirdMenu_MapCodeObjectFunctions

// @f4 0x140be9760
namespace ns_VertibirdMenu_OnBeginFastTravel {
extern void* BSTSingletonSDMBase_pinstanceS_26;
extern void* BSTSingletonSDMBase_pinstanceS_35;

uint8_t UI_GetMenuOpen_BSFixedString(void*, void*);
void* InterfaceStrings_QVertibirdMenu();
void UIMessageQueue_AddMessage(void*, void*, int);

void VertibirdMenu_OnBeginFastTravel()
{
    void* value = BSTSingletonSDMBase_pinstanceS_26;
    if (UI_GetMenuOpen_BSFixedString(value, InterfaceStrings_QVertibirdMenu()) == 0) {
        void* value2 = BSTSingletonSDMBase_pinstanceS_35;
        UIMessageQueue_AddMessage(value2, InterfaceStrings_QVertibirdMenu(), 1);
    }
}
}   // namespace ns_VertibirdMenu_OnBeginFastTravel

// @f4 0x140be97b0
namespace ns_VertibirdMenu_OnEndFastTravel {
extern void* BSTSingletonSDMBase_pinstanceS_35;

void* InterfaceStrings_QVertibirdMenu();
void UIMessageQueue_AddMessage(void*, void*, int);

void VertibirdMenu_OnEndFastTravel()
{
    void* value = BSTSingletonSDMBase_pinstanceS_35;
    UIMessageQueue_AddMessage(value, InterfaceStrings_QVertibirdMenu(), 3);
}
}   // namespace ns_VertibirdMenu_OnEndFastTravel

// @f4 0x140be97f0
namespace ns_lambda_5766844a_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_5766844a_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_lambda_5766844a_operator_call

// @f4 0x140be9820
namespace ns_lambda_7f167b6a_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_7f167b6a_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_lambda_7f167b6a_operator_call

// @f4 0x140be9850
namespace ns_lambda_817ef81d_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* apList, void* apObject, unsigned int auiValue);

bool lambda_817ef81d_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_817ef81d_operator_call

// @f4 0x140be98d0
namespace ns_lambda_ab43bddc_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_ab43bddc_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_ab43bddc_operator_call

// @f4 0x140be9980
namespace ns_lambda_abbd7bd9_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_abbd7bd9_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_abbd7bd9_operator_call

// @f4 0x140be99a0
namespace ns_lambda_abbd7bd9_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_abbd7bd9_helper_func_cdecl(void* object) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, object);
    return true;
}
}   // namespace ns_lambda_abbd7bd9_helper_func_cdecl

// @f4 0x140be99f0
namespace ns_lambda_a0ab6bad_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a0ab6bad_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_a0ab6bad_operator_call

// @f4 0x140be9a40
namespace ns_lambda_a0ab6bad_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a0ab6bad_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_a0ab6bad_helper_func_cdecl

// @f4 0x140be9ac0
namespace ns_lambda_5513b457_operator_call {
// src: modding community (TESForm, formType at 0x1A)
struct TESForm
{
    uint64_t vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* array, TESForm* const& form);

struct FormTypeFilter
{
    const uint8_t* formType;
    void** array;
};

uint32_t lambda_5513b457_operator_call(const FormTypeFilter* filter, TESForm* const& form)
{
    if (form->formType == *filter->formType)
    {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*filter->array, form);
    }
    return 1;
}
}   // namespace ns_lambda_5513b457_operator_call

// @f4 0x140be9b00
namespace ns_lambda_642c3c25_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int lambda_642c3c25_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_lambda_642c3c25_operator_call

// @f4 0x140be9b40
namespace ns_lambda_9f98d7c0_operator_call {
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

uint32_t lambda_9f98d7c0_operator_call(Functor* self, Form** form)
{
    return (*self)(form);
}
}   // namespace ns_lambda_9f98d7c0_operator_call

// @f4 0x140be9b70
namespace ns_TMenuFactory_VertibirdMenu_g_pVertibirdMenuNameA_ctor {
extern unsigned char g_pVertibirdMenuNameA[];
extern void* BSTSingletonSDMBase_pinstanceS_26;
extern unsigned char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer[];

void TMenuFactory_VertibirdMenu_g_pVertibirdMenuNameA_CreateMenu();
void* UI_ctor(void*);
void UI_RegisterMenu(void*, void*, void (*)(), void*);

void* TMenuFactory_VertibirdMenu_g_pVertibirdMenuNameA_ctor(void* object, void* object2)
{
    if (BSTSingletonSDMBase_pinstanceS_26 == 0) {
        BSTSingletonSDMBase_pinstanceS_26 = UI_ctor(BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    }
    UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_26, g_pVertibirdMenuNameA, TMenuFactory_VertibirdMenu_g_pVertibirdMenuNameA_CreateMenu, object2);
    return object;
}
}   // namespace ns_TMenuFactory_VertibirdMenu_g_pVertibirdMenuNameA_ctor

// @f4 0x140be9be0
namespace ns_VertibirdMenu_scalar_deleting_dtor {
// Scaleform memory heap: only its Free slot (vtable +0x60) is used here
struct ScaleformMemoryHeapVtbl {
    void* unk00[12];
    void (*Free)(void* heap, void* memory);
};
struct ScaleformMemoryHeap {
    ScaleformMemoryHeapVtbl* vtbl;
};
// Scaleform::Memory::pGlobalHeap
extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

// VertibirdMenu: a GameMenuBase (vtable at +0) that is also a BSInputEventUser (vtable at +0x10).  src: RTTI
struct VertibirdMenu {
    const void* const* vtable;
    void* unk08;
    const void* const* inputEventUserVtable;
};

// vtables of VertibirdMenu and of its BSInputEventUser subobject (src: RTTI)
extern const void* const VertibirdMenu_vftable[];
extern const void* const VertibirdMenu_vftable_2[];
// GameMenuBase destructor
void GameMenuBase_dtor(VertibirdMenu* menu);

// src: RTTI: scalar deleting destructor of VertibirdMenu (vtable slot 0)
VertibirdMenu* VertibirdMenu_ScalarDeletingDestructor(VertibirdMenu* menu, uint32_t flags)
{
    menu->vtable = VertibirdMenu_vftable;
    menu->inputEventUserVtable = VertibirdMenu_vftable_2;
    GameMenuBase_dtor(menu);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->vtbl->Free(Scaleform_Memory_pGlobalHeap, menu);
    }
    return menu;
}
}   // namespace ns_VertibirdMenu_scalar_deleting_dtor
