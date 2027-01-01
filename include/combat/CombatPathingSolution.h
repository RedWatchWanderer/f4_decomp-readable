// CombatPathingSolution: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods, enumerations)
#pragma once
#include "f4_common.h"
#include "BSTSmartPointer.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSPathingSolution;
class NiPoint3;
class NiPoint3A;

class CombatPathingSolution
{
public:
    struct Segment;

    CombatPathingSolution(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &, float);
    CombatPathingSolution() : fPosition(0.0f) {}
    const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &QPath() const;
    float QPosition() const;
    bool QValid() const;
    void Clear();
    bool CalculateLocation(float, NiPoint3A &) const;
    NiPoint3 FindClosestPoint(const Segment &, const NiPoint3 &) const;
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);

    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;   // 0x0
    float fPosition;   // 0x8
};   // 0x10
