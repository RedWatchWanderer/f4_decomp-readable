// BGSQuestObjective: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BGSLocalizedString.h"

class QuestTargetArray;
class TESQuest;
class TESQuestTarget;

class BGSQuestObjective
{
public:
    void InitItem(TESQuest *);
    void AddTarget(TESQuestTarget *);
    void SetState(int);
    TESQuest *GetOwner() const;
    void UpdateCurrentTargetList(QuestTargetArray &, bool);
    void SetORedObjectiveStates(int);

    BGSLocalizedString strDisplayText;   // 0x0
    TESQuest *pOwnerQuest;   // 0x8
    TESQuestTarget **pTargetsA;   // 0x10
    unsigned int uiNumTargets;   // 0x18
    unsigned short usIndex;   // 0x1c
    bool bInitialized;   // 0x1e
    char cState;   // 0x1f
    unsigned int uiFlags;   // 0x20
};   // 0x28
