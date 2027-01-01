// Functions of game/script/bindings/BGSSpellItemBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <stddef.h>
#include <utility>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/RefObject.h"
#include "shared/Sink.h"
#include "shared/TwoPointers.h"
#include "shared/BSStorage.h"
#include "TESObjectREFR.h"
#include "BSScript_ErrorLogger.h"
#include "types/GameScript_DelayFunctor.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"

namespace BSScript { class IVirtualMachine; }

// @f4 0x1413e70b0  bsmain/BSModelDB.h:365
TwoPointers* BGSSpellItemBindings_lambda_3763db3e_ctor(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}

// @f4 0x1413e70d0  bsmain/BSModelDB.h:365
void BSTSmartPointerPrivate_IfHelperDummy();

typedef void (*BoolType)();

static inline BoolType ToBool(void* const* handle)
{
    return *handle == 0 ? 0 : &BSTSmartPointerPrivate_IfHelperDummy;
}

bool BGSSpellItemBindings_lambda_3763db3e_operator_call(void*** self, void** other)
{
    if (ToBool(other) == ToBool(self[0])) {
        *self[1] = other;
    }
    return *self[1] == 0;
}

// @f4 0x1413e7110  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSSpellItemBindings_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1413e7120  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSSpellItemBindings_lambda_3917b636_operator_call {
struct lambda_3917b636 { int aeNewPriority; };   // the members used here

extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BGSSpellItemBindings_lambda_3917b636_operator_call(lambda_3917b636* apValue, layout::BSResource_RHandleType_Entry_NiNode* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, aHandle->pEntry, apValue->aeNewPriority);
	return false;
}
}   // namespace ns_BGSSpellItemBindings_lambda_3917b636_operator_call

// @f4 0x1413e7170  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSpellItemBindings_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSpellItemBindings_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSSpellItemBindings_lambda_4b841932_operator_call

// @f4 0x1413e71c0  game/script/bindings/BGSSpellItemBindings.cpp:33
namespace ns_GameScript_CastHelper {
// Papyrus Spell.Cast helper: checks the source reference and casts the spell through its magic caster.
// src: strings "Cannot cast a spell from a None source", "Ref does not have capacity to cast spells."

struct IVirtualMachine;
struct SpellItem;
struct TESObjectREFR;
struct MagicCaster;
struct TESObjectCELL;

struct CachedErrorMessage
{
    void* vtable;
    const char* text;
    void* cached;
};

struct CastVMVtbl
{
    void* pad[0x3c];
    void (*PostError)(IVirtualMachine* vm, CachedErrorMessage* message, uint32_t stackId, int severity);
};

struct IVirtualMachine
{
    CastVMVtbl* vt;
};

struct CastSpellVtbl
{
    void* pad[0x67];
    uint32_t (*GetSpellType)(SpellItem* spell);
};

struct SpellItem
{
    CastSpellVtbl* vt;
};

struct CastRefVtbl
{
    void* pad[0x7c];
    MagicCaster* (*GetMagicCaster)(TESObjectREFR* ref, int source);
};

struct TESObjectREFR
{
    CastRefVtbl* vt;
    char pad08[0xb8 - 0x08];
    TESObjectCELL* pParentCell;
};

struct CastCasterVtbl
{
    void* pad[2];
    void (*CastSpellImmediate)(MagicCaster* caster, SpellItem* spell, bool noHitEffectArt, TESObjectREFR* target,
        float effectiveness, bool hostileOnly, float magnitude, void* blame);
};

struct MagicCaster
{
    CastCasterVtbl* vt;
};

extern void* BSScript_Internal_CachedErrorMessageImpl_char_vftable;
class TES;
extern TES* tes;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* message);
void BSFixedString_ctor(void** cached);
void BSFixedString_dtor(void** cached);
void GameScript_LogFormError_TESForm(void* object, const char* text, IVirtualMachine* vm, uint32_t stackId, int severity);
bool TES_IsCellLoaded(void* manager, TESObjectCELL* cell, bool flag);
void MagicCaster_InterruptCast(MagicCaster* caster, int value);

