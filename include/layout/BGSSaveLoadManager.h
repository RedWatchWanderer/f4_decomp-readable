// BGSSaveLoadManager: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSTArray_BGSSaveLoadFileEntry.h"
#include "layout/BSTHashMap_unsigned_int64.h"

namespace layout {
struct BGSSaveLoadManager
{
    char pad00[0x8];
    BSTArray_BGSSaveLoadFileEntry SaveGameListA;   // 0x08
    bool bIsSaveListBuilt;   // 0x20
    char pad21[0x3];
    unsigned int iSaveGameCount;   // 0x24
    char pad28[0x14];
    bool bSimulatedMode;   // 0x3c
    char pad3d[0x23];
    char* pMostRecentSaveGame;   // 0x60
    int iMostRecentSaveGameDeviceID;   // 0x68
    char pad6c[0x4];
    BSTHashMap_unsigned_int64 PlayerIDNameMap;   // 0x70
    char pada0[0x88];
    bool bHasSaveData;   // 0x128
    char pad129[0x857];
};   // 0x980
}
