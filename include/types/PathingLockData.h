// PathingLockData: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "BSPointerHandle.h"
#include "BSTSmartPointer.h"
#include "shared/BSPathingLockData.h"
#include "types/ActorLockData.h"

class Actor;
class BSPathingDoor;
class BSPathingLockData;
class BSPathingStreamRead;
class BSPathingStreamWrite;

class PathingLockData : public BSPathingLockData
{
public:
    PathingLockData(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, bool);
    PathingLockData();
    virtual ~PathingLockData();
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
    virtual BSPathingLockData *Copy() const;
    virtual bool CanTraverse(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> &) const;
    virtual bool CanTraverse(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> &, float &) const;
    virtual bool CanTraverse(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> &, float &, bool &) const;
    virtual void Write(BSPathingStreamWrite &) const;
    virtual void Read(BSPathingStreamRead &);

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hActor;   // 0x10
    ActorLockData LockData;   // 0x18
    bool bRespectMinUse;   // 0x40
};   // 0x48
