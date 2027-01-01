// Functions of game/script/bindings/BGSActorBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <type_traits>
#include <intrin.h>
#include <cstdint>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "shared/BSScriptStackFrame.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "BSFixedString.h"
#include "shared/ScriptVirtualMachine.h"
#include "enums/BSScript_TypeInfo_RawType.h"
#include "types/GameScript_DelayFunctor.h"

namespace BSScript { class IVirtualMachine; }

// @f4 0x1413a0200  bsscript/bsscripttypetraitsobject.inl:340
namespace ns_BSScript_TypeTraits_BGSKeyword_GetFromStackFrame_BGSActorBindings {
// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* BSScript_Stack_GetStackFrameVariable(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument(BSScriptStackFrame* akFrame, uint32_t auiIndex, uint32_t auiPageHint, void* arVM)
{
    if (auiIndex < akFrame->size) {
        return BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(BSScript_Stack_GetStackFrameVariable(akFrame->parent, akFrame, auiIndex, auiPageHint), arVM);
    }
    return nullptr;
}
}   // namespace ns_BSScript_TypeTraits_BGSKeyword_GetFromStackFrame_BGSActorBindings

// @f4 0x1413a0240  bsscript/bsscripttypetraitsobject.inl:340
namespace ns_BSScript_TypeTraits_BGSOutfit_GetFromStackFrame {
// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* BSScript_Stack_GetStackFrameVariable(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* BSScript_TypeTraits_BGSOutfit_ExtractFromVariable(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument(BSScriptStackFrame* akFrame, uint32_t auiIndex, uint32_t auiPageHint, void* arVM)
{
    if (auiIndex < akFrame->size) {
        return BSScript_TypeTraits_BGSOutfit_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(akFrame->parent, akFrame, auiIndex, auiPageHint), arVM);
    }
    return nullptr;
}
}   // namespace ns_BSScript_TypeTraits_BGSOutfit_GetFromStackFrame

// @f4 0x1413a0280  bsscript/bsscripttypetraitsobject.inl:340
namespace ns_BSScript_TypeTraits_BGSPerk_GetFromStackFrame {
// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* BSScript_Stack_GetStackFrameVariable(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* BSScript_TypeTraits_BGSPerk_ExtractFromVariable(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument(BSScriptStackFrame* akFrame, uint32_t auiIndex, uint32_t auiPageHint, void* arVM)
{
    if (auiIndex < akFrame->size) {
        return BSScript_TypeTraits_BGSPerk_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(akFrame->parent, akFrame, auiIndex, auiPageHint), arVM);
    }
    return nullptr;
}
}   // namespace ns_BSScript_TypeTraits_BGSPerk_GetFromStackFrame

// @f4 0x1413a02c0  bsscript/bsscripttypetraitsobject.inl:340
namespace ns_BSScript_TypeTraits_BGSTextureSet_GetFromStackFrame {
// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* BSScript_Stack_GetStackFrameVariable(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* BSScript_TypeTraits_BGSTextureSet_ExtractFromVariable(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument(BSScriptStackFrame* akFrame, uint32_t auiIndex, uint32_t auiPageHint, void* arVM)
{
    if (auiIndex < akFrame->size) {
        return BSScript_TypeTraits_BGSTextureSet_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(akFrame->parent, akFrame, auiIndex, auiPageHint), arVM);
    }
    return nullptr;
}
}   // namespace ns_BSScript_TypeTraits_BGSTextureSet_GetFromStackFrame

// @f4 0x1413a0300  bsscript/bsscripttypetraitsobject.inl:340
namespace ns_BSScript_TypeTraits_BGSVoiceType_GetFromStackFrame {
// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* BSScript_Stack_GetStackFrameVariable(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* BSScript_TypeTraits_BGSVoiceType_ExtractFromVariable(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument(BSScriptStackFrame* akFrame, uint32_t auiIndex, uint32_t auiPageHint, void* arVM)
{
    if (auiIndex < akFrame->size) {
        return BSScript_TypeTraits_BGSVoiceType_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(akFrame->parent, akFrame, auiIndex, auiPageHint), arVM);
    }
    return nullptr;
}
}   // namespace ns_BSScript_TypeTraits_BGSVoiceType_GetFromStackFrame

// @f4 0x1413a0340  bsscript/bsscripttypetraitsobject.inl:340
namespace ns_BSScript_TypeTraits_EffectSetting_GetFromStackFrame {
// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* BSScript_Stack_GetStackFrameVariable(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* BSScript_TypeTraits_EffectSetting_ExtractFromVariable(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument(BSScriptStackFrame* akFrame, uint32_t auiIndex, uint32_t auiPageHint, void* arVM)
{
    if (auiIndex < akFrame->size) {
        return BSScript_TypeTraits_EffectSetting_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(akFrame->parent, akFrame, auiIndex, auiPageHint), arVM);
    }
    return nullptr;
}
}   // namespace ns_BSScript_TypeTraits_EffectSetting_GetFromStackFrame

// @f4 0x1413a0380  bsscript/bsscripttypetraitsobject.inl:340
namespace ns_BSScript_TypeTraits_SpellItem_GetFromStackFrame_BGSActorBindings_2 {
// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* BSScript_Stack_GetStackFrameVariable(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* BSScript_TypeTraits_SpellItem_ExtractFromVariable_BGSActorBindings_2(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument(BSScriptStackFrame* akFrame, uint32_t auiIndex, uint32_t auiPageHint, void* arVM)
{
    if (auiIndex < akFrame->size) {
        return BSScript_TypeTraits_SpellItem_ExtractFromVariable_BGSActorBindings_2(BSScript_Stack_GetStackFrameVariable(akFrame->parent, akFrame, auiIndex, auiPageHint), arVM);
    }
    return nullptr;
}
}   // namespace ns_BSScript_TypeTraits_SpellItem_GetFromStackFrame_BGSActorBindings_2

// @f4 0x1413a03c0  bsscript/bsscripttypetraitsobject.inl:340
namespace ns_BSScript_TypeTraits_TESCombatStyle_GetFromStackFrame {
// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* BSScript_Stack_GetStackFrameVariable(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* BSScript_TypeTraits_TESCombatStyle_ExtractFromVariable(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument(BSScriptStackFrame* akFrame, uint32_t auiIndex, uint32_t auiPageHint, void* arVM)
{
    if (auiIndex < akFrame->size) {
        return BSScript_TypeTraits_TESCombatStyle_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(akFrame->parent, akFrame, auiIndex, auiPageHint), arVM);
    }
    return nullptr;
}
}   // namespace ns_BSScript_TypeTraits_TESCombatStyle_GetFromStackFrame

// @f4 0x1413a0400  bsscript/bsscripttypetraitsobject.inl:340
namespace ns_BSScript_TypeTraits_TESFaction_GetFromStackFrame {
// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* BSScript_Stack_GetStackFrameVariable(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* BSScript_TypeTraits_TESFaction_ExtractFromVariable(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument(BSScriptStackFrame* akFrame, uint32_t auiIndex, uint32_t auiPageHint, void* arVM)
{
    if (auiIndex < akFrame->size) {
        return BSScript_TypeTraits_TESFaction_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(akFrame->parent, akFrame, auiIndex, auiPageHint), arVM);
    }
    return nullptr;
}
}   // namespace ns_BSScript_TypeTraits_TESFaction_GetFromStackFrame

// @f4 0x1413a0440  bsscript/bsscripttypetraitsobject.inl:340
namespace ns_BSScript_TypeTraits_TESForm_GetFromStackFrame_BGSActorBindings {
// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* BSScript_Stack_GetStackFrameVariable(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSActorBindings(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument(BSScriptStackFrame* akFrame, uint32_t auiIndex, uint32_t auiPageHint, void* arVM)
{
    if (auiIndex < akFrame->size) {
        return BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSActorBindings(BSScript_Stack_GetStackFrameVariable(akFrame->parent, akFrame, auiIndex, auiPageHint), arVM);
    }
    return nullptr;
}
}   // namespace ns_BSScript_TypeTraits_TESForm_GetFromStackFrame_BGSActorBindings

// @f4 0x1413a0480  bsscript/bsscripttypetraitsobject.inl:340
namespace ns_BSScript_TypeTraits_TESIdleForm_GetFromStackFrame {
// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* BSScript_Stack_GetStackFrameVariable(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* BSScript_TypeTraits_TESIdleForm_ExtractFromVariable(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument(BSScriptStackFrame* akFrame, uint32_t auiIndex, uint32_t auiPageHint, void* arVM)
{
    if (auiIndex < akFrame->size) {
        return BSScript_TypeTraits_TESIdleForm_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(akFrame->parent, akFrame, auiIndex, auiPageHint), arVM);
    }
    return nullptr;
}
}   // namespace ns_BSScript_TypeTraits_TESIdleForm_GetFromStackFrame

// @f4 0x1413a04c0  bsscript/bsscripttypetraitsobject.inl:340
namespace ns_BSScript_TypeTraits_TESObjectREFR_GetFromStackFrame {
// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* BSScript_Stack_GetStackFrameVariable(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument(BSScriptStackFrame* akFrame, uint32_t auiIndex, uint32_t auiPageHint, void* arVM)
{
    if (auiIndex < akFrame->size) {
        return BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(akFrame->parent, akFrame, auiIndex, auiPageHint), arVM);
    }
    return nullptr;
}
}   // namespace ns_BSScript_TypeTraits_TESObjectREFR_GetFromStackFrame

// @f4 0x1413a0500  bsscript/bsscripttypetraitsobject.inl:340
namespace ns_BSScript_TypeTraits_TESRace_GetFromStackFrame {
// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* BSScript_Stack_GetStackFrameVariable(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* BSScript_TypeTraits_TESRace_ExtractFromVariable(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument(BSScriptStackFrame* akFrame, uint32_t auiIndex, uint32_t auiPageHint, void* arVM)
{
    if (auiIndex < akFrame->size) {
        return BSScript_TypeTraits_TESRace_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(akFrame->parent, akFrame, auiIndex, auiPageHint), arVM);
    }
    return nullptr;
}
}   // namespace ns_BSScript_TypeTraits_TESRace_GetFromStackFrame

