// Functions of bspathfinding/MovementPathManagerAgentAvoidBox in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "Setting.h"

// @f4 0x14254b210
namespace ns_MovementPathManagerAgentAvoidBox_ctor {
class BSNavmeshInfo;
class BSPathingCell;
class BSPathingDoor;
class BSPathingLockData;
class BSPathingSolution;
class IMovementControllerRegisterInterface;
class BSTArrayHeapAllocator;
template <class T, class Allocator> class BSTArray;

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefCountPolicy>)
template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer();

    T* pPtr;   // 0x0
};

// src: PC_PDB_2019 (BSReadWriteLock, bscore/bsreadwritelock.h; uiLock is volatile-qualified in the PDB)
class BSReadWriteLock
{
public:
    BSReadWriteLock();   // 0x141b10910

    unsigned int uiWriterThread;     // 0x0
    volatile unsigned int uiLock;    // 0x4
};

// src: PC_PDB_2019 (BSPathingLocation, bspathfinding/bspathinglocation.h, 0x30)
class BSPathingLocation
{
public:
    BSPathingLocation();   // 0x142488da0

    NiPoint3 Location;                                                    // 0x00
    const BSNavmeshInfo* pNavMesh;                                        // 0x10
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;  // 0x18
    BSTSmartPointer<BSPathingCell> spCell;                                // 0x20
    unsigned short usTriangle;                                            // 0x28
    unsigned char uiFlags;                                                // 0x2a
    unsigned char uiClientData;                                           // 0x2b
};

// src: PC_PDB_2019 (MovementAvoidBoxQuery, 0x40); member names after the location: reasoned
class MovementAvoidBoxQuery
{
public:
    MovementAvoidBoxQuery() : fMaxX(FLT_MAX), fMaxY(FLT_MAX), fMaxZ(FLT_MAX) {}

    BSPathingLocation Location;   // 0x00
    float fMaxX;                  // 0x30
    float fMaxY;                  // 0x34
    float fMaxZ;                  // 0x38
};

// src: PC_PDB_2019 (MovementAvoidBoxResultSignal, 0x18; Set 0x142531d00); member names reasoned
class MovementAvoidBoxResultSignal
{
public:
    enum RESULT_TYPE
    {
        RT_NONE = -1   // src: reasoned name
    };

    // src: PC_PDB_2019 (MovementAvoidBoxResultSignal::Result)
    struct Result
    {
        Result() : eResult(RT_NONE) {}

        RESULT_TYPE eResult;          // 0x00
        BSTSmartPointer<void> spData; // 0x08
    };

    MovementAvoidBoxResultSignal() : iState(0) {}

    Result kResult;         // 0x00
    volatile long iState;   // 0x10; Set (0x142531d00) works on it with lock cmpxchg / xchg. volatile: no PDB citation found yet
};

// src: PC_PDB_2019 (MovementAgent, 0x18)
class MovementAgent
{
public:
    virtual ~MovementAgent();

    unsigned int uiAgentData[4];   // 0x08
};

// src: PC_PDB_2019 (IMovementPathManagerAgent)
struct IMovementPathManagerAgent
{
    virtual ~IMovementPathManagerAgent();
};

// src: PC_PDB_2019 (MovementPathManagerAgent, 0x20)
class MovementPathManagerAgent : public MovementAgent, public IMovementPathManagerAgent
{
public:
    MovementPathManagerAgent();   // 0x1424fee40
};

// src: PC_PDB_2019 (MovementPathManagerAgentAvoidBox, 0xb8)
class MovementPathManagerAgentAvoidBox : public MovementPathManagerAgent
{
public:
    enum STATE
    {
        S_NONE = 0   // src: reasoned name
    };

    MovementPathManagerAgentAvoidBox();
    virtual ~MovementPathManagerAgentAvoidBox();
    virtual void Activate();
    virtual void ClearPath();

