// CombatSearchLocation: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "AITimeStamp.h"
#include "types/BGSWorldLocation.h"

class AITimeStamp;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;

class CombatSearchLocation
{
public:
    AITimeStamp QTimeStamp() const;
    float GetBaseScore() const;
    float GetScore() const;
    bool QValid() const;
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);
    int CalculatePriority(float) const;

    BGSWorldLocation WorldLoc;   // 0x0
    __declspec(align(4)) uint8_t hActor[0x4];   // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 0x18
    int eType;   // 0x1c
    AITimeStamp fTimeStamp;   // 0x20
    float fRadius;   // 0x24
    __declspec(align(4)) uint8_t Flags[0x4];   // CombatFlagsT<int>, 0x28
};   // 0x30
