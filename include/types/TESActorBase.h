// TESActorBase: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/TESBoundAnimObject.h"

class TESCombatStyle;
class TESForm;

class TESActorBase : public TESBoundAnimObject
{
public:
    virtual ~TESActorBase();
    virtual bool GetHasPLSpecTex() const;
    virtual TESCombatStyle *GetCombatStyle();
    virtual void SetCombatStyle(TESCombatStyle *);
    virtual TESForm *GetAsForm();
};
