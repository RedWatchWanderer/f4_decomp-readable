// Functions of shared/ai/Package in the original source (src: PDB 1.10.155): what the procedure classes get from the shared definition.
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/BGSProcedureDone.h"
#include "types/BGSProcedureHoldPosition.h"

// @f4 0x142a62770  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName;

// @f4 0x142a62790  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureHoldPositionParamTypes>::ProcedureTypeName;

// @f4 0x142bbc870
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bbc880
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureHoldPositionParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.
