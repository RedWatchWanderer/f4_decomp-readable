// Functions of bspathfinding/BSDynamicNavmesh in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Setting.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include <new>

// @f4 0x1424da5d0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_DynamicNavmesh_BuildThread_ResetAllNavmeshReplacements {
#define BSTARRAY_SPECIAL_MEMBERS

// Sets the thread's memory context for as long as it lives.
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPreviousContext(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~ScopedMemoryContext() { etMemContextS_2 = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

// src: PC_PDB_2019 (NavMeshInfo, a counted object; element type assumed)
class NavMeshInfo : public NiRefObject
{
};

// A counted pointer to a NiRefObject.
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
        {
            m_pObject->DecRefCount();
        }
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
class BSTSmartPointer
{
public:
    void reset()
    {
        T* pOld = pObject;
        if (pOld)
        {
            pObject = 0;
            if (_InterlockedDecrement(&pOld->iRefCount) == 0)
            {
                delete pOld;
            }
        }
    }

    T* pObject;
};

// src: PC_PDB_2019 (NavMesh: its reference count at 0x30)
class NavMesh
{
public:
    virtual ~NavMesh();

    char cData08[0x28];
    long iRefCount;   // 0x30
};


// src: modding community (BSTArray over an allocator and the shared base)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apCurrent) : pCurrent(apCurrent) {}
        bool operator!=(const iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        iterator& operator++() { ++pCurrent; return *this; }
        T& operator*() const { return *pCurrent; }

        T* pCurrent;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    // Destroys every element.
    void Clear()
    {
        const uint32_t uiCount = size;
        T* pItem = static_cast<T*>(this->data);
        for (uint32_t i = 0; i < uiCount; ++i)
        {
            pItem->~T();
            ++pItem;
        }
    }

    // Destroys every element and frees the buffer.
    void clear()
    {
        if (this->data)
        {
            Clear();
            Allocator::Deallocate();
            size = 0;
        }
    }
};

namespace DynamicNavmesh
{
    // src: PC_PDB_2019 (DynamicNavmesh::BuildThread: the navmesh replacements at 0x50)
    class BuildThread
    {
    public:
        // src: PC_PDB_2019 (NavmeshReplacementRecord, 48 bytes; field names assumed)
        struct NavmeshReplacementRecord
        {
            void* pInfo;                                                     // 0x00
            BSTSmartPointer<NavMesh> spReplacement;                          // 0x08
            BSTSmartPointer<NavMesh> spOriginal;                             // 0x10
            BSTArray<NiPointer<NavMeshInfo>, BSTArrayHeapAllocator> InfosA;  // 0x18
        };

    private:
        void ResetAllNavmeshReplacements();

        char cData00[0x50];
        BSTArray<NavmeshReplacementRecord, BSTArrayHeapAllocator> CurrentNavmeshReplacementsA;   // 0x50
    };

    // Drops every replacement navmesh and the infos kept with it.
    // src: PC_PDB_2019 0x1424da5d0
    void BuildThread::ResetAllNavmeshReplacements()
    {
        ScopedMemoryContext kContext(0x4a);
        for (BSTArray<NavmeshReplacementRecord, BSTArrayHeapAllocator>::iterator it = CurrentNavmeshReplacementsA.begin(), itEnd = CurrentNavmeshReplacementsA.end(); it != itEnd; ++it)
        {
            NavmeshReplacementRecord& rRecord = *it;
            rRecord.spReplacement.reset();
            BSTArray<NiPointer<NavMeshInfo>, BSTArrayHeapAllocator>& rInfos = rRecord.InfosA;
            rInfos.clear();
        }
    }
}
}   // namespace ns_DynamicNavmesh_BuildThread_ResetAllNavmeshReplacements
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1424dd060
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_DynamicNavmesh_BuildThread_BreakEdgeAndUpdateOpenEdgeList_BSNavmesh_int_u_short_BSScrapArray_BSFastNavmeshEdgeHandle {
#define BSTARRAY_SPECIAL_MEMBERS

// src: modding community (BSTArray over an allocator and the shared base)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PC_PDB_2019 (BSNavmeshTriangle, 0x18 bytes: vertices, neighbouring triangles per edge, flags at 0x10)
struct BSNavmeshTriangle
{
    unsigned short usVertices[3];     // 0x00
    unsigned short usTriangles[3];    // 0x06 (0xffff: an open edge)
    char cData0C[4];
    unsigned int uiEdgeFlags;         // 0x10 (bits 0-2: the edge is a portal)
    char cData14[4];
};

// src: PC_PDB_2019 (BSNavmesh: Triangles at 0x28)
class BSNavmesh
{
public:
    int BreakTriangleOnEdge(unsigned short ausTriangle, int aiEdge, unsigned short ausVertex);

    unsigned short GetTriangleCount() const { return static_cast<unsigned short>(Triangles.size); }

    char cData00[0x28];
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;   // 0x28
};

// src: PC_PDB_2019 (BSFastNavmeshEdgeHandle: the navmesh, the triangle, the edge)
struct BSFastNavmeshEdgeHandle
{
    BSFastNavmeshEdgeHandle(BSNavmesh* apNavmesh, unsigned short ausTriangle, int aiEdge)
        : pNavmesh(apNavmesh), usTriangle(ausTriangle), iEdge(aiEdge)
    {
    }

    BSNavmesh* pNavmesh;          // 0x00
    unsigned short usTriangle;    // 0x08
    char cPad0A[6];
    int iEdge;                    // 0x10
    char cPad14[4];
};

namespace DynamicNavmesh
{
    // src: PC_PDB_2019 (DynamicNavmesh::BuildThread)
    class BuildThread
    {
    private:
        void BreakEdgeAndUpdateOpenEdgeList(BSNavmesh* apNavmesh, int aOpenEdgeArrayIndex, unsigned short aVertIndex, BSScrapArray<BSFastNavmeshEdgeHandle>& arOpenEdgesA);
    };

    // Breaks the triangle on an open edge at a new vertex, then lists the open edges of the two triangles that adds.
    // src: PC_PDB_2019 0x1424dd060
    void BuildThread::BreakEdgeAndUpdateOpenEdgeList(BSNavmesh* apNavmesh, int aOpenEdgeArrayIndex, unsigned short aVertIndex, BSScrapArray<BSFastNavmeshEdgeHandle>& arOpenEdgesA)
    {
        const BSFastNavmeshEdgeHandle& rEdge = arOpenEdgesA[aOpenEdgeArrayIndex];
        apNavmesh->BreakTriangleOnEdge(rEdge.usTriangle, rEdge.iEdge, aVertIndex);
        const int iCount = apNavmesh->GetTriangleCount();
        for (unsigned short usTriangle = static_cast<unsigned short>(iCount - 2); usTriangle < iCount; ++usTriangle)
        {
            const BSNavmeshTriangle& rTriangle = apNavmesh->Triangles[usTriangle];
            for (int iSide = 0; iSide < 3; ++iSide)
            {
                if (!(rTriangle.uiEdgeFlags & (1 << iSide)) && rTriangle.usTriangles[iSide] == 0xffff)
                {
                    const uint32_t uiCapacity = arOpenEdgesA.capacity;
                    const uint32_t uiIndex = arOpenEdgesA.AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&arOpenEdgesA), uiCapacity, sizeof(BSFastNavmeshEdgeHandle));
                    new (&arOpenEdgesA[uiIndex]) BSFastNavmeshEdgeHandle(apNavmesh, usTriangle, iSide);
                }
            }
        }
    }
}
}   // namespace ns_DynamicNavmesh_BuildThread_BreakEdgeAndUpdateOpenEdgeList_BSNavmesh_int_u_short_BSScrapArray_BSFastNavmeshEdgeHandle
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1424e17d0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_AppendTo_BSDynamicNavmesh {
// src: PC_PDB_2019 0x1424e17d0
#define BSTARRAY_SPECIAL_MEMBERS

class BSNavmeshObstacleData : public NiRefObject {
};

template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& arSource) : m_pObject(arSource.m_pObject)
    {
        T* pObject = arSource.m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }

    T* m_pObject;
};

typedef NiPointer<BSNavmeshObstacleData> ObstaclePointer;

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

template bool BSTArray<ObstaclePointer, BSTArrayHeapAllocator>::AppendTo<ObstaclePointer, BSTArrayHeapAllocator>(
    BSTArray<ObstaclePointer, BSTArrayHeapAllocator>&) const;
}   // namespace ns_BSTArray_AppendTo_BSDynamicNavmesh
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
