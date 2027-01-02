// CombatPathT.h: CombatPathT<PathType, RequestType, DestinationType>, a path of an actor in combat, put together from the way it is
// followed (CombatPath, CombatCoveredPath or a CombatSharedPathT of them), the request it sends to the pathing system and the
// place it goes to. One definition for all its types; a source that holds a member function instantiates it, for example
//   template bool CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor>::BuildPath();
// src: PC_PDB_2019 (the type records: bases, methods and their parameters)
#pragma once
#include "f4_common.h"
#include "BSTSingletonSDM.h"
#include "BSTSmartPointer.h"
#include "shared/CombatFlagsT.h"
#include "NewOverloads.h"
#include "combat/BSPathingRequest.h"
#include "types/BSPathingSolution.h"
#include "combat/CombatPath.h"
#include "combat/CombatPathDestination.h"
#include "combat/CombatPathManager.h"
#include "combat/CombatPathingRequest.h"
#include "combat/PathingStreamLoadGame.h"
#include "combat/PathingStreamSaveGame.h"

template<class PathType, class RequestType, class DestinationType> class CombatPathT : public PathType, private RequestType, private DestinationType
{
public:
    CombatPathT(Actor* apActor, const RequestType& arRequest, const DestinationType& arDestination, CombatFlagsT<__int64> aParameters)
        : PathType(apActor, aParameters), RequestType(arRequest), DestinationType(arDestination) {}
    CombatPathT(Actor* apActor, const DestinationType& arDestination, CombatFlagsT<__int64> aParameters)
        : PathType(apActor, aParameters), DestinationType(arDestination) {}
    CombatPathT(Actor* apActor, const RequestType& arRequest, CombatFlagsT<__int64> aParameters)
        : PathType(apActor, aParameters), RequestType(arRequest) {}
    CombatPathT(Actor* apActor, CombatFlagsT<__int64> aParameters) : PathType(apActor, aParameters) {}
    CombatPathT() {}
    virtual ~CombatPathT()
    {
        if (this->eState >= CombatPath::BUILDING && this->eState <= CombatPath::PAUSED)
            this->Fail();
    }

    virtual unsigned int GetObjectType() const { return GetClassType(); }
    static unsigned int GetClassType()
    {
        static unsigned int uiclassType = PathType::GetClassType() ^ RequestType::GetClassType() ^ DestinationType::GetClassType();
        return uiclassType;
    }
    virtual unsigned int GetPathType() const { return PathType::GetClassType(); }
    virtual unsigned int GetRequestType() const { return RequestType::GetClassType(); }
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

protected:
    virtual void UpdateDestination();
    virtual void SetupDestination() { DestinationType::SetupRequest(this); }
    virtual void SetupRequest() { RequestType::SetupRequest(this); }
    virtual bool StartRequest() { return RequestType::Start(this); }
    virtual bool QueueRequest() { return RequestType::Queue(this); }
    virtual bool BuildPath() { return RequestType::Build(this); }
    virtual CombatPathingRequest* GetRequest() const { return RequestType::GetRequest(); }
    virtual BSPathingRequest* GetPathingRequest() const { return RequestType::GetPathingRequest(); }
    virtual CombatPathingRequest* CreateRequest() { return RequestType::CreateRequest(); }
    virtual CombatPathingRequest* CloneRequest() { return RequestType::CloneRequest(); }
    virtual void* GetPathRequest(unsigned int auiType)
    {
        return RequestType::GetClassType() == auiType ? static_cast<RequestType*>(this) : nullptr;
    }
    virtual void* GetPathDestination(unsigned int auiType)
    {
        return DestinationType::GetClassType() == auiType ? static_cast<DestinationType*>(this) : nullptr;
    }
};

template<class PathType, class RequestType, class DestinationType> void CombatPathT<PathType, RequestType, DestinationType>::UpdateDestination()
{
    switch (DestinationType::Update(this))
    {
    case CombatPathDestination::FAILED:
        this->SetState(CombatPath::FAILED);
        break;
    case CombatPathDestination::UPDATED:
        this->Restart();
        break;
    }
}

// A path that is built, but not followed yet, is kept by the path manager; it is saved with the path.
template<class PathType, class RequestType, class DestinationType>
void CombatPathT<PathType, RequestType, DestinationType>::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    PathType::SaveGame(apSaveGameBuffer);
    RequestType::SaveGame(apSaveGameBuffer);
    DestinationType::SaveGame(apSaveGameBuffer);
    if (PathType::QInternalState() == CombatPath::BUILT)
    {
        PathingStreamSaveGame stream(apSaveGameBuffer);
        BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> sppath;
        CombatPathManager::QInstance().GetPath(this, sppath);
        stream.Write(sppath);
    }
}

template<class PathType, class RequestType, class DestinationType>
void CombatPathT<PathType, RequestType, DestinationType>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    PathType::LoadGame(apLoadGameBuffer);
    RequestType::LoadGame(apLoadGameBuffer);
    DestinationType::LoadGame(apLoadGameBuffer);
    if (PathType::QInternalState() == CombatPath::BUILT)
    {
        PathingStreamLoadGame stream(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> sppath;
        stream.Read(sppath);
        CombatPathManager::QInstance().SetPath(this, this->GetPathingRequest(), sppath);
    }
    else if (PathType::QInternalState() == CombatPath::QUEUED)
        CombatPathManager::QInstance().QueueRequest(this, this->GetPathingRequest());
}
