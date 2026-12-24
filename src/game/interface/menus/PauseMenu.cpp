// Functions of game/interface/menus/PauseMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include "BSTArray.h"
#include <intrin.h>
#include <windows.h>
#include "MemoryManager.h"
#include <string.h>
#include <stdint.h>
#include "BSSpinLock.h"

// @f4 0x140b80290
namespace ns_PauseMenu_PopulateHelpTopics {
class TESForm;

namespace BSContainer {
    enum ForEachResult {
        kAbort = 0,
        kContinue = 1
    };
}

namespace nsPauseMenu {
    class PopulateHelpFunctor {
    public:
        void* unk00;
        void* unk08;
        uint32_t unk10;

        BSContainer::ForEachResult operator()(TESForm* form);
    };
}

struct FormArray : public BSTArrayHeapAllocator, public BSTArrayBase {
    TESForm** begin() {
        if (size == 0) {
            return nullptr;
        }
        return reinterpret_cast<TESForm**>(data);
    }
    TESForm** end() {
        if (size == 0) {
            return nullptr;
        }
        return reinterpret_cast<TESForm**>(data) + size;
    }
};

struct FormList {
    uint8_t pad00[0x20];
    FormArray forms;
};

class BGSDefaultObjectManager {
public:
    uint8_t pad00[0x20];
    FormList* objects[1];
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

extern void* BSTSingletonSDMBase_pinstanceS_116;
extern "C" bool BSInputDeviceManager_IsGamepadConnected(void*);

struct ArgObj {
    uint64_t pad00;
    uint32_t flags08;
};

struct PauseMenuObj {
    uint8_t pad00[0x40];
    void* unk40;
};

void PauseMenu_PopulateHelpTopics(PauseMenuObj* self, ArgObj* arg) {
    int32_t objIdx = BSInputDeviceManager_IsGamepadConnected(BSTSingletonSDMBase_pinstanceS_116) ? 0xE5 : 0xE4;
    FormList* list = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().objects[objIdx];
    if (list && (arg->flags08 & 0x8F) == 9) {
        nsPauseMenu::PopulateHelpFunctor fn;
        fn.unk00 = self->unk40;
        fn.unk08 = arg;
        fn.unk10 = 0;
        TESForm** it = list->forms.begin();
        TESForm** end = list->forms.end();
        for (; it != end; ++it) {
            if (fn(*it) == BSContainer::kAbort) {
                break;
            }
        }
    }
}
}   // namespace ns_PauseMenu_PopulateHelpTopics

// @f4 0x140b80350
namespace ns_PauseMenu_GetHelpTitle {
namespace Scaleform { namespace GFx {
class Value {
public:
    enum ValueType { VT_String = 0x06 };
    class ObjectInterface {
    public:
        void ObjectRelease(Value* value, void* data) throw();
    };
    bool IsManagedValue() const { return ((uint32_t)Type >> 6) & 1; }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    union ValueUnion { double number; const char* pString; void* pData; } mValue;
    uint64_t DataAux;
};
} }

class BSInputDeviceManager;
extern BSInputDeviceManager* BSTSingletonSDMBase_pinstanceS_116;
bool BSInputDeviceManager_IsGamepadConnected(BSInputDeviceManager* mgr);

class TitleSource {
public:
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3();
    virtual void S4(); virtual void S5(); virtual void S6(); virtual void S7();
    virtual const char* GetTitle();
};

class TESForm {
public:
    char pad00[0x20];
    TitleSource title;
};

class BGSListForm {
public:
    TESForm* GetItemAtFormListIndex(uint32_t auiIndex);
};

class BGSDefaultObjectManager {
public:
    char pad00[0x20];
    BGSListForm* lists[1];
    static BGSDefaultObjectManager& QInstance();
};

template <class T> class BSTSingletonImplicit { public: static T& QInstance(); };

class StartMenuBase { public: char pad[552]; };

class PauseMenu : public StartMenuBase {
protected:
    void GetHelpTitle(uint32_t auiIndex, Scaleform::GFx::Value* apReturnVal);
};

// src: PC_PDB_2019 0x140b80350
void PauseMenu::GetHelpTitle(uint32_t auiIndex, Scaleform::GFx::Value* apReturnVal)
{
    int index = (BSInputDeviceManager_IsGamepadConnected(BSTSingletonSDMBase_pinstanceS_116) ? 1 : 0) + 0xe4;
    BGSListForm* list = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().lists[index];
    if (!list)
        return;
    TESForm* form = list->GetItemAtFormListIndex(auiIndex);
    if (!form)
        return;
    const char* text = form->title.GetTitle();
    if (apReturnVal->IsManagedValue()) {
        apReturnVal->pObjectInterface->ObjectRelease(apReturnVal, apReturnVal->mValue.pData);
        apReturnVal->pObjectInterface = 0;
    }
    apReturnVal->Type = Scaleform::GFx::Value::VT_String;
    apReturnVal->mValue.pString = text;
}
}   // namespace ns_PauseMenu_GetHelpTitle

// @f4 0x140b803f0
namespace ns_PauseMenu_GetHelpText {
struct Movie;
struct Form;
struct ListForm;

struct DefaultObjects
{
    uint8_t pad0[0x20];
    ListForm* items[1];
};

struct PauseMenu
{
    uint8_t pad0[0x40];
    Movie* movie;
    void GetHelpText(unsigned int auiIndex, void* apReturnVal);
};

extern void* BSTSingletonSDMBase_pinstanceS_116;
bool BSInputDeviceManager_IsGamepadConnected(void*);
DefaultObjects* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
Form* BGSListForm_GetItemAtFormListIndex(ListForm*, unsigned int);
void BSFixedString_ctor_void(void*);
unsigned int BGSMessage_GetConvertedDescription(Form*, void*);
const char* BSFixedString_QString(void*);
void UIUtils_CreateManagedString(Movie*, void*, const char*);
void BSFixedString_dtor(void*) throw();

void PauseMenu::GetHelpText(unsigned int auiIndex, void* apReturnVal)
{
    int idx = BSInputDeviceManager_IsGamepadConnected(BSTSingletonSDMBase_pinstanceS_116) ? 0xe5 : 0xe4;
    uint8_t* mgr = (uint8_t*)BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
    ListForm* list = *(ListForm**)(mgr + (int64_t)idx * 8 + 0x20);
    if (list)
    {
        Form* form = BGSListForm_GetItemAtFormListIndex(list, auiIndex);
        if (form)
        {
            void* messtext[1];
            BSFixedString_ctor_void(messtext);
            BGSMessage_GetConvertedDescription(form, messtext);
            Movie* m = movie;
            UIUtils_CreateManagedString(m, apReturnVal, BSFixedString_QString(messtext));
            BSFixedString_dtor(messtext);
        }
    }
}
}   // namespace ns_PauseMenu_GetHelpText

// @f4 0x140b804a0
namespace ns_SetToSurvivalConfirm {
struct RefCounted
{
    virtual void unk00(int flags) = 0;

