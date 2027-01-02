// MountInteraction: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"
#include "BSTSmartPointer.h"
#include "enums/SIT_SLEEP_STATE.h"
#include "NiPointer.h"
#include "shared/SyncQueueObj.h"
#include "types/RefrInteraction.h"

class Actor;
class BSAnimationGraphChannel;
class TESActionData;
class TESObjectREFR;

class MountInteraction : public RefrInteraction
{
public:
    MountInteraction(Actor &, TESObjectREFR &);
    MountInteraction();
    virtual RefrInteraction::INTERACT_METHOD QInteractMethod() const;
    virtual bool CanInteractionTeleport() const;
    virtual SIT_SLEEP_STATE QExpectedSitSleepState() const;
    virtual BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> GetTargetActorHandle() const;
    virtual bool CanBeginInteractionImpl(Actor *) const;
    virtual SyncQueueObj::SYNC_STATUS BeginInteractionImpl(TESActionData &, bool);
    virtual bool EndInteractionImpl(TESActionData &, bool);
    virtual void EndInteractionFinalizeImpl();
    virtual SyncQueueObj::SYNC_STATUS SyncImpl();
    virtual bool DesyncImpl(bool, bool);
    virtual void AssignInteractionImpl(const BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount> &) const;
    virtual SyncQueueObj::SYNC_STATUS QueuedSync();
    virtual void FinishLoadGameImpl();
    SyncQueueObj::SYNC_STATUS SyncWithMount(const NiPointer<Actor> &, const NiPointer<Actor> &);
    void BeginMountState();
    void EndMountState();

    BSTArray<BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> CopyOnMountChannelA;   // 0x20
};   // 0x38
