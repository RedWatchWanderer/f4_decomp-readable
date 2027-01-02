// CombatMovementRequest: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods, enumerations)
#pragma once
#include "f4_common.h"
#include "combat/CombatSharedObject.h"
#include "shared/CombatFlagsT.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;

class CombatMovementRequest : public CombatSharedObject
{
public:
    enum PRIORITY
    {
        LOW,
        MEDIUM,
        HIGH,
        PRIORITY_COUNT,
    };

    enum STATE
    {
        NONE,
        ACTIVE,
        COMPLETED,
        FAILED,
        WAITING,
        STATE_COUNT,
    };

    PRIORITY QPriority() const;
    void SetPriority(PRIORITY);
    STATE QState() const;
    void SetState(STATE);
    CombatMovementRequest(PRIORITY);
    virtual void Start();
    virtual void Update();
    virtual void Clear();
    bool QActive() const;
    bool QFinished() const;
    bool QCompleted() const;
    bool QWaiting() const;
    bool QFailed() const;
    bool QShared() const;
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);

    CombatFlagsT<int> Flags;   // 0x10
};   // 0x18
