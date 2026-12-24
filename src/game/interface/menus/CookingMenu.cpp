// Functions of game/interface/menus/CookingMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <memory>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include <cstdint>
#include "BSFixedString.h"

// @f4 0x140b10bd0
namespace ns_CookingMenu_lambda_3917b636_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool CookingMenu_lambda_3917b636_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_CookingMenu_lambda_3917b636_operator_call

// @f4 0x140b10c20
namespace ns_CookingMenu_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CookingMenu_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_CookingMenu_lambda_4b841932_operator_call

// @f4 0x140b10c70
namespace ns_CookingMenu_ctor {
class __declspec(novtable) SWFToCodeFunctionHandler
{
public:
    virtual void Dummy0();
    uint64_t field08;
};

class __declspec(novtable) BSInputEventUser
{
public:
    virtual void Dummy1();
    uint64_t field18;
};

class GameMenuBase_ExamineMenu_ctor_WorkbenchMenuBase : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    GameMenuBase_ExamineMenu_ctor_WorkbenchMenuBase(uint32_t flag) throw();
    uint8_t pad[0x810 - 0x20];
};

class BSTArrayHeapAllocator_ctor_
{
public:
    BSTArrayHeapAllocator_ctor_() throw();
    void* data;
    uint32_t capacity;
};

class BSTArrayBase_ctor_
{
public:
    BSTArrayBase_ctor_() throw();
    uint32_t size;
};

template <class T>
class Array : public BSTArrayHeapAllocator_ctor_, public BSTArrayBase_ctor_
{
};

class CookingMenu : public GameMenuBase_ExamineMenu_ctor_WorkbenchMenuBase
{
public:
    CookingMenu() throw();
    virtual void Dummy2();

    Array<void*> items;   // 0x810
    uint8_t flags[2];             // 0x828
};

CookingMenu::CookingMenu() throw() : GameMenuBase_ExamineMenu_ctor_WorkbenchMenuBase(1)
{
    flags[0] = 0; flags[1] = 0;
}
}   // namespace ns_CookingMenu_ctor

// @f4 0x140b10d60
namespace ns_CookingMenu_AdvanceMovie {
class NiAVObject;
class ExamineMenu;

struct ExamineMenuVTable {
    void (*precedingSlots[51])();
    NiAVObject* (*getCurrent3D)(const ExamineMenu* menu);
};

class ExamineMenu {
public:
    virtual void AdvanceMovie(float seconds, uint64_t currentTime);

protected:
    NiAVObject* GetCurrent3D() const {
        return (*reinterpret_cast<const ExamineMenuVTable* const*>(this))->getCurrent3D(this);
    }

private:
    unsigned char menuState[0x558 - sizeof(void*)];

protected:
    bool highlightPending;
};

struct AddVatsHighlight {};
extern "C" int BSVisit_TraverseScenegraphGeometries_lambda_d922b752(NiAVObject* root, const AddVatsHighlight& applyHighlight);

class CookingMenu : public ExamineMenu {
protected:
    virtual void AdvanceMovie(float seconds, uint64_t currentTime);
};

// src: PC_PDB_2019 0x140b10d60
void CookingMenu::AdvanceMovie(float seconds, uint64_t currentTime) {
    ExamineMenu::AdvanceMovie(seconds, currentTime);
    if (highlightPending) {
        if (NiAVObject* object = GetCurrent3D()) {
            BSVisit_TraverseScenegraphGeometries_lambda_d922b752(object, AddVatsHighlight());
            highlightPending = false;
        }
    }
}
}   // namespace ns_CookingMenu_AdvanceMovie

// @f4 0x140b10db0
namespace ns_CookingMenu_AttachModToPreview {
extern void ExamineMenu_AttachModToPreview(void* context, unsigned int value);
void CookingMenu_AttachModToPreview(void* context)
{
    ExamineMenu_AttachModToPreview(context, 0);
}
}   // namespace ns_CookingMenu_AttachModToPreview

// @f4 0x140b11000
namespace ns_CookingMenu_BuildPossibleModList {
class CookingMenu;

// src: RTTI (slot 32 of CookingMenu's vtable); the function's name is not known. It does nothing (an empty virtual function).
void CookingMenu_BuildPossibleModList(CookingMenu* object)
{
}
}   // namespace ns_CookingMenu_BuildPossibleModList

// @f4 0x140b11010
namespace ns_CookingMenu_CreateModdedInventoryItem {
struct CraftingEntry {
    void* item;
};

struct CraftingSelection {
    char base[0x18];
    void* context;
    unsigned int status;
};

class CookingMenuView {
public:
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
    virtual CraftingEntry* CurrentEntry();

    char viewData[0x450];
    void* inventory;
    char reserved[0xe8];
    void* selectedItem;
    CraftingSelection* selection;
    char extra[0x2d1];
    bool showSelectedItem;
};

extern void BSTSmartPointer_operator_assign_ExtraDataList_BSTSmartPointerIntrusiveRefCount_TESDataHandler_2(void**, void* inventory);

void CookingMenu_CreateModdedInventoryItem(CookingMenuView* menu)
{
    CraftingEntry* entry = 0;
    if (menu->showSelectedItem)
        entry = menu->CurrentEntry();
    void* item = entry ? entry->item : 0;
    void* inventory = menu->inventory;
    menu->selectedItem = item;
    CraftingSelection* selection = menu->selection;
    if (selection)
        selection->status = 1;
    if (menu->selection)
        BSTSmartPointer_operator_assign_ExtraDataList_BSTSmartPointerIntrusiveRefCount_TESDataHandler_2(&menu->selection->context, inventory);
}
}   // namespace ns_CookingMenu_CreateModdedInventoryItem

// @f4 0x140b11080
namespace ns_CookingMenu_GetIsValidInventoryItem {
class CookingMenu;

bool CookingMenu_GetIsValidInventoryItem(const CookingMenu*)
{
    return false;
}
}   // namespace ns_CookingMenu_GetIsValidInventoryItem

// @f4 0x140b11090
namespace ns_CookingMenu_GetMenuName {
struct Arg;
struct Result;
Result* InterfaceStrings_QCookingMenu(Arg* arg);
void BSFixedString_QString(Result* result);

// Passes what the first helper finds for the argument to the second.
void CookingMenu_GetMenuName(Arg* arg)
{
    BSFixedString_QString(InterfaceStrings_QCookingMenu(arg));
}
}   // namespace ns_CookingMenu_GetMenuName

// @f4 0x140b11290
namespace ns_CookingMenu_RevertToInventoryItem {
// src: reasoned layout from this function: the menu's recipe list (a counter at +0x20, a selection at +0x18)
struct CookingRecipeList {
    uint8_t unk00[0x18];
    uint8_t selection[8];  // 18
    uint32_t count;        // 20
};

void BSTSmartPointer_operator_assign_ExtraDataList_BSTSmartPointerIntrusiveRefCount_TESDataHandler_2(void* selection, void* entry);  // selects the entry
void Inventory3DManager_UnloadInventoryItem(void* list);                    // clears the menu's item list

// src: RTTI (.?AVCookingMenu@@, a GameMenuBase); fields from this function, slot 46 used here
class CookingMenuView {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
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
    virtual void Slot46(int unk);  // slot 46

    uint8_t unk008[0x110 - 0x8];
    uint8_t itemList[0x348];       // 110
    void* unk458;                  // 458
    uint8_t unk460[0x548 - 0x460];
    void* unk548;                  // 548
    CookingRecipeList* recipes;    // 550
    uint8_t unk558[0x829 - 0x558];
    bool unk829;                   // 829
};

void ExamineMenu_UpdateRequiredPartsList(CookingMenuView* menu);  // rebuilds the menu's display

// src: RTTI (slot 43 of CookingMenu's vtable); the function's name is not known. Resets the menu's selection state,
// re-selects the remembered entry, clears and rebuilds the lists, then runs slot 46.
void CookingMenu_RevertToInventoryItem(CookingMenuView* menu)
{
    void* entry = menu->unk458;
    menu->unk548 = 0;
    if (menu->recipes) {
        menu->recipes->count = 0;
    }
    if (menu->recipes) {
        BSTSmartPointer_operator_assign_ExtraDataList_BSTSmartPointerIntrusiveRefCount_TESDataHandler_2(menu->recipes->selection, entry);
    }
    menu->unk829 = false;
    Inventory3DManager_UnloadInventoryItem(menu->itemList);
    ExamineMenu_UpdateRequiredPartsList(menu);
    menu->Slot46(0);
}
}   // namespace ns_CookingMenu_RevertToInventoryItem

// @f4 0x140b11310
namespace ns_CookingMenu_SwitchMod {
void ExamineMenu_SwitchMod(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void CookingMenu_SwitchMod(char* p0)
{
    *reinterpret_cast<uint8_t*>((p0 + 0x829)) = 0x1;
    ExamineMenu_SwitchMod(p0);
}
}   // namespace ns_CookingMenu_SwitchMod

// @f4 0x140b11a30
namespace ns_CookingMenu_FindValidRecipesAndCategories {
// The engine's containers.  src: PC_PDB_2019 (namespace name)
namespace BSContainer {
    // Whether a visit goes on.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum ForEachResult {
        kStop = 0,
        kContinue = 1,
    };
}

class NiAVObject;
class BGSKeyword;
class BGSConstructibleObject;

// A pair of values.  src: PC_PDB_2019 (class name)
template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // Empties the array and frees its block.  src: reasoned
    void clear()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }
};

