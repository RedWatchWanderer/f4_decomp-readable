#pragma once
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "shared/CombatPathSmartPointer.h"

// src: RTTI (CombatPathRequestOrbit)
class BGSSaveGameBuffer;
class CombatPathRequestOrbit {
public:
    CombatPathSmartPointer request;
    float radius;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SaveGame(BGSSaveGameBuffer *) const;
};
