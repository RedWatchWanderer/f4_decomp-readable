// CombatPathingGoalPolicy: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods, enumerations)
#pragma once
#include "f4_common.h"
#include "NiMathConstants.h"
#include "BSCRC32.h"
#include "enums/BSCRC32.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
struct BSFastNavmeshEdgeHandle;
class CombatNavmeshSearch;
class CombatNavmeshSearchNode;
class CombatPathBuilder;
class CombatPathingRequest;
class NiPoint3;
template<class Node, class Edge> class AStarNode;

class CombatPathingGoalPolicy
{
public:
    enum RESULT
    {
        NONE,
        GOAL,
        ALTERNATE_GOAL,
        POTENTIAL_GOAL,
        SPLIT,
        WAYPOINT,
        RESULT_COUNT,
    };

    CombatPathingGoalPolicy() : pSearch(nullptr) {}
    bool IsGoal(const CombatNavmeshSearchNode &) const;
    float GetGoalHeuristic(const CombatNavmeshSearchNode &) const { return NI_INFINITY; }
    float GetHeuristic(const CombatNavmeshSearchNode &) const { return 0.0f; }
    bool GetGoalLocation(NiPoint3 &) const { return false; }
    void Update(CombatPathingRequest *);
    void Setup(CombatNavmeshSearch *apSearch) { pSearch = apSearch; }
    void StartSearch(CombatNavmeshSearch *) {}
    void FinishSearch(CombatNavmeshSearch *) {}
    void FinishPath(CombatPathBuilder *) {}
    CombatNavmeshSearch &QSearch() const;
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> &QCurrentNode() const;
    CombatPathBuilder &QBuilder() const;
    CombatPathingRequest *QRequest() const;
    void SaveGame(BGSSaveGameBuffer *) const {}
    void LoadGame(BGSLoadGameBuffer *) {}
protected:
    static unsigned int GenerateClassType(const char *apName)
    {
        unsigned int uicrc = 0;
        BSCRC32::GenerateCRC(uicrc, apName, BSCRC32::FORCE_CASE_NONE);
        return uicrc;
    }

public:
    CombatNavmeshSearch *pSearch;   // 0x0
};   // 0x8
