// CombatTunnelPathController: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods, enumerations)
#pragma once
#include "f4_common.h"
#include "AITimer.h"
#include "BSPointerHandle.h"
#include "BSTSmartPointer.h"
#include "combat/CombatPathController.h"
#include "shared/CombatFlagsT.h"
#include "NiPointer.h"

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSPathingSolution;
class CombatPath;
class CombatPathStartedEvent;
class CombatPathTeleportEvent;
class CombatPathingRequest;
class CombatTargetSelector;

class CombatTunnelPathController : public CombatPathController
{
public:
    enum FLAGS
    {
        STARTED = 1,
    };

    CombatTunnelPathController(Actor *);
    CombatTunnelPathController();
    virtual ~CombatTunnelPathController();
    bool QFlag(int) const;
    bool QFlags(int) const;
    void SetFlag(int, bool);
    virtual void Init(CombatPath *);
    virtual void Start(CombatPath *);
    virtual void Update(CombatPath *);
    void ProcessEvent(const CombatPathStartedEvent &);
    void ProcessEvent(const CombatPathTeleportEvent &);
    static float CalculateTunnelCost(const CombatPathingRequest &);
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();
protected:
    void EnterTunnel(Actor *, CombatPath *);
    void ExitTunnel(Actor *, CombatPath *);

public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hActor;   // 0x18
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;   // 0x20
    NiPointer<CombatTargetSelector> spTargetSelector;   // 0x28
    AITimer TunnelTimer;   // 0x30
    AITimer UpdateTimer;   // 0x38
    CombatFlagsT<int> Flags;   // 0x40
};   // 0x48
