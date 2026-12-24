// Functions of shared/tesforms/gameplay/TESScriptFunctions in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <stdint.h>
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <string.h>
#include "BaseFormComponent.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdlib.h>
#include "Actor.h"
#include "SCRIPT_PARAMETER.h"
#include "ScriptLocals.h"
#include <type_traits>
#include <new>
#include "BSTArray_inst.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "NiPoint4.h"

// @f4 0x140502f30
namespace ns_Script_IsActorsAIOff {
extern char Actor_RTTI_Type_Descriptor,TESObjectREFR_RTTI_Type_Descriptor;extern const char str_On[],str_Off[],str_s_processing_is_s[];extern __declspec(thread) bool Script_m_bSystemOutput;
void* RTDynamicCast(void*,int,const void*,const void*,int);
struct Actor{unsigned long long unk000; unsigned long long unk008; unsigned long long unk010; unsigned long long unk018; unsigned long long unk020; unsigned long long unk028; unsigned long long unk030; unsigned long long unk038; unsigned long long unk040; unsigned long long unk048; unsigned long long unk050; unsigned long long unk058; unsigned long long unk060; unsigned long long unk068; unsigned long long unk070; unsigned long long unk078; unsigned long long unk080; unsigned long long unk088; unsigned long long unk090; unsigned long long unk098; unsigned long long unk0a0; unsigned long long unk0a8; unsigned long long unk0b0; unsigned long long unk0b8; unsigned long long unk0c0; unsigned long long unk0c8; unsigned long long unk0d0; unsigned long long unk0d8; unsigned long long unk0e0; unsigned long long unk0e8; unsigned long long unk0f0; unsigned long long unk0f8; unsigned long long unk100; unsigned long long unk108; unsigned long long unk110; unsigned long long unk118; unsigned long long unk120; unsigned long long unk128; unsigned long long unk130; unsigned long long unk138; unsigned long long unk140; unsigned long long unk148; unsigned long long unk150; unsigned long long unk158; unsigned long long unk160; unsigned long long unk168; unsigned long long unk170; unsigned long long unk178; unsigned long long unk180; unsigned long long unk188; unsigned long long unk190; unsigned long long unk198; unsigned long long unk1a0; unsigned long long unk1a8; unsigned long long unk1b0; unsigned long long unk1b8; unsigned long long unk1c0; unsigned long long unk1c8; unsigned long long unk1d0; unsigned long long unk1d8; unsigned long long unk1e0; unsigned long long unk1e8; unsigned long long unk1f0; unsigned long long unk1f8; unsigned long long unk200; unsigned long long unk208; unsigned long long unk210; unsigned long long unk218; unsigned long long unk220; unsigned long long unk228; unsigned long long unk230; unsigned long long unk238; unsigned long long unk240; unsigned long long unk248; unsigned long long unk250; unsigned long long unk258; unsigned long long unk260; unsigned long long unk268; unsigned long long unk270; unsigned long long unk278; unsigned long long unk280; unsigned long long unk288; unsigned long long unk290; unsigned long long unk298; unsigned long long unk2a0; unsigned long long unk2a8; unsigned long long unk2b0; unsigned long long unk2b8; unsigned long long unk2c0; unsigned long long unk2c8;unsigned flags;bool Disabled()const{return (flags>>1)&1;}const char* TESObjectREFR_GetBaseFullName();};
struct Console{void ConsoleLog_PrintLine(const char*,...);};extern Console* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
bool Script_IsActorsAIOff(void*,const char*,void* target,void*,void*,void*,float& result,unsigned&){
 Actor* actor=(Actor*)RTDynamicCast(target,0,&TESObjectREFR_RTTI_Type_Descriptor,&Actor_RTTI_Type_Descriptor,0);
 if(actor){if(!actor->Disabled())result=1.0f;else result=0.0f;
 if(Script_m_bSystemOutput){Console* console=BSTSingletonSDMBase_pinstanceS_ConsoleLog;console->ConsoleLog_PrintLine(str_s_processing_is_s,actor->TESObjectREFR_GetBaseFullName(),actor->Disabled()?str_On:str_Off);}}
 return true;
}
}   // namespace ns_Script_IsActorsAIOff

// @f4 0x140503000
namespace ns_Script_SetAllReachable {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetAllReachable", opcode 0x1159; this is the command's execute function, named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Reads its Integer argument; this build does nothing further with it.
bool Cmd_SetAllReachable_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                 TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                 ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t allReachable = 0;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &allReachable)) {
        return false;
    }
    return true;
}
}   // namespace ns_Script_SetAllReachable

// @f4 0x140503060
namespace ns_Script_SetAllVisible {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

extern bool Actor_bAllPointsVisible;  // whether every location counts as visible on the map

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetAllVisible", opcode 0x115a; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Marks every location visible (nonzero) or not (zero).
bool Cmd_SetAllVisible_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                               TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                               ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t visible = 0;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &visible)) {
        return false;
    }
    Actor_bAllPointsVisible = visible != 0;
    return true;
}
}   // namespace ns_Script_SetAllVisible

// @f4 0x1405030d0
namespace ns_Script_SetNoAvoidance {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetNoAvoidance", opcode 0x115b; this is the command's execute function, named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Reads its Integer argument; this build does nothing further with it.
bool Cmd_SetNoAvoidance_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t noAvoidance = 0;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &noAvoidance)) {
        return false;
    }
    return true;
}
}   // namespace ns_Script_SetNoAvoidance

// @f4 0x140503130
namespace ns_Script_IsActorUsingATorchFunction {
struct CallFrame { uintptr_t storage[14]; };
void ConditionCheckParams_ctor_TESObjectREFR(CallFrame* control, const void* input);
uintptr_t Script_IsActorUsingATorchConditionFunction(CallFrame* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t Script_IsActorUsingATorchFunction(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame control;
    ConditionCheckParams_ctor_TESObjectREFR(&control, input);
    return Script_IsActorUsingATorchConditionFunction(&control, 0, 0, extra);
}
}   // namespace ns_Script_IsActorUsingATorchFunction

// @f4 0x140503170
namespace ns_Script_SetLevelFunction {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: TESActorBaseData (only the level fields are used here)
class TESActorBaseData {
public:
    void TESActorBaseData_SetLevel(uint16_t level);         // sets the level (or the level multiplier)
    void SetCalcLevelMin(uint16_t level);         // sets the minimum level
    void SetCalcLevelMax(uint16_t level);         // sets the maximum level
    void SetFlagBit(uint32_t flag, bool set, bool a3);  // sets or clears an actor base flag
};

// stand-in: TESNPC (only the actor base data is used here)
class TESNPC {
public:
    uint8_t pad00[0x68];
    TESActorBaseData m_actorData;       // 68
};

// stand-in: what the actor keeps at +0xf8 (refreshed after a level change)
class ActorLevelCache {
public:
    void BGSInventoryList_RemoveDefaultLeveledItems();               // recomputes it
};

// stand-in: TESObjectREFR (polymorphic, RTTI name used by dynamic_cast)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void vf008(); virtual void vf010(); virtual void vf018(); virtual void vf020();
    virtual void vf028(); virtual void vf030(); virtual void vf038(); virtual void vf040();
    virtual void vf048(); virtual void vf050(); virtual void vf058(); virtual void vf060();
    virtual void vf068(); virtual void vf070(); virtual void vf078(); virtual void vf080();
    virtual void vf088(); virtual void vf090(); virtual void vf098(); virtual void vf0A0();
    virtual void vf0A8(); virtual void vf0B0(); virtual void vf0B8(); virtual void vf0C0();
    virtual void vf0C8(); virtual void vf0D0(); virtual void vf0D8(); virtual void vf0E0();
    virtual void vf0E8(); virtual void vf0F0(); virtual void vf0F8(); virtual void vf100();
    virtual void vf108(); virtual void vf110(); virtual void vf118(); virtual void vf120();
    virtual void vf128(); virtual void vf130(); virtual void vf138(); virtual void vf140();
    virtual void vf148(); virtual void vf150(); virtual void vf158(); virtual void vf160();
    virtual void vf168(); virtual void vf170(); virtual void vf178(); virtual void vf180();
    virtual void vf188(); virtual void vf190(); virtual void vf198(); virtual void vf1A0();
    virtual void vf1A8(); virtual void vf1B0(); virtual void vf1B8(); virtual void vf1C0();
    virtual void vf1C8(); virtual void vf1D0(); virtual void vf1D8(); virtual void vf1E0();
    virtual void vf1E8(); virtual void vf1F0(); virtual void vf1F8(); virtual void vf200();
    virtual void vf208(); virtual void vf210(); virtual void vf218(); virtual void vf220();
    virtual void vf228(); virtual void vf230(); virtual void vf238(); virtual void vf240();
    virtual void vf248(); virtual void vf250(); virtual void vf258(); virtual void vf260();
    virtual void vf268(); virtual void vf270(); virtual void vf278(); virtual void vf280();
    virtual void vf288(); virtual void vf290(); virtual void vf298(); virtual void vf2A0();
    virtual void vf2A8(); virtual void vf2B0(); virtual void vf2B8(); virtual void vf2C0();
    virtual void vf2C8(); virtual void vf2D0(); virtual void vf2D8(); virtual void vf2E0();
    virtual void vf2E8(); virtual void vf2F0(); virtual void vf2F8(); virtual void vf300();
    virtual void vf308(); virtual void vf310(); virtual void vf318(); virtual void vf320();
    virtual void vf328(); virtual void vf330(); virtual void vf338(); virtual void vf340();
    virtual void vf348(); virtual void vf350(); virtual void vf358(); virtual void vf360();
    virtual void vf368(); virtual void vf370(); virtual void vf378(); virtual void vf380();
    virtual void vf388(); virtual void vf390(); virtual void vf398(); virtual void vf3A0();
    virtual void UpdateLevel();         // 3a8

    void InitLeveledItems();               // refreshes the reference after a base change
    void InitDefaultWorn(bool a1, bool a2);   // refreshes the 3D after a base change

    uint8_t pad08[0xf8 - 0x08];
    ActorLevelCache* m_levelCache;      // f8
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    TESNPC* GetActorBase();            // the actor's base NPC
    void Actor_InitValues();               // refreshes the actor's values after a level change
};

// stand-in: PlayerCharacter
class PlayerCharacter : public Actor {
public:
    void RaiseLevelTo(uint32_t level); // sets the player's level
};

extern PlayerCharacter* pPlayer_2;  // the player
extern Actor* TESObjectREFR_pPlayerRefr;            // the actor the player controls

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetLevel)
bool Cmd_SetLevel_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    uint32_t level = 0;
    uint32_t levelToPC = 0;
    int32_t minLevel = -1;
    int32_t maxLevel = -1;
    Actor* actor = dynamic_cast<Actor*>(thisObj);
    if (actor) {
        TESNPC* npc = actor->GetActorBase();
        if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &level,
                &levelToPC, &minLevel, &maxLevel))
            return false;
        if (actor == TESObjectREFR_pPlayerRefr) {
            pPlayer_2->RaiseLevelTo(level);
        } else {
            TESActorBaseData* data = &npc->m_actorData;
            data->TESActorBaseData_SetLevel((uint16_t)level);
            if (levelToPC)
                data->SetFlagBit(0x80, true, true);
            if (minLevel != -1) {
                data->SetCalcLevelMin((uint16_t)minLevel);
                data->SetFlagBit(0x80, true, true);
            }
            if (maxLevel != -1) {
                data->SetCalcLevelMax((uint16_t)maxLevel);
                data->SetFlagBit(0x80, true, true);
            }
            actor->UpdateLevel();
            if (actor->m_levelCache)
                actor->m_levelCache->BGSInventoryList_RemoveDefaultLeveledItems();
            actor->InitLeveledItems();
            actor->InitDefaultWorn(true, true);
            actor->Actor_InitValues();
        }
    }
    return true;
}
}   // namespace ns_Script_SetLevelFunction

// @f4 0x140503340
namespace ns_Script_ResetFallDamageTimerFunction {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

// stand-in: the actor's AI process (only the fall timer is used here)
struct AIProcess {
    uint8_t pad000[0x328];
    float m_fallTimer;                  // 328
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    AIProcess* GetCharController();         // the actor's current AI process
};

// stand-in: the console log
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: ResetFallDamageTimer)
bool Cmd_ResetFallDamageTimer_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result,
    uint32_t& opcodeOffset)
{
    Actor* actor = dynamic_cast<Actor*>(thisObj);
    if (actor && actor->GetCharController()) {
        AIProcess* process = actor->GetCharController();
        if (Script_m_bSystemOutput)
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(" Actor's fall timer is %.02f ", process->m_fallTimer);
    }
    return true;
}
}   // namespace ns_Script_ResetFallDamageTimerFunction

// @f4 0x1405033e0
namespace ns_Script_IsXBoxFunction {
struct CallFrame { uintptr_t storage[14]; };
void ConditionCheckParams_ctor_TESObjectREFR(CallFrame* control, const void* input);
uintptr_t Script_IsXboxConditionFunction(CallFrame* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t Script_IsXBoxFunction(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame control;
    ConditionCheckParams_ctor_TESObjectREFR(&control, input);
    return Script_IsXboxConditionFunction(&control, 0, 0, extra);
}
}   // namespace ns_Script_IsXBoxFunction

// @f4 0x140503420
namespace ns_Script_IsPS3Function {
struct CallFrame { uintptr_t storage[14]; };
void ConditionCheckParams_ctor_TESObjectREFR(CallFrame* control, const void* input);
uintptr_t Script_IsPS3ConditionFunction(CallFrame* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t Script_IsPS3Function(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame control;
    ConditionCheckParams_ctor_TESObjectREFR(&control, input);
    return Script_IsPS3ConditionFunction(&control, 0, 0, extra);
}
}   // namespace ns_Script_IsPS3Function

// @f4 0x140503460
namespace ns_Script_IsPCFunction {
struct CallFrame { uintptr_t storage[14]; };
void ConditionCheckParams_ctor_TESObjectREFR(CallFrame* control, const void* input);
uintptr_t Script_IsPCConditionFunction(CallFrame* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t Script_IsPCFunction(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame control;
    ConditionCheckParams_ctor_TESObjectREFR(&control, input);
    return Script_IsPCConditionFunction(&control, 0, 0, extra);
}
}   // namespace ns_Script_IsPCFunction

// @f4 0x1405034a0
namespace ns_Script_IsActorVictimFunction {
struct CallFrame { uintptr_t storage[14]; };
void ConditionCheckParams_ctor_TESObjectREFR(CallFrame* control, const void* input);
uintptr_t Script_IsActorVictimConditionFunction(CallFrame* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t Script_IsActorVictimFunction(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame control;
    ConditionCheckParams_ctor_TESObjectREFR(&control, input);
    return Script_IsActorVictimConditionFunction(&control, 0, 0, extra);
}
}   // namespace ns_Script_IsActorVictimFunction

// @f4 0x1405034e0
namespace ns_Script_GetIdleDoneOnceFunction {
struct CallFrame { uintptr_t storage[14]; };
void ConditionCheckParams_ctor_TESObjectREFR(CallFrame* control, const void* input);
uintptr_t Script_GetIdleDoneOnceConditionFunction(CallFrame* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t Script_GetIdleDoneOnceFunction(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame control;
    ConditionCheckParams_ctor_TESObjectREFR(&control, input);
    return Script_GetIdleDoneOnceConditionFunction(&control, 0, 0, extra);
}
}   // namespace ns_Script_GetIdleDoneOnceFunction

// @f4 0x140503520
namespace ns_Script_GetNoRumorsFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// The GetNoRumors condition, evaluated into result.
bool Script_GetNoRumorsConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetNoRumors", opcode 0x1140; this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Evaluates GetNoRumors on the calling reference and, when console echo is on, prints the result; returns the condition's status.
bool Cmd_GetNoRumors_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                             TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                             uint32_t& offset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    bool evaluated = Script_GetNoRumorsConditionFunction(params, NULL, NULL, result);
    if (Script_m_bSystemOutput) {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("GetNoRumors >> %0.2f", result);
    }
    return evaluated;
}
}   // namespace ns_Script_GetNoRumorsFunction

// @f4 0x1405035b0
namespace ns_Script_SetNoRumorsFunction {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class ExtraDataList;

// stand-in: the base object of an actor (only the flags word is used here)
struct TESNPC {
    uint8_t pad00[0x70];
    bool GetNoRumors() const { return (m_actorBaseFlags >> 13) & 1; }

    uint32_t m_actorBaseFlags;          // 70 (bit 13: no rumors)
};

// stand-in: TESObjectREFR (polymorphic, RTTI name used by dynamic_cast)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual void vf40();
    virtual void vf48();
    virtual void vf50();
    virtual void vf58();
    virtual void vf60();
    virtual void AddChange(uint32_t changeFlags);   // 68

    uint8_t pad08[0x100 - 0x08];
    ExtraDataList* m_extraList;         // 100
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    TESNPC* GetActorBase();            // the actor's base object
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
bool RemoveNoRumorsExtraData(ExtraDataList* list);
void ExtraDataList_SetNoRumors(ExtraDataList* list, bool noRumors);

// src: reasoned name (console command block between Cmd_GetNoRumors_Execute and Cmd_TriggerHitShader_Execute)
bool Cmd_SetNoRumors_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    uint32_t value = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &value))
        return false;

    Actor* actor = dynamic_cast<Actor*>(thisObj);
    if (actor) {
        bool noRumors = false;
        if (value)
            noRumors = true;
        if (noRumors == actor->GetActorBase()->GetNoRumors())
            RemoveNoRumorsExtraData(actor->m_extraList);
        else
            ExtraDataList_SetNoRumors(actor->m_extraList, noRumors);
        actor->AddChange(0x80000000);
    }
    return true;
}
}   // namespace ns_Script_SetNoRumorsFunction

// @f4 0x140503690
namespace ns_Script_TriggerHitShaderFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class TESImageSpaceModifier : public TESForm {
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);  // looks a form up by its id

// Applies an image-space modifier with a strength.
void ImageSpaceModifierInstanceForm_Trigger(TESImageSpaceModifier* modifier, float strength, void* unk);

extern bool TESImageSpaceModifier_bAllowGetHit;                    // whether the hit shader is enabled
extern TESImageSpaceModifier* TESImageSpaceModifier_pGetHit;  // the hit shader modifier, looked up once

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "TriggerHitShader" (short name "ths"), opcode 0x1144; this is the command's execute function, named the
// way the modding community names command handlers (Cmd_<command>_Execute).
// Plays the hit shader image-space modifier (form 0x162) at the given strength (default 1).
bool Cmd_TriggerHitShader_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                  TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                  ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    float strength = 1.0f;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &strength)) {
        return false;
    }
    TESImageSpaceModifier* modifier;
    if (!TESImageSpaceModifier_bAllowGetHit) {
        modifier = NULL;
    } else {
        modifier = TESImageSpaceModifier_pGetHit;
        if (!modifier) {
            modifier = dynamic_cast<TESImageSpaceModifier*>(TESForm_GetFormByNumericID(0x162));
            TESImageSpaceModifier_pGetHit = modifier;
        }
    }
    ImageSpaceModifierInstanceForm_Trigger(modifier, strength, NULL);
    return true;
}
}   // namespace ns_Script_TriggerHitShaderFunction

// @f4 0x140503750
namespace ns_Script_Reset3DStateFunction {
extern "C" void TESObjectREFR_ResetAnimation(void* self);
extern "C" bool ExtraDataList_RemoveSavedAnimation(void* extraDataList);
extern "C" bool ExtraDataList_RemoveSavedHavokData(void* extraDataList);

struct Cls {
    uint8_t unk00[0x100];
    void* extraDataList;
};

extern "C" bool Script_Reset3DStateFunction(void* a, void* b, Cls* self)
{
    if (self != nullptr) {
        TESObjectREFR_ResetAnimation(self);
        ExtraDataList_RemoveSavedAnimation(self->extraDataList);
        ExtraDataList_RemoveSavedHavokData(self->extraDataList);
    }
    return true;
}
}   // namespace ns_Script_Reset3DStateFunction

// @f4 0x140503790
namespace ns_Script_IsActorRidingMountFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// The IsRidingMount condition, evaluated into result.
bool Script_IsActorRidingMountConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsRidingMount", opcode 0x1147; this is the command's execute function, named the way the modding
// community
// names command handlers (Cmd_<command>_Execute).
// Evaluates IsRidingMount on the calling reference and, when console echo is on, prints the result; returns the condition's status.
bool Cmd_IsRidingMount_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                               TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                               ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    bool evaluated = Script_IsActorRidingMountConditionFunction(params, NULL, NULL, result);
    if (Script_m_bSystemOutput) {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Is actor riding mount >> %0.2f", result);
    }
    return evaluated;
}
}   // namespace ns_Script_IsActorRidingMountFunction

// @f4 0x140503820
namespace ns_Script_IsActorBeingRiddenFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// The IsBeingRidden condition, evaluated into result.
bool Script_IsActorBeingRiddenConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsBeingRidden", opcode 0x12ca; this is the command's execute function, named the way the modding
// community
// names command handlers (Cmd_<command>_Execute).
// Evaluates IsBeingRidden on the calling reference and, when console echo is on, prints the result; returns the condition's status.
bool Cmd_IsBeingRidden_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                               TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                               ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    bool evaluated = Script_IsActorBeingRiddenConditionFunction(params, NULL, NULL, result);
    if (Script_m_bSystemOutput) {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Is actor being ridden >> %0.2f", result);
    }
    return evaluated;
}
}   // namespace ns_Script_IsActorBeingRiddenFunction

// @f4 0x1405038b0
namespace ns_Script_GetRealHoursPassedFunction {
struct CallFrame { uintptr_t storage[14]; };
void ConditionCheckParams_ctor_TESObjectREFR(CallFrame* control, const void* input);
uintptr_t Script_GetRealHoursPassedConditionFunction(CallFrame* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t Script_GetRealHoursPassedFunction(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame control;
    ConditionCheckParams_ctor_TESObjectREFR(&control, input);
    return Script_GetRealHoursPassedConditionFunction(&control, 0, 0, extra);
}
}   // namespace ns_Script_GetRealHoursPassedFunction

// @f4 0x1405038f0
namespace ns_Script_AddAchievement {
// Always true (a trivial override).
bool Script_AddAchievement()
{
    return true;
}
}   // namespace ns_Script_AddAchievement

// @f4 0x140503900
namespace ns_Script_SetRigidBodyMass {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: the task queue the main thread runs
class TaskQueueInterface {
public:
    void QueueScriptFunctionCall(uint32_t type, ...);     // queues a task
};

extern TaskQueueInterface* TaskQueueInterface_pInstance;   // the task queue singleton

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetRigidBodyMass)
bool Cmd_SetRigidBodyMass_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    float mass;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &mass))
        return false;
    if (!thisObj)
        return false;
    TaskQueueInterface_pInstance->QueueScriptFunctionCall(0x1156, thisObj, mass);
    return true;
}
}   // namespace ns_Script_SetRigidBodyMass

// @f4 0x140503990
namespace ns_Script_DuplicateAllItemsFunction {
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// Copies every item of the source reference into the container reference.
void TESObjectREFR_CopyInventoryList(TESObjectREFR* source, TESObjectREFR* destination, bool unk1, bool unk2);

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "DuplicateAllItems" (reference function), opcode 0x114b; this is the command's execute function, named
// the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Copies every item of the calling reference into the optional container argument.
bool Cmd_DuplicateAllItems_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESObjectREFR* destination = NULL;
    int32_t ownershipAdded = 0;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &destination, &ownershipAdded)) {
        return false;
    }
    if (refObject) {
        TESObjectREFR_CopyInventoryList(refObject, destination, true, true);
    }
    return true;
}
}   // namespace ns_Script_DuplicateAllItemsFunction

// @f4 0x140503a20
namespace ns_Script_IsInDangerousWaterFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// The IsInDangerousWater condition, evaluated into result.
bool Script_IsInDangerousWaterConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsInDangerousWater", opcode 0x114c; this is the command's execute function, named the way the modding
// community
// names command handlers (Cmd_<command>_Execute).
// Evaluates IsInDangerousWater on the calling reference and, when console echo is on, prints the result; returns the condition's status.
bool Cmd_IsInDangerousWater_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                    TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                    ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    bool evaluated = Script_IsInDangerousWaterConditionFunction(params, NULL, NULL, result);
    if (Script_m_bSystemOutput) {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Actor is in lava >> %0.2f", result);
    }
    return evaluated;
}
}   // namespace ns_Script_IsInDangerousWaterFunction

// @f4 0x140503ab0
namespace ns_Script_EssentailDeathReloadFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "EssentialDeathReload", opcode 0x114d; this is the command's execute function.
// Reads its save name argument; this build does nothing further with it.
bool Script_EssentailDeathReloadFunction(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    char saveName[512];
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, saveName)) {
        return false;
    }
    return true;
}
}   // namespace ns_Script_EssentailDeathReloadFunction

// @f4 0x140503b10
namespace ns_Script_BeginTrace {
// Always true (a trivial override).
bool Script_BeginTrace()
{
    return true;
}
}   // namespace ns_Script_BeginTrace

// @f4 0x140503b20
namespace ns_Script_SetShowQuestItemsFunction {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: PlayerCharacter (only the fields used here)
struct PlayerCharacter {
    uint8_t pad000[0xb6c];
    uint32_t m_sleepSeconds;            // b6c
    uint8_t padb70[0xbac - 0xb70];
    int32_t m_amountSoldStolen;         // bac
    uint8_t padbb0[0xdfc - 0xbb0];
    uint8_t m_flagsDFC;                 // dfc (bit 5: show quest items)
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

extern PlayerCharacter* pPlayer_2;              // the player

// src: string in the executable (console command table: SetShowQuestItems)
bool Cmd_SetShowQuestItems_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    int32_t show = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &show))
        return false;
    if (show > 0)
        pPlayer_2->m_flagsDFC |= 0x20;
    else
        pPlayer_2->m_flagsDFC &= ~0x20;
    return true;
}
}   // namespace ns_Script_SetShowQuestItemsFunction

// @f4 0x140503ba0
namespace ns_Script_DuplicateNPCStatsFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class TESBoundObject : public TESForm {
};

class TESNPC : public TESBoundObject {
};

// The in-game console's message log.
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

class Actor;
class TESClass;

// The reference as an actor (form type 0x41), or NULL.
inline Actor* AsActor(TESObjectREFR* ref)
{
    return reinterpret_cast<const uint8_t*>(ref)[0x1A] == 0x41 ? reinterpret_cast<Actor*>(ref) : NULL;
}

// A reference's base object (+0xE0).
inline TESBoundObject* BaseObjectOf(void* ref)
{
    return *reinterpret_cast<TESBoundObject**>(static_cast<char*>(ref) + 0xE0);
}

void TESNPC_SetClass(TESNPC* npc, TESClass* npcClass);    // sets the NPC's class
uint16_t TESActorBaseData_GetLevel(void* actorData);                 // the level in an NPC's actor data (+0x68)
void TESActorBaseData_SetLevel(void* actorData, uint16_t level);     // sets that level
void Actor_InitValues(Actor* actor);                        // refreshes the actor after its base changed

// src: STRING "DuplicateNPCStats" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Copies the class (+0x240) and level of the given reference's NPC onto the calling actor's NPC.
bool Cmd_DuplicateNPCStats_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESObjectREFR* source = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &source)) {
        return false;
    }
    if (refObject) {
        Actor* actor = AsActor(refObject);
        if (actor && source) {
            TESNPC* npc = dynamic_cast<TESNPC*>(BaseObjectOf(actor));
            TESNPC* sourceNPC = dynamic_cast<TESNPC*>(BaseObjectOf(source));
            if (npc && sourceNPC) {
                TESNPC_SetClass(npc, *reinterpret_cast<TESClass**>(reinterpret_cast<char*>(sourceNPC) + 0x240));
                TESActorBaseData_SetLevel(reinterpret_cast<char*>(npc) + 0x68, TESActorBaseData_GetLevel(reinterpret_cast<char*>(sourceNPC) + 0x68));
                Actor_InitValues(actor);
            }
        }
    }
    return true;
}
}   // namespace ns_Script_DuplicateNPCStatsFunction

// @f4 0x140503cd0
namespace ns_Script_ResetHealthFunction {
struct StringData {
    uint8_t unk00[26];
    uint8_t terminator;
};

void Actor_RestoreFullHealthAndConditions(StringData* string);

bool Script_ResetHealthFunction(void* arg0, void* arg1, StringData* string)
{
    if (string != 0) {
        StringData* target = (string->terminator == 'A') ? string : 0;
        if (target != 0) {
            Actor_RestoreFullHealthAndConditions(target);
        }
    }
    return true;
}
}   // namespace ns_Script_ResetHealthFunction

// @f4 0x140503da0
namespace ns_Script_SetIgnoreFriendlyHitsFunction {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
uint64_t Script_ParseParameters(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
void TESForm_SetIgnoreFriendlyHits(uint64_t, uint8_t);

uint8_t
Script_SetIgnoreFriendlyHitsFunction(uint64_t argument1,uint64_t argument2,int64_t *argument3,uint64_t argument4,
             uint64_t argument5,uint64_t argument6,uint64_t argument7,uint64_t argument8)

{
  char value1;
  uint32_t value2 [4];

  value2[0] = 0xffffffff;
  value1 = (char)(Script_ParseParameters((uint64_t)(argument1),(uint64_t)(argument2),(uint64_t)(argument8),(uint64_t)(argument3),(uint64_t)(argument4),(uint64_t)(argument5),(uint64_t)(argument6),(uint64_t)(value2)));
  if (value1 == '\0') {
    return 0;
  }
  if (value2[0] != 0xffffffff) {
    TESForm_SetIgnoreFriendlyHits((uint64_t)(argument3),(uint8_t)(value2[0] != 0));
    (*reinterpret_cast<const StoredCallback1*>((*argument3 + 0x68)))((uint64_t)(argument3), (uint64_t)(1));
  }
  return 1;
}
}   // namespace ns_Script_SetIgnoreFriendlyHitsFunction

// @f4 0x140503e30
namespace ns_Script_IsPlayersLastRiddenMountFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// The IsPlayersLastRiddenMount condition, evaluated into result.
bool Script_IsPlayersLastRiddenMountConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsPlayersLastRiddenMount" (reference function), opcode 0x1153; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Evaluates IsPlayersLastRiddenMount on the calling reference, prints the result when console echo is on, and
// returns its status.
bool Cmd_IsPlayersLastRiddenMount_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                          TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                          ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    bool evaluated = Script_IsPlayersLastRiddenMountConditionFunction(params, NULL, NULL, result);
    if (Script_m_bSystemOutput) {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Actor players last ridden horse >> %0.2f", result);
    }
    return evaluated;
}
}   // namespace ns_Script_IsPlayersLastRiddenMountFunction

// @f4 0x140504100
namespace ns_Script_SetItemValueFunction {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

// stand-in: TESObject (a base object)
class TESObject {
public:
    virtual ~TESObject();
};

// stand-in: TESValueForm (the gold value component of a base object)
class TESValueForm {
public:
    virtual ~TESValueForm();

    void SetFormValue(int32_t value);  // sets the value
};

// stand-in: TESObjectREFR (only the base object and the display name are used here)
class TESObjectREFR {
public:
    const char* TESObjectREFR_GetBaseFullName();        // the reference's display name

    uint8_t pad00[0xe0];
    TESObject* m_baseObject;            // e0
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: SetItemValue)
bool Cmd_SetItemValue_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    int32_t value = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &value))
        return false;
    if (thisObj && thisObj->m_baseObject) {
        TESValueForm* valueForm = dynamic_cast<TESValueForm*>(thisObj->m_baseObject);
        if (valueForm) {
            valueForm->SetFormValue(value);
            if (Script_m_bSystemOutput) {
                ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
                log->ConsoleLog_PrintLine("%s has been set to a VALUE of %i", thisObj->TESObjectREFR_GetBaseFullName(), value);
            }
        }
    }
    return true;
}
}   // namespace ns_Script_SetItemValueFunction

// @f4 0x1405041f0
namespace ns_Script_ShowQuestObjectives {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

class TESQuest;
class PlayerCharacter;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

extern PlayerCharacter* pPlayer_2;  // the player

// A heap-allocated text buffer.
struct ShowQuestObjectivesString {
    char* data;      // 00
    uint32_t sizes;  // 08
};

// The full-name component of a form (its virtual GetFullName is slot 8, vtable offset 0x40).
class ShowQuestObjectivesFullName {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual const char* GetFullName();  // 8
};

// A quest objective: its quest at +0x08 and its index at +0x1C.
struct ShowQuestObjectivesObjective {
    void* unk00;       // 00
    TESQuest* quest;   // 08
    char unk10[0x0C];  // 10
    uint16_t index;    // 1C
};

// One of the player's objective entries (16 bytes).
struct ShowQuestObjectivesEntry {
    ShowQuestObjectivesObjective* objective;  // 00
    uint32_t instance;                        // 08
    uint32_t state;                           // 0C
};

// The player's objective array (at +0x7D8 of the player): its data and, at +0x10, its size.
struct ShowQuestObjectivesArray {
    ShowQuestObjectivesEntry* data;  // 00
    uint64_t capacity;               // 08
    uint32_t size;                   // 10
};

// The first entry of the array, or NULL when it is empty.
inline ShowQuestObjectivesEntry* ObjectivesBegin(ShowQuestObjectivesArray* array)
{
    return array->size == 0 ? 0 : array->data;
}

// One past the last entry of the array, or NULL when it is empty.
inline ShowQuestObjectivesEntry* ObjectivesEnd(ShowQuestObjectivesArray* array)
{
    return array->size == 0 ? 0 : array->data + array->size;
}

// The per-quest printer (it carries no state).
struct ShowQuestObjectivesPrinter {
};

void BSTArray_BGSQuestObjective_BSTArrayHeapAllocator_ForEach_lambda_93f22c74(void* objectives, ShowQuestObjectivesPrinter* printer);                 // prints a quest's objectives
void BGSInstancedQuestObjective_GetDisplayText(ShowQuestObjectivesEntry* entry, ShowQuestObjectivesString* text);       // an entry's display text
void BSStringT_char_1_DynamicMemoryManagementPol_Set(ShowQuestObjectivesString* text, const char* source, uint32_t unk);    // sets the text
void BGSQuestInstanceText_ParseString(ShowQuestObjectivesString* text, TESQuest* quest, uint32_t instance);   // fills in alias names

// Frees a text buffer's heap block, if it has one.
inline void ShowQuestObjectivesFree(ShowQuestObjectivesString& text)
{
    char* block = text.data;
    if (block) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(block, false);
        text.data = NULL;
    }
}

// The quest's full-name component (+0x28).
inline ShowQuestObjectivesFullName* QuestObjectivesNameOf(TESQuest* quest)
{
    return reinterpret_cast<ShowQuestObjectivesFullName*>(reinterpret_cast<char*>(quest) + 0x28);
}

// The quest's current instance (+0x50).
inline uint32_t QuestInstanceOf(TESQuest* quest)
{
    return *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(quest) + 0x50);
}

// src: STRING "ShowQuestObjectives" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Prints the given quest's objectives, or else every objective the player has, grouped under a "== name ==" header
// and "( Instance: n )" line per quest instance, each as "index text state".
bool Cmd_ShowQuestObjectives_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                     TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                     ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESQuest* quest = NULL;
    ShowQuestObjectivesPrinter printer;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &quest)) {
        return false;
    }
    if (quest) {
        BSTArray_BGSQuestObjective_BSTArrayHeapAllocator_ForEach_lambda_93f22c74(reinterpret_cast<char*>(quest) + 0x118, &printer);
    } else {
        ShowQuestObjectivesArray* objectives =
            reinterpret_cast<ShowQuestObjectivesArray*>(reinterpret_cast<char*>(pPlayer_2) + 0x7D8);
        TESQuest* lastQuest = NULL;
        for (ShowQuestObjectivesEntry* it = ObjectivesBegin(objectives), *end = ObjectivesEnd(objectives); it != end; ++it) {
            ShowQuestObjectivesString text;
            text.data = NULL;
            text.sizes = 0;
            BGSInstancedQuestObjective_GetDisplayText(it, &text);
            if (it->objective->quest != lastQuest || (lastQuest && it->instance != QuestInstanceOf(lastQuest))) {
                if (lastQuest) {
                    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine(" ");
                }
                lastQuest = it->objective->quest;
                if (lastQuest) {
                    const char* fullName = QuestObjectivesNameOf(lastQuest)->GetFullName();
                    ShowQuestObjectivesString name;
                    name.data = NULL;
                    name.sizes = 0;
                    BSStringT_char_1_DynamicMemoryManagementPol_Set(&name, fullName, 0);
                    BGSQuestInstanceText_ParseString(&name, lastQuest, it->instance);
                    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("== %s ==", name.data ? name.data : "");
                    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("( Instance: %u )", it->instance);
                    ShowQuestObjectivesFree(name);
                }
            }
            const char* state;
            switch (it->state) {
            case 2:
            case 3:
                state = "COMPLETED";
                break;
            default:
                state = it->state == 1 || it->state == 5 ? "DISPLAYED" : "DORMANT";
                break;
            }
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("%u %s %s", it->objective->index, text.data ? text.data : "", state);
            ShowQuestObjectivesFree(text);
        }
    }
    return true;
}
}   // namespace ns_Script_ShowQuestObjectives

// @f4 0x1405044e0
namespace ns_Script_SendCrimeAlarmFunction {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectCELL;

// stand-in: TESObjectREFR (polymorphic, RTTI name used by dynamic_cast)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();

    uint8_t pad08[0xe0 - 0x08];
    TESObjectCELL* m_parentCell;        // e0
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    void TrespassAlarm(Actor* trespasser, TESObjectCELL* cell, int32_t arg);  // raises a trespass alarm
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SendTrespassAlarm)
bool Cmd_SendTrespassAlarm_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    Actor* alarmed = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &alarmed))
        return false;
    Actor* trespasser = dynamic_cast<Actor*>(thisObj);
    if (alarmed && trespasser)
        alarmed->TrespassAlarm(trespasser, trespasser->m_parentCell, -1);
    return true;
}
}   // namespace ns_Script_SendCrimeAlarmFunction

// @f4 0x140504590
namespace ns_Script_SetSceneIsComplex {
// src: F03 script extraction reference; original diagnostic string SceneComplex count.
extern bool Script_ParseParameters(void*,void*,unsigned*,void*,void*,void*,void*,...);
extern __declspec(thread) unsigned char Script_m_bSystemOutput;extern long Main_iSceneIsComplex;extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;void ConsoleLog_PrintLine(void*,const char*,...);
bool Script_SetSceneIsComplex(void* params,void* data,void* object,void* containing,void* script,void* events,double* result,unsigned* offset){unsigned value;if(!Script_ParseParameters(params,data,offset,object,containing,script,events,&value))return false;if(Script_m_bSystemOutput){if(value)_InterlockedIncrement(&Main_iSceneIsComplex);else _InterlockedDecrement(&Main_iSceneIsComplex);ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog,"SceneComplex count >> %i",Main_iSceneIsComplex);}return true;}
}   // namespace ns_Script_SetSceneIsComplex

// @f4 0x140504640
namespace ns_Script_StartMasterFileSeekData {
// Always true (a trivial override).
bool Script_StartMasterFileSeekData()
{
    return true;
}
}   // namespace ns_Script_StartMasterFileSeekData

// @f4 0x140504650
namespace ns_Script_DumpMasterFileSeekData {
// Always true (a trivial override).
bool Script_DumpMasterFileSeekData()
{
    return true;
}
}   // namespace ns_Script_DumpMasterFileSeekData

// @f4 0x140504660
namespace ns_Script_IsEssentialFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// The IsEssential condition, evaluated into result.
bool Script_IsEssentialConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsEssential" (reference function), opcode 0x1162; this is the command's execute function, named the
// way the modding community
// names command handlers (Cmd_<command>_Execute).
// Evaluates IsEssential on the calling reference and, when console echo is on, prints the result.
bool Cmd_IsEssential_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                             TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                             uint32_t& offset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    Script_IsEssentialConditionFunction(params, NULL, NULL, result);
    if (Script_m_bSystemOutput) {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("IsEssential >> %0.2f", result);
    }
    return true;
}
}   // namespace ns_Script_IsEssentialFunction

// @f4 0x1405046e0
namespace ns_Script_IsActorFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// The IsActor condition, evaluated into result.
bool Script_IsActorConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsActor" (reference function), opcode 0x1161; this is the command's execute function, named the way
// the modding community
// names command handlers (Cmd_<command>_Execute).
// Evaluates IsActor on the calling reference and, when console echo is on, prints the result.
bool Cmd_IsActor_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                         TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                         uint32_t& offset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    Script_IsActorConditionFunction(params, NULL, NULL, result);
    if (Script_m_bSystemOutput) {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("IsActor >> %0.2f", result);
    }
    return true;
}
}   // namespace ns_Script_IsActorFunction

// @f4 0x140504760
namespace ns_Script_IsPlayerMovingIntoNewSpaceFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// The IsPlayerMovingIntoNewSpace condition, evaluated into result.
bool Script_IsPlayerMovingIntoNewSpaceConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsPlayerMovingIntoNewSpace", opcode 0x1166; this is the command's execute function, named the way the
// modding community
// names command handlers (Cmd_<command>_Execute).
// Evaluates IsPlayerMovingIntoNewSpace on the calling reference and, when console echo is on, prints the result.
bool Cmd_IsPlayerMovingIntoNewSpace_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                            TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                            ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    Script_IsPlayerMovingIntoNewSpaceConditionFunction(params, NULL, NULL, result);
    if (Script_m_bSystemOutput) {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Player is moving to new area >> %0.2f", result);
    }
    return true;
}
}   // namespace ns_Script_IsPlayerMovingIntoNewSpaceFunction

// @f4 0x140504800
namespace ns_Script_GetTimeDeadFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// The GetTimeDead condition, evaluated into result.
bool Script_GetTimeDeadConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetTimeDead", opcode 0x1169; this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Evaluates GetTimeDead on the calling reference and, when console echo is on, prints the result.
bool Cmd_GetTimeDead_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                             TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                             uint32_t& offset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    Script_GetTimeDeadConditionFunction(params, NULL, NULL, result);
    if (Script_m_bSystemOutput) {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("time dead >> %0.2f", result);
    }
    return true;
}
}   // namespace ns_Script_GetTimeDeadFunction

// @f4 0x140504880
namespace ns_Script_DamageObjectFunction {
bool Script_ParseParameters(void* a, void* b, void* h, void* c, void* d, void* e, void* f, ...);

struct ConsoleLog;
extern ConsoleLog* TaskQueueInterface_pInstance;
void TaskQueueInterface_QueueScriptFunctionCall(ConsoleLog* log, uint32_t messageID, void* target, ...);

// Runs the lookup and reports its value for the target.
bool Script_DamageObjectFunction(void* a, void* b, void* c, void* d, void* e, void* f, void* unused, void* h) {
    float value = 0.0f;
    if (!Script_ParseParameters(a, b, h, c, d, e, f, &value)) {
        return false;
    }
    if (!c) {
        return false;
    }
    TaskQueueInterface_QueueScriptFunctionCall(TaskQueueInterface_pInstance, 0x116c, c, value);
    return true;
}
}   // namespace ns_Script_DamageObjectFunction

// @f4 0x140504910
namespace ns_Script_GetLastPlayerActionFunction {
struct CallFrame { uintptr_t storage[14]; };
void ConditionCheckParams_ctor_TESObjectREFR(CallFrame* control, const void* input);
uintptr_t Script_GetLastPlayerActionConditionFunction(CallFrame* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t Script_GetLastPlayerActionFunction(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame control;
    ConditionCheckParams_ctor_TESObjectREFR(&control, input);
    return Script_GetLastPlayerActionConditionFunction(&control, 0, 0, extra);
}
}   // namespace ns_Script_GetLastPlayerActionFunction

// @f4 0x140504950
namespace ns_Script_IsPlayerActionActiveFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The IsPlayerActionActive condition, evaluated into result with the parsed arguments as its parameters.
bool Script_IsPlayerActionActiveConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsPlayerActionActive", opcode 0x1170; this is the command's execute function, named the way the
// modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Integer) and evaluates IsPlayerActionActive on the calling reference with them.
bool Cmd_IsPlayerActionActive_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                      TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                      ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t first = 0;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_IsPlayerActionActiveConditionFunction(params, reinterpret_cast<void*>(static_cast<intptr_t>(first)), NULL, result);
}
}   // namespace ns_Script_IsPlayerActionActiveFunction

// @f4 0x1405049e0
namespace ns_Script_SetTalkingActivatorActorFunction {
uint64_t Script_ParseParameters(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t BGSTalkingActivator_SetTempRef(uint64_t, uint64_t);

uint8_t Script_SetTalkingActivatorActorFunction(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6, uint64_t arg7, uint64_t arg8)
{
    uint64_t outputValue1;
    outputValue1 = 0;
    Script_ParseParameters(arg1, arg2, arg8, arg3, arg4, arg5, arg6, reinterpret_cast<uintptr_t>(&outputValue1));
    if (arg3 == 0) {
        return 1;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg3 + 0xe0);
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(value3 + 0x1a);
    if (value4 != 0x1c) {
        return 1;
    }
    const uint64_t value5 = outputValue1;
    BGSTalkingActivator_SetTempRef(value3, value5);
    return 1;
}
}   // namespace ns_Script_SetTalkingActivatorActorFunction

// @f4 0x140504a50
namespace ns_Script_GetTalkingActivatorActorFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class Actor;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The IsTalkingActivatorActor condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetTalkingActivatorActorConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsTalkingActivatorActor" (reference function), opcode 0x1172; this is the command's execute function,
// named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Actor) and evaluates IsTalkingActivatorActor on the calling reference with them.
bool Cmd_IsTalkingActivatorActor_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                         TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                         ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    Actor* first = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_GetTalkingActivatorActorConditionFunction(params, first, NULL, result);
}
}   // namespace ns_Script_GetTalkingActivatorActorFunction

// @f4 0x140504af0
namespace ns_Script_AddPerkFunction {
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class TESFaction;

class Actor : public TESObjectREFR {
public:
    void Actor_SetCrimeTrackingFaction(TESFaction* faction);         // sets the actor's crime faction
    void Actor_SetCommandState(bool commandable, bool unk);  // sets whether the actor accepts commands
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes command results to the console

// src: public modding-community layout of the full-name form component; slot 8 returns the name.
class TESFullName {
public:
    virtual ~TESFullName();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual uint32_t GetFullNameLength() const;
    virtual const char* GetFullName() const;  // slot 8
};

// A perk form; its full-name component follows the form header.
struct BGSPerk {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    TESFullName fullName;  // 20
};

void Actor_AddPerk(Actor* actor, BGSPerk* perk, uint8_t rank);  // adds the perk to the actor
uint8_t Actor_GetPerkRank(Actor* actor, BGSPerk* perk);             // the actor's rank in the perk
const char* TESObjectREFR_GetBaseFullName(TESObjectREFR* ref);                   // the reference's display name

// src: STRING "AddPerk" (reference function), opcode 0x1176; this is the command's execute function, named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Gives the calling actor the perk; with console echo on, reports the rank it now has.
bool Cmd_AddPerk_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                         TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                         uint32_t& offset)
{
    Actor* actor = NULL;
    BGSPerk* perk = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &perk)) {
        return false;
    }
    if (refObject && refObject->cFormType == 0x41) {
        actor = static_cast<Actor*>(refObject);
    }
    if (perk && actor) {
        Actor_AddPerk(actor, perk, 0);
        uint8_t rank = Actor_GetPerkRank(actor, perk);
        if (Script_m_bSystemOutput && rank) {
            ConsoleLog* console = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            console->ConsoleLog_PrintLine("Added Perk %s to %s with rank %u", perk->fullName.GetFullName(),
                                   TESObjectREFR_GetBaseFullName(actor), rank);
        }
    }
    return true;
}
}   // namespace ns_Script_AddPerkFunction

// @f4 0x140504c10
namespace ns_Script_RemovePerkFunction {
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class TESFaction;
class BGSPerk;

class Actor : public TESObjectREFR {
public:
    void Actor_SetCrimeTrackingFaction(TESFaction* faction);         // sets the actor's crime faction
    void Actor_SetCommandState(bool commandable, bool unk);  // sets whether the actor accepts commands
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

void Actor_RemovePerk(Actor* actor, BGSPerk* perk);  // removes the perk from the actor

// src: STRING "RemovePerk" (reference function), opcode 0x11a7; this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Applies to the calling reference only when it is an actor.
bool Cmd_RemovePerk_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                            TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                            uint32_t& offset)
{
    Actor* actor = NULL;
    BGSPerk* perk = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &perk)) {
        return false;
    }
    if (refObject && refObject->cFormType == 0x41) {
        actor = static_cast<Actor*>(refObject);
    }
    if (perk && actor) {
        Actor_RemovePerk(actor, perk);
    }
    return true;
}
}   // namespace ns_Script_RemovePerkFunction

// @f4 0x140504ca0
namespace ns_Script_HasPerkFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The DialogueHasPerk condition, evaluated into result with the parsed arguments as its parameters.
bool Script_HasPerkConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "DialogueHasPerk", opcode 0x11fb; this is the command's execute function, named the way the modding
// community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Perk) and evaluates DialogueHasPerk on the calling reference with them.
bool Cmd_DialogueHasPerk_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                 TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                 ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* first = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_HasPerkConditionFunction(params, first, NULL, result);
}
}   // namespace ns_Script_HasPerkFunction

// @f4 0x140504d40
namespace ns_Script_SetAllyFunction {
struct Command;
struct Script;
struct ScriptContext;
struct Actor;
struct RelationshipManager;

extern RelationshipManager* BSTSingletonSDMBase_pinstanceS_ProcessLists;

bool Script_ParseParameters(const Command* command, const uint8_t* data, uint32_t* cursor,
                   Actor* subject, Actor* target, const Script* script, ScriptContext* context,
                   Actor** first, Actor** second, uint32_t* firstState, uint32_t* secondState);
void TESFaction_SetFactionFightReaction(Actor* actor, Actor* other, uint32_t relationship);
void ProcessLists_ClearCachedFactionFightReactions(RelationshipManager* manager);

bool Script_SetAllyFunction(const Command* command, const uint8_t* data, Actor* subject, Actor* target,
                   const Script* script, ScriptContext* context, uint32_t* result, uint32_t* cursor)
{
    Actor* first = 0;
    Actor* second = 0;
    uint32_t firstState = 0;
    uint32_t secondState = 0;
    if (!Script_ParseParameters(command, data, cursor, subject, target, script, context,
                       &first, &second, &firstState, &secondState))
        return false;

    *result = 0;
    if (second && first)
    {
        if (!firstState)
            TESFaction_SetFactionFightReaction(first, second, 2);
        else
            TESFaction_SetFactionFightReaction(first, second, 3);
        if (!secondState)
            TESFaction_SetFactionFightReaction(second, first, 2);
        else
            TESFaction_SetFactionFightReaction(second, first, 3);
        ProcessLists_ClearCachedFactionFightReactions(BSTSingletonSDMBase_pinstanceS_ProcessLists);
    }
    return true;
}
}   // namespace ns_Script_SetAllyFunction

// @f4 0x140504e30
namespace ns_Script_SetEnemyFunction {
struct ScriptParameters;
struct ScriptContext;
struct ScriptState;
struct ScriptLocals;
struct ObjectReference;
struct ProcessList;

extern ProcessList* BSTSingletonSDMBase_pinstanceS_ProcessLists;

bool Script_ParseParameters(const ScriptParameters* parameters, const uint8_t* bytecode,
                   uint32_t* cursor, ObjectReference* caller, ObjectReference* target,
                   ScriptContext* context, ScriptLocals* locals,
                   ObjectReference** first, ObjectReference** second,
                   uint32_t* firstMode, uint32_t* secondMode);
void TESFaction_SetFactionFightReaction(ObjectReference* object, ObjectReference* other, uint32_t useDefault);
void ProcessLists_ClearCachedFactionFightReactions(ProcessList* processes);

bool Script_SetEnemyFunction(const ScriptParameters* parameters, const uint8_t* bytecode,
                   ObjectReference* caller, ObjectReference* target,
                   ScriptContext* context, ScriptLocals* locals,
                   uint32_t* result, uint32_t* cursor)
{
    ObjectReference* first = 0;
    ObjectReference* second = 0;
    uint32_t firstMode = 0;
    uint32_t secondMode = 0;
    if (!Script_ParseParameters(parameters, bytecode, cursor, caller, target, context, locals,
                      &first, &second, &firstMode, &secondMode))
    {
        return false;
    }

    *result = 0;
    if (second && first)
    {
        if (firstMode == 0)
            TESFaction_SetFactionFightReaction(first, second, 1u);
        else
            TESFaction_SetFactionFightReaction(first, second, 0u);

        if (secondMode == 0)
            TESFaction_SetFactionFightReaction(second, first, 1u);
        else
            TESFaction_SetFactionFightReaction(second, first, 0u);
        ProcessLists_ClearCachedFactionFightReactions(BSTSingletonSDMBase_pinstanceS_ProcessLists);
    }
    return true;
}
}   // namespace ns_Script_SetEnemyFunction

// @f4 0x140504f20
namespace ns_Script_AddNoteFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class ActorValueInfo;
class BGSNote;

class PlayerCharacter {
public:
    void PlayerCharacter_IncrementSkill(ActorValueInfo* skill, int32_t points);  // raises one of the player's skills
    void AddNote(BGSNote* note);                          // adds a note (holotape) to the player
};

extern PlayerCharacter* pPlayer_2;  // the player


// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "AddNote" (short name "AN"), opcode 0x117b; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Gives the player the given note.
bool Cmd_AddNote_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                         TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                         uint32_t& offset)
{
    BGSNote* note = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &note)) {
        return false;
    }
    if (note) {
        pPlayer_2->AddNote(note);
    }
    return true;
}
}   // namespace ns_Script_AddNoteFunction

// @f4 0x140504fa0
namespace ns_Script_AddFactionFunction {
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class TESFaction;

class Actor : public TESObjectREFR {
public:
    void Actor_SetCrimeTrackingFaction(TESFaction* faction);         // sets the actor's crime faction
    void Actor_SetCommandState(bool commandable, bool unk);  // sets whether the actor accepts commands
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

void Actor_AddFaction(Actor* actor, TESFaction* faction, int32_t rank);  // adds the actor to the faction at a rank

// src: STRING "AddToFaction" (short name "Addfac", reference function), opcode 0x117e; this is the command's execute
// function, named the way the modding community names command handlers (Cmd_<command>_Execute).
// Adds the calling actor to the faction at the given rank; other references are ignored.
bool Cmd_AddToFaction_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                              TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                              ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    Actor* actor = NULL;
    TESFaction* faction = NULL;
    int32_t rank = -1;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &faction, &rank)) {
        return false;
    }
    if (refObject && refObject->cFormType == 0x41) {
        actor = static_cast<Actor*>(refObject);
    }
    if (faction && actor) {
        Actor_AddFaction(actor, faction, rank);
    }
    return true;
}
}   // namespace ns_Script_AddFactionFunction

// @f4 0x140505050
namespace ns_Script_RemoveFactionFunction {
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class TESFaction;

class Actor : public TESObjectREFR {
public:
    void Actor_SetCrimeTrackingFaction(TESFaction* faction);         // sets the actor's crime faction
    void Actor_SetCommandState(bool commandable, bool unk);  // sets whether the actor accepts commands
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

void Actor_RemoveFaction(Actor* actor, TESFaction* faction);  // removes the actor from the faction

// src: STRING "RemoveFromFaction" (short name "Removefac", reference function), opcode 0x117f; this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Applies to the calling reference only when it is an actor.
bool Cmd_RemoveFromFaction_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    Actor* actor = NULL;
    TESFaction* faction = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &faction)) {
        return false;
    }
    if (refObject && refObject->cFormType == 0x41) {
        actor = static_cast<Actor*>(refObject);
    }
    if (faction && actor) {
        Actor_RemoveFaction(actor, faction);
    }
    return true;
}
}   // namespace ns_Script_RemoveFactionFunction

// @f4 0x1405050e0
namespace ns_Script_SetGlobalTimeMultiplierFunction {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: BSTimer (the game clock)
class BSTimer {
public:
    void SetGlobalTimeMultiplier(float multiplier, bool immediate);  // sets the global time multiplier
};

extern BSTimer appTimer;           // the game timer
extern float appTimer_fDelta;             // the seconds the last frame took
void bhkWorld_SetDeltaTime(float frameTime, int32_t arg2, bool arg3);  // passes the frame time on to Havok

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// stand-in: the console log
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: SetGlobalTimeMultiplier)
bool Cmd_SetGlobalTimeMultiplier_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    float multiplier = 1.0f;
    float blendTime = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &multiplier,
            &blendTime))
        return false;
    appTimer.SetGlobalTimeMultiplier(multiplier, true);
    bhkWorld_SetDeltaTime(appTimer_fDelta, 0, false);
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Global Time Multiplier >> '%0.2f'", multiplier);
    return true;
}
}   // namespace ns_Script_SetGlobalTimeMultiplierFunction

// @f4 0x1405051c0
namespace ns_Script_GetHitLocationFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// The GetHitLocation condition, evaluated into result.
bool Script_GetHitLocationConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetHitLocation" (help "What BGSBodyPartDefs::LIMB_ENUM was hit. -1 = none, 0 = torso, ..."), opcode
// 0x1186; this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Evaluates GetHitLocation on the calling reference and, when console echo is on, prints the result.
bool Cmd_GetHitLocation_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    Script_GetHitLocationConditionFunction(params, NULL, NULL, result);
    if (Script_m_bSystemOutput) {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("GetHitLocation >> %0.2f", result);
    }
    return true;
}
}   // namespace ns_Script_GetHitLocationFunction

// @f4 0x140505240
namespace ns_Script_IsPC1stPersonFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// The IsPC1stPerson condition, evaluated into result.
bool Script_IsPC1stPersonConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsPC1stPerson" (short name "pc1st", help "Is the player playing in 1st person mode?"), opcode 0x1187;
// this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Evaluates IsPC1stPerson on the calling reference and, when console echo is on, prints the result.
bool Cmd_IsPC1stPerson_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                               TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                               ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    Script_IsPC1stPersonConditionFunction(params, NULL, NULL, result);
    if (Script_m_bSystemOutput) {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("IsPC1stPerson >> %0.2f", result);
    }
    return true;
}
}   // namespace ns_Script_IsPC1stPersonFunction

// @f4 0x1405052c0
namespace ns_Script_IsCameraUnderWaterFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// The IsCameraUnderWater condition, evaluated into result.
bool Script_IsCameraUnderWaterConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsCameraUnderWater" (help "Is the camera under the water?"), opcode 0x12ef; this is the command's
// execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Evaluates IsCameraUnderWater on the calling reference and, when console echo is on, prints the result.
bool Cmd_IsCameraUnderWater_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                    TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                    ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    Script_IsCameraUnderWaterConditionFunction(params, NULL, NULL, result);
    if (Script_m_bSystemOutput) {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("IsCameraUnderWater >> %0.2f", result);
    }
    return true;
}
}   // namespace ns_Script_IsCameraUnderWaterFunction

// @f4 0x140505340
namespace ns_Script_SetActorsAIFunction {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class Actor;

// stand-in: TESObjectREFR (polymorphic, RTTI name used by dynamic_cast; only the form type is used here)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();

    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    void SetProcessMe(bool enable, bool a2);    // turns the actor's AI processing on or off
    const char* TESObjectREFR_GetBaseFullName();        // the display name
    bool GetAIProcessing() const { return (m_actorFlags2D0 >> 1) & 1; }

    uint8_t pad20[0x2d0 - 0x20];
    uint32_t m_actorFlags2D0;           // 2d0 (bit 1: AI processing on)
};

// stand-in: the console log
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetActorsAI)
bool Cmd_SetActorsAI_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    if (thisObj->AsActor()) {
        uint32_t enable;
        if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &enable))
            return false;
        Actor* actor = dynamic_cast<Actor*>(thisObj);
        if (actor) {
            if (enable == 0)
                actor->SetProcessMe(false, false);
            else
                actor->SetProcessMe(true, false);
            if (Script_m_bSystemOutput) {
                ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
                log->PrintLine("%s processing is  %s", actor->TESObjectREFR_GetBaseFullName(), actor->GetAIProcessing() ? "On" : "Off");
            }
        }
    }
    return true;
}
}   // namespace ns_Script_SetActorsAIFunction

// @f4 0x140505460
namespace ns_Script_ClearOwnershipFunction {
class ExtraDataList;
extern bool RemoveOwnershipExtraData(ExtraDataList *data);
// src: reasoned — clears an optional reference's ownership and marks extra data
// changed.
bool ClearOptionalReferenceOwnership(void *context, void *argument,
                                     void *reference) {
  (void)context;
  (void)argument;
  if (reference) {
    ExtraDataList *data = *reinterpret_cast<ExtraDataList **>(
        static_cast<uint8_t *>(reference) + 0x100);
    RemoveOwnershipExtraData(data);
    typedef void (*AddChange)(void *, uint32_t);
    AddChange *methods = *static_cast<AddChange **>(reference);
    methods[13](reference, 0x40);
  }
  return true;
}
}   // namespace ns_Script_ClearOwnershipFunction

// @f4 0x1405054a0
namespace ns_Script_PushActorAwayFunction {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class Actor;

// stand-in: TESObjectREFR (only the form type and the position are used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
    uint8_t pad1b[0xd0 - 0x1b];
    NiPoint3 m_position;                // d0
};

// stand-in: AIProcess
class AIProcess {
public:
    void KnockExplosion(Actor* actor, const NiPoint3& from, float force);   // knocks the actor away from a point
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    int32_t GetProcessLevel();            // non-zero while the actor can't be knocked over

    uint8_t pad0dc[0x300 - 0xdc];
    AIProcess* m_currentProcess;        // 300
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: PushActorAway)
bool Cmd_PushActorAway_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESObjectREFR* ref = 0;
    int32_t force = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &ref, &force))
        return false;
    Actor* actor = ref ? ref->AsActor() : 0;
    if (actor) {
        AIProcess* process = actor->m_currentProcess;
        if (process && !actor->GetProcessLevel())
            process->KnockExplosion(actor, thisObj->m_position, (float)force);
    }
    return true;
}
}   // namespace ns_Script_PushActorAwayFunction

// @f4 0x140505570
namespace ns_Script_GetCauseofDeathFunction {
struct CallFrame { uintptr_t storage[14]; };
void ConditionCheckParams_ctor_TESObjectREFR(CallFrame* control, const void* input);
uintptr_t Script_GetCauseofDeathConditionFunction(CallFrame* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t Script_GetCauseofDeathFunction(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame control;
    ConditionCheckParams_ctor_TESObjectREFR(&control, input);
    return Script_GetCauseofDeathConditionFunction(&control, 0, 0, extra);
}
}   // namespace ns_Script_GetCauseofDeathFunction

// @f4 0x1405055b0
namespace ns_Script_IsLimbGoneFunction {
struct RequestBlock
{
    void*    source;
    uint64_t state08;
    uint64_t state10;
    uint64_t state18;
    uint64_t state20;
    uint64_t state28;
    uint64_t state30;
    uint64_t state38;
    uint64_t state40;
    uint64_t state48;
    uint64_t state50;
    uint64_t state58;
    uint32_t state60;
    bool     state64;

    RequestBlock* ConditionCheckParams_ctor_TESObjectREFR(void* source);
    bool Script_IsLimbGoneConditionFunction(void* found, void* extra, void* context);
};

bool Script_ParseParameters(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool Script_IsLimbGoneFunction(void* owner, void* key, void* source, void* arg4, void* arg5, void* arg6, void* context, void* filter)
{
    void* found = 0;
    if (!Script_ParseParameters(owner, key, filter, source, arg4, arg5, arg6, &found))
        return false;
    RequestBlock request;
    request.ConditionCheckParams_ctor_TESObjectREFR(source);
    return request.Script_IsLimbGoneConditionFunction(found, 0, context);
}
}   // namespace ns_Script_IsLimbGoneFunction

// @f4 0x140505650
namespace ns_Script_GetKillingBlowLimbFunction {
struct CallFrame { uintptr_t storage[14]; };
void ConditionCheckParams_ctor_TESObjectREFR(CallFrame* control, const void* input);
uintptr_t Script_GetKillingBlowLimbConditionFunction(CallFrame* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t Script_GetKillingBlowLimbFunction(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame control;
    ConditionCheckParams_ctor_TESObjectREFR(&control, input);
    return Script_GetKillingBlowLimbConditionFunction(&control, 0, 0, extra);
}
}   // namespace ns_Script_GetKillingBlowLimbFunction

// @f4 0x140505690
namespace ns_Script_ApplyImageSpaceModifier {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class NiAVObject;
class TESImageSpaceModifier;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    virtual void vf000(); virtual void vf008(); virtual void vf010(); virtual void vf018();
    virtual void vf020(); virtual void vf028(); virtual void vf030(); virtual void vf038();
    virtual void vf040(); virtual void vf048(); virtual void vf050(); virtual void vf058();
    virtual void vf060(); virtual void vf068(); virtual void vf070(); virtual void vf078();
    virtual void vf080(); virtual void vf088(); virtual void vf090(); virtual void vf098();
    virtual void vf0A0(); virtual void vf0A8(); virtual void vf0B0(); virtual void vf0B8();
    virtual void vf0C0(); virtual void vf0C8(); virtual void vf0D0(); virtual void vf0D8();
    virtual void vf0E0(); virtual void vf0E8(); virtual void vf0F0(); virtual void vf0F8();
    virtual void vf100(); virtual void vf108(); virtual void vf110(); virtual void vf118();
    virtual void vf120(); virtual void vf128(); virtual void vf130(); virtual void vf138();
    virtual void vf140(); virtual void vf148(); virtual void vf150(); virtual void vf158();
    virtual void vf160(); virtual void vf168(); virtual void vf170(); virtual void vf178();
    virtual void vf180(); virtual void vf188(); virtual void vf190(); virtual void vf198();
    virtual void vf1A0(); virtual void vf1A8(); virtual void vf1B0(); virtual void vf1B8();
    virtual void vf1C0(); virtual void vf1C8(); virtual void vf1D0(); virtual void vf1D8();
    virtual void vf1E0(); virtual void vf1E8(); virtual void vf1F0(); virtual void vf1F8();
    virtual void vf200(); virtual void vf208(); virtual void vf210(); virtual void vf218();
    virtual void vf220(); virtual void vf228(); virtual void vf230(); virtual void vf238();
    virtual void vf240(); virtual void vf248(); virtual void vf250(); virtual void vf258();
    virtual void vf260(); virtual void vf268(); virtual void vf270(); virtual void vf278();
    virtual void vf280(); virtual void vf288(); virtual void vf290(); virtual void vf298();
    virtual void vf2A0(); virtual void vf2A8(); virtual void vf2B0(); virtual void vf2B8();
    virtual void vf2C0(); virtual void vf2C8(); virtual void vf2D0(); virtual void vf2D8();
    virtual void vf2E0(); virtual void vf2E8(); virtual void vf2F0(); virtual void vf2F8();
    virtual void vf300(); virtual void vf308(); virtual void vf310(); virtual void vf318();
    virtual void vf320(); virtual void vf328(); virtual void vf330(); virtual void vf338();
    virtual void vf340(); virtual void vf348(); virtual void vf350(); virtual void vf358();
    virtual void vf360(); virtual void vf368(); virtual void vf370(); virtual void vf378();
    virtual void vf380(); virtual void vf388(); virtual void vf390(); virtual void vf398();
    virtual void vf3A0(); virtual void vf3A8(); virtual void vf3B0(); virtual void vf3B8();
    virtual void vf3C0(); virtual void vf3C8(); virtual void vf3D0(); virtual void vf3D8();
    virtual void vf3E0(); virtual void vf3E8(); virtual void vf3F0(); virtual void vf3F8();
    virtual void vf400(); virtual void vf408(); virtual void vf410(); virtual void vf418();
    virtual void vf420(); virtual void vf428(); virtual void vf430(); virtual void vf438();
    virtual void vf440(); virtual void vf448(); virtual void vf450();
    virtual NiAVObject* vf458(bool firstPerson);    // the 3D of the reference
};

void* ImageSpaceModifierInstanceForm_Trigger(TESImageSpaceModifier* modifier, float strength, NiAVObject* target);  // applies the modifier

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: ApplyImageSpaceModifier)
bool Cmd_ApplyImageSpaceModifier_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    float strength = 1.0f;
    TESImageSpaceModifier* modifier = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &modifier,
            &strength))
        return false;
    NiAVObject* target = 0;
    if (thisObj)
        target = thisObj->vf458(false);
    ImageSpaceModifierInstanceForm_Trigger(modifier, strength, target);
    return true;
}
}   // namespace ns_Script_ApplyImageSpaceModifier

// @f4 0x140505740
namespace ns_Script_RemoveImageSpaceModifier {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESImageSpaceModifier;

void ImageSpaceModifierInstanceForm_Stop_TESImageSpaceModifier(TESImageSpaceModifier* modifier);  // removes the modifier from the active list

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "RemoveImageSpaceModifier" (short name "rimod", help "Removes an imagespace modifier from the active list"), opcode 0x1191; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Removes the given image-space modifier from the active list. The optional time argument (default 1 second)
// is read but not used.
bool Cmd_RemoveImageSpaceModifier_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                          TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                          ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESImageSpaceModifier* modifier = NULL;
    float seconds = 1.0f;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &modifier, &seconds)) {
        return false;
    }
    ImageSpaceModifierInstanceForm_Stop_TESImageSpaceModifier(modifier);
    return true;
}
}   // namespace ns_Script_RemoveImageSpaceModifier

// @f4 0x1405057c0
namespace ns_Script_ApplyImageSpaceModifierCrossFade {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESImageSpaceModifier;

void ImageSpaceModifierInstanceForm_TriggerCrossFade(TESImageSpaceModifier* modifier, float seconds);  // adds the modifier as a crossfade

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "ApplyImageSpaceModifierCrossFade" (short name "imodcf", help "Adds a crossfade imagespace modifier to
// the active list"), opcode 0x129e; this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Adds the given image-space modifier as a crossfade over the given time (default 1 second).
bool Cmd_ApplyImageSpaceModifierCrossFade_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                                  TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                                  ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESImageSpaceModifier* modifier = NULL;
    float seconds = 1.0f;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &modifier, &seconds)) {
        return false;
    }
    ImageSpaceModifierInstanceForm_TriggerCrossFade(modifier, seconds);
    return true;
}
}   // namespace ns_Script_ApplyImageSpaceModifierCrossFade

// @f4 0x140505840
namespace ns_Script_RemoveImageSpaceModifierCrossFade {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

void ImageSpaceModifierInstanceForm_StopCrossFade(float seconds);  // fades out the active crossfade image-space modifier

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "RemoveImageSpaceModifierCrossFade" (short name "rimodcf", help "Remove a crossfade imagespace modifier from the active list"), opcode 0x129f; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Removes the active crossfade image-space modifier over the given time (default 1 second).
bool Cmd_RemoveImageSpaceModifierCrossFade_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    float seconds = 1.0f;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &seconds)) {
        return false;
    }
    ImageSpaceModifierInstanceForm_StopCrossFade(seconds);
    return true;
}
}   // namespace ns_Script_RemoveImageSpaceModifierCrossFade

// @f4 0x1405058b0
namespace ns_Script_SetCellImageSpace {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESImageSpace;

class TESObjectCELL {
public:
    void TESObjectCELL_SetDetachTime_uint(int32_t unk1, bool unk2);    // resets the interior cell
    void SetImageSpace(TESImageSpace* imageSpace);  // sets the cell's image space
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetCellImageSpace", opcode 0x1195; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Gives the cell the given image space.
bool Cmd_SetCellImageSpace_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESImageSpace* imageSpace = NULL;
    TESObjectCELL* cell = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &cell, &imageSpace)) {
        return false;
    }
    if (cell) {
        cell->SetImageSpace(imageSpace);
    }
    return true;
}
}   // namespace ns_Script_SetCellImageSpace

// @f4 0x140505930
namespace ns_Script_SetImageSpace {
struct Localm18;

struct Localm18
{
	unsigned __int64 u0;
};

extern unsigned __int64 ImageSpaceManager_pInstance;
unsigned char Script_ParseParameters(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, void*);
void ImageSpaceManager_SetOverrideBaseData(unsigned __int64, unsigned __int64);

unsigned char Script_SetImageSpace(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, void*, unsigned __int64 auiArg7)
{
	Localm18 kLocalm18;
	kLocalm18.u0 = 0;
	unsigned char r0 = Script_ParseParameters(auiArg0, auiArg1, auiArg7, auiArg2, auiArg3, auiArg4, auiArg5, &kLocalm18);
	if (!(unsigned char)r0)
	{
	return (unsigned char)r0;
	}
	unsigned __int64 v0 = kLocalm18.u0;
	unsigned __int64 v1 = ImageSpaceManager_pInstance;
	if (v0)
	{
	ImageSpaceManager_SetOverrideBaseData(v1, v0 + 0x20);
	return 1;
	}
	ImageSpaceManager_SetOverrideBaseData(v1, v0);
	return 1;
}
}   // namespace ns_Script_SetImageSpace

// @f4 0x1405059c0
namespace ns_Script_ShowCharGenMenu {
// Always true (a trivial override).
bool Script_ShowCharGenMenu()
{
    return true;
}
}   // namespace ns_Script_ShowCharGenMenu

// @f4 0x1405059d0
namespace ns_Script_ShowLockpickMenu {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "ShowLockpickMenu" (short name "slpm"), opcode 0x11d2; this is the command's execute function.
// Reads its optional lock level argument (default 3); this build does not open the menu.
bool Script_ShowLockpickMenu(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    int32_t lockLevel = 3;
    Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &lockLevel);
    return true;
}
}   // namespace ns_Script_ShowLockpickMenu

// @f4 0x140505a30
namespace ns_Script_ShowLockpickMenuDebug {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "ShowLockpickMenuDebug" (short name "slpmd"), opcode 0x1213; this is the command's execute function,
// named the way the modding community names command handlers (Cmd_<command>_Execute).
// Reads its optional lock level argument (default 3); this build does not open the menu.
bool Cmd_ShowLockpickMenuDebug_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                       TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                       ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t lockLevel = 3;
    Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &lockLevel);
    return true;
}
}   // namespace ns_Script_ShowLockpickMenuDebug

// @f4 0x140505a90
namespace ns_Script_GetKillerFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class Actor;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The IsKiller condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetKillerConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsKiller" (reference function), opcode 0x1198; this is the command's execute function, named the way
// the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Actor) and evaluates IsKiller on the calling reference with them.
bool Cmd_IsKiller_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                          TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                          uint32_t& offset)
{
    Actor* first = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_GetKillerConditionFunction(params, first, NULL, result);
}
}   // namespace ns_Script_GetKillerFunction

// @f4 0x140505b30
namespace ns_Script_GetKillerObjectFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The IsKillerObject condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetKillerObjectConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsKillerObject" (reference function), opcode 0x1199; this is the command's execute function, named
// the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Form List) and evaluates IsKillerObject on the calling reference with them.
bool Cmd_IsKillerObject_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* first = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_GetKillerObjectConditionFunction(params, first, NULL, result);
}
}   // namespace ns_Script_GetKillerObjectFunction

// @f4 0x140505bd0
namespace ns_Script_GetFactionCombatReactionFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESFaction;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetFactionCombatReaction condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetFactionCombatReactionConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetFactionCombatReaction", opcode 0x119a; this is the command's execute function, named the way the
// modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Faction, Faction) and evaluates GetFactionCombatReaction on the calling reference with them.
bool Cmd_GetFactionCombatReaction_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                          TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                          ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESFaction* first = NULL;
    TESFaction* second = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first, &second)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_GetFactionCombatReactionConditionFunction(params, first, second, result);
}
}   // namespace ns_Script_GetFactionCombatReactionFunction

// @f4 0x140505c70
namespace ns_Script_GetIsMovingFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// The IsMoving condition, evaluated into result.
bool Script_GetIsMovingConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsMoving" (help "Is the actor moving?"), opcode 0x1019; this is the command's execute function, named
// the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Evaluates IsMoving on the calling reference and, when console echo is on, prints the result.
bool Cmd_IsMoving_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                          TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                          uint32_t& offset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    Script_GetIsMovingConditionFunction(params, NULL, NULL, result);
    if (Script_m_bSystemOutput) {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("IsMoving >> %0.0f", result);
    }
    return true;
}
}   // namespace ns_Script_GetIsMovingFunction

// @f4 0x140505cf0
namespace ns_Script_GetIsTurningFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// The IsTurning condition, evaluated into result.
bool Script_GetIsTurningConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsTurning" (help "Is the actor turning?"), opcode 0x101a; this is the command's execute function,
// named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Evaluates IsTurning on the calling reference and, when console echo is on, prints the result.
bool Cmd_IsTurning_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                           TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                           uint32_t& offset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    Script_GetIsTurningConditionFunction(params, NULL, NULL, result);
    if (Script_m_bSystemOutput) {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("IsTurning >> %0.0f", result);
    }
    return true;
}
}   // namespace ns_Script_GetIsTurningFunction

// @f4 0x140505d70
namespace ns_Script_UseWeaponFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

class Actor;
class TESForm;

// The reference as an actor (form type 0x41), or NULL.
inline Actor* AsActor(TESObjectREFR* ref)
{
    return reinterpret_cast<const uint8_t*>(ref)[0x1A] == 0x41 ? reinterpret_cast<Actor*>(ref) : NULL;
}

// The actor class's virtual functions up to slot 256 (vtable offset 0x800); the earlier slots are not used here.
class ActorVirtuals256 {
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual void Unk140();
    virtual void Unk141();
    virtual void Unk142();
    virtual void Unk143();
    virtual void Unk144();
    virtual void Unk145();
    virtual void Unk146();
    virtual void Unk147();
    virtual void Unk148();
    virtual void Unk149();
    virtual void Unk150();
    virtual void Unk151();
    virtual void Unk152();
    virtual void Unk153();
    virtual void Unk154();
    virtual void Unk155();
    virtual void Unk156();
    virtual void Unk157();
    virtual void Unk158();
    virtual void Unk159();
    virtual void Unk160();
    virtual void Unk161();
    virtual void Unk162();
    virtual void Unk163();
    virtual void Unk164();
    virtual void Unk165();
    virtual void Unk166();
    virtual void Unk167();
    virtual void Unk168();
    virtual void Unk169();
    virtual void Unk170();
    virtual void Unk171();
    virtual void Unk172();
    virtual void Unk173();
    virtual void Unk174();
    virtual void Unk175();
    virtual void Unk176();
    virtual void Unk177();
    virtual void Unk178();
    virtual void Unk179();
    virtual void Unk180();
    virtual void Unk181();
    virtual void Unk182();
    virtual void Unk183();
    virtual void Unk184();
    virtual void Unk185();
    virtual void Unk186();
    virtual void Unk187();
    virtual void Unk188();
    virtual void Unk189();
    virtual void Unk190();
    virtual void Unk191();
    virtual void Unk192();
    virtual void Unk193();
    virtual void Unk194();
    virtual void Unk195();
    virtual void Unk196();
    virtual void Unk197();
    virtual void Unk198();
    virtual void Unk199();
    virtual void Unk200();
    virtual void Unk201();
    virtual void Unk202();
    virtual void Unk203();
    virtual void Unk204();
    virtual void Unk205();
    virtual void Unk206();
    virtual void Unk207();
    virtual void Unk208();
    virtual void Unk209();
    virtual void Unk210();
    virtual void Unk211();
    virtual void Unk212();
    virtual void Unk213();
    virtual void Unk214();
    virtual void Unk215();
    virtual void Unk216();
    virtual void Unk217();
    virtual void Unk218();
    virtual void Unk219();
    virtual void Unk220();
    virtual void Unk221();
    virtual void Unk222();
    virtual void Unk223();
    virtual void Unk224();
    virtual void Unk225();
    virtual void Unk226();
    virtual void Unk227();
    virtual void Unk228();
    virtual void Unk229();
    virtual void Unk230();
    virtual void Unk231();
    virtual void Unk232();
    virtual void Unk233();
    virtual void Unk234();
    virtual void Unk235();
    virtual void Unk236();
    virtual void Unk237();
    virtual void Unk238();
    virtual void Unk239();
    virtual void Unk240();
    virtual void Unk241();
    virtual void Unk242();
    virtual void Unk243();
    virtual void Unk244();
    virtual void Unk245();
    virtual void Unk246();
    virtual void Unk247();
    virtual void Unk248();
    virtual void Unk249();
    virtual void Unk250();
    virtual void Unk251();
    virtual void Unk252();
    virtual void Unk253();
    virtual void Unk254();
    virtual void Unk255();
    virtual void Unk256();  // called before the actor uses a weapon
};

// Makes an actor use a weapon on a target.
void Actor_InitiateUseWeaponPackage(Actor* actor, TESForm* weapon, TESObjectREFR* target, TESForm* ammo, int32_t count, void* unk,
                   bool flag1, bool flag2, bool flag3, bool flag4);

// src: STRING "UseWeapon" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Makes the calling actor use a weapon on a target with the parsed options.
bool Cmd_UseWeapon_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                           TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                           ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t flag1 = 1;
    TESForm* weapon = NULL;
    TESObjectREFR* target = NULL;
    TESForm* ammo = NULL;
    int32_t count = 0;
    int32_t flag2 = 1;
    int32_t flag3 = 0;
    int32_t flag4 = 0;
    void* unk = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &weapon,
                       &target, &ammo, &count, &flag1, &flag2, &flag3, &flag4, &unk)) {
        return false;
    }
    if (refObject) {
        Actor* actor = AsActor(refObject);
        if (actor) {
            reinterpret_cast<ActorVirtuals256*>(actor)->Unk256();
            Actor_InitiateUseWeaponPackage(actor, weapon, target, ammo, count, unk, flag1 != 0, flag2 != 0, flag3 != 0, flag4 != 0);
        }
    }
    return true;
}
}   // namespace ns_Script_UseWeaponFunction

// @f4 0x140505ec0
namespace ns_Script_IsOverEncumberedFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// The IsOverEncumbered condition, evaluated into result.
bool Script_IsOverEncumberedConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsOverEncumbered" (help "Is the actor overencumbered?"), opcode 0x1301; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Evaluates IsOverEncumbered on the calling reference and, when console echo is on, prints the result.
bool Cmd_IsOverEncumbered_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                  TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                  ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    Script_IsOverEncumberedConditionFunction(params, NULL, NULL, result);
    if (Script_m_bSystemOutput) {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("IsOverEncumbered >> %0.0f", result);
    }
    return true;
}
}   // namespace ns_Script_IsOverEncumberedFunction

// @f4 0x140505f40
namespace ns_Script_WouldBeStealingFunction {
// The 8-byte handle filled by the first call.  src: reasoned name
struct Handle {
    void* pointer;   // +0x00
};

// The larger result block.  src: reasoned name
struct ResultBlock {
    char bytes[0x70];
};

bool Script_ParseParameters(void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, void* a7, Handle* handle);
void ConditionCheckParams_ctor_TESObjectREFR(ResultBlock* result, void* source);
bool Script_WouldBeStealingConditionFunction(ResultBlock* result, void* pointer, uint32_t flags, void* extra);

// Runs the authenticated request and hands the result to the sink.  src: reasoned name
bool Script_WouldBeStealingFunction(void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, void* a7, void* a8)
{
    Handle handle;
    handle.pointer = NULL;

    if (Script_ParseParameters(a1, a2, a8, a3, a4, a5, a6, &handle)) {
        ResultBlock result;
        ConditionCheckParams_ctor_TESObjectREFR(&result, a3);
        return Script_WouldBeStealingConditionFunction(&result, handle.pointer, 0, a7);
    }

    return true;
}
}   // namespace ns_Script_WouldBeStealingFunction

// @f4 0x140505fe0
namespace ns_Script_EvaluateSpellConditionsFunction {
class Arg2;

class Arg2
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
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual unsigned __int64 V125();
};

void MagicTarget_EvaluateSpellConditions(unsigned __int64);

unsigned char Script_EvaluateSpellConditionsFunction(void*, void*, Arg2* apArg2)
{
	unsigned __int64 r0 = apArg2->V125();
	unsigned __int64 v0 = r0;
	if (v0)
	{
	MagicTarget_EvaluateSpellConditions(v0);
	}
	return 1;
}
}   // namespace ns_Script_EvaluateSpellConditionsFunction

// @f4 0x140506010
namespace ns_Script_SendSherlockDebugPage {
// Always true (a trivial override).
bool Script_SendSherlockDebugPage()
{
    return true;
}
}   // namespace ns_Script_SendSherlockDebugPage

// @f4 0x140506020
namespace ns_Script_PlaceLocationMarkerFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

class PlayerCharacter;

extern PlayerCharacter* pPlayer_2;  // the player

// A position in the world.
struct PlaceLocationMarkerPoint {
    float x;  // 00
    float y;  // 04
    float z;  // 08
};

// One of the ten marker kinds the command can place (16 bytes each).
struct PlaceLocationMarkerKind {
    void* unk00;  // 00
    void* unk08;  // 08
};

extern PlaceLocationMarkerKind BSTestObjects_pColorA[];  // the marker kinds, indexed by kind % 10

// Places a location marker at a position with an optional name.
void TESObjectCELL_AddLocationMarker(void* markers, const PlaceLocationMarkerPoint* position, const char* name,
                   const PlaceLocationMarkerKind* kind);

// src: STRING "PlaceLocationMarker" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Places a location marker of one of ten kinds at the given position, named by the optional text, in the player's
// marker list (+0xB8) when the player has one.
bool Cmd_PlaceLocationMarker_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                     TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                     ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char name[512] = "";
    uint32_t kind = 0;
    float x;
    float y;
    float z;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &x, &y, &z,
                       name, &kind)) {
        return false;
    }
    void* markers = *reinterpret_cast<void**>(reinterpret_cast<char*>(pPlayer_2) + 0xB8);
    if (markers) {
        PlaceLocationMarkerPoint position;
        position.x = x;
        position.y = y;
        position.z = z;
        if (strlen(name)) {
            TESObjectCELL_AddLocationMarker(markers, &position, name, &BSTestObjects_pColorA[kind % 10]);
        } else {
            TESObjectCELL_AddLocationMarker(markers, &position, NULL, &BSTestObjects_pColorA[kind % 10]);
        }
    }
    return true;
}
}   // namespace ns_Script_PlaceLocationMarkerFunction

// @f4 0x1405061b0
namespace ns_Script_ClearLocationMarkersFunction {
uint64_t TESObjectCELL_ClearLocationMarkers(uint64_t);

extern uint64_t pPlayer_2;

uint8_t Script_ClearLocationMarkersFunction()
{
    const uint64_t value1 = pPlayer_2;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0xb8);
    if (value2 == 0) {
        return 1;
    }
    TESObjectCELL_ClearLocationMarkers(value2);
    return 1;
}
}   // namespace ns_Script_ClearLocationMarkersFunction

// @f4 0x140506360
namespace ns_Script_ExistsFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The Exists condition, evaluated into result with the parsed arguments as its parameters.
bool Script_ExistsConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "Exists" (reference function), opcode 0x119e; this is the command's execute function, named the way
// the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (ObjectReferenceID) and evaluates Exists on the calling reference with them.
bool Cmd_Exists_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                        TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                        uint32_t& offset)
{
    TESObjectREFR* first = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_ExistsConditionFunction(params, first, NULL, result);
}
}   // namespace ns_Script_ExistsFunction

// @f4 0x140506400
namespace ns_Script_DoesNotExistFunction {
struct CallFrame { uintptr_t storage[14]; };
void ConditionCheckParams_ctor_TESObjectREFR(CallFrame* control, const void* input);
uintptr_t Script_DoesNotExistConditionFunction(CallFrame* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t Script_DoesNotExistFunction(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame control;
    ConditionCheckParams_ctor_TESObjectREFR(&control, input);
    return Script_DoesNotExistConditionFunction(&control, 0, 0, extra);
}
}   // namespace ns_Script_DoesNotExistFunction

// @f4 0x140506440
namespace ns_Script_GetGroupMemberCountFunction {
struct CallFrame { uintptr_t storage[14]; };
void ConditionCheckParams_ctor_TESObjectREFR(CallFrame* control, const void* input);
uintptr_t Script_GetGroupMemberCountConditionFunction(CallFrame* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t Script_GetGroupMemberCountFunction(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame control;
    ConditionCheckParams_ctor_TESObjectREFR(&control, input);
    return Script_GetGroupMemberCountConditionFunction(&control, 0, 0, extra);
}
}   // namespace ns_Script_GetGroupMemberCountFunction

// @f4 0x140506480
namespace ns_Script_GetGroupTargetCountFunction {
struct CallFrame { uintptr_t storage[14]; };
void ConditionCheckParams_ctor_TESObjectREFR(CallFrame* control, const void* input);
uintptr_t Script_GetGroupTargetCountConditionFunction(CallFrame* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t Script_GetGroupTargetCountFunction(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame control;
    ConditionCheckParams_ctor_TESObjectREFR(&control, input);
    return Script_GetGroupTargetCountConditionFunction(&control, 0, 0, extra);
}
}   // namespace ns_Script_GetGroupTargetCountFunction

// @f4 0x1405064c0
namespace ns_Script_SetObjectiveCompletedFunction {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: BGSQuestObjective
class BGSQuestObjective {
public:
    // whether the objective is shown in the Pip-Boy in this state
    static bool IsDisplayedState(uint8_t state) { return state == 1 || state == 3 || state == 5; }
    static bool IsCompletedState(uint8_t state) { return state == 2 || state == 3 || state == 4 || state == 5; }

    void SetState(int32_t state);  // sets the objective state

    uint8_t pad00[0x1f];
    uint8_t m_state;                    // 1f
};

// stand-in: TESQuest
class TESQuest {
public:
    BGSQuestObjective* TESQuest_GetObjective(uint32_t index);   // the objective with this index
    bool IsCompleted() const { return (m_flags >> 1) & 1; }

    uint8_t pad00[0xf4];
    uint16_t m_flags;                   // f4
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetObjectiveCompleted)
bool Cmd_SetObjectiveCompleted_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESQuest* quest;
    uint32_t index;
    int32_t completed;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &quest,
            &index, &completed))
        return false;
    if (quest) {
        BGSQuestObjective* objective = quest->TESQuest_GetObjective(index);
        if (objective && !quest->IsCompleted()) {
            const uint8_t state = objective->m_state;
            if (completed) {
                if (!BGSQuestObjective::IsCompletedState(state))
                    objective->SetState(BGSQuestObjective::IsDisplayedState(state) ? 3 : 2);
            } else if (BGSQuestObjective::IsCompletedState(state)) {
                objective->SetState(BGSQuestObjective::IsDisplayedState(state) ? 1 : 0);
            }
        }
    }
    return true;
}
}   // namespace ns_Script_SetObjectiveCompletedFunction

// @f4 0x1405065b0
namespace ns_Script_SetObjectiveDisplayedFunction {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: BGSQuestObjective (only the state is used here)
struct BGSQuestObjective {
    bool IsDisplayed() const { return m_state == 1 || m_state == 3 || m_state == 5; }
    bool IsCompleted() const { return m_state >= 2 && m_state <= 5; }
    void SetState(uint32_t state);    // changes the objective state

    uint8_t pad00[0x1f];
    uint8_t m_state;                    // 1f
};

// stand-in: TESQuest
class TESQuest {
public:
    BGSQuestObjective* TESQuest_GetObjective(int32_t index);   // the objective with this index, or null
    bool IsStopping() const { return (m_flagsF4 >> 1) & 1; }

    uint8_t pad00[0xf4];
    uint16_t m_flagsF4;                 // f4
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetObjectiveDisplayed)
bool Cmd_SetObjectiveDisplayed_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESQuest* quest;
    int32_t index;
    int32_t displayed;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &quest, &index,
            &displayed))
        return false;
    if (quest) {
        BGSQuestObjective* objective = quest->TESQuest_GetObjective(index);
        if (objective && !quest->IsStopping()) {
            if (displayed) {
                if (!objective->IsDisplayed())
                    objective->SetState(1);
            } else {
                objective->SetState(0);
            }
        }
    }
    return true;
}
}   // namespace ns_Script_SetObjectiveDisplayedFunction

// @f4 0x140506680
namespace ns_Script_SetObjectiveFailedFunction {
enum SCRIPT_PARAM_TYPE {
    SCRIPT_PARAM_INVALID = -1
};

struct SCRIPT_PARAMETER {
    const char* pParamName;
    SCRIPT_PARAM_TYPE eParamType;
    bool bOptional;
};

class TESObjectREFR;
class ScriptLocals;
class TESQuest;
class BGSBaseAlias;
class BGSQuestInstanceText;
class BGSLocation;
class TESGlobal;

enum QUEST_OBJECTIVE_STATE {
    QOS_DORMANT = 0,
    QOS_DISPLAYED = 1,
    QOS_COMPLETED = 2,
    QOS_COMPLETED_DISPLAYED = 3,
    QOS_FAILED = 4,
    QOS_FAILED_DISPLAYED = 5
};

class BGSQuestObjective {
public:
    void SetState(QUEST_OBJECTIVE_STATE aeNewState);
    bool IsDisplayed() const {
        return cState == QOS_DISPLAYED || cState == QOS_COMPLETED_DISPLAYED || cState == QOS_FAILED_DISPLAYED;
    }
    bool IsCompleted() const {
        return cState == QOS_COMPLETED || cState == QOS_COMPLETED_DISPLAYED;
    }
    bool IsFailed() const {
        return cState == QOS_FAILED || cState == QOS_FAILED_DISPLAYED;
    }

    BSFixedString DisplayText;
    TESQuest* pOwnerQuest;
    void* Targets;
    uint32_t uiFlags;
    uint16_t usIndex;
    uint8_t bInitialized;
    uint8_t cState;
};

class BGSStoryManagerTreeForm : public TESForm {
public:
    uint32_t uiLastVisitorID;
};

class TESFullName : public BaseFormComponent {
public:
    BSFixedString fullName;
};

struct QUEST_DATA {
    float fQuestDelayTime;
    uint16_t flags;
    int8_t cPriority;
    uint8_t cType;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

struct QuestMapBlock {
    void* pVtableOrAllocator;
    void* pEntries;
    uint32_t uiCapacity;
    uint32_t uiFreeCount;
    uint32_t uiLastFree;
    uint32_t uiSize;
    void* pSentinel;
    void* pTableTail;
};

class TESQuest : public BGSStoryManagerTreeForm {
public:
    BGSQuestObjective* GetObjective(unsigned int auiIndex);
    bool IsCompleted() const { return ((data.flags >> 1) & 1) != 0; }

    TESFullName fullName;
    BSTArray<BGSQuestInstanceText*> InstanceDataA;
    uint32_t uiCurrentInstanceID;
    BSTArray<void*> FileOffsetA;
    BSTArray<BGSBaseAlias*> pAliasesA;
    QuestMapBlock pAliasedLocMap;
    BSTArray<void*> hAliasedHandlesA;
    uint64_t AliasAccessLock;
    BGSLocation* pNonDormantLocation;
    TESGlobal* pQuestCompleteXPGlobal;
    BSFixedString cSWFFile;
    QUEST_DATA data;
};

class Script : public TESForm {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
        unsigned int& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
        Script* apScript, ScriptLocals* apScriptLocals, ...);

    static bool SetObjectiveFailedFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
        TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals,
        float& afReturnValue, unsigned int& auiOffset);
};

// src: PC_PDB_2019 0x140506680
bool Script::SetObjectiveFailedFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
    TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals,
    float& afReturnValue, unsigned int& auiOffset)
{
    TESQuest* pquest;
    unsigned int iindex;
    int ival;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pquest, &iindex, &ival)) {
        return false;
    }

    if (pquest) {
        BGSQuestObjective* pObjective = pquest->GetObjective(iindex);
        if (pObjective && !pquest->IsCompleted()) {
            if (ival) {
                if (!pObjective->IsCompleted() && !pObjective->IsFailed()) {
                    pObjective->SetState(pObjective->IsDisplayed() ? QOS_FAILED_DISPLAYED : QOS_FAILED);
                }
            } else {
                pObjective->SetState(QOS_DORMANT);
            }
        }
    }
    return true;
}
}   // namespace ns_Script_SetObjectiveFailedFunction

// @f4 0x140506750
namespace ns_Script_GetObjectiveFailedFunction {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: BGSQuestObjective (only the state is used here)
struct BGSQuestObjective {
    bool IsDisplayed() const { return m_state == 1 || m_state == 3 || m_state == 5; }
    bool IsFailed() const { return m_state == 4 || m_state == 5; }

    uint8_t pad00[0x1f];
    uint8_t m_state;                    // 1f
};

// stand-in: TESQuest
class TESQuest {
public:
    BGSQuestObjective* TESQuest_GetObjective(int32_t index);   // the objective with this index, or null
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetObjectiveFailed)
bool Cmd_GetObjectiveFailed_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESQuest* quest;
    int32_t index;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &quest, &index))
        return false;
    if (quest) {
        BGSQuestObjective* objective = quest->TESQuest_GetObjective(index);
        if (objective) {
            result = objective->IsFailed() ? 1.0f : 0.0f;
            if (Script_m_bSystemOutput)
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetObjectiveFailed >> %0.2f", result);
        }
    }
    return true;
}
}   // namespace ns_Script_GetObjectiveFailedFunction

// @f4 0x140506820
namespace ns_Script_GetObjectiveCompletedFunction {
struct Quest;
struct Script;
struct ScriptReference;
struct ScriptEventList;
struct ScriptParameters;
struct ScriptLog;

struct Objective
{
    const char* text;
    Quest* quest;
    void* targets;
    uint32_t index;
    uint16_t flags;
    uint8_t targetCount;
    uint8_t state;
};

extern __declspec(thread) bool Script_m_bSystemOutput;
extern ScriptLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

bool Script_ParseParameters(const ScriptParameters*, const char*, uint32_t*, ScriptReference*, ScriptReference*, Script*, ScriptEventList*, Quest**, uint32_t*);
Objective* TESQuest_GetObjective(Quest*, uint32_t);
void ConsoleLog_PrintLine(ScriptLog*, const char*, ...);

bool Script_GetObjectiveCompletedFunction(const ScriptParameters* parameters, const char* arguments,
                  ScriptReference* reference, ScriptReference* callingReference,
                  Script* script, ScriptEventList* events, float* result, uint32_t* offset)
{
    uint32_t objectiveIndex;
    Quest* quest;
    if (!Script_ParseParameters(parameters, arguments, offset, reference, callingReference, script, events, &quest, &objectiveIndex))
        return false;

    if (quest)
    {
        Objective* objective = TESQuest_GetObjective(quest, objectiveIndex);
        if (objective)
        {
            const float completed = objective->state >= 2 && objective->state <= 3 ? 1.0f : 0.0f;
            *result = completed;
            if (Script_m_bSystemOutput)
                ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "GetObjectiveCompleted >> %0.2f", completed);
        }
    }
    return true;
}
}   // namespace ns_Script_GetObjectiveCompletedFunction

// @f4 0x1405068f0
namespace ns_Script_GetObjectiveDisplayedFunction {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: BGSQuestObjective (only the state is used here)
struct BGSQuestObjective {
    bool IsDisplayed() const { return m_state == 1 || m_state == 3 || m_state == 5; }
    bool IsFailed() const { return m_state == 4 || m_state == 5; }

    uint8_t pad00[0x1f];
    uint8_t m_state;                    // 1f
};

// stand-in: TESQuest
class TESQuest {
public:
    BGSQuestObjective* TESQuest_GetObjective(int32_t index);   // the objective with this index, or null
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetObjectiveDisplayed)
bool Cmd_GetObjectiveDisplayed_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESQuest* quest;
    int32_t index;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &quest, &index))
        return false;
    if (quest) {
        BGSQuestObjective* objective = quest->TESQuest_GetObjective(index);
        if (objective) {
            result = objective->IsDisplayed() ? 1.0f : 0.0f;
            if (Script_m_bSystemOutput)
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetObjectiveDisplayed >> %0.2f", result);
        }
    }
    return true;
}
}   // namespace ns_Script_GetObjectiveDisplayedFunction

// @f4 0x1405069d0
namespace ns_Script_GetPlantedExplosiveFunction {
struct CallFrame { uintptr_t storage[14]; };
void ConditionCheckParams_ctor_TESObjectREFR(CallFrame* control, const void* input);
uintptr_t Script_GetPlantedExplosiveConditionFunction(CallFrame* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t Script_GetPlantedExplosiveFunction(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame control;
    ConditionCheckParams_ctor_TESObjectREFR(&control, input);
    return Script_GetPlantedExplosiveConditionFunction(&control, 0, 0, extra);
}
}   // namespace ns_Script_GetPlantedExplosiveFunction

// @f4 0x140506a10
namespace ns_Script_CompleteAllObjectivesFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class TESQuest {
public:
    void SetAllObjectivesComplete();  // completes all of its objectives
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "CompleteAllObjectives" (help "Complete all of a quest's objectives"), opcode 0x11ac; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Reads its quest argument and, when one is given, completes all of its objectives.
bool Cmd_CompleteAllObjectives_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                       TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                       ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESQuest* quest = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &quest)) {
        return false;
    }
    if (quest) {
        quest->SetAllObjectivesComplete();
    }
    return true;
}
}   // namespace ns_Script_CompleteAllObjectivesFunction

// @f4 0x140506a80
namespace ns_Script_FailAllObjectivesFunction {
bool Script_ParseParameters(
    const void* paramInfo,
    const void* scriptData,
    void* opcodeOffsetPtr,
    void* thisObj,
    void* containingObj,
    void* scriptObj,
    void* locals,
    void** refOut);
void TESQuest_SetAllObjectivesFailed(void* obj);

// Evaluates script command parameters and releases any resolved reference wrapper.  // src: reasoned
bool Script_FailAllObjectivesFunction(
    const void* paramInfo,
    const void* scriptData,
    void* thisObj,
    void* containingObj,
    void* scriptObj,
    void* locals,
    void* /* result */,
    void* opcodeOffsetPtr) {
    void* resolvedRef = nullptr;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffsetPtr, thisObj, containingObj, scriptObj, locals, &resolvedRef)) {
        return false;
    }
    if (resolvedRef) {
        TESQuest_SetAllObjectivesFailed(resolvedRef);
    }
    return true;
}
}   // namespace ns_Script_FailAllObjectivesFunction

// @f4 0x140506af0
namespace ns_Script_GetIsObjectTypeFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetIsObjectType condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetIsObjectTypeConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetIsObjectType" (reference function), opcode 0x11b0; this is the command's execute function, named
// the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Form Type) and evaluates GetIsObjectType on the calling reference with them.
bool Cmd_GetIsObjectType_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                 TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                 ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint8_t first = 0;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_GetIsObjectTypeConditionFunction(params, reinterpret_cast<void*>(static_cast<uintptr_t>(first)), NULL, result);
}
}   // namespace ns_Script_GetIsObjectTypeFunction

// @f4 0x140506b80
namespace ns_Script_TriggerScreenBlood {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// Starts the screen blood effect: count splatters (capped by the free slots); a value of 0 or less
// uses the configured default.
void ScreenSplatter_Activate(uint32_t count, float value, void* extra);

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "TriggerScreenBlood" (short name "tsb", help "Trigger screen blood"), opcode 0x1202; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Shows the given number of screen blood splatters with the default settings.
bool Cmd_TriggerScreenBlood_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                    TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                    ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t count = 0;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &count)) {
        return false;
    }
    ScreenSplatter_Activate(count, 0.0f, NULL);
    return true;
}
}   // namespace ns_Script_TriggerScreenBlood

// @f4 0x140506bf0
namespace ns_Script_SetAudioMultiThreading {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// src: reasoned name. The audio system manager; only its multithreading switches are used here.
class BSAudioManager {
public:
    void ResumeAudioThread();  // turns audio multithreading on
    void SuspendAudioThread();  // turns audio multithreading off
};

BSAudioManager* BSAudioManager_QInstance();  // the audio manager

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetAudioMultithreading" (short name "SAM"), opcode 0x11af; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Turns audio multithreading on (nonzero) or off (zero).
bool Cmd_SetAudioMultithreading_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                        TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                        ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t enable;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &enable)) {
        return false;
    }
    if (enable) {
        BSAudioManager_QInstance()->ResumeAudioThread();
    } else {
        BSAudioManager_QInstance()->SuspendAudioThread();
    }
    return true;
}
}   // namespace ns_Script_SetAudioMultiThreading

// @f4 0x140506c70
namespace ns_Script_ShowWarningFunction {
// Always true (a trivial override).
bool Script_ShowWarningFunction()
{
    return true;
}
}   // namespace ns_Script_ShowWarningFunction

// @f4 0x140506c80
namespace ns_Script_TriggerEnterFunction {
struct ScriptParameter;
struct TESObjectREFR;
struct Script;
struct ScriptEventList;
struct TESForm;

bool Script_ParseParameters(const ScriptParameter* parameters, const uint8_t* bytecode,
    uint32_t* opcodeOffset, TESObjectREFR* callingReference, TESObjectREFR* containingReference,
    Script* script, ScriptEventList* eventList, ...);

bool Script_TriggerEnterFunction(const ScriptParameter* parameters, const uint8_t* bytecode,
    TESObjectREFR* callingReference, TESObjectREFR* containingReference, Script* script,
    ScriptEventList* eventList, double* result, uint32_t* opcodeOffset)
{
    TESForm* form = 0;
    return Script_ParseParameters(parameters, bytecode, opcodeOffset, callingReference,
        containingReference, script, eventList, &form) ? true : false;
}
}   // namespace ns_Script_TriggerEnterFunction

// @f4 0x140506ce0
namespace ns_Script_MarkForDeleteFunction {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESFile;

extern MemoryManager MemoryManager_Instance_cbuffer;     // the heap
extern int32_t MemoryManager_Instance_uiinitFence;           // the heap's init state (2 = ready)
void MemoryManager_UpdateInitState(MemoryManager* heap, int32_t* state);   // initialises the heap once

// the heap singleton, set up on first use
__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// stand-in: BSSimpleList (a singly linked list whose head node is stored inline)
template <class T>
class BSSimpleList {
public:
    struct Node {
        Node(T item) : m_item(item), m_next(0) {}
        void* operator new(size_t, void* where) { return where; }
        void operator delete(void*, void*) {}
        void operator delete(void*) {}

        T m_item;                       // 00
        Node* m_next;                   // 08
    };

    void PushFront(T item)
    {
        if (m_head.m_item) {
            Node* node = new Node(m_head.m_item);
            node->m_next = m_head.m_next;
            m_head.m_next = node;
        }
        m_head.m_item = item;
    }

    Node m_head;                        // 00
};

// stand-in: TESForm
class TESForm {
public:
    virtual void vf000(); virtual void vf008(); virtual void vf010(); virtual void vf018();
    virtual void vf020(); virtual void vf028(); virtual void vf030(); virtual void vf038();
    virtual void vf040(); virtual void vf048(); virtual void vf050(); virtual void vf058();
    virtual void vf060(); virtual void vf068(); virtual void vf070(); virtual void vf078();
    virtual void vf080(); virtual void vf088(); virtual void vf090(); virtual void vf098();
    virtual void vf0A0(); virtual void vf0A8(); virtual void vf0B0(); virtual void vf0B8();
    virtual void vf0C0(); virtual void vf0C8(); virtual void vf0D0(); virtual void vf0D8();
    virtual void vf0E0(); virtual void vf0E8(); virtual void vf0F0(); virtual void vf0F8();
    virtual void vf100(); virtual void vf108(); virtual void vf110(); virtual void vf118();
    virtual void vf120(); virtual void vf128(); virtual void vf130(); virtual void vf138();
    virtual void SetDelete(bool deleted);

    bool IsDeleted() const { return (m_formFlags >> 5) & 1; }
    TESFile* GetFile(int32_t index);    // the file that defines the form (0 = the first)

    uint8_t pad08[0x10 - 0x08];
    uint32_t m_formFlags;               // 10
};

// stand-in: TESObjectREFR
class TESObjectREFR : public TESForm {
public:
    bool GetRefPersists();               // whether the reference is persistent
};

void SetReferenceWantsDelete(TESObjectREFR* ref, bool wantsDelete);

extern TESObjectREFR* pPlayer_2;    // the player
extern BSSimpleList<TESObjectREFR*> Script_ReferencesToDelete;  // references created at runtime that wait to be deleted

// src: string in the executable (console command table: MarkForDelete)
bool Cmd_MarkForDelete_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    if (thisObj && !thisObj->IsDeleted() && thisObj != pPlayer_2) {
        thisObj->SetDelete(true);
        if (!thisObj->GetFile(0) && !thisObj->GetRefPersists()) {
            SetReferenceWantsDelete(thisObj, true);
            if (Script_ReferencesToDelete.m_head.m_item) {
                BSSimpleList<TESObjectREFR*>::Node* node = new (GetMemoryManager().Allocate(sizeof(BSSimpleList<TESObjectREFR*>::Node), 0, false)) BSSimpleList<TESObjectREFR*>::Node(Script_ReferencesToDelete.m_head.m_item);
                node->m_next = Script_ReferencesToDelete.m_head.m_next;
                Script_ReferencesToDelete.m_head.m_next = node;
            }
            Script_ReferencesToDelete.m_head.m_item = thisObj;
        }
    }
    return true;
}
}   // namespace ns_Script_MarkForDeleteFunction

// @f4 0x140506dd0
namespace ns_Script_PipboyRadio {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

void RadioManager_EnablePlayerRadio(bool enable, bool unk);      // turns the Pip-Boy radio on or off
void RadioManager_TunePlayerRadio(float frequency, bool unk);  // tunes the Pip-Boy radio

// src: STRING "PipboyRadio" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Turns the Pip-Boy radio on ("enable"/"on") or off ("disable"/"off"), or tunes it to the given frequency (a positive
// number, or else an unsigned station number).
bool Cmd_PipboyRadio_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                             TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                             ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char command[512];
    float unused = -1.0f;
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, command, &unused)) {
        if (!_stricmp("enable", command) || !_stricmp("on", command)) {
            RadioManager_EnablePlayerRadio(true, true);
            return true;
        }
        if (!_stricmp("disable", command) || !_stricmp("off", command)) {
            RadioManager_EnablePlayerRadio(false, true);
            return true;
        }
        float frequency = static_cast<float>(atof(command));
        if (!(frequency > 0.0f)) {
            const uint32_t station = atoi(command);
            if (!station) {
                return true;
            }
            frequency = static_cast<float>(station);
        }
        RadioManager_TunePlayerRadio(frequency, false);
        return true;
    }
    return false;
}
}   // namespace ns_Script_PipboyRadio

// @f4 0x140506f10
namespace ns_Script_SetNPCRadio {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESForm;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetNPCRadio)
bool Cmd_SetNPCRadio_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESForm* radio = 0;
    uint32_t enable = 0;
    if (Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &enable, &radio)) {
        Actor* actor = thisObj ? thisObj->AsActor() : 0;
        if (actor && radio)
            return true;
    }
    return false;
}
}   // namespace ns_Script_SetNPCRadio

// @f4 0x140506fb0
namespace ns_Script_SetBroadcastState {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetBroadcastState", opcode 0x11d4; this is the command's execute function, named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Reads its Integer argument; this build does nothing further with it.
bool Cmd_SetBroadcastState_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t broadcastState = 0;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &broadcastState)) {
        return false;
    }
    return true;
}
}   // namespace ns_Script_SetBroadcastState

// @f4 0x140507010
namespace ns_Script_GetBroadcastState {
// Always true (a trivial override).
bool Script_GetBroadcastState()
{
    return true;
}
}   // namespace ns_Script_GetBroadcastState

// @f4 0x140507020
namespace ns_Script_StartRadioConversation {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESTopic;

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "StartRadioConversation", opcode 0x11d5; this is the command's execute function, named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Reads its optional Topic argument; this build does nothing further with it.
bool Cmd_StartRadioConversation_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                        TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                        ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESTopic* topic = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &topic)) {
        return false;
    }
    return true;
}
}   // namespace ns_Script_StartRadioConversation

// @f4 0x140507080
namespace ns_Script_ForceRadioStationUpdateFunction {
// Always true (a trivial override).
bool Script_ForceRadioStationUpdateFunction()
{
    return true;
}
}   // namespace ns_Script_ForceRadioStationUpdateFunction

// @f4 0x140507090
namespace ns_Script_ExitGame {
struct Script_ExitGame_State
{
    uint8_t unk00[0x30];
    float   scale; // 0x30
};

extern Script_ExitGame_State* pPlayCredits;

// Reasoned: a console command that resets the global scale to 1.0.
bool Script_ExitGame()
{
    pPlayCredits->scale = 1.0f;
    return true;
}
}   // namespace ns_Script_ExitGame

// @f4 0x1405070b0
namespace ns_Script_GetInZoneFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetInZone condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetInZoneConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetInZone" (reference function), opcode 0x11bd; this is the command's execute function, named the way
// the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (EncounterZone) and evaluates GetInZone on the calling reference with them.
bool Cmd_GetInZone_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                           TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                           uint32_t& offset)
{
    TESForm* first = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_GetInZoneConditionFunction(params, first, NULL, result);
}
}   // namespace ns_Script_GetInZoneFunction

// @f4 0x140507150
namespace ns_Script_GetVelocityFunction {
struct ScriptParameter;
struct Script;
struct ScriptLocals;
struct ObjectReference;

struct ConditionContext
{
    ObjectReference* subject;
    uintptr_t arguments[11];
    uint32_t argumentCount;
    bool hasResult;
};

bool Script_ParseParameters(const ScriptParameter* parameters, const uint8_t* bytecode,
                   uint32_t* offset, ObjectReference* subject, ObjectReference* container,
                   Script* script, ScriptLocals* locals, signed char* axis);
ConditionContext* ConditionCheckParams_ctor_TESObjectREFR(ConditionContext* context, ObjectReference* subject);
bool Script_GetVelocityConditionFunction(ConditionContext* context, intptr_t axis, uint32_t flags, float* result);

bool Script_GetVelocityFunction(const ScriptParameter* parameters, const uint8_t* bytecode,
                   ObjectReference* subject, ObjectReference* container,
                   Script* script, ScriptLocals* locals, float* result, uint32_t* offset)
{
    signed char axis;
    if (!Script_ParseParameters(parameters, bytecode, offset, subject, container, script, locals, &axis))
        return false;

    ConditionContext context;
    ConditionCheckParams_ctor_TESObjectREFR(&context, subject);
    Script_GetVelocityConditionFunction(&context, axis, 0, result);
    return true;
}
}   // namespace ns_Script_GetVelocityFunction

// @f4 0x1405071e0
namespace ns_Script_GetFactionRelationFunction {
struct ScriptParameter;
struct Object;
struct Script;
struct Locals;
struct Temp {
    unsigned __int64 unk00, unk08, unk10, unk18, unk20, unk28, unk30;
    unsigned __int64 unk38, unk40, unk48, unk50, unk58, unk60, unk68;
    void ConditionCheckParams_ctor_TESObjectREFR(Object*);
    bool Script_GetFactionRelationConditionFunction(void*, void*, double&);
};
bool Script_ParseParameters(const ScriptParameter*, const char*, unsigned int*, Object*, Object*, Script*, Locals*, ...);
bool Script_GetFactionRelationFunction(const ScriptParameter* parameters, const char* data, Object* object,
                   Object* container, Script* script, Locals* locals,
                   double& result, unsigned int& offset)
{
    void* value = 0;
    if (!Script_ParseParameters(parameters, data, &offset, object, container, script, locals, &value))
        return false;
    if (object && value) {
        Temp temp;
        temp.ConditionCheckParams_ctor_TESObjectREFR(object);
        return temp.Script_GetFactionRelationConditionFunction(value, 0, result);
    }
    return true;
}
}   // namespace ns_Script_GetFactionRelationFunction

// @f4 0x140507290
namespace ns_Script_IsLastPlayedIdleFunction {
struct ScriptParameter;
struct Object;
struct Script;
struct Locals;
struct Temp {
    unsigned __int64 unk00, unk08, unk10, unk18, unk20, unk28, unk30;
    unsigned __int64 unk38, unk40, unk48, unk50, unk58, unk60, unk68;
    void ConditionCheckParams_ctor_TESObjectREFR(Object*);
    bool Script_IsLastPlayedIdleConditionFunction(void*, void*, double&);
};
bool Script_ParseParameters(const ScriptParameter*, const char*, unsigned int*, Object*, Object*, Script*, Locals*, ...);
bool Script_IsLastPlayedIdleFunction(const ScriptParameter* parameters, const char* data, Object* object,
                   Object* container, Script* script, Locals* locals,
                   double& result, unsigned int& offset)
{
    void* value = 0;
    if (!Script_ParseParameters(parameters, data, &offset, object, container, script, locals, &value))
        return false;
    if (object && value) {
        Temp temp;
        temp.ConditionCheckParams_ctor_TESObjectREFR(object);
        return temp.Script_IsLastPlayedIdleConditionFunction(value, 0, result);
    }
    return true;
}
}   // namespace ns_Script_IsLastPlayedIdleFunction

// @f4 0x140507340
namespace ns_Script_SetPlayerTeammateFunction {
struct ScriptParameter;
struct Script;
struct ScriptLocals;
struct Actor;

struct ObjectReference
{
    uint8_t formHeader[0x1a];
    uint8_t formType;
};

bool Script_ParseParameters(const ScriptParameter* parameters, const void* bytecode,
                  uint32_t* opcodeOffset, ObjectReference* subject,
                  ObjectReference* container, Script* script, ScriptLocals* locals, ...);
void Actor_SetPlayerTeammate(Actor* actor, bool enable, bool update, uint32_t flags);

bool Script_SetPlayerTeammateFunction(const ScriptParameter* parameters, const void* bytecode,
                   ObjectReference* subject, ObjectReference* container,
                   Script* script, ScriptLocals* locals, double* result, uint32_t* opcodeOffset)
{
    uint32_t enable = 0;
    const bool parsed = Script_ParseParameters(parameters, bytecode, opcodeOffset, subject,
                                    container, script, locals, &enable);
    if (!parsed)
        return parsed;

    if (!subject)
        return true;
    Actor* actor = subject->formType == 0x41 ? reinterpret_cast<Actor*>(subject) : 0;
    if (actor)
        Actor_SetPlayerTeammate(actor, enable != 0, true, 0);
    return true;
}
}   // namespace ns_Script_SetPlayerTeammateFunction

// @f4 0x1405073e0
namespace ns_Script_GetPlayerTeammateFunction {
struct CallFrame { uintptr_t storage[14]; };
void ConditionCheckParams_ctor_TESObjectREFR(CallFrame* control, const void* input);
uintptr_t Script_GetPlayerTeammateConditionFunction(CallFrame* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t Script_GetPlayerTeammateFunction(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame control;
    ConditionCheckParams_ctor_TESObjectREFR(&control, input);
    return Script_GetPlayerTeammateConditionFunction(&control, 0, 0, extra);
}
}   // namespace ns_Script_GetPlayerTeammateFunction

// @f4 0x140507420
namespace ns_Script_GetPlayerTeammateCountFunction {
struct CallFrame { uintptr_t storage[14]; };
void ConditionCheckParams_ctor_TESObjectREFR(CallFrame* control, const void* input);
uintptr_t Script_GetPlayerTeammateCountConditionFunction(CallFrame* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t Script_GetPlayerTeammateCountFunction(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame control;
    ConditionCheckParams_ctor_TESObjectREFR(&control, input);
    return Script_GetPlayerTeammateCountConditionFunction(&control, 0, 0, extra);
}
}   // namespace ns_Script_GetPlayerTeammateCountFunction

// @f4 0x140507460
namespace ns_Script_OpenActorContainerFunction {
struct Local18;
struct Arg2;

struct Local18
{
	unsigned int u0;
	char pad04[0x4];
};

struct Arg2
{
	char pad00[0x1a];
	unsigned char u1a;
	char pad1b[0x2b5];
	unsigned int u2d0;
};

void Script_ParseParameters(unsigned __int64, unsigned __int64, unsigned __int64, Arg2*, unsigned __int64, unsigned __int64, unsigned __int64, void*);
void ContainerMenu_OpenContainerMenu(Arg2*, unsigned int, unsigned int);

unsigned char Script_OpenActorContainerFunction(unsigned __int64 auiArg0, unsigned __int64 auiArg1, Arg2* apArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, void*, unsigned __int64 auiArg7)
{
	Local18 kLocal18;
	kLocal18.u0 = 0;
	Script_ParseParameters(auiArg0, auiArg1, auiArg7, apArg2, auiArg3, auiArg4, auiArg5, &kLocal18);
	if (apArg2)
	{
	if ((apArg2->u1a == 0x41 ? apArg2 : 0))
	{
	if (((unsigned char)(apArg2->u2d0 >> 0x1a) & 1) || kLocal18.u0)
	{
	ContainerMenu_OpenContainerMenu(apArg2, 3, 0);
	}
	}
	}
	return 1;
}
}   // namespace ns_Script_OpenActorContainerFunction

// @f4 0x1405074f0
namespace ns_Script_ClearFactionPlayerEnemyFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class TESFaction {
public:
    void SetPCAnEnemy(bool playerEnemy, bool markChanged);  // sets or clears the faction's player-enemy flag
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "ClearFactionPlayerEnemyFlag", opcode 0x11c8; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Clears the player-enemy flag of the given faction.
bool Cmd_ClearFactionPlayerEnemyFlag_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                             TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                             ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESFaction* faction = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &faction)) {
        return false;
    }
    if (faction) {
        faction->SetPCAnEnemy(false, true);
    }
    return true;
}
}   // namespace ns_Script_ClearFactionPlayerEnemyFunction

// @f4 0x140507560
namespace ns_Script_ClearActorsFactionsPlayerEnemyFunction {
struct StringData {
    uint8_t unk00[26];
    uint8_t terminator;
};

void Actor_RemoveEnemyFlagFromAllFactions(StringData* string);

bool Script_ClearActorsFactionsPlayerEnemyFunction(void* arg0, void* arg1, StringData* string)
{
    if (string != 0) {
        StringData* target = (string->terminator == 'A') ? string : 0;
        if (target != 0) {
            Actor_RemoveEnemyFlagFromAllFactions(target);
        }
    }
    return true;
}
}   // namespace ns_Script_ClearActorsFactionsPlayerEnemyFunction

// @f4 0x140507590
namespace ns_Script_GetActorCrimePlayerEnemyFunction {
struct CallFrame { uintptr_t storage[14]; };
void ConditionCheckParams_ctor_TESObjectREFR(CallFrame* control, const void* input);
uintptr_t Script_GetActorCrimePlayerEnemyConditionFunction(CallFrame* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t Script_GetActorCrimePlayerEnemyFunction(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame control;
    ConditionCheckParams_ctor_TESObjectREFR(&control, input);
    return Script_GetActorCrimePlayerEnemyConditionFunction(&control, 0, 0, extra);
}
}   // namespace ns_Script_GetActorCrimePlayerEnemyFunction

// @f4 0x1405075d0
namespace ns_Script_GetPlayerGrabbedRefFunction {
struct ScriptParameters;
struct Script;
struct ScriptLocals;
struct ConsoleLogger;

struct ReferenceCounter
{
    virtual void Dispose();
    virtual void DeleteThis();
    long countAndFlags;

    void Release()
    {
        if ((_InterlockedDecrement(&countAndFlags) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct ObjectReference
{
    void* operations;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadFlags;
    uint8_t formType;
    uint8_t formState;
    uint32_t changeFlags;
    ReferenceCounter lifetime;
};

struct ReferenceHandle
{
    uint32_t value;
};

struct PlayerCharacter
{
    ReferenceHandle GrabbedReference() const
    {
        return *reinterpret_cast<const ReferenceHandle*>(reinterpret_cast<const uint8_t*>(this) + 0xb5c);
    }
};

extern PlayerCharacter* pPlayer_2;
extern ConsoleLogger* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern __declspec(thread) bool Script_m_bSystemOutput;

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ReferenceHandle* handle, ObjectReference** reference);
void Script_PutNumericIDInFloat(const uint32_t* formId, uint32_t* result);
void ConsoleLog_PrintLine(ConsoleLogger* logger, const char* format, ...);

bool Script_GetPlayerGrabbedRefFunction(const ScriptParameters* parameters, const uint8_t* bytecode, ObjectReference* subject,
    ObjectReference* container, Script* script, ScriptLocals* locals, uint32_t* result)
{
    *result = 0;
    uint32_t formId = 0;
    ReferenceHandle handle = pPlayer_2->GrabbedReference();
    ObjectReference* grabbed = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&handle, &grabbed);
    ObjectReference* reference = grabbed;
    if (reference)
    {
        formId = reference->formId;
        Script_PutNumericIDInFloat(&formId, result);
    }
    if (Script_m_bSystemOutput)
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "GetPlayerGrabbedRef >> (%08x)", formId);
    if (reference)
        reference->lifetime.Release();
    return true;
}
}   // namespace ns_Script_GetPlayerGrabbedRefFunction

// @f4 0x1405076a0
namespace ns_Script_IsPlayerGrabbedRefFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The IsPlayerGrabbedRef condition, evaluated into result with the parsed arguments as its parameters.
bool Script_IsPlayerGrabbedRefConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsPlayerGrabbedRef", opcode 0x11cf; this is the command's execute function, named the way the modding
// community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (TESObjectREFR) and evaluates IsPlayerGrabbedRef on the calling reference with them.
bool Cmd_IsPlayerGrabbedRef_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                    TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                    ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESObjectREFR* first = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_IsPlayerGrabbedRefConditionFunction(params, first, NULL, result);
}
}   // namespace ns_Script_IsPlayerGrabbedRefFunction

// @f4 0x140507a60
namespace ns_Script_SetRumbleFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

void Rumble_AddDiscreteRumble(uint32_t motor, float strength, float seconds);  // runs one controller rumble motor

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetRumble" (help "Creates rumble in the controller (left motor) (right motor) (duration)"), opcode
// 0x11f9; this is the command's execute function, named the way the modding community names command handlers
// (Cmd_<command>_Execute).
// Runs the left (0) and right (1) rumble motors at the given strengths for the given time.
bool Cmd_SetRumble_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                           TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                           uint32_t& offset)
{
    float left = 0.0f;
    float right = 0.0f;
    float seconds = 0.0f;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &left, &right, &seconds)) {
        return false;
    }
    Rumble_AddDiscreteRumble(0, left, seconds);
    Rumble_AddDiscreteRumble(1, right, seconds);
    return true;
}
}   // namespace ns_Script_SetRumbleFunction

// @f4 0x140507c40
namespace ns_Script_GetDestructionStageFunction {
struct CallFrame { uintptr_t storage[14]; };
void ConditionCheckParams_ctor_TESObjectREFR(CallFrame* control, const void* input);
uintptr_t Script_GetDestructionStageConditionFunction(CallFrame* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t Script_GetDestructionStageFunction(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame control;
    ConditionCheckParams_ctor_TESObjectREFR(&control, input);
    return Script_GetDestructionStageConditionFunction(&control, 0, 0, extra);
}
}   // namespace ns_Script_GetDestructionStageFunction

// @f4 0x140507c80
namespace ns_Script_ClearDestructionFunction {
extern "C" {
    void BGSDestructibleObjectForm_ClearDestruction(void* param1);
}

bool Script_ClearDestructionFunction(void* param1, void* param2, void* param3) {
    BGSDestructibleObjectForm_ClearDestruction(param3);
    return true;
}
}   // namespace ns_Script_ClearDestructionFunction

// @f4 0x140507ca0
namespace ns_Script_GetAggroRadiusViolatedFunction {
struct CallFrame { uintptr_t storage[14]; };
void ConditionCheckParams_ctor_TESObjectREFR(CallFrame* control, const void* input);
uintptr_t Script_GetAggroRadiusViolatedConditionFunction(CallFrame* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t Script_GetAggroRadiusViolatedFunction(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame control;
    ConditionCheckParams_ctor_TESObjectREFR(&control, input);
    return Script_GetAggroRadiusViolatedConditionFunction(&control, 0, 0, extra);
}
}   // namespace ns_Script_GetAggroRadiusViolatedFunction

// @f4 0x140507ce0
namespace ns_Script_GetIsAlignmentFunction {
extern "C" bool Script_ParseParameters(void*, void*, void*, void*, void*, void*, void*, int*);
extern "C" void ConditionCheckParams_ctor_TESObjectREFR(void*, void*);
extern "C" bool Script_GetIsAlignmentConditionFunction(void*, int64_t, int, void*);

// src: reasoned name
bool Script_GetIsAlignmentFunction(void* a, void* b, void* c, void* d,
                   void* e, void* f, void* g, void* h)
{
    int32_t count = 1;
    if (!Script_ParseParameters(a, b, h, c, d, e, f, &count))
        return false;

    char obj[0x68];
    ConditionCheckParams_ctor_TESObjectREFR(obj, c);
    return Script_GetIsAlignmentConditionFunction(obj, count, 0, g);
}
}   // namespace ns_Script_GetIsAlignmentFunction

// @f4 0x140507d70
namespace ns_Script_ResetQuestFunction {
struct CheckedObject
{
	void TESQuest_ResetQuest();

	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	uint64_t unk20;
	uint64_t unk28;
	uint64_t unk30;
	uint64_t unk38;
	uint64_t unk40;
	uint64_t unk48;
	uint64_t unk50;
	uint64_t unk58;
	uint64_t unk60;
	uint64_t unk68;
	uint64_t unk70;
	uint64_t unk78;
	uint64_t unk80;
	uint64_t unk88;
	uint64_t unk90;
	uint64_t unk98;
	uint64_t unkA0;
	uint64_t unkA8;
	uint64_t unkB0;
	uint64_t unkB8;
	uint64_t unkC0;
	uint64_t unkC8;
	uint64_t unkD0;
	uint64_t unkD8;
	uint64_t unkE0;
	uint64_t unkE8;
	uint32_t unkF0;
	uint16_t flags;
};

struct StateManager
{
	void BGSStoryTeller_BeginStartUpQuest(CheckedObject* a_object);
	void BGSStoryTeller_BeginShutDownQuest(CheckedObject* a_object);
};

extern StateManager* BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;

bool Script_ParseParameters(void* a_paramInfo, void* a_scriptData, void* a_opcodeOffset, void* a_thisObj,
                   void* a_containingObj, void* a_scriptObj, void* a_locals, CheckedObject** a_object);

// Parses an object parameter, refreshes it, and notifies the state manager when its current and wanted flags differ.
// src: reasoned
bool ExecuteSyncObjectStateCommand(void* a_paramInfo, void* a_scriptData, void* a_thisObj, void* a_containingObj,
                                   void* a_scriptObj, void* a_locals, void* a_result, void* a_opcodeOffset)
{
	CheckedObject* object = 0;
	if (!Script_ParseParameters(a_paramInfo, a_scriptData, a_opcodeOffset, a_thisObj, a_containingObj, a_scriptObj, a_locals,
	                   &object))
		return false;
	if (object) {
		object->TESQuest_ResetQuest();
		bool wanted = (object->flags & 0x10) != 0;
		bool current = (object->flags & 1) != 0;
		if (current != wanted) {
			if (wanted)
				BSTSingletonSDMBase_pinstanceS_BGSStoryTeller->BGSStoryTeller_BeginStartUpQuest(object);
			else
				BSTSingletonSDMBase_pinstanceS_BGSStoryTeller->BGSStoryTeller_BeginShutDownQuest(object);
		}
	}
	return true;
}
}   // namespace ns_Script_ResetQuestFunction

// @f4 0x140507e20
namespace ns_Script_SetQuestDelayFunction {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: TESQuest (virtuals up to AddChange)
class TESQuest {
public:
    virtual ~TESQuest();
    virtual void vf008(); virtual void vf010(); virtual void vf018(); virtual void vf020();
    virtual void vf028(); virtual void vf030(); virtual void vf038(); virtual void vf040();
    virtual void vf048(); virtual void vf050(); virtual void vf058(); virtual void vf060();
    virtual void AddChange(uint32_t changeFlags);   // 68

    uint8_t pad08[0xf0 - 0x08];
    float m_questDelay;                 // f0
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetQuestDelay)
bool Cmd_SetQuestDelay_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESQuest* quest = 0;
    float delay = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &quest, &delay))
        return false;
    if (quest) {
        quest->m_questDelay = delay;
        quest->AddChange(4);
    }
    return true;
}
}   // namespace ns_Script_SetQuestDelayFunction

// @f4 0x140507ec0
namespace ns_Script_GetThreatRatioFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class Actor;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetThreatRatio condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetThreatRatioConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetThreatRatio" (reference function), opcode 0x11dd; this is the command's execute function, named
// the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Actor) and evaluates GetThreatRatio on the calling reference with them.
bool Cmd_GetThreatRatio_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    Actor* first = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_GetThreatRatioConditionFunction(params, first, NULL, result);
}
}   // namespace ns_Script_GetThreatRatioFunction

// @f4 0x140507f60
namespace ns_Script_MatchFaceGeometryFunction {
struct Localm18;

struct Localm18
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
};

extern unsigned __int64 TaskQueueInterface_pInstance;
unsigned char Script_ParseParameters(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, void*, void*);
void TaskQueueInterface_QueueScriptFunctionCall(unsigned __int64, unsigned int, unsigned __int64, unsigned __int64, unsigned int);

unsigned char Script_MatchFaceGeometryFunction(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, void*, unsigned __int64 auiArg7)
{
	Localm18 kLocalm18;
	kLocalm18.u8 = 0;
	kLocalm18.u0 = 0;
	unsigned char r0 = Script_ParseParameters(auiArg0, auiArg1, auiArg7, auiArg2, auiArg3, auiArg4, auiArg5, &kLocalm18.u8, &kLocalm18);
	if (!(unsigned char)r0)
	{
	return (unsigned char)r0;
	}
	TaskQueueInterface_QueueScriptFunctionCall(TaskQueueInterface_pInstance, 0x11de, auiArg2, kLocalm18.u8, kLocalm18.u0);
	return 1;
}
}   // namespace ns_Script_MatchFaceGeometryFunction

// @f4 0x140507ff0
namespace ns_Script_GetIsUsedItemEquipTypeFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetIsUsedItemEquipType condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetIsUsedItemEquipTypeConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetIsUsedItemEquipType" (reference function), opcode 0x11df; this is the command's execute function,
// named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (EquipType) and evaluates GetIsUsedItemEquipType on the calling reference with them.
bool Cmd_GetIsUsedItemEquipType_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                        TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                        ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* first = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_GetIsUsedItemEquipTypeConditionFunction(params, first, NULL, result);
}
}   // namespace ns_Script_GetIsUsedItemEquipTypeFunction

// @f4 0x140508090
namespace ns_Script_GetPlayerName {
// Always true (a trivial override).
bool Script_GetPlayerName()
{
    return true;
}
}   // namespace ns_Script_GetPlayerName

// @f4 0x1405080a0
namespace ns_Script_FireWeaponFunction {
class ScriptLocals;
struct SCRIPT_PARAMETER;

// src: PC_PDB_2019 (TBO_InstanceData: reference counted, the count after the virtual table)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData() throw();

    unsigned int uiRefCount;     // 0x08
};

inline void DeletePointer(TBO_InstanceData* apData) { delete apData; }

// src: PC_PDB_2019 (BSTSmartPointer with the intrusive reference count)
template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && !_InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)))
            DeletePointer(pOld);
    }
    T* operator->() const { return pObject; }

    T* pObject;
};

// src: PC_PDB_2019 (TESForm: its form type at 0x1a)
class TESForm
{
public:
    char cFormData[0x1a];
    unsigned char cFormType;   // 0x1a
};

enum
{
    FORM_TYPE_WEAP = 0x2b,
    FORM_TYPE_AMMO = 0x2c,
    FORM_TYPE_ACHR = 0x41,
};

// src: PC_PDB_2019 (BGSObjectInstance: an object and its instance data)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData) throw();

    TESForm* pObject;                                    // 0x00
    BSTSmartPointer<TBO_InstanceData> spInstanceData;    // 0x08
};

class TESObjectWEAP;
class TESAmmo;

// src: PC_PDB_2019 (BGSObjectInstanceT<T>)
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(reinterpret_cast<TESForm*>(apObject), apInstanceData) {}
};

// src: PC_PDB_2019 (BGSEquipIndex)
class BGSEquipIndex
{
public:
    unsigned int uiIndex;
};

// src: PC_PDB_2019 (TESObjectREFR: its form type at 0x1a)
class TESObjectREFR : public TESForm
{
};

// src: PC_PDB_2019 (Actor::GetWeaponEquipIndex)
class Actor : public TESObjectREFR
{
public:
    BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon) const throw();
};

// src: PC_PDB_2019 (TaskQueueInterface::QueueWeaponFire)
class TaskQueueInterface
{
public:
    void QueueWeaponFire(TESObjectWEAP* apWeapon, TESObjectREFR* apShooter, BGSEquipIndex aEquipIndex, TESAmmo* apAmmo) throw();
};

// src: PC_PDB_2019 (Script)
class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset,
                                TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                ScriptLocals* apScriptLocals, ...) throw();
    static bool FireWeaponFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
                                   TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals,
                                   float& afReturnValue, unsigned int& auiOffset);
};

extern TaskQueueInterface* TaskQueueInterface_pInstance;   // the task queue
extern BGSEquipIndex BGSEquipIndex_DEFAULT;         // the default equip index

// The FireWeapon script command: the reference fires the weapon (with the ammo, if given).
// src: PC_PDB_2019 0x1405080a0
bool Script::FireWeaponFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
                                TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals,
                                float& afReturnValue, unsigned int& auiOffset)
{
    TESForm* pWeapon = 0;
    TESForm* pAmmo = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pWeapon, &pAmmo))
        return false;
    if (apRefObject && pWeapon && pWeapon->cFormType == FORM_TYPE_WEAP && (!pAmmo || pAmmo->cFormType == FORM_TYPE_AMMO))
    {
        TESObjectWEAP* pWeaponForm = reinterpret_cast<TESObjectWEAP*>(pWeapon);
        TESAmmo* pAmmoForm = reinterpret_cast<TESAmmo*>(pAmmo);
        Actor* pActor = apRefObject->cFormType == FORM_TYPE_ACHR ? static_cast<Actor*>(apRefObject) : 0;
        TaskQueueInterface_pInstance->QueueWeaponFire(pWeaponForm, apRefObject,
                                       pActor ? pActor->GetWeaponEquipIndex(BGSObjectInstanceT<TESObjectWEAP>(pWeaponForm, 0)) : BGSEquipIndex_DEFAULT,
                                       pAmmoForm);
    }
    return true;
}
}   // namespace ns_Script_FireWeaponFunction

// @f4 0x140508220
namespace ns_Script_MatchRaceFunction {
// A link record reached through an actor's 0xe0 pointer.
struct LinkTarget {
    uint64_t unk000; // 0x0
    uint64_t unk008; // 0x8
    uint64_t unk010; // 0x10
    uint64_t unk018; // 0x18
    uint64_t unk020; // 0x20
    uint64_t unk028; // 0x28
    uint64_t unk030; // 0x30
    uint64_t unk038; // 0x38
    uint64_t unk040; // 0x40
    uint64_t unk048; // 0x48
    uint64_t unk050; // 0x50
    uint64_t unk058; // 0x58
    uint64_t unk060; // 0x60
    uint64_t unk068; // 0x68
    uint64_t unk070; // 0x70
    uint64_t unk078; // 0x78
    uint64_t unk080; // 0x80
    uint64_t unk088; // 0x88
    uint64_t unk090; // 0x90
    uint64_t unk098; // 0x98
    uint64_t unk0A0; // 0xA0
    uint64_t unk0A8; // 0xA8
    uint64_t unk0B0; // 0xB0
    uint64_t unk0B8; // 0xB8
    uint64_t unk0C0; // 0xC0
    uint64_t unk0C8; // 0xC8
    uint64_t unk0D0; // 0xD0
    uint64_t unk0D8; // 0xD8
    uint64_t unk0E0; // 0xE0
    uint64_t unk0E8; // 0xE8
    uint64_t unk0F0; // 0xF0
    uint64_t unk0F8; // 0xF8
    uint64_t unk100; // 0x100
    uint64_t unk108; // 0x108
    uint64_t unk110; // 0x110
    uint64_t unk118; // 0x118
    uint64_t unk120; // 0x120
    uint64_t unk128; // 0x128
    uint64_t unk130; // 0x130
    uint64_t unk138; // 0x138
    uint64_t unk140; // 0x140
    uint64_t unk148; // 0x148
    uint64_t unk150; // 0x150
    uint64_t unk158; // 0x158
    uint64_t unk160; // 0x160
    uint64_t unk168; // 0x168
    uint64_t unk170; // 0x170
    uint64_t unk178; // 0x178
    uint64_t unk180; // 0x180
    uint64_t unk188; // 0x188
    uint64_t unk190; // 0x190
    uint64_t unk198; // 0x198
    uint64_t unk1A0; // 0x1A0
    uint64_t unk1A8; // 0x1A8
    uint64_t unk1B0; // 0x1B0
    void* location;
};

// The object whose 0x1a byte and 0xe0 link the script inspects.
struct ActorRecord {
    uint64_t unk000; // 0x0
    uint64_t unk008; // 0x8
    uint64_t unk010; // 0x10
    uint16_t unk018; // 0x18
    uint8_t  marker;  // 0x1a, 'A' marks the expected actor kind
    uint8_t  unk01B; // 0x1b
    uint32_t unk01C; // 0x1c
    uint64_t unk020; // 0x20
    uint64_t unk028; // 0x28
    uint64_t unk030; // 0x30
    uint64_t unk038; // 0x38
    uint64_t unk040; // 0x40
    uint64_t unk048; // 0x48
    uint64_t unk050; // 0x50
    uint64_t unk058; // 0x58
    uint64_t unk060; // 0x60
    uint64_t unk068; // 0x68
    uint64_t unk070; // 0x70
    uint64_t unk078; // 0x78
    uint64_t unk080; // 0x80
    uint64_t unk088; // 0x88
    uint64_t unk090; // 0x90
    uint64_t unk098; // 0x98
    uint64_t unk0A0; // 0xA0
    uint64_t unk0A8; // 0xA8
    uint64_t unk0B0; // 0xB0
    uint64_t unk0B8; // 0xB8
    uint64_t unk0C0; // 0xC0
    uint64_t unk0C8; // 0xC8
    uint64_t unk0D0; // 0xD0
    uint64_t unk0D8; // 0xD8
    LinkTarget* link; // 0xe0
};

bool Script_ParseParameters(void* context, void* script, void* extra, ActorRecord* actor,
                   void* arg4, void* arg5, void* arg6, ActorRecord** result);
void Actor_SwitchRace(ActorRecord* actor, void* target, bool clear, bool notify);
void Actor_Reset3D(ActorRecord* actor, bool a, bool b, bool c, int d);

// Script_MatchRaceFunction: relocate an actor to another link target when a script asks for it.
bool Script_MatchRaceFunction(void* context, void* script, ActorRecord* actor, void* arg4,
                   void* arg5, void* arg6, int arg7, void* arg8)
{
    ActorRecord* target = nullptr;
    if (!Script_ParseParameters(context, script, arg8, actor, arg4, arg5, arg6, &target))
        return false;
    if (!target || !actor)
        return true;
    ActorRecord* checked = (actor->marker == 0x41) ? actor : nullptr;
    if (!checked)
        return true;
    void* oldTarget = target->link->location;
    if (oldTarget == actor->link->location)
        return true;
    Actor_SwitchRace(target, oldTarget, false, true);
    target = actor;
    Actor_Reset3D(actor, false, false, true, 0);
    return true;
}
}   // namespace ns_Script_MatchRaceFunction

// @f4 0x1405082f0
namespace ns_Script_IsCarryableFunction {
struct CallFrame { uintptr_t storage[14]; };
void ConditionCheckParams_ctor_TESObjectREFR(CallFrame* control, const void* input);
uintptr_t Script_IsCarryableConditionFunction(CallFrame* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t Script_IsCarryableFunction(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame control;
    ConditionCheckParams_ctor_TESObjectREFR(&control, input);
    return Script_IsCarryableConditionFunction(&control, 0, 0, extra);
}
}   // namespace ns_Script_IsCarryableFunction

// @f4 0x140508330
namespace ns_Script_GetConcussedFunction {
struct RequestBlock
{
    void*    source;
    uint64_t state08;
    uint64_t state10;
    uint64_t state18;
    uint64_t state20;
    uint64_t state28;
    uint64_t state30;
    uint64_t state38;
    uint64_t state40;
    uint64_t state48;
    uint64_t state50;
    uint64_t state58;
    uint32_t state60;
    bool     state64;

    RequestBlock* ConditionCheckParams_ctor_TESObjectREFR(void* source);
    bool Script_GetConcussedConditionFunction(void* found, void* extra, void* context);
};

bool Script_ParseParameters(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool Script_GetConcussedFunction(void* owner, void* key, void* source, void* arg4, void* arg5, void* arg6, void* context, void* filter)
{
    void* found = 0;
    if (!Script_ParseParameters(owner, key, filter, source, arg4, arg5, arg6, &found))
        return false;
    RequestBlock request;
    request.ConditionCheckParams_ctor_TESObjectREFR(source);
    return request.Script_GetConcussedConditionFunction(found, 0, context);
}
}   // namespace ns_Script_GetConcussedFunction

// @f4 0x1405083d0
namespace ns_Script_SetZoneRespawnsFunction {
// The parser this wrapper forwards to.
extern "C" bool Script_ParseParameters(void* table, void* text, uint32_t* cursor,
                              void* arg4, void* arg5, void* arg6, void* arg7,
                              void** outObject, int* outFlag);

namespace {

struct TargetObject {
    char pad[0x32];
    uint8_t flags;
};

struct TargetVTable {
    char pad[0x68];
    void (*method)(void*, int);
};

} // namespace

bool Script_SetZoneRespawnsFunction(void* p0, void* p1, void* p2, void* p3, void* p4,
                   void* p5, void* p6, uint32_t* p7)
{
    void* outObject = nullptr;
    int outFlag = 0;

    bool ok = Script_ParseParameters(p0, p1, p7, p2, p3, p4, p5, &outObject, &outFlag);
    if (!ok)
        return false;

    if (outObject != nullptr) {
        TargetObject* obj = static_cast<TargetObject*>(outObject);
        if (outFlag == 0)
            obj->flags |= 1;
        else
            obj->flags &= 0xfe;

        TargetVTable* vtable = *reinterpret_cast<TargetVTable**>(outObject);
        vtable->method(outObject, 2);
    }
    return true;
}
}   // namespace ns_Script_SetZoneRespawnsFunction

// @f4 0x140508460
namespace ns_Script_SetVATSTargetFunction {
// Data block whose byte at 0x05 carries the active bit.
struct StateData
{
    uint8_t header[5];
    uint8_t flags;  // 0x05
};

// Entry looked up by key; its state data sits at 0x08.
struct StateEntry
{
    void* key;
    StateData* data;  // 0x08
};

// The object being updated: a flag byte at 0x13 and the lookup key at 0xe0.
struct TrackedObject
{
    uint8_t header[0x13];
    uint8_t flags13;  // 0x13
    uint8_t pad14[0xcc];
    void* stateKey;   // 0xe0
};

bool Script_ParseParameters(void* context, void* source, void* extra, TrackedObject* object, void* arg4, void* arg5, void* arg6, int* result);
StateEntry* BGSDestructibleObjectForm_GetDestructionForm(void* key);
void TESForm_SetVATSTargetOverride(TrackedObject* object, bool changed);

// Runs the update; when it succeeds and the object tracks its state, reports whether the active state
// differs from the update's result.
bool Script_SetVATSTargetFunction(void* context, void* source, TrackedObject* object, void* arg4, void* arg5, void* arg6, void* unused,
                   void* extra)
{
    int result = 0;
    if (!Script_ParseParameters(context, source, extra, object, arg4, arg5, arg6, &result))
        return false;
    if (object->flags13 & 1)
    {
        bool wanted = result != 0;
        bool active = false;
        StateEntry* entry = BGSDestructibleObjectForm_GetDestructionForm(object->stateKey);
        if (entry)
        {
            StateData* data = entry->data;
            active = data && (data->flags & 1) > 0;
        }
        if (active == wanted)
            TESForm_SetVATSTargetOverride(object, false);
        else
            TESForm_SetVATSTargetOverride(object, true);
    }
    return true;
}
}   // namespace ns_Script_SetVATSTargetFunction

// @f4 0x140508530
namespace ns_Script_GetMapMarkerVisibleFunction {
struct CallFrame { uintptr_t storage[14]; };
void ConditionCheckParams_ctor_TESObjectREFR(CallFrame* control, const void* input);
uintptr_t Script_GetMapMarkerVisibleConditionFunction(CallFrame* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t Script_GetMapMarkerVisibleFunction(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame control;
    ConditionCheckParams_ctor_TESObjectREFR(&control, input);
    return Script_GetMapMarkerVisibleConditionFunction(&control, 0, 0, extra);
}
}   // namespace ns_Script_GetMapMarkerVisibleFunction

// @f4 0x140508570
namespace ns_Script_ResetInventoryFunction {
extern "C" {
bool TES_IsCellLoaded(void* a, void* b, int c);
void ModelLoader_QueueReference(void* a, void* b, int c, void* d);
extern void* tes_2;
extern void* BSTSingletonSDMBase_pinstanceS_ModelLoader;
}

struct TargetVTable {
    void* slot000;
    void* slot001;
    void* slot002;
    void* slot003;
    void* slot004;
    void* slot005;
    void* slot006;
    void* slot007;
    void* slot008;
    void* slot009;
    void* slot010;
    void* slot011;
    void* slot012;
    void* slot013;
    void* slot014;
    void* slot015;
    void* slot016;
    void* slot017;
    void* slot018;
    void* slot019;
    void* slot020;
    void* slot021;
    void* slot022;
    void* slot023;
    void* slot024;
    void* slot025;
    void* slot026;
    void* slot027;
    void* slot028;
    void* slot029;
    void* slot030;
    void* slot031;
    void* slot032;
    void* slot033;
    void* slot034;
    void* slot035;
    void* slot036;
    void* slot037;
    void* slot038;
    void* slot039;
    void* slot040;
    void* slot041;
    void* slot042;
    void* slot043;
    void* slot044;
    void* slot045;
    void* slot046;
    void* slot047;
    void* slot048;
    void* slot049;
    void* slot050;
    void* slot051;
    void* slot052;
    void* slot053;
    void* slot054;
    void* slot055;
    void* slot056;
    void* slot057;
    void* slot058;
    void* slot059;
    void* slot060;
    void* slot061;
    void* slot062;
    void* slot063;
    void* slot064;
    void* slot065;
    void* slot066;
    void* slot067;
    void* slot068;
    void* slot069;
    void* slot070;
    void* slot071;
    void* slot072;
    void* slot073;
    void* slot074;
    void* slot075;
    void* slot076;
    void* slot077;
    void* slot078;
    void* slot079;
    void* slot080;
    void* slot081;
    void* slot082;
    void* slot083;
    void* slot084;
    void* slot085;
    void* slot086;
    void* slot087;
    void* slot088;
    void* slot089;
    void* slot090;
    void* slot091;
    void* slot092;
    void* slot093;
    void* slot094;
    void* slot095;
    void* slot096;
    void* slot097;
    void* slot098;
    void* slot099;
    void* slot100;
    void* slot101;
    void* slot102;
    void* slot103;
    void* slot104;
    void* slot105;
    void* slot106;
    void* slot107;
    void* slot108;
    void* slot109;
    void* slot110;
    void* slot111;
    void* slot112;
    void* slot113;
    void* slot114;
    void* slot115;
    void* slot116;
    void* slot117;
    void* slot118;
    void* slot119;
    void* slot120;
    void* slot121;
    void* slot122;
    void* slot123;
    void* slot124;
    void* slot125;
    void* slot126;
    void* slot127;
    void* slot128;
    void* slot129;
    void* slot130;
    void* slot131;
    void* slot132;
    void* slot133;
    void* slot134;
    void* slot135;
    void* slot136;
    void* slot137;
    void* slot138;
    void* slot139;
    void* slot140;
    void* slot141;
    void* slot142;
    void* slot143;
    void* slot144;
    void* slot145;
    void* slot146;
    void* slot147;
    void* slot148;
    void* slot149;
    void* slot150;
    void* slot151;
    void* slot152;
    void* slot153;
    void* slot154;
    void* slot155;
    void* slot156;
    void* slot157;
    void* slot158;
    void* slot159;
    void* slot160;
    void* slot161;
    void* slot162;
    void* slot163;
    void* slot164;
    void* slot165;
    void* slot166;
    void* slot167;
    void* slot168;
    void* slot169;
    void* slot170;
    void* slot171;
    void* slot172;
    void* slot173;
    void* slot174;
    void* slot175;
    void* slot176;
    void (*invoke)(void* self, int arg);
};

struct Target {
    TargetVTable* vtbl;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0a;
    unsigned char unk0b;
    unsigned char unk0c;
    unsigned char unk0d;
    unsigned char unk0e;
    unsigned char unk0f;
    unsigned char unk10;
    unsigned char unk11;
    unsigned char unk12;
    unsigned char unk13;
    unsigned char unk14;
    unsigned char unk15;
    unsigned char unk16;
    unsigned char unk17;
    unsigned char unk18;
    unsigned char unk19;
    unsigned char formType;
    unsigned char unk1b;
    unsigned char unk1c;
    unsigned char unk1d;
    unsigned char unk1e;
    unsigned char unk1f;
    unsigned char unk20;
    unsigned char unk21;
    unsigned char unk22;
    unsigned char unk23;
    unsigned char unk24;
    unsigned char unk25;
    unsigned char unk26;
    unsigned char unk27;
    unsigned char unk28;
    unsigned char unk29;
    unsigned char unk2a;
    unsigned char unk2b;
    unsigned char unk2c;
    unsigned char unk2d;
    unsigned char unk2e;
    unsigned char unk2f;
    unsigned char unk30;
    unsigned char unk31;
    unsigned char unk32;
    unsigned char unk33;
    unsigned char unk34;
    unsigned char unk35;
    unsigned char unk36;
    unsigned char unk37;
    unsigned char unk38;
    unsigned char unk39;
    unsigned char unk3a;
    unsigned char unk3b;
    unsigned char unk3c;
    unsigned char unk3d;
    unsigned char unk3e;
    unsigned char unk3f;
    unsigned char unk40;
    unsigned char unk41;
    unsigned char unk42;
    unsigned char unk43;
    unsigned char unk44;
    unsigned char unk45;
    unsigned char unk46;
    unsigned char unk47;
    unsigned char unk48;
    unsigned char unk49;
    unsigned char unk4a;
    unsigned char unk4b;
    unsigned char unk4c;
    unsigned char unk4d;
    unsigned char unk4e;
    unsigned char unk4f;
    unsigned char unk50;
    unsigned char unk51;
    unsigned char unk52;
    unsigned char unk53;
    unsigned char unk54;
    unsigned char unk55;
    unsigned char unk56;
    unsigned char unk57;
    unsigned char unk58;
    unsigned char unk59;
    unsigned char unk5a;
    unsigned char unk5b;
    unsigned char unk5c;
    unsigned char unk5d;
    unsigned char unk5e;
    unsigned char unk5f;
    unsigned char unk60;
    unsigned char unk61;
    unsigned char unk62;
    unsigned char unk63;
    unsigned char unk64;
    unsigned char unk65;
    unsigned char unk66;
    unsigned char unk67;
    unsigned char unk68;
    unsigned char unk69;
    unsigned char unk6a;
    unsigned char unk6b;
    unsigned char unk6c;
    unsigned char unk6d;
    unsigned char unk6e;
    unsigned char unk6f;
    unsigned char unk70;
    unsigned char unk71;
    unsigned char unk72;
    unsigned char unk73;
    unsigned char unk74;
    unsigned char unk75;
    unsigned char unk76;
    unsigned char unk77;
    unsigned char unk78;
    unsigned char unk79;
    unsigned char unk7a;
    unsigned char unk7b;
    unsigned char unk7c;
    unsigned char unk7d;
    unsigned char unk7e;
    unsigned char unk7f;
    unsigned char unk80;
    unsigned char unk81;
    unsigned char unk82;
    unsigned char unk83;
    unsigned char unk84;
    unsigned char unk85;
    unsigned char unk86;
    unsigned char unk87;
    unsigned char unk88;
    unsigned char unk89;
    unsigned char unk8a;
    unsigned char unk8b;
    unsigned char unk8c;
    unsigned char unk8d;
    unsigned char unk8e;
    unsigned char unk8f;
    unsigned char unk90;
    unsigned char unk91;
    unsigned char unk92;
    unsigned char unk93;
    unsigned char unk94;
    unsigned char unk95;
    unsigned char unk96;
    unsigned char unk97;
    unsigned char unk98;
    unsigned char unk99;
    unsigned char unk9a;
    unsigned char unk9b;
    unsigned char unk9c;
    unsigned char unk9d;
    unsigned char unk9e;
    unsigned char unk9f;
    unsigned char unka0;
    unsigned char unka1;
    unsigned char unka2;
    unsigned char unka3;
    unsigned char unka4;
    unsigned char unka5;
    unsigned char unka6;
    unsigned char unka7;
    unsigned char unka8;
    unsigned char unka9;
    unsigned char unkaa;
    unsigned char unkab;
    unsigned char unkac;
    unsigned char unkad;
    unsigned char unkae;
    unsigned char unkaf;
    unsigned char unkb0;
    unsigned char unkb1;
    unsigned char unkb2;
    unsigned char unkb3;
    unsigned char unkb4;
    unsigned char unkb5;
    unsigned char unkb6;
    unsigned char unkb7;
    void* link;
};

bool Script_ResetInventoryFunction(void* a, void* b, Target* obj, void* d) {
    if (!obj) return true;
    obj->vtbl->invoke(obj, 0);
    void* matched = (obj->formType == 0x41) ? obj : nullptr;
    if (!matched) return true;
    if (!TES_IsCellLoaded(tes_2, obj->link, 0)) return true;
    ModelLoader_QueueReference(BSTSingletonSDMBase_pinstanceS_ModelLoader, obj, 2, nullptr);
    return true;
}
}   // namespace ns_Script_ResetInventoryFunction

// @f4 0x1405085e0
namespace ns_Script_PlayerKnowsFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The PlayerKnows condition, evaluated into result with the parsed arguments as its parameters.
bool Script_PlayerKnowsConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "PlayerKnows", opcode 0x11ed; this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Knowable Form) and evaluates PlayerKnows on the calling reference with them.
bool Cmd_PlayerKnows_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                             TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                             uint32_t& offset)
{
    TESForm* first = NULL;
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        ConditionCheckParams params;
        params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
        return Script_PlayerKnowsConditionFunction(params, first, NULL, result);
    }
    return false;
}
}   // namespace ns_Script_PlayerKnowsFunction

// @f4 0x140508680
namespace ns_Script_GetLastCrippledActorValueFunction {
// Script_GetLastCrippledActorValueFunction: Script::GetLastCrippledActorValueFunction  // src: PDB 1.10.155

struct TESObjectREFR;
struct Script;
struct ScriptLocals;
struct ActorValueInfo;

struct ConditionCheckParams
{
    TESObjectREFR* pActionRef;
    TESObjectREFR* pTargetRef;
    const void* pScopeQuest;
    const void* pScopeEvent;
    void* pScopeActor;
    const void* pRunningPackageData;
    void* pObjectTemplateItem;
    const void* pExtraForms[5];
    uint32_t uiExtraFormCount;
    bool bOutDispFailure;
};

bool __fastcall Script_ParseParameters(const void* apParameters, const char* apCompiledParams,
    uint32_t* auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
    Script* apScript, ScriptLocals* apScriptLocals, ActorValueInfo** appInfo);

ConditionCheckParams* __fastcall ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* apParams,
    TESObjectREFR* apRefObject);

char __fastcall Script_GetLastCrippledActorValueConditionFunction(ConditionCheckParams* apParams, ActorValueInfo* apInfo,
    void* apUnk, float* afReturnValue);

char __fastcall Script_GetLastCrippledActorValueFunction(const void* apParameters, const char* apCompiledParams,
    TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
    ScriptLocals* apScriptLocals, float* afReturnValue, uint32_t* auiOffset)
{
    ActorValueInfo* pinfo = nullptr;
    if (Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
                      apContainer, apScript, apScriptLocals, &pinfo))
    {
        ConditionCheckParams kdata;
        ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
        return Script_GetLastCrippledActorValueConditionFunction(&kdata, pinfo, nullptr, afReturnValue);
    }
    return 1;
}
}   // namespace ns_Script_GetLastCrippledActorValueFunction

// @f4 0x140508720
namespace ns_Script_CreateDetectionEventFunction {
struct SCRIPT_PARAMETER;  // src: PDB 1.10.155
struct Script;  // src: PDB 1.10.155
struct ScriptLocals;  // src: PDB 1.10.155
struct AIProcess;  // src: PDB 1.10.155

struct TESObjectREFR  // src: PDB 1.10.155
{
    unsigned char pad[0x1a];
    unsigned char cFormType;  // src: PDB 1.10.155
};

struct Actor : TESObjectREFR  // src: PDB 1.10.155
{
    unsigned char pad2[0x300 - 0x1b];
    AIProcess *pCurrentProcess;  // src: PDB 1.10.155
};

bool __fastcall Script_ParseParameters(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
    unsigned int *auiOffset, TESObjectREFR *apRefObject, TESObjectREFR *apContainer,
    Script *apScript, ScriptLocals *apScriptLocals, TESObjectREFR **apFoundRef, int *barc);
NiPoint3 *__fastcall TESObjectREFR_GetObjectCenter(TESObjectREFR *apRefObject, NiPoint3 *apCenter);
void __fastcall AIProcess_SetActorsDetectionEvent(AIProcess *apProcess, Actor *apActor, NiPoint3 *apCenter,
    int aiSoundLevel, TESObjectREFR *apRefObject);

// Script::CreateDetectionEventFunction  // src: PDB 1.10.155
bool __fastcall Script_CreateDetectionEventFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
    TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
    ScriptLocals *apScriptLocals, float *afReturnValue, unsigned int *auiOffset)
{
    if (apRefObject != nullptr)
    {
        Actor *actor;
        TESObjectREFR *pref;
        int isound;

        actor = nullptr;
        pref = nullptr;
        isound = 0;

        if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer,
                           apScript, apScriptLocals, &pref, &isound))
            return false;

        if (pref != nullptr)
        {
            actor = (pref->cFormType == 65) ? reinterpret_cast<Actor *>(pref) : nullptr;
            if (actor != nullptr)
            {
                AIProcess *process = actor->pCurrentProcess;
                if (process != nullptr)
                {
                    NiPoint3 center;
                    NiPoint3 *objectCenter = TESObjectREFR_GetObjectCenter(apRefObject, &center);
                    AIProcess_SetActorsDetectionEvent(process, actor, objectCenter, isound, apRefObject);
                }
            }
        }
    }
    return true;
}
}   // namespace ns_Script_CreateDetectionEventFunction

// @f4 0x140508810
namespace ns_Script_IsGreetingPlayerFunction {
struct CallFrame { uintptr_t storage[14]; };
void ConditionCheckParams_ctor_TESObjectREFR(CallFrame* control, const void* input);
uintptr_t Script_IsGreetingPlayerConditionFunction(CallFrame* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t Script_IsGreetingPlayerFunction(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame control;
    ConditionCheckParams_ctor_TESObjectREFR(&control, input);
    return Script_IsGreetingPlayerConditionFunction(&control, 0, 0, extra);
}
}   // namespace ns_Script_IsGreetingPlayerFunction

// @f4 0x140508850
namespace ns_Script_StartSandmanFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class Actor;


// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "StartMisterSandMan", opcode 0x107c; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Reads its actor argument; this build does nothing further with it.
bool Cmd_StartMisterSandMan_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                    TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                    ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    Actor* actor = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &actor)) {
        return false;
    }
    return true;
}
}   // namespace ns_Script_StartSandmanFunction

// @f4 0x1405088b0
namespace ns_Script_StartCannibalFunction {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    virtual void vf000();
    virtual void vf008();
    virtual void vf010();
    virtual void vf018();
    virtual void vf020();
    virtual void vf028();
    virtual void vf030();
    virtual void vf038();
    virtual void vf040();
    virtual void vf048();
    virtual void vf050();
    virtual void vf058();
    virtual void vf060();
    virtual void vf068();
    virtual void vf070();
    virtual void vf078();
    virtual void vf080();
    virtual void vf088();
    virtual void vf090();
    virtual void vf098();
    virtual void vf0a0();
    virtual void vf0a8();
    virtual void vf0b0();
    virtual void vf0b8();
    virtual void vf0c0();
    virtual void vf0c8();
    virtual void vf0d0();
    virtual void vf0d8();
    virtual void vf0e0();
    virtual void vf0e8();
    virtual void vf0f0();
    virtual void vf0f8();
    virtual void vf100();
    virtual void vf108();
    virtual void vf110();
    virtual void vf118();
    virtual void vf120();
    virtual void vf128();
    virtual void vf130();
    virtual void vf138();
    virtual void vf140();
    virtual void vf148();
    virtual void vf150();
    virtual void vf158();
    virtual void vf160();
    virtual void vf168();
    virtual void vf170();
    virtual void vf178();
    virtual void vf180();
    virtual void vf188();
    virtual void vf190();
    virtual void vf198();
    virtual void vf1a0();
    virtual void vf1a8();
    virtual void vf1b0();
    virtual void vf1b8();
    virtual void vf1c0();
    virtual void vf1c8();
    virtual void vf1d0();
    virtual void vf1d8();
    virtual void vf1e0();
    virtual void vf1e8();
    virtual void vf1f0();
    virtual void vf1f8();
    virtual void vf200();
    virtual void vf208();
    virtual void vf210();
    virtual void vf218();
    virtual void vf220();
    virtual void vf228();
    virtual void vf230();
    virtual void vf238();
    virtual void vf240();
    virtual void vf248();
    virtual void vf250();
    virtual void vf258();
    virtual void vf260();
    virtual void vf268();
    virtual void vf270();
    virtual void vf278();
    virtual void vf280();
    virtual void vf288();
    virtual void vf290();
    virtual void vf298();
    virtual void vf2a0();
    virtual void vf2a8();
    virtual void vf2b0();
    virtual void vf2b8();
    virtual void vf2c0();
    virtual void vf2c8();
    virtual void vf2d0();
    virtual void vf2d8();
    virtual void vf2e0();
    virtual void vf2e8();
    virtual void vf2f0();
    virtual void vf2f8();
    virtual void vf300();
    virtual void vf308();
    virtual void vf310();
    virtual void vf318();
    virtual void vf320();
    virtual void vf328();
    virtual void vf330();
    virtual void vf338();
    virtual void vf340();
    virtual void vf348();
    virtual void vf350();
    virtual void vf358();
    virtual void vf360();
    virtual void vf368();
    virtual void vf370();
    virtual void vf378();
    virtual void vf380();
    virtual void vf388();
    virtual void vf390();
    virtual void vf398();
    virtual void vf3a0();
    virtual void vf3a8();
    virtual void vf3b0();
    virtual void vf3b8();
    virtual void vf3c0();
    virtual void vf3c8();
    virtual void vf3d0();
    virtual void vf3d8();
    virtual void vf3e0();
    virtual void vf3e8();
    virtual void vf3f0();
    virtual void vf3f8();
    virtual void vf400();
    virtual void vf408();
    virtual void vf410();
    virtual void vf418();
    virtual void vf420();
    virtual void vf428();
    virtual void vf430();
    virtual void vf438();
    virtual void vf440();
    virtual void vf448();
    virtual void vf450();
    virtual void vf458();
    virtual void vf460();
    virtual void vf468();
    virtual void vf470();
    virtual void vf478();
    virtual void vf480();
    virtual void vf488();
    virtual void vf490();
    virtual void vf498();
    virtual void vf4a0();
    virtual void vf4a8();
    virtual void vf4b0();
    virtual void vf4b8();
    virtual void vf4c0();
    virtual void vf4c8();
    virtual void vf4d0();
    virtual void vf4d8();
    virtual void vf4e0();
    virtual void vf4e8();
    virtual void vf4f0();
    virtual void vf4f8();
    virtual void vf500();
    virtual void vf508();
    virtual void vf510();
    virtual void vf518();
    virtual void vf520();
    virtual void vf528();
    virtual void vf530();
    virtual void vf538();
    virtual void vf540();
    virtual void vf548();
    virtual void vf550();
    virtual void vf558();
    virtual void vf560();
    virtual void vf568();
    virtual void vf570();
    virtual void vf578();
    virtual void vf580();
    virtual void vf588();
    virtual void vf590();
    virtual void vf598();
    virtual void vf5a0();
    virtual void vf5a8();
    virtual void vf5b0();
    virtual void vf5b8();
    virtual void vf5c0();
    virtual void vf5c8();
    virtual void vf5d0();
    virtual void vf5d8();
    virtual void vf5e0();
    virtual void vf5e8();
    virtual void vf5f0();
    virtual void vf5f8();
    virtual void vf600();
    virtual void vf608();
    virtual void vf610();
    virtual void vf618();
    virtual void vf620();
    virtual void vf628();
    virtual void vf630();
    virtual void vf638();
    virtual void vf640();
    virtual void vf648();
    virtual void vf650();
    virtual void vf658();
    virtual void vf660();
    virtual void vf668();
    virtual void vf670();
    virtual void vf678();
    virtual void vf680();
    virtual void vf688();
    virtual void vf690();
    virtual void vf698();
    virtual void vf6a0();
    virtual void vf6a8();
    virtual void vf6b0();
    virtual void vf6b8();
    virtual void vf6c0();
    virtual void vf6c8();
    virtual void vf6d0();
    virtual void vf6d8();
    virtual void vf6e0();
    virtual void vf6e8();
    virtual void vf6f0();
    virtual void vf6f8();
    virtual void vf700();
    virtual void vf708();
    virtual void vf710();
    virtual void vf718();
    virtual void vf720(Actor* cannibal);    // 720 starts a cannibal action on the reference

    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: StartCannibal)
bool Cmd_StartCannibal_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESObjectREFR* target = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &target))
        return false;
    if (thisObj) {
        Actor* actor = thisObj->AsActor();
        if (actor && target) {
            if (target->AsActor())
                target->vf720(actor);
        }
    }
    return true;
}
}   // namespace ns_Script_StartCannibalFunction

// @f4 0x140508950
namespace ns_Script_HasBeenEatenFunction {
struct CallFrame { uintptr_t storage[14]; };
void ConditionCheckParams_ctor_TESObjectREFR(CallFrame* control, const void* input);
uintptr_t Script_HasBeenEatenConditionFunction(CallFrame* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t Script_HasBeenEatenFunction(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame control;
    ConditionCheckParams_ctor_TESObjectREFR(&control, input);
    return Script_HasBeenEatenConditionFunction(&control, 0, 0, extra);
}
}   // namespace ns_Script_HasBeenEatenFunction

// @f4 0x140508990
namespace ns_Script_HasBeenReadFunction {
struct CallFrame { uintptr_t storage[14]; };
void ConditionCheckParams_ctor_TESObjectREFR(CallFrame* control, const void* input);
uintptr_t Script_HasBeenReadConditionFunction(CallFrame* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t Script_HasBeenReadFunction(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame control;
    ConditionCheckParams_ctor_TESObjectREFR(&control, input);
    return Script_HasBeenReadConditionFunction(&control, 0, 0, extra);
}
}   // namespace ns_Script_HasBeenReadFunction

// @f4 0x1405089d0
namespace ns_Script_IgnoreCrimeFunction {
// Always true (a trivial override).
bool Script_IgnoreCrimeFunction()
{
    return true;
}
}   // namespace ns_Script_IgnoreCrimeFunction

// @f4 0x1405089e0
namespace ns_Script_GetIgnoreCrimeFunction {
struct CallFrame { uintptr_t storage[14]; };
void ConditionCheckParams_ctor_TESObjectREFR(CallFrame* control, const void* input);
uintptr_t Script_GetIgnoreCrimeConditionFunction(CallFrame* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t Script_GetIgnoreCrimeFunction(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame control;
    ConditionCheckParams_ctor_TESObjectREFR(&control, input);
    return Script_GetIgnoreCrimeConditionFunction(&control, 0, 0, extra);
}
}   // namespace ns_Script_GetIgnoreCrimeFunction

// @f4 0x140508a20
namespace ns_Script_GetLastHitCriticalFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// The GetLastHitCritical condition, evaluated into result.
bool Script_GetLastHitCriticalConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetLastHitCritical", opcode 0x11fc; this is the command's execute function, named the way the modding
// community
// names command handlers (Cmd_<command>_Execute).
// Evaluates GetLastHitCritical on the calling reference and, when console echo is on, prints the result.
bool Cmd_GetLastHitCritical_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                    TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                    ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    Script_GetLastHitCriticalConditionFunction(params, NULL, NULL, result);
    if (Script_m_bSystemOutput) {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("GetLastHitCritical >> %0.2f", result);
    }
    return true;
}
}   // namespace ns_Script_GetLastHitCriticalFunction

// @f4 0x140508aa0
namespace ns_Script_IsCombatTargetFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class Actor;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The IsCombatTarget condition, evaluated into result with the parsed arguments as its parameters.
bool Script_IsCombatTargetConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsCombatTarget" (reference function), opcode 0x1201; this is the command's execute function, named
// the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Actor) and evaluates IsCombatTarget on the calling reference with them.
bool Cmd_IsCombatTarget_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    Actor* first = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_IsCombatTargetConditionFunction(params, first, NULL, result);
}
}   // namespace ns_Script_IsCombatTargetFunction

// @f4 0x140508b40
namespace ns_Script_GetVATSRightAreaFreeFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetVATSRightAreaFree condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetVATSRightAreaFreeConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetVATSRightAreaFree" (reference function), opcode 0x1203; this is the command's execute function,
// named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (optional TESObjectREFR) and evaluates GetVATSRightAreaFree on the calling reference with them.
bool Cmd_GetVATSRightAreaFree_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                      TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                      ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESObjectREFR* first = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_GetVATSRightAreaFreeConditionFunction(params, first, NULL, result);
}
}   // namespace ns_Script_GetVATSRightAreaFreeFunction

// @f4 0x140508be0
namespace ns_Script_GetVATSLeftAreaFreeFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetVATSLeftAreaFree condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetVATSLeftAreaFreeConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetVATSLeftAreaFree" (reference function), opcode 0x1204; this is the command's execute function,
// named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (optional TESObjectREFR) and evaluates GetVATSLeftAreaFree on the calling reference with them.
bool Cmd_GetVATSLeftAreaFree_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                     TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                     ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESObjectREFR* first = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_GetVATSLeftAreaFreeConditionFunction(params, first, NULL, result);
}
}   // namespace ns_Script_GetVATSLeftAreaFreeFunction

// @f4 0x140508c80
namespace ns_Script_GetVATSFrontAreaFreeFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetVATSFrontAreaFree condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetVATSFrontAreaFreeConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetVATSFrontAreaFree" (reference function), opcode 0x1206; this is the command's execute function,
// named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (optional TESObjectREFR) and evaluates GetVATSFrontAreaFree on the calling reference with them.
bool Cmd_GetVATSFrontAreaFree_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                      TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                      ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESObjectREFR* first = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_GetVATSFrontAreaFreeConditionFunction(params, first, NULL, result);
}
}   // namespace ns_Script_GetVATSFrontAreaFreeFunction

// @f4 0x140508d20
namespace ns_Script_GetVATSBackAreaFreeFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetVATSBackAreaFree condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetVATSBackAreaFreeConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetVATSBackAreaFree" (reference function), opcode 0x1205; this is the command's execute function,
// named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (optional TESObjectREFR) and evaluates GetVATSBackAreaFree on the calling reference with them.
bool Cmd_GetVATSBackAreaFree_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                     TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                     ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESObjectREFR* first = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_GetVATSBackAreaFreeConditionFunction(params, first, NULL, result);
}
}   // namespace ns_Script_GetVATSBackAreaFreeFunction

// @f4 0x140508dc0
namespace ns_Script_GetVATSBackRightAreaFreeFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetVATSBackRightAreaFree condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetVATSBackRightAreaFreeConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetVATSBackRightAreaFree" (reference function), opcode 0x1326; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (optional TESObjectREFR) and evaluates GetVATSBackRightAreaFree on the calling reference with
// them.
bool Cmd_GetVATSBackRightAreaFree_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                          TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                          ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESObjectREFR* first = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_GetVATSBackRightAreaFreeConditionFunction(params, first, NULL, result);
}
}   // namespace ns_Script_GetVATSBackRightAreaFreeFunction

// @f4 0x140508e60
namespace ns_Script_GetVATSBackLeftAreaFreeFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetVATSBackLeftAreaFree condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetVATSBackLeftAreaFreeConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetVATSBackLeftAreaFree" (reference function), opcode 0x1327; this is the command's execute function,
// named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (optional TESObjectREFR) and evaluates GetVATSBackLeftAreaFree on the calling reference with
// them.
bool Cmd_GetVATSBackLeftAreaFree_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                         TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                         ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESObjectREFR* first = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_GetVATSBackLeftAreaFreeConditionFunction(params, first, NULL, result);
}
}   // namespace ns_Script_GetVATSBackLeftAreaFreeFunction

// @f4 0x140508f00
namespace ns_Script_GetVATSRightMinusLeftAreaFreeFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetVATSRightMinusLeftAreaFree condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetVATSRightMinusLeftAreaFreeConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetVATSRightMinusLeftAreaFree" (reference function), opcode 0x1304; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (optional TESObjectREFR) and evaluates GetVATSRightMinusLeftAreaFree on the calling reference
// with them.
bool Cmd_GetVATSRightMinusLeftAreaFree_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                               TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                               ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESObjectREFR* first = NULL;
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        ConditionCheckParams params;
        params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
        return Script_GetVATSRightMinusLeftAreaFreeConditionFunction(params, first, NULL, result);
    }
    return false;
}
}   // namespace ns_Script_GetVATSRightMinusLeftAreaFreeFunction

// @f4 0x140508fa0
namespace ns_Script_GetVATSRightTargetVisibleFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetVATSRightTargetVisible condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetVATSRightTargetVisibleConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetVATSRightTargetVisible" (reference function), opcode 0x120a; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (TESObjectREFR) and evaluates GetVATSRightTargetVisible on the calling reference with them.
bool Cmd_GetVATSRightTargetVisible_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                           TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                           ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESObjectREFR* first = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_GetVATSRightTargetVisibleConditionFunction(params, first, NULL, result);
}
}   // namespace ns_Script_GetVATSRightTargetVisibleFunction

// @f4 0x140509040
namespace ns_Script_GetVATSLeftTargetVisibleFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetVATSLeftTargetVisible condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetVATSLeftTargetVisibleConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetVATSLeftTargetVisible" (reference function), opcode 0x120b; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (TESObjectREFR) and evaluates GetVATSLeftTargetVisible on the calling reference with them.
bool Cmd_GetVATSLeftTargetVisible_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                          TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                          ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESObjectREFR* first = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_GetVATSLeftTargetVisibleConditionFunction(params, first, NULL, result);
}
}   // namespace ns_Script_GetVATSLeftTargetVisibleFunction

// @f4 0x1405090e0
namespace ns_Script_GetVATSFrontTargetVisibleFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetVATSFrontTargetVisible condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetVATSFrontTargetVisibleConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetVATSFrontTargetVisible" (reference function), opcode 0x120d; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (TESObjectREFR) and evaluates GetVATSFrontTargetVisible on the calling reference with them.
bool Cmd_GetVATSFrontTargetVisible_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                           TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                           ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESObjectREFR* first = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_GetVATSFrontTargetVisibleConditionFunction(params, first, NULL, result);
}
}   // namespace ns_Script_GetVATSFrontTargetVisibleFunction

// @f4 0x140509180
namespace ns_Script_GetVATSBackTargetVisibleFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetVATSBackTargetVisible condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetVATSBackTargetVisibleConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetVATSBackTargetVisible" (reference function), opcode 0x120c; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (TESObjectREFR) and evaluates GetVATSBackTargetVisible on the calling reference with them.
bool Cmd_GetVATSBackTargetVisible_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                          TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                          ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESObjectREFR* first = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_GetVATSBackTargetVisibleConditionFunction(params, first, NULL, result);
}
}   // namespace ns_Script_GetVATSBackTargetVisibleFunction

// @f4 0x140509220
namespace ns_Script_GetVATSBackRightTargetVisibleFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetVATSBackRightTargetVisible condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetVATSBackRightTargetVisibleConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetVATSBackRightTargetVisible" (reference function), opcode 0x1328; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (optional TESObjectREFR) and evaluates GetVATSBackRightTargetVisible on the calling reference
// with them.
bool Cmd_GetVATSBackRightTargetVisible_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                               TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                               ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESObjectREFR* first = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_GetVATSBackRightTargetVisibleConditionFunction(params, first, NULL, result);
}
}   // namespace ns_Script_GetVATSBackRightTargetVisibleFunction

// @f4 0x1405092c0
namespace ns_Script_GetVATSBackLeftTargetVisibleFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetVATSBackLeftTargetVisible condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetVATSBackLeftTargetVisibleConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetVATSBackLeftTargetVisible" (reference function), opcode 0x1329; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (optional TESObjectREFR) and evaluates GetVATSBackLeftTargetVisible on the calling reference
// with them.
bool Cmd_GetVATSBackLeftTargetVisible_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                              TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                              ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESObjectREFR* first = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_GetVATSBackLeftTargetVisibleConditionFunction(params, first, NULL, result);
}
}   // namespace ns_Script_GetVATSBackLeftTargetVisibleFunction

// @f4 0x140509360
namespace ns_Script_GetVATSTargetLimbVisibleFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetVATSTargetLimbVisible condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetVATSTargetLimbVisibleConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetVATSTargetLimbVisible" (reference function), opcode 0x132a; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (optional TESObjectREFR) and evaluates GetVATSTargetLimbVisible on the calling reference with
// them.
bool Cmd_GetVATSTargetLimbVisible_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                          TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                          ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESObjectREFR* first = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_GetVATSTargetLimbVisibleConditionFunction(params, first, NULL, result);
}
}   // namespace ns_Script_GetVATSTargetLimbVisibleFunction

// @f4 0x140509980
namespace ns_Script_SetCritStageFunction {
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class TESFaction;
class TESWeather;
class Actor;

// src: public modding-community class name. The sky, which owns the current weather.
class Sky {
public:
    void TaskQueueInterface_QueueActorApplyCriticalStage(Actor* actor);                                 // tells the sky about the actor's new critical stage
    void TaskQueueInterface_QueueForceWeather(TESWeather* weather, bool forceOverride);  // forces the weather without a transition
};

extern Sky* TaskQueueInterface_pInstance;  // the sky

class Actor : public TESObjectREFR {
public:
    void Actor_SetCrimeTrackingFaction(TESFaction* faction);         // sets the actor's crime faction
    void Actor_SetCommandState(bool commandable, bool unk);  // sets whether the actor accepts commands
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

void Actor_SetCriticalStage(Actor* actor, uint32_t stage);  // sets the actor's critical stage

// src: STRING "SetCriticalStage" (reference function), opcode 0x120f; this is the command's execute function, named the
// way the modding community names command handlers (Cmd_<command>_Execute).
// Sets the calling actor's critical stage; other references are ignored.
bool Cmd_SetCriticalStage_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                  TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                  ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    Actor* actor = NULL;
    uint32_t stage = 0;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &stage)) {
        return false;
    }
    if (refObject) {
        actor = refObject->cFormType == 0x41 ? static_cast<Actor*>(refObject) : NULL;
    }
    if (actor) {
        Actor_SetCriticalStage(actor, stage);
        TaskQueueInterface_pInstance->TaskQueueInterface_QueueActorApplyCriticalStage(actor);
    }
    return true;
}
}   // namespace ns_Script_SetCritStageFunction

// @f4 0x140509a20
namespace ns_Script_IsInCritStageFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The IsInCriticalStage condition, evaluated into result with the parsed arguments as its parameters.
bool Script_IsInCritStageConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsInCriticalStage" (reference function), opcode 0x1210; this is the command's execute function, named
// the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (CriticalStage) and evaluates IsInCriticalStage on the calling reference with them.
bool Cmd_IsInCriticalStage_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t first = 0;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_IsInCritStageConditionFunction(params, reinterpret_cast<void*>(static_cast<intptr_t>(first)), NULL, result);
}
}   // namespace ns_Script_IsInCritStageFunction

// @f4 0x140509ab0
namespace ns_Script_RemoveFromAllFactionsFunction {
class TESFaction;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
struct FACTION_RANK;
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};
typedef BSTArray<FACTION_RANK, BSTArrayHeapAllocator> FactionRanks;

void BSTArrayBase_ctor(BSTArrayBase *) throw();
void BSTArrayBase_dtor(BSTArrayBase *) throw();
template <class T, unsigned N> class BSTSmallArrayHeapAllocator {
  unsigned capacity : 31;
  unsigned local : 1;
  union {
    T storage[N];
    T *heap;
  };

public:
  BSTSmallArrayHeapAllocator() {
    capacity = 0;
    local = 1;
  }
  T *data() { return local ? storage : heap; }
  void BSTSmallArrayHeapAllocatorCore_Deallocate() throw();
};
template <class T, unsigned N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, N>,
                      public BSTArrayBase {
public:
  BSTSmallArray() { BSTArrayBase_ctor(this); }
  ~BSTSmallArray() {
    if (this->data()) {
      this->BSTSmallArrayHeapAllocatorCore_Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  class iterator {
    T *item;

  public:
    iterator(T *p) : item(p) {}
    bool operator!=(const iterator &other) const { return item != other.item; }
    iterator &operator++() {
      ++item;
      return *this;
    }
    T &operator*() const { return *item; }
  };
  iterator begin() { return size == 0 ? 0 : this->data(); }
  iterator end() { return size == 0 ? 0 : this->data() + size; }
};
typedef BSTSmallArray<TESFaction *, 128> FactionArray;
void FactionUtil_CopyFactionArray(FactionArray &, const FactionRanks &) throw();

class TESActorBaseData {
public:
  bool GetUsesLeveledTemplate(unsigned int aCheckFlags) const throw();
  void SetFactionRank(TESFaction *apFaction, char acRank) throw();
  bool GetUnique() const { return ((uiFlags >> 5) & 1) != 0; }

  void *vtable;
  unsigned int uiFlags;
  char pad[0x44];
  FactionRanks FactionsA;
};
class TESActorBase {
public:
  char formData[0x68];
  TESActorBaseData actorData;
};
class TESNPC : public TESActorBase {};

class BSExtraData {
  char linksAndFlags[24];
};
class ExtraDataList {
public:
  void AddFactionChangesExtra() throw();
};
class ExtraFactionChanges : public BSExtraData {
public:
  void ExpelFromAllFactions(TESActorBase *apActorBase) throw();
};
BSExtraData *GetFactionChangesExtraData(const ExtraDataList *) throw();

class TESForm {
public:
  virtual ~TESForm();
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
  virtual void AddChange(unsigned int auiChangeFlags);
  char pad[0x12];
  unsigned char formType;
};
class TESObjectREFR : public TESForm {
public:
  char pad2[0x100 - 0x20];
  ExtraDataList *pExtraList;
};
class Actor : public TESObjectREFR {
public:
  TESNPC *GetNPC() const throw();
  TESActorBase *GetActorBase() const throw();
  void UpdateCachedFactionData() throw();
};

class Script {
public:
  static bool RemoveFromAllFactionsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                            TESObjectREFR *apRefObject, TESObjectREFR *apContainer,
                                            Script *apScript, ScriptLocals *apScriptLocals,
                                            float &afReturnValue, unsigned int &auiOffset);
};

// src: PC_PDB_2019 0x140509ab0
bool Script::RemoveFromAllFactionsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                           TESObjectREFR *apRefObject, TESObjectREFR *apContainer,
                                           Script *apScript, ScriptLocals *apScriptLocals,
                                           float &afReturnValue, unsigned int &auiOffset) {
  if (apRefObject) {
    Actor *pActor = apRefObject->formType == 0x41 ? static_cast<Actor *>(apRefObject) : 0;
    if (pActor) {
      pActor->AddChange(0x80000000);
      TESNPC *pNPC = pActor->GetNPC();
      if (pNPC && pNPC->actorData.GetUnique() && !pNPC->actorData.GetUsesLeveledTemplate(0xffffffff)) {
        TESActorBase *pBase = pActor->GetActorBase();
        FactionArray myfactionsA;
        FactionUtil_CopyFactionArray(myfactionsA, pBase->actorData.FactionsA);
        for (TESFaction *pFaction : myfactionsA)
          pNPC->actorData.SetFactionRank(pFaction, -1);
      } else {
        ExtraFactionChanges *pChanges =
            static_cast<ExtraFactionChanges *>(GetFactionChangesExtraData(pActor->pExtraList));
        if (!pChanges) {
          pActor->pExtraList->AddFactionChangesExtra();
          pChanges = static_cast<ExtraFactionChanges *>(GetFactionChangesExtraData(pActor->pExtraList));
        }
        pChanges->ExpelFromAllFactions(pActor->GetActorBase());
      }
      pActor->UpdateCachedFactionData();
    }
  }
  return true;
}
}   // namespace ns_Script_RemoveFromAllFactionsFunction

// @f4 0x140509ca0
namespace ns_Script_GetXPForNextLevelFunction {
struct CallFrame { uintptr_t storage[14]; };
void ConditionCheckParams_ctor_TESObjectREFR(CallFrame* control, const void* input);
uintptr_t Script_GetXPForNextLevelConditionFunction(CallFrame* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t Script_GetXPForNextLevelFunction(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame control;
    ConditionCheckParams_ctor_TESObjectREFR(&control, input);
    return Script_GetXPForNextLevelConditionFunction(&control, 0, 0, extra);
}
}   // namespace ns_Script_GetXPForNextLevelFunction

// @f4 0x140509ce0
namespace ns_Script_SetMinimalUseFunction {
// src: F03 script command ABI; target base-form type0x20 flag8 update.
struct BaseFormView{void* field0;void* field8;void* field10;unsigned short field18;unsigned char formType,field1b;unsigned field1c;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;void* field120;void* field128;unsigned char flags;};
struct ReferenceView{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;BaseFormView* base;};
extern bool Script_ParseParameters(void*,void*,unsigned*,ReferenceView*,void*,void*,void*,...);extern void* pPlayer_2;void PlayerCharacter_CheckForQuestTargetUpdate(void*,void*);
bool Script_SetMinimalUseFunction(void* params,void* data,ReferenceView* object,void* containing,void* script,void* events,double* result,unsigned* offset){unsigned value=0;if(!Script_ParseParameters(params,data,offset,object,containing,script,events,&value))return false;if(object){BaseFormView* form=object->base;if(form && form->formType==0x20){if(value)form->flags|=8;else form->flags&=~8;PlayerCharacter_CheckForQuestTargetUpdate(pPlayer_2,pPlayer_2);}}return true;}
}   // namespace ns_Script_SetMinimalUseFunction

// @f4 0x140509d80
namespace ns_Script_ShowQuestStagesFunction {
class TESObjectREFR;
class Script;
class TESQuestStage;
class QueuedPromoteQuestTask;

// src: PDB 1.10.155
template <class T>
struct NiPointer
{
    T* m_pObject;
};

extern void MemoryManager_Deallocate(void* apCbuffer, void* apBlock, bool abAligned);  // MemoryManager::Deallocate
extern void MemoryManager_UpdateInitState(void* apCbuffer, unsigned int* apuiInitFence);    // MemoryManager::UpdateInitState

// ConsoleLog singleton.
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

// Per-thread switch that mirrors script output to the console.
extern __declspec(thread) char Script_m_bSystemOutput;

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

// src: PDB 1.10.155
struct QUEST_DATA
{
    float fQuestDelayTime;
    unsigned short usFlags;
    unsigned char ucPriority;
    unsigned char ucQuestType;
};

// BSTArray<TESQuestStage*, BSTArrayHeapAllocator>  // src: PDB 1.10.155
template <class T, class Allocator>
class QuestStageArray : public Allocator, public BSTArrayBase
{
public:
    T* begin() const
    {
        T* p = nullptr;
        if (size != 0)
            p = (T*)data;
        return p;
    }

    T* end() const
    {
        T* p = nullptr;
        if (size != 0)
            p = (T*)data + size;
        return p;
    }
};

// src: PDB 1.10.155, fields placed at the offsets the disassembly reads
class TESQuest : public TESForm
{
public:
    unsigned char pad_0020[0xd0];
    QUEST_DATA data;                                                    // 0xf0
    unsigned int uiEventID;                                             // 0xf8
    QuestStageArray<TESQuestStage*, BSTArrayHeapAllocator> m_listStages;   // 0x100
    unsigned char pad_0118[0x1b8];
    NiPointer<QueuedPromoteQuestTask> spPromoteTask;                    // 0x2d0
};

// The dynamic string the script functions build their console lines in.
// src: PDB 1.10.155
struct BSStringT
{
    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;

    BSStringT() : pString(nullptr), sLen(0), sMaxLen(0) {}

    // Hands the buffer back to the game's memory manager.
    void Release()
    {
        char* pText = pString;
        if (pText != nullptr)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pText, false);
        }
    }
};

// Capture block of the callable that prints one stage and its log entries.
struct QuestStagePrinter
{
    BSStringT* pLine;
    char* pBuffer;
    TESQuest* pQuest;
};

extern const char str_empty[];
extern const char str_Quest_s_Running_Current_Stage_u[];   // "Quest: %s - Running - Current Stage: %u"
extern const char str_Quest_s_Stopped[];   // "Quest: %s - Stopped"

extern bool Script_ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
    unsigned int& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
    ScriptLocals* apScriptLocals, TESQuest** appQuest);                 // Script::ParseParameters
extern void BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(BSStringT* apString, const char* apFormat, ...);  // BSStringT::SPrintF
extern unsigned int TESQuest_GetCurrentStage(TESQuest* apQuest);                   // TESQuest::GetCurrentStage
// Q14: noalias models the same-TU lambda body's non-aliasing of pquest->m_listStages.
extern __declspec(noalias) int TESScriptFunctions_lambda_be15c2ae_operator_call(QuestStagePrinter* apPrinter, TESQuestStage* apStage);
extern void ConsoleLog_PrintLine(void* apLog, const char* apText);             // ConsoleLog::PrintLine

class Script
{
public:
    static bool ShowQuestStagesFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
        TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals,
        float& afReturnValue, unsigned int& auiOffset);
};

// src: PC_PDB_2019 0x140509d80
bool Script::ShowQuestStagesFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
    TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals,
    float& afReturnValue, unsigned int& auiOffset)
{
    TESQuest* pquest = nullptr;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript,
            apScriptLocals, &pquest))
    {
        return false;
    }

    BSStringT line;
    if (Script_m_bSystemOutput != 0 && pquest != nullptr)
    {
        if (((unsigned char)pquest->data.usFlags & 1) == 0 || ((unsigned char)(pquest->data.usFlags >> 7) & 1) != 0
            || pquest->spPromoteTask.m_pObject != nullptr)
        {
            BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(&line, str_Quest_s_Stopped, pquest->GetFormEditorID());
        }
        else
        {
            unsigned int uiCurrentStage = TESQuest_GetCurrentStage(pquest);
            BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(&line, str_Quest_s_Running_Current_Stage_u, pquest->GetFormEditorID(), uiCurrentStage);
        }

        const char* pText = line.pString != nullptr ? line.pString : str_empty;
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, pText);

        char buf[260];
        QuestStagePrinter printer;
        printer.pLine = &line;
        printer.pBuffer = buf;
        printer.pQuest = pquest;

        QuestStageArray<TESQuestStage*, BSTArrayHeapAllocator>& stages = pquest->m_listStages;
        TESQuestStage** pStage = stages.begin();
        TESQuestStage** pStageEnd = stages.end();
        for (; pStage != pStageEnd; ++pStage)
        {
            if (TESScriptFunctions_lambda_be15c2ae_operator_call(&printer, *pStage) != 1)
                break;
        }

        line.Release();
    }

    return true;
}
}   // namespace ns_Script_ShowQuestStagesFunction

// @f4 0x140509f50
namespace ns_Script_EvalActorTextures {
// Always true (a trivial override).
bool Script_EvalActorTextures()
{
    return true;
}
}   // namespace ns_Script_EvalActorTextures

// @f4 0x140509f60
namespace ns_Script_DisableAllMinesFunction {
// Always true (a trivial override).
bool Script_DisableAllMinesFunction()
{
    return true;
}
}   // namespace ns_Script_DisableAllMinesFunction

// @f4 0x14050a180
namespace ns_Script_ReceiveAnimEvent {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

class PlayerCharacter;

extern PlayerCharacter* pPlayer_2;  // the player

// A reference-counted animation graph manager (count at +8); the last release deletes it through slot 0, its scalar
// deleting destructor.
class AnimationGraphManagerRef {
public:
    virtual void DeleteThis(uint32_t flags);  // 0

    volatile long refCount;  // 08
};

// The animation graph manager holder part of a reference (+0x48); slot 4 (vtable offset 0x20) hands out the manager.
class AnimationGraphHolderVirtuals4 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool GetAnimationGraphManager(AnimationGraphManagerRef** manager);  // 4
};

// Sends an animation event (with an optional argument) through a graph manager.
bool BGSAnimationSystemUtils_NotifySinksAnimEvent(AnimationGraphManagerRef** manager, const char* eventName, const char* argument, TESObjectREFR* ref);

// src: STRING "RecvAnimEvent" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Sends an animation event to the calling reference (or the player) through its animation graph manager.
bool Cmd_RecvAnimEvent_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                               TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                               ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char eventName[512];
    char argument[512] = "";
    const bool parsed = Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals,
                                      eventName, argument);
    if (parsed) {
        AnimationGraphManagerRef* manager = NULL;
        if (!refObject) {
            refObject = reinterpret_cast<TESObjectREFR*>(pPlayer_2);
        }
        if (refObject && reinterpret_cast<AnimationGraphHolderVirtuals4*>(reinterpret_cast<char*>(refObject) + 0x48)->GetAnimationGraphManager(&manager)) {
            if (!BGSAnimationSystemUtils_NotifySinksAnimEvent(&manager, eventName, argument, refObject)) {
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Unable to Call Notify properly for unspecified reason.");
            }
        } else {
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("No reference selected or it has no animation graph manager.");
        }
        AnimationGraphManagerRef* held = manager;
        if (held && _InterlockedExchangeAdd(&held->refCount, -1) - 1 == 0) {
            held->DeleteThis(1);
        }
    }
    return parsed;
}
}   // namespace ns_Script_ReceiveAnimEvent

// @f4 0x14050a500
namespace ns_Script_CreateEventA {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;
class BGSKeyword;
class BGSLocation;

// stand-in: the story manager event a script sends through a keyword
struct BGSScriptEvent {
    void BGSScriptEvent_ctor(BGSKeyword* keyword, BGSLocation* location, TESObjectREFR* ref1, TESObjectREFR* ref2,
        int32_t value1, int32_t value2);    // constructor

    uint8_t data[0x20];
};

// stand-in: the story event manager
class BGSStoryEventManager {
public:
    void AddEvent(uint32_t eventID, BGSScriptEvent* event);    // queues the event
};

BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance();  // the story event manager singleton
extern uint32_t BGSScriptEvent_uiIndex;          // the event ID of a script event

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: CreateEvent)
bool Cmd_CreateEvent_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    BGSKeyword* keyword = 0;
    BGSLocation* location = 0;
    TESObjectREFR* ref1 = 0;
    TESObjectREFR* ref2 = 0;
    int32_t value1 = 0;
    int32_t value2 = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals,
            &keyword, &location, &ref1, &ref2, &value1, &value2))
        return false;
    BGSScriptEvent event;
    event.BGSScriptEvent_ctor(keyword, location, ref1, ref2, value1, value2);
    BSTSingletonImplicit_BGSStoryEventManager_QInstance()->AddEvent(BGSScriptEvent_uiIndex, &event);
    return true;
}
}   // namespace ns_Script_CreateEventA

// @f4 0x14050a600
namespace ns_Script_SetRelationshipRankFunction {
struct SCRIPT_PARAMETER;
class ScriptLocals;
class TESNPC;
class Actor;

class TESObjectREFR
{
public:
    Actor* AsActor() { return cFormType == 0x41 ? (Actor*)this : 0; }
    char pad00[0x1a];
    unsigned char cFormType;
};

class Actor : public TESObjectREFR
{
public:
    TESNPC* GetNPC() const;
    void ClearCachedFactionFightReaction(Actor* apTarget);
};

class BGSRelationship
{
public:
    enum RELATIONSHIP_LEVEL
    {
        RL_LOVER,
        RL_ALLY,
        RL_CONFIDANT,
        RL_FRIEND,
        RL_ACQUAINTANCE,
        RL_RIVAL,
        RL_FOE,
        RL_ENEMY,
        RL_ARCHNEMESIS,
        RL_COUNT
    };
    static RELATIONSHIP_LEVEL NumericValueToRelationship(int aiValue);
    static RELATIONSHIP_LEVEL GetRelationshipLevel(const TESNPC* apNPC1, const TESNPC* apNPC2);
    static BGSRelationship* SetRelationshipLevel(TESNPC* apNPC1, TESNPC* apNPC2, RELATIONSHIP_LEVEL aeLevel);
};

// relationship level -> rank number
extern const uint32_t BGSRelationship_iNumericValueForRelationShip[];

extern uint32_t BGSRelationshipChangeRankEvent_uiIndex;

class BGSRelationshipChangeRankEvent
{
public:
    BGSRelationshipChangeRankEvent(TESObjectREFR* apRef1, TESObjectREFR* apRef2, uint32_t auiOldRank, uint32_t auiNewRank);
    static uint32_t GetEventType() { return BGSRelationshipChangeRankEvent_uiIndex; }

    TESObjectREFR* pRef1;
    TESObjectREFR* pRef2;
    uint32_t uiOldRank;
    uint32_t uiNewRank;
};

class BGSStoryEventManager
{
public:
    template <class T>
    uint32_t AddEvent(const T& arEvent) { return AddEvent(T::GetEventType(), &arEvent); }
protected:
    uint32_t AddEvent(uint32_t auiType, const void* apEvent);
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, uint32_t& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool SetRelationshipRankFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset);
};

// src: PC_PDB_2019 0x14050a600
bool Script::SetRelationshipRankFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    bool bResult = true;
    Actor* pactor = apRefObject ? apRefObject->AsActor() : 0;
    if (pactor)
    {
        Actor* pTarget = 0;
        int ilevel = 0;
        TESNPC* pNPC = pactor->GetNPC();
        ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pTarget, &ilevel);
        if (pTarget)
        {
        TESNPC* pTargetNPC = pTarget->GetNPC();
        BGSRelationship::RELATIONSHIP_LEVEL eNew = BGSRelationship::NumericValueToRelationship(ilevel);
        if (eNew < BGSRelationship::RL_COUNT)
        {
            BGSRelationship::RELATIONSHIP_LEVEL eOld = BGSRelationship::GetRelationshipLevel(pNPC, pTargetNPC);
            BGSRelationship::SetRelationshipLevel(pNPC, pTargetNPC, eNew);
            pactor->ClearCachedFactionFightReaction(pTarget);
            if (eNew != eOld)
            {
                BGSRelationshipChangeRankEvent changerelationshipEvent(pactor, pTarget, BGSRelationship_iNumericValueForRelationShip[eOld], BGSRelationship_iNumericValueForRelationShip[eNew]);
                BSTSingletonImplicit<BGSStoryEventManager>::QInstance().AddEvent(changerelationshipEvent);
            }
        }
        }
        else
            bResult = false;
    }
    return bResult;
}
}   // namespace ns_Script_SetRelationshipRankFunction

// @f4 0x14050a780
namespace ns_Script_GetRelationshipRankFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class Actor;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetRelationshipRank condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetRelationshipRankConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetRelationshipRank" (reference function), opcode 0x1193; this is the command's execute function,
// named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Actor) and evaluates GetRelationshipRank on the calling reference with them.
bool Cmd_GetRelationshipRank_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                     TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                     ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    Actor* first = NULL;
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        ConditionCheckParams params;
        params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
        return Script_GetRelationshipRankConditionFunction(params, first, NULL, result);
    }
    return false;
}
}   // namespace ns_Script_GetRelationshipRankFunction

// @f4 0x14050a820
namespace ns_Script_StartSceneFunction {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: TESQuest
class TESQuest {
public:
    bool IsRunning() const { return (m_flags & 1) != 0; }
    bool IsStopping() const { return ((m_flags >> 7) & 1) != 0; }

    uint8_t pad000[0xf4];
    uint16_t m_flags;                   // 0f4
    uint8_t pad0f6[0x2d0 - 0xf6];
    void* m_pendingStart;               // 2d0
};

// stand-in: BGSScene
class BGSScene {
public:
    void ResetAllSceneActions();               // resets the scene
    void SetSceneActive(bool start);     // starts or stops the scene

    uint8_t pad00[0xa8];
    TESQuest* m_parentQuest;            // a8
    uint8_t padb0[0xd0 - 0xb0];
    uint32_t m_startPhase;              // d0
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: StartScene)
bool Cmd_StartScene_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    BGSScene* scene = 0;
    uint32_t phase = 0;
    if (Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &scene, &phase)) {
        if (scene) {
            TESQuest* quest = scene->m_parentQuest;
            if (quest && quest->IsRunning() && !quest->IsStopping() && !quest->m_pendingStart) {
                scene->ResetAllSceneActions();
                scene->SetSceneActive(true);
                scene->m_startPhase = phase;
            }
        }
        return true;
    }
    return false;
}
}   // namespace ns_Script_StartSceneFunction

// @f4 0x14050a8e0
namespace ns_Script_StopSceneFunction {
struct ScriptParameter;
struct Script;
struct ScriptEventList;
struct ScriptReference;

struct ScriptCondition
{
    void* vtable;
    void* next;
    uint64_t comparisonValue;
    uint64_t functionArguments;
    uint32_t functionIndex;
    uint32_t runOnType;
    uint32_t flags;
};

bool Script_ParseParameters(const ScriptParameter* parameters, const uint8_t* bytecode,
    uint32_t* cursor, ScriptReference* callingReference, ScriptReference* targetReference,
    Script* script, ScriptEventList* events, ScriptCondition** condition);

bool Script_StopSceneFunction(const ScriptParameter* parameters, const uint8_t* bytecode,
    ScriptReference* callingReference, ScriptReference* targetReference, Script* script,
    ScriptEventList* events, void* commandResult, uint32_t* cursor)
{
    ScriptCondition* condition = 0;
    if (Script_ParseParameters(parameters, bytecode, cursor, callingReference, targetReference,
            script, events, &condition))
    {
        if (condition)
            condition->flags |= 0x100000;
        return true;
    }
    return false;
}
}   // namespace ns_Script_StopSceneFunction

// @f4 0x14050a950
namespace ns_Script_GetSceneActiveFunction {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: TESForm
class TESForm {
public:
    uint8_t pad00[0x14];
    uint32_t m_formID;                  // 14
};

// stand-in: BGSScene
class BGSScene : public TESForm {
};

// stand-in: what a condition function is evaluated on
struct ConditionCheckParams {
    void ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subject);     // the constructor: subject reference, no target

    uint8_t data[0x70];
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
bool Script_GetSceneActiveConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);   // the condition

// src: string in the executable (console command table: IsScenePlaying)
bool Cmd_IsScenePlaying_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    BGSScene* scene = 0;
    if (Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &scene)) {
        ConditionCheckParams params;
        params.ConditionCheckParams_ctor_TESObjectREFR(thisObj);
        const uint32_t sceneID = scene ? scene->m_formID : 0;
        return Script_GetSceneActiveConditionFunction(params, (void*)(uintptr_t)sceneID, 0, result);
    }
    return false;
}
}   // namespace ns_Script_GetSceneActiveFunction

// @f4 0x14050aa00
namespace ns_Script_GetSceneActionCompletedFunction {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class Script;
class ScriptLocals;

// stand-in: TESForm (only the form id is used here)
class TESForm {
public:
    void* m_vtable;                     // 00
    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;                  // 14
};

class BGSScene : public TESForm {};

// stand-in: what a condition function is evaluated on
struct ConditionCheckParams {
    void ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subject);     // the constructor: subject reference, no target

    uint8_t data[0x70];
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
bool Script_GetSceneActionCompletedConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);  // the condition

// src: string in the executable (console command table: IsSceneActionComplete)
bool Cmd_IsSceneActionComplete_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    BGSScene* scene = 0;
    uint32_t actionIndex = 0;
    if (Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &scene,
            &actionIndex)) {
        ConditionCheckParams params;
        params.ConditionCheckParams_ctor_TESObjectREFR(thisObj);
        return Script_GetSceneActionCompletedConditionFunction(params, (void*)(uintptr_t)(scene ? scene->m_formID : 0), (void*)(uintptr_t)actionIndex, result);
    }
    return false;
}
}   // namespace ns_Script_GetSceneActionCompletedFunction

// @f4 0x14050aac0
namespace ns_Script_GetIsInSceneFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetMovementSpeed condition: the subject's movement speed.
bool Script_GetIsInSceneConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetMovementSpeed", opcode 0x126f; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Checks the (empty) argument list, then evaluates the condition on the calling reference.
bool Script_GetIsInSceneFunction(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                  TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                  ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals)) {
        ConditionCheckParams params;
        params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
        return Script_GetIsInSceneConditionFunction(params, NULL, NULL, result);
    }
    return false;
}
}   // namespace ns_Script_GetIsInSceneFunction

// @f4 0x14050ab40
namespace ns_Script_GetRefTypeDeadCountFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class BGSLocation;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetRefTypeDeadCount condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetRefTypeDeadCountConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetRefTypeDeadCount", opcode 0x124f; this is the command's execute function, named the way the
// modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Location, RefType) and evaluates GetRefTypeDeadCount on the calling reference with them.
bool Cmd_GetRefTypeDeadCount_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                     TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                     ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    BGSLocation* first = NULL;
    TESForm* second = NULL;
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first, &second)) {
        ConditionCheckParams params;
        params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
        return Script_GetRefTypeDeadCountConditionFunction(params, first, second, result);
    }
    return false;
}
}   // namespace ns_Script_GetRefTypeDeadCountFunction

// @f4 0x14050abf0
namespace ns_Script_GetRefTypeAliveCountFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class BGSLocation;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetRefTypeAliveCount condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetRefTypeAliveCountConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetRefTypeAliveCount", opcode 0x1250; this is the command's execute function, named the way the
// modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Location, RefType) and evaluates GetRefTypeAliveCount on the calling reference with them.
bool Cmd_GetRefTypeAliveCount_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                      TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                      ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    BGSLocation* first = NULL;
    TESForm* second = NULL;
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first, &second)) {
        ConditionCheckParams params;
        params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
        return Script_GetRefTypeAliveCountConditionFunction(params, first, second, result);
    }
    return false;
}
}   // namespace ns_Script_GetRefTypeAliveCountFunction

// @f4 0x14050aca0
namespace ns_Script_GetInContainerFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetInContainer condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetInContainerConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetInContainer" (reference function), opcode 0x1270; this is the command's execute function, named
// the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (TESObjectREFR) and evaluates GetInContainer on the calling reference with them.
bool Cmd_GetInContainer_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESObjectREFR* first = NULL;
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        ConditionCheckParams params;
        params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
        return Script_GetInContainerConditionFunction(params, first, NULL, result);
    }
    return false;
}
}   // namespace ns_Script_GetInContainerFunction

// @f4 0x14050ad40
namespace ns_Script_IsLocationLoadedFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class BGSLocation;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The IsLocationLoaded condition, evaluated into result with the parsed arguments as its parameters.
bool Script_IsLocationLoadedConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsLocationLoaded", opcode 0x1271; this is the command's execute function, named the way the modding
// community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Location) and evaluates IsLocationLoaded on the calling reference with them.
bool Cmd_IsLocationLoaded_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                  TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                  ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    BGSLocation* first = NULL;
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        ConditionCheckParams params;
        params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
        return Script_IsLocationLoadedConditionFunction(params, first, NULL, result);
    }
    return false;
}
}   // namespace ns_Script_IsLocationLoadedFunction

// @f4 0x14050ade0
namespace ns_Script_IsLocAliasLoadedFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The IsLocationAliasLoaded condition, evaluated into result with the parsed arguments as its parameters.
bool Script_IsLocAliasLoadedConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsLocationAliasLoaded", opcode 0x1272; this is the command's execute function, named the way the
// modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (QuestAlias) and evaluates IsLocationAliasLoaded on the calling reference with them.
bool Cmd_IsLocationAliasLoaded_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                       TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                       ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t first = 0xFFFFFFFF;
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        ConditionCheckParams params;
        params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
        return Script_IsLocAliasLoadedConditionFunction(params, reinterpret_cast<void*>(static_cast<uintptr_t>(first)), NULL, result);
    }
    return false;
}
}   // namespace ns_Script_IsLocAliasLoadedFunction

// @f4 0x14050ae80
namespace ns_Script_GetLocationClearedFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class BGSLocation;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetLocationCleared condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetLocationClearedConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetLocationCleared", opcode 0x10fa; this is the command's execute function, named the way the modding
// community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Location) and evaluates GetLocationCleared on the calling reference with them.
bool Cmd_GetLocationCleared_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                    TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                    ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    BGSLocation* first = NULL;
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        ConditionCheckParams params;
        params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
        return Script_GetLocationClearedConditionFunction(params, first, NULL, result);
    }
    return false;
}
}   // namespace ns_Script_GetLocationClearedFunction

// @f4 0x14050af20
namespace ns_Script_SetLocationClearedFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class BGSLocation {
public:
    void SetLocationCleared(bool cleared);  // marks the location cleared or not
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetLocationCleared", opcode 0x10fb; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Marks the location cleared (nonzero) or not cleared (zero).
bool Cmd_SetLocationCleared_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                    TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                    ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    BGSLocation* location = NULL;
    int32_t cleared = 0;
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &location, &cleared)) {
        if (location) {
            location->SetLocationCleared(cleared != 0);
        }
        return true;
    }
    return false;
}
}   // namespace ns_Script_SetLocationClearedFunction

// @f4 0x14050afa0
namespace ns_Script_GetLocAliasClearedFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetLocationAliasCleared condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetLocAliasClearedConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetLocationAliasCleared", opcode 0x1256; this is the command's execute function, named the way the
// modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (QuestAlias) and evaluates GetLocationAliasCleared on the calling reference with them.
bool Cmd_GetLocationAliasCleared_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                         TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                         ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t first = 0xFFFFFFFF;
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        ConditionCheckParams params;
        params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
        return Script_GetLocAliasClearedConditionFunction(params, reinterpret_cast<void*>(static_cast<uintptr_t>(first)), NULL, result);
    }
    return false;
}
}   // namespace ns_Script_GetLocAliasClearedFunction

// @f4 0x14050b040
namespace ns_Script_SetLocAliasClearedFunction {
uint64_t Script_ParseParameters(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t TESQuest_GetAliasedLoc(uint64_t, uint32_t);
uint64_t BGSLocation_SetLocationCleared(uint64_t, bool);

extern __declspec(thread) uint64_t Script_pScopeQuest;

uint8_t Script_SetLocAliasClearedFunction(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6, uint64_t arg7, uint64_t arg8)
{
    uint32_t outputValue1;
    uint32_t outputValue2;
    outputValue1 = 0xffffffffu;
    outputValue2 = 0;
    const uint64_t callResult781 = Script_ParseParameters(arg1, arg2, arg8, arg3, arg4, arg5, arg6, reinterpret_cast<uintptr_t>(&outputValue1), reinterpret_cast<uintptr_t>(&outputValue2));
    if (!(static_cast<uint8_t>(callResult781) == 0)) {
        const uint64_t value1111 = Script_pScopeQuest;
        if (!(value1111 == 0)) {
            const uint32_t value1201 = outputValue1;
            const uint64_t callResult1241 = TESQuest_GetAliasedLoc(value1111, value1201);
            if (!(callResult1241 == 0)) {
                const uint32_t value1341 = outputValue2;
                BGSLocation_SetLocationCleared(callResult1241, value1341 != 0);
            }
        }
        return 1;
    } else {
        return 0;
    }
}
}   // namespace ns_Script_SetLocAliasClearedFunction

// @f4 0x14050b0f0
namespace ns_Script_GetLocAliasRefTypeDeadCountFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetLocationAliasRefTypeDeadCount condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetLocAliasRefTypeDeadCountConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetLocationAliasRefTypeDeadCount", opcode 0x1258; this is the command's execute function, named the
// way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (QuestAlias, RefType) and evaluates GetLocationAliasRefTypeDeadCount on the calling reference
// with them.
bool Cmd_GetLocationAliasRefTypeDeadCount_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                                  TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                                  ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t first = 0xFFFFFFFF;
    TESForm* second = NULL;
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first, &second)) {
        ConditionCheckParams params;
        params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
        return Script_GetLocAliasRefTypeDeadCountConditionFunction(params, reinterpret_cast<void*>(static_cast<uintptr_t>(first)), second, result);
    }
    return false;
}
}   // namespace ns_Script_GetLocAliasRefTypeDeadCountFunction

// @f4 0x14050b1a0
namespace ns_Script_GetLocAliasRefTypeAliveCountFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetLocationAliasRefTypeDeadCount condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetLocAliasRefTypeAliveCountConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetLocationAliasRefTypeDeadCount", opcode 0x1258; this is the command's execute function, named the
// way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (QuestAlias, RefType) and evaluates GetLocationAliasRefTypeDeadCount on the calling reference
// with them.
bool Script_GetLocAliasRefTypeAliveCountFunction(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                                  TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                                  ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t first = 0xFFFFFFFF;
    TESForm* second = NULL;
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first, &second)) {
        ConditionCheckParams params;
        params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
        return Script_GetLocAliasRefTypeAliveCountConditionFunction(params, reinterpret_cast<void*>(static_cast<uintptr_t>(first)), second, result);
    }
    return false;
}
}   // namespace ns_Script_GetLocAliasRefTypeAliveCountFunction

// @f4 0x14050b250
namespace ns_Script_ForceRefIntoAliasFunction {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;
class QueuedPromoteQuestTask;

struct QUEST_DATA
{
    float fQuestDelayTime;  // 0x0
    unsigned short usFlags; // 0x4, bit 0 = running, bit 7 = stopping
    char cPriority;         // 0x6
    char eType;             // 0x7
};

// Only the members this function reads are named.
class TESQuest
{
public:
    void ForceRefIntoAlias(unsigned int auiAliasID, TESObjectREFR* apRef);

    bool IsRunning() const { return (data.usFlags & 1) != 0; }
    bool IsStopping() const { return ((data.usFlags >> 7) & 1) != 0; }

    uint8_t unk000[0xf0];
    QUEST_DATA data;                       // 0x0f0
    unsigned int uiEventID;                // 0x0f8
    uint8_t unk0fc[0x2d0 - 0xfc];
    QueuedPromoteQuestTask* spPromoteTask; // 0x2d0, set while the quest waits to be promoted
};

// The quest whose script is running on this thread. The published symbols do not name it.
extern __declspec(thread) TESQuest* Script_pScopeQuest;

class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset,
                                TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                ScriptLocals* apScriptLocals, ...);
    static bool ForceRefIntoAliasFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                          TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                          ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

// Console and script function ForceRefIntoAlias: puts the calling reference into an alias of the quest that owns the
// running script. The quest has to be running, not stopping and not waiting for promotion.
// src: PC_PDB_2019 0x14050b250
bool Script::ForceRefIntoAliasFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                       TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                       ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    bool bResult = false;
    unsigned int uialiasID = 0xffffffff;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals,
                        &uialiasID))
    {
        bResult = true;
        TESQuest* pQuest = Script_pScopeQuest;
        if (pQuest && pQuest->IsRunning() && !pQuest->IsStopping() && !pQuest->spPromoteTask && apRefObject)
        {
            pQuest->ForceRefIntoAlias(uialiasID, apRefObject);
        }
    }
    return bResult;
}
}   // namespace ns_Script_ForceRefIntoAliasFunction

// @f4 0x14050b310
namespace ns_Script_ForceLocIntoAliasFunction {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;
class QueuedPromoteQuestTask;
class BGSLocation;

struct QUEST_DATA
{
    float fQuestDelayTime;  // 0x0
    unsigned short usFlags; // 0x4, bit 0 = running, bit 7 = stopping
    char cPriority;         // 0x6
    char eType;             // 0x7
};

// Only the members this function reads are named.
class TESQuest
{
public:
    void ForceRefIntoAlias(unsigned int auiAliasID, TESObjectREFR* apRef);
    void ForceLocIntoAlias(unsigned int auiAliasID, BGSLocation* apLocation);

    bool IsRunning() const { return (data.usFlags & 1) != 0; }
    bool IsStopping() const { return ((data.usFlags >> 7) & 1) != 0; }

    uint8_t unk000[0xf0];
    QUEST_DATA data;                       // 0x0f0
    unsigned int uiEventID;                // 0x0f8
    uint8_t unk0fc[0x2d0 - 0xfc];
    QueuedPromoteQuestTask* spPromoteTask; // 0x2d0, set while the quest waits to be promoted
};

// The quest whose script is running on this thread. The published symbols do not name it.
extern __declspec(thread) TESQuest* Script_pScopeQuest;

class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset,
                                TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                ScriptLocals* apScriptLocals, ...);
    static bool ForceLocIntoAliasFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                          TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                          ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

// Console and script function ForceLocIntoAlias: puts a location into an alias of the quest that owns the running
// script. The quest has to be running, not stopping and not waiting for promotion.
// src: PC_PDB_2019 0x14050b310
bool Script::ForceLocIntoAliasFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                       TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                       ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    bool bResult = false;
    BGSLocation* pLocation = 0;
    unsigned int uialiasID = 0xffffffff;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals,
                        &pLocation, &uialiasID))
    {
        bResult = true;
        TESQuest* pQuest = Script_pScopeQuest;
        if (pQuest && pQuest->IsRunning() && !pQuest->IsStopping() && !pQuest->spPromoteTask && pLocation)
        {
            pQuest->ForceLocIntoAlias(uialiasID, pLocation);
        }
    }
    return bResult;
}
}   // namespace ns_Script_ForceLocIntoAliasFunction

// @f4 0x14050b3e0
namespace ns_Script_ClearAliasFunction {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: BGSBaseAlias (only the flags are used here)
struct BGSBaseAlias {
    bool IsOptional() const { return (m_flags >> 1) & 1; }

    uint8_t pad00[0x1c];
    uint32_t m_flags;                   // 1c
};

// stand-in: TESQuest
class TESQuest {
public:
    bool IsRunning() const { return (m_flags & 1) != 0; }
    bool IsStopping() const { return (m_flags >> 7) & 1; }

    BGSBaseAlias* GetRefAlias(int32_t aliasID);   // the alias with this ID
    void ClearRefAlias(BGSBaseAlias* alias);        // clears what the alias holds

    uint8_t pad00[0xf4];
    uint16_t m_flags;                   // f4
    uint8_t pad0f6[0x2d0 - 0xf6];
    void* m_startupEvent;               // 2d0 (set while the quest is still starting up)
};

extern __declspec(thread) TESQuest* Script_pScopeQuest;  // the quest whose script runs on this thread

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: EmptyRefAlias)
bool Cmd_EmptyRefAlias_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    int32_t aliasID = -1;
    if (Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &aliasID)) {
        TESQuest* quest = Script_pScopeQuest;
        if (quest && quest->IsRunning() && !quest->IsStopping() && !quest->m_startupEvent) {
            BGSBaseAlias* alias = quest->GetRefAlias(aliasID);
            if (alias->IsOptional())
                quest->ClearRefAlias(alias);
        }
        return true;
    }
    return false;
}
}   // namespace ns_Script_ClearAliasFunction

// @f4 0x14050b4b0
namespace ns_Script_InDialogueWithPlayerFunction {
struct CallFrame { uintptr_t storage[14]; };
void ConditionCheckParams_ctor_TESObjectREFR(CallFrame* control, const void* input);
uintptr_t Script_InDialogueWithPlayerConditionFunction(CallFrame* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t Script_InDialogueWithPlayerFunction(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame control;
    ConditionCheckParams_ctor_TESObjectREFR(&control, input);
    return Script_InDialogueWithPlayerConditionFunction(&control, 0, 0, extra);
}
}   // namespace ns_Script_InDialogueWithPlayerFunction

// @f4 0x14050b4f0
namespace ns_Script_IsPlayerInConversationFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_IsPlayerInConversationConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_IsPlayerInConversationFunction(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_IsPlayerInConversationConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_IsPlayerInConversationFunction

// @f4 0x14050b530
namespace ns_Script_IsInDialogueCameraFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_IsInDialogueCameraConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_IsInDialogueCameraFunction(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_IsInDialogueCameraConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_IsInDialogueCameraFunction

// @f4 0x14050b570
namespace ns_Script_UseLeftSideCameraFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_UseLeftSideCameraConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_UseLeftSideCameraFunction(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_UseLeftSideCameraConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_UseLeftSideCameraFunction

// @f4 0x14050b5b0
namespace ns_Script_IsTryingEventCameraFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_IsTryingEventCameraConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_IsTryingEventCameraFunction(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_IsTryingEventCameraConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_IsTryingEventCameraFunction

// @f4 0x14050b5f0
namespace ns_Script_IsMyDialogueTargetPlayerFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_IsMyDialogueTargetPlayerConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_IsMyDialogueTargetPlayerFunction(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_IsMyDialogueTargetPlayerConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_IsMyDialogueTargetPlayerFunction

// @f4 0x14050b630
namespace ns_Script_IsMyDialogueTargetActorFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_IsMyDialogueTargetActorConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_IsMyDialogueTargetActorFunction(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_IsMyDialogueTargetActorConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_IsMyDialogueTargetActorFunction

// @f4 0x14050b670
namespace ns_Script_GetDialogueTargetDistanceFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_GetDialogueTargetDistanceConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_GetDialogueTargetDistanceFunction(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_GetDialogueTargetDistanceConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_GetDialogueTargetDistanceFunction

// @f4 0x14050b900
namespace ns_Script_FastTravelFunction {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);  // parses the command's parameters

// stand-in: ObjectRefHandle (a handle to a reference)
struct ObjectRefHandle {
    ObjectRefHandle() : m_handle(0) {}
    ObjectRefHandle(const ObjectRefHandle& other) : m_handle(other.m_handle) {}

    uint32_t m_handle;                  // 00
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    ObjectRefHandle GetHandle();    // the reference's handle
};

// stand-in: PlayerCharacter
class PlayerCharacter : public TESObjectREFR {
public:
    void QueueFastTravel(const ObjectRefHandle& marker, bool arg2);  // fast travels to a map marker
};

extern PlayerCharacter* pPlayer_2;              // the player

// src: string in the executable (console command table: FastTravel)
bool Cmd_FastTravel_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESObjectREFR* marker = 0;
    if (Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &marker)) {
        if (marker) {
            PlayerCharacter* player = pPlayer_2;
            player->QueueFastTravel(marker->GetHandle(), true);
            return true;
        }
        return true;
    }
    return false;
}
}   // namespace ns_Script_FastTravelFunction

// @f4 0x14050b9a0
namespace ns_Script_GetIsFlying {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_GetIsFlyingConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_GetIsFlying(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_GetIsFlyingConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_GetIsFlying

// @f4 0x14050b9e0
namespace ns_Script_GetFlyingState {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_GetFlyingStateConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_GetFlyingState(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_GetFlyingStateConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_GetFlyingState

// @f4 0x14050ba20
namespace ns_Script_GetIsInjured {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_GetIsInjuredConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_GetIsInjured(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_GetIsInjuredConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_GetIsInjured

// @f4 0x14050ba60
namespace ns_Script_GetIsCrashLandRequest {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_GetIsCrashLandRequestConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_GetIsCrashLandRequest(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_GetIsCrashLandRequestConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_GetIsCrashLandRequest

// @f4 0x14050baa0
namespace ns_Script_GetIsHastyLandRequest {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_GetIsHastyLandRequestConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_GetIsHastyLandRequest(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_GetIsHastyLandRequestConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_GetIsHastyLandRequest

// @f4 0x14050bae0
namespace ns_Script_HasAssociationTypeIdFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class Actor;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The HasAssociationType condition, evaluated into result with the parsed arguments as its parameters.
bool Script_HasAssociationTypeIdConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "HasAssociationType" (reference function), opcode 0x1102; this is the command's execute function,
// named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Actor, AssociationType) and evaluates HasAssociationType on the calling reference with them.
bool Cmd_HasAssociationType_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                    TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                    ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    Actor* first = NULL;
    TESForm* second = NULL;
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first, &second)) {
        ConditionCheckParams params;
        params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
        return Script_HasAssociationTypeIdConditionFunction(params, first, second, result);
    }
    return false;
}
}   // namespace ns_Script_HasAssociationTypeIdFunction

// @f4 0x14050bb90
namespace ns_Script_HasFamilyRelationshipFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class Actor;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The HasFamilyRelationship condition, evaluated into result with the parsed arguments as its parameters.
bool Script_HasFamilyRelationshipConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "HasFamilyRelationship" (short name "Family", reference function), opcode 0x1103; this is the
// command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Actor) and evaluates HasFamilyRelationship on the calling reference with them.
bool Cmd_HasFamilyRelationship_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                       TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                       ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    Actor* first = NULL;
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        ConditionCheckParams params;
        params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
        return Script_HasFamilyRelationshipConditionFunction(params, first, NULL, result);
    }
    return false;
}
}   // namespace ns_Script_HasFamilyRelationshipFunction

// @f4 0x14050bc30
namespace ns_Script_HasParentRelationshipFunction {
struct ScriptParameter;
struct TESObjectREFR;
struct Script;
struct ScriptLocals;
struct ConditionCheckParams;

typedef std::aligned_storage<0x68, 8>::type ConditionParamStorage;

bool Script_ParseParameters(const ScriptParameter* parameters, const uint8_t* bytecode, uint32_t* offset,
                  TESObjectREFR* subject, TESObjectREFR* containingReference, Script* script,
                  ScriptLocals* locals, TESObjectREFR** parent);
ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* context, TESObjectREFR* subject);
bool Script_HasParentRelationshipConditionFunction(ConditionCheckParams* context, TESObjectREFR* parent, const void* unused, float* result);

bool Script_HasParentRelationshipFunction(const ScriptParameter* parameters, const uint8_t* bytecode, TESObjectREFR* subject,
                   TESObjectREFR* containingReference, Script* script, ScriptLocals* locals,
                   float* result, uint32_t* offset)
{
    TESObjectREFR* parent = nullptr;
    if (Script_ParseParameters(parameters, bytecode, offset, subject, containingReference, script, locals, &parent))
    {
        ConditionParamStorage storage;
        ConditionCheckParams* context = reinterpret_cast<ConditionCheckParams*>(&storage);
        ConditionCheckParams_ctor_TESObjectREFR(context, subject);
        return Script_HasParentRelationshipConditionFunction(context, parent, nullptr, result);
    }
    return false;
}
}   // namespace ns_Script_HasParentRelationshipFunction

// @f4 0x14050bcd0
namespace ns_Script_IsWardStateFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The IsWardState condition, evaluated into result with the parsed arguments as its parameters.
bool Script_IsWardStateConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsWardState" (reference function), opcode 0x125a; this is the command's execute function, named the
// way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Ward State) and evaluates IsWardState on the calling reference with them.
bool Cmd_IsWardState_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                             TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                             uint32_t& offset)
{
    uint32_t first = 0xFFFFFFFF;
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        ConditionCheckParams params;
        params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
        return Script_IsWardStateConditionFunction(params, reinterpret_cast<void*>(static_cast<uintptr_t>(first)), NULL, result);
    }
    return false;
}
}   // namespace ns_Script_IsWardStateFunction

// @f4 0x14050bd70
namespace ns_Script_GetCrimeGoldFunction {
struct ScriptContext;
struct ScriptTarget;
struct ScriptArgument;
struct ConditionContext {
    uint64_t contextWords[14];
};

extern "C" {
    void Script_ParseParameters(ScriptContext*, ScriptArgument*, ScriptArgument*, ScriptTarget*,
                       ScriptArgument*, ScriptArgument*, ScriptArgument*, void**);
    void ConditionCheckParams_ctor_TESObjectREFR(ConditionContext*, ScriptTarget*);
    bool Script_GetCrimeGoldConditionFunction(ConditionContext*, void*, bool, ScriptArgument*);
}

bool Script_GetCrimeGoldFunction(ScriptContext* script, ScriptArgument* subject, ScriptTarget* target,
                   ScriptArgument* first, ScriptArgument* second, ScriptArgument* third,
                   ScriptArgument* result, ScriptArgument* options)
{
    if (target) {
        void* decodedArgument = 0;
        Script_ParseParameters(script, subject, options, target, first, second, third, &decodedArgument);
        ConditionContext context;
        ConditionCheckParams_ctor_TESObjectREFR(&context, target);
        return Script_GetCrimeGoldConditionFunction(&context, decodedArgument, false, result);
    }
    return true;
}
}   // namespace ns_Script_GetCrimeGoldFunction

// @f4 0x14050be10
namespace ns_Script_SetCrimeGoldFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

class Actor;
class PlayerCharacter;
class TESFaction;

extern PlayerCharacter* pPlayer_2;  // the player

// The reference as an actor (form type 0x41), or NULL.
inline Actor* AsActor(TESObjectREFR* ref)
{
    return reinterpret_cast<const uint8_t*>(ref)[0x1A] == 0x41 ? reinterpret_cast<Actor*>(ref) : NULL;
}

// The player's virtual functions up to slot 217 (vtable offset 0x6C8); the earlier slots are not used here.
class PlayerCharacterVirtuals217 {
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual void Unk140();
    virtual void Unk141();
    virtual void Unk142();
    virtual void Unk143();
    virtual void Unk144();
    virtual void Unk145();
    virtual void Unk146();
    virtual void Unk147();
    virtual void Unk148();
    virtual void Unk149();
    virtual void Unk150();
    virtual void Unk151();
    virtual void Unk152();
    virtual void Unk153();
    virtual void Unk154();
    virtual void Unk155();
    virtual void Unk156();
    virtual void Unk157();
    virtual void Unk158();
    virtual void Unk159();
    virtual void Unk160();
    virtual void Unk161();
    virtual void Unk162();
    virtual void Unk163();
    virtual void Unk164();
    virtual void Unk165();
    virtual void Unk166();
    virtual void Unk167();
    virtual void Unk168();
    virtual void Unk169();
    virtual void Unk170();
    virtual void Unk171();
    virtual void Unk172();
    virtual void Unk173();
    virtual void Unk174();
    virtual void Unk175();
    virtual void Unk176();
    virtual void Unk177();
    virtual void Unk178();
    virtual void Unk179();
    virtual void Unk180();
    virtual void Unk181();
    virtual void Unk182();
    virtual void Unk183();
    virtual void Unk184();
    virtual void Unk185();
    virtual void Unk186();
    virtual void Unk187();
    virtual void Unk188();
    virtual void Unk189();
    virtual void Unk190();
    virtual void Unk191();
    virtual void Unk192();
    virtual void Unk193();
    virtual void Unk194();
    virtual void Unk195();
    virtual void Unk196();
    virtual void Unk197();
    virtual void Unk198();
    virtual void Unk199();
    virtual void Unk200();
    virtual void Unk201();
    virtual void Unk202();
    virtual void Unk203();
    virtual void Unk204();
    virtual void Unk205();
    virtual void Unk206();
    virtual void Unk207();
    virtual void Unk208();
    virtual void Unk209();
    virtual void Unk210();
    virtual void Unk211();
    virtual void Unk212();
    virtual void Unk213();
    virtual void SetCrimeGold(TESFaction* faction, bool violent, uint32_t amount);  // 214
    virtual void ModCrimeGold(TESFaction* faction, bool violent, int32_t amount);   // 215
    virtual void Unk216();
    virtual uint32_t GetCrimeGold(TESFaction* faction);                             // 217
};

// A form's full-name component; slot 8 (vtable offset 0x40) returns the name.
class TESFullNameVirtuals8 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual const char* GetFullName();  // 8
};

TESFaction* Actor_GetCrimeTrackingFaction(Actor* actor);  // the actor's crime faction

// src: STRING "SetCrimeGold" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Sets the player's (non-violent) crime gold with the given faction, or with the calling actor's crime faction, and
// reports the new amount when console echo is on.
bool Cmd_SetCrimeGold_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                              TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                              ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    if (refObject) {
        Actor* actor = AsActor(refObject);
        if (actor) {
            TESFaction* faction = NULL;
            uint32_t gold = 0;
            if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &gold,
                              &faction)) {
                if (!faction) {
                    faction = Actor_GetCrimeTrackingFaction(actor);
                    if (!faction) {
                        return true;
                    }
                }
                reinterpret_cast<PlayerCharacterVirtuals217*>(pPlayer_2)->SetCrimeGold(faction, false, gold);
                if (Script_m_bSystemOutput) {
                    TESFullNameVirtuals8* name = reinterpret_cast<TESFullNameVirtuals8*>(reinterpret_cast<char*>(faction) + 0x20);
                    ConsoleLog* console = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
                    const uint32_t current = reinterpret_cast<PlayerCharacterVirtuals217*>(pPlayer_2)->GetCrimeGold(faction);
                    console->PrintLine("Actor Crime Gold for faction %s has been set to %u ", name->GetFullName(), current);
                    return true;
                }
            }
        }
        return true;
    }
    return true;
}
}   // namespace ns_Script_SetCrimeGoldFunction

// @f4 0x14050bf60
namespace ns_Script_ModCrimeGoldFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

class Actor;
class PlayerCharacter;
class TESFaction;

extern PlayerCharacter* pPlayer_2;  // the player

// The reference as an actor (form type 0x41), or NULL.
inline Actor* AsActor(TESObjectREFR* ref)
{
    return reinterpret_cast<const uint8_t*>(ref)[0x1A] == 0x41 ? reinterpret_cast<Actor*>(ref) : NULL;
}

// The player's virtual functions up to slot 217 (vtable offset 0x6C8); the earlier slots are not used here.
class PlayerCharacterVirtuals217 {
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual void Unk140();
    virtual void Unk141();
    virtual void Unk142();
    virtual void Unk143();
    virtual void Unk144();
    virtual void Unk145();
    virtual void Unk146();
    virtual void Unk147();
    virtual void Unk148();
    virtual void Unk149();
    virtual void Unk150();
    virtual void Unk151();
    virtual void Unk152();
    virtual void Unk153();
    virtual void Unk154();
    virtual void Unk155();
    virtual void Unk156();
    virtual void Unk157();
    virtual void Unk158();
    virtual void Unk159();
    virtual void Unk160();
    virtual void Unk161();
    virtual void Unk162();
    virtual void Unk163();
    virtual void Unk164();
    virtual void Unk165();
    virtual void Unk166();
    virtual void Unk167();
    virtual void Unk168();
    virtual void Unk169();
    virtual void Unk170();
    virtual void Unk171();
    virtual void Unk172();
    virtual void Unk173();
    virtual void Unk174();
    virtual void Unk175();
    virtual void Unk176();
    virtual void Unk177();
    virtual void Unk178();
    virtual void Unk179();
    virtual void Unk180();
    virtual void Unk181();
    virtual void Unk182();
    virtual void Unk183();
    virtual void Unk184();
    virtual void Unk185();
    virtual void Unk186();
    virtual void Unk187();
    virtual void Unk188();
    virtual void Unk189();
    virtual void Unk190();
    virtual void Unk191();
    virtual void Unk192();
    virtual void Unk193();
    virtual void Unk194();
    virtual void Unk195();
    virtual void Unk196();
    virtual void Unk197();
    virtual void Unk198();
    virtual void Unk199();
    virtual void Unk200();
    virtual void Unk201();
    virtual void Unk202();
    virtual void Unk203();
    virtual void Unk204();
    virtual void Unk205();
    virtual void Unk206();
    virtual void Unk207();
    virtual void Unk208();
    virtual void Unk209();
    virtual void Unk210();
    virtual void Unk211();
    virtual void Unk212();
    virtual void Unk213();
    virtual void SetCrimeGold(TESFaction* faction, bool violent, uint32_t amount);  // 214
    virtual void ModCrimeGold(TESFaction* faction, bool violent, int32_t amount);   // 215
    virtual void Unk216();
    virtual uint32_t GetCrimeGold(TESFaction* faction);                             // 217
};

// A form's full-name component; slot 8 (vtable offset 0x40) returns the name.
class TESFullNameVirtuals8 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual const char* GetFullName();  // 8
};

TESFaction* Actor_GetCrimeTrackingFaction(Actor* actor);  // the actor's crime faction

// src: STRING "ModCrimeGold" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Changes the player's crime gold (violent when the second argument is positive) with the given faction, or with the
// calling actor's crime faction, and reports the new amount when console echo is on.
bool Cmd_ModCrimeGold_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                              TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                              ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    if (refObject) {
        Actor* actor = AsActor(refObject);
        if (actor) {
            TESFaction* faction = NULL;
            int32_t amount = 0;
            int32_t violent = 0;
            if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &amount,
                              &violent, &faction)) {
                if (!faction) {
                    faction = Actor_GetCrimeTrackingFaction(actor);
                    if (!faction) {
                        return true;
                    }
                }
                bool isViolent = false;
                if (violent > 0) {
                    isViolent = true;
                }
                reinterpret_cast<PlayerCharacterVirtuals217*>(pPlayer_2)->ModCrimeGold(faction, isViolent, amount);
                if (Script_m_bSystemOutput) {
                    TESFullNameVirtuals8* name = reinterpret_cast<TESFullNameVirtuals8*>(reinterpret_cast<char*>(faction) + 0x20);
                    ConsoleLog* console = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
                    const uint32_t current = reinterpret_cast<PlayerCharacterVirtuals217*>(pPlayer_2)->GetCrimeGold(faction);
                    console->PrintLine("Actor Crime Gold for faction %s has been modified to %u ", name->GetFullName(), current);
                    return true;
                }
            }
        }
        return true;
    }
    return true;
}
}   // namespace ns_Script_ModCrimeGoldFunction

// @f4 0x14050c0d0
namespace ns_Script_PayFineFunction {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class Actor;
class TESFaction;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    TESFaction* GetCrimeTrackingFaction();        // the actor's crime faction
};

// stand-in: PlayerCharacter
class PlayerCharacter {
public:
    virtual void vf000(); virtual void vf008(); virtual void vf010(); virtual void vf018();
    virtual void vf020(); virtual void vf028(); virtual void vf030(); virtual void vf038();
    virtual void vf040(); virtual void vf048(); virtual void vf050(); virtual void vf058();
    virtual void vf060(); virtual void vf068(); virtual void vf070(); virtual void vf078();
    virtual void vf080(); virtual void vf088(); virtual void vf090(); virtual void vf098();
    virtual void vf0A0(); virtual void vf0A8(); virtual void vf0B0(); virtual void vf0B8();
    virtual void vf0C0(); virtual void vf0C8(); virtual void vf0D0(); virtual void vf0D8();
    virtual void vf0E0(); virtual void vf0E8(); virtual void vf0F0(); virtual void vf0F8();
    virtual void vf100(); virtual void vf108(); virtual void vf110(); virtual void vf118();
    virtual void vf120(); virtual void vf128(); virtual void vf130(); virtual void vf138();
    virtual void vf140(); virtual void vf148(); virtual void vf150(); virtual void vf158();
    virtual void vf160(); virtual void vf168(); virtual void vf170(); virtual void vf178();
    virtual void vf180(); virtual void vf188(); virtual void vf190(); virtual void vf198();
    virtual void vf1A0(); virtual void vf1A8(); virtual void vf1B0(); virtual void vf1B8();
    virtual void vf1C0(); virtual void vf1C8(); virtual void vf1D0(); virtual void vf1D8();
    virtual void vf1E0(); virtual void vf1E8(); virtual void vf1F0(); virtual void vf1F8();
    virtual void vf200(); virtual void vf208(); virtual void vf210(); virtual void vf218();
    virtual void vf220(); virtual void vf228(); virtual void vf230(); virtual void vf238();
    virtual void vf240(); virtual void vf248(); virtual void vf250(); virtual void vf258();
    virtual void vf260(); virtual void vf268(); virtual void vf270(); virtual void vf278();
    virtual void vf280(); virtual void vf288(); virtual void vf290(); virtual void vf298();
    virtual void vf2A0(); virtual void vf2A8(); virtual void vf2B0(); virtual void vf2B8();
    virtual void vf2C0(); virtual void vf2C8(); virtual void vf2D0(); virtual void vf2D8();
    virtual void vf2E0(); virtual void vf2E8(); virtual void vf2F0(); virtual void vf2F8();
    virtual void vf300(); virtual void vf308(); virtual void vf310(); virtual void vf318();
    virtual void vf320(); virtual void vf328(); virtual void vf330(); virtual void vf338();
    virtual void vf340(); virtual void vf348(); virtual void vf350(); virtual void vf358();
    virtual void vf360(); virtual void vf368(); virtual void vf370(); virtual void vf378();
    virtual void vf380(); virtual void vf388(); virtual void vf390(); virtual void vf398();
    virtual void vf3A0(); virtual void vf3A8(); virtual void vf3B0(); virtual void vf3B8();
    virtual void vf3C0(); virtual void vf3C8(); virtual void vf3D0(); virtual void vf3D8();
    virtual void vf3E0(); virtual void vf3E8(); virtual void vf3F0(); virtual void vf3F8();
    virtual void vf400(); virtual void vf408(); virtual void vf410(); virtual void vf418();
    virtual void vf420(); virtual void vf428(); virtual void vf430(); virtual void vf438();
    virtual void vf440(); virtual void vf448(); virtual void vf450(); virtual void vf458();
    virtual void vf460(); virtual void vf468(); virtual void vf470(); virtual void vf478();
    virtual void vf480(); virtual void vf488(); virtual void vf490(); virtual void vf498();
    virtual void vf4A0(); virtual void vf4A8(); virtual void vf4B0(); virtual void vf4B8();
    virtual void vf4C0(); virtual void vf4C8(); virtual void vf4D0(); virtual void vf4D8();
    virtual void vf4E0(); virtual void vf4E8(); virtual void vf4F0(); virtual void vf4F8();
    virtual void vf500(); virtual void vf508(); virtual void vf510(); virtual void vf518();
    virtual void vf520(); virtual void vf528(); virtual void vf530(); virtual void vf538();
    virtual void vf540(); virtual void vf548(); virtual void vf550(); virtual void vf558();
    virtual void vf560(); virtual void vf568(); virtual void vf570(); virtual void vf578();
    virtual void vf580(); virtual void vf588(); virtual void vf590(); virtual void vf598();
    virtual void vf5A0(); virtual void vf5A8(); virtual void vf5B0(); virtual void vf5B8();
    virtual void vf5C0(); virtual void vf5C8(); virtual void vf5D0(); virtual void vf5D8();
    virtual void vf5E0(); virtual void vf5E8(); virtual void vf5F0(); virtual void vf5F8();
    virtual void vf600(); virtual void vf608(); virtual void vf610(); virtual void vf618();
    virtual void vf620(); virtual void vf628(); virtual void vf630(); virtual void vf638();
    virtual void vf640(); virtual void vf648(); virtual void vf650(); virtual void vf658();
    virtual void vf660(); virtual void vf668(); virtual void vf670(); virtual void vf678();
    virtual void vf680(); virtual void vf688(); virtual void vf690(); virtual void vf698();
    virtual void vf6A0(); virtual void vf6A8(); virtual void vf6B0(); virtual void vf6B8();
    virtual void vf6C0(); virtual void vf6C8(); virtual void vf6D0(); virtual void vf6D8();
    virtual void PayFine(TESFaction* faction, bool goToJail, bool removeStolenItems);
};

extern PlayerCharacter* pPlayer_2;  // the player

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: PayCrimeGold)
bool Cmd_PayCrimeGold_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    if (thisObj) {
        Actor* actor = thisObj->AsActor();
        if (actor) {
            TESFaction* faction = 0;
            uint32_t removeStolenItems = 0;
            uint32_t goToJail = 1;
            Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals,
                &removeStolenItems, &goToJail, &faction);
            if (!faction) {
                faction = actor->GetCrimeTrackingFaction();
                if (!faction)
                    return true;
            }
            pPlayer_2->PayFine(faction, goToJail > 0, removeStolenItems > 0);
        }
        return true;
    }
    return true;
}
}   // namespace ns_Script_PayFineFunction

// @f4 0x14050c1b0
namespace ns_Script_GoToJailFunction {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class Actor;
class TESFaction;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    TESFaction* GetCrimeTrackingFaction();        // the actor's crime faction
};

// stand-in: PlayerCharacter
class PlayerCharacter {
public:
    virtual void vf000(); virtual void vf008(); virtual void vf010(); virtual void vf018();
    virtual void vf020(); virtual void vf028(); virtual void vf030(); virtual void vf038();
    virtual void vf040(); virtual void vf048(); virtual void vf050(); virtual void vf058();
    virtual void vf060(); virtual void vf068(); virtual void vf070(); virtual void vf078();
    virtual void vf080(); virtual void vf088(); virtual void vf090(); virtual void vf098();
    virtual void vf0A0(); virtual void vf0A8(); virtual void vf0B0(); virtual void vf0B8();
    virtual void vf0C0(); virtual void vf0C8(); virtual void vf0D0(); virtual void vf0D8();
    virtual void vf0E0(); virtual void vf0E8(); virtual void vf0F0(); virtual void vf0F8();
    virtual void vf100(); virtual void vf108(); virtual void vf110(); virtual void vf118();
    virtual void vf120(); virtual void vf128(); virtual void vf130(); virtual void vf138();
    virtual void vf140(); virtual void vf148(); virtual void vf150(); virtual void vf158();
    virtual void vf160(); virtual void vf168(); virtual void vf170(); virtual void vf178();
    virtual void vf180(); virtual void vf188(); virtual void vf190(); virtual void vf198();
    virtual void vf1A0(); virtual void vf1A8(); virtual void vf1B0(); virtual void vf1B8();
    virtual void vf1C0(); virtual void vf1C8(); virtual void vf1D0(); virtual void vf1D8();
    virtual void vf1E0(); virtual void vf1E8(); virtual void vf1F0(); virtual void vf1F8();
    virtual void vf200(); virtual void vf208(); virtual void vf210(); virtual void vf218();
    virtual void vf220(); virtual void vf228(); virtual void vf230(); virtual void vf238();
    virtual void vf240(); virtual void vf248(); virtual void vf250(); virtual void vf258();
    virtual void vf260(); virtual void vf268(); virtual void vf270(); virtual void vf278();
    virtual void vf280(); virtual void vf288(); virtual void vf290(); virtual void vf298();
    virtual void vf2A0(); virtual void vf2A8(); virtual void vf2B0(); virtual void vf2B8();
    virtual void vf2C0(); virtual void vf2C8(); virtual void vf2D0(); virtual void vf2D8();
    virtual void vf2E0(); virtual void vf2E8(); virtual void vf2F0(); virtual void vf2F8();
    virtual void vf300(); virtual void vf308(); virtual void vf310(); virtual void vf318();
    virtual void vf320(); virtual void vf328(); virtual void vf330(); virtual void vf338();
    virtual void vf340(); virtual void vf348(); virtual void vf350(); virtual void vf358();
    virtual void vf360(); virtual void vf368(); virtual void vf370(); virtual void vf378();
    virtual void vf380(); virtual void vf388(); virtual void vf390(); virtual void vf398();
    virtual void vf3A0(); virtual void vf3A8(); virtual void vf3B0(); virtual void vf3B8();
    virtual void vf3C0(); virtual void vf3C8(); virtual void vf3D0(); virtual void vf3D8();
    virtual void vf3E0(); virtual void vf3E8(); virtual void vf3F0(); virtual void vf3F8();
    virtual void vf400(); virtual void vf408(); virtual void vf410(); virtual void vf418();
    virtual void vf420(); virtual void vf428(); virtual void vf430(); virtual void vf438();
    virtual void vf440(); virtual void vf448(); virtual void vf450(); virtual void vf458();
    virtual void vf460(); virtual void vf468(); virtual void vf470(); virtual void vf478();
    virtual void vf480(); virtual void vf488(); virtual void vf490(); virtual void vf498();
    virtual void vf4A0(); virtual void vf4A8(); virtual void vf4B0(); virtual void vf4B8();
    virtual void vf4C0(); virtual void vf4C8(); virtual void vf4D0(); virtual void vf4D8();
    virtual void vf4E0(); virtual void vf4E8(); virtual void vf4F0(); virtual void vf4F8();
    virtual void vf500(); virtual void vf508(); virtual void vf510(); virtual void vf518();
    virtual void vf520(); virtual void vf528(); virtual void vf530(); virtual void vf538();
    virtual void vf540(); virtual void vf548(); virtual void vf550(); virtual void vf558();
    virtual void vf560(); virtual void vf568(); virtual void vf570(); virtual void vf578();
    virtual void vf580(); virtual void vf588(); virtual void vf590(); virtual void vf598();
    virtual void vf5A0(); virtual void vf5A8(); virtual void vf5B0(); virtual void vf5B8();
    virtual void vf5C0(); virtual void vf5C8(); virtual void vf5D0(); virtual void vf5D8();
    virtual void vf5E0(); virtual void vf5E8(); virtual void vf5F0(); virtual void vf5F8();
    virtual void vf600(); virtual void vf608(); virtual void vf610(); virtual void vf618();
    virtual void vf620(); virtual void vf628(); virtual void vf630(); virtual void vf638();
    virtual void vf640(); virtual void vf648(); virtual void vf650(); virtual void vf658();
    virtual void vf660(); virtual void vf668(); virtual void vf670(); virtual void vf678();
    virtual void vf680(); virtual void vf688(); virtual void vf690(); virtual void vf698();
    virtual void vf6A0(); virtual void vf6A8(); virtual void vf6B0(); virtual void vf6B8();
    virtual void vf6C0(); virtual void vf6C8();
    virtual void GoToJail(TESFaction* faction, bool removeInventory, bool realJail);
};

extern PlayerCharacter* pPlayer_2;  // the player

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: GoToJail)
bool Cmd_GoToJail_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    if (thisObj) {
        Actor* actor = thisObj->AsActor();
        if (actor) {
            TESFaction* faction = 0;
            uint32_t keepInventory = 0;
            uint32_t skipPrison = 0;
            Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals,
                &faction, &keepInventory, &skipPrison);
            if (!faction)
                faction = actor->GetCrimeTrackingFaction();
            pPlayer_2->GoToJail(faction, keepInventory <= 0, skipPrison <= 0);
            return true;
        }
        return true;
    }
    return true;
}
}   // namespace ns_Script_GoToJailFunction

// @f4 0x14050c290
namespace ns_Script_GetCanPayCrimeGoldFunction {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESFile;
struct ConditionCheckParams;

// src: modding community (form header layout)
enum class FormType : uint8_t {
    ActorReference = 0x41
};

class TESForm {
public:
    virtual ~TESForm();

    TESFile** sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    FormType formType;
};

class TESObjectREFR : public TESForm {};

bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* scriptData, uint32_t& opcodeOffset,
                   TESObjectREFR* thisObject, TESObjectREFR* containingObject, Script* script,
                   ScriptLocals* scriptLocals, ...);
void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* context, TESObjectREFR* subject);
bool Script_CanPayCrimeGoldConditionFunction(ConditionCheckParams* context, TESForm* argument, TESForm* unused, float& result);

// src: reasoned name (reads a form argument and evaluates a condition for an actor)
bool ExecuteActorFormCondition(const SCRIPT_PARAMETER* parameters, const char* scriptData, TESObjectREFR* thisObject,
                               TESObjectREFR* containingObject, Script* script, ScriptLocals* scriptLocals,
                               float& result, uint32_t& opcodeOffset)
{
    if (thisObject != nullptr) {
        TESObjectREFR* actor = thisObject->formType == FormType::ActorReference ? thisObject : nullptr;
        if (actor != nullptr) {
            TESForm* argument = nullptr;
            if (Script_ParseParameters(parameters, scriptData, opcodeOffset, thisObject, containingObject, script, scriptLocals,
                             &argument)) {
                // The condition routines initialize and consume the context.
                std::aligned_storage<0x70, 8>::type contextStorage;
                ConditionCheckParams* context = reinterpret_cast<ConditionCheckParams*>(&contextStorage);
                ConditionCheckParams_ctor_TESObjectREFR(context, thisObject);
                return Script_CanPayCrimeGoldConditionFunction(context, argument, nullptr, result);
            }
        }
    }

    return true;
}
}   // namespace ns_Script_GetCanPayCrimeGoldFunction

// @f4 0x14050c340
namespace ns_Script_ServeTimeFunction {
struct Object;

// The virtual table of the global object; only the slot that is called matters.
// src: reasoned name
struct ObjectVtbl
{
    void* m_pad000[0x6d8 / 8];      // +0x000
    void (*m_pfn6d8)(Object*);      // +0x6d8
};

// The engine's global object.  src: reasoned name
struct Object
{
    ObjectVtbl* m_pVtbl;            // +0x00
};

extern "C" Object* pPlayer_2;

// Asks the global object to do its per-frame deferred work.  src: reasoned name
bool Script_ServeTimeFunction()
{
    Object* object = pPlayer_2;
    object->m_pVtbl->m_pfn6d8(object);
    return true;
}
}   // namespace ns_Script_ServeTimeFunction

// @f4 0x14050c370
namespace ns_Script_GetCrimeGoldViolentFunction {
struct TESForm;
struct ConditionTarget {
    uint8_t data[0x70];
};

void Script_ParseParameters(void*, void*, void*, void*, void*, void*, void*, void*);
void ConditionCheckParams_ctor_TESObjectREFR(ConditionTarget*, void*);
bool GetCrimeGoldViolent(ConditionTarget*, TESForm*, void*, float*);

bool Script_GetCrimeGoldViolentFunction(void* a, void* b, void* c, void* d, void* e, void* f, float* g, void* h)
{
    void* target = c;
    if (target != nullptr)
    {
        c = nullptr;
        Script_ParseParameters(a, b, h, target, d, e, f, &c);
        ConditionTarget t;
        ConditionCheckParams_ctor_TESObjectREFR(&t, target);
        return GetCrimeGoldViolent(&t, (TESForm*)c, nullptr, g);
    }
    return true;
}
}   // namespace ns_Script_GetCrimeGoldViolentFunction

// @f4 0x14050c410
namespace ns_Script_GetCrimeGoldNonViolentFunction {
bool Script_ParseParameters(void* a, void* b, void* c, void* d, void* e, void* f, void* g, void* h);
void ConditionCheckParams_ctor_TESObjectREFR(void* buf, void* a);
bool Script_GetCrimeGoldNonViolentConditionFunction(void* buf, void* a, void* b, void* c);

bool Script_GetCrimeGoldNonViolentFunction(void* a, void* b, void* c, void* d, void* e, void* f, void* g, void* h)
{
    void* obj = c;
    if (obj != nullptr)
    {
        uint8_t buf[0x70];
        c = nullptr;
        Script_ParseParameters(a, b, h, obj, d, e, f, &c);
        ConditionCheckParams_ctor_TESObjectREFR(buf, obj);
        return Script_GetCrimeGoldNonViolentConditionFunction(buf, c, nullptr, g);
    }
    return true;
}
}   // namespace ns_Script_GetCrimeGoldNonViolentFunction

// @f4 0x14050c4b0
namespace ns_Script_GetMovementSpeedFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetMovementSpeed condition: the subject's movement speed.
bool Script_GetMovementSpeedConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetMovementSpeed", opcode 0x126f; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Checks the (empty) argument list, then evaluates the condition on the calling reference.
bool Cmd_GetMovementSpeed_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                  TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                  ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals)) {
        ConditionCheckParams params;
        params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
        return Script_GetMovementSpeedConditionFunction(params, NULL, NULL, result);
    }
    return false;
}
}   // namespace ns_Script_GetMovementSpeedFunction

// @f4 0x14050c530
namespace ns_Script_GetPathingTargetOffsetFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetPathingTargetOffset condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetPathingTargetOffsetConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetPathingTargetOffset" (reference function), opcode 0x126b; this is the command's execute function,
// named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Axis) and evaluates GetPathingTargetOffset on the calling reference with them.
bool Cmd_GetPathingTargetOffset_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                        TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                        ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char first;
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        ConditionCheckParams params;
        params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
        return Script_GetPathingTargetOffsetConditionFunction(params, reinterpret_cast<void*>(static_cast<intptr_t>(first)), NULL, result);
    }
    return false;
}
}   // namespace ns_Script_GetPathingTargetOffsetFunction

// @f4 0x14050c5c0
namespace ns_Script_GetPathingTargetAngleOffsetFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetPathingTargetAngleOffset condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetPathingTargetAngleOffsetConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetPathingTargetAngleOffset" (reference function), opcode 0x126c; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Axis) and evaluates GetPathingTargetAngleOffset on the calling reference with them.
bool Cmd_GetPathingTargetAngleOffset_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                             TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                             ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char first;
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        ConditionCheckParams params;
        params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
        return Script_GetPathingTargetAngleOffsetConditionFunction(params, reinterpret_cast<void*>(static_cast<intptr_t>(first)), NULL, result);
    }
    return false;
}
}   // namespace ns_Script_GetPathingTargetAngleOffsetFunction

// @f4 0x14050c650
namespace ns_Script_GetPathingTargetSpeedFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetPathingTargetSpeed condition: the subject's pathing target speed.
bool Script_GetPathingTargetSpeedConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetPathingTargetSpeed", opcode 0x126d; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Checks the (empty) argument list, then evaluates the condition on the calling reference.
bool Cmd_GetPathingTargetSpeed_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                       TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                       ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals)) {
        ConditionCheckParams params;
        params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
        return Script_GetPathingTargetSpeedConditionFunction(params, NULL, NULL, result);
    }
    return false;
}
}   // namespace ns_Script_GetPathingTargetSpeedFunction

// @f4 0x14050c6d0
namespace ns_Script_GetPathingTargetSpeedAngleFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetPathingTargetSpeedAngle condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetPathingTargetSpeedAngleConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetPathingTargetSpeedAngle" (reference function), opcode 0x126e; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Axis) and evaluates GetPathingTargetSpeedAngle on the calling reference with them.
bool Cmd_GetPathingTargetSpeedAngle_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                            TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                            ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char first;
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        ConditionCheckParams params;
        params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
        return Script_GetPathingTargetSpeedAngleConditionFunction(params, reinterpret_cast<void*>(static_cast<intptr_t>(first)), NULL, result);
    }
    return false;
}
}   // namespace ns_Script_GetPathingTargetSpeedAngleFunction

// @f4 0x14050c760
namespace ns_Script_GetPathingCurrentSpeedFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetPathingCurrentSpeed condition: the subject's current pathing speed.
bool Script_GetPathingCurrentSpeedConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetPathingCurrentSpeed", opcode 0x12ab; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Checks the (empty) argument list, then evaluates the condition on the calling reference.
bool Cmd_GetPathingCurrentSpeed_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                        TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                        ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals)) {
        ConditionCheckParams params;
        params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
        return Script_GetPathingCurrentSpeedConditionFunction(params, NULL, NULL, result);
    }
    return false;
}
}   // namespace ns_Script_GetPathingCurrentSpeedFunction

// @f4 0x14050c7e0
namespace ns_Script_GetPathingCurrentSpeedAngleFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetPathingCurrentSpeedAngle condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetPathingCurrentSpeedAngleConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetPathingCurrentSpeedAngle" (reference function), opcode 0x12ac; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Axis) and evaluates GetPathingCurrentSpeedAngle on the calling reference with them.
bool Cmd_GetPathingCurrentSpeedAngle_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                             TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                             ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char first;
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        ConditionCheckParams params;
        params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
        return Script_GetPathingCurrentSpeedAngleConditionFunction(params, reinterpret_cast<void*>(static_cast<intptr_t>(first)), NULL, result);
    }
    return false;
}
}   // namespace ns_Script_GetPathingCurrentSpeedAngleFunction

// @f4 0x14050c870
namespace ns_Script_GetPlayerActionFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_GetPlayerActionConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_GetPlayerActionFunction(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_GetPlayerActionConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_GetPlayerActionFunction

// @f4 0x14050c8b0
namespace ns_Script_DualCastSpellFunction {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class Actor;
class MagicItem;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    void InterruptCast(int32_t arg);    // clears the casting state
    void SetSelectedSpell(int32_t source, MagicItem* spell);  // selects the spell for a hand
    void DualCastSpell(TESObjectREFR* target);  // starts the dual cast at the target
};

extern Actor* TESObjectREFR_pPlayerRefr;            // the player actor

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: DualCast)
bool Cmd_DualCast_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    Actor* actor = thisObj->AsActor();
    if (actor && actor != TESObjectREFR_pPlayerRefr) {
        MagicItem* spell = 0;
        TESObjectREFR* target = 0;
        int32_t unused = 0;
        if (Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &spell,
                &unused, &target)) {
            actor->InterruptCast(0);
            actor->SetSelectedSpell(0, spell);
            actor->SetSelectedSpell(1, spell);
            actor->DualCastSpell(target);
            return true;
        }
        return false;
    }
    return true;
}
}   // namespace ns_Script_DualCastSpellFunction

// @f4 0x14050c980
namespace ns_Script_IsDualCastingFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// The IsDualCasting condition, evaluated into result.
bool Script_IsDualCastingConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsDualCasting", opcode 0x1273; this is the command's execute function, named the way the modding
// community
// names command handlers (Cmd_<command>_Execute).
// Evaluates IsDualCasting on the calling reference (with the script locals as its parameter), says on the console
// whether the actor is dual casting when echo is on, and returns the answer.
bool Cmd_IsDualCasting_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                               TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                               ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    bool dualCasting = Script_IsDualCastingConditionFunction(params, scriptLocals, NULL, result);
    if (Script_m_bSystemOutput) {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Actor %s dual casting.", dualCasting ? "is" : "is not");
    }
    return dualCasting;
}
}   // namespace ns_Script_IsDualCastingFunction

// @f4 0x14050ca10
namespace ns_Script_EffectWasDualCastFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_EffectWasDualCastConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_EffectWasDualCastFunction(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_EffectWasDualCastConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_EffectWasDualCastFunction

// @f4 0x14050ca50
namespace ns_Script_GetLastBumpDirectionFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_GetLastBumpDirectionConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_GetLastBumpDirectionFunction(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_GetLastBumpDirectionConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_GetLastBumpDirectionFunction

// @f4 0x14050ca90
namespace ns_Script_CameraShakeFunction {
struct SCRIPT_PARAMETER;
class ScriptLocals;
class TESObjectREFR;

// stand-in: OBJ_REFR (angle, then location, 16-byte slots)
struct OBJ_REFR {
    NiPoint3 angle;      // +0x0
    float unk0c;         // +0xc
    NiPoint3 location;   // +0x10
    float unk1c;         // +0x1c
    void* pObjectReference;  // +0x20
};

// stand-in: TESObjectREFR (only data is used here)
class TESObjectREFR {
public:
    uint8_t unk00;       // +0x0
    uint8_t unk1;
    uint8_t unk2;
    uint8_t unk3;
    uint32_t unk4;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    OBJ_REFR data;       // +0xc0
};

extern TESObjectREFR* pPlayer_2;  // the player
extern float real_3f000000;  // default shake strength
extern float real_3f800000;  // 1.0f

void ShakeCamera(float afStrength, const NiPoint3& arPos, float afDuration, float afFrequency);

class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset,
        TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool CameraShakeFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
        TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

// src: PC_PDB_2019 0x14050ca90
bool Script::CameraShakeFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    float fstrength = real_3f000000;
    float fduration = 0.0f;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals,
            &fstrength, &fduration)) {
        if (!(fstrength >= 0.0f))
            fstrength = 0.0f;
        else if (fstrength > real_3f800000)
            fstrength = real_3f800000;

        NiPoint3 shakepos;
        if (apRefObject) {
            shakepos.x = apRefObject->data.location.x;
            shakepos.y = apRefObject->data.location.y;
            shakepos.z = apRefObject->data.location.z;
        } else {
            shakepos.x = pPlayer_2->data.location.x;
            shakepos.y = pPlayer_2->data.location.y;
            shakepos.z = pPlayer_2->data.location.z;
        }
        ShakeCamera(fstrength, shakepos, fduration, real_3f800000);
        return true;
    }
    return false;
}
}   // namespace ns_Script_CameraShakeFunction

// @f4 0x14050cbd0
namespace ns_Script_SetCrimeFactionFunction {
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class TESFaction;

class Actor : public TESObjectREFR {
public:
    void SetCrimeTrackingFaction(TESFaction* faction);         // sets the actor's crime faction
    void SetCommandState(bool commandable, bool unk);  // sets whether the actor accepts commands
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetCrimeFaction" (reference function), opcode 0x1097; this is the command's execute function, named
// the way the modding community names command handlers (Cmd_<command>_Execute).
// Gives the calling actor the given crime faction; other references are ignored.
bool Cmd_SetCrimeFaction_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                                 TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                                 uint32_t& offset)
{
    Actor* actor = refObject->cFormType == 0x41 ? static_cast<Actor*>(refObject) : NULL;
    if (actor) {
        TESFaction* faction = NULL;
        if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &faction)) {
            if (faction) {
                actor->SetCrimeTrackingFaction(faction);
            }
        } else {
            return false;
        }
    }
    return true;
}
}   // namespace ns_Script_SetCrimeFactionFunction

// @f4 0x14050cc50
namespace ns_Script_GetIsCrimeFactionFunction {
struct Localm88;

struct Member10_Localm88
{
	char data[0x8];
};

struct Localm88
{
	unsigned __int64 u0;
	char pad08[0x8];
	Member10_Localm88 k10;
	char pad18[0x68];
};

unsigned char Script_ParseParameters(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, void*);
void ConditionCheckParams_ctor_TESObjectREFR(void*, unsigned __int64);
unsigned char Script_GetIsCrimeFactionConditionFunction(void*, unsigned __int64, unsigned int, unsigned __int64);

unsigned char Script_GetIsCrimeFactionFunction(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, unsigned __int64 auiArg6, unsigned __int64 auiArg7)
{
	Localm88 kLocalm88;
	kLocalm88.u0 = 0;
	unsigned char r0 = Script_ParseParameters(auiArg0, auiArg1, auiArg7, auiArg2, auiArg3, auiArg4, auiArg5, &kLocalm88);
	if ((unsigned char)r0)
	{
	ConditionCheckParams_ctor_TESObjectREFR(&kLocalm88.k10, auiArg2);
	unsigned char r2 = Script_GetIsCrimeFactionConditionFunction(&kLocalm88.k10, kLocalm88.u0, 0, auiArg6);
	return (unsigned char)r2;
	}
	return 1;
}
}   // namespace ns_Script_GetIsCrimeFactionFunction

// @f4 0x14050ccf0
namespace ns_Script_GetDaysInJailFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_GetDaysInJailConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_GetDaysInJailFunction(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_GetDaysInJailConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_GetDaysInJailFunction

// @f4 0x14050cd30
namespace ns_Script_SetCommandStateFunction {
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class Actor : public TESObjectREFR {
public:
    void SetCommandState(bool commandable, bool unk);  // sets whether the actor accepts commands
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetCommandState", opcode 0x127a; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Sets whether the calling actor accepts commands (nonzero) or not; other references are ignored.
bool Cmd_SetCommandState_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                 TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                 ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    Actor* actor = refObject->cFormType == 0x41 ? static_cast<Actor*>(refObject) : NULL;
    if (actor) {
        uint32_t state = 0;
        if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &state)) {
            actor->SetCommandState(state > 0, false);
        }
    }
    return true;
}
}   // namespace ns_Script_SetCommandStateFunction

// @f4 0x14050cdb0
namespace ns_Script_IsInFavorStateFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_IsInFavorStateConditionFunction(LocalState* state, uint64_t value, int mode, uint64_t extra);

void Script_IsInFavorStateFunction(void* owner, void* parent, void* source, uint64_t context, uint64_t reserved, uint64_t value, uint64_t extra)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_IsInFavorStateConditionFunction(&state, value, 0, extra);
}
}   // namespace ns_Script_IsInFavorStateFunction

// @f4 0x14050cdf0
namespace ns_Script_HasTwoHandedWeaponEquippedFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_HasTwoHandedWeaponEquippedConditionFunction(LocalState* state, uint64_t value, int mode, uint64_t extra);

void Script_HasTwoHandedWeaponEquippedFunction(void* owner, void* parent, void* source, uint64_t context, uint64_t reserved, uint64_t value, uint64_t extra)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_HasTwoHandedWeaponEquippedConditionFunction(&state, value, 0, extra);
}
}   // namespace ns_Script_HasTwoHandedWeaponEquippedFunction

// @f4 0x14050ce30
namespace ns_Script_GetInfamyFunction {
struct Localm88;

struct Member10_Localm88
{
	char data[0x8];
};

struct Localm88
{
	unsigned __int64 u0;
	char pad08[0x8];
	Member10_Localm88 k10;
	char pad18[0x68];
};

void Script_ParseParameters(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, void*);
void ConditionCheckParams_ctor_TESObjectREFR(void*, unsigned __int64);
void Script_GetInfamyConditionFunction(void*, unsigned __int64, unsigned int, unsigned __int64);

void Script_GetInfamyFunction(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, unsigned __int64 auiArg6, unsigned __int64 auiArg7)
{
	Localm88 kLocalm88;
	kLocalm88.u0 = 0;
	Script_ParseParameters(auiArg0, auiArg1, auiArg7, auiArg2, auiArg3, auiArg4, auiArg5, &kLocalm88);
	ConditionCheckParams_ctor_TESObjectREFR(&kLocalm88.k10, auiArg2);
	Script_GetInfamyConditionFunction(&kLocalm88.k10, kLocalm88.u0, 0, auiArg6);
}
}   // namespace ns_Script_GetInfamyFunction

// @f4 0x14050cec0
namespace ns_Script_GetViolentInfamyFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESFaction;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetInfamyViolent condition, evaluated into result with the parsed argument as its first parameter.
bool Script_GetViolentInfamyConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetInfamyViolent", opcode 0x1216; this is the command's execute function, named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Reads its optional Faction argument and evaluates GetInfamyViolent on the calling reference with it.
bool Cmd_GetInfamyViolent_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                  TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                  ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESFaction* faction = NULL;
    Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &faction);
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_GetViolentInfamyConditionFunction(params, faction, NULL, result);
}
}   // namespace ns_Script_GetViolentInfamyFunction

// @f4 0x14050cf50
namespace ns_Script_GetNonViolentInfamyFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESFaction;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetInfamyNonViolent condition, evaluated into result with the parsed argument as its first parameter.
bool Script_GetNonViolentInfamyConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetInfamyNonViolent", opcode 0x1217; this is the command's execute function, named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Reads its optional Faction argument and evaluates GetInfamyNonViolent on the calling reference with it.
bool Cmd_GetInfamyNonViolent_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                     TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                     ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESFaction* faction = NULL;
    Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &faction);
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_GetNonViolentInfamyConditionFunction(params, faction, NULL, result);
}
}   // namespace ns_Script_GetNonViolentInfamyFunction

// @f4 0x14050cfe0
namespace ns_Script_SetAllowFlyingFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

class Actor;
class PlayerCharacter;
class TESObjectCELL;
class TESObjectREFR;

extern PlayerCharacter* pPlayer_2;  // the player

// The reference as an actor (form type 0x41), or NULL.
inline Actor* AsActor(TESObjectREFR* ref)
{
    return reinterpret_cast<const uint8_t*>(ref)[0x1A] == 0x41 ? reinterpret_cast<Actor*>(ref) : NULL;
}

// A 32-bit member of an object.
inline uint32_t& U32At(void* object, uint32_t offset)
{
    return *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + offset);
}

// Whether bit 11 (0x800) of a form's flags at +0x10 is set.
inline bool HasFormFlag800(void* form)
{
    return (U32At(form, 0x10) >> 11) & 1;
}

bool Actor_IsInActiveCombat(Actor* actor);                       // whether the actor is dead
TESObjectCELL* TESObjectREFR_GetWorldSpace(void* ref);                // the reference's parent cell
// Finds a landing marker for the actor near a position.
void* Actor_FindClosestLandingZone(Actor* actor, void* position, bool unk1, bool unk2);
// Starts the actor's landing at a marker (or by a procedural search when the marker is NULL).
void Actor_InitiateLandingPackage(Actor* actor, void* marker, bool proceduralSearch, uint32_t unk1, bool unk2, bool unk3);

// src: STRING "SetAllowFlying" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Allows (nonzero) or forbids the calling actor to fly (bit 0x100 of the flags at +0x134). When flying is forbidden
// while a live, loaded actor shares the player's cell, it first starts a landing at a marker near the player, or by a
// procedural search when the second argument allows it.
bool Cmd_SetAllowFlying_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t allow = 0;
    uint32_t allowProceduralSearch = 0;
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &allow,
                      &allowProceduralSearch) && refObject) {
        Actor* actor = AsActor(refObject);
        if (actor) {
            if (allow > 0) {
                U32At(actor, 0x134) |= 0x100;
                if (Script_m_bSystemOutput) {
                    BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Actor is allowed to fly ");
                }
            } else {
                const uint32_t lifeState = (U32At(actor, 0x130) >> 14) & 7;
                if (lifeState != 0 && lifeState != 5 && !HasFormFlag800(actor) && !Actor_IsInActiveCombat(actor)) {
                    TESObjectCELL* cell = TESObjectREFR_GetWorldSpace(actor);
                    if (cell && cell == TESObjectREFR_GetWorldSpace(pPlayer_2)) {
                        void* marker = Actor_FindClosestLandingZone(actor, reinterpret_cast<char*>(pPlayer_2) + 0xD0, true, true);
                        const bool proceduralSearch = allowProceduralSearch > 0;
                        if (marker || proceduralSearch) {
                            Actor_InitiateLandingPackage(actor, marker, proceduralSearch, 0, false, false);
                        } else {
                            BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("SetAllowFlying failed to initiate a landing request because no landing markers were found and a procedural search was not specified.");
                        }
                    }
                }
                U32At(actor, 0x134) &= ~0x100u;
                if (Script_m_bSystemOutput) {
                    BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Actor is not allowed to fly ");
                }
            }
        }
    }
    return true;
}
}   // namespace ns_Script_SetAllowFlyingFunction

// @f4 0x14050d1a0
namespace ns_Script_GetInSharedCrimeFactionFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetInSharedCrimeFaction condition, evaluated into result with the parsed argument as its first parameter.
bool Script_GetInSharedCrimeFactionConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetInSharedCrimeFaction" (reference function), opcode 0x128c; this is the command's execute function, named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Reads its TESObjectREFR argument and evaluates GetInSharedCrimeFaction on the calling reference with it.
bool Cmd_GetInSharedCrimeFaction_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                         TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                         ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESObjectREFR* other = NULL;
    Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &other);
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_GetInSharedCrimeFactionConditionFunction(params, other, NULL, result);
}
}   // namespace ns_Script_GetInSharedCrimeFactionFunction

// @f4 0x14050d230
namespace ns_Script_GetBribeAmountFunction {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    uint32_t CalculateBribeAmount();           // the gold it takes to bribe the actor
};

const char* TESFullName_GetFullName_TESForm(TESObjectREFR* ref);     // the name of a reference for console output

// stand-in: the console log
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetBribeAmount)
bool Cmd_GetBribeAmount_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    if (thisObj) {
        Actor* actor = thisObj->AsActor();
        if (actor) {
            result = (float)actor->CalculateBribeAmount();
            if (Script_m_bSystemOutput) {
                ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
                log->PrintLine("%s costs %0.2f to bribe", TESFullName_GetFullName_TESForm(thisObj), result);
            }
        }
    }
    return true;
}
}   // namespace ns_Script_GetBribeAmountFunction

// @f4 0x14050d2e0
namespace ns_Script_GetBribeSuccessFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_GetBribeSuccessConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_GetBribeSuccessFunction(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_GetBribeSuccessConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_GetBribeSuccessFunction

// @f4 0x14050d320
namespace ns_Script_GetIntimidateSuccessFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_GetIntimidateSuccessConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_GetIntimidateSuccessFunction(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_GetIntimidateSuccessConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_GetIntimidateSuccessFunction

// @f4 0x14050d360
namespace ns_Script_GetArrestedStateFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_GetArrestedStateConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_GetArrestedStateFunction(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_GetArrestedStateConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_GetArrestedStateFunction

// @f4 0x14050d3a0
namespace ns_Script_GetArrestingActorFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_GetArrestingActorConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_GetArrestingActorFunction(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_GetArrestingActorConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_GetArrestingActorFunction

// @f4 0x14050d3e0
namespace ns_Script_ClearArrestStateFunction {
// Script_ClearArrestStateFunction: when the target reference is an actor whose AI process reports ready, resets
// that process, resets the actor and hands it to the manager. Always reports success.

class Actor;

class AIProcess
{
public:
    bool GetArrested();
    void SetArrested(int a_unk);
};

class TESObjectREFR
{
public:
    Actor* AsActor()
    {
        return formType == 0x41 ? reinterpret_cast<Actor*>(this) : 0;
    }

    unsigned char pad00[0x1a];
    unsigned char formType;
};

class Actor : public TESObjectREFR
{
public:
    void EvaluatePackage(int a_unk1, int a_unk2);

    unsigned char pad01b[0x2e5];
    AIProcess* currentProcess;
};

class ActorManager
{
public:
    void ProcessLists_StopCombatandAlarmonActor(Actor* a_actor, bool a_flag);
};

extern ActorManager* BSTSingletonSDMBase_pinstanceS_ProcessLists;

bool Script_ClearArrestStateFunction(void* a_param1, void* a_param2, TESObjectREFR* a_ref)
{
    if (a_ref) {
        Actor* actor = a_ref->AsActor();
        if (actor) {
            AIProcess* process = actor->currentProcess;
            if (process && process->GetArrested()) {
                process->SetArrested(0);
                actor->EvaluatePackage(0, 0);
                BSTSingletonSDMBase_pinstanceS_ProcessLists->ProcessLists_StopCombatandAlarmonActor(actor, true);
            }
        }
    }
    return true;
}
}   // namespace ns_Script_ClearArrestStateFunction

// @f4 0x14050d470
namespace ns_Script_SetActorHorseFunction {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: ObjectRefHandle (a handle to a reference)
struct ObjectRefHandle {
    ObjectRefHandle() {}
    ObjectRefHandle(const ObjectRefHandle& other) : m_handle(other.m_handle) {}
    bool operator==(const ObjectRefHandle& other) const { return m_handle == other.m_handle; }

    ObjectRefHandle* BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_GetHandle(TESObjectREFR* ref);   // makes the handle of a reference

    uint32_t m_handle;                  // 00
};

// stand-in: the movement controller of an actor
struct ActorMover {
    void ExtraDataList_SetHorse(const ObjectRefHandle& horse);   // sets the horse the actor rides
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    uint8_t pad1b[0x100 - 0x1b];
    ActorMover* m_mover;                // 100
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetHorseActor)
bool Cmd_SetHorseActor_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESObjectREFR* horse = 0;
    Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &horse);
    if (thisObj) {
        Actor* actor = thisObj->AsActor();
        if (actor && horse) {
            Actor* horseActor = horse->AsActor();
            if (horseActor) {
                ActorMover* mover = actor->m_mover;
                ObjectRefHandle handle;
                mover->ExtraDataList_SetHorse(*handle.BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_GetHandle(horse));
                return true;
            }
        }
        return true;
    }
    return true;
}
}   // namespace ns_Script_SetActorHorseFunction

// @f4 0x14050d790
namespace ns_Script_StopReferenceEffect {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

class PlayerCharacter;
class BGSReferenceEffect;
class ProcessLists;

extern PlayerCharacter* pPlayer_2;  // the player
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;     // the process lists, which play effect shaders and art on references

void ProcessLists_FinishModelEffect(ProcessLists* manager, TESObjectREFR* target, void* effectShader);  // stops an effect shader on a reference
void ProcessLists_FinishShaderEffect(ProcessLists* manager, TESObjectREFR* target, void* artObject);     // stops an art object on a reference
const char* TESObjectREFR_GetBaseFullName(TESObjectREFR* ref);                                 // a reference's display name, or NULL

// The base form class's virtual functions up to GetFormEditorID (slot 58, vtable offset 0x1D0); the earlier slots are
// not used here.
class TESFormVirtuals58 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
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
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual const char* GetFormEditorID();  // 58
};

// src: STRING "StopReferenceEffect" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Stops a reference effect's shader (+0x20) and art object (+0x28) on the calling reference (or the player) and, when
// console echo is on, reports it by the effect's editor ID.
bool Cmd_StopReferenceEffect_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                     TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                     ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    BGSReferenceEffect* effect = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &effect)) {
        return false;
    }
    if (!refObject) {
        refObject = reinterpret_cast<TESObjectREFR*>(pPlayer_2);
    }
    if (effect) {
        void* effectShader = *reinterpret_cast<void**>(reinterpret_cast<char*>(effect) + 0x20);
        void* artObject = *reinterpret_cast<void**>(reinterpret_cast<char*>(effect) + 0x28);
        if (effectShader) {
            ProcessLists_FinishModelEffect(BSTSingletonSDMBase_pinstanceS_ProcessLists, refObject, effectShader);
        }
        if (artObject) {
            ProcessLists_FinishShaderEffect(BSTSingletonSDMBase_pinstanceS_ProcessLists, refObject, artObject);
        }
        if (Script_m_bSystemOutput) {
            if (TESObjectREFR_GetBaseFullName(refObject)) {
                ConsoleLog* console = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
                console->PrintLine("Visual effect %s has been removed from %s",
                                       reinterpret_cast<TESFormVirtuals58*>(effect)->GetFormEditorID(), TESObjectREFR_GetBaseFullName(refObject));
            } else {
                ConsoleLog* console = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
                console->PrintLine("Visual effect %s has been removed from reference",
                                       reinterpret_cast<TESFormVirtuals58*>(effect)->GetFormEditorID());
            }
        }
    }
    return true;
}
}   // namespace ns_Script_StopReferenceEffect

// @f4 0x14050d8e0
namespace ns_Script_PlayShaderParticleGeometry {
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class BGSShaderParticleGeometryData : public TESForm {
};

void BSTempEffectSPG_FadeInSPG(BGSShaderParticleGeometryData* data, float seconds);  // plays the shader particle geometry effect

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "PlayShaderParticleGeometry" (short name "pspg"), opcode 0x129c; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Plays the given shader particle geometry over the given time; other form types are ignored.
bool Cmd_PlayShaderParticleGeometry_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                            TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                            ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* form = NULL;
    float seconds = 0.0f;
    Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &form, &seconds);
    if (form && form->cFormType == 0x3B) {
        BSTempEffectSPG_FadeInSPG(static_cast<BGSShaderParticleGeometryData*>(form), seconds);
    }
    return true;
}
}   // namespace ns_Script_PlayShaderParticleGeometry

// @f4 0x14050d960
namespace ns_Script_StopShaderParticleGeometry {
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class BGSShaderParticleGeometryData : public TESForm {
};

void BSTempEffectSPG_FadeOutSPG(BGSShaderParticleGeometryData* data, float seconds);  // stops the shader particle geometry effect

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "StopShaderParticleGeometry" (short name "sspg"), opcode 0x129d; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Stops the given shader particle geometry over the given time; other form types are ignored.
bool Cmd_StopShaderParticleGeometry_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                            TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                            ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* form = NULL;
    float seconds = 0.0f;
    Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &form, &seconds);
    if (form && form->cFormType == 0x3B) {
        BSTempEffectSPG_FadeOutSPG(static_cast<BGSShaderParticleGeometryData*>(form), seconds);
    }
    return true;
}
}   // namespace ns_Script_StopShaderParticleGeometry

// @f4 0x14050da80
namespace ns_Script_GetCombatStateFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// The GetCombatState condition, evaluated into result.
bool Script_GetCombatStateConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetCombatState" (reference function), opcode 0x1143; this is the command's execute function, named
// the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Evaluates GetCombatState on the calling reference, prints the result when console echo is on, and returns its status.
bool Cmd_GetCombatState_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    bool evaluated = Script_GetCombatStateConditionFunction(params, NULL, NULL, result);
    if (Script_m_bSystemOutput) {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("The actor's combat state: %0.2f", result);
    }
    return evaluated;
}
}   // namespace ns_Script_GetCombatStateFunction

// @f4 0x14050db10
namespace ns_Script_IsAttackingFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// The IsAttacking condition, evaluated into result.
bool Script_IsAttackingConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsAttacking", opcode 0x12a0; this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Evaluates IsAttacking on the calling reference and, when console echo is on, prints the result; returns the condition's status.
bool Cmd_IsAttacking_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                             TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                             uint32_t& offset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    bool evaluated = Script_IsAttackingConditionFunction(params, NULL, NULL, result);
    if (Script_m_bSystemOutput) {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("IsAttacking >> %0.2f", result);
    }
    return evaluated;
}
}   // namespace ns_Script_IsAttackingFunction

// @f4 0x14050dba0
namespace ns_Script_IsPowerAttackingFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// The IsPowerAttacking condition, evaluated into result.
bool Script_IsPowerAttackingConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsPowerAttacking", opcode 0x12a1; this is the command's execute function, named the way the modding
// community
// names command handlers (Cmd_<command>_Execute).
// Evaluates IsPowerAttacking on the calling reference and, when console echo is on, prints the result; returns the condition's status.
bool Cmd_IsPowerAttacking_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                  TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                  ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    bool evaluated = Script_IsPowerAttackingConditionFunction(params, NULL, NULL, result);
    if (Script_m_bSystemOutput) {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("IsPowerAttacking >> %0.2f", result);
    }
    return evaluated;
}
}   // namespace ns_Script_IsPowerAttackingFunction

// @f4 0x14050dc30
namespace ns_Script_IsMeleeAttackingFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// The IsMeleeAttacking condition, evaluated into result.
bool Script_IsMeleeAttackingConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsMeleeAttacking", opcode 0x131b; this is the command's execute function, named the way the modding
// community
// names command handlers (Cmd_<command>_Execute).
// Evaluates IsMeleeAttacking on the calling reference and, when console echo is on, prints the result; returns the condition's status.
bool Cmd_IsMeleeAttacking_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                  TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                  ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    bool evaluated = Script_IsMeleeAttackingConditionFunction(params, NULL, NULL, result);
    if (Script_m_bSystemOutput) {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("IsMeleeAttacking >> %0.2f", result);
    }
    return evaluated;
}
}   // namespace ns_Script_IsMeleeAttackingFunction

// @f4 0x14050dcc0
namespace ns_Script_IsLastHostileActorFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// The IsLastHostileActor condition, evaluated into result.
bool Script_IsLastHostileActorConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsLastHostileActor", opcode 0x12a2; this is the command's execute function, named the way the modding
// community
// names command handlers (Cmd_<command>_Execute).
// Evaluates IsLastHostileActor on the calling reference and, when console echo is on, prints the result; returns the condition's status.
bool Cmd_IsLastHostileActor_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                    TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                    ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    bool evaluated = Script_IsLastHostileActorConditionFunction(params, NULL, NULL, result);
    if (Script_m_bSystemOutput) {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("IsLastHostileActor >> %0.2f", result);
    }
    return evaluated;
}
}   // namespace ns_Script_IsLastHostileActorFunction

// @f4 0x14050dd50
namespace ns_Script_ShouldAttackKillFunction {
class TESObjectREFR;
class Actor;

// src: PDB 1.10.155
struct ConditionCheckParams
{
    TESObjectREFR* pActionRef;
    TESObjectREFR* pTargetRef;
    const void* pScopeQuest;
    const void* pScopeEvent;
    void* pScopeActor;
    const void* pRunningPackageData;
    void* pObjectTemplateItem;
    const void* pExtraForms[5];
    uint32_t uiExtraFormCount;
    bool bOutDispFailure;

    explicit ConditionCheckParams(TESObjectREFR* apSubject);
};

// src: PDB 1.10.155
class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...);
};

class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParamInfo, const char* apScriptData,
        uint32_t& arOpcodeOffset, TESObjectREFR* apThisObj, TESObjectREFR* apContainingObj,
        Script* apScriptObj, ScriptLocals* apLocals, ...);
    static bool ShouldAttackKillConditionFunction(ConditionCheckParams& arParams, void* apTarget,
        void* apUnk, float& arResult);
    static bool ShouldAttackKillFunction(const SCRIPT_PARAMETER* apParamInfo, const char* apScriptData,
        TESObjectREFR* apThisObj, TESObjectREFR* apContainingObj, Script* apScriptObj,
        ScriptLocals* apLocals, float& arResult, uint32_t& arOpcodeOffset);
};

// ConsoleLog singleton.
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

// Per-thread switch that mirrors condition results to the console.
extern __declspec(thread) char Script_m_bSystemOutput;

// src: PC_PDB_2019 0x14050dd50
bool Script::ShouldAttackKillFunction(const SCRIPT_PARAMETER* apParamInfo, const char* apScriptData,
    TESObjectREFR* apThisObj, TESObjectREFR* apContainingObj, Script* apScriptObj,
    ScriptLocals* apLocals, float& arResult, uint32_t& arOpcodeOffset)
{
    Actor* ptarget = nullptr;
    bool result = ParseParameters(apParamInfo, apScriptData, arOpcodeOffset, apThisObj,
        apContainingObj, apScriptObj, apLocals, &ptarget);
    if (!result)
        return result;

    ConditionCheckParams kdata(apThisObj);
    result = ShouldAttackKillConditionFunction(kdata, ptarget, nullptr, arResult);
    if (Script_m_bSystemOutput != 0)
    {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("ShouldAttackKill >> %0.2f", (double)arResult);
        return result;
    }
    return result;
}
}   // namespace ns_Script_ShouldAttackKillFunction

// @f4 0x14050e380
namespace ns_Script_SendStealAlarmFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

class ExtraDataList;
class TESForm;

// Shared, reference-counted instance data of an object (count at +8); the last release deletes it.
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();

    volatile long refCount;  // 08
};

// An object together with its instance data, holding a reference on the data.
class BGSObjectInstance {
public:
    BGSObjectInstance* BGSObjectInstance_ctor_TESForm(TESForm* object, TBO_InstanceData* instanceData);  // constructor

    TESForm* object;                  // 00
    TBO_InstanceData* instanceData;   // 08
};

// Drops one reference on instance data, deleting it with the last one.
inline void ReleaseInstanceData(TBO_InstanceData* instanceData)
{
    if (instanceData && _InterlockedDecrement(&instanceData->refCount) == 0) {
        delete instanceData;
    }
}

TBO_InstanceData* ExtraDataList_GetInstanceData(ExtraDataList* extraList);  // the reference's instance data
int16_t ExtraDataList_GetCount(ExtraDataList* extraList);            // the reference's item count
// Raises a steal alarm against the thief for an item reference.
void Actor_StealAlarm(TESObjectREFR* thief, TESObjectREFR* item, BGSObjectInstance* instance, int32_t count, uint32_t unk1,
                   void* unk2, bool unk3);

// src: STRING "SendStealAlarm" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Raises a steal alarm for the calling item reference against the given actor. It returns whether the argument parsed,
// but goes on either way.
bool Cmd_SendStealAlarm_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    bool parsed = true;
    TESObjectREFR* thief = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &thief)) {
        parsed = false;
    }
    if (refObject && thief) {
        ExtraDataList* extraList = *reinterpret_cast<ExtraDataList**>(reinterpret_cast<char*>(refObject) + 0x100);
        TESForm* baseObject = *reinterpret_cast<TESForm**>(reinterpret_cast<char*>(refObject) + 0xE0);
        BGSObjectInstance instance;
        instance.BGSObjectInstance_ctor_TESForm(baseObject, ExtraDataList_GetInstanceData(extraList));
        Actor_StealAlarm(thief, refObject, &instance,
                      ExtraDataList_GetCount(*reinterpret_cast<ExtraDataList**>(reinterpret_cast<char*>(refObject) + 0x100)), 0,
                      NULL, true);
        if (Script_m_bSystemOutput) {
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("steal alarm sent ");
        }
        ReleaseInstanceData(instance.instanceData);
    }
    return parsed;
}
}   // namespace ns_Script_SendStealAlarmFunction

// @f4 0x14050e4b0
namespace ns_Script_GetActivationHeightFunction {
struct Script_GetActivationHeightFunction_Form {
    char unknown0[0x1a];
    uint8_t formType;
};

struct Script_GetActivationHeightFunction_Query {
    char data[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(Script_GetActivationHeightFunction_Query* query, Script_GetActivationHeightFunction_Form* reference);
bool Script_GetActivationHeightConditionFunction(Script_GetActivationHeightFunction_Query* query, int first, int second, float* result);
void ConsoleLog_PrintLine(void* console, const char* format, ...);

extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern __declspec(thread) bool Script_m_bSystemOutput;

// GetActivationHeight: measures the reference's activation height into the result and echoes it when console echo is on.
bool Script_GetActivationHeightFunction(void* machine, uint32_t stackId, Script_GetActivationHeightFunction_Form* form, void* unused, void* unused2, void* unused3, float* result)
{
    bool found = false;
    if (form) {
        Script_GetActivationHeightFunction_Form* reference = form->formType == 0x41 ? form : 0;
        if (reference) {
            Script_GetActivationHeightFunction_Query query;
            ConditionCheckParams_ctor_TESObjectREFR(&query, form);
            found = Script_GetActivationHeightConditionFunction(&query, 0, 0, result);
            if (Script_m_bSystemOutput) {
                ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "GetActivationHeight >> %0.2f", (double)*result);
            }
        }
    }
    return found;
}
}   // namespace ns_Script_GetActivationHeightFunction

// @f4 0x14050e570
namespace ns_Script_KnockAreaEffectFunction {
// src: PC_PDB_2019 0x14050e570
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;

class Script
{
public:
    static bool KnockAreaEffectFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                        TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                        ScriptLocals* apScriptLocals, float& arReturnValue, unsigned int& arOffset);

    // src: PC_PDB_2019 0x1404e37d0
    static bool ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, unsigned int& offset,
                                TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                ScriptLocals* scriptLocals, ...);
};

// src: PC_PDB_2019 0x140d1ae30
class BGSImpactManager
{
public:
    void KnockAreaEffect(TESObjectREFR* reference, float magnitude, float radius);
};

// src: PC_PDB_2019 0x141262e90
class ConsoleLog
{
public:
    void PrintLine(const char* format, ...);
};

extern BGSImpactManager* BSTSingletonSDMBase_pinstanceS_BGSImpactManager;  // src: PC_PDB_2019 singleton pointer
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;        // src: PC_PDB_2019 singleton pointer

// src: reasoned name from the per-thread console logging condition
extern __declspec(thread) bool Script_m_bSystemOutput;

// src: PC_PDB_2019 0x14050e570
bool Script::KnockAreaEffectFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                     TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                     ScriptLocals* apScriptLocals, float&, unsigned int& arOffset)
{
    float fmagnitude = 0.0f;
    float fradius = 0.0f;
    // Q14: Start from the success status and record each failure before reporting it.
    bool succeeded = true;
    if (ParseParameters(apParameters, apCompiledParams, arOffset, apRefObject, apContainer, apScript,
                        apScriptLocals, &fmagnitude, &fradius)) {
        if (apRefObject) {
            BSTSingletonSDMBase_pinstanceS_BGSImpactManager->KnockAreaEffect(apRefObject, fmagnitude, fradius);
        } else {
            succeeded = false;
            if (Script_m_bSystemOutput) {
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Unable to find the reference.");
            }
        }
    } else {
        succeeded = false;
        if (Script_m_bSystemOutput) {
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Failed to extract the parameters.");
        }
    }
    return succeeded;
}
}   // namespace ns_Script_KnockAreaEffectFunction

// @f4 0x14050e660
namespace ns_Script_IsFleeingFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The IsFleeing condition: 1.0 when the subject is an actor that is fleeing.
bool Script_IsFleeingConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsFleeing" (the script command whose execute function this is, opcode 0x1149).
// Console and script form of IsFleeing: evaluates the condition on the calling reference.
bool Script_IsFleeingFunction(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    if (refObject) {
        ConditionCheckParams params;
        params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
        return Script_IsFleeingConditionFunction(params, NULL, NULL, result);
    }
    return false;
}
}   // namespace ns_Script_IsFleeingFunction

// @f4 0x14050e760
namespace ns_Script_GetStolenItemValueCrimeFunction {
// Forward declarations for types used by this function
struct SCRIPT_PARAMETER;
struct TESObjectREFR;
struct Script;
struct ScriptLocals;
struct TESFaction;
struct TESQuest;
struct BGSStoryEvent;
struct Actor;
struct BGSPackageDataList;
struct TESForm;

// ConditionCheckParams from PDB 1.10.155 // src: PDB 1.10.155
struct __declspec(align(4)) ConditionCheckParams
{
    TESObjectREFR *pActionRef;
    TESObjectREFR *pTargetRef;
    const TESQuest *pScopeQuest;
    const BGSStoryEvent *pScopeEvent;
    Actor *pScopeActor;
    const BGSPackageDataList *pRunningPackageData;
    void *pObjectTemplateItem; // BGSMod::Template::Item*
    const TESForm *pExtraForms[5];
    unsigned int uiExtraFormCount;
    bool bOutDispFailure;
};

// Callee declarations
extern "C" char __fastcall Script_ParseParameters(
    const SCRIPT_PARAMETER *apParameters,
    const char *apCompiledParams,
    unsigned int *auiOffset,
    TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer,
    Script *apScript,
    ScriptLocals *apScriptLocals,
    TESFaction **pfaction);

extern "C" void __fastcall ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams *thisPtr, TESObjectREFR *apRefObject);

extern "C" char __fastcall Script_GetStolenItemValueCrimeConditionFunction(
    ConditionCheckParams *kdata,
    TESFaction *pfaction,
    void *param3,
    float *afReturnValue);

// Script::GetStolenItemValueCrimeFunction  // src: PDB 1.10.155
char __fastcall Script_GetStolenItemValueCrimeFunction(
    const SCRIPT_PARAMETER *apParameters,
    const char *apCompiledParams,
    TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer,
    Script *apScript,
    ScriptLocals *apScriptLocals,
    float *afReturnValue,
    unsigned int *auiOffset)
{
    TESFaction *pfaction = nullptr;
    ConditionCheckParams kdata;

    if (!Script_ParseParameters(
            apParameters,
            apCompiledParams,
            auiOffset,
            apRefObject,
            apContainer,
            apScript,
            apScriptLocals,
            &pfaction))
    {
        ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
        return Script_GetStolenItemValueCrimeConditionFunction(&kdata, pfaction, nullptr, afReturnValue);
    }
    return 0;
}
}   // namespace ns_Script_GetStolenItemValueCrimeFunction

// @f4 0x14050e800
namespace ns_Script_GetStolenItemValueNoCrimeFunction {
struct Localm88;

struct Member10_Localm88
{
	char data[0x8];
};

struct Localm88
{
	unsigned __int64 u0;
	char pad08[0x8];
	Member10_Localm88 k10;
	char pad18[0x68];
};

unsigned char Script_ParseParameters(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, void*);
void ConditionCheckParams_ctor_TESObjectREFR(void*, unsigned __int64);
unsigned char Script_GetStolenItemValueNoCrimeConditionFunction(void*, unsigned int, unsigned int, unsigned __int64);

unsigned char Script_GetStolenItemValueNoCrimeFunction(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, unsigned __int64 auiArg6, unsigned __int64 auiArg7)
{
	Localm88 kLocalm88;
	kLocalm88.u0 = 0;
	unsigned char r0 = Script_ParseParameters(auiArg0, auiArg1, auiArg7, auiArg2, auiArg3, auiArg4, auiArg5, &kLocalm88);
	if (!(unsigned char)r0)
	{
	ConditionCheckParams_ctor_TESObjectREFR(&kLocalm88.k10, auiArg2);
	unsigned char r2 = Script_GetStolenItemValueNoCrimeConditionFunction(&kLocalm88.k10, 0, 0, auiArg6);
	return (unsigned char)r2;
	}
	return 0;
}
}   // namespace ns_Script_GetStolenItemValueNoCrimeFunction

// @f4 0x14050e890
namespace ns_Script_IsCloserToAThanBFunction {
struct QueryResult {
    uint8_t unk00[0x70];
};

bool Script_ParseParameters(void* a, void* b, void* h, void* c, void* d, void* e, void* f, void** first, void** second);
void ConditionCheckParams_ctor_TESObjectREFR(QueryResult* result, void* c);
bool Script_IsCloserToAThanBConditionFunction(QueryResult* result, void* first, void* second, void* g);

// Runs the query unless the quick check handles it.
bool Script_IsCloserToAThanBFunction(void* a, void* b, void* c, void* d, void* e, void* f, void* g, void* h) {
    void* first;
    void* second;
    if (!Script_ParseParameters(a, b, h, c, d, e, f, &first, &second)) {
        QueryResult result;
        ConditionCheckParams_ctor_TESObjectREFR(&result, c);
        return Script_IsCloserToAThanBConditionFunction(&result, first, second, g);
    }
    return false;
}
}   // namespace ns_Script_IsCloserToAThanBFunction

// @f4 0x14050e930
namespace ns_Script_LevelMinusPCLevelFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// The LevelMinusPCLevel condition, evaluated into result.
bool Script_LevelMinusPCLevelConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "LevelMinusPCLevel", opcode 0x1242; this is the command's execute function, named the way the modding
// community
// names command handlers (Cmd_<command>_Execute).
// Evaluates LevelMinusPCLevel on the calling reference and, when console echo is on, prints the result; returns the condition's status.
bool Cmd_LevelMinusPCLevel_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    bool evaluated = Script_LevelMinusPCLevelConditionFunction(params, NULL, NULL, result);
    if (Script_m_bSystemOutput) {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("LevelMinusPCLevel >> %0.2f", result);
    }
    return evaluated;
}
}   // namespace ns_Script_LevelMinusPCLevelFunction

// @f4 0x14050e9c0
namespace ns_Script_IsProtectedFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// The IsProtected condition, evaluated into result.
bool Script_IsProtectedConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsProtected", opcode 0x11dc; this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Evaluates IsProtected on the calling reference and, when console echo is on, prints the result.
bool Cmd_IsProtected_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                             TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                             uint32_t& offset)
{
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    Script_IsProtectedConditionFunction(params, NULL, NULL, result);
    if (Script_m_bSystemOutput) {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("IsProtected >> %0.2f", result);
    }
    return true;
}
}   // namespace ns_Script_IsProtectedFunction

// @f4 0x14050ea40
namespace ns_Script_IsInFriendStateFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_IsInFriendStateConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_IsInFriendStateFunction(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_IsInFriendStateConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_IsInFriendStateFunction

// @f4 0x14050ea80
namespace ns_Script_IsBribedFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_IsBribedConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_IsBribedFunction(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_IsBribedConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_IsBribedFunction

// @f4 0x14050eac0
namespace ns_Script_IsIntimidatedFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_IsIntimidatedConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_IsIntimidatedFunction(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_IsIntimidatedConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_IsIntimidatedFunction

// @f4 0x14050eb00
namespace ns_Script_IsPlayerInRegion {
struct Parameter;
struct Script;
struct ScriptLocals;
struct Reference;
struct Form;
struct ConditionContext
{
    Reference* subject;
    Reference* target;
    Reference* actionReference;
    Form* quest;
    Form* package;
    Form* location;
    Form* keyword;
    Form* eventData;
    Form* alias;
    Form* combatTarget;
    Form* linkedReference;
    Form* item;
    uint32_t flags;
    bool swapSubjectAndTarget;
};

bool Script_ParseParameters(const Parameter* parameters, const void* bytecode, uint32_t* offset,
                   Reference* subject, Reference* target, Script* script, ScriptLocals* locals, ...);
ConditionContext* ConditionCheckParams_ctor_TESObjectREFR(ConditionContext* context, Reference* subject);
bool Script_IsPlayerInRegionConditionFunction(ConditionContext* context, Form* region, Form* unused, float* result);

bool Script_IsPlayerInRegion(const Parameter* parameters, const void* bytecode, Reference* subject,
                   Reference* target, Script* script, ScriptLocals* locals, float* result, uint32_t* offset)
{
    Form* region = 0;
    if (!Script_ParseParameters(parameters, bytecode, offset, subject, target, script, locals, &region))
        return false;

    ConditionContext context;
    ConditionCheckParams_ctor_TESObjectREFR(&context, subject);
    return Script_IsPlayerInRegionConditionFunction(&context, region, 0, result);
}
}   // namespace ns_Script_IsPlayerInRegion

// @f4 0x14050eba0
namespace ns_Script_SetPlayerAIDrivenFuncton {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class ActorValueInfo;
class BGSNote;

class PlayerCharacter {
public:
    void PlayerCharacter_IncrementSkill(ActorValueInfo* skill, int32_t points);  // raises one of the player's skills
    void SetAIControlledPackage(bool aiDriven);                          // hands the player to (or back from) AI control
    void PlayerCharacter_AddNote(BGSNote* note);                          // adds a note (holotape) to the player
};

extern PlayerCharacter* pPlayer_2;  // the player


// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetPlayerAIDriven", opcode 0x11bb; this is the command's execute function, named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Puts the player under AI control (nonzero) or gives control back (zero).
bool Cmd_SetPlayerAIDriven_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t driven = 0;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &driven)) {
        return false;
    }
    if (driven == 0) {
        pPlayer_2->SetAIControlledPackage(false);
    } else {
        pPlayer_2->SetAIControlledPackage(true);
    }
    return true;
}
}   // namespace ns_Script_SetPlayerAIDrivenFuncton

// @f4 0x14050ec20
namespace ns_Script_MountActorFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

class Actor;

bool Actor_InitiateMountPackage(Actor* rider, Actor* mount);  // puts the rider on the mount; false when that fails

// The reference as an actor (form type 0x41), or NULL.
inline Actor* AsActor(TESObjectREFR* ref)
{
    return reinterpret_cast<const uint8_t*>(ref)[0x1A] == 0x41 ? reinterpret_cast<Actor*>(ref) : NULL;
}

// Whether an actor can carry a rider: bit 1 of its flags at +0x43C.
inline bool CanBeMounted(const Actor* actor)
{
    return (*reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(actor) + 0x43C) >> 1) & 1;
}

// src: STRING "MountActor" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Mounts the calling actor on the actor given as the argument, when that actor can be mounted (bit 1 of the flags at
// +0x43C), and reports on the console why it could not.
bool Cmd_MountActor_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                            TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                            ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    bool mounted = true;
    TESObjectREFR* target = NULL;
    Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &target);
    if (refObject && target && refObject != target) {
        Actor* rider = AsActor(refObject);
        Actor* mount = AsActor(target);
        if (rider && mount) {
            if (CanBeMounted(mount)) {
                mounted = Actor_InitiateMountPackage(rider, mount);
            } else if (Script_m_bSystemOutput) {
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("The target does not support mounting.");
            }
        } else if (Script_m_bSystemOutput) {
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Two actors are required.");
        }
    } else if (Script_m_bSystemOutput) {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Two actors are required.");
    }
    if (Script_m_bSystemOutput && !mounted) {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("The actor mount failed.");
    }
    return mounted;
}
}   // namespace ns_Script_MountActorFunction

// @f4 0x14050ed70
namespace ns_Script_DismountActorFunction {
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class TESFaction;

class Actor : public TESObjectREFR {
public:
    void Actor_SetCrimeTrackingFaction(TESFaction* faction);         // sets the actor's crime faction
    void Actor_SetCommandState(bool commandable, bool unk);  // sets whether the actor accepts commands
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes command results to the console

bool Actor_IsOnMount(Actor* actor);  // whether the actor is mounted
bool Actor_InitiateDismountPackage(Actor* actor);  // dismounts the actor

// src: STRING "DismountActor" (reference function), opcode 0x12dd; this is the command's execute function, named the
// way the modding community names command handlers (Cmd_<command>_Execute).
// Dismounts the calling actor; with console echo on, explains why nothing happened or that the dismount failed.
bool Cmd_DismountActor_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                               TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                               uint32_t& offset)
{
    bool succeeded = true;
    Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals);
    if (refObject) {
        Actor* actor = refObject->cFormType == 0x41 ? static_cast<Actor*>(refObject) : NULL;
        if (actor) {
            if (Actor_IsOnMount(actor)) {
                succeeded = Actor_InitiateDismountPackage(actor);
            } else if (Script_m_bSystemOutput) {
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("The actor is not mounted.");
            }
        } else if (Script_m_bSystemOutput) {
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("The reference must be an actor.");
        }
    } else if (Script_m_bSystemOutput) {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("A reference is required.");
    }
    if (Script_m_bSystemOutput && !succeeded) {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("The actor dismount failed.");
    }
    return succeeded;
}
}   // namespace ns_Script_DismountActorFunction

// @f4 0x14050eea0
namespace ns_Script_CanProduceForWorkshopFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_CanProduceForWorkshopConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_CanProduceForWorkshopFunction(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_CanProduceForWorkshopConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_CanProduceForWorkshopFunction

// @f4 0x14050eee0
namespace ns_Script_GetWorkshopObjectCountFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetWorkshopObjectCount condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetWorkshopObjectCountConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetWorkshopObjectCount", opcode 0x12b3; this is the command's execute function, named the way the
// modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (ObjectID) and evaluates GetWorkshopObjectCount on the calling reference with them.
bool Cmd_GetWorkshopObjectCount_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                        TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                        ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* first = NULL;
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        ConditionCheckParams params;
        params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
        return Script_GetWorkshopObjectCountConditionFunction(params, first, NULL, result);
    }
    return false;
}
}   // namespace ns_Script_GetWorkshopObjectCountFunction

// @f4 0x14050ef80
namespace ns_Script_GetActorStanceFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_GetActorStanceConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_GetActorStanceFunction(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_GetActorStanceConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_GetActorStanceFunction

// @f4 0x14050efc0
namespace ns_Script_GetActorGunStateFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_GetActorGunStateConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_GetActorGunStateFunction(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_GetActorGunStateConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_GetActorGunStateFunction

// @f4 0x14050f000
namespace ns_Script_GetVoiceLineLengthFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_GetVoiceLineLengthConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_GetVoiceLineLengthFunction(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_GetVoiceLineLengthConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_GetVoiceLineLengthFunction

// @f4 0x14050f040
namespace ns_Script_GetActorActivatedFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_GetActorActivatedConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_GetActorActivatedFunction(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_GetActorActivatedConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_GetActorActivatedFunction

// @f4 0x14050f080
namespace ns_Script_GetMovementIdleMatchesFunction {
struct SCRIPT_PARAMETER;
struct TESObjectREFR;
struct Script;
struct ScriptLocals;
struct TESQuest;
struct BGSStoryEvent;
struct Actor;
struct BGSPackageDataList;
struct TESForm;

// src: PDB 1.10.155
struct __declspec(align(4)) ConditionCheckParams
{
    TESObjectREFR *pActionRef;
    TESObjectREFR *pTargetRef;
    const TESQuest *pScopeQuest;
    const BGSStoryEvent *pScopeEvent;
    Actor *pScopeActor;
    const BGSPackageDataList *pRunningPackageData;
    void *pObjectTemplateItem;
    const TESForm *pExtraForms[5];
    unsigned int uiExtraFormCount;
    bool bOutDispFailure;
};

// src: PDB 1.10.155
struct CurrentState
{
    int eFromSpeed;
    int eFromDirection;
};

// src: PDB 1.10.155
struct DesiredState
{
    int eToSpeed;
    int eToDirection;
};

extern "C" bool __fastcall Script_ParseParameters(
    const SCRIPT_PARAMETER *apParameters,
    const char *apCompiledParams,
    unsigned int *auiOffset,
    TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer,
    Script *apScript,
    ScriptLocals *apScriptLocals,
    CurrentState *fromState,
    DesiredState *toState);

extern "C" void __fastcall ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams *kdata, TESObjectREFR *apRefObject);

extern "C" bool __fastcall Script_GetMovementIdleMatchesConditionFunction(
    ConditionCheckParams *kdata,
    CurrentState *fromState,
    DesiredState *toState,
    float *afReturnValue);

// Script::GetMovementIdleMatchesFunction  // src: PDB 1.10.155
bool __fastcall Script_GetMovementIdleMatchesFunction(
    const SCRIPT_PARAMETER *apParameters,
    const char *apCompiledParams,
    TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer,
    Script *apScript,
    ScriptLocals *apScriptLocals,
    float *afReturnValue,
    unsigned int *auiOffset)
{
    CurrentState fromState = {};
    DesiredState toState = {};
    ConditionCheckParams kdata;

    if (Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
                      apContainer, apScript, apScriptLocals, &fromState, &toState))
    {
        ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
        return Script_GetMovementIdleMatchesConditionFunction(&kdata, &fromState, &toState, afReturnValue);
    }
    return false;
}
}   // namespace ns_Script_GetMovementIdleMatchesFunction

// @f4 0x14050f130
namespace ns_Script_GetAngryWithPlayerFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_GetAngryWithPlayerConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_GetAngryWithPlayerFunction(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_GetAngryWithPlayerConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_GetAngryWithPlayerFunction

// @f4 0x14050f170
namespace ns_Script_GetCommandDistanceFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_GetCommandDistanceConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_GetCommandDistanceFunction(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_GetCommandDistanceConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_GetCommandDistanceFunction

// @f4 0x14050f1b0
namespace ns_Script_GetCommandLocationDistanceFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_GetCommandLocationDistanceConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_GetCommandLocationDistanceFunction(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_GetCommandLocationDistanceConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_GetCommandLocationDistanceFunction

// @f4 0x14050f1f0
namespace ns_Script_GetTypeofCommandPerformFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_GetTypeofCommandPerformConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_GetTypeofCommandPerformFunction(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_GetTypeofCommandPerformConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_GetTypeofCommandPerformFunction

// @f4 0x14050f230
namespace ns_Script_IsPoweredFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_IsPoweredConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_IsPoweredFunction(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_IsPoweredConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_IsPoweredFunction

// @f4 0x14050f270
namespace ns_Script_GetSpeechChallengeSuccessFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_GetSpeechChallengeSuccessConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_GetSpeechChallengeSuccessFunction(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_GetSpeechChallengeSuccessConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_GetSpeechChallengeSuccessFunction

// @f4 0x14050f2b0
namespace ns_Script_GetLoadedAmmoCountFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_GetLoadedAmmoCountConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_GetLoadedAmmoCountFunction(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_GetLoadedAmmoCountConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_GetLoadedAmmoCountFunction

// @f4 0x14050f2f0
namespace ns_Script_GetInfoChallengeSuccessFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_GetInfoChallengeSuccessConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_GetInfoChallengeSuccessFunction(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_GetInfoChallengeSuccessConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_GetInfoChallengeSuccessFunction

// @f4 0x14050f330
namespace ns_Script_HasValidRumorTopicFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_HasValidRumorTopicConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_HasValidRumorTopicFunction(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_HasValidRumorTopicConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_HasValidRumorTopicFunction

// @f4 0x14050f370
namespace ns_Script_GetWeaponEquipIndexFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_GetWeaponEquipIndexConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_GetWeaponEquipIndexFunction(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_GetWeaponEquipIndexConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_GetWeaponEquipIndexFunction

// @f4 0x14050f3b0
namespace ns_Script_GetSceneActionPercentFunction {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class Script;
class ScriptLocals;

// stand-in: TESForm (only the form id is used here)
class TESForm {
public:
    void* m_vtable;                     // 00
    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;                  // 14
};

class BGSScene : public TESForm {};

// stand-in: what a condition function is evaluated on
struct ConditionCheckParams {
    void ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subject);     // the constructor: subject reference, no target

    uint8_t data[0x70];
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
bool Script_GetSceneActionPercentConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);  // the condition

// src: string in the executable (console command table: GetSceneActionPercent)
bool Cmd_GetSceneActionPercent_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    BGSScene* scene = 0;
    uint32_t actionIndex = 0;
    if (Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &scene,
            &actionIndex)) {
        ConditionCheckParams params;
        params.ConditionCheckParams_ctor_TESObjectREFR(thisObj);
        return Script_GetSceneActionPercentConditionFunction(params, (void*)(uintptr_t)(scene ? scene->m_formID : 0), (void*)(uintptr_t)actionIndex, result);
    }
    return false;
}
}   // namespace ns_Script_GetSceneActionPercentFunction

// @f4 0x14050f470
namespace ns_Script_IsSeatOccupiedFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_IsSeatOccupiedConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_IsSeatOccupiedFunction(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_IsSeatOccupiedConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_IsSeatOccupiedFunction

// @f4 0x14050f4b0
namespace ns_Script_IsPlayerRidingFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_IsPlayerRidingConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_IsPlayerRidingFunction(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_IsPlayerRidingConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_IsPlayerRidingFunction

// @f4 0x14050f4f0
namespace ns_Script_GetPlayerVisualDetectionFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_GetPlayerVisualDetectionConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_GetPlayerVisualDetectionFunction(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_GetPlayerVisualDetectionConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_GetPlayerVisualDetectionFunction

// @f4 0x14050f530
namespace ns_Script_GetPlayerAudioDetectionFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_GetPlayerAudioDetectionConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_GetPlayerAudioDetectionFunction(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_GetPlayerAudioDetectionConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_GetPlayerAudioDetectionFunction

// @f4 0x14050f570
namespace ns_Script_GetCombatVisualDetectionFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_GetCombatVisualDetectionConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_GetCombatVisualDetectionFunction(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_GetCombatVisualDetectionConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_GetCombatVisualDetectionFunction

// @f4 0x14050f5b0
namespace ns_Script_GetCombatAudioDetectionFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_GetCombatAudioDetectionConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_GetCombatAudioDetectionFunction(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_GetCombatAudioDetectionConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_GetCombatAudioDetectionFunction

// @f4 0x14050f5f0
namespace ns_Script_WouldRefuseCommandFunction {
struct Localm88;

struct Member10_Localm88
{
	char data[0x8];
};

struct Localm88
{
	unsigned __int64 u0;
	char pad08[0x8];
	Member10_Localm88 k10;
	char pad18[0x68];
};

unsigned char Script_ParseParameters(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, void*);
void ConditionCheckParams_ctor_TESObjectREFR(void*, unsigned __int64);
unsigned char Script_WouldRefuseCommandConditionFunction(void*, unsigned __int64, unsigned int, unsigned __int64);

unsigned char Script_WouldRefuseCommandFunction(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, unsigned __int64 auiArg6, unsigned __int64 auiArg7)
{
	Localm88 kLocalm88;
	kLocalm88.u0 = 0;
	unsigned char r0 = Script_ParseParameters(auiArg0, auiArg1, auiArg7, auiArg2, auiArg3, auiArg4, auiArg5, &kLocalm88);
	if ((unsigned char)r0)
	{
	ConditionCheckParams_ctor_TESObjectREFR(&kLocalm88.k10, auiArg2);
	unsigned char r2 = Script_WouldRefuseCommandConditionFunction(&kLocalm88.k10, kLocalm88.u0, 0, auiArg6);
	return (unsigned char)r2;
	}
	return 1;
}
}   // namespace ns_Script_WouldRefuseCommandFunction

// @f4 0x14050f690
namespace ns_Script_GetNoteTypeFunction {
struct ScriptParameter;
struct Script;
struct ScriptLocals;
struct WorldReference;
struct NoteRecord;

struct ScriptCallContext
{
    WorldReference* subject;
    uintptr_t argumentStorage[11];
    uint32_t argumentCount;
    bool hasResult;
};

bool Script_ParseParameters(const ScriptParameter* parameters, const char* bytecode,
                   uint32_t* offset, WorldReference* subject, WorldReference* container,
                   Script* script, ScriptLocals* locals, NoteRecord** note);
void ConditionCheckParams_ctor_TESObjectREFR(ScriptCallContext* context, WorldReference* subject);
bool Script_GetNoteTypeConditionFunction(ScriptCallContext* context, NoteRecord* note, void* reserved, float* result);

bool Script_GetNoteTypeFunction(const ScriptParameter* parameters, const char* bytecode,
                   WorldReference* subject, WorldReference* container,
                   Script* script, ScriptLocals* locals, float* result, uint32_t* offset)
{
    NoteRecord* note = 0;
    if (Script_ParseParameters(parameters, bytecode, offset, subject, container, script, locals, &note))
    {
        ScriptCallContext context;
        ConditionCheckParams_ctor_TESObjectREFR(&context, subject);
        return Script_GetNoteTypeConditionFunction(&context, note, 0, result);
    }
    return true;
}
}   // namespace ns_Script_GetNoteTypeFunction

// @f4 0x14050f730
namespace ns_Script_IsStartingActionFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_IsStartingActionConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_IsStartingActionFunction(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_IsStartingActionConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_IsStartingActionFunction

// @f4 0x14050f770
namespace ns_Script_IsMidActionFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_IsMidActionConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_IsMidActionFunction(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_IsMidActionConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_IsMidActionFunction

// @f4 0x14050f7b0
namespace ns_Script_GetWorkshopResourceDamageFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class ActorValueInfo;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetWorkshopResourceDamage condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetWorkshopResourceDamageConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetWorkshopResourceDamage" (reference function), opcode 0x1295; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Actor Value) and evaluates GetWorkshopResourceDamage on the calling reference with them.
bool Cmd_GetWorkshopResourceDamage_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                           TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                           ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    ActorValueInfo* first = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_GetWorkshopResourceDamageConditionFunction(params, first, NULL, result);
}
}   // namespace ns_Script_GetWorkshopResourceDamageFunction

// @f4 0x14050f950
namespace ns_Script_HasKeyFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The HasKey condition, evaluated into result with the parsed argument as its first parameter.
bool Script_HasKeyConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "HasKey" (reference function), opcode 0x11b6; this is the command's execute function, named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Reads its TESObjectREFR argument and evaluates HasKey on the calling reference with it.
bool Cmd_HasKey_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                        TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                        uint32_t& offset)
{
    TESObjectREFR* door = NULL;
    Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &door);
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_HasKeyConditionFunction(params, door, NULL, result);
}
}   // namespace ns_Script_HasKeyFunction

// @f4 0x14050fba0
namespace ns_Script_TanFunction {
struct SCRIPT_PARAMETER; // src: PDB 1.10.155
struct TESObjectREFR; // src: PDB 1.10.155
struct Script; // src: PDB 1.10.155
struct ScriptLocals; // src: PDB 1.10.155

bool __fastcall Script_ParseParameters(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
    unsigned int *auiOffset, TESObjectREFR *apRefObject, TESObjectREFR *apContainer,
    Script *apScript, ScriptLocals *apScriptLocals, float *afValue, int *barc);
float __fastcall atanf_2(float farg);
float __fastcall tanf_2(float farg);
extern float RAD_TO_DEG_TESScriptFunctions;
extern float DEG_TO_RAD_TESScriptFunctions;

bool __fastcall Script_TanFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
    TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
    ScriptLocals *apScriptLocals, float *afReturnValue, unsigned int *auiOffset)
{
    int barc = 0;
    float farg = 0.0f;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer,
                       apScript, apScriptLocals, &farg, &barc))
        return false;
    if (barc != 0)
        *afReturnValue = atanf_2(farg) * RAD_TO_DEG_TESScriptFunctions;
    else
        *afReturnValue = tanf_2(DEG_TO_RAD_TESScriptFunctions * farg);
    return true;
}
}   // namespace ns_Script_TanFunction

// @f4 0x14050fe40
namespace ns_Script_AutoDisplayObjectives {
// Always true (a trivial override).
bool Script_AutoDisplayObjectives()
{
    return true;
}
}   // namespace ns_Script_AutoDisplayObjectives

// @f4 0x14050fe50
namespace ns_Script_KillQuestUpdates {
// Always true (a trivial override).
bool Script_KillQuestUpdates()
{
    return true;
}
}   // namespace ns_Script_KillQuestUpdates

// @f4 0x14050ffa0
namespace ns_Script_HasKeywordFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The HasKeyword condition, evaluated into result with the parsed arguments as its parameters.
bool Script_HasKeywordConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "HasKeyword" (reference function), opcode 0x1230; this is the command's execute function, named the
// way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Keyword) and evaluates HasKeyword on the calling reference with them.
bool Cmd_HasKeyword_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                            TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                            uint32_t& offset)
{
    TESForm* first = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_HasKeywordConditionFunction(params, first, NULL, result);
}
}   // namespace ns_Script_HasKeywordFunction

// @f4 0x140510040
namespace ns_Script_AddKeywordFunction {
bool Script_ParseParameters(void*,void*,void*,void*,void*,void*,void*,void**);
struct Local{void* field00;void* field08;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void ConditionCheckParams_ctor_TESObjectREFR(void*);};struct Object{void TESObjectREFR_AddKeyword(void*);};
bool Script_AddKeywordFunction(void* info,void* data,Object* self,void* containing,void* script,void* events,float* result,void* offset){void* form=0;if(!Script_ParseParameters(info,data,offset,self,containing,script,events,&form))return false;Local local;local.ConditionCheckParams_ctor_TESObjectREFR(self);if(self){self->TESObjectREFR_AddKeyword(form);*result=1.0f;}return true;}
}   // namespace ns_Script_AddKeywordFunction

// @f4 0x1405100e0
namespace ns_Script_HasMagicEffectKeywordFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The HasMagicEffectKeyword condition, evaluated into result with the parsed arguments as its parameters.
bool Script_HasMagicEffectKeywordConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "HasMagicEffectKeyword" (reference function), opcode 0x12bb; this is the command's execute function,
// named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Keyword) and evaluates HasMagicEffectKeyword on the calling reference with them.
bool Cmd_HasMagicEffectKeyword_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                       TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                       ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* first = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_HasMagicEffectKeywordConditionFunction(params, first, NULL, result);
}
}   // namespace ns_Script_HasMagicEffectKeywordFunction

// @f4 0x140510180
namespace ns_Script_IsCommandedActorFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_IsCommandedActorConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_IsCommandedActorFunction(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_IsCommandedActorConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_IsCommandedActorFunction

// @f4 0x1405101c0
namespace ns_Script_WornHasKeywordFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The WornHasKeyword condition, evaluated into result with the parsed arguments as its parameters.
bool Script_WornHasKeywordConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "WornHasKeyword" (reference function), opcode 0x12aa; this is the command's execute function, named
// the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Keyword) and evaluates WornHasKeyword on the calling reference with them.
bool Cmd_WornHasKeyword_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* first = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_WornHasKeywordConditionFunction(params, first, NULL, result);
}
}   // namespace ns_Script_WornHasKeywordFunction

// @f4 0x140510260
namespace ns_Script_HasRefTypeFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The HasRefType condition, evaluated into result with the parsed arguments as its parameters.
bool Script_HasRefTypeConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "HasRefType" (reference function), opcode 0x1231; this is the command's execute function, named the
// way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (RefType) and evaluates HasRefType on the calling reference with them.
bool Cmd_HasRefType_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                            TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                            uint32_t& offset)
{
    TESForm* first = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_HasRefTypeConditionFunction(params, first, NULL, result);
}
}   // namespace ns_Script_HasRefTypeFunction

// @f4 0x140510300
namespace ns_Script_LocationHasKeywordFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The LocationHasKeyword condition, evaluated into result with the parsed arguments as its parameters.
bool Script_LocationHasKeywordConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "LocationHasKeyword" (reference function), opcode 0x1232; this is the command's execute function,
// named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Keyword) and evaluates LocationHasKeyword on the calling reference with them.
bool Cmd_LocationHasKeyword_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                    TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                    ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* first = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_LocationHasKeywordConditionFunction(params, first, NULL, result);
}
}   // namespace ns_Script_LocationHasKeywordFunction

// @f4 0x1405103a0
namespace ns_Script_LocationHasRefTypeFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The LocationHasRefType condition, evaluated into result with the parsed arguments as its parameters.
bool Script_LocationHasRefTypeConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "LocationHasRefType" (reference function), opcode 0x1233; this is the command's execute function,
// named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (RefType) and evaluates LocationHasRefType on the calling reference with them.
bool Cmd_LocationHasRefType_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                    TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                    ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* first = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_LocationHasRefTypeConditionFunction(params, first, NULL, result);
}
}   // namespace ns_Script_LocationHasRefTypeFunction

// @f4 0x140510440
namespace ns_Script_IsInSameSpaceFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The IsInSameSpace condition, evaluated into result with the parsed arguments as its parameters.
bool Script_IsInSameSpaceConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsInSameSpace" (help "Returns if two refs are in the space.", reference function), opcode 0x1324;
// this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (TESObjectREFR) and evaluates IsInSameSpace on the calling reference with them.
bool Cmd_IsInSameSpace_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                               TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                               ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESObjectREFR* first = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_IsInSameSpaceConditionFunction(params, first, NULL, result);
}
}   // namespace ns_Script_IsInSameSpaceFunction

// @f4 0x1405104e0
namespace ns_Script_LocationAllowsResetFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_LocationAllowsResetConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_LocationAllowsResetFunction(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_LocationAllowsResetConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_LocationAllowsResetFunction

// @f4 0x140510520
namespace ns_Script_GetInLocationFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class BGSLocation;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetIsEditorLocation condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetInLocationConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetIsEditorLocation" (reference function), opcode 0x1235; this is the command's execute function,
// named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Location) and evaluates GetIsEditorLocation on the calling reference with them.
bool Cmd_GetIsEditorLocation_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                     TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                     ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    BGSLocation* first = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_GetInLocationConditionFunction(params, first, NULL, result);
}
}   // namespace ns_Script_GetInLocationFunction

// @f4 0x1405105c0
namespace ns_Script_GetInCurrentLocationFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class BGSLocation;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetInCurrentLocation condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetInCurrentLocationConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetInCurrentLocation" (reference function), opcode 0x1167; this is the command's execute function,
// named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Location) and evaluates GetInCurrentLocation on the calling reference with them.
bool Cmd_GetInCurrentLocation_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                      TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                      ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    BGSLocation* first = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_GetInCurrentLocationConditionFunction(params, first, NULL, result);
}
}   // namespace ns_Script_GetInCurrentLocationFunction

// @f4 0x140510660
namespace ns_Script_GetInCurrentLocFormListFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetInCurrentLocationFormList condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetInCurrentLocFormListConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetInCurrentLocationFormList" (reference function), opcode 0x11bc; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Form List) and evaluates GetInCurrentLocationFormList on the calling reference with them.
bool Cmd_GetInCurrentLocationFormList_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                              TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                              ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* first = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_GetInCurrentLocFormListConditionFunction(params, first, NULL, result);
}
}   // namespace ns_Script_GetInCurrentLocFormListFunction

// @f4 0x140510700
namespace ns_Script_GetInCurrentLocAliasFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetInCurrentLocationAlias condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetInCurrentLocAliasConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetInCurrentLocationAlias" (reference function), opcode 0x1168; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (QuestAlias) and evaluates GetInCurrentLocationAlias on the calling reference with them.
bool Cmd_GetInCurrentLocationAlias_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                           TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                           ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t first = 0xFFFFFFFF;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_GetInCurrentLocAliasConditionFunction(params, reinterpret_cast<void*>(static_cast<uintptr_t>(first)), NULL, result);
}
}   // namespace ns_Script_GetInCurrentLocAliasFunction

// @f4 0x140510790
namespace ns_Script_GetIsAliasRefFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetIsAliasRef condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetIsAliasRefConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetIsAliasRef" (reference function), opcode 0x1236; this is the command's execute function, named the
// way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (QuestAlias) and evaluates GetIsAliasRef on the calling reference with them.
bool Cmd_GetIsAliasRef_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                               TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                               ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t first = 0xFFFFFFFF;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_GetIsAliasRefConditionFunction(params, reinterpret_cast<void*>(static_cast<uintptr_t>(first)), NULL, result);
}
}   // namespace ns_Script_GetIsAliasRefFunction

// @f4 0x140510820
namespace ns_Script_GetInAliasLocFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetIsEditorLocationAlias condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetInAliasLocConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetIsEditorLocationAlias" (reference function), opcode 0x1237; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (QuestAlias) and evaluates GetIsEditorLocationAlias on the calling reference with them.
bool Cmd_GetIsEditorLocationAlias_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                          TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                          ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t first = 0xFFFFFFFF;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_GetInAliasLocConditionFunction(params, reinterpret_cast<void*>(static_cast<uintptr_t>(first)), NULL, result);
}
}   // namespace ns_Script_GetInAliasLocFunction

// @f4 0x1405108b0
namespace ns_Script_IsInSameLocAsRefFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The HasSameEditorLocationAsRef condition, evaluated into result with the parsed arguments as its parameters.
bool Script_IsInSameLocAsRefConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "HasSameEditorLocationAsRef" (reference function), opcode 0x10b4; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (TESObjectREFR, optional Keyword) and evaluates HasSameEditorLocationAsRef on the calling
// reference with them.
bool Cmd_HasSameEditorLocationAsRef_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                            TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                            ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESObjectREFR* first = NULL;
    TESForm* second = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first, &second)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_IsInSameLocAsRefConditionFunction(params, first, second, result);
}
}   // namespace ns_Script_IsInSameLocAsRefFunction

// @f4 0x140510950
namespace ns_Script_IsInSameLocAsRefAliasFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The HasSameEditorLocationAsRefAlias condition, evaluated into result with the parsed arguments as its parameters.
bool Script_IsInSameLocAsRefAliasConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "HasSameEditorLocationAsRefAlias" (reference function), opcode 0x10b5; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (QuestAlias, optional Keyword) and evaluates HasSameEditorLocationAsRefAlias on the calling
// reference with them.
bool Cmd_HasSameEditorLocationAsRefAlias_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                                 TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                                 ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t first = 0;
    TESForm* second = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first, &second)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_IsInSameLocAsRefAliasConditionFunction(params, reinterpret_cast<void*>(static_cast<uintptr_t>(first)), second, result);
}
}   // namespace ns_Script_IsInSameLocAsRefAliasFunction

// @f4 0x1405109f0
namespace ns_Script_IsInSameCurrLocAsRefFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The IsInSameCurrentLocationAsRef condition, evaluated into result with the parsed arguments as its parameters.
bool Script_IsInSameCurrLocAsRefConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsInSameCurrentLocationAsRef" (reference function), opcode 0x125b; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (TESObjectREFR, optional Keyword) and evaluates IsInSameCurrentLocationAsRef on the calling
// reference with them.
bool Cmd_IsInSameCurrentLocationAsRef_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                              TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                              ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESObjectREFR* first = NULL;
    TESForm* second = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first, &second)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_IsInSameCurrLocAsRefConditionFunction(params, first, second, result);
}
}   // namespace ns_Script_IsInSameCurrLocAsRefFunction

// @f4 0x140510a90
namespace ns_Script_IsInSameCurrLocAsRefAliasFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The IsInSameCurrentLocationAsRefAlias condition, evaluated into result with the parsed arguments as its parameters.
bool Script_IsInSameCurrLocAsRefAliasConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsInSameCurrentLocationAsRefAlias" (reference function), opcode 0x125c; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (QuestAlias, optional Keyword) and evaluates IsInSameCurrentLocationAsRefAlias on the calling
// reference with them.
bool Cmd_IsInSameCurrentLocationAsRefAlias_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t first = 0;
    TESForm* second = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first, &second)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_IsInSameCurrLocAsRefAliasConditionFunction(params, reinterpret_cast<void*>(static_cast<uintptr_t>(first)), second, result);
}
}   // namespace ns_Script_IsInSameCurrLocAsRefAliasFunction

// @f4 0x140510b30
namespace ns_Script_LocAliasIsLocationFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class BGSLocation;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The LocationAliasIsLocation condition, evaluated into result with the parsed arguments as its parameters.
bool Script_LocAliasIsLocationConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "LocationAliasIsLocation", opcode 0x125d; this is the command's execute function, named the way the
// modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (QuestAlias, Location) and evaluates LocationAliasIsLocation on the calling reference with them.
bool Cmd_LocationAliasIsLocation_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                         TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                         ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t first = 0;
    BGSLocation* second = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first, &second)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_LocAliasIsLocationConditionFunction(params, reinterpret_cast<void*>(static_cast<uintptr_t>(first)), second, result);
}
}   // namespace ns_Script_LocAliasIsLocationFunction

// @f4 0x140510bd0
namespace ns_Script_IsLinkedToFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The IsLinkedTo condition, evaluated into result with the parsed arguments as its parameters.
bool Script_IsLinkedToConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsLinkedTo" (reference function), opcode 0x128a; this is the command's execute function, named the
// way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (TESObjectREFR, optional Keyword) and evaluates IsLinkedTo on the calling reference with them.
bool Cmd_IsLinkedTo_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                            TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                            uint32_t& offset)
{
    TESObjectREFR* first = NULL;
    TESForm* second = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first, &second)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_IsLinkedToConditionFunction(params, first, second, result);
}
}   // namespace ns_Script_IsLinkedToFunction

// @f4 0x140510c70
namespace ns_Script_GetKeywordDataForCurrentLocationFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetKeywordDataForCurrentLocation condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetKeywordDataForCurrentLocationConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetKeywordDataForCurrentLocation" (reference function), opcode 0x128b; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Keyword) and evaluates GetKeywordDataForCurrentLocation on the calling reference with them.
bool Cmd_GetKeywordDataForCurrentLocation_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                                  TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                                  ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* first = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_GetKeywordDataForCurrentLocationConditionFunction(params, first, NULL, result);
}
}   // namespace ns_Script_GetKeywordDataForCurrentLocationFunction

// @f4 0x140510d10
namespace ns_Script_GetKeywordDataForLocationFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class BGSLocation;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetKeywordDataForLocation condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetKeywordDataForLocationConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetKeywordDataForLocation", opcode 0x125e; this is the command's execute function, named the way the
// modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Location, Keyword) and evaluates GetKeywordDataForLocation on the calling reference with them.
bool Cmd_GetKeywordDataForLocation_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                           TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                           ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    BGSLocation* first = NULL;
    TESForm* second = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first, &second)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_GetKeywordDataForLocationConditionFunction(params, first, second, result);
}
}   // namespace ns_Script_GetKeywordDataForLocationFunction

// @f4 0x140510db0
namespace ns_Script_SetKeywordDataForLocationFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class BGSKeyword;

class BGSLocation {
public:
    void SetKeywordData(BGSKeyword* keyword, float value);  // sets the location's keyword data
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetKeywordDataForLocation", opcode 0x125f; this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Sets the value stored for the keyword on the location.
bool Cmd_SetKeywordDataForLocation_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                           TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                           ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    BGSLocation* location = NULL;
    BGSKeyword* keyword = NULL;
    float value = 0.0f;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &location, &keyword, &value)) {
        return false;
    }
    if (location && keyword) {
        location->SetKeywordData(keyword, value);
    }
    return true;
}
}   // namespace ns_Script_SetKeywordDataForLocationFunction

// @f4 0x140510e50
namespace ns_Script_GetKeywordDataForLocAliasFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetKeywordDataForAlias condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetKeywordDataForLocAliasConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetKeywordDataForAlias", opcode 0x1260; this is the command's execute function, named the way the
// modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (QuestAlias, Keyword) and evaluates GetKeywordDataForAlias on the calling reference with them.
bool Cmd_GetKeywordDataForAlias_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                        TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                        ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t first = 0;
    TESForm* second = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first, &second)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_GetKeywordDataForLocAliasConditionFunction(params, reinterpret_cast<void*>(static_cast<uintptr_t>(first)), second, result);
}
}   // namespace ns_Script_GetKeywordDataForLocAliasFunction

// @f4 0x140510ef0
namespace ns_Script_SetKeywordDataForLocAliasFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class BGSKeyword;

class BGSLocation {
public:
    void SetKeywordData(BGSKeyword* keyword, float value);  // sets the location's keyword data
};

class TESQuest {
public:
    BGSLocation* GetAliasedLoc(uint32_t aliasID);  // the location an alias of the quest holds
};

extern __declspec(thread) TESQuest* Script_pScopeQuest;  // the quest whose script is running on this thread

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetKeywordDataForAlias", opcode 0x1261; this is the command's execute function, named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Sets keyword data on the location held by an alias of the running quest.
bool Cmd_SetKeywordDataForAlias_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                        TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                        ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t aliasID = 0;
    float value = 0.0f;
    BGSKeyword* keyword = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &aliasID, &keyword, &value)) {
        return false;
    }
    TESQuest* quest = Script_pScopeQuest;
    if (quest) {
        BGSLocation* location = quest->GetAliasedLoc(aliasID);
        if (location && keyword) {
            location->SetKeywordData(keyword, value);
        }
    }
    return true;
}
}   // namespace ns_Script_SetKeywordDataForLocAliasFunction

// @f4 0x140510fb0
namespace ns_Script_LocAliasHasKeywordFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The LocationAliasHasKeyword condition, evaluated into result with the parsed arguments as its parameters.
bool Script_LocAliasHasKeywordConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "LocationAliasHasKeyword", opcode 0x1262; this is the command's execute function, named the way the
// modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (QuestAlias, Keyword) and evaluates LocationAliasHasKeyword on the calling reference with them.
bool Cmd_LocationAliasHasKeyword_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                         TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                         ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t first = 0;
    TESForm* second = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first, &second)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_LocAliasHasKeywordConditionFunction(params, reinterpret_cast<void*>(static_cast<uintptr_t>(first)), second, result);
}
}   // namespace ns_Script_LocAliasHasKeywordFunction

// @f4 0x140511050
namespace ns_Script_IsFurnitureEntryTypeFunction {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class Script;
class ScriptLocals;

// stand-in: what a condition function is evaluated on
struct ConditionCheckParams {
    void ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subject);     // the constructor: subject reference, no target
    void ConditionCheckParams_ctor_TESCondition();                           // the constructor: no subject or target

    uint8_t data[0x70];
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
bool Script_IsFurnitureEntryTypeConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);   // the condition (IsFurnitureEntryType)

// src: string in the executable (console command table: IsFurnitureEntryType)
bool Cmd_IsFurnitureEntryType_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    uint32_t type = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &type))
        return false;
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(thisObj);
    return Script_IsFurnitureEntryTypeConditionFunction(params, (void*)(uintptr_t)type, 0, result);
}
}   // namespace ns_Script_IsFurnitureEntryTypeFunction

// @f4 0x1405110e0
namespace ns_Script_IsFurnitureExitTypeFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The IsFurnitureExitType condition, evaluated into result with the parsed arguments as its parameters.
bool Script_IsFurnitureExitTypeConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsFurnitureExitType" (reference function), opcode 0x127d; this is the command's execute function,
// named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Furniture Entry Type) and evaluates IsFurnitureExitType on the calling reference with them.
bool Cmd_IsFurnitureExitType_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                     TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                     ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t first = 0;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_IsFurnitureExitTypeConditionFunction(params, reinterpret_cast<void*>(static_cast<uintptr_t>(first)), NULL, result);
}
}   // namespace ns_Script_IsFurnitureExitTypeFunction

// @f4 0x140511170
namespace ns_Script_GetHighestRelationshipRankFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_GetHighestRelationshipRankConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_GetHighestRelationshipRankFunction(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_GetHighestRelationshipRankConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_GetHighestRelationshipRankFunction

// @f4 0x1405111b0
namespace ns_Script_GetLowestRelationshipRankFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_GetLowestRelationshipRankConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_GetLowestRelationshipRankFunction(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_GetLowestRelationshipRankConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_GetLowestRelationshipRankFunction

// @f4 0x1405111f0
namespace ns_Script_HasFamilyRelationshipAnyFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_HasFamilyRelationshipAnyConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_HasFamilyRelationshipAnyFunction(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_HasFamilyRelationshipAnyConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_HasFamilyRelationshipAnyFunction

// @f4 0x140511230
namespace ns_Script_HasAssociationTypeAnyFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The HasAssociationTypeAny condition, evaluated into result with the parsed arguments as its parameters.
bool Script_HasAssociationTypeAnyConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "HasAssociationTypeAny" (reference function), opcode 0x1269; this is the command's execute function,
// named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (AssociationType) and evaluates HasAssociationTypeAny on the calling reference with them.
bool Cmd_HasAssociationTypeAny_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                       TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                       ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* first = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_HasAssociationTypeAnyConditionFunction(params, first, NULL, result);
}
}   // namespace ns_Script_HasAssociationTypeAnyFunction

// @f4 0x140511420
namespace ns_Script_GetEventDataFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_GetEventDataConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_GetEventDataFunction(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_GetEventDataConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_GetEventDataFunction

// @f4 0x140511460
namespace ns_Script_GetMovementDirectionFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_GetMovementDirectionConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_GetMovementDirectionFunction(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_GetMovementDirectionConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_GetMovementDirectionFunction

// @f4 0x1405114a0
namespace ns_Script_GetIsNullPackageDataFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The IsNullPackageData condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetIsNullPackageDataConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsNullPackageData" (reference function), opcode 0x1263; this is the command's execute function, named
// the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (PackageData (Possibly Null)) and evaluates IsNullPackageData on the calling reference with them.
bool Cmd_IsNullPackageData_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint8_t first = 0xFF;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_GetIsNullPackageDataConditionFunction(params, reinterpret_cast<void*>(static_cast<uintptr_t>(first)), NULL, result);
}
}   // namespace ns_Script_GetIsNullPackageDataFunction

// @f4 0x140511530
namespace ns_Script_GetNumericPackageDataFunction {
struct QueryContext;
struct QuerySource;
struct QuerySubject;
struct QueryArgA;
struct QueryArgB;
struct QueryArgC;
struct QueryTarget;
struct QueryFilter;

// Description built from the subject and passed on with the query's level.
struct SubjectDescription
{
    uint64_t fields[0xe];
};

bool Script_ParseParameters(QueryContext* context, QuerySource* source, QueryFilter* filter, QuerySubject* subject,
                   QueryArgA* argA, QueryArgB* argB, QueryArgC* argC, uint8_t* level);
void ConditionCheckParams_ctor_TESObjectREFR(SubjectDescription* description, QuerySubject* subject);
bool Script_GetNumericPackageDataConditionFunction(SubjectDescription* description, uint32_t level, int flags, QueryTarget* target);

// Runs the query and, when it succeeds, reports the subject with the level it found.
bool Script_GetNumericPackageDataFunction(QueryContext* context, QuerySource* source, QuerySubject* subject, QueryArgA* argA,
                   QueryArgB* argB, QueryArgC* argC, QueryTarget* target, QueryFilter* filter)
{
    uint8_t level = 0xff;
    if (!Script_ParseParameters(context, source, filter, subject, argA, argB, argC, &level))
        return false;
    SubjectDescription description;
    ConditionCheckParams_ctor_TESObjectREFR(&description, subject);
    return Script_GetNumericPackageDataConditionFunction(&description, level, 0, target);
}
}   // namespace ns_Script_GetNumericPackageDataFunction

// @f4 0x1405115c0
namespace ns_Script_GetWithinPackageLocationFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetWithinPackageLocation condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetWithinPackageLocationConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetWithinPackageLocation" (reference function), opcode 0x1145; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (PackageData (Location)) and evaluates GetWithinPackageLocation on the calling reference with
// them.
bool Cmd_GetWithinPackageLocation_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                          TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                          ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint8_t first = 0xFF;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_GetWithinPackageLocationConditionFunction(params, reinterpret_cast<void*>(static_cast<uintptr_t>(first)), NULL, result);
}
}   // namespace ns_Script_GetWithinPackageLocationFunction

// @f4 0x140511650
namespace ns_Script_AddFormToFormListFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
class TESForm;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

void BGSListForm_AddScriptAddedForm(TESForm* formList, TESForm* form);  // adds a form to a form list (as a script addition)

// The base form class's virtual functions up to GetFormEditorID (slot 58, vtable offset 0x1D0); the earlier slots are
// not used here.
class TESFormVirtuals58 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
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
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual const char* GetFormEditorID();  // 58
};

// src: STRING "AddFormToFormList" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Adds a form to a form list (form type 0x5E); any other list form is reported on the console by editor ID.
bool Cmd_AddFormToFormList_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* formList = NULL;
    TESForm* form = NULL;
    result = 0.0f;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &formList,
                       &form)) {
        return false;
    }
    if (form && formList) {
        if (reinterpret_cast<const uint8_t*>(formList)[0x1A] == 0x5E) {
            BGSListForm_AddScriptAddedForm(formList, form);
            if (Script_m_bSystemOutput) {
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Form added.");
                return true;
            }
        } else if (Script_m_bSystemOutput) {
            ConsoleLog* console = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            console->PrintLine("Form %s is not a form list.", reinterpret_cast<TESFormVirtuals58*>(formList)->GetFormEditorID());
        }
    }
    return true;
}
}   // namespace ns_Script_AddFormToFormListFunction

// @f4 0x140511770
namespace ns_Script_RevertFormListFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
class TESForm;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

void BGSListForm_RemoveAllScriptAddedForms(TESForm* formList);  // drops the script-added entries of a form list

// The base form class's virtual functions up to GetFormEditorID (slot 58, vtable offset 0x1D0); the earlier slots are
// not used here.
class TESFormVirtuals58 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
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
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual const char* GetFormEditorID();  // 58
};

// src: STRING "RevertFormList" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Removes the entries that scripts added to the given form list. Form type 0x5E is the form list type; any other form
// is reported on the console by editor ID.
bool Cmd_RevertFormList_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* form = NULL;
    result = 0.0f;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &form)) {
        return false;
    }
    if (form) {
        const uint8_t formType = reinterpret_cast<const uint8_t*>(form)[0x1A];
        if (formType == 0x5E) {
            BGSListForm_RemoveAllScriptAddedForms(form);
            if (Script_m_bSystemOutput) {
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Formlist script changes removed.");
                return true;
            }
        } else if (Script_m_bSystemOutput) {
            ConsoleLog* console = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            console->PrintLine("Form %s is not a form list.", reinterpret_cast<TESFormVirtuals58*>(form)->GetFormEditorID());
        }
    }
    return true;
}
}   // namespace ns_Script_RevertFormListFunction

// @f4 0x140511880
namespace ns_Script_AddFormToLeveledListFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
class TESForm;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

class TESLeveledList;

TESLeveledList* TESLeveledList_GetFormAsLeveledList(TESForm* form);  // the form's leveled list part, or NULL when it has none
void TESLeveledList_RemoveAllScriptAddedLeveledObjects(TESLeveledList* list);      // drops the script-added entries of a leveled list
// Adds a form to a leveled list at a level with a count.
void TESLeveledList_AddScriptAddedLeveledObject(TESLeveledList* list, TESForm* listForm, uint16_t level, uint16_t count, TESForm* form);

// The leveled list part's virtual functions up to slot 11 (vtable offset 0x58); the earlier slots are not used here.
class TESLeveledListVirtuals11 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual bool CanHoldFormType(uint8_t formType);  // 11
};

// One entry of the form type table: the type's name first.
struct FormTypeInfo {
    const char* name;  // 00
    void* unk08;       // 08
    void* unk10;       // 10
};

extern FormTypeInfo formEnumString_0_pFormString[];  // the form types, indexed by type

// The base form class's virtual functions up to GetFormEditorID (slot 58, vtable offset 0x1D0); the earlier slots are
// not used here.
class TESFormVirtuals58 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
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
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual const char* GetFormEditorID();  // 58
};

// src: STRING "AddFormToLeveledList" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Adds a form to a leveled list at the given level with the given count (nonzero), when the list can hold forms of
// that type; problems are reported on the console.
bool Cmd_AddFormToLeveledList_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                      TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                      ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* listForm = NULL;
    TESForm* form = NULL;
    uint32_t level = 0;
    uint32_t count = 0;
    result = 0.0f;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &listForm,
                       &form, &level, &count)) {
        return false;
    }
    if (listForm && form && count) {
        TESLeveledList* list = TESLeveledList_GetFormAsLeveledList(listForm);
        if (list) {
            if (reinterpret_cast<TESLeveledListVirtuals11*>(list)->CanHoldFormType(reinterpret_cast<const uint8_t*>(form)[0x1A])) {
                TESLeveledList_AddScriptAddedLeveledObject(list, listForm, static_cast<uint16_t>(level), static_cast<uint16_t>(count), form);
                if (Script_m_bSystemOutput) {
                    BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Form added.");
                    return true;
                }
            } else if (Script_m_bSystemOutput) {
                const char* typeName = formEnumString_0_pFormString[reinterpret_cast<const uint8_t*>(form)[0x1A]].name;
                ConsoleLog* console = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
                console->PrintLine("Leveled list %s cannot hold forms of type %s.",
                                       reinterpret_cast<TESFormVirtuals58*>(listForm)->GetFormEditorID(), typeName);
            }
        } else if (Script_m_bSystemOutput) {
            ConsoleLog* console = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            console->PrintLine("Form %s is not a leveled list.", reinterpret_cast<TESFormVirtuals58*>(listForm)->GetFormEditorID());
        }
        return true;
    }
    return true;
}
}   // namespace ns_Script_AddFormToLeveledListFunction

// @f4 0x140511ab0
namespace ns_Script_RevertLeveledListFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
class TESForm;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

class TESLeveledList;

TESLeveledList* TESLeveledList_GetFormAsLeveledList(TESForm* form);  // the form's leveled list part, or NULL when it has none
void TESLeveledList_RemoveAllScriptAddedLeveledObjects(TESLeveledList* list);      // drops the script-added entries of a leveled list

// The base form class's virtual functions up to GetFormEditorID (slot 58, vtable offset 0x1D0); the earlier slots are
// not used here.
class TESFormVirtuals58 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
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
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual const char* GetFormEditorID();  // 58
};

// src: STRING "RevertLeveledList" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Removes the entries that scripts added to the given leveled list; any other form is reported on the console by
// editor ID.
bool Cmd_RevertLeveledList_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* form = NULL;
    result = 0.0f;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &form)) {
        return false;
    }
    if (form) {
        TESLeveledList* list = TESLeveledList_GetFormAsLeveledList(form);
        if (list) {
            TESLeveledList_RemoveAllScriptAddedLeveledObjects(list);
            if (Script_m_bSystemOutput) {
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Leveld list script changes removed.");
                return true;
            }
        } else if (Script_m_bSystemOutput) {
            ConsoleLog* console = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            console->PrintLine("Form %s is not a leveled list.", reinterpret_cast<TESFormVirtuals58*>(form)->GetFormEditorID());
        }
    }
    return true;
}
}   // namespace ns_Script_RevertLeveledListFunction

// @f4 0x140511bc0
namespace ns_Script_GetIsWarningAboutFunction {
struct Localm88;

struct Member10_Localm88
{
	char data[0x8];
};

struct Localm88
{
	unsigned __int64 u0;
	char pad08[0x8];
	Member10_Localm88 k10;
	char pad18[0x68];
};

unsigned char Script_ParseParameters(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, void*);
void ConditionCheckParams_ctor_TESObjectREFR(void*, unsigned __int64);
unsigned char Script_GetIsWarningAboutConditionFunction(void*, unsigned int, unsigned int, unsigned __int64);

unsigned char Script_GetIsWarningAboutFunction(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, unsigned __int64 auiArg6, unsigned __int64 auiArg7)
{
	Localm88 kLocalm88;
	kLocalm88.u0 = 0;
	unsigned char r0 = Script_ParseParameters(auiArg0, auiArg1, auiArg7, auiArg2, auiArg3, auiArg4, auiArg5, &kLocalm88);
	if ((unsigned char)r0)
	{
	ConditionCheckParams_ctor_TESObjectREFR(&kLocalm88.k10, auiArg2);
	unsigned char r2 = Script_GetIsWarningAboutConditionFunction(&kLocalm88.k10, 0, 0, auiArg6);
	return (unsigned char)r2;
	}
	return 0;
}
}   // namespace ns_Script_GetIsWarningAboutFunction

// @f4 0x140511c50
namespace ns_Script_GetIsWeaponOutFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_GetIsWeaponOutConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_GetIsWeaponOutFunction(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_GetIsWeaponOutConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_GetIsWeaponOutFunction

// @f4 0x140511c90
namespace ns_Script_HasSpellFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The HasSpell condition, evaluated into result with the parsed arguments as its parameters.
bool Script_HasSpellConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "HasSpell" (reference function), opcode 0x1108; this is the command's execute function, named the way
// the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Spell Item) and evaluates HasSpell on the calling reference with them.
bool Cmd_HasSpell_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                          TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                          uint32_t& offset)
{
    TESForm* first = NULL;
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        ConditionCheckParams params;
        params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
        return Script_HasSpellConditionFunction(params, first, NULL, result);
    }
    return false;
}
}   // namespace ns_Script_HasSpellFunction

// @f4 0x140511d30
namespace ns_Script_IsStaggeredFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_IsStaggeredConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_IsStaggeredFunction(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_IsStaggeredConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_IsStaggeredFunction

// @f4 0x140511d70
namespace ns_Script_IsRecoilingFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_IsRecoilingConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_IsRecoilingFunction(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_IsRecoilingConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_IsRecoilingFunction

// @f4 0x140511db0
namespace ns_Script_IsPathingFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_IsPathingConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_IsPathingFunction(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_IsPathingConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_IsPathingFunction

// @f4 0x140511df0
namespace ns_Script_HasBoundWeaponEquippedFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The HasBoundWeaponEquipped condition, evaluated into result with the parsed arguments as its parameters.
bool Script_HasBoundWeaponEquippedConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "HasBoundWeaponEquipped" (reference function), opcode 0x12c2; this is the command's execute function,
// named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Casting Source) and evaluates HasBoundWeaponEquipped on the calling reference with them.
bool Cmd_HasBoundWeaponEquipped_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                        TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                        ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t first = 0xFFFFFFFF;
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        ConditionCheckParams params;
        params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
        return Script_HasBoundWeaponEquippedConditionFunction(params, reinterpret_cast<void*>(static_cast<uintptr_t>(first)), NULL, result);
    }
    return false;
}
}   // namespace ns_Script_HasBoundWeaponEquippedFunction

// @f4 0x140511e90
namespace ns_Script_HasScopeWeaponEquippedFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_HasScopeWeaponEquippedConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_HasScopeWeaponEquippedFunction(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_HasScopeWeaponEquippedConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_HasScopeWeaponEquippedFunction

// @f4 0x140511ed0
namespace ns_Script_GetAllowWorldInteractions {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_GetAllowWorldInteractionsConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_GetAllowWorldInteractions(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_GetAllowWorldInteractionsConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_GetAllowWorldInteractions

// @f4 0x140511f10
namespace ns_Script_GetCombatTargetHasKeywordFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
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
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetCombatTargetHasKeyword condition, evaluated into result with the parsed arguments as its parameters.
bool Script_GetCombatTargetHasKeywordConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetCombatTargetHasKeyword" (short name "gcthk", reference function), opcode 0x12c3; this is the
// command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Keyword) and evaluates GetCombatTargetHasKeyword on the calling reference with them.
bool Cmd_GetCombatTargetHasKeyword_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                           TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                           ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* first = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.ConditionCheckParams_ctor_TESObjectREFR(refObject);
    return Script_GetCombatTargetHasKeywordConditionFunction(params, first, NULL, result);
}
}   // namespace ns_Script_GetCombatTargetHasKeywordFunction

// @f4 0x140511fb0
namespace ns_Script_GetCombatGroupMemberCountFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_GetCombatGroupMemberCountConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_GetCombatGroupMemberCountFunction(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_GetCombatGroupMemberCountConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_GetCombatGroupMemberCountFunction

// @f4 0x140511ff0
namespace ns_Script_IsIgnoringCombatFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_IsIgnoringCombatConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_IsIgnoringCombatFunction(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_IsIgnoringCombatConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_IsIgnoringCombatFunction

// @f4 0x140512030
namespace ns_Script_GetLightLevelFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_GetLightLevelConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_GetLightLevelFunction(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_GetLightLevelConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_GetLightLevelFunction

// @f4 0x140512070
namespace ns_Script_SavePCFaceFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SavePCFace" (short name "spf"), opcode 0x12c8; this is the command's execute function.
// Reads its file name argument; this build does nothing further with it.
bool Script_SavePCFaceFunction(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    char fileName[512];
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, fileName)) {
        return false;
    }
    return true;
}
}   // namespace ns_Script_SavePCFaceFunction

// @f4 0x1405120d0
namespace ns_Script_GetReanimatingFunction {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_GetReanimatingConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_GetReanimatingFunction(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    ConditionCheckParams_ctor_TESObjectREFR(&state, source);
    Script_GetReanimatingConditionFunction(&state, 0, 0, value);
}
}   // namespace ns_Script_GetReanimatingFunction

// @f4 0x140512150
namespace ns_TESScriptFunctions_lambda_6dff213f_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TESScriptFunctions_lambda_6dff213f_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_TESScriptFunctions_lambda_6dff213f_operator_call

// @f4 0x140512180
namespace ns_TESScriptFunctions_lambda_3dd84184_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TESScriptFunctions_lambda_3dd84184_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_TESScriptFunctions_lambda_3dd84184_operator_call

// @f4 0x140512f10
namespace ns_TESScriptFunctions_lambda_0d7cd8ed_operator_call {
bool ActorUtils_ShouldRedressForObject(void*, void*);

int TESScriptFunctions_lambda_0d7cd8ed_operator_call(void** apArg1, void** apArg2)
{
    bool equal = ActorUtils_ShouldRedressForObject(*(void**)*apArg1, *apArg2);
    return !equal;
}
}   // namespace ns_TESScriptFunctions_lambda_0d7cd8ed_operator_call

// @f4 0x140512fc0
namespace ns_SetRBMass {
extern "C" void* bhkNPCollisionObject_GetBodyId(void* self, void* out);
extern "C" bool bhkNPCollisionObject_IsTrigger(void* self);
extern "C" void bhkNPCollisionObject_SetMass(void* self, float value);

extern "C" void SetRBMass(void* self, void* arg)
{
    if (self == nullptr) {
        return;
    }
    void* out;
    void* result = bhkNPCollisionObject_GetBodyId(self, &out);
    if (*static_cast<int*>(result) != 0x7fffffff) {
        if (!bhkNPCollisionObject_IsTrigger(self)) {
            float value = *reinterpret_cast<float*>(static_cast<uint8_t*>(arg) + 0x10);
            bhkNPCollisionObject_SetMass(self, value);
        }
    }
}
}   // namespace ns_SetRBMass

// @f4 0x140513040
namespace ns_TESScriptFunctions_lambda_1262c53e_operator_call {
extern "C" void BGSInventoryEquipSlots_ForEachEquipSlotIndex_lambda_37e87303(void* a, void* b);

struct Arg {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint8_t unk12[0x12];
    uint16_t unk24;
};

extern "C" int TESScriptFunctions_lambda_1262c53e_operator_call(void* self, Arg* arg)
{
    struct {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
    } local;
    uint32_t flags;
    uint64_t a = *reinterpret_cast<uint64_t*>(self);
    uint64_t b = *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 8);
    local.unk08 = reinterpret_cast<uint64_t>(arg);
    local.unk00 = a;
    local.unk10 = b;
    flags = arg->unk24 & 7;
    BGSInventoryEquipSlots_ForEachEquipSlotIndex_lambda_37e87303(&flags, &local);
    return 1;
}
}   // namespace ns_TESScriptFunctions_lambda_1262c53e_operator_call

// @f4 0x1405130b0
namespace ns_TESScriptFunctions_lambda_37e87303_operator_call {
struct RefObj {
    virtual void Release(uint32_t flag);
    uint32_t refCount;
};

struct Param {
    uint32_t value;
};

struct Form;
struct Handle;
Form* BGSEquipType_GetEquipSlot_uint(const Handle* h, uint32_t idx) throw();

struct Handle {
    void* data;
    RefObj* ref;
    ~Handle() throw() {
        RefObj* p = ref;
        if (p) {
            if (_InterlockedDecrement((long*)&p->refCount) == 0) {
                p->Release(1);
            }
        }
    }
};

struct SubB {
    void* pad0;
    void* pad8;
    void* pad10;
    void* item;
};

struct SubA {
    void* ptr;
};

struct Context {
    SubA* a;
    SubB* b;
    char* buf;
};

struct Form {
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
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual const char* GetName();
};

void* ExtraDataList_GetInstanceData(void*) throw();
Handle BGSObjectInstance_ctor_TESForm(void* a, void* b) throw();

int TESScriptFunctions_lambda_37e87303_operator_call(Context* ctx, Param idx)
{
    void* item = ctx->b->item;
    void* ptr = ctx->a->ptr;
    Form* form = BGSEquipType_GetEquipSlot_uint(&BGSObjectInstance_ctor_TESForm(ptr, ExtraDataList_GetInstanceData(item)), idx.value);
    if (form) {
        strcat_s(ctx->buf, 0x104, " - Worn: ");
        strcat_s(ctx->buf, 0x104, form->GetName());
    } else {
        strcat_s(ctx->buf, 0x104, " - Worn");
    }
    return 1;
}
}   // namespace ns_TESScriptFunctions_lambda_37e87303_operator_call

// @f4 0x140513190
namespace ns_TESScriptFunctions_lambda_be15c2ae_operator_call {
struct TESQuest;

// src: PDB 1.10.155
struct QUEST_STAGE_DATA
{
    uint16_t usIndex;
    uint8_t ucFlags;
};

// src: PDB 1.10.155
struct TESQuestStage
{
    char pad00[0x18];
    QUEST_STAGE_DATA m_Data;
};

// src: PDB 1.10.155
struct BSStringT
{
    char* m_data;
    uint16_t m_dataLen;
    uint16_t m_bufLen;

    const char* Get() const
    {
        return m_data ? m_data : "";
    }
};

extern "C" {
    extern const char str_u[];  // "%u"
    extern const char str_done[];  // "(done)\t"
    extern const char str_current[];  // "(current)\t"
    extern const char str_not_set[];  // "(not set)\t"
    extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;         // ConsoleLog*

    void* TESQuestStage_GetStageItemAt(TESQuestStage* stage, uint32_t index);
    bool BSStringT_char_1_DynamicMemoryManagementPol_Set(BSStringT* str, const char* src, uint32_t maxLen);
    uint32_t TESQuest_GetCurrentStage(TESQuest* quest);
    int BSsprintf_char_uint64(char* buffer, size_t maxLen, const char* format, ...);
    BSStringT* BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(BSStringT* str, const char* append);
    void ConsoleLog_PrintLine(void* consoleLog, const char* text);
}

// src: PC_PDB_2019 0x140513190
struct Lambda
{
    BSStringT* line;
    char (*buf)[260];
    TESQuest* pquest;

    int TESScriptFunctions_lambda_be15c2ae_operator_call(TESQuestStage* apStage);
};

// src: PC_PDB_2019 0x140513190
int Lambda::TESScriptFunctions_lambda_be15c2ae_operator_call(TESQuestStage* apStage)
{
    TESQuestStage_GetStageItemAt(apStage, 0);
    uint32_t index = 0;
    do
    {
        BSStringT_char_1_DynamicMemoryManagementPol_Set(line, "", 0);

        if ((apStage->m_Data.ucFlags & 1) != 0)
        {
            BSStringT_char_1_DynamicMemoryManagementPol_Set(line, str_done, 0);
        }
        else
        {
            uint32_t stage = apStage->m_Data.usIndex;
            if (TESQuest_GetCurrentStage(pquest) == stage)
            {
                BSStringT_char_1_DynamicMemoryManagementPol_Set(line, str_current, 0);
            }
            else
            {
                BSStringT_char_1_DynamicMemoryManagementPol_Set(line, str_not_set, 0);
            }
        }

        BSsprintf_char_uint64(*buf, sizeof(*buf), str_u, apStage->m_Data.usIndex);
        BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(line, *buf);

        const char* text = line->Get();
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, text);

        ++index;
    } while (TESQuestStage_GetStageItemAt(apStage, index) != nullptr);

    return 1;
}
}   // namespace ns_TESScriptFunctions_lambda_be15c2ae_operator_call

// @f4 0x1405132c0
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_TESScriptFunctions_lambda_059e7a10_operator_call {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

namespace BSContainer
{
    enum ForEachResult
    {
        FOR_EACH_CONTINUE = 0,
    };
}

// Collision filter info of a body (4 bytes).
class CFilter
{
public:
    unsigned int uiFilter;
};

// Havok hknpBodyId.
struct hknpBodyId
{
    int m_serialAndIndex;
};

// Havok hknpMotionId.
struct hknpMotionId
{
    int m_value;
};

// Havok hknpThreadSafetyCheck.
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

// Holds a read check of the world for its scope.
class hknpReadLock
{
public:
    explicit hknpReadLock(hknpThreadSafetyCheck& arCheck) : rCheck(arCheck) { rCheck.acquireReadAccess(); }
    ~hknpReadLock() { rCheck.releaseReadAccess(); }

    hknpThreadSafetyCheck& rCheck;
};

// Havok hknpBody (0x90 bytes).
class hknpBody
{
public:
    char cData00[0x44];
    CFilter m_collisionFilterInfo;   // 0x44
    char cData48[0x60 - 0x48];
    hknpBodyId m_id;                 // 0x60
    int m_padding64;                 // 0x64
    hknpMotionId m_motionId;         // 0x68
    char cData6C[0x90 - 0x6c];
};

// Havok hknpMotion (0x80 bytes).
class hknpMotion
{
public:
    char cData00[0x20];
    hkHalf m_inverseInertia[4];      // 0x20 (the fourth is the inverse mass)
    char cData28[0x80 - 0x28];
};

// Havok hknpWorld.
class hknpWorld
{
public:
    char cData00[0x20];
    hknpBody* m_bodies;                          // 0x20
    char cData28[0xe0 - 0x28];
    hknpMotion* m_motions;                       // 0xe0
    char cDataE8[0x690 - 0xe8];
    hknpThreadSafetyCheck m_threadSafetyCheck;   // 0x690
};

// The game collision object of a body.
class bhkNPCollisionObject
{
public:
    hknpBodyId GetBodyId() const;
};

namespace TESHavokUtilities
{
    float ScaleGameplayImpulseForce(float afForce, CFilter aFilter, float afMass, bool abFlag);
}

extern float fBS2HkScaleSC_TESScriptFunctions;   // fBS2HkScaleSC: game units to Havok units

// hknpBSWorld::applyBodyAngularImpulse
void hknpBSWorld_applyBodyLinearImpulse(hknpWorld* apWorld, hknpBodyId aBodyId, const NiPoint4& arImpulse);

// The body of an id, read under the world's read check.
inline const hknpBody& GetBody(hknpWorld* apWorld, hknpBodyId aBodyId)
{
    const hknpBody* pBody;
    {
        hknpReadLock kLock(apWorld->m_threadSafetyCheck);
        pBody = &apWorld->m_bodies[aBodyId.m_serialAndIndex];
    }
    return *pBody;
}

// The motion of a body, read under the world's read check.
inline const hknpMotion& GetMotion(hknpWorld* apWorld, hknpMotionId aMotionId)
{
    const hknpMotion* pMotion;
    {
        hknpReadLock kLock(apWorld->m_threadSafetyCheck);
        pMotion = &apWorld->m_motions[aMotionId.m_value];
    }
    return *pMotion;
}

// Converts a game-space vector to a Havok-space one (scaled, w = 0).
inline void ToHavokVector(const NiPoint3& arPoint, NiPoint4& arOut)
{
    arOut.v.x = arPoint.x * fBS2HkScaleSC_TESScriptFunctions;
    arOut.v.y = arPoint.y * fBS2HkScaleSC_TESScriptFunctions;
    arOut.v.z = arPoint.z * fBS2HkScaleSC_TESScriptFunctions;
    arOut.v.w = 0.0f;
}

// The closure of an impulse applied to each collision object: direction, force and world.
struct ApplyImpulseClosure
{
    NiPoint3 kDirection;   // 0x00
    float fForce;          // 0x0c
    hknpWorld* pWorld;     // 0x10
};

// A lambda in TESScriptFunctions.cpp, applied to each collision object of a reference: pushes the body with a
// turning impulse along the captured direction, scaled by the body's mass and the captured force.
// src: PC_PDB_2019 0x1405132c0
BSContainer::ForEachResult TESScriptFunctions_lambda_059e7a10_operator_call(ApplyImpulseClosure* apThis, bhkNPCollisionObject* apColObj)
{
    const hknpBody& rBody = GetBody(apThis->pWorld, apColObj->GetBodyId());
    const hknpMotion& rMotion = GetMotion(apThis->pWorld, rBody.m_motionId);
    hkVector4f kInverseInertia;
    kInverseInertia.load<4>(rMotion.m_inverseInertia);
    hkSimdFloat32 kMass;
    kMass.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(kInverseInertia.getComponent<3>());
    float fImpulse = TESHavokUtilities::ScaleGameplayImpulseForce(apThis->fForce, rBody.m_collisionFilterInfo, kMass.m_real.m128_f32[0], false);
    NiPoint4 hkimpulse;
    ToHavokVector(fImpulse * apThis->kDirection, hkimpulse);
    hknpBSWorld_applyBodyLinearImpulse(apThis->pWorld, rBody.m_id, hkimpulse);
    return BSContainer::FOR_EACH_CONTINUE;
}
}   // namespace ns_TESScriptFunctions_lambda_059e7a10_operator_call
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140513400
namespace ns_TESScriptFunctions_lambda_93f22c74_operator_call {
// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton

// src: modding community (BGSQuestObjective: index at +0x1c, state at +0x1f)
class BGSQuestObjective {
public:
    const char* BGSLocalizedString_QString() const;  // the display text, without a leading "<ID=...>" tag

    bool IsCompleted() const { return state == 2 || state == 3; }
    bool IsDisplayed() const { return state == 1 || state == 5; }

    char unk00[0x1c];
    uint16_t index;  // 1c
    uint8_t unk1e;   // 1e
    uint8_t state;   // 1f  1 displayed, 2/3 completed, 5 displayed after failing
};

// src: reasoned name. A visitor that lists a quest's objectives on the console.
class PrintObjectiveVisitor {
public:
    uint32_t TESScriptFunctions_lambda_93f22c74_operator_call(BGSQuestObjective* objective);
};

// Prints "<index> <text> <state>" for the objective and asks for the next one.
uint32_t PrintObjectiveVisitor::TESScriptFunctions_lambda_93f22c74_operator_call(BGSQuestObjective* objective)
{
    const char* stateName;
    if (objective->IsCompleted()) {
        stateName = "COMPLETED";
    } else {
        stateName = objective->IsDisplayed() ? "DISPLAYED" : "DORMANT";
    }
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("%u %s %s", objective->index, objective->BGSLocalizedString_QString(), stateName);
    return 1;
}
}   // namespace ns_TESScriptFunctions_lambda_93f22c74_operator_call

// @f4 0x140513480
namespace ns_TESScriptFunctions_lambda_93f22c74_helper_func_cdecl {
// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton

// src: modding community (BGSQuestObjective: index at +0x1c, state at +0x1f)
class BGSQuestObjective {
public:
    const char* BGSLocalizedString_QString() const;  // the display text, without a leading "<ID=...>" tag

    bool IsCompleted() const { return state == 2 || state == 3; }
    bool IsDisplayed() const { return state == 1 || state == 5; }

    char unk00[0x1c];
    uint16_t index;  // 1c
    uint8_t unk1e;   // 1e
    uint8_t state;   // 1f  1 displayed, 2/3 completed, 5 displayed after failing
};

// src: reasoned name. Lists one quest objective on the console, as the visitor at 0x140513400 does.
uint32_t TESScriptFunctions_lambda_93f22c74_helper_func_cdecl(BGSQuestObjective* objective)
{
    const char* stateName;
    if (objective->IsCompleted()) {
        stateName = "COMPLETED";
    } else {
        stateName = objective->IsDisplayed() ? "DISPLAYED" : "DORMANT";
    }
    const char* text = objective->BGSLocalizedString_QString();
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("%u %s %s", objective->index, text, stateName);
    return 1;
}
}   // namespace ns_TESScriptFunctions_lambda_93f22c74_helper_func_cdecl

// @f4 0x140513520
namespace ns_TESScriptFunctions_lambda_1293eaea_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESScriptFunctions_lambda_1293eaea_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_TESScriptFunctions_lambda_1293eaea_operator_call

// @f4 0x1405135a0
namespace ns_TESScriptFunctions_lambda_091a4ce6_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESScriptFunctions_lambda_091a4ce6_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESScriptFunctions_lambda_091a4ce6_operator_call

// @f4 0x140513620
namespace ns_TESScriptFunctions_lambda_821b63e3_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESScriptFunctions_lambda_821b63e3_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_TESScriptFunctions_lambda_821b63e3_operator_call

// @f4 0x1405136a0
namespace ns_TESScriptFunctions_lambda_9345a79f_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESScriptFunctions_lambda_9345a79f_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_NiTexture(&BSTSingletonSDMBase_pinstanceS_BSTextureDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_TESScriptFunctions_lambda_9345a79f_operator_call

// @f4 0x140513720
namespace ns_TESScriptFunctions_lambda_ff7d348b_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESScriptFunctions_lambda_ff7d348b_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSShaderData(&BSTSingletonSDMBase_pinstanceS_BSMaterialDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_TESScriptFunctions_lambda_ff7d348b_operator_call

// @f4 0x1405137b0
namespace ns_TESScriptFunctions_lambda_cf48acf0_operator_call {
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

bool TESScriptFunctions_lambda_cf48acf0_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESScriptFunctions_lambda_cf48acf0_operator_call

// @f4 0x140513800
namespace ns_TESScriptFunctions_lambda_cf48acf0_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESScriptFunctions_lambda_cf48acf0_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_TESScriptFunctions_lambda_cf48acf0_helper_func_cdecl

// @f4 0x1405138a0
namespace ns_TESScriptFunctions_lambda_64db8fd7_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESScriptFunctions_lambda_64db8fd7_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_TESScriptFunctions_lambda_64db8fd7_operator_call

// @f4 0x1405138c0
namespace ns_TESScriptFunctions_lambda_64db8fd7_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TESScriptFunctions_lambda_64db8fd7_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_TESScriptFunctions_lambda_64db8fd7_helper_func_cdecl

// @f4 0x1405138f0
namespace ns_TESScriptFunctions_lambda_8926eb78_operator_call {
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

bool TESScriptFunctions_lambda_8926eb78_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESScriptFunctions_lambda_8926eb78_operator_call

// @f4 0x140513940
namespace ns_TESScriptFunctions_lambda_8926eb78_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESScriptFunctions_lambda_8926eb78_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_TESScriptFunctions_lambda_8926eb78_helper_func_cdecl

// @f4 0x1405139e0
namespace ns_TESScriptFunctions_lambda_bcdfbcdc_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool TESScriptFunctions_lambda_bcdfbcdc_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, handle);
    return true;
}
}   // namespace ns_TESScriptFunctions_lambda_bcdfbcdc_operator_call

// @f4 0x140513a00
namespace ns_TESScriptFunctions_lambda_bcdfbcdc_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool TESScriptFunctions_lambda_bcdfbcdc_helper_func_cdecl(void* object) {
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, object);
    return true;
}
}   // namespace ns_TESScriptFunctions_lambda_bcdfbcdc_helper_func_cdecl

// @f4 0x140513a30
namespace ns_TESScriptFunctions_lambda_045bb913_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool TESScriptFunctions_lambda_045bb913_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, handle);
    return true;
}
}   // namespace ns_TESScriptFunctions_lambda_045bb913_operator_call

// @f4 0x140513a50
namespace ns_TESScriptFunctions_lambda_045bb913_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool TESScriptFunctions_lambda_045bb913_helper_func_cdecl(void* object) {
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, object);
    return true;
}
}   // namespace ns_TESScriptFunctions_lambda_045bb913_helper_func_cdecl

// @f4 0x140513af0
namespace ns_TESScriptFunctions_lambda_3a5e9bba_operator_call {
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
}   // namespace ns_TESScriptFunctions_lambda_3a5e9bba_operator_call

// @f4 0x140513b30
namespace ns_TESScriptFunctions_lambda_3682948c_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int TESScriptFunctions_lambda_3682948c_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_TESScriptFunctions_lambda_3682948c_operator_call
