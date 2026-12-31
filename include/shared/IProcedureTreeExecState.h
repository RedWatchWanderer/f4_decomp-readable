#pragma once
#include "f4_common.h"

class BGSLoadFormBuffer;
class BGSProcedureCleanUpContext;
class BGSSaveFormBuffer;
class BGSTopicSubtypeUnion;
class BSFixedString;
class CustomActorPackageData;
class IAIWorldLocation;
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
    virtual void CleanUp(BGSProcedureCleanUpContext &);
    virtual void RecycleChildren();
    virtual const BGSTopicSubtypeUnion *GetDialogueTopicSelection() const;
    virtual const IAIWorldLocation *GetHoldPositionLocation() const;
    virtual const BSFixedString &QType() const;
    virtual void SaveGame(BGSSaveFormBuffer *, CustomActorPackageData *);
    virtual void LoadGame(BGSLoadFormBuffer *, CustomActorPackageData *);
    virtual void InitLoadGame(BGSLoadFormBuffer *);
};