    unsigned int MyID;                                           // 0x20
    IMovementControllerRegisterInterface* pRegisterInterface;    // 0x28
    STATE eState;                                                // 0x30
    float fNormalizedDeceleration;                               // 0x34
    MovementAvoidBoxQuery AvoidBoxQuery;                         // 0x38
    MovementAvoidBoxResultSignal AvoidBoxResult;                 // 0x78
    BSReadWriteLock Lock;                                        // 0x90
    BSTSmartPointer<BSPathingDoor> spLastDoor;                   // 0x98
    BSTSmartPointer<BSPathingLockData> spLockData;               // 0xa0
    BSTSmartPointer<BSPathingSolution> spPathingSolution;        // 0xa8
    bool bCanOpenDoors;                                          // 0xb0
};

// src: PC_PDB_2019 0x14254b210
MovementPathManagerAgentAvoidBox::MovementPathManagerAgentAvoidBox()
    : MyID(0)
    , pRegisterInterface(0)
    , eState(S_NONE)
    , fNormalizedDeceleration(0.0f)
{
}
}   // namespace ns_MovementPathManagerAgentAvoidBox_ctor

// @f4 0x14254b6d0
namespace ns_MovementPathManagerAgentAvoidBox_ClearPath {
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
protected:
    static void UpdateInitState(char* storage, unsigned int* state);

public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* pointer, bool aligned);
};

class BSPathingSolution {
public:
    ~BSPathingSolution();
    static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }

    volatile long refCount;
};

#pragma comment(linker, "/alternatename:??1BSPathingSolution@@QEAA@XZ=??1Container@@QEAA@XZ")

class BSPathingDoor {
public:
    virtual ~BSPathingDoor();
    volatile long refCount;
};

class MovementAvoidBoxPath {
public:
    virtual ~MovementAvoidBoxPath();
    volatile long refCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Acquire(T* object) { _InterlockedIncrement(&object->refCount); }
    template <class T> static void Release(T* object)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(nullptr) {}
    ~BSTSmartPointer()
    {
        if (pointer)
            Policy::Release(pointer);
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* next = other.pointer;
        T* previous = pointer;
        if (next != previous) {
            if (next)
                Policy::Acquire(next);
            pointer = next;
            if (previous)
                Policy::Release(previous);
        }
        return *this;
    }

    void reset()
    {
        T* previous = pointer;
        if (previous) {
            pointer = nullptr;
            Policy::Release(previous);
        }
    }

private:
    T* pointer;
};

class MovementAvoidBoxResultSignal {
public:
    enum RESULT_TYPE { kNoResult = 0 };

    struct Result {
        RESULT_TYPE type;
        BSTSmartPointer<MovementAvoidBoxPath> path;
    };

    bool TakeResult(Result& output)
    {
        const bool ready = _InterlockedCompareExchange(&signalState, kReading, kComplete) == kComplete;
        if (ready) {
            output = result;
            _InterlockedExchange(&signalState, kEmpty);
        }
        return ready;
    }

private:
    enum { kReading = -1, kEmpty = 0, kComplete = 1 };
    Result result;
    volatile long signalState;
};

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

private:
    unsigned int writerThread;
    volatile unsigned int lockState;
};

template <class T> struct BSAutoLockWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

class MovementAvoidBoxManager {
public:
    bool RemoveOperation(unsigned int agentId);
};

extern "C" bool bUseActorAvoidBox_uValue_str;
extern "C" MovementAvoidBoxManager* BSTSingletonSDMBase_pinstanceS_267;

class MovementAgent {
public:
    virtual ~MovementAgent();

private:
    unsigned int agentFlags;
    const void* movementState;
};

struct IMovementPathManagerAgent {
    virtual ~IMovementPathManagerAgent();
    virtual void ClearPath() = 0;
};

class MovementPathManagerAgent : public MovementAgent, public IMovementPathManagerAgent {
protected:
    unsigned int agentId;
    void* movementController;
};

