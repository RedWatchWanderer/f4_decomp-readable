// CombatMovementRequestFollowActor: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "BSPointerHandle.h"
#include "combat/CombatMovementRequest.h"
#include "NiPointer.h"

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatPath;

class CombatMovementRequestFollowActor : public CombatMovementRequest
{
public:
    CombatMovementRequestFollowActor(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float, CombatPath *, CombatMovementRequest::PRIORITY);
    CombatMovementRequestFollowActor(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float, CombatMovementRequest::PRIORITY);
    CombatMovementRequestFollowActor();
    virtual void Start();
    virtual void Update();
    virtual void Clear();
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();

    NiPointer<CombatPath> spPath;   // 0x18
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hActor;   // 0x20
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hTarget;   // 0x24
    float fDistance;   // 0x28
};   // 0x30
