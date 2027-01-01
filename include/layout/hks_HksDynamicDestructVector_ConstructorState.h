// hkbInternal::hks::HksDynamicDestructVector<hkbInternal::hks::CodeGenerator::ConstructorState,4,2>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct CodeGenerator_ConstructorState;

struct hks_HksDynamicDestructVector_ConstructorState
{
    char pad00[0x470];
    CodeGenerator_ConstructorState* m_bufferCurrentPlace;   // 0x470
    char pad478[0x10];
};   // 0x488
}