    long refCount;
};

struct LocalState
{
    uint64_t unk00;
    RefCounted* ref;
};

struct HugeObject;

typedef void (*BigVtableFunc)(HugeObject*, LocalState*);

struct HugeObject
{
    BigVtableFunc* unk00;
};

struct TargetObject
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual bool unk28(bool flag);
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();

    char buffer[0x104];
};

extern "C" HugeObject* pPlayer_2;
extern "C" uint8_t nsPauseMenu_QueueSurvivalForceSave;
extern "C" TargetObject* SettingT_INIPrefSettingCollection_pCollection;

extern "C" void PlayerCharacter_SetDifficultyLevel(HugeObject*, uint32_t, uint32_t, uint8_t);
extern "C" void BGSObjectInstance_ctor_TESForm_TBO_InstanceData(LocalState*, uint32_t, uint32_t);
extern "C" void SettingT_INIPrefSettingCollection_InitCollection();
extern "C" void* InterfaceStrings_QRefreshMenu();
extern "C" void* InterfaceStrings_QPauseMenu();
extern "C" void BSUIMessageData_SendUIStringMessage(void*, uint32_t, void*);

void SetToSurvivalConfirm_char(uint8_t mode)
{
    if (mode == 1)
    {
        PlayerCharacter_SetDifficultyLevel(pPlayer_2, 6, 0, mode);

        LocalState local;
        BGSObjectInstance_ctor_TESForm_TBO_InstanceData(&local, 0, 0);
        pPlayer_2->unk00[0x960 / 8](pPlayer_2, &local);

        RefCounted* ref = local.ref;
        if (ref != 0 && _InterlockedDecrement(&ref->refCount) == 0)
            ref->unk00(1);

        nsPauseMenu_QueueSurvivalForceSave = 1;

        void* firstResult = InterfaceStrings_QRefreshMenu();
        BSUIMessageData_SendUIStringMessage(InterfaceStrings_QPauseMenu(), 0, firstResult);
    }

    SettingT_INIPrefSettingCollection_InitCollection();
    TargetObject* oldObj = SettingT_INIPrefSettingCollection_pCollection;
    SettingT_INIPrefSettingCollection_InitCollection();
    char* source = &oldObj->buffer[0];
    TargetObject* newObj = SettingT_INIPrefSettingCollection_pCollection;

    if (source != 0)
    {
        char* destination = &newObj->buffer[0];
        if (source != destination)
            strcpy_s(destination, 0x104, source);
    }
    else
    {
        newObj->buffer[0] = 0;
    }

    if (!newObj->unk28(true))
        return;

    newObj->unk40();
    return newObj->unk30();
}
}   // namespace ns_SetToSurvivalConfirm

// @f4 0x140b805a0
namespace ns_lambda_e13a1ee2_operator_call {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_e13a1ee2_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation((char*)BSTSingletonSDMBase_pinstanceS_2 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_lambda_e13a1ee2_operator_call

// @f4 0x140b80620
namespace ns_lambda_18b7d32f_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_18b7d32f_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_18b7d32f_operator_call

// @f4 0x140b806a0
namespace ns_lambda_b2b5d316_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_b2b5d316_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_b2b5d316_operator_call

// @f4 0x140b80720
namespace ns_lambda_915b11d6_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_23;
void BSResource_Streamer_RescheduleEntry_TES_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_915b11d6_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_TES_2(BSTSingletonSDMBase_pinstanceS_23 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_915b11d6_operator_call

// @f4 0x140b807a0
namespace ns_lambda_72221f39_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_16;
void BSResource_Streamer_RescheduleEntry_TES(void* apList, void* apObject, unsigned int auiValue);

bool lambda_72221f39_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_TES(BSTSingletonSDMBase_pinstanceS_16 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_72221f39_operator_call

// @f4 0x140b80830
namespace ns_lambda_2bb5805a_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_2bb5805a_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_2bb5805a_operator_call

// @f4 0x140b80850
namespace ns_lambda_2bb5805a_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_2bb5805a_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, sink);
    return true;
}
}   // namespace ns_lambda_2bb5805a_helper_func_cdecl

// @f4 0x140b808a0
namespace ns_lambda_34ce40a1_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_34ce40a1_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_34ce40a1_operator_call

// @f4 0x140b808f0
namespace ns_lambda_34ce40a1_helper_func_cdecl {
// Streamed resource entry; the load state is in bits 28-30 of a word other threads update.
struct ResourceEntry
{
    uint8_t pad00[0xc];
    volatile uint32_t stateFlags;  // 0x0c

