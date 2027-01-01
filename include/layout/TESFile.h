// TESFile: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/FILE_HEADER.h"
#include "layout/FORM.h"

namespace layout {
struct BSFile;

struct TESFile
{
    int m_lastError;   // 0x00
    char pad04[0x4c];
    BSFile* m_pFile;   // 0x50
    char pad58[0x244];
    FORM m_currentform;   // 0x29c
    int m_currentchunkID;   // 0x2b4
    unsigned int m_actualChunkSize;   // 0x2b8
    char pad2bc[0x4];
    unsigned int m_fileoffset;   // 0x2c0
    unsigned int m_formoffset;   // 0x2c4
    char pad2c8[0x4];
    FORM m_saveform;   // 0x2cc
    unsigned int m_saveformoffset;   // 0x2e4
    unsigned int m_savechunkoffset;   // 0x2e8
    char pad2ec[0x3c];
    FILE_HEADER fileHeaderInfo;   // 0x328
    unsigned int m_Flags;   // 0x334
    char pad338[0x20];
    unsigned int iMasterCount;   // 0x358
    char pad35c[0x14];
    unsigned char cCompileIndex;   // 0x370
    char pad371[0x1];
    unsigned short sSmallFileCompileIndex;   // 0x372
    char pad374[0x4c];
};   // 0x3c0
}