// The game's data.  src: PC_PDB_2019 (class name); layout src: reasoned (the recipes at +DD0)
class TESDataHandler {
public:
    uint8_t pad000[0xdd0];
    BGSConstructibleObject** recipes;   // +DD0
    uint32_t recipeCapacity;
    uint32_t padDDC;
    uint32_t recipeCount;               // +DE0
};
// The data handler singleton.  src: PC_PDB_2019 (TESDataHandler* pinstanceS)
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

// The lambdas of the cooking menu, written as classes named after their types (lambda types cannot be named).
// src: PC_PDB_2019 (class names)
struct _lambda_49c371bf69c77c63fe419ae457fd7ee7_ {
};
struct _lambda_67c4a64c0d05ee3ddd027b2d81386c2d_ {
};

// ArrayPartitionRecursive<BSTTuple<NiAVObject*,const BGSKeyword*>,_lambda_49c371bf69c77c63fe419ae457fd7ee7_,
// BSTArrayHeapAllocator>  // src: PC_PDB_2019 0x140b12eb0
unsigned int ArrayPartitionRecursive_lambda_49c371bf(BSTArray<BSTTuple<NiAVObject*, const BGSKeyword*>, BSTArrayHeapAllocator>& array,
    _lambda_49c371bf69c77c63fe419ae457fd7ee7_& compare, unsigned int low, unsigned int high);
// ArrayQuickSortRecursive<BSTTuple<NiAVObject*,const BGSKeyword*>,_lambda_49c371bf69c77c63fe419ae457fd7ee7_,
// BSTArrayHeapAllocator>  // src: PC_PDB_2019 0x140b13150
void ArrayQuickSortRecursive_lambda_49c371bf(BSTArray<BSTTuple<NiAVObject*, const BGSKeyword*>, BSTArrayHeapAllocator>& array,
    _lambda_49c371bf69c77c63fe419ae457fd7ee7_& compare, unsigned int low, unsigned int high);
// ArrayPartitionRecursive<BGSConstructibleObject*,_lambda_67c4a64c0d05ee3ddd027b2d81386c2d_,BSTArrayHeapAllocator>
// src: PC_PDB_2019 0x140b12d60
unsigned int ArrayPartitionRecursive_BGSConstructibleObject(BSTArray<BGSConstructibleObject*, BSTArrayHeapAllocator>& array,
    _lambda_67c4a64c0d05ee3ddd027b2d81386c2d_& compare, unsigned int low, unsigned int high);
// ArrayQuickSortRecursive<BGSConstructibleObject*,_lambda_67c4a64c0d05ee3ddd027b2d81386c2d_,BSTArrayHeapAllocator>
// src: PC_PDB_2019 0x140b130c0
void ArrayQuickSortRecursive_BGSConstructibleObject(BSTArray<BGSConstructibleObject*, BSTArrayHeapAllocator>& array,
    _lambda_67c4a64c0d05ee3ddd027b2d81386c2d_& compare, unsigned int low, unsigned int high);

// The first level of a quick sort (the game inlines it).  src: reasoned
inline void ArrayQuickSort(BSTArray<BSTTuple<NiAVObject*, const BGSKeyword*>, BSTArrayHeapAllocator>& array,
    _lambda_49c371bf69c77c63fe419ae457fd7ee7_& compare)
{
    if (array.size > 1) {
        unsigned int high = array.size - 1;
        if (high > 0) {
            unsigned int pivot = ArrayPartitionRecursive_lambda_49c371bf(array, compare, 0, high);
            if (pivot > 0) {
                ArrayQuickSortRecursive_lambda_49c371bf(array, compare, 0, pivot - 1);
            }
            if (pivot < array.size - 1) {
                ArrayQuickSortRecursive_lambda_49c371bf(array, compare, pivot + 1, high);
            }
        }
    }
}
inline void ArrayQuickSort(BSTArray<BGSConstructibleObject*, BSTArrayHeapAllocator>& array,
    _lambda_67c4a64c0d05ee3ddd027b2d81386c2d_& compare)
{
    if (array.size > 1) {
        unsigned int high = array.size - 1;
        if (high > 0) {
            unsigned int pivot = ArrayPartitionRecursive_BGSConstructibleObject(array, compare, 0, high);
            if (pivot > 0) {
                ArrayQuickSortRecursive_BGSConstructibleObject(array, compare, 0, pivot - 1);
            }
            if (pivot < array.size - 1) {
                ArrayQuickSortRecursive_BGSConstructibleObject(array, compare, pivot + 1, high);
            }
        }
    }
}

class CookingMenu;

// The lambda that adds one recipe of the cooking station, written as a class named after its type; its body is out
// of line.  src: PC_PDB_2019 (class name)
struct _lambda_2dae0f163b8e0a6e6b77813aa1a949e3_ {
    CookingMenu* menu;
    BSContainer::ForEachResult operator()(BGSConstructibleObject* recipe) { return CookingMenu_lambda_2dae0f16_operator_call(recipe); }
    // _lambda_2dae0f163b8e0a6e6b77813aa1a949e3_::operator()  // src: PC_PDB_2019 0x140b11c90
    BSContainer::ForEachResult CookingMenu_lambda_2dae0f16_operator_call(BGSConstructibleObject* recipe);
};

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name and layout)
class ExamineMenu : public IMenu {
public:
    uint8_t pad08[0x438];
    BSTArray<BSTTuple<NiAVObject*, const BGSKeyword*>, BSTArrayHeapAllocator> SlotObjects;   // +440
    uint8_t pad458[0x3b8];
};

// The cooking menu.  src: PC_PDB_2019 (class name and layout)
class CookingMenu : public ExamineMenu {
protected:
    // src: PC_PDB_2019 (bound name)
    void FindValidRecipesAndCategories();

public:
    BSTArray<BGSConstructibleObject*, BSTArrayHeapAllocator> AvailableRecipes;   // +810
};

// Collects the recipes this cooking station can make and their categories, then sorts both lists.
// src: PC_PDB_2019 0x140b11a30
void CookingMenu::FindValidRecipesAndCategories()
{
    AvailableRecipes.clear();
    SlotObjects.clear();
    {
        _lambda_2dae0f163b8e0a6e6b77813aa1a949e3_ collect = { this };
        BGSConstructibleObject** it = BSTSingletonSDMBase_pinstanceS_TESDataHandler->recipeCount == 0 ? 0 : BSTSingletonSDMBase_pinstanceS_TESDataHandler->recipes;
        BGSConstructibleObject** end =
            BSTSingletonSDMBase_pinstanceS_TESDataHandler->recipeCount == 0 ? 0 : BSTSingletonSDMBase_pinstanceS_TESDataHandler->recipes + BSTSingletonSDMBase_pinstanceS_TESDataHandler->recipeCount;
        for (; it != end; ++it) {
            if (*it && collect(*it) == BSContainer::kStop) {
                break;
            }
        }
    }
    ArrayQuickSort(SlotObjects, _lambda_49c371bf69c77c63fe419ae457fd7ee7_());
    ArrayQuickSort(AvailableRecipes, _lambda_67c4a64c0d05ee3ddd027b2d81386c2d_());
}
}   // namespace ns_CookingMenu_FindValidRecipesAndCategories

