// hkbInternal::hks::Preprocessor::Action: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/hks_CompilerToken.h"

namespace layout {
struct Preprocessor_Action
{
    int m_type;   // 0x00
    unsigned int m_currentLine;   // 0x04
    unsigned int m_lastLine;   // 0x08
    char pad0c[0x4];
    hks_CompilerToken m_token;   // 0x10
    char pad20[0x10];
};   // 0x30
}