    uint32_t GetState() const { return stateFlags & 0x70000000; }
};

struct ResourceQueue;

// Resource manager; its pending queue is at 0x100.
struct ResourceManager
{
    uint8_t pad000[0x100];
    uint8_t pendingQueue[8];  // 0x100
};

extern ResourceManager* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* queue, ResourceEntry* entry);

// Visitor: requeues entries whose state is 1 or 2; always continues.
bool lambda_34ce40a1_helper_func_cdecl(ResourceEntry** entryPointer)
{
    ResourceManager* manager = BSTSingletonSDMBase_pinstanceS;
    ResourceEntry* entry = *entryPointer;
    uint32_t state = entry->GetState();
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager->pendingQueue, entry);
        state = entry->GetState();  // re-read after queuing
    }
    return true;
}
}   // namespace ns_lambda_34ce40a1_helper_func_cdecl

// @f4 0x140b80950
namespace ns_lambda_c2b34ffc_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c2b34ffc_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_c2b34ffc_operator_call

// @f4 0x140b809a0
namespace ns_lambda_c2b34ffc_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c2b34ffc_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_c2b34ffc_helper_func_cdecl

// @f4 0x140b80a00
namespace ns_lambda_b5c3790d_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_23;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool lambda_b5c3790d_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, handle);
    return true;
}
}   // namespace ns_lambda_b5c3790d_operator_call

// @f4 0x140b80a20
namespace ns_lambda_b5c3790d_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_23;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_b5c3790d_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, sink);
    return true;
}
}   // namespace ns_lambda_b5c3790d_helper_func_cdecl

// @f4 0x140b80a50
namespace ns_lambda_213a5019_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_16;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool lambda_213a5019_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_16, handle);
    return true;
}
}   // namespace ns_lambda_213a5019_operator_call

// @f4 0x140b80a70
namespace ns_lambda_213a5019_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_16;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_213a5019_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_16, sink);
    return true;
}
}   // namespace ns_lambda_213a5019_helper_func_cdecl

// @f4 0x140b80c70
namespace ns_BGSListForm_ForEachInList_nsPauseMenu_PopulateHelpFunctor {
struct Entry;
struct Visitor;

uint32_t nsPauseMenu_PopulateHelpFunctor_operator_call(Visitor* visitor, Entry* entry);

struct Owner
{
    void BGSListForm_ForEachInList_nsPauseMenu_PopulateHelpFunctor(Visitor* visitor);

    uint8_t               unk00[0x20];
    BSTArrayHeapAllocator entries;    // 0x20, Entry*
    BSTArrayBase          entryCount; // 0x30
};

// Hands each entry to the visitor in turn, stopping at the first one it rejects.
void Owner::BGSListForm_ForEachInList_nsPauseMenu_PopulateHelpFunctor(Visitor* visitor)
{
    Entry** it = entryCount.size == 0 ? NULL : (Entry**)entries.data;
    Entry** end = entryCount.size == 0 ? NULL : (Entry**)entries.data + entryCount.size;
    for (; it != end; ++it)
    {
        if (!nsPauseMenu_PopulateHelpFunctor_operator_call(visitor, *it))
        {
            break;
        }
    }
}
}   // namespace ns_BGSListForm_ForEachInList_nsPauseMenu_PopulateHelpFunctor

// @f4 0x140b80cf0
namespace ns_BSGFxObject_make_unique_ptr_PauseMenu {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* BSGFxShaderFXTarget_ctor_Scaleform_GFx_Value_char(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_PauseMenu(Holder* target, void* first, void* second)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    target->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor_Scaleform_GFx_Value_char(memory, first, second) : 0));
}
}   // namespace ns_BSGFxObject_make_unique_ptr_PauseMenu

// @f4 0x140b80db0
namespace ns_BSGFxObject_make_unique_ptr_PauseMenu_2 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* BSGFxShaderFXTarget_ctor_Scaleform_GFx_Value_char(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_PauseMenu_2(Holder* target, void* first, void* second)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    target->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor_Scaleform_GFx_Value_char(memory, first, second) : 0));
}
}   // namespace ns_BSGFxObject_make_unique_ptr_PauseMenu_2

// @f4 0x140b80e70
namespace ns_BSGFxObject_make_unique_ptr_PauseMenu_3 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* BSGFxShaderFXTarget_ctor_Scaleform_GFx_Value_char(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_PauseMenu_3(Holder* target, void* first, void* second)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    target->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor_Scaleform_GFx_Value_char(memory, first, second) : 0));
}
}   // namespace ns_BSGFxObject_make_unique_ptr_PauseMenu_3

// @f4 0x140b80f30
namespace ns_BSGFxObject_make_unique_ptr_PauseMenu_4 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* BSGFxShaderFXTarget_ctor_Scaleform_GFx_Value_char(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_PauseMenu_4(Holder* target, void* first, void* second)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    target->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor_Scaleform_GFx_Value_char(memory, first, second) : 0));
}
}   // namespace ns_BSGFxObject_make_unique_ptr_PauseMenu_4

