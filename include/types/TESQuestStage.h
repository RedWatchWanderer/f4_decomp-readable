// TESQuestStage: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "types/QUEST_STAGE_DATA.h"

class TESForm;
class TESQuest;
class TESQuestStageItem;

class TESQuestStage
{
public:
    TESQuestStageItem *GetStageItem(unsigned char) const;
    void InitItem(TESForm *);
    void SetDone(bool);
    bool SetDone(TESQuest *, bool);

    BSTArray<TESQuestStageItem *,BSTArrayHeapAllocator> ListStageItemsA;   // 0x0
    QUEST_STAGE_DATA m_Data;   // 0x18
};   // 0x20
