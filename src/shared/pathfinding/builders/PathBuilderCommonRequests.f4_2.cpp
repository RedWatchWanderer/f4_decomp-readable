// Functions of shared/pathfinding/builders/PathBuilderCommonRequests in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x14079a0e0
namespace ns_AutoRegisterPathBuilderFactory_BuildPath_PathBuilderCommonRequests_3 {
// BSPathingRequest: vtable, reference count at +8, location at +0x10 (PC_PDB_2019 layout)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();
    virtual unsigned int GetType() const;        // slot 1
    volatile long iRefCount;                     // 0x8
};

class PathingRequestStopMoving : public BSPathingRequest
{
public:
    static unsigned int GetClassType();          // 0x140798c50
};

// BSPathingSolution: no vtable, reference count at +0
class BSPathingSolution
{
public:
    ~BSPathingSolution();                        // 0x14249c4f0
    void operator delete(void* a_ptr) { MemoryManager::Instance().Deallocate(a_ptr, false); }
    volatile long iRefCount;                     // 0x0
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* a_ptr)
    {
        if (a_ptr)
            _InterlockedIncrement(&a_ptr->iRefCount);
    }
    static void Release(T* a_ptr)
    {
        if (a_ptr && _InterlockedDecrement(&a_ptr->iRefCount) == 0)
            delete a_ptr;
    }
};

// The solution travels by value (the caller's copy, destroyed here).
template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* a_pPtr = nullptr) : pPtr(a_pPtr) { RefCountPolicy<T>::Acquire(pPtr); }
    BSTSmartPointer(const BSTSmartPointer& a_rhs) : pPtr(a_rhs.pPtr) { RefCountPolicy<T>::Acquire(pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }
    T* pPtr;                                     // 0x0
};

// A request pointer handed to a builder by const&; its holder counts the reference by hand (Q14: shaped for the bytes).
struct BSTPathingRequestRef
{
    BSPathingRequest* pPtr;                      // 0x0
};

unsigned int PathingRequestStopMoving_GetClassType();                    // PathingRequestStopMoving::GetClassType
bool BuildZeroLengthPath_PathBuilderCommonRequests(const BSTPathingRequestRef& arRequest, BSTSmartPointer<BSPathingSolution>& arSolution);   // BuildZeroLengthPath

// The builder of the zero-length path (its BuildPath is inlined into the factory below)
class PathBuilderStopMovingPath
{
public:
    bool BuildPath(const BSTPathingRequestRef& arRequest, BSTSmartPointer<BSPathingSolution>& arSolution) const
    {
        BSPathingRequest* pRequest = arRequest.pPtr;
        BSTPathingRequestRef spRequest = { pRequest };
        if (pRequest)
            _InterlockedIncrement(&pRequest->iRefCount);
        bool bResult = BuildZeroLengthPath_PathBuilderCommonRequests(spRequest, arSolution);
        // Q14: the reference is released through the pointer, not reloaded from spRequest
        if (pRequest && _InterlockedDecrement(&pRequest->iRefCount) == 0)
            delete pRequest;
        return bResult;
    }
};

// src: PC_PDB_2019 0x14079a0e0
bool AutoRegisterPathBuilderFactory_BuildPath_PathBuilderCommonRequests_2(const void* thisPtr, const BSTSmartPointer<BSPathingRequest>& aspRequest, BSTSmartPointer<BSPathingSolution> aspRetSolution)
{
    bool bResult;
    if (aspRequest.pPtr && aspRequest.pPtr->GetType() == PathingRequestStopMoving_GetClassType())
    {
        BSPathingRequest* pRequest = aspRequest.pPtr;
        BSTPathingRequestRef spRequest = { pRequest };
        if (pRequest)
            _InterlockedIncrement(&pRequest->iRefCount);
        PathBuilderStopMovingPath builder;
        bResult = builder.BuildPath(spRequest, aspRetSolution);
        // Q14: the reference is released through the pointer, not reloaded from spRequest
        if (pRequest && _InterlockedDecrement(&pRequest->iRefCount) == 0)
            delete pRequest;
    }
    else
    {
        bResult = false;
    }
    return bResult;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_BuildPath_PathBuilderCommonRequests_3
