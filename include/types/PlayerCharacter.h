// PlayerCharacter: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "Actor.h"

class TESFaction;

class PlayerCharacter : public Actor
{
public:
    // src: PC_PDB_2019
    enum CHAR_GEN_DISABLE_FLAGS
    {
        CGDF_DISABLE_SAVE = 1,
        CGDF_DISABLE_WAIT,
        CGDF_SHOW_CONTROLS_DISABLED_MESSAGE = 4,
    };

    // src: PC_PDB_2019
    enum GrabbingType
    {
        GRAB_NONE,
        GRAB_NORMAL,
        GRAB_TELEKINESIS,
    };

    virtual ~PlayerCharacter();
    virtual void InitiateSpectator(Actor *);
    virtual unsigned int GetViolentCrimeGoldValue(const TESFaction *) const;
    virtual unsigned int GetNonViolentCrimeGoldValue(const TESFaction *) const;
    virtual void ClearAllCrimeGold(TESFaction *);
};
