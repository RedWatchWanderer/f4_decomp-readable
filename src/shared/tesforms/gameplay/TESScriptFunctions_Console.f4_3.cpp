// Functions of shared/tesforms/gameplay/TESScriptFunctions_Console in the original source (src: PDB 1.10.155): what the procedure classes get from the shared definition.
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/BGSProcedureDone.h"
#include "types/BGSProcedureSandbox.h"

// @f4 0x1429d1f20  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName;

// @f4 0x1429d1f40  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureSandboxParamTypes>::ProcedureTypeName;

// @f4 0x142b6c9f0
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142b6ca00
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureSandboxParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.
