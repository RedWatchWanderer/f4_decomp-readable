// CombatCoverSearch: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray_inst.h"
#include "BSTSet.h"
#include "combat/CombatCoverSearchData.h"
#include "combat/CombatObject.h"
#include "enums/COVER_RESULT.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "shared/CombatCoverEdgeLocation.h"
#include "types/CombatCoverEdge.h"
#include "types/CombatCoverEdgeSegment.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSSpinLock;
class CombatCoverEdgeLocation;
class CombatCoverLocation;
class CombatCoverSearchResult;
class CombatPathingRequest;
class CombatPathingSearchArea;
class NiPoint3;

class CombatCoverSearch : public CombatObject
{
public:
    CombatCoverSearch(const CombatCoverSearchData &);
    CombatCoverSearch();
    virtual ~CombatCoverSearch();
    const CombatCoverSearchData &QSearchData() const;
    void StartedSearch();
    void FinishedSearch();
    void FinishedPath();
    void SetCoverLocation(const NiPointer<CombatCoverLocation> &);
    void ClearDebugData();
    const CombatCoverEdgeLocation &AddCoverEdgeLocation(const CombatCoverEdge &, const CombatCoverEdgeSegment &, float);
    const CombatCoverEdge &QCoverEdge(unsigned int) const;
    const CombatCoverEdgeSegment &QCoverEdgeSegment(unsigned int) const;
    const CombatCoverEdgeLocation &QCoverEdgeLocation(unsigned int) const;
    unsigned int QCoverEdgeLocationCount() const;
    unsigned int CalculateCoverRank(const CombatCoverEdgeLocation &) const;
    bool CheckCoverKey(unsigned int) const;
    void AddCoverKey(unsigned int);
    bool CheckCoverLocationKey(unsigned __int64) const;
    void AddCoverLocationKey(unsigned __int64);
    void ClearSearchData();
    void SetSearchResult(CombatCoverSearchResult *);
    void ClearSearchResult();
    BSSpinLock &QResultLock();
    const NiPoint3 &QCoverLocation() const;
    bool GetCoverLocation(NiPoint3 &);
    COVER_RESULT QResult() const;
    void SetResult(COVER_RESULT);
    void SetCurrentLocation(const NiPoint3 &);
    const NiPoint3 &QCurrentLocation() const;
    void SetCurrentDistance(float);
    float QCurrentDistance() const;
    void SetCurrentCoverOffset(float);
    const float QCurrentCoverOffset() const;
    void SetThreatLocation(const NiPoint3 &);
    void SetRequest(const CombatPathingRequest *);
    const CombatPathingRequest *QRequest() const;
    unsigned char QTraversalFlags() const;
    void SetSearchArea(CombatPathingSearchArea *);
    const NiPointer<CombatPathingSearchArea> &QSearchArea() const;
    bool CheckSearchArea(const NiPoint3 &);
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();

    CombatCoverSearchData SearchData;   // 0x10
    BSTArray<CombatCoverEdge, BSTArrayHeapAllocator> CoverEdgeArray;   // 0x88
    BSTArray<CombatCoverEdgeSegment, BSTArrayHeapAllocator> CoverEdgeSegmentArray;   // 0xa0
    BSTArray<CombatCoverEdgeLocation, BSTArrayHeapAllocator> CoverEdgeLocationArray;   // 0xb8
    BSTSet<unsigned int> CoverKeySet;   // 0xd0
    BSTSet<unsigned __int64> CoverLocationKeySet;   // 0x100
    CombatCoverSearchResult *pCoverSearchResult;   // 0x130
    const CombatPathingRequest *pRequest;   // 0x138
    NiPointer<CombatPathingSearchArea> spSearchArea;   // 0x140
    COVER_RESULT eResult;   // 0x148
    NiPoint3 CoverLocation;   // 0x14c
    NiPoint3 CurrentLocation;   // 0x158
    float fCurrentDistance;   // 0x164
    float fCurrentCoverOffset;   // 0x168
    BSSpinLock ResultLock;   // 0x16c
};   // 0x178
