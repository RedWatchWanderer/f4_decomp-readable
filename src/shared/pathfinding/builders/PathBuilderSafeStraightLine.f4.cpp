// Functions of shared/pathfinding/builders/PathBuilderSafeStraightLine in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "shared/Handler.h"
#include "types/BSPathingSolution.h"
#include "MemoryManager.h"

// @f4 0x1407a6c60  bspathfinding/BSPathfind.h:563

struct HeapManager {
    uint32_t field_00;
};

void BSPathingSolution_dtor(void* block);


struct SharedBlockRef {
    BSPathingSolution* pPtr;

    SharedBlockRef(const SharedBlockRef& other)
    {
        pPtr = other.pPtr;
        if (pPtr != 0)
            _InterlockedIncrement(reinterpret_cast<long*>(&pPtr->uiRefCount));
    }

    ~SharedBlockRef()
    {
        BSPathingSolution* held = pPtr;
        if (held != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&held->uiRefCount)) == 0) {
            BSPathingSolution_dtor(held);
            MemoryManager::Instance().Deallocate(held, false);
        }
    }
};
struct BSPathingRequest {
    virtual ~BSPathingRequest();
    virtual uint32_t GetType();
    int32_t uiRefCount;
};

struct CountedRef {
    BSPathingRequest* object;
};


uint32_t PathingRequestSafeStraightLine_GetClassType();
bool PathBuilderSafeStraightLine_BuildPathToSafeStraightLine(CountedRef* target, SharedBlockRef* source);

// Runs a handler on the request object when its type matches the expected one.
bool AutoRegisterPathBuilderFactory_BuildPath_PathingRequestSafeStraightLine(Handler* handler, const CountedRef& aspRequest, SharedBlockRef aspRetSolution)
{
    bool bret;
    if (aspRequest.object != 0 && aspRequest.object->GetType() == PathingRequestSafeStraightLine_GetClassType()) {
        BSPathingRequest* object = aspRequest.object;
        CountedRef copy = { object };
        if (object != 0)
            _InterlockedIncrement(reinterpret_cast<long*>(&object->uiRefCount));
        bret = PathBuilderSafeStraightLine_BuildPathToSafeStraightLine(&copy, &aspRetSolution);
        if (object != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&object->uiRefCount)) == 0)
            delete object;
    } else {
        bret = false;
    }
    return bret;
}