// @f4 0x140b11ba0
namespace ns_CookingMenu_lambda_d922b752_operator_call {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char MemoryManager_Instance_uiinitFence[];
__int64 VatsEffectTarget_ctor(__int64, __int64);
void VatsEffectTarget_dtor(__int64);
void VatsEffectControl_Enable(int, int);
void VatsEffectControl_AddTarget(__int64);
__int64 MemoryManager_Allocate(__int64, int, int, int);
void MemoryManager_Deallocate(__int64, __int64, int);
void MemoryManager_UpdateInitState(__int64, __int64);

int CookingMenu_lambda_d922b752_operator_call(__int64 unused, __int64 value)
{
    if (*(int*)MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState((__int64)MemoryManager_Instance_cbuffer, (__int64)MemoryManager_Instance_uiinitFence);
    }
    __int64 ptr = MemoryManager_Allocate((__int64)MemoryManager_Instance_cbuffer, 168, 0, 0);
    if (ptr != 0) {
        ptr = VatsEffectTarget_ctor(ptr, value);
    }
    __int64 ptr2 = ptr;
    if (ptr != 0) {
        _InterlockedIncrement((long*)ptr);
    }
    VatsEffectControl_AddTarget((__int64)&ptr2);
    VatsEffectControl_Enable(0, 0);
    __int64 ptr3 = ptr2;
    if (ptr3 != 0) {
        if (_InterlockedDecrement((long*)ptr3) == 0) {
            VatsEffectTarget_dtor(ptr3);
            if (*(int*)MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState((__int64)MemoryManager_Instance_cbuffer, (__int64)MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate((__int64)MemoryManager_Instance_cbuffer, ptr3, 0);
        }
    }
    return 0;
}
}   // namespace ns_CookingMenu_lambda_d922b752_operator_call

// @f4 0x140b11c90
namespace ns_CookingMenu_lambda_2dae0f16_operator_call {
// src: PC_PDB_2019 0x140b11c90
// CookingMenu.cpp: the predicate that collects a recipe form and its keywords.

class TESObjectREFR;
class TESForm;

extern "C" {
extern void* pPlayer_2;
}

// The form context a condition is evaluated in.
struct ConditionCheckParams {
    ConditionCheckParams(TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef, const TESForm* apForm);

    char pad_0000[0x68];
};

class TESCondition {
public:
    bool IsTrueForAllButFunction(ConditionCheckParams& arParams, unsigned int auiFunction) const;
};

class TESFullName {
public:
    static const char* GetFullName(const TESForm* apForm);
};

typedef struct {
    void* pUnk00;
} lambda_c5bc5cb9f6b409596c335538c40e21a3;

class BGSTypedKeywordValueArray9 {
public:
    void ForEachKeyword(const lambda_c5bc5cb9f6b409596c335538c40e21a3& arFunctor) const;
};

class TESForm {
public:
    char pad_0000[0x58];
    TESCondition condition;
    char pad_0059[0x07];
    TESForm* pUnk060;
    void* pUnk068;
    char pad_0070[0x08];
    BGSTypedKeywordValueArray9 keywords;
    char pad_0079[0x07];
    int iUnk080;
};

// The interface the menu asks whether a form may be offered.
class IFormFilter {
public:
    virtual bool Unk00();
    virtual bool Accepts(void* apData, unsigned int auiFlags);
};

typedef struct {
    char pad_0000[0x50];
    IFormFilter filter;
} FilterHolder;

// A BSTArray<T>: the heap block and its count, then the element count.
typedef struct {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
} RecipesArray;

class CookingMenu {
public:
    char pad_0000[0x2f8];
    void* pUnk2F8;
    char pad_0300[0x510];
    RecipesArray recipes;
};

// The predicate itself; it is handed each candidate recipe form.
class RecipeFormPredicate {
public:
    int operator()(TESForm* apForm) const;

    CookingMenu* pMenu;
};

int RecipeFormPredicate::operator()(TESForm* apForm) const
{
    if (apForm->iUnk080 == 0)
        return true;

    if (this->pMenu->pUnk2F8) {
        FilterHolder* pHolder = (FilterHolder*)this->pMenu->pUnk2F8;
        if (!pHolder->filter.Accepts(apForm->pUnk068, 0))
            return true;
    }

    TESObjectREFR* pPlayer = (TESObjectREFR*)pPlayer_2;
    ConditionCheckParams params(pPlayer, pPlayer, 0);
    if (!apForm->condition.IsTrueForAllButFunction(params, 0x11c0))
        return true;

    TESForm* pNameForm = apForm->pUnk060;
    if (!pNameForm)
        return true;
    const char* pName = TESFullName::GetFullName(pNameForm);
    if (!pName || !pName[0])
        return true;

    RecipesArray* pRecipes = &this->pMenu->recipes;
    unsigned int capacity = pRecipes->alloc.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&pRecipes->alloc);
    unsigned int idx = pRecipes->base.AddUninitialized(functor, capacity, sizeof(TESForm*));
    if (idx != 0xffffffff) {
        TESForm** ppSlot = (TESForm**)pRecipes->alloc.data + idx;
        if (ppSlot)
            *ppSlot = apForm;
    }

    TESForm* pTarget = apForm;
    lambda_c5bc5cb9f6b409596c335538c40e21a3 keywordFunctor;
    keywordFunctor.pUnk00 = (void*)this;
    pTarget->keywords.ForEachKeyword(keywordFunctor);
    return true;
}
}   // namespace ns_CookingMenu_lambda_2dae0f16_operator_call

// @f4 0x140b11dc0
namespace ns_CookingMenu_lambda_49c371bf_operator_call {
char* BGSKeyword_GetDisplayName(char*);
extern void* imp_stricmp;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void CookingMenu_lambda_49c371bf_operator_call(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>((arg2 + 0x8));
    char* result2 = BGSKeyword_GetDisplayName(value1);
    char* value3 = *reinterpret_cast<char**>((arg1 + 0x8));
    char* result4 = BGSKeyword_GetDisplayName(value3);
    reinterpret_cast<void (*)(char*, char*)>(imp_stricmp)(result4, result2);
}
}   // namespace ns_CookingMenu_lambda_49c371bf_operator_call

// @f4 0x140b11e00
namespace ns_CookingMenu_lambda_49c371bf_helper_func_cdecl {
char* BGSKeyword_GetDisplayName(char*);
extern void* imp_stricmp;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void CookingMenu_lambda_49c371bf_helper_func_cdecl(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg1 + 0x8));
    char* result2 = BGSKeyword_GetDisplayName(value1);
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x8));
    char* result4 = BGSKeyword_GetDisplayName(value3);
    reinterpret_cast<void (*)(char*, char*)>(imp_stricmp)(result4, result2);
}
}   // namespace ns_CookingMenu_lambda_49c371bf_helper_func_cdecl

// @f4 0x140b11e50
namespace ns_CookingMenu_lambda_67c4a64c_operator_call {
struct NameSource;
const char* TESFullName_GetFullName_TESForm(NameSource* source);

struct Named {
    uint8_t pad00[0x60];
    NameSource* source;   // 0x60
};

inline const char* NameOf(const Named* item)
{
    return item ? TESFullName_GetFullName_TESForm(item->source) : 0;
}

struct NameCompare {
    int CookingMenu_lambda_67c4a64c_operator_call(const Named* a, const Named* b) const;
};

int NameCompare::CookingMenu_lambda_67c4a64c_operator_call(const Named* a, const Named* b) const
{
    const char* nameA = NameOf(a);
    const char* nameB = NameOf(b);
    int result = 0;
    if (nameA && nameB)
        result = _stricmp(nameA, nameB);
    return result;
}
}   // namespace ns_CookingMenu_lambda_67c4a64c_operator_call

// @f4 0x140b11ec0
namespace ns_CookingMenu_lambda_67c4a64c_helper_func_cdecl {
class TESForm;

class TESFullName
{
public:
	static const char* GetFullName(const TESForm* apForm);
};

struct CookingMenuEntry
{
	char pad00[0x60];
	TESForm* pForm;
};

// src: PC_PDB_2019 0x140b11ec0 (Game/Interface/Menus/CookingMenu.cpp); sorts recipes by display name
int CookingMenu_lambda_67c4a64c_helper_func_cdecl(const CookingMenuEntry* apObj1, const CookingMenuEntry* apObj2)
{
	const char* pName1 = apObj1 ? TESFullName::GetFullName(apObj1->pForm) : 0;
	const char* pName2 = apObj2 ? TESFullName::GetFullName(apObj2->pForm) : 0;
	return (pName1 && pName2) ? _stricmp(pName1, pName2) : 0;
}
}   // namespace ns_CookingMenu_lambda_67c4a64c_helper_func_cdecl

// @f4 0x140b11f50
namespace ns_CookingMenu_lambda_c5bc5cb9_operator_call {
void AddUnique_BSTTuple_NiAVObject_BGSKeyword_BSTArrayHeapAllocator(char*, void*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t CookingMenu_lambda_c5bc5cb9_operator_call(char* arg0, char* arg1)
{
    struct Local20 {
        uint64_t f0;
        char* f8;
    };
    Local20 out1;
    char* value1 = *reinterpret_cast<char**>(arg0);
    out1.f8 = arg1;
    char* value2 = *reinterpret_cast<char**>(value1);
    out1.f0 = 0x0;
    AddUnique_BSTTuple_NiAVObject_BGSKeyword_BSTArrayHeapAllocator((value2 + 0x440), &out1);
    return 1;
}
}   // namespace ns_CookingMenu_lambda_c5bc5cb9_operator_call

// @f4 0x140b12070
namespace ns_CookingMenu_lambda_139aa64f_operator_call {
class TESForm;

// src: PC_PDB_2019 (TESFullName::GetFullName)
class TESFullName
{
public:
    static const char* GetFullName(const TESForm* apForm);
};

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
        const T* operator->() const { return pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

// An entry with its value at 0x08 (16 bytes).
struct ValueEntry
{
    void* pData;
    unsigned int uiValue;   // 0x08
};

// The sorted item: its form, and its entries at 0x18.
struct SortedItem
{
    TESForm* pForm;                    // 0x00
    char cData08[0x18 - 0x08];
    BSTArray<ValueEntry> kEntries;     // 0x18
};

class lambda_139aa64f2301610636e3611088f8e106
{
public:
    int operator()(const SortedItem& arObj1, const SortedItem& arObj2) const;
};

// The lambda in CookingMenu.cpp that orders the entries by their highest value, then by name.
// src: PC_PDB_2019 0x140b12070
int lambda_139aa64f2301610636e3611088f8e106::operator()(const SortedItem& arObj1, const SortedItem& arObj2) const
{
    int iResult = 0;
    unsigned int uiLeft = 0;
    unsigned int uiRight = 0;
    for (BSTArray<ValueEntry>::const_iterator it = arObj1.kEntries.begin(), itEnd = arObj1.kEntries.end(); it != itEnd; ++it)
    {
        const unsigned int uiValue = it->uiValue;
        uiLeft = uiLeft > uiValue ? uiLeft : uiValue;
    }
    for (BSTArray<ValueEntry>::const_iterator it = arObj2.kEntries.begin(), itEnd = arObj2.kEntries.end(); it != itEnd; ++it)
    {
        const unsigned int uiValue = it->uiValue;
        uiRight = uiRight > uiValue ? uiRight : uiValue;
    }
    if (uiLeft < uiRight)
        return -1;
    iResult = uiLeft > uiRight;
    if (iResult == 0)
        return _stricmp(TESFullName::GetFullName(arObj1.pForm), TESFullName::GetFullName(arObj2.pForm));
    return iResult;
}
}   // namespace ns_CookingMenu_lambda_139aa64f_operator_call

// @f4 0x140b12780
namespace ns_CookingMenu_lambda_b31106ee_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool CookingMenu_lambda_b31106ee_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_CookingMenu_lambda_b31106ee_operator_call

// @f4 0x140b12800
namespace ns_CookingMenu_lambda_3b0d8ec1_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool CookingMenu_lambda_3b0d8ec1_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_CookingMenu_lambda_3b0d8ec1_operator_call

// @f4 0x140b12880
namespace ns_CookingMenu_lambda_2e70fc3d_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool CookingMenu_lambda_2e70fc3d_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_NiTexture(&BSTSingletonSDMBase_pinstanceS_BSTextureDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_CookingMenu_lambda_2e70fc3d_operator_call

// @f4 0x140b12900
namespace ns_CookingMenu_lambda_394636be_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool CookingMenu_lambda_394636be_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSShaderData(&BSTSingletonSDMBase_pinstanceS_BSMaterialDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_CookingMenu_lambda_394636be_operator_call

// @f4 0x140b12980
namespace ns_CookingMenu_lambda_11b999de_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool CookingMenu_lambda_11b999de_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_CookingMenu_lambda_11b999de_operator_call

// @f4 0x140b12a10
namespace ns_CookingMenu_lambda_86aa905d_operator_call {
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
bool CookingMenu_lambda_86aa905d_operator_call(void* context, Entry** item)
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
}   // namespace ns_CookingMenu_lambda_86aa905d_operator_call

// @f4 0x140b12a60
namespace ns_CookingMenu_lambda_86aa905d_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CookingMenu_lambda_86aa905d_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_CookingMenu_lambda_86aa905d_helper_func_cdecl

// @f4 0x140b12ac0
namespace ns_CookingMenu_lambda_2cedf3b0_operator_call {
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
bool CookingMenu_lambda_2cedf3b0_operator_call(void* context, Entry** item)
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
}   // namespace ns_CookingMenu_lambda_2cedf3b0_operator_call

// @f4 0x140b12b10
namespace ns_CookingMenu_lambda_2cedf3b0_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CookingMenu_lambda_2cedf3b0_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_CookingMenu_lambda_2cedf3b0_helper_func_cdecl

// @f4 0x140b12b70
namespace ns_CookingMenu_lambda_ada9743e_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool CookingMenu_lambda_ada9743e_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, handle);
    return true;
}
}   // namespace ns_CookingMenu_lambda_ada9743e_operator_call

// @f4 0x140b12b90
namespace ns_CookingMenu_lambda_ada9743e_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool CookingMenu_lambda_ada9743e_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, sink);
    return true;
}
}   // namespace ns_CookingMenu_lambda_ada9743e_helper_func_cdecl

