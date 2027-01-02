// CombatPathRequest.h: CombatPathRequest<PathingRequest>, the pathing request that a combat path holds, and
// CombatPathRequestAdapter<PathingRequest>, a request of another kind (flying) inside a CombatPathingRequestAdapter.
// One definition for all their types. The bodies of Start, Queue and Build are in CombatPathRequest.inl.
// src: PC_PDB_2019 (the type records: bases, members, methods and their parameters)
#pragma once
#include "f4_common.h"
#include "BSTSmartPointer.h"
#include "NewOverloads.h"
#include "combat/CombatPathManager.h"
#include "combat/CombatPathingRequest.h"
#include "combat/CombatPathingRequestAdapter.h"
#include "combat/PathingStreamLoadGame.h"
#include "combat/PathingStreamSaveGame.h"

class CombatPath;

template<class PathingRequest> class CombatPathRequest
{
public:
    void SetRequest(CombatPathingRequest* apRequest) { spRequest = apRequest; }
    PathingRequest* GetRequest() const { return static_cast<PathingRequest*>(spRequest.GetPtr()); }
    PathingRequest* CreateRequest()
    {
        SetRequest(new PathingRequest());
        return GetRequest();
    }
    PathingRequest* CloneRequest()
    {
        CombatPathingRequest* pnewRequest = new PathingRequest();
        spRequest->CopyTo(pnewRequest);
        SetRequest(pnewRequest);
        return GetRequest();
    }
    BSPathingRequest* GetPathingRequest() const { return GetRequest(); }
    bool Start(CombatPath* apPath);
    bool Queue(CombatPath* apPath) { return CombatPathManager::QInstance().QueuePath(apPath, spRequest); }
    bool Build(CombatPath* apPath);
    void SetupRequest(CombatPath*) {}
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
    {
        PathingStreamSaveGame stream(apSaveGameBuffer);
        BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> sprequest(spRequest);
        stream.Write(sprequest);
    }
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        PathingStreamLoadGame stream(apLoadGameBuffer);
        BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> sprequest;
        stream.Read(sprequest);
        spRequest = BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>(static_cast<CombatPathingRequest*>(sprequest.GetPtr()));
    }

    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
};

template<class PathingRequest> class CombatPathRequestAdapter : public CombatPathRequest<CombatPathingRequestAdapter>
{
public:
    CombatPathingRequestAdapter* CreateRequest()
    {
        SetRequest(new CombatPathingRequestAdapter(new PathingRequest()));
        return GetRequest();
    }
    PathingRequest* GetAdaptedRequest() const { return static_cast<PathingRequest*>(GetRequest()->GetAdaptedRequest()); }
    BSPathingRequest* GetPathingRequest() const { return GetAdaptedRequest(); }
    bool Start(CombatPath* apPath);
    bool Queue(CombatPath* apPath)
    {
        BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> spadaptedRequest(GetAdaptedRequest());
        spRequest->BSPathingRequest::CopyTo(spadaptedRequest.GetPtr());
        return CombatPathManager::QInstance().QueuePath(apPath, spadaptedRequest);
    }
    bool Build(CombatPath* apPath);
};
