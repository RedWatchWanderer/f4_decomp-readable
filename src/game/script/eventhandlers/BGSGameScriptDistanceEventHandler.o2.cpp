// Functions of game/script/eventhandlers/BGSGameScriptDistanceEventHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x142bfbbf0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptDistanceEventHandler {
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
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptDistanceEventHandler()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptDistanceEventHandler

// @f4 0x142bfbc50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptDistanceEventHandler {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptDistanceEventHandler()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptDistanceEventHandler

// @f4 0x142bfbc60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptDistanceEventHandler_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptDistanceEventHandler_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptDistanceEventHandler_2

// @f4 0x142bfbc70
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptDistanceEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSGameScriptDistanceEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptDistanceEventHandler() { BSFixedString_dtor(&sBaseObjectNameC_BGSGameScriptDistanceEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptDistanceEventHandler

// @f4 0x142bfbc80
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptDistanceEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSGameScriptDistanceEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptDistanceEventHandler() { BSFixedString_dtor(&sEmptyStateNameC_BGSGameScriptDistanceEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptDistanceEventHandler

// @f4 0x142bfbc90
namespace ns_atexit_sOnDistanceGreaterThanEvent {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnDistanceGreaterThanEvent;
void BSFixedString_dtor(void *object);

void atexit_sOnDistanceGreaterThanEvent() { BSFixedString_dtor(&sOnDistanceGreaterThanEvent); }
}   // namespace ns_atexit_sOnDistanceGreaterThanEvent

// @f4 0x142bfbca0
namespace ns_atexit_sOnDistanceLessThanEvent {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnDistanceLessThanEvent;
void BSFixedString_dtor(void *object);

void atexit_sOnDistanceLessThanEvent() { BSFixedString_dtor(&sOnDistanceLessThanEvent); }
}   // namespace ns_atexit_sOnDistanceLessThanEvent

// @f4 0x142bfbcb0
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptDistanceEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSGameScriptDistanceEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptDistanceEventHandler() { BSFixedString_dtor(&sSelfVarNameC_BGSGameScriptDistanceEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptDistanceEventHandler

// @f4 0x142bfbcc0
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptDistanceEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSGameScriptDistanceEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptDistanceEventHandler() { BSFixedString_dtor(&sStateVarNameC_BGSGameScriptDistanceEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptDistanceEventHandler

// @f4 0x142bfbcd0
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptDistanceEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSGameScriptDistanceEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptDistanceEventHandler() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSGameScriptDistanceEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptDistanceEventHandler

// @f4 0x142bfbce0
namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSGameScriptDistanceEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_BGSGameScriptDistanceEventHandler;
void BSFixedString_dtor(void *object);

void atexit_ScriptShared_sUserFlagConditional_BGSGameScriptDistanceEventHandler() { BSFixedString_dtor(&sUserFlagConditional_BGSGameScriptDistanceEventHandler); }
}   // namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSGameScriptDistanceEventHandler
