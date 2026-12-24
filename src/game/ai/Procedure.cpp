// Functions of game/ai/Procedure in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"

// @f4 0x140f02c80
namespace ns_Procedure_GetProcedureCount {
extern const int8_t ProcedureCount_2[]; // a per-kind table (52 entries)

// Reasoned: the table entry for a kind, or -1 out of range.
int32_t Procedure_GetProcedureCount(int32_t kind)
{
    if ((uint32_t)kind <= 0x33)
        return ProcedureCount_2[kind];
    return -1;
}
}   // namespace ns_Procedure_GetProcedureCount
