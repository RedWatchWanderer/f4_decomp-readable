// BSIRagdollContactListenerModifierSingleton: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSRagdollContactListenerModifier;
class hkbContext;

class BSIRagdollContactListenerModifierSingleton
{
public:
    virtual ~BSIRagdollContactListenerModifierSingleton();
    virtual void ModifyListenerAttachmentImpl(const hkbContext &, BSRagdollContactListenerModifier &, bool);
    virtual bool ShouldBodiesCollideImpl(unsigned int, unsigned int);
};   // 0x8