void GameScript_CastHelper(SpellItem* apSpell, TESObjectREFR* apCaster, TESObjectREFR* apTarget, void* apBlameActor, IVirtualMachine* apVM, uint32_t auiStackID)
{
    if (apCaster)
    {
        uint32_t type = apSpell->vt->GetSpellType(apSpell);
        if (type == 1 || type == 4 || type == 10)
        {
            GameScript_LogFormError_TESForm(apSpell, "Spell is permanent (e.g. an ability/addiction/disease) and cannot be Cast.", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
            return;
        }
        MagicCaster* pcaster = apCaster->vt->GetMagicCaster(apCaster, 3);
        if (pcaster)
        {
            TESObjectCELL* pparentCell = apCaster->pParentCell;
            if (pparentCell && TES_IsCellLoaded(tes, pparentCell, true) && TES_IsCellLoaded(tes, pparentCell, false))
            {
                MagicCaster_InterruptCast(pcaster, 0);
                pcaster->vt->CastSpellImmediate(pcaster, apSpell, false, apTarget, 1.0f, false, 0.0f, apBlameActor);
            }
            else
            {
                GameScript_LogFormError_TESForm(apCaster, "Ref is in an unloaded cell, so it cannot cast spells.", apVM, auiStackID, BSScript::ErrorLogger::ERR_WARNING);
            }
        }
        else
        {
            GameScript_LogFormError_TESForm(apCaster, "Ref does not have capacity to cast spells.", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
        }
    }
    else
    {
        CachedErrorMessage message;
        BSScript_ICachedErrorMessage_ctor(&message);
        message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        message.text = "Cannot cast a spell from a None source";
        BSFixedString_ctor(&message.cached);
        apVM->vt->PostError(apVM, &message, auiStackID, 2);
        BSFixedString_dtor(&message.cached);
        BSScript_ICachedErrorMessage_dtor(&message);
    }
}
}   // namespace ns_GameScript_CastHelper

// @f4 0x1413e7690  game/script/bindings/BGSSpellItemBindings.cpp:159
namespace ns_GameScript_CastFunctor_LoadImpl {

class TESForm {
public:
    uint8_t pad00[0x1A];
    uint8_t formType;

    static TESForm* GetFormByNumericID(unsigned int auiFormID);
};


template <int N1, int N2>
class BSUntypedPointerHandle {
public:
    unsigned int handle;
};

template <class T, class HandleT = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    unsigned int handle;
};

class Actor : public TESForm {
public:
    BSPointerHandle<Actor> GetActorHandle();
};

namespace BSScript {
namespace Internal {
class VirtualMachine {
public:
    virtual ~VirtualMachine();
    volatile long uiRefCount;
};
}
}

class GameVM {
public:
    uint8_t pad00[0xB0];
    BSScript::Internal::VirtualMachine* pVM;
};

extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;

namespace GameScript {

bool ReadFormIDFromSave(const BSStorage& aStorage, unsigned int& arFormID);
bool LoadObjectReferenceHandle(const BSStorage& aStorage, BSPointerHandle<TESObjectREFR>& arHandle, bool& arDataValid);

namespace {

class CastFunctor {
public:
    virtual ~CastFunctor();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual bool LoadImpl(const BSStorage& aStorage, unsigned int auiVersion, bool& arDataValid);

    uint8_t pad08[0x08];
    TESForm* pSpell;
    BSPointerHandle<TESObjectREFR> hCaster;
    BSPointerHandle<TESObjectREFR> hTarget;
    BSPointerHandle<Actor> hBlameActor;
    BSScript::Internal::VirtualMachine* pVM;
};

// src: PC_PDB_2019 0x1413e7690
bool CastFunctor::LoadImpl(const BSStorage& aStorage, unsigned int auiVersion, bool& arDataValid) {
    (void)auiVersion;
    unsigned int formID = 0;
    bool bLoaded;
    if (ReadFormIDFromSave(aStorage, formID)) {
        if (formID != 0) {
            TESForm* pform = TESForm::GetFormByNumericID(formID);
            bool bValid;
            if (pform && pform->formType == 0x19) {
                bValid = true;
                pSpell = pform;
            } else {
                bValid = false;
            }
            arDataValid = arDataValid && bValid;
        }
        bLoaded = LoadObjectReferenceHandle(aStorage, hCaster, arDataValid) &&
            LoadObjectReferenceHandle(aStorage, hTarget, arDataValid);
    } else {
        bLoaded = false;
    }

    formID = 0;
    bool bResult = bLoaded && ReadFormIDFromSave(aStorage, formID);
    if (bResult && formID != 0) {
        TESForm* pform = TESForm::GetFormByNumericID(formID);
        bool bValid;
        if (pform && pform->formType == 0x41) {
            bValid = true;
            hBlameActor = static_cast<Actor*>(pform)->GetActorHandle();
        } else {
            bValid = false;
        }
        arDataValid = arDataValid && bValid;
    }

    BSScript::Internal::VirtualMachine* pNewVM = BSTSingletonSDMBase_pinstanceS_GameVM->pVM;
    BSScript::Internal::VirtualMachine* pOldVM = pVM;
    if (pNewVM != pOldVM) {
        if (pNewVM) {
            _InterlockedIncrement(&pNewVM->uiRefCount);
        }
        pVM = pNewVM;
        if (pOldVM && _InterlockedDecrement(&pOldVM->uiRefCount) == 0) {
            delete pOldVM;
        }
    }

    return bResult;
}

} // namespace

} // namespace GameScript
}   // namespace ns_GameScript_CastFunctor_LoadImpl

// @f4 0x1413e7920  game/script/bindings/BGSSpellItemBindings.cpp:216
namespace ns_GameScript_latentMem_Spell_RemoteCast {
extern "C" {
    extern MemoryManager MemoryManager_Instance_cbuffer;
    extern int MemoryManager_Instance_uiinitFence;
    extern void* BSTSingletonSDMBase_pinstanceS_GameVM;
    extern void* GameScript_CastFunctor_vftable[];
    void MemoryManager_UpdateInitState(void* heap, int* state);
    uint32_t* Actor_GetActorHandle(void* arg, uint32_t* out);
    uint32_t* TESObjectREFR_GetHandle(void* arg, uint32_t* out);
}

struct BSScript_IVirtualMachine {
    uint64_t unk00;
    uint32_t uiRefCount;
};

class Functor {
public:
    virtual void unk00(uint32_t flags) = 0;

    void DecRef() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&refCount)) == 0)
            unk00(1);
    }

    uint32_t refCount;
    uint32_t id;
    void* arg3;
    uint32_t valueFromArg4;
    uint32_t valueFromArg6;
    uint32_t valueFromArg5;
    uint32_t unk24;
    BSScript_IVirtualMachine* source;
};

struct FunctorHeader {
    void** vtbl;
};

struct FunctorRef {
    FunctorRef(Functor* target) : object(target) {
        if (object)
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
    }
    ~FunctorRef() {
        if (object)
            object->DecRef();
    }

    Functor* object;
};

extern "C" bool GameVM_QueueRenderSafeCall(void* manager, Functor** ref);

bool GameScript_latentMem_Spell_RemoteCast(BSScript_IVirtualMachine* apVM, uint32_t auiStackID, void* apSelf, void* arg1, void* arg2, void* arg6)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    Functor* functor = (Functor*)MemoryManager_Instance_cbuffer.Allocate(0x30, 0, false);
    if (functor != 0) {
        uint32_t local1;
        uint32_t local2;
        uint32_t local3;
        uint32_t* p5 = Actor_GetActorHandle(arg2, &local1);
        uint32_t* p6 = TESObjectREFR_GetHandle(arg6, &local2);
        uint32_t* p4 = TESObjectREFR_GetHandle(arg1, &local3);
        functor->refCount = 0;
        functor->id = auiStackID;
        functor->arg3 = apSelf;
        reinterpret_cast<FunctorHeader*>(functor)->vtbl = GameScript_CastFunctor_vftable;
        functor->valueFromArg4 = *p4;
        functor->valueFromArg6 = *p6;
        functor->valueFromArg5 = *p5;
        functor->source = apVM;
        if (apVM)
            _InterlockedIncrement(reinterpret_cast<long*>(&apVM->uiRefCount));
    } else {
        functor = 0;
    }

    FunctorRef held(functor);
    bool result = GameVM_QueueRenderSafeCall(BSTSingletonSDMBase_pinstanceS_GameVM, &held.object);
    return result;
}
}   // namespace ns_GameScript_latentMem_Spell_RemoteCast

// @f4 0x1413e7a70  game/script/bindings/BGSSpellItemBindings.cpp:225
struct Holder {
    Sink* pPtr;
};

// Reports entry 25 as "Spell".  src: STRING "Spell"
void GameScript_BindSpellItemTypeToScript(Holder* holder)
{
    holder->pPtr->RegisterObjectType(25, "Spell");
}