// @f4 0x140b12bc0
namespace ns_CookingMenu_lambda_88f9193e_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool CookingMenu_lambda_88f9193e_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, handle);
    return true;
}
}   // namespace ns_CookingMenu_lambda_88f9193e_operator_call

// @f4 0x140b12be0
namespace ns_CookingMenu_lambda_88f9193e_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool CookingMenu_lambda_88f9193e_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, sink);
    return true;
}
}   // namespace ns_CookingMenu_lambda_88f9193e_helper_func_cdecl

// @f4 0x140b12c30
namespace ns_CookingMenu_lambda_3ee5db9e_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CookingMenu_lambda_3ee5db9e_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_CookingMenu_lambda_3ee5db9e_operator_call

// @f4 0x140b12c50
namespace ns_CookingMenu_lambda_3ee5db9e_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool CookingMenu_lambda_3ee5db9e_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, sink);
    return true;
}
}   // namespace ns_CookingMenu_lambda_3ee5db9e_helper_func_cdecl

// @f4 0x140b12ca0
namespace ns_AddUnique_BSTTuple_NiAVObject_BGSKeyword_BSTArrayHeapAllocator {
// src: PC_PDB_2019 0x140b12ca0

class NiAVObject;
class BGSKeyword;

template <class T, class U>
struct BSTTuple
{
    T first;
    U second;
};

template <class T, class U>
bool operator==(BSTTuple<T, U> const& lhs, BSTTuple<T, U> const& rhs)
{
    return lhs.first == rhs.first && lhs.second == rhs.second;
}

template <class T, class Allocator>
class BSTArray
{
public:
    Allocator allocator;    // 0x00
    BSTArrayBase base;      // 0x10
};

typedef BSTTuple<NiAVObject*, BGSKeyword const*> KeywordPair;
typedef BSTArray<KeywordPair, BSTArrayHeapAllocator> KeywordPairArray;

template <class T, class Allocator>
uint32_t FindIndex(BSTArray<T, Allocator> const& arArray, T const& arValue)
{
    uint32_t index = uint32_t(-1);
    for (uint32_t i = 0; i < arArray.base.size && index == uint32_t(-1); ++i)
    {
        if (static_cast<T*>(arArray.allocator.data)[i] == arValue)
            index = i;
    }
    return index;
}

template <class T, class Allocator>
uint32_t AppendValue(BSTArray<T, Allocator>& arArray, T const& arValue)
{
    BSTArrayAllocatorFunctor<Allocator> allocator(&arArray.allocator);
    uint32_t index = arArray.base.AddUninitialized(allocator, arArray.allocator.capacity, sizeof(T));
    if (index != uint32_t(-1))
    {
        T* pEntry = static_cast<T*>(arArray.allocator.data) + index;
        if (pEntry)
        {
            pEntry->first = arValue.first;
            pEntry->second = arValue.second;
        }
    }
    return index;
}

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, T const& arValue)
{
    uint32_t index = FindIndex(arArray, arValue);
    if (index == uint32_t(-1))
        index = AppendValue(arArray, arValue);
    return index;
}

template unsigned int AddUnique<KeywordPair, BSTArrayHeapAllocator>(
    KeywordPairArray& arArray, KeywordPair const& arValue);
}   // namespace ns_AddUnique_BSTTuple_NiAVObject_BGSKeyword_BSTArrayHeapAllocator

// @f4 0x140b12d60
namespace ns_ArrayPartitionRecursive_BGSConstructibleObject {
// src: PC_PDB_2019 0x140b12d60

class TESForm;

class TESFullName {
public:
	static const char* GetFullName(const TESForm* apForm);
};

class BGSConstructibleObject {
public:
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	void* unk58;
	TESForm* pCreatedItem;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	T& operator[](uint32_t aiIndex) { T* pData = static_cast<T*>(Allocator::data); return pData[aiIndex]; }
};

struct ConstructibleNameFunctor {
	static const char* GetName(const BGSConstructibleObject* apObject)
	{
		if (apObject) {
			const TESForm* pForm = apObject->pCreatedItem;
			return TESFullName::GetFullName(pForm);
		}
		return 0;
	}

	int operator()(BGSConstructibleObject* apLeft, BGSConstructibleObject* apRight) const
	{
		const char* pcLeft = GetName(apLeft);
		const char* pcRight = GetName(apRight);
		if (pcLeft && pcRight)
			return _stricmp(pcLeft, pcRight);
		return 0;
	}
};

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
	unsigned int uiLow = aiLowIndex;
	unsigned int uiHigh = aiHighIndex;
	T& kPivot = arArray[aiLowIndex];

	while (uiLow < uiHigh) {
		while (uiLow < uiHigh && arFunctor(arArray[uiHigh], kPivot) > 0)
			--uiHigh;
		while (uiLow < uiHigh && arFunctor(arArray[uiLow], kPivot) <= 0)
			++uiLow;
		if (uiLow < uiHigh) {
			T& kLeft = arArray[uiLow];
			T& kRight = arArray[uiHigh];
			T kTemp = kLeft;
			kLeft = kRight;
			kRight = kTemp;
		}
	}
	T& kFirst = arArray[aiLowIndex];
	T& kLast = arArray[uiHigh];
	T kTemp = kFirst;
	kFirst = kLast;
	kLast = kTemp;
	return uiHigh;
}

template unsigned int ArrayPartitionRecursive<BGSConstructibleObject*, ConstructibleNameFunctor, BSTArrayHeapAllocator>(BSTArray<BGSConstructibleObject*, BSTArrayHeapAllocator>&, const ConstructibleNameFunctor&, unsigned int, unsigned int);
}   // namespace ns_ArrayPartitionRecursive_BGSConstructibleObject

// @f4 0x140b12eb0
namespace ns_ArrayPartitionRecursive_lambda_49c371bf {
// src: PC_PDB_2019 0x140b12eb0

class NiAVObject;

class BGSKeyword {
public:
	const char* GetDisplayName() const;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	T& operator[](uint32_t aiIndex) { T* pData = static_cast<T*>(Allocator::data); return pData[aiIndex]; }
};

template <class T1, class T2>
struct BSTTuple {
	T1 first;
	T2 second;
};

namespace BSTArrayInternal {
	void SwapElements(void* apFirst, void* apSecond, void* apTemp, uint32_t aiSize);
}

struct KeywordNameFunctor {
	int operator()(const BSTTuple<NiAVObject*, const BGSKeyword*>& arLeft, const BSTTuple<NiAVObject*, const BGSKeyword*>& arRight) const
	{
		return _stricmp(arLeft.second->GetDisplayName(), arRight.second->GetDisplayName());
	}
};

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
	unsigned int uiLow = aiLowIndex;
	unsigned int uiHigh = aiHighIndex;
	T kTemp;
	T& kPivot = arArray[aiLowIndex];

	while (uiLow < uiHigh) {
		while (uiLow < uiHigh && arFunctor(arArray[uiHigh], kPivot) > 0)
			--uiHigh;
		while (uiLow < uiHigh && arFunctor(arArray[uiLow], kPivot) <= 0)
			++uiLow;
		if (uiLow < uiHigh)
			BSTArrayInternal::SwapElements(&arArray[uiLow], &arArray[uiHigh], &kTemp, sizeof(T));
	}
	BSTArrayInternal::SwapElements(&arArray[aiLowIndex], &arArray[uiHigh], &kTemp, sizeof(T));
	return uiHigh;
}

