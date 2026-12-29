// hkTrackerSnapshot: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkMemorySnapshot.h"

class hkMemoryAllocator;
struct hkResult;

class hkTrackerSnapshot
{
public:
    hkResult checkConsistent() const;

    hkMemoryAllocator *m_mem;   // 0x0
    __declspec(align(8)) uint8_t m_classAllocations[0x10];   // hkArrayBase<hkDefaultMemoryTracker::ClassAlloc>, 0x8
    hkMemorySnapshot m_rawSnapshot;   // 0x18
    __declspec(align(8)) uint8_t m_memSysStatistics[0x10];   // hkArrayBase<char>, 0x78
};   // 0x88
