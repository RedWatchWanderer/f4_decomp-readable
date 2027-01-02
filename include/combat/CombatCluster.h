// CombatCluster: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"
#include "combat/CombatMathUtilities.h"
#include "combat/CombatObject.h"

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class NiPoint3;

class CombatCluster : public CombatObject
{
public:
    CombatCluster();
    void Update();
    void Clear();
    CombatCluster *Clone() const;
    bool CheckStraightLine(const NiPoint3 &, NiPoint3 &) const;
    NiPoint3 GetPosition(const NiPoint3 &) const;
    const CombatMathUtilities::Box &QBox() const;
    const NiPoint3 &QCenter() const;
    float QHeading() const;
    unsigned int QMemberCount() const;
    void AddMember(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>);
    static unsigned short GetShapeID();
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();

    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator> MemberArray;   // 0x10
    CombatMathUtilities::Box Box;   // 0x30
    float fHeading;   // 0x90
};   // 0xa0
