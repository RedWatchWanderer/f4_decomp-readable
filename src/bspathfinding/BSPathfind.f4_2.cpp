// Functions of bspathfinding/BSPathfind in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"

// @f4 0x142493f30
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSPathing_BuildNavmeshInfoPathUsingPrecomputedPaths {
#define BSTARRAY_SPECIAL_MEMBERS

class BSPathingLockData;
class BSNavmeshInfo;

class BSIntrusiveRefCounted {
public:
    virtual ~BSIntrusiveRefCounted();
    volatile long uiRefCount;
};

class BSPathingDoor : public BSIntrusiveRefCounted {
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* apObject) {
        if (apObject && _InterlockedDecrement(&apObject->uiRefCount) == 0) {
            delete apObject;
        }
    }
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() {
        RefCountPolicy::Release(pObject);
    }

    T* pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (this->QBuffer()) {
            this->Deallocate();
            this->size = 0;
        }
    }

    template <class OtherT, class OtherAllocator>
    bool CopyTo(BSTArray<OtherT, OtherAllocator>& arDest) const;

    void Clear() {
        T* pData = static_cast<T*>(this->QBuffer());
        if (pData) {
            uint32_t uiCount = this->size;
            for (uint32_t i = 0; i < uiCount; ++i) {
                pData[i].~T();
            }
            this->size = 0;
        }
    }

    T& operator[](uint32_t auiIndex) {
        return static_cast<T*>(this->QBuffer())[auiIndex];
    }

    const T& operator[](uint32_t auiIndex) const {
        return static_cast<const T*>(this->QBuffer())[auiIndex];
    }
};

template <>
BSTArray<BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::~BSTArray();

template <class Allocator>
struct BSNavmeshInfoPathBase {
    BSTArray<const BSNavmeshInfo*, Allocator> NavmeshInfoA;
    BSTArray<BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>, Allocator> DoorsA;
};

struct BSScrapNavmeshInfoPath : public BSNavmeshInfoPathBase<BSScrapArrayAllocator> {
    BSScrapNavmeshInfoPath();
};

class BSPathing {
public:
    enum DOOR_LOCK_DISPOSITION {
        DOOR_LOCK_DISPOSITION_0 = 0
    };

    bool BuildNavmeshInfoPathUsingPrecomputedPaths(
        BSPathingLockData* apActorLockData,
        NiPoint3 const& arStartLocation,
        BSNavmeshInfo const* apStartMesh,
        NiPoint3 const& arGoalLocation,
        BSNavmeshInfo const* apGoalMesh,
        BSScrapNavmeshInfoPath& arOutNavmeshInfoPath,
        BSPathing::DOOR_LOCK_DISPOSITION aeDoorLockDisposition);
};

class BSNavmeshInfoSearch {
public:
    virtual ~BSNavmeshInfoSearch();

    bool Pathfind(
        BSPathingLockData* apActorLockData,
        NiPoint3 const& arStartLocation,
        BSNavmeshInfo const* apStartMesh,
        NiPoint3 const& arGoalLocation,
        BSNavmeshInfo const* apGoalMesh,
        BSScrapNavmeshInfoPath& arOutNavmeshInfoPath,
        BSPathing::DOOR_LOCK_DISPOSITION aeDoorLockDisposition,
        bool abReverse);
};

class BSPrecomputedNavmeshInfoSearch : public BSNavmeshInfoSearch {
public:
    BSPrecomputedNavmeshInfoSearch();
    virtual ~BSPrecomputedNavmeshInfoSearch();

    uint8_t m_data[0x238];
};

class BSPrecomputedNavmeshInfoPathMap {
public:
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* GetPrecomputedPath(
        const BSNavmeshInfo* apStart,
        const BSNavmeshInfo* apGoal) const;
};

extern BSPrecomputedNavmeshInfoPathMap* BSTSingletonExplicit_pInstanceS_28;