class MovementPathManagerAgentAvoidBox : public MovementPathManagerAgent {
public:
    virtual void ClearPath();

private:
    enum QueryState { kIdle, kPending };
    QueryState queryState;
    float queryTime;
    unsigned char avoidanceLocation[0x30];
    float stopDistance;
    float stopTime;
    float avoidanceAngle;
    MovementAvoidBoxResultSignal resultSignal;
    BSReadWriteLock pathLock;
    BSTSmartPointer<BSPathingDoor> currentDoor;
    BSTSmartPointer<BSPathingDoor> pendingDoor;
    BSTSmartPointer<BSPathingSolution> alternatePath;
};

// src: PC_PDB_2019 0x14254b6d0
void MovementPathManagerAgentAvoidBox::ClearPath()
{
    if (!bUseActorAvoidBox_uValue_str)
        return;

    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(pathLock);
    if (queryState == kPending) {
        MovementAvoidBoxManager* manager = BSTSingletonSDMBase_pinstanceS_267;
        if (manager && !manager->RemoveOperation(agentId)) {
            MovementAvoidBoxResultSignal::Result result;
            resultSignal.TakeResult(result);
        }
    }
    queryState = kIdle;
    currentDoor.reset();
    alternatePath.reset();
}
}   // namespace ns_MovementPathManagerAgentAvoidBox_ClearPath

// @f4 0x142b3eb80
namespace ns_init_autoRegisterMovementPathManagerAgentAvoidBox {
class BSFixedString {
public:
    const char* data;
    BSFixedString(const char* str);
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& outCrc, uint64_t value, uint32_t seed);
}

class MovementAgent {
public:
    static void RegisterSaveType(uint8_t saveType, const BSFixedString& name);
};

struct NoOpPreviousValueFunctor {
    uint8_t dummy;
};

struct BSTScatterTable {
    uint8_t pad[0x618];
    void* entries;
};

struct BSTFactoryManager {
    uint64_t pad;
    BSTScatterTable table;
};

extern "C" {
extern uint32_t S4_MovementPathManagerAgentAvoidBox;
extern BSFixedString typeString_MovementPathManagerAgentAvoidBox;
extern void* autoRegisterMovementPathManagerAgentAvoidBox;
extern const void* AutoRegisterFactory_vftable_593;
extern const void* AutoRegisterMovementAgentCreator_vftable_23;
void atexit_MovementPathManagerAgentAvoidBox_QClassAgentType_typeString();
void atexit_autoRegisterMovementPathManagerAgentAvoidBox();
int atexit(void (*func)(void));
BSTFactoryManager& BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven();
bool BSTScatterTableKernel_SetAt_MovementHandlerAgentAnimationDriven(BSTScatterTable* table, void* entries, uint32_t hash, const BSFixedString& key, void* const& value, NoOpPreviousValueFunctor& functor);
void BSTScatterTableBase_Rehash_MovementHandlerAgentAnimationDriven(BSTScatterTable* table);
}

static inline uint32_t HashFixedString(const BSFixedString& str) {
    uint32_t crc;
    BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(str.data), 0);
    return crc;
}

static inline void InsertEntry(BSTScatterTable* table, const BSFixedString& key, void* const& value) {
    uint32_t hash = HashFixedString(key);
    NoOpPreviousValueFunctor functor;
    while (!BSTScatterTableKernel_SetAt_MovementHandlerAgentAnimationDriven(table, table->entries, hash, key, value, functor)) {
        BSTScatterTableBase_Rehash_MovementHandlerAgentAnimationDriven(table);
    }
}

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementPathManagerAgentAvoidBox>.
// src: PC_PDB_2019 0x142b3eb80
int InitMovementPathManagerAgentAvoidBoxCreator() {
    {
        if ((S4_MovementPathManagerAgentAvoidBox & 1) == 0) {
            S4_MovementPathManagerAgentAvoidBox |= 1;
            new (&typeString_MovementPathManagerAgentAvoidBox) BSFixedString("Avoid Box");
            atexit(atexit_MovementPathManagerAgentAvoidBox_QClassAgentType_typeString);
        }
        autoRegisterMovementPathManagerAgentAvoidBox = const_cast<void*>(static_cast<const void*>(&AutoRegisterFactory_vftable_593));
        void* creator = &autoRegisterMovementPathManagerAgentAvoidBox;
        BSTFactoryManager& mgr = BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven();
        InsertEntry(&mgr.table, typeString_MovementPathManagerAgentAvoidBox, creator);
        autoRegisterMovementPathManagerAgentAvoidBox = const_cast<void*>(static_cast<const void*>(&AutoRegisterMovementAgentCreator_vftable_23));
        MovementAgent::RegisterSaveType(16, typeString_MovementPathManagerAgentAvoidBox);
    }
    return atexit(atexit_autoRegisterMovementPathManagerAgentAvoidBox);
}
}   // namespace ns_init_autoRegisterMovementPathManagerAgentAvoidBox

