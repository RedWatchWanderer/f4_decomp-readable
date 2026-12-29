// IMovementQueryStaticAvoider: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "IMovementInterface.h"

class MovementErrorTracker;

class IMovementQueryStaticAvoider : public IMovementInterface
{
public:
    virtual ~IMovementQueryStaticAvoider();
    virtual const MovementErrorTracker &GetErrorTracker() const;
    virtual bool GetIsBlocked() const;
    virtual bool GetHadTimeToFindErrors() const;
};   // 0x8