namespace BSPrecomputedNavmeshInfoPathUtils {
    bool ReversePath(const BSScrapNavmeshInfoPath& arSource, BSScrapNavmeshInfoPath& arDest);
    bool MergePaths(const BSScrapNavmeshInfoPath& arFirst, const BSScrapNavmeshInfoPath& arSecond, BSScrapNavmeshInfoPath& arDest);
    bool MergePaths(const BSScrapNavmeshInfoPath& arFirst, const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>& arMiddle, const BSScrapNavmeshInfoPath& arSecond, BSScrapNavmeshInfoPath& arDest);
}

// src: PC_PDB_2019 0x142493f30
bool BSPathing::BuildNavmeshInfoPathUsingPrecomputedPaths(
    BSPathingLockData* apActorLockData,
    NiPoint3 const& arStartLocation,
    BSNavmeshInfo const* apStartMesh,
    NiPoint3 const& arGoalLocation,
    BSNavmeshInfo const* apGoalMesh,
    BSScrapNavmeshInfoPath& arOutNavmeshInfoPath,
    BSPathing::DOOR_LOCK_DISPOSITION aeDoorLockDisposition)
{
    BSPrecomputedNavmeshInfoSearch searchToStartOfPrecomputed;
    bool bFoundPath = searchToStartOfPrecomputed.Pathfind(
        apActorLockData,
        arStartLocation,
        apStartMesh,
        arGoalLocation,
        apGoalMesh,
        arOutNavmeshInfoPath,
        aeDoorLockDisposition,
        false);

    if (bFoundPath) {
        const BSNavmeshInfo* pStartPrecomputed = arOutNavmeshInfoPath.NavmeshInfoA[arOutNavmeshInfoPath.NavmeshInfoA.size - 1];
        if (pStartPrecomputed != apGoalMesh) {
            BSScrapNavmeshInfoPath pathToStart;
            arOutNavmeshInfoPath.NavmeshInfoA.CopyTo(pathToStart.NavmeshInfoA);
            arOutNavmeshInfoPath.DoorsA.CopyTo(pathToStart.DoorsA);
            arOutNavmeshInfoPath.NavmeshInfoA.Clear();
            arOutNavmeshInfoPath.DoorsA.Clear();

            BSScrapNavmeshInfoPath pathToGoal;
            BSPrecomputedNavmeshInfoSearch searchToGoalOfPrecomputed;
            bFoundPath = searchToGoalOfPrecomputed.Pathfind(
                apActorLockData,
                arGoalLocation,
                apGoalMesh,
                arStartLocation,
                apStartMesh,
                pathToGoal,
                aeDoorLockDisposition,
                true);

            if (bFoundPath) {
                const BSNavmeshInfo* pGoalPrecomputed = pathToGoal.NavmeshInfoA[pathToGoal.NavmeshInfoA.size - 1];
                if (pGoalPrecomputed != apStartMesh) {
                    if (pStartPrecomputed == pGoalPrecomputed) {
                        bFoundPath = BSPrecomputedNavmeshInfoPathUtils::MergePaths(pathToStart, pathToGoal, arOutNavmeshInfoPath);
                    } else {
                        const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pPrecomputedPath =
                            BSTSingletonExplicit_pInstanceS_28->GetPrecomputedPath(pStartPrecomputed, pGoalPrecomputed);
                        bFoundPath = (pPrecomputedPath != 0);
                        if (bFoundPath) {
                            bFoundPath = BSPrecomputedNavmeshInfoPathUtils::MergePaths(
                                pathToStart, *pPrecomputedPath, pathToGoal, arOutNavmeshInfoPath);
                        }
                    }
                } else {
                    bFoundPath = BSPrecomputedNavmeshInfoPathUtils::ReversePath(pathToGoal, arOutNavmeshInfoPath);
                }
            }
        }
    }

    return bFoundPath;
}
}   // namespace ns_BSPathing_BuildNavmeshInfoPathUsingPrecomputedPaths
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1424959e0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_AppendTo_BSTArray_BSPathingNode_BSTArrayHeapAllocator {
// src: PC_PDB_2019 0x1424959e0
#define BSTARRAY_SPECIAL_MEMBERS

class BSPathingNode {
public:
    BSPathingNode(const BSPathingNode& arSource);

    char cData[0x48];
};

template <class T>
class BSTArrayConstIterator {
public:
    __forceinline BSTArrayConstIterator(const T* apElement) : pElement(apElement) {}
    __forceinline bool operator!=(const BSTArrayConstIterator& arOther) const { return pElement != arOther.pElement; }
    __forceinline BSTArrayConstIterator& operator++()
    {
        ++pElement;
        return *this;
    }
    __forceinline const T& operator*() const { return *pElement; }

    const T* pElement;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class U, class A>
    bool AppendTo(BSTArray<U, A>& arDestArray) const;

    __forceinline bool Reserve(unsigned int auiCount)
    {
        if (this->capacity < auiCount)
            return SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, auiCount, sizeof(T));
        return true;
    }

    __forceinline unsigned int Grow()
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        return AddUninitialized(kFunctor, this->capacity, sizeof(T));
    }

    __forceinline void Add(const T& arValue)
    {
        unsigned int uiIndex = Grow();
        if (uiIndex != 0xffffffff)
            new (static_cast<T*>(this->Allocator::data) + uiIndex) T(arValue);
    }

    __forceinline const T* begin() const
    {
        if (!size)
            return 0;
        return static_cast<const T*>(this->Allocator::data);
    }
    __forceinline const T* end() const
    {
        if (!size)
            return 0;
        return static_cast<const T*>(this->Allocator::data) + size;
    }
};