// @f4 0x142b3eca0
namespace ns_init_bAvoidBoxTriggersFailure {
// src: PC_PDB_2019 0x142b3eca0: bAvoidBoxTriggersFailure. One definition, two functions: its dynamic initializer 0x142b3eca0 and its atexit
// destructor 0x142c03b10.
SettingT<INISettingCollection> bAvoidBoxTriggersFailure("bAvoidBoxTriggersFailure:Pathfinding", false);
}   // namespace ns_init_bAvoidBoxTriggersFailure

// @f4 0x142b3ed00
namespace ns_init_bUseActorAvoidBox {
// src: PC_PDB_2019 0x142b3ed00: bUseActorAvoidBox. One definition, two functions: its dynamic initializer 0x142b3ed00 and its atexit
// destructor 0x142c03b50.
SettingT<INISettingCollection> bUseActorAvoidBox("bUseActorAvoidBox:Pathfinding", true);
}   // namespace ns_init_bUseActorAvoidBox

// @f4 0x142c03b10
namespace ns_atexit_bAvoidBoxTriggersFailure {
// src: PC_PDB_2019 0x142b3eca0: bAvoidBoxTriggersFailure. One definition, two functions: its dynamic initializer 0x142b3eca0 and its atexit
// destructor 0x142c03b10.
SettingT<INISettingCollection> bAvoidBoxTriggersFailure("bAvoidBoxTriggersFailure:Pathfinding", false);
}   // namespace ns_atexit_bAvoidBoxTriggersFailure

// @f4 0x142c03b50
namespace ns_atexit_bUseActorAvoidBox {
// src: PC_PDB_2019 0x142b3ed00: bUseActorAvoidBox. One definition, two functions: its dynamic initializer 0x142b3ed00 and its atexit
// destructor 0x142c03b50.
SettingT<INISettingCollection> bUseActorAvoidBox("bUseActorAvoidBox:Pathfinding", true);
}   // namespace ns_atexit_bUseActorAvoidBox

// @f4 0x142c03b90
namespace ns_atexit_fDefaultAvoidBoxAvoidNodeRadiusSC {
// src: PC_PDB_2019 0x142b3ed60: fDefaultAvoidBoxAvoidNodeRadiusSC. One definition, two functions: its dynamic initializer 0x142b3ed60 and its atexit
// destructor 0x142c03b90.
SettingT<INISettingCollection> fDefaultAvoidBoxAvoidNodeRadiusSC("fDefaultAvoidBoxAvoidNodeRadius:Pathfinding", 32.0f);
}   // namespace ns_atexit_fDefaultAvoidBoxAvoidNodeRadiusSC

// @f4 0x142c03bd0
namespace ns_atexit_fMaxDistanceToOpenDoor {
// src: PC_PDB_2019 0x142b3edf0: fMaxDistanceToOpenDoor. One definition, two functions: its dynamic initializer 0x142b3edf0 and its atexit
// destructor 0x142c03bd0.
SettingT<INISettingCollection> fMaxDistanceToOpenDoor("fMaxDistanceToOpenDoor:Pathfinding", 150.0f);
}   // namespace ns_atexit_fMaxDistanceToOpenDoor
