// PathingRequestFlyAction: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "BSPointerHandle.h"
#include "combat/PathingRequestFly.h"
#include "enums/DEFAULT_OBJECT.h"
#include "NiPoint3.h"

class BSPathingRequest;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class NiPoint3;
class TESIdleForm;
class TESObjectREFR;

class PathingRequestFlyAction : public PathingRequestFly
{
public:
    PathingRequestFlyAction(const PathingRequestFlyAction &);
    PathingRequestFlyAction();
    PathingRequestFlyAction &operator=(const PathingRequestFlyAction &);
    virtual void CopyTo(BSPathingRequest *) const;
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
    virtual void Write(BSPathingStreamWrite &) const;
    virtual void Read(BSPathingStreamRead &);
    void SetActionType(DEFAULT_OBJECT);
    DEFAULT_OBJECT QActionType() const;
    void SetTarget(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> &);
    const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> &QTarget() const;
    void SetTargetLocation(const NiPoint3 &);
    const NiPoint3 &QTargetLocation() const;
    void SetEntryIdle(const TESIdleForm *);
    const TESIdleForm *QEntryIdle() const;
    void SetActionIdle(const TESIdleForm *);
    const TESIdleForm *QActionIdle() const;
    void SetActionFailedIdle(const TESIdleForm *);
    const TESIdleForm *QActionFailedIdle() const;
    void SetDisableCollisionChecks(bool);
    bool QDisableCollisionChecks() const;
    void SetTargetCollisionGroup(unsigned int);
    unsigned int QTargetCollisionGroup() const;

    DEFAULT_OBJECT eActionType;   // 0x160
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> hTarget;   // 0x164
    NiPoint3 TargetLocation;   // 0x168
    const TESIdleForm *pFormEntry;   // 0x178
    const TESIdleForm *pFormAction;   // 0x180
    const TESIdleForm *pFormActionFailed;   // 0x188
    bool bDisableCollisionChecks;   // 0x190
    unsigned int uiTargetCollisionGroup;   // 0x194
};   // 0x198
