// CombatPathManager: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods, enumerations)
#pragma once
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTHashMap.h"
#include "BSTSingletonSDM.h"
#include "BSTSmartPointer.h"
#include "combat/CombatPath.h"

class BSPathingRequest;
class BSPathingSolution;

class CombatPathManager : public BSTSingletonSDM<CombatPathManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    struct QueuedPathData;

    CombatPathManager();
    ~CombatPathManager();
    bool QueuePath(const CombatPath *, const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &);
    bool QueueRequest(const CombatPath *, const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &);
    bool SetPath(const CombatPath *, const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &);
    bool GetPath(const CombatPath *, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &, BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &);
    bool GetPath(const CombatPath *, BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &);
    CombatPath::STATE UpdatePath(const CombatPath *);
    void RemovePath(const CombatPath *);
protected:
    void SetPathData(const CombatPath *, const QueuedPathData &);
    bool GetPathData(const CombatPath *, QueuedPathData &);

public:
    BSTHashMap<CombatPath const *, QueuedPathData> PathMap;   // 0x8
    BSReadWriteLock Lock;   // 0x38
};   // 0x40
