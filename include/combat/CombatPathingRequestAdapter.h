// CombatPathingRequestAdapter: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "BSTSmartPointer.h"
#include "combat/BSPathingRequest.h"
#include "combat/CombatPathingRequest.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;

class CombatPathingRequestAdapter : public CombatPathingRequest
{
public:
    CombatPathingRequestAdapter(BSPathingRequest *);
    CombatPathingRequestAdapter();
    BSPathingRequest *GetAdaptedRequest() { return spRequest.GetPtr(); }
    virtual void CopyTo(BSPathingRequest *) const;
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);

    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;   // 0x168
};   // 0x170