template unsigned int ArrayPartitionRecursive<BSTTuple<NiAVObject*, const BGSKeyword*>, KeywordNameFunctor, BSTArrayHeapAllocator>(BSTArray<BSTTuple<NiAVObject*, const BGSKeyword*>, BSTArrayHeapAllocator>&, const KeywordNameFunctor&, unsigned int, unsigned int);
}   // namespace ns_ArrayPartitionRecursive_lambda_49c371bf

// @f4 0x140b12fd0
namespace ns_ArrayPartitionRecursive_lambda_139aa64f {
// addr: 0x140b12fd0
// src: public PC_PDB_2019 0x140b12fd0 symbol name
// ArrayPartitionRecursive<WorkbenchMenuBase::ModChoiceData,<lambda>,BSTArrayHeapAllocator>

namespace BSTArrayInternal
{
    void SwapElements(void* apA, void* apB, void* apTemp, unsigned int auiSize);
}

struct LocalModChoiceData
{
    char data[0x38];
};

struct ModChoiceArray
{
    LocalModChoiceData* pData;
    unsigned int uiCapacity;
    unsigned int uiSize;
};

struct ModChoiceCompare
{
};

int CookingMenu_lambda_139aa64f_operator_call(const ModChoiceCompare* apFunctor, const LocalModChoiceData& arLeft, const LocalModChoiceData& arRight);

unsigned int ArrayPartitionRecursive_lambda_139aa64f(ModChoiceArray& arArray, ModChoiceCompare& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    char temp[0x38];
    unsigned int low = aiLowIndex;
    const LocalModChoiceData& pivot = arArray.pData[aiLowIndex];
    unsigned int high = aiHighIndex;
    while (low < high) {
        while (low < high && CookingMenu_lambda_139aa64f_operator_call(&arFunctor, arArray.pData[high], pivot) > 0) {
            --high;
        }
        while (low < high && CookingMenu_lambda_139aa64f_operator_call(&arFunctor, arArray.pData[low], pivot) <= 0) {
            ++low;
        }
        if (low < high) {
            BSTArrayInternal::SwapElements(&arArray.pData[low], &arArray.pData[high], temp, sizeof(LocalModChoiceData));
        }
    }
    BSTArrayInternal::SwapElements(&arArray.pData[aiLowIndex], &arArray.pData[high], temp, sizeof(LocalModChoiceData));
    return high;
}
}   // namespace ns_ArrayPartitionRecursive_lambda_139aa64f

