// Functions of shared/tesforms/gameplay/TESScriptVariable in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1405581d0
// The sub-object comparator.  src: traced callee
extern "C" bool BSStringT_char_1_DynamicMemoryManagementPol_operator_ne_TESScriptVariable(void* a1, void* a2);

// The compared object.  src: reasoned name
struct ScriptVariable {
    uint32_t data_uiID;        // +0x00
    float data_fValue;           // +0x04
    uint8_t data_bIsInteger;        // +0x08
    uint8_t m_pad009[7];
    uint8_t m_subField10[0x10]; // +0x10
};

// Reports whether the objects differ.  src: reasoned name
bool ScriptVariable_Compare(ScriptVariable* self, ScriptVariable* other)
{
    if (!other)
        return true;

    if (self->data_bIsInteger != other->data_bIsInteger)
        return true;
    if (self->data_uiID != other->data_uiID)
        return true;
    if (self->data_fValue != other->data_fValue)
        return true;

    return BSStringT_char_1_DynamicMemoryManagementPol_operator_ne_TESScriptVariable(self->m_subField10, other->m_subField10) != 0;
}
