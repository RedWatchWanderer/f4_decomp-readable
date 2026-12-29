// BGSStoryEvent: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSKeyword;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class TESForm;

class BGSStoryEvent
{
public:
    TESForm *QForm(unsigned int) const;
    unsigned int QValue(unsigned int) const;
    BGSKeyword *QKeyword(unsigned int) const;
    TESForm *QBaseForm(unsigned int) const;
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);

    unsigned int uiID;   // 0x0
    unsigned int uiIndex;   // 0x4
    unsigned __int64 MemberArray[6];   // 0x8
};   // 0x38
