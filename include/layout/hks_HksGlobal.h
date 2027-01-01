// hkbInternal::hks::HksGlobal: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/hkbInternal_HksCompilerSettings.h"
#include "layout/hks_GarbageCollector.h"
#include "layout/hks_MemoryManager.h"
#include "layout/hks_StringTable.h"

namespace layout {
struct hks_HksGlobal
{
    hks_MemoryManager m_memory;   // 0x00
    hks_GarbageCollector m_collector;   // 0x58
    hks_StringTable m_stringTable;   // 0x1a8
    int m_bytecodeSharingMode;   // 0x1c0
    char pad1c4[0x394];
    hkbInternal_HksCompilerSettings m_compilerSettings;   // 0x558
    char pad580[0x10];
    int m_heapAssertionFrequency;   // 0x590
    int m_heapAssertionCount;   // 0x594
    char pad598[0x10];
};   // 0x5a8
}