// @f4 0x140b80ff0
namespace ns_BSGFxObject_make_unique_ptr_PauseMenu_5 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* BSGFxShaderFXTarget_ctor_Scaleform_GFx_Value_char(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_PauseMenu_5(Holder* target, void* first, void* second)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    target->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor_Scaleform_GFx_Value_char(memory, first, second) : 0));
}
}   // namespace ns_BSGFxObject_make_unique_ptr_PauseMenu_5

// @f4 0x140b810b0
namespace ns_BSGFxObject_make_unique_ptr_PauseMenu_6 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* BSGFxShaderFXTarget_ctor_Scaleform_GFx_Value_char(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_PauseMenu_6(Holder* target, void* first, void* second)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    target->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor_Scaleform_GFx_Value_char(memory, first, second) : 0));
}
}   // namespace ns_BSGFxObject_make_unique_ptr_PauseMenu_6

// @f4 0x140b81180
namespace ns_TMenuFactory_PauseMenu_g_pPauseMenuNameA_ctor {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* BSTSingletonSDMBase_pinstanceS_26;
extern UIPool BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_PauseMenu_g_pPauseMenuNameA_CreateMenu(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the PauseMenu creator with the UI, creating the UI on first use.  src: STRING "PauseMenu"
Registration* TMenuFactory_PauseMenu_g_pPauseMenuNameA_ctor(Registration* registration, Argument* argument)
{
    if (!BSTSingletonSDMBase_pinstanceS_26)
        BSTSingletonSDMBase_pinstanceS_26 = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_26, "PauseMenu", TMenuFactory_PauseMenu_g_pPauseMenuNameA_CreateMenu, argument);
    return registration;
}
}   // namespace ns_TMenuFactory_PauseMenu_g_pPauseMenuNameA_ctor

// @f4 0x140b81210
namespace ns_BSUIMessageData_ctor {
void BSFixedString_ctor_void(char*);
void UIMessage_ctor_void(char*);
extern char BSUIMessageData_vftable[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* BSUIMessageData_ctor(char* arg0)
{
    UIMessage_ctor_void(arg0);
    *reinterpret_cast<char**>((arg0 + 0x18)) = 0;
    *reinterpret_cast<char**>(arg0) = BSUIMessageData_vftable;
    BSFixedString_ctor_void((arg0 + 0x20));
    *reinterpret_cast<uint32_t*>((arg0 + 0x28)) = 0x0;
    return arg0;
}
}   // namespace ns_BSUIMessageData_ctor

// @f4 0x140b81310
namespace ns_BSUIMessageData_dtor {
struct Object;
struct Type1_18;

class BSFixedString
{
public:
	~BSFixedString();

