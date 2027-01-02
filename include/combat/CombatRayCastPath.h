// CombatRayCastPath: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "BSTArray_inst.h"
#include "BSTSmartPointer.h"
#include "enums/RAYCASTPATH_RESULT.h"
#include "types/BSPathingNode.h"

struct BSNavmeshEdgeLocation;
class BSPathingLocation;
class BSPathingSolution;
struct BSRayCastPathRequest;
class CombatPathingRequest;
template<class T0> class BSScrapArray;

class CombatRayCastPath
{
public:
    CombatRayCastPath();
    void BuildPath(BSRayCastPathRequest &);
    bool BuildPath(const BSScrapArray<BSNavmeshEdgeLocation> &, const BSPathingLocation &);
    bool BuildPath(const BSPathingLocation &, const BSScrapArray<BSNavmeshEdgeLocation> &);
    bool BuildPath(const BSPathingLocation &, const BSPathingLocation &);
    bool GetResult();
    bool GetResult(BSPathingLocation &);
    void ClearPath();
    void CopyToPath(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &);
    void SetRequest(const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> &);

    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;   // 0x0
    BSPathingLocation StartLocation;   // 0x8
    BSPathingLocation EndLocation;   // 0x38
    RAYCASTPATH_RESULT eResult;   // 0x68
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> PathNodeArray;   // 0x70
};   // 0x88
