// BSLookAtModifierInterface: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTSingletonSDM.h"
#include "types/BSILookAtModifierSingleton.h"

class BSLookAtModifierInterface : public BSILookAtModifierSingleton, public BSTSingletonSDM<BSLookAtModifierInterface,BSTSingletonSDMOpStaticBuffer>
{
public:
    virtual ~BSLookAtModifierInterface();
};   // 0x10