	void* data;
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	Type1_18* p18;
	BSFixedString k20;
};

struct Type1_18
{
	unsigned __int64 u0;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* BSUIMessageData_vftable[];
extern void* IUIMessageData_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void UIMessage_dtor(Object*);

void BSUIMessageData_dtor(Object* apThis)
{
	Type1_18* v0 = apThis->p18;
	apThis->pVtable = BSUIMessageData_vftable;
	if (v0)
	{
	unsigned __int64 v1 = v0->u0;
	if (v1)
	{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)v1, false);
	v0->u0 = 0;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate(v0, false);
	}
	apThis->k20.~BSFixedString();
	apThis->pVtable = IUIMessageData_vftable;
	UIMessage_dtor(apThis);
}
}   // namespace ns_BSUIMessageData_dtor

// @f4 0x140b81450
namespace ns_ExitSurvivalModeCallback_operator_call {
// The game-side manager reached through a global.  src: reasoned name
struct Manager {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void m8();
    virtual void m9();
    virtual void m10();
    virtual void m11();
    virtual void m12();
    virtual void m13();
    virtual void m14();
    virtual void m15();
    virtual void m16();
    virtual void m17();
    virtual void m18();
    virtual void m19();
    virtual void m20();
    virtual void m21();
    virtual void m22();
    virtual void m23();
    virtual void m24();
    virtual void m25();
    virtual void m26();
    virtual void m27();
    virtual void m28();
    virtual void m29();
    virtual void m30();
    virtual void m31();
    virtual void m32();
    virtual void m33();
    virtual void m34();
    virtual void m35();
    virtual void m36();
    virtual void m37();
    virtual void m38();
    virtual void m39();
    virtual void m40();
    virtual void m41();
    virtual void m42();
    virtual void m43();
    virtual void m44();
    virtual void m45();
    virtual void m46();
    virtual void m47();
    virtual void m48();
    virtual void m49();
    virtual void m50();
    virtual void m51();
    virtual void m52();
    virtual void m53();
    virtual void m54();
    virtual void m55();
    virtual void m56();
    virtual void m57();
    virtual void m58();
    virtual void m59();
    virtual void m60();
    virtual void m61();
    virtual void m62();
    virtual void m63();
    virtual void m64();
    virtual void m65();
    virtual void m66();
    virtual void m67();
    virtual void m68();
    virtual void m69();
    virtual void m70();
    virtual void m71();
    virtual void m72();
    virtual void m73();
    virtual void m74();
    virtual void m75();
    virtual void m76();
    virtual void m77();
    virtual void m78();
    virtual void m79();
    virtual void m80();
    virtual void m81();
    virtual void m82();
    virtual void m83();
    virtual void m84();
    virtual void m85();
    virtual void m86();
    virtual void m87();
    virtual void m88();
    virtual void m89();
    virtual void m90();
    virtual void m91();
    virtual void m92();
    virtual void m93();
    virtual void m94();
    virtual void m95();
    virtual void m96();
    virtual void m97();
    virtual void m98();
    virtual void m99();
    virtual void m100();
    virtual void m101();
    virtual void m102();
    virtual void m103();
    virtual void m104();
    virtual void m105();
    virtual void m106();
    virtual void m107();
    virtual void m108();
    virtual void m109();
    virtual void m110();
    virtual void m111();
    virtual void m112();
    virtual void m113();
    virtual void m114();
    virtual void m115();
    virtual void m116();
    virtual void m117();
    virtual void m118();
    virtual void m119();
    virtual void m120();
    virtual void m121();
    virtual void m122();
    virtual void m123();
    virtual void m124();
    virtual void m125();
    virtual void m126();
    virtual void m127();
    virtual void m128();
    virtual void m129();
    virtual void m130();
    virtual void m131();
    virtual void m132();
    virtual void m133();
    virtual void m134();
    virtual void m135();
    virtual void m136();
    virtual void m137();
    virtual void m138();
    virtual void m139();
    virtual void m140();
    virtual void m141();
    virtual void m142();
    virtual void m143();
    virtual void m144();
    virtual void m145();
    virtual void m146();
    virtual void m147();
    virtual void m148();
    virtual void m149();
    virtual void m150();
    virtual void m151();
    virtual void m152();
    virtual void m153();
    virtual void m154();
    virtual void m155();
    virtual void m156();
    virtual void m157();
    virtual void m158();
    virtual void m159();
    virtual void m160();
    virtual void m161();
    virtual void m162();
    virtual void m163();
    virtual void m164();
    virtual void m165();
    virtual void m166();
    virtual void m167();
    virtual void m168();
    virtual void m169();
    virtual void m170();
    virtual void m171();
    virtual void m172();
    virtual void m173();
    virtual void m174();
    virtual void m175();
    virtual void m176();
    virtual void m177();
    virtual void m178();
    virtual void m179();
    virtual void m180();
    virtual void m181();
    virtual void m182();
    virtual void m183();
    virtual void m184();
    virtual void m185();
    virtual void m186();
    virtual void m187();
    virtual void m188();
    virtual void m189();
    virtual void m190();
    virtual void m191();
    virtual void m192();
    virtual void m193();
    virtual void m194();
    virtual void m195();
    virtual void m196();
    virtual void m197();
    virtual void m198();
    virtual void m199();
    virtual void m200();
    virtual void m201();
    virtual void m202();
    virtual void m203();
    virtual void m204();
    virtual void m205();
    virtual void m206();
    virtual void m207();
    virtual void m208();
    virtual void m209();
    virtual void m210();
    virtual void m211();
    virtual void m212();
    virtual void m213();
    virtual void m214();
    virtual void m215();
    virtual void m216();
    virtual void m217();
    virtual void m218();
    virtual void m219();
    virtual void m220();
    virtual void m221();
    virtual void m222();
    virtual void m223();
    virtual void m224();
    virtual void m225();
    virtual void m226();
    virtual void m227();
    virtual void m228();
    virtual void m229();
    virtual void m230();
    virtual void m231();
    virtual void m232();
    virtual void m233();
    virtual void m234();
    virtual void m235();
    virtual void m236();
    virtual void m237();
    virtual void m238();
    virtual void m239();
    virtual void m240();
    virtual void m241();
    virtual void m242();
    virtual void m243();
    virtual void m244();
    virtual void m245();
    virtual void m246();
    virtual void m247();
    virtual void m248();
    virtual void m249();
    virtual void m250();
    virtual void m251();
    virtual void m252();
    virtual void m253();
    virtual void m254();
    virtual void m255();
    virtual void m256();
    virtual void m257();
    virtual void m258();
    virtual void m259();
    virtual void m260();
    virtual void m261();
    virtual void m262();
    virtual void m263();
    virtual void m264();
    virtual void m265();
    virtual void m266();
    virtual void m267();
    virtual void m268();
    virtual void m269();
    virtual void m270();
    virtual void m271();
    virtual void m272();
    virtual void m273();
    virtual void m274();
    virtual void m275();
    virtual void m276();
    virtual void m277();
    virtual void m278();
    virtual void m279();
    virtual void m280();
    virtual void m281();
    virtual void m282();
    virtual void m283();
    virtual void m284();
    virtual void m285();
    virtual void m286();
    virtual void m287();
    virtual void m288();
    virtual void m289();
    virtual void m290();
    virtual void m291();
    virtual void m292();
    virtual void m293();
    virtual void m294();
    virtual void m295();
    virtual void m296();
    virtual void m297();
    virtual void m298();
    virtual void m299();
    virtual void Call(void* arg);   // +0x960
};

// A refcounted engine object with a releasing virtual slot.  src: reasoned name
struct RefCounted {
    virtual void Release(int arg);
};

// The 16-byte smart pointer built on the stack.  src: reasoned name
struct Local {
    void* field0;         // +0x00
    RefCounted* field8;   // +0x08
};

// The INI preference collection singleton.  src: RTTI
struct INIPrefSettingCollection {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual bool Check(bool flag);   // +0x28
    virtual void Commit();           // +0x30
    virtual void s7();
    virtual void Prepare();          // +0x40