// @f4 0x1413e7a90  game/script/bindings/BGSSpellItemBindings.cpp:232
namespace ns_GameScript_BindSpellItemToScript {
class SpellItem;
class TESObjectREFR;
class Actor;
struct SpellNative;
struct PapyrusVM;
struct VMDispatch {
    void (*operations[27])();
    void (*BindNativeMethod)(PapyrusVM*, SpellNative*);
    void (*reserved)();
    void (*SetCallableFromTasklets)(PapyrusVM*, const char*, const char*, bool);
};
struct PapyrusVM { VMDispatch* methods; };

union ParameterType {
    uintptr_t value;
    unsigned rawType;
    ParameterType &operator=(const ParameterType &other) { value = other.value; return *this; }
    ParameterType() {}
    ParameterType(unsigned type) : value(0) { rawType = type; }
};
struct NativeParameter { const char* name; ParameterType type; };
extern char MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern __declspec(thread) unsigned etMemContextS;
extern void MemoryManager_UpdateInitState(void*, unsigned*);
extern void* MemoryManager_Allocate(void*, size_t, size_t, bool);

typedef bool (*CastCallback)(PapyrusVM*, unsigned, SpellItem*, TESObjectREFR*, TESObjectREFR*);
typedef bool (*RemoteCastCallback)(PapyrusVM*, unsigned, SpellItem*, TESObjectREFR*, Actor*, TESObjectREFR*);
typedef bool (*HostileCallback)(PapyrusVM*, unsigned, SpellItem*);
extern bool GameScript_latentMem_Spell_Cast(PapyrusVM*, unsigned, SpellItem*, TESObjectREFR*, TESObjectREFR*);
extern bool GameScript_latentMem_Spell_RemoteCast(PapyrusVM*, unsigned, SpellItem*, TESObjectREFR*, Actor*, TESObjectREFR*);
extern bool GameScript_BindSpellItemToScript_mem_Spell_IsHostile_Spell_IsHostile(PapyrusVM*, unsigned, SpellItem*);
extern void BSScript_NativeFunction2_SpellItem_bool_TESObjectREFR_TESObjectREFR_ctor(SpellNative*, const char*, const char*, CastCallback, PapyrusVM**);
extern void BSScript_NativeFunction3_ctor_SpellItem(SpellNative*, const char*, const char*, RemoteCastCallback, PapyrusVM**);
extern void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(SpellNative*, const char*, const char*, bool, unsigned);
extern const char BSScript_NativeLatentFunction2_vftable_SpellItem, BSScript_NativeLatentFunction3_vftable_SpellItem, BSScript_NativeFunction0_SpellItem_bool_vftable;

struct HeapContext {
    unsigned previous;
    explicit HeapContext(unsigned category) : previous(etMemContextS) {
        etMemContextS = category;
    }
    void restore() const { etMemContextS = previous; }
};

struct SpellNative {
    const void* dispatch;
    unsigned references;
    const char* functionName;
    const char* objectName;
    const char* stateName;
    ParameterType result;
    struct { NativeParameter* entries; unsigned short count, total; } parameters;
    bool isStatic, isTasklet, isLatent;
    unsigned userFlags;
    const char* documentation;
    static void* operator new(size_t size) throw() {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void*);
};
struct CastNative : SpellNative {
    CastCallback pStub;
    CastNative(PapyrusVM** vm) throw() {
        BSScript_NativeFunction2_SpellItem_bool_TESObjectREFR_TESObjectREFR_ctor(this, "Cast", "Spell", GameScript_latentMem_Spell_Cast, vm);
        dispatch = &BSScript_NativeLatentFunction2_vftable_SpellItem;
        result = ParameterType(0);
        isLatent = true;
    }
};
struct RemoteCastNative : SpellNative {
    RemoteCastCallback pStub;
    RemoteCastNative(PapyrusVM** vm) throw() {
        BSScript_NativeFunction3_ctor_SpellItem(this, "RemoteCast", "Spell", GameScript_latentMem_Spell_RemoteCast, vm);
        dispatch = &BSScript_NativeLatentFunction3_vftable_SpellItem;
        result = ParameterType(0);
        isLatent = true;
    }
};
struct HostileNative : SpellNative {
    HostileCallback callback;
    HostileNative(const char *name, HostileCallback cb) throw() {
        BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(this, name, "Spell", false, 0);
        dispatch = &BSScript_NativeFunction0_SpellItem_bool_vftable;
        callback = cb;
        unsigned prior = etMemContextS;
        etMemContextS = 18;
        result = ParameterType(5);
        etMemContextS = prior;
    }
};

void GameScript_BindSpellItemToScript(PapyrusVM** apVM) {
    HeapContext context(23);
    SpellNative *cast = new CastNative(apVM);
    (*apVM)->methods->BindNativeMethod(*apVM, cast);
    (*apVM)->methods->SetCallableFromTasklets(*apVM, "Spell", "Cast", true);
    SpellNative *remote = new RemoteCastNative(apVM);
    (*apVM)->methods->BindNativeMethod(*apVM, remote);
    (*apVM)->methods->SetCallableFromTasklets(*apVM, "Spell", "RemoteCast", true);
    SpellNative *hostile = new HostileNative("IsHostile", GameScript_BindSpellItemToScript_mem_Spell_IsHostile_Spell_IsHostile);
    (*apVM)->methods->BindNativeMethod(*apVM, hostile);
    context.restore();
}
}   // namespace ns_GameScript_BindSpellItemToScript

// @f4 0x1413e7cf0  game/script/bindings/BGSSpellItemBindings.cpp:236
namespace ns_GameScript_BindSpellItemToScript_mem_Spell_IsHostile_Spell_IsHostile {
struct SpellItem { unsigned char unknown[0xb0]; int iHostileCount; };

bool GameScript_BindSpellItemToScript_mem_Spell_IsHostile_Spell_IsHostile(void*, void*, const SpellItem* apSelf)
{
    return apSelf->iHostileCount > 0;
}
}   // namespace ns_GameScript_BindSpellItemToScript_mem_Spell_IsHostile_Spell_IsHostile

// @f4 0x1413e7d20  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSSpellItemBindings_lambda_ff62fa61_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSSpellItemBindings_lambda_ff62fa61_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_BGSSpellItemBindings_lambda_ff62fa61_operator_call

// @f4 0x1413e7da0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSSpellItemBindings_lambda_01a851c7_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BGSSpellItemBindings_lambda_01a851c7_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_NiNode* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_BGSSpellItemBindings_lambda_01a851c7_operator_call

// @f4 0x1413e7e20  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSSpellItemBindings_lambda_c9fdf504_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BGSSpellItemBindings_lambda_c9fdf504_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_BGSSpellItemBindings_lambda_c9fdf504_operator_call

// @f4 0x1413e7eb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSpellItemBindings_lambda_97592cc3_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSSpellItemBindings_lambda_97592cc3_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSSpellItemBindings_lambda_97592cc3_operator_call

// @f4 0x1413e7ed0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSpellItemBindings_lambda_97592cc3_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool BGSSpellItemBindings_lambda_97592cc3_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSSpellItemBindings_lambda_97592cc3_helper_func_cdecl