template <class T, class Allocator>
template <class U, class A>
bool BSTArray<T, Allocator>::AppendTo(BSTArray<U, A>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.Reserve(size + arDestArray.size)) {
        bResult = true;
        for (BSTArrayConstIterator<T> it = begin(), itEnd = end(); it != itEnd; ++it)
            arDestArray.Add(*it);
    }
    return bResult;
}

template bool BSTArray<BSPathingNode, BSScrapArrayAllocator>::AppendTo<BSPathingNode, BSTArrayHeapAllocator>(
    BSTArray<BSPathingNode, BSTArrayHeapAllocator>&) const;
}   // namespace ns_BSTArray_AppendTo_BSTArray_BSPathingNode_BSTArrayHeapAllocator
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142499a50
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_SortIntersectingEdgesFunctor_dtor {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSPathing {
class EdgeFoundVisitor {
public:
    virtual ~EdgeFoundVisitor() {}
};
}

struct IntersectingEdgeArray : BSScrapArrayAllocator, BSTArrayBase {
    ~IntersectingEdgeArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

namespace {
struct SortIntersectingEdgesFunctor : public BSPathing::EdgeFoundVisitor {
public:
    virtual ~SortIntersectingEdgesFunctor();
    IntersectingEdgeArray edges;
};

// src: PC_PDB_2019 0x142499a50
SortIntersectingEdgesFunctor::~SortIntersectingEdgesFunctor() {}
}
}   // namespace ns_SortIntersectingEdgesFunctor_dtor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14249a890
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_SortIntersectingEdgesFunctor_scalar_deleting_dtor {
#define BSTARRAY_SPECIAL_MEMBERS

extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(char* buffer, uint32_t* initFence);

namespace BSPathing {
class EdgeFoundVisitor {
public:
    virtual ~EdgeFoundVisitor() {}
    static void operator delete(void* memory) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Deallocate(memory, false);
    }
};
}

struct IntersectingEdgeArray : BSScrapArrayAllocator, BSTArrayBase {
    ~IntersectingEdgeArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

namespace {
struct SortIntersectingEdgesFunctor : public BSPathing::EdgeFoundVisitor {
public:
    virtual ~SortIntersectingEdgesFunctor() {}
    void* SortIntersectingEdgesFunctor_scalar_deleting_dtor(unsigned int flags);
    IntersectingEdgeArray edges;
};
}

// src: PC_PDB_2019 0x14249a890
void* SortIntersectingEdgesFunctor::SortIntersectingEdgesFunctor_scalar_deleting_dtor(unsigned int flags) {
    this->SortIntersectingEdgesFunctor::~SortIntersectingEdgesFunctor();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}
}   // namespace ns_SortIntersectingEdgesFunctor_scalar_deleting_dtor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
