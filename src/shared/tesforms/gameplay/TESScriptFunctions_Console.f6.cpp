// Functions of shared/tesforms/gameplay/TESScriptFunctions_Console in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1405296a0
namespace ns_Script_ForceOutOfMemory {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class Script {
public:
    static bool ForceOutOfMemory(SCRIPT_PARAMETER const* apParameters, char const* apCompiledParams,
                                 TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
                                 Script* apScript, ScriptLocals* apScriptLocals,
                                 float& afReturnValue, unsigned int& auiOffset);
};

// src: PC_PDB_2019 0x1405296a0
bool Script::ForceOutOfMemory(SCRIPT_PARAMETER const* apParameters, char const* apCompiledParams,
                              TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
                              Script* apScript, ScriptLocals* apScriptLocals,
                              float& afReturnValue, unsigned int& auiOffset) {
    return true;
}
}   // namespace ns_Script_ForceOutOfMemory
