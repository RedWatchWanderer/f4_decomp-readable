// Functions of shared/tesforms/gameplay/TESScriptFunctions_Console in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new>
#include "Actor.h"
#include "TESObjectREFR.h"
#include <stdint.h>
#include "TESForm.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "SCRIPT_PARAMETER.h"
#include "ScriptLocals.h"
#include "BSFixedString.h"
#include <type_traits>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <intrin.h>
#include "Setting.h"
#include <float.h>
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "BSPointerHandle.h"
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include "BSSimpleList.h"

// @f4 0x1405179d0
namespace ns_TESScriptFunctions_Console_lambda_3917b636_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESScriptFunctions_Console_lambda_3917b636_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_3917b636_operator_call

// @f4 0x140517a40
namespace ns_TESScriptFunctions_Console_lambda_4b841932_operator_call {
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

bool TESScriptFunctions_Console_lambda_4b841932_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_4b841932_operator_call

// @f4 0x140517a90
namespace ns_Script_ToggleHeapTrackingFunction {
// Always true (a trivial override).
bool Script_ToggleHeapTrackingFunction()
{
    return true;
}
}   // namespace ns_Script_ToggleHeapTrackingFunction

// @f4 0x140517aa0
namespace ns_Script_TogglePoolTrackingFunction {
// Always true (a trivial override).
bool Script_TogglePoolTrackingFunction()
{
    return true;
}
}   // namespace ns_Script_TogglePoolTrackingFunction

// @f4 0x140517ab0
namespace ns_Script_RumbleManager {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;

namespace Rumble
{
enum RUMBLE_TYPE { RUMBLE_LEFT = 0, RUMBLE_RIGHT = 1 };
void AddDiscreteRumble(RUMBLE_TYPE type, float strength, float time) throw();
}

class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* params, const char* compiled, unsigned int& offset,
                                TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                ScriptLocals* locals, ...) throw();

    // src: PC_PDB_2019 0x140517ab0
    static bool RumbleManager(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                              TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                              ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

bool Script::RumbleManager(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                           TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                           ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    float fleftStrength = 0.0f;
    float frightStrength = 0.0f;
    float fleftTime = 0.0f;
    float frightTime = 0.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript,
                         apScriptLocals, &fleftStrength, &frightStrength, &fleftTime, &frightTime))
        return false;
    Rumble::AddDiscreteRumble(Rumble::RUMBLE_RIGHT, fleftStrength, frightStrength);
    Rumble::AddDiscreteRumble(Rumble::RUMBLE_LEFT, fleftTime, frightTime);
    return true;
}
}   // namespace ns_Script_RumbleManager

// @f4 0x140517b70
namespace ns_Script_InstallMemoryTracker {
// Always true (a trivial override).
bool Script_InstallMemoryTracker()
{
    return true;
}
}   // namespace ns_Script_InstallMemoryTracker

// @f4 0x140517b80
namespace ns_Script_UninstallMemoryTracker {
// Always true (a trivial override).
bool Script_UninstallMemoryTracker()
{
    return true;
}
}   // namespace ns_Script_UninstallMemoryTracker

// @f4 0x140517b90
namespace ns_Script_CheckMemory {
// Always true (a trivial override).
bool Script_CheckMemory()
{
    return true;
}
}   // namespace ns_Script_CheckMemory

// @f4 0x140517ba0
namespace ns_Script_SetStackDepth {
// Always true (a trivial override).
bool Script_SetStackDepth()
{
    return true;
}
}   // namespace ns_Script_SetStackDepth

// @f4 0x140517bb0
namespace ns_Script_PlayerSpellBook {
struct Form;

struct FormVtbl
{
    void* pad[0x67];
    uint32_t (*GetStatus)(Form* self);       // 0x338
};

struct Form
{
    FormVtbl* vtbl;

    uint32_t GetStatus() { return vtbl->GetStatus(this); }
};

struct FormList
{
    char pad00[0x2c0];
    Form** data;      // 0x2c0
    char pad2c8[8];
    uint32_t size;              // 0x2d0

    Form** begin() { return size == 0 ? 0 : data; }
    Form** end() { return size == 0 ? 0 : data + size; }
};

extern FormList* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern void* pPlayer_2;
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

bool Actor_AddSpell(void* player, Form* form);
void ConsoleLog_PrintLine(void* console, const char* fmt, uint32_t value);

bool Script_PlayerSpellBook()
{
    uint32_t added = 0;
    FormList* list = BSTSingletonSDMBase_pinstanceS_TESDataHandler;
    Form** it = list->begin();
    Form** last = list->end();
    for (; it != last; ++it)
    {
        Form* form = *it;
        if (form)
        {
            uint32_t status = form->GetStatus();
            if ((status & ~3u) == 0 && status != 1 && Actor_AddSpell(pPlayer_2, form))
                ++added;
        }
    }
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "%u spells added to Player Character", added);
    return true;
}
}   // namespace ns_Script_PlayerSpellBook

// @f4 0x140517c70
namespace ns_Script_ToggleConversationStatsFunction {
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
extern bool TESTopic_bShowConversationStats;         // whether the conversation statistics overlay is shown

// src: STRING "ToggleConversations" (short name "TCONV", help "Toggle conversation stats"), opcode 0x161;
// this is the command's execute function.
// Shows or hides the conversation statistics and reports the new state on the console.
bool Script_ToggleConversationStatsFunction(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    TESTopic_bShowConversationStats = !TESTopic_bShowConversationStats;
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Conversation stats %s", TESTopic_bShowConversationStats ? "shown." : "hidden.");
    return true;
}
}   // namespace ns_Script_ToggleConversationStatsFunction

// @f4 0x140517cc0
namespace ns_Script_ToggleFullHelp {
// Always true (a trivial override).
bool Script_ToggleFullHelp()
{
    return true;
}
}   // namespace ns_Script_ToggleFullHelp

// @f4 0x140517cd0
namespace ns_Script_ToggleCombatStatsFunction {
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern const char str_Command_removed_Use_TDT_and_switch_to_CO[];
void ConsoleLog_PrintLine(void*, const char*);

bool Script_ToggleCombatStatsFunction()
{
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Command_removed_Use_TDT_and_switch_to_CO);
    return true;
}
}   // namespace ns_Script_ToggleCombatStatsFunction

// @f4 0x140517d00
namespace ns_Script_ToggleMagicStatsFunction {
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

bool MagicSystem_GetShowMagicStats();            // whether the magic statistics overlay is shown
void MagicSystem_SetShowMagicStats(bool value);  // sets it

// src: STRING "ToggleMagicStats" (short name "TMS"), opcode 0x11a; this is the command's execute function.
// Shows or hides the magic statistics and reports the new state on the console.
bool Script_ToggleMagicStatsFunction(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    MagicSystem_SetShowMagicStats(!MagicSystem_GetShowMagicStats());
    ConsoleLog* console = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
    console->ConsoleLog_PrintLine("Magic stats %s", MagicSystem_GetShowMagicStats() ? "shown." : "hidden.");
    return true;
}
}   // namespace ns_Script_ToggleMagicStatsFunction

// @f4 0x140517d60
namespace ns_Script_ToggleGodModeFunction {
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

bool PlayerCharacter_IsGodMode();            // whether god mode is on
void PlayerCharacter_SetGodMode(bool value);  // sets it

// src: STRING "ToggleGodMode" (short name "TGM", help "Toggle God mode"), opcode 0x15d; this is the command's execute function.
// Turns god mode on or off and reports the new state on the console.
bool Script_ToggleGodModeFunction(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    PlayerCharacter_SetGodMode(!PlayerCharacter_IsGodMode());
    ConsoleLog* console = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
    console->ConsoleLog_PrintLine("God Mode %s", PlayerCharacter_IsGodMode() ? "enabled." : "disabled.");
    return true;
}
}   // namespace ns_Script_ToggleGodModeFunction

// @f4 0x140517dc0
namespace ns_Script_ToggleImmortalModeFunction {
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

bool PlayerCharacter_IsImmortal();            // whether immortal mode is on
void PlayerCharacter_SetImmortal(bool value);  // sets it

// src: STRING "ToggleImmortalMode" (short name "TIM", help "Toggle Immortal mode"), opcode 0x24c; this is the command's execute function.
// Turns immortal mode on or off and reports the new state on the console.
bool Script_ToggleImmortalModeFunction(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    PlayerCharacter_SetImmortal(!PlayerCharacter_IsImmortal());
    ConsoleLog* console = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
    console->ConsoleLog_PrintLine("Immortal Mode %s", PlayerCharacter_IsImmortal() ? "enabled." : "disabled.");
    return true;
}
}   // namespace ns_Script_ToggleImmortalModeFunction

// @f4 0x140517e20
namespace ns_Script_ToggleCollisionGeometryFunction {
// Always true (a trivial override).
bool Script_ToggleCollisionGeometryFunction()
{
    return true;
}
}   // namespace ns_Script_ToggleCollisionGeometryFunction

// @f4 0x140517e30
namespace ns_Script_ToggleCharControllerShapeFunction {
class ActorMode
{
public:
    char unk000[0x354];
    uint32_t mode;  // 354
};

ActorMode* Actor_GetCharController(Actor* actor);
void bhkCharacterController_SetShapeType(ActorMode* target, uint32_t mode);

// src: reasoned name (toggles the reference actor's mode between 0 and 1, leaving other modes as they are)
bool ToggleActorMode(void* context, void* arguments, TESObjectREFR* ref)
{
    if (ref) {
        Actor* actor = dynamic_cast<Actor*>(ref);
        if (actor) {
            ActorMode* target = Actor_GetCharController(actor);
            if (target) {
                uint32_t mode = target->mode;
                if (mode == 0)
                    mode = 1;
                else if (mode == 1)
                    mode = 0;
                bhkCharacterController_SetShapeType(target, mode);
            }
        }
    }
    return true;
}
}   // namespace ns_Script_ToggleCharControllerShapeFunction

// @f4 0x140517ec0
namespace ns_Script_ToggleMaterialGeometryFunction {
// Always true (a trivial override).
bool Script_ToggleMaterialGeometryFunction()
{
    return true;
}
}   // namespace ns_Script_ToggleMaterialGeometryFunction

// @f4 0x140517ed0
namespace ns_Script_ToggleStairsGeometryFunction {
// Always true (a trivial override).
bool Script_ToggleStairsGeometryFunction()
{
    return true;
}
}   // namespace ns_Script_ToggleStairsGeometryFunction

// @f4 0x140517ee0
namespace ns_Script_ToggleHiResHeightfieldGeometryFunction {
// Always true (a trivial override).
bool Script_ToggleHiResHeightfieldGeometryFunction()
{
    return true;
}
}   // namespace ns_Script_ToggleHiResHeightfieldGeometryFunction

// @f4 0x140517ef0
namespace ns_Script_SaveWorldFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// src: reasoned name (public name of the game's world manager singleton).
class TES {
public:
    void SaveWorld(const char* fileName);  // saves the current Havok world to a file
};

extern TES* tes_2;  // the world manager

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SaveWorld" (help "Save hkWorld <filename>"), opcode 0x17b; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Saves the current Havok world under the given file name.
bool Cmd_SaveWorld_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                           TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                           uint32_t& offset)
{
    char fileName[512];
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, fileName)) {
        return false;
    }
    tes_2->SaveWorld(fileName);
    return true;
}
}   // namespace ns_Script_SaveWorldFunction

// @f4 0x140517f60
namespace ns_Script_ToggleBordersFunction {
// src: PC_PDB_2019 0x140517f60
// Script::ToggleBordersFunction (Shared/TESForms/Gameplay/TESScriptFunctions_Console.cpp): the "tb" console
// command. It flips the land-border flag, tells the world about the new state and prints the result.

// The engine keeps the "echo console command results" switch in a thread-local byte (its .tls offset is 0x830).
extern "C" __declspec(thread) bool Script_m_bSystemOutput_global;

// Land borders are on or off for everybody; the console command prints which way it went.
extern bool bBordersOn;

// The singleton of the TES (world) manager and of the console log.
class TES;
extern TES* tes_2;
class ConsoleLog;
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

class TESObjectREFR;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The world manager: the console command asks it to show or hide the land borders.
class TES {
public:
    uint8_t unk00[0x58];
    void* pUnk58;   // 0x58

    void ShowLandBorders(bool abShow);
};

// The console log takes printf-style lines from the console commands.
class ConsoleLog {
public:
    void PrintLine(const char* apFormat, ...);
};

class Script {
public:
    static bool ToggleBordersFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                      TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                      ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

bool Script::ToggleBordersFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                   TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                   ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    bool bShow = bBordersOn ^ 1;
    TES* pTES = tes_2;
    if (pTES->pUnk58)
    {
        bBordersOn = bShow;
    }
    else
    {
        bBordersOn = bShow;
        pTES->ShowLandBorders(bShow);
    }

    if (Script_m_bSystemOutput_global)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Borders -> %s", bBordersOn ? "On" : "Off");

    return true;
}
}   // namespace ns_Script_ToggleBordersFunction

// @f4 0x140517ff0
namespace ns_Script_ToggleMenusFunction {
uint64_t Interface3D_Renderer_DisableAll(bool);
uint64_t ConsoleLog_PrintLine(uint64_t, uint64_t, uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern __declspec(thread) uint8_t Script_m_bSystemOutput;
extern unsigned char str_On[];
extern unsigned char str_Off[];
extern unsigned char str_Menus_s[];
extern uint64_t BSTSingletonSDMBase_pinstanceS_ConsoleLog;

uint8_t Script_ToggleMenusFunction()
{
    const uint64_t value41 = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    const uint8_t value111 = *reinterpret_cast<const uint8_t*>(value41 + 0x248);
    *reinterpret_cast<uint8_t*>(value41 + 0x248) = static_cast<uint8_t>(value111 == 0);
    const uint64_t value271 = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    const uint8_t value341 = *reinterpret_cast<const uint8_t*>(value271 + 0x248);
    Interface3D_Renderer_DisableAll(value341 == 0);
    const uint8_t value731 = Script_m_bSystemOutput;
    if (!(value731 == 0)) {
        const uint64_t value791 = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
        const uint8_t value1001 = *reinterpret_cast<const uint8_t*>(value791 + 0x248);
        const uint64_t value1181 = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
        ConsoleLog_PrintLine(value1181, reinterpret_cast<uintptr_t>(str_Menus_s), (value1001 != 0) ? reinterpret_cast<uintptr_t>(str_On) : reinterpret_cast<uintptr_t>(str_Off));
    }
    return 1;
}
}   // namespace ns_Script_ToggleMenusFunction

// @f4 0x140518080
namespace ns_Script_ToggleSafeZoneFunction {
// Always true (a trivial override).
bool Script_ToggleSafeZoneFunction()
{
    return true;
}
}   // namespace ns_Script_ToggleSafeZoneFunction

// @f4 0x140518090
namespace ns_Script_ToggleSkyFunction {
class BGSLocalizedString {
    const char* pData;
};

class TESFullName {
public:
    virtual ~TESFullName();
    BGSLocalizedString cFullName;
};

class TESObjectCELL : public TESForm, public TESFullName {
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    // Flag accessor names are inferred.
    bool ShowsSky() const { return (sCellFlags >> 7) & 1; }
    bool UsesExteriorLighting() const { return (sCellFlags >> 8) & 1; }

    unsigned short sCellFlags;
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};
namespace BSResource { namespace Archive2 { struct StreamOpenedEvent; } }
struct PositionPlayerEvent;
class GridDistantArray;
class GridCellArray;
class NiNode;
class NiDirectionalLight;
class NiFogProperty;

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>,
            public BSTEventSink<PositionPlayerEvent> {
public:
    void SetAtmosphere(TESObjectCELL* apCell);

    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;
};
extern TES* tes_2;

class Sky {
public:
    // Mode enumerator names inferred from the interior cell flags.
    enum SKY_MODE { None, Interior, InteriorSky, Full };
    static Sky* GetInstance();
    void SetMode(SKY_MODE aeMode);

    virtual ~Sky();
    // Partial layout: the members before 0x36C are placeholders (meaning unknown).
    uint64_t uiUnknown8, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28, uiUnknown30;
    uint64_t uiUnknown38, uiUnknown40, uiUnknown48, uiUnknown50, uiUnknown58, uiUnknown60;
    uint64_t uiUnknown68, uiUnknown70, uiUnknown78, uiUnknown80, uiUnknown88, uiUnknown90;
    uint64_t uiUnknown98, uiUnknownA0, uiUnknownA8, uiUnknownB0, uiUnknownB8, uiUnknownC0;
    uint64_t uiUnknownC8, uiUnknownD0, uiUnknownD8, uiUnknownE0, uiUnknownE8, uiUnknownF0;
    uint64_t uiUnknownF8, uiUnknown100, uiUnknown108, uiUnknown110, uiUnknown118, uiUnknown120;
    uint64_t uiUnknown128, uiUnknown130, uiUnknown138, uiUnknown140, uiUnknown148, uiUnknown150;
    uint64_t uiUnknown158, uiUnknown160, uiUnknown168, uiUnknown170, uiUnknown178, uiUnknown180;
    uint64_t uiUnknown188, uiUnknown190, uiUnknown198, uiUnknown1A0, uiUnknown1A8, uiUnknown1B0;
    uint64_t uiUnknown1B8, uiUnknown1C0, uiUnknown1C8, uiUnknown1D0, uiUnknown1D8, uiUnknown1E0;
    uint64_t uiUnknown1E8, uiUnknown1F0, uiUnknown1F8, uiUnknown200, uiUnknown208, uiUnknown210;
    uint64_t uiUnknown218, uiUnknown220, uiUnknown228, uiUnknown230, uiUnknown238, uiUnknown240;
    uint64_t uiUnknown248, uiUnknown250, uiUnknown258, uiUnknown260, uiUnknown268, uiUnknown270;
    uint64_t uiUnknown278, uiUnknown280, uiUnknown288, uiUnknown290, uiUnknown298, uiUnknown2A0;
    uint64_t uiUnknown2A8, uiUnknown2B0, uiUnknown2B8, uiUnknown2C0, uiUnknown2C8, uiUnknown2D0;
    uint64_t uiUnknown2D8, uiUnknown2E0, uiUnknown2E8, uiUnknown2F0, uiUnknown2F8, uiUnknown300;
    uint64_t uiUnknown308, uiUnknown310, uiUnknown318, uiUnknown320, uiUnknown328, uiUnknown330;
    uint64_t uiUnknown338, uiUnknown340, uiUnknown348, uiUnknown350, uiUnknown358, uiUnknown360;
    uint32_t uiUnknown368;  // meaning unknown
    // SetMode stores its argument here (name is a guess).
    SKY_MODE eMode;
};

class ConsoleLog {
public:
    void PrintLine(const char* apFormat, ...);
};
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern __declspec(thread) bool Script_m_bSystemOutput;

struct SCRIPT_PARAMETER;
class ScriptLocals;
class TESObjectREFR;

class Script {
public:
    static bool ToggleSkyFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
        TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
        ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

// src: PC_PDB_2019 0x140518090
bool Script::ToggleSkyFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
    TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
    ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    Sky::SKY_MODE mode;
    if (Sky::GetInstance()->eMode == Sky::None) {
        TESObjectCELL* cell = tes_2->pInteriorCell;
        mode = Sky::Full;
        if (cell) {
            if (!cell->ShowsSky())
                mode = Sky::Interior;
            else if (!cell->UsesExteriorLighting())
                mode = Sky::InteriorSky;
        }
        Sky::GetInstance()->SetMode(mode);
        tes_2->SetAtmosphere(cell);
    } else {
        mode = Sky::None;
        Sky::GetInstance()->SetMode(mode);
    }

    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Sky -> %s", mode == Sky::None ? "Off" : "On");
    return true;
}
}   // namespace ns_Script_ToggleSkyFunction

// @f4 0x140518170
namespace ns_Script_ToggleCollisionFunction {
uint64_t TES_ToggleCollision(uint64_t);
uint64_t ConsoleLog_PrintLine(uint64_t, uint64_t, uint64_t);
uint64_t TESObjectREFR_GetNoCollision(uint64_t);
uint64_t TESObjectREFR_SetNoCollision(uint64_t, bool);

extern uint64_t tes_2;
extern __declspec(thread) uint8_t Script_m_bSystemOutput;
extern uint8_t TES_bCollisionDisable;
extern uint64_t BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern unsigned char str_Off[];
extern unsigned char str_On[];
extern unsigned char str_Collision_s[];

uint8_t Script_ToggleCollisionFunction(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (!(arg3 == 0)) {
        const uint64_t callResult171 = TESObjectREFR_GetNoCollision(arg3);
        TESObjectREFR_SetNoCollision(arg3, static_cast<uint8_t>(callResult171) == 0);
    } else {
        const uint64_t value431 = tes_2;
        TES_ToggleCollision(value431);
        const uint8_t value791 = Script_m_bSystemOutput;
        if (!(value791 == 0)) {
            const uint8_t value851 = TES_bCollisionDisable;
            const uint64_t value921 = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            ConsoleLog_PrintLine(value921, reinterpret_cast<uintptr_t>(str_Collision_s), (value851 != 0) ? reinterpret_cast<uintptr_t>(str_Off) : reinterpret_cast<uintptr_t>(str_On));
        }
    }
    return 1;
}
}   // namespace ns_Script_ToggleCollisionFunction

// @f4 0x140518200
namespace ns_Script_ToggleWireframeFunction {
// A reference.  src: RTTI
class TESObjectREFR;
// A console command parameter.  src: modding community (Buffout 4 PDB)
struct SCRIPT_PARAMETER;
// The local variables of a running script.  src: modding community (Buffout 4 PDB)
class ScriptLocals;

// The console's output.  src: modding community (Buffout 4 PDB)
class ConsoleLog {
public:
    // ConsoleLog::PrintLine  // src: modding community (Buffout 4 PDB)
    void ConsoleLog_PrintLine(const char* format, ...);
};

// The console's output.  src: reasoned
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
// Whether the console prints the results of its commands on this thread.  src: reasoned
extern __declspec(thread) bool Script_m_bSystemOutput;
// The words the console prints for a switch that is on and off.  src: reasoned
extern const char str_On[];
extern const char str_Off[];

// A console script.  src: RTTI
class Script {
public:
    // Script::ToggleWireframeFunction  // src: modding community (Buffout 4 PDB)
    static bool ToggleWireframeFunction(SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* thisObject,
                       TESObjectREFR* containingObject, Script* script, ScriptLocals* locals, float& result,
                       uint32_t& offset);
};

// The renderer's debug switches.  src: reasoned
struct RendererDebug {
    uint8_t pad000[0x226];
    bool wireframe;         // src: reasoned (+0x226)
    bool wireframeChanged;  // src: reasoned (+0x227)
};

// The renderer's debug switches.  src: reasoned
extern RendererDebug* BSShaderManager_St;

// The console command that turns wireframe drawing on or off.
bool Script::ToggleWireframeFunction(SCRIPT_PARAMETER*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, float&, uint32_t&)
{
    RendererDebug* renderer = BSShaderManager_St;
    renderer->wireframeChanged = false;
    renderer->wireframe = !renderer->wireframe;
    if (Script_m_bSystemOutput) {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Wireframe -> %s", !renderer->wireframe ? str_Off : str_On);
    }
    return true;
}
}   // namespace ns_Script_ToggleWireframeFunction

// @f4 0x140518280
namespace ns_Script_ToggleDebugTextFunction {
// Always true (a trivial override).
bool Script_ToggleDebugTextFunction()
{
    return true;
}
}   // namespace ns_Script_ToggleDebugTextFunction

// @f4 0x140518290
namespace ns_Script_ToggleEventLogFunction {
// Always true (a trivial override).
bool Script_ToggleEventLogFunction()
{
    return true;
}
}   // namespace ns_Script_ToggleEventLogFunction

// @f4 0x1405182a0
namespace ns_Script_SetDebugTextFunction {
// Always true (a trivial override).
bool Script_SetDebugTextFunction()
{
    return true;
}
}   // namespace ns_Script_SetDebugTextFunction

// @f4 0x1405182b0
namespace ns_Script_GetDebugTextFunction {
// Always true (a trivial override).
bool Script_GetDebugTextFunction()
{
    return true;
}
}   // namespace ns_Script_GetDebugTextFunction

// @f4 0x1405182c0
namespace ns_Script_RunMemoryPass {
// Always true (a trivial override).
bool Script_RunMemoryPass()
{
    return true;
}
}   // namespace ns_Script_RunMemoryPass

// @f4 0x1405182d0
namespace ns_Script_ToggleLiteBriteFunction {
extern uint8_t BSShaderManager_St_bLiteBrite;

uint8_t Script_ToggleLiteBriteFunction()
{
    const uint8_t value1 = BSShaderManager_St_bLiteBrite;
    BSShaderManager_St_bLiteBrite = static_cast<uint8_t>(value1 == 0);
    return 1;
}
}   // namespace ns_Script_ToggleLiteBriteFunction

// @f4 0x1405182f0
namespace ns_Script_ShowScenegraphFunction {
// Always true (a trivial override).
bool Script_ShowScenegraphFunction()
{
    return true;
}
}   // namespace ns_Script_ShowScenegraphFunction

// @f4 0x140518300
namespace ns_Script_ShowFullScenegraphFunction {
// Always true (a trivial override).
bool Script_ShowFullScenegraphFunction()
{
    return true;
}
}   // namespace ns_Script_ShowFullScenegraphFunction

// @f4 0x140518310
namespace ns_Script_ToggleLODLandFunction {
class NiNode;
class NiTimeController;
class NiExtraData;
class NiCollisionObject;
class NiRTTI;
class NiStream;
class NiCloningProcess;
class NiObjectGroup;
class NiViewerStringsArray;
class NiUpdateData;
class NiCullingProcess;
class NiAVObject;
class BSFlattenedBoneTree;
class BSFlattenedBoneRef;

class __declspec(align(16)) NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& arPoint)
    {
        Set(arPoint.x, arPoint.y, arPoint.z, arPoint.w);
        return *this;
    }
    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }
    float x, y, z, w;  // src: reasoned (NiPoint3's x, y, z plus w)
};

class NiMatrix3
{
public:
    NiMatrix3() {}
    NiMatrix3(const NiMatrix3& arMat)
    {
        _mm_store_ps(&m_pEntry[0].x, _mm_load_ps(&arMat.m_pEntry[0].x));
        _mm_store_ps(&m_pEntry[1].x, _mm_load_ps(&arMat.m_pEntry[1].x));
        _mm_store_ps(&m_pEntry[2].x, _mm_load_ps(&arMat.m_pEntry[2].x));
    }
    NiMatrix3& operator=(const NiMatrix3& arMat)
    {
        for (int i = 0; i < 3; ++i)
            m_pEntry[i] = arMat.m_pEntry[i];
        return *this;
    }

    NiPoint4 m_pEntry[3];  // src: reasoned (Gamebryo NiMatrix3 rows)

};

class NiTransform
{
public:
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};

class NiBound
{
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual void* IsSwitchNode();
    virtual void* IsFadeNode();
    virtual void* IsMultiBoundNode();
    virtual void* IsGeometry();
    virtual void* IsTriShape();
    virtual void* IsDynamicTriShape();
    virtual void* IsSegmentedTriShape();
    virtual void* IsSubIndexTriShape();
    virtual void* IsEffect();
    virtual void* IsLight();
    virtual void* IsNiCamera();
    virtual void* IsBoneNode();
    virtual void* IsParticleSystem();
    virtual void* IsLODNode();
    virtual void* IsBSLODTriShape();
    virtual void* IsFlattenedBoneTree();
    virtual void* IsShaderProperty();
    virtual void* IsAlphaProperty();
    virtual void* IsVertexDesc();
    virtual void* IsWaterObject();
    virtual NiObject* CreateClone(NiCloningProcess& arCloning);
    virtual void LoadBinary(NiStream& arStream);
    virtual void LinkObject(NiStream& arStream);
    virtual bool RegisterStreamables(NiStream& arStream);
    virtual void SaveBinary(NiStream& arStream);
    virtual bool IsEqual(NiObject* apObject);
    virtual void ProcessClone(NiCloningProcess& arCloning);
    virtual void PostLinkObject(NiStream& arStream);
    virtual bool StreamCanSkip();
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual uint32_t GetBlockAllocationSize() const;
    virtual NiObjectGroup* GetGroup() const;
    virtual void SetGroup(NiObjectGroup* apGroup);
    virtual void* IsControllerManager();
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiTimeController* m_spControllers;
    NiExtraData** m_ppkExtra;
};

class NiAVObject : public NiObjectNET
{
public:
    virtual void UpdateControllers(NiUpdateData& arData);
    virtual void PerformOp(void* apOp);
    virtual void AttachProperty(void* apProperty);
    virtual void SetMaterialNeedsUpdate(bool abNeedsUpdate);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool abFlag);
    virtual void SetSelectiveUpdateFlags(bool& arSelectiveUpdate, bool abSelectiveUpdateTransforms, bool& arRigid);
    virtual void SetSelectiveUpdatePropertyControllers(bool abFlag);
    virtual void SetAppCulled(bool abAppCulled);
    virtual NiAVObject* GetObjectByName(const BSFixedString& arName);

    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiCollisionObject* m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    uint8_t eMultType;
    uint8_t cMeshLODFadingLevel;
    uint8_t ucCurrentMeshLODLevel;
    uint8_t ucPreviousMeshLODLevel;
};

class NiCamera : public NiAVObject
{
};

class BSSceneGraph
{
public:
    std::aligned_storage<0x140, 8>::type sceneGraphData;  // src: reasoned (scene graph members preceding the camera)
    NiCamera* spCamera;
};

class TESObjectREFR;
class TESWorldSpace;
class TES;
class PlayerCharacter
{
public:
    std::aligned_storage<0x8b0, 8>::type playerData;  // src: reasoned (player members preceding the cached worldspace)
    TESWorldSpace* pCachedWorldSpace;  // src: reasoned (fallback worldspace of the player)
};

class TES
{
public:
    TESWorldSpace* GetWorldSpace() const;
};

class BGSTerrainManager
{
public:
    struct CullState
    {
        bool bCullRoot;       // src: reasoned (set by "all")
        bool bCullLand;
        bool bCullTrees;
        bool bCullObjects;
        bool bCullInstanced;
    };

    enum UPDATE_TYPE
    {
        UPDATE_TYPE_0,
        UPDATE_TYPE_1,
        UPDATE_TYPE_2  // src: reasoned (value used for a forced update)
    };

    void SetCullState(const CullState& arState);
    void Update(const NiPoint3& arPos, const UPDATE_TYPE& arType, bool abFlag);

    std::aligned_storage<0x35, 1>::type terrainData;  // src: reasoned (terrain manager members preceding the cull state)
    CullState kActiveCullState;   // src: reasoned
    bool bHasActiveCullState;     // src: reasoned
};

class TESWorldSpace
{
public:
    BGSTerrainManager* GetTerrainManager(bool abCreate);
};

class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...);
};


extern TES* tes_2;
extern PlayerCharacter* pPlayer_2;
extern const char* sWorldDefaultWorldSpace_G_uValue_str;
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern NiAVObject* BGSTerrainManager_spWaterNode;
extern BSSceneGraph* Main_spWorldRoot;
extern const char str_Invalid_parameter_Please_specify_land_ob[];

void BGSTerrainManager_RestoreCullState(BGSTerrainManager* apManager);
TESWorldSpace* TESForm_GetFormByEditorID_char(const char* apEditorID);

class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
        unsigned int& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
        ScriptLocals* apScriptLocals, ...);
    static bool ToggleLODLandFunction(SCRIPT_PARAMETER const* apParameters, char const* apCompiledParams,
        TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
        ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

// src: PC_PDB_2019 0x140518310
bool Script::ToggleLODLandFunction(SCRIPT_PARAMETER const* apParameters, char const* apCompiledParams,
    TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
    ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    char param2[512];
    char param1[512];
    char param0[512];
    char input[512];
    param2[0] = 0;
    param1[0] = 0;
    param0[0] = 0;
    input[0] = 0;

    if (apParameters && !ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer,
            apScript, apScriptLocals, input, param0, param1, param2))
    {
        return false;
    }

    TESWorldSpace* pWorld = tes_2->GetWorldSpace();
    if (!pWorld)
    {
        pWorld = pPlayer_2->pCachedWorldSpace;
        if (!pWorld)
        {
            pWorld = TESForm_GetFormByEditorID_char(sWorldDefaultWorldSpace_G_uValue_str);
        }
    }
    BGSTerrainManager* pManager = 0;
    if (pWorld)
    {
        pManager = pWorld->GetTerrainManager(false);
    }
    if (!pManager)
    {
        return true;
    }
    {
        bool bToggleWater = pManager->bHasActiveCullState;
        if (bToggleWater)
        {
            if (&pManager->kActiveCullState)
            {
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Re-enabling LOD.");
                BGSTerrainManager_RestoreCullState(pManager);
                goto finished;
            }
            bToggleWater = false;
        }
        else
        {
            bToggleWater = false;
        }
        {
            BGSTerrainManager::CullState cs;
            cs.bCullRoot = false;
            cs.bCullLand = false;
            cs.bCullTrees = false;
            cs.bCullObjects = false;
            cs.bCullInstanced = false;

            if (!input[0] || !strcmp(input, "all"))
            {
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Toggling all LOD.");
                bToggleWater = true;
                cs.bCullRoot = true;
            }
            if (!strcmp(input, "water"))
            {
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Toggling water.");
                bToggleWater = true;
            }
            if (!strcmp(input, "land"))
            {
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Toggling land.");
                cs.bCullLand = true;
            }
            if (!strcmp(input, "trees"))
            {
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Toggling trees.");
                cs.bCullTrees = true;
            }
            if (!strcmp(input, "objects") || !strcmp(input, "buildings"))
            {
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Toggling objects.");
                cs.bCullObjects = true;
            }
            if (!strcmp(input, "inst"))
            {
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Toggling instanced LOD.");
                cs.bCullInstanced = true;
            }

            if (!bToggleWater && !cs.bCullLand && !cs.bCullObjects && !cs.bCullTrees && !cs.bCullInstanced &&
                !cs.bCullRoot)
            {
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_Invalid_parameter_Please_specify_land_ob);
            }
            else
            {
                if (BGSTerrainManager_spWaterNode && bToggleWater)
                {
                    BGSTerrainManager_spWaterNode->SetAppCulled(!(BGSTerrainManager_spWaterNode->m_uFlags & 1));
                }
                pManager->SetCullState(cs);
                BGSTerrainManager::UPDATE_TYPE eType = BGSTerrainManager::UPDATE_TYPE_2;
                pManager->Update(Main_spWorldRoot->spCamera->m_kWorld.translate, eType, false);
            }
        }
    }
finished:
    return true;
}
}   // namespace ns_Script_ToggleLODLandFunction

// @f4 0x140518e10
namespace ns_Script_CharacterLight {
struct LightingReference;
struct LightingNode;

struct LightingRefVTable {
    void* formSlots[58];
    const char* (*getEditorID)(LightingReference*);
    void* referenceSlots[80];
    LightingNode* (*get3DForView)(LightingReference*, bool firstPerson);
    LightingNode* (*get3D)(LightingReference*);
};

struct LightingReference {
    LightingRefVTable* methods;
    unsigned char referenceState[0xd8];
    LightingReference* baseObject;
};

struct LightingConsole {
    void ConsoleLog_PrintLine(const char* format, ...);
};

extern LightingConsole* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern LightingReference* pPlayer_2;
extern bool BSShaderManager_St_CharacterLightEnabled;
extern float BSShaderManager_St_CharacterLightParams_r;
extern float BSShaderManager_St_CharacterLightParams_g;
extern bool Script_ParseParameters(void*, void*, unsigned int*, LightingReference*, void*, void*, void*, ...);
extern void BSShaderProperty_SetFlagRecurse(LightingNode*, unsigned int, bool, bool, unsigned int);

bool Script_CharacterLight(void* params, void* scriptData, LightingReference* subject, void* containingRef,
                   void* script, void* locals, double* result, unsigned int* offset)
{
    char command[512], amount[512], thirdArg[512], fourthArg[512];
    command[0] = amount[0] = thirdArg[0] = fourthArg[0] = 0;
    if (params && !Script_ParseParameters(params, scriptData, offset, subject, containingRef, script, locals,
                                 command, amount, thirdArg, fourthArg))
        return false;
    if (!params || !command[0]) {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("cl - character light. usage:");
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine(" cl [on|off|toggle] - enable/disable globally (currently %s)", BSShaderManager_St_CharacterLightEnabled ? "ON" : "OFF");
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine(" cl apply - apply character lighting to selected ref");
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine(" cl remove - remove character lighting from selected ref");
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine(" cl rim <amount> - alter rim brightness (currently %f)", BSShaderManager_St_CharacterLightParams_r);
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine(" cl fill <amount> - alter fill brightness (currently %f)", BSShaderManager_St_CharacterLightParams_g);
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine(" cl [fpon|fpoff] - enable/disable on player first person geometry");
    } else if (strcmp(command, "toggle") == 0) {
        BSShaderManager_St_CharacterLightEnabled = !BSShaderManager_St_CharacterLightEnabled;
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Character lighting is now %s.", BSShaderManager_St_CharacterLightEnabled ? "ON" : "OFF");
    } else if (strcmp(command, "on") == 0) {
        BSShaderManager_St_CharacterLightEnabled = true;
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Character lighting is now ON.");
    } else if (strcmp(command, "off") == 0) {
        BSShaderManager_St_CharacterLightEnabled = false;
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Character lighting is now OFF.");
    } else if (strcmp(command, "apply") == 0) {
        if (subject && subject->methods->get3D(subject)) {
            BSShaderProperty_SetFlagRecurse(subject->methods->get3D(subject), 28, true, false, 54);
            LightingConsole* console = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            console->ConsoleLog_PrintLine("Added character lighting to %s (%s).",
                    subject->methods->getEditorID(subject), subject->baseObject->methods->getEditorID(subject->baseObject));
        } else {
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Nothing selected.");
        }
    } else if (strcmp(command, "remove") == 0) {
        if (subject && subject->methods->get3D(subject)) {
            BSShaderProperty_SetFlagRecurse(subject->methods->get3D(subject), 28, false, false, 54);
            LightingConsole* console = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            console->ConsoleLog_PrintLine("Removed character lighting from %s (%s).",
                    subject->methods->getEditorID(subject), subject->baseObject->methods->getEditorID(subject->baseObject));
        } else {
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Nothing selected.");
        }
    } else if (strcmp(command, "rim") == 0) {
        float previous = BSShaderManager_St_CharacterLightParams_r;
        BSShaderManager_St_CharacterLightParams_r = static_cast<float>(atof(amount));
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Changed character light RIM strength from %f to %f", previous, BSShaderManager_St_CharacterLightParams_r);
    } else if (strcmp(command, "fill") == 0) {
        float previous = BSShaderManager_St_CharacterLightParams_g;
        BSShaderManager_St_CharacterLightParams_g = static_cast<float>(atof(amount));
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Changed character light FILL strength from %f to %f", previous, BSShaderManager_St_CharacterLightParams_g);
    } else if (strcmp(command, "fpon") == 0) {
        BSShaderProperty_SetFlagRecurse(pPlayer_2->methods->get3DForView(pPlayer_2, true), 28, true, false, 54);
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Character light ENABLED on player first person.");
    } else if (strcmp(command, "fpoff") == 0) {
        BSShaderProperty_SetFlagRecurse(pPlayer_2->methods->get3DForView(pPlayer_2, true), 28, false, false, 54);
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Character light DISABLED on player first person.");
    }
    return true;
}
}   // namespace ns_Script_CharacterLight

// @f4 0x1405195c0
namespace ns_Script_VatsTarget {
struct SCRIPT_PARAMETER;
class ScriptLocals;
class NiAVObject;

// src: PC_PDB_2019 0x1405195c0
class TESObjectREFR {
public:
    NiAVObject* Get3D() const
    {
        // src: reasoned from the virtual dispatch for the reference's 3D.
        const size_t get3DSlot = 140;
        typedef NiAVObject* (*Get3DFunction)(const TESObjectREFR*);
        return reinterpret_cast<Get3DFunction>(virtualFunctions[get3DSlot])(this);
    }

private:
    typedef void (*VirtualFunction)();
    const VirtualFunction* virtualFunctions;
};

// src: PC_PDB_2019 0x1404e37d0
class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER*, const char*, unsigned int&,
                                TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, ...);
    static bool VatsTarget(const SCRIPT_PARAMETER*, const char*, TESObjectREFR*, TESObjectREFR*,
                           Script*, ScriptLocals*, float&, unsigned int&);
};

extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

// src: PC_PDB_2019 0x141b0f2e0
class MemoryManager {
public:
    void Deallocate(void* memory, bool aligned);
    static MemoryManager* GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);
};

extern void* AllocateDefaultAlignedBytes(size_t size);

// src: PC_PDB_2019 0x1401e7d70
class VatsEffectTarget {
public:
    ~VatsEffectTarget();
    void HighlightPart(unsigned int segment);
    void HighlightPart(unsigned int segment, unsigned int subsegment);

    // src: reasoned from the intrusive ownership operations.
    long refCount;
};

extern "C" VatsEffectTarget* VatsEffectTarget_ctor(void* storage, NiAVObject* object);

// src: PC_PDB_2019 0x1401e83e0
struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    explicit BSTSmartPointer(T* object) : object(object)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
    }

    void Release()
    {
        T* target = object;
        if (target && _InterlockedDecrement(&target->refCount) == 0) {
            target->~T();
            MemoryManager::GetSingleton()->Deallocate(target, false);
        }
    }

    T* operator->() const { return object; }

private:
    T* object;
};

// src: PC_PDB_2019 0x1401e83e0
class VatsEffectControl {
public:
    static void ClearTargets();
    static void Disable(bool);
    static void Enable(bool, bool);
    static void AddTarget(const BSTSmartPointer<VatsEffectTarget>&);
};

// src: PC_PDB_2019 0x141262e90
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);
};

extern "C" ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

// src: PC_PDB_2019 0x1405195c0
bool Script::VatsTarget(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                        TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                        ScriptLocals* apScriptLocals, float&, unsigned int& auiOffset)
{
    char input[512];
    input[0] = '\0';
    if (apParameters && !ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
                                         apContainer, apScript, apScriptLocals, input))
        return false;

    if (strcmp(input, "disable") == 0) {
        VatsEffectControl::ClearTargets();
        VatsEffectControl::Disable(true);
        return true;
    }

    if (apRefObject) {
        NiAVObject* object = apRefObject->Get3D();
        if (object) {
            // src: reasoned from the target allocator's object size.
            const size_t targetSize = 0xa8;
            if (strcmp(input, "on") == 0 ||
                strcmp(input, "") == 0) {
                void* storage = AllocateDefaultAlignedBytes(targetSize);
                BSTSmartPointer<VatsEffectTarget> sptarget(
                    storage ? VatsEffectTarget_ctor(storage, object) : nullptr);
                VatsEffectControl::AddTarget(sptarget);
                VatsEffectControl::Enable(true, false);
                sptarget.Release();
            } else if (strcmp(input, "off") == 0) {
                VatsEffectControl::Disable(true);
                return true;
            } else if (isdigit(static_cast<unsigned char>(input[0]))) {
                VatsEffectControl::ClearTargets();
                void* storage = AllocateDefaultAlignedBytes(targetSize);
                BSTSmartPointer<VatsEffectTarget> sptarget(
                    storage ? VatsEffectTarget_ctor(storage, object) : nullptr);
                char* separator = strchr(input, '.');
                if (separator) {
                    *separator = '\n';
                    unsigned int segment = static_cast<unsigned int>(atoi(input));
                    unsigned int subsegment = static_cast<unsigned int>(atoi(separator + 1));
                    sptarget->HighlightPart(segment, subsegment);
                    BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Highlighting segment %u, subsegment %u.", segment,
                                           subsegment);
                } else {
                    unsigned int segment = static_cast<unsigned int>(atoi(input));
                    sptarget->HighlightPart(segment);
                    BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Highlighting segment %u.", segment);
                }
                VatsEffectControl::AddTarget(sptarget);
                VatsEffectControl::Enable(true, false);
                sptarget.Release();
            } else {
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Unknown vats target command.");
            }
        } else {
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Could not get 3D.");
        }
    } else {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Pick a ref first.");
    }
    return true;
}
}   // namespace ns_Script_VatsTarget

// @f4 0x1405198e0
namespace ns_Script_ToggleAO {
// Console command that controls screen-space ambient occlusion: "on", "off", "default",
// "debug", "blur" or a lighting strength, followed by optional radius and blur sigma.
// Prints the current settings when the effect is active.

struct ScriptParameter;
struct ScriptData;
struct ObjectReference;
struct Script;
struct ScriptLocals;
struct ConsoleLog;

struct AmbientOcclusionShader {
    virtual void EffectOperation0();
    virtual void EffectOperation1();
    virtual void EffectOperation2();
    virtual void EffectOperation3();
    virtual void EffectOperation4();
    virtual void EffectOperation5();
    virtual void EffectOperation6();
    virtual void EffectOperation7();
    virtual bool IsActive();
    bool enabled;   // 08
};

struct ShaderState {
    uint8_t effectSlots[0x228];
    AmbientOcclusionShader* ambientOcclusion;   // 228
};

struct ShaderManager {
    void* vtable;          // 00
    void* renderer;        // 08
    void* shaderTable;     // 10
    ShaderState* state;   // 18
};

extern ShaderManager* ImageSpaceManager_pInstance;
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern const char str_ao_ambient_occlusion_settings_ao_on_off[];   // usage text

extern bool ImageSpaceEffectAmbientOcclusion_bBlurEnabled;    // blur pass enabled
extern float fAOLightingStrength_uValue_str;   // default lighting strength
extern float fAORadius_uValue_str;   // default radius
extern float fAOBlurSigma_uValue_str;   // default blur sigma
extern float ImageSpaceEffectAmbientOcclusion_fLightingStrength;   // lighting strength
extern float ImageSpaceEffectAmbientOcclusion_fRadius;   // radius
extern float ImageSpaceEffectAmbientOcclusion_fBlurSigma;   // blur sigma

bool Script_ParseParameters(const ScriptParameter* parameters, const ScriptData* data, uint32_t* offset, ObjectReference* object,
                   ObjectReference* container, Script* script, ScriptLocals* locals, ...);
bool Interface3D_Renderer_Offscreen_QDebugMode();
void Interface3D_Renderer_Offscreen_SetDebugMode(bool enable, int32_t unused, int32_t channel);
void ConsoleLog_PrintLine(ConsoleLog* log, const char* format, ...);
bool ImageSpaceEffectAmbientOcclusion_SetBlurSigma(float sigma);

bool Script_ToggleAO(const ScriptParameter* parameters, const ScriptData* data, ObjectReference* object,
                   ObjectReference* container, Script* script, ScriptLocals* locals, double* result, uint32_t* offset)
{
    char mode[512];
    char radius[512];
    char sigma[512];
    char strength[512];
    sigma[0] = 0;
    radius[0] = 0;
    strength[0] = 0;
    mode[0] = 0;
    if (parameters && !Script_ParseParameters(parameters, data, offset, object, container, script, locals, mode, strength, radius, sigma))
        return false;

    AmbientOcclusionShader* shader = ImageSpaceManager_pInstance->state->ambientOcclusion;
    if (strcmp(mode, "") == 0) {
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_ao_ambient_occlusion_settings_ao_on_off);
    } else {
        if (strcmp(mode, "on") == 0) {
            shader->enabled = true;
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "SSAO is now ON.");
        } else if (strcmp(mode, "off") == 0) {
            shader->enabled = false;
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "SSAO is now OFF.");
        } else if (strcmp(mode, "default") == 0) {
            ImageSpaceEffectAmbientOcclusion_fLightingStrength = fAOLightingStrength_uValue_str;
            ImageSpaceEffectAmbientOcclusion_fRadius = fAORadius_uValue_str;
            ImageSpaceEffectAmbientOcclusion_SetBlurSigma(fAOBlurSigma_uValue_str);
        } else if (strcmp(mode, "debug") == 0) {
            Interface3D_Renderer_Offscreen_SetDebugMode(!Interface3D_Renderer_Offscreen_QDebugMode(), 0, 0x25);
        } else if (strcmp(mode, "blur") == 0) {
            ImageSpaceEffectAmbientOcclusion_bBlurEnabled = !ImageSpaceEffectAmbientOcclusion_bBlurEnabled;
        } else {
            ImageSpaceEffectAmbientOcclusion_fLightingStrength = static_cast<float>(atof(mode));
        }
        if (strcmp(radius, "") != 0)
            ImageSpaceEffectAmbientOcclusion_fRadius = static_cast<float>(atof(radius));
        if (strcmp(sigma, "") != 0) {
            float value = static_cast<float>(atof(sigma));
            if (!ImageSpaceEffectAmbientOcclusion_SetBlurSigma(value))
                ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "Blur sigma of %f is too high; reverting to %f.", value, ImageSpaceEffectAmbientOcclusion_fBlurSigma);
        }
    }
    if (shader->IsActive())
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "Lighting Strength = %f, Radius = %f, Sigma = %f", ImageSpaceEffectAmbientOcclusion_fLightingStrength, ImageSpaceEffectAmbientOcclusion_fRadius, ImageSpaceEffectAmbientOcclusion_fBlurSigma);
    return true;
}
}   // namespace ns_Script_ToggleAO

// @f4 0x140519c30
namespace ns_Script_ToggleSAO {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;

class ConsoleLog {
public:
    void PrintLine(const char* apFormat, ...);
};

class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset,
                                TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                ScriptLocals* apScriptLocals, ...);
    static bool ToggleSAO(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
                          TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue,
                          unsigned int& auiOffset);
};

class ImageSpaceEffect {
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual bool IsActive();

    bool bActive;
};

class ImageSpaceEffectScalableAmbientObscuranceCS : public ImageSpaceEffect {
public:
    void ToggleSAO();
    void ActivateDownsample2X();
    void ActivateFullResolution();
};

class ImageSpaceManager {
public:
    unsigned char Pad00[0x18];
    ImageSpaceEffect** ppEffects;
};

namespace Interface3D {
class Renderer {
public:
    static bool Offscreen_QDebugMode();
    static void Offscreen_SetDebugMode(bool abEnable, bool abSecondary, unsigned int auiMode);
};
}

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern ImageSpaceManager* ImageSpaceManager_pInstance;
extern bool ImageSpaceEffectScalableAmbientObscuranceCS_UseAsync;
extern bool ImageSpaceEffectScalableAmbientObscuranceCS_IsDownscaled;
extern float ImageSpaceEffectScalableAmbientObscurance_fRadius;
extern float ImageSpaceEffectScalableAmbientObscurance_fBias;
extern float ImageSpaceEffectScalableAmbientObscurance_fIntensity;

// src: PC_PDB_2019 0x140519c30
bool Script::ToggleSAO(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
                       TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue,
                       unsigned int& auiOffset)
{
    char param1[512];
    char input[512];
    char param0[512];
    char param2[512];
    param0[0] = param1[0] = param2[0] = input[0] = '\0';
    if (apParameters && !ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript,
                                         apScriptLocals, param0, param1, param2, input))
        return false;

    ImageSpaceManager* pManager = ImageSpaceManager_pInstance;
    ImageSpaceEffect* pSAO = pManager->ppEffects[70];
    ImageSpaceEffectScalableAmbientObscuranceCS* pSAOCS =
        static_cast<ImageSpaceEffectScalableAmbientObscuranceCS*>(pManager->ppEffects[71]);
    if (!strcmp(param0, "")) {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("\nsao - Scalable ambient obscurance settings\nsao [on | off]\nsao default\nsao z\nsao raw\nsao final\nsao [Radius] [Bias] [Intensity]");
    } else {
        if (!strcmp(param0, "on")) {
            pSAOCS->ToggleSAO();
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("SAO CS is now ON.");
        } else if (!strcmp(param0, "off")) {
            pSAO->bActive = false;
            pSAOCS->ToggleSAO();
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("SAO is now OFF.");
        } else if (!strcmp(param0, "async")) {
            ImageSpaceEffectScalableAmbientObscuranceCS_UseAsync = !ImageSpaceEffectScalableAmbientObscuranceCS_UseAsync;
            if (ImageSpaceEffectScalableAmbientObscuranceCS_UseAsync)
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("SSAO is now async.");
            else
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("SSAO is now direct");
        } else if (!strcmp(param0, "cs")) {
            bool bActive = pSAOCS->IsActive();
            pSAO->bActive = bActive;
            pSAOCS->bActive = !bActive;
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("SAO CS is now %s.", bActive ? "off" : "on");
        } else if (!strcmp(param0, "z")) {
            Interface3D::Renderer::Offscreen_SetDebugMode(!Interface3D::Renderer::Offscreen_QDebugMode(), false, 0x28);
        } else if (!strcmp(param0, "z1")) {
            Interface3D::Renderer::Offscreen_SetDebugMode(!Interface3D::Renderer::Offscreen_QDebugMode(), false, 0x2a);
        } else if (!strcmp(param0, "z2")) {
            Interface3D::Renderer::Offscreen_SetDebugMode(!Interface3D::Renderer::Offscreen_QDebugMode(), false, 0x2b);
        } else if (!strcmp(param0, "z3")) {
            Interface3D::Renderer::Offscreen_SetDebugMode(!Interface3D::Renderer::Offscreen_QDebugMode(), false, 0x2c);
        } else if (!strcmp(param0, "raw")) {
            if (!ImageSpaceEffectScalableAmbientObscuranceCS_IsDownscaled)
                Interface3D::Renderer::Offscreen_SetDebugMode(!Interface3D::Renderer::Offscreen_QDebugMode(), false, 0x34);
            else
                Interface3D::Renderer::Offscreen_SetDebugMode(!Interface3D::Renderer::Offscreen_QDebugMode(), false, 0x37);
        } else if (!strcmp(param0, "final")) {
            if (!ImageSpaceEffectScalableAmbientObscuranceCS_IsDownscaled)
                Interface3D::Renderer::Offscreen_SetDebugMode(!Interface3D::Renderer::Offscreen_QDebugMode(), false, 0x25);
            else
                Interface3D::Renderer::Offscreen_SetDebugMode(!Interface3D::Renderer::Offscreen_QDebugMode(), false, 0x27);
        } else if (!strcmp(param0, "downscaled")) {
            ImageSpaceEffectScalableAmbientObscuranceCS_IsDownscaled = !ImageSpaceEffectScalableAmbientObscuranceCS_IsDownscaled;
            if (ImageSpaceEffectScalableAmbientObscuranceCS_IsDownscaled) {
                static_cast<ImageSpaceEffectScalableAmbientObscuranceCS*>(pManager->ppEffects[71])->ActivateDownsample2X();
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Downscale on");
            } else {
                static_cast<ImageSpaceEffectScalableAmbientObscuranceCS*>(pManager->ppEffects[71])->ActivateFullResolution();
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Downscale off");
            }
        } else if (!strcmp(param0, "intensity") && strcmp(param1, "")) {
            ImageSpaceEffectScalableAmbientObscurance_fIntensity = (float)atof(param2);
        } else {
            ImageSpaceEffectScalableAmbientObscurance_fRadius = (float)atof(param0);
        }
        if (strcmp(param1, ""))
            ImageSpaceEffectScalableAmbientObscurance_fBias = (float)atof(param1);
        if (strcmp(param2, ""))
            ImageSpaceEffectScalableAmbientObscurance_fIntensity = (float)atof(param2);
    }
    if (pSAO->IsActive())
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("SAO activated.\n Radius = %f, Bias = %f, Intensity = %f", ImageSpaceEffectScalableAmbientObscurance_fRadius, ImageSpaceEffectScalableAmbientObscurance_fBias, ImageSpaceEffectScalableAmbientObscurance_fIntensity);
    return true;
}
}   // namespace ns_Script_ToggleSAO

// @f4 0x14051a1b0
namespace ns_Script_ToggleMB {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The FXAA effect's settings; only its on/off switch is used here.
struct FXAAEffect {
    uint64_t unk00;
    bool enabled;  // 08
};

// The renderer's effect table; the FXAA effect sits at +0x88.
struct RenderEffects {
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
    FXAAEffect* fxaa;  // 88
};

// The part of the image-space manager this command touches.
struct ImageSpaceRenderer {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    RenderEffects* effects;  // 18
};

extern ImageSpaceRenderer* ImageSpaceManager_pInstance;  // the image-space manager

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

extern float ImageSpaceEffectMotionBlur_fThreshold;  // the motion blur threshold

// src: STRING "ToggleMotionBlur" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Turns motion blur (the switch of the effect at +0x50 of the image-space manager's effect table) on or off, or sets
// its threshold; without an argument prints the usage.
bool Cmd_ToggleMotionBlur_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                  TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                  ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char option[512];
    char value[512];
    char extra1[512];
    char extra2[512];
    extra2[0] = 0;
    extra1[0] = 0;
    value[0] = 0;
    option[0] = 0;
    if (parameters && !Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals,
                                     option, value, extra1, extra2)) {
        return false;
    }
    FXAAEffect* motionBlur = reinterpret_cast<FXAAEffect*>(ImageSpaceManager_pInstance->effects->unk50);
    if (!_stricmp(option, "")) {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("\nmb - Motion blur settings:\nmb [on | off]\n");
        return true;
    }
    if (!_stricmp(option, "on")) {
        motionBlur->enabled = true;
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Motion blur is now ON.");
        return true;
    }
    if (!_stricmp(option, "off")) {
        motionBlur->enabled = false;
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Motion blur is now OFF.");
        return true;
    }
    if (!_stricmp(option, "Threshold")) {
        const float threshold = static_cast<float>(atof(value));
        ImageSpaceEffectMotionBlur_fThreshold = threshold;
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Threshold: %f.", threshold);
    }
    return true;
}
}   // namespace ns_Script_ToggleMB

// @f4 0x14051a380
namespace ns_Script_ToggleSSR {
extern bool BSShaderManager_St_ScreenSpaceReflectionsEnabled;
extern bool bScreenSpaceReflections_uValue_str;
extern unsigned char bScreenSpaceReflections;
extern void* ImageSpaceManager_pInstance;
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern const char str_ON[];
extern const char str_OFF[];
extern void SettingHandlerMap_SettingUpdated(void* setting);
extern void BSShaderManager_ClearAllRenderPasses();
extern void ConsoleLog_PrintLine(void* console, const char* format, ...);
// src: executable string Screen Space Reflections are %s identifies the console toggle.
bool ToggleScreenSpaceReflections()
{
    BSShaderManager_St_ScreenSpaceReflectionsEnabled = !BSShaderManager_St_ScreenSpaceReflectionsEnabled;
    if (!bScreenSpaceReflections_uValue_str && BSShaderManager_St_ScreenSpaceReflectionsEnabled) {
        bScreenSpaceReflections_uValue_str = true;
        SettingHandlerMap_SettingUpdated(&bScreenSpaceReflections);
    }
    char* renderer = *reinterpret_cast<char**>(static_cast<char*>(ImageSpaceManager_pInstance) + 0x18);
    char* effect = *reinterpret_cast<char**>(renderer + 0x238);
    if (effect) {
        *(effect + 0x120) = BSShaderManager_St_ScreenSpaceReflectionsEnabled;
        int enabled = BSShaderManager_St_ScreenSpaceReflectionsEnabled || *(effect + 0x121) ? 1 : 0;
        *(effect + 8) = static_cast<char>(enabled);
    }
    BSShaderManager_ClearAllRenderPasses();
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "Screen Space Reflections are %s",
        BSShaderManager_St_ScreenSpaceReflectionsEnabled ? str_ON : str_OFF);
    return true;
}
}   // namespace ns_Script_ToggleSSR

// @f4 0x14051a440
namespace ns_Script_ToggleSSSSS {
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

extern bool BSShaderManager_St_ScreenSpaceSubsurfaceScatteringEnabled;  // whether screen-space subsurface scattering is enabled

void BSShaderManager_ClearAllRenderPasses();  // applies the subsurface scattering state to the renderer

// src: STRING "ToggleScreenSpaceSubsurfaceScattering" (short name "TSSS"), opcode 0x131; this is the command's
// execute function.
// Turns screen-space subsurface scattering on or off, applies it and reports it on the console.
bool Script_ToggleSSSSS(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    BSShaderManager_St_ScreenSpaceSubsurfaceScatteringEnabled = !BSShaderManager_St_ScreenSpaceSubsurfaceScatteringEnabled;
    BSShaderManager_ClearAllRenderPasses();
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Screen Space Subsurface Scattering is %s", BSShaderManager_St_ScreenSpaceSubsurfaceScatteringEnabled ? "ON" : "OFF");
    return true;
}
}   // namespace ns_Script_ToggleSSSSS

// @f4 0x14051a490
namespace ns_Script_ToggleFXAA {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The FXAA effect's settings; only its on/off switch is used here.
struct FXAAEffect {
    uint64_t unk00;
    bool enabled;  // 08
};

// The renderer's effect table; the FXAA effect sits at +0x88.
struct RenderEffects {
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
    FXAAEffect* fxaa;  // 88
};

// The part of the image-space manager this command touches.
struct ImageSpaceRenderer {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    RenderEffects* effects;  // 18
};

extern ImageSpaceRenderer* ImageSpaceManager_pInstance;  // the image-space manager

// The in-game console's message log.
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "ToggleFXAA" (short name "FXAA"), opcode 0x132; this is the command's execute function, named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Turns FXAA on or off according to its first argument ("on" or "off") and reports the change on the console.
bool Cmd_ToggleFXAA_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                            TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                            uint32_t& offset)
{
    char fourth[512];
    char third[512];
    char second[512];
    char first[512];
    fourth[0] = 0;
    third[0] = 0;
    second[0] = 0;
    first[0] = 0;
    if (parameters &&
        !Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, first, second,
                       third, fourth)) {
        return false;
    }
    FXAAEffect* fxaa = ImageSpaceManager_pInstance->effects->fxaa;
    if (_strnicmp(first, "on", 2) == 0) {
        fxaa->enabled = true;
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("FXAA is now ON.");
    } else if (_strnicmp(first, "off", 3) == 0) {
        fxaa->enabled = false;
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("FXAA is now OFF.");
    }
    return true;
}
}   // namespace ns_Script_ToggleFXAA

// @f4 0x14051a5c0
namespace ns_Script_ToggleTAA {
struct Console {
    void ConsoleLog_PrintLine(const char* format, ...);
};
extern Console* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern bool Script_ParseParameters(void* params, void* data, unsigned* offset, void* subject,
                          void* containingRef, void* script, void* locals, ...);

struct TemporalSetting {
    const char* name;
    const char* alias;
    float* value;
};
extern const TemporalSetting fp_TESScriptFunctions_Console[5];
extern int BSGraphics_gState_TaaState;

bool Script_ToggleTAA(void* params, void* data, void* subject, void* containingRef,
                   void* script, void* locals, double* result, unsigned* offset)
{
    char command[512], second[512], third[512], fourth[512];
    command[0] = second[0] = third[0] = fourth[0] = 0;
    if (params && !Script_ParseParameters(params, data, offset, subject, containingRef, script, locals,
                                 command, second, third, fourth))
        return false;

    if (!strcmp(command, "")) {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Temporal Anti Aliasing is %s .", BSGraphics_gState_TaaState == 1 ? "ON" : "OFF");
        for (int i = 0; i < 5; ++i) {
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("%s (%s) = %f", fp_TESScriptFunctions_Console[i].name, fp_TESScriptFunctions_Console[i].alias, *fp_TESScriptFunctions_Console[i].value);
        }
    } else if (!_strnicmp(command, "on", 2)) {
        BSGraphics_gState_TaaState = 1;
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Temporal Anti Aliasing is now NEW.");
    } else if (!_strnicmp(command, "off", 3)) {
        BSGraphics_gState_TaaState = 0;
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Temporal Anti Aliasing is now OFF.");
    } else {
        for (int i = 0; i < 5; ++i) {
            if (!_stricmp(command, fp_TESScriptFunctions_Console[i].alias)) {
                    *fp_TESScriptFunctions_Console[i].value = static_cast<float>(atof(second));
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("SET %s (%s) = %f", fp_TESScriptFunctions_Console[i].name, fp_TESScriptFunctions_Console[i].alias, *fp_TESScriptFunctions_Console[i].value);
                break;
            }
        }
    }
    return true;
}
}   // namespace ns_Script_ToggleTAA

// @f4 0x14051a830
namespace ns_Script_ToggleHDRCS {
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

// A boolean render setting: slot 8 (vtable offset 0x40) reads it, the byte at +8 holds it.
class RenderBoolSettingVirtuals8 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual bool GetValue();  // 8

    bool value;  // 08
};

// The FXAA effect's settings; only its on/off switch is used here.
struct FXAAEffect {
    uint64_t unk00;
    bool enabled;  // 08
};

// The renderer's effect table; the FXAA effect sits at +0x88.
struct RenderEffects {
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
    FXAAEffect* fxaa;  // 88
};

// The part of the image-space manager this command touches.
struct ImageSpaceRenderer {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    RenderEffects* effects;  // 18
};

extern ImageSpaceRenderer* ImageSpaceManager_pInstance;  // the image-space manager

// src: STRING "ToggleHDRCS" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Without an argument reports whether HDR in the compute shader is on; "on" or "off" (any case) switches between the compute
// shader (effect +0x20) and pixel shader (effect +0x18) HDR settings.
bool Cmd_ToggleHDRCS_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                             TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                             ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char option[512];
    char extra1[512];
    char extra2[512];
    char extra3[512];
    extra3[0] = 0;
    extra2[0] = 0;
    extra1[0] = 0;
    option[0] = 0;
    if (parameters && !Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals,
                                     option, extra1, extra2, extra3)) {
        return false;
    }
    if (!strcmp(option, "")) {
        RenderBoolSettingVirtuals8* computeShaderHDR = reinterpret_cast<RenderBoolSettingVirtuals8*>(ImageSpaceManager_pInstance->effects->unk20);
        ConsoleLog* console = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
        console->ConsoleLog_PrintLine("HDR in CS %s .\n", computeShaderHDR->GetValue() ? "on" : "off");
    }
    if (!_strnicmp(option, "on", 2)) {
        reinterpret_cast<RenderBoolSettingVirtuals8*>(ImageSpaceManager_pInstance->effects->unk20)->value = true;
        reinterpret_cast<RenderBoolSettingVirtuals8*>(ImageSpaceManager_pInstance->effects->unk18)->value = false;
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("HDR in CS is now ON (HDR PS in OFF).");
    } else if (!_strnicmp(option, "off", 3)) {
        reinterpret_cast<RenderBoolSettingVirtuals8*>(ImageSpaceManager_pInstance->effects->unk20)->value = false;
        reinterpret_cast<RenderBoolSettingVirtuals8*>(ImageSpaceManager_pInstance->effects->unk18)->value = true;
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("HDR in CS is now OFF (HDR PS in ON).");
    }
    return true;
}
}   // namespace ns_Script_ToggleHDRCS

// @f4 0x14051a9e0
namespace ns_Script_ViewGBuffer {
extern const char str_mv[3]; // mv
extern const char str_ao[3]; // ao

struct Console {
    void ConsoleLog_PrintLine(const char* format, ...);
};
extern Console* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern bool Script_ParseParameters(void* params, void* data, unsigned* offset, void* subject,
                          void* containingRef, void* script, void* locals, ...);
extern bool Interface3D_Renderer_Offscreen_QDebugMode();
extern void Interface3D_Renderer_Offscreen_SetDebugMode(bool enabled, unsigned view, unsigned texture);

// src: STRING "ViewGBuffer" command descriptor
bool Cmd_ViewGBuffer_Execute(void* params, void* data, void* subject, void* containingRef,
                   void* script, void* locals, double* result, unsigned* offset)
{
    char texture[512], second[512], third[512], fourth[512];
    texture[0] = second[0] = third[0] = fourth[0] = 0;
    if (params && !Script_ParseParameters(params, data, offset, subject, containingRef, script, locals,
                                 texture, second, third, fourth))
        return false;

    if (!strcmp(texture, "")) {
        if (Interface3D_Renderer_Offscreen_QDebugMode()) {
            Interface3D_Renderer_Offscreen_SetDebugMode(false, 0, 0);
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("\nGbuffer mode disabled");
        } else {
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("\nView GBuffer textures\ngbuffer albedo \ngbuffer normal\ngbuffer ambient \ngbuffer emit \ngbuffer mv(Motion Vectors)");
        }
    } else if (!strcmp(texture, "albedo")) {
        Interface3D_Renderer_Offscreen_SetDebugMode(!Interface3D_Renderer_Offscreen_QDebugMode(), 0, 26);
    } else if (!strcmp(texture, "normal")) {
        Interface3D_Renderer_Offscreen_SetDebugMode(!Interface3D_Renderer_Offscreen_QDebugMode(), 0, 27);
    } else if (!strcmp(texture, "envmap")) {
        Interface3D_Renderer_Offscreen_SetDebugMode(!Interface3D_Renderer_Offscreen_QDebugMode(), 0, 29);
    } else if (!strcmp(texture, "ambient")) {
        Interface3D_Renderer_Offscreen_SetDebugMode(!Interface3D_Renderer_Offscreen_QDebugMode(), 0, 30);
    } else if (!strcmp(texture, "emit")) {
        Interface3D_Renderer_Offscreen_SetDebugMode(!Interface3D_Renderer_Offscreen_QDebugMode(), 0, 31);
    } else if (texture[0] == str_mv[0] && texture[1] == str_mv[1] &&
               texture[2] == str_mv[2]) {
        Interface3D_Renderer_Offscreen_SetDebugMode(!Interface3D_Renderer_Offscreen_QDebugMode(), 0, 32);
    } else if (!strcmp(texture, "ldepth")) {
        Interface3D_Renderer_Offscreen_SetDebugMode(!Interface3D_Renderer_Offscreen_QDebugMode(), 0, 41);
    } else if (!strcmp(texture, "ssrnphit")) {
        Interface3D_Renderer_Offscreen_SetDebugMode(!Interface3D_Renderer_Offscreen_QDebugMode(), 0, 4);
    } else if (!strcmp(texture, "ssrcolor")) {
        Interface3D_Renderer_Offscreen_SetDebugMode(!Interface3D_Renderer_Offscreen_QDebugMode(), 0, 5);
    } else if (!strcmp(texture, "ssrblur")) {
        Interface3D_Renderer_Offscreen_SetDebugMode(!Interface3D_Renderer_Offscreen_QDebugMode(), 0, 7);
    } else if (!strcmp(texture, "ssrdepth")) {
        Interface3D_Renderer_Offscreen_SetDebugMode(!Interface3D_Renderer_Offscreen_QDebugMode(), 0, 8);
    } else if (!strcmp(texture, "diff")) {
        Interface3D_Renderer_Offscreen_SetDebugMode(!Interface3D_Renderer_Offscreen_QDebugMode(), 0, 33);
    } else if (!strcmp(texture, "spec")) {
        Interface3D_Renderer_Offscreen_SetDebugMode(!Interface3D_Renderer_Offscreen_QDebugMode(), 0, 34);
    } else if (!strcmp(texture, "tilediff")) {
        Interface3D_Renderer_Offscreen_SetDebugMode(!Interface3D_Renderer_Offscreen_QDebugMode(), 0, 35);
    } else if (!strcmp(texture, "tilespec")) {
        Interface3D_Renderer_Offscreen_SetDebugMode(!Interface3D_Renderer_Offscreen_QDebugMode(), 0, 36);
    } else if (texture[0] == str_ao[0] && texture[1] == str_ao[1] &&
               texture[2] == str_ao[2]) {
        Interface3D_Renderer_Offscreen_SetDebugMode(!Interface3D_Renderer_Offscreen_QDebugMode(), 0, 37);
    } else if (!strcmp(texture, "ao2x")) {
        Interface3D_Renderer_Offscreen_SetDebugMode(!Interface3D_Renderer_Offscreen_QDebugMode(), 0, 39);
    } else if (!strcmp(texture, "clocal")) {
        Interface3D_Renderer_Offscreen_SetDebugMode(!Interface3D_Renderer_Offscreen_QDebugMode(), 0, 20);
    } else if (!strcmp(texture, "fogofwar")) {
        Interface3D_Renderer_Offscreen_SetDebugMode(!Interface3D_Renderer_Offscreen_QDebugMode(), 0, 22);
    } else if (!strcmp(texture, "cfogofwar")) {
        Interface3D_Renderer_Offscreen_SetDebugMode(!Interface3D_Renderer_Offscreen_QDebugMode(), 0, 23);
    } else if (!strcmp(texture, "clocalnorm")) {
        Interface3D_Renderer_Offscreen_SetDebugMode(!Interface3D_Renderer_Offscreen_QDebugMode(), 0, 21);
    } else if (!strcmp(texture, "local")) {
        Interface3D_Renderer_Offscreen_SetDebugMode(!Interface3D_Renderer_Offscreen_QDebugMode(), 0, 19);
    } else if (!strcmp(texture, "taa")) {
        Interface3D_Renderer_Offscreen_SetDebugMode(!Interface3D_Renderer_Offscreen_QDebugMode(), 0, 58);
    }
    return true;
}
}   // namespace ns_Script_ViewGBuffer

// @f4 0x14051afd0
namespace ns_Script_ToggleCombinedWeapon {
// Always true (a trivial override).
bool Script_ToggleCombinedWeapon()
{
    return true;
}
}   // namespace ns_Script_ToggleCombinedWeapon

// @f4 0x14051afe0
namespace ns_Script_ToggleMeshCombinerGPU {
// Always true (a trivial override).
bool Script_ToggleMeshCombinerGPU()
{
    return true;
}
}   // namespace ns_Script_ToggleMeshCombinerGPU

// @f4 0x14051aff0
namespace ns_Script_ToggleWeaponCombination {
// Always true (a trivial override).
bool Script_ToggleWeaponCombination()
{
    return true;
}
}   // namespace ns_Script_ToggleWeaponCombination

// @f4 0x14051b000
namespace ns_Script_ToggleWeaponCombinationBounds {
// Always true (a trivial override).
bool Script_ToggleWeaponCombinationBounds()
{
    return true;
}
}   // namespace ns_Script_ToggleWeaponCombinationBounds

// @f4 0x14051b010
namespace ns_Script_SetThreadsMeshCombiner {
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

extern uint32_t BSMeshCombinerComputeShader_Threads2ExponentS;  // exponent of the mesh combiner's threads-per-group count

void BSMeshCombinerComputeShader_SetThreadsPerGroup(int32_t exponent);  // sets the exponent

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetThreadsNumMeshCombiner" (short name "trdmc"), opcode 0x13a; this is the command's execute function,
// named the way the modding community names command handlers (Cmd_<command>_Execute).
// Sets the mesh combiner's threads-per-group exponent (positive values only) and reports the resulting count.
bool Cmd_SetThreadsNumMeshCombiner_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                           TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                           ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t exponent = 0;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &exponent)) {
        return false;
    }
    const char* message;
    if (exponent > 0) {
        BSMeshCombinerComputeShader_SetThreadsPerGroup(exponent);
        message = "\n Threads/group number is now %u";
    } else {
        message = "\n Threads/group number exponent must be a positive value. Threads/group number is still %u";
    }
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine(message, 1u << BSMeshCombinerComputeShader_Threads2ExponentS);
    return true;
}
}   // namespace ns_Script_SetThreadsMeshCombiner

// @f4 0x14051b0b0
namespace ns_Script_CombineObject {
// Always true (a trivial override).
bool Script_CombineObject()
{
    return true;
}
}   // namespace ns_Script_CombineObject

// @f4 0x14051b0c0
namespace ns_Script_ToggleHandsCulled {
// Always true (a trivial override).
bool Script_ToggleHandsCulled()
{
    return true;
}
}   // namespace ns_Script_ToggleHandsCulled

// @f4 0x14051b0d0
namespace ns_Script_ToggleBokeh {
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

// One INI setting: its value and its "name:section" key.
class Setting {
public:
    virtual ~Setting();

    union Value {
        bool b;
        float f;
        int32_t i;
        uint32_t u;
        const char* s;
    };
    Value value;       // 08
    const char* name;  // 10
};

extern Setting bScreenSpaceBokeh;  // "bScreenSpaceBokeh:ImageSpace"

void SettingHandlerMap_SettingUpdated(Setting* changed);  // called after an image-space setting changes

// src: STRING "ToggleBokehDof" (short name "BOK"), opcode 0x13d; this is the command's execute function.
// Flips the screen-space bokeh depth-of-field setting, applies it and reports it on the console.
bool Script_ToggleBokeh(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    bScreenSpaceBokeh.value.b = !bScreenSpaceBokeh.value.b;
    SettingHandlerMap_SettingUpdated(&bScreenSpaceBokeh);
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Bokeh Depth Of Field is %s", bScreenSpaceBokeh.value.b ? "ON" : "OFF");
    return true;
}
}   // namespace ns_Script_ToggleBokeh

// @f4 0x14051b130
namespace ns_Script_ToggleLensFlare {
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

// One INI setting: its value and its "name:section" key.
class Setting {
public:
    virtual ~Setting();

    union Value {
        bool b;
        float f;
        int32_t i;
        uint32_t u;
        const char* s;
    };
    Value value;       // 08
    const char* name;  // 10
};

extern Setting bLensFlare;  // "bLensFlare:ImageSpace"

void SettingHandlerMap_SettingUpdated(Setting* changed);  // called after an image-space setting changes

// src: STRING "ToggleLensFlare" (short name "LF"), opcode 0x13e; this is the command's execute function.
// Flips the lens flare setting, applies it and reports it on the console.
bool Script_ToggleLensFlare(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    bLensFlare.value.b = !bLensFlare.value.b;
    SettingHandlerMap_SettingUpdated(&bLensFlare);
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Lens Flare is %s", bLensFlare.value.b ? "ON" : "OFF");
    return true;
}
}   // namespace ns_Script_ToggleLensFlare

// @f4 0x14051b190
namespace ns_Script_SetSSRIntensity {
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

// One INI setting: its value and its "name:section" key.
class Setting {
public:
    virtual ~Setting();

    union Value {
        bool b;
        float f;
        int32_t i;
        uint32_t u;
        const char* s;
    };
    Value value;       // 08
    const char* name;  // 10
};

extern Setting fSSLRIntensity;  // "fSSLRIntensity:SSLR"

void SettingHandlerMap_SettingUpdated(Setting* changed);  // called after an image-space setting changes

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetSSRIntensity" (short name "ssri", help "Set overall intensity of Screen Space Reflections :
// default 1.0"), opcode 0x2cc; this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Sets fSSLRIntensity:SSLR to its float argument, applies it and reports the new value on the console.
bool Cmd_SetSSRIntensity_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                 TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                 ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    float value = 0.0f;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &value)) {
        return false;
    }
    fSSLRIntensity.value.f = value;
    SettingHandlerMap_SettingUpdated(&fSSLRIntensity);
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Setting SSR Intensity to %0.4f", value);
    return true;
}
}   // namespace ns_Script_SetSSRIntensity

// @f4 0x14051b230
namespace ns_Script_SetSSRBlendingPower {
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

// One INI setting: its value and its "name:section" key.
class Setting {
public:
    virtual ~Setting();

    union Value {
        bool b;
        float f;
        int32_t i;
        uint32_t u;
        const char* s;
    };
    Value value;       // 08
    const char* name;  // 10
};

extern Setting fSSLRBlendingPower;  // "fSSLRBlendingPower:SSLR"

void SettingHandlerMap_SettingUpdated(Setting* changed);  // called after an image-space setting changes

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetSSRBlendingPower" (short name "ssrbp", help "Set blending power of Screen Space Reflections :
// default 1.0"), opcode 0x2cd; this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Sets fSSLRBlendingPower:SSLR to its float argument, applies it and reports the new value on the console.
bool Cmd_SetSSRBlendingPower_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                     TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                     ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    float value = 0.0f;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &value)) {
        return false;
    }
    fSSLRBlendingPower.value.f = value;
    SettingHandlerMap_SettingUpdated(&fSSLRBlendingPower);
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Setting SSR Blending Power to %0.4f", value);
    return true;
}
}   // namespace ns_Script_SetSSRBlendingPower

// @f4 0x14051b2d0
namespace ns_Script_SetSSRAngleThreshold {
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

// One INI setting: its value and its "name:section" key.
class Setting {
public:
    virtual ~Setting();

    union Value {
        bool b;
        float f;
        int32_t i;
        uint32_t u;
        const char* s;
    };
    Value value;       // 08
    const char* name;  // 10
};

extern Setting fSSLRAngleThreshold;  // "fSSLRAngleThreshold:SSLR"

void SettingHandlerMap_SettingUpdated(Setting* changed);  // called after an image-space setting changes

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetSSRAngleThreshold" (short name "ssrat", help "Set angle threshold of Screen Space Reflections :
// default 0.2"), opcode 0x2ce; this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Sets fSSLRAngleThreshold:SSLR to its float argument, applies it and reports the new value on the console.
bool Cmd_SetSSRAngleThreshold_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                      TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                      ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    float value = 0.0f;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &value)) {
        return false;
    }
    fSSLRAngleThreshold.value.f = value;
    SettingHandlerMap_SettingUpdated(&fSSLRAngleThreshold);
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Setting SSR Angle Threshold to %0.4f", value);
    return true;
}
}   // namespace ns_Script_SetSSRAngleThreshold

// @f4 0x14051b370
namespace ns_Script_SetSSREdgeFadeFactor {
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

// One INI setting: its value and its "name:section" key.
class Setting {
public:
    virtual ~Setting();

    union Value {
        bool b;
        float f;
        int32_t i;
        uint32_t u;
        const char* s;
    };
    Value value;       // 08
    const char* name;  // 10
};

extern Setting fSSLREdgeFadeFactor;  // "fSSLREdgeFadeFactor:SSLR"

void SettingHandlerMap_SettingUpdated(Setting* changed);  // called after an image-space setting changes

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetSSREdgeFadeFactor" (short name "ssreff", help "Set edge fade factor of Screen Space Reflections :
// default 0.2"), opcode 0x2cf; this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Sets fSSLREdgeFadeFactor:SSLR to its float argument, applies it and reports the new value on the console.
bool Cmd_SetSSREdgeFadeFactor_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                      TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                      ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    float value = 0.0f;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &value)) {
        return false;
    }
    fSSLREdgeFadeFactor.value.f = value;
    SettingHandlerMap_SettingUpdated(&fSSLREdgeFadeFactor);
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Setting SSR Edge Fade Factor to %0.4f", value);
    return true;
}
}   // namespace ns_Script_SetSSREdgeFadeFactor

// @f4 0x14051b410
namespace ns_Script_SetSSRVerticalBlurPower {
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

// One INI setting: its value and its "name:section" key.
class Setting {
public:
    virtual ~Setting();

    union Value {
        bool b;
        float f;
        int32_t i;
        uint32_t u;
        const char* s;
    };
    Value value;       // 08
    const char* name;  // 10
};

extern Setting fSSLRVerticalBlurPower;  // "fSSLRVerticalBlurPower:SSLR"

void SettingHandlerMap_SettingUpdated(Setting* changed);  // called after an image-space setting changes

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetSSRVerticalBlurPower" (short name "ssrvbp", help "Set vertical blur power of Screen Space
// Reflections : default 50"), opcode 0x2d0; this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Sets fSSLRVerticalBlurPower:SSLR to its float argument, applies it and reports the new value on the console.
bool Cmd_SetSSRVerticalBlurPower_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                         TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                         ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    float value = 0.0f;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &value)) {
        return false;
    }
    fSSLRVerticalBlurPower.value.f = value;
    SettingHandlerMap_SettingUpdated(&fSSLRVerticalBlurPower);
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Setting SSR Vertical Blur Power to %f", value);
    return true;
}
}   // namespace ns_Script_SetSSRVerticalBlurPower

// @f4 0x14051b4b0
namespace ns_Script_SetSSRVerticalAlignmentPower {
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

// One INI setting: its value and its "name:section" key.
class Setting {
public:
    virtual ~Setting();

    union Value {
        bool b;
        float f;
        int32_t i;
        uint32_t u;
        const char* s;
    };
    Value value;       // 08
    const char* name;  // 10
};

extern Setting fSSLRVerticalAlignmentPower;  // "fSSLRVerticalAlignmentPower:SSLR"

void SettingHandlerMap_SettingUpdated(Setting* changed);  // called after an image-space setting changes

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetSSRVerticalAlignmentPower" (short name "ssrvap", help "Set vertical alignemnt power of Screen
// Space Reflections : default 2"), opcode 0x2d1; this is the command's execute function, named the way the modding
// community
// names command handlers (Cmd_<command>_Execute).
// Sets fSSLRVerticalAlignmentPower:SSLR to its float argument, applies it and reports the new value on the console.
bool Cmd_SetSSRVerticalAlignmentPower_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                              TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                              ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    float value = 0.0f;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &value)) {
        return false;
    }
    fSSLRVerticalAlignmentPower.value.f = value;
    SettingHandlerMap_SettingUpdated(&fSSLRVerticalAlignmentPower);
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Setting SSR Vertical Alignment Power to %0.4f", value);
    return true;
}
}   // namespace ns_Script_SetSSRVerticalAlignmentPower

// @f4 0x14051b550
namespace ns_Script_SetSSRVerticalStretchingPower {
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

// One INI setting: its value and its "name:section" key.
class Setting {
public:
    virtual ~Setting();

    union Value {
        bool b;
        float f;
        int32_t i;
        uint32_t u;
        const char* s;
    };
    Value value;       // 08
    const char* name;  // 10
};

extern Setting fSSLRVerticalStretchingPower;  // "fSSLRVerticalStretchingPower:SSLR"

void SettingHandlerMap_SettingUpdated(Setting* changed);  // called after an image-space setting changes

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetSSRVerticalStretchingPower" (short name "ssrvsp", help "Set vertical streching power of Screen
// Space Reflections(0.0 ~ 1.0) : default 0"), opcode 0x2d2; this is the command's execute function, named the way
// the modding community
// names command handlers (Cmd_<command>_Execute).
// Sets fSSLRVerticalStretchingPower:SSLR to its float argument, applies it and reports the new value on the console.
bool Cmd_SetSSRVerticalStretchingPower_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                               TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                               ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    float value = 0.0f;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &value)) {
        return false;
    }
    fSSLRVerticalStretchingPower.value.f = value;
    SettingHandlerMap_SettingUpdated(&fSSLRVerticalStretchingPower);
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Setting SSR Vertical Stretching Power to %0.4f", value);
    return true;
}
}   // namespace ns_Script_SetSSRVerticalStretchingPower

// @f4 0x14051b5f0
namespace ns_Script_SetSSRRayStepScale {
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

// One INI setting: its value and its "name:section" key.
class Setting {
public:
    virtual ~Setting();

    union Value {
        bool b;
        float f;
        int32_t i;
        uint32_t u;
        const char* s;
    };
    Value value;       // 08
    const char* name;  // 10
};

extern Setting fSSLRRayStepScale;  // "fSSLRRayStepScale:SSLR"

void SettingHandlerMap_SettingUpdated(Setting* changed);  // called after an image-space setting changes

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetSSRRayStepScale" (short name "ssrrss", help "Set ray step scale of Screen Space Reflections :
// default 8"), opcode 0x2d3; this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Sets fSSLRRayStepScale:SSLR to its float argument, applies it and reports the new value on the console.
bool Cmd_SetSSRRayStepScale_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                    TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                    ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    float value = 0.0f;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &value)) {
        return false;
    }
    fSSLRRayStepScale.value.f = value;
    SettingHandlerMap_SettingUpdated(&fSSLRRayStepScale);
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Setting SSR ray step scale to %0.4f", value);
    return true;
}
}   // namespace ns_Script_SetSSRRayStepScale

// @f4 0x14051b690
namespace ns_Script_ToggleZPrepass {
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

// One INI setting: its value and its "name:section" key.
class Setting {
public:
    virtual ~Setting();

    union Value {
        bool b;
        float f;
        int32_t i;
        uint32_t u;
        const char* s;
    };
    Value value;       // 08
    const char* name;  // 10
};

extern Setting bZPrePass;  // "bZPrePass:Display"

void SettingHandlerMap_SettingUpdated(Setting* changed);  // called after an image-space setting changes
void BSShaderManager_ClearAllRenderPasses();                  // pushes the changed render state to the renderer

// src: STRING "ToggleZPrepass" (short name "zpp", help "Toggle Z Prepass : default false"), opcode 0x2d4; this is the command's execute function.
// Flips the depth prepass setting, applies it and reports it on the console.
bool Script_ToggleZPrepass(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    bZPrePass.value.b = !bZPrePass.value.b;
    SettingHandlerMap_SettingUpdated(&bZPrePass);
    BSShaderManager_ClearAllRenderPasses();
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("ZPrepass is %s", bZPrePass.value.b ? "ON" : "OFF");
    return true;
}
}   // namespace ns_Script_ToggleZPrepass

// @f4 0x14051b6f0
namespace ns_Script_ToggleSunbeams {
extern "C" uint8_t ImageSpaceEffectSunbeams_bEnabled;

bool Script_ParseParameters(void* a1, void* a2, void* a8, void* a3, void* a4, void* a5, void* a6, char* b4, char* b2, char* b1, char* b3);

bool Script_ToggleSunbeams(void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, void* a7, void* a8) {
    char buf1[512];
    char buf2[512];
    char buf3[512];
    char buf4[512];
    buf3[0] = 0;
    buf1[0] = 0;
    buf2[0] = 0;
    buf4[0] = 0;
    if (!a1 || Script_ParseParameters(a1, a2, a8, a3, a4, a5, a6, buf4, buf2, buf1, buf3)) {
        ImageSpaceEffectSunbeams_bEnabled = (ImageSpaceEffectSunbeams_bEnabled == 0);
        return true;
    }
    return false;
}
}   // namespace ns_Script_ToggleSunbeams

// @f4 0x14051b7b0
namespace ns_Script_RenderLocalMap {
struct LocalMapCamera
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;

    void SetMinFrustum(float minimumHeight, float maximumHeight);
    void SetExtents(const NiPoint3* minimum, const NiPoint3* maximum);
    void Reset();
    void SetInitialPosition(const void* rotation);
    void SetZRotation(float angle);
};

struct LocalMapRenderer
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    LocalMapCamera camera;

    void LocalMapRenderer_ctor(bool forceRender);
    void SetupFogOfWar();
    void Render(bool forceRender);
    void LocalMapRenderer_dtor();
};


bool Script_ParseParameters(void* paramInfo, void* scriptData, void* opcodeOffset, void* thisObject, void* containingObject, void* script, void* locals, ...);
void nsPipboy_LocalMap_GetLoadedAreaExtents_PipboyMapMenu(NiPoint3* maximum, NiPoint3* minimum);
float TESObjectCELL_GetNorthRotation(void* cell);
void BSGraphics_Renderer_Lock(void* renderer);
void BSGraphics_Renderer_Begin(void* renderer, uint32_t flags);
void BSGraphics_Renderer_End(void* renderer);
void BSGraphics_Renderer_Unlock(void* renderer);
void BSGraphics_RenderTargetManager_SaveRenderTargetToFile(void* writer, uint32_t target, const char* fileName, uint32_t format, bool raw);
void ConsoleLog_PrintLine(void* console, const char* format, ...);

struct LocalMapPlayer
{
    void** vtable;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    void* parentCell;
    uint64_t unkC0;
    uint64_t unkC8;
    float rotation[3];
};

extern LocalMapPlayer* pPlayer_2;
extern float fLocalMapMinFrustumWidth_G_uValue_str;
extern uint8_t BSGraphics_gRenderer;
extern uint8_t BSGraphics_gRenderTargetManager;
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

// Console command: renders the local map around the player and writes the pre-effect images to disk.
bool Script_RenderLocalMap(void* paramInfo, void* scriptData, void* thisObject, void* containingObject, void* script, void* locals, void* result, void* opcodeOffset)
{
    char arguments[4][0x200];
    arguments[3][0] = 0;
    arguments[0][0] = 0;
    arguments[2][0] = 0;
    arguments[1][0] = 0;
    if (paramInfo && !Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObject, containingObject, script, locals, arguments[1], arguments[2], arguments[0], arguments[3]))
        return false;

    LocalMapRenderer renderer;
    renderer.LocalMapRenderer_ctor(false);
    float height = fLocalMapMinFrustumWidth_G_uValue_str;
    renderer.camera.SetMinFrustum(height, height * 0.5625F);
    NiPoint3 minimum;
    NiPoint3 maximum;
    nsPipboy_LocalMap_GetLoadedAreaExtents_PipboyMapMenu(&maximum, &minimum);
    renderer.camera.SetExtents(&minimum, &maximum);
    renderer.SetupFogOfWar();
    renderer.camera.Reset();
    renderer.camera.SetInitialPosition(pPlayer_2->rotation);
    renderer.camera.SetExtents(&minimum, &maximum);
    if (pPlayer_2->parentCell)
        renderer.camera.SetZRotation(-TESObjectCELL_GetNorthRotation(pPlayer_2->parentCell));
    BSGraphics_Renderer_Lock(&BSGraphics_gRenderer);
    BSGraphics_Renderer_Begin(&BSGraphics_gRenderer, 0);
    renderer.Render(false);
    BSGraphics_RenderTargetManager_SaveRenderTargetToFile(&BSGraphics_gRenderTargetManager, 0x13, "LocalMap-PreFX-NoAlpha.tga", 2, false);
    BSGraphics_RenderTargetManager_SaveRenderTargetToFile(&BSGraphics_gRenderTargetManager, 0x13, "LocalMap-PreFX-Raw.tga", 2, true);
    BSGraphics_Renderer_End(&BSGraphics_gRenderer);
    BSGraphics_Renderer_Unlock(&BSGraphics_gRenderer);
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "Rendered local map images to LocalMap-*.tga.");
    renderer.LocalMapRenderer_dtor();
    return true;
}
}   // namespace ns_Script_RenderLocalMap

// @f4 0x14051b9c0
namespace ns_Script_SetLODObjectDistanceFunction {
struct TES;
struct TESWorldSpace;
struct BGSTerrainManager;
struct PlayerCamera;

extern TES* tes_2;
extern SettingT<INIPrefSettingCollection> fBlockLevel0Distance;
extern SettingT<INIPrefSettingCollection> fBlockLevel1Distance;
extern SettingT<INIPrefSettingCollection> fBlockMaximumDistance;
extern float fBlockLevel0Distance_uValue_str;
extern float fBlockLevel1Distance_uValue_str;
extern float fBlockMaximumDistance_uValue_str;
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern uint8_t* Main_spWorldRoot;
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

bool Script_ParseParameters(const void*, const char*, unsigned int&, TESObjectREFR*, TESObjectREFR*, void*, void*, ...);
TESWorldSpace* TES_GetWorldSpace(const TES*);
BGSTerrainManager* TESWorldSpace_GetTerrainManager(TESWorldSpace*, bool);
void SettingHandlerMap_SettingUpdated(const Setting&);
unsigned char PlayerCamera_QCameraEquals(PlayerCamera*, int);
void BGSTerrainManager_Update(BGSTerrainManager*, const NiPoint3&, const int&, bool);
void ConsoleLog_PrintLine(void*, const char*, ...);

bool Script_SetLODObjectDistanceFunction(const void* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, void* apScript, void* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    float f0 = 0.0f;
    float f1 = 0.0f;
    float f2 = 0.0f;
    float f3 = 0.0f;

    if (apParameters && !Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &f0, &f1, &f2, &f3))
        return false;

    BGSTerrainManager* terrain = 0;
    if (TES_GetWorldSpace(tes_2))
        terrain = TESWorldSpace_GetTerrainManager(TES_GetWorldSpace(tes_2), false);

    if (!terrain)
        return true;

    fBlockLevel0Distance_uValue_str = f0;
    SettingHandlerMap_SettingUpdated(fBlockLevel0Distance);
    fBlockLevel1Distance_uValue_str = f1;
    SettingHandlerMap_SettingUpdated(fBlockLevel1Distance);
    fBlockMaximumDistance_uValue_str = f3;
    SettingHandlerMap_SettingUpdated(fBlockMaximumDistance);
    PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_PlayerCamera, 3);
    int updateType = 2;
    BGSTerrainManager_Update(terrain, *(NiPoint3*)(*(uint8_t**)(Main_spWorldRoot + 0x140) + 0xa0), updateType, false);
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "Changed LOD object distance.");
    return true;
}
}   // namespace ns_Script_SetLODObjectDistanceFunction

// @f4 0x14051c3e0
namespace ns_Script_ToggleNavMeshFunction {
// Always true (a trivial override).
bool Script_ToggleNavMeshFunction()
{
    return true;
}
}   // namespace ns_Script_ToggleNavMeshFunction

// @f4 0x14051c3f0
namespace ns_Script_TogglePathlinesFunction {
// Always true (a trivial override).
bool Script_TogglePathlinesFunction()
{
    return true;
}
}   // namespace ns_Script_TogglePathlinesFunction

// @f4 0x14051c400
namespace ns_Script_PathToRefFunction {
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

void Actor_SetPathfindingGoal_TESObjectREFR(Actor* actor, TESObjectREFR* target, float radius, bool unk);  // starts pathing to the target
void Actor_StopMoving(Actor* actor, float unk);                                       // stops forced pathing

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "PathToRef" (short name "PTR", help "Force actor to path to reference.", reference function), opcode
// 0x1ff; this is the command's execute function, named the way the modding community names command handlers
// (Cmd_<command>_Execute).
// Makes the calling actor path to the target reference, or stops it when no target is given.
bool Cmd_PathToRef_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                           TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                           uint32_t& offset)
{
    TESObjectREFR* target = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &target)) {
        return false;
    }
    Actor* actor = refObject->cFormType == 0x41 ? static_cast<Actor*>(refObject) : NULL;
    if (actor) {
        if (target) {
            Actor_SetPathfindingGoal_TESObjectREFR(static_cast<Actor*>(refObject), target, -1.0f, false);
        } else {
            Actor_StopMoving(static_cast<Actor*>(refObject), 3.0f);
        }
    }
    return true;
}
}   // namespace ns_Script_PathToRefFunction

// @f4 0x14051c4b0
namespace ns_Script_StartAIControlledRobotTest {
// Always true (a trivial override).
bool Script_StartAIControlledRobotTest()
{
    return true;
}
}   // namespace ns_Script_StartAIControlledRobotTest

// @f4 0x14051c4c0
namespace ns_Script_SetFaceTargetFunction {
struct FacingPoint {
  float x, y, z;
  FacingPoint() {}
  FacingPoint(const FacingPoint &p) : x(p.x), y(p.y), z(p.z) {}
};
struct FacingReference {
  char formFields[0x1a];
  unsigned char type;
  char objectFields[0xb5];
  FacingPoint position;
  char actorFields[0x54];
  unsigned movementFlags;
  bool isMoving() const {
    unsigned state = (movementFlags >> 14) & 7;
    return state != 0 && state != 5;
  }
};
struct FacingRequest {
  unsigned mode;
  FacingPoint position;
  float roll;
  float yaw, pitch;
  FacingRequest(unsigned state, const FacingPoint &pos, float h, float v)
      : mode(state), position(pos), roll(0.f), yaw(h), pitch(v) {}
};
struct FacingInterface {
  virtual void reserved0() = 0;
  virtual void reserved1() = 0;
  virtual void apply(const FacingRequest &request) = 0;
};
struct MovementController {
  virtual ~MovementController();
  virtual void reserved1() = 0;
  virtual void reserved2() = 0;
  virtual FacingInterface *query(const void *) = 0;
  long references;
};
struct MovementOwner {
  MovementController *ptr;
  MovementOwner(const MovementOwner &other) : ptr(0) {
    if (other.ptr) {
      ptr = other.ptr;
      _InterlockedIncrement(&other.ptr->references);
    }
  }
  MovementController *get() const { return ptr; }
  void release() {
    if (ptr && _InterlockedDecrement(&ptr->references) == 0)
      delete ptr;
  }
};
extern MovementOwner *Actor_QMovementControllerNPC(FacingReference *);
extern bool Script_ParseParameters(void *, void *, void *, FacingReference *, void *,
                          void *, void *, ...);
extern void *BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern void ConsoleLog_PrintLine(void *, const char *, ...);
extern const char str_SetFaceTarget_There_is_currently_no_SetS[], str_SetFaceTarget_Actor_doesn_t_have_a_movem[];
extern char IMovementSetState_TypeString;
extern FacingPoint NiPoint3_INFINITY_POINT3;
extern float DEG_TO_RAD_TESScriptFunctions_Console;
// src: SetFaceTarget console diagnostics
bool SetFaceTarget_Execute(void *params, void *data, FacingReference *self,
                           void *containing, void *script, void *locals,
                           double *result, void *offset) {
  FacingReference *target = 0;
  FacingReference *actor = self->type == 65 ? self : 0;
  if (actor) {
    float yaw = 0, pitch = 0;
    if (Script_ParseParameters(params, data, offset, self, containing, script, locals,
                      &target, &yaw, &pitch)) {
      MovementOwner owned(*Actor_QMovementControllerNPC(self));
      MovementController *controller = owned.get();
      if (controller) {
        FacingInterface *facing = controller->query(&IMovementSetState_TypeString);
        if (facing) {
          if (target) {
            FacingRequest request(self->isMoving() ? 3u : 2u, target->position,
                                  yaw * DEG_TO_RAD_TESScriptFunctions_Console, pitch * DEG_TO_RAD_TESScriptFunctions_Console);
            facing->apply(request);
          } else {
            FacingRequest request(0, NiPoint3_INFINITY_POINT3, FLT_MAX, FLT_MAX);
            facing->apply(request);
          }
        } else
          ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_SetFaceTarget_There_is_currently_no_SetS);
        owned.release();
      } else
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_SetFaceTarget_Actor_doesn_t_have_a_movem);
    } else
      ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog,
                    "SetFaceTarget - Could not parse parameters");
  } else
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "SetFaceTarget - Must be called on an actor");
  return true;
}
}   // namespace ns_Script_SetFaceTargetFunction

// @f4 0x14051c6f0
namespace ns_Script_PickRefByIDFunction {
struct SCRIPT_PARAMETER;
class ScriptLocals;
class TESObjectCELL;
class NiNode;
class NiTimeController;
struct NiExtraDataContainer;

class NiAVObject : public NiRefObject {
public:
    BSFixedString m_kName;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* pExtra;
    NiNode* m_pkParent;
};
class NiNode : public NiAVObject {};

template<class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {};
template<class Event> class BSTEventSink {
public:
    virtual ~BSTEventSink();
};
template<class Event> struct BSTEventSource {
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA, pPendingRegistersA, pPendingUnregistersA;
    unsigned char cNotifying;
};
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }
class IAnimationGraphManagerHolder { public: virtual ~IAnimationGraphManagerHolder(); };
class IKeywordFormBase { public: virtual ~IKeywordFormBase(); };
class ActorValueOwner { public: virtual ~ActorValueOwner(); };
class BSHandleRefObject : public NiRefObject {};
template<unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    unsigned value;
};
template<class T, class Base> class BSPointerHandle : public Base {
public:
    BSPointerHandle(unsigned id) { value = id; }
    BSPointerHandle(const BSPointerHandle& handle) { value = handle.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > RefHandle;
class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder,
    public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESObjectCELL* pParentCell;
    static bool IsReferenceFormType(ENUM_FORM_ID aeFormType) {
        return aeFormType >= 64 && aeFormType <= 73;
    }
    RefHandle GetHandle();
};

struct BSExtraData {
    virtual ~BSExtraData();
    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char cEtype;
};
class ExtraDataList {
public:
    BSExtraData* GetByType(unsigned char);
};
struct CombinedEntry {
    unsigned key, value;
    CombinedEntry* next;
};
struct ScatterTableLayout {
    struct Traits {} traits;
    struct Kernel {
        struct HashPolicy {} policy;
        unsigned uiSize, uiFree, uiLastFree;
        CombinedEntry* pTerminator;
    } kernel;
    struct HeapAllocator {
        struct Policy {} policy;
        CombinedEntry* pEntries;
    } allocator;
};
class ExtraCombinedRefs : public BSExtraData {
public:
    ScatterTableLayout CombinedRefIDMap;
};
struct LOADED_CELL_DATA {
    ScatterTableLayout EmittanceSourceRefMap, EmittanceLightRefMap, MultiboundRefMap, RefMultiboundMap;
    BSTArray<NiNode*> PreCombinedA;
};
class TESFullName : public BaseFormComponent {
public:
    BSFixedString strFullName;
};
class TESObjectCELL : public TESForm, public TESFullName {
public:
    BSSpinLock GrassCreateLock, GrassTaskLock;
    unsigned short sCellFlags, sCellGameFlags;
    unsigned char cCellState;
    bool bAutoWaterLoaded, bCellDetached;
    ExtraDataList* spExtraList;
    void* pCellData;
    void* pCellLand;
    float fWaterHeight;
    void* pNavMeshes;
    BSTArray<TESObjectREFR*> ReferencesA;
    void* spAutoWater;
    ScatterTableLayout WaterSet;
    BSSpinLock kSpinLock;
    void* pWorldSpace;
    LOADED_CELL_DATA* pLoadedData;
    bool IsCombinedObjectRef(const TESObjectREFR&) const;
    bool HasAttachedCombinedObjects() const;
};
class Script : public TESForm {
public:
    static bool PickRefByIDFunction(const SCRIPT_PARAMETER*, const char*, TESObjectREFR*, TESObjectREFR*,
                                    Script*, ScriptLocals*, float&, unsigned&);
    static bool ParseParameters(const SCRIPT_PARAMETER*, const char*, unsigned&, TESObjectREFR*, TESObjectREFR*,
                                Script*, ScriptLocals*, ...);
};
class Console {
public:
    static void SetTargetREFR(RefHandle);
    static void SetTargetNonRef3D(NiAVObject*);
};
class ConsoleLog {
public:
    void PrintLine(const char*, ...);
};
namespace BSCRC32 { void GenerateCRC(unsigned&, unsigned, unsigned); }
int BSsprintf(char*, size_t, const char*, ...);
struct FindCombinedNode {
    char (&key)[13];
    NiNode*& found;
};
extern "C" {
    extern __declspec(thread) TESObjectREFR* Script_pScopeRef;
    extern unsigned BSUntypedPointerHandle_21_5_hNull;
    extern NiAVObject* Console_spNonRefPick3D;
    extern const char str_Picked_Ref_08X_is_a_combined_object_unde_2[], str_Picked_Ref_08X_is_a_combined_object_unde[], str_08X_OC[];
    extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
    void Script_PutNumericIDInFloat(const unsigned&, float&);
    void BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_ForEach_lambda_4b0f2976(BSTArray<NiNode*>*, const FindCombinedNode&);
}

// src: PC_PDB_2019 0x14051c6f0
bool Script::PickRefByIDFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
    TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
    ScriptLocals* apScriptLocals, float& afReturnValue, unsigned& auiOffset)
{
    TESObjectREFR* ppickref = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer,
                         apScript, apScriptLocals, &ppickref))
        return false;

    if (!ppickref) {
        Script_pScopeRef = 0;
        Console::SetTargetREFR(RefHandle(BSUntypedPointerHandle_21_5_hNull));
        NiAVObject* previous = Console_spNonRefPick3D;
        if (previous) {
            Console_spNonRefPick3D = 0;
            previous->DecRefCount();
        }
    } else if (TESObjectREFR::IsReferenceFormType(static_cast<ENUM_FORM_ID>(ppickref->cFormType))) {
        Script_pScopeRef = ppickref;
        Console::SetTargetREFR(ppickref->GetHandle());
        unsigned refID = ppickref->iFormID;
        Script_PutNumericIDInFloat(refID, afReturnValue);
        TESObjectCELL* cell = ppickref->pParentCell;
        if (cell && cell->IsCombinedObjectRef(*ppickref)) {
            ExtraCombinedRefs* extra = static_cast<ExtraCombinedRefs*>(cell->spExtraList->GetByType(197));
            const CombinedEntry* match = 0;
            if (extra) {
                unsigned key = ppickref->iFormID;
                unsigned hash;
                BSCRC32::GenerateCRC(hash, key, 0);
                const ScatterTableLayout& map = extra->CombinedRefIDMap;
                if (map.allocator.pEntries) {
                    CombinedEntry* entry = &map.allocator.pEntries[hash & (map.kernel.uiSize - 1)];
                    if (entry && entry->next) {
                        do {
                            if (entry->key == key)
                                break;
                            entry = entry->next;
                            if (!entry)
                                break;
                            if (entry == map.kernel.pTerminator)
                                entry = 0;
                        } while (entry);
                        match = entry;
                    }
                }
            }
            unsigned combinedID = match ? match->value : 0;
            if (combinedID) {
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_Picked_Ref_08X_is_a_combined_object_unde,
                                          ppickref->iFormID, combinedID);
                if (cell->HasAttachedCombinedObjects()) {
                    char pkeystring[13];
                    BSsprintf(pkeystring, sizeof(pkeystring), str_08X_OC, combinedID);
                    NiNode* pfound = 0;
                    FindCombinedNode find = {pkeystring, pfound};
                    if (cell->pLoadedData)
                        BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_ForEach_lambda_4b0f2976(&cell->pLoadedData->PreCombinedA, find);
                    if (pfound) {
                        pfound = pfound->m_pkParent ? pfound->m_pkParent : pfound;
                        Console::SetTargetNonRef3D(pfound);
                    }
                }
            } else {
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_Picked_Ref_08X_is_a_combined_object_unde_2, ppickref->iFormID);
            }
        }
    }
    return true;
}
}   // namespace ns_Script_PickRefByIDFunction

// @f4 0x14051c9b0
namespace ns_Script_PickLastRefFunction {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    int m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x14];
    int m14; // +0x14
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void* vf58();
    uint8_t pad8[0xc];
    int m14; // +0x14
    uint8_t pad18[0x8];
    unsigned char m20; // +0x20
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern __declspec(thread) unsigned char Script_m_bSystemOutput;
extern __declspec(thread) void* Script_pScopeRef;
extern int ScriptUtil_LastCreatedReferenceArray_iSize;
extern unsigned char BSUntypedPointerHandle_21_5_hNull[];
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern void* ScriptUtil_LastCreatedReferenceArray;
void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(void*, void*);
void* TESObjectREFR_GetHandle(void*, void*);
void* Script_PutNumericIDInFloat(void*, void*);
void* Console_SetTargetREFR(void*);
void* ConsoleLog_PrintLine(void*, const char*, void*, int);

bool Script_PickLastRefFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue)
{
    int tmp;
    void* tmp2;
    unsigned char tmp3[4];
    int tmp4;
    Object* value2;
    if (ScriptUtil_LastCreatedReferenceArray_iSize != 0)
    {
        value2 = (Object*)((uint8_t*)ScriptUtil_LastCreatedReferenceArray + ((unsigned __int64)(unsigned int)(ScriptUtil_LastCreatedReferenceArray_iSize - 1)) * 4);
    }
    else
    {
        value2 = (Object*)BSUntypedPointerHandle_21_5_hNull;
    }
    tmp = value2->m0;
    tmp2 = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&tmp, &tmp2);
    Object3* value9 = (Object3*)tmp2;
    if (tmp2 != 0)
    {
        Script_pScopeRef = tmp2;
        Object2* value5 = (Object2*)tmp2;
        void* result2 = TESObjectREFR_GetHandle(tmp2, tmp3);
        Console_SetTargetREFR(result2);
        tmp4 = value5->m14;
        Script_PutNumericIDInFloat(&tmp4, afReturnValue);
        value9 = (Object3*)value5;
    }
    int value15 = 0;
    if (Script_m_bSystemOutput != 0)
    {
        void* value12;
        int value13;
        if (value9 != 0)
        {
            int value10 = value9->m14;
            void* result5 = value9->vf58();
            value12 = result5;
            value13 = value10;
        }
        else
        {
            value12 = "Not Found";
            value13 = 0;
        }
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "PickLastRef: %s (%08X)", value12, value13);
        value15 = value13;
    }
    if (value9 != 0)
    {
        Object4* sub = (Object4*)&value9->m20;
        long result7 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result7 - 1) & 0x3ff) == 0)
        {
            sub->vf1();
        }
    }
    return true;
}
}   // namespace ns_Script_PickLastRefFunction

// @f4 0x14051cce0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_Script_PickClosestActorFunction {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

extern "C"
{
extern const unsigned char BSTArrayBase_IAllocatorFunctor_vftable[];
extern const unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const char str_None[];
extern const char str_Selected_Ref_s_08X[];
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern unsigned __int64 pPlayer_2;

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const void* handle, void* out);
void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const void* handle, void* out);
float TESObjectREFR_GetDistanceSqFromReference(TESObjectREFR* object, TESObjectREFR* reference, bool useDistance, bool use2D, bool useLOS);
void Script_PutNumericIDInFloat(float* id, float* result);
unsigned int ArrayPartitionRecursive_BSPointerHandle_TESObjectREFR(void* array, const void* sortingFunctor, unsigned int first, unsigned int last);
void ArrayQuickSortRecursive_BSPointerHandle_TESObjectREFR(void* array, const void* sortingFunctor, unsigned int first, unsigned int last);
void Console_SetTargetREFR(void* targetMessage);
void ConsoleLog_PrintLine(void* consoleLog, const char* format, const char* editorId, unsigned int formId);
void BSTArrayBase_ctor(void* arrayBase);
bool BSTArrayBase_InitialReserve(void* arrayBase, const void* allocator, unsigned int count, unsigned int itemSize);
unsigned int BSTArrayBase_AddUninitialized(void* arrayBase, const void* allocator, unsigned int capacity, unsigned int itemSize);
void BSTArrayBase_dtor(void* arrayBase);
void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* allocator);
}

extern __declspec(thread) TESObjectREFR* Script_pScopeRef;

// src: PDB 1.10.155
template<class FirstType, class SecondType>
struct BSTTuple
{
    FirstType first;
    SecondType second;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ReferenceHandle;
typedef BSTTuple<float, ReferenceHandle> DistanceTuple;
extern "C" { extern ReferenceHandle Console_hPickRef; }
inline ReferenceHandle GetSelectedRefHandle() { return Console_hPickRef; }

struct SortedActorArray
{
    void* heap;
    void* data;
    unsigned int capacity;
    unsigned int sizeStorage;
    unsigned int size;

    SortedActorArray() : heap(nullptr), data(nullptr), capacity(0) {}
};

struct SortingFunctorStorage
{
    unsigned int reserved;
};

struct AllocatorFunctorStorage
{
    const void* vftable;
    void** p_pBuffer;
};

union TargetReferenceMessage
{
    void* m_pObject;
    unsigned int handleBits;
};

struct PickClosestActorLocals
{
    SortingFunctorStorage sortingFunctor;
    ActorHandle href;
    SortedActorArray sortedActorArray;
    unsigned int irefID;
    ReferenceHandle aHandle;
    TargetReferenceMessage spref;
    TESObjectREFR* selectedSmartPointer;
    Actor* actorSmartPointer;
    AllocatorFunctorStorage appendFunctor;
    AllocatorFunctorStorage reserveFunctor;
};

struct HighActorHandleArray
{
    void* data;
    unsigned int capacity;
    unsigned int pad_000c;
    unsigned int size;

    ActorHandle* begin() { ActorHandle* p = nullptr; if (size) p = reinterpret_cast<ActorHandle*>(data); return p; }
    ActorHandle* end() { if (!size) return nullptr; return reinterpret_cast<ActorHandle*>(data) + size; }
};

struct ProcessLists
{
    unsigned char pad_0000[0x20];
    unsigned int iNumberHighActors;
    unsigned char pad_0024[0x1c];
    HighActorHandleArray HighActorHandleArray;
};

// src: PC_PDB_2019 0x14051cce0
class Script : public TESForm
{
public:
    static bool PickClosestActorFunction(
        SCRIPT_PARAMETER const* apParameters,
        char const* apCompiledParams,
        TESObjectREFR* apRefObject,
        TESObjectREFR* apContainer,
        Script* apScript,
        ScriptLocals* apScriptLocals,
        float& afReturnValue,
        unsigned int& auiOffset);
};

bool Script::PickClosestActorFunction(
    SCRIPT_PARAMETER const* apParameters,
    char const* apCompiledParams,
    TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer,
    Script* apScript,
    ScriptLocals* apScriptLocals,
    float& afReturnValue,
    unsigned int& auiOffset)
{
    unsigned int numberHighActors = reinterpret_cast<ProcessLists*>(BSTSingletonSDMBase_pinstanceS_ProcessLists)->iNumberHighActors;

    PickClosestActorLocals locals;
    BSTArrayBase_ctor(&locals.sortedActorArray.size);
    locals.reserveFunctor.vftable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    locals.reserveFunctor.p_pBuffer = reinterpret_cast<void**>(&locals.sortedActorArray);
    BSTArrayBase_InitialReserve(&locals.sortedActorArray.size, &locals.reserveFunctor, numberHighActors, 8);

    HighActorHandleArray& highActors = reinterpret_cast<ProcessLists*>(BSTSingletonSDMBase_pinstanceS_ProcessLists)->HighActorHandleArray;
    for (ActorHandle hrefCopy : highActors)
    {
        locals.href = hrefCopy;
        locals.actorSmartPointer = nullptr;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&locals.href, &locals.actorSmartPointer);

        Actor* actor = static_cast<Actor*>(locals.actorSmartPointer);
        if (actor)
        {
            float distance = TESObjectREFR_GetDistanceSqFromReference(
                actor,
                reinterpret_cast<TESObjectREFR*>(pPlayer_2),
                false,
                false,
                true);

            locals.appendFunctor.vftable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
            locals.appendFunctor.p_pBuffer = reinterpret_cast<void**>(&locals.sortedActorArray);
            unsigned int index = BSTArrayBase_AddUninitialized(
                &locals.sortedActorArray.size,
                &locals.appendFunctor,
                locals.sortedActorArray.capacity,
                8);
            locals.appendFunctor.vftable = BSTArrayBase_IAllocatorFunctor_vftable;

            if (index != 0xffffffff)
            {
                DistanceTuple* element =
                    reinterpret_cast<DistanceTuple*>(locals.sortedActorArray.data) + index;
                if (element)
                {
                    element->second.iBits = locals.href.iBits;
                    element->first = distance;
                }
            }

            static_cast<BSHandleRefObject*>(actor)->DecRefCount();
        }
    }

    if (locals.sortedActorArray.size != 0)
    {
        if (locals.sortedActorArray.size > 1)
        {
            unsigned int lastIndex = locals.sortedActorArray.size - 1;
            if (lastIndex != 0)
            {
                unsigned int partitionIndex = ArrayPartitionRecursive_BSPointerHandle_TESObjectREFR(
                    &locals.sortedActorArray,
                    &locals.sortingFunctor,
                    0,
                    lastIndex);
                if (partitionIndex != 0)
                {
                    ArrayQuickSortRecursive_BSPointerHandle_TESObjectREFR(
                        &locals.sortedActorArray,
                        &locals.sortingFunctor,
                        0,
                        partitionIndex - 1);
                }
                if (partitionIndex < locals.sortedActorArray.size - 1)
                {
                    ArrayQuickSortRecursive_BSPointerHandle_TESObjectREFR(
                        &locals.sortedActorArray,
                        &locals.sortingFunctor,
                        partitionIndex + 1,
                        lastIndex);
                }
            }
        }

        unsigned int selectedIndex = 0xffffffff;
        for (int index = 0; static_cast<unsigned int>(index) < locals.sortedActorArray.size && selectedIndex == 0xffffffff; ++index)
        {
            if (GetSelectedRefHandle().iBits == reinterpret_cast<DistanceTuple*>(locals.sortedActorArray.data)[index].second.iBits)
                selectedIndex = static_cast<unsigned int>(index);
        }
        unsigned int sortedCount = locals.sortedActorArray.size;

        unsigned int nextIndex;
        if (selectedIndex >= sortedCount - 1)
            nextIndex = 0;
        else
            nextIndex = selectedIndex + 1;

        DistanceTuple* tuples = reinterpret_cast<DistanceTuple*>(locals.sortedActorArray.data);
        locals.aHandle = tuples[nextIndex].second;
        locals.spref.handleBits = locals.aHandle.iBits;
        Console_SetTargetREFR(&locals.spref);

        locals.selectedSmartPointer = nullptr;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&locals.aHandle, &locals.selectedSmartPointer);
        TESObjectREFR* selectedReference = static_cast<TESObjectREFR*>(locals.selectedSmartPointer);

        unsigned int formId;
        char const* editorId;
        if (selectedReference)
        {
            formId = selectedReference->iFormID;
            editorId = selectedReference->GetFormEditorID();
        }
        else
        {
            formId = 0;
            editorId = str_None;
        }

        ConsoleLog_PrintLine(
            reinterpret_cast<void*>(BSTSingletonSDMBase_pinstanceS_ConsoleLog),
            str_Selected_Ref_s_08X,
            editorId,
            formId);

        Script_pScopeRef = selectedReference;

        unsigned int resultId;
        if (selectedReference)
            resultId = selectedReference->iFormID;
        else
            resultId = 0;
        locals.irefID = resultId;
        Script_PutNumericIDInFloat(reinterpret_cast<float*>(&locals.irefID), &afReturnValue);

        if (selectedReference)
            static_cast<BSHandleRefObject*>(selectedReference)->DecRefCount();
    }

    if (locals.sortedActorArray.data)
    {
        BSScrapArrayAllocator_Deallocate(
            reinterpret_cast<BSScrapArrayAllocator*>(&locals.sortedActorArray));
        locals.sortedActorArray.size = 0;
    }
    BSTArrayBase_dtor(&locals.sortedActorArray.size);

    return true;
}
}   // namespace ns_Script_PickClosestActorFunction
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14051d020
namespace ns_Script_GetSelectedRefFunction {
// src: PC_PDB_2019 TESForm (the members this function uses)
class TESForm {
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual const char* Unk1d0();

    uint32_t GetFormID() const { return iFormID; }

    void* sourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// src: PC_PDB_2019 TESObjectREFR
class TESObjectREFR : public TESForm {
};

// The console's text log.  src: f4decomp_symbols.json (ConsoleLog::PrintLine)
class ConsoleLog {
public:
    static ConsoleLog* GetSingleton();
    void PrintLine(const char* apFormat, ...);
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

inline ConsoleLog* ConsoleLog::GetSingleton()
{
    return BSTSingletonSDMBase_pinstanceS_ConsoleLog;
}

// Whether script and condition functions print their results to the console (per thread).
extern __declspec(thread) bool Script_m_bSystemOutput;

struct SCRIPT_PARAMETER;
class ScriptLocals;

// A script.  src: PC_PDB_2019 Script
class Script {
public:
    // Script::GetNumericIDFromFloat.  src: PC_PDB_2019 0x1404e4400
    static void PutNumericIDInFloat(uint32_t& aiID, const float& adVal);
    static bool GetSelectedRefFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset);
};

// src: PC_PDB_2019 0x14051d020
bool Script::GetSelectedRefFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    uint32_t uiID = apRefObject ? apRefObject->GetFormID() : 0;
    PutNumericIDInFloat(uiID, afReturnValue);
    if (Script_m_bSystemOutput) {
        ConsoleLog::GetSingleton()->PrintLine("GetSelectedRef: %s (%08X)", apRefObject ? apRefObject->Unk1d0() : "None", apRefObject ? apRefObject->GetFormID() : 0);
    }
    return true;
}
}   // namespace ns_Script_GetSelectedRefFunction

// @f4 0x14051d0c0
namespace ns_Script_IsLastRefFunction {
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESFileArray;
class TESForm : public BaseFormComponent {
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    uint32_t refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    uint32_t GetRefCount() const { return refCount & 0x3ff; }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};

class HandleManager;
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    bool operator==(const BSUntypedPointerHandle& other) const { return bits == other.bits; }

private:
    uint32_t bits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle {
public:
    bool operator==(const BSPointerHandle& other) const { return handle == other.handle; }

private:
    Handle handle;
};
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T*);
    static BSPointerHandle<T> GetHandle(T* ref);
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Find(const T& value) const {
        uint32_t result = static_cast<uint32_t>(-1);
        for (uint32_t i = 0; i < size && result == static_cast<uint32_t>(-1); ++i) {
            if (static_cast<const T*>(this->data)[i] == value)
                result = i;
        }
        return result;
    }
};

extern ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;
extern BSTArray<ObjectRefHandle> ScriptUtil_LastCreatedReferenceArray;

template <> inline ObjectRefHandle BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(TESObjectREFR* ref) {
    if (ref && !ref->GetRefCount())
        return BSUntypedPointerHandle_21_5_hNull;
    const ObjectRefHandle created = CreateHandle(ref);
    return created;
}

struct SCRIPT_PARAMETER;
class ScriptLocals;
class Script : public TESForm {
public:
    static bool IsLastRefFunction(const SCRIPT_PARAMETER*, const char*, TESObjectREFR*, TESObjectREFR*,
                                  Script*, ScriptLocals*, float&, unsigned int&);
};

// src: PC_PDB_2019 0x14051d0c0
bool Script::IsLastRefFunction(const SCRIPT_PARAMETER*, const char*, TESObjectREFR* ref, TESObjectREFR*,
                               Script*, ScriptLocals*, float& result, unsigned int&) {
    typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> Handles;
    const bool found = ScriptUtil_LastCreatedReferenceArray.Find(Handles::GetHandle(ref)) != UINT32_MAX;
    result = static_cast<float>(found);
    return true;
}
}   // namespace ns_Script_IsLastRefFunction

// @f4 0x14051d140
namespace ns_Script_SetLightingPassesFunction {
// Always true (a trivial override).
bool Script_SetLightingPassesFunction()
{
    return true;
}
}   // namespace ns_Script_SetLightingPassesFunction

// @f4 0x14051d150
namespace ns_Script_ToggleGrassUpdateFunction {
// Always true (a trivial override).
bool Script_ToggleGrassUpdateFunction()
{
    return true;
}
}   // namespace ns_Script_ToggleGrassUpdateFunction

// @f4 0x14051d160
namespace ns_Script_SetFogDepthFunction {
struct ScriptParameter;
struct ObjectReference;
struct Script;
struct ScriptEventList;

struct DisplayOffset
{
    uint64_t unidentified00;
    uint64_t unidentified08;
    uint64_t unidentified10;
    uint64_t unidentified18;
    uint64_t unidentified20;
    uint64_t unidentified28;
    uint64_t unidentified30;
    uint64_t unidentified38;
    uint64_t unidentified40;
    float horizontal;
    float vertical;
};

struct DisplayController
{
    uint64_t unidentified00;
    uint64_t unidentified08;
    uint64_t unidentified10;
    uint64_t unidentified18;
    uint64_t unidentified20;
    uint64_t unidentified28;
    bool centered;
};

struct DisplayContext
{
    uint64_t unidentified00;
    uint64_t unidentified08;
    uint64_t unidentified10;
    uint64_t unidentified18;
    uint64_t unidentified20;
    uint64_t unidentified28;
    uint64_t unidentified30;
    uint64_t unidentified38;
    uint64_t unidentified40;
    uint64_t unidentified48;
    uint64_t unidentified50;
    uint64_t unidentified58;
    uint64_t unidentified60;
    uint64_t unidentified68;
    DisplayController* controller;
};

struct DisplayManager
{
    uint64_t unidentified00;
    uint64_t unidentified08;
    uint64_t unidentified10;
    uint64_t unidentified18;
    uint64_t unidentified20;
    uint64_t unidentified28;
    uint64_t unidentified30;
    uint64_t unidentified38;
    uint64_t unidentified40;
    uint64_t unidentified48;
    uint64_t unidentified50;
    uint64_t unidentified58;
    uint64_t unidentified60;
    uint64_t unidentified68;
    uint64_t unidentified70;
    uint64_t unidentified78;
    uint64_t unidentified80;
    uint64_t unidentified88;
    uint64_t unidentified90;
    DisplayContext* context;
};

extern DisplayManager* tes_2;
extern bool Atmosphere_bOverrideFogDistance;

bool Script_ParseParameters(const ScriptParameter* parameters, const uint8_t* bytecode,
    uint32_t* offset, ObjectReference* subject, ObjectReference* owner, Script* script,
    ScriptEventList* events, ...);
DisplayOffset* Atmosphere_GetFog(DisplayController* controller);

bool Script_SetFogDepthFunction(const ScriptParameter* parameters, const uint8_t* bytecode,
    ObjectReference* subject, ObjectReference* owner, Script* script,
    ScriptEventList* events, double* result, uint32_t* offset)
{
    int32_t vertical;
    int32_t horizontal;
    horizontal = 0;
    vertical = 0;
    if (!Script_ParseParameters(parameters, bytecode, offset, subject, owner, script, events,
        &horizontal, &vertical))
    {
        return false;
    }

    DisplayOffset* displayOffset = Atmosphere_GetFog(tes_2->context->controller);
    if (displayOffset)
    {
        const bool centered = horizontal == 0 && vertical == 0;
        Atmosphere_bOverrideFogDistance = !centered;
        tes_2->context->controller->centered = centered;
        const float x = static_cast<float>(horizontal);
        const float y = static_cast<float>(vertical);
        displayOffset->horizontal = x;
        displayOffset->vertical = y;
    }
    return true;
}
}   // namespace ns_Script_SetFogDepthFunction

// @f4 0x14051d3a0
namespace ns_Script_ToggleShadowVolumesFunction {
// Always true (a trivial override).
bool Script_ToggleShadowVolumesFunction()
{
    return true;
}
}   // namespace ns_Script_ToggleShadowVolumesFunction

// @f4 0x14051d3b0
namespace ns_Script_SetForceWetness {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetForceWetness" (short name "SFW", help "float, set force wetness"), opcode 0x14d; this is the command's execute function.
// Reads its wetness argument; this build does nothing further with it.
bool Script_SetForceWetness(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    float wetness;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &wetness)) {
        return false;
    }
    return true;
}
}   // namespace ns_Script_SetForceWetness

// @f4 0x14051d400
namespace ns_Script_SetWorldWetnessLevel {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: Sky (only the debug weather overrides are used here)
struct Sky {
    uint8_t pad000[0x2f8];
    float m_wetnessLevel;               // 2f8
    float m_rainLevel;                  // 2fc
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

extern Sky* BSShaderManager_St;                          // the sky singleton
extern bool bEnableWetnessMaterials_uValue_str;                          // wetness rendering enabled

// src: string in the executable (console command table: SetWetnessLevel)
bool Cmd_SetWetnessLevel_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    float wetness;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &wetness))
        return false;
    BSShaderManager_St->m_wetnessLevel = bEnableWetnessMaterials_uValue_str ? wetness : 0.0f;
    return true;
}
}   // namespace ns_Script_SetWorldWetnessLevel

// @f4 0x14051d480
namespace ns_Script_SetWorldRainLevel {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: Sky (only the debug weather overrides are used here)
struct Sky {
    uint8_t pad000[0x2f8];
    float m_wetnessLevel;               // 2f8
    float m_rainLevel;                  // 2fc
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

extern Sky* BSShaderManager_St;                          // the sky singleton

// src: string in the executable (console command table: SetRainLevel)
bool Cmd_SetRainLevel_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    float rain;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &rain))
        return false;
    BSShaderManager_St->m_rainLevel = rain;
    return true;
}
}   // namespace ns_Script_SetWorldRainLevel

// @f4 0x14051d4f0
namespace ns_Script_SetImageSpaceGlowParamFunction {
// Always true (a trivial override).
bool Script_SetImageSpaceGlowParamFunction()
{
    return true;
}
}   // namespace ns_Script_SetImageSpaceGlowParamFunction

// @f4 0x14051da70
namespace ns_Script_HairTint {
// Always true (a trivial override).
bool Script_HairTint()
{
    return true;
}
}   // namespace ns_Script_HairTint

// @f4 0x14051da80
namespace ns_Script_ToggleAiDetection {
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
};

// src: PC_PDB_2019 (BSReadWriteLock, 8 bytes)
class BSReadWriteLock
{
public:
    void LockForRead() throw();
    void UnlockRead() throw();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (ActorKnowledge)
class ActorKnowledge
{
public:
    void ClearDetectionState() throw();
};

// An actor's knowledge entry of its process.
struct KnowledgeEntry
{
    unsigned int hActor;
    ActorKnowledge* pKnowledge;
};

// src: PC_PDB_2019 (AIProcess, 232 bytes)
class AIProcess
{
public:
    BSReadWriteLock* QKnowledgeLock() const throw();                       // AIProcess::QKnowledgeArray (its lock)
    const BSTArray<KnowledgeEntry>* QKnowledgeArray() const throw();        // AIProcess::QKnowledgeArray

    void* pMiddleLow;
    void* pMiddleHigh;
    void* pHigh;
};

// src: PC_PDB_2019 (Actor: the current process at 0x300)
class Actor
{
public:
    char cData[0x300];
    AIProcess* pCurrentProcess;   // 0x300
};

// Clears the detection state of every high process actor.  src: PC_PDB_2019 (ClearDetectionStatesFunctor)
struct ClearDetectionStatesFunctor
{
};

// src: PC_PDB_2019 (ProcessLists: the run-detection switch at 0x30)
class ProcessLists
{
public:
    template <class F>
    void ForHighProcessArray(F& arFunctor) const throw();

    char cData[0x30];
    bool bRunDetection;   // 0x30
};

// src: PC_PDB_2019 (ConsoleLog)
class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...) throw();
};

struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;

// src: PC_PDB_2019 (Script)
class Script
{
public:
    static bool ToggleAiDetection(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

extern __declspec(thread) bool Script_m_bSystemOutput;   // the console's condition output is on
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;               // the console log
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;             // the process lists
extern Actor* pPlayer_2;                    // the player
extern const char str_AI_Detection_is_s[];              // "AI Detection is  %s"
extern const char str_On[];              // "On"
extern const char str_Off[];              // "Off"

// Turns AI detection on or off; turning it off clears every detection state, the player's own knowledge included.
// src: PC_PDB_2019 0x14051da80
bool Script::ToggleAiDetection(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    BSTSingletonSDMBase_pinstanceS_ProcessLists->bRunDetection = !BSTSingletonSDMBase_pinstanceS_ProcessLists->bRunDetection;
    if (!BSTSingletonSDMBase_pinstanceS_ProcessLists->bRunDetection)
    {
        ClearDetectionStatesFunctor kFunctor;
        BSTSingletonSDMBase_pinstanceS_ProcessLists->ForHighProcessArray(kFunctor);

        AIProcess* pProcess = pPlayer_2->pCurrentProcess;
        if (pProcess->pHigh)
        {
            BSAutoReadLock kLock(*pProcess->QKnowledgeLock());
            const BSTArray<KnowledgeEntry>* pKnowledge = pProcess->QKnowledgeArray();
            for (BSTArray<KnowledgeEntry>::const_iterator it = pKnowledge->begin(), itEnd = pKnowledge->end(); it != itEnd; ++it)
                (*it).pKnowledge->ClearDetectionState();
        }
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_AI_Detection_is_s, BSTSingletonSDMBase_pinstanceS_ProcessLists->bRunDetection ? str_On : str_Off);
    return true;
}
}   // namespace ns_Script_ToggleAiDetection

// @f4 0x14051dba0
namespace ns_Script_ToggleAI {
struct SCRIPT_PARAMETER;
class ScriptLocals;

class TESForm {
public:
  virtual ~TESForm();
};
class TESObjectREFR : public TESForm {
public:
  const char *GetBaseFullName() const throw();
};
class Actor : public TESObjectREFR {
public:
  char pad[0x2d0 - 8];
  unsigned int uiBoolBits;
  bool QProcessMe() const throw() { return (uiBoolBits >> 1) & 1; }
  void SetProcessMe(bool abFlags, bool abStopVoice) throw();
  void StopMoving(float afDecelerationMult) throw();
};

class ProcessLists {
public:
  char pad[0x214];
  bool bProcessAI;
  void ToggleAI() throw();
};

class ConsoleLog {
public:
  void PrintLine(const char *apFormat, ...) throw();
};

extern ProcessLists *BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern ConsoleLog *BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern __declspec(thread) bool Script_m_bSystemOutput;
static inline ConsoleLog *GetConsole() { return BSTSingletonSDMBase_pinstanceS_ConsoleLog; }

class Script : public TESForm {
public:
  static bool ParseParameters(const SCRIPT_PARAMETER *, const char *, unsigned int &, TESObjectREFR *,
                              TESObjectREFR *, Script *, ScriptLocals *, ...) throw();
  static bool ToggleAI(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                       TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                       ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
};

// src: PC_PDB_2019 0x14051dba0
bool Script::ToggleAI(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                      TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                      ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
  Actor *pActor = 0;
  if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript,
                       apScriptLocals, &pActor))
    return false;
  if (!pActor)
    pActor = dynamic_cast<Actor *>(apRefObject);
  if (pActor) {
    pActor->SetProcessMe(!pActor->QProcessMe(), false);
    pActor->StopMoving(1.0f);
    if (Script_m_bSystemOutput)
      GetConsole()->PrintLine("%s processing is  %s", pActor->GetBaseFullName(),
                               pActor->QProcessMe() ? "On" : "Off");
  } else {
    BSTSingletonSDMBase_pinstanceS_ProcessLists->ToggleAI();
    if (Script_m_bSystemOutput)
      GetConsole()->PrintLine("All AI Processing is  %s", BSTSingletonSDMBase_pinstanceS_ProcessLists->bProcessAI ? "On" : "Off");
  }
  return true;
}
}   // namespace ns_Script_ToggleAI

// @f4 0x14051dd40
namespace ns_Script_ToggleMovement {
struct MovementProc { char pad[0x215]; char flag; };
extern MovementProc* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern const char str_On[];
extern const char str_Off[];
extern const char str_All_Movement_Processing_is_s[];
extern __declspec(thread) char Script_m_bSystemOutput;

void ProcessLists_ToggleMovement(MovementProc* p) throw();
void ConsoleLog_PrintLine(void* console, const char* fmt, const char* arg) throw();

bool Script_ToggleMovement()
{
    ProcessLists_ToggleMovement(BSTSingletonSDMBase_pinstanceS_ProcessLists);
    if (Script_m_bSystemOutput) {
        const char* s = BSTSingletonSDMBase_pinstanceS_ProcessLists->flag ? str_On : str_Off;
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_All_Movement_Processing_is_s, s);
    }
    return true;
}
}   // namespace ns_Script_ToggleMovement

// @f4 0x14051ddb0
namespace ns_Script_ToggleAnimations {
uint64_t ProcessLists_ToggleAnimation(uint64_t);
uint64_t ConsoleLog_PrintLine(uint64_t, uint64_t, uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern __declspec(thread) uint8_t Script_m_bSystemOutput;
extern unsigned char str_On[];
extern unsigned char str_Off[];
extern unsigned char str_All_Animation_Processing_is_s[];
extern uint64_t BSTSingletonSDMBase_pinstanceS_ConsoleLog;

uint8_t Script_ToggleAnimations()
{
    const uint64_t value41 = BSTSingletonSDMBase_pinstanceS_ProcessLists;
    ProcessLists_ToggleAnimation(value41);
    const uint8_t value401 = Script_m_bSystemOutput;
    if (!(value401 == 0)) {
        const uint64_t value461 = BSTSingletonSDMBase_pinstanceS_ProcessLists;
        const uint8_t value671 = *reinterpret_cast<const uint8_t*>(value461 + 0x216);
        const uint64_t value851 = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
        ConsoleLog_PrintLine(value851, reinterpret_cast<uintptr_t>(str_All_Animation_Processing_is_s), (value671 != 0) ? reinterpret_cast<uintptr_t>(str_On) : reinterpret_cast<uintptr_t>(str_Off));
    }
    return 1;
}
}   // namespace ns_Script_ToggleAnimations

// @f4 0x14051de20
namespace ns_Script_ShowHeadTrackTarget {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : kHandle(arHandle.kHandle) {}

    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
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
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class Script;
class TESObjectREFR;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// src: PC_PDB_2019 (ExtraDataList::GetHeadTrackTargetExtra)
class ExtraDataList
{
public:
    BSPointerHandle<TESObjectREFR> GetHeadTrackTargetExtra() const throw();
};

// src: PC_PDB_2019 (TESObjectREFR, 272 bytes: its BSHandleRefObject at 0x20, the extra data at 0x100)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();

    __declspec(noalias) const char* GetBaseFullName() const throw();
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData08[0x20 - 8];
    BSHandleRefObject kHandleRefObject;   // 0x20
    char cReferenceData[0x100 - 0x30];
    ExtraDataList* pExtraList;            // 0x100: spExtraList
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
};

__declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const BSPointerHandle<TESObjectREFR>& arHandle, NiPointer<TESObjectREFR>& arspRefr) throw();   // BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer

// A reference looked up from its handle, held for the scope.
class ObjectRefPtr : public NiPointer<TESObjectREFR>
{
public:
    explicit ObjectRefPtr(const BSPointerHandle<TESObjectREFR>& ahRef) { BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(ahRef, *this); }
};

// src: PC_PDB_2019 (ConsoleLog::PrintLine)
class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...) throw();
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                 // the console log
extern __declspec(thread) bool Script_m_bSystemOutput;     // the thread's script runs from the console

// src: PC_PDB_2019 (Script)
class Script
{
public:
    static bool ShowHeadTrackTarget(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

// Reports in the console what the actor's head is tracking.
// src: PC_PDB_2019 0x14051de20
bool Script::ShowHeadTrackTarget(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    Actor* pActor = dynamic_cast<Actor*>(apRefObject);
    if (pActor)
    {
        ObjectRefPtr spTarget(pActor->pExtraList->GetHeadTrackTargetExtra());
        if (Script_m_bSystemOutput)
        {
            if (spTarget)
            {
                ConsoleLog* pLog = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
                pLog->PrintLine("%s set to look at %s", pActor->GetBaseFullName(), spTarget->GetBaseFullName());
            }
            else
            {
                ConsoleLog* pLog = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
                pLog->PrintLine("%s set to not look at anyone", pActor->GetBaseFullName());
            }
        }
    }
    return true;
}
}   // namespace ns_Script_ShowHeadTrackTarget

// @f4 0x14051df50
namespace ns_Script_ToggleHighProcess {
// A reference.  src: RTTI
class TESObjectREFR;
// A console command parameter.  src: modding community (Buffout 4 PDB)
struct SCRIPT_PARAMETER;
// The local variables of a running script.  src: modding community (Buffout 4 PDB)
class ScriptLocals;

// The console's output.  src: modding community (Buffout 4 PDB)
class ConsoleLog {
public:
    // ConsoleLog::PrintLine  // src: modding community (Buffout 4 PDB)
    void ConsoleLog_PrintLine(const char* format, ...);
};

// The console's output.  src: reasoned
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
// Whether the console prints the results of its commands on this thread.  src: reasoned
extern __declspec(thread) bool Script_m_bSystemOutput;
// The words the console prints for a switch that is on and off.  src: reasoned
extern const char str_On[];
extern const char str_Off[];

// A console script.  src: RTTI
class Script {
public:
    // Script::ToggleHighProcess  // src: modding community (Buffout 4 PDB)
    static bool ToggleHighProcess(SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* thisObject,
                       TESObjectREFR* containingObject, Script* script, ScriptLocals* locals, float& result,
                       uint32_t& offset);
};

// The lists of actors by how much they are processed.  src: modding community (Buffout 4 PDB)
class ProcessLists {
public:
    // ProcessLists::TurnOffMovementinHigh  // src: modding community (Buffout 4 PDB)
    void TurnOffMovementinHigh();

    uint8_t pad000[0x32];
    bool runHighProcess;  // src: reasoned (+0x32)
};

// The process lists.  src: reasoned
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;

// The console command that turns the AI of the actors in high process on or off.
bool Script::ToggleHighProcess(SCRIPT_PARAMETER*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, float&, uint32_t&)
{
    BSTSingletonSDMBase_pinstanceS_ProcessLists->runHighProcess = !BSTSingletonSDMBase_pinstanceS_ProcessLists->runHighProcess;
    if (Script_m_bSystemOutput) {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("AI Processing for actors in high is  %s",
                                     BSTSingletonSDMBase_pinstanceS_ProcessLists->runHighProcess ? str_On : str_Off);
    }
    if (!BSTSingletonSDMBase_pinstanceS_ProcessLists->runHighProcess) {
        BSTSingletonSDMBase_pinstanceS_ProcessLists->TurnOffMovementinHigh();
    }
    return true;
}
}   // namespace ns_Script_ToggleHighProcess

// @f4 0x14051dfe0
namespace ns_Script_ToggleLowProcess {
extern __declspec(thread) bool Script_m_bSystemOutput;

struct Settings
{
    char pad0[0x33];
    bool enabled;       // 0x33
};

extern Settings* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern const char str_On[];
extern const char str_Off[];

void ConsoleLog_PrintLine(void* console, const char* format, const char* arg);

bool Script_ToggleLowProcess()
{
    BSTSingletonSDMBase_pinstanceS_ProcessLists->enabled = !BSTSingletonSDMBase_pinstanceS_ProcessLists->enabled;
    if (Script_m_bSystemOutput)
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "AI Processing for actors in Low is  %s", BSTSingletonSDMBase_pinstanceS_ProcessLists->enabled ? str_On : str_Off);
    return true;
}
}   // namespace ns_Script_ToggleLowProcess

// @f4 0x14051e050
namespace ns_Script_ToggleMiddleLowProcess {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: ProcessLists (only the AI processing switches are used here)
struct ProcessLists {
    uint8_t pad00[0x34];
    bool m_runMiddleHighProcess;        // 34
    bool m_runMiddleLowProcess;         // 35
    bool m_runSchedules;                // 36
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;                 // the process lists singleton
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: ToggleMiddleLowProcess)
bool Cmd_ToggleMiddleLowProcess_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    BSTSingletonSDMBase_pinstanceS_ProcessLists->m_runMiddleLowProcess = !BSTSingletonSDMBase_pinstanceS_ProcessLists->m_runMiddleLowProcess;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("AI Processing for actors in Middle Low is  %s", BSTSingletonSDMBase_pinstanceS_ProcessLists->m_runMiddleLowProcess ? "On" : "Off");
    return true;
}
}   // namespace ns_Script_ToggleMiddleLowProcess

// @f4 0x14051e0c0
namespace ns_Script_ToggleMiddleHighProcess {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: ProcessLists (only the AI processing switches are used here)
struct ProcessLists {
    uint8_t pad00[0x34];
    bool m_runMiddleHighProcess;        // 34
    bool m_runMiddleLowProcess;         // 35
    bool m_runSchedules;                // 36
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;                 // the process lists singleton
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: ToggleMiddleHighProcess)
bool Cmd_ToggleMiddleHighProcess_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    BSTSingletonSDMBase_pinstanceS_ProcessLists->m_runMiddleHighProcess = !BSTSingletonSDMBase_pinstanceS_ProcessLists->m_runMiddleHighProcess;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("AI Processing for actors in Middle High is  %s", BSTSingletonSDMBase_pinstanceS_ProcessLists->m_runMiddleHighProcess ? "On" : "Off");
    return true;
}
}   // namespace ns_Script_ToggleMiddleHighProcess

// @f4 0x14051e130
namespace ns_Script_ToggleAISchedules {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: ProcessLists (only the AI processing switches are used here)
struct ProcessLists {
    uint8_t pad00[0x34];
    bool m_runMiddleHighProcess;        // 34
    bool m_runMiddleLowProcess;         // 35
    bool m_runSchedules;                // 36
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;                 // the process lists singleton
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: ToggleAiSchedules)
bool Cmd_ToggleAiSchedules_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    BSTSingletonSDMBase_pinstanceS_ProcessLists->m_runSchedules = !BSTSingletonSDMBase_pinstanceS_ProcessLists->m_runSchedules;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("AI Processing of Actor's Editor Schedules is  %s", BSTSingletonSDMBase_pinstanceS_ProcessLists->m_runSchedules ? "On" : "Off");
    return true;
}
}   // namespace ns_Script_ToggleAISchedules

// @f4 0x14051e1a0
namespace ns_Script_SpeakSoundFunction {
class SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;

// src: PDB 1.10.155
struct BSSoundHandle
{
    unsigned int iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
};

// src: PDB 1.10.155
struct FixedStringBuffer260
{
    char text[260];
    unsigned int pad;
    const char* pString;
    unsigned int length;
    unsigned int maxLength;
};

// src: PC_PDB_2019 0x14051e1a0
class Script
{
public:
    static bool SpeakSoundFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                   TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                   ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

extern const char str_empty[];
extern const char str_s[];  // "%s"
extern const char str_The_NPC_will_speak_the_sound_now[];  // "The NPC will speak the sound now."
extern "C" unsigned char TESObjectREFR_RTTI_Type_Descriptor[];
extern "C" unsigned char Actor_RTTI_Type_Descriptor[];
extern "C" void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern __declspec(thread) char Script_m_bSystemOutput;

extern bool Script_ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                          unsigned int* auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
                          Script* apScript, ScriptLocals* apScriptLocals, char* input);
extern int BSStringT_char_260_FixedLengthMemoryManagementPol_SPrintF(void* buffer, const char* format, ...);
extern "C" void* RTDynamicCast(void* object, int vfDelta, void* sourceType, void* targetType, int flags);
extern "C" int Actor_GetCurrentProcessType(Actor* actor);
extern "C" float Actor_SpeakSoundFunction(Actor* actor, const char* soundName, BSSoundHandle& handle,
                               void* keyword, int iArg, bool bArg1, void* soundOutput,
                               bool bArg2, bool bArg3, bool bArg4);
extern "C" void AIProcess_SetGreetingFlag(void* process, bool value);
extern "C" void AIProcess_SetSoundDelay(void* process, float delay);
extern "C" void ConsoleLog_PrintLine(void* console, const char* text, ...);

bool Script::SpeakSoundFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    BSSoundHandle handle;
    handle.iSoundID = 0xFFFFFFFF;
    handle.bAssumeSuccess = false;
    handle.eState = 0;

    FixedStringBuffer260 filename;
    filename.pString = nullptr;
    filename.length = 0;

    char input[512];
    char wavFileName[512];

    if (!Script_ParseParameters(apParameters, apCompiledParams, &auiOffset, apRefObject, apContainer, apScript,
                       apScriptLocals, input))
        return false;

    strcpy_s(wavFileName, 0x200, input);

    if (apRefObject == nullptr)
        return false;

    Actor* actor = (Actor*)RTDynamicCast(apRefObject, 0, TESObjectREFR_RTTI_Type_Descriptor, Actor_RTTI_Type_Descriptor, 0);
    if (actor == nullptr || actor->pCurrentProcess == nullptr)
        return false;

    if (Actor_GetCurrentProcessType(actor) != 0)
        return false;

    BSStringT_char_260_FixedLengthMemoryManagementPol_SPrintF(&filename, str_s, input);

    const char* soundName = filename.pString != nullptr ? filename.pString : str_empty;
    float delay = Actor_SpeakSoundFunction(actor, soundName, handle, nullptr, 0, false, nullptr, false, true, false);

    AIProcess_SetGreetingFlag(actor->pCurrentProcess, true);
    AIProcess_SetSoundDelay(actor->pCurrentProcess, delay);

    if (Script_m_bSystemOutput != 0)
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_The_NPC_will_speak_the_sound_now);

    return true;
}
}   // namespace ns_Script_SpeakSoundFunction

// @f4 0x14051e370
namespace ns_Script_ToggleScriptsFunction {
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

// src: reasoned name. The script virtual machine; both calls below take its lock at +0x5f8 and use the
// processing flag at +0x600.
class ScriptVirtualMachine {
public:
    bool GameVM_IsFrozen();            // reads its processing flag under its lock
    void GameVM_Freeze(bool value);  // sets it under its lock
};

extern ScriptVirtualMachine* BSTSingletonSDMBase_pinstanceS_GameVM;  // the script virtual machine

bool Script_GetProcessScripts();            // whether script processing is enabled
void Script_SetProcessScripts(bool value);  // sets it

// src: STRING "ToggleScripts" (short name "TSCR", help "Turn Script processing on/off"), opcode 0x160; this is
// the command's execute function.
// Turns script processing on or off, mirrors the change in the script virtual machine and reports it.
bool Script_ToggleScriptsFunction(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    Script_SetProcessScripts(!Script_GetProcessScripts());
    ScriptVirtualMachine* vm = BSTSingletonSDMBase_pinstanceS_GameVM;
    vm->GameVM_Freeze(!vm->GameVM_IsFrozen());
    ConsoleLog* console = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
    console->ConsoleLog_PrintLine("Script processing %s", Script_GetProcessScripts() ? "enabled." : "disabled.");
    return true;
}
}   // namespace ns_Script_ToggleScriptsFunction

// @f4 0x14051e3e0
namespace ns_Script_ToggleGrassFunction {
// An intrusive smart pointer.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// One row of a rotation matrix (padded to 16 bytes).
struct Unknown_MatrixRow {
    float x;
    float y;
    float z;
    float w;
};

// src: PC_PDB_2019 NiMatrix3
struct NiMatrix3 {
    Unknown_MatrixRow entry0;
    Unknown_MatrixRow entry1;
    Unknown_MatrixRow entry2;
};

// src: PC_PDB_2019 NiTransform
struct NiTransform {
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// src: PC_PDB_2019 NiBound
struct NiBound {
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiNode;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;

// src: PC_PDB_2019 NiObject
class NiObject {
public:
    virtual ~NiObject();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168(bool abCulled);

    uint32_t m_uiRefCount;
};

// src: PC_PDB_2019 NiObjectNET
class NiObjectNET : public NiObject {
public:
    const char* m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};

// src: PC_PDB_2019 NiAVObject
class NiAVObject : public NiObjectNET {
public:
    bool GetAppCulled() const { return (m_uFlags & 1) != 0; }

    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
};

// src: PC_PDB_2019 NiNode
class NiNode : public NiAVObject {
};

// BSTHashMap<uint64_t, GrassType*> (not used here).
struct Unknown_GrassTypeMap {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

// BSTArray<NiPointer<BSInstanceTriShape>, BSTArrayHeapAllocator> (not used here).
class Unknown_AttachQueue : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: PC_PDB_2019 BGSGrassManager (the members this function uses)
class BGSGrassManager {
public:
    static BGSGrassManager* GetSingleton();
    void SetEnabled(bool abEnabled);

    bool bSingletonBase;
    bool bSavingData;
    Unknown_GrassTypeMap GrassTypeMap;
    uint32_t GrassTypeMapLock;
    uint32_t AttachQueueLock;
    Unknown_AttachQueue AttachQueue;
    float fGrassRadius;
    NiPointer<NiNode> spGrassNode;
};

extern BGSGrassManager* BSTSingletonSDMBase_pinstanceS_BGSGrassManager;

inline BGSGrassManager* BGSGrassManager::GetSingleton()
{
    return BSTSingletonSDMBase_pinstanceS_BGSGrassManager;
}

// src: PC_PDB_2019 TES
class TES {
public:
    static TES* GetSingleton();
    void LoadAllGrass();
    void RemoveAllGrass();
};

extern TES* tes_2;

inline TES* TES::GetSingleton()
{
    return tes_2;
}

// The console's text log.  src: f4decomp_symbols.json (ConsoleLog::PrintLine)
class ConsoleLog {
public:
    static ConsoleLog* GetSingleton();
    void PrintLine(const char* apFormat, ...);
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

inline ConsoleLog* ConsoleLog::GetSingleton()
{
    return BSTSingletonSDMBase_pinstanceS_ConsoleLog;
}

struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;

// A script.  src: PC_PDB_2019 Script
class Script {
public:
    static bool ToggleGrassFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset);
};

// src: PC_PDB_2019 0x14051e3e0
bool Script::ToggleGrassFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    BGSGrassManager* pManager = BGSGrassManager::GetSingleton();
    NiNode* pGrassNode = pManager->spGrassNode;
    if (pGrassNode) {
        bool bHide = !pGrassNode->GetAppCulled();
        pManager->SetEnabled(!bHide);
        pGrassNode->Unk168(bHide);
        if (bHide) {
            TES::GetSingleton()->RemoveAllGrass();
        } else {
            TES::GetSingleton()->LoadAllGrass();
        }
        ConsoleLog::GetSingleton()->PrintLine("Grass Display %s", !bHide ? "Enabled." : "Disabled.");
    }
    return true;
}
}   // namespace ns_Script_ToggleGrassFunction

// @f4 0x14051e6e0
namespace ns_Script_ToggleEmotionsFunction {
extern char* BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

void ConsoleLog_PrintLine(void* log, const char* format, ...);

// The face generator's "use emotions" switch (BSFaceGenManager singleton, byte at 0x34a4).
inline bool& UseFacialEmotions()
{
    return *reinterpret_cast<bool*>(BSTSingletonSDMBase_pinstanceS_BSFaceGenManager + 0x34a4);
}

// Toggles NPC facial emotions and reports the new state on the console.
// src: New Vegas twin (Cmd_ToggleEmotions_Execute, 0x005b7420)
bool Cmd_ToggleEmotions_Execute()
{
    UseFacialEmotions() = !UseFacialEmotions();
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "NPC Facial Emotions %s", UseFacialEmotions() ? "Enabled." : "Disabled.");
    return true;
}
}   // namespace ns_Script_ToggleEmotionsFunction

// @f4 0x14051e740
namespace ns_Script_TestCode {
// Always true (a trivial override).
bool Script_TestCode()
{
    return true;
}
}   // namespace ns_Script_TestCode

// @f4 0x14051e750
namespace ns_Script_TestDegradeFunction {
// Always true (a trivial override).
bool Script_TestDegradeFunction()
{
    return true;
}
}   // namespace ns_Script_TestDegradeFunction

// @f4 0x14051e760
namespace ns_Script_PrintAILists {
// Always true (a trivial override).
bool Script_PrintAILists()
{
    return true;
}
}   // namespace ns_Script_PrintAILists

// @f4 0x14051e770
namespace ns_Script_PrintNPCDialog {
extern void* BSTSingletonSDMBase_pinstanceS_ProcessLists;

void ProcessLists_PrintActorsInDialog(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool Script_PrintNPCDialog(void* context, void* const& item)
{
    ProcessLists_PrintActorsInDialog(BSTSingletonSDMBase_pinstanceS_ProcessLists, item);
    return true;
}
}   // namespace ns_Script_PrintNPCDialog

// @f4 0x14051e790
namespace ns_Script_CenterOnCellFunction {
struct ScriptCommand;
struct ScriptTarget;
struct Script;
struct ScriptLocals;
struct ScriptOutput;
struct Actor;

struct CommandBuffer
{
    char inlineText[512];
    char* text;
    uint16_t length;
    uint16_t capacity;
};

struct Console
{
    virtual void SetExecuting(bool executing) = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void Execute(const char* text) = 0;
};

extern Actor* pPlayer_2;

bool Script_ParseParameters(const ScriptCommand* command, const uint8_t* data, uint32_t* offset,
                  ScriptTarget* target, ScriptTarget* caller, Script* script, ScriptLocals* locals,
                  char* destination);
void PlayerCharacter_CenterOnCell(Actor* actor, const char* destination, bool immediate);
Console* Console_GetVMBridge(bool create);
void BSStringT_char_512_FixedLengthMemoryManagementPol_Set(CommandBuffer* buffer, const char* text, size_t length);
void BSStringT_char_512_FixedLengthMemoryManagementPol_operator_add_assign(CommandBuffer* buffer, const char* text);

bool Script_CenterOnCellFunction(const ScriptCommand* command, const uint8_t* data, ScriptTarget* target,
                  ScriptTarget* caller, Script* script, ScriptLocals* locals, ScriptOutput* output, uint32_t* offset)
{
    char destination[512] = { 0 };
    if (!Script_ParseParameters(command, data, offset, target, caller, script, locals, destination))
        return false;

    if (destination[0] && destination[1])
    {
        PlayerCharacter_CenterOnCell(pPlayer_2, destination, false);
    }
    else
    {
        Console* console = Console_GetVMBridge(true);
        if (console)
        {
            CommandBuffer buffer;
            buffer.text = 0;
            buffer.length = 0;
            buffer.capacity = 0;
            BSStringT_char_512_FixedLengthMemoryManagementPol_Set(&buffer, "go(\"", 0);
            BSStringT_char_512_FixedLengthMemoryManagementPol_operator_add_assign(&buffer, destination);
            BSStringT_char_512_FixedLengthMemoryManagementPol_operator_add_assign(&buffer, "\")");
            console->SetExecuting(true);
            const char* commandText = "";
            if (buffer.text)
                commandText = buffer.text;
            console->Execute(commandText);
            console->SetExecuting(false);
        }
    }
    return true;
}
}   // namespace ns_Script_CenterOnCellFunction

// @f4 0x14051e8f0
namespace ns_Script_CenterOnExteriorFunction {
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
class TES;
class TESDataHandler;
class TESWorldSpace;
class TESObjectCELL;

extern PlayerCharacter* pPlayer_2;  // the player
extern TES* tes_2;              // the world/cell manager
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;   // the data handler

TESWorldSpace* TES_GetWorldSpace(TES* tes);                                        // the current worldspace
TESWorldSpace* TESDataHandler_GetFormOfTypeAtIndex(TESDataHandler* dataHandler, uint8_t formType, uint32_t index);  // a form of a type
void TES_CancelMasterFileLoads(TES* tes);                                                  // locks the loaded cells
void TES_ResumeMasterFileLoads(TES* tes);                                                  // unlocks them
TESObjectCELL* TESWorldSpace_GetCellFromKey(TESWorldSpace* world, int32_t key);               // a loaded cell by packed coordinates
TESObjectCELL* TESWorldSpace_LoadCell(TESWorldSpace* world, int32_t x, int32_t y);      // a cached cell by coordinates
// Finds or creates the exterior cell at the coordinates of a worldspace.
TESObjectCELL* TESDataHandler_NewCell(TESDataHandler* dataHandler, void* unk, int32_t x, int32_t y, TESWorldSpace* world);
void PlayerCharacter_CenterOnCell(PlayerCharacter* player, void* unk, TESObjectCELL* cell);   // moves the player to a cell

// src: STRING "CenterOnExterior" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Moves the player to the exterior cell at the given coordinates of the current worldspace (or the first worldspace,
// form type 0x4A, when there is none).
bool Cmd_CenterOnExterior_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                  TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                  ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t x = 0;
    int32_t y = 0;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &x, &y)) {
        return false;
    }
    TESWorldSpace* world = TES_GetWorldSpace(tes_2);
    if (!world) {
        world = TESDataHandler_GetFormOfTypeAtIndex(BSTSingletonSDMBase_pinstanceS_TESDataHandler, 0x4A, 0);
        if (!world) {
            return false;
        }
    }
    TES_CancelMasterFileLoads(tes_2);
    TESObjectCELL* cell = TESWorldSpace_GetCellFromKey(world, (static_cast<int16_t>(x) << 16) | static_cast<uint16_t>(y));
    if (!cell) {
        cell = TESWorldSpace_LoadCell(world, x, y);
        if (!cell) {
            cell = TESDataHandler_NewCell(BSTSingletonSDMBase_pinstanceS_TESDataHandler, NULL, x, y, world);
        }
    }
    TES_ResumeMasterFileLoads(tes_2);
    if (cell) {
        PlayerCharacter_CenterOnCell(pPlayer_2, NULL, cell);
    }
    return true;
}
}   // namespace ns_Script_CenterOnExteriorFunction

// @f4 0x14051ea30
namespace ns_Script_CenterOnWorldFunction {
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class TESWorldSpace : public TESForm {
public:
    TESObjectCELL* TESWorldSpace_GetCellFromKey(uint32_t cellKey);         // a loaded cell by packed coordinates
    TESObjectCELL* TESWorldSpace_LoadCell(int32_t x, int32_t y);     // a cell by coordinates
};

// src: reasoned name (public name of the game's world manager singleton).
class TES {
public:
    void TES_CancelMasterFileLoads();                      // locks the cell grid
    void TES_ResumeMasterFileLoads();                      // unlocks it
    void TES_SaveWorld(const char* fileName);  // saves the current Havok world to a file
};

// The game's form data handler; it can create a cell of a worldspace.
class TESDataHandler {
public:
    TESObjectCELL* TESDataHandler_NewCell(void* unk, int32_t x, int32_t y, TESWorldSpace* world);
};

class PlayerCharacter {
public:
    void PlayerCharacter_CenterOnCell(void* unk, TESObjectCELL* cell);  // moves the player to the cell
};

extern TES* tes_2;              // the world manager
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;   // the data handler
extern PlayerCharacter* pPlayer_2;  // the player

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "CenterOnWorld" (short name "COW", help "[COW worldname -10 5]"), opcode 0x168; this is the command's
// execute function, named the way the modding community names command handlers (Cmd_<command>_Execute).
// Moves the player to cell (x, y) of the given worldspace, creating the cell when it is not loaded.
bool Cmd_CenterOnWorld_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                               TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                               uint32_t& offset)
{
    TESWorldSpace* world = NULL;
    int32_t x = 0;
    int32_t y = 0;
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &world, &x, &y) &&
        world && world->cFormType == 0x4A) {
        tes_2->TES_CancelMasterFileLoads();
        TESObjectCELL* cell = world->TESWorldSpace_GetCellFromKey((static_cast<int16_t>(x) << 16) | static_cast<uint16_t>(y));
        if (!cell) {
            cell = world->TESWorldSpace_LoadCell(x, y);
            if (!cell) {
                cell = BSTSingletonSDMBase_pinstanceS_TESDataHandler->TESDataHandler_NewCell(NULL, x, y, world);
            }
        }
        tes_2->TES_ResumeMasterFileLoads();
        if (cell) {
            pPlayer_2->PlayerCharacter_CenterOnCell(NULL, cell);
        }
        return true;
    }
    return false;
}
}   // namespace ns_Script_CenterOnWorldFunction

// @f4 0x14051eb60
namespace ns_Script_ShowRenderPasses {
// Always true (a trivial override).
bool Script_ShowRenderPasses()
{
    return true;
}
}   // namespace ns_Script_ShowRenderPasses

// @f4 0x14051eb70
namespace ns_Script_FreezeRendererAccumulation {
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern const char str_Deprecated_use_TFC_2_instead[];
void ConsoleLog_PrintLine(void*, const char*);

bool Script_FreezeRendererAccumulation()
{
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Deprecated_use_TFC_2_instead);
    return true;
}
}   // namespace ns_Script_FreezeRendererAccumulation

// @f4 0x14051eba0
namespace ns_Script_ToggleOcclusion {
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
extern bool BSShaderManager_bOcclusionQuery;         // whether geometry occlusion queries are enabled

// src: STRING "ToggleOcclusion" (short name "tocc", help "toggle occlusion query for geometry"), opcode 0x185;
// this is the command's execute function.
// Turns occlusion queries for geometry on or off and reports the new state on the console.
bool Script_ToggleOcclusion(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    BSShaderManager_bOcclusionQuery = !BSShaderManager_bOcclusionQuery;
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Occlusion Query : %s", BSShaderManager_bOcclusionQuery ? "on" : "off");
    return true;
}
}   // namespace ns_Script_ToggleOcclusion

// @f4 0x14051ebf0
namespace ns_Script_OutputMemContexts {
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern const char str_OutputMemContexts_is_no_longer_supported[];
void ConsoleLog_PrintLine(void*, const char*);

bool Script_OutputMemContexts()
{
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_OutputMemContexts_is_no_longer_supported);
    return true;
}
}   // namespace ns_Script_OutputMemContexts

// @f4 0x14051ec20
namespace ns_Script_ResetMemContexts {
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern const char str_This_function_deprecated[];
void ConsoleLog_PrintLine(void*, const char*);

bool Script_ResetMemContexts()
{
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_This_function_deprecated);
    return true;
}
}   // namespace ns_Script_ResetMemContexts

// @f4 0x14051f4b0
namespace ns_Script_OutputMemStatsFullWalk {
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

class MemoryManager;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void MemoryManagerFile_ctor(void* report, const char* fileName);                 // opens a memory statistics report file
void MemoryManager_OutputDebugInfo(MemoryManager* manager, void* report, bool unk);     // writes the heap statistics to a report
void MemoryManagerFile_dtor(void* report);                                       // closes the report

// src: STRING "OutputMemStats" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Writes the heap manager's statistics to the given file (default "OutputMemStats.mhd").
bool Cmd_OutputMemStats_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char fileName[512] = "";
    strncpy_s(fileName, sizeof(fileName), "OutputMemStats.mhd", sizeof(fileName) - 1);
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, fileName)) {
        strncpy_s(fileName, sizeof(fileName), "OutputMemStats.mhd", sizeof(fileName) - 1);
    }
    void* report[4];
    MemoryManagerFile_ctor(report, fileName);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_OutputDebugInfo(&MemoryManager_Instance_cbuffer, report, true);
    MemoryManagerFile_dtor(report);
    return true;
}
}   // namespace ns_Script_OutputMemStatsFullWalk

// @f4 0x14051f5d0
namespace ns_Script_SetMemCheckPoint {
// Always true (a trivial override).
bool Script_SetMemCheckPoint()
{
    return true;
}
}   // namespace ns_Script_SetMemCheckPoint

// @f4 0x14051f5e0
namespace ns_Script_GetMemCheckPoint {
// Always true (a trivial override).
bool Script_GetMemCheckPoint()
{
    return true;
}
}   // namespace ns_Script_GetMemCheckPoint

// @f4 0x14051f5f0
namespace ns_Script_IncMemCheckPoint {
// Always true (a trivial override).
bool Script_IncMemCheckPoint()
{
    return true;
}
}   // namespace ns_Script_IncMemCheckPoint

// @f4 0x14051f600
namespace ns_Script_OutputAllocations {
// Always true (a trivial override).
bool Script_OutputAllocations()
{
    return true;
}
}   // namespace ns_Script_OutputAllocations

// @f4 0x14051f610
namespace ns_Script_RunCompaction {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_CleanPools(void*);
void MemoryManager_CleanCompactingStore(void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void bhkWorld_GarbageCollectHavokMemory();

bool Script_RunCompaction()
{
    bhkWorld_GarbageCollectHavokMemory();
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_CleanCompactingStore(MemoryManager_Instance_cbuffer, 0);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_CleanPools(MemoryManager_Instance_cbuffer);
    return true;
}
}   // namespace ns_Script_RunCompaction

// @f4 0x14051f680
namespace ns_Script_ToggleAnimatorCam {
extern void* BSTSingletonSDMBase_pinstanceS_PlayerCamera;

void PlayerCamera_ToggleAnimatorMode(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool Script_ToggleAnimatorCam(void* context, void* const& item)
{
    PlayerCamera_ToggleAnimatorMode(BSTSingletonSDMBase_pinstanceS_PlayerCamera, item);
    return true;
}
}   // namespace ns_Script_ToggleAnimatorCam

// @f4 0x14051f6a0
namespace ns_Script_SetSubgraphToDebug {
// Always true (a trivial override).
bool Script_SetSubgraphToDebug()
{
    return true;
}
}   // namespace ns_Script_SetSubgraphToDebug

// @f4 0x14051f6b0
namespace ns_Script_HavokVDBCapture {
// Always true (a trivial override).
bool Script_HavokVDBCapture()
{
    return true;
}
}   // namespace ns_Script_HavokVDBCapture

// @f4 0x14051f6c0
namespace ns_Script_PlaySyncAnim {
// src: PC_PDB_2019 0x14051f6c0  static bool Script::PlaySyncAnim(...)


void BSFixedString_ctor(BSFixedString* str);
BSFixedString* BSFixedString_ctor_char(BSFixedString* str, const char* text);
void BSFixedString_dtor(BSFixedString* str);
BSFixedString* BSFixedString_operator_assign(BSFixedString* self, const BSFixedString* other);
uint32_t BSFixedString_QLength(const BSFixedString* str);
const char* BSFixedString_QString(const BSFixedString* str);

// One-member holders for the text and id locals of the two console reports (idioms/10: held in a struct,
// they are coloured before the scratch temporaries, which then take rax as the game does).
struct TextBox {
    const char* p;
};

struct IdBox {
    uint32_t v;
};

struct ActionInputData {
    float value;
};

// TESActionData as far as this function touches it (0x60 bytes; the game's base ActionInput has the first fields).
struct LocalActionInput {
    void* vptr;                                   // 0x00
    TESObjectREFR* ref;                           // 0x08
    TESObjectREFR* targetRef;                     // 0x10
    uint64_t unk18;                               // 0x18
    uint64_t unk20;                               // 0x20
    BSFixedString animName;                       // 0x28
    BSFixedString eventName;                      // 0x30
    uint32_t unk38;                               // 0x38
    uint32_t unk3c;                               // 0x3c
    __m128i unk40;                                // 0x40
    uint32_t unk50;                               // 0x50
    uint32_t unk54;                               // 0x54
    uint32_t flags;                               // 0x58
    uint32_t unk5c;                               // 0x5c
};

extern TESObjectREFR* pPlayer_2;
extern void* BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern const char str_Reference_s_08x_does_not_think_event_s_l[];
extern const char str_Target_Reference_s_08x_does_not_think_ev[];
extern const char str_Sync_scene_failed_Perhaps_turning_on_bDi[];
extern uint8_t TESActionData_vftable[];
extern uint8_t BGSActionData_vftable[];

bool Script_ParseParameters(const void* params, const char* name, uint32_t& count,
                   TESObjectREFR* refA, TESObjectREFR* refB, void* script, void* locals, ...);
void ActionInput_ctor(LocalActionInput* self, int priority, TESObjectREFR* ref,
                   void* action, TESObjectREFR* targetRef, ActionInputData data);
bool BGSSynchronizedAnimationManager_InspectAction(void* manager, LocalActionInput* input);
void ActionInput_SetRef(LocalActionInput* input, TESObjectREFR* ref);
void ActionInput_SetTargetRef(LocalActionInput* input, TESObjectREFR* ref);
bool BGSSynchronizedAnimationManager_IsSynchronizedEvent(void* manager, TESObjectREFR* ref, const BSFixedString& str);
void ConsoleLog_PrintLine(void* logger, const char* format, ...);
bool TESActionData_DoIt(LocalActionInput* input);
void ActionInput_dtor(LocalActionInput* input);

bool Script_PlaySyncAnim(const void* params, const char* scriptName,
                   TESObjectREFR* refA, TESObjectREFR* refB,
                   void* script, void* locals, float& outFloat, uint32_t& outCount)
{
    bool result;
    ActionInputData inputData;
    char animEvent[0x200];
    TESObjectREFR* extracted = 0;
    LocalActionInput input;
    BSFixedString tempName;

    if (!refA ||
        !Script_ParseParameters(params, scriptName, outCount, refA, refB, script, locals,
                       animEvent, &extracted))
        return false;

    inputData.value = 0.0f;
    ActionInput_ctor(&input, 0, extracted ? extracted : pPlayer_2, 0, refA, inputData);

    BSFixedString_ctor(&input.animName);
    BSFixedString_ctor(&input.eventName);
    input.unk40 = _mm_castps_si128(_mm_setzero_ps());
    input.vptr = TESActionData_vftable;
    input.unk38 = 0;
    input.unk50 = 0;
    input.flags = 0;
    BSFixedString_operator_assign(&input.animName, BSFixedString_ctor_char(&tempName, animEvent));
    BSFixedString_dtor(&tempName);
    input.flags = 2;
    BGSSynchronizedAnimationManager_InspectAction(BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager, &input);

    if (BSFixedString_QLength(&input.eventName) == 0)
    {
        TESObjectREFR* held = input.ref;
        if (held)
            held->IncRefCount();

        ActionInput_SetRef(&input, input.targetRef);
        ActionInput_SetTargetRef(&input, held);
        BGSSynchronizedAnimationManager_InspectAction(BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager, &input);

        if (BSFixedString_QLength(&input.eventName) == 0)
        {
            ActionInput_SetTargetRef(&input, input.ref);
            ActionInput_SetRef(&input, held);
        }

        if (held)
            held->DecRefCount();
    }

    if (BSFixedString_QLength(&input.eventName) == 0)
    {
        result = false;
        if (BGSSynchronizedAnimationManager_IsSynchronizedEvent(BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager, input.ref, input.animName) || !input.ref)
        {
            TESObjectREFR* ref = input.targetRef;
            if (ref)
            {
                TextBox text = { BSFixedString_QString(&input.animName) };
                void* logger = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
                IdBox id = { input.targetRef->iFormID };
                const char* name = ref->GetFormEditorID();
                ConsoleLog_PrintLine(logger, str_Target_Reference_s_08x_does_not_think_ev, name, id.v, text.p);
            }
        }
        else
        {
            TESObjectREFR* ref = input.ref;
            TextBox text = { BSFixedString_QString(&input.animName) };
            void* logger = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            IdBox id = { input.ref->iFormID };
            const char* name = ref->GetFormEditorID();
            ConsoleLog_PrintLine(logger, str_Reference_s_08x_does_not_think_event_s_l, name, id.v, text.p);
        }
    }
    else
    {
        result = TESActionData_DoIt(&input);
        if (!result)
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Sync_scene_failed_Perhaps_turning_on_bDi);
    }

    input.vptr = BGSActionData_vftable;
    BSFixedString_dtor(&input.eventName);
    BSFixedString_dtor(&input.animName);
    ActionInput_dtor(&input);
    return result;
}
}   // namespace ns_Script_PlaySyncAnim

// @f4 0x14051f9d0
namespace ns_Script_AddWatchAddress {
// Always true (a trivial override).
bool Script_AddWatchAddress()
{
    return true;
}
}   // namespace ns_Script_AddWatchAddress

// @f4 0x14051f9e0
namespace ns_Script_RemoveWatchAddress {
// Always true (a trivial override).
bool Script_RemoveWatchAddress()
{
    return true;
}
}   // namespace ns_Script_RemoveWatchAddress

// @f4 0x14051f9f0
namespace ns_Script_OutputTextureUseMap {
// Always true (a trivial override).
bool Script_OutputTextureUseMap()
{
    return true;
}
}   // namespace ns_Script_OutputTextureUseMap

// @f4 0x14051fa00
namespace ns_Script_OutputArchiveProfile {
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

bool ArchiveManager_OutputProfileStats(const char* fileName);  // writes the archive profile to a file; false when profiling is off

// src: STRING "OutputArchiveProfile" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Writes the archive profile to the given file (default "ArchiveProfile.txt", ".txt" appended when missing).
bool Cmd_OutputArchiveProfile_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                      TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                      ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char fileName[512];
    strcpy_s(fileName, sizeof(fileName), "ArchiveProfile.txt");
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, fileName)) {
        strcpy_s(fileName, sizeof(fileName), "ArchiveProfile.txt");
    }
    if (!strstr(fileName, ".txt")) {
        strcat_s(fileName, sizeof(fileName), ".txt");
    }
    if (ArchiveManager_OutputProfileStats(fileName)) {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Outputting Archive profile to file %s", fileName);
    } else {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Archive profiling is not enabled");
    }
    return true;
}
}   // namespace ns_Script_OutputArchiveProfile

// @f4 0x14051fb20
namespace ns_Script_QuitGame {
uint64_t ConsoleLog_PrintLine(uint64_t, uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern unsigned char str_Bye[];
extern uint64_t appMain;

uint8_t Script_QuitGame()
{
    const uint64_t value1 = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
    ConsoleLog_PrintLine(value1, reinterpret_cast<uintptr_t>(str_Bye));
    const uint64_t value3 = appMain;
    *reinterpret_cast<uint8_t*>(value3 + 0x24) = 1;
    return 1;
}
}   // namespace ns_Script_QuitGame

// @f4 0x14051fb50
namespace ns_Script_Screenshot {
extern void* BSTSingletonSDMBase_pinstanceS_MenuControls;
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

void ConsoleLog_PrintLine(void*, const char*);
void MenuControls_QueueScreenshot(void*);

bool Script_Screenshot()
{
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "Taking screenshot.");
    MenuControls_QueueScreenshot(BSTSingletonSDMBase_pinstanceS_MenuControls);
    return true;
}
}   // namespace ns_Script_Screenshot

// @f4 0x14051fb80
namespace ns_Script_SaveIniFiles {
template <class T>
struct SettingTAccess : SettingT<T> {
    static T* Get() {
        SettingT<T>::InitCollection();
        return SettingT<T>::pCollection;
    }
};

struct CollectionAccess : SettingCollection<Setting> {
    void DoWrite(const char* file) {
        if (file) {
            if (file != pSettingFile) {
                strcpy_s(pSettingFile, 260, file);
            }
        } else {
            pSettingFile[0] = 0;
        }
        if (Open(true)) {
            WriteSettings();
            Close();
        }
    }
};

bool Script_SaveIniFiles() {
    ((CollectionAccess*)(SettingCollection<Setting>*)SettingTAccess<INISettingCollection>::Get())->DoWrite(
        SettingTAccess<INISettingCollection>::Get()->pSettingFile);
    ((CollectionAccess*)(SettingCollection<Setting>*)SettingTAccess<INIPrefSettingCollection>::Get())->DoWrite(
        SettingTAccess<INIPrefSettingCollection>::Get()->pSettingFile);
    return true;
}
}   // namespace ns_Script_SaveIniFiles

// @f4 0x14051fc50
namespace ns_Script_DPageSnapshot {
// Always true (a trivial override).
bool Script_DPageSnapshot()
{
    return true;
}
}   // namespace ns_Script_DPageSnapshot

// @f4 0x14051fc60
namespace ns_Script_OutputFixedStringTable {
// Always true (a trivial override).
bool Script_OutputFixedStringTable()
{
    return true;
}
}   // namespace ns_Script_OutputFixedStringTable

// @f4 0x14051fc70
namespace ns_Script_RevertWorld {
extern void* pSaveLoadGame;

void BGSSaveLoadGame_RevertCurrentChanges(void*, int, int);

bool Script_RevertWorld()
{
    BGSSaveLoadGame_RevertCurrentChanges(pSaveLoadGame, 0, 0);
    return true;
}
}   // namespace ns_Script_RevertWorld

// @f4 0x14051fca0
namespace ns_Script_ToggleDetectionStats {
// src: PC_PDB_2019 0x14051fca0

struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;

template <unsigned int INDEX_BITS, unsigned int FLAG_BITS>
class BSUntypedPointerHandle
{
public:
	unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class HandleManager;

template <class T, class Manager>
struct BSPointerHandleManagerInterface
{
	static BSPointerHandle<T> CreateHandle(T* apRef);
};

class Actor
{
public:
	unsigned char pad00[0x28];
	unsigned int uiRefCount;   // 28

	unsigned int QRefCount() const { return uiRefCount & 0x3FF; }
};

struct DetectionDebugData
{
	unsigned char pad00[0x2C];
	BSPointerHandle<Actor> hStatsActor;   // 2C
	bool bPrintStats;                     // 30
	bool bShowStats;                      // 31
};

class ConsoleLog
{
public:
	void PrintLine(const char* apFormat, ...);
};

extern DetectionDebugData* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern Actor* pPlayer_2;
extern BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern const char str_On[];
extern const char str_Off[];
extern __declspec(thread) bool Script_m_bSystemOutput;

class Script
{
public:
	static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
	static bool ToggleDetectionStats(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

inline BSPointerHandle<Actor> GetActorHandle(Actor* apActor)
{
	if (apActor && apActor->QRefCount() == 0)
		return BSUntypedPointerHandle_21_5_hNull;
	return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(apActor);
}

bool Script::ToggleDetectionStats(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
	BSTSingletonSDMBase_pinstanceS_ProcessLists->bShowStats = !BSTSingletonSDMBase_pinstanceS_ProcessLists->bShowStats;
	Actor* pactor = 0;
	if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pactor))
		return false;
	if (!pactor)
		pactor = pPlayer_2;
	BSTSingletonSDMBase_pinstanceS_ProcessLists->hStatsActor = GetActorHandle(pactor);
	if (Script_m_bSystemOutput)
		BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("AI Detection stats printing is  %s", BSTSingletonSDMBase_pinstanceS_ProcessLists->bShowStats ? str_On : str_Off);
	return true;
}
}   // namespace ns_Script_ToggleDetectionStats

// @f4 0x14051fdb0
namespace ns_Script_SetTargetRefraction {
struct SCRIPT_PARAMETER;  // src: PDB 1.10.155

extern "C" unsigned char TESObjectREFR_RTTI_Type_Descriptor[];   // RTTI type descriptor of the reference's class
extern "C" unsigned char Actor_RTTI_Type_Descriptor[];   // RTTI type descriptor of the actor class
extern "C" const char str_s_refraction_has_been_set_to_f[];      // "%s refraction has been set to %f"
extern "C" void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;             // g_console
extern "C" void* pPlayer_2;             // pPlayer.m_pObject
extern __declspec(thread) unsigned char Script_m_bSystemOutput;  // console output enabled

typedef void* (__fastcall* Get3DFn)(void* pObject);
typedef void (__fastcall* SetRefractionFn)(void* pObject, bool bOn, float amount);

// Runtime helper behind dynamic_cast: object, vtable delta, source and target
// type descriptors, reference flag.
extern "C" void* RTDynamicCast(void* pObject, int iVfDelta, void* pSrcType, void* pTgtType, int bIsReference);
extern "C" bool Script_ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                              unsigned int* auiOffset, void* apRefObject, void* apContainer,
                              void* apScript, void* apScriptLocals, float* afReturnValue);
extern "C" const char* TESObjectREFR_GetBaseFullName(void* apRefObject);
extern "C" void ConsoleLog_PrintLine(void* pConsole, const char* pFormat, ...);
extern "C" void BSLightingShaderProperty_SetRefractionRecurse(void* pObject, bool bFlag, float amount, bool bRecurse);

// Script::SetTargetRefraction  // src: PDB 1.10.155
bool Script_SetTargetRefraction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                   void* apRefObject, void* apContainer, void* apScript,
                   void* apScriptLocals, float* afReturnValue, unsigned int* auiOffset)
{
    void* pNode;
    float famount[4];
    void* pObject = apRefObject;

    famount[0] = 0.0f;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, pObject, apContainer,
                       apScript, apScriptLocals, famount))
        return false;

    float amount = famount[0];
    if (pObject == nullptr)
        pObject = pPlayer_2;

    // Clamp the parsed strength into [0, 1].
    if (!(amount >= 1.0f))
    {
        if (!(amount > 0.0f))
            amount = 0.0f;
    }
    else
    {
        amount = 1.0f;
    }

    famount[0] = amount;
    bool bOn = amount > 0.0f;

    // The reference itself carries the refraction when it is an actor.
    void* pActor = RTDynamicCast(pObject, 0, TESObjectREFR_RTTI_Type_Descriptor, Actor_RTTI_Type_Descriptor, 0);
    if (pActor != nullptr)
    {
        ((SetRefractionFn)(*(void***)pActor)[0x740 / 8])(pActor, bOn, famount[0]);
    }
    else if (pObject != nullptr)
    {
        // Otherwise walk the reference's shader property tree.
        void** pVtable = *(void***)pObject;
        pNode = ((Get3DFn)pVtable[0x460 / 8])(pObject);
        if (pNode != nullptr)
        {
            BSLightingShaderProperty_SetRefractionRecurse(pNode, false, 0.0f, false);
            BSLightingShaderProperty_SetRefractionRecurse(pNode, false, 0.0f, true);
            BSLightingShaderProperty_SetRefractionRecurse(pNode, bOn, famount[0], false);
        }
    }

    if (Script_m_bSystemOutput != 0 && pObject != nullptr)
    {
        void* pConsole = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
        ConsoleLog_PrintLine(pConsole, str_s_refraction_has_been_set_to_f, TESObjectREFR_GetBaseFullName(pObject), famount[0]);
    }

    return true;
}
}   // namespace ns_Script_SetTargetRefraction

// @f4 0x14051ff60
namespace ns_Script_SetTargetFalloff {
struct CommandParameter;
struct ObjectReference;
struct Script;
struct ScriptLocals;
struct Console;

struct AxisScales
{
    float x;
    float y;
    float z;
    float uniform;

    void Multiply(float direction)
    {
        x *= direction;
        y *= direction;
        z *= direction;
        uniform *= direction;
    }
};

extern AxisScales NiColorA_WHITE;
extern Console* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern __declspec(thread) bool Script_m_bSystemOutput;

bool Script_ParseParameters(const CommandParameter* parameters, const void* scriptData,
    uint32_t* opcodeOffset, ObjectReference* reference, ObjectReference* container,
    Script* script, ScriptLocals* locals, ...);
void ConsoleLog_PrintLine(Console* console, const char* message, ...);

bool Script_SetTargetFalloff(const CommandParameter* parameters, const void* scriptData,
    ObjectReference* reference, ObjectReference* container, Script* script,
    ScriptLocals* locals, double* result, uint32_t* opcodeOffset)
{
    if (reference)
    {
        AxisScales scales = NiColorA_WHITE;
        scales.Multiply(-1.0f);
        if (!Script_ParseParameters(parameters, scriptData, opcodeOffset,
                reference, container, script, locals, &scales.x, &scales.y, &scales.z, &scales.uniform))
            return false;
    }
    else if (Script_m_bSystemOutput)
    {
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "No Reference Selected");
    }
    return true;
}
}   // namespace ns_Script_SetTargetFalloff

// @f4 0x140520060
namespace ns_Script_SetTargetDOF {
uint64_t ConsoleLog_PrintLine(uint64_t, uint64_t);

extern __declspec(thread) uint8_t Script_m_bSystemOutput;
extern uint64_t BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern unsigned char str_This_function_is_no_longer_supported[];

uint8_t Script_SetTargetDOF()
{
    const uint8_t value281 = Script_m_bSystemOutput;
    if (!(value281 == 0)) {
        const uint64_t value341 = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
        ConsoleLog_PrintLine(value341, reinterpret_cast<uintptr_t>(str_This_function_is_no_longer_supported));
    }
    return 1;
}
}   // namespace ns_Script_SetTargetDOF

// @f4 0x1405200b0
namespace ns_Script_ToggleFullScreenMotionBlur {
// Always true (a trivial override).
bool Script_ToggleFullScreenMotionBlur()
{
    return true;
}
}   // namespace ns_Script_ToggleFullScreenMotionBlur

// @f4 0x1405200c0
namespace ns_Script_SetTrilinearThreshold {
extern __declspec(thread) bool Script_m_bSystemOutput;
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

void ConsoleLog_PrintLine(void* log, const char* format, ...);
bool Script_ParseParameters(void* a, void* b, void* c, void* d, void* e, void* f, void* g, float* h);

bool Script_SetTrilinearThreshold(void* a, void* b, void* c, void* d, void* e, void* f, void* g, void* h)
{
    float value = 0.0f;
    bool result = Script_ParseParameters(a, b, h, c, d, e, f, &value);
    if (!result) {
        return result;
    }
    if (Script_m_bSystemOutput) {
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "This function not supported");
    }
    return true;
}
}   // namespace ns_Script_SetTrilinearThreshold

// @f4 0x140520150
namespace ns_Script_SetVelFunction {
class NiAVObject;

// src: PC_PDB_2019 NiPoint3
class NiPoint3 {
public:
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}

    float x;
    float y;
    float z;
};

// src: PC_PDB_2019 TESObjectREFR (the virtual function this function calls)
class TESObjectREFR {
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual void Unk1d0();
    virtual void Unk1d8();
    virtual void Unk1e0();
    virtual void Unk1e8();
    virtual void Unk1f0();
    virtual void Unk1f8();
    virtual void Unk200();
    virtual void Unk208();
    virtual void Unk210();
    virtual void Unk218();
    virtual void Unk220();
    virtual void Unk228();
    virtual void Unk230();
    virtual void Unk238();
    virtual void Unk240();
    virtual void Unk248();
    virtual void Unk250();
    virtual void Unk258();
    virtual void Unk260();
    virtual void Unk268();
    virtual void Unk270();
    virtual void Unk278();
    virtual void Unk280();
    virtual void Unk288();
    virtual void Unk290();
    virtual void Unk298();
    virtual void Unk2a0();
    virtual void Unk2a8();
    virtual void Unk2b0();
    virtual void Unk2b8();
    virtual void Unk2c0();
    virtual void Unk2c8();
    virtual void Unk2d0();
    virtual void Unk2d8();
    virtual void Unk2e0();
    virtual void Unk2e8();
    virtual void Unk2f0();
    virtual void Unk2f8();
    virtual void Unk300();
    virtual void Unk308();
    virtual void Unk310();
    virtual void Unk318();
    virtual void Unk320();
    virtual void Unk328();
    virtual void Unk330();
    virtual void Unk338();
    virtual void Unk340();
    virtual void Unk348();
    virtual void Unk350();
    virtual void Unk358();
    virtual void Unk360();
    virtual void Unk368();
    virtual void Unk370();
    virtual void Unk378();
    virtual void Unk380();
    virtual void Unk388();
    virtual void Unk390();
    virtual void Unk398();
    virtual void Unk3a0();
    virtual void Unk3a8();
    virtual void Unk3b0();
    virtual void Unk3b8();
    virtual void Unk3c0();
    virtual void Unk3c8();
    virtual void Unk3d0();
    virtual void Unk3d8();
    virtual void Unk3e0();
    virtual void Unk3e8();
    virtual void Unk3f0();
    virtual void Unk3f8();
    virtual void Unk400();
    virtual void Unk408();
    virtual void Unk410();
    virtual void Unk418();
    virtual void Unk420();
    virtual void Unk428();
    virtual void Unk430();
    virtual void Unk438();
    virtual void Unk440();
    virtual void Unk448();
    virtual void Unk450();
    virtual void Unk458();
    virtual NiAVObject* Unk460() const;
};

// src: PC_PDB_2019 bhkUtilFunctions, f4decomp_symbols.json
namespace bhkUtilFunctions {
void AddVelocity(NiAVObject* apObject, const NiPoint3& arVelocity, bool abRecurse);
}

struct SCRIPT_PARAMETER;
class ScriptLocals;

// A script.  src: PC_PDB_2019 Script, f4decomp_symbols.json
class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, uint32_t& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool SetVelFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset);
};

// src: PC_PDB_2019 0x140520150
bool Script::SetVelFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    char cAxis;
    float fPos = 0.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &cAxis, &fPos)) {
        return false;
    }
    if (apRefObject) {
        NiPoint3 pos(0.0f, 0.0f, 0.0f);
        switch (cAxis) {
        case 'X':
            pos.x = fPos;
            break;
        case 'Y':
            pos.y = fPos;
            break;
        case 'Z':
            pos.z = fPos;
            break;
        }
        bhkUtilFunctions::AddVelocity(apRefObject->Unk460(), pos, true);
    }
    return true;
}
}   // namespace ns_Script_SetVelFunction

// @f4 0x1405204a0
namespace ns_Script_ToggleRefractionDebug {
extern bool BSShaderAccumulator_bShowRefractionDebugTexture; // a debug toggle

// Reasoned: a console command that flips the toggle.
bool Script_ToggleRefractionDebug()
{
    BSShaderAccumulator_bShowRefractionDebugTexture = !BSShaderAccumulator_bShowRefractionDebugTexture;
    return true;
}
}   // namespace ns_Script_ToggleRefractionDebug

// @f4 0x1405204c0
namespace ns_Script_ToggleCombatAI {
struct ConsoleLogger;

extern bool CombatController_bProcessCombat;
extern __declspec(thread) bool Script_m_bSystemOutput;
extern ConsoleLogger* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

void ConsoleLog_PrintLine(ConsoleLogger* logger, const char* format, ...);

bool Script_ToggleCombatAI()
{
    CombatController_bProcessCombat = !CombatController_bProcessCombat;
    if (Script_m_bSystemOutput)
    {
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "All Combat AI processing is %s",
                      CombatController_bProcessCombat ? "On" : "Off");
    }
    return true;
}
}   // namespace ns_Script_ToggleCombatAI

// @f4 0x140520530
namespace ns_Script_ToggleGamePause {
struct Script_ToggleGamePause_State
{
    uint8_t unk00[0x2a];
    bool    flag; // 0x2a
};

extern Script_ToggleGamePause_State* appMain;

// Reasoned: a console command that flips a flag of the global state.
bool Script_ToggleGamePause()
{
    Script_ToggleGamePause_State* state = appMain;
    state->flag = !state->flag;
    return true;
}
}   // namespace ns_Script_ToggleGamePause

// @f4 0x140520550
namespace ns_Script_StepOneFrame {
extern uint64_t appMain;

uint8_t Script_StepOneFrame()
{
    const uint64_t value1 = appMain;
    *reinterpret_cast<uint8_t*>(value1 + 0x2b) = 1;
    const uint64_t value3 = appMain;
    *reinterpret_cast<uint8_t*>(value3 + 0x2a) = 0;
    return 1;
}
}   // namespace ns_Script_StepOneFrame

// @f4 0x140520570
namespace ns_Script_ToggleFlyCam {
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

class PlayerCamera;

extern bool bFXCamEnabled;            // whether the FX camera is active
extern char* appMain;           // an object whose byte at +0x2A is cleared by mode 99
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;   // the player camera
extern bool bcameraPreviouslyEnabled;            // a camera flag saved before entering the fly camera
extern void* BSTSingletonSDMBase_pinstanceS_ControlMap;           // the input layer toggled with the fly camera

// The camera's virtual functions up to slot 2 (vtable offset 0x10); the earlier slots are not used here.
class PlayerCameraVirtuals2 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02(bool unk);  // 2
};

bool PlayerCamera_QCameraEquals(PlayerCamera* camera, uint32_t state);   // whether the camera is in a state
void PlayerCamera_ToggleFreeCameraMode(PlayerCamera* camera, bool unk);         // toggles the fly camera
void ControlMap_PushInputContext(void* layer, uint32_t flags);            // enables input for a layer
void ControlMap_PopInputContext(void* layer, uint32_t flags);            // disables input for a layer

// src: STRING "ToggleFlyCam" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Toggles the free-flying camera (camera state 3), refusing while the FX camera is active. Mode 99 only clears a flag;
// modes 4, 6 and 41 do nothing.
bool Cmd_ToggleFlyCam_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                              TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                              ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t mode = 0;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &mode)) {
        return false;
    }
    if (bFXCamEnabled) {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Exit FX cam (tfxc) before using fly cam.");
        return false;
    }
    if (mode == 99) {
        appMain[0x2A] = 0;
        return true;
    }
    switch (mode) {
    case 4:
    case 6:
    case 41:
        return true;
    }
    if (!PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_PlayerCamera, 3)) {
        bcameraPreviouslyEnabled = reinterpret_cast<bool*>(BSTSingletonSDMBase_pinstanceS_PlayerCamera)[0x30];
    }
    PlayerCamera_ToggleFreeCameraMode(BSTSingletonSDMBase_pinstanceS_PlayerCamera, mode == 1 || mode == 2 || mode == 5);
    const bool flying = PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_PlayerCamera, 3);
    reinterpret_cast<PlayerCameraVirtuals2*>(BSTSingletonSDMBase_pinstanceS_PlayerCamera)->Unk02(flying || bcameraPreviouslyEnabled);
    if (flying) {
        ControlMap_PushInputContext(BSTSingletonSDMBase_pinstanceS_ControlMap, 10);
    } else {
        ControlMap_PopInputContext(BSTSingletonSDMBase_pinstanceS_ControlMap, 10);
    }
    return true;
}
}   // namespace ns_Script_ToggleFlyCam

// @f4 0x1405206d0
namespace ns_Script_ToggleFXCam {
// Parses the command's arguments into the supplied outputs.  src: reasoned name
extern "C" bool Script_ParseParameters(void* pArgs, void* pStream, void* pCursor,
                              void* pOut0, void* pOut1, void* pOut2, void* pOut3);

// The water-shader object whose byte at +0x30 is saved and restored.
// src: reasoned name
struct WaterShader {
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10(uint8_t ucValue);
};

// The FX camera state.  src: reasoned name
extern "C" uint8_t bFXCamEnabled;
// The saved water-shader value.  src: reasoned name
extern "C" uint8_t bFXCam_RestorePlayerCamState;
// The water-shader object.  src: reasoned name
extern "C" WaterShader* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
// The shader-define manager.  src: reasoned name
extern "C" void* BSTSingletonSDMBase_pinstanceS_ControlMap;
// The water shader settings block.  src: reasoned name
extern "C" float appTimer[];
// The modifier value used when the effect is disabled.  src: reasoned name
extern "C" float real_3f800000;
// The delta time applied after the change.  src: reasoned name
extern "C" float appTimer_fDelta;

// Switches the shader define on.  src: reasoned name
extern "C" void ControlMap_PushInputContext(void* pManager, int32_t iDefine);
// Switches the shader define off.  src: reasoned name
extern "C" void ControlMap_PopInputContext(void* pManager, int32_t iDefine);
// Applies a setting change to the shader manager.  src: reasoned name
extern "C" void PlayerCamera_ToggleFreeCameraMode(WaterShader* pShader, uint8_t ucFlag);

// Sets the water shader strength and pushes it to the renderer.
// src: reasoned name
extern "C" void BSTimer_SetGlobalTimeMultiplier(float* pSettings, float fValue, bool bApply);
// Advances the renderer by the given delta time.  src: reasoned name
extern "C" void bhkWorld_SetDeltaTime(float fDelta, int32_t iArg, int32_t iArg2);

// ModWaterShader (mws): toggles the water shader settings.
// src: console command table ("ModWaterShader", "Modifies water shader settings")
bool Script_ToggleFXCam(void* pArgs, void* pStream, void* pOut0, void* pOut1,
                   void* pOut2, void* pOut3, void* pUnused, void* pCursor)
{
    if (!Script_ParseParameters(pArgs, pStream, pCursor, pOut0, pOut1, pOut2, pOut3))
        return false;

    bFXCamEnabled = (bFXCamEnabled == 0);
    PlayerCamera_ToggleFreeCameraMode(BSTSingletonSDMBase_pinstanceS_PlayerCamera, 0);

    if (bFXCamEnabled != 0)
    {
        ControlMap_PushInputContext(BSTSingletonSDMBase_pinstanceS_ControlMap, 0x0a);
        bFXCam_RestorePlayerCamState = ((uint8_t*)BSTSingletonSDMBase_pinstanceS_PlayerCamera)[0x30];
        BSTSingletonSDMBase_pinstanceS_PlayerCamera->Unknown10(1);
    }
    else
    {
        ControlMap_PopInputContext(BSTSingletonSDMBase_pinstanceS_ControlMap, 0x0a);
        BSTSingletonSDMBase_pinstanceS_PlayerCamera->Unknown10(bFXCam_RestorePlayerCamState);
    }

    BSTimer_SetGlobalTimeMultiplier(appTimer, bFXCamEnabled != 0 ? 0.0f : real_3f800000, true);
    bhkWorld_SetDeltaTime(appTimer_fDelta, 0, 0);

    return true;
}
}   // namespace ns_Script_ToggleFXCam

// @f4 0x1405207b0
namespace ns_Script_ToggleMapCamera {
// Always true (a trivial override).
bool Script_ToggleMapCamera()
{
    return true;
}
}   // namespace ns_Script_ToggleMapCamera

// @f4 0x1405207c0
namespace ns_Script_TogglePathingInfoFunction {
// Always true (a trivial override).
bool Script_TogglePathingInfoFunction()
{
    return true;
}
}   // namespace ns_Script_TogglePathingInfoFunction

// @f4 0x1405207d0
namespace ns_Script_ToggleNavmeshInfos {
// Always true (a trivial override).
bool Script_ToggleNavmeshInfos()
{
    return true;
}
}   // namespace ns_Script_ToggleNavmeshInfos

// @f4 0x1405207e0
namespace ns_Script_SetFreeCameraSpeedMult {
struct ScriptParameter;
struct ObjectReference;
struct Script;
struct ScriptLocals;

struct FloatSetting
{
    const void* dispatch;
    float value;
    const char* name;
};

extern FloatSetting fFreeCameraTranslationSpeed_G;
extern FloatSetting fFreeCameraRotationSpeed_G;

bool Script_ParseParameters(const ScriptParameter* parameters, const uint8_t* bytecode, uint32_t* offset,
                   ObjectReference* subject, ObjectReference* container, Script* script,
                   ScriptLocals* locals, ...);
void SettingHandlerMap_SettingUpdated(FloatSetting* setting);

bool Script_SetFreeCameraSpeedMult(const ScriptParameter* parameters, const uint8_t* bytecode,
                   ObjectReference* subject, ObjectReference* container, Script* script,
                   ScriptLocals* locals, double* result, uint32_t* offset)
{
    float secondValue = fFreeCameraRotationSpeed_G.value;
    float firstValue;
    bool extracted = Script_ParseParameters(parameters, bytecode, offset, subject, container, script, locals,
                                  &firstValue, &secondValue);
    if (!extracted)
        return extracted;

    fFreeCameraTranslationSpeed_G.value = firstValue;
    SettingHandlerMap_SettingUpdated(&fFreeCameraTranslationSpeed_G);
    fFreeCameraRotationSpeed_G.value = secondValue;
    SettingHandlerMap_SettingUpdated(&fFreeCameraRotationSpeed_G);
    return true;
}
}   // namespace ns_Script_SetFreeCameraSpeedMult

// @f4 0x140520880
namespace ns_Script_ToggleTestLight {
// src: PC_PDB_2019 0x140520880
// Script::ToggleTestLight -- shared console command that toggles a test light.

struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;
class NiCamera;

class ShadowSceneNode {
public:
    void EnableTestLight(unsigned int, NiCamera*, float, float);
};

extern "C" {
    extern char Main_spWorldRoot[];
    extern char BSShaderManager_St[];
}

namespace Script_ParseParameters {
    struct Params { int a; };
}

class Script {
public:
    static bool ParseParameters(SCRIPT_PARAMETER const*, char const*, unsigned int&,
        TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, ...);
    static bool ToggleTestLight(SCRIPT_PARAMETER const*, char const*,
        TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, float&, unsigned int&);
};

bool Script::ToggleTestLight(SCRIPT_PARAMETER const* apParameters, char const* apCompiledParams,
    TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
    ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    unsigned int uiindex = 0;
    float fradius = -1.0f;
    float fmagnitude = -1.0f;

    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
        apContainer, apScript, apScriptLocals, &uiindex, &fradius, &fmagnitude))
        return false;

    ShadowSceneNode* node = *(ShadowSceneNode**)BSShaderManager_St;
    void* scene = *(void**)Main_spWorldRoot;
    NiCamera* camera = *(NiCamera**)((char*)scene + 0x140);
    node->EnableTestLight(uiindex, camera, fradius, fmagnitude);
    return true;
}
}   // namespace ns_Script_ToggleTestLight

// @f4 0x140520930
namespace ns_Script_ToggleMultibound {
// Always true (a trivial override).
bool Script_ToggleMultibound()
{
    return true;
}
}   // namespace ns_Script_ToggleMultibound

// @f4 0x140520cb0
namespace ns_Script_SetGlobalRadialBlur {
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
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes command results to the console

// A running image-space modifier instance; only its flags are touched here.
struct NiPoint2 {
    float x;
    float y;

    NiPoint2(float initialX, float initialY) : x(initialX), y(initialY) {}
};

struct ImageSpaceModifierInstance {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t flags;  // 24
};

void ImageSpaceModifierInstance_Stop(ImageSpaceModifierInstance* instance);  // stops a modifier instance

// Starts a radial blur modifier instance.
ImageSpaceModifierInstance* ImageSpaceModifierInstanceRB_Trigger(float strength, float rampUp, float start, float rampDown, float downStart,
                                          const NiPoint2& center, float unk);

extern ImageSpaceModifierInstance* pmod;  // the radial blur started from the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetGlobalRadialBlur" (short name "sgrb", help "Set parameters for the global radial blur"), opcode
// 0x1d4; this is the command's execute function, named the way the modding community names command handlers
// (Cmd_<command>_Execute).
// Replaces the console's global radial blur with one built from the five arguments, centred on the screen (0.5, 0.5).
bool Cmd_SetGlobalRadialBlur_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                     TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                     ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    if (pmod) {
        ImageSpaceModifierInstance_Stop(pmod);
        pmod = NULL;
    }
    float strength;
    float rampUp;
    float start;
    float rampDown;
    float downStart;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &strength,
                       &rampUp, &start, &rampDown, &downStart)) {
        if (Script_m_bSystemOutput) {
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("SetGlobalRadialBlur strength rampup start rampdown downstart");
        }
        return false;
    }
    pmod = ImageSpaceModifierInstanceRB_Trigger(strength, rampUp, start, rampDown, downStart, NiPoint2(0.5f, 0.5f), 0.0f);
    if (pmod) {
        pmod->flags |= 1;
    }
    return true;
}
}   // namespace ns_Script_SetGlobalRadialBlur

// @f4 0x140520e10
namespace ns_Script_ToggleBoundVisGeometry {
// Always true (a trivial override).
bool Script_ToggleBoundVisGeometry()
{
    return true;
}
}   // namespace ns_Script_ToggleBoundVisGeometry

// @f4 0x140520e20
namespace ns_Script_ToggleEOFImageSpace {
extern bool ImageSpaceManager_bEOFEnabled; // a debug toggle

// Reasoned: a console command that flips the toggle.
bool Script_ToggleEOFImageSpace()
{
    ImageSpaceManager_bEOFEnabled = !ImageSpaceManager_bEOFEnabled;
    return true;
}
}   // namespace ns_Script_ToggleEOFImageSpace

// @f4 0x1405211e0
namespace ns_Script_ExportPerfTrackingData {
// Always true (a trivial override).
bool Script_ExportPerfTrackingData()
{
    return true;
}
}   // namespace ns_Script_ExportPerfTrackingData

// @f4 0x140521410
namespace ns_Script_GetActorValueInfoFunction {
// GetValueInfo console command: prints how an actor value of the selected reference is made up (current and base
// value, base value components, modifiers and, for the player, the level-up value).

class TESForm
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual const char* GetFullName(); // 1D0

    void* sourceFiles;        // 08
    uint32_t flags;           // 10
    uint32_t formID;          // 14
    uint16_t inGameFormFlags; // 18
    uint8_t formType;         // 1A
};

class ActorValueInfo : public TESForm
{
};

// The interface through which a form's actor values are read.
class ActorValueOwner
{
public:
    enum Modifier
    {
        kModifier_Permanent = 0,
        kModifier_Temporary = 1,
        kModifier_Damage = 2,
    };

    virtual void Unk_00();
    virtual float GetActorValue(ActorValueInfo* info);          // 08
    virtual float GetPermanentActorValue(ActorValueInfo* info); // 10
    virtual float GetBaseActorValue(ActorValueInfo* info);      // 18
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual float GetModifier(int modifier, ActorValueInfo* info); // 38
};

class BSHandleRefObject
{
public:
    virtual void Unk_00();

    volatile long refCount; // 08
};

class BSTEventSinkActiveGraph { public: virtual void Unk_00(); };
class BSTEventSinkAnimationGraph { public: virtual void Unk_00(); };
class BSTEventSinkInventoryList { public: virtual void Unk_00(); };
class IAnimationGraphManagerHolder { public: virtual void Unk_00(); };
class IKeywordFormBase { public: virtual void Unk_00(); };

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,            // 20
                      public BSTEventSinkActiveGraph,      // 30
                      public BSTEventSinkAnimationGraph,   // 38
                      public BSTEventSinkInventoryList,    // 40
                      public IAnimationGraphManagerHolder, // 48
                      public IKeywordFormBase,             // 50
                      public ActorValueOwner               // 58
{
};

class Actor : public TESObjectREFR
{
};

// The fields of an actor base form ahead of its actor values.
class TESActorBaseFields
{
public:
    virtual void Unk_00();

    void* unk28[0x21]; // 028
};

// An actor's base form (its actor values start at +0x130).
class BaseValueSource : public TESForm,
                        public TESActorBaseFields, // 020
                        public ActorValueOwner     // 130
{
};

class ConsoleLog;

enum
{
    kFormType_ACHR = 0x41,
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern __declspec(thread) bool Script_m_bSystemOutput;
extern Actor* TESObjectREFR_pPlayerRefr;            // the player
extern TESObjectREFR* pPlayer_2;    // holds the level-up values
extern const char str_empty[];      // ""
extern const char str_Modifiers_Temp_2f_Perm_2f_Damage_2f[];      // "...Modifiers: Temp: %.2f Perm: %.2f Damage: %.2f"

bool Script_ParseParameters(void* paramInfo, void* scriptData, uint32_t* opcodeOffset, TESObjectREFR* thisObj,
                   void* containingObj, void* scriptObj, void* locals, ...);
const char* TESObjectREFR_GetBaseFullName(Actor* actor);
BaseValueSource* Actor_GetActorBase(Actor* actor);
bool ActorValueInfo_GetDerivedActorValue(ActorValueInfo* info, ActorValueOwner* owner, float* value);
bool Actor_IsAutoCalc(Actor* actor);
void ConsoleLog_PrintLine(ConsoleLog* log, const char* format, ...);

bool Script_GetActorValueInfoFunction(void* paramInfo, void* scriptData, TESObjectREFR* thisObj, void* containingObj, void* scriptObj,
                   void* locals, double* result, uint32_t* opcodeOffset)
{
    ActorValueInfo* info = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &info))
        return false;

    Actor* actor = 0;
    if (thisObj && thisObj->formType == kFormType_ACHR)
        actor = static_cast<Actor*>(thisObj);

    if (Script_m_bSystemOutput && thisObj && info) {
        if (actor) {
            float computedBase = actor->GetBaseActorValue(info);
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            ConsoleLog_PrintLine(log, "GetValueInfo: %s on %s", info->GetFullName(), TESObjectREFR_GetBaseFullName(actor));
            log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            ConsoleLog_PrintLine(log, "...Current Value: %.2f Computed Base: %.2f ", actor->GetActorValue(info),
                          computedBase);

            float referenceBase = Actor_GetActorBase(actor)->GetActorValue(info);
            float derived = 0.0f;
            bool hasDerived = ActorValueInfo_GetDerivedActorValue(info, actor, &derived);
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "...Base Value components:");
            log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            ConsoleLog_PrintLine(log, "......Reference Base Value: %.2f %s", referenceBase,
                          Actor_IsAutoCalc(actor) ? "(auto-calculated)" : str_empty);
            if (hasDerived)
                ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "......Derived Value: %.2f %s", derived,
                              actor == TESObjectREFR_pPlayerRefr || Actor_IsAutoCalc(actor) ? str_empty : "(Ignored)");

            log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            ConsoleLog_PrintLine(log, str_Modifiers_Temp_2f_Perm_2f_Damage_2f, actor->GetModifier(ActorValueOwner::kModifier_Temporary, info),
                          actor->GetModifier(ActorValueOwner::kModifier_Permanent, info),
                          actor->GetModifier(ActorValueOwner::kModifier_Damage, info));
            if (actor == TESObjectREFR_pPlayerRefr) {
                log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
                ConsoleLog_PrintLine(log, "...Level-up Value: %.2f", pPlayer_2->GetPermanentActorValue(info));
            }
        } else {
            ActorValueOwner* owner = thisObj;
            float computedBase = owner->GetBaseActorValue(info);
            uint32_t formID = thisObj->formID;
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            ConsoleLog_PrintLine(log, "GetValueInfo: %s on %s (%08x)", info->GetFullName(), thisObj->GetFullName(),
                          formID);
            log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            ConsoleLog_PrintLine(log, "...Current Value: %.2f Computed Base: %.2f ", owner->GetActorValue(info),
                          computedBase);
            log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            ConsoleLog_PrintLine(log, str_Modifiers_Temp_2f_Perm_2f_Damage_2f, owner->GetModifier(ActorValueOwner::kModifier_Temporary, info),
                          owner->GetModifier(ActorValueOwner::kModifier_Permanent, info),
                          owner->GetModifier(ActorValueOwner::kModifier_Damage, info));
        }
    }
    return true;
}
}   // namespace ns_Script_GetActorValueInfoFunction

// @f4 0x140521ad0
namespace ns_Script_ShowGlobalVarsFunction {
// A BSTArray of pointers, walked from the first item to the last.  src: modding community (CommonLibF4); layout src:
// shared header
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    T** begin() { return empty() ? 0 : static_cast<T**>(data); }
    T** end() { return empty() ? 0 : static_cast<T**>(data) + size; }
};

// A form.  src: RTTI
class TESForm;
// A reference.  src: RTTI
class TESObjectREFR;
// A console command parameter.  src: modding community (Buffout 4 PDB)
struct SCRIPT_PARAMETER;
// The local variables of a running script.  src: modding community (Buffout 4 PDB)
class ScriptLocals;

// The console's output.  src: modding community (Buffout 4 PDB)
class ConsoleLog {
public:
    // ConsoleLog::PrintLine  // src: modding community (Buffout 4 PDB)
    void ConsoleLog_PrintLine(const char* format, ...);
};

// The console's output.  src: reasoned
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

// Holds every form the game loaded.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct TESDataHandler {
    uint8_t pad000[0x170];  // src: reasoned (the globals start at 0x170)
    PointerArray<TESForm> forms;
};

// The data handler.  src: reasoned
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

// A console script.  src: RTTI
class Script {
public:
    // Script::ShowGlobalVarsFunction  // src: modding community (Buffout 4 PDB)
    static bool ShowGlobalVarsFunction(SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* thisObject,
                       TESObjectREFR* containingObject, Script* script, ScriptLocals* locals, float& result,
                       uint32_t& offset);
};

// Prints one global variable (a function of an unnamed namespace); 0 stops the walk.  src: modding community (Buffout 4
// PDB)
int32_t ShowGlobalVarsFunctor(TESForm* global);

// The title line of the list.  src: reasoned
extern const char str_Global_Variables[];

// The console command that lists the global variables.
bool Script::ShowGlobalVarsFunction(SCRIPT_PARAMETER*, const char*, TESObjectREFR*, TESObjectREFR*, Script*,
                                    ScriptLocals*, float&, uint32_t&)
{
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine(str_Global_Variables);
    for (TESForm* global : BSTSingletonSDMBase_pinstanceS_TESDataHandler->forms) {
        if (global && !ShowGlobalVarsFunctor(global)) {
            break;
        }
    }
    return true;
}
}   // namespace ns_Script_ShowGlobalVarsFunction

// @f4 0x140521dd0
namespace ns_Script_ShowQuestsFunction {
// A BSTArray of pointers, walked from the first item to the last.  src: modding community (CommonLibF4); layout src:
// shared header
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    T** begin() { return empty() ? 0 : static_cast<T**>(data); }
    T** end() { return empty() ? 0 : static_cast<T**>(data) + size; }
};

// A form.  src: RTTI
class TESForm;
// A reference.  src: RTTI
class TESObjectREFR;
// A console command parameter.  src: modding community (Buffout 4 PDB)
struct SCRIPT_PARAMETER;
// The local variables of a running script.  src: modding community (Buffout 4 PDB)
class ScriptLocals;

// Prints one quest (a function of an unnamed namespace); 0 stops the walk.  src: modding community (Buffout 4 PDB)
int32_t ShowQuestsFunctor(TESForm* quest);

// Holds every form the game loaded.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct TESDataHandler {
    uint8_t pad000[0x7e8];  // src: reasoned (the quests start at +0x7e8)
    PointerArray<TESForm> quests;
};

// The data handler.  src: reasoned
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

// A console script.  src: RTTI
class Script {
public:
    // Script::ShowQuestsFunction  // src: modding community (Buffout 4 PDB)
    static bool ShowQuestsFunction(SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* thisObject,
                                   TESObjectREFR* containingObject, Script* script, ScriptLocals* locals, float& result,
                                   uint32_t& offset);
};

// The console command that lists the quests.
bool Script::ShowQuestsFunction(SCRIPT_PARAMETER*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*,
                                float&, uint32_t&)
{
    for (TESForm* quest : BSTSingletonSDMBase_pinstanceS_TESDataHandler->quests) {
        if (quest && !ShowQuestsFunctor(quest)) {
            break;
        }
    }
    return true;
}
}   // namespace ns_Script_ShowQuestsFunction

// @f4 0x140521e30
namespace ns_Script_ShowFunction {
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

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "Show" (short name "TST", help "Show global scripts and variables."), opcode 0x100; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Prints its float argument on the console.
bool Cmd_Show_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                      TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                      uint32_t& offset)
{
    float value = 0.0f;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &value)) {
        return false;
    }
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Value = %0.4f", value);
    return true;
}
}   // namespace ns_Script_ShowFunction

// @f4 0x1405220c0
namespace ns_Script_SetPapyrusQuestVariable {
// src: PC_PDB_2019 0x1405220c0

struct SCRIPT_PARAMETER {
    const char* pParamName;         // +0
    unsigned int eParamType;        // +8
    bool bOptional;                 // +0xc
};

class TESObjectREFR;
class ScriptLocals;

class Script : public TESForm {
public:
    static bool SetPapyrusQuestVariable(const SCRIPT_PARAMETER* apParameters,
                                        const char* apCompiledParams,
                                        TESObjectREFR* apRefObject,
                                        TESObjectREFR* apContainer,
                                        Script* apScript,
                                        ScriptLocals* apScriptLocals,
                                        float& afReturnValue,
                                        unsigned int& auiOffset) throw();

    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters,
                                const char* apCompiledParams,
                                unsigned int& auiOffset,
                                TESObjectREFR* apRefObject,
                                TESObjectREFR* apContainer,
                                Script* apScript,
                                ScriptLocals* apScriptLocals, ...) throw();
};

class BSFixedString {
public:
    BSFixedString() throw();
    BSFixedString(const char* apText) throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(BSFixedString&& aOther) throw();
    const char* pData;              // +0
};

struct ValueObject {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void* GetHandleForObject(ENUM_FORM_ID aTypeID, const void* apObject) = 0;
};

struct VirtualMachine {
    virtual ~VirtualMachine();
    virtual void unk08(); virtual void unk10(); virtual void unk18();
    virtual void unk20(); virtual void unk28(); virtual void unk30(); virtual void unk38();
    virtual void unk40(); virtual void unk48(); virtual void unk50(); virtual void unk58();
    virtual void unk60(); virtual void unk68(); virtual void unk70(); virtual void unk78();
    virtual void unk80(); virtual void unk88(); virtual void unk90(); virtual void unk98();
    virtual void unka0(); virtual void unka8(); virtual void unkb0(); virtual void unkb8();
    virtual void unkc0(); virtual void unkc8(); virtual void unkd0(); virtual void unkd8();
    virtual void unke0(); virtual void unke8();
    virtual void ForEachObject(void* apObj, void* apFunctor); // +0xf0 (slot 30)
    virtual void unkf8();
    virtual void unk100(); virtual void unk108(); virtual void unk110(); virtual void unk118();
    virtual void unk120(); virtual void unk128(); virtual void unk130(); virtual void unk138();
    virtual void unk140(); virtual void unk148(); virtual void unk150(); virtual void unk158();
    virtual void unk160(); virtual void unk168(); virtual void unk170(); virtual void unk178();
    virtual void unk180(); virtual void unk188(); virtual void unk190();
    virtual ValueObject& GetValueObject(); // +0x198 (slot 51)

    void IncRef() { _InterlockedIncrement(&refCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&refCount); }
    long refCount;                  // +8
};

template <class T>
struct BSTSmartPointer {
    T* ptr;

    BSTSmartPointer() : ptr(0) {}
    BSTSmartPointer(T* p) : ptr(p) {
        if (ptr)
            ptr->IncRef();
    }
    BSTSmartPointer(const BSTSmartPointer& other) : ptr(other.ptr) {
        if (ptr)
            ptr->IncRef();
    }
    ~BSTSmartPointer() {
        T* p = ptr;
        if (p && p->DecRef() == 0)
            delete p;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other) {
        if (ptr != other.ptr) {
            if (ptr) {
                if (ptr->DecRef() == 0)
                    delete ptr;
            }
            ptr = other.ptr;
            if (ptr)
                ptr->IncRef();
        }
        return *this;
    }
    T* operator->() const { return ptr; }
    operator T*() const { return ptr; }
};

struct GameVM {
    void* unk00; void* unk08; void* unk10; void* unk18;
    void* unk20; void* unk28; void* unk30; void* unk38;
    void* unk40; void* unk48; void* unk50; void* unk58;
    void* unk60; void* unk68; void* unk70; void* unk78;
    void* unk80; void* unk88; void* unk90; void* unk98;
    void* unka0; void* unka8;
    BSTSmartPointer<VirtualMachine> spVM; // +0xb0
};

struct SetPapyrusVarFunctor {
    BSTSmartPointer<VirtualMachine> spVM; // +0x00
    BSFixedString varName;                // +0x08
    const char* pValue;                   // +0x10

    SetPapyrusVarFunctor(const BSTSmartPointer<VirtualMachine>& vm, const char* val)
        : spVM(vm), varName(), pValue(val) {}
};

struct FunctorForwarder {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void DeleteThis(bool abHeap) throw() = 0;
};

struct FunctorHolder {
    void* pad0;                     // +0
    void* pad8;                     // +8
    void* pad10;                    // +0x10
    FunctorForwarder* forwarder;    // +0x18
};

extern "C" GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;
extern "C" void BSCore_CreateThreadScrapFunction_SetPapyrusVarFunctor(void* apHolder, void* apFunctor) throw();

bool Script::SetPapyrusQuestVariable(const SCRIPT_PARAMETER* apParameters,
                                     const char* apCompiledParams,
                                     TESObjectREFR* apRefObject,
                                     TESObjectREFR* apContainer,
                                     Script* apScript,
                                     ScriptLocals* apScriptLocals,
                                     float& afReturnValue,
                                     unsigned int& auiOffset) throw()
{
    TESForm* pquest = 0;
    char pvarnameA[0x200] = "";
    char pvarvalueA[0x200] = "";

    bool bResult = ParseParameters(apParameters, apCompiledParams, auiOffset,
                                   apRefObject, apContainer, apScript, apScriptLocals,
                                   &pquest, pvarnameA, pvarvalueA);
    if (bResult && pquest && pvarnameA[0] && pvarvalueA[0])
    {
        BSTSmartPointer<VirtualMachine> spVM;
        spVM = BSTSingletonSDMBase_pinstanceS_GameVM->spVM;
        void* pSelected = spVM->GetValueObject().GetHandleForObject(static_cast<ENUM_FORM_ID>(pquest->cFormType), pquest);

        SetPapyrusVarFunctor kfunctor(spVM, pvarvalueA);
        char* pVar = strstr(pvarnameA, "_var");
        if (pVar)
            *pVar = 0;
        kfunctor.varName = BSFixedString(pvarnameA);

        FunctorHolder holder;
        BSCore_CreateThreadScrapFunction_SetPapyrusVarFunctor(&holder, &kfunctor);
        spVM->ForEachObject(pSelected, &holder);
        if (holder.forwarder)
            holder.forwarder->DeleteThis(holder.forwarder != reinterpret_cast<FunctorForwarder*>(&holder));
    }
    return bResult;
}
}   // namespace ns_Script_SetPapyrusQuestVariable

// @f4 0x1405222e0
namespace ns_Script_ShowQuestAliasesFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class TESQuest {
public:
    void OutputAliases();  // shows its aliases on the console
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "ShowQuestAliases" (help "Show quest aliases. [ShowQuestAliases QuestID]"), opcode 0x105; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Reads its quest argument and, when one is given, shows its aliases on the console.
bool Cmd_ShowQuestAliases_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                  TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                  ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESQuest* quest = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &quest)) {
        return false;
    }
    if (quest) {
        quest->OutputAliases();
    }
    return true;
}
}   // namespace ns_Script_ShowQuestAliasesFunction

// @f4 0x140522350
namespace ns_Script_SetQuestAliasesFunction {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;
class BGSStoryEvent;
class PeriodicUpdateTimer;

class ConsoleLog
{
public:
    void PrintLine(const char* format, ...);

};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern const char str_succeeded[];     // "succeeded"
extern const char str_failed[];     // "failed"
extern const char str_SetQuestAliases_s_s[];     // "SetQuestAliases '%s' %s"

class TESQuest
{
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
    virtual void Unk2e();
    virtual void Unk2f();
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
    virtual const char* GetEditorID();

    bool FillAliases(const BGSStoryEvent* event, PeriodicUpdateTimer* timer, bool* out);
};

class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* params, const char* compiled, unsigned int& offset,
                                TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                ScriptLocals* locals, ...);

    // src: PC_PDB_2019 0x140522350
    static bool SetQuestAliasesFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                        TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                        ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

bool Script::SetQuestAliasesFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                     TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                     ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    TESQuest* pquest = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript,
                         apScriptLocals, &pquest))
        return false;
    if (pquest)
    {
        bool ok = pquest->FillAliases(0, 0, 0);
        ConsoleLog* console = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
        console->PrintLine(str_SetQuestAliases_s_s, pquest->GetEditorID(), ok ? str_succeeded : str_failed);
    }
    return true;
}
}   // namespace ns_Script_SetQuestAliasesFunction

// @f4 0x140522420
namespace ns_Script_ClearQuestAliasesFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class TESQuest {
public:
    void ClearAliases();  // clears its aliases
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "ClearQuestAliases" (help "Clears quest aliases. [ClearQuestAliases QuestID]"), opcode 0x109; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Reads its quest argument and, when one is given, clears its aliases.
bool Cmd_ClearQuestAliases_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESQuest* quest = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &quest)) {
        return false;
    }
    if (quest) {
        quest->ClearAliases();
    }
    return true;
}
}   // namespace ns_Script_ClearQuestAliasesFunction

// @f4 0x140522490
namespace ns_Script_PlayExplosionFunction {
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

class NiAVObject;

// The reference class's virtual functions up to slot 140 (vtable offset 0x460); the earlier slots are not used here.
class TESObjectREFRVirtuals140 {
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
    virtual NiAVObject* Get3D();  // 140
};

// The reference class's virtual functions up to slot 41 (vtable offset 0x148); the earlier slots are not used here.
class TESObjectREFRVirtuals41 {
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
    virtual void Update3D(bool unk);  // 41
};

// A scene graph object's virtual functions up to slot 4 (vtable offset 0x20); the earlier slots are not used here.
class NiObjectVirtuals4 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void* AsNode();  // 4
};

// An animation sequence (only its state is used: nonzero while it plays).
struct NiControllerSequenceState {
    uint8_t pad00[0x68];  // 00
    int32_t state;        // 68
};

// The controller manager's sequence list (+0x50) and its count (+0x5A).
struct NiControllerManagerSequences {
    uint8_t pad00[0x50];                     // 00
    NiControllerSequenceState** sequences;   // 50
    uint16_t pad58;                          // 58
    uint16_t count;                          // 5A
};

// An animation sequence's virtual functions up to slot 40 (vtable offset 0x140); the earlier slots are not used here.
class NiControllerSequenceVirtuals40 {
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
    virtual void Deactivate(float easeOut, bool transition);  // 40
};

extern void* FixedStrings_strSpecialIdle_AreaEffect;            // the "explosion" sequence name string
extern const char* animGroupInfo[];    // the animation group names, indexed by group

NiControllerManagerSequences* NiControllerManager_GetNiControllerManager(void* node);                            // the node's controller manager
NiControllerSequenceState* NiControllerManager_GetSequenceByName(NiControllerManagerSequences* manager, void* name);  // a sequence by name
const char* BSFixedString_QString(void* string);                                           // a string's text
// Activates a sequence.
void NiControllerSequence_Activate(NiControllerSequenceState* sequence, uint32_t unk1, bool unk2, float weight, float easeIn,
                   void* unk3, bool unk4);

// src: STRING "PlayExplosion" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Plays the explosion sequence of the calling reference's 3D: every other sequence whose name is not the first
// animation group's is deactivated, the explosion sequence is activated from the start, and the reference's 3D is
// updated.
bool Cmd_PlayExplosion_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                               TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                               ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    if (refObject) {
        NiAVObject* root = reinterpret_cast<TESObjectREFRVirtuals140*>(refObject)->Get3D();
        if (root) {
            void* node = reinterpret_cast<NiObjectVirtuals4*>(root)->AsNode();
            if (node && *reinterpret_cast<void**>(static_cast<char*>(node) + 0x18)) {
                NiControllerManagerSequences* manager = NiControllerManager_GetNiControllerManager(node);
                if (manager) {
                    NiControllerSequenceState* explosion = NiControllerManager_GetSequenceByName(manager, &FixedStrings_strSpecialIdle_AreaEffect);
                    if (explosion) {
                        for (uint32_t i = 0; i < manager->count; ++i) {
                            NiControllerSequenceState* sequence = manager->sequences[i];
                            if (_stricmp(BSFixedString_QString(reinterpret_cast<char*>(sequence) + 0x10), animGroupInfo[0])) {
                                reinterpret_cast<NiControllerSequenceVirtuals40*>(sequence)->Deactivate(0.0f, false);
                            }
                        }
                        NiControllerSequence_Activate(explosion, 0, false, 1.0f, 0.0f, NULL, false);
                        *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(explosion) + 0x6C) = 0xFF7FFFFF;  // -FLT_MAX
                        *reinterpret_cast<uint16_t*>(reinterpret_cast<char*>(manager) + 0x10) |= 8;
                    }
                }
            }
        }
        reinterpret_cast<TESObjectREFRVirtuals41*>(refObject)->Update3D(true);
    }
    return true;
}
}   // namespace ns_Script_PlayExplosionFunction

// @f4 0x140522600
namespace ns_Script_ShowAnimFunction {
// Always true (a trivial override).
bool Script_ShowAnimFunction()
{
    return true;
}
}   // namespace ns_Script_ShowAnimFunction

// @f4 0x140522610
namespace ns_Script_Show1stPersonFunction {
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
class PlayerCamera;

extern PlayerCharacter* pPlayer_2;  // the player
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;   // the player camera

// A scene object's virtual functions up to slot 45 (vtable offset 0x168); its flags word is at +0x108 (bit 0: culled).
class NiAVObjectVirtuals45 {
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
    virtual void SetAppCulled(bool culled);  // 45
};

// The player's virtual functions up to slot 142 (vtable offset 0x470); the earlier slots are not used here.
class PlayerCharacterVirtuals142 {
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
    virtual NiAVObjectVirtuals45* Get3D(bool firstPerson);  // 139
    virtual void Unk140();
    virtual void Unk141();
    virtual bool IsInFirstPerson();                          // 142
};

void PlayerCamera_Force1stPerson(PlayerCamera* camera);  // returns the camera to normal first person
void PlayerCamera_Force3rdPerson(PlayerCamera* camera);  // shows the first person model in the third person camera

// Whether a scene object is culled (bit 0 of its flags at +0x108).
inline bool IsCulled(const NiAVObjectVirtuals45* object)
{
    return (*reinterpret_cast<const uint8_t*>(reinterpret_cast<const char*>(object) + 0x108) & 1) != 0;
}

// The player as its virtuals class.
inline PlayerCharacterVirtuals142* Player()
{
    return reinterpret_cast<PlayerCharacterVirtuals142*>(pPlayer_2);
}

// src: STRING "Show1stPerson" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Cycles how the player is shown: in the third person camera it shows the first person model; in first person it
// goes from normal first person to showing both models to normal third person.
bool Cmd_Show1stPerson_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                               TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                               ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    if (Player()->IsInFirstPerson()) {
        if (IsCulled(Player()->Get3D(false))) {
            PlayerCamera_Force1stPerson(BSTSingletonSDMBase_pinstanceS_PlayerCamera);
            if (Script_m_bSystemOutput) {
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Normal 1st person mode.");
            }
            return true;
        }
        if (!IsCulled(Player()->Get3D(true))) {
            Player()->Get3D(true)->SetAppCulled(true);
            if (Script_m_bSystemOutput) {
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Normal 3rd person mode.");
            }
        } else {
            Player()->Get3D(true)->SetAppCulled(false);
            if (Script_m_bSystemOutput) {
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Showing 1st and 3rd person models.");
            }
        }
        return true;
    }
    PlayerCamera_Force3rdPerson(BSTSingletonSDMBase_pinstanceS_PlayerCamera);
    if (Script_m_bSystemOutput) {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Showing 1st person model in 3rd person camera.");
    }
    return true;
}
}   // namespace ns_Script_Show1stPersonFunction

// @f4 0x140522ad0
namespace ns_Script_SaveGame_Script {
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

// The platform save-data service; it knows whether a profile and storage device are selected.
class SaveDataService {
public:
    bool UISaveLoadManager_PerformSaveValidityChecks(void* unk1, void* unk2);  // whether saving is possible right now
};

// src: public modding-community class name. Writes and reads save games.
class BGSSaveLoadManager {
public:
    void BufferSceneScreenShot();                                                                // prepares a save
    void SaveGame(const char* fileName, int32_t unk, uint32_t flags, bool unk2);  // queues the save
};

extern SaveDataService* BSTSingletonSDMBase_pinstanceS_UISaveLoadManager;       // the save-data service
extern BGSSaveLoadManager* pSaveLoadManager;    // the save/load manager

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SaveGame" (short name "save", help "SaveGame <filename>"), opcode 0x174; this is the command's execute
// function, named the way the modding community names command handlers (Cmd_<command>_Execute).
// Saves the game under the given name; the four optional integers become bits 0-3 of the save flags.
bool Cmd_SaveGame_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                          TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                          uint32_t& offset)
{
    char fileName[512];
    uint32_t bit0 = 0;
    uint32_t bit1 = 0;
    uint32_t bit2 = 0;
    uint32_t bit3 = 0;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, fileName, &bit0,
                       &bit1, &bit2, &bit3)) {
        return false;
    }
    if (BSTSingletonSDMBase_pinstanceS_UISaveLoadManager->UISaveLoadManager_PerformSaveValidityChecks(NULL, NULL)) {
        pSaveLoadManager->BufferSceneScreenShot();
        pSaveLoadManager->SaveGame(fileName, -1, ((bit3 * 2 | bit2) * 2 | bit1) * 2 | bit0, true);
        return true;
    }
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Save profile / device not selected.  Sign in / select device and try again.");
    return true;
}
}   // namespace ns_Script_SaveGame_Script

// @f4 0x140522be0
namespace ns_Script_LoadGame_Script {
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

// The platform save-data service; it knows whether a profile and storage device are selected.
class SaveDataService {
public:
    bool UISaveLoadManager_PerformSaveValidityChecks(void* unk1, void* unk2);  // whether saving is possible right now
};

// src: public modding-community class name. Writes and reads save games.
class BGSSaveLoadManager {
public:
    void BufferSceneScreenShot();                                                                // prepares a save
    void SaveGame(const char* fileName, int32_t unk, uint32_t flags, bool unk2);  // queues the save
    void LoadGame(const char* fileName, int32_t unk, uint32_t flags, bool unk2,
                       bool unk3);  // queues the load
};

extern SaveDataService* BSTSingletonSDMBase_pinstanceS_UISaveLoadManager;       // the save-data service
extern BGSSaveLoadManager* pSaveLoadManager;    // the save/load manager
extern bool Main_bGameSystemsShouldUpdate;                   // set while a console-requested load is pending

void Main_DoBeforeNewOrLoad();  // prepares the game for loading

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "LoadGame" (short name "load", help "LoadGame <filename>"), opcode 0x175; this is the command's execute
// function, named the way the modding community names command handlers (Cmd_<command>_Execute).
// Loads the named save; the four optional integers become bits 0-3 of the load flags.
bool Cmd_LoadGame_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                          TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                          uint32_t& offset)
{
    char fileName[512];
    uint32_t bit0 = 0;
    uint32_t bit1 = 0;
    uint32_t bit2 = 0;
    uint32_t bit3 = 0;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, fileName, &bit0,
                       &bit1, &bit2, &bit3)) {
        return false;
    }
    if (BSTSingletonSDMBase_pinstanceS_UISaveLoadManager->UISaveLoadManager_PerformSaveValidityChecks(NULL, NULL)) {
        Main_DoBeforeNewOrLoad();
        Main_bGameSystemsShouldUpdate = true;
        pSaveLoadManager->LoadGame(fileName, -1, ((bit3 * 2 | bit2) * 2 | bit1) * 2 | bit0, true, false);
        return true;
    }
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Save profile / device not selected.  Sign in / select device and try again.");
    return true;
}
}   // namespace ns_Script_LoadGame_Script

// @f4 0x140522cf0
namespace ns_Script_DisplayPlayerIDs {
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog; // the console
extern uint8_t* pSaveLoadManager;

void ConsoleLog_PrintLine(void* console, const char* text);
void BGSSaveLoadManager_FillPlayerIDNameMap(void* manager);

// Receives the listing.
struct Listing
{
    void* unk00;
    void* unk08;
};

void BSTScatterTableBase_ForEachImpl_lambda_1dc2a7e0(void* players, Listing* listing);

// Console command: prints all player ids and names.
bool Script_DisplayPlayerIDs()
{
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "All Player IDs / Names:");
    BGSSaveLoadManager_FillPlayerIDNameMap(pSaveLoadManager);
    Listing listing;
    BSTScatterTableBase_ForEachImpl_lambda_1dc2a7e0(pSaveLoadManager + 0x78, &listing);
    return true;
}
}   // namespace ns_Script_DisplayPlayerIDs

// @f4 0x140522d40
namespace ns_Script_SetDisplayPlayerID {
class BGSSaveLoadManager;
class BSFixedString;
class ConsoleLog;
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;
bool Script_SetDisplayPlayerID(uint8_t *a1,char *a2,uint8_t *a3, uint8_t *a4,uint8_t *a5,uint8_t *a6,float *a7, uint32_t *a8);
class BGSSaveLoadManager {
public:
    void GetDisplayPlayerName(unsigned __int64, BSFixedString &) const;
    void ChangeDisplayPlayerID(unsigned __int64);
};
class BSFixedString {
public:
    char const * QString() const;
};
class ConsoleLog {
public:
    void PrintLine(char const *, ...);
};
class Script {
public:
    static bool ParseParameters(SCRIPT_PARAMETER const *, char const *, unsigned int &, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, ...);
};

extern uint8_t * BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern uint8_t * pSaveLoadManager;

uint8_t BSFixedString_ctor(uint8_t *);
void BSFixedString_dtor(uint8_t *);

bool Script_SetDisplayPlayerID(uint8_t *a1,char *a2,uint8_t *a3, uint8_t *a4,uint8_t *a5,uint8_t *a6,float *a7, uint32_t *a8)
{
    bool v1;
    uint32_t v2;
    char *v3;
    uint64_t home_8;
    char *s218 [2];
    char s208 [512];

    s208[0] = '\0';
    if (a1 != (uint8_t *)0x0) {
        v1 = Script::ParseParameters((SCRIPT_PARAMETER const *)(a1), (char const *)(a2), *(unsigned int *)(a8), (TESObjectREFR *)(a3), (TESObjectREFR *)(a4), (Script *)(a5), (ScriptLocals *)(a6), s208);
        if (!v1) {
            return false;
        }
    }
    s218[0] = (char *)0x0;
    v2 = (uint32_t)(_strtoui64(s208,s218,0x10));
    ((BGSSaveLoadManager *)(pSaveLoadManager))->ChangeDisplayPlayerID(v2 & 0xffffffff);
    if ((int)v2 != 0) {
        BSFixedString_ctor((uint8_t *)(&home_8));
        ((BGSSaveLoadManager *)(pSaveLoadManager))->GetDisplayPlayerName(v2 & 0xffffffff, *(BSFixedString *)((uint8_t *)(&home_8)));
        v3 = ((char *)(((BSFixedString *)((uint8_t *)(&home_8)))->QString()));
        ((ConsoleLog *)(BSTSingletonSDMBase_pinstanceS_ConsoleLog))->PrintLine((char const *)("SaveGame list filtered for player ID %08X ('%s')"), v2 & 0xffffffff, v3);
        BSFixedString_dtor((uint8_t *)(&home_8));
    }
    else {
        ((ConsoleLog *)(BSTSingletonSDMBase_pinstanceS_ConsoleLog))->PrintLine((char const *)("SaveGame list displaying ALL."));
    }
    return true;
}
}   // namespace ns_Script_SetDisplayPlayerID

// @f4 0x140522e70
namespace ns_Script_ExportBetaComment {
// Always true (a trivial override).
bool Script_ExportBetaComment()
{
    return true;
}
}   // namespace ns_Script_ExportBetaComment

// @f4 0x140522e80
namespace ns_Script_ExportGameComment {
// Always true (a trivial override).
bool Script_ExportGameComment()
{
    return true;
}
}   // namespace ns_Script_ExportGameComment

// @f4 0x140522e90
namespace ns_Script_ToggleCellNode {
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

// src: reasoned name (public modding-community class name). The water system; only its enabled flag is
// needed here.
class TESWaterSystem {
public:
    bool TESWaterSystem_EnableWaterSystem();                              // turns the water system on
    bool TESWaterSystem_DisableWaterSystem(bool unk1, bool unk2);  // turns the water system off
    void DisplayWater(bool displayed, bool unk1, bool unk2);  // shows or culls the water nodes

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
    bool enabled;  // A8
};

extern TESWaterSystem* BSTSingletonSDMBase_pinstanceS_TESWaterSystem;  // the water system

// src: reasoned name (public name of the game's world manager singleton).
class TES {
public:
    void ShowCellNode(int32_t node, bool displayed, void* unk);  // shows or culls one kind of cell child node
    void ForEachLoadedReference(bool* displayed, void* unk);               // applies the actor node switch
};

extern TES* tes_2;      // the world manager
extern uint32_t TESObjectCELL_iNodeCullFlags;  // one bit per cell child node kind: set while that kind is displayed

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "ToggleCellNode" (short name "TCN", help "Toggle 3D for a Cell child node: 0-Actor, 1-Marker, 2-Land,
// 3-Water, 4-Static, 5-Active"), opcode 0x15a; this is the command's execute function, named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Shows or culls one kind of cell child node (0-6) and reports the new state.
bool Cmd_ToggleCellNode_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                                TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                                uint32_t& offset)
{
    int32_t node = -1;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &node)) {
        return false;
    }
    if (node == -1) {
        return true;
    }
    const char* name;
    switch (node) {
    case 0:
        name = "Actor";
        break;
    case 1:
        name = "Marker";
        break;
    case 2:
        name = "Land";
        break;
    case 3:
        name = "Static";
        break;
    case 4:
        name = "Dynamic";
        break;
    case 5:
        name = "MultiBound";
        break;
    case 6:
        name = "Water";
        break;
    default:
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Invalid node index. (0-6).");
        return true;
    }
    bool displayed = (TESObjectCELL_iNodeCullFlags & (1u << node)) != 0;
    tes_2->ShowCellNode(node, displayed, NULL);
    if (node != 0) {
        if (node == 6) {
            BSTSingletonSDMBase_pinstanceS_TESWaterSystem->DisplayWater(displayed, false, false);
        }
    } else {
        bool actorsDisplayed = displayed;
        tes_2->ForEachLoadedReference(&actorsDisplayed, NULL);
    }
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Cell %s nodes now %s.", name, displayed ? "DISPLAYED" : "CULLED");
    return true;
}
}   // namespace ns_Script_ToggleCellNode

// @f4 0x140523030
namespace ns_Script_ToggleTrees {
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

// src: reasoned name. Holds whether trees are drawn; the setter stores the flag at +1.
class TreeManager {
public:
    void BSTreeManager_SetTreesEnabled(bool visible);  // sets treesVisible

    bool enabled;  // 00
    bool treesVisible;  // 01
};

extern TreeManager* BSTSingletonSDMBase_pinstanceS_BSTreeManager;  // the tree manager

// src: STRING "ToggleTrees" (short name "TT", help "Turn trees on/off"), opcode 0x15b; this is the command's execute function,
// named the way the modding community names command handlers (Cmd_<command>_Execute).
// Shows or culls every tree and reports the new state on the console.
bool Cmd_ToggleTrees_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                             TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                             uint32_t& offset)
{
    BSTSingletonSDMBase_pinstanceS_BSTreeManager->BSTreeManager_SetTreesEnabled(!BSTSingletonSDMBase_pinstanceS_BSTreeManager->treesVisible);
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("All trees are now %s.", BSTSingletonSDMBase_pinstanceS_BSTreeManager->treesVisible ? "NOT CULLED" : "CULLED");
    return true;
}
}   // namespace ns_Script_ToggleTrees

// @f4 0x140523210
namespace ns_Script_ReloadShaders {
struct ScriptParameters;
struct ObjectReference;
struct Script;
struct ScriptLocals;
struct Shader {
    virtual void Method0();
    virtual void Method1();
    virtual void Method2();
    virtual void Method3();
    virtual void Method4();
    virtual void Method5();
    virtual void Method6();
    virtual void Method7();
    virtual void Method8();
    virtual void Method9();
    virtual void Method10();
    virtual void Reload(bool reportErrors);
    char shaderState[0x110];
};
struct ImageEffect { const void* dispatch; };
struct ImageShader : Shader, ImageEffect {};
struct ImageManager {
    char state[0x18];
    ImageEffect** effects;
};
struct Console;
extern ImageManager* ImageSpaceManager_pInstance;
extern Console* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
typedef void (*ErrorReporter)(const char*);
extern ErrorReporter BSShaderManager_pShaderErrorCallback;
void ConsoleShaderError(const char*);
Shader* BSShaderManager_GetShader(unsigned type);
void BSShaderManager_ReloadShaders_bool(bool reportErrors);
void ImageSpaceManager_ReloadShaders(ImageManager*);
void BSSystemFileStreamer_UncacheAll(bool enable);
void ConsoleLog_PrintLine(Console*, const char* format, ...);
bool Script_ParseParameters(const ScriptParameters*, const uint8_t*, unsigned* cursor, ObjectReference* subject,
                   ObjectReference* source, Script* script, ScriptLocals* locals, char* name);
void BSDFDecals_Compute_ReloadShaders();
void BSDismemberCompute_ReloadShaders();
void BSSkinnedDecalCompute_ReloadShaders();
void BSShadowDirectionalLight_Compute_ReloadShaders();
void BSDFTiledLighting_ReloadShaders();
void BSMeshCombinerComputeShader_ReloadShaders();

bool Script_ReloadShaders(const ScriptParameters* parameters, const uint8_t* bytecode, ObjectReference* subject,
    ObjectReference* source, Script* script, ScriptLocals* locals, double* result, unsigned* cursor)
{
    char name[512] = {0};
    if (!Script_ParseParameters(parameters, bytecode, cursor, subject, source, script, locals, name))
        return true;
    BSSystemFileStreamer_UncacheAll(true);
    if (name[0]) {
        Shader* shader;
        if (_strnicmp("lighting", name, 4) == 0) {
            shader = BSShaderManager_GetShader(8);
        }
        else if (_strnicmp("effect", name, 4) == 0) {
            shader = BSShaderManager_GetShader(0);
        }
        else if (_strnicmp("utility", name, 4) == 0) {
            shader = BSShaderManager_GetShader(1);
        }
        else if (_strnicmp("water", name, 4) == 0) {
            shader = BSShaderManager_GetShader(10);
        }
        else if (_strnicmp("bloodsplatter", name, 4) == 0) {
            shader = BSShaderManager_GetShader(9);
        }
        else if (_strnicmp("distanttree", name, 4) == 0) {
            shader = BSShaderManager_GetShader(2);
        }
        else if (_strnicmp("particle", name, 4) == 0) {
            shader = BSShaderManager_GetShader(3);
        }
        else if (_strnicmp("sky", name, 3) == 0) {
            shader = BSShaderManager_GetShader(7);
        }
        else if (_strnicmp("lmap", name, 4) == 0) {
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[152])->Reload(false);
            return true;
        }
        else if (_strnicmp("imagespace", name, 4) == 0) {
            ImageSpaceManager_ReloadShaders(ImageSpaceManager_pInstance);
            return true;
        }
        else if (_strnicmp("sao", name, 4) == 0) {
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[176])->Reload(false);
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[177])->Reload(false);
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[178])->Reload(false);
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[179])->Reload(false);
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[180])->Reload(false);
            return true;
        }
        else if (_strnicmp("saocs", name, 4) == 0) {
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[184])->Reload(false);
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[182])->Reload(false);
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[183])->Reload(false);
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[186])->Reload(false);
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[187])->Reload(false);
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[188])->Reload(false);
            return true;
        }
        else if (_strnicmp("mb", name, 4) == 0) {
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[189])->Reload(false);
            return true;
        }
        else if (_strnicmp("taa", name, 4) == 0) {
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[190])->Reload(false);
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[191])->Reload(false);
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[192])->Reload(false);
            return true;
        }
        else if (_strnicmp("ssr", name, 4) == 0) {
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[195])->Reload(false);
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[196])->Reload(false);
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[184])->Reload(false);
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[185])->Reload(false);
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[197])->Reload(false);
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[198])->Reload(false);
            return true;
        }
        else if (_strnicmp("udr", name, 4) == 0) {
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[204])->Reload(false);
            return true;
        }
        else if (_strnicmp("hdr", name, 4) == 0) {
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[99])->Reload(false);
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[100])->Reload(false);
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[102])->Reload(false);
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[106])->Reload(false);
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[105])->Reload(false);
            static_cast<ImageShader*>(ImageSpaceManager_pInstance->effects[104])->Reload(false);
            return true;
        }
        else if (_strnicmp("dfp", name, 3) == 0) {
            shader = BSShaderManager_GetShader(4);
        }
        else if (_strnicmp("dfl", name, 3) == 0) {
            shader = BSShaderManager_GetShader(5);
        }
        else if (_strnicmp("dfc", name, 3) == 0) {
            shader = BSShaderManager_GetShader(6);
        }
        else if (_strnicmp("dfdecal", name, 7) == 0) {
            BSDFDecals_Compute_ReloadShaders();
            return true;
        }
        else if (_strnicmp("dismem", name, 6) == 0) {
            BSDismemberCompute_ReloadShaders();
            return true;
        }
        else if (_strnicmp("decalcs", name, 6) == 0) {
            BSSkinnedDecalCompute_ReloadShaders();
            return true;
        }
        else if (_strnicmp("shc", name, 3) == 0) {
            BSShadowDirectionalLight_Compute_ReloadShaders();
            return true;
        }
        else if (_strnicmp("dftl", name, 4) == 0) {
            BSDFTiledLighting_ReloadShaders();
            return true;
        }
        else if (_strnicmp("mccs", name, 4) == 0) {
            BSMeshCombinerComputeShader_ReloadShaders();
            return true;
        }
        else if (_strnicmp("fc", name, 2) == 0) {
            shader = BSShaderManager_GetShader(11);
        }
        else {
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "Supported shaders (only first 4 chars are significant):");
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "lighting, effect, utility, water, bloodsplatter, grass, distanttree, particle, sky, imagespace, shcompute, dfp, dfl, dfc, shc, dftl");
            return true;
        }
        if (shader) {
            ErrorReporter previous = BSShaderManager_pShaderErrorCallback;
            BSShaderManager_pShaderErrorCallback = ConsoleShaderError;
            shader->Reload(true);
            BSShaderManager_pShaderErrorCallback = previous;
        }
    } else {
        ErrorReporter previous = BSShaderManager_pShaderErrorCallback;
        BSShaderManager_pShaderErrorCallback = ConsoleShaderError;
        BSShaderManager_ReloadShaders_bool(true);
        BSShaderManager_pShaderErrorCallback = previous;
    }
    return true;
}
}   // namespace ns_Script_ReloadShaders

// @f4 0x140523b80
namespace ns_Script_ReloadFXP {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

void BSSystemFileStreamer_UncacheAll(bool unk);       // reloads the archive list
void BSShaderManager_ReloadShaders_char(const char* path);  // reloads one fxp archive

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "ReloadFXP" (short name "RFXP", help "Reload a single fxp archive"), opcode 0x15f; this is the command's
// execute function, named the way the modding community names command handlers (Cmd_<command>_Execute).
// Reloads the archive list and, when a path is given, that fxp archive.
bool Cmd_ReloadFXP_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                           TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                           uint32_t& offset)
{
    char path[512] = "";
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, path)) {
        BSSystemFileStreamer_UncacheAll(true);
        if (path[0]) {
            BSShaderManager_ReloadShaders_char(path);
        }
    }
    return true;
}
}   // namespace ns_Script_ReloadFXP

// @f4 0x1405245b0
namespace ns_Script_DumpSoundMap {
// Always true (a trivial override).
bool Script_DumpSoundMap()
{
    return true;
}
}   // namespace ns_Script_DumpSoundMap

// @f4 0x1405245c0
namespace ns_Script_IgnoreRenderPass {
// Always true (a trivial override).
bool Script_IgnoreRenderPass()
{
    return true;
}
}   // namespace ns_Script_IgnoreRenderPass

// @f4 0x1405247b0
namespace ns_Script_StartTrackPlayerPath {
// Always true (a trivial override).
bool Script_StartTrackPlayerPath()
{
    return true;
}
}   // namespace ns_Script_StartTrackPlayerPath

// @f4 0x1405247c0
namespace ns_Script_StopTrackPlayerPath {
// Always true (a trivial override).
bool Script_StopTrackPlayerPath()
{
    return true;
}
}   // namespace ns_Script_StopTrackPlayerPath

// @f4 0x1405247d0
namespace ns_Script_CheckPlayerPath {
// Always true (a trivial override).
bool Script_CheckPlayerPath()
{
    return true;
}
}   // namespace ns_Script_CheckPlayerPath

// @f4 0x1405247e0
namespace ns_Script_TestAllCellsFunction {
// Always true (a trivial override).
bool Script_TestAllCellsFunction()
{
    return true;
}
}   // namespace ns_Script_TestAllCellsFunction

// @f4 0x1405247f0
namespace ns_Script_RenderTestCellFunction {
extern "C" void* pPlayer_2;
extern "C" void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern "C" char str_RenderTestCell_complete_Check_warnings_f;
extern "C" void TESObjectCELL_RenderTestCell(void* self, uint32_t a, uint32_t b);
extern "C" void ConsoleLog_PrintLine(void* self, const char* msg);

extern "C" bool Script_RenderTestCellFunction()
{
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(pPlayer_2) + 0xb8);
    if (p != nullptr) {
        TESObjectCELL_RenderTestCell(p, 0, 0);
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, &str_RenderTestCell_complete_Check_warnings_f);
        return true;
    }
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "RenderTestCell failed: no cell");
    return true;
}
}   // namespace ns_Script_RenderTestCellFunction

// @f4 0x140524850
namespace ns_Script_RenderTestHereFunction {
// src: PC_PDB_2019 NiPoint3
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}

    float x;
    float y;
    float z;
};

// One row of a rotation matrix (padded to 16 bytes).
struct Unknown_MatrixRow {
    float x;
    float y;
    float z;
    float w;
};

// src: PC_PDB_2019 NiMatrix3
struct NiMatrix3 {
    Unknown_MatrixRow entry0;
    Unknown_MatrixRow entry1;
    Unknown_MatrixRow entry2;
};

// src: PC_PDB_2019 NiTransform
struct NiTransform {
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiNode;

// src: PC_PDB_2019 NiAVObject (the members this function reads)
class NiAVObject {
public:
    virtual ~NiAVObject();

    uint32_t m_uiRefCount;
    const char* m_kName;
    void* m_spControllers;
    void* pExtra;
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};

class TESObjectCELL;

// src: PC_PDB_2019 TESForm
class TESForm {
public:
    void* sourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// The parent cell at 0xb8.  src: PC_PDB_2019 TESObjectREFR
class TESObjectREFR : public TESForm {
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual void Unk1d0();
    virtual void Unk1d8();
    virtual void Unk1e0();
    virtual void Unk1e8();
    virtual void Unk1f0();
    virtual void Unk1f8();
    virtual void Unk200();
    virtual void Unk208();
    virtual void Unk210();
    virtual void Unk218();
    virtual void Unk220();
    virtual void Unk228();
    virtual void Unk230();
    virtual void Unk238();
    virtual void Unk240();
    virtual void Unk248();
    virtual void Unk250();
    virtual void Unk258();
    virtual void Unk260();
    virtual void Unk268();
    virtual void Unk270();
    virtual void Unk278();
    virtual void Unk280();
    virtual void Unk288();
    virtual void Unk290();
    virtual void Unk298();
    virtual void Unk2a0();
    virtual void Unk2a8();
    virtual void Unk2b0();
    virtual void Unk2b8();
    virtual void Unk2c0();
    virtual void Unk2c8();
    virtual void Unk2d0();
    virtual void Unk2d8();
    virtual void Unk2e0();
    virtual void Unk2e8();
    virtual void Unk2f0();
    virtual void Unk2f8();
    virtual void Unk300();
    virtual void Unk308();
    virtual void Unk310();
    virtual void Unk318();
    virtual void Unk320();
    virtual void Unk328();
    virtual void Unk330();
    virtual void Unk338();
    virtual void Unk340();
    virtual void Unk348();
    virtual void Unk350();
    virtual void Unk358();
    virtual void Unk360();
    virtual void Unk368();
    virtual void Unk370();
    virtual void Unk378();
    virtual void Unk380();
    virtual void Unk388();
    virtual void Unk390();
    virtual void Unk398();
    virtual void Unk3a0();
    virtual void Unk3a8();
    virtual void Unk3b0();
    virtual void Unk3b8();
    virtual void Unk3c0();
    virtual void Unk3c8();
    virtual void Unk3d0();
    virtual void Unk3d8();
    virtual void Unk3e0();
    virtual void Unk3e8();
    virtual void Unk3f0();
    virtual void Unk3f8();
    virtual void Unk400();
    virtual void Unk408();
    virtual void Unk410();
    virtual void Unk418();
    virtual void Unk420();
    virtual void Unk428();
    virtual void Unk430();
    virtual void Unk438();
    virtual void Unk440();
    virtual void Unk448();
    virtual void Unk450();
    virtual void Unk458();
    virtual NiAVObject* Unk460();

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
    TESObjectCELL* parentCell;
};

// src: f4decomp_symbols.json (TESObjectCELL::RenderTestCell)
class TESObjectCELL {
public:
    struct RENDER_TEST_DATA;

    static void RenderTestCell(TESObjectCELL* apCell, RENDER_TEST_DATA* apTestData, NiPoint3* apTestCoord);
};

// The player.
extern TESObjectREFR* pPlayer_2;

// The console's text log.  src: f4decomp_symbols.json (ConsoleLog::PrintLine)
class ConsoleLog {
public:
    static ConsoleLog* GetSingleton();
    void PrintLine(const char* apFormat, ...);
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

inline ConsoleLog* ConsoleLog::GetSingleton()
{
    return BSTSingletonSDMBase_pinstanceS_ConsoleLog;
}

struct SCRIPT_PARAMETER;
class ScriptLocals;

// A script.  src: PC_PDB_2019 Script
class Script {
public:
    static bool RenderTestHereFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset);
};

// src: PC_PDB_2019 0x140524850
bool Script::RenderTestHereFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    if (pPlayer_2->parentCell) {
        NiPoint3 playerloc = pPlayer_2->Unk460()->m_kWorld.m_Translate;
        TESObjectCELL::RenderTestCell(pPlayer_2->parentCell, nullptr, &playerloc);
        ConsoleLog::GetSingleton()->PrintLine("RenderTestCell complete. Check warnings file for more info.");
    } else {
        ConsoleLog::GetSingleton()->PrintLine("RenderTestCell failed: no cell");
    }
    return true;
}
}   // namespace ns_Script_RenderTestHereFunction

// @f4 0x1405248f0
namespace ns_Script_SetCinematicParamFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The cinematic part of the active image-space settings; three of its values are set here.
struct ImageSpaceCinematic {
    float unk00;
    float unk04;
    float unk08;
    float unk0C;
    float unk10;
    float unk14;
    float unk18;
    float unk1C;
    float unk20;
    float value24;
    float value28;
    float value2C;
};

// src: reasoned name. The image-space manager; it hands out the current cinematic settings.
class ImageSpaceManager {
public:
    ImageSpaceCinematic* GetConsoleBaseData();  // the current cinematic settings
};

extern ImageSpaceManager* ImageSpaceManager_pInstance;  // the image-space manager

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetCinematicParam" (short name "SCP", help "Sets various values for the imagespace cinematics"), opcode
// 0x194; this is the command's execute function, named the way the modding community names command handlers
// (Cmd_<command>_Execute).
// Writes its three float arguments into the current cinematic image-space settings.
bool Cmd_SetCinematicParam_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    float second = 0.0f;
    float first = 0.0f;
    float third = 0.0f;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first, &second, &third)) {
        return false;
    }
    ImageSpaceCinematic* cinematic = ImageSpaceManager_pInstance->GetConsoleBaseData();
    cinematic->value28 = second;
    cinematic->value24 = first;
    cinematic->value2C = third;
    return true;
}
}   // namespace ns_Script_SetCinematicParamFunction

// @f4 0x1405249a0
namespace ns_Script_SetTintParamFunction {
class TESObjectREFR;

// src: PC_PDB_2019 ImageSpaceBaseData
struct ImageSpaceBaseData {
    float fHDRDataA[9];
    float fCinematicDataA[3];
    float fTintDataA[4];
    float fDOFDataA[6];
};

// src: PC_PDB_2019 ImageSpaceManager, f4decomp_symbols.json
class ImageSpaceManager {
public:
    ImageSpaceBaseData* GetConsoleBaseData();
};

extern ImageSpaceManager* ImageSpaceManager_pInstance;

// The console's text log.  src: f4decomp_symbols.json (ConsoleLog::PrintLine)
class ConsoleLog {
public:
    static ConsoleLog* GetSingleton();
    void PrintLine(const char* apFormat, ...);
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

inline ConsoleLog* ConsoleLog::GetSingleton()
{
    return BSTSingletonSDMBase_pinstanceS_ConsoleLog;
}

struct SCRIPT_PARAMETER;
class ScriptLocals;

// A script.  src: PC_PDB_2019 Script, f4decomp_symbols.json
class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, uint32_t& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool SetTintParamFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset);
};

// src: PC_PDB_2019 0x1405249a0
bool Script::SetTintParamFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    float fr = 0.0f;
    float fg = 0.0f;
    float fb = 0.0f;
    float fa = 0.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &fr, &fg, &fb, &fa)) {
        ConsoleLog::GetSingleton()->PrintLine("params: R G B A");
        return false;
    }
    ImageSpaceBaseData* pData = ImageSpaceManager_pInstance->GetConsoleBaseData();
    pData->fTintDataA[1] = fr;
    pData->fTintDataA[2] = fg;
    pData->fTintDataA[3] = fb;
    pData->fTintDataA[0] = fa;
    return true;
}
}   // namespace ns_Script_SetTintParamFunction

// @f4 0x140524a80
namespace ns_Script_SetHDRParamFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The cinematic part of the active image-space settings; three of its values are set here.
struct ImageSpaceCinematic {
    float unk00;
    float unk04;
    float unk08;
    float unk0C;
    float unk10;
    float unk14;
    float unk18;
    float unk1C;
    float unk20;
    float value24;
    float value28;
    float value2C;
};

// src: reasoned name. The image-space manager; it hands out the current cinematic settings.
class ImageSpaceManager {
public:
    ImageSpaceCinematic* GetConsoleBaseData();  // the current cinematic settings
};

extern ImageSpaceManager* ImageSpaceManager_pInstance;  // the image-space manager

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetHDRParam" (short name "SHP", help "Sets various values for the HDR shader"), opcode 0x196; this is
// the command's execute function, named the way the modding community names command handlers (Cmd_<command>_Execute).
// Writes its nine float arguments into the current image-space settings block.
bool Cmd_SetHDRParam_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                             TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                             uint32_t& offset)
{
    float arg6 = 0.0f;
    float arg7 = 0.0f;
    float arg4 = 0.0f;
    float arg5 = 0.0f;
    float arg1 = 0.0f;
    float arg2 = 0.0f;
    float arg3 = 0.0f;
    float arg8 = 0.0f;
    float arg9 = 0.0f;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &arg1, &arg2,
                       &arg3, &arg4, &arg5, &arg6, &arg7, &arg8, &arg9)) {
        return false;
    }
    ImageSpaceCinematic* settings = ImageSpaceManager_pInstance->GetConsoleBaseData();
    settings->unk10 = arg6;
    settings->unk14 = arg7;
    settings->unk08 = arg4;
    settings->unk0C = arg5;
    settings->unk00 = arg1;
    settings->unk04 = arg3;
    settings->unk18 = arg8;
    settings->unk1C = arg9;
    settings->unk20 = arg2;
    return true;
}
}   // namespace ns_Script_SetHDRParamFunction

// @f4 0x140524bc0
namespace ns_Script_PrintHDRParamFunction {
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

// HDR, cinematic and tint values of an image space; the field names come from the strings this command prints.
struct ImageSpaceBaseData {
    float eyeAdaptSpeed;       // 00
    float bloomRadius;         // 04
    float bloomThreshold;      // 08
    float bloomScale;          // 0C
    float targetLuminanceMin;  // 10
    float targetLuminanceMax;  // 14
    float sunlightScale;       // 18
    float skyScale;            // 1C
    float eyeAdaptStrength;    // 20
    float saturation;          // 24
    float brightness;          // 28
    float contrast;            // 2C
    float tintAmount;          // 30
    float tintRed;             // 34
    float tintGreen;           // 38
    float tintBlue;            // 3C
};

// The part of the image-space manager this command reads.
struct ImageSpaceManagerState {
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
    ImageSpaceBaseData* baseData;      // 60
    ImageSpaceBaseData* overrideData;  // 68
};

extern ImageSpaceManagerState* ImageSpaceManager_pInstance;  // the image-space manager

// src: STRING "PrintHDRParam" (short name "PHP", help "Prints current HDR settings."), opcode 0x199; this is the
// command's execute function, named the way the modding community names command handlers (Cmd_<command>_Execute).
// Prints the active image-space values (the override when one is set) on the console.
bool Cmd_PrintHDRParam_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                               TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                               uint32_t& offset)
{
    const ImageSpaceBaseData* data =
        ImageSpaceManager_pInstance->overrideData ? ImageSpaceManager_pInstance->overrideData : ImageSpaceManager_pInstance->baseData;
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("*HDR*  Eye Adapt Speed: %f    Eye Adapt Strength: %f", data->eyeAdaptSpeed,
                                 data->eyeAdaptStrength);
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("     Bloom Radius: %f    Bloom Threshold: %f   Bloom Scale: %f", data->bloomRadius,
                                 data->bloomThreshold, data->bloomScale);
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("     Target Luminance: %f %f", data->targetLuminanceMin, data->targetLuminanceMax);
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("     Sunlight Scale: %f    Sky Scale: %f", data->sunlightScale, data->skyScale);
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("*Cinematic*  Saturation: %f   Brightness: %f   Contrast: %f", data->saturation,
                                 data->brightness, data->contrast);
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("*Tint*  R: %f   G: %f   B: %f   Amount: %f", data->tintRed, data->tintGreen,
                                 data->tintBlue, data->tintAmount);
    return true;
}
}   // namespace ns_Script_PrintHDRParamFunction

// @f4 0x140524d40
namespace ns_Script_ToggleHDRDebugFunction {
// Always true (a trivial override).
bool Script_ToggleHDRDebugFunction()
{
    return true;
}
}   // namespace ns_Script_ToggleHDRDebugFunction

// @f4 0x140524d50
namespace ns_Script_ShowRefPositionFunction {
// Always true (a trivial override).
bool Script_ShowRefPositionFunction()
{
    return true;
}
}   // namespace ns_Script_ShowRefPositionFunction

// @f4 0x140524d60
namespace ns_Script_ShowPivotFunction {
// Always true (a trivial override).
bool Script_ShowPivotFunction()
{
    return true;
}
}   // namespace ns_Script_ShowPivotFunction

// @f4 0x140524d70
namespace ns_Script_ForceEnablePlayerControls {
struct ScriptParameters;
struct Script;
struct ScriptState;
struct ObjectReference;
struct ControlMap;

bool Script_ParseParameters(const ScriptParameters* parameters, const uint8_t* bytecode, uint32_t* offset,
    ObjectReference* subject, ObjectReference* caller, Script* script, ScriptState* state, ...);
void BSInputEnableManager_ForceUserEventEnabled(ControlMap* controls, uint32_t mask, bool enabled);
void BSInputEnableManager_ForceOtherEventEnabled(ControlMap* controls, uint32_t mask, bool enabled);
extern ControlMap* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

bool Script_ForceEnablePlayerControls(const ScriptParameters* parameters, const uint8_t* bytecode, ObjectReference* subject,
    ObjectReference* caller, Script* script, ScriptState* state, double* result, uint32_t* offset)
{
    uint32_t movement = 1;
    uint32_t activate = 1;
    uint32_t fighting = 1;
    uint32_t cameraSwitch = 1;
    uint32_t looking = 1;
    uint32_t sneaking = 1;
    uint32_t menu = 1;
    uint32_t journalTabs = 1;
    uint32_t vats = 1;
    uint32_t favorites = 1;
    uint32_t running = 1;

    if (!Script_ParseParameters(parameters, bytecode, offset, subject, caller, script, state,
        &movement, &fighting, &cameraSwitch, &looking, &sneaking, &menu,
        &activate, &journalTabs, &vats, &favorites, &running))
    {
        return false;
    }

    uint32_t inputMask = 0;
    uint32_t secondaryMask = 0;
    if (movement) inputMask |= 0x401;
    if (fighting) inputMask |= 0x40;
    if (looking) inputMask |= 0x02;
    if (sneaking) inputMask |= 0x80;
    if (menu) inputMask |= 0x100;

    if (cameraSwitch) secondaryMask |= 0x08;
    if (journalTabs) secondaryMask |= 0x01;
    if (activate) secondaryMask |= 0x02;
    if (vats) secondaryMask |= 0x10;
    if (favorites) secondaryMask |= 0x20;
    if (running) secondaryMask |= 0x100;

    if (inputMask)
    {
        BSInputEnableManager_ForceUserEventEnabled(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, inputMask, true);
    }
    if (secondaryMask)
    {
        BSInputEnableManager_ForceOtherEventEnabled(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, secondaryMask, true);
    }
    return true;
}
}   // namespace ns_Script_ForceEnablePlayerControls

// @f4 0x140524f10
namespace ns_Script_ResetForceEnabledPlayerControls {
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

void BSInputEnableManager_ClearForcedState(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool Script_ResetForceEnabledPlayerControls(void* context, void* const& item)
{
    BSInputEnableManager_ClearForcedState(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, item);
    return true;
}
}   // namespace ns_Script_ResetForceEnabledPlayerControls

// @f4 0x140524f30
namespace ns_Script_PlayVATSCamerasFunction {
// src: PC_PDB_2019 0x140524f30

struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;
class BGSCameraPath;

// A loaded form: its type code sits at +0x1a.
struct Form {
    uint8_t unk00[0x1a];
    uint8_t formType;
};

class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                unsigned int& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
                                Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool PlayVATSCamerasFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                        TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                        ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

class VATS {
public:
    void SetForceCameraPath(BGSCameraPath* apPath);
};

class ConsoleLog {
public:
    void PrintLine(const char* apFormat, ...);
};

extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern __declspec(thread) bool Script_m_bSystemOutput;

Form* TESForm_GetFormByEditorID_char(const char* apEditorID);

// Queues the named camera path for the next VATS playback and reports it on the console.
bool Script::PlayVATSCamerasFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                     TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                     ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    char name[0x200];
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript,
                         apScriptLocals, name))
        return false;

    Form* form = TESForm_GetFormByEditorID_char(name);
    BGSCameraPath* path = (form && form->formType == 0x64) ? (BGSCameraPath*)form : 0;
    BSTSingletonSDMBase_pinstanceS_VATS->SetForceCameraPath(path);
    if (Script_m_bSystemOutput) {
        if (path)
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("PlayVATSCameras '%s' queued for next VATS playback.", name);
        else
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("PlayVATSCameras '%s' not found.", name);
    }
    return true;
}
}   // namespace ns_Script_PlayVATSCamerasFunction

// @f4 0x140525010
namespace ns_Script_ShowQuestLogFunction {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;
class TESQuestStageItem;
class TESQuest;

class QuestName;
struct QuestNameMethods { char pad[0x40]; const char* (*get)(QuestName*); };
class QuestName { public: QuestNameMethods* methods; };
class TESQuest { public: char pad[0x28]; QuestName name; static void GetQuestLog(BSSimpleList<TESQuestStageItem*>*, TESQuest*, bool, bool, bool); };
class TESQuestStageItem { public: char pad[0x18]; TESQuest* quest; const char* GetLogEntry(const TESQuest*) const; };
class ConsoleLog { public: void PrintLine(const char*, ...); };
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern const char str_empty_22[], str_s[];
extern "C" void BSSimpleList_TESQuestStageItem_dtor(BSSimpleList<TESQuestStageItem*>*);
class Script { public:
    static bool ParseParameters(const SCRIPT_PARAMETER*, const char*, unsigned&, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, ...);
    static bool ShowQuestLogFunction(const SCRIPT_PARAMETER*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, float&, unsigned&);
};
// src: PC_PDB_2019 0x140525010
bool Script::ShowQuestLogFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float&, unsigned& auiOffset)
{
    int iShowCompleted = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &iShowCompleted)) return false;
    BSSimpleList<TESQuestStageItem*> questLog;
    questLog.m_item = 0;
    questLog.m_pkNext = 0;
    TESQuest::GetQuestLog(&questLog, 0, iShowCompleted != 0, false, false);
    BSSimpleList<TESQuestStageItem*>* pNode = &questLog;
    while (pNode && pNode->m_item)
    {
        TESQuestStageItem* pItem = pNode->m_item;
        pNode = pNode->m_pkNext;
        TESQuest* pQuest = pItem->quest;
        char message[260] = {};
        strncpy_s(message, pItem->GetLogEntry(pQuest), sizeof(message) - 1);
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_empty_22);
        ConsoleLog* pC = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
        pC->PrintLine(str_s, pItem->quest->name.methods->get(&pItem->quest->name));
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_s, message);
    }
    BSSimpleList_TESQuestStageItem_dtor(&questLog);
    return true;
}
}   // namespace ns_Script_ShowQuestLogFunction

// @f4 0x140525180
namespace ns_Script_ShowFullQuestLogFunction {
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

// The full-name component of a form (its virtual GetFullName is slot 8, vtable offset 0x40).
class ShowFullQuestLogFullName {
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

// One quest log entry: its quest at +0x18.
struct ShowFullQuestLogEntry {
    char unk00[0x18];  // 00
    TESQuest* quest;   // 18
};

// A singly linked list of log entries (an item and the next node).
struct ShowFullQuestLogNode {
    ShowFullQuestLogEntry* item;  // 00
    ShowFullQuestLogNode* next;   // 08
};

// Fills the list with a quest's log entries.
void TESQuest_GetQuestLog(ShowFullQuestLogNode* list, TESQuest* quest, void* unk1, void* unk2, bool unk3);
const char* TESQuestStageItem_GetLogEntry(ShowFullQuestLogEntry* entry, TESQuest* quest);  // an entry's log text
void BSSimpleList_TESQuestStageItem_dtor(ShowFullQuestLogNode* list);                              // frees the list's nodes

// The quest's full-name component (+0x28).
inline ShowFullQuestLogFullName* QuestFullNameOf(TESQuest* quest)
{
    return reinterpret_cast<ShowFullQuestLogFullName*>(reinterpret_cast<char*>(quest) + 0x28);
}

// src: STRING "ShowFullQuestLog" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Prints every log entry of a quest: a separator line, the quest's name and the entry's text.
bool Cmd_ShowFullQuestLog_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                  TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                  ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESQuest* quest = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &quest)) {
        return false;
    }
    ShowFullQuestLogNode list;
    list.item = NULL;
    list.next = NULL;
    TESQuest_GetQuestLog(&list, quest, NULL, NULL, false);
    for (ShowFullQuestLogNode* node = &list; node && node->item; ) {
        ShowFullQuestLogEntry* entry = node->item;
        node = node->next;
        TESQuest* owner = entry->quest;
        char text[260] = {};
        strncpy_s(text, TESQuestStageItem_GetLogEntry(entry, owner), 259);
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("------------------------------------------------");
        ConsoleLog* console = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
        console->ConsoleLog_PrintLine("%s", QuestFullNameOf(entry->quest)->GetFullName());
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("%s", text);
    }
    BSSimpleList_TESQuestStageItem_dtor(&list);
    return true;
}
}   // namespace ns_Script_ShowFullQuestLogFunction

// @f4 0x1405252f0
namespace ns_Script_ShowQuestTargetsFunction {
class TESQuest;
class QuestTargetArray;
class TESObjectREFR;
struct SCRIPT_PARAMETER;

// One slot of the quest-target scatter table: the quest key, its target array and the next slot in the chain.
struct BSTScatterTableEntry
{
    TESQuest* pKey;              // 0x00
    QuestTargetArray* pValue;    // 0x08
    BSTScatterTableEntry* pNext; // 0x10
};

// Tests whether a scatter-table slot is empty.
static inline bool IsEmpty(const BSTScatterTableEntry* cur, const BSTScatterTableEntry* end)
{
    return cur < end && cur->pNext == nullptr;
}

// Spin lock guarding the player's quest target table.  src: PDB 1.10.155
struct GuardLock
{
    unsigned int uiOwningThread; // 0x00
    volatile long uiLockCount;   // 0x04
};

struct PlayerCharacter;

extern "C" void BSSpinLock_Lock(GuardLock* apLock, const char* apId); // BSSpinLock::Lock  // src: PDB 1.10.155
extern "C" int ShowQuestTargetsFunctor_operator_call(struct ShowQuestTargetsFunctor* apSelf, TESQuest** apKey, QuestTargetArray* apValue); // ShowQuestTargetsFunctor::operator()  // src: PDB 1.10.155
extern "C" PlayerCharacter* pPlayer_2;                            // pPlayer  // src: PDB 1.10.155

struct ShowQuestTargetsFunctor
{
    char unused[1];

    int operator()(BSTScatterTableEntry* entry)
    {
        return ShowQuestTargetsFunctor_operator_call(this, &entry->pKey, entry->pValue);
    }
};

// BSTHashMap<TESQuest *, QuestTargetArray *>: open-addressed table with chaining.
struct QuestTargetsMap
{
    char pad0[4];
    unsigned int uiSize;               // 0x04
    unsigned int uiFree;               // 0x08
    unsigned int uiLastFree;           // 0x0C
    BSTScatterTableEntry* pTerminator; // 0x10
    char pad18[8];
    BSTScatterTableEntry* pTable; // 0x20

    BSTScatterTableEntry* End() const
    {
        if (pTable)
            return pTable + uiSize;
        return nullptr;
    }

    __forceinline void ForEach(ShowQuestTargetsFunctor& show)
    {
        BSTScatterTableEntry* slots = pTable;
        BSTScatterTableEntry* current = nullptr;
        BSTScatterTableEntry* limit = nullptr;
        if (slots)
        {
            current = slots;
            limit = slots + uiSize;
            while (IsEmpty(current, limit))
                ++current;
        }
        BSTScatterTableEntry* end = End();

        int result = 1;
        while (current != end && result == 1)
        {
            result = show(current);
            do
                ++current;
            while (current < limit && current->pNext == nullptr);
        }
    }
};

struct PlayerCharacter
{
    char pad0[0x630];
    GuardLock QuestTargetLock; // 0x630
    char pad638[0x7f8 - 0x638];
    QuestTargetsMap QuestTargets; // 0x7F8
};

// Holds the lock across the enumeration.  src: PDB 1.10.155
struct QuestTargetAccess
{
    GuardLock* lock;

    void Enter(GuardLock& target)
    {
        lock = &target;
        BSSpinLock_Lock(lock, nullptr);
    }

    void Leave()
    {
        if (lock != nullptr)
        {
            long lockCount = lock->uiLockCount;
            if (lockCount - 1 == 0)
            {
                lock->uiOwningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange(&lock->uiLockCount, 0, lockCount);
            }
            else
            {
                _InterlockedDecrement(&lock->uiLockCount);
            }
        }
    }
};

// Enumerates the player's active quest targets and draws their markers.
bool Script_ShowQuestTargetsFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                   TESObjectREFR* apRefObject, TESObjectREFR* apContainer)
{
    PlayerCharacter* player = pPlayer_2;
    QuestTargetAccess access;
    access.Enter(player->QuestTargetLock);

    ShowQuestTargetsFunctor showFunc;
    player->QuestTargets.ForEach(showFunc);

    access.Leave();
    return true;
}
}   // namespace ns_Script_ShowQuestTargetsFunction

// @f4 0x1405253f0
namespace ns_Script_MoveToQuestTargetFunction {
class HandleRefObject
{
public:
	virtual ~HandleRefObject();
	virtual void DeleteThis();

	void DecRefHandle()
	{
		if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
			DeleteThis();
	}

	long refCount;
};

struct TargetRef
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	HandleRefObject handle;
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

struct RefHandle
{
	RefHandle() : value(BSUntypedPointerHandle_21_5_hNull) {}
	RefHandle(const RefHandle& other) : value(other.value) {}

	uint32_t value;
};

struct TargetLink
{
	void* first;
};

struct TargetItem
{
	uint8_t unk00[0x20];
	TargetLink* links;
	uint8_t unk28[0x8];
	uint32_t linkCount;
};

struct TargetList
{
	TargetItem** items;
	uint64_t capacity;
	uint32_t count;
};

extern void* pPlayer_2;
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern const char str_Target_index_out_of_bounds_Must_be_betwe[];

bool Script_ParseParameters(void* paramInfo, void* scriptData, void* opcodeOffset, void* thisObj, void* containingObj,
	void* script, void* locals, void** reference, int32_t* index);
bool PlayerCharacter_GetQuestTargetArray(void* manager, void** reference, TargetList** targets);
RefHandle* TESQuestTarget_REF_DATA_GetReference(void* link, void* storage, bool create);
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(RefHandle* handle, TargetRef** target);
void Script_MoveToFunctionBase(void* manager, TargetRef* target, float x, float y, float z);
void ConsoleLog_PrintLine(void* console, const char* format, ...);

// Console command: applies the manager's action to the reference's current target with the given index.
bool Script_MoveToQuestTargetFunction(void* paramInfo, void* scriptData, void* thisObj, void* containingObj, void* script, void* locals,
	void* result, void* opcodeOffset)
{
	int32_t index = 1;
	void* reference = NULL;
	if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, script, locals, &reference, &index))
		return false;
	if (!reference)
		return true;
	TargetList* targets;
	if (!PlayerCharacter_GetQuestTargetArray(pPlayer_2, &reference, &targets) || !targets || !targets->count)
	{
		ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "No current targets");
		return true;
	}
	uint32_t count = targets->count;
	if (index <= 0 || index > static_cast<int32_t>(count))
	{
		ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Target_index_out_of_bounds_Must_be_betwe, count);
		return true;
	}
	TargetItem* item = targets->items[static_cast<uint32_t>(index - 1)];
	uint32_t storage;
	RefHandle handle = (item->linkCount > 0 && item->links->first) ? *TESQuestTarget_REF_DATA_GetReference(item->links->first, &storage, true)
		: RefHandle();
	TargetRef* target = NULL;
	BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&handle, &target);
	TargetRef* object = target;
	if (!object)
		return true;
	Script_MoveToFunctionBase(pPlayer_2, object, 0.0f, 0.0f, 0.0f);
	object->handle.DecRefHandle();
	return true;
}
}   // namespace ns_Script_MoveToQuestTargetFunction

// @f4 0x1405255a0
namespace ns_Script_ShowSPECIALMenu {
extern void* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

void* InterfaceStrings_QSPECIALMenu();
void UIMessageQueue_AddMessage(void*, void*, int);

bool Script_ShowSPECIALMenu()
{
    void* value = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    UIMessageQueue_AddMessage(value, InterfaceStrings_QSPECIALMenu(), 1);
    return true;
}
}   // namespace ns_Script_ShowSPECIALMenu

// @f4 0x1405255e0
namespace ns_Script_ReloadCurrentClimate {
typedef void (*StoredCallback1)(uint64_t);
typedef void (*StoredCallback2)(uint64_t, uint64_t);
uint64_t Sky_GetInstance();
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESFile_GetThreadSafeFile(uint64_t, uint64_t);
void TESFile_OpenTES(uint64_t, uint64_t, uint64_t);
void TESFile_FindForm(uint64_t, uint64_t);
void Sky_SetCurrentClimate(uint64_t, uint64_t, uint8_t);

uint8_t Script_ReloadCurrentClimate(void)

{
  int64_t *value1;
  int64_t value2;
  uint64_t value3;

  value2 = Sky_GetInstance();
  value1 = *(int64_t **)(value2 + 0x40);
  value2 = TESForm_GetFile((uint64_t)(value1),(uint32_t)(0xffffffff));
  if (value2 != 0) {
    value3 = TESFile_GetThreadSafeFile((uint64_t)(value2),(uint64_t)(0x4000));
    TESFile_OpenTES((uint64_t)(value3),(uint64_t)(0),(uint64_t)(0));
    TESFile_FindForm((uint64_t)(value3),(uint64_t)(value1));
    (*reinterpret_cast<const StoredCallback1*>((*value1 + 0x40)))((uint64_t)(value1));
    (*reinterpret_cast<const StoredCallback2*>((*value1 + 0x48)))((uint64_t)(value1), (uint64_t)(value3));
    value3 = Sky_GetInstance();
    Sky_SetCurrentClimate((uint64_t)(value3),(uint64_t)(value1),(uint8_t)(1));
  }
  return 1;
}
}   // namespace ns_Script_ReloadCurrentClimate

// @f4 0x140525670
namespace ns_Script_ReloadCurrentWeather {
typedef void (*StoredCallback1)(uint64_t);
typedef void (*StoredCallback2)(uint64_t, uint64_t);
uint64_t Sky_GetInstance();
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESFile_GetThreadSafeFile(uint64_t, uint64_t);
void TESFile_OpenTES(uint64_t, uint64_t, uint64_t);
void TESFile_FindForm(uint64_t, uint64_t);

uint8_t Script_ReloadCurrentWeather(void)

{
  int64_t *value1;
  int64_t value2;
  uint64_t value3;

  value2 = Sky_GetInstance();
  value1 = *(int64_t **)(value2 + 0x48);
  value2 = TESForm_GetFile((uint64_t)(value1),(uint32_t)(0xffffffff));
  if (value2 != 0) {
    value3 = TESFile_GetThreadSafeFile((uint64_t)(value2),(uint64_t)(0x4000));
    TESFile_OpenTES((uint64_t)(value3),(uint64_t)(0),(uint64_t)(0));
    TESFile_FindForm((uint64_t)(value3),(uint64_t)(value1));
    (*reinterpret_cast<const StoredCallback1*>((*value1 + 0x40)))((uint64_t)(value1));
    (*reinterpret_cast<const StoredCallback2*>((*value1 + 0x48)))((uint64_t)(value1), (uint64_t)(value3));
  }
  return 1;
}
}   // namespace ns_Script_ReloadCurrentWeather

// @f4 0x1405256f0
namespace ns_Script_TestSeenData {
// Always true (a trivial override).
bool Script_TestSeenData()
{
    return true;
}
}   // namespace ns_Script_TestSeenData

// @f4 0x140525700
namespace ns_Script_TestLocalMap {
// Always true (a trivial override).
bool Script_TestLocalMap()
{
    return true;
}
}   // namespace ns_Script_TestLocalMap

// @f4 0x140525710
namespace ns_Script_SetInChargenFunction {
struct SCRIPT_PARAMETER;
class ScriptLocals;
class TESObjectREFR;

// The player.  src: PC_PDB_2019 PlayerCharacter (byCharGenFlag at 0xcf2)
class PlayerCharacter {
public:
    enum {
        CHARGEN_WAITING_DISABLED = 1,
        CHARGEN_ACTIVATION_MESSAGE = 2,
        CHARGEN_SAVING_DISABLED = 4
    };

    void SetCharGenFlags(bool abWaitingDisabled, bool abActivationMessageEnabled, bool abSavingDisabled)
    {
        if (abWaitingDisabled) {
            byCharGenFlag |= CHARGEN_WAITING_DISABLED;
        } else {
            byCharGenFlag &= ~CHARGEN_WAITING_DISABLED;
        }
        if (abActivationMessageEnabled) {
            byCharGenFlag |= CHARGEN_ACTIVATION_MESSAGE;
        } else {
            byCharGenFlag &= ~CHARGEN_ACTIVATION_MESSAGE;
        }
        if (abSavingDisabled) {
            byCharGenFlag |= CHARGEN_SAVING_DISABLED;
        } else {
            byCharGenFlag &= ~CHARGEN_SAVING_DISABLED;
        }
    }

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4a0;
    uint64_t unk4a8;
    uint64_t unk4b0;
    uint64_t unk4b8;
    uint64_t unk4c0;
    uint64_t unk4c8;
    uint64_t unk4d0;
    uint64_t unk4d8;
    uint64_t unk4e0;
    uint64_t unk4e8;
    uint64_t unk4f0;
    uint64_t unk4f8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5a0;
    uint64_t unk5a8;
    uint64_t unk5b0;
    uint64_t unk5b8;
    uint64_t unk5c0;
    uint64_t unk5c8;
    uint64_t unk5d0;
    uint64_t unk5d8;
    uint64_t unk5e0;
    uint64_t unk5e8;
    uint64_t unk5f0;
    uint64_t unk5f8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    uint64_t unk698;
    uint64_t unk6a0;
    uint64_t unk6a8;
    uint64_t unk6b0;
    uint64_t unk6b8;
    uint64_t unk6c0;
    uint64_t unk6c8;
    uint64_t unk6d0;
    uint64_t unk6d8;
    uint64_t unk6e0;
    uint64_t unk6e8;
    uint64_t unk6f0;
    uint64_t unk6f8;
    uint64_t unk700;
    uint64_t unk708;
    uint64_t unk710;
    uint64_t unk718;
    uint64_t unk720;
    uint64_t unk728;
    uint64_t unk730;
    uint64_t unk738;
    uint64_t unk740;
    uint64_t unk748;
    uint64_t unk750;
    uint64_t unk758;
    uint64_t unk760;
    uint64_t unk768;
    uint64_t unk770;
    uint64_t unk778;
    uint64_t unk780;
    uint64_t unk788;
    uint64_t unk790;
    uint64_t unk798;
    uint64_t unk7a0;
    uint64_t unk7a8;
    uint64_t unk7b0;
    uint64_t unk7b8;
    uint64_t unk7c0;
    uint64_t unk7c8;
    uint64_t unk7d0;
    uint64_t unk7d8;
    uint64_t unk7e0;
    uint64_t unk7e8;
    uint64_t unk7f0;
    uint64_t unk7f8;
    uint64_t unk800;
    uint64_t unk808;
    uint64_t unk810;
    uint64_t unk818;
    uint64_t unk820;
    uint64_t unk828;
    uint64_t unk830;
    uint64_t unk838;
    uint64_t unk840;
    uint64_t unk848;
    uint64_t unk850;
    uint64_t unk858;
    uint64_t unk860;
    uint64_t unk868;
    uint64_t unk870;
    uint64_t unk878;
    uint64_t unk880;
    uint64_t unk888;
    uint64_t unk890;
    uint64_t unk898;
    uint64_t unk8a0;
    uint64_t unk8a8;
    uint64_t unk8b0;
    uint64_t unk8b8;
    uint64_t unk8c0;
    uint64_t unk8c8;
    uint64_t unk8d0;
    uint64_t unk8d8;
    uint64_t unk8e0;
    uint64_t unk8e8;
    uint64_t unk8f0;
    uint64_t unk8f8;
    uint64_t unk900;
    uint64_t unk908;
    uint64_t unk910;
    uint64_t unk918;
    uint64_t unk920;
    uint64_t unk928;
    uint64_t unk930;
    uint64_t unk938;
    uint64_t unk940;
    uint64_t unk948;
    uint64_t unk950;
    uint64_t unk958;
    uint64_t unk960;
    uint64_t unk968;
    uint64_t unk970;
    uint64_t unk978;
    uint64_t unk980;
    uint64_t unk988;
    uint64_t unk990;
    uint64_t unk998;
    uint64_t unk9a0;
    uint64_t unk9a8;
    uint64_t unk9b0;
    uint64_t unk9b8;
    uint64_t unk9c0;
    uint64_t unk9c8;
    uint64_t unk9d0;
    uint64_t unk9d8;
    uint64_t unk9e0;
    uint64_t unk9e8;
    uint64_t unk9f0;
    uint64_t unk9f8;
    uint64_t unka00;
    uint64_t unka08;
    uint64_t unka10;
    uint64_t unka18;
    uint64_t unka20;
    uint64_t unka28;
    uint64_t unka30;
    uint64_t unka38;
    uint64_t unka40;
    uint64_t unka48;
    uint64_t unka50;
    uint64_t unka58;
    uint64_t unka60;
    uint64_t unka68;
    uint64_t unka70;
    uint64_t unka78;
    uint64_t unka80;
    uint64_t unka88;
    uint64_t unka90;
    uint64_t unka98;
    uint64_t unkaa0;
    uint64_t unkaa8;
    uint64_t unkab0;
    uint64_t unkab8;
    uint64_t unkac0;
    uint64_t unkac8;
    uint64_t unkad0;
    uint64_t unkad8;
    uint64_t unkae0;
    uint64_t unkae8;
    uint64_t unkaf0;
    uint64_t unkaf8;
    uint64_t unkb00;
    uint64_t unkb08;
    uint64_t unkb10;
    uint64_t unkb18;
    uint64_t unkb20;
    uint64_t unkb28;
    uint64_t unkb30;
    uint64_t unkb38;
    uint64_t unkb40;
    uint64_t unkb48;
    uint64_t unkb50;
    uint64_t unkb58;
    uint64_t unkb60;
    uint64_t unkb68;
    uint64_t unkb70;
    uint64_t unkb78;
    uint64_t unkb80;
    uint64_t unkb88;
    uint64_t unkb90;
    uint64_t unkb98;
    uint64_t unkba0;
    uint64_t unkba8;
    uint64_t unkbb0;
    uint64_t unkbb8;
    uint64_t unkbc0;
    uint64_t unkbc8;
    uint64_t unkbd0;
    uint64_t unkbd8;
    uint64_t unkbe0;
    uint64_t unkbe8;
    uint64_t unkbf0;
    uint64_t unkbf8;
    uint64_t unkc00;
    uint64_t unkc08;
    uint64_t unkc10;
    uint64_t unkc18;
    uint64_t unkc20;
    uint64_t unkc28;
    uint64_t unkc30;
    uint64_t unkc38;
    uint64_t unkc40;
    uint64_t unkc48;
    uint64_t unkc50;
    uint64_t unkc58;
    uint64_t unkc60;
    uint64_t unkc68;
    uint64_t unkc70;
    uint64_t unkc78;
    uint64_t unkc80;
    uint64_t unkc88;
    uint64_t unkc90;
    uint64_t unkc98;
    uint64_t unkca0;
    uint64_t unkca8;
    uint64_t unkcb0;
    uint64_t unkcb8;
    uint64_t unkcc0;
    uint64_t unkcc8;
    uint64_t unkcd0;
    uint64_t unkcd8;
    uint64_t unkce0;
    uint64_t unkce8;
    char cMurder;
    uint8_t _PerkCount;
    uint8_t byCharGenFlag;
};

extern PlayerCharacter* pPlayer_2;

// A script.  src: PC_PDB_2019 Script, f4decomp_symbols.json
class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, uint32_t& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool SetInChargenFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset);
};

// src: PC_PDB_2019 0x140525710
bool Script::SetInChargenFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    int32_t iwaitingDisabled = 0;
    int32_t iactivationMessageEnabled = 0;
    int32_t isavingDisabled = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &iwaitingDisabled, &iactivationMessageEnabled, &isavingDisabled)) {
        return false;
    }
    pPlayer_2->SetCharGenFlags(iwaitingDisabled != 0, iactivationMessageEnabled != 0, isavingDisabled != 0);
    return true;
}
}   // namespace ns_Script_SetInChargenFunction

// @f4 0x1405257d0
namespace ns_Script_ToggleWaterSystem {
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

// src: reasoned name (public modding-community class name). The water system; only its enabled flag is
// needed here.
class TESWaterSystem {
public:
    bool EnableWaterSystem();                              // turns the water system on
    bool DisableWaterSystem(bool unk1, bool unk2);  // turns the water system off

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
    bool enabled;  // A8
};

extern TESWaterSystem* BSTSingletonSDMBase_pinstanceS_TESWaterSystem;  // the water system

// src: STRING "ToggleWaterSystem" (short name "TWS", help "Toggles the water system"), opcode 0x1a5; this is the
// command's execute function, named the way the modding community names command handlers
// (Cmd_<command>_Execute).
// Turns the water system off when it is on and on when it is off, saying which on the console.
bool Cmd_ToggleWaterSystem_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    if (BSTSingletonSDMBase_pinstanceS_TESWaterSystem->enabled) {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Water System Off");
        return BSTSingletonSDMBase_pinstanceS_TESWaterSystem->DisableWaterSystem(true, false);
    }
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Water System On");
    return BSTSingletonSDMBase_pinstanceS_TESWaterSystem->EnableWaterSystem();
}
}   // namespace ns_Script_ToggleWaterSystem

// @f4 0x140525830
namespace ns_Script_ToggleWaterRadius {
extern uint64_t BSTSingletonSDMBase_pinstanceS_TESWaterSystem;

uint8_t Script_ToggleWaterRadius()
{
    const uint64_t value1 = BSTSingletonSDMBase_pinstanceS_TESWaterSystem;
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + 0xa8);
    if (value2 == 0) {
        return 1;
    }
    *reinterpret_cast<uint8_t*>(value1 + 0xbd) = 1;
    return 1;
}
}   // namespace ns_Script_ToggleWaterRadius

// @f4 0x140525850
namespace ns_Script_ModifyWaterShader {
// Always true (a trivial override).
bool Script_ModifyWaterShader()
{
    return true;
}
}   // namespace ns_Script_ModifyWaterShader

// @f4 0x140525860
namespace ns_Script_ModifyWaterColor {
// Always true (a trivial override).
bool Script_ModifyWaterColor()
{
    return true;
}
}   // namespace ns_Script_ModifyWaterColor

// @f4 0x140525870
namespace ns_Script_ShowWhoDetectsPlayer {
// Always true (a trivial override).
bool Script_ShowWhoDetectsPlayer()
{
    return true;
}
}   // namespace ns_Script_ShowWhoDetectsPlayer

// @f4 0x140525880
namespace ns_Script_RunCellTest {
struct ScriptParameter;
struct Script;
struct ScriptLocals;
struct ObjectReference;
struct GameState;

extern GameState* tes_2;

bool Script_ParseParameters(const ScriptParameter* parameters, const uint8_t* bytecode,
                  uint32_t* cursor, ObjectReference* subject, ObjectReference* target,
                  Script* script, ScriptLocals* locals, ...);
void TES_RunCellTest(GameState* state, uint32_t commandValue);

bool Script_RunCellTest(const ScriptParameter* parameters, const uint8_t* bytecode,
                   ObjectReference* subject, ObjectReference* target, Script* script,
                   ScriptLocals* locals, float* result, uint32_t* cursor)
{
    uint32_t commandValue = 0;
    if (!Script_ParseParameters(parameters, bytecode, cursor, subject, target, script, locals,
                        &commandValue))
        return false;

    TES_RunCellTest(tes_2, commandValue);
    return true;
}
}   // namespace ns_Script_RunCellTest

// @f4 0x1405258f0
namespace ns_Script_StartAllQuests {
// A BSTArray of pointers, walked from the first item to the last.  src: modding community (CommonLibF4); layout src:
// shared header
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    T** begin() { return empty() ? 0 : static_cast<T**>(data); }
    T** end() { return empty() ? 0 : static_cast<T**>(data) + size; }
};

// A form.  src: RTTI
class TESForm;
// A reference.  src: RTTI
class TESObjectREFR;
// A console command parameter.  src: modding community (Buffout 4 PDB)
struct SCRIPT_PARAMETER;
// The local variables of a running script.  src: modding community (Buffout 4 PDB)
class ScriptLocals;

// The console's output.  src: modding community (Buffout 4 PDB)
class ConsoleLog {
public:
    // ConsoleLog::PrintLine  // src: modding community (Buffout 4 PDB)
    void ConsoleLog_PrintLine(const char* format, ...);
};

// The console's output.  src: reasoned
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

// Holds every form the game loaded.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct TESDataHandler {
    uint8_t pad000[0x7e8];  // src: reasoned (the quests start at 0x7e8)
    PointerArray<TESForm> forms;
};

// The data handler.  src: reasoned
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

// A console script.  src: RTTI
class Script {
public:
    // Script::StartAllQuests  // src: modding community (Buffout 4 PDB)
    static bool StartAllQuests(SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* thisObject,
                       TESObjectREFR* containingObject, Script* script, ScriptLocals* locals, float& result,
                       uint32_t& offset);
};

// Starts one quest (a function of an unnamed namespace); 0 stops the walk.  src: modding community (Buffout 4 PDB)
int32_t StartQuestsFunctor(TESForm* quest);

// Whether the console prints the results of its commands on this thread.  src: reasoned
extern __declspec(thread) bool Script_m_bSystemOutput;

// The console command that starts every quest.
bool Script::StartAllQuests(SCRIPT_PARAMETER*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*,
                            float&, uint32_t&)
{
    for (TESForm* quest : BSTSingletonSDMBase_pinstanceS_TESDataHandler->forms) {
        if (quest && !StartQuestsFunctor(quest)) {
            break;
        }
    }
    if (Script_m_bSystemOutput) {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("All Quests Enabled.");
    }
    return true;
}
}   // namespace ns_Script_StartAllQuests

// @f4 0x140525980
namespace ns_Script_CompleteAllQuestStages {
struct ScriptArray {
    void** base;
    uint8_t pad[8];
    uint32_t count;
    uint32_t capacity;
};

struct ScriptOwner {
    uint8_t pad0[0x7e8];
    ScriptArray scripts;
};

struct ScriptRef {
    void* vtbl;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
    void* field38;
    void* field40;
    void* field48;
    void* field50;
    void* field58;
    void* field60;
    void* field68;
    void* field70;
    void* field78;
    void* field80;
    void* field88;
    void* field90;
    void* field98;
    void* fielda0;
    void* fielda8;
    void* fieldb0;
    void* fieldb8;
    void* fieldc0;
    void* fieldc8;
    void* fieldd0;
    void* fieldd8;
    void* fielde0;
    void* fielde8;
    void* fieldf0;
    void* fieldf8;
    void* field100;
    void* field108;
    void* field110;
    void* field118;
    void* field120;
    void* field128;
    void* field130;
    void* field138;
    void* field140;
    void* field148;
    void* field150;
    void* field158;
    void* field160;
    void* field168;
    void* field170;
    void* field178;
    void* field180;
    void* field188;
    void* field190;
    void* field198;
    void* field1a0;
    void* field1a8;
    void* field1b0;
    void* field1b8;
    void* field1c0;
    void* field1c8;
    void* field1d0;
};

extern __declspec(thread) bool Script_m_bSystemOutput;
extern ScriptOwner* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

bool Script_GetProcessScripts();
void Script_SetProcessScripts(bool enable);
int CompleteAllQuestStagesFunctor(void* script);
void ConsoleLog_PrintLine(void* log, const char* format, ...);

bool Script_CompleteAllQuestStages(void* a, void* b, void* c)
{
    bool saved = Script_GetProcessScripts();
    Script_SetProcessScripts(false);
    ScriptArray* arr = &BSTSingletonSDMBase_pinstanceS_TESDataHandler->scripts;
    void** it = 0;
    if (arr->count)
        it = arr->base;
    void** end = 0;
    if (arr->count)
        end = arr->base + arr->count;
    for (; it != end; ++it) {
        if (*it) {
            if (!CompleteAllQuestStagesFunctor(*it))
                break;
        }
    }
    Script_SetProcessScripts(saved);
    if (Script_m_bSystemOutput)
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "All Quest Stages Completed.");
    return true;
}
}   // namespace ns_Script_CompleteAllQuestStages

// @f4 0x140525a40
namespace ns_Script_ToggleFogOfWar {
extern bool LocalMapRenderer_bFogOfWarEnabled;
extern __declspec(thread) bool Script_m_bSystemOutput;
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

void ConsoleLog_PrintLine(void* log, const char* format, ...);

// Toggles the map's fog of war and, when console output is on for this thread, reports the new state.
// src: New Vegas twin (Script_ToggleFogOfWar, 0x005d4510)
bool Script_ToggleFogOfWar()
{
    LocalMapRenderer_bFogOfWarEnabled = !LocalMapRenderer_bFogOfWarEnabled;
    if (Script_m_bSystemOutput) {
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "Fog of war - %s.", !LocalMapRenderer_bFogOfWarEnabled ? "DISABLED" : "ENABLED");
    }
    return true;
}
}   // namespace ns_Script_ToggleFogOfWar

// @f4 0x140525ab0
namespace ns_Script_OutputLocalMapPictures {
// Always true (a trivial override).
bool Script_OutputLocalMapPictures()
{
    return true;
}
}   // namespace ns_Script_OutputLocalMapPictures

// @f4 0x140525ac0
namespace ns_Script_SetGamma {
// Always true (a trivial override).
bool Script_SetGamma()
{
    return true;
}
}   // namespace ns_Script_SetGamma

// @f4 0x140525ad0
namespace ns_Script_WasteMemory {
struct ScriptParameter;
struct Script;
struct ScriptLocals;
struct ScriptReference;

uint8_t Script_ParseParameters(const ScriptParameter* parameters, const uint8_t* bytecode,
                      uint32_t* offset, ScriptReference* callingReference,
                      ScriptReference* containingReference, Script* script,
                      ScriptLocals* locals, ...);

bool Script_WasteMemory(const ScriptParameter* parameters, const uint8_t* bytecode,
                   ScriptReference* callingReference, ScriptReference* containingReference,
                   Script* script, ScriptLocals* locals, void* result, uint32_t* offset)
{
    float argument = 0.0f;
    return Script_ParseParameters(parameters, bytecode, offset, callingReference,
                         containingReference, script, locals, &argument) != 0;
}
}   // namespace ns_Script_WasteMemory

// @f4 0x140525b30
namespace ns_Script_ClearAdaptedLight {
// src: reasoned name

void ImageSpaceEffectHDR_ClearAdaptedLight();

bool Script_ClearAdaptedLight()
{
    ImageSpaceEffectHDR_ClearAdaptedLight();
    return 1;
}
}   // namespace ns_Script_ClearAdaptedLight

// @f4 0x140525b50
namespace ns_Script_ToggleCastShadows {
// Always true (a trivial override).
bool Script_ToggleCastShadows()
{
    return true;
}
}   // namespace ns_Script_ToggleCastShadows

// @f4 0x140525b60
namespace ns_Script_SetHUDGlowConstants {
// Always true (a trivial override).
bool Script_SetHUDGlowConstants()
{
    return true;
}
}   // namespace ns_Script_SetHUDGlowConstants

// @f4 0x140525b70
namespace ns_Script_SetTreeMipmapBias {
// Always true (a trivial override).
bool Script_SetTreeMipmapBias()
{
    return true;
}
}   // namespace ns_Script_SetTreeMipmapBias

// @f4 0x140525b80
namespace ns_Script_ForceCloseFile {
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

extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;  // the manager that owns open script files

void* TESDataHandler_GetListFile(void* manager, const char* fileName);  // finds an open file by name
void TESFile_CloseTES(void* file, bool unk);                  // closes the file

// src: STRING "CloseFile" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Closes the open file with the given name; the manager's byte at +0x100D is set while it closes.
bool Cmd_CloseFile_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                           TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                           ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char fileName[512];
    fileName[0] = '\0';
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, fileName)) {
        return false;
    }
    if (fileName[0]) {
        void* file = TESDataHandler_GetListFile(BSTSingletonSDMBase_pinstanceS_TESDataHandler, fileName);
        if (file) {
            static_cast<uint8_t*>(BSTSingletonSDMBase_pinstanceS_TESDataHandler)[0x100D] = 1;
            TESFile_CloseTES(file, false);
            static_cast<uint8_t*>(BSTSingletonSDMBase_pinstanceS_TESDataHandler)[0x100D] = 0;
            if (Script_m_bSystemOutput) {
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Closed file '%s'.", fileName);
                return true;
            }
        } else if (Script_m_bSystemOutput) {
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("ERR: Could not find file '%s'.", fileName);
            return true;
        }
    } else if (Script_m_bSystemOutput) {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("ERR: No Filename.");
    }
    return true;
}
}   // namespace ns_Script_ForceCloseFile

// @f4 0x140525ce0
namespace ns_Script_SetDepthOfField {
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern __declspec(thread) bool Script_m_bSystemOutput;

void ConsoleLog_PrintLine(void*, const char*);
bool Script_ParseParameters(void*, void*, void*, void*, void*, void*, void*, void*);

bool Script_SetDepthOfField(void* a, void* b, void* c, void* d, void* e, void* f, void* g, void* h)
{
    float value = 0.0f;
    if (!Script_ParseParameters(a, b, h, c, d, e, f, &value))
    {
        return false;
    }
    if (Script_m_bSystemOutput)
    {
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "Depth of field is not currently configurable.");
    }
    return true;
}
}   // namespace ns_Script_SetDepthOfField

// @f4 0x140525d70
namespace ns_Script_SetDepthOfFieldRange {
// src: F03 script extraction reference; target diagnostic Mesh LOD level override.
extern bool Script_ParseParameters(void*,void*,unsigned*,void*,void*,void*,void*,...);extern __declspec(thread) unsigned char Script_m_bSystemOutput;extern unsigned char BSShaderManager_ucCurrentMeshLODLevel;extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;void ConsoleLog_PrintLine(void*,const char*,...);
bool Script_SetDepthOfFieldRange(void* params,void* data,void* object,void* containing,void* script,void* events,double* result,unsigned* offset){float value=0;if(!Script_ParseParameters(params,data,offset,object,containing,script,events,&value))return false;BSShaderManager_ucCurrentMeshLODLevel=(unsigned char)value;if(Script_m_bSystemOutput)ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog,"Mesh LOD level override set to %u",BSShaderManager_ucCurrentMeshLODLevel);return true;}
}   // namespace ns_Script_SetDepthOfFieldRange

// @f4 0x140525e10
namespace ns_Script_DebugCombatFunction {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;

class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* a_paramInfo, const char* a_scriptData, uint32_t& a_opcodeOffset,
                                TESObjectREFR* a_thisObj, TESObjectREFR* a_containingObj, Script* a_scriptObj,
                                ScriptLocals* a_locals, ...);
    static bool DebugCombatFunction(const SCRIPT_PARAMETER* a_paramInfo, const char* a_scriptData,
                                    TESObjectREFR* a_thisObj, TESObjectREFR* a_containingObj, Script* a_scriptObj,
                                    ScriptLocals* a_locals, float& a_result, uint32_t& a_opcodeOffset);
};

// src: reasoned name
struct UnkDebugOutput
{
    uint64_t unk00;  // 00
};

extern UnkDebugOutput* BSTSingletonSDMBase_pinstanceS_CombatDebugManager;
extern UnkDebugOutput BSTSingletonSDMOpStaticBuffer_CombatDebugManager_QBuffer_cBuffer;

// src: PC_PDB_2019 0x140525e10
bool Script::DebugCombatFunction(const SCRIPT_PARAMETER* a_paramInfo, const char* a_scriptData,
                                 TESObjectREFR* a_thisObj, TESObjectREFR* a_containingObj, Script* a_scriptObj,
                                 ScriptLocals* a_locals, float& a_result, uint32_t& a_opcodeOffset)
{
    char args[10][512] = {};
    if (!ParseParameters(a_paramInfo, a_scriptData, a_opcodeOffset, a_thisObj, a_containingObj, a_scriptObj,
                         a_locals, args[0], args[1], args[2], args[3], args[4], args[5], args[6], args[7], args[8],
                         args[9])) {
        return false;
    }

    char text[512] = "";
    for (auto& entry : args) {
        const char* arg = entry;
        strcat_s(text, (arg && text[0]) ? " " : "");
        strcat_s(text, arg ? arg : "");
    }

    UnkDebugOutput* output = BSTSingletonSDMBase_pinstanceS_CombatDebugManager;
    if (!output) {
        output = &BSTSingletonSDMOpStaticBuffer_CombatDebugManager_QBuffer_cBuffer;
    }
    BSTSingletonSDMBase_pinstanceS_CombatDebugManager = output;
    return true;
}
}   // namespace ns_Script_DebugCombatFunction

// @f4 0x140525fe0
namespace ns_Script_ToggleCombatDebugFunction {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;

// A script.  src: PC_PDB_2019 Script, f4decomp_symbols.json
class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, uint32_t& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool ToggleCombatDebugFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset);
};

// An empty string.
extern const char str_empty[];

// The combat debug display, a singleton kept in a static buffer.
class Unknown_CombatDebug {
public:
    static Unknown_CombatDebug* GetSingleton();
};

extern Unknown_CombatDebug* BSTSingletonSDMBase_pinstanceS_CombatDebugManager;
extern Unknown_CombatDebug BSTSingletonSDMOpStaticBuffer_CombatDebugManager_QBuffer_cBuffer;

inline Unknown_CombatDebug* Unknown_CombatDebug::GetSingleton()
{
    if (!BSTSingletonSDMBase_pinstanceS_CombatDebugManager) {
        BSTSingletonSDMBase_pinstanceS_CombatDebugManager = &BSTSingletonSDMOpStaticBuffer_CombatDebugManager_QBuffer_cBuffer;
    }
    return BSTSingletonSDMBase_pinstanceS_CombatDebugManager;
}

// src: PC_PDB_2019 0x140525fe0
bool Script::ToggleCombatDebugFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    char buffer[512];
    strcpy(buffer, str_empty);
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, buffer)) {
        return false;
    }
    Unknown_CombatDebug* pdebug = Unknown_CombatDebug::GetSingleton();
    return true;
}
}   // namespace ns_Script_ToggleCombatDebugFunction

// @f4 0x140526260
namespace ns_Script_ResetPerformanceTimers {
// Always true (a trivial override).
bool Script_ResetPerformanceTimers()
{
    return true;
}
}   // namespace ns_Script_ResetPerformanceTimers

// @f4 0x140526270
namespace ns_Script_ToggleDecalDebug {
// Always true (a trivial override).
bool Script_ToggleDecalDebug()
{
    return true;
}
}   // namespace ns_Script_ToggleDecalDebug

// @f4 0x140526280
namespace ns_Script_ToggleDecalRendering {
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

// src: reasoned name. Render-wide switches; only the decal switch at +0xc4 is used here.
struct RenderSwitches {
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
    uint32_t unkC0;
    bool decalsEnabled;  // C4
};

RenderSwitches* DrawWorld_QWorldAccum();  // the render switches

// src: STRING "ToggleDecalRendering" (short name "TDR", help "Toggle decal rendering"), opcode 0x1cc; this is the command's execute function,
// named the way the modding community names command handlers (Cmd_<command>_Execute).
// Turns decal rendering off when it is on and on when it is off, saying which on the console.
bool Cmd_ToggleDecalRendering_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                      TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                      ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    if (DrawWorld_QWorldAccum()->decalsEnabled) {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Decal Rendering Off");
        DrawWorld_QWorldAccum()->decalsEnabled = false;
    } else {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Decal Rendering On");
        DrawWorld_QWorldAccum()->decalsEnabled = true;
    }
    return true;
}
}   // namespace ns_Script_ToggleDecalRendering

// @f4 0x1405262e0
namespace ns_Script_SetImageSpaceModifiersEnable {
extern bool TESImageSpaceModifier_bEnable;
bool Script_ParseParameters(void* a, void* b, void* c, void* d, void* e, void* f, void* g, int* state);

bool Script_SetImageSpaceModifiersEnable(void* a, void* b, void* c, void* d, void* e, void* f, void* g, void* h)
{
    int state = -1;
    if (!Script_ParseParameters(a, b, h, c, d, e, f, &state))
        return false;
    if (state == 0)
        TESImageSpaceModifier_bEnable = false;
    else if (state == 1)
        TESImageSpaceModifier_bEnable = true;
    return true;
}
}   // namespace ns_Script_SetImageSpaceModifiersEnable

// @f4 0x140526370
namespace ns_Script_TogglePrimitivesFunction {
// Always true (a trivial override).
bool Script_TogglePrimitivesFunction()
{
    return true;
}
}   // namespace ns_Script_TogglePrimitivesFunction

// @f4 0x140526380
namespace ns_Script_ClearScreenBlood {
// src: reasoned name

void ScreenSplatter_Clear();

bool Script_ClearScreenBlood()
{
    ScreenSplatter_Clear();
    return 1;
}
}   // namespace ns_Script_ClearScreenBlood

// @f4 0x1405263a0
namespace ns_Script_ResetDialogueFlags {
extern unsigned char Script_ResetDialogueFlags_MobDialogueFlagResetter_vftable[];

class TESObjectREFR;

struct MobDialogueFlagResetter {
    void* vtable;
    uint32_t flags;
};

struct ResetDialogueFlagsParam {
    const void* data[3];
};

extern void* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern void* pPlayer_2;
extern char* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern "C" void ProcessLists_IterateMobs(void* list, MobDialogueFlagResetter* functor);
extern "C" void PlayerCharacter_ResetPlayerGreetFlag(void* player);
extern "C" int32_t ClearSayOnceFlagFunctor(TESObjectREFR* ref);

static inline TESObjectREFR** RefArrayBegin(BSTArrayHeapAllocator* allocator, uint32_t* count)
{
    if (*count == 0)
        return 0;
    return static_cast<TESObjectREFR**>(allocator->data);
}

static inline TESObjectREFR** RefArrayEnd(BSTArrayHeapAllocator* allocator, uint32_t* count)
{
    if (*count == 0)
        return 0;
    return static_cast<TESObjectREFR**>(allocator->data) + *count;
}

bool Script_ResetDialogueFlags(ResetDialogueFlagsParam* param, const char* scriptData, TESObjectREFR* apRefObject,
                   TESObjectREFR* apContainer, void* apScript, void* apScriptLocals, float& afReturnValue,
                   uint32_t& auiOffset)
{
    {
        MobDialogueFlagResetter resetter;
        resetter.vtable = &Script_ResetDialogueFlags_MobDialogueFlagResetter_vftable;
        resetter.flags = 0;
        ProcessLists_IterateMobs(BSTSingletonSDMBase_pinstanceS_ProcessLists, &resetter);
    }
    PlayerCharacter_ResetPlayerGreetFlag(pPlayer_2);

    BSTArrayHeapAllocator* allocator = reinterpret_cast<BSTArrayHeapAllocator*>(BSTSingletonSDMBase_pinstanceS_TESDataHandler + 0x7b8);
    uint32_t* count = reinterpret_cast<uint32_t*>(BSTSingletonSDMBase_pinstanceS_TESDataHandler + 0x7c8);
    TESObjectREFR** it = RefArrayBegin(allocator, count);
    TESObjectREFR** last = RefArrayEnd(allocator, count);
    for (; it != last; ++it) {
        if (*it && ClearSayOnceFlagFunctor(*it) == 0)
            break;
    }
    return true;
}
}   // namespace ns_Script_ResetDialogueFlags

// @f4 0x140526430
namespace ns_Script_SetRaceFunction {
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
class PlayerCharacter;
class TESForm;
class TESRace;

extern PlayerCharacter* pPlayer_2;  // the player
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;    // a reference whose greeting goes through the dialogue manager

// The reference as an actor (form type 0x41), or NULL.
inline Actor* AsActor(TESObjectREFR* ref)
{
    return reinterpret_cast<const uint8_t*>(ref)[0x1A] == 0x41 ? reinterpret_cast<Actor*>(ref) : NULL;
}

// Whether a form is a race (form type 0x11).
inline bool IsRace(const TESForm* form)
{
    return reinterpret_cast<const uint8_t*>(form)[0x1A] == 0x11;
}

// The form as a race, or NULL.
inline TESRace* AsRace(TESForm* form)
{
    return IsRace(form) ? reinterpret_cast<TESRace*>(form) : NULL;
}

TESForm* TESForm_GetFormByEditorID_char(const char* editorID);                                    // looks a form up by editor ID
void Actor_SwitchRace(Actor* actor, TESRace* race, bool isSpecialRef, bool unk);   // changes the actor's race
void Actor_Reset3D(Actor* actor, void* unk1, bool unk2, bool unk3, uint32_t unk4);  // refreshes the actor

// src: STRING "SetRace" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Changes the calling actor's (or the player's) race to the race with the given editor ID, trying the name with
// "Race" appended when the name alone is not a race.
bool Cmd_SetRace_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                         TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                         ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char raceName[512];
    raceName[0] = 0;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, raceName)) {
        return false;
    }
    if (!refObject) {
        refObject = reinterpret_cast<TESObjectREFR*>(pPlayer_2);
    }
    if (refObject) {
        Actor* actor = AsActor(refObject);
        if (actor) {
            void* baseObject = *reinterpret_cast<void**>(reinterpret_cast<char*>(actor) + 0xE0);
            TESRace* currentRace = baseObject ? *reinterpret_cast<TESRace**>(static_cast<char*>(baseObject) + 0x1B8) : NULL;
            TESForm* form = TESForm_GetFormByEditorID_char(raceName);
            if (!form || !IsRace(form)) {
                strcat_s(raceName, sizeof(raceName), "Race");
                form = TESForm_GetFormByEditorID_char(raceName);
            }
            TESRace* race = form ? AsRace(form) : NULL;
            if (currentRace != race) {
                Actor_SwitchRace(actor, race, reinterpret_cast<TESObjectREFR*>(actor) == TESObjectREFR_pPlayerRefr, true);
                Actor_Reset3D(actor, NULL, false, true, 0);
                return true;
            }
            ConsoleLog* console = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            if (form) {
                console->ConsoleLog_PrintLine("SetRace not called with a race form name.");
                return true;
            }
            console->ConsoleLog_PrintLine("SetRace could not find a matching form.");
            return true;
        }
    }
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("SetRace requires an actor to function.");
    return true;
}
}   // namespace ns_Script_SetRaceFunction

// @f4 0x1405265b0
namespace ns_Script_ToggleActorMover {
// Always true (a trivial override).
bool Script_ToggleActorMover()
{
    return true;
}
}   // namespace ns_Script_ToggleActorMover

// @f4 0x1405265c0
namespace ns_Script_EnableRumbleFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

void Rumble_SetRumble(bool enable);  // turns controller rumble on or off

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "EnableRumble", opcode 0x24e; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Turns controller rumble on (nonzero) or off (zero).
bool Cmd_EnableRumble_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                              TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                              ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t enable = 0;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &enable)) {
        return false;
    }
    Rumble_SetRumble(enable != 0);
    return true;
}
}   // namespace ns_Script_EnableRumbleFunction

// @f4 0x140526630
namespace ns_Script_ToggleDepthBiasFunction {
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

extern bool BSShaderManager_bUseDepthBias;  // whether decals are drawn with depth bias

// src: STRING "ToggleDepthBias" (short name "tdb", help "toggles depth bias for decals on or off"), opcode 0x1e4; this is the command's execute function.
// Turns depth bias for decals on or off and reports the new state on the console.
bool Script_ToggleDepthBiasFunction(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    BSShaderManager_bUseDepthBias = !BSShaderManager_bUseDepthBias;
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Depth Bias is now %s!", BSShaderManager_bUseDepthBias ? "ON" : "OFF");
    return true;
}
}   // namespace ns_Script_ToggleDepthBiasFunction

// @f4 0x140526680
namespace ns_Script_ToggleSPURenderBatchFunction {
// Always true (a trivial override).
bool Script_ToggleSPURenderBatchFunction()
{
    return true;
}
}   // namespace ns_Script_ToggleSPURenderBatchFunction

// @f4 0x140526690
namespace ns_Script_ToggleSPUTransformUpdateFunction {
// Always true (a trivial override).
bool Script_ToggleSPUTransformUpdateFunction()
{
    return true;
}
}   // namespace ns_Script_ToggleSPUTransformUpdateFunction

// @f4 0x1405266a0
namespace ns_Script_ToggleSPUCullingFunction {
// Always true (a trivial override).
bool Script_ToggleSPUCullingFunction()
{
    return true;
}
}   // namespace ns_Script_ToggleSPUCullingFunction

// @f4 0x1405266b0
namespace ns_Script_ForceRSXCrashFunction {
// Always true (a trivial override).
bool Script_ForceRSXCrashFunction()
{
    return true;
}
}   // namespace ns_Script_ForceRSXCrashFunction

// @f4 0x1405269a0
namespace ns_Script_SetEmitterParticleMax {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

extern uint16_t NiPSysEmitterCtlr_sLimitParticlesS;  // particle limit of a non-master particle system emitter

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetEmitterParticleMax" (help "Sets the maximum number of particles emitted by a non-master particle system emitter"), opcode 0x1ea; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Sets the particle limit; values that do not fit 16 bits are rejected.
bool Cmd_SetEmitterParticleMax_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                       TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                       ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t maxParticles = 0;
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &maxParticles) && maxParticles <= 0xFFFF) {
        NiPSysEmitterCtlr_sLimitParticlesS = static_cast<uint16_t>(maxParticles);
        return true;
    }
    return false;
}
}   // namespace ns_Script_SetEmitterParticleMax

// @f4 0x140526a10
namespace ns_Script_SetMPSParticleMax {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

extern uint16_t BSPSysMultiTargetEmitterCtlr_usMaxParticlesPerEmitterS;  // particle limit of a master particle system emitter set

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetMPSParticleMax" (help "Sets the maximum number of particles emitted by master particle system emitter set"), opcode 0x1eb; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Sets the particle limit; values that do not fit 16 bits are rejected.
bool Cmd_SetMPSParticleMax_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t maxParticles = 0;
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &maxParticles) && maxParticles <= 0xFFFF) {
        BSPSysMultiTargetEmitterCtlr_usMaxParticlesPerEmitterS = static_cast<uint16_t>(maxParticles);
        return true;
    }
    return false;
}
}   // namespace ns_Script_SetMPSParticleMax

// @f4 0x140526a80
namespace ns_Script_SetTaskThreadSleepFunction {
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

extern int32_t BSTaskThread_sPauseSleepValue;  // BSTaskThread::sPauseSleepValue, in milliseconds (-1 disables it)

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetTaskThreadSleep" (help "Sets the task thread sleep value (-1 to disable)."), opcode 0x1ec; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Sets BSTaskThread::sPauseSleepValue and reports the new value on the console.
bool Cmd_SetTaskThreadSleep_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                    TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                    ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t milliseconds = 0;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &milliseconds)) {
        return false;
    }
    BSTaskThread_sPauseSleepValue = milliseconds;
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("BSTaskThread::sPauseSleepValue set to %d ms", milliseconds);
    return true;
}
}   // namespace ns_Script_SetTaskThreadSleepFunction

// @f4 0x140526b00
namespace ns_Script_SetTaskThreadUpdateSleepFunction {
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

extern int32_t BSTaskThread_sUpdateSleepValue;  // BSTaskThread::sUpdateSleepValue, in milliseconds (-1 disables it)

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetTaskThreadUpdateSleep" (help "Sets the task thread update sleep value (-1 to disable)."), opcode 0x1ed; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Sets BSTaskThread::sUpdateSleepValue and reports the new value on the console.
bool Cmd_SetTaskThreadUpdateSleep_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                          TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                          ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t milliseconds = 0;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &milliseconds)) {
        return false;
    }
    BSTaskThread_sUpdateSleepValue = milliseconds;
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("BSTaskThread::sUpdateSleepValue set to %d ms", milliseconds);
    return true;
}
}   // namespace ns_Script_SetTaskThreadUpdateSleepFunction

// @f4 0x140526b80
namespace ns_Script_CreateSaveDataFunction {
// Always true (a trivial override).
bool Script_CreateSaveDataFunction()
{
    return true;
}
}   // namespace ns_Script_CreateSaveDataFunction

// @f4 0x140526b90
namespace ns_Script_CreateGameDataFunction {
// Always true (a trivial override).
bool Script_CreateGameDataFunction()
{
    return true;
}
}   // namespace ns_Script_CreateGameDataFunction

// @f4 0x140526ba0
namespace ns_Script_LoadFlashMovie {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "LoadFlashMovie" (help "Loads a Flash movie for the GUI"), opcode 0x1f1; this is the command's execute function,
// named the way the modding community names command handlers (Cmd_<command>_Execute).
// Reads its movie path argument; this build does nothing further with it.
bool Cmd_LoadFlashMovie_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char moviePath[260];
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, moviePath)) {
        return false;
    }
    return true;
}
}   // namespace ns_Script_LoadFlashMovie

// @f4 0x140526ca0
namespace ns_Script_HideMenu {
extern void* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
uint8_t Script_ParseParameters(void*, void*, void*, void*, void*, void*, void*, void*, void*);
void* BSFixedString_ctor_char(void*, void*);
void* BSFixedString_dtor(void*);
void* UIMessageQueue_AddMessage(void*, void*, int);

bool Script_HideMenu(void* apArg1, void* apArg2, void* apArg3, void* apArg4, void* apArg5, void* apArg6, void* apArg7, void* apArg8)
{
    int tmp;
    unsigned char tmp2[272];
    unsigned char tmp3[8];
    tmp = 0;
    unsigned char result = Script_ParseParameters(apArg1, apArg2, apArg8, apArg3, apArg4, apArg5, apArg6, tmp2, &tmp);
    if (result == 0)
    {
        return 0;
    }
    int value6;
    void* value7;
    void* value8;
    if (1 == tmp) {
        void* value2 = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
        void* result2 = BSFixedString_ctor_char(tmp3, tmp2);
        value7 = result2;
        value6 = 4;
        value8 = value2;
    } else {
        void* value4 = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
        void* result3 = BSFixedString_ctor_char(tmp3, tmp2);
        value7 = result3;
        value6 = 3;
        value8 = value4;
    }
    UIMessageQueue_AddMessage(value8, value7, value6);
    BSFixedString_dtor(tmp3);
    return true;
}
}   // namespace ns_Script_HideMenu

// @f4 0x140526d70
namespace ns_Script_RunConsoleBatch {
struct BinaryStream
{
    virtual void vf0(int);
    virtual bool vf1();
};

struct VMBridge
{
    virtual void vf0(bool);
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(const char*);
};

struct ConsoleData
{
    virtual void vf0(int);
    uint8_t pad8[0x10];
    int m18; // +0x18
    uint8_t pad1c[0xc];
    int m28; // +0x28
    uint8_t pad2c[0x4];
    BinaryStream* m30; // +0x30
};

struct ConsolePtr
{
    ConsoleData* p; // +0x0
};

struct Handle
{
    uint32_t iBits; // +0x0
};

extern int BSUntypedPointerHandle_21_5_hNull;
extern void* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

bool Script_ParseParameters(void*, void*, void*, void*, void*, void*, void*, void*);
BinaryStream* BinaryStreamWithRescan(const char*);
int __stdcall BSsprintf_char_uint64(char*, size_t, const char*, ...);
void ConsoleLog_PrintLine(void*, const char*, ...);
void Console_CreateConsoleMenu();
VMBridge* Console_GetVMBridge(bool);
void UIMessageDataFactory_CreateT_ConsoleData(void*);
extern "C" void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(void*, void*);
const BSFixedString& InterfaceStrings_QConsole();
void UIMessageQueue_AddMessage_ConsoleData(void*, const BSFixedString&, int, void*);

bool Script_RunConsoleBatch(void* apParameters, const char* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    char fileName[260];
    char fileName2[260];
    ConsolePtr pdata;
    Handle handle;

    fileName[0] = 0;
    memset(fileName + 1, 0, sizeof(fileName) - 1);
    if (!Script_ParseParameters(apParameters, (void*)apCompiledParams, &auiOffset, apRefObject, apContainer, apScript, apScriptLocals, fileName))
        return false;
    struct LengthHolder { size_t v; } length;
    length.v = strlen(fileName);
    if (length.v == 0 || fileName[0] == '*')
    {
        VMBridge* vmBridge = Console_GetVMBridge(true);
        if (vmBridge != 0)
        {
            vmBridge->vf0(true);
            vmBridge->vf4("pickbat()");
            vmBridge->vf0(false);
        }
        else
        {
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "You must enter a filename.");
        }
        goto tail_p2;
    }
    BinaryStream* stream = BinaryStreamWithRescan(fileName);
    if (stream != 0)
    {
        if (stream->vf1())
            goto process;
        stream->vf0(1);
    }
    if (length.v > 4 && _strnicmp(fileName + length.v - 4, ".txt", 4) == 0)
        goto format;
    strcat_s(fileName, sizeof(fileName) - 1 - length.v, ".txt");
    stream = BinaryStreamWithRescan(fileName);
    if (stream != 0)
    {
        if (stream->vf1())
            goto process;
        stream->vf0(1);
    }
format:
    BSsprintf_char_uint64(fileName2, sizeof(fileName2), "BatchFiles\\%s", fileName);
    stream = BinaryStreamWithRescan(fileName2);
process:
    if (stream != 0 && stream->vf1())
    {
        Console_CreateConsoleMenu();
        UIMessageDataFactory_CreateT_ConsoleData(&pdata);
        ConsoleData* data = pdata.p;
        data->m30 = stream;
        int handleBits;
        if (apRefObject != 0 && (*(uint32_t*)((uint8_t*)apRefObject + 0x28) & 0x3ff) == 0)
        {
            handleBits = BSUntypedPointerHandle_21_5_hNull;
        }
        else
        {
            BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&handle, apRefObject);
            handleBits = (int)handle.iBits;
        }
        data->m28 = handleBits;
        data->m18 = 2;
        void* messageQueue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
        UIMessageQueue_AddMessage_ConsoleData(messageQueue, InterfaceStrings_QConsole(), 0, &pdata);
        if (pdata.p != 0)
            pdata.p->vf0(1);
    }
    else
    {
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "Batch file could not be found/opened.");
        if (stream != 0)
            stream->vf0(1);
    }
    tail_p2:
    return true;
}
}   // namespace ns_Script_RunConsoleBatch

// @f4 0x140527020
namespace ns_Script_TestHandleManagerWarnAndKillSDM {
// Always true (a trivial override).
bool Script_TestHandleManagerWarnAndKillSDM()
{
    return true;
}
}   // namespace ns_Script_TestHandleManagerWarnAndKillSDM

// @f4 0x140527030
namespace ns_Script_SetTreeTrunkFlexibility {
class TESBoundObject { public: virtual ~TESBoundObject(); };
class TESObjectTREE:public TESBoundObject {};
struct ReferenceView {
void* field0;
void* field8;
void* field10;
void* field18;
void* field20;
void* field28;
void* field30;
void* field38;
void* field40;
void* field48;
void* field50;
void* field58;
void* field60;
void* field68;
void* field70;
void* field78;
void* field80;
void* field88;
void* field90;
void* field98;
void* fielda0;
void* fielda8;
void* fieldb0;
void* fieldb8;
void* fieldc0;
void* fieldc8;
void* fieldd0;
void* fieldd8;
TESBoundObject* base;};
extern void* BSTSingletonSDMBase_pinstanceS_BSTreeManager;
extern void BSTreeManager_SetTreeFlexibility(void*,TESObjectTREE*,float,unsigned);
extern bool Script_ParseParameters(void*,void*,unsigned*,ReferenceView*,void*,void*,void*,...);
// src: F03 command reference; target RTTI TESObjectTREE and TESBoundObject.
bool Script_SetTreeTrunkFlexibility(void* params,void* data,ReferenceView* object,void* containing,void* script,void* events,double* result,unsigned* offset){float value=0;if(!Script_ParseParameters(params,data,offset,object,containing,script,events,&value))return false;if(object){TESObjectTREE* tree=dynamic_cast<TESObjectTREE*>(object->base);if(tree)BSTreeManager_SetTreeFlexibility(BSTSingletonSDMBase_pinstanceS_BSTreeManager,tree,value,0);}return true;}
}   // namespace ns_Script_SetTreeTrunkFlexibility

// @f4 0x1405270e0
namespace ns_Script_SetTreeBranchFlexibility {
class TESBoundObject { public: virtual ~TESBoundObject(); };
class TESObjectTREE:public TESBoundObject {};
struct ReferenceView {
void* field0;
void* field8;
void* field10;
void* field18;
void* field20;
void* field28;
void* field30;
void* field38;
void* field40;
void* field48;
void* field50;
void* field58;
void* field60;
void* field68;
void* field70;
void* field78;
void* field80;
void* field88;
void* field90;
void* field98;
void* fielda0;
void* fielda8;
void* fieldb0;
void* fieldb8;
void* fieldc0;
void* fieldc8;
void* fieldd0;
void* fieldd8;
TESBoundObject* base;};
extern void* BSTSingletonSDMBase_pinstanceS_BSTreeManager;
extern void BSTreeManager_SetTreeFlexibility(void*,TESObjectTREE*,float,unsigned);
extern bool Script_ParseParameters(void*,void*,unsigned*,ReferenceView*,void*,void*,void*,...);
// src: F03 command reference; target RTTI TESObjectTREE and TESBoundObject.
bool Script_SetTreeBranchFlexibility(void* params,void* data,ReferenceView* object,void* containing,void* script,void* events,double* result,unsigned* offset){float value=0;if(!Script_ParseParameters(params,data,offset,object,containing,script,events,&value))return false;if(object){TESObjectTREE* tree=dynamic_cast<TESObjectTREE*>(object->base);if(tree)BSTreeManager_SetTreeFlexibility(BSTSingletonSDMBase_pinstanceS_BSTreeManager,tree,value,1);}return true;}
}   // namespace ns_Script_SetTreeBranchFlexibility

// @f4 0x140527190
namespace ns_Script_SetTreeBranchAnimationRange {
// src: RTTI (type descriptors ??_R0?AVTESBoundObject@@@8 and ??_R0?AVTESObjectTREE@@@8)
class TESBoundObject
{
public:
    virtual ~TESBoundObject();
};

class TESObjectTREE : public TESBoundObject
{
};

struct Slots
{
    char pad[0x1e4];
    uint32_t start;     // 0x1e4
    uint32_t count;     // 0x1e8
    char pad2[0x218 - 0x1ec];
    uint32_t limit;     // 0x218
};

class Owner
{
public:
    virtual ~Owner();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual Slots* GetSlots();
    char pad[0xe0 - 8];
    TESBoundObject* bound;  // 0xe0
};

bool Script_ParseParameters(void* a, void* b, void* c, void* d, void* e, void* f, void* g, uint32_t* x, uint32_t* y);

bool Script_SetTreeBranchAnimationRange(void* a, void* b, Owner* owner, void* d, void* e, void* f, void* g, void* h)
{
    uint32_t second = 0;
    uint32_t first = 0;
    if (!Script_ParseParameters(a, b, h, owner, d, e, f, &second, &first))
        return false;
    if (owner)
    {
        TESObjectTREE* tree = dynamic_cast<TESObjectTREE*>(owner->bound);
        Slots* slots = owner->GetSlots();
        if (tree && slots)
        {
            if (second < slots->limit && first + second <= slots->limit)
            {
                slots->start = second;
                slots->count = first;
            }
            else
            {
                slots->start = 0;
                slots->count = slots->limit;
            }
        }
    }
    return true;
}
}   // namespace ns_Script_SetTreeBranchAnimationRange

// @f4 0x140527290
namespace ns_Script_SetTreeLeafFlexibility {
struct ScriptParameters;
struct Script;
struct ScriptLocals;
struct TreeManager;

class TESBoundObject
{
public:
    virtual ~TESBoundObject();
};

class TESObjectTREE : public TESBoundObject
{
public:
    uint8_t modelData[0xf8];
    float minimumValue;
    float maximumValue;
};

struct TreeInstance
{
    uint8_t instanceData[0x1c4];
    float minimumValue;
    float maximumValue;
};

struct ObjectReference;
struct ReferenceDispatch
{
    void (*referenceMethods[140])();
    TreeInstance* (*getTreeInstance)(ObjectReference* reference);
};

struct ObjectReference
{
    const ReferenceDispatch* dispatch;
    uint8_t referenceData[0xd8];
    TESBoundObject* baseObject;
};

extern TreeManager* BSTSingletonSDMBase_pinstanceS_BSTreeManager;
bool Script_ParseParameters(const ScriptParameters* parameters, const uint8_t* bytecode, uint32_t* offset,
    ObjectReference* subject, ObjectReference* container, Script* script, ScriptLocals* locals, ...);
void BSTreeManager_SetTreeFlexibility(TreeManager* manager, TESObjectTREE* tree, float value, uint32_t setting);

bool Script_SetTreeLeafFlexibility(const ScriptParameters* parameters, const uint8_t* bytecode,
    ObjectReference* subject, ObjectReference* container, Script* script,
    ScriptLocals* locals, float*, uint32_t* offset)
{
    float value = 0.0f;
    const bool parsed = Script_ParseParameters(parameters, bytecode, offset, subject, container, script, locals, &value);
    if (!parsed)
        return parsed;

    if (subject)
    {
        TESObjectTREE* tree = dynamic_cast<TESObjectTREE*>(subject->baseObject);
        TreeInstance* instance = subject->dispatch->getTreeInstance(subject);
        if (tree)
        {
            BSTreeManager_SetTreeFlexibility(BSTSingletonSDMBase_pinstanceS_BSTreeManager, tree, value, 2);
            memcpy(&instance->minimumValue, &tree->minimumValue, sizeof(float));
            memcpy(&instance->maximumValue, &tree->maximumValue, sizeof(float));
        }
    }
    return true;
}
}   // namespace ns_Script_SetTreeLeafFlexibility

// @f4 0x140527370
namespace ns_Script_SetTreeLeafAmplitude {
struct Object3
{
    uint8_t pad0[0x1c4];
    float m1c4;
};

struct Object2
{
    uint8_t pad0[0x100];
    float m100;
};

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual Object3* vf140();
    uint8_t pad8[0xd8];
    void* me0;
};

extern char TESBoundObject_RTTI_Type_Descriptor[];
extern char TESObjectTREE_RTTI_Type_Descriptor[];
bool Script_ParseParameters(const void*, const char*, uint32_t&, Object*, Object*, void*, void*, ...);
extern "C" void* __RTDynamicCast(void*, long, void*, void*, int);

bool Script_SetTreeLeafAmplitude(const void* apParameters, const char* apCompiledParams, Object* apRefObject, Object* apContainer, void* apScript, void* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    float fvalue = 0.0f;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &fvalue))
    {
        return false;
    }
    if (apRefObject != nullptr)
    {
        Object2* result2 = (Object2*)__RTDynamicCast(apRefObject->me0, 0, TESBoundObject_RTTI_Type_Descriptor, TESObjectTREE_RTTI_Type_Descriptor, 0);
        Object3* result3 = apRefObject->vf140();
        if (result2 != nullptr && result3 != nullptr)
        {
            result2->m100 = fvalue;
            result3->m1c4 = fvalue;
        }
    }
    return true;
}
}   // namespace ns_Script_SetTreeLeafAmplitude

// @f4 0x140527440
namespace ns_Script_SetTreeLeafFrequency {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class NiAVObject;

class TESBoundObject : public TESForm {};

class TESObjectTREE : public TESBoundObject {};

class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual void Unk_3B();
    virtual void Unk_3C();
    virtual void Unk_3D();
    virtual void Unk_3E();
    virtual void Unk_3F();
    virtual void Unk_40();
    virtual void Unk_41();
    virtual void Unk_42();
    virtual void Unk_43();
    virtual void Unk_44();
    virtual void Unk_45();
    virtual void Unk_46();
    virtual void Unk_47();
    virtual void Unk_48();
    virtual void Unk_49();
    virtual void Unk_4A();
    virtual void Unk_4B();
    virtual void Unk_4C();
    virtual void Unk_4D();
    virtual void Unk_4E();
    virtual void Unk_4F();
    virtual void Unk_50();
    virtual void Unk_51();
    virtual void Unk_52();
    virtual void Unk_53();
    virtual void Unk_54();
    virtual void Unk_55();
    virtual void Unk_56();
    virtual void Unk_57();
    virtual void Unk_58();
    virtual void Unk_59();
    virtual void Unk_5A();
    virtual void Unk_5B();
    virtual void Unk_5C();
    virtual void Unk_5D();
    virtual void Unk_5E();
    virtual void Unk_5F();
    virtual void Unk_60();
    virtual void Unk_61();
    virtual void Unk_62();
    virtual void Unk_63();
    virtual void Unk_64();
    virtual void Unk_65();
    virtual void Unk_66();
    virtual void Unk_67();
    virtual void Unk_68();
    virtual void Unk_69();
    virtual void Unk_6A();
    virtual void Unk_6B();
    virtual void Unk_6C();
    virtual void Unk_6D();
    virtual void Unk_6E();
    virtual void Unk_6F();
    virtual void Unk_70();
    virtual void Unk_71();
    virtual void Unk_72();
    virtual void Unk_73();
    virtual void Unk_74();
    virtual void Unk_75();
    virtual void Unk_76();
    virtual void Unk_77();
    virtual void Unk_78();
    virtual void Unk_79();
    virtual void Unk_7A();
    virtual void Unk_7B();
    virtual void Unk_7C();
    virtual void Unk_7D();
    virtual void Unk_7E();
    virtual void Unk_7F();
    virtual void Unk_80();
    virtual void Unk_81();
    virtual void Unk_82();
    virtual void Unk_83();
    virtual void Unk_84();
    virtual void Unk_85();
    virtual void Unk_86();
    virtual void Unk_87();
    virtual void Unk_88();
    virtual void Unk_89();
    virtual void Unk_8A();
    virtual void Unk_8B();
    virtual NiAVObject* Unk_8C();

    TESBoundObject* GetBaseObject() const { return *reinterpret_cast<TESBoundObject* const*>(reinterpret_cast<const uint8_t*>(this) + 0xe0); }
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t* opcodeOffsetPtr, TESObjectREFR* thisObj,
                   TESObjectREFR* containingObj, Script* script, ScriptLocals* locals, ...);

// Sets the leaf frequency of the reference's tree form and of its loaded 3D.
bool Cmd_SetTreeLeafFrequency_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
                                      TESObjectREFR* containingObj, Script* script, ScriptLocals* locals, float& result,
                                      uint32_t& opcodeOffsetPtr)  // src: STRING "SetTreeLeafFrequency"
{
    float frequency = 0.0f;
    if (!Script_ParseParameters(paramInfo, scriptData, &opcodeOffsetPtr, thisObj, containingObj, script, locals, &frequency))
        return false;
    if (thisObj) {
        TESObjectTREE* tree = dynamic_cast<TESObjectTREE*>(thisObj->GetBaseObject());
        NiAVObject* node = thisObj->Unk_8C();
        if (tree && node) {
            *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(tree) + 0x104) = frequency;
            *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(node) + 0x1c8) = frequency;
        }
    }
    return true;
}
}   // namespace ns_Script_SetTreeLeafFrequency

// @f4 0x140527510
namespace ns_Script_SetTreeWindDirection {
struct ScriptParameter;
struct ObjectReference;
struct Script;
struct ScriptEventList;

struct TreeTuningRange
{
    float minimum;
    float maximum;
};

struct TreeManager
{
    TreeTuningRange& TuningRange()
    {
        return *reinterpret_cast<TreeTuningRange*>(
            reinterpret_cast<unsigned char*>(this) + 0x70);
    }
};

extern TreeManager* BSTSingletonSDMBase_pinstanceS_BSTreeManager;

bool Script_ParseParameters(const ScriptParameter* parameters, const uint8_t* bytecode,
    uint32_t* opcodeOffset, ObjectReference* subject, ObjectReference* owner,
    Script* script, ScriptEventList* events, ...);

bool Script_SetTreeWindDirection(const ScriptParameter* parameters, const uint8_t* bytecode,
    ObjectReference* subject, ObjectReference* owner, Script* script,
    ScriptEventList* events, double*, uint32_t* opcodeOffset)
{
    float maximum;
    float minimum;
    minimum = 0.0f;
    maximum = 0.0f;

    const bool parsed = Script_ParseParameters(parameters, bytecode, opcodeOffset, subject,
        owner, script, events, &minimum, &maximum);
    if (!parsed)
        return parsed;

    TreeTuningRange range = {minimum, maximum};
    BSTSingletonSDMBase_pinstanceS_BSTreeManager->TuningRange() = range;
    return true;
}
}   // namespace ns_Script_SetTreeWindDirection

// @f4 0x1405275b0
namespace ns_Script_SetTreeWindMagnitude {
struct ScriptParameter;
struct ObjectReference;
struct Script;
struct ScriptEventList;
struct TreeManager;

extern TreeManager* BSTSingletonSDMBase_pinstanceS_BSTreeManager;

bool Script_ParseParameters(const ScriptParameter* parameters, const uint8_t* bytecode,
    uint32_t* opcodeOffset, ObjectReference* subject, ObjectReference* owner,
    Script* script, ScriptEventList* events, ...);
void BSTreeManager_SetWindMagnitude(TreeManager* manager, float value);

bool Script_SetTreeWindMagnitude(const ScriptParameter* parameters, const uint8_t* bytecode,
    ObjectReference* subject, ObjectReference* owner, Script* script,
    ScriptEventList* events, double* result, uint32_t* opcodeOffset)
{
    float value = 0.0f;
    const bool parsed = Script_ParseParameters(parameters, bytecode, opcodeOffset, subject,
        owner, script, events, &value);
    if (!parsed)
        return parsed;

    BSTreeManager_SetWindMagnitude(BSTSingletonSDMBase_pinstanceS_BSTreeManager, value);
    return true;
}
}   // namespace ns_Script_SetTreeWindMagnitude

// @f4 0x140527620
namespace ns_Script_RegisterPrefix {
extern char str_data[];

bool Script_ParseParameters(void* context, void* source, void* data, void* tag,
                   void* arg5, void* arg6, void* arg7, char* output);
void BSResource_RegisterPrefix(char* destination, const char* suffix, uint32_t flags);

bool Script_RegisterPrefix(void* context, void* source, void* data, void* tag,
                   void* arg5, void* arg6, void* unused, void* data8)
{
    char path[0x200] = {0};

    bool succeeded = Script_ParseParameters(context, source, data8, data, tag, arg5, arg6, path);
    if (succeeded == true) {
        size_t length = strlen(path);
        if (length != 0 && length < 260) {
            if (path[length - 1] != '\\') {
                path[length] = '\\';
                path[length + 1] = '\0';
            }
            BSResource_RegisterPrefix(path, str_data, 0);
        }
    }
    return succeeded;
}
}   // namespace ns_Script_RegisterPrefix

// @f4 0x1405278d0
namespace ns_Script_DisplayGraphVariable {
// Always false (a trivial override).
bool Script_DisplayGraphVariable()
{
    return false;
}
}   // namespace ns_Script_DisplayGraphVariable

// @f4 0x1405278e0
namespace ns_Script_ToggleGUIOverlay {
// Always true (a trivial override).
bool Script_ToggleGUIOverlay()
{
    return true;
}
}   // namespace ns_Script_ToggleGUIOverlay

// @f4 0x1405278f0
namespace ns_Script_ToggleCellInfo {
// Always true (a trivial override).
bool Script_ToggleCellInfo()
{
    return true;
}
}   // namespace ns_Script_ToggleCellInfo

// @f4 0x140527900
namespace ns_Script_ToggleTextures {
// Always true (a trivial override).
bool Script_ToggleTextures()
{
    return true;
}
}   // namespace ns_Script_ToggleTextures

// @f4 0x140527910
namespace ns_Script_ToggleActorsOverlay {
// Always true (a trivial override).
bool Script_ToggleActorsOverlay()
{
    return true;
}
}   // namespace ns_Script_ToggleActorsOverlay

// @f4 0x140527920
namespace ns_Script_ToggleQuestOverlay {
// Always true (a trivial override).
bool Script_ToggleQuestOverlay()
{
    return true;
}
}   // namespace ns_Script_ToggleQuestOverlay

// @f4 0x140527930
namespace ns_Script_ToggleParticlesOverlay {
// Always true (a trivial override).
bool Script_ToggleParticlesOverlay()
{
    return true;
}
}   // namespace ns_Script_ToggleParticlesOverlay

// @f4 0x140527940
namespace ns_Script_ToggleTiming {
// Always true (a trivial override).
bool Script_ToggleTiming()
{
    return true;
}
}   // namespace ns_Script_ToggleTiming

// @f4 0x140527950
namespace ns_Script_TogglePolygons {
// Always true (a trivial override).
bool Script_TogglePolygons()
{
    return true;
}
}   // namespace ns_Script_TogglePolygons

// @f4 0x140527960
namespace ns_Script_ToggleMemory {
// Always true (a trivial override).
bool Script_ToggleMemory()
{
    return true;
}
}   // namespace ns_Script_ToggleMemory

// @f4 0x140527970
namespace ns_Script_FileStreamerStats {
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

// Reads the file streamer's cache counters: hits, misses, pinned hits and pinned misses.
void BSSystemFileStreamer_QueryHitMissStats(uint64_t* hits, uint64_t* misses, uint64_t* pinnedHits, uint64_t* pinnedMisses);

// src: STRING "FileStreamerStats" (short name "fsstats", help "File streamer stats"), opcode 0x22c; this is the
// command's execute function, named the way the modding community names command handlers (Cmd_<command>_Execute).
// Prints the file streamer's cache hit and miss counts.
bool Cmd_FileStreamerStats_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint64_t hits = 0;
    uint64_t misses = 0;
    uint64_t pinnedHits = 0;
    uint64_t pinnedMisses = 0;
    BSSystemFileStreamer_QueryHitMissStats(&hits, &misses, &pinnedHits, &pinnedMisses);
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Hit/Miss: %I64u/ %I64u", hits, misses);
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Pin Hit/Miss: %I64u/ %I64u", pinnedHits, pinnedMisses);
    return true;
}
}   // namespace ns_Script_FileStreamerStats

// @f4 0x1405279f0
namespace ns_Script_SetGraphicMemoryHysteresis {
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern const char str_Command_for_Durango_platform[];
void ConsoleLog_PrintLine(void*, const char*);

bool Script_SetGraphicMemoryHysteresis()
{
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Command_for_Durango_platform);
    return true;
}
}   // namespace ns_Script_SetGraphicMemoryHysteresis

// @f4 0x140527a20
namespace ns_Script_AllocateGraphicMemory {
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern const char str_Command_for_Durango_platform[];
void ConsoleLog_PrintLine(void*, const char*);

bool Script_AllocateGraphicMemory()
{
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Command_for_Durango_platform);
    return true;
}
}   // namespace ns_Script_AllocateGraphicMemory

// @f4 0x140527a50
namespace ns_Script_ToggleWarningsOverlay {
// Always true (a trivial override).
bool Script_ToggleWarningsOverlay()
{
    return true;
}
}   // namespace ns_Script_ToggleWarningsOverlay

// @f4 0x140527a60
namespace ns_Script_ToggleControlsOverlay {
// Always true (a trivial override).
bool Script_ToggleControlsOverlay()
{
    return true;
}
}   // namespace ns_Script_ToggleControlsOverlay

// @f4 0x140527a70
namespace ns_Script_ModifyGUIOverlay {
// Always true (a trivial override).
bool Script_ModifyGUIOverlay()
{
    return true;
}
}   // namespace ns_Script_ModifyGUIOverlay

// @f4 0x140527a80
namespace ns_Script_AddCustomOverlay {
// Always true (a trivial override).
bool Script_AddCustomOverlay()
{
    return true;
}
}   // namespace ns_Script_AddCustomOverlay

// @f4 0x140527a90
namespace ns_Script_SetCustomOverlayForm {
// Always true (a trivial override).
bool Script_SetCustomOverlayForm()
{
    return true;
}
}   // namespace ns_Script_SetCustomOverlayForm

// @f4 0x140527aa0
namespace ns_Script_CloseCustomOverlay {
// Always true (a trivial override).
bool Script_CloseCustomOverlay()
{
    return true;
}
}   // namespace ns_Script_CloseCustomOverlay

// @f4 0x140527ab0
namespace ns_Script_SetActionCompleteConsoleFunction {
// Always true (a trivial override).
bool Script_SetActionCompleteConsoleFunction()
{
    return true;
}
}   // namespace ns_Script_SetActionCompleteConsoleFunction

// @f4 0x140527ac0
namespace ns_Script_SetConsoleScopeQuestConsoleFunction {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;
class TESQuest : public TESForm {};

extern __declspec(thread) bool Script_m_bSystemOutput;   // the calling thread's "console output enabled" flag

class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...);
};
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;   // ConsoleLog::pinstanceS

class Console
{
public:
    static void SetScopeQuest(TESQuest* apQuest);
};

class Script : public TESForm
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool SetConsoleScopeQuestConsoleFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

// Console command: makes the given quest (or none) the console's scope quest and reports it.
// src: PC_PDB_2019 0x140527ac0
bool Script::SetConsoleScopeQuestConsoleFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    bool bResult = false;
    TESQuest* pquest = 0;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pquest))
    {
        Console::SetScopeQuest(pquest);
        bResult = true;
        if (Script_m_bSystemOutput)
        {
            if (pquest)
            {
                ConsoleLog* pLog = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
                uint32_t uiFormID = pquest->iFormID;
                pLog->PrintLine("Console Scope Quest >> %s (%08X)", pquest->GetFormEditorID(), uiFormID);
            }
            else
            {
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Console Scope Quest >> EMPTY");
            }
        }
    }
    return bResult;
}
}   // namespace ns_Script_SetConsoleScopeQuestConsoleFunction

// @f4 0x140527bb0
namespace ns_Script_GetDistanceFromActorsPath {
struct SCRIPT_PARAMETER;
class ScriptLocals;
class Actor;

class BSPathingLocation
{
public:
    BSPathingLocation();
    ~BSPathingLocation() throw();
    char pad00[0x38];
};

// The closest approach of a point to an actor's current path.
struct DistanceFromPointToPathInfo
{
    NiPoint3 kClosestPoint;
    float fDistance;
    float fPathLength;
    float fDistanceFromStart;
    float fDistanceToGoal;
};

class Actor : public TESObjectREFR
{
public:
    bool ComputeDistanceFromPathAndGoal(const BSPathingLocation& arLocation, DistanceFromPointToPathInfo& arInfo) const throw();
};

class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const TESObjectREFR* apRef) throw();
};

class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...);
};

extern const NiPoint3 NiPoint3_INFINITY_POINT3;   // NiPoint3::ZERO
extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;         // Pathing::pinstanceS
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;      // ConsoleLog::pinstanceS
extern const char str_Distance_between_Ref_s_08x_and_Actor_s_0[];     // "... %s (%08X) ... %s (%08X)" header line
extern const char str_Distance_from_start_of_path_to_point_on[];     // distance from start line
extern const char str_Distance_from_point_on_path_to_goal_of_p[];     // distance to goal line
extern const char str_GetDistanceFromActorsPath_Actor_s_does_n[];     // "no path" line
extern const char str_GetDistanceFromActorsPath_must_have_an_a[];     // "not an actor" line
extern const char str_Distance_from_ref_to_path_f_units[];     // str_Distance_from_ref_to_path_f_units
extern const char str_Closest_point_on_path_f_f_f[];     // str_Closest_point_on_path_f_f_f
extern const char str_Could_not_parse_parameters[];     // str_Could_not_parse_parameters

class Script : public TESForm
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool GetDistanceFromActorsPath(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

// Console command: prints how far the reference is from the target actor's current path, and where on the path.
// src: PC_PDB_2019 0x140527bb0
bool Script::GetDistanceFromActorsPath(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    TESObjectREFR* ptargetRef = 0;
    bool bResult = false;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &ptargetRef))
    {
        TESObjectREFR* pTarget = ptargetRef;
        Actor* pActor = 0;
        if (pTarget)
            pActor = pTarget->cFormType == 0x41 ? static_cast<Actor*>(pTarget) : 0;
        if (!pActor)
        {
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_GetDistanceFromActorsPath_must_have_an_a);
        }
        else
        {
            DistanceFromPointToPathInfo info;
            info.kClosestPoint.x = NiPoint3_INFINITY_POINT3.x;
            info.kClosestPoint.y = NiPoint3_INFINITY_POINT3.y;
            info.kClosestPoint.z = NiPoint3_INFINITY_POINT3.z;
            info.fDistance = 3.4028234663852886e+38f;
            info.fPathLength = 3.4028234663852886e+38f;
            info.fDistanceFromStart = 3.4028234663852886e+38f;
            info.fDistanceToGoal = 3.4028234663852886e+38f;
            bool bFound = static_cast<Actor*>(pTarget)->ComputeDistanceFromPathAndGoal(BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(apRefObject), info);
            if (bFound)
            {
                ConsoleLog* pLog = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
                unsigned int uiRefID = apRefObject->iFormID;
                unsigned int uiActorID = pTarget->iFormID;
                const char* pActorName = pTarget->GetFormEditorID();
                pLog->PrintLine(str_Distance_between_Ref_s_08x_and_Actor_s_0, apRefObject->GetFormEditorID(), uiRefID, pActorName, uiActorID);
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_Distance_from_ref_to_path_f_units, (double)info.fDistance);
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_Closest_point_on_path_f_f_f, (double)info.kClosestPoint.x, (double)info.kClosestPoint.y, (double)info.kClosestPoint.z);
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_Distance_from_start_of_path_to_point_on, (double)info.fDistanceFromStart);
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_Distance_from_point_on_path_to_goal_of_p, (double)info.fDistanceToGoal);
                bResult = true;
            }
            else
            {
                ConsoleLog* pLog = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
                pLog->PrintLine(str_GetDistanceFromActorsPath_Actor_s_does_n, pTarget->GetFormEditorID());
            }
        }
    }
    else
    {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_Could_not_parse_parameters);
    }
    return bResult;
}
}   // namespace ns_Script_GetDistanceFromActorsPath

// @f4 0x140527e60
namespace ns_Script_ClearConsole {
// Always true (a trivial override).
bool Script_ClearConsole()
{
    return true;
}
}   // namespace ns_Script_ClearConsole

// @f4 0x140527e70
namespace ns_Script_ToggleMarkers {
// Always true (a trivial override).
bool Script_ToggleMarkers()
{
    return true;
}
}   // namespace ns_Script_ToggleMarkers

// @f4 0x140527e80
namespace ns_Script_KillAllProjectilesFunction {
// Always true (a trivial override).
bool Script_KillAllProjectilesFunction()
{
    return true;
}
}   // namespace ns_Script_KillAllProjectilesFunction

// @f4 0x140527e90
namespace ns_Script_PlayTerrainEffect {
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

class MemoryManager;
class ProcessLists;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;  // the process lists, which play effect shaders and art on references

// A terrain effect as used here: slot 0 is its scalar deleting destructor, slot 58 (vtable offset 0x1D0) sets it up
// from a model name at a target.
class BSTerrainEffectVirtuals58 {
public:
    virtual void DeleteThis(uint32_t flags);  // 0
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
    virtual bool Initialize(const char* modelName, void* target, void* unk);  // 58
};

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // allocates from the heap
BSTerrainEffectVirtuals58* BSTerrainEffect_ctor(void* memory);                                    // constructs a terrain effect
void* TESObjectREFR_GetHandle(TESObjectREFR* ref, void* out);                                        // the reference's target data
void ProcessLists_AddTempEffect(ProcessLists* processLists, BSTerrainEffectVirtuals58* effect);         // starts a temporary effect

// src: STRING "PlayTerrainEffect" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Creates a terrain effect from the given model at the calling reference and starts it; returns whether the argument
// parsed.
bool Cmd_PlayTerrainEffect_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char modelName[512];
    const bool parsed = Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals,
                                      modelName);
    if (parsed) {
        if (refObject) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xB8, 0, false);
            BSTerrainEffectVirtuals58* effect = memory ? BSTerrainEffect_ctor(memory) : NULL;
            void* target;
            if (effect->Initialize(modelName, TESObjectREFR_GetHandle(refObject, &target), NULL)) {
                ProcessLists_AddTempEffect(BSTSingletonSDMBase_pinstanceS_ProcessLists, effect);
            } else {
                effect->DeleteThis(1);
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Failed to initialize terrain effect (Incorrect model name? Use <model>.nif)");
            }
        } else {
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("No reference selected to play terrain effect at.");
        }
    }
    return parsed;
}
}   // namespace ns_Script_PlayTerrainEffect

// @f4 0x140527fe0
namespace ns_Script_SetFormKnown {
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

class TESForm;

TESForm* TESForm_GetFormByNumericID(uint32_t formID);        // looks a form up by its id
TESForm* TESForm_GetFormByEditorID_char(const char* editorID);   // looks a form up by its editor id
void TESForm_SetKnownFlag(TESForm* form, bool known);  // sets the form's known flag

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetFormKnown" (help "Sets the known flag on a form"), opcode 0x253; this is the command's execute
// function, named the way the modding community names command handlers (Cmd_<command>_Execute).
// Marks the form, given by numeric id or editor id, as known or not known and reports it.
bool Cmd_SetFormKnown_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                              TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                              uint32_t& offset)
{
    char name[512] = "";
    int32_t known = 0;
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, name, &known)) {
        uint32_t formID = 0;
        sscanf_s(name, "%u", &formID);
        TESForm* form = formID ? TESForm_GetFormByNumericID(formID) : TESForm_GetFormByEditorID_char(name);
        if (form) {
            TESForm_SetKnownFlag(form, known != 0);
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Form %s set to %s", name, !known ? "not known" : "known");
        } else {
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Form %s not found", name);
        }
    }
    return true;
}
}   // namespace ns_Script_SetFormKnown

// @f4 0x140528130
namespace ns_Script_SetDebugQuest {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESQuest;


// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetDebugQuest" (help "Sets the quest to be the only one startable for its event type."), opcode 0x254; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Reads its quest, integer and state arguments; this build does nothing further with them.
bool Cmd_SetDebugQuest_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                               TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                               ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESQuest* quest = NULL;
    int32_t value = 0;
    int32_t state = 0;
    Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &quest, &value, &state);
    return true;
}
}   // namespace ns_Script_SetDebugQuest

// @f4 0x1405281a0
namespace ns_Script_SetQuestAliasLogging {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESQuest;


// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetQuestAliasLogging" (short name "sqal", help "Turns alias logging on/off for a quest."), opcode 0x255; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Reads its quest and on/off arguments; this build does nothing further with them.
bool Cmd_SetQuestAliasLogging_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                      TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                      ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESQuest* quest = NULL;
    int32_t enable = 0;
    Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &quest, &enable);
    return true;
}
}   // namespace ns_Script_SetQuestAliasLogging

// @f4 0x140528200
namespace ns_Script_ShowNodes {
// Always true (a trivial override).
bool Script_ShowNodes()
{
    return true;
}
}   // namespace ns_Script_ShowNodes

// @f4 0x140528210
namespace ns_Script_ShowBones {
// Always true (a trivial override).
bool Script_ShowBones()
{
    return true;
}
}   // namespace ns_Script_ShowBones

// @f4 0x140529080
namespace ns_Script_SaveHavokSnapshot {
// Always false (a trivial override).
bool Script_SaveHavokSnapshot()
{
    return false;
}
}   // namespace ns_Script_SaveHavokSnapshot

// @f4 0x140529090
namespace ns_Script_SetNPCWeight {
struct SCRIPT_PARAMETER;
class ScriptLocals;
class TESNPC;

class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(const NiPoint3 &a) : x(a.x), y(a.y), z(a.z) {}
};

class Actor : public TESObjectREFR {
public:
  TESNPC *GetNPC() const throw();
  void Reset3D(bool abReloadAll, unsigned int auiAdditionalFlags, bool abQueueReset,
               unsigned int auiExcludeFlags) throw();
};

class TESNPC {
public:
  static const NiPoint3 &QDefaultMorphWeight() throw();
  static void ConvertFloatToMorphWeight(float afWeight, NiPoint3 &arkWeight) throw();
  void SetMorphWeight(const NiPoint3 &arkWeight) throw();
};

class ConsoleLog {
public:
  void PrintLine(const char *apFormat, ...) throw();
};
extern ConsoleLog *BSTSingletonSDMBase_pinstanceS_ConsoleLog;

namespace SettingHandlerMap {
void SettingUpdated(const Setting &arSetting) throw();
}

template <class Collection> struct SettingLookup : SettingT<Collection> {
  static Setting *Find(const char *key) {
    SettingT<Collection>::InitCollection();
    return SettingT<Collection>::pCollection->GetPtr(key);
  }
};

// The setting's bool value, read through an inline accessor as the game's Setting getter does.
static inline bool QBool(const Setting &arSetting) { return arSetting.uValue.b; }

class Script {
public:
  static bool ParseParameters(const SCRIPT_PARAMETER *, const char *, unsigned int &, TESObjectREFR *,
                              TESObjectREFR *, Script *, ScriptLocals *, ...) throw();
  static bool SetNPCWeight(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                           TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                           ScriptLocals *apScriptLocals, float &arfReturnValue, unsigned int &aruiOffset);
};

// src: PC_PDB_2019 0x140529090
bool Script::SetNPCWeight(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                          TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                          ScriptLocals *apScriptLocals, float &arfReturnValue, unsigned int &aruiOffset) {
  float fweight = 0.0f;
  if (ParseParameters(apParameters, apCompiledParams, aruiOffset, apRefObject, apContainer, apScript,
                       apScriptLocals, &fweight)) {
    Actor *pActor = apRefObject->cFormType == 0x41 ? static_cast<Actor *>(apRefObject) : 0;
    if (pActor) {
      TESNPC *pNPC = pActor->GetNPC();
      if (pNPC) {
        Setting *pSetting = SettingLookup<INISettingCollection>::Find("bUseFaceGenPreprocessedHeads:General");
        bool bOld = pSetting ? QBool(*pSetting) : false;
        if (pSetting) {
          pSetting->uValue.b = false;
          SettingHandlerMap::SettingUpdated(*pSetting);
        }
        NiPoint3 kweight = TESNPC::QDefaultMorphWeight();
        TESNPC::ConvertFloatToMorphWeight(fweight, kweight);
        pNPC->SetMorphWeight(kweight);
        pActor->Reset3D(true, 0, true, 0);
        if (pSetting) {
          pSetting->uValue.b = bOld;
          SettingHandlerMap::SettingUpdated(*pSetting);
        }
        return true;
      }
      return false;
    }
    return false;
  }
  BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Could not parse parameters");
  return false;
}
}   // namespace ns_Script_SetNPCWeight

// @f4 0x140529230
namespace ns_Script_ShowClosestLocationForSphere {
// Always false (a trivial override).
bool Script_ShowClosestLocationForSphere()
{
    return false;
}
}   // namespace ns_Script_ShowClosestLocationForSphere

// @f4 0x140529240
namespace ns_Script_PrintShaderMacros {
// Always false (a trivial override).
bool Script_PrintShaderMacros()
{
    return false;
}
}   // namespace ns_Script_PrintShaderMacros

// @f4 0x140529250
namespace ns_Script_ToggleAudioOverlay {
// Always true (a trivial override).
bool Script_ToggleAudioOverlay()
{
    return true;
}
}   // namespace ns_Script_ToggleAudioOverlay

// @f4 0x140529260
namespace ns_Script_TogglePapyrusLog {
// Always true (a trivial override).
bool Script_TogglePapyrusLog()
{
    return true;
}
}   // namespace ns_Script_TogglePapyrusLog

// @f4 0x140529270
namespace ns_Script_DumpPapyrusStacks {
extern void* BSTSingletonSDMBase_pinstanceS_GameVM;

void GameVM_DumpRunningStacksToLog(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool Script_DumpPapyrusStacks(void* context, void* const& item)
{
    GameVM_DumpRunningStacksToLog(BSTSingletonSDMBase_pinstanceS_GameVM, item);
    return true;
}
}   // namespace ns_Script_DumpPapyrusStacks

// @f4 0x140529290
namespace ns_Script_DumpPapyrusTimers {
extern void* BSTSingletonSDMBase_pinstanceS_TimerEventHandler;

void GameScript_TimerEventHandler_DumpTimerInfoToLog(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool Script_DumpPapyrusTimers(void* context, void* const& item)
{
    GameScript_TimerEventHandler_DumpTimerInfoToLog(BSTSingletonSDMBase_pinstanceS_TimerEventHandler, item);
    return true;
}
}   // namespace ns_Script_DumpPapyrusTimers

// @f4 0x1405292b0
namespace ns_Script_DumpPapyrusLOSEvents {
extern void* BSTSingletonSDMBase_pinstanceS_LOSEventHandler;

void GameScript_LOSEventHandler_DumpLOSInfoToLog(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool Script_DumpPapyrusLOSEvents(void* context, void* const& item)
{
    GameScript_LOSEventHandler_DumpLOSInfoToLog(BSTSingletonSDMBase_pinstanceS_LOSEventHandler, item);
    return true;
}
}   // namespace ns_Script_DumpPapyrusLOSEvents

// @f4 0x1405292d0
namespace ns_Script_DumpPapyrusDistanceEvents {
extern void* BSTSingletonSDMBase_pinstanceS_DistanceEventHandler;

void GameScript_DistanceEventHandler_DumpDistanceInfoToLog(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool Script_DumpPapyrusDistanceEvents(void* context, void* const& item)
{
    GameScript_DistanceEventHandler_DumpDistanceInfoToLog(BSTSingletonSDMBase_pinstanceS_DistanceEventHandler, item);
    return true;
}
}   // namespace ns_Script_DumpPapyrusDistanceEvents

// @f4 0x1405292f0
namespace ns_Script_DumpPapyrusPersistenceInfo {
/* Console command handler: resolves an object argument (an input enable layer
   "IEL:<id>", a raw handle "RAW:<hex form id>", or a form name) to a Papyrus
   object handle and dumps its persistence info. */

struct TESObjectREFR; // src: PDB 1.10.155
struct Script; // src: PDB 1.10.155
struct ScriptLocals; // src: PDB 1.10.155
struct SCRIPT_PARAMETER; // src: PDB 1.10.155

struct TESForm;

// GameScript::HandlePolicy, embedded in the game VM at +0x1e0 // src: RTTI
class ScriptHandlePolicy
{
public:
    virtual ~ScriptHandlePolicy();
    virtual bool IsType(unsigned int auiType, unsigned __int64 aHandle);
    virtual bool IsHandleObjectAvailable(unsigned __int64 aHandle);
    virtual bool IsHandleLoaded(unsigned __int64 aHandle);
    virtual bool HandleIsType(unsigned int auiType, unsigned __int64 aHandle);
    virtual unsigned __int64 EmptyHandle();
    virtual unsigned __int64 GetInvalidHandle();
    virtual unsigned __int64 GetHandleForObject(unsigned int auiType, const void *apObject);
};

extern char *BSTSingletonSDMBase_pinstanceS_GameVM; // game VM
extern __int64 BSTSingletonSDMBase_pinstanceS_ConsoleLog; // console log

char __fastcall Script_ParseParameters(const SCRIPT_PARAMETER *apParameters,
                             const char *apCompiledParams,
                             unsigned int *aOffset,
                             TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer,
                             Script *apScript,
                             ScriptLocals *apScriptLocals,
                             char *outBuffer);

unsigned __int64 __fastcall GameScript_HandlePolicy_GetHandleForInputEnableLayerID(int inputEnableLayerID);
unsigned __int64 __fastcall GameScript_HandlePolicy_GetHandleForFormID(unsigned __int64 aFormID);
void __fastcall GameVM_DumpPersistenceInformationToLog(char *pGameVM, unsigned __int64 handle);
void __fastcall ConsoleLog_PrintLine(__int64 pConsoleLog, const char *format, ...);
char __fastcall CalculateFormFromString(char *str, Script *apScript, ScriptLocals *apScriptLocals, char **outForm);
char *__fastcall BSstristr_TESDataHandler(const char *haystack, const char *needle);

char __fastcall Script_DumpPapyrusPersistenceInfo(const SCRIPT_PARAMETER *apParameters,
                             const char *apCompiledParams,
                             TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer,
                             Script *apScript,
                             ScriptLocals *apScriptLocals,
                             float *arReturnValue,
                             unsigned int *aOffset)
{
    char objectName[512] = { 0 };

    if (Script_ParseParameters(apParameters, apCompiledParams, aOffset, apRefObject, apContainer, apScript, apScriptLocals, objectName))
    {
        ScriptHandlePolicy *pPolicy = (ScriptHandlePolicy *)(BSTSingletonSDMBase_pinstanceS_GameVM + 0x1e0);
        unsigned __int64 handle = pPolicy->GetInvalidHandle();

        if (objectName[0] != 0 || apRefObject == 0)
        {
            if (BSstristr_TESDataHandler(objectName, "IEL:") == objectName)
            {
                handle = GameScript_HandlePolicy_GetHandleForInputEnableLayerID(atoi(&objectName[4]));
            }
            else
            {
                char *pForm = 0;
                if (BSstristr_TESDataHandler(objectName, "RAW:") == objectName)
                {
                    pForm = 0;
                    handle = GameScript_HandlePolicy_GetHandleForFormID((unsigned int)_strtoui64(&objectName[4], &pForm, 16));
                }
                else if (CalculateFormFromString(objectName, apScript, apScriptLocals, &pForm) && pForm != 0)
                {
                    handle = pPolicy->GetHandleForObject((unsigned char)pForm[0x1a], pForm);
                }
                else
                {
                    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "Could not resolve %s to a form", objectName);
                }
            }
        }
        else
        {
            handle = pPolicy->GetHandleForObject(((unsigned char *)apRefObject)[0x1a], apRefObject);
        }

        GameVM_DumpPersistenceInformationToLog(BSTSingletonSDMBase_pinstanceS_GameVM, handle);
    }

    return 1;
}
}   // namespace ns_Script_DumpPapyrusPersistenceInfo

// @f4 0x1405294c0
namespace ns_Script_DumpPapyrusEventRegistrations {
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

class TESForm;
class PapyrusProfiler;
class BGSBaseAlias;

extern void* BSTSingletonSDMBase_pinstanceS_GameVM;

// Turns objects into Papyrus handles; slots 6 (vtable offset 0x30) and 7 (0x38) are the ones used.
class ObjectHandlePolicyVirtuals7 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual uint64_t EmptyHandle();                                                // 6
    virtual uint64_t GetHandleForObject(uint32_t formType, const TESForm* form);  // 7
};

// The Papyrus virtual machine as used here: reference-counted (count at +8), object handle policy at slot 51
// (vtable offset 0x198).
class VirtualMachineVirtuals51 {
public:
    virtual ~VirtualMachineVirtuals51();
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
    virtual ObjectHandlePolicyVirtuals7* GetObjectHandlePolicy();  // 51

    volatile long refCount;  // 08
};

void* BSFixedString_ctor_char(void* string, const char* text);  // makes a string from text; returns it
void BSFixedString_dtor(void* string);                     // destroys the string

// Resolves a name to a form, or an alias, in the script's context.
bool CalculateFormFromString(const char* name, Script* script, ScriptLocals* scriptLocals, TESForm** form);
bool CalculateAliasFromString(const char* name, Script* script, ScriptLocals* scriptLocals, BGSBaseAlias** alias);
void GameVM_DumpEventRegistrationsToLog(void* gameVM, uint64_t handle, void* eventName);  // prints an object's event registrations

// src: STRING "Could not resolve %s to a form or alias" (this handler's message); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Prints the Papyrus event registrations of a form or alias (given by name), optionally only for one event.
bool Cmd_DumpPapyrusEventRegistrations_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                               TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                               ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char objectName[512] = "";
    char eventText[512] = "";
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, objectName,
                      eventText)) {
        TESForm* form = NULL;
        BGSBaseAlias* alias = NULL;
        void* eventName;
        BSFixedString_ctor_char(&eventName, eventText);
        VirtualMachineVirtuals51* vm = NULL;
        VirtualMachineVirtuals51* shared = *reinterpret_cast<VirtualMachineVirtuals51**>(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_GameVM) + 0xB0);
        if (shared) {
            vm = shared;
            _InterlockedIncrement(&vm->refCount);
        }
        if (CalculateFormFromString(objectName, script, scriptLocals, &form)) {
            GameVM_DumpEventRegistrationsToLog(BSTSingletonSDMBase_pinstanceS_GameVM, vm->GetObjectHandlePolicy()->GetHandleForObject(reinterpret_cast<const uint8_t*>(form)[0x1A], form),
                          &eventName);
        } else if (CalculateAliasFromString(objectName, script, scriptLocals, &alias)) {
            GameVM_DumpEventRegistrationsToLog(BSTSingletonSDMBase_pinstanceS_GameVM, vm->GetObjectHandlePolicy()->GetHandleForObject(0xA0, reinterpret_cast<const TESForm*>(alias)),
                          &eventName);
        } else {
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Could not resolve %s to a form or alias", objectName);
        }
        BSFixedString_dtor(&eventName);
        if (vm && _InterlockedExchangeAdd(&vm->refCount, -1) - 1 == 0) {
            delete vm;
        }
    }
    return true;
}
}   // namespace ns_Script_DumpPapyrusEventRegistrations

// @f4 0x140529690
namespace ns_Script_ToggleContextOverlay {
// Always true (a trivial override).
bool Script_ToggleContextOverlay()
{
    return true;
}
}   // namespace ns_Script_ToggleContextOverlay

// @f4 0x1405296c0
namespace ns_Script_CreateGrassAt {
// Always true (a trivial override).
bool Script_CreateGrassAt()
{
    return true;
}
}   // namespace ns_Script_CreateGrassAt

// @f4 0x1405296d0
namespace ns_Script_SetWarning {
// Always true (a trivial override).
bool Script_SetWarning()
{
    return true;
}
}   // namespace ns_Script_SetWarning

// @f4 0x1405296e0
namespace ns_Script_TestFadeNodes {
// Always true (a trivial override).
bool Script_TestFadeNodes()
{
    return true;
}
}   // namespace ns_Script_TestFadeNodes

// @f4 0x1405296f0
namespace ns_Script_SoundCatMod {
// Always false (a trivial override).
bool Script_SoundCatMod()
{
    return false;
}
}   // namespace ns_Script_SoundCatMod

// @f4 0x140529700
namespace ns_Script_ShowLowMaxHeights {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "ShowLowMaxHeights" (short name "slmh"), opcode 0x240; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Reads its integer argument and its optional count (default 24); this build does nothing further with them.
bool Cmd_ShowLowMaxHeights_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t value = 0;
    int32_t count = 24;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &value, &count)) {
        return false;
    }
    return true;
}
}   // namespace ns_Script_ShowLowMaxHeights

// @f4 0x140529770
namespace ns_Script_ShowHighMaxHeights {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "ShowHighMaxHeights" (short name "shmh"), opcode 0x241; this is the command's execute function, named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Reads its Integer argument; this build does nothing further with it.
bool Cmd_ShowHighMaxHeights_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                    TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                    ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t show = 0;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &show)) {
        return false;
    }
    return true;
}
}   // namespace ns_Script_ShowHighMaxHeights

// @f4 0x1405297d0
namespace ns_Script_EnableStoryManagerLoggingFunction {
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

// One INI setting: its value and its "name:section" key.
class Setting {
public:
    virtual ~Setting();

    union Value {
        bool b;
        float f;
        int32_t i;
        uint32_t u;
        const char* s;
    };
    Value value;       // 08
    const char* name;  // 10
};

extern Setting bEnableStoryManagerLogging;  // whether story manager events are logged
extern Setting iStoryManagerLoggingEvent;  // which story event type is logged (-1: all of them)

void SettingHandlerMap_SettingUpdated(Setting* changed);  // called after a setting changes

void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();                                     // the story event manager
void* BGSStoryEventManager_GetEventData(void* manager, uint32_t index);        // one of its event types
const char* BGSRegisteredStoryEvent_QName(void* eventType);                // an event type's name

// The number of story event types (+0x10 of the manager).
inline uint32_t StoryEventTypeCount(void* manager)
{
    return *reinterpret_cast<uint32_t*>(static_cast<char*>(manager) + 0x10);
}

// src: STRING "%s script logging for all event types." (this handler's message); named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Turns story manager script logging on for one event type (named by a prefix of its name) or for all of them, or
// off again when it is already on for what was asked.
bool Cmd_EnableStoryManagerLogging_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                           TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                           ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char typeName[512];
    typeName[0] = 0;
    Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, typeName);
    int32_t type = -1;
    if (typeName[0]) {
        for (uint32_t i = 0; type == -1; ++i) {
            if (i >= StoryEventTypeCount(BSTSingletonImplicit_BGSStoryEventManager_QInstance())) {
                if (type == -1) {
                    return false;
                }
                break;
            }
            void* eventType = BGSStoryEventManager_GetEventData(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), i);
            const size_t length = strlen(typeName);
            if (!_strnicmp(typeName, BGSRegisteredStoryEvent_QName(eventType), length)) {
                type = i;
            }
        }
    }
    if (bEnableStoryManagerLogging.value.b && (type == -1 || type == iStoryManagerLoggingEvent.value.i)) {
        bEnableStoryManagerLogging.value.b = false;
        SettingHandlerMap_SettingUpdated(&bEnableStoryManagerLogging);
    } else {
        iStoryManagerLoggingEvent.value.i = type;
        SettingHandlerMap_SettingUpdated(&iStoryManagerLoggingEvent);
        bEnableStoryManagerLogging.value.b = true;
        SettingHandlerMap_SettingUpdated(&bEnableStoryManagerLogging);
        if (type != -1) {
            void* eventType = BGSStoryEventManager_GetEventData(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), type);
            ConsoleLog* console = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            console->ConsoleLog_PrintLine("Enabled script logging for events of type %s.", BGSRegisteredStoryEvent_QName(eventType));
            return true;
        }
    }
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("%s script logging for all event types.",
                                 bEnableStoryManagerLogging.value.b ? "Enabled" : "Disabled");
    return true;
}
}   // namespace ns_Script_EnableStoryManagerLoggingFunction

// @f4 0x140529960
namespace ns_Script_PrintQuestSceneInfoFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESQuest;

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "PrintQuestSceneInfo" (short name "PrintS", help "Prints to the Quest Inf file the current state of scenes."), opcode 0x25f; this is the command's execute function,
// named the way the modding community names command handlers (Cmd_<command>_Execute).
// Reads its quest argument; this build does nothing further with it.
bool Cmd_PrintQuestSceneInfo_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                     TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                     ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESQuest* quest = NULL;
    Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &quest);
    return true;
}
}   // namespace ns_Script_PrintQuestSceneInfoFunction

// @f4 0x1405299c0
namespace ns_Script_IsInvulnerableFunction {
// Always true (a trivial override).
bool Script_IsInvulnerableFunction()
{
    return true;
}
}   // namespace ns_Script_IsInvulnerableFunction

// @f4 0x1405299d0
namespace ns_Script_ToggleHUDOverlay {
// Always true (a trivial override).
bool Script_ToggleHUDOverlay()
{
    return true;
}
}   // namespace ns_Script_ToggleHUDOverlay

// @f4 0x1405299e0
namespace ns_Script_SetHUDOverlayMode {
// Always true (a trivial override).
bool Script_SetHUDOverlayMode()
{
    return true;
}
}   // namespace ns_Script_SetHUDOverlayMode

// @f4 0x1405299f0
namespace ns_Script_ToggleWeaponOverlay {
// Always true (a trivial override).
bool Script_ToggleWeaponOverlay()
{
    return true;
}
}   // namespace ns_Script_ToggleWeaponOverlay

// @f4 0x140529a00
namespace ns_Script_ToggleAnimationOverlay {
// Always true (a trivial override).
bool Script_ToggleAnimationOverlay()
{
    return true;
}
}   // namespace ns_Script_ToggleAnimationOverlay

// @f4 0x140529a10
namespace ns_Script_ChangeAnimationArchetype {
struct SCRIPT_PARAMETER;
class ScriptLocals;

class BGSKeyword
{
public:
    unsigned char pad0[0x1a];
    unsigned char formType;
    enum KeywordType { kType7 = 7, kType15 = 15 };
    static unsigned short GetIndexForTypedKeyword(const BGSKeyword* apKeyword, KeywordType aeType);
};

class Actor;

class TESObjectREFR
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual const char* GetName() const;
    unsigned char pad8[0x12];
    unsigned char formType;
};

class Actor : public TESObjectREFR
{
};

class TESForm
{
public:
    unsigned char pad0[0x1a];
    unsigned char formType;
};

extern "C" TESForm* TESForm_GetFormByEditorID_char(const char* apEditorID);
extern "C" const char str_ChangeAnimArchetype_s_was_changed_to_ani[];
extern "C" const char str_ChangeAnimArchetype_FAILED_s_is_not_a_va[];
extern "C" const char str_ChangeAnimArchetype_FAILED_No_or_invalid[];

namespace ActorUtils
{
    bool ChangeAnimArchetype(Actor& arActor, const BGSKeyword* apKeyword);
}

class ConsoleLog
{
public:
    void PrintLine(const char* apFmt, ...);
};

extern "C" ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern "C" __declspec(thread) unsigned char Script_m_bSystemOutput;

inline BGSKeyword* AsKeyword(TESForm* apForm)
{
    if (apForm && apForm->formType == 4)
        return reinterpret_cast<BGSKeyword*>(apForm);
    return 0;
}

class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParamInfo, const char* apScriptData, unsigned int& auiOpcodeOffset, TESObjectREFR* apThisObj, TESObjectREFR* apContainingObj, Script* apScriptObj, ScriptLocals* apLocals, ...);
    // src: PC_PDB_2019 0x140529a10
    static bool ChangeAnimationArchetype(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

bool Script::ChangeAnimationArchetype(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    bool bRes = false;
    char archetype[512];
    archetype[0] = '\0';

    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, archetype))
        return false;

    Actor* actor = apRefObject ? ((apRefObject->formType == 0x41) ? static_cast<Actor*>(apRefObject) : 0) : 0;
    if (actor)
    {
        BGSKeyword* kw = 0;
        bool bValid = true;
        if (strlen(archetype) != 0)
        {
            kw = AsKeyword(TESForm_GetFormByEditorID_char(archetype));
            bValid = (BGSKeyword::GetIndexForTypedKeyword(kw, BGSKeyword::kType7) != 0xffff ||
                      BGSKeyword::GetIndexForTypedKeyword(kw, BGSKeyword::kType15) != 0xffff);
        }

        if (bValid)
        {
            bRes = ActorUtils::ChangeAnimArchetype(*actor, kw);
        }

        if (Script_m_bSystemOutput)
        {
            if (bRes)
            {
                size_t len = strlen(archetype);
                ConsoleLog* pLog = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
                pLog->PrintLine(str_ChangeAnimArchetype_s_was_changed_to_ani, actor->GetName(), len ? archetype : "NeutralAnims");
            }
            else
            {
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_ChangeAnimArchetype_FAILED_s_is_not_a_va, archetype);
            }
        }
    }
    else if (Script_m_bSystemOutput)
    {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_ChangeAnimArchetype_FAILED_No_or_invalid);
    }

    return bRes;
}
}   // namespace ns_Script_ChangeAnimationArchetype

// @f4 0x140529c20
namespace ns_Script_ChangeAnimationFlavor {
struct SCRIPT_PARAMETER;
class ScriptLocals;

class BGSKeyword
{
public:
    unsigned char pad0[0x1a];
    unsigned char formType;
    enum KeywordType { kType7 = 7, kType13 = 13, kType15 = 15 };
    static unsigned short GetIndexForTypedKeyword(const BGSKeyword* apKeyword, KeywordType aeType);
};

class Actor;

class TESObjectREFR
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual const char* GetName() const;
    unsigned char pad8[0x12];
    unsigned char formType;
};

class Actor : public TESObjectREFR
{
};

class TESForm
{
public:
    unsigned char pad0[0x1a];
    unsigned char formType;
};

extern "C" TESForm* TESForm_GetFormByEditorID_char(const char* apEditorID);
extern "C" const char str_normal_i_e_no_flavor[];   // "normal (i.e. no flavor)"
extern "C" const char str_ChangeAnimFlavor_s_was_changed_to_s[];   // "ChangeAnimFlavor: %s was changed to %s."
extern "C" const char str_ChangeAnimFlavor_FAILED_s_is_not_a_valid[];
extern "C" const char str_ChangeAnimFlavor_FAILED_No_or_invalid_ac[];

namespace ActorUtils
{
    bool ChangeAnimFlavor(Actor& arActor, const BGSKeyword* apKeyword);
}

class ConsoleLog
{
public:
    void PrintLine(const char* apFmt, ...);
};

extern "C" ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern "C" __declspec(thread) unsigned char Script_m_bSystemOutput;

inline BGSKeyword* AsKeyword(TESForm* apForm)
{
    if (apForm && apForm->formType == 4)
        return reinterpret_cast<BGSKeyword*>(apForm);
    return 0;
}

class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParamInfo, const char* apScriptData, unsigned int& auiOpcodeOffset, TESObjectREFR* apThisObj, TESObjectREFR* apContainingObj, Script* apScriptObj, ScriptLocals* apLocals, ...);
    // src: PC_PDB_2019 0x140529c20
    static bool ChangeAnimationFlavor(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

bool Script::ChangeAnimationFlavor(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    bool bRes = false;
    char archetype[512];
    archetype[0] = '\0';

    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, archetype))
        return false;

    Actor* actor = apRefObject ? ((apRefObject->formType == 0x41) ? static_cast<Actor*>(apRefObject) : 0) : 0;
    if (actor)
    {
        BGSKeyword* kw = 0;
        bool bValid = true;
        if (strlen(archetype) != 0)
        {
            kw = AsKeyword(TESForm_GetFormByEditorID_char(archetype));
            bValid = BGSKeyword::GetIndexForTypedKeyword(kw, BGSKeyword::kType13) != 0xffff;
        }

        if (bValid)
        {
            bRes = ActorUtils::ChangeAnimFlavor(*actor, kw);
        }

        if (Script_m_bSystemOutput)
        {
            if (bRes)
            {
                size_t len = strlen(archetype);
                ConsoleLog* pLog = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
                pLog->PrintLine(str_ChangeAnimFlavor_s_was_changed_to_s, actor->GetName(), len ? archetype : str_normal_i_e_no_flavor);
            }
            else
            {
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_ChangeAnimFlavor_FAILED_s_is_not_a_valid, archetype);
            }
        }
    }
    else if (Script_m_bSystemOutput)
    {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_ChangeAnimFlavor_FAILED_No_or_invalid_ac);
    }

    return bRes;
}
}   // namespace ns_Script_ChangeAnimationFlavor

// @f4 0x140529e20
namespace ns_Script_SetAngryWithPlayerFunction {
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

// A form's id (+0x14).
inline uint32_t FormIDOf(const void* form)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const char*>(form) + 0x14);
}

// The reference as an actor (form type 0x41), or NULL.
inline Actor* AsActor(TESObjectREFR* ref)
{
    return reinterpret_cast<const uint8_t*>(ref)[0x1A] == 0x41 ? reinterpret_cast<Actor*>(ref) : NULL;
}

void Actor_SetAngryAtPlayer(Actor* actor, bool angry);  // makes the actor angry (or not) at the player

// src: STRING "%s (%08X) is now %s at the player" (this handler's message); named the way the modding community names
// command handlers (Cmd_<command>_Execute).
// Makes the calling actor angry (non-zero) or not angry at the player and, when the console echoes, says so.
bool Cmd_SetAngryWithPlayer_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                    TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                    ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t angry = 0;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &angry)) {
        return false;
    }
    Actor* actor = AsActor(refObject);
    if (actor) {
        Actor_SetAngryAtPlayer(actor, angry != 0);
        if (Script_m_bSystemOutput) {
            ConsoleLog* console = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            const uint32_t formID = FormIDOf(actor);
            const char* state = angry ? "angry" : "not angry";
            console->ConsoleLog_PrintLine("%s (%08X) is now %s at the player",
                                   reinterpret_cast<TESFormVirtuals58*>(actor)->GetFormEditorID(), formID, state);
        }
    }
    return true;
}
}   // namespace ns_Script_SetAngryWithPlayerFunction

// @f4 0x140529f30
namespace ns_Script_ForceRepathFunction {
// src: PC_PDB_2019 TESForm (the members this function reads)
class TESForm {
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual const char* Unk1d0();

    uint32_t GetFormID() const { return iFormID; }

    void* sourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class Actor;

// src: PC_PDB_2019 TESObjectREFR
class TESObjectREFR : public TESForm {
public:
    Actor* AsActor();
};

// src: PC_PDB_2019 Actor
class Actor : public TESObjectREFR {
public:
    // IsPathing.  src: PC_PDB_2019 0x140daf800
    bool IsPathing() const;
    void ForceRepath();
};

inline Actor* TESObjectREFR::AsActor()
{
    return cFormType == 0x41 ? static_cast<Actor*>(this) : nullptr;
}

// The console's text log.  src: f4decomp_symbols.json (ConsoleLog::PrintLine)
class ConsoleLog {
public:
    static ConsoleLog* GetSingleton();
    void PrintLine(const char* apFormat, ...);
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

inline ConsoleLog* ConsoleLog::GetSingleton()
{
    return BSTSingletonSDMBase_pinstanceS_ConsoleLog;
}

// Whether script and condition functions print their results to the console (per thread).
extern __declspec(thread) bool Script_m_bSystemOutput;

struct SCRIPT_PARAMETER;
class ScriptLocals;

// A script.  src: PC_PDB_2019 Script
class Script {
public:
    static bool ForceRepathFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset);
};

// src: PC_PDB_2019 0x140529f30
bool Script::ForceRepathFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    Actor* pActor = apRefObject->AsActor();
    if (pActor && pActor->IsPathing()) {
        pActor->ForceRepath();
        if (Script_m_bSystemOutput) {
            ConsoleLog::GetSingleton()->PrintLine("%s (%08X) has been forced to repath", pActor->Unk1d0(), pActor->GetFormID());
        }
    } else if (Script_m_bSystemOutput) {
        ConsoleLog::GetSingleton()->PrintLine("%s (%08X) is not pathing", apRefObject->Unk1d0(), apRefObject->GetFormID());
    }
    return true;
}
}   // namespace ns_Script_ForceRepathFunction

// @f4 0x14052a020
namespace ns_Script_ForcePathFailureFunction {
struct SCRIPT_PARAMETER;
class ScriptLocals;

class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...);
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern __declspec(thread) bool Script_m_bSystemOutput;
extern char IMovementSetGoal_TypeString;

class IMovementInterface
{
public:
    virtual ~IMovementInterface();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void ForceFail();
};

class MovementControllerNPC
{
public:
    virtual ~MovementControllerNPC();
    virtual void v08();
    virtual void v10();
    virtual IMovementInterface* QueryInterface(const void* id);
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class P> class BSTSmartPointer
{
public:
    T* operator->() const { return pObj; }
    T* pObj;
};

class Actor;

class TESObjectREFR
{
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003();
    virtual void v004(); virtual void v005(); virtual void v006(); virtual void v007();
    virtual void v008(); virtual void v009(); virtual void v00a(); virtual void v00b();
    virtual void v00c(); virtual void v00d(); virtual void v00e(); virtual void v00f();
    virtual void v010(); virtual void v011(); virtual void v012(); virtual void v013();
    virtual void v014(); virtual void v015(); virtual void v016(); virtual void v017();
    virtual void v018(); virtual void v019(); virtual void v01a(); virtual void v01b();
    virtual void v01c(); virtual void v01d(); virtual void v01e(); virtual void v01f();
    virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023();
    virtual void v024(); virtual void v025(); virtual void v026(); virtual void v027();
    virtual void v028(); virtual void v029(); virtual void v02a(); virtual void v02b();
    virtual void v02c(); virtual void v02d(); virtual void v02e(); virtual void v02f();
    virtual void v030(); virtual void v031(); virtual void v032(); virtual void v033();
    virtual void v034(); virtual void v035(); virtual void v036(); virtual void v037();
    virtual void v038(); virtual void v039();
    virtual const char* GetDisplayFullName();

    unsigned char pad08[0xc];
    unsigned int formID;
    unsigned char pad18[2];
    unsigned char formType;

    Actor* IsActor() { return formType == 0x41 ? (Actor*)this : 0; }
};

class Actor : public TESObjectREFR
{
public:
    const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& QMovementControllerNPC() const;
    bool IsPathing();
};

class Script
{
public:
    static bool ForcePathFailureFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

// src: PC_PDB_2019 0x14052a020
bool Script::ForcePathFailureFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    Actor* pActor = apRefObject->IsActor();
    if (pActor)
    {
        IMovementInterface* pPath = pActor->QMovementControllerNPC()->QueryInterface(&IMovementSetGoal_TypeString);
        if (pActor->IsPathing() && pPath)
        {
            pPath->ForceFail();
            if (Script_m_bSystemOutput)
                { unsigned int id = pActor->formID; ConsoleLog* pLog = BSTSingletonSDMBase_pinstanceS_ConsoleLog; pLog->PrintLine("Forcing %s (%08X)'s current path to fail", pActor->GetDisplayFullName(), id); }
            return true;
        }
    }
    if (Script_m_bSystemOutput)
        { unsigned int id = apRefObject->formID; ConsoleLog* pLog = BSTSingletonSDMBase_pinstanceS_ConsoleLog; pLog->PrintLine("%s (%08X) is not pathing", apRefObject->GetDisplayFullName(), id); }
    return true;
}
}   // namespace ns_Script_ForcePathFailureFunction

// @f4 0x14052a130
namespace ns_Script_DumpFormListFunction {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void* vf58();
    uint8_t pad8[0xc];
    int m14; // +0x14
    uint8_t pad18[0x20];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x10];
    int m10; // +0x10
};

struct StackObj48
{
    Object* m0; // +0x0
};

extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
int BGSListForm_QSizeOfArray(void*);
unsigned char Script_ParseParameters(void*, void*, void*, void*, void*, void*, void*, void*);
void* BGSListForm_ForEachIDAndItemInList_lambda_b95d244f(void*, void*);
void* ConsoleLog_PrintLine(void*, const char*, void*, int, int, int);

bool Script_DumpFormListFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset)
{
    StackObj48 tmp;
    unsigned char tmp2[4];
    tmp.m0 = 0;
    unsigned char result = Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &tmp);
    if (result == 0)
    {
        return 0;
    }
    int value9 = 0;
    if (tmp.m0 != 0)
    {
        int value2 = 0;
        if (tmp.m0->m38 != 0)
        {
            value2 = tmp.m0->m38->m10;
        }
        int value3 = tmp.m0->m14;
        void* value4 = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
        int result2 = BGSListForm_QSizeOfArray(tmp.m0);
        void* result3 = tmp.m0->vf58();
        ConsoleLog_PrintLine(value4, "FormList '%s' (%08X) contains %u forms and %u temp forms:", result3, value3, result2, value2);
        BGSListForm_ForEachIDAndItemInList_lambda_b95d244f(tmp.m0, tmp2);
        value9 = value2;
    }
    return true;
}
}   // namespace ns_Script_DumpFormListFunction

// @f4 0x14052a210
namespace ns_Script_TraceAnimationEventsFunction {
// src: PC_PDB_2019 TESForm (the members this function reads)
class TESForm {
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual const char* Unk1d0();

    uint32_t GetFormID() const { return iFormID; }

    void* sourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class Actor;

// src: PC_PDB_2019 TESObjectREFR
class TESObjectREFR : public TESForm {
public:
    Actor* AsActor();
};

// src: PC_PDB_2019 Actor
class Actor : public TESObjectREFR {
};

inline Actor* TESObjectREFR::AsActor()
{
    return cFormType == 0x41 ? static_cast<Actor*>(this) : nullptr;
}

// src: f4decomp_symbols.json (ActorMediator::SetEventTraceActorID)
class ActorMediator {
public:
    static void SetEventTraceActorID(uint32_t auiFormID);
};

// The console's text log.  src: f4decomp_symbols.json (ConsoleLog::PrintLine)
class ConsoleLog {
public:
    static ConsoleLog* GetSingleton();
    void PrintLine(const char* apFormat, ...);
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

inline ConsoleLog* ConsoleLog::GetSingleton()
{
    return BSTSingletonSDMBase_pinstanceS_ConsoleLog;
}

// Whether script and condition functions print their results to the console (per thread).
extern __declspec(thread) bool Script_m_bSystemOutput;

struct SCRIPT_PARAMETER;
class ScriptLocals;

// A script.  src: PC_PDB_2019 Script
class Script {
public:
    static bool TraceAnimationEventsFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset);
};

// src: PC_PDB_2019 0x14052a210
bool Script::TraceAnimationEventsFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    Actor* pActor = apRefObject->AsActor();
    if (pActor) {
        ActorMediator::SetEventTraceActorID(pActor->iFormID);
        if (Script_m_bSystemOutput) {
            ConsoleLog::GetSingleton()->PrintLine("Tracing animation events for %s (%08X)", pActor->Unk1d0(), pActor->GetFormID());
        }
    }
    return true;
}
}   // namespace ns_Script_TraceAnimationEventsFunction

// @f4 0x14052a2a0
namespace ns_Script_ShowModsFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "ShowMods" (short name "mods", help "Show all property mods on an object"), opcode 0x286; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Reads its optional name argument; this build does nothing further with it.
bool Cmd_ShowMods_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                          TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                          uint32_t& offset)
{
    char name[512];
    name[0] = '\0';
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, name)) {
        return false;
    }
    return true;
}
}   // namespace ns_Script_ShowModsFunction

// @f4 0x14052a520
namespace ns_Script_ResetInputEnableLayer {
struct ScriptParameter;
struct ObjectReference;
struct Script;
struct ScriptEventList;
struct InputLayerManager;
struct Console;
struct MemoryManager;

struct InputLayer
{
    int32_t id;
};

extern InputLayerManager* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern Console* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

bool Script_ParseParameters(const ScriptParameter* parameters, const uint8_t* bytecode,
    uint32_t* offset, ObjectReference* subject, ObjectReference* owner, Script* script,
    ScriptEventList* events, ...);
bool BSInputEnableManager_GetLayer(InputLayerManager* manager, int32_t id, InputLayer** layer);
void BSInputEnableManager_ResetLayer(InputLayerManager* manager, int32_t id);
uint32_t BSInputEnableLayer_DecRef(InputLayer* layer);
void ConsoleLog_PrintLine(Console* console, const char* format, ...);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

bool Script_ResetInputEnableLayer(const ScriptParameter* parameters, const uint8_t* bytecode,
    ObjectReference* subject, ObjectReference* owner, Script* script,
    ScriptEventList* events, float* result, uint32_t* offset)
{
    int32_t layerId = 0;
    if (!Script_ParseParameters(parameters, bytecode, offset, subject, owner, script, events, &layerId))
    {
        return false;
    }

    InputLayer* layer = 0;
    if (layerId >= 0 && BSInputEnableManager_GetLayer(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, layerId, &layer) && layer)
    {
        BSInputEnableManager_ResetLayer(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, layer->id);
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "Layer ID %d has been successfully reset", layerId);
    }
    else
    {
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "Layer ID %d is invalid or not in use", layerId);
    }

    InputLayer* acquiredLayer = layer;
    if (acquiredLayer && BSInputEnableLayer_DecRef(acquiredLayer) == 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, acquiredLayer, false);
    }
    return true;
}
}   // namespace ns_Script_ResetInputEnableLayer

// @f4 0x14052a630
namespace ns_Script_AttachModFunction {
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

class TESForm;
class PlayerCharacter;
class ExtraDataList;
class BSExtraData;

extern PlayerCharacter* pPlayer_2;  // the player

BSExtraData* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type);                // finds extra data of a type
void ExtraDataList_RemoveExtra_BSExtraData(ExtraDataList* list, BSExtraData* extra, bool unk);        // removes extra data
void BGSObjectInstanceExtra_AttachModToReference(TESObjectREFR* ref, TESForm* mod, uint32_t attachIndex, uint32_t level);  // attaches an object mod

// src: STRING "AttachMod" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Attaches an object mod (form type 0x90) to the calling reference, or to the player when there is none. An attach
// index above 255 is reset to 1; -1 first removes the reference's object instance data (extra data type 0x35).
bool Cmd_AttachMod_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                           TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                           ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t level = 1;
    TESForm* mod = NULL;
    uint32_t attachIndex = 0;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &mod,
                       &attachIndex, &level)) {
        return false;
    }
    TESObjectREFR* ref = refObject;
    if (!ref) {
        ref = reinterpret_cast<TESObjectREFR*>(pPlayer_2);
    }
    if (ref && *reinterpret_cast<void**>(reinterpret_cast<char*>(ref) + 0xE0) && mod) {
        ExtraDataList* extraList = *reinterpret_cast<ExtraDataList**>(reinterpret_cast<char*>(ref) + 0x100);
        BSExtraData* instanceData = ExtraDataList_GetExtraData(extraList, 0x35);
        TESForm* objectMod = mod;
        if (reinterpret_cast<const uint8_t*>(objectMod)[0x1A] == 0x90) {
            if (attachIndex > 0xFF) {
                if (attachIndex == 0xFFFFFFFF) {
                    if (instanceData) {
                        ExtraDataList_RemoveExtra_BSExtraData(*reinterpret_cast<ExtraDataList**>(reinterpret_cast<char*>(ref) + 0x100), instanceData, true);
                    }
                } else {
                    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Invalid attach index, defaulting to 1");
                }
                attachIndex = 1;
            }
            BGSObjectInstanceExtra_AttachModToReference(ref, objectMod, attachIndex, level);
        } else {
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Parameter must be object mod type");
        }
    }
    return true;
}
}   // namespace ns_Script_AttachModFunction

// @f4 0x14052a780
namespace ns_Script_RemoveModFunction {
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

class TESForm;
class PlayerCharacter;
class ExtraDataList;
class BSExtraData;
class Actor;
class TES;
class TESObjectCELL;
class NiAVObject;

extern PlayerCharacter* pPlayer_2;  // the player
extern TES* tes_2;              // the world/cell manager
extern void* BSTSingletonSDMBase_pinstanceS_ModelLoader;             // the manager that resets references

// The reference class's virtual functions up to slot 140 (vtable offset 0x460); the earlier slots are not used here.
class TESObjectREFRVirtuals140 {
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
    virtual NiAVObject* Get3D();  // 140
};

// The reference class's virtual functions up to slot 119 (vtable offset 0x3B8); the earlier slots are not used here.
class TESObjectREFRVirtuals119 {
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
    virtual void HandleChange(uint32_t change);  // 119
};

// The reference class's virtual functions up to slot 136 (vtable offset 0x440); the earlier slots are not used here.
class TESObjectREFRVirtuals136 {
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
    virtual void Reset3D(void* unk1, bool unk2);  // 136
};

// The reference as an actor (form type 0x41), or NULL.
inline Actor* AsActor(TESObjectREFR* ref)
{
    return reinterpret_cast<const uint8_t*>(ref)[0x1A] == 0x41 ? reinterpret_cast<Actor*>(ref) : NULL;
}

BSExtraData* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type);                // finds extra data of a type
void BGSObjectInstanceExtra_RemoveMod(BSExtraData* instanceData, TESForm* mod, uint8_t unk);      // removes an object mod from instance data
void ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, uint8_t type);                         // removes extra data of a type
void ExtraDataList_CreateInstanceData(ExtraDataList* list, void* baseObject, bool unk);           // rebuilds the instance data
bool TES_IsCellLoaded(TES* tes, TESObjectCELL* cell, bool unk);                   // whether the cell is loaded
bool ModelLoader_IsReferenceQueued(void* manager, TESObjectREFR* ref);                         // whether the reference is queued already
uint32_t TES_GetCellPriority(TES* tes, TESObjectCELL* cell, bool unk);               // the cell's load priority
void ModelLoader_QueueReference(void* manager, TESObjectREFR* ref, uint32_t unk1, uint32_t unk2);  // queues the reference for a reset

// The extra data list of a reference (+0x100).
inline ExtraDataList* ExtraListOf(TESObjectREFR* ref)
{
    return *reinterpret_cast<ExtraDataList**>(reinterpret_cast<char*>(ref) + 0x100);
}

// src: STRING "RemoveMod" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Removes an object mod (form type 0x90) from the calling reference (or the player) and refreshes it: actors are
// told about the change, other references get their 3D reset and, when loaded without 3D, are queued for a reset.
bool Cmd_RemoveMod_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                           TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                           ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* mod = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &mod)) {
        return false;
    }
    if (!refObject) {
        refObject = reinterpret_cast<TESObjectREFR*>(pPlayer_2);
        if (!refObject) {
            return true;
        }
    }
    {
        void* baseObject = *reinterpret_cast<void**>(reinterpret_cast<char*>(refObject) + 0xE0);
        if (baseObject && mod) {
            BSExtraData* instanceData = ExtraDataList_GetExtraData(ExtraListOf(refObject), 0x35);
            if (instanceData && reinterpret_cast<const uint8_t*>(mod)[0x1A] == 0x90) {
                BGSObjectInstanceExtra_RemoveMod(instanceData, mod, 0xFF);
                ExtraDataList_RemoveExtra_uchar(ExtraListOf(refObject), 0xBA);
                ExtraDataList_CreateInstanceData(ExtraListOf(refObject), baseObject, true);
                if (AsActor(refObject)) {
                    reinterpret_cast<TESObjectREFRVirtuals119*>(refObject)->HandleChange(0x37);
                    return true;
                }
                reinterpret_cast<TESObjectREFRVirtuals136*>(refObject)->Reset3D(NULL, true);
                *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(refObject) + 0x10) |= 0x8000000;
                TESObjectCELL* cell = *reinterpret_cast<TESObjectCELL**>(reinterpret_cast<char*>(refObject) + 0xB8);
                if (cell && TES_IsCellLoaded(tes_2, cell, false) &&
                    !reinterpret_cast<TESObjectREFRVirtuals140*>(refObject)->Get3D() && !ModelLoader_IsReferenceQueued(BSTSingletonSDMBase_pinstanceS_ModelLoader, refObject)) {
                    void* resetManager = BSTSingletonSDMBase_pinstanceS_ModelLoader;
                    ModelLoader_QueueReference(resetManager, refObject,
                                  TES_GetCellPriority(tes_2, *reinterpret_cast<TESObjectCELL**>(reinterpret_cast<char*>(refObject) + 0xB8), false), 0);
                    return true;
                }
            } else {
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Parameter must be object mod type");
            }
        }
    }
    return true;
}
}   // namespace ns_Script_RemoveModFunction

// @f4 0x14052a960
namespace ns_Script_SpawnTemplatedObjectFunction {
// Always true (a trivial override).
bool Script_SpawnTemplatedObjectFunction()
{
    return true;
}
}   // namespace ns_Script_SpawnTemplatedObjectFunction

// @f4 0x14052a970
namespace ns_Script_SetOutfit {
struct ScriptOutfitForm {
    char pad00[0x1a];
    uint8_t formType;
};

struct ScriptOutfitNPC {
    char pad000[0x2b0];
    ScriptOutfitForm* defaultOutfit;
};

struct ScriptOutfitActor {
    char pad000[0x10];
    uint32_t formFlags;
    char pad014[0x6];
    uint8_t formType;
    char pad01b[0xe0 - 0x1b];
    ScriptOutfitNPC* baseNPC;
    char pad0e8[0x300 - 0xe8];
    void* inventoryList;

    bool IsDisabled() const { return ((formFlags >> 11) & 1) != 0; }
};

bool Script_ParseParameters(void* paramInfo, void* scriptData, uint32_t* opcodeOffset, ScriptOutfitActor* thisObj,
                   void* containingObj, void* scriptObj, void* locals, ScriptOutfitForm** outfit);
void TESObjectREFR_RemoveOutfitItems(ScriptOutfitActor* actor, ScriptOutfitForm* outfit);
void TESNPC_SetDefaultOutfit(ScriptOutfitNPC* npc, ScriptOutfitForm* outfit);
void TESObjectREFR_InitInventoryIfRequired(ScriptOutfitActor* actor, int arg);
void TESObjectREFR_AddWornOutfit(ScriptOutfitActor* actor, ScriptOutfitForm* outfit, bool equip);
void AIProcess_Set3DUpdateFlag(void* inventory, int flags);
void Actor_Reset3D(ScriptOutfitActor* actor, int arg0, int arg1, bool arg2, int arg3);

// src: STRING "SetOutfit" (console command table entry, "Change the default outfit for the actor")
bool SetOutfit_Execute(void* paramInfo, void* scriptData, ScriptOutfitActor* thisObj, void* containingObj, void* scriptObj,
                       void* locals, float* result, uint32_t* opcodeOffset)
{
    ScriptOutfitForm* outfit = 0;
    if (!Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &outfit))
        return false;
    ScriptOutfitForm* newOutfit = outfit;
    ScriptOutfitActor* actor = thisObj->formType == 0x41 ? thisObj : 0;
    if (newOutfit && newOutfit->formType == 0x80 && actor) {
        ScriptOutfitNPC* npc = actor->baseNPC;
        TESObjectREFR_RemoveOutfitItems(actor, npc->defaultOutfit);
        TESNPC_SetDefaultOutfit(npc, newOutfit);
        TESObjectREFR_InitInventoryIfRequired(actor, 0);
        if (!actor->IsDisabled()) {
            TESObjectREFR_AddWornOutfit(actor, newOutfit, true);
            AIProcess_Set3DUpdateFlag(actor->inventoryList, 0x20);
            Actor_Reset3D(actor, 0, 0, true, 0);
        }
    }
    return true;
}
}   // namespace ns_Script_SetOutfit

// @f4 0x14052aa80
namespace ns_Script_PassTime {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class PlayerCharacter {
public:
    void PassTime(int32_t hours, bool unk);  // passes game time for the player
};

extern PlayerCharacter* pPlayer_2;  // the player


// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "PassTime", opcode 0x295; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Passes the given number of hours; zero or negative values do nothing.
bool Cmd_PassTime_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                          TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                          uint32_t& offset)
{
    int32_t hours = 0;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &hours)) {
        return false;
    }
    if (hours > 0) {
        pPlayer_2->PassTime(hours, false);
    }
    return true;
}
}   // namespace ns_Script_PassTime

// @f4 0x14052ab00
namespace ns_Script_LinkLocations {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class BGSKeyword;

class BGSLocation {
public:
    void AddLocationLink(BGSLocation* other, BGSKeyword* keyword);  // links two locations under a keyword
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "LinkLocations", opcode 0x296; this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Links the two given locations under the given keyword.
bool Cmd_LinkLocations_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                               TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                               ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    BGSLocation* first = NULL;
    BGSLocation* second = NULL;
    BGSKeyword* keyword = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first, &second, &keyword)) {
        return false;
    }
    if (first && second && keyword) {
        first->AddLocationLink(second, keyword);
    }
    return true;
}
}   // namespace ns_Script_LinkLocations

// @f4 0x14052aba0
namespace ns_Script_ShowLinkedLocations {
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

class TESForm;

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

// A form's id (+0x14).
inline uint32_t FormIDOf(const void* form)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const char*>(form) + 0x14);
}

// A scrap-heap array of forms, filled in below (laid out as the engine's scrap arrays are).
struct ScrapFormArray {
    void* heap;          // 00
    TESForm** data;      // 08
    uint32_t capacity;   // 10
    uint32_t pad14;      // 14
    uint32_t size;       // 18
};

void BSTArrayBase_ctor(uint32_t* size);         // constructs the array base (its size)
void BSScrapArrayAllocator_Deallocate(ScrapFormArray* array);  // frees the array storage
void BSTArrayBase_dtor(uint32_t* size);         // destroys the array base
void BGSLocation_CollectLinkedLocations(TESForm* location, TESForm* keyword, ScrapFormArray* linked);  // collects the linked locations

// src: STRING "ShowLinkedLocations" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Lists the locations linked to a location under a keyword.
bool Cmd_ShowLinkedLocations_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                     TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                     ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* location = NULL;
    TESForm* keyword = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &location,
                       &keyword)) {
        return false;
    }
    if (location && keyword) {
        ScrapFormArray linked;
        linked.heap = NULL;
        linked.data = NULL;
        linked.capacity = 0;
        BSTArrayBase_ctor(&linked.size);
        BGSLocation_CollectLinkedLocations(location, keyword, &linked);
        const uint32_t locationID = FormIDOf(location);
        ConsoleLog* console = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
        console->ConsoleLog_PrintLine("%s (%08X) under %s:", reinterpret_cast<TESFormVirtuals58*>(location)->GetFormEditorID(),
                               locationID, reinterpret_cast<TESFormVirtuals58*>(keyword)->GetFormEditorID());
        if (linked.size) {
            for (TESForm** it = linked.data, **end = linked.data + linked.size; it != end; ++it) {
                ConsoleLog* console = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
                console->ConsoleLog_PrintLine("-%s (%08X)", reinterpret_cast<TESFormVirtuals58*>(*it)->GetFormEditorID(), FormIDOf(*it));
            }
        } else {
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("NONE");
        }
        if (linked.data) {
            BSScrapArrayAllocator_Deallocate(&linked);
            linked.size = 0;
        }
        BSTArrayBase_dtor(&linked.size);
    }
    return true;
}
}   // namespace ns_Script_ShowLinkedLocations

// @f4 0x14052ad70
namespace ns_Script_SetLinkedRef {
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class BGSKeyword;

class TESObjectREFR {
public:
    void SetLinkedRef(TESObjectREFR* target, BGSKeyword* keyword);  // sets the linked reference for a keyword
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetLinkedRef" (reference function), opcode 0x298; this is the command's execute function, named the
// way the modding community
// names command handlers (Cmd_<command>_Execute).
// Links the calling reference to the target reference under the optional keyword.
bool Cmd_SetLinkedRef_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                              TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                              ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESObjectREFR* target = NULL;
    BGSKeyword* keyword = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &target, &keyword)) {
        return false;
    }
    if (refObject) {
        refObject->SetLinkedRef(target, keyword);
    }
    return true;
}
}   // namespace ns_Script_SetLinkedRef

// @f4 0x14052adf0
#pragma push_macro("VF1")
#pragma push_macro("VF10")
namespace ns_Script_ResetContainer {
class ScriptLocals;
struct SCRIPT_PARAMETER;

enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_DEFAULT = 2 };

class TESObjectCELL;

class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned formFlags;
  unsigned formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
};

#define VF1(n) virtual void vf##n();
#define VF10(n) VF1(n##0) VF1(n##1) VF1(n##2) VF1(n##3) VF1(n##4) VF1(n##5) VF1(n##6) VF1(n##7) VF1(n##8) VF1(n##9)

class TESObjectREFR : public TESForm {
public:
  VF1(1) VF1(2) VF1(3) VF1(4) VF1(5) VF1(6) VF1(7) VF1(8) VF1(9)
  VF10(1) VF10(2) VF10(3) VF10(4) VF10(5) VF10(6) VF10(7) VF10(8) VF10(9) VF10(10)
  VF10(11) VF10(12) VF10(13) VF10(14) VF10(15) VF10(16)
  VF1(170) VF1(171) VF1(172) VF1(173) VF1(174) VF1(175) VF1(176)
  virtual void ResetInventory(bool abLeveledOnly);
  char refrData[0xb8 - 0x20];
  TESObjectCELL *pParentCell;
};

class Actor : public TESObjectREFR {};

struct ResetContainerFunctor {};

class TESObjectCELL {
public:
  char cellData[0x44];
  unsigned char cCellState;
  bool IsAttached() const { return cCellState == 8; }
  int ForEachReference(ResetContainerFunctor &arFunctor);
};

struct GridCell {
  TESObjectCELL *pCell;
};

class GridCellArray {
public:
  char gridData[0x10];
  unsigned uiDimension;
  GridCell *Get(unsigned aiX, unsigned aiY) const;
};

class TES {
public:
  char tesData[0x18];
  GridCellArray *pGridCellArray;
  char moreData[0x58 - 0x20];
  TESObjectCELL *pInteriorCell;
  TESObjectCELL *GetSkyCell() const;
  bool IsCellLoaded(TESObjectCELL *apCell, bool abIgnorebuffered);
  template <class F> __forceinline void ForEachCell(F &arFunctor) {
    if (pInteriorCell) {
      pInteriorCell->ForEachReference(arFunctor);
    } else {
      GridCellArray *pGrid = pGridCellArray;
      int eResult = 1;
      for (unsigned x = 0; x < pGrid->uiDimension && eResult == 1; ++x) {
        for (unsigned y = 0; y < pGrid->uiDimension && eResult == 1; ++y) {
          TESObjectCELL *pCell = pGrid->Get(x, y)->pCell;
          if (pCell && pCell->IsAttached())
            eResult = pCell->ForEachReference(arFunctor);
        }
      }
      if (eResult == 1) {
        TESObjectCELL *pSkyCell = GetSkyCell();
        if (pSkyCell && pSkyCell->IsAttached())
          pSkyCell->ForEachReference(arFunctor);
      }
    }
  }
};

class ModelLoader {
public:
  void QueueReference(TESObjectREFR *apRef, IO_TASK_PRIORITY aePriority, bool abAllowQueueReferenceQueuing);
};

extern TES *tes_2;
extern ModelLoader *BSTSingletonSDMBase_pinstanceS_ModelLoader;

class Script {
public:
  static bool ParseParameters(const SCRIPT_PARAMETER *, const char *, unsigned int &, TESObjectREFR *,
                              TESObjectREFR *, Script *, ScriptLocals *, ...);
  static bool ResetContainer(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                             TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                             ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
};

// src: PC_PDB_2019 0x14052adf0
bool Script::ResetContainer(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                            TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                            ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
  ResetContainerFunctor resetfunc;
  int iall = 0;
  if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript,
                       apScriptLocals, &iall))
    return false;
  if (iall == 1) {
    tes_2->ForEachCell(resetfunc);
  } else if (apRefObject) {
    apRefObject->ResetInventory(false);
    Actor *pActor = apRefObject->formType == 0x41 ? static_cast<Actor *>(apRefObject) : 0;
    if (pActor && tes_2->IsCellLoaded(apRefObject->pParentCell, false))
      BSTSingletonSDMBase_pinstanceS_ModelLoader->QueueReference(apRefObject, IO_TASK_PRIORITY_DEFAULT, false);
  }
  return true;
}
}   // namespace ns_Script_ResetContainer
#pragma pop_macro("VF1")
#pragma pop_macro("VF10")

// @f4 0x14052af90
namespace ns_Script_SetDebugScene {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class BGSScene;

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetSceneForDebug", opcode 0x29a; this is the command's execute function,
// named the way the modding community names command handlers (Cmd_<command>_Execute).
// Reads its scene argument; this build does nothing further with it.
bool Cmd_SetSceneForDebug_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                  TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                  ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    BGSScene* scene = NULL;
    Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &scene);
    return true;
}
}   // namespace ns_Script_SetDebugScene

// @f4 0x14052aff0
namespace ns_Script_PreloadExterior {
struct SCRIPT_PARAMETER;
class ScriptLocals;
class TESWorldSpace;


class DoorTeleportData
{
public:
    const NiPoint3& GetTeleportPosition();
    TESWorldSpace* GetTeleportWorldSpace();
};

struct OBJ_REFR
{
    NiPoint3 angle;
    float fAnglePad;
    NiPoint3 location;
    float fLocationPad;
    void* pObjectReference;
};

class TESObjectREFR
{
public:
    DoorTeleportData* GetTeleport() const;
    TESWorldSpace* GetWorldspace();

    char pad0[0xc0];
    OBJ_REFR data;
};

class TES
{
public:
    void PreloadWorld(TESWorldSpace* pWorld, int iX, int iY, bool bImmediate);
};

extern TES* tes_2;

class Script
{
public:
    static bool PreloadExterior(SCRIPT_PARAMETER const* apParameters, char const* apCompiledParams,
                                TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

inline int GetCellCoord(float fValue)
{
    float fWhole = (float)(int)fValue;
    return (int)(fValue - fWhole >= 0.0f ? fWhole : fWhole - 1.0f) >> 12;
}

bool Script::PreloadExterior(SCRIPT_PARAMETER const* apParameters, char const* apCompiledParams,
                             TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                             ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    if (apRefObject)
    {
        TESWorldSpace* pWorld;
        int iX;
        int iY;
        DoorTeleportData* pTeleport = apRefObject->GetTeleport();
        if (pTeleport && (pWorld = pTeleport->GetTeleportWorldSpace()) != 0)
        {
            iX = GetCellCoord(pTeleport->GetTeleportPosition().x);
            iY = GetCellCoord(pTeleport->GetTeleportPosition().y);
        }
        else
        {
            pWorld = apRefObject->GetWorldspace();
            iX = GetCellCoord(apRefObject->data.location.x);
            iY = GetCellCoord(apRefObject->data.location.y);
        }
        if (pWorld)
            tes_2->PreloadWorld(pWorld, iX, iY, false);
    }
    return true;
}
}   // namespace ns_Script_PreloadExterior

// @f4 0x14052b140
namespace ns_Script_TestPathFunction {
// Always true (a trivial override).
bool Script_TestPathFunction()
{
    return true;
}
}   // namespace ns_Script_TestPathFunction

// @f4 0x14052b150
namespace ns_Script_ToggleMTRFunction {
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern const char str_Multi_threaded_Rendering_is_OFF[];
void ConsoleLog_PrintLine(void*, const char*);

bool Script_ToggleMTRFunction()
{
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Multi_threaded_Rendering_is_OFF);
    return true;
}
}   // namespace ns_Script_ToggleMTRFunction

// @f4 0x14052b180
namespace ns_Script_DynamicResolution {
struct ScriptParameter;
struct Script;
struct ScriptLocals;
class TESObjectREFR;
struct Console;
bool Script_ParseParameters(const ScriptParameter*, const uint8_t*, uint32_t*, TESObjectREFR*,
                   TESObjectREFR*, Script*, ScriptLocals*, ...);
void ConsoleLog_PrintLine(Console*, const char* format, ...);
extern Console* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern const char str_empty[];
extern float BSGraphics_gRenderTargetManager_fDynamicWidthRatio, BSGraphics_gRenderTargetManager_fDynamicHeightRatio, BSGraphics_gRenderTargetManager_fLowestWidthRatio, BSGraphics_gRenderTargetManager_fLowestHeightRatio;
extern float BSGraphics_gRenderTargetManager_fRatioIncreasePerSeconds, BSGraphics_gRenderTargetManager_fRatioDecreasePerSeconds, BSGraphics_gRenderTargetManager_fMovementDelta;
extern bool BSGraphics_gRenderTargetManager_bIncreaseResolution, BSGraphics_gRenderTargetManager_bFreezeResolution, BSGraphics_gRenderTargetManager_bUpdateResolutionOnlyWhenMoving;
extern int BSGraphics_gRenderTargetManager_iNbFramePause;

bool Script_DynamicResolution(const ScriptParameter* parameters, const uint8_t* bytecode,
                   TESObjectREFR* subject, TESObjectREFR* parent, Script* script,
                   ScriptLocals* locals, double*, uint32_t* offset)
{
    char option[512], value[512], third[512], fourth[512];
    option[0] = value[0] = third[0] = fourth[0] = 0;
    if (parameters) {
        const bool extracted = Script_ParseParameters(parameters, bytecode, offset, subject, parent,
                                            script, locals, option, value, third, fourth);
        if (!extracted) return extracted;
    }
    if (option[0] == str_empty[0]) {
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "Dynamic resolution is width: %.2f, height: %.2f .\n Decrease speed: %.4f, increase speed : %.4f .\n",
                      BSGraphics_gRenderTargetManager_fDynamicWidthRatio, BSGraphics_gRenderTargetManager_fDynamicHeightRatio, BSGraphics_gRenderTargetManager_fRatioDecreasePerSeconds, BSGraphics_gRenderTargetManager_fRatioIncreasePerSeconds);
    } else if (!_strnicmp(option, "width", 5)) {
        BSGraphics_gRenderTargetManager_fLowestWidthRatio = static_cast<float>(atof(value));
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "Dynamic width is now : %f.", BSGraphics_gRenderTargetManager_fLowestWidthRatio);
    } else if (!_strnicmp(option, "height", 6)) {
        BSGraphics_gRenderTargetManager_fLowestHeightRatio = static_cast<float>(atof(value));
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "Dynamic height is now : %f.", BSGraphics_gRenderTargetManager_fLowestHeightRatio);
    } else if (!_strnicmp(option, "freeze", 6)) {
        const bool previous = BSGraphics_gRenderTargetManager_bFreezeResolution;
        BSGraphics_gRenderTargetManager_bFreezeResolution = !previous;
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "Resolution is now %s.", previous ? "dynamic" : "frozen");
    } else if (!_strnicmp(option, "incSpeed", 4)) {
        BSGraphics_gRenderTargetManager_fRatioIncreasePerSeconds = static_cast<float>(atof(value));
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "Increase speed is now : %f.", BSGraphics_gRenderTargetManager_fRatioIncreasePerSeconds);
    } else if (!_strnicmp(option, "decSpeed", 4)) {
        BSGraphics_gRenderTargetManager_fRatioDecreasePerSeconds = static_cast<float>(atof(value));
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "Decrease speed is now : %f.", BSGraphics_gRenderTargetManager_fRatioDecreasePerSeconds);
    } else if (!_strnicmp(option, "increase", 4)) {
        BSGraphics_gRenderTargetManager_bIncreaseResolution = true;
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "The dynamic resolution will now increase.");
    } else if (!_strnicmp(option, "decrease", 4)) {
        BSGraphics_gRenderTargetManager_bIncreaseResolution = false;
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "The dynamic resolution will now decrease.");
    } else if (!_strnicmp(option, "delta", 4)) {
        BSGraphics_gRenderTargetManager_fMovementDelta = static_cast<float>(atof(value));
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "The delta for movement detection is now %f.", BSGraphics_gRenderTargetManager_fMovementDelta);
    } else if (!_strnicmp(option, "move", 4)) {
        const bool previous = BSGraphics_gRenderTargetManager_bUpdateResolutionOnlyWhenMoving;
        BSGraphics_gRenderTargetManager_bUpdateResolutionOnlyWhenMoving = !previous;
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "The resolution only increase when the player is moving: %s.", previous ? "false" : "true");
    } else if (!_strnicmp(option, "pause", 5)) {
        BSGraphics_gRenderTargetManager_iNbFramePause = atoi(value);
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "The resolution will now increase every %i frames.", BSGraphics_gRenderTargetManager_iNbFramePause);
    }
    return true;
}
}   // namespace ns_Script_DynamicResolution

// @f4 0x14052b5f0
namespace ns_Script_SetBookViewport {
struct ScriptParameter;
struct Script;
struct ScriptLocals;
struct ScriptReference;
struct Console;

extern float fFPBookViewportX1; // viewport left
extern float fFPBookViewportX2; // viewport right
extern float fFPBookViewportY1; // viewport top
extern float fFPBookViewportY2; // viewport bottom
extern Console* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern bool bResizeBookViewportThisFrame; // viewport values changed

bool Script_ParseParameters(const ScriptParameter* parameters, const uint8_t* bytecode,
                   uint32_t* offset, ScriptReference* callingReference,
                   ScriptReference* containingReference, Script* script,
                   ScriptLocals* locals, ...);
void ConsoleLog_PrintLine(Console* console, const char* format, ...);

bool Script_SetBookViewport(const ScriptParameter* parameters, const uint8_t* bytecode,
                   ScriptReference* callingReference, ScriptReference* containingReference,
                   Script* script, ScriptLocals* locals, void* result, uint32_t* offset)
{
    if (!Script_ParseParameters(parameters, bytecode, offset, callingReference,
                        containingReference, script, locals, &fFPBookViewportX1,
                        &fFPBookViewportX2, &fFPBookViewportY1, &fFPBookViewportY2))
    {
        return false;
    }

    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "Changed viewport values x1= %0.2f x2= %0.2f y1=%0.2f y2=%0.2f",
                  fFPBookViewportX1, fFPBookViewportX2, fFPBookViewportY1, fFPBookViewportY2);
    bResizeBookViewportThisFrame = true;
    return true;
}
}   // namespace ns_Script_SetBookViewport

// @f4 0x14052b6d0
namespace ns_Script_SetBookOffset {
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

extern uint32_t uiBookOffsetX;  // book text offset, x
extern uint32_t uiBookOffsetY;  // book text offset, y
extern bool bSetBookOffsetOverride;      // set once the book offset has been changed

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetBookOffset" (short name "setbookoffset", help "Set the text display offset on a book"), opcode
// 0x301; this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Sets the book text offset from its optional x and y arguments and reports the values on the console.
bool Cmd_SetBookOffset_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                               TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                               ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &uiBookOffsetX, &uiBookOffsetY)) {
        return false;
    }
    bSetBookOffsetOverride = true;
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Changed Book offset values x=%u y=%u", uiBookOffsetX, uiBookOffsetY);
    return true;
}
}   // namespace ns_Script_SetBookOffset

// @f4 0x14052b760
namespace ns_Script_ToggleMTRDeferredLightsFunction {
extern const char str_OFF[];
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

void ConsoleLog_PrintLine(void*, const char*, const char*);

bool Script_ToggleMTRDeferredLightsFunction()
{
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "Multi-threaded Deferred Lights Rendering is %s", str_OFF);
    return true;
}
}   // namespace ns_Script_ToggleMTRDeferredLightsFunction

// @f4 0x14052b790
namespace ns_Script_SetNumMTRJobsFunction {
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern const char str_Multi_threaded_Rendering_is_disabled[];
void ConsoleLog_PrintLine(void*, const char*);

bool Script_SetNumMTRJobsFunction()
{
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Multi_threaded_Rendering_is_disabled);
    return true;
}
}   // namespace ns_Script_SetNumMTRJobsFunction

// @f4 0x14052b7c0
namespace ns_Script_SwitchSkeletonFunction {
struct Localm18;
struct Arg2;

struct Localm18
{
	unsigned int u0;
	char pad04[0xc];
};

struct Arg2
{
	char pad00[0x1a];
	unsigned char u1a;
};

unsigned char Script_ParseParameters(unsigned __int64, unsigned __int64, unsigned __int64, Arg2*, unsigned __int64, unsigned __int64, unsigned __int64, void*);
unsigned __int64 Actor_SetHasChargenSkeleton(Arg2*, unsigned char, unsigned char);

unsigned char Script_SwitchSkeletonFunction(unsigned __int64 auiArg0, unsigned __int64 auiArg1, Arg2* apArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, void*, unsigned __int64 auiArg7)
{
	Localm18 kLocalm18;
	kLocalm18.u0 = 0;
	unsigned char r0 = Script_ParseParameters(auiArg0, auiArg1, auiArg7, apArg2, auiArg3, auiArg4, auiArg5, &kLocalm18);
	unsigned __int64 v2;
	v2 = r0;
	if ((unsigned char)r0)
	{
	unsigned __int64 v1;
	v1 = r0;
	if (apArg2)
	{
	unsigned __int64 v0;
	v0 = r0;
	if ((apArg2->u1a == 0x41 ? apArg2 : 0))
	{
	unsigned __int64 r1 = Actor_SetHasChargenSkeleton(apArg2, kLocalm18.u0 > 0, 1);
	v0 = r1;
	}
	v1 = v0;
	}
	v2 = v1;
	}
	return 1;
}
}   // namespace ns_Script_SwitchSkeletonFunction

// @f4 0x14052b850
namespace ns_Script_DumpPowerGridsFunction {
uint64_t ConsoleLog_PrintLine(uint64_t, uint64_t);
uint64_t Workshop_DumpPowerGrids(uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern unsigned char str_No_Workshop_or_workshop_item_provided[];

uint8_t Script_DumpPowerGridsFunction(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (arg3 == 0) {
        const uint64_t value1 = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
        const uint64_t callResult1 = ConsoleLog_PrintLine(value1, reinterpret_cast<uintptr_t>(str_No_Workshop_or_workshop_item_provided));
        return 1;
    }
    const uint64_t callResult1 = Workshop_DumpPowerGrids(arg3);
    if (static_cast<uint8_t>(callResult1) != 0) {
        return 1;
    }
    const uint64_t value2 = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
    ConsoleLog_PrintLine(value2, reinterpret_cast<uintptr_t>(str_No_Workshop_or_workshop_item_provided));
    return 1;
}
}   // namespace ns_Script_DumpPowerGridsFunction

// @f4 0x14052b890
namespace ns_Script_SetBoneTintRegionFunction {
class ConsoleLog;
struct SCRIPT_PARAMETER;
enum SEX {};
class Script;
class ScriptLocals;
class TESActorBase;
class TESObjectREFR;
class TESRace;
namespace BGSCharacterMorph {
class FacialBoneRegion;
}
namespace BSFaceGenUtils { void AddBoneTint(TESObjectREFR *, int); }
bool Script_SetBoneTintRegionFunction(uint8_t *a1,char *a2,uint8_t *a3,uint8_t *a4, uint8_t *a5,uint8_t *a6,float *a7,uint32_t *a8);
class ConsoleLog {
public:
    void PrintLine(char const *, ...);
};
class Script {
public:
    static bool ParseParameters(SCRIPT_PARAMETER const *, char const *, unsigned int &, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, ...);
};
class TESActorBase {
public:
    SEX GetSex() const;
};
class TESRace {
public:
    BGSCharacterMorph::FacialBoneRegion * GetFacialBoneRegionByIndex(SEX, unsigned int) const;
};

extern uint8_t * BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern __declspec(thread) char Script_m_bSystemOutput;

bool Script_SetBoneTintRegionFunction(uint8_t *a1,char *a2,uint8_t *a3,uint8_t *a4, uint8_t *a5,uint8_t *a6,float *a7,uint32_t *a8)
{
    bool v1;
    uint32_t SVar2;
    uint8_t *self;
    uint8_t *v3;
    uint8_t *this_00;
    uint32_t home_18;

    if (a3 != (uint8_t *)0x0) {
        home_18 = 0x7fffffff;
        v1 = Script::ParseParameters((SCRIPT_PARAMETER const *)(a1), (char const *)(a2), *(unsigned int *)(a8), (TESObjectREFR *)(a3), (TESObjectREFR *)(a4), (Script *)(a5), (ScriptLocals *)(a6), &home_18);
        if (!v1) {
            return false;
        }
        self = (uint8_t *)(*(uint64_t (**)(uint8_t *))(*(int64_t *)a3 + 0x488))(a3);
        this_00 = *(uint8_t **)(a3 + 0xe0);
        if ((this_00 == (uint8_t *)0x0) || (this_00[0x1a] != (uint8_t)0x2d)) {
            this_00 = (uint8_t *)0x0;
        }
        if ((self != (uint8_t *)0x0) && (this_00 != (uint8_t *)0x0)) {
            SVar2 = ((uint32_t)(((TESActorBase *)(this_00))->GetSex()));
            v3 = ((uint8_t *)(((TESRace *)(self))->GetFacialBoneRegionByIndex((SEX)(SVar2), home_18)));
            if (v3 != (uint8_t *)0x0) {
                BSFaceGenUtils::AddBoneTint((TESObjectREFR *)(a3), *(int *)(v3 + 0x88));
                return true;
            }
        }
    }
    else {
        if (Script_m_bSystemOutput != '\0') {
            ((ConsoleLog *)(BSTSingletonSDMBase_pinstanceS_ConsoleLog))->PrintLine((char const *)("No Reference Selected"));
        }
    }
    return true;
}
}   // namespace ns_Script_SetBoneTintRegionFunction

// @f4 0x14052b9a0
namespace ns_Script_GetHelloorGreeting {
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
class TESTopicInfo;

extern PlayerCharacter* pPlayer_2;  // the player
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;    // a reference whose greeting goes through the dialogue manager
extern void* BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;             // the dialogue manager

// Finds a dialogue topic info of a category/subtype for a speaker and target.
TESTopicInfo* BGSStoryTeller_GetRunningQuestTopicInfo(void* manager, uint32_t category, uint32_t subtype, PlayerCharacter* speaker,
                            TESObjectREFR* target, void* unk1, void* unk2, void* unk3);
TESTopicInfo* TESObjectREFR_GetTopicInfoForPlayerGreeting(TESObjectREFR* speaker);  // the speaker's hello/greeting
const char* TESObjectREFR_GetDisplayFullName(void* form);                // a form's display name

// A form's id (+0x14).
inline uint32_t FormIDOf(const void* form)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const char*>(form) + 0x14);
}

// src: STRING "GetHelloorGreeting" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Finds the calling reference's hello/greeting for the given actor and, when console echo is on, prints it.
bool Cmd_GetHelloorGreeting_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                    TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                    ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESObjectREFR* actor = NULL;
    if (!refObject || !Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &actor)) {
        return false;
    }
    TESTopicInfo* greeting;
    if (refObject == TESObjectREFR_pPlayerRefr && actor) {
        greeting = BGSStoryTeller_GetRunningQuestTopicInfo(BSTSingletonSDMBase_pinstanceS_BGSStoryTeller, 7, 0x76, pPlayer_2, actor, NULL, NULL, NULL);
    } else {
        greeting = TESObjectREFR_GetTopicInfoForPlayerGreeting(refObject);
    }
    if (Script_m_bSystemOutput && actor) {
        if (greeting) {
            ConsoleLog* console = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            console->ConsoleLog_PrintLine("%s (%08X) has hello/greeting (%08x) for this actor  %s (%08X)",
                                         TESObjectREFR_GetDisplayFullName(refObject), FormIDOf(refObject), FormIDOf(greeting),
                                         TESObjectREFR_GetDisplayFullName(actor), FormIDOf(actor));
        } else {
            const uint32_t speakerID = FormIDOf(refObject);
            ConsoleLog* console = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            console->ConsoleLog_PrintLine("%s (%08X) has no hello/greeting for this actor  %s (%08X)",
                                   TESObjectREFR_GetDisplayFullName(refObject), speakerID, TESObjectREFR_GetDisplayFullName(actor), FormIDOf(actor));
        }
    }
    return true;
}
}   // namespace ns_Script_GetHelloorGreeting

// @f4 0x14052bb40
namespace ns_Script_RefreshFunction {
// Always true (a trivial override).
bool Script_RefreshFunction()
{
    return true;
}
}   // namespace ns_Script_RefreshFunction

// @f4 0x14052bb50
namespace ns_Script_TestLoadingMenuFunction {
// Always true (a trivial override).
bool Script_TestLoadingMenuFunction()
{
    return true;
}
}   // namespace ns_Script_TestLoadingMenuFunction

// @f4 0x14052bb60
namespace ns_Script_RecalcInstanceDataFunction {
// Always true (a trivial override).
bool Script_RecalcInstanceDataFunction()
{
    return true;
}
}   // namespace ns_Script_RecalcInstanceDataFunction

// @f4 0x14052bb70
namespace ns_Script_SetPyConsoleFunction {
// Always true (a trivial override).
bool Script_SetPyConsoleFunction()
{
    return true;
}
}   // namespace ns_Script_SetPyConsoleFunction

// @f4 0x14052bb80
namespace ns_Script_SetLuaConsoleFunction {
// Always true (a trivial override).
bool Script_SetLuaConsoleFunction()
{
    return true;
}
}   // namespace ns_Script_SetLuaConsoleFunction

// @f4 0x14052bb90
namespace ns_Script_DismemberActor {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class Script;
class ScriptLocals;

// Script::ExtractArgs (variadic: one output pointer per parameter)
bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset, TESObjectREFR* thisObj,
                   TESObjectREFR* containingObj, Script* script, ScriptLocals* locals, ...);

// Execute handler of the "DismemberActor" ("dismember") console command, parameters "Bone Name, SegmentID, Cut Offset".
// src: the command's name strings in the executable (its script-function table entry points here)
bool Cmd_DismemberActor_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
                                TESObjectREFR* containingObj, Script* script, ScriptLocals* locals, float& result,
                                uint32_t& opcodeOffset)
{
    char boneName[512] = { 0 };
    uint32_t segmentID = 0;
    float cutOffset = 0.0f;
    if (Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, script, locals, boneName, &segmentID, &cutOffset)) {
        return true;
    }
    return false;
}
}   // namespace ns_Script_DismemberActor

// @f4 0x14052bc60
namespace ns_Script_ToggleReferencePose {
// Always true (a trivial override).
bool Script_ToggleReferencePose()
{
    return true;
}
}   // namespace ns_Script_ToggleReferencePose

// @f4 0x14052bc70
namespace ns_Script_PlayEventCamera {
uint64_t Script_ParseParameters(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t PlayerCamera_PlayDialogueCameraEventCam(uint64_t, uint64_t, uint64_t, uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_PlayerCamera;

uint8_t Script_PlayEventCamera(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6, uint64_t arg7, uint64_t arg8)
{
    uint64_t outputValue1;
    uint64_t outputValue2;
    outputValue1 = static_cast<uint64_t>(0);
    outputValue2 = static_cast<uint64_t>(0);
    const uint64_t callResult1 = Script_ParseParameters(arg1, arg2, arg8, arg3, arg4, arg5, arg6, reinterpret_cast<uintptr_t>(&outputValue1), reinterpret_cast<uintptr_t>(&outputValue2));
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        const uint64_t value4 = outputValue1;
        if (!(value4 == 0)) {
            const uint8_t value5 = *reinterpret_cast<const uint8_t*>(value4 + 0x1a);
            if (!(value5 != 0x63)) {
                const uint64_t value6 = outputValue2;
                const uint64_t value7 = BSTSingletonSDMBase_pinstanceS_PlayerCamera;
                PlayerCamera_PlayDialogueCameraEventCam(value7, value4, value6, value6);
                return 1;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}
}   // namespace ns_Script_PlayEventCamera

// @f4 0x14052bd00
namespace ns_Script_HasSharedPowerGridFunction {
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
unsigned char Script_HasSharedPowerGridConditionFunction(void*, unsigned __int64, unsigned int, unsigned __int64);

unsigned char Script_HasSharedPowerGridFunction(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, unsigned __int64 auiArg6, unsigned __int64 auiArg7)
{
	Localm88 kLocalm88;
	kLocalm88.u0 = 0;
	unsigned char r0 = Script_ParseParameters(auiArg0, auiArg1, auiArg7, auiArg2, auiArg3, auiArg4, auiArg5, &kLocalm88);
	if ((unsigned char)r0)
	{
	ConditionCheckParams_ctor_TESObjectREFR(&kLocalm88.k10, auiArg2);
	unsigned char r2 = Script_HasSharedPowerGridConditionFunction(&kLocalm88.k10, kLocalm88.u0, 0, auiArg6);
	return (unsigned char)r2;
	}
	return 1;
}
}   // namespace ns_Script_HasSharedPowerGridFunction

// @f4 0x14052bda0
namespace ns_Script_SetPersistLocFunction {
// Always true (a trivial override).
bool Script_SetPersistLocFunction()
{
    return true;
}
}   // namespace ns_Script_SetPersistLocFunction

// @f4 0x14052bdb0
namespace ns_Script_SetLocRefTypeFunction {
// Always true (a trivial override).
bool Script_SetLocRefTypeFunction()
{
    return true;
}
}   // namespace ns_Script_SetLocRefTypeFunction

// @f4 0x14052bdc0
namespace ns_Script_ShowLocDataFunction {
// Always true (a trivial override).
bool Script_ShowLocDataFunction()
{
    return true;
}
}   // namespace ns_Script_ShowLocDataFunction

// @f4 0x14052bdd0
namespace ns_Script_ReserveLocFunction {
// Always true (a trivial override).
bool Script_ReserveLocFunction()
{
    return true;
}
}   // namespace ns_Script_ReserveLocFunction

// @f4 0x14052bde0
namespace ns_Script_UpdateAwakeSound {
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

// The reference as an actor (form type 0x41), or NULL.
inline Actor* AsActor(TESObjectREFR* ref)
{
    return reinterpret_cast<const uint8_t*>(ref)[0x1A] == 0x41 ? reinterpret_cast<Actor*>(ref) : NULL;
}

void ActorSounds_UpdateAwakeSound(Actor* actor);                                  // updates the actor's awake sound
void ActorSounds_FadeAwakeSound(Actor* actor, float volume, uint16_t fadeTime); // fades it
void ActorSounds_PauseAwakeSound(Actor* actor);                                  // pauses it
void ActorSounds_StopAwakeSound(Actor* actor);                                  // stops it
void ActorSounds_ResumeAwakeSound(Actor* actor);                                  // resumes it

// src: STRING "UpdateAwakeSound" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Controls the calling actor's awake sound: no command updates it; "fade <volume> <time>", "pause", "stop" and
// "resume" do what they say; anything else lists the commands.
bool Cmd_UpdateAwakeSound_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                  TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                  ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char command[512] = "";
    char volumeText[512] = "";
    char timeText[512] = "";
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, command,
                      volumeText, timeText) && refObject) {
        Actor* actor = AsActor(refObject);
        if (actor) {
            if (!command[0]) {
                ActorSounds_UpdateAwakeSound(actor);
            } else if (_stricmp(command, "fade") == 0) {
                const float volume = static_cast<float>(atof(volumeText));
                const float clamped = volume > 1.0f ? 1.0f : (volume >= 0.0f ? volume : 0.0f);
                const uint16_t parsedTime = static_cast<uint16_t>(atoi(timeText));
                const uint16_t time = parsedTime > 0xFFFF ? 0xFFFF : parsedTime;
                ActorSounds_FadeAwakeSound(actor, clamped, time);
            } else if (_stricmp(command, "pause") == 0) {
                ActorSounds_PauseAwakeSound(actor);
            } else if (_stricmp(command, "stop") == 0) {
                ActorSounds_StopAwakeSound(actor);
            } else if (_stricmp(command, "resume") == 0) {
                ActorSounds_ResumeAwakeSound(actor);
            } else {
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Valid UAS commands: %s <float> <int>, %s, %s, %s", "fade", "pause", "stop", "resume");
            }
        }
    }
    return true;
}
}   // namespace ns_Script_UpdateAwakeSound

// @f4 0x14052c020
namespace ns_Script_PrintAudioDeviceInfo {
extern "C" void* BSAudioManager_QInstance();
extern "C" void* BSAudioManager_QPlatformInstance();
extern "C" void ConsoleLog_PrintLine(void* a, const char* b);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern "C" char str_empty;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct Str {
    void* data;
    uint32_t size;
};

extern "C" bool Script_PrintAudioDeviceInfo()
{
    Str str;
    str.data = nullptr;
    str.size = 0;
    BSAudioManager_QInstance();
    void* rax = BSAudioManager_QPlatformInstance();
    void** vtbl = *reinterpret_cast<void***>(rax);
    reinterpret_cast<void(*)(void*, Str*)>(vtbl[0xc])(rax, &str);
    void* p = str.data;
    void* rcx = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
    const char* rdx = &str_empty;
    if (p != nullptr) {
        rdx = static_cast<const char*>(p);
    }
    ConsoleLog_PrintLine(rcx, rdx);
    void* rbx = str.data;
    if (rbx != nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rbx, false);
    }
    return true;
}
}   // namespace ns_Script_PrintAudioDeviceInfo

// @f4 0x14052c0b0
namespace ns_Script_SetHarvestedFunction {
// src: PC_PDB_2019 TESForm (the members this function uses)
class TESForm {
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual const char* Unk1d0();

    uint32_t GetFormID() const { return iFormID; }

    void* sourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// src: PC_PDB_2019 TESObjectREFR
class TESObjectREFR : public TESForm {
};

// src: PC_PDB_2019 TESProduceForm, f4decomp_symbols.json
class TESProduceForm {
public:
    static bool SetHarvested(TESObjectREFR* apRef, bool abHarvested);
};

// The console's text log.  src: f4decomp_symbols.json (ConsoleLog::PrintLine)
class ConsoleLog {
public:
    static ConsoleLog* GetSingleton();
    void PrintLine(const char* apFormat, ...);
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

inline ConsoleLog* ConsoleLog::GetSingleton()
{
    return BSTSingletonSDMBase_pinstanceS_ConsoleLog;
}

struct SCRIPT_PARAMETER;
class ScriptLocals;

// A script.  src: PC_PDB_2019 Script, f4decomp_symbols.json
class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, uint32_t& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool SetHarvestedFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset);
};

// src: PC_PDB_2019 0x14052c0b0
bool Script::SetHarvestedFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    int32_t iargument = 0;
    bool bResult = false;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &iargument)) {
        bResult = TESProduceForm::SetHarvested(apRefObject, iargument != 0);
        if (!bResult) {
            ConsoleLog::GetSingleton()->PrintLine("SetHarvested: %s (%08X) is not a Produce form", apRefObject->Unk1d0(), apRefObject->GetFormID());
        }
    }
    return bResult;
}
}   // namespace ns_Script_SetHarvestedFunction

// @f4 0x14052c190
namespace ns_Script_PauseSceneFunction {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;
class ConsoleLog {
public:
    void PrintLine(const char* apFormat, ...);
};
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;   // ConsoleLog singleton
class BGSScene {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b(); virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b(); virtual void v1c(); virtual void v1d(); virtual void v1e(); virtual void v1f();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v2a(); virtual void v2b(); virtual void v2c(); virtual void v2d(); virtual void v2e(); virtual void v2f();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
    virtual void v38(); virtual void v39();
    virtual const char* GetFormEditorID() const;   // 1d0
    enum { kPaused = 4 };
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t uiFlags;   // 28
};
class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool PauseSceneFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

// src: PC_PDB_2019 0x14052c190
bool Script::PauseSceneFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset) {
    BGSScene* pscene = 0;
    int iflag = 0;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pscene, &iflag)) {
        if (pscene) {
            if (iflag)
                pscene->uiFlags |= BGSScene::kPaused;
            else
                pscene->uiFlags &= ~BGSScene::kPaused;
            ConsoleLog* pLog = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            pLog->PrintLine("Scene '%s' is now %s.", pscene->GetFormEditorID(), iflag ? "paused" : "unpaused");
        }
        return true;
    }
    return false;
}
}   // namespace ns_Script_PauseSceneFunction

// @f4 0x14052c580
namespace ns_Script_CombineLoadedObjectsFunction {
// Always true (a trivial override).
bool Script_CombineLoadedObjectsFunction()
{
    return true;
}
}   // namespace ns_Script_CombineLoadedObjectsFunction

// @f4 0x14052c590
namespace ns_Script_ShowCombinedObjectsFunction {
// Always true (a trivial override).
bool Script_ShowCombinedObjectsFunction()
{
    return true;
}
}   // namespace ns_Script_ShowCombinedObjectsFunction

// @f4 0x14052c5a0
namespace ns_Script_ShowMeshLODFunction {
// Always true (a trivial override).
bool Script_ShowMeshLODFunction()
{
    return true;
}
}   // namespace ns_Script_ShowMeshLODFunction

// @f4 0x14052c5b0
namespace ns_Script_ForceKillSound {
// Script::ForceKillSound — stop one sound or all sounds after parsing script parameters. // src: PDB 1.10.155
bool Script_ParseParameters(void* apParameters, void* apCompiledParams, void* auiOffset, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* auSoundID);
void* BSAudioManager_QInstance();
void BSAudioManager_KillAll(void* apInstance, bool abImmediate, unsigned int auiWaitMs);
void BSAudioManager_NonForwardingRelease(void* apInstance, unsigned int auiSoundID, bool abForce);

bool ForceKillSound(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset)
{
    unsigned int soundID[4];
    soundID[0] = 0;

    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, soundID))
        return false;

    if (soundID[0] == 0)
    {
        void* manager = BSAudioManager_QInstance();
        BSAudioManager_KillAll(manager, false, 1000u);
        return true;
    }
    void* manager = BSAudioManager_QInstance();
    BSAudioManager_NonForwardingRelease(manager, soundID[0], true);
    return true;
}
}   // namespace ns_Script_ForceKillSound

// @f4 0x14052c650
namespace ns_Script_DisableDistanceReferencesFunction {
struct TESObjectREFR;
struct TESObjectCELL;
struct GridCellArray;
struct TES;
struct DisableContext;

struct TESObjectCELL
{
    uint8_t pad0[0x44];
    uint8_t flags;
};

struct GridCellArray
{
    uint8_t pad0[0x10];
    uint32_t count;
};

struct TES
{
    uint8_t pad0[0x18];
    GridCellArray* grid;
    uint8_t pad20[0x38];
    TESObjectCELL* currentCell;
};

struct DisableContext
{
    TESObjectREFR** ref;
    float* distance;
    ~DisableContext() throw() {}
};

extern void* tes_2;
bool Script_ParseParameters(void*, void*, void*, void*, void*, void*, void*, void*);
int TESObjectCELL_ForEachReference_lambda_0b13e2fc(void*, void*);
void** GridCellArray_Get(void*, uint32_t, uint32_t);
void* TES_GetSkyCell(void*);

bool Script_DisableDistanceReferencesFunction(void* apParameters, void* apCompiledParams, TESObjectREFR* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset)
{
    float fdistance = 1024.0f;
    if (apRefObject && Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &fdistance))
    {
        DisableContext ctx;
        TES* tes = (TES*)tes_2;
        TESObjectCELL* currentCell = tes->currentCell;
        ctx.ref = (&apRefObject);
        (&ctx.distance)[0] = &fdistance;
        if (currentCell != 0)
        {
            TESObjectCELL_ForEachReference_lambda_0b13e2fc(currentCell, &ctx);
            return (true);
        }
        GridCellArray* grid = tes->grid;
        int keep = 1;
        for (uint32_t y = 0; y < grid->count; ++y)
        {
            if (keep != 1)
                break;
            for (uint32_t x = 0; x < grid->count; ++x)
            {
                if (keep != 1)
                    break;
                TESObjectCELL* cell = *(TESObjectCELL**)GridCellArray_Get(grid, y, x);
                if (cell != 0 && cell->flags == 8)
                    keep = TESObjectCELL_ForEachReference_lambda_0b13e2fc(cell, &ctx);
            }
        }
        if (keep == 1)
        {
            TESObjectCELL* skyCell = (TESObjectCELL*)TES_GetSkyCell(tes);
            if (skyCell != 0 && skyCell->flags == 8)
                TESObjectCELL_ForEachReference_lambda_0b13e2fc(skyCell, &ctx);
        }
        return true;
    }
    return false;
}
}   // namespace ns_Script_DisableDistanceReferencesFunction

// @f4 0x14052c7d0
namespace ns_Script_FireAssertFunction {
struct SCRIPT_PARAMETER; // src: PDB 1.10.155
struct TESObjectREFR; // src: PDB 1.10.155
struct Script; // src: PDB 1.10.155
struct ScriptLocals; // src: PDB 1.10.155

// ParseParameters: src: PDB 1.10.155
char __fastcall Script_ParseParameters(
    const SCRIPT_PARAMETER* apParameters,
    const char* apCompiledParams,
    unsigned int* auiOffset,
    TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer,
    Script* apScript,
    ScriptLocals* apScriptLocals,
    char* assertText,
    int* ialsoCrash);

// memset_2 (memset)
void* __fastcall memset_2(void* dest, int c, size_t count);

// Script::FireAssertFunction // src: PDB 1.10.155
char __fastcall Script_FireAssertFunction(
    const SCRIPT_PARAMETER* apParameters,
    const char* apCompiledParams,
    TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer,
    Script* apScript,
    ScriptLocals* apScriptLocals,
    float* afReturnValue,
    unsigned int* auiOffset)
{
    int ialsoCrash[1]; // [rsp+50h] [rbp-218h]
    char assertText[512]; // [rsp+60h] [rbp-208h]

    assertText[0] = 0;
    memset_2(&assertText[1], 0, 0x1FF);
    ialsoCrash[0] = 0;
    if (Script_ParseParameters(
            apParameters,
            apCompiledParams,
            auiOffset,
            apRefObject,
            apContainer,
            apScript,
            apScriptLocals,
            assertText,
            ialsoCrash)) {
        if (ialsoCrash[0] != 0) {
            int* pCrash = 0;
            *pCrash = 0;
        }
        return 1;
    }
    return 0;
}
}   // namespace ns_Script_FireAssertFunction

// @f4 0x14052c8a0
namespace ns_Script_ForcePersistentFunction {
struct Console;
struct PersistenceManager;
struct ScriptParameter;
struct ExtraDataList;
struct ObjectReference;
struct Cell;
struct BaseObject;
struct LoadedReferenceData;
struct InventoryList;

struct EventSinkArray
{
    void** entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t size;
};

struct ActorValueEvents
{
    EventSinkArray sinks;
    EventSinkArray pendingAdds;
    EventSinkArray pendingRemovals;
    uint64_t lock;
    bool notifying;
};

struct __declspec(align(16)) AlignedPoint
{
    float x;
    float y;
    float z;
};

struct ReferencePlacement
{
    AlignedPoint rotation;
    AlignedPoint position;
    BaseObject* baseObject;
};

struct ObjectReference
{
    typedef void (*VirtualFunction)();
    typedef const char* (*GetEditorIdFunction)(const ObjectReference*);
    enum { kGetEditorId = 0x3a };

    VirtualFunction* formVtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t formType;
    void* handleVtable;
    uint32_t handleRefCount;
    void* graphInactiveSinkVtable;
    void* graphEventSinkVtable;
    void* inventorySinkVtable;
    void* animationGraphVtable;
    void* keywordVtable;
    void* actorValueOwnerVtable;
    ActorValueEvents actorValueEvents;
    Cell* parentCell;
    ReferencePlacement placement;
    LoadedReferenceData* loadedData;
    InventoryList* inventory;
    ExtraDataList* extraData;

    const char* GetEditorId() const
    {
        return reinterpret_cast<GetEditorIdFunction>(formVtable[kGetEditorId])(this);
    }
};

extern Console* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern PersistenceManager* BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager;

bool ExtraDataList_IsPromotedRefOwner(ExtraDataList* extraData, ObjectReference* reference);
void BGSDynamicPersistenceManager_PromoteReference(PersistenceManager* manager, ObjectReference* reference, ObjectReference* owner);
void BGSDynamicPersistenceManager_DemoteReference(PersistenceManager* manager, ObjectReference* reference, ObjectReference* owner, bool forced);
void ConsoleLog_PrintLine(Console* console, const char* format, ...);

inline void PrintPersistenceChange(ObjectReference* reference, const char* format)
{
    uint32_t formId = reference->formId;
    Console* console = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
    ConsoleLog_PrintLine(console, format, reference->GetEditorId(), formId);
}

bool Script_ForcePersistentFunction(const ScriptParameter* parameters, const uint8_t* bytecode, ObjectReference* reference)
{
    if (reference)
    {
        if (ExtraDataList_IsPromotedRefOwner(reference->extraData, reference))
        {
            BGSDynamicPersistenceManager_DemoteReference(BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager, reference, reference, false);
            PrintPersistenceChange(reference, "%s(%08X) is no longer forced to be persistent");
        }
        else
        {
            BGSDynamicPersistenceManager_PromoteReference(BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager, reference, reference);
            PrintPersistenceChange(reference, "%s(%08X) is now forced to be persistent");
        }
    }
    return false;
}
}   // namespace ns_Script_ForcePersistentFunction

// @f4 0x14052c950
namespace ns_Script_ChangeStanceFunction {
// Always false (a trivial override).
bool Script_ChangeStanceFunction()
{
    return false;
}
}   // namespace ns_Script_ChangeStanceFunction

// @f4 0x14052c960
namespace ns_Script_AuditionSoundDescriptor {
// Always true (a trivial override).
bool Script_AuditionSoundDescriptor()
{
    return true;
}
}   // namespace ns_Script_AuditionSoundDescriptor

// @f4 0x14052c970
namespace ns_Script_PushSoundCategorySnapshot {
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

class BGSSoundCategorySnapshot : public TESForm {
};

void TESAudio_PushCategorySnapshot(BGSSoundCategorySnapshot* snapshot, float seconds);  // pushes a sound category snapshot
void TESAudio_RemoveCategorySnapshot(BGSSoundCategorySnapshot* snapshot);                 // removes a sound category snapshot

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "PushSoundCategorySnapshot" (short name "PSCS", help "Push the given Sound Category Snapshot to the
// stack."), opcode 0x2ba; this is the command's execute function, named the way the modding community names command
// handlers (Cmd_<command>_Execute).
// Pushes the given sound category snapshot over the given time (default 1 second); any other form is reported on the
// console and refused.
bool Cmd_PushSoundCategorySnapshot_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                           TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                           ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* form = NULL;
    float seconds = 1.0f;
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &form, &seconds)) {
        if (form && form->cFormType == 0x98) {
            TESAudio_PushCategorySnapshot(static_cast<BGSSoundCategorySnapshot*>(form), seconds);
            return true;
        }
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Parameter must be a Sound Category Snapshot form.");
    }
    return false;
}
}   // namespace ns_Script_PushSoundCategorySnapshot

// @f4 0x14052ca10
namespace ns_Script_RemoveSoundCategorySnapshot {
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

class BGSSoundCategorySnapshot : public TESForm {
};

void TESAudio_PushCategorySnapshot(BGSSoundCategorySnapshot* snapshot, float seconds);  // pushes a sound category snapshot
void TESAudio_RemoveCategorySnapshot(BGSSoundCategorySnapshot* snapshot);                 // removes a sound category snapshot

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "RemoveSoundCategorySnapshot" (short name "RSCS", help "Remove the given Sound Category Snapshot from the
// stack."), opcode 0x2bb; this is the command's execute function, named the way the modding community names command
// handlers (Cmd_<command>_Execute).
// Removes the given sound category snapshot; any other form is reported on the console and refused.
bool Cmd_RemoveSoundCategorySnapshot_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                             TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                             ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* form = NULL;
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &form)) {
        if (form && form->cFormType == 0x98) {
            TESAudio_RemoveCategorySnapshot(static_cast<BGSSoundCategorySnapshot*>(form));
            return true;
        }
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Parameter must be a Sound Category Snapshot form.");
    }
    return false;
}
}   // namespace ns_Script_RemoveSoundCategorySnapshot

// @f4 0x14052caa0
namespace ns_Script_BuildAnimationDataFunction {
// Always false (a trivial override).
bool Script_BuildAnimationDataFunction()
{
    return false;
}
}   // namespace ns_Script_BuildAnimationDataFunction

// @f4 0x14052cab0
namespace ns_Script_CaptureNextFrameGPU {
// Always true (a trivial override).
bool Script_CaptureNextFrameGPU()
{
    return true;
}
}   // namespace ns_Script_CaptureNextFrameGPU

// @f4 0x14052cac0
namespace ns_Script_TogglePreCulling {
extern "C" bool BSPreCulledObjects_QWantEnabled();
extern "C" void BSPreCulledObjects_SetWantEnabled(bool value);
extern "C" bool BSPreCulledObjects_QTempDisabled();
extern "C" bool BSPreCulledObjects_QEnabled();
extern "C" void ConsoleLog_PrintLine(void* self, const char* fmt, ...);
extern "C" void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern "C" const char str_Pre_culling_now_enabled_But_disabled_for[];

extern "C" bool Script_TogglePreCulling()
{
    bool v = BSPreCulledObjects_QWantEnabled();
    BSPreCulledObjects_SetWantEnabled(!v);
    if (BSPreCulledObjects_QWantEnabled() && BSPreCulledObjects_QTempDisabled()) {
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Pre_culling_now_enabled_But_disabled_for);
        return true;
    }
    void* logger = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
    const char* state = BSPreCulledObjects_QEnabled() ? "enabled" : "disabled";
    ConsoleLog_PrintLine(logger, "Pre-culling now %s.", state);
    return true;
}
}   // namespace ns_Script_TogglePreCulling

// @f4 0x14052cb50
namespace ns_Script_HideNonOccluders {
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

class TES;
class PlayerCharacter;
class NiAVObject;

extern TES* tes_2;              // the world/cell manager
extern PlayerCharacter* pPlayer_2;  // the player

// An RGBA color.
struct HideNonOccludersColor {
    float r;  // 00
    float g;  // 04
    float b;  // 08
    float a;  // 0C
};

// What the inner callback works with: the mode and the two colors.
struct HideNonOccludersInner {
    uint32_t* mode;                 // 00
    HideNonOccludersColor* normal;  // 08
    HideNonOccludersColor* faded;   // 10
};

// What the outer callback works with: the occluder name and the inner capture.
struct HideNonOccludersOuter {
    void* name;                     // 00
    HideNonOccludersInner* inner;   // 08
};

// The scene array the cell keeps (+0x58: data, +0x68: count).
struct HideNonOccludersArray {
    NiAVObject** data;  // 00
    uint64_t unk08;     // 08
    uint32_t size;      // 10
};

void* BSFixedString_ctor_char(void* string, const char* text);  // makes a string from text; returns it
void BSFixedString_dtor(void* string);                     // destroys the string
void BSVisit_TraverseScenegraphAVObjects_lambda_509520d7(NiAVObject* root, HideNonOccludersOuter* capture);  // walks a scene tree with the callback
char* TESObjectCELL_GetPortalGraph(void* cell);                      // the cell's loaded data

// A reference's parent cell (+0xB8).
inline void* ParentCellOf(const void* ref)
{
    return *reinterpret_cast<void* const*>(static_cast<const char*>(ref) + 0xB8);
}

// The first object of the array, or NULL when it is empty.
inline NiAVObject** BeginOf(HideNonOccludersArray* array)
{
    return array->size == 0 ? 0 : array->data;
}

// One past the last object of the array, or NULL when it is empty.
inline NiAVObject** EndOf(HideNonOccludersArray* array)
{
    return array->size == 0 ? 0 : array->data + array->size;
}

// src: STRING "HideNonOccluders" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Runs the non-occluder fade (objects not named "UTNT") over the world scene root and over every object of the
// player's cell, with the given mode.
bool Cmd_HideNonOccluders_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                  TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                  ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t mode = 0;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &mode)) {
        return false;
    }
    HideNonOccludersColor faded = { 1.0f, 1.0f, 1.0f, 0.5f };
    HideNonOccludersColor normal = { 1.0f, 1.0f, 1.0f, 1.0f };
    void* name;
    BSFixedString_ctor_char(&name, "UTNT");
    HideNonOccludersInner inner = { &mode, &normal, &faded };
    HideNonOccludersOuter outer = { &name, &inner };
    BSVisit_TraverseScenegraphAVObjects_lambda_509520d7(*reinterpret_cast<NiAVObject**>(reinterpret_cast<char*>(tes_2) + 0x20), &outer);
    HideNonOccludersArray* objects = reinterpret_cast<HideNonOccludersArray*>(TESObjectCELL_GetPortalGraph(ParentCellOf(pPlayer_2)) + 0x58);
    for (NiAVObject** it = BeginOf(objects), **end = EndOf(objects); it != end; ++it) {
        BSVisit_TraverseScenegraphAVObjects_lambda_509520d7(*it, &outer);
    }
    BSFixedString_dtor(&name);
    return true;
}
}   // namespace ns_Script_HideNonOccluders

// @f4 0x14052ccb0
namespace ns_Script_ToggleContextRollOptim {
extern bool BSGraphics_Renderer_bContextRollOptimEnabledS;
extern const char str_Context_roll_optim_is_now_enabled[];
extern const char str_Context_roll_optim_is_now_disabled[];
extern void *BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern void ConsoleLog_PrintLine(void *console, const char *text);
// src: STRING Context roll optim; reasoned toggle and console confirmation.
bool ToggleContextRollOptimization() {
  BSGraphics_Renderer_bContextRollOptimEnabledS = !BSGraphics_Renderer_bContextRollOptimEnabledS;
  if (BSGraphics_Renderer_bContextRollOptimEnabledS)
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Context_roll_optim_is_now_enabled);
  else
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Context_roll_optim_is_now_disabled);
  return true;
}
}   // namespace ns_Script_ToggleContextRollOptim

// @f4 0x14052ccf0
namespace ns_Script_SendDialogueEventFunction {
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
class BGSLocation;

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

// The reference as an actor (form type 0x41), or NULL.
inline Actor* AsActor(TESObjectREFR* ref)
{
    return reinterpret_cast<const uint8_t*>(ref)[0x1A] == 0x41 ? reinterpret_cast<Actor*>(ref) : NULL;
}

extern uint32_t BGSDialogueEvent_uiIndex;  // the dialogue event type sent here

BGSLocation* TESObjectREFR_GetCurrentLocation(TESObjectREFR* ref);                                                 // the reference's current location
void BGSDialogueEvent_ctor(void* event, BGSLocation* location, TESObjectREFR* speaker, TESObjectREFR* target);  // builds a dialogue event
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();                                                                          // the story event manager
void BGSStoryEventManager_AddEvent(void* manager, uint32_t eventType, void* event);                             // sends a story event

// src: STRING "SendDialogueEvent" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Sends a dialogue story event from the calling actor to the given target at the actor's current location and, when
// console echo is on, reports it by editor IDs.
bool Cmd_SendDialogueEvent_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESObjectREFR* target = NULL;
    if (Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &target) &&
        refObject && AsActor(refObject)) {
        void* event[3];
        BGSDialogueEvent_ctor(event, TESObjectREFR_GetCurrentLocation(refObject), refObject, target);
        BGSStoryEventManager_AddEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), BGSDialogueEvent_uiIndex, event);
        if (Script_m_bSystemOutput && target) {
            const char* where = TESObjectREFR_GetCurrentLocation(refObject)
                                    ? reinterpret_cast<TESFormVirtuals58*>(TESObjectREFR_GetCurrentLocation(refObject))->GetFormEditorID()
                                    : "NONE";
            ConsoleLog* console = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            console->ConsoleLog_PrintLine("DialogueEvent in '%s' for '%s' and '%s'", where,
                                   reinterpret_cast<TESFormVirtuals58*>(refObject)->GetFormEditorID(),
                                   reinterpret_cast<TESFormVirtuals58*>(target)->GetFormEditorID());
        }
    }
    return true;
}
}   // namespace ns_Script_SendDialogueEventFunction

// @f4 0x14052ce50
namespace ns_Script_SetForceSpeechChallengeSucceedFunction {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: the owner of the speech challenge debug switches
struct SpeechChallengeSettings {
    uint8_t pad00[0x57];
    bool m_alwaysSucceed;               // 57
    bool m_alwaysFail;                  // 58
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

extern SpeechChallengeSettings* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: SetForceSpeechChallengeAlwaysSucceed)
bool Cmd_SetForceSpeechChallengeAlwaysSucceed_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result,
    uint32_t& opcodeOffset)
{
    int32_t enable = 0;
    if (Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &enable)) {
        SpeechChallengeSettings* settings = BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
        if (enable > 0) {
            settings->m_alwaysSucceed = true;
            settings->m_alwaysFail = false;
        } else {
            settings->m_alwaysSucceed = false;
        }
        if (Script_m_bSystemOutput)
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Speech Challange Always Succeed is %s", enable ? "On" : "Off");
    }
    return true;
}
}   // namespace ns_Script_SetForceSpeechChallengeSucceedFunction

// @f4 0x14052cf10
namespace ns_Script_SetForceSpeechChallengeFailFunction {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: the owner of the speech challenge debug switches
struct SpeechChallengeSettings {
    uint8_t pad00[0x57];
    bool m_alwaysSucceed;               // 57
    bool m_alwaysFail;                  // 58
};

// stand-in: the console log
class ConsoleLog {
public:
    void ConsoleLog_PrintLine(const char* format, ...);    // prints a line to the console
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

extern SpeechChallengeSettings* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: SetForceSpeechChallengeAlwaysFail)
bool Cmd_SetForceSpeechChallengeAlwaysFail_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result,
    uint32_t& opcodeOffset)
{
    int32_t enable = 0;
    if (Script_ParseParameters(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &enable)) {
        SpeechChallengeSettings* settings = BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
        if (enable > 0) {
            settings->m_alwaysSucceed = false;
            settings->m_alwaysFail = true;
        } else {
            settings->m_alwaysFail = false;
        }
        if (Script_m_bSystemOutput)
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Speech Challange Always Fail is %s", enable ? "On" : "Off");
    }
    return true;
}
}   // namespace ns_Script_SetForceSpeechChallengeFailFunction

// @f4 0x14052cfd0
namespace ns_Script_RunMaterialsAnalysis {
// Always true (a trivial override).
bool Script_RunMaterialsAnalysis()
{
    return true;
}
}   // namespace ns_Script_RunMaterialsAnalysis

// @f4 0x14052cfe0
namespace ns_Script_CaptureMessages {
// Always true (a trivial override).
bool Script_CaptureMessages()
{
    return true;
}
}   // namespace ns_Script_CaptureMessages

// @f4 0x14052cff0
namespace ns_Script_ToggleDynamicObjectQueryManagerFunction {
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

bool BSDynamicObjectQueryManager_QEnabled();             // whether the dynamic object query manager is enabled
void BSDynamicObjectQueryManager_SetEnabled(bool enable);  // turns it on or off

// src: STRING "ToggleDOQM" (short name "tDOQM", help "Toggles the dynamic object query manager on or off"), opcode 0x2f9; this is the command's execute function.
// Turns the dynamic object query manager on or off and reports the new state on the console.
bool Script_ToggleDynamicObjectQueryManagerFunction(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    bool enable = !BSDynamicObjectQueryManager_QEnabled();
    BSDynamicObjectQueryManager_SetEnabled(enable);
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("The dynamic object query manager is %s", enable ? "ON" : "OFF");
    return true;
}
}   // namespace ns_Script_ToggleDynamicObjectQueryManagerFunction

// @f4 0x14052d040
namespace ns_Script_ScrapAllFunction {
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

void Workshop_ScrapAll(uint32_t* scrapped, uint32_t* stored);  // scraps every eligible reference in the loaded area

// src: STRING "ScrapAll" (help "Scraps all eligible references in the loaded area."), opcode 0x2fa; this is the command's execute function.
// Scraps everything eligible nearby and reports how many references were scrapped and stored.
bool Script_ScrapAllFunction(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    uint32_t scrapped = 0;
    uint32_t stored = 0;
    Workshop_ScrapAll(&scrapped, &stored);
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("References Scrapped: %u Stored: %u.", scrapped, stored);
    return true;
}
}   // namespace ns_Script_ScrapAllFunction

// @f4 0x14052d090
namespace ns_Script_GetBudgetCountsFunction {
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

void Workshop_GetLoadedCounts(uint32_t* draws, uint32_t* triangles);  // counts draws and triangles in the loaded area

// src: STRING "GetBudgetCounts" (help "Gets the counts of draws and triangles in the loaded area for Workshop budget definition."), opcode 0x2fb; this is the command's execute function.
// Reports the draw and triangle counts used to define workshop budgets.
bool Script_GetBudgetCountsFunction(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    uint32_t draws = 0;
    uint32_t triangles = 0;
    Workshop_GetLoadedCounts(&draws, &triangles);
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Draws: %u Triangles: %u", draws, triangles);
    return true;
}
}   // namespace ns_Script_GetBudgetCountsFunction

// @f4 0x14052d0e0
namespace ns_Script_CalculateWorkshopBudgetFunction {
uint64_t Workshop_GetLoadedCounts(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t Workshop_ScrapAll(uint64_t, uint64_t);
uint64_t TaskQueueInterface_QueueGetWorkshopBudgetCounts(uint64_t, uint32_t, uint32_t, uint32_t, uint32_t);

extern uint64_t TaskQueueInterface_pInstance;

uint8_t Script_CalculateWorkshopBudgetFunction(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    uint32_t outputValue1;
    uint32_t outputValue2;
    uint32_t outputValue3;
    uint32_t outputValue4;
    outputValue4 = 0;
    outputValue3 = 0;
    Workshop_GetLoadedCounts(reinterpret_cast<uintptr_t>(&outputValue4), reinterpret_cast<uintptr_t>(&outputValue3), arg3, arg4);
    outputValue2 = 0;
    outputValue1 = 0;
    Workshop_ScrapAll(reinterpret_cast<uintptr_t>(&outputValue2), reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value7 = outputValue1;
    const uint32_t value8 = outputValue2;
    const uint32_t value9 = outputValue3;
    const uint32_t value10 = outputValue4;
    const uint64_t value11 = TaskQueueInterface_pInstance;
    TaskQueueInterface_QueueGetWorkshopBudgetCounts(value11, value10, value9, value8, value7);
    return 1;
}
}   // namespace ns_Script_CalculateWorkshopBudgetFunction

// @f4 0x14052d150
namespace ns_Script_ToggleLookAtDebugFunction {
// Always true (a trivial override).
bool Script_ToggleLookAtDebugFunction()
{
    return true;
}
}   // namespace ns_Script_ToggleLookAtDebugFunction

// @f4 0x14052d160
namespace ns_Script_ToggleMTAFunction {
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

bool BSMTAManager_QEnabled();             // whether multi-threaded accumulation is enabled
void BSMTAManager_SetEnabled(bool enable);  // turns it on or off

// src: STRING "ToggleMTA" (short name "tMTA", help "Toggles the multi-thread accumulation on or off"), opcode 0x302; this is the command's execute function.
// Turns multi-threaded accumulation on or off and reports the new state on the console.
bool Script_ToggleMTAFunction(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    bool enable = !BSMTAManager_QEnabled();
    BSMTAManager_SetEnabled(enable);
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Multi-threaded accumulation is %s", enable ? "ON" : "OFF");
    return true;
}
}   // namespace ns_Script_ToggleMTAFunction

// @f4 0x14052d1b0
namespace ns_Script_SetVoiceTypeFunction {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESForm;
class ExtraDataList;

class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void AddChange(uint32_t changeFlags);

    void* sourceFiles;          // 08
    uint32_t flags;             // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1A
    uint8_t unk1B[0x100 - 0x1B];
    ExtraDataList* extraList;   // 100
};


// Reads the command's parameters; the trailing arguments receive the parsed values.
bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t* opcodeOffsetPtr,
                   TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* script, ScriptLocals* locals, ...);
// Sets (or replaces) the voice type extra data on a reference's extra list.
void ExtraDataList_SetOverrideVoiceType(ExtraDataList* extraList, TESForm* voiceType);

// Console/script command "SetVoiceType" (short name "svt"): gives the actor a new voice type.
bool Cmd_SetVoiceType_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
                              TESObjectREFR* containingObj, Script* script, ScriptLocals* locals, float& result,
                              uint32_t& opcodeOffsetPtr)  // src: STRING "SetVoiceType"
{
    bool succeeded = true;
    if (thisObj)
    {
        TESObjectREFR* actor = thisObj->formType == 0x41 ? thisObj : 0;
        if (actor)
        {
            TESForm* voiceType = 0;
            succeeded = Script_ParseParameters(paramInfo, scriptData, &opcodeOffsetPtr, thisObj, containingObj, script, locals, &voiceType);
            if (succeeded)
            {
                ExtraDataList_SetOverrideVoiceType(actor->extraList, voiceType);
                actor->AddChange(0x80000000);
            }
        }
    }
    return succeeded;
}
}   // namespace ns_Script_SetVoiceTypeFunction

// @f4 0x14052d260
namespace ns_Script_CommandedActivate {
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
class PlayerCharacter;

extern PlayerCharacter* pPlayer_2;  // the player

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

// The reference as an actor (form type 0x41), or NULL.
inline Actor* AsActor(TESObjectREFR* ref)
{
    return reinterpret_cast<const uint8_t*>(ref)[0x1A] == 0x41 ? reinterpret_cast<Actor*>(ref) : NULL;
}

// A form's id (+0x14).
inline uint32_t FormIDOf(const void* form)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const char*>(form) + 0x14);
}

void* TESObjectREFR_GetExtraData(TESObjectREFR* ref, uint8_t type);                 // the reference's extra data of a type (0x21: ownership)
void Actor_SetCommandState(Actor* actor, bool commandable, bool unk);          // sets whether the actor accepts commands
void PlayerCharacter_SetCurrentCommandTarget(PlayerCharacter* player, TESObjectREFR* target);    // commands the player's follower to a target
void PlayerCharacter_EvaluateAndSetCommandTypeForTarget(PlayerCharacter* player, TESObjectREFR* target);    // and to activate it
void PlayerCharacter_SayCommand(PlayerCharacter* player);                           // issues the command
void PlayerCharacter_SetActorDoingPlayerCommand(PlayerCharacter* player, void* unk);                // ends command mode

// src: STRING "CommandedActivate" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Makes the calling actor commandable and orders it to activate the given reference, unless the reference has an
// owner the actor would need; result is 1 when the command was issued.
bool Cmd_CommandedActivate_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    result = 0.0f;
    TESObjectREFR* target = NULL;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &target)) {
        return false;
    }
    if (refObject && target) {
        Actor* actor = AsActor(refObject);
        if (actor) {
            if (TESObjectREFR_GetExtraData(target, 0x21)) {
                ConsoleLog* console = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
                console->ConsoleLog_PrintLine("Commanded actor %s (%08x) cannot use %s (%08x) because they do not own it. Use ClearOwnership on it first",
                                       reinterpret_cast<TESFormVirtuals58*>(actor)->GetFormEditorID(), FormIDOf(actor),
                                       reinterpret_cast<TESFormVirtuals58*>(target)->GetFormEditorID(), FormIDOf(target));
                return true;
            }
            Actor_SetCommandState(actor, true, false);
            PlayerCharacter_SetCurrentCommandTarget(pPlayer_2, target);
            PlayerCharacter_EvaluateAndSetCommandTypeForTarget(pPlayer_2, target);
            PlayerCharacter_SayCommand(pPlayer_2);
            PlayerCharacter_SetActorDoingPlayerCommand(pPlayer_2, NULL);
            result = 1.0f;
        }
    }
    return true;
}
}   // namespace ns_Script_CommandedActivate

// @f4 0x14052d3f0
namespace ns_Script_StoreInWorkshopFunction {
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

class TESForm;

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

// A form's id (+0x14).
inline uint32_t FormIDOf(const void* form)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const char*>(form) + 0x14);
}

bool Workshop_IsWorkshopActi(TESObjectREFR* ref);                                  // whether the reference is a workshop
void* Workshop_GetRecipe_uint(uint32_t formID);                                     // the constructible recipe that makes a form
void Workshop_AddStoredItem(TESObjectREFR* workshop, TESForm* item, uint32_t count);  // adds items to the workshop storage

// src: STRING "StoreInWorkshop" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Stores a number of items (default 1) in the calling workshop, provided the item has a recipe, and reports it.
bool Cmd_StoreInWorkshop_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                 TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                 ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    result = 0.0f;
    TESForm* item = NULL;
    uint32_t count = 1;
    if (!Script_ParseParameters(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &item, &count)) {
        return false;
    }
    if (refObject && Workshop_IsWorkshopActi(refObject) && item) {
        if (!Workshop_GetRecipe_uint(FormIDOf(item))) {
            ConsoleLog* console = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            console->ConsoleLog_PrintLine("%08x(%s) has no recipe; cannot be stored.", FormIDOf(item),
                                   reinterpret_cast<TESFormVirtuals58*>(item)->GetFormEditorID());
            return false;
        }
        Workshop_AddStoredItem(refObject, item, count);
        const uint32_t workshopID = FormIDOf(refObject);
        ConsoleLog* console = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
        console->ConsoleLog_PrintLine("%08x(%s) x %u stored in Workshop %08x(%s).", FormIDOf(item),
                               reinterpret_cast<TESFormVirtuals58*>(item)->GetFormEditorID(), count, workshopID,
                               reinterpret_cast<TESFormVirtuals58*>(refObject)->GetFormEditorID());
        return true;
    }
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("StoreInWorkshop not provided a valid parameters.");
    return false;
}
}   // namespace ns_Script_StoreInWorkshopFunction

// @f4 0x14052d590
namespace ns_Script_ExportInstanceNamingRulesFunction {
// src: reasoned name

void BGSInstanceNamingRules_Export();

bool Script_ExportInstanceNamingRulesFunction()
{
    BGSInstanceNamingRules_Export();
    return 1;
}
}   // namespace ns_Script_ExportInstanceNamingRulesFunction

// @f4 0x14052d5b0
namespace ns_Script_GetOrbisModInfoFunction {
// Always true (a trivial override).
bool Script_GetOrbisModInfoFunction()
{
    return true;
}
}   // namespace ns_Script_GetOrbisModInfoFunction

// @f4 0x14052d5c0
namespace ns_Script_SetConsoleOutputFileFunction {
struct ScriptParameters;
struct Script;
struct ScriptLocals;
struct ObjectReference;
struct ScriptLog;

extern __declspec(thread) bool Script_m_bSystemOutput;
extern ScriptLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

bool Script_ParseParameters(const ScriptParameters* parameters, const uint8_t* bytecode,
    uint32_t* offset, ObjectReference* subject, ObjectReference* container, Script* script,
    ScriptLocals* locals, ...);
void ConsoleLog_PrintLine(ScriptLog* log, const char* format, ...);

bool Script_SetConsoleOutputFileFunction(const ScriptParameters* parameters, const uint8_t* bytecode,
    ObjectReference* subject, ObjectReference* container, Script* script,
    ScriptLocals* locals, float* result, uint32_t* offset)
{
    char filename[260];
    const bool parsed = Script_ParseParameters(parameters, bytecode, offset, subject, container,
        script, locals, filename);
    if (!parsed)
        return parsed;

    if (filename[0] && filename[0] != '0')
    {
        if (Script_m_bSystemOutput)
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "SetConsoleOutputFilename >> '%s'", filename);
    }
    else
    {
        if (Script_m_bSystemOutput)
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "SetConsoleOutputFilename >> OUTPUT_DISABLED");
    }
    return true;
}
}   // namespace ns_Script_SetConsoleOutputFileFunction

// @f4 0x14052d6a0
namespace ns_Script_ForceFileCacheFunction {
// Always true (a trivial override).
bool Script_ForceFileCacheFunction()
{
    return true;
}
}   // namespace ns_Script_ForceFileCacheFunction
