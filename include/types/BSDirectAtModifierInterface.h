// BSDirectAtModifierInterface: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTSingletonSDM.h"
#include "types/BSIDirectAtModifierSingleton.h"

class hkBool;
class hkQsTransformf;
class hkVector4f;
class hkbContext;

class BSDirectAtModifierInterface : public BSIDirectAtModifierSingleton, public BSTSingletonSDM<BSDirectAtModifierInterface,BSTSingletonSDMOpStaticBuffer>
{
public:
    virtual ~BSDirectAtModifierInterface();
    virtual void GetTargetInfoImpl(const hkbContext &, int, hkBool &, hkVector4f &, hkQsTransformf &);
};   // 0x10
