// hkbInternal::hks::CodeGenerator: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/hkbInternal_HksCompilerSettings.h"
#include "layout/hks_HksDynamicDestructVector_ConstructorState.h"
#include "layout/hks_HksDynamicDestructVector_FunctionGenerationState.h"
#include "layout/hks_StructProto.h"

namespace layout {
struct hkbInternal_lua_State;
struct hks_Method;

struct hks_CodeGenerator
{
    char pad00[0x10];
    hkbInternal_lua_State* m_state;   // 0x10
    char pad18[0x10];
    hkbInternal_HksCompilerSettings m_settings;   // 0x28
    hks_HksDynamicDestructVector_ConstructorState m_tableConstructors;   // 0x50
    char pad4d8[0x88];
    hks_HksDynamicDestructVector_FunctionGenerationState m_fungenStack;   // 0x560
    char pad7de8[0x8];
    hks_Method* m_parseResult;   // 0x7df0
    hks_StructProto m_structProto;   // 0x7df8
    char pad7e30[0x14f0];
};   // 0x9320
}
