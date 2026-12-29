// BGSWorldLocation: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class NiPoint3;
class TESForm;
class TESObjectCELL;
class TESWorldSpace;

class BGSWorldLocation
{
public:
    void SetPoint(const NiPoint3 &);
    bool GetCellOrWorld(TESObjectCELL *&, TESWorldSpace *&) const;
    float GetDistanceSquared(const BGSWorldLocation &) const;
    float GetModifiedDistanceSquared(const BGSWorldLocation &, const NiPoint3 &) const;
    float GetModifiedDistance(const BGSWorldLocation &, const NiPoint3 &) const;
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);

    NiPoint3 Point;   // 0x0
    TESForm *pSpace;   // 0x10
};   // 0x18
