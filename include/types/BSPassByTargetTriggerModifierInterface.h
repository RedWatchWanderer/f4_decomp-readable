// BSPassByTargetTriggerModifierInterface: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTSingletonSDM.h"
#include "types/BSIPassByTargetTriggerModifierSingleton.h"

class hkVector4f;
class hkbContext;

class BSPassByTargetTriggerModifierInterface : public BSIPassByTargetTriggerModifierSingleton, public BSTSingletonSDM<BSPassByTargetTriggerModifierInterface,BSTSingletonSDMOpStaticBuffer>
{
public:
    virtual ~BSPassByTargetTriggerModifierInterface();
    virtual void GetMovementDirectionImpl(const hkbContext &, hkVector4f &);
};   // 0x10
