// BGSStoryManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTSingletonSDM.h"

class BGSRegisteredStoryEvent;
class BGSStoryEvent;
class BGSStoryManagerBranchNode;
class BGSStoryManagerEventNode;
class BGSStoryManagerNodeBase;
class BGSStoryManagerQuestFinder;
class BGSStoryManagerTreeForm;
class BSLog;

class BGSStoryManager : public BSTSingletonSDM<BGSStoryManager,BSTSingletonSDMOpStaticBuffer>
{
public:
    virtual ~BGSStoryManager();
    void Revert();
    void AddLogEntry(int, const BGSStoryEvent *, BGSStoryManagerTreeForm *, BGSStoryManagerNodeBase *, bool, float, float);
    void AddEventNode(const BGSRegisteredStoryEvent *, BGSStoryManagerEventNode *);
    void RemoveEventNode(const BGSRegisteredStoryEvent *);
    BGSStoryManagerEventNode *GetNodeForEvent(const BGSRegisteredStoryEvent *) const;

    BGSStoryManagerBranchNode *pRoot;   // 0x10
    __declspec(align(8)) uint8_t EventBranchMap[0x30];   // BSTHashMap<BGSRegisteredStoryEvent const *,BGSStoryManagerEventNode *,BSTDefaultScatterTab, 0x18
    BGSStoryManagerQuestFinder *pVisitor;   // 0x48
    unsigned int iNextQueryID;   // 0x50
    BSLog *pLog;   // 0x58

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void ClearData();
};   // 0x60