    char m_name[0x104];              // +0x08
};

extern "C" Manager* pPlayer_2;
extern "C" char TESTrackedEvents_strSurvivalDenied[];
extern "C" INIPrefSettingCollection* SettingT_INIPrefSettingCollection_pCollection;

extern "C" void* SettingT_INIPrefSettingCollection_InitCollection();
extern "C" void PlayerCharacter_SetDifficultyLevel(void* manager, int id, int unk, bool flag);
extern "C" void MiscStatManager_SetVal(void* data, int value);
extern "C" void* InterfaceStrings_QRefreshMenu();
extern "C" void* InterfaceStrings_QPauseMenu();
extern "C" void BSUIMessageData_SendUIStringMessage(void* first, int second, void* third);
extern "C" void BGSObjectInstance_ctor_TESForm_TBO_InstanceData(void* out, void* a, void* b);

// Leaves survival mode: refreshes the menus, applies the INI name and commits.
// src: reasoned name
void ExitSurvivalModeCallback_operator_call(void* self, bool flag)
{
    if (flag == true) {
        PlayerCharacter_SetDifficultyLevel(pPlayer_2, *((int*)((char*)self + 0x10)), 0, flag);
        MiscStatManager_SetVal(TESTrackedEvents_strSurvivalDenied, 1);

        void* first = InterfaceStrings_QRefreshMenu();
        void* second = InterfaceStrings_QPauseMenu();
        BSUIMessageData_SendUIStringMessage(second, 0, first);

        Local local;
        BGSObjectInstance_ctor_TESForm_TBO_InstanceData(&local, 0, 0);
        pPlayer_2->Call(&local);

        RefCounted* ref = local.field8;
        if (ref != NULL) {
            if (_InterlockedDecrement((long*)((char*)ref + 8)) == 0)
                ref->Release(1);
        }
    }

    SettingT_INIPrefSettingCollection_InitCollection();
    INIPrefSettingCollection* a = SettingT_INIPrefSettingCollection_pCollection;
    SettingT_INIPrefSettingCollection_InitCollection();
    char* src = a->m_name;
    INIPrefSettingCollection* ini = SettingT_INIPrefSettingCollection_pCollection;
    if (src != NULL) {
        if (src != ini->m_name)
            strcpy_s(ini->m_name, 0x104, src);
    } else {
        ini->m_name[0] = 0;
    }

    if (ini->Check(true)) {
        ini->Prepare();
        ini->Commit();
    }
}
}   // namespace ns_ExitSurvivalModeCallback_operator_call

// @f4 0x140b81550
namespace ns_NoExitSaveQuitConfirmCallBack_operator_call {
uint64_t InterfaceStrings_QMainMenu();
uint64_t InterfaceStrings_QPauseMenu();
uint64_t BSUIMessageData_SendUIStringMessage(uint64_t, uint32_t, uint64_t);

extern uint8_t bQuitConfirmed;

void NoExitSaveQuitConfirmCallBack_operator_call(uint64_t arg1, uint64_t arg2)
{
    if (!(static_cast<uint8_t>(arg2) != 0)) {
        bQuitConfirmed = 1;
        const uint64_t callResult201 = InterfaceStrings_QMainMenu();
        const uint64_t callResult281 = InterfaceStrings_QPauseMenu();
        BSUIMessageData_SendUIStringMessage(callResult281, 6, callResult201);
    } else {
        const uint8_t value581 = bQuitConfirmed;
        bQuitConfirmed = static_cast<uint8_t>((static_cast<uint8_t>(arg2) == 1) ? 0 : static_cast<uint32_t>(value581));
    }
}
}   // namespace ns_NoExitSaveQuitConfirmCallBack_operator_call

// @f4 0x140b815b0
namespace ns_NoExitSaveQuitToDesktopConfirmCallBack_operator_call {
extern int QQuitToDesktop_local_static_guard;
extern unsigned char bQuitConfirmed;
extern unsigned char QQuitToDesktop_QuitToDesktopStr[];
void* BSFixedString_ctor_char(void*, const char*);
void* InterfaceStrings_QPauseMenu();
int BSUIMessageData_SendUIStringMessage(void*, int, void*);
void* atexit_atonexit(void (*)());
void atexit_QQuitToDesktop_QuitToDesktopStr();

void NoExitSaveQuitToDesktopConfirmCallBack_operator_call(void* apArg1, unsigned char apArg2)
{
    if (apArg2 == 0)
    {
        bQuitConfirmed = 1;
        if ((QQuitToDesktop_local_static_guard & 1) == 0)
        {
            QQuitToDesktop_local_static_guard = QQuitToDesktop_local_static_guard | 1;
            BSFixedString_ctor_char(QQuitToDesktop_QuitToDesktopStr, "QuitToDesktop");
            atexit_atonexit(atexit_QQuitToDesktop_QuitToDesktopStr);
        }
        void* result3 = InterfaceStrings_QPauseMenu();
        BSUIMessageData_SendUIStringMessage(result3, 6, QQuitToDesktop_QuitToDesktopStr); return;
    }
    bQuitConfirmed = (apArg2 == 1 ? 0 : bQuitConfirmed);
}
}   // namespace ns_NoExitSaveQuitToDesktopConfirmCallBack_operator_call

// @f4 0x140b81630
namespace ns_nsPauseMenu_PopulateHelpFunctor_operator_call {
namespace detail {
template <class Char, bool Flag>
class BSFixedString {
public:
    const Char* data;
};
}

struct MenuMovie;

struct MenuValue {
    void* objectInterface;
    uint32_t type;
    union {
        const char* stringValue;
        uint32_t uintValue;
        uint64_t data;
    };
    uint64_t field_18;