// @f4 0x140b130c0
namespace ns_ArrayQuickSortRecursive_BGSConstructibleObject {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int ArrayPartitionRecursive_BGSConstructibleObject(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_BGSConstructibleObject(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = ArrayPartitionRecursive_BGSConstructibleObject(range, items, low, high);
        if (split != 0) {
            ArrayQuickSortRecursive_BGSConstructibleObject(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace ns_ArrayQuickSortRecursive_BGSConstructibleObject

// @f4 0x140b13150
namespace ns_ArrayQuickSortRecursive_lambda_49c371bf {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int ArrayPartitionRecursive_lambda_49c371bf(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_lambda_49c371bf(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = ArrayPartitionRecursive_lambda_49c371bf(range, items, low, high);
        if (split != 0) {
            ArrayQuickSortRecursive_lambda_49c371bf(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace ns_ArrayQuickSortRecursive_lambda_49c371bf

// @f4 0x140b131e0
namespace ns_ArrayQuickSortRecursive_lambda_139aa64f {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int ArrayPartitionRecursive_lambda_139aa64f(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_lambda_139aa64f(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = ArrayPartitionRecursive_lambda_139aa64f(range, items, low, high);
        if (split != 0) {
            ArrayQuickSortRecursive_lambda_139aa64f(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace ns_ArrayQuickSortRecursive_lambda_139aa64f

// @f4 0x140b13310
namespace ns_BSTArray_ConstructItems_WorkbenchMenuBase_ModChoiceData {
class TESForm;
class TESBoundObject;
class BGSPerk;
class BGSConstructibleObject;
namespace BGSMod { namespace Attachment { class Mod; } }
namespace BGSTypedFormValuePair { union SharedVal; }
template<class First, class Second> struct BSTTuple;

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class Arg> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, Arg aP0);
};

class WorkbenchMenuBase {
public:
    struct ModChoiceData {
        union {
            BGSMod::Attachment::Mod* mod;
            TESBoundObject* object;
        };
        const BGSConstructibleObject* recipe;
        BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> >* requiredItems;
        BSTArray<BSTTuple<BGSPerk*, unsigned> > requiredPerks;
        unsigned char rank;
        unsigned char index;
    };
};

typedef WorkbenchMenuBase::ModChoiceData ModChoice;
extern ModChoice* WorkbenchMenuBase_ModChoiceData_ctor(ModChoice*, const ModChoice&);

template<> template<>
// src: PC_PDB_2019 0x140b13310
void BSTArray<ModChoice>::ConstructItems<const ModChoice&>(unsigned aiStartIndex, unsigned aiCount, const ModChoice& aP0)
{
    ModChoice* next = static_cast<ModChoice*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next) {
        if (next)
            WorkbenchMenuBase_ModChoiceData_ctor(next, aP0);
    }
}
}   // namespace ns_BSTArray_ConstructItems_WorkbenchMenuBase_ModChoiceData

// @f4 0x140b13360
namespace ns_Find_TutorialEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_TutorialEvent_ArrayEqualFunctor(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TutorialEvent_ArrayEqualFunctor

// @f4 0x140b133b0
namespace ns_Find_BSTEventSink_TutorialEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_TutorialEvent(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TutorialEvent

// @f4 0x140b13400
namespace ns_Find_BSTTuple_NiAVObject_BGSKeyword_ArrayEqualFunctor {
struct PairKey
{
    uint64_t first;
    uint64_t second;
};

struct PairArray
{
    PairKey* data;
    uint64_t unk08;
    uint32_t size;
};

uint32_t Find_BSTTuple_NiAVObject_BGSKeyword_ArrayEqualFunctor(PairArray* array, const PairKey* key, uint32_t startIndex)
{
    uint32_t found = UINT32_MAX;
    uint32_t size = array->size;
    uint32_t index = startIndex;

    if (startIndex < size)
    {
        uint64_t offset = static_cast<uint64_t>(startIndex) << 4;
        do
        {
            if (found != UINT32_MAX)
                break;

            PairKey* data = array->data;
            if (data[index].first == key->first && data[index].second == key->second)
                found = index;

            ++index;
            offset += 0x10;
        } while (index < size);
    }

    return found;
}
}   // namespace ns_Find_BSTTuple_NiAVObject_BGSKeyword_ArrayEqualFunctor

// @f4 0x140b13450
namespace ns_Find_BSTTuple_NiAVObject_BGSKeyword_BSTArray {
struct PairKey {
    void* first;
    void* second;
};

struct PairArray {
    PairKey* items;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t size;
};

uint32_t Find_BSTTuple_NiAVObject_BGSKeyword_BSTArray(PairArray* array, const PairKey* key)
{
    uint32_t found = UINT32_MAX;
    for (uint32_t index = 0; index < array->size && found == UINT32_MAX; ++index)
    {
        if (array->items[index].first == key->first && array->items[index].second == key->second)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_BSTTuple_NiAVObject_BGSKeyword_BSTArray

// @f4 0x140b134a0
namespace ns_BSTArray_ForEach_lambda_a56343be {
struct Pair {
    uint64_t a;
    uint64_t b;
};

struct PairArray {
    Pair* items;
    uint32_t pad8;
    uint32_t padc;
    uint32_t count;
};

int CookingMenu_lambda_a56343be_operator_call(void* self, Pair* p);

int BSTArray_ForEach_lambda_a56343be(PairArray* arr, void* self)
{
    Pair* end = nullptr;
    Pair* it = nullptr;
    if (arr->count != 0) {
        it = arr->items;
        end = it + arr->count;
    }
    int result = 1;
    while (it != end) {
        Pair tmp = *it;
        result = CookingMenu_lambda_a56343be_operator_call(self, &tmp);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_a56343be

// @f4 0x140b13530
namespace ns_BSTArray_ForEach_lambda_df302c8a {
struct Element
{
    uint8_t unknown000[0x38];
};

class Visitor
{
public:
    uint32_t CookingMenu_lambda_df302c8a_operator_call(Element* element);
};

class ElementArray
{
public:
    uint32_t BSTArray_ForEach_lambda_df302c8a(Visitor* visitor);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_ForEach_lambda_df302c8a(Visitor* visitor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = visitor->CookingMenu_lambda_df302c8a_operator_call(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_df302c8a

// @f4 0x140b135c0
namespace ns_TESDataHandler_ForEachFormOfType_lambda_2dae0f16 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int CookingMenu_lambda_2dae0f16_operator_call(void* context, void* item);

void TESDataHandler_ForEachFormOfType_lambda_2dae0f16(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && CookingMenu_lambda_2dae0f16_operator_call(context, item) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_2dae0f16

// @f4 0x140b13720
namespace ns_BGSTypedKeywordValueArray_9_ForEachKeyword_lambda_c5bc5cb9 {
// The vftable of BSTArrayBase::IAllocatorFunctor.
extern char BSTArrayBase_IAllocatorFunctor_vftable[];

class BGSKeyword {
public:
    enum KeywordType : int;
    static BGSKeyword* GetTypedKeywordByIndex(KeywordType type, unsigned short value);
};

class TESForm;

// One element of a typed keyword array: the keyword's value.
typedef unsigned short BGSTypedKeywordValue;

// The typed keyword array being enumerated.  src: PC_PDB_2019 0x140b13720
struct BGSTypedKeywordValueArray9 {
    const BGSTypedKeywordValue* pArray;
    uint32_t uiSize;

    void ForEachKeyword(const struct lambda_c5bc5cb9f6b409596c335538c40e21a3& aFunc) const;
};

// An entry of the collected keyword list.  src: reasoned name
struct KeywordEntry {
    TESForm* form;
    BGSKeyword* keyword;
};

// A heap-allocated array whose element count lives in its BSTArrayBase tail.
struct KeywordArray : BSTArrayHeapAllocator, BSTArrayBase {};

// The object the enumeration feeds.  src: reasoned name
struct CookingTarget {
    char reserved[0x440];
    KeywordArray keywordArray;
};

// The enumeration callback and its captured target.  src: PC_PDB_2019 0x140b13720
struct lambda_c5bc5cb9f6b409596c335538c40e21a3 {
    CookingTarget** target;
};

// src: PC_PDB_2019 0x140b13720
void BGSTypedKeywordValueArray9::ForEachKeyword(const lambda_c5bc5cb9f6b409596c335538c40e21a3& aFunc) const {
    const BGSTypedKeywordValueArray9* self = this;
    for (uint32_t i = 0; i < self->uiSize; ++i) {
        BGSKeyword* keyword = BGSKeyword::GetTypedKeywordByIndex(static_cast<BGSKeyword::KeywordType>(9), self->pArray[i]);

        KeywordArray* array = &(*aFunc.target)->keywordArray;
        void* baseVtable = BSTArrayBase_IAllocatorFunctor_vftable;
        uint32_t count = array->size;
        uint32_t found = static_cast<uint32_t>(-1);
        uint32_t k = 0;
        for (; k < count && found == static_cast<uint32_t>(-1); ++k) {
            KeywordEntry* entry = static_cast<KeywordEntry*>(array->data) + k;
            if (entry->form == nullptr && entry->keyword == keyword)
                found = k;
        }
        if (found == static_cast<uint32_t>(-1)) {
            uint32_t index;
            {
                BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
                index = array->AddUninitialized(allocator, array->capacity, sizeof(KeywordEntry));
                *(void**)(&allocator) = baseVtable;
            }
            if (index != static_cast<uint32_t>(-1)) {
                KeywordEntry* slot = static_cast<KeywordEntry*>(array->data) + index;
                if (slot != nullptr) {
                    slot->form = nullptr;
                    slot->keyword = keyword;
                }
            }
        }
    }
}
}   // namespace ns_BGSTypedKeywordValueArray_9_ForEachKeyword_lambda_c5bc5cb9

// @f4 0x140b13830
namespace ns_IsInArray_TutorialEvent_ArrayEqualFunctor {
struct BSTEventSinkTutorialEvent;  // BSTEventSink<TutorialEvent>

// BSTArray<BSTEventSink<TutorialEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTutorialEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TutorialEvent>*, BSTEventSink<TutorialEvent>*>: tells whether two items are the same.
struct BSTEventSinkTutorialEventEqualFunctor {
    bool operator()(const BSTEventSinkTutorialEvent* a, const BSTEventSinkTutorialEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkTutorialEventPtrArray& array, BSTEventSinkTutorialEvent*& key, BSTEventSinkTutorialEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTutorialEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TutorialEvent_ArrayEqualFunctor

// @f4 0x140b13890
namespace ns_IsInArray_BSTEventSink_TutorialEvent {
struct BSTEventSinkTutorialEvent;  // BSTEventSink<TutorialEvent>

// BSTArray<BSTEventSink<TutorialEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTutorialEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkTutorialEventPtrArray& array, BSTEventSinkTutorialEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTutorialEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TutorialEvent

// @f4 0x140b13900
namespace ns_QuickSort_BGSConstructibleObject_lambda_67c4a64c_BSTArrayHeapAllocator {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_BGSConstructibleObject(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_BGSConstructibleObject(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_BGSConstructibleObject_lambda_67c4a64c_BSTArrayHeapAllocator(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_BGSConstructibleObject(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_BGSConstructibleObject(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_BGSConstructibleObject(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace ns_QuickSort_BGSConstructibleObject_lambda_67c4a64c_BSTArrayHeapAllocator

// @f4 0x140b13980
namespace ns_QuickSort_lambda_49c371bf {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_lambda_49c371bf(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_lambda_49c371bf(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_lambda_49c371bf(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_lambda_49c371bf(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_lambda_49c371bf(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_lambda_49c371bf(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace ns_QuickSort_lambda_49c371bf

// @f4 0x140b13a00
namespace ns_QuickSort_lambda_139aa64f {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_lambda_139aa64f(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_lambda_139aa64f(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_lambda_139aa64f(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_lambda_139aa64f(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_lambda_139aa64f(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_lambda_139aa64f(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace ns_QuickSort_lambda_139aa64f

// @f4 0x140b13a80
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_d922b752 {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf* AsLeaf();
};

struct Node {
    uint8_t unk00[0x128];
    Object** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int CookingMenu_lambda_d922b752_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_d922b752(Object* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf* leaf = object->AsLeaf()) {
            result = CookingMenu_lambda_d922b752_operator_call(visitor, leaf);
        } else if (Node* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_d922b752(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_d922b752

// @f4 0x140b13b40
namespace ns_BSTArray_BGSConstructibleObject_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSConstructibleObject_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSConstructibleObject_BSTArrayHeapAllocator_ctor

// @f4 0x140b13c30
namespace ns_TMenuFactory_CookingMenu_g_pCookingMenuNameA_ctor {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern UIPool BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_CookingMenu_g_pCookingMenuNameA_CreateMenu(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the CookingMenu creator with the UI, creating the UI on first use.  src: STRING "CookingMenu"
Registration* TMenuFactory_CookingMenu_g_pCookingMenuNameA_ctor(Registration* registration, Argument* argument)
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "CookingMenu", TMenuFactory_CookingMenu_g_pCookingMenuNameA_CreateMenu, argument);
    return registration;
}
}   // namespace ns_TMenuFactory_CookingMenu_g_pCookingMenuNameA_ctor

// @f4 0x140b13c90
namespace ns_TutorialEvent_ctor {
void BSFixedString_ctor_2(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* TutorialEvent_ctor(char* p0, void* p1, char* p2)
{
    BSFixedString_ctor_2(p0);
    *reinterpret_cast<char**>((p0 + 0x8)) = p2;
    return p0;
}
}   // namespace ns_TutorialEvent_ctor

// @f4 0x140b13cc0
namespace ns_BSTArray_BGSConstructibleObject_BSTArrayHeapAllocator_dtor {
struct BGSConstructibleObject;  // BGSConstructibleObject
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSConstructibleObject*, BSTArrayHeapAllocator>
struct BGSConstructibleObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSConstructibleObject_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSConstructibleObjectPtrArray::BSTArray_BGSConstructibleObject_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSConstructibleObject_BSTArrayHeapAllocator_dtor

// @f4 0x140b13f30
namespace ns_CookingMenu_scalar_deleting_dtor {
extern "C" void CookingMenu_dtor(void *obj);

struct AllocatorStub
{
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
    virtual void Free(void *block);
};

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *CookingMenu_scalar_deleting_dtor(unsigned int flag);
};

void *ObjectStub::CookingMenu_scalar_deleting_dtor(unsigned int flag)
{
    CookingMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_CookingMenu_scalar_deleting_dtor

// @f4 0x140b13f70
namespace ns_WorkbenchMenuBase_ModChoiceData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void WorkbenchMenuBase_ModChoiceData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* WorkbenchMenuBase_ModChoiceData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    WorkbenchMenuBase_ModChoiceData_dtor(apArg1, apArg2);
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
}   // namespace ns_WorkbenchMenuBase_ModChoiceData_scalar_deleting_dtor

// @f4 0x140b13fd0
namespace ns_BSTArray_BSTEventSink_TutorialEvent_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_TutorialEvent_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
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
}   // namespace ns_BSTArray_BSTEventSink_TutorialEvent_BSTArrayHeapAllocator_Add

// @f4 0x140b14030
namespace ns_BSTArray_BGSConstructibleObject_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BGSConstructibleObject_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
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
}   // namespace ns_BSTArray_BGSConstructibleObject_BSTArrayHeapAllocator_Add

// @f4 0x140b14090
namespace ns_BSTArray_BSTTuple_NiAVObject_BGSKeyword_BSTArrayHeapAllocator_Add_CookingMenu {
// BSTTuple<NiAVObject*,BGSKeyword*>
struct BSTTupleNiAVObjectBGSKeyword {
    BSTTupleNiAVObjectBGSKeyword(const BSTTupleNiAVObjectBGSKeyword& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint64_t value1;
};

// BSTArray<BSTTuple<NiAVObject*,BGSKeyword*>, BSTArrayHeapAllocator>
struct BSTTupleNiAVObjectBGSKeywordArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSTTupleNiAVObjectBGSKeyword& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleNiAVObjectBGSKeywordArray::Add(const BSTTupleNiAVObjectBGSKeyword& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleNiAVObjectBGSKeyword));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleNiAVObjectBGSKeyword*>(data)[index]) BSTTupleNiAVObjectBGSKeyword(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTTuple_NiAVObject_BGSKeyword_BSTArrayHeapAllocator_Add_CookingMenu

// @f4 0x140b14100
namespace ns_BSTArray_WorkbenchMenuBase_ModChoiceData_BSTArrayHeapAllocator_Add {
extern void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern uint32_t BSTArrayBase_AddUninitialized(void* a_base, void* a_functor, uint32_t a_capacity, uint32_t a_elemSize);
extern void WorkbenchMenuBase_ModChoiceData_ctor(void* a_elem, const void* a_src);

struct Functor {
    void* vftable;
    void* m_allocator;
};

struct Array {
    uint8_t* m_o00;
    uint32_t m_o08;
    uint32_t m_o0c;
    uint8_t m_o10[8];
};

uint32_t BSTArray_WorkbenchMenuBase_ModChoiceData_BSTArrayHeapAllocator_Add(Array* a_this, const void* a_src) {
    Functor functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.m_allocator = a_this;
    uint32_t idx = BSTArrayBase_AddUninitialized(a_this->m_o10, &functor, a_this->m_o08, 0x38);
    functor.vftable = &BSTArrayBase_IAllocatorFunctor_vftable;
    if (idx != 0xFFFFFFFF) {
        uint8_t* elem = a_this->m_o00 + (static_cast<uint64_t>(idx) * 0x38);
        if (elem) {
            WorkbenchMenuBase_ModChoiceData_ctor(elem, a_src);
        }
    }
    return idx;
}
}   // namespace ns_BSTArray_WorkbenchMenuBase_ModChoiceData_BSTArrayHeapAllocator_Add

// @f4 0x140b14180
namespace ns_BSTArray_AddUninitialized_TutorialEvent {
struct BSTEventSinkTutorialEvent;  // BSTEventSink<TutorialEvent>

// BSTArray<BSTEventSink<TutorialEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTutorialEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTutorialEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTutorialEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TutorialEvent

// @f4 0x140b141c0
namespace ns_BSTArray_BGSConstructibleObject_BSTArrayHeapAllocator_AddUninitialized {
struct BGSConstructibleObject;  // BGSConstructibleObject

// BSTArray<BGSConstructibleObject*, BSTArrayHeapAllocator>
struct BGSConstructibleObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSConstructibleObjectPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSConstructibleObject*));
}
}   // namespace ns_BSTArray_BGSConstructibleObject_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140b14200
namespace ns_BSTArray_AddUninitialized_NiAVObject_BGSKeyword {
struct BSTTupleNiAVObjectBGSKeyword;  // BSTTuple<NiAVObject*,BGSKeyword*>

// BSTArray<BSTTuple<NiAVObject*,BGSKeyword*>, BSTArrayHeapAllocator>
struct BSTTupleNiAVObjectBGSKeywordArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleNiAVObjectBGSKeywordArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<NiAVObject*,BGSKeyword*>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_NiAVObject_BGSKeyword

// @f4 0x140b14240
namespace ns_BSTArray_AddUninitialized_WorkbenchMenuBase {
struct WorkbenchMenuBase_ModChoiceData;  // WorkbenchMenuBase::ModChoiceData

// BSTArray<WorkbenchMenuBase::ModChoiceData, BSTArrayHeapAllocator>
struct WorkbenchMenuBase_ModChoiceDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t WorkbenchMenuBase_ModChoiceDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 56  /* sizeof(WorkbenchMenuBase::ModChoiceData) */);
}
}   // namespace ns_BSTArray_AddUninitialized_WorkbenchMenuBase

// @f4 0x140b14280
namespace ns_BSTArray_BSTEventSink_TutorialEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkTutorialEvent;  // BSTEventSink<TutorialEvent>

// BSTArray<BSTEventSink<TutorialEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTutorialEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkTutorialEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_TutorialEvent_BSTArrayHeapAllocator_Clear

// @f4 0x140b142b0
namespace ns_BSTArray_BGSConstructibleObject_BSTArrayHeapAllocator_Clear {
struct BGSConstructibleObject;  // BGSConstructibleObject

// BSTArray<BGSConstructibleObject*, BSTArrayHeapAllocator>
struct BGSConstructibleObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSConstructibleObjectPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSConstructibleObject_BSTArrayHeapAllocator_Clear

// @f4 0x140b142e0
namespace ns_BSTArray_BSTTuple_NiAVObject_BGSKeyword_BSTArrayHeapAllocator_Clear {
struct BSTTupleNiAVObjectBGSKeyword;  // BSTTuple<NiAVObject*,BGSKeyword*>

// BSTArray<BSTTuple<NiAVObject*,BGSKeyword*>, BSTArrayHeapAllocator>
struct BSTTupleNiAVObjectBGSKeywordArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleNiAVObjectBGSKeywordArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTTuple_NiAVObject_BGSKeyword_BSTArrayHeapAllocator_Clear

// @f4 0x140b14310
namespace ns_BSTArray_WorkbenchMenuBase_ModChoiceData_BSTArrayHeapAllocator_Clear {
extern "C" void WorkbenchMenuBase_ModChoiceData_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t v6;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_WorkbenchMenuBase_ModChoiceData_BSTArrayHeapAllocator_Clear(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                WorkbenchMenuBase_ModChoiceData_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace ns_BSTArray_WorkbenchMenuBase_ModChoiceData_BSTArrayHeapAllocator_Clear

// @f4 0x140b14480
namespace ns_BSTArray_DestructItems_WorkbenchMenuBase {
// The same machine code as BSTArray<BSPathingStart,BSTArrayHeapAllocator>::DestructItems(uint,uint) (0x1411f5480); the declarations below are named after that copy's types.

// BSPathingStart (56 bytes)
struct BSPathingStart {
    // BSPathingStart::~BSPathingStart  // src: modding community (Buffout 4 PDB)
    void WorkbenchMenuBase_ModChoiceData_dtor();

    uint8_t bytes[56];
};

// BSTArray<BSPathingStart, BSTArrayHeapAllocator>
struct BSPathingStartArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_DestructItems_WorkbenchMenuBase(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void BSPathingStartArray::BSTArray_DestructItems_WorkbenchMenuBase(uint32_t start, uint32_t count)
{
    BSPathingStart* item = &static_cast<BSPathingStart*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        item->WorkbenchMenuBase_ModChoiceData_dtor();
        ++item;
    }
}
}   // namespace ns_BSTArray_DestructItems_WorkbenchMenuBase

// @f4 0x140b144c0
namespace ns_ExamineMenu_HandleEvent_MouseMoveEvent {
struct Base {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void target();
};
struct Obj {
    char m_pad_0[0x100];
    Base m_base;
};

void ExamineMenu_HandleEvent(Obj* self) { self->m_base.target(); }
}   // namespace ns_ExamineMenu_HandleEvent_MouseMoveEvent

// @f4 0x140b144d0
namespace ns_WorkbenchMenuBase_HandleEvent_MouseMoveEvent {
struct Base {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void target();
};
struct Obj {
    char m_pad_0[0x100];
    Base m_base;
};

void WorkbenchMenuBase_HandleEvent_MouseMoveEvent(Obj* self) { self->m_base.target(); }
}   // namespace ns_WorkbenchMenuBase_HandleEvent_MouseMoveEvent

// @f4 0x140b144e0
namespace ns_BSTArray_BSTEventSink_TutorialEvent_BSTArrayHeapAllocator_MoveItems {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTArray_BSTEventSink_TutorialEvent_BSTArrayHeapAllocator_MoveItems(CharPtrArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(char*));
}
}   // namespace ns_BSTArray_BSTEventSink_TutorialEvent_BSTArrayHeapAllocator_MoveItems

// @f4 0x140b14510
namespace ns_BSTEventSource_TutorialEvent_Notify {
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

    void BSTEventSource_TutorialEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_TutorialEvent_Notify(const UnknownEvent* event)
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
}   // namespace ns_BSTEventSource_TutorialEvent_Notify

// @f4 0x140b14820
namespace ns_ExamineMenu_QIgnoreRank {
class CookingMenu;

bool ExamineMenu_QIgnoreRank(const CookingMenu*)
{
    return false;
}
}   // namespace ns_ExamineMenu_QIgnoreRank

// @f4 0x140b14830
namespace ns_WorkbenchMenuBase_QWorkbenchRef {
struct Obj {
    char m_pad_0x0[0x2f8];
    void* m_value;
};

void* WorkbenchMenuBase_QWorkbenchRef(Obj* self) { return self->m_value; }
}   // namespace ns_WorkbenchMenuBase_QWorkbenchRef

// @f4 0x140b14840
namespace ns_ExamineMenu_QueueItemHighlight {
// src: REASONED sets the field to the observed constant.
void SetByteAt558To1(uint8_t* fields) {
    fields[1368] = 0x1;
}
}   // namespace ns_ExamineMenu_QueueItemHighlight

// @f4 0x140b14850
namespace ns_BSTArray_BSTEventSink_TutorialEvent_BSTArrayHeapAllocator_RemoveFast {
void BSTArray_BSTEventSink_TutorialEvent_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t first, uint32_t count)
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
}   // namespace ns_BSTArray_BSTEventSink_TutorialEvent_BSTArrayHeapAllocator_RemoveFast

// @f4 0x140b148e0
namespace ns_ExamineMenu_ShouldInitToFirstMod {
class CookingMenu;

bool ExamineMenu_ShouldInitToFirstMod(const CookingMenu*)
{
    return true;
}
}   // namespace ns_ExamineMenu_ShouldInitToFirstMod

// @f4 0x140b148f0
namespace ns_BSTArray_BGSConstructibleObject_BSTArrayHeapAllocator_Swap {
// name: copy of 0x1401e1040 (name_review): distinct name

// src: reasoned name (swaps two elements of a pointer array held by a container)
void SwapPointerArraySlots(void* container, uint32_t indexA, uint32_t indexB)
{
    void** items = *static_cast<void***>(container);
    void** slotA = &items[indexA];
    void** slotB = &items[indexB];
    void* a = *slotA;
    void* b = *slotB;
    *slotA = b;
    *slotB = a;
}
}   // namespace ns_BSTArray_BGSConstructibleObject_BSTArrayHeapAllocator_Swap

// @f4 0x140b14910
namespace ns_BSTArray_BSTTuple_NiAVObject_BGSKeyword_BSTArrayHeapAllocator_Swap {
struct Record16 {
    uint8_t unknown000[0x10];
};

struct RecordArray {
    Record16* elements;
};

void BSTArrayInternal_SwapElements(Record16* first, Record16* second, Record16* result, uint64_t size);

void BSTArray_BSTTuple_NiAVObject_BGSKeyword_BSTArrayHeapAllocator_Swap(RecordArray* object, uint32_t firstIndex, uint32_t secondIndex)
{
    Record16 result;
    BSTArrayInternal_SwapElements(object->elements + firstIndex, object->elements + secondIndex, &result, sizeof(Record16));
}
}   // namespace ns_BSTArray_BSTTuple_NiAVObject_BGSKeyword_BSTArrayHeapAllocator_Swap

// @f4 0x140b14950
namespace ns_BSTArray_WorkbenchMenuBase_ModChoiceData_BSTArrayHeapAllocator_Swap {
extern "C" void BSTArrayInternal_SwapElements(void* a, void* b, void* temp, uint32_t size);

struct Container
{
    void* m_pData;   // 0x00
};

void BSTArray_WorkbenchMenuBase_ModChoiceData_BSTArrayHeapAllocator_Swap(Container* self, uint32_t a2, uint32_t a3)
{
    char* base = (char*)self->m_pData;
    uint8_t buffer[0x38];
    BSTArrayInternal_SwapElements(base + 0x38 * (int64_t)a2, base + 0x38 * (int64_t)a3, buffer, 0x38);
}
}   // namespace ns_BSTArray_WorkbenchMenuBase_ModChoiceData_BSTArrayHeapAllocator_Swap

// @f4 0x140b149a0
namespace ns_BSTArrayInternal_SwapItems_BSTTuple_NiAVObject_BGSKeyword_16_Swap {
struct Arg;

// The helper's scratch space.  src: reasoned name
struct Scratch {
    void* value;
    void* extra;
};

void BSTArrayInternal_SwapElements(Arg* a, Arg* b, Scratch* scratch, uint32_t count);

// Forwards both arguments with scratch space and a fixed count.
void BSTArrayInternal_SwapItems_BSTTuple_NiAVObject_BGSKeyword_16_Swap(Arg* a, Arg* b)
{
    Scratch scratch;
    BSTArrayInternal_SwapElements(a, b, &scratch, 16);
}
}   // namespace ns_BSTArrayInternal_SwapItems_BSTTuple_NiAVObject_BGSKeyword_16_Swap

// @f4 0x140b149c0
namespace ns_BSTArrayInternal_SwapItems_WorkbenchMenuBase_ModChoiceData_56_Swap {
void BSTArrayInternal_SwapElements(void* target, void* source, void* scratch, uint32_t itemSize);

// Calls BSTArrayInternal_SwapElements for 0x38-byte items with a one-item scratch buffer on the stack.
void BSTArrayInternal_SwapItems_WorkbenchMenuBase_ModChoiceData_56_Swap(void* target, void* source)
{
    char scratch[0x38];
    BSTArrayInternal_SwapElements(target, source, scratch, 0x38);
}
}   // namespace ns_BSTArrayInternal_SwapItems_WorkbenchMenuBase_ModChoiceData_56_Swap

// @f4 0x142a83360
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CookingMenu {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CookingMenu();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CookingMenu() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CookingMenu);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CookingMenu

// @f4 0x142a83390
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CookingMenu {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CookingMenu()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CookingMenu

// @f4 0x142a833a0
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_CookingMenu {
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
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_CookingMenu

// @f4 0x142a833f0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CookingMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CookingMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CookingMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CookingMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CookingMenu

// @f4 0x142a83400
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CookingMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CookingMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CookingMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CookingMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CookingMenu

// @f4 0x142a83410
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_CookingMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_CookingMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_CookingMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_CookingMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_CookingMenu

// @f4 0x142a83420
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_CookingMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_CookingMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_CookingMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_CookingMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_CookingMenu

// @f4 0x142a83430
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_CookingMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_CookingMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_CookingMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_CookingMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_CookingMenu

// @f4 0x142a83440
namespace ns_init_DEG_15_CookingMenu {
extern float DEG_1_CookingMenu;
extern float DEG_15_CookingMenu;

// Derives one global setting from another at startup.
void init_DEG_15_CookingMenu()
{
    DEG_15_CookingMenu = DEG_1_CookingMenu * 15.0f;
}
}   // namespace ns_init_DEG_15_CookingMenu

// @f4 0x142a83460
namespace ns_init_DEG_1_CookingMenu {
extern float DEG_TO_RAD_CookingMenu;
extern float DEG_1_CookingMenu;

void init_DEG_1_CookingMenu()
{
    DEG_1_CookingMenu = DEG_TO_RAD_CookingMenu;
}
}   // namespace ns_init_DEG_1_CookingMenu

// @f4 0x142a83480
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CookingMenu {
extern unsigned char EmptyIdentifierSC_CookingMenu[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CookingMenu()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CookingMenu, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CookingMenu

// @f4 0x142a83490
namespace ns_init_bhkConvert_fBS2HkScaleSC_CookingMenu {
extern float fHk2BSScaleSC_CookingMenu;
extern float fBS2HkScaleSC_CookingMenu;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CookingMenu()
{
    fBS2HkScaleSC_CookingMenu = 1.0f / fHk2BSScaleSC_CookingMenu;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CookingMenu

// @f4 0x142a834b0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CookingMenu {
extern float DEG_15_CookingMenu;
extern float fMaxAngleToConsiderForwardC_CookingMenu;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CookingMenu()
{
    fMaxAngleToConsiderForwardC_CookingMenu = DEG_15_CookingMenu;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CookingMenu

// @f4 0x142a834d0
namespace ns_init_Movement_Constants_fSmallAngleS_CookingMenu {
extern float DEG_1_CookingMenu;
extern float fSmallAngleS_CookingMenu;

void init_Movement_Constants_fSmallAngleS_CookingMenu()
{
    fSmallAngleS_CookingMenu = DEG_1_CookingMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CookingMenu

// @f4 0x142a834f0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CookingMenu {
extern float DEG_1_CookingMenu;
extern float fSmallAngleSpeedS_CookingMenu;

void init_Movement_Constants_fSmallAngleSpeedS_CookingMenu()
{
    fSmallAngleSpeedS_CookingMenu = DEG_1_CookingMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CookingMenu

// @f4 0x142a83510
namespace ns_init_g_CookingMenuFactory {
extern "C" void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern "C" char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
extern "C" void* UI_ctor(void* p);
extern "C" void UI_RegisterMenu(void* p, const char* name, void (*fn)(), int flags);
extern "C" void TMenuFactory_CookingMenu_g_pCookingMenuNameA_CreateMenu();

void init_g_CookingMenuFactory()
{
    void* p = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    if (!p) {
        p = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = p;
    }
    UI_RegisterMenu(p, "CookingMenu", TMenuFactory_CookingMenu_g_pCookingMenuNameA_CreateMenu, 0);
}
}   // namespace ns_init_g_CookingMenuFactory

// @f4 0x142a83550
namespace ns_init_bhkConvert_vBS2HkScaleSC_CookingMenu {
extern float fBS2HkScaleSC_CookingMenu;
extern float vBS2HkScaleSC_CookingMenu;
extern float vBS2HkScaleSC_m128_f32_1_CookingMenu;
extern float vBS2HkScaleSC_m128_f32_2_CookingMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_CookingMenu()
{
    vBS2HkScaleSC_CookingMenu = fBS2HkScaleSC_CookingMenu;
    vBS2HkScaleSC_m128_f32_1_CookingMenu = fBS2HkScaleSC_CookingMenu;
    vBS2HkScaleSC_m128_f32_2_CookingMenu = fBS2HkScaleSC_CookingMenu;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CookingMenu

// @f4 0x142a83580
namespace ns_init_bhkConvert_vHk2BSScaleSC_CookingMenu {
extern float fHk2BSScaleSC_CookingMenu;
extern float vHk2BSScaleSC_CookingMenu;
extern float vHk2BSScaleSC_m128_f32_1_CookingMenu;
extern float vHk2BSScaleSC_m128_f32_2_CookingMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_CookingMenu()
{
    vHk2BSScaleSC_CookingMenu = fHk2BSScaleSC_CookingMenu;
    vHk2BSScaleSC_m128_f32_1_CookingMenu = fHk2BSScaleSC_CookingMenu;
    vHk2BSScaleSC_m128_f32_2_CookingMenu = fHk2BSScaleSC_CookingMenu;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CookingMenu

// @f4 0x142bcbe60
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CookingMenu {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CookingMenu

// @f4 0x142bcbec0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CookingMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CookingMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CookingMenu

// @f4 0x142bcbed0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CookingMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CookingMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CookingMenu

// @f4 0x142bcbee0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_CookingMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_CookingMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_CookingMenu

// @f4 0x142bcbef0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_CookingMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_CookingMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_CookingMenu

// @f4 0x142bcbf00
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_CookingMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_CookingMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_CookingMenu
