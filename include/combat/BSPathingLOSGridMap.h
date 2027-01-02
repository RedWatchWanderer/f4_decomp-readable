// BSPathingLOSGridMap: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include <intrin.h>
#include "BSPathingLocation.h"
#include "BSReadWriteLock.h"
#include "BSTHashMap.h"
#include "BSTSmartPointer.h"

class BSNavmesh;
class BSPathingLOSGrid;
class BSPathingLOSMap;
class BSPathingLocation;
class BSPathingStreamRead;
class BSPathingStreamWrite;
struct BSTObjectArenaScrapAlloc;
class NiPoint3;
template<class T0, class T1, unsigned int N> class BSTObjectArena;

class BSPathingLOSGridMap
{
public:
    BSPathingLOSGridMap();
    virtual ~BSPathingLOSGridMap();
    void Initialize(const BSPathingLocation &, float);
    void Clear();
    void ClearSeen();
    void CopyTo(BSPathingLOSGridMap &) const;
    bool SetLOSMapFromSeenTriangles(BSTSmartPointer<BSPathingLOSMap, BSTSmartPointerIntrusiveRefCount> &);
    bool SetSeenTrianglesFromLOSMap(BSTSmartPointer<BSPathingLOSMap, BSTSmartPointerIntrusiveRefCount> &);
    float GetSeenPercent() const;
    void SetSightRadius(float);
    bool IsValid();
    const BSPathingLocation &GetCenter() const;
    NiPoint3 GetCenterPoint() const;
    float GetRadius() const;
    float GetSightRadius() const;
    bool IsLocationSeen(const BSPathingLocation &) const;
    bool SetLocationSeen(const BSPathingLocation &, bool);
    virtual void Read(BSPathingStreamRead &);
    virtual void Write(BSPathingStreamWrite &) const;
    void IncRef() { _InterlockedIncrement(reinterpret_cast<volatile long *>(&iRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<volatile long *>(&iRefCount)); }
protected:
    bool Setup(const BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32> &);

public:
    BSTHashMap<unsigned int, BSPathingLOSGrid *> NavMeshToLOSGridMap;   // 0x8
    float fPercentSeen;   // 0x38
    BSPathingLocation Center;   // 0x40
    float fRadius;   // 0x70
    float fSightRadius;   // 0x74
    BSReadWriteLock Lock;   // 0x78
    unsigned int iRefCount;   // 0x80
};   // 0x88
