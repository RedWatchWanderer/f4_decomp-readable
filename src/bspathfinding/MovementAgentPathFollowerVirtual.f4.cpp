// Functions of bspathfinding/MovementAgentPathFollowerVirtual in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSReadWriteLock.h"
#include "MemoryManager.h"
#include "shared/IMovementPathManagerAgent.h"
#include "shared/IMovementPlannerAgent.h"
#include "shared/IMovementQueryPathFollowing.h"
#include "shared/MovementAgent.h"

// @f4 0x142542f70  bspathfinding/MovementAgentPathFollowerVirtual.cpp:648
void BSReadWriteLock_LockForWrite(BSReadWriteLock* apLock);
void BSReadWriteLock_UnlockWrite(BSReadWriteLock* apLock);

class BSAutoWriteLock {
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { BSReadWriteLock_LockForWrite(pLock); }
    ~BSAutoWriteLock() { if (pLock) BSReadWriteLock_UnlockWrite(pLock); }

    BSReadWriteLock* pLock;
};

class BSPathingRequest {
public:
    virtual ~BSPathingRequest();

    void DecRef() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) == 0)
            delete this;
    }

    unsigned int uiRefCount;
};

class BSPathingSolution;
void BSPathingSolution_dtor(BSPathingSolution* apSolution);

class BSPathingSolution {
public:
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    void DecRef() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) == 0) {
            BSPathingSolution_dtor(this);
            operator delete(this);
        }
    }

    unsigned int uiRefCount;
};

template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer& operator=(T* apNew) {
        if (pPtr != apNew) {
            T* pOld = pPtr;
            pPtr = apNew;
            if (pOld)
                pOld->DecRef();
        }
        return *this;
    }

    T* pPtr;
};


class IMovementSetPathFollowing {
public:
    enum STOP_MOVING_PREFERENCE { STOP_MOVING_ALWAYS = 0 };
    enum STOP_MOVING_RESULT { STOP_MOVING_NO_CHANGE = 0, STOP_MOVING_PATH_WILL_COMPLETE = 1, STOP_MOVING_PATH_WILL_FAIL = 2 };

    virtual ~IMovementSetPathFollowing();
    virtual STOP_MOVING_RESULT StopMoving(STOP_MOVING_PREFERENCE aePreference) = 0;
};

class MovementAgentPathFollowerVirtual : public MovementAgent, public IMovementPlannerAgent, public IMovementPathManagerAgent,
                                         public IMovementQueryPathFollowing, public IMovementSetPathFollowing {
public:
    enum PATH_FOLLOWER_STATE { PATH_FOLLOWER_STATE_IDLE, PATH_FOLLOWER_STATE_FOLLOWING_VIRTUAL_PATH, PATH_FOLLOWER_STATE_PATH_COMPLETE, PATH_FOLLOWER_STATE_PATH_INTERRUPTED };

    // src: PDB signature
    virtual STOP_MOVING_RESULT StopMoving(STOP_MOVING_PREFERENCE aePreference);

    BSReadWriteLock Lock;
    PATH_FOLLOWER_STATE eState;
    BSTSmartPointer<BSPathingRequest> spRequest;
    BSTSmartPointer<BSPathingSolution> spPath;
    BSPathingRequest* pRegisterInterface;
};

IMovementSetPathFollowing::STOP_MOVING_RESULT MovementAgentPathFollowerVirtual::StopMoving(STOP_MOVING_PREFERENCE aePreference)
{
    BSAutoWriteLock kLock(&Lock);
    STOP_MOVING_RESULT eResult = STOP_MOVING_NO_CHANGE;
    if (aePreference == STOP_MOVING_ALWAYS) {
        eState = PATH_FOLLOWER_STATE_PATH_INTERRUPTED;
        spRequest = 0;
        spPath = 0;
        eResult = STOP_MOVING_PATH_WILL_FAIL;
    }
    return eResult;
}