// @f4 0x1413a0540  bsscript/bsscripttypetraitsbool.inl:42
namespace ns_BSScript_TypeTraits_bool_GetFromStackFrame {
struct StackFrames;

struct StackFrame
{
    StackFrames* rkParent;
    std::aligned_storage<0x30, 8>::type frameState;
    uint32_t uiSize;
};

enum ScriptValueType
{
    ScriptBoolean = 5
};

struct ScriptValue
{
    uint64_t type;
    uint64_t data;
};

ScriptValue* BSScript_Stack_GetStackFrameVariable(StackFrames* stack, StackFrame* frame, uint32_t index, uint32_t pageHint);
ScriptValueType BSScript_TypeInfo_GetRawType(const ScriptValue* value);

bool BSScript_TypeTraits_bool_GetFromStackFrame(StackFrame* akFrame, uint32_t auiIndex, uint32_t auiPageHint, BSScript::IVirtualMachine& arVM)
{
    if (auiIndex < akFrame->uiSize)
    {
        ScriptValue* value = BSScript_Stack_GetStackFrameVariable(akFrame->rkParent, akFrame, auiIndex, auiPageHint);
        if (BSScript_TypeInfo_GetRawType(value) == ScriptBoolean)
            return value->data ? true : false;
        return false;
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_bool_GetFromStackFrame

// @f4 0x1413a05a0  game/script/BGSGameScriptDelayFunctor.h:140
namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_AttachAshPileFunctor {
namespace GameScript {
namespace {
class AttachAshPileFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kAttachAshPileFunctorTypeID = 13;

// src: RTTI identifies the functor and its type ID in the factory specialization.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<AttachAshPileFunctor, kAttachAshPileFunctorTypeID>*)
{
    return kAttachAshPileFunctorTypeID;
}
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_AttachAshPileFunctor

// @f4 0x1413a05b0  game/script/BGSGameScriptDelayFunctor.h:140
namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_MoveToPackLocFunctor {
namespace GameScript {
namespace {
class MoveToPackLocFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kMoveToPackLocFunctorTypeID = 10;

// src: RTTI identifies the functor and its type ID in the factory specialization.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<MoveToPackLocFunctor, kMoveToPackLocFunctorTypeID>*)
{
    return kMoveToPackLocFunctorTypeID;
}
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_MoveToPackLocFunctor

// @f4 0x1413a05c0  game/script/BGSGameScriptDelayFunctor.h:140
namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_ResurrectFunctor {
namespace GameScript {
namespace {
class ResurrectFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kResurrectFunctorTypeID = 20;

// src: RTTI identifies the functor and its type ID in the factory specialization.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<ResurrectFunctor, kResurrectFunctorTypeID>*)
{
    return kResurrectFunctorTypeID;
}
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_ResurrectFunctor

// @f4 0x1413a05d0  game/script/bindings/BGSActorBindings.cpp:191
namespace ns_GameScript_AttachAshPileFunctor_GetType {
namespace GameScript {
namespace {
class AttachAshPileFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const AttachAshPileFunctor*)
{
    return ::GameScript::DelayFunctor::FUNCTOR_ATTACH_ASH_PILE;
}
}
}   // namespace ns_GameScript_AttachAshPileFunctor_GetType

// @f4 0x1413a05e0  game/script/bindings/BGSActorBindings.cpp:1760
namespace ns_GameScript_MoveToPackLocFunctor_GetType {
namespace GameScript {
namespace {
class MoveToPackLocFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const MoveToPackLocFunctor*)
{
    return ::GameScript::DelayFunctor::FUNCTOR_MOVE_TO_PACK_LOC;
}
}
}   // namespace ns_GameScript_MoveToPackLocFunctor_GetType

// @f4 0x1413a05f0  game/script/bindings/BGSActorBindings.cpp:386
namespace ns_GameScript_ResurrectFunctor_GetType {
namespace GameScript {
namespace {
class ResurrectFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const ResurrectFunctor*)
{
    return ::GameScript::DelayFunctor::FUNCTOR_RESURRECT;
}
}
}   // namespace ns_GameScript_ResurrectFunctor_GetType

// @f4 0x1413a0600  bsscript/bsscriptnativefunctionimpl.inl:160
// The part of a script native-function wrapper this override looks at.
struct NativeFunctionState0600
{
    void* unk00;                     // 0x00
    void* unk08;                     // 0x08
    void* sName;                     // 0x10
    void* sObjName;                     // 0x18
    void* sStateName;                     // 0x20
    void* kRetType;                     // 0x28
    void* kDescTable_pEntries;                     // 0x30
    void* unk38;                     // 0x38
    void* unk40;                     // 0x40
    void* sDocString;                     // 0x48
    void* pStub;               // 0x50
};

// Reports whether the call has a bound object.
bool BSScript_NativeFunction0_Actor_int_HasStub(const NativeFunctionState0600* function)
{
    return function->pStub != 0;
}

// @f4 0x1413a0610  bsscript/bsscriptnativefunctionimpl.inl:160
// The part of a script native-function wrapper this override looks at.
struct NativeFunctionState0610
{
    void* unk00;                     // 0x00
    void* unk08;                     // 0x08
    void* sName;                     // 0x10
    void* sObjName;                     // 0x18
    void* sStateName;                     // 0x20
    void* kRetType;                     // 0x28
    void* kDescTable_pEntries;                     // 0x30
    void* unk38;                     // 0x38
    void* unk40;                     // 0x40
    void* sDocString;                     // 0x48
    void* pStub;               // 0x50
};

// Reports whether the call has a bound object.
bool BSScript_NativeFunction0_Actor_unsigned_int_HasStub(const NativeFunctionState0610* function)
{
    return function->pStub != 0;
}

// @f4 0x1413a0620  bsscript/bsscriptnativefunctionimpl.inl:160
// The part of a script native-function wrapper this override looks at.
struct NativeFunctionState0620
{
    void* unk00;                     // 0x00
    void* unk08;                     // 0x08
    void* sName;                     // 0x10
    void* sObjName;                     // 0x18
    void* sStateName;                     // 0x20
    void* kRetType;                     // 0x28
    void* kDescTable_pEntries;                     // 0x30
    void* unk38;                     // 0x38
    void* unk40;                     // 0x40
    void* sDocString;                     // 0x48
    void* pStub;               // 0x50
};

// Reports whether the call has a bound object.
bool BSScript_NativeFunction0_Actor_float_HasStub(const NativeFunctionState0620* function)
{
    return function->pStub != 0;
}

// @f4 0x1413a0630  bsscript/bsscriptnativefunctionimpl.inl:160
// The part of a script native-function wrapper this override looks at.
struct NativeFunctionState0630
{
    void* unk00;                     // 0x00
    void* unk08;                     // 0x08
    void* sName;                     // 0x10
    void* sObjName;                     // 0x18
    void* sStateName;                     // 0x20
    void* kRetType;                     // 0x28
    void* kDescTable_pEntries;                     // 0x30
    void* unk38;                     // 0x38
    void* unk40;                     // 0x40
    void* sDocString;                     // 0x48
    void* pStub;               // 0x50
};

// Reports whether the call has a bound object.
bool BSScript_NativeFunction0_Actor_Actor_HasStub(const NativeFunctionState0630* function)
{
    return function->pStub != 0;
}

// @f4 0x1413a0640  bsscript/bsscriptnativefunctionimpl.inl:160
// The part of a script native-function wrapper this override looks at.
struct NativeFunctionState0640
{
    void* unk00;                     // 0x00
    void* unk08;                     // 0x08
    void* sName;                     // 0x10
    void* sObjName;                     // 0x18
    void* sStateName;                     // 0x20
    void* kRetType;                     // 0x28
    void* kDescTable_pEntries;                     // 0x30
    void* unk38;                     // 0x38
    void* unk40;                     // 0x40
    void* sDocString;                     // 0x48
    void* pStub;               // 0x50
};

// Reports whether the call has a bound object.
bool BSScript_NativeFunction0_Actor_TESFaction_HasStub(const NativeFunctionState0640* function)
{
    return function->pStub != 0;
}

// @f4 0x1413a0650  bsscript/bsscriptnativefunctionimpl.inl:160
// The part of a script native-function wrapper this override looks at.
struct NativeFunctionState0650
{
    void* unk00;                     // 0x00
    void* unk08;                     // 0x08
    void* sName;                     // 0x10
    void* sObjName;                     // 0x18
    void* sStateName;                     // 0x20
    void* kRetType;                     // 0x28
    void* kDescTable_pEntries;                     // 0x30
    void* unk38;                     // 0x38
    void* unk40;                     // 0x40
    void* sDocString;                     // 0x48
    void* pStub;               // 0x50
};

// Reports whether the call has a bound object.
bool BSScript_NativeFunction0_Actor_TESNPC_HasStub(const NativeFunctionState0650* function)
{
    return function->pStub != 0;
}

// @f4 0x1413a0660  bsscript/bsscriptnativefunctionimpl.inl:160
// The part of a script native-function wrapper this override looks at.
struct NativeFunctionState0660
{
    void* unk00;                     // 0x00
    void* unk08;                     // 0x08
    void* sName;                     // 0x10
    void* sObjName;                     // 0x18
    void* sStateName;                     // 0x20
    void* kRetType;                     // 0x28
    void* kDescTable_pEntries;                     // 0x30
    void* unk38;                     // 0x38
    void* unk40;                     // 0x40
    void* sDocString;                     // 0x48
    void* pStub;               // 0x50
};

// Reports whether the call has a bound object.
bool BSScript_NativeFunction0_Actor_TESObjectARMO_HasStub(const NativeFunctionState0660* function)
{
    return function->pStub != 0;
}

// @f4 0x1413a0670  bsscript/bsscriptnativefunctionimpl.inl:160
// The part of a script native-function wrapper this override looks at.
struct NativeFunctionState0670
{
    void* unk00;                     // 0x00
    void* unk08;                     // 0x08
    void* sName;                     // 0x10
    void* sObjName;                     // 0x18
    void* sStateName;                     // 0x20
    void* kRetType;                     // 0x28
    void* kDescTable_pEntries;                     // 0x30
    void* unk38;                     // 0x38
    void* unk40;                     // 0x40
    void* sDocString;                     // 0x48
    void* pStub;               // 0x50
};

// Reports whether the call has a bound object.
bool BSScript_NativeFunction0_Actor_TESObjectREFR_HasStub(const NativeFunctionState0670* function)
{
    return function->pStub != 0;
}

// @f4 0x1413a0680  bsscript/bsscriptnativefunctionimpl.inl:160
// The part of a script native-function wrapper this override looks at.
struct NativeFunctionState0680
{
    void* unk00;                     // 0x00
    void* unk08;                     // 0x08
    void* sName;                     // 0x10
    void* sObjName;                     // 0x18
    void* sStateName;                     // 0x20
    void* kRetType;                     // 0x28
    void* kDescTable_pEntries;                     // 0x30
    void* unk38;                     // 0x38
    void* unk40;                     // 0x40
    void* sDocString;                     // 0x48
    void* pStub;               // 0x50
};

// Reports whether the call has a bound object.
bool BSScript_NativeFunction0_Actor_TESPackage_HasStub(const NativeFunctionState0680* function)
{
    return function->pStub != 0;
}

// @f4 0x1413a0690  bsscript/bsscriptnativefunctionimpl.inl:160
// The part of a script native-function wrapper this override looks at.
struct NativeFunctionState0690
{
    void* unk00;                     // 0x00
    void* unk08;                     // 0x08
    void* sName;                     // 0x10
    void* sObjName;                     // 0x18
    void* sStateName;                     // 0x20
    void* kRetType;                     // 0x28
    void* kDescTable_pEntries;                     // 0x30
    void* unk38;                     // 0x38
    void* unk40;                     // 0x40
    void* sDocString;                     // 0x48
    void* pStub;               // 0x50
};

// Reports whether the call has a bound object.
bool BSScript_NativeFunction0_Actor_TESRace_HasStub(const NativeFunctionState0690* function)
{
    return function->pStub != 0;
}

// @f4 0x1413a06a0  bsscript/bsscriptnativefunctionimpl.inl:160
// The part of a script native-function wrapper this override looks at.
struct NativeFunctionState06A0
{
    void* unk00;                     // 0x00
    void* unk08;                     // 0x08
    void* sName;                     // 0x10
    void* sObjName;                     // 0x18
    void* sStateName;                     // 0x20
    void* kRetType;                     // 0x28
    void* kDescTable_pEntries;                     // 0x30
    void* unk38;                     // 0x38
    void* unk40;                     // 0x40
    void* sDocString;                     // 0x48
    void* pStub;               // 0x50
};

// Reports whether the call has a bound object.
bool BSScript_NativeFunction0_Actor_BSScript_ArrayWrapper_Actor_HasStub(const NativeFunctionState06A0* function)
{
    return function->pStub != 0;
}

// @f4 0x1413a06b0  bsscript/bsscriptnativefunctionimpl.inl:160
// The part of a script native-function wrapper this override looks at.
struct NativeFunctionState06B0
{
    void* unk00;                     // 0x00
    void* unk08;                     // 0x08
    void* sName;                     // 0x10
    void* sObjName;                     // 0x18
    void* sStateName;                     // 0x20
    void* kRetType;                     // 0x28
    void* kDescTable_pEntries;                     // 0x30
    void* unk38;                     // 0x38
    void* unk40;                     // 0x40
    void* sDocString;                     // 0x48
    void* pStub;               // 0x50
};

// Reports whether the call has a bound object.
bool BSScript_NativeFunction0_Actor_void_HasStub(const NativeFunctionState06B0* function)
{
    return function->pStub != 0;
}

// @f4 0x1413a06c0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_Actor_bool_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction0_Actor_bool {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_Actor_bool_HasStub(BSScript_NativeFunction0_Actor_bool* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_Actor_bool_HasStub

// @f4 0x1413a06d0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_Actor_int_unsigned_int_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction1_Actor_int_unsigned_int {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_Actor_int_unsigned_int_HasStub(BSScript_NativeFunction1_Actor_int_unsigned_int* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_int_unsigned_int_HasStub

// @f4 0x1413a06e0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_Actor_int_Actor_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction1_Actor_int_Actor_ptr {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_Actor_int_Actor_HasStub(BSScript_NativeFunction1_Actor_int_Actor_ptr* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_int_Actor_HasStub

// @f4 0x1413a06f0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_Actor_int_TESFaction_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction1_Actor_int_TESFaction_ptr {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_Actor_int_TESFaction_HasStub(BSScript_NativeFunction1_Actor_int_TESFaction_ptr* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_int_TESFaction_HasStub

// @f4 0x1413a0700  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_Actor_unsigned_int_Actor_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction1_Actor_unsigned_int_Actor_ptr {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_Actor_unsigned_int_Actor_HasStub(BSScript_NativeFunction1_Actor_unsigned_int_Actor_ptr* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_unsigned_int_Actor_HasStub

// @f4 0x1413a0710  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_Actor_unsigned_int_TESObjectREFR_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction1_Actor_unsigned_int_TESObjectREFR_ptr {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_Actor_unsigned_int_TESObjectREFR_HasStub(BSScript_NativeFunction1_Actor_unsigned_int_TESObjectREFR_ptr* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_unsigned_int_TESObjectREFR_HasStub

// @f4 0x1413a0720  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_Actor_SpellItem_unsigned_int_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction1_Actor_SpellItem_ptr_unsigned_int {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_Actor_SpellItem_unsigned_int_HasStub(BSScript_NativeFunction1_Actor_SpellItem_ptr_unsigned_int* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_SpellItem_unsigned_int_HasStub

// @f4 0x1413a0730  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_Actor_TESObjectWEAP_unsigned_int_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction1_Actor_TESObjectWEAP_ptr_unsigned_int {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_Actor_TESObjectWEAP_unsigned_int_HasStub(BSScript_NativeFunction1_Actor_TESObjectWEAP_ptr_unsigned_int* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_TESObjectWEAP_unsigned_int_HasStub

// @f4 0x1413a0740  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_Actor_void_BSFixedString_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction1_Actor_void_BSFixedString_ptr {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_Actor_void_BSFixedString_HasStub(BSScript_NativeFunction1_Actor_void_BSFixedString_ptr* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_void_BSFixedString_HasStub

// @f4 0x1413a0750  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_Actor_void_unsigned_int_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction1_Actor_void_unsigned_int {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_Actor_void_unsigned_int_HasStub(BSScript_NativeFunction1_Actor_void_unsigned_int* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_void_unsigned_int_HasStub

// @f4 0x1413a0760  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_Actor_void_Actor_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction1_Actor_void_Actor_ptr {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_Actor_void_Actor_HasStub(BSScript_NativeFunction1_Actor_void_Actor_ptr* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_void_Actor_HasStub

// @f4 0x1413a0770  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_Actor_void_BGSKeyword_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction1_Actor_void_BGSKeyword_ptr {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_Actor_void_BGSKeyword_HasStub(BSScript_NativeFunction1_Actor_void_BGSKeyword_ptr* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_void_BGSKeyword_HasStub

// @f4 0x1413a0780  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_Actor_void_BGSPerk_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction1_Actor_void_BGSPerk_ptr {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_Actor_void_BGSPerk_HasStub(BSScript_NativeFunction1_Actor_void_BGSPerk_ptr* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_void_BGSPerk_HasStub

// @f4 0x1413a0790  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_Actor_void_BGSTextureSet_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction1_Actor_void_BGSTextureSet_ptr {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_Actor_void_BGSTextureSet_HasStub(BSScript_NativeFunction1_Actor_void_BGSTextureSet_ptr* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_void_BGSTextureSet_HasStub

// @f4 0x1413a07a0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_Actor_void_BGSVoiceType_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction1_Actor_void_BGSVoiceType_ptr {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_Actor_void_BGSVoiceType_HasStub(BSScript_NativeFunction1_Actor_void_BGSVoiceType_ptr* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_void_BGSVoiceType_HasStub

// @f4 0x1413a07b0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_Actor_void_TESCombatStyle_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction1_Actor_void_TESCombatStyle_ptr {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_Actor_void_TESCombatStyle_HasStub(BSScript_NativeFunction1_Actor_void_TESCombatStyle_ptr* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_void_TESCombatStyle_HasStub

// @f4 0x1413a07c0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_Actor_void_TESFaction_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction1_Actor_void_TESFaction_ptr {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_Actor_void_TESFaction_HasStub(BSScript_NativeFunction1_Actor_void_TESFaction_ptr* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_void_TESFaction_HasStub

// @f4 0x1413a07d0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_Actor_void_TESForm_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction1_Actor_void_TESForm_ptr {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_Actor_void_TESForm_HasStub(BSScript_NativeFunction1_Actor_void_TESForm_ptr* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_void_TESForm_HasStub

// @f4 0x1413a07e0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_Actor_void_TESObjectREFR_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction1_Actor_void_TESObjectREFR_ptr {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_Actor_void_TESObjectREFR_HasStub(BSScript_NativeFunction1_Actor_void_TESObjectREFR_ptr* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_void_TESObjectREFR_HasStub

// @f4 0x1413a07f0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_Actor_void_TESRace_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction1_Actor_void_TESRace_ptr {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_Actor_void_TESRace_HasStub(BSScript_NativeFunction1_Actor_void_TESRace_ptr* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_void_TESRace_HasStub

// @f4 0x1413a0800  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_Actor_void_bool_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction1_Actor_void_bool {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_Actor_void_bool_HasStub(BSScript_NativeFunction1_Actor_void_bool* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_void_bool_HasStub

// @f4 0x1413a0810  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_Actor_bool_BSFixedString_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction1_Actor_bool_BSFixedString_ptr {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_Actor_bool_BSFixedString_HasStub(BSScript_NativeFunction1_Actor_bool_BSFixedString_ptr* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_bool_BSFixedString_HasStub

// @f4 0x1413a0820  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_Actor_bool_Actor_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction1_Actor_bool_Actor_ptr {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_Actor_bool_Actor_HasStub(BSScript_NativeFunction1_Actor_bool_Actor_ptr* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_bool_Actor_HasStub

// @f4 0x1413a0830  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_Actor_bool_BGSKeyword_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction1_Actor_bool_BGSKeyword_ptr {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_Actor_bool_BGSKeyword_HasStub(BSScript_NativeFunction1_Actor_bool_BGSKeyword_ptr* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_bool_BGSKeyword_HasStub

// @f4 0x1413a0840  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_Actor_bool_BGSPerk_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction1_Actor_bool_BGSPerk_ptr {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_Actor_bool_BGSPerk_HasStub(BSScript_NativeFunction1_Actor_bool_BGSPerk_ptr* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_bool_BGSPerk_HasStub

// @f4 0x1413a0850  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_Actor_bool_EffectSetting_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction1_Actor_bool_EffectSetting_ptr {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_Actor_bool_EffectSetting_HasStub(BSScript_NativeFunction1_Actor_bool_EffectSetting_ptr* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_bool_EffectSetting_HasStub

// @f4 0x1413a0860  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_Actor_bool_SpellItem_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction1_Actor_bool_SpellItem_ptr {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_Actor_bool_SpellItem_HasStub(BSScript_NativeFunction1_Actor_bool_SpellItem_ptr* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_bool_SpellItem_HasStub

// @f4 0x1413a0870  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_Actor_bool_TESFaction_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction1_Actor_bool_TESFaction_ptr {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_Actor_bool_TESFaction_HasStub(BSScript_NativeFunction1_Actor_bool_TESFaction_ptr* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_bool_TESFaction_HasStub

// @f4 0x1413a0880  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_Actor_bool_TESForm_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction1_Actor_bool_TESForm_ptr {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_Actor_bool_TESForm_HasStub(BSScript_NativeFunction1_Actor_bool_TESForm_ptr* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_bool_TESForm_HasStub

// @f4 0x1413a0890  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_Actor_bool_TESIdleForm_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction1_Actor_bool_TESIdleForm_ptr {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_Actor_bool_TESIdleForm_HasStub(BSScript_NativeFunction1_Actor_bool_TESIdleForm_ptr* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_bool_TESIdleForm_HasStub

// @f4 0x1413a08a0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_Actor_bool_TESObjectREFR_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction1_Actor_bool_TESObjectREFR_ptr {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_Actor_bool_TESObjectREFR_HasStub(BSScript_NativeFunction1_Actor_bool_TESObjectREFR_ptr* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_bool_TESObjectREFR_HasStub

// @f4 0x1413a08b0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_Actor_bool_bool_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction1_Actor_bool_bool {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_Actor_bool_bool_HasStub(BSScript_NativeFunction1_Actor_bool_bool* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_Actor_bool_bool_HasStub

// @f4 0x1413a08c0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_Actor_void_SpellItem_TESObjectREFR_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction2 {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_Actor_void_SpellItem_TESObjectREFR_HasStub(BSScript_NativeFunction2* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_Actor_void_SpellItem_TESObjectREFR_HasStub

// @f4 0x1413a08d0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_Actor_void_BSFixedString_float_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction2_Actor_void_BSFixedString_ptr_float {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_Actor_void_BSFixedString_float_HasStub(BSScript_NativeFunction2_Actor_void_BSFixedString_ptr_float* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_Actor_void_BSFixedString_float_HasStub

// @f4 0x1413a08e0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_Actor_void_float_float_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction2_Actor_void_float_float {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_Actor_void_float_float_HasStub(BSScript_NativeFunction2_Actor_void_float_float* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_Actor_void_float_float_HasStub

// @f4 0x1413a08f0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_Actor_void_float_bool_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction2_Actor_void_float_bool {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_Actor_void_float_bool_HasStub(BSScript_NativeFunction2_Actor_void_float_bool* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_Actor_void_float_bool_HasStub

// @f4 0x1413a0900  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_Actor_void_Actor_int_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction2_Actor_void_Actor_ptr_int {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_Actor_void_Actor_int_HasStub(BSScript_NativeFunction2_Actor_void_Actor_ptr_int* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_Actor_void_Actor_int_HasStub

// @f4 0x1413a0910  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_Actor_void_Actor_bool_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction2_Actor_void_Actor_ptr_bool {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_Actor_void_Actor_bool_HasStub(BSScript_NativeFunction2_Actor_void_Actor_ptr_bool* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_Actor_void_Actor_bool_HasStub

// @f4 0x1413a0920  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_Actor_void_BGSOutfit_bool_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction2_Actor_void_BGSOutfit_ptr_bool {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_Actor_void_BGSOutfit_bool_HasStub(BSScript_NativeFunction2_Actor_void_BGSOutfit_ptr_bool* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_Actor_void_BGSOutfit_bool_HasStub

// @f4 0x1413a0930  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_Actor_void_BGSPerk_bool_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction2_Actor_void_BGSPerk_ptr_bool {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_Actor_void_BGSPerk_bool_HasStub(BSScript_NativeFunction2_Actor_void_BGSPerk_ptr_bool* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_Actor_void_BGSPerk_bool_HasStub

// @f4 0x1413a0940  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_Actor_void_SpellItem_unsigned_int_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction2_Actor_void_SpellItem_ptr_unsigned_int {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_Actor_void_SpellItem_unsigned_int_HasStub(BSScript_NativeFunction2_Actor_void_SpellItem_ptr_unsigned_int* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_Actor_void_SpellItem_unsigned_int_HasStub

// @f4 0x1413a0950  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_Actor_void_TESFaction_int_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction2_Actor_void_TESFaction_ptr_int {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_Actor_void_TESFaction_int_HasStub(BSScript_NativeFunction2_Actor_void_TESFaction_ptr_int* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_Actor_void_TESFaction_int_HasStub

// @f4 0x1413a0960  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_Actor_void_TESForm_int_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction2_Actor_void_TESForm_ptr_int {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_Actor_void_TESForm_int_HasStub(BSScript_NativeFunction2_Actor_void_TESForm_ptr_int* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_Actor_void_TESForm_int_HasStub

// @f4 0x1413a0970  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_Actor_void_TESObjectREFR_bool_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction2_Actor_void_TESObjectREFR_ptr_bool {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_Actor_void_TESObjectREFR_bool_HasStub(BSScript_NativeFunction2_Actor_void_TESObjectREFR_ptr_bool* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_Actor_void_TESObjectREFR_bool_HasStub

// @f4 0x1413a0980  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_Actor_void_bool_bool_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction2_Actor_void_bool_bool {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_Actor_void_bool_bool_HasStub(BSScript_NativeFunction2_Actor_void_bool_bool* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_Actor_void_bool_bool_HasStub

// @f4 0x1413a0990  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_Actor_bool_BGSAction_TESObjectREFR_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction2 {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_Actor_bool_BGSAction_TESObjectREFR_HasStub(BSScript_NativeFunction2* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_Actor_bool_BGSAction_TESObjectREFR_HasStub

// @f4 0x1413a09a0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_Actor_bool_BGSAssociationType_Actor_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction2 {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_Actor_bool_BGSAssociationType_Actor_HasStub(BSScript_NativeFunction2* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_Actor_bool_BGSAssociationType_Actor_HasStub

// @f4 0x1413a09b0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_Actor_bool_SpellItem_bool_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction2_Actor_bool_SpellItem_ptr_bool {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_Actor_bool_SpellItem_bool_HasStub(BSScript_NativeFunction2_Actor_bool_SpellItem_ptr_bool* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_Actor_bool_SpellItem_bool_HasStub

// @f4 0x1413a09c0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_Actor_bool_TESIdleForm_TESObjectREFR_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction2 {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_Actor_bool_TESIdleForm_TESObjectREFR_HasStub(BSScript_NativeFunction2* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_Actor_bool_TESIdleForm_TESObjectREFR_HasStub

// @f4 0x1413a09d0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_Actor_bool_TESObjectREFR_float_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction2_Actor_bool_TESObjectREFR_ptr_float {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_Actor_bool_TESObjectREFR_float_HasStub(BSScript_NativeFunction2_Actor_bool_TESObjectREFR_ptr_float* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_Actor_bool_TESObjectREFR_float_HasStub

// @f4 0x1413a09e0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction3_Actor_void_BGSHeadPart_bool_bool_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction3_Actor_void_BGSHeadPart_ptr_bool_bool {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction3_Actor_void_BGSHeadPart_bool_bool_HasStub(BSScript_NativeFunction3_Actor_void_BGSHeadPart_ptr_bool_bool* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction3_Actor_void_BGSHeadPart_bool_bool_HasStub

// @f4 0x1413a09f0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction3_Actor_void_TESForm_bool_bool_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction3_Actor_void_TESForm_ptr_bool_bool {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction3_Actor_void_TESForm_bool_bool_HasStub(BSScript_NativeFunction3_Actor_void_TESForm_ptr_bool_bool* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction3_Actor_void_TESForm_bool_bool_HasStub

// @f4 0x1413a0a00  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction3_Actor_void_bool_bool_bool_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction3_Actor_void_bool_bool_bool {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction3_Actor_void_bool_bool_bool_HasStub(BSScript_NativeFunction3_Actor_void_bool_bool_bool* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction3_Actor_void_bool_bool_bool_HasStub

// @f4 0x1413a0a10  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction4_Actor_void_BSFixedString_bool_bool_bool_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction4 {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction4_Actor_void_BSFixedString_bool_bool_bool_HasStub(BSScript_NativeFunction4* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction4_Actor_void_BSFixedString_bool_bool_bool_HasStub

// @f4 0x1413a0a20  game/script/bindings/BGSActorBindings.cpp:184
// Always false (a trivial override).
bool GameScript_AttachAshPileFunctor_IsLatent()
{
    return false;
}

// @f4 0x1413a0a30  game/script/bindings/BGSActorBindings.cpp:1753
// Always true (a trivial override).
bool GameScript_MoveToPackLocFunctor_IsLatent()
{
    return true;
}

// @f4 0x1413a0a40  game/script/bindings/BGSActorBindings.cpp:379
// Always true (a trivial override).
bool GameScript_ResurrectFunctor_IsLatent()
{
    return true;
}

// @f4 0x1413a0a50  bsscript/bsscripttypetraits.h:94
class NiObject {
public:
    bool BSScript_SelfTraits_Actor_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_Actor_IsValid()
{
    return vtable != 0;
}

// @f4 0x1413a0a60  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_PathingCallbackMgr {
// GameScript::PathingCallbackMgr: the singleton object (destroyed through its virtual destructor).
class PathingCallbackMgr {
public:
    virtual ~PathingCallbackMgr();
};

extern PathingCallbackMgr* BSTSingletonSDMBase_pinstanceS_PathingCallbackMgr;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<GameScript::PathingCallbackMgr,BSTSingletonSDMOpStaticBuffer>
struct GameScript_PathingCallbackMgrSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_PathingCallbackMgrSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_PathingCallbackMgr) {
        BSTSingletonSDMBase_pinstanceS_PathingCallbackMgr->~PathingCallbackMgr();
        BSTSingletonSDMBase_pinstanceS_PathingCallbackMgr = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_PathingCallbackMgr

// @f4 0x1413a0a90  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_PathingCallbackMgr {
// GameScript::PathingCallbackMgr: the singleton object (destroyed through its virtual destructor).
class PathingCallbackMgr {
public:
    virtual ~PathingCallbackMgr();
};

extern PathingCallbackMgr* BSTSingletonSDMBase_pinstanceS_PathingCallbackMgr;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameScript::PathingCallbackMgr,BSTSingletonSDMOpStaticBuffer<GameScript::PathingCallbackMgr>>>
struct GameScript_PathingCallbackMgrSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_PathingCallbackMgrSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_PathingCallbackMgr) {
        BSTSingletonSDMBase_pinstanceS_PathingCallbackMgr->~PathingCallbackMgr();
        BSTSingletonSDMBase_pinstanceS_PathingCallbackMgr = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_PathingCallbackMgr

// @f4 0x1413a0ac0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_Actor_int_MarshallAndDispatch {
class Actor;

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
bool BSScript_NativeFunction0_StubHandler_CallStub_Actor_int(BSScript::Variable& baseValue, BSScript::NativeFunction0<Actor, int>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_Actor_int(arSelf, pStub, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<Actor, int>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_Actor_int_MarshallAndDispatch

// @f4 0x1413a0b20  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_Actor_unsigned_int_MarshallAndDispatch {
class Actor;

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
bool BSScript_NativeFunction0_StubHandler_CallStub_Actor_0_BGSActorBindings(BSScript::Variable& baseValue, BSScript::NativeFunction0<Actor, unsigned int>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_Actor_0_BGSActorBindings(arSelf, pStub, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<Actor, unsigned int>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_Actor_unsigned_int_MarshallAndDispatch

// @f4 0x1413a0b80  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_Actor_float_MarshallAndDispatch {
class Actor;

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
bool BSScript_NativeFunction0_StubHandler_CallStub_Actor_float(BSScript::Variable& baseValue, BSScript::NativeFunction0<Actor, float>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_Actor_float(arSelf, pStub, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<Actor, float>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_Actor_float_MarshallAndDispatch

// @f4 0x1413a0be0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_Actor_Actor_MarshallAndDispatch {
class Actor;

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
bool BSScript_NativeFunction0_StubHandler_CallStub_Actor_0_BGSActorBindings_2(BSScript::Variable& baseValue, BSScript::NativeFunction0<Actor, Actor*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_Actor_0_BGSActorBindings_2(arSelf, pStub, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<Actor, Actor*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_Actor_Actor_MarshallAndDispatch

// @f4 0x1413a0c40  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_Actor_TESFaction_MarshallAndDispatch {
class Actor;
class TESFaction;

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
bool BSScript_NativeFunction0_StubHandler_CallStub_Actor_TESFaction(BSScript::Variable& baseValue, BSScript::NativeFunction0<Actor, TESFaction*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_Actor_TESFaction(arSelf, pStub, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<Actor, TESFaction*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_Actor_TESFaction_MarshallAndDispatch

// @f4 0x1413a0ca0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_Actor_TESNPC_MarshallAndDispatch {
class Actor;
class TESNPC;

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
bool BSScript_NativeFunction0_StubHandler_CallStub_Actor_TESNPC(BSScript::Variable& baseValue, BSScript::NativeFunction0<Actor, TESNPC*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_Actor_TESNPC(arSelf, pStub, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<Actor, TESNPC*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_Actor_TESNPC_MarshallAndDispatch

// @f4 0x1413a0d00  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_Actor_TESObjectARMO_MarshallAndDispatch {
class Actor;
class TESObjectARMO;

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
bool BSScript_NativeFunction0_StubHandler_CallStub_TESObjectARMO(BSScript::Variable& baseValue, BSScript::NativeFunction0<Actor, TESObjectARMO*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_TESObjectARMO(arSelf, pStub, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<Actor, TESObjectARMO*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_Actor_TESObjectARMO_MarshallAndDispatch

// @f4 0x1413a0d60  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_Actor_TESObjectREFR_MarshallAndDispatch {
class Actor;
class TESObjectREFR;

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
bool BSScript_NativeFunction0_StubHandler_CallStub_Actor_TESObjectREFR(BSScript::Variable& baseValue, BSScript::NativeFunction0<Actor, TESObjectREFR*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_Actor_TESObjectREFR(arSelf, pStub, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<Actor, TESObjectREFR*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_Actor_TESObjectREFR_MarshallAndDispatch

// @f4 0x1413a0dc0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_Actor_TESPackage_MarshallAndDispatch {
class Actor;
class TESPackage;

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
bool BSScript_NativeFunction0_StubHandler_CallStub_Actor_TESPackage(BSScript::Variable& baseValue, BSScript::NativeFunction0<Actor, TESPackage*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_Actor_TESPackage(arSelf, pStub, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<Actor, TESPackage*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_Actor_TESPackage_MarshallAndDispatch

// @f4 0x1413a0e20  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_Actor_TESRace_MarshallAndDispatch {
class Actor;
class TESRace;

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
bool BSScript_NativeFunction0_StubHandler_CallStub_Actor_TESRace(BSScript::Variable& baseValue, BSScript::NativeFunction0<Actor, TESRace*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_Actor_TESRace(arSelf, pStub, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<Actor, TESRace*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_Actor_TESRace_MarshallAndDispatch

// @f4 0x1413a0e80  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_MarshallAndDispatch_Actor_ArrayWrapper {
class Actor;

namespace BSScript {

class IVirtualMachine;
class Stack;

template <class T>
class ArrayWrapper {};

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
bool BSScript_NativeFunction0_StubHandler_CallStub_Actor_ArrayWrapper(BSScript::Variable& baseValue, void* callback, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

namespace BSScript {

template <class Base, class R>
class NativeFunction0 {
public:
    virtual ~NativeFunction0() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* pStub;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction0<Actor, BSScript::ArrayWrapper<Actor*>>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_Actor_ArrayWrapper(arSelf, pStub, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction0_MarshallAndDispatch_Actor_ArrayWrapper

// @f4 0x1413a0ee0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_Actor_void_MarshallAndDispatch {
class Actor;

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
bool BSScript_NativeFunction0_StubHandler_CallStub_Actor_0_BGSActorBindings_3(BSScript::Variable& baseValue, BSScript::NativeFunction0<Actor, void>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_Actor_0_BGSActorBindings_3(arSelf, pStub, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<Actor, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_Actor_void_MarshallAndDispatch

// @f4 0x1413a0f40  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_Actor_bool_MarshallAndDispatch {
class Actor;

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
bool BSScript_NativeFunction0_StubHandler_CallStub_Actor_bool(BSScript::Variable& baseValue, BSScript::NativeFunction0<Actor, bool>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_Actor_bool(arSelf, pStub, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<Actor, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_Actor_bool_MarshallAndDispatch

// @f4 0x1413a0fa0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_Actor_int_unsigned_int_MarshallAndDispatch {
class Actor;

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
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
bool BSScript_NativeFunction1_StubHandler_CallStub_Actor_int_0_BGSActorBindings(BSScript::Variable& baseValue, void* callback, unsigned int arg1, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline uint32_t UnpackUInt(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == ::BSScript::TypeInfo_RawType::INT ? (v->uiValue.i < 0 ? 0 : v->uiValue.i) : 0;
}

namespace BSScript {

template <class Base, class R, class A1>
class NativeFunction1 {
public:
    virtual ~NativeFunction1() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* pStub;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction1<Actor, int, unsigned int>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    uint32_t p1 = 0 < arStackFrame.uiSize ? UnpackUInt(BSScript_Stack_GetStackFrameVariable(arStackFrame.rkParent, &arStackFrame, 0, uipageHint)) : 0u;
    return BSScript_NativeFunction1_StubHandler_CallStub_Actor_int_0_BGSActorBindings(arSelf, pStub, p1, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction1_Actor_int_unsigned_int_MarshallAndDispatch

// @f4 0x1413a1050  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_Actor_int_Actor_MarshallAndDispatch {
class Actor;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Variable& GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const;
    Stack* rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    uint64_t kSelf_VarType;
    uint64_t kSelf_uiValue;
    uint32_t uiSize;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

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
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
inline BSScript::Variable& BSScript::StackFrame::GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const { return *BSScript_Stack_GetStackFrameVariable(rkParent, this, auiIndex, auiPageHint); }
Actor* BSScript_TypeTraits_Actor_ExtractFromVariable(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_Actor_int_0_BGSActorBindings_2(BSScript::Variable& baseValue, BSScript::NativeFunction1<Actor, int, Actor*>::Callback callback, Actor* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    A1 p1 = 0 < arStackFrame.uiSize ? BSScript_TypeTraits_Actor_ExtractFromVariable(&arStackFrame.GetVariable(0, uipageHint), arVM) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_Actor_int_0_BGSActorBindings_2(arSelf, pStub, p1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<Actor, int, Actor*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_Actor_int_Actor_MarshallAndDispatch

// @f4 0x1413a10f0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_Actor_int_TESFaction_MarshallAndDispatch {
class Actor;
class TESFaction;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Variable& GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const;
    Stack* rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    uint64_t kSelf_VarType;
    uint64_t kSelf_uiValue;
    uint32_t uiSize;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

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
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
inline BSScript::Variable& BSScript::StackFrame::GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const { return *BSScript_Stack_GetStackFrameVariable(rkParent, this, auiIndex, auiPageHint); }
TESFaction* BSScript_TypeTraits_TESFaction_ExtractFromVariable(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_int_TESFaction(BSScript::Variable& baseValue, BSScript::NativeFunction1<Actor, int, TESFaction*>::Callback callback, TESFaction* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    A1 p1 = 0 < arStackFrame.uiSize ? BSScript_TypeTraits_TESFaction_ExtractFromVariable(&arStackFrame.GetVariable(0, uipageHint), arVM) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_int_TESFaction(arSelf, pStub, p1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<Actor, int, TESFaction*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_Actor_int_TESFaction_MarshallAndDispatch

// @f4 0x1413a1190  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_Actor_unsigned_int_Actor_MarshallAndDispatch {
class Actor;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Variable& GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const;
    Stack* rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    uint64_t kSelf_VarType;
    uint64_t kSelf_uiValue;
    uint32_t uiSize;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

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
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
inline BSScript::Variable& BSScript::StackFrame::GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const { return *BSScript_Stack_GetStackFrameVariable(rkParent, this, auiIndex, auiPageHint); }
Actor* BSScript_TypeTraits_Actor_ExtractFromVariable(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_Actor_0_BGSActorBindings(BSScript::Variable& baseValue, BSScript::NativeFunction1<Actor, unsigned int, Actor*>::Callback callback, Actor* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    A1 p1 = 0 < arStackFrame.uiSize ? BSScript_TypeTraits_Actor_ExtractFromVariable(&arStackFrame.GetVariable(0, uipageHint), arVM) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_Actor_0_BGSActorBindings(arSelf, pStub, p1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<Actor, unsigned int, Actor*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_Actor_unsigned_int_Actor_MarshallAndDispatch

// @f4 0x1413a1230  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_Actor_TESObjectREFR {
class Actor;
class TESObjectREFR;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Variable& GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const;
    Stack* rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    uint64_t kSelf_VarType;
    uint64_t kSelf_uiValue;
    uint32_t uiSize;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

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
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
inline BSScript::Variable& BSScript::StackFrame::GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const { return *BSScript_Stack_GetStackFrameVariable(rkParent, this, auiIndex, auiPageHint); }
TESObjectREFR* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_Actor_TESObjectREFR_0_BGSActorBindings(BSScript::Variable& baseValue, BSScript::NativeFunction1<Actor, unsigned int, TESObjectREFR*>::Callback callback, TESObjectREFR* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    A1 p1 = 0 < arStackFrame.uiSize ? BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(&arStackFrame.GetVariable(0, uipageHint), arVM) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_Actor_TESObjectREFR_0_BGSActorBindings(arSelf, pStub, p1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<Actor, unsigned int, TESObjectREFR*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_Actor_TESObjectREFR

// @f4 0x1413a12d0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_SpellItem {
class Actor;
class SpellItem;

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
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
bool BSScript_NativeFunction1_StubHandler_CallStub_Actor_SpellItem_0(BSScript::Variable& baseValue, void* callback, unsigned int arg1, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline uint32_t UnpackUInt(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == ::BSScript::TypeInfo_RawType::INT ? (v->uiValue.i < 0 ? 0 : v->uiValue.i) : 0;
}

namespace BSScript {

template <class Base, class R, class A1>
class NativeFunction1 {
public:
    virtual ~NativeFunction1() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* pStub;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction1<Actor, SpellItem*, unsigned int>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    uint32_t p1 = 0 < arStackFrame.uiSize ? UnpackUInt(BSScript_Stack_GetStackFrameVariable(arStackFrame.rkParent, &arStackFrame, 0, uipageHint)) : 0u;
    return BSScript_NativeFunction1_StubHandler_CallStub_Actor_SpellItem_0(arSelf, pStub, p1, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_SpellItem

// @f4 0x1413a1380  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_TESObjectWEAP {
class Actor;
class TESObjectWEAP;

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
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
bool BSScript_NativeFunction1_StubHandler_CallStub_TESObjectWEAP(BSScript::Variable& baseValue, void* callback, unsigned int arg1, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline uint32_t UnpackUInt(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == ::BSScript::TypeInfo_RawType::INT ? (v->uiValue.i < 0 ? 0 : v->uiValue.i) : 0;
}

namespace BSScript {

template <class Base, class R, class A1>
class NativeFunction1 {
public:
    virtual ~NativeFunction1() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* pStub;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction1<Actor, TESObjectWEAP*, unsigned int>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    uint32_t p1 = 0 < arStackFrame.uiSize ? UnpackUInt(BSScript_Stack_GetStackFrameVariable(arStackFrame.rkParent, &arStackFrame, 0, uipageHint)) : 0u;
    return BSScript_NativeFunction1_StubHandler_CallStub_TESObjectWEAP(arSelf, pStub, p1, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_TESObjectWEAP

// @f4 0x1413a1430  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_Actor_void_BSFixedString_MarshallAndDispatch {
struct BSScript_NativeFunction1_Actor_void_BSFixedString_ptr {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t sName;
    uint64_t sObjName;
    uint64_t sStateName;
    uint64_t kRetType;
    uint64_t kDescTable_pEntries;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t sDocString;
    void* pStub;
};

struct StackFrame {
    void* rkParent;
    uint64_t pPreviousFrame;
    uint64_t pOwningFunction;
    uint64_t pOwningObjectType;
    uint64_t field_20;
    uint64_t kSelf_VarType;
    uint64_t kSelf_uiValue;
    uint32_t uiSize;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern void atexit_BSFixedString_QEmptyString_empty();

void BSFixedString_ctor_char(BSFixedString* name, const char* text);
void atexit_atonexit(void (*function)());
int32_t BSScript_Stack_GetPageForFrame(void* object, StackFrame* block);
void* BSScript_Stack_GetStackFrameVariable(void* object, StackFrame* block, int32_t zero, int32_t value);
void* BSScript_Variable_AsStringReference(void* object);
uint64_t BSScript_NativeFunction1_StubHandler_CallStub_Actor_BSFixedString_0(void* first, void* handler, void* name, void* second, int32_t flag, void* last);

uint64_t BSScript_NativeFunction1_Actor_void_BSFixedString_MarshallAndDispatch(BSScript_NativeFunction1_Actor_void_BSFixedString_ptr* owner, void* arSelf, void* arVM, int32_t auiStackID, void* arRetVal, StackFrame* arStackFrame)
{
    unsigned int uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame->rkParent, arStackFrame);
    BSFixedString* p1;
    if (arStackFrame->uiSize > 0) {
        p1 = static_cast<BSFixedString*>(BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(arStackFrame->rkParent, arStackFrame, 0, uipageHint)));
    } else {
        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
            atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
        }
        p1 = &BSFixedString_QEmptyString_empty;
    }
    return BSScript_NativeFunction1_StubHandler_CallStub_Actor_BSFixedString_0(arSelf, owner->pStub, p1, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction1_Actor_void_BSFixedString_MarshallAndDispatch

// @f4 0x1413a1500  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_Actor_void_unsigned_int_MarshallAndDispatch {
class Actor;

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
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
bool BSScript_NativeFunction1_StubHandler_CallStub_Actor_0_BGSActorBindings_2(BSScript::Variable& baseValue, void* callback, unsigned int arg1, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline uint32_t UnpackUInt(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == ::BSScript::TypeInfo_RawType::INT ? (v->uiValue.i < 0 ? 0 : v->uiValue.i) : 0;
}

namespace BSScript {

template <class Base, class R, class A1>
class NativeFunction1 {
public:
    virtual ~NativeFunction1() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* pStub;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction1<Actor, void, unsigned int>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    uint32_t p1 = 0 < arStackFrame.uiSize ? UnpackUInt(BSScript_Stack_GetStackFrameVariable(arStackFrame.rkParent, &arStackFrame, 0, uipageHint)) : 0u;
    return BSScript_NativeFunction1_StubHandler_CallStub_Actor_0_BGSActorBindings_2(arSelf, pStub, p1, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction1_Actor_void_unsigned_int_MarshallAndDispatch

// @f4 0x1413a15b0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_Actor_void_Actor_MarshallAndDispatch {
class Actor;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Variable& GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const;
    Stack* rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    uint64_t kSelf_VarType;
    uint64_t kSelf_uiValue;
    uint32_t uiSize;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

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
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
inline BSScript::Variable& BSScript::StackFrame::GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const { return *BSScript_Stack_GetStackFrameVariable(rkParent, this, auiIndex, auiPageHint); }
Actor* BSScript_TypeTraits_Actor_ExtractFromVariable(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_Actor_0_BGSActorBindings_3(BSScript::Variable& baseValue, BSScript::NativeFunction1<Actor, void, Actor*>::Callback callback, Actor* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    A1 p1 = 0 < arStackFrame.uiSize ? BSScript_TypeTraits_Actor_ExtractFromVariable(&arStackFrame.GetVariable(0, uipageHint), arVM) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_Actor_0_BGSActorBindings_3(arSelf, pStub, p1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<Actor, void, Actor*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_Actor_void_Actor_MarshallAndDispatch

// @f4 0x1413a1650  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_Actor_void_BGSKeyword_MarshallAndDispatch {
class Actor;
class BGSKeyword;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Variable& GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const;
    Stack* rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    uint64_t kSelf_VarType;
    uint64_t kSelf_uiValue;
    uint32_t uiSize;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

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
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
inline BSScript::Variable& BSScript::StackFrame::GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const { return *BSScript_Stack_GetStackFrameVariable(rkParent, this, auiIndex, auiPageHint); }
BGSKeyword* BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_Actor_BGSKeyword_0(BSScript::Variable& baseValue, BSScript::NativeFunction1<Actor, void, BGSKeyword*>::Callback callback, BGSKeyword* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    A1 p1 = 0 < arStackFrame.uiSize ? BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(&arStackFrame.GetVariable(0, uipageHint), arVM) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_Actor_BGSKeyword_0(arSelf, pStub, p1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<Actor, void, BGSKeyword*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_Actor_void_BGSKeyword_MarshallAndDispatch

// @f4 0x1413a16f0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_Actor_void_BGSPerk_MarshallAndDispatch {
class Actor;
class BGSPerk;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Variable& GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const;
    Stack* rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    uint64_t kSelf_VarType;
    uint64_t kSelf_uiValue;
    uint32_t uiSize;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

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
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
inline BSScript::Variable& BSScript::StackFrame::GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const { return *BSScript_Stack_GetStackFrameVariable(rkParent, this, auiIndex, auiPageHint); }
BGSPerk* BSScript_TypeTraits_BGSPerk_ExtractFromVariable(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_Actor_BGSPerk_0(BSScript::Variable& baseValue, BSScript::NativeFunction1<Actor, void, BGSPerk*>::Callback callback, BGSPerk* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    A1 p1 = 0 < arStackFrame.uiSize ? BSScript_TypeTraits_BGSPerk_ExtractFromVariable(&arStackFrame.GetVariable(0, uipageHint), arVM) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_Actor_BGSPerk_0(arSelf, pStub, p1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<Actor, void, BGSPerk*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_Actor_void_BGSPerk_MarshallAndDispatch

// @f4 0x1413a1790  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_Actor_void_BGSTextureSet_MarshallAndDispatch {
class Actor;
class BGSTextureSet;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Variable& GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const;
    Stack* rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    uint64_t kSelf_VarType;
    uint64_t kSelf_uiValue;
    uint32_t uiSize;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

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
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
inline BSScript::Variable& BSScript::StackFrame::GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const { return *BSScript_Stack_GetStackFrameVariable(rkParent, this, auiIndex, auiPageHint); }
BGSTextureSet* BSScript_TypeTraits_BGSTextureSet_ExtractFromVariable(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_BGSTextureSet(BSScript::Variable& baseValue, BSScript::NativeFunction1<Actor, void, BGSTextureSet*>::Callback callback, BGSTextureSet* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    A1 p1 = 0 < arStackFrame.uiSize ? BSScript_TypeTraits_BGSTextureSet_ExtractFromVariable(&arStackFrame.GetVariable(0, uipageHint), arVM) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_BGSTextureSet(arSelf, pStub, p1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<Actor, void, BGSTextureSet*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_Actor_void_BGSTextureSet_MarshallAndDispatch

// @f4 0x1413a1830  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_Actor_void_BGSVoiceType_MarshallAndDispatch {
class Actor;
class BGSVoiceType;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Variable& GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const;
    Stack* rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    uint64_t kSelf_VarType;
    uint64_t kSelf_uiValue;
    uint32_t uiSize;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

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
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
inline BSScript::Variable& BSScript::StackFrame::GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const { return *BSScript_Stack_GetStackFrameVariable(rkParent, this, auiIndex, auiPageHint); }
BGSVoiceType* BSScript_TypeTraits_BGSVoiceType_ExtractFromVariable(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_BGSVoiceType(BSScript::Variable& baseValue, BSScript::NativeFunction1<Actor, void, BGSVoiceType*>::Callback callback, BGSVoiceType* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    A1 p1 = 0 < arStackFrame.uiSize ? BSScript_TypeTraits_BGSVoiceType_ExtractFromVariable(&arStackFrame.GetVariable(0, uipageHint), arVM) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_BGSVoiceType(arSelf, pStub, p1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<Actor, void, BGSVoiceType*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_Actor_void_BGSVoiceType_MarshallAndDispatch

// @f4 0x1413a18d0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_Actor_void_TESCombatStyle_MarshallAndDispatch {
class Actor;
class TESCombatStyle;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Variable& GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const;
    Stack* rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    uint64_t kSelf_VarType;
    uint64_t kSelf_uiValue;
    uint32_t uiSize;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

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
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
inline BSScript::Variable& BSScript::StackFrame::GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const { return *BSScript_Stack_GetStackFrameVariable(rkParent, this, auiIndex, auiPageHint); }
TESCombatStyle* BSScript_TypeTraits_TESCombatStyle_ExtractFromVariable(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_TESCombatStyle(BSScript::Variable& baseValue, BSScript::NativeFunction1<Actor, void, TESCombatStyle*>::Callback callback, TESCombatStyle* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    A1 p1 = 0 < arStackFrame.uiSize ? BSScript_TypeTraits_TESCombatStyle_ExtractFromVariable(&arStackFrame.GetVariable(0, uipageHint), arVM) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_TESCombatStyle(arSelf, pStub, p1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<Actor, void, TESCombatStyle*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_Actor_void_TESCombatStyle_MarshallAndDispatch

// @f4 0x1413a1970  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_Actor_void_TESFaction_MarshallAndDispatch {
class Actor;
class TESFaction;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Variable& GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const;
    Stack* rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    uint64_t kSelf_VarType;
    uint64_t kSelf_uiValue;
    uint32_t uiSize;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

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
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
inline BSScript::Variable& BSScript::StackFrame::GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const { return *BSScript_Stack_GetStackFrameVariable(rkParent, this, auiIndex, auiPageHint); }
TESFaction* BSScript_TypeTraits_TESFaction_ExtractFromVariable(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_Actor_TESFaction_0(BSScript::Variable& baseValue, BSScript::NativeFunction1<Actor, void, TESFaction*>::Callback callback, TESFaction* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    A1 p1 = 0 < arStackFrame.uiSize ? BSScript_TypeTraits_TESFaction_ExtractFromVariable(&arStackFrame.GetVariable(0, uipageHint), arVM) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_Actor_TESFaction_0(arSelf, pStub, p1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<Actor, void, TESFaction*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_Actor_void_TESFaction_MarshallAndDispatch

// @f4 0x1413a1a10  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_Actor_void_TESForm_MarshallAndDispatch {
class Actor;
class TESForm;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Variable& GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const;
    Stack* rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    uint64_t kSelf_VarType;
    uint64_t kSelf_uiValue;
    uint32_t uiSize;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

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
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
inline BSScript::Variable& BSScript::StackFrame::GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const { return *BSScript_Stack_GetStackFrameVariable(rkParent, this, auiIndex, auiPageHint); }
TESForm* BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSActorBindings(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_Actor_TESForm_0(BSScript::Variable& baseValue, BSScript::NativeFunction1<Actor, void, TESForm*>::Callback callback, TESForm* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    A1 p1 = 0 < arStackFrame.uiSize ? BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSActorBindings(&arStackFrame.GetVariable(0, uipageHint), arVM) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_Actor_TESForm_0(arSelf, pStub, p1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<Actor, void, TESForm*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_Actor_void_TESForm_MarshallAndDispatch

// @f4 0x1413a1ab0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_Actor_void_TESObjectREFR_MarshallAndDispatch {
class Actor;
class TESObjectREFR;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Variable& GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const;
    Stack* rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    uint64_t kSelf_VarType;
    uint64_t kSelf_uiValue;
    uint32_t uiSize;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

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
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
inline BSScript::Variable& BSScript::StackFrame::GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const { return *BSScript_Stack_GetStackFrameVariable(rkParent, this, auiIndex, auiPageHint); }
TESObjectREFR* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_Actor_TESObjectREFR_0_BGSActorBindings_2(BSScript::Variable& baseValue, BSScript::NativeFunction1<Actor, void, TESObjectREFR*>::Callback callback, TESObjectREFR* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    A1 p1 = 0 < arStackFrame.uiSize ? BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(&arStackFrame.GetVariable(0, uipageHint), arVM) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_Actor_TESObjectREFR_0_BGSActorBindings_2(arSelf, pStub, p1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<Actor, void, TESObjectREFR*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_Actor_void_TESObjectREFR_MarshallAndDispatch

// @f4 0x1413a1b50  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_Actor_void_TESRace_MarshallAndDispatch {
class Actor;
class TESRace;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Variable& GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const;
    Stack* rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    uint64_t kSelf_VarType;
    uint64_t kSelf_uiValue;
    uint32_t uiSize;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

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
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
inline BSScript::Variable& BSScript::StackFrame::GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const { return *BSScript_Stack_GetStackFrameVariable(rkParent, this, auiIndex, auiPageHint); }
TESRace* BSScript_TypeTraits_TESRace_ExtractFromVariable(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_TESRace(BSScript::Variable& baseValue, BSScript::NativeFunction1<Actor, void, TESRace*>::Callback callback, TESRace* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    A1 p1 = 0 < arStackFrame.uiSize ? BSScript_TypeTraits_TESRace_ExtractFromVariable(&arStackFrame.GetVariable(0, uipageHint), arVM) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_TESRace(arSelf, pStub, p1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<Actor, void, TESRace*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_Actor_void_TESRace_MarshallAndDispatch

// @f4 0x1413a1bf0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_Actor_void_bool_MarshallAndDispatch {
class Actor;

namespace BSScript {

// A script value: its raw type, then the value.  src: modding community (CommonLibF4 BSScript::Variable layout)
class Variable {
public:
    uint64_t VarType;
    union {
        int32_t i;
        uint32_t u;
        float f;
        uint64_t raw;
    } uiValue;
};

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

// A native Papyrus function with 1 argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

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
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
uint32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* variable);

inline bool UnpackBool(BSScript::Variable* variable)
{
    return BSScript_TypeInfo_GetRawType(variable) == ::BSScript::TypeInfo_RawType::BOOL ? variable->uiValue.raw != 0 : false;
}

bool BSScript_NativeFunction1_StubHandler_CallStub_Actor_bool_0_BGSActorBindings(BSScript::Variable& baseValue, BSScript::NativeFunction1<Actor, void, bool>::Callback callback, bool arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    A1 p1 = 0 < arStackFrame.uiSize ? UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.rkParent, &arStackFrame, 0, uipageHint)) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_Actor_bool_0_BGSActorBindings(arSelf, pStub, p1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<Actor, void, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_Actor_void_bool_MarshallAndDispatch

// @f4 0x1413a1ca0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_Actor_bool_BSFixedString_MarshallAndDispatch {


struct BSScript_NativeFunction1_Actor_bool_BSFixedString_ptr {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t sName;
    uint64_t sObjName;
    uint64_t sStateName;
    uint64_t kRetType;
    uint64_t kDescTable_pEntries;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t sDocString;
    void* pStub;
};

struct StackFrame {
    void* rkParent;
    uint64_t pPreviousFrame;
    uint64_t pOwningFunction;
    uint64_t pOwningObjectType;
    uint64_t field_20;
    uint64_t kSelf_VarType;
    uint64_t kSelf_uiValue;
    uint32_t uiSize;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern void atexit_BSFixedString_QEmptyString_empty();

void BSFixedString_ctor_char(BSFixedString* name, const char* text);
void atexit_atonexit(void (*function)());
int32_t BSScript_Stack_GetPageForFrame(void* object, StackFrame* block);
void* BSScript_Stack_GetStackFrameVariable(void* object, StackFrame* block, int32_t zero, int32_t value);
void* BSScript_Variable_AsStringReference(void* object);
uint64_t BSScript_NativeFunction1_StubHandler_CallStub_Actor_bool_BSFixedString(void* first, void* handler, void* name, void* second, int32_t flag, void* last);

uint64_t BSScript_NativeFunction1_Actor_bool_BSFixedString_MarshallAndDispatch(BSScript_NativeFunction1_Actor_bool_BSFixedString_ptr* owner, void* arSelf, void* arVM, int32_t auiStackID, void* arRetVal, StackFrame* arStackFrame)
{
    unsigned int uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame->rkParent, arStackFrame);
    BSFixedString* p1;
    if (arStackFrame->uiSize > 0) {
        p1 = static_cast<BSFixedString*>(BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(arStackFrame->rkParent, arStackFrame, 0, uipageHint)));
    } else {
        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
            atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
        }
        p1 = &BSFixedString_QEmptyString_empty;
    }
    return BSScript_NativeFunction1_StubHandler_CallStub_Actor_bool_BSFixedString(arSelf, owner->pStub, p1, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction1_Actor_bool_BSFixedString_MarshallAndDispatch

// @f4 0x1413a1d70  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_Actor_bool_Actor_MarshallAndDispatch {
class Actor;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Variable& GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const;
    Stack* rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    uint64_t kSelf_VarType;
    uint64_t kSelf_uiValue;
    uint32_t uiSize;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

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
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
inline BSScript::Variable& BSScript::StackFrame::GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const { return *BSScript_Stack_GetStackFrameVariable(rkParent, this, auiIndex, auiPageHint); }
Actor* BSScript_TypeTraits_Actor_ExtractFromVariable(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_Actor_bool_0_BGSActorBindings_2(BSScript::Variable& baseValue, BSScript::NativeFunction1<Actor, bool, Actor*>::Callback callback, Actor* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    A1 p1 = 0 < arStackFrame.uiSize ? BSScript_TypeTraits_Actor_ExtractFromVariable(&arStackFrame.GetVariable(0, uipageHint), arVM) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_Actor_bool_0_BGSActorBindings_2(arSelf, pStub, p1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<Actor, bool, Actor*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_Actor_bool_Actor_MarshallAndDispatch

// @f4 0x1413a1e10  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_Actor_bool_BGSKeyword_MarshallAndDispatch {
class Actor;
class BGSKeyword;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Variable& GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const;
    Stack* rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    uint64_t kSelf_VarType;
    uint64_t kSelf_uiValue;
    uint32_t uiSize;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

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
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
inline BSScript::Variable& BSScript::StackFrame::GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const { return *BSScript_Stack_GetStackFrameVariable(rkParent, this, auiIndex, auiPageHint); }
BGSKeyword* BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_Actor_bool_BGSKeyword(BSScript::Variable& baseValue, BSScript::NativeFunction1<Actor, bool, BGSKeyword*>::Callback callback, BGSKeyword* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    A1 p1 = 0 < arStackFrame.uiSize ? BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(&arStackFrame.GetVariable(0, uipageHint), arVM) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_Actor_bool_BGSKeyword(arSelf, pStub, p1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<Actor, bool, BGSKeyword*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_Actor_bool_BGSKeyword_MarshallAndDispatch

// @f4 0x1413a1eb0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_Actor_bool_BGSPerk_MarshallAndDispatch {
class Actor;
class BGSPerk;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Variable& GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const;
    Stack* rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    uint64_t kSelf_VarType;
    uint64_t kSelf_uiValue;
    uint32_t uiSize;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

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
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
inline BSScript::Variable& BSScript::StackFrame::GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const { return *BSScript_Stack_GetStackFrameVariable(rkParent, this, auiIndex, auiPageHint); }
BGSPerk* BSScript_TypeTraits_BGSPerk_ExtractFromVariable(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_Actor_bool_BGSPerk(BSScript::Variable& baseValue, BSScript::NativeFunction1<Actor, bool, BGSPerk*>::Callback callback, BGSPerk* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    A1 p1 = 0 < arStackFrame.uiSize ? BSScript_TypeTraits_BGSPerk_ExtractFromVariable(&arStackFrame.GetVariable(0, uipageHint), arVM) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_Actor_bool_BGSPerk(arSelf, pStub, p1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<Actor, bool, BGSPerk*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_Actor_bool_BGSPerk_MarshallAndDispatch

// @f4 0x1413a1f50  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_Actor_bool_EffectSetting_MarshallAndDispatch {
class Actor;
class EffectSetting;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Variable& GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const;
    Stack* rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    uint64_t kSelf_VarType;
    uint64_t kSelf_uiValue;
    uint32_t uiSize;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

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
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
inline BSScript::Variable& BSScript::StackFrame::GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const { return *BSScript_Stack_GetStackFrameVariable(rkParent, this, auiIndex, auiPageHint); }
EffectSetting* BSScript_TypeTraits_EffectSetting_ExtractFromVariable(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_EffectSetting(BSScript::Variable& baseValue, BSScript::NativeFunction1<Actor, bool, EffectSetting*>::Callback callback, EffectSetting* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    A1 p1 = 0 < arStackFrame.uiSize ? BSScript_TypeTraits_EffectSetting_ExtractFromVariable(&arStackFrame.GetVariable(0, uipageHint), arVM) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_EffectSetting(arSelf, pStub, p1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<Actor, bool, EffectSetting*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_Actor_bool_EffectSetting_MarshallAndDispatch

// @f4 0x1413a1ff0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_Actor_bool_SpellItem_MarshallAndDispatch {
class Actor;
class SpellItem;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Variable& GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const;
    Stack* rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    uint64_t kSelf_VarType;
    uint64_t kSelf_uiValue;
    uint32_t uiSize;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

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
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
inline BSScript::Variable& BSScript::StackFrame::GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const { return *BSScript_Stack_GetStackFrameVariable(rkParent, this, auiIndex, auiPageHint); }
SpellItem* BSScript_TypeTraits_SpellItem_ExtractFromVariable_BGSActorBindings_2(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_Actor_bool_SpellItem(BSScript::Variable& baseValue, BSScript::NativeFunction1<Actor, bool, SpellItem*>::Callback callback, SpellItem* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    A1 p1 = 0 < arStackFrame.uiSize ? BSScript_TypeTraits_SpellItem_ExtractFromVariable_BGSActorBindings_2(&arStackFrame.GetVariable(0, uipageHint), arVM) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_Actor_bool_SpellItem(arSelf, pStub, p1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<Actor, bool, SpellItem*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_Actor_bool_SpellItem_MarshallAndDispatch

// @f4 0x1413a2090  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_Actor_bool_TESFaction_MarshallAndDispatch {
class Actor;
class TESFaction;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Variable& GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const;
    Stack* rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    uint64_t kSelf_VarType;
    uint64_t kSelf_uiValue;
    uint32_t uiSize;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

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
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
inline BSScript::Variable& BSScript::StackFrame::GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const { return *BSScript_Stack_GetStackFrameVariable(rkParent, this, auiIndex, auiPageHint); }
TESFaction* BSScript_TypeTraits_TESFaction_ExtractFromVariable(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_Actor_bool_TESFaction(BSScript::Variable& baseValue, BSScript::NativeFunction1<Actor, bool, TESFaction*>::Callback callback, TESFaction* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    A1 p1 = 0 < arStackFrame.uiSize ? BSScript_TypeTraits_TESFaction_ExtractFromVariable(&arStackFrame.GetVariable(0, uipageHint), arVM) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_Actor_bool_TESFaction(arSelf, pStub, p1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<Actor, bool, TESFaction*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_Actor_bool_TESFaction_MarshallAndDispatch

// @f4 0x1413a2130  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_Actor_bool_TESForm_MarshallAndDispatch {
class Actor;
class TESForm;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Variable& GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const;
    Stack* rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    uint64_t kSelf_VarType;
    uint64_t kSelf_uiValue;
    uint32_t uiSize;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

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
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
inline BSScript::Variable& BSScript::StackFrame::GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const { return *BSScript_Stack_GetStackFrameVariable(rkParent, this, auiIndex, auiPageHint); }
TESForm* BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSActorBindings(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_Actor_bool_TESForm(BSScript::Variable& baseValue, BSScript::NativeFunction1<Actor, bool, TESForm*>::Callback callback, TESForm* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    A1 p1 = 0 < arStackFrame.uiSize ? BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSActorBindings(&arStackFrame.GetVariable(0, uipageHint), arVM) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_Actor_bool_TESForm(arSelf, pStub, p1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<Actor, bool, TESForm*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_Actor_bool_TESForm_MarshallAndDispatch

// @f4 0x1413a21d0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_Actor_bool_TESIdleForm_MarshallAndDispatch {
class Actor;
class TESIdleForm;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Variable& GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const;
    Stack* rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    uint64_t kSelf_VarType;
    uint64_t kSelf_uiValue;
    uint32_t uiSize;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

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
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
inline BSScript::Variable& BSScript::StackFrame::GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const { return *BSScript_Stack_GetStackFrameVariable(rkParent, this, auiIndex, auiPageHint); }
TESIdleForm* BSScript_TypeTraits_TESIdleForm_ExtractFromVariable(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_TESIdleForm(BSScript::Variable& baseValue, BSScript::NativeFunction1<Actor, bool, TESIdleForm*>::Callback callback, TESIdleForm* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    A1 p1 = 0 < arStackFrame.uiSize ? BSScript_TypeTraits_TESIdleForm_ExtractFromVariable(&arStackFrame.GetVariable(0, uipageHint), arVM) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_TESIdleForm(arSelf, pStub, p1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<Actor, bool, TESIdleForm*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_Actor_bool_TESIdleForm_MarshallAndDispatch

// @f4 0x1413a2270  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_Actor_bool_TESObjectREFR_MarshallAndDispatch {
class Actor;
class TESObjectREFR;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Variable& GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const;
    Stack* rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    uint64_t kSelf_VarType;
    uint64_t kSelf_uiValue;
    uint32_t uiSize;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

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
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
inline BSScript::Variable& BSScript::StackFrame::GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const { return *BSScript_Stack_GetStackFrameVariable(rkParent, this, auiIndex, auiPageHint); }
TESObjectREFR* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_Actor_bool_TESObjectREFR(BSScript::Variable& baseValue, BSScript::NativeFunction1<Actor, bool, TESObjectREFR*>::Callback callback, TESObjectREFR* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    A1 p1 = 0 < arStackFrame.uiSize ? BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(&arStackFrame.GetVariable(0, uipageHint), arVM) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_Actor_bool_TESObjectREFR(arSelf, pStub, p1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<Actor, bool, TESObjectREFR*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_Actor_bool_TESObjectREFR_MarshallAndDispatch

// @f4 0x1413a2310  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_Actor_bool_bool_MarshallAndDispatch {
class Actor;

namespace BSScript {

// A script value: its raw type, then the value.  src: modding community (CommonLibF4 BSScript::Variable layout)
class Variable {
public:
    uint64_t VarType;
    union {
        int32_t i;
        uint32_t u;
        float f;
        uint64_t raw;
    } uiValue;
};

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

// A native Papyrus function with 1 argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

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
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
uint32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* variable);

inline bool UnpackBool(BSScript::Variable* variable)
{
    return BSScript_TypeInfo_GetRawType(variable) == ::BSScript::TypeInfo_RawType::BOOL ? variable->uiValue.raw != 0 : false;
}

bool BSScript_NativeFunction1_StubHandler_CallStub_Actor_bool_0_BGSActorBindings_3(BSScript::Variable& baseValue, BSScript::NativeFunction1<Actor, bool, bool>::Callback callback, bool arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    A1 p1 = 0 < arStackFrame.uiSize ? UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.rkParent, &arStackFrame, 0, uipageHint)) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_Actor_bool_0_BGSActorBindings_3(arSelf, pStub, p1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<Actor, bool, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_Actor_bool_bool_MarshallAndDispatch

// @f4 0x1413a23c0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_Actor_SpellItem_TESObjectREFR {
class Actor;
class SpellItem;
class TESForm;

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

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* pStub;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
inline BSScript::Variable& BSScript::StackFrame::GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const { return *BSScript_Stack_GetStackFrameVariable(rkParent, this, auiIndex, auiPageHint); }
SpellItem& BSScript_TypeTraits_SpellItem_GetFromStackFrame(const BSScript::StackFrame& frame, uint32_t index, uint32_t page, BSScript::IVirtualMachine& vm);
TESForm* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction2_StubHandler_CallStub_Actor_SpellItem_TESObjectREFR(BSScript::Variable& baseValue, void* callback, SpellItem& arg1, TESForm* arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

// src: RTTI
bool BSScript::NativeFunction2<Actor, bool, SpellItem&, TESForm*>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    SpellItem& p1 = BSScript_TypeTraits_SpellItem_GetFromStackFrame(arStackFrame, 0, uipageHint, arVM);
    TESForm* p2 = 1 < arStackFrame.uiSize ? BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(&arStackFrame.GetVariable(1, uipageHint), arVM) : nullptr;
    return BSScript_NativeFunction2_StubHandler_CallStub_Actor_SpellItem_TESObjectREFR(arSelf, pStub, p1, p2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_Actor_SpellItem_TESObjectREFR

// @f4 0x1413a2490  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_Actor_BSFixedString_float {
struct BSScript_NativeFunction2_Actor_void_BSFixedString_ptr_float
{
    uint8_t unk00[0x50];
    void* pStub;
};

struct StackFrame
{
    void* rkParent;
    uint8_t unk08[0x30];
    uint32_t uiSize;
};

struct Item
{
    uint64_t unk00;
    float unk08;
};

extern "C" {
extern uint8_t BSFixedString_QEmptyString_empty[];
extern int BSFixedString_QEmptyString_local_static_guard;
extern uint8_t atexit_BSFixedString_QEmptyString_empty[];

uint32_t BSScript_Stack_GetPageForFrame(void* object, StackFrame* state);
void* BSScript_Stack_GetStackFrameVariable(void* object, StackFrame* state, uint32_t flag, uint32_t index);
void* BSScript_Variable_AsStringReference(void* item);
uint32_t BSScript_TypeInfo_GetRawType(void* item);
void atexit_atonexit(void* data);
void BSFixedString_ctor_char(void* str, const char* text);
void BSScript_NativeFunction2_StubHandler_CallStub_Actor_BSFixedString_float(void* a, void* b, void* c, float d, uint64_t e, uint32_t f, uint64_t g);
}

extern "C" void BSScript_NativeFunction2_MarshallAndDispatch_Actor(BSScript_NativeFunction2_Actor_void_BSFixedString_ptr_float* first, void* arSelf, void* arVM, uint32_t auiStackID, uint64_t arRetVal, StackFrame* arStackFrame)
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame->rkParent, arStackFrame);
    void* p1;
    if (arStackFrame->uiSize > 0)
    {
        void* entry = BSScript_Stack_GetStackFrameVariable(arStackFrame->rkParent, arStackFrame, 0, uipageHint);
        p1 = BSScript_Variable_AsStringReference(entry);
    }
    else
    {
        int flag = BSFixedString_QEmptyString_local_static_guard;
        p1 = BSFixedString_QEmptyString_empty;
        if ((flag & 1) == 0)
        {
            BSFixedString_QEmptyString_local_static_guard = flag | 1;
            BSFixedString_ctor_char(p1, "");
            atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
        }
    }

    float p2;
    if (arStackFrame->uiSize > 1)
    {
        Item* item = (Item*)BSScript_Stack_GetStackFrameVariable(arStackFrame->rkParent, arStackFrame, 1, uipageHint);
        if (BSScript_TypeInfo_GetRawType(item) == BSScript::TypeInfo_RawType::FLOAT)
            p2 = item->unk08;
        else
            p2 = 0.0f;
    }
    else
    {
        p2 = 0.0f;
    }

    BSScript_NativeFunction2_StubHandler_CallStub_Actor_BSFixedString_float(arSelf, first->pStub, p1, p2, (uint64_t)arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_Actor_BSFixedString_float

// @f4 0x1413a25a0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_Actor_void_float_float_MarshallAndDispatch {
class Actor;
class BGSEncounterZone;
class BGSKeyword;
class BGSLocation;
class BGSSoundOutput;
class TESForm;
class TESNPC;
class TESObjectCELL;
class TESObjectREFR;

namespace GameScript {

class FormOrInventoryObj {
public:
    TESForm* pFormOrContainer;
    uint16_t usUniqueID;
};

class RefrOrInventoryObj {
public:
    RefrOrInventoryObj();

    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

}  // namespace GameScript

namespace BSScript {

struct StaticFunctionTag {};

template <class T>
class ArrayWrapper {
public:
    uint64_t data;
};

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
};

namespace Internal {
class VirtualMachine : public IVirtualMachine {};
}  // namespace Internal

class Stack;

class TypeInfo {
public:
    enum RawType : int32_t {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    RawType GetRawType() const;
    uint64_t uData;
};

class Variable {
public:
    TypeInfo VarType;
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
    Stack& rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    Variable kSelf;
    uint32_t uiSize;
    bool bInstructionsValid;
};

class Stack {
public:
    uint32_t GetPageForFrame(const StackFrame* apFrame) const;
    Variable& GetStackFrameVariable(const StackFrame* apFrame, uint32_t auiIndex, uint32_t auiPageHint);
};

class IFunction {
public:
    virtual ~IFunction();
    uint64_t unk08;
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
public:
    virtual ~NativeFunctionBase();
protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arResultValue, const StackFrame& arStackFrame) const = 0;
public:
    void* sName;
    void* sObjName;
    void* sStateName;
    TypeInfo kRetType;
    void* pEntries;
    uint64_t descCounts;
    uint64_t flagsAndUser;
    void* sDocString;
};
}  // namespace NF_util

template <class T>
struct TypeTraits {
    static T ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static T GetFromStackFrame(const StackFrame& arFrame, uint32_t auiArg, uint32_t auiPage, IVirtualMachine& arVM) {
        if (auiArg < arFrame.uiSize) {
            return ExtractFromVariable(arFrame.rkParent.GetStackFrameVariable(&arFrame, auiArg, auiPage), arVM);
        }
        return T();
    }
};

template <>
inline float TypeTraits<float>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.VarType.GetRawType() == TypeInfo::kFloat) {
        return arVar.uiValue.f;
    }
    return 0.0f;
}

template <>
inline bool TypeTraits<bool>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.VarType.GetRawType() == TypeInfo::kBool) {
        return arVar.uiValue.raw != 0;
    }
    return false;
}

template <>
inline int32_t TypeTraits<int32_t>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.VarType.GetRawType() == TypeInfo::kInt) {
        return arVar.uiValue.i;
    }
    return 0;
}

template <>
inline uint32_t TypeTraits<uint32_t>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.VarType.GetRawType() == TypeInfo::kInt) {
        return arVar.uiValue.i < 0 ? 0U : static_cast<uint32_t>(arVar.uiValue.i);
    }
    return 0U;
}

template <>
struct TypeTraits<GameScript::FormOrInventoryObj> {
    static GameScript::FormOrInventoryObj GetFromStackFrame(const StackFrame& arFrame, uint32_t auiArg, uint32_t auiPage, IVirtualMachine& arVM);
};

template <class Base, class R, class A1, class A2>
class NativeFunction2 : public NF_util::NativeFunctionBase {
public:
    typedef R (*CallbackType)(IVirtualMachine*, uint32_t, Base*, A1, A2);

    struct DummyStruct {};

    template <class RetT, class P1, class P2, int N, class DummyT>
    struct StubHandler {
        static bool CallStub(Variable& arSelf, CallbackType apStub, P1 a1, P2 a2, Internal::VirtualMachine* apVM, uint32_t auiStackID, Variable& arResultValue);
    };

protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const;

    CallbackType pStub;
};

// src: PC_PDB_2019 0x1413a25a0
template <>
bool NativeFunction2<Actor, void, float, float >::MarshallAndDispatch(
    Variable& arSelf,
    Internal::VirtualMachine& arVM,
    uint32_t auiStackID,
    Variable& arRetVal,
    const StackFrame& arStackFrame) const {
    uint32_t uipageHint = arStackFrame.rkParent.GetPageForFrame(&arStackFrame);
    float p1 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 0, uipageHint, arVM);
    float p2 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 1, uipageHint, arVM);
    return StubHandler<void, float, float, 0, DummyStruct >::CallStub(arSelf, pStub, p1, p2, &arVM, auiStackID, arRetVal);
}

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction2_Actor_void_float_float_MarshallAndDispatch

// @f4 0x1413a26c0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_Actor_void_float_bool_MarshallAndDispatch {
class Actor;
class BGSEncounterZone;
class BGSKeyword;
class BGSLocation;
class BGSSoundOutput;
class TESForm;
class TESNPC;
class TESObjectCELL;
class TESObjectREFR;

namespace GameScript {

class FormOrInventoryObj {
public:
    TESForm* pFormOrContainer;
    uint16_t usUniqueID;
};

class RefrOrInventoryObj {
public:
    RefrOrInventoryObj();

    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

}  // namespace GameScript

namespace BSScript {

struct StaticFunctionTag {};

template <class T>
class ArrayWrapper {
public:
    uint64_t data;
};

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
};

namespace Internal {
class VirtualMachine : public IVirtualMachine {};
}  // namespace Internal

class Stack;

class TypeInfo {
public:
    enum RawType : int32_t {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    RawType GetRawType() const;
    uint64_t uData;
};

class Variable {
public:
    TypeInfo VarType;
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
    Stack& rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    Variable kSelf;
    uint32_t uiSize;
    bool bInstructionsValid;
};

class Stack {
public:
    uint32_t GetPageForFrame(const StackFrame* apFrame) const;
    Variable& GetStackFrameVariable(const StackFrame* apFrame, uint32_t auiIndex, uint32_t auiPageHint);
};

class IFunction {
public:
    virtual ~IFunction();
    uint64_t unk08;
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
public:
    virtual ~NativeFunctionBase();
protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arResultValue, const StackFrame& arStackFrame) const = 0;
public:
    void* sName;
    void* sObjName;
    void* sStateName;
    TypeInfo kRetType;
    void* pEntries;
    uint64_t descCounts;
    uint64_t flagsAndUser;
    void* sDocString;
};
}  // namespace NF_util

template <class T>
struct TypeTraits {
    static T ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static T GetFromStackFrame(const StackFrame& arFrame, uint32_t auiArg, uint32_t auiPage, IVirtualMachine& arVM) {
        if (auiArg < arFrame.uiSize) {
            return ExtractFromVariable(arFrame.rkParent.GetStackFrameVariable(&arFrame, auiArg, auiPage), arVM);
        }
        return T();
    }
};

template <>
inline float TypeTraits<float>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.VarType.GetRawType() == TypeInfo::kFloat) {
        return arVar.uiValue.f;
    }
    return 0.0f;
}

template <>
inline bool TypeTraits<bool>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.VarType.GetRawType() == TypeInfo::kBool) {
        return arVar.uiValue.raw != 0;
    }
    return false;
}

template <>
inline int32_t TypeTraits<int32_t>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.VarType.GetRawType() == TypeInfo::kInt) {
        return arVar.uiValue.i;
    }
    return 0;
}

template <>
inline uint32_t TypeTraits<uint32_t>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.VarType.GetRawType() == TypeInfo::kInt) {
        return arVar.uiValue.i < 0 ? 0U : static_cast<uint32_t>(arVar.uiValue.i);
    }
    return 0U;
}

template <>
struct TypeTraits<GameScript::FormOrInventoryObj> {
    static GameScript::FormOrInventoryObj GetFromStackFrame(const StackFrame& arFrame, uint32_t auiArg, uint32_t auiPage, IVirtualMachine& arVM);
};

template <class Base, class R, class A1, class A2>
class NativeFunction2 : public NF_util::NativeFunctionBase {
public:
    typedef R (*CallbackType)(IVirtualMachine*, uint32_t, Base*, A1, A2);

    struct DummyStruct {};

    template <class RetT, class P1, class P2, int N, class DummyT>
    struct StubHandler {
        static bool CallStub(Variable& arSelf, CallbackType apStub, P1 a1, P2 a2, Internal::VirtualMachine* apVM, uint32_t auiStackID, Variable& arResultValue);
    };

protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const;

    CallbackType pStub;
};

// src: PC_PDB_2019 0x1413a26c0
template <>
bool NativeFunction2<Actor, void, float, bool >::MarshallAndDispatch(
    Variable& arSelf,
    Internal::VirtualMachine& arVM,
    uint32_t auiStackID,
    Variable& arRetVal,
    const StackFrame& arStackFrame) const {
    uint32_t uipageHint = arStackFrame.rkParent.GetPageForFrame(&arStackFrame);
    float p1 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 0, uipageHint, arVM);
    bool p2 = TypeTraits<bool >::GetFromStackFrame(arStackFrame, 1, uipageHint, arVM);
    return StubHandler<void, float, bool, 0, DummyStruct >::CallStub(arSelf, pStub, p1, p2, &arVM, auiStackID, arRetVal);
}

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction2_Actor_void_float_bool_MarshallAndDispatch

// @f4 0x1413a27d0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_Actor_void_Actor_int_MarshallAndDispatch {
class Actor;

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
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
Actor* BSScript_TypeTraits_Actor_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction2_StubHandler_CallStub_Actor_int(BSScript::Variable& baseValue, void* callback, Actor* arg1, int arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline int32_t UnpackInt(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == ::BSScript::TypeInfo_RawType::INT ? v->uiValue.i : 0;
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
bool BSScript::NativeFunction2<Actor, void, Actor*, int>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    Actor* p1 = 0 < arStackFrame.uiSize ? BSScript_TypeTraits_Actor_ExtractFromVariable(&arStackFrame.GetVariable(0, uipageHint), arVM) : nullptr;
    int32_t arg2 = 1 < arStackFrame.uiSize ? UnpackInt(&arStackFrame.GetVariable(1, uipageHint)) : 0;
    return BSScript_NativeFunction2_StubHandler_CallStub_Actor_int(arSelf, pStub, p1, arg2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_Actor_void_Actor_int_MarshallAndDispatch

// @f4 0x1413a28b0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_Actor_void_Actor_bool_MarshallAndDispatch {
class Actor;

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
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
Actor* BSScript_TypeTraits_Actor_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction2_StubHandler_CallStub_Actor_bool_0_BGSActorBindings(BSScript::Variable& baseValue, void* callback, Actor* arg1, bool arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline bool UnpackBool(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == ::BSScript::TypeInfo_RawType::BOOL ? (v->uiValue.raw != 0) : false;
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
bool BSScript::NativeFunction2<Actor, void, Actor*, bool>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    Actor* p1 = 0 < arStackFrame.uiSize ? BSScript_TypeTraits_Actor_ExtractFromVariable(&arStackFrame.GetVariable(0, uipageHint), arVM) : nullptr;
    bool p2 = 1 < arStackFrame.uiSize ? UnpackBool(&arStackFrame.GetVariable(1, uipageHint)) : false;
    return BSScript_NativeFunction2_StubHandler_CallStub_Actor_bool_0_BGSActorBindings(arSelf, pStub, p1, p2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_Actor_void_Actor_bool_MarshallAndDispatch

// @f4 0x1413a29a0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_Actor_void_BGSOutfit_bool_MarshallAndDispatch {
class Actor;
class BGSOutfit;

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
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
BGSOutfit* BSScript_TypeTraits_BGSOutfit_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction2_StubHandler_CallStub_Actor_BGSOutfit(BSScript::Variable& baseValue, void* callback, BGSOutfit* arg1, bool arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline bool UnpackBool(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == ::BSScript::TypeInfo_RawType::BOOL ? (v->uiValue.raw != 0) : false;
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
bool BSScript::NativeFunction2<Actor, void, BGSOutfit*, bool>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    BGSOutfit* p1 = 0 < arStackFrame.uiSize ? BSScript_TypeTraits_BGSOutfit_ExtractFromVariable(&arStackFrame.GetVariable(0, uipageHint), arVM) : nullptr;
    bool p2 = 1 < arStackFrame.uiSize ? UnpackBool(&arStackFrame.GetVariable(1, uipageHint)) : false;
    return BSScript_NativeFunction2_StubHandler_CallStub_Actor_BGSOutfit(arSelf, pStub, p1, p2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_Actor_void_BGSOutfit_bool_MarshallAndDispatch

// @f4 0x1413a2a90  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_Actor_void_BGSPerk_bool_MarshallAndDispatch {
class Actor;
class BGSPerk;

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
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
BGSPerk* BSScript_TypeTraits_BGSPerk_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction2_StubHandler_CallStub_BGSPerk(BSScript::Variable& baseValue, void* callback, BGSPerk* arg1, bool arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline bool UnpackBool(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == ::BSScript::TypeInfo_RawType::BOOL ? (v->uiValue.raw != 0) : false;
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
bool BSScript::NativeFunction2<Actor, void, BGSPerk*, bool>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    BGSPerk* p1 = 0 < arStackFrame.uiSize ? BSScript_TypeTraits_BGSPerk_ExtractFromVariable(&arStackFrame.GetVariable(0, uipageHint), arVM) : nullptr;
    bool p2 = 1 < arStackFrame.uiSize ? UnpackBool(&arStackFrame.GetVariable(1, uipageHint)) : false;
    return BSScript_NativeFunction2_StubHandler_CallStub_BGSPerk(arSelf, pStub, p1, p2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_Actor_void_BGSPerk_bool_MarshallAndDispatch

// @f4 0x1413a2b80  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_Actor {
class Actor;
class SpellItem;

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
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
SpellItem* BSScript_TypeTraits_SpellItem_ExtractFromVariable_BGSActorBindings_2(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction2_StubHandler_CallStub_Actor_SpellItem_0(BSScript::Variable& baseValue, void* callback, SpellItem* arg1, unsigned int arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline uint32_t UnpackUInt(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == ::BSScript::TypeInfo_RawType::INT ? (v->uiValue.i < 0 ? 0 : v->uiValue.i) : 0;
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
bool BSScript::NativeFunction2<Actor, void, SpellItem*, unsigned int>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    SpellItem* p1 = 0 < arStackFrame.uiSize ? BSScript_TypeTraits_SpellItem_ExtractFromVariable_BGSActorBindings_2(&arStackFrame.GetVariable(0, uipageHint), arVM) : nullptr;
    uint32_t p2 = 1 < arStackFrame.uiSize ? UnpackUInt(&arStackFrame.GetVariable(1, uipageHint)) : 0u;
    return BSScript_NativeFunction2_StubHandler_CallStub_Actor_SpellItem_0(arSelf, pStub, p1, p2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_Actor

// @f4 0x1413a2c70  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_Actor_void_TESFaction_int_MarshallAndDispatch {
class Actor;
class TESFaction;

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
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
TESFaction* BSScript_TypeTraits_TESFaction_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction2_StubHandler_CallStub_Actor_TESFaction_int(BSScript::Variable& baseValue, void* callback, TESFaction* arg1, int arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline int32_t UnpackInt(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == ::BSScript::TypeInfo_RawType::INT ? v->uiValue.i : 0;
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
bool BSScript::NativeFunction2<Actor, void, TESFaction*, int>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    TESFaction* p1 = 0 < arStackFrame.uiSize ? BSScript_TypeTraits_TESFaction_ExtractFromVariable(&arStackFrame.GetVariable(0, uipageHint), arVM) : nullptr;
    int32_t arg2 = 1 < arStackFrame.uiSize ? UnpackInt(&arStackFrame.GetVariable(1, uipageHint)) : 0;
    return BSScript_NativeFunction2_StubHandler_CallStub_Actor_TESFaction_int(arSelf, pStub, p1, arg2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_Actor_void_TESFaction_int_MarshallAndDispatch

// @f4 0x1413a2d50  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_Actor_void_TESForm_int_MarshallAndDispatch {
class Actor;
class TESForm;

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
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
TESForm* BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSActorBindings(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction2_StubHandler_CallStub_TESForm_int(BSScript::Variable& baseValue, void* callback, TESForm* arg1, int arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline int32_t UnpackInt(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == ::BSScript::TypeInfo_RawType::INT ? v->uiValue.i : 0;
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
bool BSScript::NativeFunction2<Actor, void, TESForm*, int>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    TESForm* p1 = 0 < arStackFrame.uiSize ? BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSActorBindings(&arStackFrame.GetVariable(0, uipageHint), arVM) : nullptr;
    int32_t arg2 = 1 < arStackFrame.uiSize ? UnpackInt(&arStackFrame.GetVariable(1, uipageHint)) : 0;
    return BSScript_NativeFunction2_StubHandler_CallStub_TESForm_int(arSelf, pStub, p1, arg2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_Actor_void_TESForm_int_MarshallAndDispatch

// @f4 0x1413a2e30  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_Actor_bool {
class Actor;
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
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
TESObjectREFR* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction2_StubHandler_CallStub_Actor_TESObjectREFR_bool(BSScript::Variable& baseValue, void* callback, TESObjectREFR* arg1, bool arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline bool UnpackBool(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == ::BSScript::TypeInfo_RawType::BOOL ? (v->uiValue.raw != 0) : false;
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
bool BSScript::NativeFunction2<Actor, void, TESObjectREFR*, bool>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    TESObjectREFR* p1 = 0 < arStackFrame.uiSize ? BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(&arStackFrame.GetVariable(0, uipageHint), arVM) : nullptr;
    bool p2 = 1 < arStackFrame.uiSize ? UnpackBool(&arStackFrame.GetVariable(1, uipageHint)) : false;
    return BSScript_NativeFunction2_StubHandler_CallStub_Actor_TESObjectREFR_bool(arSelf, pStub, p1, p2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_Actor_bool

// @f4 0x1413a2f20  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_Actor_void_bool_bool_MarshallAndDispatch {
class Actor;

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
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
bool BSScript_NativeFunction2_StubHandler_CallStub_Actor_bool_0_BGSActorBindings_2(BSScript::Variable& baseValue, void* callback, bool arg1, bool arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline bool UnpackBool(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == ::BSScript::TypeInfo_RawType::BOOL ? (v->uiValue.raw != 0) : false;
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
bool BSScript::NativeFunction2<Actor, void, bool, bool>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    bool p1 = 0 < arStackFrame.uiSize ? UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.rkParent, &arStackFrame, 0, uipageHint)) : false;
    bool p2 = 1 < arStackFrame.uiSize ? UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.rkParent, &arStackFrame, 1, uipageHint)) : false;
    return BSScript_NativeFunction2_StubHandler_CallStub_Actor_bool_0_BGSActorBindings_2(arSelf, pStub, p1, p2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_Actor_void_bool_bool_MarshallAndDispatch

// @f4 0x1413a3020  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_BGSAction {
class Actor;
class BGSAction;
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
BGSAction* BSScript_TypeTraits_BGSAction_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
TESObjectREFR* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction2_StubHandler_CallStub_BGSAction(BSScript::Variable& baseValue, void* callback, BGSAction* arg1, TESObjectREFR* arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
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
bool BSScript::NativeFunction2<Actor, bool, BGSAction*, TESObjectREFR*>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    BGSAction* p1 = 0 < arStackFrame.uiSize ? BSScript_TypeTraits_BGSAction_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.rkParent, &arStackFrame, 0, uipageHint), arVM) : nullptr;
    TESObjectREFR* p2 = 1 < arStackFrame.uiSize ? BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.rkParent, &arStackFrame, 1, uipageHint), arVM) : nullptr;
    return BSScript_NativeFunction2_StubHandler_CallStub_BGSAction(arSelf, pStub, p1, p2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_BGSAction

// @f4 0x1413a3100  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_BGSAssociationType {
class Actor;
class BGSAssociationType;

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
Actor* BSScript_TypeTraits_Actor_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
BGSAssociationType* BSScript_TypeTraits_BGSAssociationType_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction2_StubHandler_CallStub_BGSAssociationType(BSScript::Variable& baseValue, void* callback, BGSAssociationType* arg1, Actor* arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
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
bool BSScript::NativeFunction2<Actor, bool, BGSAssociationType*, Actor*>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    BGSAssociationType* p1 = 0 < arStackFrame.uiSize ? BSScript_TypeTraits_BGSAssociationType_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.rkParent, &arStackFrame, 0, uipageHint), arVM) : nullptr;
    Actor* p2 = 1 < arStackFrame.uiSize ? BSScript_TypeTraits_Actor_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.rkParent, &arStackFrame, 1, uipageHint), arVM) : nullptr;
    return BSScript_NativeFunction2_StubHandler_CallStub_BGSAssociationType(arSelf, pStub, p1, p2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_BGSAssociationType

// @f4 0x1413a31e0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_Actor_bool_SpellItem_bool_MarshallAndDispatch {
class Actor;
class SpellItem;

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
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
SpellItem* BSScript_TypeTraits_SpellItem_ExtractFromVariable_BGSActorBindings_2(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction2_StubHandler_CallStub_Actor_bool_SpellItem(BSScript::Variable& baseValue, void* callback, SpellItem* arg1, bool arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline bool UnpackBool(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == ::BSScript::TypeInfo_RawType::BOOL ? (v->uiValue.raw != 0) : false;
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
bool BSScript::NativeFunction2<Actor, bool, SpellItem*, bool>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    SpellItem* p1 = 0 < arStackFrame.uiSize ? BSScript_TypeTraits_SpellItem_ExtractFromVariable_BGSActorBindings_2(&arStackFrame.GetVariable(0, uipageHint), arVM) : nullptr;
    bool p2 = 1 < arStackFrame.uiSize ? UnpackBool(&arStackFrame.GetVariable(1, uipageHint)) : false;
    return BSScript_NativeFunction2_StubHandler_CallStub_Actor_bool_SpellItem(arSelf, pStub, p1, p2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_Actor_bool_SpellItem_bool_MarshallAndDispatch

// @f4 0x1413a32d0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_TESIdleForm {
class Actor;
class TESIdleForm;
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
TESIdleForm* BSScript_TypeTraits_TESIdleForm_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
TESObjectREFR* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction2_StubHandler_CallStub_TESIdleForm(BSScript::Variable& baseValue, void* callback, TESIdleForm* arg1, TESObjectREFR* arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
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
bool BSScript::NativeFunction2<Actor, bool, TESIdleForm*, TESObjectREFR*>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    TESIdleForm* p1 = 0 < arStackFrame.uiSize ? BSScript_TypeTraits_TESIdleForm_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.rkParent, &arStackFrame, 0, uipageHint), arVM) : nullptr;
    TESObjectREFR* p2 = 1 < arStackFrame.uiSize ? BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.rkParent, &arStackFrame, 1, uipageHint), arVM) : nullptr;
    return BSScript_NativeFunction2_StubHandler_CallStub_TESIdleForm(arSelf, pStub, p1, p2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_TESIdleForm

// @f4 0x1413a33b0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_Actor_bool_float {
class Actor;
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
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
TESObjectREFR* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction2_StubHandler_CallStub_Actor_float(BSScript::Variable& baseValue, void* callback, TESObjectREFR* arg1, float arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline float UnpackFloat(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == ::BSScript::TypeInfo_RawType::FLOAT ? v->uiValue.f : 0.0f;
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
bool BSScript::NativeFunction2<Actor, bool, TESObjectREFR*, float>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    TESObjectREFR* p1 = 0 < arStackFrame.uiSize ? BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(&arStackFrame.GetVariable(0, uipageHint), arVM) : nullptr;
    float p2 = 1 < arStackFrame.uiSize ? UnpackFloat(&arStackFrame.GetVariable(1, uipageHint)) : 0.0f;
    return BSScript_NativeFunction2_StubHandler_CallStub_Actor_float(arSelf, pStub, p1, p2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_Actor_bool_float

// @f4 0x1413a34a0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction3_MarshallAndDispatch_BGSHeadPart {
class Actor;
class BGSHeadPart;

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
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
BGSHeadPart* BSScript_TypeTraits_BGSHeadPart_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction3_StubHandler_CallStub_BGSHeadPart(BSScript::Variable& baseValue, void* callback, BGSHeadPart* arg1, bool arg2, bool arg3, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline bool UnpackBool(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == ::BSScript::TypeInfo_RawType::BOOL ? (v->uiValue.raw != 0) : false;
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
bool BSScript::NativeFunction3<Actor, void, BGSHeadPart*, bool, bool>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    BGSHeadPart* p1 = 0 < arStackFrame.uiSize ? BSScript_TypeTraits_BGSHeadPart_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.rkParent, &arStackFrame, 0, uipageHint), arVM) : nullptr;
    bool p2 = 1 < arStackFrame.uiSize ? UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.rkParent, &arStackFrame, 1, uipageHint)) : false;
    bool p3 = 2 < arStackFrame.uiSize ? UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.rkParent, &arStackFrame, 2, uipageHint)) : false;
    return BSScript_NativeFunction3_StubHandler_CallStub_BGSHeadPart(arSelf, pStub, p1, p2, p3, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction3_MarshallAndDispatch_BGSHeadPart

// @f4 0x1413a35d0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction3_MarshallAndDispatch_Actor_TESForm {
class Actor;
class TESForm;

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
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
TESForm* BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSActorBindings(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction3_StubHandler_CallStub_Actor_TESForm(BSScript::Variable& baseValue, void* callback, TESForm* arg1, bool arg2, bool arg3, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline bool UnpackBool(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == ::BSScript::TypeInfo_RawType::BOOL ? (v->uiValue.raw != 0) : false;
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
bool BSScript::NativeFunction3<Actor, void, TESForm*, bool, bool>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    TESForm* p1 = 0 < arStackFrame.uiSize ? BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSActorBindings(BSScript_Stack_GetStackFrameVariable(arStackFrame.rkParent, &arStackFrame, 0, uipageHint), arVM) : nullptr;
    bool p2 = 1 < arStackFrame.uiSize ? UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.rkParent, &arStackFrame, 1, uipageHint)) : false;
    bool p3 = 2 < arStackFrame.uiSize ? UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.rkParent, &arStackFrame, 2, uipageHint)) : false;
    return BSScript_NativeFunction3_StubHandler_CallStub_Actor_TESForm(arSelf, pStub, p1, p2, p3, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction3_MarshallAndDispatch_Actor_TESForm

// @f4 0x1413a3700  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction3_Actor_void_bool_bool_bool_MarshallAndDispatch {
class Actor;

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
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
bool BSScript_NativeFunction3_StubHandler_CallStub_Actor_bool(BSScript::Variable& baseValue, void* callback, bool arg1, bool arg2, bool arg3, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline bool UnpackBool(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == ::BSScript::TypeInfo_RawType::BOOL ? (v->uiValue.raw != 0) : false;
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
bool BSScript::NativeFunction3<Actor, void, bool, bool, bool>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    bool p1 = 0 < arStackFrame.uiSize ? UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.rkParent, &arStackFrame, 0, uipageHint)) : false;
    bool p2 = 1 < arStackFrame.uiSize ? UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.rkParent, &arStackFrame, 1, uipageHint)) : false;
    bool p3 = 2 < arStackFrame.uiSize ? UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.rkParent, &arStackFrame, 2, uipageHint)) : false;
    return BSScript_NativeFunction3_StubHandler_CallStub_Actor_bool(arSelf, pStub, p1, p2, p3, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction3_Actor_void_bool_bool_bool_MarshallAndDispatch

// @f4 0x1413a3830  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction4_MarshallAndDispatch_Actor_BSFixedString {

struct Variable {
    uint64_t type;
    union {
        int32_t intVal;
        float floatVal;
        uint8_t boolVal;
        uint64_t raw;
    };
};

struct StackFrame {
    void* rkParent;
    uint8_t pad8[0x30];
    uint32_t uiSize;
};

struct BSScript_NativeFunction4 {
    uint8_t pad0[0x50];
    void* pStub;

    bool MarshallAndDispatch(
        Variable& self,
        void* vm,
        uint32_t stackId,
        Variable& outResult,
        const StackFrame& frame) const;
};

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(void* parent, const StackFrame* frame);
const Variable* BSScript_Stack_GetStackFrameVariable(void* parent, const StackFrame* frame, uint32_t idx, uint32_t baseIdx);
extern BSFixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern void (*atexit_BSFixedString_QEmptyString_empty)();
const BSFixedString* BSScript_Variable_AsStringReference(const Variable* var);
void BSFixedString_ctor_char(BSFixedString* dst, const char* src);
int atexit_atonexit(void (*fn)());
uint32_t BSScript_TypeInfo_GetRawType(const Variable* var);
bool BSScript_NativeFunction4_StubHandler_CallStub_Actor_BSFixedString(Variable* self, void* callback, const BSFixedString* a0, bool a1, bool a2, bool a3, void* vm, uint32_t stackId, Variable* outResult);
}

static inline const BSFixedString* UnpackString(const StackFrame& frame, uint32_t idx, uint32_t baseIdx) {
    if (idx < frame.uiSize) {
        return BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(frame.rkParent, &frame, idx, baseIdx));
    }
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(reinterpret_cast<void (*)()>(&atexit_BSFixedString_QEmptyString_empty));
    }
    return &BSFixedString_QEmptyString_empty;
}

static inline bool UnpackBool(const StackFrame& frame, uint32_t idx, uint32_t baseIdx) {
    if (idx < frame.uiSize) {
        const Variable* v = BSScript_Stack_GetStackFrameVariable(frame.rkParent, &frame, idx, baseIdx);
        if (BSScript_TypeInfo_GetRawType(v) == BSScript::TypeInfo_RawType::BOOL) {
            return v->raw != 0;
        }
    }
    return false;
}

// Marshals script arguments from the stack frame and dispatches to the native function stub.
// src: PC_PDB_2019 0x1413a3830
bool BSScript_NativeFunction4::MarshallAndDispatch(
    Variable& arSelf,
    void* arVM,
    uint32_t auiStackID,
    Variable& arRetVal,
    const StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    const BSFixedString* p1 = UnpackString(arStackFrame, 0, uipageHint);
    bool p2 = UnpackBool(arStackFrame, 1, uipageHint);
    bool p3 = UnpackBool(arStackFrame, 2, uipageHint);
    bool p4 = UnpackBool(arStackFrame, 3, uipageHint);
    return BSScript_NativeFunction4_StubHandler_CallStub_Actor_BSFixedString(&arSelf, this->pStub, p1, p2, p3, p4, arVM, auiStackID, &arRetVal);
}
}   // namespace ns_BSScript_NativeFunction4_MarshallAndDispatch_Actor_BSFixedString

// @f4 0x1413a39d0  bsscript/bsscriptarraywrapper.h:63
namespace ns_BSScript_ArrayWrapper_Actor_QTypeInfo {
class ObjectTypeInfo
{
public:
    virtual ~ObjectTypeInfo();

    long refCount;  // 08
};

struct ObjectTypePointer
{
    ObjectTypeInfo* object;

    void Release()
    {
        ObjectTypeInfo* current = object;
        if (current && !_InterlockedDecrement(&current->refCount))
            delete current;
    }
};

struct TypeInfo
{
    union
    {
        uint64_t raw;
        uint32_t rawType;
    };

    TypeInfo(uint32_t type) : raw(0) { rawType = type; }

    bool IsComplex() const { return rawType >= 0x12; }
    bool IsSimpleArray() const { return rawType >= 0xb && rawType <= 0x11; }
    bool IsArray() const
    {
        return IsSimpleArray() || (IsComplex() && (raw & 1) != 0);
    }
    void SetArray()
    {
        if (!IsArray())
        {
            if (IsComplex())
                raw |= 1;
            else
                rawType = IsSimpleArray() ? rawType : rawType + 10;
        }
    }
};

TypeInfo BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(const ObjectTypePointer& type, bool isArray);

class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Unk08();
    virtual bool GetScriptObjectType(uint32_t formType, ObjectTypePointer& type);
};

// Returns the array type of the script object type registered for form type 0x41.
TypeInfo BSScript_ArrayWrapper_Actor_QTypeInfo(IVirtualMachine* arVM)
{
    ObjectTypePointer type;
    type.object = 0;
    TypeInfo info = arVM->GetScriptObjectType(0x41, type) ? BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(type, false) : TypeInfo(1);
    type.Release();
    TypeInfo result = info;
    result.SetArray();
    return result;
}
}   // namespace ns_BSScript_ArrayWrapper_Actor_QTypeInfo

// @f4 0x1413a3a90  bsscript/bsscripttypetraitsobject.inl:455
namespace ns_BSScript_TypeTraits_SpellItem_QTypeInfo_BGSActorBindings {
extern "C" uint64_t* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_SpellItem_QTypeInfo_BGSActorBindings(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 25, &p)) {
        src = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace ns_BSScript_TypeTraits_SpellItem_QTypeInfo_BGSActorBindings

// @f4 0x1413a3b10  bsscript/bsscripttypetraitsobject.inl:287
namespace ns_BSScript_TypeTraits_BGSAction_QTypeInfo {
struct ScriptObject;
struct ScriptContext;

struct ScriptObjectDispatch
{
    void (*destroy)(ScriptObject*, uint32_t);
};

struct ScriptObject
{
    const ScriptObjectDispatch* dispatch;
    long references;
};

struct ScriptContextDispatch
{
    const void* inheritedMethods[9];
    bool (*getObject)(ScriptContext*, uint32_t, ScriptObject**);
};

struct ScriptContext
{
    const ScriptContextDispatch* dispatch;
};

union ScriptValue
{
    uint64_t encoded;
    uint32_t type;
};

ScriptValue* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(ScriptValue* value, ScriptObject* const* object, bool borrowed);

ScriptValue* BSScript_TypeTraits_BGSAction_QTypeInfo(ScriptValue* result, ScriptContext* context)
{
    ScriptObject* object = 0;
    ScriptValue objectValue;
    ScriptValue emptyValue;
    const ScriptValue* selected;
    if (context->dispatch->getObject(context, 6, &object))
    {
        selected = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&objectValue, &object, false);
    }
    else
    {
        emptyValue.encoded = 0;
        emptyValue.type = 1;
        selected = &emptyValue;
    }
    *result = *selected;

    ScriptObject* acquired = object;
    if (acquired && !_InterlockedDecrement(&acquired->references))
        acquired->dispatch->destroy(acquired, 1);

    return result;
}
}   // namespace ns_BSScript_TypeTraits_BGSAction_QTypeInfo

// @f4 0x1413a3b90  bsscript/bsscripttypetraitsobject.inl:287
namespace ns_BSScript_TypeTraits_BGSAssociationType_QTypeInfo {
extern "C" uint64_t* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_BGSAssociationType_QTypeInfo(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 127, &p)) {
        src = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace ns_BSScript_TypeTraits_BGSAssociationType_QTypeInfo

// @f4 0x1413a3c10  bsscript/bsscripttypetraitsobject.inl:287
namespace ns_BSScript_TypeTraits_BGSHeadPart_QTypeInfo {
extern "C" uint64_t* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_BGSHeadPart_QTypeInfo(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 15, &p)) {
        src = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace ns_BSScript_TypeTraits_BGSHeadPart_QTypeInfo

// @f4 0x1413a3c90  bsscript/bsscripttypetraitsobject.inl:287
namespace ns_BSScript_TypeTraits_BGSKeyword_QTypeInfo_BGSActorBindings {
struct RefCountedValue
{
    struct Dispatch
    {
        void (*Destroy)(RefCountedValue*, unsigned int);
    };

    Dispatch* dispatch;
    long references;

    void Release()
    {
        if (_InterlockedDecrement(&references) == 0)
            dispatch->Destroy(this, 1);
    }
};

struct ValueReader
{
    struct Dispatch
    {
        void* otherOperations[9];
        bool (*Read)(ValueReader*, unsigned int, RefCountedValue**);
    };

    Dispatch* dispatch;
};

struct TaggedValue
{
    union
    {
        uint64_t representation;
        uint32_t kind;
    };
};

TaggedValue* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(TaggedValue* result, RefCountedValue* const* value, bool borrowed);

TaggedValue* BSScript_TypeTraits_BGSKeyword_QTypeInfo_BGSActorBindings(TaggedValue* result, ValueReader* reader)
{
    RefCountedValue* value = 0;
    TaggedValue converted;
    TaggedValue fallback;
    const TaggedValue* selected;
    if (reader->dispatch->Read(reader, 4, &value))
    {
        selected = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&converted, &value, false);
    }
    else
    {
        fallback.representation = 0;
        fallback.kind = 1;
        selected = &fallback;
    }

    *result = *selected;
    if (value)
        value->Release();
    return result;
}
}   // namespace ns_BSScript_TypeTraits_BGSKeyword_QTypeInfo_BGSActorBindings

// @f4 0x1413a3d10  bsscript/bsscripttypetraitsobject.inl:287
namespace ns_BSScript_TypeTraits_BGSOutfit_QTypeInfo {
extern "C" uint64_t* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_BGSOutfit_QTypeInfo(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 128, &p)) {
        src = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace ns_BSScript_TypeTraits_BGSOutfit_QTypeInfo

// @f4 0x1413a3d90  bsscript/bsscripttypetraitsobject.inl:287
namespace ns_BSScript_TypeTraits_BGSPerk_QTypeInfo {
struct ObjectTypeInfo
{
    virtual void Destroy(uint32_t flags);
    long uiRefCount;

    void Release()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0)
            Destroy(1);
    }
};

struct BSTSmartPointer_BSScript_ObjectTypeInfo
{
    ObjectTypeInfo* pPtr;

    void Release()
    {
        ObjectTypeInfo* type = pPtr;
        if (type)
            type->Release();
    }
};

struct ScriptType
{
    union
    {
        uint64_t value;
        uint32_t primitive;
    };

    explicit ScriptType(uint32_t kind) : value(0)
    {
        primitive = kind;
    }
};

struct IVirtualMachine
{
    typedef bool (*FindType)(IVirtualMachine*, uint32_t, BSTSmartPointer_BSScript_ObjectTypeInfo*);
    static const size_t FindTypeSlot = 0x48 / sizeof(FindType);
    const FindType* vtable;

    bool Find(uint32_t formType, BSTSmartPointer_BSScript_ObjectTypeInfo* result)
    {
        return vtable[FindTypeSlot](this, formType, result);
    }
};

ScriptType BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(const BSTSmartPointer_BSScript_ObjectTypeInfo& type, bool isArray);

ScriptType BSScript_TypeTraits_BGSPerk_QTypeInfo(IVirtualMachine* arVM)
{
    BSTSmartPointer_BSScript_ObjectTypeInfo pobjType = { 0 };
    ScriptType result = arVM->Find(0x5f, &pobjType)
        ? BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(pobjType, false)
        : ScriptType(1);
    pobjType.Release();
    return result;
}
}   // namespace ns_BSScript_TypeTraits_BGSPerk_QTypeInfo

// @f4 0x1413a3e10  bsscript/bsscripttypetraitsobject.inl:287
namespace ns_BSScript_TypeTraits_BGSTextureSet_QTypeInfo {
class ObjectTypeInfo
{
public:
    virtual void* DeletingDtor(uint32_t flags);
    volatile long refCount;     // 0x08
};

struct Result
{
    union
    {
        uint64_t raw;
        uint32_t type;
    };

    Result() {}
    Result(uint32_t t) { raw = 0; type = t; }
    Result(const Result& o) { raw = o.raw; }
    Result& operator=(const Result& o) { raw = o.raw; return *this; }
};

Result* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(Result* out, ObjectTypeInfo** in, int flag);

class IVirtualMachine
{
public:
    virtual void v0();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void v8();
    virtual bool GetScriptObjectType(uint32_t id, ObjectTypeInfo** out);
};

Result BSScript_TypeTraits_BGSTextureSet_QTypeInfo(IVirtualMachine* src)
{
    ObjectTypeInfo* pobjType = 0;
    Result tmp;
    Result one;
    Result* p;
    if (src->GetScriptObjectType(9, &pobjType))
        p = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp, &pobjType, 0);
    else
    {
        one.raw = 0;
        p = &one;
        one.type = 1;
    }
    Result result(*p);
    ObjectTypeInfo* r = pobjType;
    if (r && _InterlockedDecrement(&r->refCount) == 0)
        r->DeletingDtor(1);
    return result;
}
}   // namespace ns_BSScript_TypeTraits_BGSTextureSet_QTypeInfo

// @f4 0x1413a3e90  bsscript/bsscripttypetraitsobject.inl:287
namespace ns_BSScript_TypeTraits_BGSVoiceType_QTypeInfo_BGSActorBindings {
extern "C" uint64_t* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_BGSVoiceType_QTypeInfo_BGSActorBindings(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 101, &p)) {
        src = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace ns_BSScript_TypeTraits_BGSVoiceType_QTypeInfo_BGSActorBindings

// @f4 0x1413a3f10  bsscript/bsscripttypetraitsobject.inl:287
namespace ns_BSScript_TypeTraits_SpellItem_QTypeInfo_BGSActorBindings_2 {
extern "C" uint64_t* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_SpellItem_QTypeInfo_BGSActorBindings_2(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 25, &p)) {
        src = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace ns_BSScript_TypeTraits_SpellItem_QTypeInfo_BGSActorBindings_2

// @f4 0x1413a3f90  bsscript/bsscripttypetraitsobject.inl:287
namespace ns_BSScript_TypeTraits_TESCombatStyle_QTypeInfo {
extern "C" uint64_t* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_TESCombatStyle_QTypeInfo(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 83, &p)) {
        src = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace ns_BSScript_TypeTraits_TESCombatStyle_QTypeInfo

// @f4 0x1413a4010  bsscript/bsscripttypetraitsobject.inl:287
namespace ns_BSScript_TypeTraits_TESFaction_QTypeInfo_BGSActorBindings {
extern "C" uint64_t* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_TESFaction_QTypeInfo_BGSActorBindings(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 14, &p)) {
        src = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace ns_BSScript_TypeTraits_TESFaction_QTypeInfo_BGSActorBindings

// @f4 0x1413a4090  bsscript/bsscripttypetraitsobject.inl:287
namespace ns_BSScript_TypeTraits_TESIdleForm_QTypeInfo {
class ObjectTypeInfo {
public:
    virtual ~ObjectTypeInfo();
    volatile long referenceCount;
};


union ScriptTypeInfo {
    uintptr_t value;
    uint32_t primitive;
};

ScriptTypeInfo* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(ScriptTypeInfo* result, ObjectTypeInfo** type, bool isArray);

// src: reasoned name from looking up an object type for form type 0x51.
ScriptTypeInfo* ResolveScriptObjectType51(ScriptTypeInfo* result, ScriptVirtualMachine* machine)
{
    ObjectTypeInfo* objectType = nullptr;
    typedef bool (*GetObjectType)(ScriptVirtualMachine*, uint32_t, ObjectTypeInfo**);
    GetObjectType* dispatch = *reinterpret_cast<GetObjectType**>(machine);

    ScriptTypeInfo objectInfo;
    ScriptTypeInfo fallback;
    const ScriptTypeInfo* info;
    if (dispatch[9](machine, 0x51, &objectType)) {
        info = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&objectInfo, &objectType, false);
    } else {
        fallback.value = 0;
        fallback.primitive = 1;
        info = &fallback;
    }

    ObjectTypeInfo* reference = objectType;
    *result = *info;
    if (reference && _InterlockedDecrement(&reference->referenceCount) == 0) {
        delete reference;
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_TESIdleForm_QTypeInfo

// @f4 0x1413a4110  bsscript/bsscripttypetraitsobject.inl:287
namespace ns_BSScript_TypeTraits_TESNPC_QTypeInfo_BGSActorBindings {
extern "C" uint64_t* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_TESNPC_QTypeInfo_BGSActorBindings(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 45, &p)) {
        src = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace ns_BSScript_TypeTraits_TESNPC_QTypeInfo_BGSActorBindings

// @f4 0x1413a4190  bsscript/bsscripttypetraitsobject.inl:287
namespace ns_BSScript_TypeTraits_TESObjectARMO_QTypeInfo_BGSActorBindings {
struct ObjectTypeInfo
{
    virtual void Destroy(uint32_t flags);
    long uiRefCount;

    void Release()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0)
            Destroy(1);
    }
};

struct BSTSmartPointer_BSScript_ObjectTypeInfo
{
    ObjectTypeInfo* pPtr;

    void Release()
    {
        ObjectTypeInfo* type = pPtr;
        if (type)
            type->Release();
    }
};

struct ScriptType
{
    union
    {
        uint64_t value;
        uint32_t primitive;
    };

    explicit ScriptType(uint32_t kind) : value(0)
    {
        primitive = kind;
    }
};

struct IVirtualMachine
{
    typedef bool (*FindType)(IVirtualMachine*, uint32_t, BSTSmartPointer_BSScript_ObjectTypeInfo*);
    static const size_t FindTypeSlot = 0x48 / sizeof(FindType);
    const FindType* vtable;

    bool Find(uint32_t formType, BSTSmartPointer_BSScript_ObjectTypeInfo* result)
    {
        return vtable[FindTypeSlot](this, formType, result);
    }
};

ScriptType BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(const BSTSmartPointer_BSScript_ObjectTypeInfo& type, bool isArray);

ScriptType BSScript_TypeTraits_TESObjectARMO_QTypeInfo_BGSActorBindings(IVirtualMachine* arVM)
{
    BSTSmartPointer_BSScript_ObjectTypeInfo pobjType = { 0 };
    ScriptType result = arVM->Find(0x1d, &pobjType)
        ? BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(pobjType, false)
        : ScriptType(1);
    pobjType.Release();
    return result;
}
}   // namespace ns_BSScript_TypeTraits_TESObjectARMO_QTypeInfo_BGSActorBindings

// @f4 0x1413a4210  bsscript/bsscripttypetraitsobject.inl:287
namespace ns_BSScript_TypeTraits_TESObjectWEAP_QTypeInfo_BGSActorBindings {
extern "C" uint64_t* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_TESObjectWEAP_QTypeInfo_BGSActorBindings(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 43, &p)) {
        src = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace ns_BSScript_TypeTraits_TESObjectWEAP_QTypeInfo_BGSActorBindings

// @f4 0x1413a4290  bsscript/bsscripttypetraitsobject.inl:287
namespace ns_BSScript_TypeTraits_TESPackage_QTypeInfo_BGSActorBindings {
extern "C" uint64_t* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_TESPackage_QTypeInfo_BGSActorBindings(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 82, &p)) {
        src = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace ns_BSScript_TypeTraits_TESPackage_QTypeInfo_BGSActorBindings

// @f4 0x1413a4310  bsscript/bsscripttypetraitsobject.inl:287
namespace ns_BSScript_TypeTraits_TESRace_QTypeInfo_BGSActorBindings {
extern "C" uint64_t* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_TESRace_QTypeInfo_BGSActorBindings(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 17, &p)) {
        src = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace ns_BSScript_TypeTraits_TESRace_QTypeInfo_BGSActorBindings

// @f4 0x1413a4390  bsscript/bsscripttypetraitsobject.inl:371
namespace ns_BSScript_TypeTraits_SpellItem_QTypeInfo_BGSActorBindings_3 {
struct ObjectTypeInfo
{
    virtual void Destroy(uint32_t flags);
    long uiRefCount;

    void Release()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0)
            Destroy(1);
    }
};

struct BSTSmartPointer_BSScript_ObjectTypeInfo
{
    ObjectTypeInfo* pPtr;

    void Release()
    {
        ObjectTypeInfo* type = pPtr;
        if (type)
            type->Release();
    }
};

struct ScriptType
{
    union
    {
        uint64_t value;
        uint32_t primitive;
    };

    explicit ScriptType(uint32_t kind) : value(0)
    {
        primitive = kind;
    }
};

struct IVirtualMachine
{
    typedef bool (*FindType)(IVirtualMachine*, uint32_t, BSTSmartPointer_BSScript_ObjectTypeInfo*);
    static const size_t FindTypeSlot = 0x48 / sizeof(FindType);
    const FindType* vtable;

    bool Find(uint32_t formType, BSTSmartPointer_BSScript_ObjectTypeInfo* result)
    {
        return vtable[FindTypeSlot](this, formType, result);
    }
};

ScriptType BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(const BSTSmartPointer_BSScript_ObjectTypeInfo& type, bool isArray);

ScriptType BSScript_TypeTraits_SpellItem_QTypeInfo_BGSActorBindings_3(IVirtualMachine* arVM)
{
    BSTSmartPointer_BSScript_ObjectTypeInfo pobjType = { 0 };
    ScriptType result = arVM->Find(0x19, &pobjType)
        ? BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(pobjType, false)
        : ScriptType(1);
    pobjType.Release();
    return result;
}
}   // namespace ns_BSScript_TypeTraits_SpellItem_QTypeInfo_BGSActorBindings_3

// @f4 0x1413a4410  bsscript/bsscripttypetraitsobject.inl:371
namespace ns_BSScript_TypeTraits_TESFaction_QTypeInfo_BGSActorBindings_2 {
extern "C" uint64_t* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_TESFaction_QTypeInfo_BGSActorBindings_2(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 14, &p)) {
        src = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace ns_BSScript_TypeTraits_TESFaction_QTypeInfo_BGSActorBindings_2

// @f4 0x1413a4490  bsscript/bsscripttypetraitsobject.inl:371
namespace ns_BSScript_TypeTraits_TESNPC_QTypeInfo_BGSActorBindings_2 {
extern "C" uint64_t* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_TESNPC_QTypeInfo_BGSActorBindings_2(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 45, &p)) {
        src = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace ns_BSScript_TypeTraits_TESNPC_QTypeInfo_BGSActorBindings_2

// @f4 0x1413a4510  bsscript/bsscripttypetraitsobject.inl:371
namespace ns_BSScript_TypeTraits_TESObjectARMO_QTypeInfo_BGSActorBindings_2 {
struct ObjectTypeInfo
{
    virtual ~ObjectTypeInfo();
    long uiRefCount;
};

struct ObjectSource
{
    enum { kReadSlot = 9 };
    void** dispatch;

    bool Read(unsigned property, ObjectTypeInfo*& object)
    {
        typedef bool (*ReadFunction)(ObjectSource*, unsigned, ObjectTypeInfo*&);
        return reinterpret_cast<ReadFunction>(dispatch[kReadSlot])(this, property, object);
    }
};

struct PropertyValue
{
    struct EmptyValue
    {
        uint32_t kind;
        uint32_t detail;
    };

    union
    {
        uint64_t taggedObject;
        EmptyValue empty;
    };

    void SetEmpty()
    {
        taggedObject = 0;
        empty.kind = 1;
    }
};

PropertyValue* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(PropertyValue* result, ObjectTypeInfo* const& object, bool useAlternateType);

PropertyValue* BSScript_TypeTraits_TESObjectARMO_QTypeInfo_BGSActorBindings_2(PropertyValue* result, ObjectSource* source)
{
    ObjectTypeInfo* object = 0;
    PropertyValue value;
    PropertyValue emptyValue;
    PropertyValue* selected;
    if (source->Read(0x1d, object))
    {
        selected = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&value, object, false);
    }
    else
    {
        emptyValue.SetEmpty();
        selected = &emptyValue;
    }

    ObjectTypeInfo* retainedObject = object;
    *result = *selected;
    if (retainedObject && _InterlockedDecrement(&retainedObject->uiRefCount) == 0)
        delete retainedObject;
    return result;
}
}   // namespace ns_BSScript_TypeTraits_TESObjectARMO_QTypeInfo_BGSActorBindings_2

// @f4 0x1413a4590  bsscript/bsscripttypetraitsobject.inl:371
namespace ns_BSScript_TypeTraits_TESObjectWEAP_QTypeInfo_BGSActorBindings_2 {
extern "C" uint64_t* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_TESObjectWEAP_QTypeInfo_BGSActorBindings_2(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 43, &p)) {
        src = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace ns_BSScript_TypeTraits_TESObjectWEAP_QTypeInfo_BGSActorBindings_2

// @f4 0x1413a4610  bsscript/bsscripttypetraitsobject.inl:371
namespace ns_BSScript_TypeTraits_TESRace_QTypeInfo_BGSActorBindings_2 {
extern "C" uint64_t* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_TESRace_QTypeInfo_BGSActorBindings_2(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 17, &p)) {
        src = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace ns_BSScript_TypeTraits_TESRace_QTypeInfo_BGSActorBindings_2

// @f4 0x1413a4690  bsscript/bsscripttypetraitsarray.inl:23
namespace ns_BSScript_TypeTraits_BSScript_ArrayWrapper_Actor_QTypeInfo {
void BSScript_ArrayWrapper_Actor_QTypeInfo(void* apThis);

void* BSScript_TypeTraits_BSScript_ArrayWrapper_Actor_QTypeInfo(void* apThis)
{
	BSScript_ArrayWrapper_Actor_QTypeInfo(apThis);
	return apThis;
}
}   // namespace ns_BSScript_TypeTraits_BSScript_ArrayWrapper_Actor_QTypeInfo

// @f4 0x1413a46b0  bsscript/bsscriptarraywrapper.h:67
void BSScript_Variable_Assign(void* a, void* b);

struct Entry
{
    uint64_t VarType;
    uint64_t uiValue;
};

Entry* BSScript_ArrayWrapper_Actor_QVariable(void* self, Entry* entry)
{
    entry->VarType = 0;
    *(uint32_t*)&entry->VarType = 0;
    entry->uiValue = 0;
    BSScript_Variable_Assign(entry, self);
    return entry;
}

// @f4 0x1413a4700  bsscript/bsscripttypetraitsobject.inl:467
namespace ns_BSScript_TypeTraits_SpellItem_TypeMatches_BGSActorBindings {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct IObjectHandlePolicy {
    virtual void v0();
    virtual bool HandleIsType(uint32_t id, void* val);
};

extern "C" IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot(void* akVar) {
    bool bisObj = (BSScript_TypeInfo_GetRawType(akVar) == BSScript::TypeInfo_RawType::OBJECT);
    const bool& cond = bisObj;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(akVar);
        if (sub && BSScript_Object_pHandlePolicy->HandleIsType(0x19, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_SpellItem_TypeMatches_BGSActorBindings

// @f4 0x1413a4760  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_Actor_TypeMatches {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct IObjectHandlePolicy {
    virtual void v0();
    virtual bool HandleIsType(uint32_t id, void* val);
};

extern "C" IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot(void* akVar) {
    bool bisObj = (BSScript_TypeInfo_GetRawType(akVar) == BSScript::TypeInfo_RawType::OBJECT);
    const bool& cond = bisObj;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(akVar);
        if (sub && BSScript_Object_pHandlePolicy->HandleIsType(0x41, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_Actor_TypeMatches

// @f4 0x1413a47c0  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_BGSAction_TypeMatches {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct IObjectHandlePolicy {
    virtual void v0();
    virtual bool HandleIsType(uint32_t id, void* val);
};

extern "C" IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot(void* akVar) {
    bool bisObj = (BSScript_TypeInfo_GetRawType(akVar) == BSScript::TypeInfo_RawType::OBJECT);
    const bool& cond = bisObj;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(akVar);
        if (sub && BSScript_Object_pHandlePolicy->HandleIsType(0x6, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_BGSAction_TypeMatches

// @f4 0x1413a4820  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_BGSAssociationType_TypeMatches {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct IObjectHandlePolicy {
    virtual void v0();
    virtual bool HandleIsType(uint32_t id, void* val);
};

extern "C" IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot(void* akVar) {
    bool bisObj = (BSScript_TypeInfo_GetRawType(akVar) == BSScript::TypeInfo_RawType::OBJECT);
    const bool& cond = bisObj;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(akVar);
        if (sub && BSScript_Object_pHandlePolicy->HandleIsType(0x7f, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_BGSAssociationType_TypeMatches

// @f4 0x1413a4880  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_BGSHeadPart_TypeMatches {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct IObjectHandlePolicy {
    virtual void v0();
    virtual bool HandleIsType(uint32_t id, void* val);
};

extern "C" IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot(void* akVar) {
    bool bisObj = (BSScript_TypeInfo_GetRawType(akVar) == BSScript::TypeInfo_RawType::OBJECT);
    const bool& cond = bisObj;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(akVar);
        if (sub && BSScript_Object_pHandlePolicy->HandleIsType(0xf, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_BGSHeadPart_TypeMatches

// @f4 0x1413a48e0  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_BGSKeyword_TypeMatches_BGSActorBindings {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct IObjectHandlePolicy {
    virtual void v0();
    virtual bool HandleIsType(uint32_t id, void* val);
};

extern "C" IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot(void* akVar) {
    bool bisObj = (BSScript_TypeInfo_GetRawType(akVar) == BSScript::TypeInfo_RawType::OBJECT);
    const bool& cond = bisObj;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(akVar);
        if (sub && BSScript_Object_pHandlePolicy->HandleIsType(0x4, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_BGSKeyword_TypeMatches_BGSActorBindings

// @f4 0x1413a4940  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_BGSOutfit_TypeMatches {
struct Self;

int BSScript_TypeInfo_GetRawType(Self* self);
void** BSScript_Variable_AsObjectReference(Self* self);
void* BSScript_Object_GetHandle(void* object);

class IObjectHandlePolicy
{
public:
    virtual void v0();
    virtual bool HandleIsType(uint32_t flags, void* arg);
};

extern IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

bool BSScript_TypeTraits_BGSOutfit_TypeMatches(Self* akVar, BSScript::IVirtualMachine&)
{
    bool bisObj = BSScript_TypeInfo_GetRawType(akVar) == BSScript::TypeInfo_RawType::OBJECT;
    if (bisObj) {
        void* object = *BSScript_Variable_AsObjectReference(akVar);
        bisObj = object && BSScript_Object_pHandlePolicy->HandleIsType(0x80, BSScript_Object_GetHandle(object));
    }
    if (bisObj)
        return true;
    return false;
}
}   // namespace ns_BSScript_TypeTraits_BGSOutfit_TypeMatches

// @f4 0x1413a49a0  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_BGSPerk_TypeMatches {
struct Requester;
struct BSTSmartPointer_BSScript_Object;
struct Item;
struct Handler;

extern "C" {
int BSScript_TypeInfo_GetRawType(Requester* requester);
BSTSmartPointer_BSScript_Object* BSScript_Variable_AsObjectReference(Requester* requester);
Item* BSScript_Object_GetHandle(Item* item);
extern Handler* BSScript_Object_pHandlePolicy;
}

struct BSTSmartPointer_BSScript_Object {
    Item* pPtr;
};

typedef bool (*HandlerFn)(Handler* handler, int index, Item* item);

struct HandlerVtable {
    HandlerFn reserved;
    HandlerFn handle;
};

struct Handler {
    HandlerVtable* vtable;
};

// BSScript_TypeTraits_BGSPerk_TypeMatches: checks whether the requester may dispatch an item to the handler.
bool BSScript_TypeTraits_BGSPerk_TypeMatches(Requester* akVar, BSScript::IVirtualMachine&) {
    bool permitted = BSScript_TypeInfo_GetRawType(akVar) == BSScript::TypeInfo_RawType::OBJECT;
    const bool* flag = &permitted;
    if (*flag) {
        BSTSmartPointer_BSScript_Object* pobj = BSScript_Variable_AsObjectReference(akVar);
        Item* item = pobj->pPtr;
        if (item != nullptr) {
            HandlerVtable* vtable = BSScript_Object_pHandlePolicy->vtable;
            Item* found = BSScript_Object_GetHandle(item);
            if (vtable->handle(BSScript_Object_pHandlePolicy, 0x5f, found)) {
                return true;
            }
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_BGSPerk_TypeMatches

// @f4 0x1413a4a00  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_BGSTextureSet_TypeMatches {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct IObjectHandlePolicy {
    virtual void v0();
    virtual bool HandleIsType(uint32_t id, void* val);
};

extern "C" IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot(void* akVar) {
    bool bisObj = (BSScript_TypeInfo_GetRawType(akVar) == BSScript::TypeInfo_RawType::OBJECT);
    const bool& cond = bisObj;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(akVar);
        if (sub && BSScript_Object_pHandlePolicy->HandleIsType(0x9, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_BGSTextureSet_TypeMatches

// @f4 0x1413a4a60  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_BGSVoiceType_TypeMatches {
struct ScriptValue;
struct BSScript_Object;
struct ScriptObjectType;
struct ScriptRegistry;

struct ScriptRegistryDispatch
{
    void (*destroy)(ScriptRegistry*);
    bool (*hasType)(ScriptRegistry*, uint32_t type, ScriptObjectType* objectType);
};

struct ScriptRegistry
{
    const ScriptRegistryDispatch* dispatch;
};

extern ScriptRegistry* BSScript_Object_pHandlePolicy;
uint32_t BSScript_TypeInfo_GetRawType(const ScriptValue* value);
BSScript_Object* const* BSScript_Variable_AsObjectReference(const ScriptValue* value);
ScriptObjectType* BSScript_Object_GetHandle(BSScript_Object* object);

inline bool IsObject(const ScriptValue* value)
{
    return BSScript_TypeInfo_GetRawType(value) == BSScript::TypeInfo_RawType::OBJECT ? true : false;
}

bool BSScript_TypeTraits_BGSVoiceType_TypeMatches(const ScriptValue* akVar, BSScript::IVirtualMachine&)
{
    const bool bisObj = IsObject(akVar);
    if (!bisObj)
        return bisObj;

    BSScript_Object* object = *BSScript_Variable_AsObjectReference(akVar);
    if (object)
    {
        const ScriptRegistryDispatch* dispatch = BSScript_Object_pHandlePolicy->dispatch;
        ScriptObjectType* type = BSScript_Object_GetHandle(object);
        if (dispatch->hasType(BSScript_Object_pHandlePolicy, 0x65, type))
            return true;
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_BGSVoiceType_TypeMatches

// @f4 0x1413a4ac0  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_EffectSetting_TypeMatches {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct IObjectHandlePolicy {
    virtual void v0();
    virtual bool HandleIsType(uint32_t id, void* val);
};

extern "C" IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot(void* akVar) {
    bool bisObj = (BSScript_TypeInfo_GetRawType(akVar) == BSScript::TypeInfo_RawType::OBJECT);
    const bool& cond = bisObj;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(akVar);
        if (sub && BSScript_Object_pHandlePolicy->HandleIsType(0x15, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_EffectSetting_TypeMatches

// @f4 0x1413a4b20  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_SpellItem_TypeMatches_BGSActorBindings_2 {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct IObjectHandlePolicy {
    virtual void v0();
    virtual bool HandleIsType(uint32_t id, void* val);
};

extern "C" IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot(void* akVar) {
    bool bisObj = (BSScript_TypeInfo_GetRawType(akVar) == BSScript::TypeInfo_RawType::OBJECT);
    const bool& cond = bisObj;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(akVar);
        if (sub && BSScript_Object_pHandlePolicy->HandleIsType(0x19, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_SpellItem_TypeMatches_BGSActorBindings_2

// @f4 0x1413a4b80  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_TESCombatStyle_TypeMatches {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct IObjectHandlePolicy {
    virtual void v0();
    virtual bool HandleIsType(uint32_t id, void* val);
};

extern "C" IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot(void* akVar) {
    bool bisObj = (BSScript_TypeInfo_GetRawType(akVar) == BSScript::TypeInfo_RawType::OBJECT);
    const bool& cond = bisObj;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(akVar);
        if (sub && BSScript_Object_pHandlePolicy->HandleIsType(0x53, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_TESCombatStyle_TypeMatches

// @f4 0x1413a4be0  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_TESFaction_TypeMatches {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct IObjectHandlePolicy {
    virtual void v0();
    virtual bool HandleIsType(uint32_t id, void* val);
};

extern "C" IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot(void* akVar) {
    bool bisObj = (BSScript_TypeInfo_GetRawType(akVar) == BSScript::TypeInfo_RawType::OBJECT);
    const bool& cond = bisObj;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(akVar);
        if (sub && BSScript_Object_pHandlePolicy->HandleIsType(0xe, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_TESFaction_TypeMatches

// @f4 0x1413a4c40  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_TESForm_TypeMatches_BGSActorBindings {
struct BSScript_Object;

struct IObjectHandlePolicy
{
    virtual void Unk00();
    virtual bool HandleIsType(int unk, uint64_t handle);
};

extern IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

int BSScript_TypeInfo_GetRawType();
BSScript_Object** BSScript_Variable_AsObjectReference(void* a1);
uint64_t BSScript_Object_GetHandle(BSScript_Object* object);

// Checks a VM flag, then asks the VM to validate the handle of the script object.
bool BSScript_TypeTraits_TESForm_TypeMatches_BGSActorBindings(void* akVar, BSScript::IVirtualMachine&)
{
    bool bisObj = (BSScript_TypeInfo_GetRawType() == BSScript::TypeInfo_RawType::OBJECT);
    if (bisObj)
    {
        BSScript_Object* object = *BSScript_Variable_AsObjectReference(akVar);
        bisObj = object && BSScript_Object_pHandlePolicy->HandleIsType(0, BSScript_Object_GetHandle(object));
    }
    if (!bisObj)
        return false;
    return true;
}
}   // namespace ns_BSScript_TypeTraits_TESForm_TypeMatches_BGSActorBindings

// @f4 0x1413a4ca0  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_TESIdleForm_TypeMatches {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct IObjectHandlePolicy {
    virtual void v0();
    virtual bool HandleIsType(uint32_t id, void* val);
};

extern "C" IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot(void* akVar) {
    bool bisObj = (BSScript_TypeInfo_GetRawType(akVar) == BSScript::TypeInfo_RawType::OBJECT);
    const bool& cond = bisObj;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(akVar);
        if (sub && BSScript_Object_pHandlePolicy->HandleIsType(0x51, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_TESIdleForm_TypeMatches

// @f4 0x1413a4d00  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_TESObjectREFR_TypeMatches {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct IObjectHandlePolicy {
    virtual void v0();
    virtual bool HandleIsType(uint32_t id, void* val);
};

extern "C" IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot(void* akVar) {
    bool bisObj = (BSScript_TypeInfo_GetRawType(akVar) == BSScript::TypeInfo_RawType::OBJECT);
    const bool& cond = bisObj;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(akVar);
        if (sub && BSScript_Object_pHandlePolicy->HandleIsType(0x40, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_TESObjectREFR_TypeMatches

// @f4 0x1413a4d60  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_TESRace_TypeMatches {
class IObjectHandlePolicy
{
public:
    virtual void Unknown00();
    virtual bool HandleIsType(uint32_t id, void* arg);    // slot 1
};

extern IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

struct Item;

struct Variable
{
    bool BSScript_TypeTraits_TESRace_TypeMatches(BSScript::IVirtualMachine&);
    bool IsReady();
};

int BSScript_TypeInfo_GetRawType(Variable* self);
Item** BSScript_Variable_AsObjectReference(Variable* self);
void* BSScript_Object_GetHandle(Item* item);

bool Variable::IsReady() { return BSScript_TypeInfo_GetRawType(this) == BSScript::TypeInfo_RawType::OBJECT; }
bool Variable::BSScript_TypeTraits_TESRace_TypeMatches(BSScript::IVirtualMachine&)
{
    bool bisObj = BSScript_TypeInfo_GetRawType(this) == BSScript::TypeInfo_RawType::OBJECT;
    Item** pobj = bisObj ? BSScript_Variable_AsObjectReference(this) : 0;
    if (bisObj && *pobj && BSScript_Object_pHandlePolicy->HandleIsType(0x11, BSScript_Object_GetHandle(*pobj)))
        return true;
    return false;
}
}   // namespace ns_BSScript_TypeTraits_TESRace_TypeMatches

// @f4 0x142ad5da0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSActorBindings {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSActorBindings();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSActorBindings() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSActorBindings);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSActorBindings

// @f4 0x142ad5dd0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSActorBindings()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142ad5de0  bscore/bstsingleton.h:138
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// Original: dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity'. src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}

// @f4 0x142ad5e30  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSActorBindings {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSActorBindings();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSActorBindings()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSActorBindings);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSActorBindings

// @f4 0x142ad5e40  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSActorBindings {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSActorBindings();

void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSActorBindings()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSActorBindings);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSActorBindings

// @f4 0x142ad5e50  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSActorBindings {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSActorBindings();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSActorBindings()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSActorBindings);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSActorBindings

// @f4 0x142ad5e60  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BGSActorBindings {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BGSActorBindings();

void init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BGSActorBindings()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BGSActorBindings);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BGSActorBindings

// @f4 0x142ad5e70  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSActorBindings {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSActorBindings();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSActorBindings()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSActorBindings);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSActorBindings

// @f4 0x142ad5e80  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSActorBindings {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSActorBindings();

void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSActorBindings()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSActorBindings);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSActorBindings

// @f4 0x142ad5e90  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_BGSActorBindings {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_BGSActorBindings();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_BGSActorBindings()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_BGSActorBindings);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_BGSActorBindings

// @f4 0x142ad5ea0  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_BGSActorBindings();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_BGSActorBindings()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_BGSActorBindings);
}

// @f4 0x142ad5eb0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSActorBindings {
extern float DEG_1_BGSActorBindings;
extern float DEG_15_BGSActorBindings;

// Derives one global setting from another at startup.
void init_DEG_15_BGSActorBindings()
{
    DEG_15_BGSActorBindings = DEG_1_BGSActorBindings * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSActorBindings

// @f4 0x142ad5ed0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSActorBindings {
extern float DEG_TO_RAD_BGSActorBindings;
extern float DEG_1_BGSActorBindings;

void init_DEG_1_BGSActorBindings()
{
    DEG_1_BGSActorBindings = DEG_TO_RAD_BGSActorBindings;
}
}   // namespace ns_init_DEG_1_BGSActorBindings

// @f4 0x142ad5ef0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSActorBindings[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSActorBindings()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSActorBindings, 0);
}

// @f4 0x142ad5f00  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSActorBindings {
extern float fHk2BSScaleSC_BGSActorBindings;
extern float fBS2HkScaleSC_BGSActorBindings;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSActorBindings()
{
    fBS2HkScaleSC_BGSActorBindings = 1.0f / fHk2BSScaleSC_BGSActorBindings;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSActorBindings

// @f4 0x142ad5f20  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSActorBindings {
extern float DEG_15_BGSActorBindings;
extern float fMaxAngleToConsiderForwardC_BGSActorBindings;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSActorBindings()
{
    fMaxAngleToConsiderForwardC_BGSActorBindings = DEG_15_BGSActorBindings;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSActorBindings

// @f4 0x142ad5f40  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSActorBindings {
extern float DEG_15_BGSActorBindings;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSActorBindings;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSActorBindings()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSActorBindings = DEG_15_BGSActorBindings;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSActorBindings

// @f4 0x142ad5f60  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSActorBindings {
extern float DEG_1_BGSActorBindings;
extern float fSmallAngleS_BGSActorBindings;

void init_Movement_Constants_fSmallAngleS_BGSActorBindings()
{
    fSmallAngleS_BGSActorBindings = DEG_1_BGSActorBindings;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSActorBindings

// @f4 0x142ad5f80  bspathfinding/MovementDefines.h:208
extern float DEG_1_BGSActorBindings;
extern float fSmallAngleSpeedS_BGSActorBindings;

void init_Movement_Constants_fSmallAngleSpeedS_BGSActorBindings()
{
    fSmallAngleSpeedS_BGSActorBindings = DEG_1_BGSActorBindings;
}

// @f4 0x142ad5fa0  game/script/bindings/BGSActorBindings.cpp:206
namespace ns_init_GameScript_sAttachAshPileFunctorFactory {
extern unsigned char sAttachAshPileFunctorFactory[];
void GameScript_DelayFunctorFactory_RegisterFactory(int, void*);
void atexit_atonexit(void (*)());
void atexit_GameScript_sAttachAshPileFunctorFactory();

void init_GameScript_sAttachAshPileFunctorFactory()
{
    GameScript_DelayFunctorFactory_RegisterFactory(GameScript::DelayFunctor::FUNCTOR_ATTACH_ASH_PILE, sAttachAshPileFunctorFactory);
    atexit_atonexit(atexit_GameScript_sAttachAshPileFunctorFactory);
}
}   // namespace ns_init_GameScript_sAttachAshPileFunctorFactory

// @f4 0x142ad5fd0  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSActorBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSActorBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSActorBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSActorBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSActorBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSActorBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSActorBindings

// @f4 0x142ad6000  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSActorBindings {
extern unsigned char sEmptyStateNameC_BGSActorBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSActorBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSActorBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSActorBindings, "");
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSActorBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSActorBindings

// @f4 0x142ad6030  game/script/bindings/BGSActorBindings.cpp:1775
namespace ns_init_GameScript_sMoveToPackLocFunctorFactory {
extern unsigned char sMoveToPackLocFunctorFactory[];
void GameScript_DelayFunctorFactory_RegisterFactory(int, void*);
void atexit_atonexit(void (*)());
void atexit_GameScript_sMoveToPackLocFunctorFactory();

void init_GameScript_sMoveToPackLocFunctorFactory()
{
    GameScript_DelayFunctorFactory_RegisterFactory(GameScript::DelayFunctor::FUNCTOR_MOVE_TO_PACK_LOC, sMoveToPackLocFunctorFactory);
    atexit_atonexit(atexit_GameScript_sMoveToPackLocFunctorFactory);
}
}   // namespace ns_init_GameScript_sMoveToPackLocFunctorFactory

// @f4 0x142ad6060  game/script/bindings/BGSActorBindings.cpp:401
namespace ns_init_GameScript_sResurrectFunctorFactory {
extern unsigned char sResurrectFunctorFactory[];
void GameScript_DelayFunctorFactory_RegisterFactory(int, void*);
void atexit_atonexit(void (*)());
void atexit_GameScript_sResurrectFunctorFactory();

void init_GameScript_sResurrectFunctorFactory()
{
    GameScript_DelayFunctorFactory_RegisterFactory(GameScript::DelayFunctor::FUNCTOR_RESURRECT, sResurrectFunctorFactory);
    atexit_atonexit(atexit_GameScript_sResurrectFunctorFactory);
}
}   // namespace ns_init_GameScript_sResurrectFunctorFactory

// @f4 0x142ad6090  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSActorBindings {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSActorBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSActorBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSActorBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSActorBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSActorBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSActorBindings

// @f4 0x142ad60c0  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSActorBindings {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSActorBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSActorBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSActorBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSActorBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSActorBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSActorBindings

// @f4 0x142ad60f0  bsscript/bsscriptconstants.h:43
extern unsigned char sUngroupedPropertyGroupNameC_BGSActorBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSActorBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSActorBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSActorBindings, "");
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSActorBindings);
}

// @f4 0x142ad6120  game/script/BGSGameScriptUtils.h:49
namespace ns_init_ScriptShared_sUserFlagConditional_BGSActorBindings {
class BSFixedString;
extern BSFixedString sUserFlagConditional_BGSActorBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_ScriptShared_sUserFlagConditional_BGSActorBindings();
int atexit_atonexit(void (*cleanup)());

void init_ScriptShared_sUserFlagConditional_BGSActorBindings()
{
    BSFixedString_ctor_char(&sUserFlagConditional_BGSActorBindings, "conditional");
    atexit_atonexit(atexit_ScriptShared_sUserFlagConditional_BGSActorBindings);
}
}   // namespace ns_init_ScriptShared_sUserFlagConditional_BGSActorBindings

// @f4 0x142ad6150  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSActorBindings {
extern float fBS2HkScaleSC_BGSActorBindings;
extern float vBS2HkScaleSC_BGSActorBindings;
extern float vBS2HkScaleSC_m128_f32_1_BGSActorBindings;
extern float vBS2HkScaleSC_m128_f32_2_BGSActorBindings;

void init_bhkConvert_vBS2HkScaleSC_BGSActorBindings()
{
	vBS2HkScaleSC_BGSActorBindings = fBS2HkScaleSC_BGSActorBindings;
	vBS2HkScaleSC_m128_f32_1_BGSActorBindings = fBS2HkScaleSC_BGSActorBindings;
	vBS2HkScaleSC_m128_f32_2_BGSActorBindings = fBS2HkScaleSC_BGSActorBindings;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSActorBindings

// @f4 0x142ad6180  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSActorBindings {
extern float fHk2BSScaleSC_BGSActorBindings;
extern float vHk2BSScaleSC_BGSActorBindings;
extern float vHk2BSScaleSC_m128_f32_1_BGSActorBindings;
extern float vHk2BSScaleSC_m128_f32_2_BGSActorBindings;

void init_bhkConvert_vHk2BSScaleSC_BGSActorBindings()
{
	vHk2BSScaleSC_BGSActorBindings = fHk2BSScaleSC_BGSActorBindings;
	vHk2BSScaleSC_m128_f32_1_BGSActorBindings = fHk2BSScaleSC_BGSActorBindings;
	vHk2BSScaleSC_m128_f32_2_BGSActorBindings = fHk2BSScaleSC_BGSActorBindings;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSActorBindings

// @f4 0x142bf83a0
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

// @f4 0x142bf8400
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSActorBindings {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::Entr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSActorBindings()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSActorBindings

// @f4 0x142bf8410
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSActorBindings {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSActorBindings()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSActorBindings

// @f4 0x142bf8420
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSActorBindings {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BS...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSActorBindings()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSActorBindings

// @f4 0x142bf8430
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMater...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BGSActorBindings()
{
}

// @f4 0x142bf8440
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSActorBindings {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSync...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSActorBindings()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSActorBindings

// @f4 0x142bf8450
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSActorBindings {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVis...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSActorBindings()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSActorBindings

// @f4 0x142bf8460
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_BGSActorBindings {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSMo...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_BGSActorBindings()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_BGSActorBindings

// @f4 0x142bf8470
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_BGSActorBindings {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<B...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_BGSActorBindings()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_BGSActorBindings

// @f4 0x142bf8480
namespace ns_atexit_BSScript_TypeTraits_kinvalidValue_BGSActorBindings {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::TypeTraits<SpellItem &>::ExtractFromVariable::kinvalidValue'

extern char BSScript_TypeTraits_SpellItem_ExtractFromVariable_kinvalidValue;
void SpellItem_dtor(void *object);

void atexit_BSScript_TypeTraits_kinvalidValue_BGSActorBindings() { SpellItem_dtor(&BSScript_TypeTraits_SpellItem_ExtractFromVariable_kinvalidValue); }
}   // namespace ns_atexit_BSScript_TypeTraits_kinvalidValue_BGSActorBindings

// @f4 0x142bf8490
namespace ns_atexit_BSScript_TypeTraits_kinvalidValue_BGSActorBindings_2 {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::TypeTraits<SpellItem &>::GetFromStackFrame::kinvalidValue'

extern char BSScript_TypeTraits_SpellItem_GetFromStackFrame_kinvalidValue;
void SpellItem_dtor(void *object);

void atexit_BSScript_TypeTraits_kinvalidValue_BGSActorBindings_2() { SpellItem_dtor(&BSScript_TypeTraits_SpellItem_GetFromStackFrame_kinvalidValue); }
}   // namespace ns_atexit_BSScript_TypeTraits_kinvalidValue_BGSActorBindings_2

// @f4 0x142bf84a0
namespace ns_atexit_GameScript_sAttachAshPileFunctorFactory {
// Dynamic atexit destructor for sAttachAshPileFunctorFactory // src: PDB 1.10.155
void atexit_GameScript_sAttachAshPileFunctorFactory();

extern const unsigned char GameScript_ConcreteDelayFunctorFactory_vftable_AttachAshPileFunctor[];
extern unsigned __int64 sAttachAshPileFunctorFactory;

extern void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorID);
extern void GameScript_DelayFunctorFactory_dtor(void* thisPtr);

void atexit_GameScript_sAttachAshPileFunctorFactory()
{
    sAttachAshPileFunctorFactory = (unsigned __int64)&GameScript_ConcreteDelayFunctorFactory_vftable_AttachAshPileFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(GameScript::DelayFunctor::FUNCTOR_ATTACH_ASH_PILE);
    GameScript_DelayFunctorFactory_dtor(&sAttachAshPileFunctorFactory);
}
}   // namespace ns_atexit_GameScript_sAttachAshPileFunctorFactory

// @f4 0x142bf84d0
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sBaseObjectNameC'

extern char sBaseObjectNameC_BGSActorBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSActorBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSActorBindings); }

// @f4 0x142bf84e0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSActorBindings {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sEmptyStateNameC'

extern char sEmptyStateNameC_BGSActorBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSActorBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSActorBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSActorBindings

// @f4 0x142bf84f0
namespace ns_atexit_GameScript_sMoveToPackLocFunctorFactory {
// GameScript::ConcreteDelayFunctorFactory<MoveToPackLocFunctor, 10>
struct MoveToPackLocFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_MoveToPackLocFunctor[];  // ConcreteDelayFunctorFactory<MoveToPackLocFunctor, 10> vftable
extern MoveToPackLocFunctorFactory sMoveToPackLocFunctorFactory;

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(MoveToPackLocFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<MoveToPackLocFunctor,10> (exit-time destructor of the global factory instance)
void MoveToPackLocFunctorFactory_DestroyGlobal()
{
    sMoveToPackLocFunctorFactory.vtable = GameScript_ConcreteDelayFunctorFactory_vftable_MoveToPackLocFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(GameScript::DelayFunctor::FUNCTOR_MOVE_TO_PACK_LOC);
    GameScript_DelayFunctorFactory_dtor(&sMoveToPackLocFunctorFactory);
}
}   // namespace ns_atexit_GameScript_sMoveToPackLocFunctorFactory

// @f4 0x142bf8520
namespace ns_atexit_GameScript_sResurrectFunctorFactory {
// GameScript::ConcreteDelayFunctorFactory<ResurrectFunctor, 20>
struct ResurrectFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_ResurrectFunctor[];  // ConcreteDelayFunctorFactory<ResurrectFunctor, 20> vftable
extern ResurrectFunctorFactory sResurrectFunctorFactory;

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(ResurrectFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<ResurrectFunctor,20> (exit-time destructor of the global factory instance)
void ResurrectFunctorFactory_DestroyGlobal()
{
    sResurrectFunctorFactory.vtable = GameScript_ConcreteDelayFunctorFactory_vftable_ResurrectFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(GameScript::DelayFunctor::FUNCTOR_RESURRECT);
    GameScript_DelayFunctorFactory_dtor(&sResurrectFunctorFactory);
}
}   // namespace ns_atexit_GameScript_sResurrectFunctorFactory

// @f4 0x142bf8550
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSActorBindings {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sSelfVarNameC'

extern char sSelfVarNameC_BGSActorBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSActorBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSActorBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSActorBindings

// @f4 0x142bf8560
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSActorBindings {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sStateVarNameC'

extern char sStateVarNameC_BGSActorBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSActorBindings() { BSFixedString_dtor(&sStateVarNameC_BGSActorBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSActorBindings

// @f4 0x142bf8570
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSActorBindings {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sUngroupedPropertyGroupNameC'

extern char sUngroupedPropertyGroupNameC_BGSActorBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSActorBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSActorBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSActorBindings

// @f4 0x142bf8580
namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSActorBindings {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'ScriptShared::sUserFlagConditional'

extern char sUserFlagConditional_BGSActorBindings;
void BSFixedString_dtor(void *object);

void atexit_ScriptShared_sUserFlagConditional_BGSActorBindings() { BSFixedString_dtor(&sUserFlagConditional_BGSActorBindings); }
}   // namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSActorBindings
