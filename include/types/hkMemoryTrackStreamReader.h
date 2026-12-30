// hkMemoryTrackStreamReader: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkStreamReader.h"

class hkBool;
class hkMemoryTrack;

class hkMemoryTrackStreamReader : public hkStreamReader
{
public:
    virtual ~hkMemoryTrackStreamReader();
    virtual int read(void *, int);
    virtual int skip(int);
    virtual hkBool isOk() const;

    const hkMemoryTrack *m_track;   // 0x10
    int m_overflowOffset;   // 0x18
    int m_memType;   // 0x1c
    bool m_unloadSectorsAfterRead;   // 0x20
};   // 0x28