    bool IsManaged() const { return (type >> 6) & 1; }
    MenuValue() : objectInterface(0), type(0) {}
    explicit MenuValue(const char* text) : objectInterface(0), type(6) { stringValue = text; }
    explicit MenuValue(uint32_t number) : objectInterface(0), type(4) { uintValue = number; }
};
struct ValueArray {
    void* arrayInterface;
    uint64_t field_08;
    uint64_t arrayData;
};

struct ListEntry {
    uint8_t field_00[0x70];
    detail::BSFixedString<char, true> text;
};

struct ListBuilder {
    MenuMovie* movie;
    ValueArray* items;
    uint32_t nextIndex;
};

const char* GetTextAfterLocalizationId(const detail::BSFixedString<char, true>& text);
void Scaleform_GFx_Movie_CreateObject(MenuMovie* movie, MenuValue* result, const char* className, const MenuValue* args, uint32_t argCount);
void Scaleform_GFx_Value_ObjectInterface_SetMember(void* objectInterface, uint64_t data, const char* name, const MenuValue* value, bool isDisplayObject);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* objectInterface, MenuValue* value, uint64_t data);
void Scaleform_GFx_Value_ObjectInterface_PushBack(void* arrayInterface, uint64_t arrayData, const MenuValue* value);

int nsPauseMenu_PopulateHelpFunctor_operator_call(ListBuilder* builder, ListEntry* entry)
{
    MenuValue root;
    Scaleform_GFx_Movie_CreateObject(builder->movie, &root, 0, 0, 0);

    {
        MenuValue value(GetTextAfterLocalizationId(entry->text));
        Scaleform_GFx_Value_ObjectInterface_SetMember(root.objectInterface, root.data, "text", &value, (root.type & 0x8f) == 0xa);
        if (value.IsManaged()) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(value.objectInterface, &value, value.data);
        }
    }
    {
        MenuValue value(builder->nextIndex++);
        Scaleform_GFx_Value_ObjectInterface_SetMember(root.objectInterface, root.data, "index", &value, (root.type & 0x8f) == 0xa);
        if (value.IsManaged()) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(value.objectInterface, &value, value.data);
        }
    }

    Scaleform_GFx_Value_ObjectInterface_PushBack(builder->items->arrayInterface, builder->items->arrayData, &root);
    if (root.IsManaged()) {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(root.objectInterface, &root, root.data);
    }
    return 1;
}
}   // namespace ns_nsPauseMenu_PopulateHelpFunctor_operator_call

// @f4 0x140b81770
namespace ns_nsPauseMenu_UserDisengagedCallback_operator_call {
struct Result0;

struct Result0
{
	char pad00[0xe4];
	unsigned char ue4;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_26;
Result0* BSSystemUtility_QInstance();
unsigned __int64 InterfaceStrings_QPauseMenu();
unsigned char UI_GetMenuOpen_BSFixedString(unsigned __int64, unsigned __int64);
void PauseMenu_TogglePauseMenu();
unsigned __int64 InterfaceStrings_QMainMenu();
void BSUIMessageData_SendUIStringMessage(unsigned __int64, unsigned int, unsigned __int64);

void nsPauseMenu_UserDisengagedCallback_operator_call()
{
	Result0* r0 = BSSystemUtility_QInstance();
	r0->ue4 = 0;
	Result0* v0 = r0;
	unsigned __int64 v1 = BSTSingletonSDMBase_pinstanceS_26;
	unsigned __int64 r1 = InterfaceStrings_QPauseMenu();
	unsigned __int64 v2 = r1;
	unsigned __int64 v3 = v2;
	unsigned char r2 = UI_GetMenuOpen_BSFixedString(v1, v3);
	if (!(unsigned char)r2)
	{
	PauseMenu_TogglePauseMenu();
	}
	unsigned __int64 r4 = InterfaceStrings_QMainMenu();
	unsigned __int64 v4 = r4;
	unsigned __int64 v5 = v4;
	unsigned __int64 r5 = InterfaceStrings_QPauseMenu();
	BSUIMessageData_SendUIStringMessage(r5, 6, v4);
}
}   // namespace ns_nsPauseMenu_UserDisengagedCallback_operator_call

// @f4 0x140b817d0
namespace ns_BSUIMessageData_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSUIMessageData;

void BSUIMessageData_dtor(BSUIMessageData* object);  // BSUIMessageData's destructor

// src: RTTI (slot 0 of BSUIMessageData's vtable, .?AVBSUIMessageData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSUIMessageData* object, unsigned int flags)
{
    BSUIMessageData_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSUIMessageData_scalar_deleting_dtor

// @f4 0x140b81830
namespace ns_ExitSurvivalModeCallback_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVIMessageBoxCallback@@)
class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback() {}
};

// src: RTTI (.?AVExitSurvivalModeCallback@?A0x938425d2@@; in an anonymous namespace in the original)
class ExitSurvivalModeCallback : public IMessageBoxCallback {
public:
    virtual ~ExitSurvivalModeCallback() {}
};

// src: RTTI (slot 0 of ExitSurvivalModeCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ExitSurvivalModeCallback* object, unsigned int flags)
{
    object->ExitSurvivalModeCallback::~ExitSurvivalModeCallback();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_ExitSurvivalModeCallback_scalar_deleting_dtor

// @f4 0x140b81880
namespace ns_NoExitSaveQuitConfirmCallBack_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVIMessageBoxCallback@@)
class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback() {}
};

// src: RTTI (.?AVNoExitSaveQuitConfirmCallBack@?A0x938425d2@@; in an anonymous namespace in the original)
class NoExitSaveQuitConfirmCallBack : public IMessageBoxCallback {
public:
    virtual ~NoExitSaveQuitConfirmCallBack() {}
};