// @f4 0x1413e7f00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSpellItemBindings_lambda_3a917b5a_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSpellItemBindings_lambda_3a917b5a_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSSpellItemBindings_lambda_3a917b5a_operator_call

// @f4 0x1413e7f50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSpellItemBindings_lambda_3a917b5a_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSpellItemBindings_lambda_3a917b5a_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSSpellItemBindings_lambda_3a917b5a_helper_func_cdecl

// @f4 0x1413e7fd0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSpellItemBindings_lambda_5170801e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSpellItemBindings_lambda_5170801e_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSSpellItemBindings_lambda_5170801e_operator_call

// @f4 0x1413e8020  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSpellItemBindings_lambda_5170801e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSpellItemBindings_lambda_5170801e_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSSpellItemBindings_lambda_5170801e_helper_func_cdecl

// @f4 0x1413e80a0  game/script/BGSGameScriptDelayFunctor.h:131
namespace ns_GameScript_ConcreteDelayFunctorFactory_GameScript_CastFunctor_21_ctor {
struct CastFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_GameScript_CastFunctor_21_vftable[];  // ConcreteDelayFunctorFactory<CastFunctor, 21> vftable

void GameScript_DelayFunctorFactory_RegisterFactory(uint32_t functorType, CastFunctorFactory* factory);

// src: RTTI ConcreteDelayFunctorFactory<CastFunctor,21> (constructor: vtable store, then registers the factory)
CastFunctorFactory* GameScript_ConcreteDelayFunctorFactory_GameScript_CastFunctor_21_ctor(CastFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_GameScript_CastFunctor_21_vftable;
    GameScript_DelayFunctorFactory_RegisterFactory(GameScript::DelayFunctor::FUNCTOR_CAST, factory);
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_GameScript_CastFunctor_21_ctor

// @f4 0x1413e80d0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_SpellItem_bool_ctor {
extern char BSScript_NativeFunction0_SpellItem_bool_vftable;
extern __declspec(thread) int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* object, void* first, void* second, int third, int fourth);

struct TypeInfo {
    struct Fields {
        uint32_t type;
        uint32_t field_04;
    };
    TypeInfo() { uData = 0; }
    union {
        uint64_t uData;
        Fields fields;
    };
};

struct ScopedTag {
    int previous;
    ScopedTag(int tag) {
        previous = etMemContextS;
        etMemContextS = tag;
    }
    ~ScopedTag() { etMemContextS = previous; }
};

struct Function {
    void* vtable;
    char field_08[0x20];
    TypeInfo kRetType;
    char field_30[0x20];
    void* callback;
};

// Constructs a function object: base setup, vtable, callback and return type.
Function* BSScript_NativeFunction0_SpellItem_bool_ctor(Function* object, void* asName, void* asObjName, void* apStub,
    const BSTSmartPointer<BSScript::IVirtualMachine,BSTSmartPointerIntrusiveRefCount>& apVM) {
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(object, asName, asObjName, 0, 0);
    object->callback = apStub;
    object->vtable = &BSScript_NativeFunction0_SpellItem_bool_vftable;
    TypeInfo code;
    code.fields.type = 5;
    ScopedTag scope(5);
    object->kRetType = code;
    return object;
}
}   // namespace ns_BSScript_NativeFunction0_SpellItem_bool_ctor

// @f4 0x1413e84a0  bsscript/bsscriptnativelatentfunctionimpl.inl:59
namespace ns_BSScript_NativeLatentFunction2_ctor_SpellItem {
extern const void* const BSScript_NativeLatentFunction2_vftable_SpellItem; // ??_7?$NativeLatentFunction2@VSpellItem@@XPEAVTESObjectREFR@@PEAV2@@BSScript@@6B@

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction2<SpellItem, void, ...> (vtable ??_7?$NativeLatentFunction2@VSpellItem@@XPEAVTESObjectREFR@@PEAV2@@BSScript@@6B@): a latent native member function of SpellItem.
class SpellItemLatentNativeFunction2
{
public:
    typedef void* Callback;

    SpellItemLatentNativeFunction2(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo kRetType;
    char unk30[0x12];
    bool bLatent;
};
}

void BSScript_NativeFunction2_SpellItem_bool_TESObjectREFR_TESObjectREFR_ctor(BSScript::SpellItemLatentNativeFunction2* function, const char* name, const char* className,
                   BSScript::SpellItemLatentNativeFunction2::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction2<SpellItem, void, ...> vtable); void is script type 0
SpellItemLatentNativeFunction2::SpellItemLatentNativeFunction2(const char* asName, const char* asObjName, Callback apStub, TypeInfo apVM)
{
    BSScript_NativeFunction2_SpellItem_bool_TESObjectREFR_TESObjectREFR_ctor(this, asName, asObjName, apStub, apVM);
    vtable = &BSScript_NativeLatentFunction2_vftable_SpellItem;
    apVM = TypeInfo(0); // the forwarded argument is dead here and holds the latent return type
    kRetType = apVM;
    bLatent = true;
}
}
}   // namespace ns_BSScript_NativeLatentFunction2_ctor_SpellItem

// @f4 0x1413e84f0  bsscript/bsscriptnativelatentfunctionimpl.inl:59
namespace ns_BSScript_NativeLatentFunction3_ctor_SpellItem {
extern const void* const BSScript_NativeLatentFunction3_vftable_SpellItem; // ??_7?$NativeLatentFunction3@VSpellItem@@XPEAVTESObjectREFR@@PEAVActor@@PEAV2@@BSScript@@6B@

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction3<SpellItem, void, ...> (vtable ??_7?$NativeLatentFunction3@VSpellItem@@XPEAVTESObjectREFR@@PEAVActor@@PEAV2@@BSScript@@6B@): a latent native member function of SpellItem.
class SpellItemLatentNativeFunction3
{
public:
    typedef void* Callback;

    SpellItemLatentNativeFunction3(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo kRetType;
    char unk30[0x12];
    bool bLatent;
};
}

void BSScript_NativeFunction3_ctor_SpellItem(BSScript::SpellItemLatentNativeFunction3* function, const char* name, const char* className,
                   BSScript::SpellItemLatentNativeFunction3::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction3<SpellItem, void, ...> vtable); void is script type 0
SpellItemLatentNativeFunction3::SpellItemLatentNativeFunction3(const char* asName, const char* asObjName, Callback apStub, TypeInfo apVM)
{
    BSScript_NativeFunction3_ctor_SpellItem(this, asName, asObjName, apStub, apVM);
    vtable = &BSScript_NativeLatentFunction3_vftable_SpellItem;
    apVM = TypeInfo(0); // the forwarded argument is dead here and holds the latent return type
    kRetType = apVM;
    bLatent = true;
}
}
}   // namespace ns_BSScript_NativeLatentFunction3_ctor_SpellItem

