// BSRagdollContactListenerModifierInterface: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTSingletonSDM.h"
#include "types/BSIRagdollContactListenerModifierSingleton.h"

class BSRagdollContactListenerModifier;
class NiAVObject;
class hkbContext;

class BSRagdollContactListenerModifierInterface : public BSIRagdollContactListenerModifierSingleton, public BSTSingletonSDM<BSRagdollContactListenerModifierInterface,BSTSingletonSDMOpStaticBuffer>
{
public:
    virtual ~BSRagdollContactListenerModifierInterface();
    static void KillSDM();
    static bool ReleaseRagdoll(NiAVObject *);
    virtual void ModifyListenerAttachmentImpl(const hkbContext &, BSRagdollContactListenerModifier &, bool);
};   // 0x10
