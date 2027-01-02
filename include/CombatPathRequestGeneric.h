// CombatPathRequestGeneric.h: CombatPathRequestGeneric<GoalType, SearchType>, the request of a combat path whose goal and search are
// policies. One definition for all its types.
// src: PC_PDB_2019 (the type records: base, members, methods and their parameters)
#pragma once
#include "f4_common.h"
#include "CombatPathRequest.h"
#include "CombatPathingRequestGeneric.h"

template<class GoalType, class SearchType> class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<GoalType, SearchType>>
{
public:
    CombatPathRequestGeneric(const GoalType& arGoalData, const SearchType& arSearchData) : GoalData(arGoalData), SearchData(arSearchData) {}
    CombatPathRequestGeneric() {}
    CombatPathingRequest* CreateRequest()
    {
        this->SetRequest(new CombatPathingRequestGeneric<GoalType, SearchType>(GoalData, SearchData));
        return this->GetRequest();
    }
    CombatPathingRequestGeneric<GoalType, SearchType>* CloneRequest()
    {
        return CombatPathRequest<CombatPathingRequestGeneric<GoalType, SearchType>>::CloneRequest();
    }
    GoalType& QGoalPolicy();
    SearchType& QSearchPolicy();
    GoalType& QRequestGoalPolicy();
    SearchType& QRequestSearchPolicy();
    static const char* GetRequestType() { return "CombatPathRequestGeneric"; }
    static unsigned int GetClassType()
    {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType(GetRequestType()) ^ GoalType::GetClassType() ^ SearchType::GetClassType();
        return uiclassType;
    }
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
    {
        CombatPathRequest<CombatPathingRequestGeneric<GoalType, SearchType>>::SaveGame(apSaveGameBuffer);
        GoalData.SaveGame(apSaveGameBuffer);
        SearchData.SaveGame(apSaveGameBuffer);
    }
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<GoalType, SearchType>>::LoadGame(apLoadGameBuffer);
        GoalData.LoadGame(apLoadGameBuffer);
        SearchData.LoadGame(apLoadGameBuffer);
    }

    GoalType GoalData;
    SearchType SearchData;
};
