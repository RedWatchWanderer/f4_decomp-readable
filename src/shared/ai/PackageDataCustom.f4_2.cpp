// Functions of shared/ai/PackageDataCustom in the original source (src: PDB 1.10.155): what the procedure classes get from the shared definition.
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/BGSProcedureBase.h"
#include "types/BGSProcedureDone.h"
#include "types/BGSProcedureFollow.h"
#include "types/BGSProcedureFollowTo.h"

// @f4 0x140722680  shared/ai/BGSProcedure.h:289
BGSProcedureBase::ParameterArray& BGSProcedureBase::QParameters()
{
    return Parameters;
}

// @f4 0x142a62de0  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName;

// @f4 0x142a62e00  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureFollowParamTypes>::ProcedureTypeName;

// @f4 0x142a62e20  shared/ai/BGSProcedure.h:361
template BSFixedString BGSProcedureTyped<BGSProcedureBase, kProcedureFollowToParamTypes>::ProcedureTypeName;

// @f4 0x142bbcbf0
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bbcc00
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureFollowParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.

// @f4 0x142bbcc10
// The destructor of BGSProcedureTyped<BGSProcedureBase, kProcedureFollowToParamTypes>::ProcedureTypeName at the end of the program: made by the compiler.