// @f4 0x1413e85c0  game/script/BGSGameScriptDelayFunctor.h:132
namespace ns_GameScript_ConcreteDelayFunctorFactory_GameScript_CastFunctor_21_dtor {
// GameScript::ConcreteDelayFunctorFactory<CastFunctor, 21>
struct CastFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_GameScript_CastFunctor_21_vftable[];  // ConcreteDelayFunctorFactory<CastFunctor, 21> vftable

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(CastFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<CastFunctor,21> (destructor: unregisters the type, then the base destructor)
void CastFunctorFactory_Destruct(CastFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_GameScript_CastFunctor_21_vftable;
    GameScript_DelayFunctorFactory_UnregisterFactory(GameScript::DelayFunctor::FUNCTOR_CAST);
    GameScript_DelayFunctorFactory_dtor(factory);
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_GameScript_CastFunctor_21_dtor

// @f4 0x1413e8640
namespace ns_GameScript_CastFunctor_dtor {
// An object holding a counted pointer at +0x28.  src: reasoned name
struct CastFunctor {
    char unknown000[0x28];
    RefObject* pVM;

    void GameScript_CastFunctor_dtor();
};

void GameScript_DelayFunctor_dtor(CastFunctor* holder);

// Drops the held reference, then finishes the teardown.
void CastFunctor::GameScript_CastFunctor_dtor()
{
    if (RefObject* held = pVM) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    GameScript_DelayFunctor_dtor(this);
}
}   // namespace ns_GameScript_CastFunctor_dtor

// @f4 0x1413e8670
namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_CastFunctor {
// GameScript::ConcreteDelayFunctorFactory<CastFunctor, 21>
struct CastFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_GameScript_CastFunctor_21_vftable[];  // ConcreteDelayFunctorFactory<CastFunctor, 21> vftable

extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);
void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(CastFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<CastFunctor,21>, virtual slot 0 (scalar deleting destructor)
CastFunctorFactory* CastFunctorFactory_ScalarDeletingDestructor(CastFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_GameScript_CastFunctor_21_vftable;
    GameScript_DelayFunctorFactory_UnregisterFactory(GameScript::DelayFunctor::FUNCTOR_CAST);
    GameScript_DelayFunctorFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, false);
    }
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_CastFunctor

// @f4 0x1413e86e0
namespace ns_BSScript_NativeFunction0_SpellItem_bool_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_SpellItem_bool_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_NativeFunction0_SpellItem_bool_scalar_deleting_dtor

// @f4 0x1413e8740
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_SpellItem_bool {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_SpellItem_bool(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_SpellItem_bool

// @f4 0x1413e87a0
namespace ns_BSScript_NativeFunction3_scalar_deleting_dtor_SpellItem {
// Scalar deleting destructor for a BSScript native function object: run the
// object's destructor, then release the object back to the game heap.

void BSScript_NF_util_NativeFunctionBase_dtor(void* object);
void MemoryManager_UpdateInitState(void* heap, void* header);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void* BSScript_NativeFunction3_scalar_deleting_dtor_SpellItem(void* object, uint32_t flags)
{
    BSScript_NF_util_NativeFunctionBase_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSScript_NativeFunction3_scalar_deleting_dtor_SpellItem

// @f4 0x1413e8800
namespace ns_BSScript_NativeLatentFunction2_scalar_deleting_dtor_SpellItem {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeLatentFunction2_scalar_deleting_dtor_SpellItem(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_NativeLatentFunction2_scalar_deleting_dtor_SpellItem

// @f4 0x1413e8860
namespace ns_BSScript_NativeLatentFunction3_scalar_deleting_dtor_SpellItem {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeLatentFunction3_scalar_deleting_dtor_SpellItem(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_NativeLatentFunction3_scalar_deleting_dtor_SpellItem

// @f4 0x1413e88c0
namespace ns_GameScript_CastFunctor_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int32_t* state);
void MemoryManager_Deallocate(MemoryManager*, void* memory, bool aligned);

struct IVirtualMachine {
    virtual void Destroy(uint32_t flags);
    volatile long uiRefCount;
};

struct CastFunctor {
    const void* dispatch;
    uint64_t requestState[4];
    IVirtualMachine* pVM;

    void GameScript_DelayFunctor_dtor();
    CastFunctor* GameScript_CastFunctor_scalar_deleting_dtor(uint32_t flags);
};

CastFunctor* CastFunctor::GameScript_CastFunctor_scalar_deleting_dtor(uint32_t flags)
{
    IVirtualMachine* retained = pVM;
    if (retained && _InterlockedDecrement(&retained->uiRefCount) == 0)
        retained->Destroy(1);

    GameScript_DelayFunctor_dtor();

    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_GameScript_CastFunctor_scalar_deleting_dtor

// @f4 0x1413e8950  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_SpellItem {
// src: RTTI
class Actor;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// The script virtual machine's interface as the native stubs see it; only passed on here.
struct IVirtualMachine;

// The script variable as the unit's object lookup takes it; only passed on by reference here.
struct LocalVariable;

namespace BSScript
{
	namespace Internal
	{
		class VirtualMachine;
	}
}

// A script variable's type word: a raw type code in the low half.
struct TypeInfo
{
	TypeInfo() {}
	explicit TypeInfo(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct BSScript_Variable
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit BSScript_Variable(int abValue)
	{
		uiValue = 0;
		VarType = TypeInfo(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~BSScript_Variable() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (VarType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	BSScript_Variable& operator=(BSScript_Variable&& arOther)
	{
		std::swap(arOther.VarType, VarType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	// src: PC_PDB_2019 BSScript::Variable
	TypeInfo VarType;  // 00
	// src: PC_PDB_2019 BSScript::Variable
	uint64_t uiValue;            // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_SpellItem_ExtractFromVariable_BGSActorBindings_2(const LocalVariable& arVariable, IVirtualMachine& arVM);

// The native call stub for a no-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it and stores the boolean result in arRetValue.
// Returns false when the object cannot be resolved.
bool BSScript_NativeFunction0_StubHandler_CallStub_SpellItem(LocalVariable& arSelf, bool (*apStub)(IVirtualMachine*, unsigned int, Actor*),
	BSScript::Internal::VirtualMachine* apVM, unsigned int auiStackID, BSScript_Variable& arRetValue)
{
	Actor* pSelf = BSScript_TypeTraits_SpellItem_ExtractFromVariable_BGSActorBindings_2(arSelf, *reinterpret_cast<IVirtualMachine*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		BSScript_Variable kResult(apStub(reinterpret_cast<IVirtualMachine*>(apVM), auiStackID, pSelf));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_SpellItem

// @f4 0x1413e8a10  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_SpellItem_bool {
// src: RTTI
class Actor;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// The script virtual machine's interface as the native stubs see it; only passed on here.
struct IVirtualMachine;

// The script variable as the unit's object lookup takes it; only passed on by reference here.
struct LocalVariable;

// The virtual machine as the stub handlers receive it; only passed on here.
struct VirtualMachine;

// The native function's two arguments; only passed on here.
struct Param1;
struct Param2;

// A script variable's type word: a raw type code in the low half.
struct TypeInfo
{
	TypeInfo() {}
	explicit TypeInfo(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct BSScript_Variable
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit BSScript_Variable(int abValue)
	{
		uiValue = 0;
		VarType = TypeInfo(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~BSScript_Variable() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (VarType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	BSScript_Variable& operator=(BSScript_Variable&& arOther)
	{
		std::swap(arOther.VarType, VarType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo VarType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_SpellItem_ExtractFromVariable_BGSActorBindings_2(const LocalVariable& arVariable, IVirtualMachine& arVM);

// The native call stub for a two-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it with the two arguments and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool BSScript_NativeFunction2_StubHandler_CallStub_SpellItem_bool(LocalVariable& arSelf,
	bool (*apStub)(IVirtualMachine*, unsigned int, Actor*, Param1*, Param2*),
	Param1* p1, Param2* p2,
	VirtualMachine* apVM, unsigned int auiStackID, BSScript_Variable& arRetValue)
{
	Actor* pSelf = BSScript_TypeTraits_SpellItem_ExtractFromVariable_BGSActorBindings_2(arSelf, *reinterpret_cast<IVirtualMachine*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		BSScript_Variable kResult(apStub(reinterpret_cast<IVirtualMachine*>(apVM), auiStackID, pSelf, p1, p2));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_SpellItem_bool

// @f4 0x1413e8bc0  game/script/BGSGameScriptDelayFunctor.h:136
namespace ns_GameScript_ConcreteDelayFunctorFactory_GameScript_CastFunctor_21_Create {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
// MemoryManager::UpdateInitState (protected static in the game)
void MemoryManager_UpdateInitState(MemoryManager* apManager, unsigned int* apInitState);

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T> static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->iRefCount); }
    template <class T> static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject = 0) : pPtr(apObject) { if (pPtr) RefManager::Acquire(pPtr); }
    ~BSTSmartPointer() { if (pPtr) RefManager::Release(pPtr); }
    BSTSmartPointer& operator=(T* apObject)
    {
        BSTSmartPointer kTemp(apObject);
        if (pPtr != kTemp.pPtr)
        {
            T* pOld = pPtr;
            pPtr = kTemp.pPtr;
            kTemp.pPtr = pOld;
        }
        return *this;
    }
    T* pPtr;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : iRefCount(0) {}
    long iRefCount;
};

// A reference handle; its default constructor clears it.
struct ObjectRefHandle
{
    ObjectRefHandle() : uiHandle(0) {}
    unsigned int uiHandle;
};

namespace BSScript { class Variable; }

namespace GameScript
{
class DelayFunctor : public BSIntrusiveRefCounted
{
public:
    DelayFunctor() : uiStackID(0) {}
    virtual ~DelayFunctor();
    virtual void Run(BSScript::Variable& arResult) = 0;
    void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }
    unsigned int uiStackID;
};

class DelayFunctorFactory
{
public:
    virtual ~DelayFunctorFactory();
    virtual void Create(BSTSmartPointer<DelayFunctor>& apNewObj) const = 0;
};

template <class T, unsigned int ID>
class ConcreteDelayFunctorFactory : public DelayFunctorFactory
{
public:
    virtual void Create(BSTSmartPointer<DelayFunctor>& apNewObj) const;
};

template <class T, unsigned int ID>
void ConcreteDelayFunctorFactory<T, ID>::Create(BSTSmartPointer<DelayFunctor>& apNewObj) const
{
    apNewObj = new T();
}

// A pointer member whose default constructor clears it.
struct ObjectPointer
{
    ObjectPointer() : pObject(0) {}
    void* pObject;
};

class PointerFunctorBase : public DelayFunctor
{
public:
    PointerFunctorBase() {}
    ObjectPointer kUnk10;
};

namespace
{
class CastFunctor : public PointerFunctorBase
{
public:
    CastFunctor() : uiUnk20(0), pUnk28(0) {}
    virtual ~CastFunctor();
    virtual void Run(BSScript::Variable& arResult);
    ObjectPointer kUnk18;
    unsigned int uiUnk20;
    void* pUnk28;
};
}

// src: PC_PDB_2019 0x1413e8bc0
template class ConcreteDelayFunctorFactory<CastFunctor, 21>;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_GameScript_CastFunctor_21_Create

// @f4 0x1413e8c60  game/script/BGSGameScriptDelayFunctor.h:140
namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_CastFunctor {
namespace GameScript {
namespace {
class CastFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kCastFunctorTypeID = 21;

// src: RTTI identifies the functor and its type ID in the factory specialization.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<CastFunctor, kCastFunctorTypeID>*)
{
    return kCastFunctorTypeID;
}
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_CastFunctor

// @f4 0x1413e8c70  game/script/bindings/BGSSpellItemBindings.cpp:90
namespace ns_GameScript_CastFunctor_GetType {
namespace GameScript {
namespace {
class CastFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const CastFunctor*)
{
    return ::GameScript::DelayFunctor::FUNCTOR_CAST;
}
}
}   // namespace ns_GameScript_CastFunctor_GetType

// @f4 0x1413e8c80  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_SpellItem_bool_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction0_SpellItem_bool {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_SpellItem_bool_HasStub(BSScript_NativeFunction0_SpellItem_bool* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_SpellItem_bool_HasStub

// @f4 0x1413e8c90  bsscript/bsscriptnativefunctionimpl.inl:160
class BSFile;
class NativeFunction2 {
public:
    bool BSScript_NativeFunction2_HasStub_SpellItem();

    void* vtable;

    uint8_t pad8[0x48];
    BSFile* pStub;
};

bool NativeFunction2::BSScript_NativeFunction2_HasStub_SpellItem()
{
    return pStub != 0;
}

// @f4 0x1413e8ca0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction3_HasStub_SpellItem {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction3 {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction3_HasStub_SpellItem(BSScript_NativeFunction3* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction3_HasStub_SpellItem

// @f4 0x1413e8cb0  game/script/bindings/BGSSpellItemBindings.cpp:83
// Always true (a trivial override).
bool GameScript_CastFunctor_IsLatent()
{
    return true;
}

// @f4 0x1413e8cc0  bsscript/bsscripttypetraits.h:94
class NiObject {
public:
    bool BSScript_SelfTraits_SpellItem_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_SpellItem_IsValid()
{
    return vtable != 0;
}

// @f4 0x1413e8cd0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_SpellItem_bool_MarshallAndDispatch {
class SpellItem;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    uint64_t kSelf_VarType;
    uint64_t kSelf_uiValue;
    uint32_t uiSize;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t sName;
    uint64_t sObjName;
    uint64_t sStateName;
    uint64_t kRetType;
    uint64_t kDescTable_pEntries;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t sDocString;
    Callback pStub;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool BSScript_NativeFunction0_StubHandler_CallStub_SpellItem(BSScript::Variable& baseValue, BSScript::NativeFunction0<SpellItem, bool>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_SpellItem(arSelf, pStub, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<SpellItem, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_SpellItem_bool_MarshallAndDispatch

// @f4 0x1413e8d30  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_SpellItem_bool {
class SpellItem;
class TESObjectREFR;

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t VarType;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } uiValue;
};

class StackFrame {
public:
    Stack* rkParent;
    void* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t kSelf_uiValue;
    uint32_t uiSize;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
TESObjectREFR* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction2_StubHandler_CallStub_SpellItem_bool(BSScript::Variable& baseValue, void* callback, TESObjectREFR* arg1, TESObjectREFR* arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* pStub;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<SpellItem, bool, TESObjectREFR*, TESObjectREFR*>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    TESObjectREFR* p1 = 0 < arStackFrame.uiSize ? BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.rkParent, &arStackFrame, 0, uipageHint), arVM) : nullptr;
    TESObjectREFR* p2 = 1 < arStackFrame.uiSize ? BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.rkParent, &arStackFrame, 1, uipageHint), arVM) : nullptr;
    return BSScript_NativeFunction2_StubHandler_CallStub_SpellItem_bool(arSelf, pStub, p1, p2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_SpellItem_bool

// @f4 0x1413e8e10  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction3_MarshallAndDispatch_SpellItem {
class Actor;
class SpellItem;
class TESObjectREFR;

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t VarType;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } uiValue;
};

class StackFrame {
public:
    Variable& GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const;
public:
    Stack* rkParent;
    void* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t kSelf_uiValue;
    uint32_t uiSize;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
inline BSScript::Variable& BSScript::StackFrame::GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const { return *BSScript_Stack_GetStackFrameVariable(rkParent, this, auiIndex, auiPageHint); }
Actor* BSScript_TypeTraits_Actor_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
TESObjectREFR* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction3_StubHandler_CallStub_SpellItem(BSScript::Variable& baseValue, void* callback, TESObjectREFR* arg1, Actor* arg2, TESObjectREFR* arg3, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

namespace BSScript {

template <class Base, class R, class A1, class A2, class A3>
class NativeFunction3 {
public:
    virtual ~NativeFunction3() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* pStub;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction3<SpellItem, bool, TESObjectREFR*, Actor*, TESObjectREFR*>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    TESObjectREFR* p1 = 0 < arStackFrame.uiSize ? BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(&arStackFrame.GetVariable(0, uipageHint), arVM) : nullptr;
    Actor* p2 = 1 < arStackFrame.uiSize ? BSScript_TypeTraits_Actor_ExtractFromVariable(&arStackFrame.GetVariable(1, uipageHint), arVM) : nullptr;
    TESObjectREFR* p3 = 2 < arStackFrame.uiSize ? BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(&arStackFrame.GetVariable(2, uipageHint), arVM) : nullptr;
    return BSScript_NativeFunction3_StubHandler_CallStub_SpellItem(arSelf, pStub, p1, p2, p3, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction3_MarshallAndDispatch_SpellItem

// @f4 0x142ad9d20  bscore/bscoremath.h:47
extern float DEG_1_BGSSpellItemBindings;
extern float DEG_15_BGSSpellItemBindings;

// Derives one global setting from another at startup.
void init_DEG_15_BGSSpellItemBindings()
{
    DEG_15_BGSSpellItemBindings = DEG_1_BGSSpellItemBindings * 15.0f;
}

// @f4 0x142ad9d40  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSSpellItemBindings {
extern float DEG_TO_RAD_BGSSpellItemBindings;
extern float DEG_1_BGSSpellItemBindings;

void init_DEG_1_BGSSpellItemBindings()
{
    DEG_1_BGSSpellItemBindings = DEG_TO_RAD_BGSSpellItemBindings;
}
}   // namespace ns_init_DEG_1_BGSSpellItemBindings

// @f4 0x142ad9d60  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSSpellItemBindings[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSSpellItemBindings()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSSpellItemBindings, 0);
}

// @f4 0x142ad9d70  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSSpellItemBindings {
extern float fHk2BSScaleSC_BGSSpellItemBindings;
extern float fBS2HkScaleSC_BGSSpellItemBindings;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSSpellItemBindings()
{
    fBS2HkScaleSC_BGSSpellItemBindings = 1.0f / fHk2BSScaleSC_BGSSpellItemBindings;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSSpellItemBindings

// @f4 0x142ad9d90  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSpellItemBindings {
extern float DEG_15_BGSSpellItemBindings;
extern float fMaxAngleToConsiderForwardC_BGSSpellItemBindings;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSpellItemBindings()
{
    fMaxAngleToConsiderForwardC_BGSSpellItemBindings = DEG_15_BGSSpellItemBindings;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSpellItemBindings

// @f4 0x142ad9db0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSSpellItemBindings {
extern float DEG_1_BGSSpellItemBindings;
extern float fSmallAngleS_BGSSpellItemBindings;

void init_Movement_Constants_fSmallAngleS_BGSSpellItemBindings()
{
    fSmallAngleS_BGSSpellItemBindings = DEG_1_BGSSpellItemBindings;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSSpellItemBindings

// @f4 0x142ad9dd0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSSpellItemBindings {
extern float DEG_1_BGSSpellItemBindings;
extern float fSmallAngleSpeedS_BGSSpellItemBindings;

void init_Movement_Constants_fSmallAngleSpeedS_BGSSpellItemBindings()
{
    fSmallAngleSpeedS_BGSSpellItemBindings = DEG_1_BGSSpellItemBindings;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSSpellItemBindings

// @f4 0x142ad9df0  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSSpellItemBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSSpellItemBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSSpellItemBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSSpellItemBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSSpellItemBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSSpellItemBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSSpellItemBindings

// @f4 0x142ad9e20  game/script/bindings/BGSSpellItemBindings.cpp:108
// GameScript::`anonymous namespace'::`dynamic initializer for 'sCastFunctorFactory' // src: PDB 1.10.155

extern unsigned char sCastFunctorFactory[];                       // sCastFunctorFactory
void GameScript_DelayFunctorFactory_RegisterFactory(int, __int64);                           // GameScript::DelayFunctorFactory::RegisterFactory // src: PDB 1.10.155
__int64 atexit_atonexit(__int64);                             // atexit
void atexit_GameScript_sCastFunctorFactory();                                       // atexit destructor for sCastFunctorFactory

void init_GameScript_sCastFunctorFactory()
{
    GameScript_DelayFunctorFactory_RegisterFactory(GameScript::DelayFunctor::FUNCTOR_CAST, (__int64)sCastFunctorFactory);
    atexit_atonexit((__int64)&atexit_GameScript_sCastFunctorFactory);
}

// @f4 0x142ad9e50  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSSpellItemBindings {
extern unsigned char sEmptyStateNameC_BGSSpellItemBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSSpellItemBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSSpellItemBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSSpellItemBindings, "");
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSSpellItemBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSSpellItemBindings

// @f4 0x142ad9e80  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSSpellItemBindings {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSSpellItemBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSSpellItemBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSSpellItemBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSSpellItemBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSSpellItemBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSSpellItemBindings

// @f4 0x142ad9eb0  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSSpellItemBindings {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSSpellItemBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSSpellItemBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSSpellItemBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSSpellItemBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSSpellItemBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSSpellItemBindings

// @f4 0x142ad9ee0  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSSpellItemBindings {
extern unsigned char sUngroupedPropertyGroupNameC_BGSSpellItemBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSSpellItemBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSSpellItemBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSSpellItemBindings, "");
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSSpellItemBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSSpellItemBindings

// @f4 0x142ad9f10  game/script/BGSGameScriptUtils.h:49
namespace ns_init_ScriptShared_sUserFlagConditional_BGSSpellItemBindings {
class BSFixedString;
extern BSFixedString sUserFlagConditional_BGSSpellItemBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_ScriptShared_sUserFlagConditional_BGSSpellItemBindings();
int atexit_atonexit(void (*cleanup)());

void init_ScriptShared_sUserFlagConditional_BGSSpellItemBindings()
{
    BSFixedString_ctor_char(&sUserFlagConditional_BGSSpellItemBindings, "conditional");
    atexit_atonexit(atexit_ScriptShared_sUserFlagConditional_BGSSpellItemBindings);
}
}   // namespace ns_init_ScriptShared_sUserFlagConditional_BGSSpellItemBindings

// @f4 0x142ad9f40  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSSpellItemBindings {
extern float fBS2HkScaleSC_BGSSpellItemBindings;
extern float vBS2HkScaleSC_BGSSpellItemBindings;
extern float vBS2HkScaleSC_m128_f32_1_BGSSpellItemBindings;
extern float vBS2HkScaleSC_m128_f32_2_BGSSpellItemBindings;

void init_bhkConvert_vBS2HkScaleSC_BGSSpellItemBindings()
{
	vBS2HkScaleSC_BGSSpellItemBindings = fBS2HkScaleSC_BGSSpellItemBindings;
	vBS2HkScaleSC_m128_f32_1_BGSSpellItemBindings = fBS2HkScaleSC_BGSSpellItemBindings;
	vBS2HkScaleSC_m128_f32_2_BGSSpellItemBindings = fBS2HkScaleSC_BGSSpellItemBindings;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSSpellItemBindings

// @f4 0x142ad9f70  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSSpellItemBindings {
extern float fHk2BSScaleSC_BGSSpellItemBindings;
extern float vHk2BSScaleSC_BGSSpellItemBindings;
extern float vHk2BSScaleSC_m128_f32_1_BGSSpellItemBindings;
extern float vHk2BSScaleSC_m128_f32_2_BGSSpellItemBindings;

void init_bhkConvert_vHk2BSScaleSC_BGSSpellItemBindings()
{
	vHk2BSScaleSC_BGSSpellItemBindings = fHk2BSScaleSC_BGSSpellItemBindings;
	vHk2BSScaleSC_m128_f32_1_BGSSpellItemBindings = fHk2BSScaleSC_BGSSpellItemBindings;
	vHk2BSScaleSC_m128_f32_2_BGSSpellItemBindings = fHk2BSScaleSC_BGSSpellItemBindings;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSSpellItemBindings

// @f4 0x142bf9bb0
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// Original: dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries'. src: reasoned name (atexit NiPointer array destructor)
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

// @f4 0x142bf9c40
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSSpellItemBindings {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sBaseObjectNameC'

extern char sBaseObjectNameC_BGSSpellItemBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSSpellItemBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSSpellItemBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSSpellItemBindings

// @f4 0x142bf9c50
namespace ns_atexit_GameScript_sCastFunctorFactory {
// GameScript::ConcreteDelayFunctorFactory<CastFunctor, 21>
struct CastFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_GameScript_CastFunctor_21_vftable[];  // ConcreteDelayFunctorFactory<CastFunctor, 21> vftable
extern CastFunctorFactory sCastFunctorFactory;

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(CastFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<CastFunctor,21> (exit-time destructor of the global factory instance)
void CastFunctorFactory_DestroyGlobal()
{
    sCastFunctorFactory.vtable = GameScript_ConcreteDelayFunctorFactory_GameScript_CastFunctor_21_vftable;
    GameScript_DelayFunctorFactory_UnregisterFactory(GameScript::DelayFunctor::FUNCTOR_CAST);
    GameScript_DelayFunctorFactory_dtor(&sCastFunctorFactory);
}
}   // namespace ns_atexit_GameScript_sCastFunctorFactory

// @f4 0x142bf9c80
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSSpellItemBindings {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sEmptyStateNameC'

extern char sEmptyStateNameC_BGSSpellItemBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSSpellItemBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSSpellItemBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSSpellItemBindings

// @f4 0x142bf9c90
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSSpellItemBindings {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sSelfVarNameC'

extern char sSelfVarNameC_BGSSpellItemBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSSpellItemBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSSpellItemBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSSpellItemBindings

// @f4 0x142bf9ca0
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSSpellItemBindings {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sStateVarNameC'

extern char sStateVarNameC_BGSSpellItemBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSSpellItemBindings() { BSFixedString_dtor(&sStateVarNameC_BGSSpellItemBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSSpellItemBindings

// @f4 0x142bf9cb0
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSSpellItemBindings {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sUngroupedPropertyGroupNameC'

extern char sUngroupedPropertyGroupNameC_BGSSpellItemBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSSpellItemBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSSpellItemBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSSpellItemBindings

// @f4 0x142bf9cc0
namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSSpellItemBindings {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'ScriptShared::sUserFlagConditional'

extern char sUserFlagConditional_BGSSpellItemBindings;
void BSFixedString_dtor(void *object);

void atexit_ScriptShared_sUserFlagConditional_BGSSpellItemBindings() { BSFixedString_dtor(&sUserFlagConditional_BGSSpellItemBindings); }
}   // namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSSpellItemBindings
