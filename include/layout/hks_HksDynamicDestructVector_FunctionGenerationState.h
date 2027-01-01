// hkbInternal::hks::HksDynamicDestructVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState,4,4>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct CodeGenerator_FunctionGenerationState;
struct HksDynamicVector_Node;

struct hks_HksDynamicDestructVector_FunctionGenerationState
{
    char pad00[0x7860];
    HksDynamicVector_Node* m_firstNode;   // 0x7860
    char pad7868[0x8];
    CodeGenerator_FunctionGenerationState* m_bufferCurrentPlace;   // 0x7870
    CodeGenerator_FunctionGenerationState* m_bufferNextPlace;   // 0x7878
    char pad7880[0x8];
};   // 0x7888
}
