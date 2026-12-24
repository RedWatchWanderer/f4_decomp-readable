// Functions of shared/tesforms/gameplay/TESScriptVariable in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1405581d0
namespace ns_ScriptVariable_Compare {
// The sub-object comparator.  src: traced callee
extern "C" bool BSStringT_char_1_DynamicMemoryManagementPol_operator_ne_BSStringT_char_1_DynamicMemoryManagementPol(void* a1, void* a2);

// The compared object.  src: reasoned name
struct CompareObject {
    uint32_t m_uField0;        // +0x00
    float m_fField4;           // +0x04
    uint8_t m_ucField8;        // +0x08
    uint8_t m_pad009[7];
    uint8_t m_subField10[0x10]; // +0x10
};

// Reports whether the objects differ.  src: reasoned name
bool ScriptVariable_Compare(CompareObject* self, CompareObject* other)
{
    if (!other)
        return true;

    if (self->m_ucField8 != other->m_ucField8)
        return true;
    if (self->m_uField0 != other->m_uField0)
        return true;
    if (self->m_fField4 != other->m_fField4)
        return true;

    return BSStringT_char_1_DynamicMemoryManagementPol_operator_ne_BSStringT_char_1_DynamicMemoryManagementPol(self->m_subField10, other->m_subField10) != 0;
}
}   // namespace ns_ScriptVariable_Compare
