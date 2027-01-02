// CombatPathingRequest: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods, enumerations)
#pragma once
#include "f4_common.h"
#include "BSCRC32.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"
#include "BSTSmartPointer.h"
#include "combat/BSPathingRequest.h"
#include "shared/CombatFlagsT.h"
#include "NiPointer.h"

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSPathingAvoidNode;
class BSPathingSolution;
class BSPathingStart;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class CombatNavmeshSearch;
class CombatPathBuilder;
class CombatPathingSearchArea;
class NiPoint3;
namespace CombatMathUtilities { class GenericShape; }

class CombatPathingRequest : public BSPathingRequest
{
public:
    enum FLAGS
    {
        FINISHED = 1,
        BUILT,
        CURVED_PATH = 0x10000,
        DISABLE_STRAIGHT_PATH = 0x20000,
        DISABLE_SMOOTHING = 0x40000,
        DISABLE_UPDATING = 0x80000,
        FACE_DESTINATION = 0x100000,
        CHILD_PATH = 0x200000,
        DISABLE_ALTERNATE_PATH_START = 0x400000,
        RESTRICT_TO_LOADED_AREA = 0x800000,
        SEARCH_TYPE_OFFSET = 0x1e,
        SEARCH_TYPE_MASK = 3,
        PARAM_MASK = -65536,
    };

    enum SEARCH_TYPE
    {
        SEARCH_NORMAL,
        SEARCH_TUNNEL,
        SEARCH_TUNNEL_RESTRICTED,
        SEARCH_TUNNEL_EXIT,
        SEARCH_TYPE_COUNT,
    };

    bool QFlag(int aiFlag) const { return Flags.Check(aiFlag); }
    bool QFlags(int) const;
    void SetFlag(int, bool);
    CombatPathingRequest();
    virtual ~CombatPathingRequest();
    virtual bool UpdateRequest();
    virtual bool SetupSearch(CombatNavmeshSearch *);
    virtual bool StartSearch(CombatNavmeshSearch *);
    virtual bool FinishSearch(CombatNavmeshSearch *);
    virtual void FinishedPath(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &);
    virtual void FinishedSearch(CombatNavmeshSearch *);
    virtual void FinishedBuilding(CombatPathBuilder *);
    bool QUpdating() const { return QFlag(BUILT); }
    bool QRepathing() const { return QFlag(BUILT) && QFlag(FINISHED); }
    bool QRebuilding() const { return QFlag(BUILT) && !QFlag(FINISHED); }
    float GetTargetHeight() const;
    void SetTargetHeight(float);
    SEARCH_TYPE QSearchType() const { return static_cast<SEARCH_TYPE>(Flags.GetValue(SEARCH_TYPE_OFFSET, SEARCH_TYPE_MASK)); }
    void SetSearchType(SEARCH_TYPE);
    float QSearchRadius() const { return fSearchRadius; }
    void SetSearchRadius(float);
    float QSearchDistance() const { return fSearchDistance; }
    void SetSearchDistance(float);
    void SetActor(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>);
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> QActor() const;
    void AddAvoidNode(const BSPathingAvoidNode &);
    float GetSpeed() const;
    virtual void CopyTo(BSPathingRequest *) const;
    static unsigned int GenerateClassType(const char *apName)
    {
        unsigned int uicrc = 0;
        BSCRC32::GenerateCRC(uicrc, apName, BSCRC32::FORCE_CASE_NONE);
        return uicrc;
    }
    virtual unsigned int GetBuilderType() const;
    virtual CombatPathBuilder *CreateBuilder(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &);
    void SetUpdatingPath(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &);
    const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &QUpdatingPath() const;
    bool CheckLocation(const NiPoint3 &) const;
    bool CheckLocationBlocked(const NiPoint3 &, float) const;
    bool CheckGoalLocation(const NiPoint3 &, float) const;
    bool CheckLocationPreferred(const NiPoint3 &) const;
    void AddAlternatePathStart(const BSPathingStart &);
    void AddAlternatePathStarts(const BSTArray<BSPathingStart, BSTArrayHeapAllocator> &);
    void AddSearchArea(const CombatPathingSearchArea *, unsigned short);
    void AddSearchArea(const CombatMathUtilities::GenericShape &, unsigned short, bool);
    void AddPreferredSearchArea(const CombatMathUtilities::GenericShape &, unsigned short, bool);
    void RemoveSearchAreas(unsigned short);
    void SetSearchArea(CombatPathingSearchArea *);
    const NiPointer<CombatPathingSearchArea> &QSearchArea() const;
    virtual void Write(BSPathingStreamWrite &) const;
    virtual void Read(BSPathingStreamRead &);
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hActor;   // 0x140
    CombatFlagsT<int> Flags;   // 0x144
    float fTargetHeight;   // 0x148
    float fSearchRadius;   // 0x14c
    float fSearchDistance;   // 0x150
    NiPointer<CombatPathingSearchArea> spSearchArea;   // 0x158
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spUpdatingPath;   // 0x160
};   // 0x168
