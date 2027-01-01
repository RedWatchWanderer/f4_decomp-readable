// RefrInteraction: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "shared/SyncQueueObj.h"

class Actor;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class TESActionData;

class RefrInteraction : public SyncQueueObj
{
public:
    // src: PC_PDB_2019
    enum INTERACT_METHOD
    {
        MOUNT,
        PASSENGER_MOUNT,
        COUNT,
    };

    virtual ~RefrInteraction();
    virtual void *GetTargetActorHandle(void *) const;   // returns BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >
    virtual int QInteractMethod() const;
    virtual bool CanInteractionTeleport() const;
    virtual void InitHavok();
    virtual unsigned int GetFurnMarkerIndex() const;
    virtual void AssignInteractionImpl(void *) const;   // const BSTSmartPointer<RefrInteraction,BSTSmartPointerIntrusiveRefCount> &
    virtual bool CanBeginInteractionImpl(Actor *) const;
    virtual int SyncImpl();
    virtual bool DesyncImpl(bool, bool);
    virtual void SaveGameImpl(BGSSaveFormBuffer *) const;
    virtual bool LoadGameImpl(BGSLoadFormBuffer *);
    virtual void FinishLoadGameImpl();
    virtual void BeginInteractionFinalizeImpl();
    virtual void EndInteractionFinalizeImpl();
    virtual int QExpectedSitSleepState() const;
    virtual int BeginInteractionImpl(TESActionData &, bool);
    virtual bool EndInteractionImpl(TESActionData &, bool);
};
