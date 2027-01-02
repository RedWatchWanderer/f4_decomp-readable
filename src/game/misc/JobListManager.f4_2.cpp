// Functions of game/misc/JobListManager in the original source (src: PDB 1.10.155): what the procedure classes get from the shared definition.
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/BGSProcedureDone.h"
#include "types/BGSProcedureRange.h"

// @f4 0x142a9b450  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName;

// @f4 0x142a9b470  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureRangeParamTypes>::ProcedureTypeName;

// @f4 0x142bd7780
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bd7790
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureRangeParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.
