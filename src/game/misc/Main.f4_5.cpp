// Functions of game/misc/Main in the original source (src: PDB 1.10.155): what the procedure classes get from the shared definition.
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/BGSProcedureDone.h"
#include "types/BGSProcedureRange.h"
#include "types/BGSProcedureSandbox.h"

// @f4 0x142a9f3a0  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName;

// @f4 0x142a9f3c0  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureRangeParamTypes>::ProcedureTypeName;

// @f4 0x142a9f3e0  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureSandboxParamTypes>::ProcedureTypeName;

// @f4 0x142bd9800
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bd9810
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureRangeParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bd9820
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureSandboxParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.
