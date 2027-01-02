// CombatPathingRequestGeneric.h: CombatPathingRequestGeneric<GoalType, SearchType>, a combat pathing request whose goal and search
// are policies. One definition for all its types. SetupSearch, GetBuilderType and CreateBuilder are in
// CombatPathingRequestGeneric.inl.
// src: PC_PDB_2019 (the type records: base, members, methods and their parameters)
#pragma once
#include "f4_common.h"
#include "BSCRC32.h"
#include "BSTSmartPointer.h"
#include "NewOverloads.h"
#include "combat/CombatPathingRequest.h"

template<class GoalType, class SearchType> class CombatPathingRequestGeneric : public CombatPathingRequest
{
public:
    CombatPathingRequestGeneric(const GoalType& arGoalPolicy, const SearchType& arSearchPolicy) : GoalData(arGoalPolicy), SearchData(arSearchPolicy) {}
    CombatPathingRequestGeneric() {}
    virtual bool SetupSearch(CombatNavmeshSearch* apSearch);
    virtual unsigned int GetBuilderType() const;
    virtual CombatPathBuilder* CreateBuilder(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& arspSolution);
    virtual void FinishedBuilding(CombatPathBuilder* apPathBuilder)
    {
        GoalData.FinishPath(apPathBuilder);
        SearchData.FinishPath(apPathBuilder);
        CombatPathingRequest::FinishedBuilding(apPathBuilder);
    }
    GoalType& QGoalPolicy() { return GoalData; }
    SearchType& QSearchPolicy() { return SearchData; }
    virtual void CopyTo(BSPathingRequest* apRequest) const
    {
        CombatPathingRequest::CopyTo(apRequest);
        CombatPathingRequestGeneric* prequest = static_cast<CombatPathingRequestGeneric*>(apRequest);
        prequest->GoalData = GoalData;
        prequest->SearchData = SearchData;
    }
    virtual unsigned int GetType() const { return GetClassType(); }
    static unsigned int GetClassType()
    {
        static unsigned int uiclassType = GenerateClassType("CombatPathingRequestGeneric")
            ^ BSCRC32::CRC(static_cast<unsigned __int64>(GoalType::GetClassType()) << 32 | SearchType::GetClassType(), 0);
        return uiclassType;
    }
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
    {
        CombatPathingRequest::SaveGame(apSaveGameBuffer);
        GoalData.SaveGame(apSaveGameBuffer);
        SearchData.SaveGame(apSaveGameBuffer);
    }
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathingRequest::LoadGame(apLoadGameBuffer);
        GoalData.LoadGame(apLoadGameBuffer);
        SearchData.LoadGame(apLoadGameBuffer);
    }

    GoalType GoalData;
    SearchType SearchData;
};
