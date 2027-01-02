// CombatSearchLockData: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "BSPointerHandle.h"
#include "BSTSmartPointer.h"
#include "types/PathingLockData.h"

class Actor;
class BSPathingDoor;

class CombatSearchLockData : public PathingLockData
{
public:
    CombatSearchLockData(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>);
    CombatSearchLockData();
    virtual bool CanTraverse(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> &, float &) const;
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
};   // 0x48
