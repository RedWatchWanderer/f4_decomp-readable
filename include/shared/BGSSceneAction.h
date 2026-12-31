#pragma once
#include "f4_common.h"

class Actor;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BGSScene;
class TESFile;
class TESPackage;
// src: PC_PDB_2019 (BGSSceneAction; 0x20 bytes)
class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual bool Load(TESFile *);
    virtual void InitItem(BGSScene *);
    virtual void OnDelete();
    virtual void ClearData();
    virtual void Copy(BGSSceneAction *);
    virtual bool QIsLooping() const;
    virtual bool QFaceHeadTrackTarget(const BGSScene *) const;
    virtual int GetActionType() const;
    virtual bool QActionCanEnd() const;
    virtual bool IsPackageActive(BGSScene *, TESPackage *, Actor *) const;
    virtual void LoadGame(BGSScene *, BGSLoadFormBuffer *);
    virtual void SaveGame(BGSSaveFormBuffer *);
    virtual void Revert(BGSLoadFormBuffer *);
    virtual void InitLoadGame(BGSScene *, BGSLoadFormBuffer *);
    virtual void ResetActionData(BGSScene *);
    virtual void SetInput();
    virtual float GetActionPercentDone(const BGSScene *);
    virtual void StartAction(BGSScene *);
    virtual void EndAction(BGSScene *);
    virtual void CleanUpActionActor(BGSScene *);
    virtual void UpdateAction(BGSScene *);

    unsigned int iActorID;          // 08
    unsigned short iStartPhase;     // 0c
    unsigned short iEndPhase;       // 0e
    unsigned int iFlags;            // 10
    bool bActive : 1;               // 14
    bool bActionComplete : 1;       // 14
    unsigned int iUniqueID : 30;    // 18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static BGSSceneAction *CreateAction(int);
    bool GetInPhaseRange(unsigned int);
    void SetActive(bool);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned int QEndPhase() const;
    void SetActionComplete(bool);
};