// src: RTTI (slot 0 of NoExitSaveQuitConfirmCallBack's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NoExitSaveQuitConfirmCallBack* object, unsigned int flags)
{
    object->NoExitSaveQuitConfirmCallBack::~NoExitSaveQuitConfirmCallBack();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_NoExitSaveQuitConfirmCallBack_scalar_deleting_dtor

// @f4 0x140b818d0
namespace ns_NoExitSaveQuitToDesktopConfirmCallBack_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVIMessageBoxCallback@@)
class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback() {}
};

// src: RTTI (.?AVNoExitSaveQuitToDesktopConfirmCallBack@?A0x938425d2@@; in an anonymous namespace in the original)
class NoExitSaveQuitToDesktopConfirmCallBack : public IMessageBoxCallback {
public:
    virtual ~NoExitSaveQuitToDesktopConfirmCallBack() {}
};

// src: RTTI (slot 0 of NoExitSaveQuitToDesktopConfirmCallBack's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NoExitSaveQuitToDesktopConfirmCallBack* object, unsigned int flags)
{
    object->NoExitSaveQuitToDesktopConfirmCallBack::~NoExitSaveQuitToDesktopConfirmCallBack();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_NoExitSaveQuitToDesktopConfirmCallBack_scalar_deleting_dtor

// @f4 0x140b81920
namespace ns_PauseMenu_scalar_deleting_dtor {
extern "C" void PauseMenu_dtor(void *obj);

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
    void *PauseMenu_scalar_deleting_dtor(unsigned int flag);
};

void *ObjectStub::PauseMenu_scalar_deleting_dtor(unsigned int flag)
{
    PauseMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_PauseMenu_scalar_deleting_dtor

// @f4 0x140b81960
namespace ns_nsPauseMenu_UserDisengagedCallback_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVIMessageBoxCallback@@)
class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback() {}
};

// src: RTTI (.?AVUserDisengagedCallback@nsPauseMenu@@)
namespace nsPauseMenu {
    class UserDisengagedCallback : public IMessageBoxCallback {
    public:
        virtual ~UserDisengagedCallback() {}
    };
}

// src: RTTI (slot 0 of nsPauseMenu::UserDisengagedCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(nsPauseMenu::UserDisengagedCallback* object, unsigned int flags)
{
    object->nsPauseMenu::UserDisengagedCallback::~UserDisengagedCallback();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_nsPauseMenu_UserDisengagedCallback_scalar_deleting_dtor

// @f4 0x140b81b10
namespace ns_QQuitToDesktop {
extern char QQuitToDesktop_QuitToDesktopStr;
extern uint32_t QQuitToDesktop_local_static_guard;
extern char atexit_QQuitToDesktop_QuitToDesktopStr_address;
extern void BSFixedString_ctor_char(void*, const char*);
extern void atexit_atonexit(void*);

void* QQuitToDesktop_void()
{
    uint32_t fl = QQuitToDesktop_local_static_guard;
    if ((fl & 1) == 0) {
        fl |= 1;
        QQuitToDesktop_local_static_guard = fl;
        BSFixedString_ctor_char(&QQuitToDesktop_QuitToDesktopStr, "QuitToDesktop");
        atexit_atonexit(&atexit_QQuitToDesktop_QuitToDesktopStr_address);
    }
    return &QQuitToDesktop_QuitToDesktopStr;
}
}   // namespace ns_QQuitToDesktop

// @f4 0x140b81bc0
namespace ns_PlayerCharacter_TogglePlayingTimeFreezing {
void PlayerCharacter_TogglePlayingTimeFreezing(uint64_t arg1, uint8_t arg2)
{
    const uint8_t value101 = *reinterpret_cast<const uint8_t*>(arg1 + 0xe02);
    if (!((value101 & 0x20) != 0)) {
        const uint64_t callResult251 = GetTickCount64();
        const uint64_t value311 = *reinterpret_cast<const uint64_t*>(arg1 + 0xc08);
        *reinterpret_cast<uint64_t*>(arg1 + 0xc10) = (*reinterpret_cast<const uint64_t*>(arg1 + 0xc10) + (callResult251 - value311));
    }
    const uint8_t value451 = *reinterpret_cast<const uint8_t*>(arg1 + 0xe02);
    if (!((value451 & 0x20) != 0)) {
        const uint64_t callResult541 = GetTickCount64();
        *reinterpret_cast<uint64_t*>(arg1 + 0xc08) = callResult541;
    }
    *reinterpret_cast<uint8_t*>(arg1 + 0xe02) = (*reinterpret_cast<const uint8_t*>(arg1 + 0xe02) & 0xdf);
    *reinterpret_cast<uint8_t*>(arg1 + 0xe02) = (*reinterpret_cast<const uint8_t*>(arg1 + 0xe02) | static_cast<uint8_t>(((((static_cast<uint64_t>(static_cast<uint32_t>(arg2)) & 0xffffffffffffff00ULL) | (static_cast<uint8_t>(static_cast<uint32_t>(arg2)) & 1)) & 0xffffffffffffff00ULL) | (static_cast<uint8_t>(((static_cast<uint64_t>(static_cast<uint32_t>(arg2)) & 0xffffffffffffff00ULL) | (static_cast<uint8_t>(static_cast<uint32_t>(arg2)) & 1))) << 5))));
    const uint8_t value891 = *reinterpret_cast<const uint8_t*>(arg1 + 0xe02);
    if (!((value891 & 0x20) != 0)) {
        const uint64_t callResult981 = GetTickCount64();
        *reinterpret_cast<uint64_t*>(arg1 + 0xc08) = callResult981;
    }
}
}   // namespace ns_PlayerCharacter_TogglePlayingTimeFreezing
