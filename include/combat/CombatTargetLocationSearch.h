// CombatTargetLocationSearch: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods, enumerations)
#pragma once
#include "f4_common.h"
#include "BSPointerHandle.h"
#include "BSSpinLock.h"
#include "BSTArray_inst.h"
#include "combat/CombatObject.h"
#include "NiPoint3.h"
#include "types/CombatTargetLocationData.h"

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
struct BSFastNavmeshTriLocation;
class BSSpinLock;
class CombatNavmeshSearch;
class CombatTargetLocationAngle;
class CombatTargetLocationSearchResult;
class NiPoint3;

class CombatTargetLocationSearch : public CombatObject
{
public:
    enum STATE
    {
        NONE,
        FAILED,
        FULL,
        SUCCESS,
    };

    CombatTargetLocationSearch(Actor *, Actor *, float);
    CombatTargetLocationSearch();
    void Clear();
    bool FindGoal(const BSFastNavmeshTriLocation &, const CombatNavmeshSearch *);
    bool CalculateGoalLocations(const CombatNavmeshSearch *);
    void GetGoalLocation(NiPoint3 &) const;
    unsigned int QGoalLocationCount() const;
    const NiPoint3 &QGoalLocation(unsigned int) const;
    const CombatTargetLocationAngle &QGoalAngle(unsigned int) const;
    STATE QState() const;
    float QDistance() const;
    const NiPoint3 &QCenter() const;
    unsigned int QTargetID() const;
    bool ReserveGoalLocation(unsigned int);
    void SetSearchResult(CombatTargetLocationSearchResult *);
    void ClearSearchResult();
    BSSpinLock &QResultLock();
    static float CalculateActorSize(Actor *);
    static float CalculateActorWidth(Actor *, float);
    static float CalculateActorWidth(float, float);
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();

    CombatTargetLocationSearchResult *pTargetLocationSearchResult;   // 0x10
    BSTArray<unsigned int, BSTArrayHeapAllocator> GoalTriangleKeyArray;   // 0x18
    BSTArray<CombatTargetLocationData, BSTArrayHeapAllocator> GoalLocationArray;   // 0x30
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hActor;   // 0x48
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hTarget;   // 0x4c
    unsigned int uiTargetID;   // 0x50
    NiPoint3 TargetLocation;   // 0x54
    float fDistance;   // 0x60
    float fActorSize;   // 0x64
    STATE eState;   // 0x68
    unsigned int uiGoalLocationIndex;   // 0x6c
    BSSpinLock ResultLock;   // 0x70
};   // 0x78
