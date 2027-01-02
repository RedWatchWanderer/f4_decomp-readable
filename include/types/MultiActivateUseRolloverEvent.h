// MultiActivateUseRolloverEvent: class
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
#pragma once
#include "f4_common.h"
#include "shared/BSTValueEvent.h"
#include "enums/MultiActivateRolloverMode.h"
#include "enums/BSTValueEventFlag.h"



class MultiActivateUseRolloverEvent : public BSTValueEvent<MultiActivateRolloverMode>
{
public:
    MultiActivateUseRolloverEvent(MultiActivateRolloverMode);
    MultiActivateUseRolloverEvent(BSTValueEventFlag);
};   // size 0x8

static_assert(sizeof(MultiActivateUseRolloverEvent) == 0x8, "sizeof(MultiActivateUseRolloverEvent)");
