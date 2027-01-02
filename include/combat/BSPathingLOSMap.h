// BSPathingLOSMap: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray_inst.h"
#include "BSTHashMap.h"
#include "BSTSmartPointer.h"
#include "NiPoint3.h"

class BSGeometryConstructor;
class BSNavmesh;
struct BSTObjectArenaScrapAlloc;
class NiPoint3;
template<class T0, class T1, unsigned int N> class BSTObjectArena;

class BSPathingLOSMap
{
public:
    BSPathingLOSMap(NiPoint3, float);
    ~BSPathingLOSMap();
    bool Setup(const BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32> &);
    char GetAt(unsigned int, unsigned short) const;
    char GetAt(unsigned int) const;
    void SetAt(unsigned int, unsigned short, char);
    void SetAt(unsigned int, char);
    unsigned int GetNavMeshCount() const;
    BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> &GetNavMeshByIndex(unsigned int);
    bool GetNavMeshAndTriangleForIndex(unsigned int, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> &, unsigned short &) const;
    bool GetUnseenNavMeshAndTriangle(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> &, unsigned short &) const;
    char *GetArrayForNavMesh(unsigned int);
    bool GetOffsetForNavMesh(unsigned int, unsigned int &);
    unsigned int GetTriangleCount() const;
    float GetSeenPercent() const;
    void SetTrianglesSeen(unsigned int);
    void SetTrianglesUnseen(unsigned int);
    char GetMaxScore() const;
    char GetMinScore() const;
    void SetMaxScore(char);
    void SetMinScore(char);
    void ClearUnseenTriangles();
    void CreateDebugGeometry(BSGeometryConstructor &);
    NiPoint3 GetCenter();
    float GetRadius();
    bool IsNavMeshInMap(unsigned int) const;
    void IncRef() { _InterlockedIncrement(reinterpret_cast<volatile long *>(&iRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<volatile long *>(&iRefCount)); }

    BSTHashMap<unsigned int, unsigned int> NavMeshToOffsetMap;   // 0x0
    char *pTriangleScores;   // 0x30
    BSTArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> NavMeshes;   // 0x38
    unsigned int iTotalTriangleCount;   // 0x50
    unsigned int iTotalTrianglesSeen;   // 0x54
    unsigned int iTotalTrianglesUnseen;   // 0x58
    char iMaxScore;   // 0x5c
    char iMinScore;   // 0x5d
    NiPoint3 Center;   // 0x60
    float fRadius;   // 0x6c
    unsigned int iRefCount;   // 0x70
};   // 0x78
