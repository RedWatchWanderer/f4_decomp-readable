// Functions of bspathfinding/MovementAvoidBoxManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <cstdint>
#include <intrin.h>
#include "Setting.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSPathingCell.h"

struct FindAvoidBoxOperationByNumericID;

// @f4 0x1425309f0  bspathfinding/MovementAvoidBoxManager.cpp:103
namespace ns_MovementAvoidBoxManager_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes the one object of a class reachable through a global.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
template <class T, T** Instance>
struct BSTSingletonSDM {
    BSTSingletonSDM() { *Instance = static_cast<T*>(this); }
};


class MovementAvoidBoxManager;
// The one MovementAvoidBoxManager.  src: reasoned (.data)
extern MovementAvoidBoxManager* BSTSingletonSDMBase_pinstanceS_MovementAvoidBoxManager;

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}

    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

// Keeps the boxes moving actors avoid.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class MovementAvoidBoxManager : public BSTSingletonSDM<MovementAvoidBoxManager, &BSTSingletonSDMBase_pinstanceS_MovementAvoidBoxManager> {
public:
    MovementAvoidBoxManager();

    uint32_t unknown00;
    BSReadWriteLock lock;
    BSTArray boxes;
};

// src: modding community (Buffout 4 PDB)
MovementAvoidBoxManager::MovementAvoidBoxManager()
{
}
}   // namespace ns_MovementAvoidBoxManager_ctor

// @f4 0x142530a40  bspathfinding/MovementAvoidBoxManager.cpp:110
namespace ns_MovementAvoidBoxManager_dtor {
extern void* BSTSingletonSDMBase_pinstanceS_MovementAvoidBoxManager;  // the current instance

void MovementAvoidBoxManager_RemoveAllPendingOperations(void* object, uint32_t mode);
void BSTArray_MovementAvoidBoxOperation_BSTArrayHeapAllocator_dtor(void* member);

// Shuts the object down: MovementAvoidBoxManager_RemoveAllPendingOperations with mode 0, BSTArray_MovementAvoidBoxOperation_BSTArrayHeapAllocator_dtor on the member at +0x10, then clears the instance
// pointer BSTSingletonSDMBase_pinstanceS_MovementAvoidBoxManager.
void MovementAvoidBoxManager_dtor(char* object)
{
    MovementAvoidBoxManager_RemoveAllPendingOperations(object, 0);
    BSTArray_MovementAvoidBoxOperation_BSTArrayHeapAllocator_dtor(object + 0x10);
    BSTSingletonSDMBase_pinstanceS_MovementAvoidBoxManager = 0;
}
}   // namespace ns_MovementAvoidBoxManager_dtor

// @f4 0x142530a70  bspathfinding/MovementAvoidBoxManager.cpp:132
namespace ns_MovementAvoidBoxManager_AddOperation {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct MovementAvoidBoxQuery {
    uint8_t unk0[0x30];
    float fRadius;
    float fHeightOffset;
    float fZAngle;
};

struct MovementAvoidBoxOperation {
    uint32_t iSenderID;
    uint32_t unk0;
    uint8_t m_08[0x30];
    float Query_fRadius;
    float Query_fHeightOffset;
    float Query_fZAngle;
    uint32_t unk1;
    void* pResult;
};

struct BSTArray_MovementAvoidBoxOperation {
    MovementAvoidBoxOperation* pBuffer;
    uint32_t iAllocSize;
    uint32_t unk;
    uint32_t iSize;
};

extern "C" {
    void __fastcall BSPathingLocation_ctor_2(void* dst, MovementAvoidBoxQuery* arg);
    void __fastcall BSTArray_MovementAvoidBoxOperation_BSTArrayHeapAllocator_Add(void* arr, MovementAvoidBoxOperation* e);
    void __fastcall BSPathingLocation_dtor(void* p);
}

struct MovementAvoidBoxManager {
    uint32_t unk0;
    BSSpinLock PendingOperationsLock;
    uint32_t unk1;
    BSTArray_MovementAvoidBoxOperation m_10;

    bool target(uint32_t id, MovementAvoidBoxQuery* arg, void* p4);
};

// src: PC_PDB_2019 0x142530a70
bool MovementAvoidBoxManager::target(uint32_t id, MovementAvoidBoxQuery* arg, void* p4) {
    LockGuard guard(&PendingOperationsLock);
    BSTArray_MovementAvoidBoxOperation* ops = &m_10;
    int32_t idx = -1;
    for (uint32_t i = 0; i < ops->iSize && idx == -1; ++i) {
        if (ops->pBuffer[i].iSenderID == id) {
            idx = i;
        }
    }
    bool bret = (idx == -1);
    if (bret) {
        MovementAvoidBoxOperation op;
        op.iSenderID = id;
        BSPathingLocation_ctor_2(op.m_08, arg);
        op.Query_fRadius = arg->fRadius;
        op.Query_fHeightOffset = arg->fHeightOffset;
        op.Query_fZAngle = arg->fZAngle;
        op.pResult = p4;
        BSTArray_MovementAvoidBoxOperation_BSTArrayHeapAllocator_Add(ops, &op);
        BSPathingLocation_dtor(op.m_08);
    }
    return bret;
}
}   // namespace ns_MovementAvoidBoxManager_AddOperation

// @f4 0x142530b90  bspathfinding/MovementAvoidBoxManager.cpp:155
namespace ns_MovementAvoidBoxManager_RemoveOperation {
class MovementAvoidBoxOperation
{
public:
    uint32_t senderID;              // 0x00
    char pad04[0x50 - 4];
};

struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* l) throw() : lock(l) { lock->Lock(); }
    ~BSAutoLock() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Remove(uint32_t index, uint32_t count) throw();
    T& operator[](uint32_t index) { return ((T*)this->data)[index]; }
};

class MovementAvoidBoxManager
{
public:
    bool RemoveOperation(uint32_t aiSenderID);

    char pad00[4];
    BSSpinLock PendingOperationsLock;       // 0x04
    char padC[4];
    BSTArray<MovementAvoidBoxOperation, BSTArrayHeapAllocator> PendingOperationsA;   // 0x10 (data, capacity), size at 0x20
};

// src: PC_PDB_2019 0x142530b90
bool MovementAvoidBoxManager::RemoveOperation(uint32_t aiSenderID)
{
    BSAutoLock lock(&PendingOperationsLock);
    BSTArray<MovementAvoidBoxOperation, BSTArrayHeapAllocator>& ops = PendingOperationsA;
    uint32_t found = 0xffffffff;
    for (uint32_t i = 0; i < ops.size; ++i)
    {
        if (found != 0xffffffff)
            break;
        if (ops[i].senderID == aiSenderID)
            found = i;
    }
    bool result = found != 0xffffffff;
    if (result)
        ops.Remove(found, 1);
    return result;
}
}   // namespace ns_MovementAvoidBoxManager_RemoveOperation

// @f4 0x142531670  bscore/bstarrayalg.h:197
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0Stride50FromIndex(const BSTArrayHeapAllocator* entries, const uint32_t* key, uint32_t start,
    const FindAvoidBoxOperationByNumericID& arFunctor) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 20 + 0] == *key) {
            result = i;
        }
    }
    return result;
}

// @f4 0x1425316c0  bscore/BSTArray.inl:43
namespace ns_BSTArray_MovementAvoidBoxOperation_BSTArrayHeapAllocator_ctor {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_MovementAvoidBoxOperation_BSTArrayHeapAllocator_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_MovementAvoidBoxOperation_BSTArrayHeapAllocator_ctor

// @f4 0x142531710  bspathfinding/MovementAvoidBoxManager.cpp:63
namespace ns_MovementAvoidBoxOperation_ctor_MovementAvoidBoxManager {
class BSPathingLocation
{
public:
    BSPathingLocation(BSPathingLocation const& rOther);

    unsigned __int64 m_pad_0000[6];                        // +0x00, 48 bytes
};

class MovementAvoidBoxQuery
{
public:
    BSPathingLocation Location;                             // +0x00
    float fRadius;                                          // +0x30
    float fHeightOffset;                                    // +0x34
    float fZAngle;                                          // +0x38
};

class MovementAvoidBoxResultSignal
{
public:
    unsigned char m_pad_0000[24];
};

class MovementAvoidBoxOperation
{
public:
    MovementAvoidBoxOperation(MovementAvoidBoxOperation const& arOperation);
    MovementAvoidBoxOperation(unsigned int aiSenderID, MovementAvoidBoxQuery const& arQuery,
                              MovementAvoidBoxResultSignal& arResult);

    unsigned int iSenderID;                                 // +0x00
    MovementAvoidBoxQuery Query;                            // +0x08
    MovementAvoidBoxResultSignal* pResult;                  // +0x48
};

// src: PC_PDB_2019 0x142531710
MovementAvoidBoxOperation::MovementAvoidBoxOperation(MovementAvoidBoxOperation const& arOperation)
    : iSenderID(arOperation.iSenderID)
    , Query(arOperation.Query)
    , pResult(arOperation.pResult)
{
}
}   // namespace ns_MovementAvoidBoxOperation_ctor_MovementAvoidBoxManager

// @f4 0x142531780  bspathfinding/MovementAvoidBoxManager.cpp:55
class BSPathingLocation
{
public:
    BSPathingLocation(BSPathingLocation const& rOther);

    unsigned __int64 m_pad_0000[6];                        // +0x00, 48 bytes
};

class MovementAvoidBoxQuery
{
public:
    BSPathingLocation Location;                             // +0x00
    float fRadius;                                          // +0x30
    float fHeightOffset;                                    // +0x34
    float fZAngle;                                          // +0x38
};

class MovementAvoidBoxResultSignal
{
public:
    unsigned char m_pad_0000[24];
};

class MovementAvoidBoxOperation
{
public:
    MovementAvoidBoxOperation(MovementAvoidBoxOperation const& arOperation);
    MovementAvoidBoxOperation(unsigned int aiSenderID, MovementAvoidBoxQuery const& arQuery,
                              MovementAvoidBoxResultSignal& arResult);

    unsigned int iSenderID;                                 // +0x00
    MovementAvoidBoxQuery Query;                            // +0x08
    MovementAvoidBoxResultSignal* pResult;                  // +0x48
};

// src: PC_PDB_2019 0x142531780
MovementAvoidBoxOperation::MovementAvoidBoxOperation(unsigned int aiSenderID, MovementAvoidBoxQuery const& arQuery,
                                                   MovementAvoidBoxResultSignal& arResult)
    : iSenderID(aiSenderID)
    , Query(arQuery)
    , pResult(&arResult)
{
}

// @f4 0x1425317e0  bspathfinding/MovementAvoidBoxQuery.h:64
namespace ns_MovementAvoidBoxQuery_ctor_MovementAvoidBoxManager {
void BSPathingLocation_ctor_2(void* object, const void* source);

// Copies the common part from the source (BSPathingLocation_ctor_2) and the three 32-bit values at +0x30; returns the object.
char* MovementAvoidBoxQuery_ctor_MovementAvoidBoxManager(char* object, const char* arAvoidBoxQuery)
{
    BSPathingLocation_ctor_2(object, arAvoidBoxQuery);
    uint32_t* target = reinterpret_cast<uint32_t*>(object + 0x30);
    const uint32_t* values = reinterpret_cast<const uint32_t*>(arAvoidBoxQuery + 0x30);
    target[0] = values[0];
    target[1] = values[1];
    target[2] = values[2];
    return object;
}
}   // namespace ns_MovementAvoidBoxQuery_ctor_MovementAvoidBoxManager

// @f4 0x142531840  bscore/BSTArray.inl:155
namespace ns_BSTArray_MovementAvoidBoxOperation_BSTArrayHeapAllocator_dtor {
// src: PC_PDB_2019 0x142531840

extern "C" {
    void BSTArrayBase_dtor(BSTArrayBase*);
    void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);
}

class BSPathingLocation {
public:
    ~BSPathingLocation();
    char pad[0x30];
};

class MovementAvoidBoxResultSignal;
class MovementAvoidBoxOperation {
public:
    uint32_t pad00;
    uint32_t pad04;
    BSPathingLocation location;
    uint32_t pad38;
    uint32_t pad3c;
    uint32_t pad40;
    uint32_t pad44;
    MovementAvoidBoxResultSignal* pad48;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray();

    void DestructItems(uint32_t a_start, uint32_t a_count) {
        if (!a_count) return;
        T* p = (T*)this->data + a_start;
        for (uint32_t i = 0; i < a_count; ++i) {
            p[i].~T();
        }
    }
};

BSTArray<MovementAvoidBoxOperation, BSTArrayHeapAllocator>::~BSTArray() {
    if (this->data) {
        DestructItems(0, this->size);
        this->Deallocate();
        this->size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_MovementAvoidBoxOperation_BSTArrayHeapAllocator_dtor

// @f4 0x142531920  bspathfinding/MovementAvoidBoxResultSignal.h:69
namespace ns_MovementAvoidBoxResultSignal_Result_operator_assign {
struct BSPathingDoor {
    void** vtable;
    volatile long uiRefCount;
    uint32_t unk0c;
};

struct MovementAvoidBoxResultSignal_Result {
    uint32_t eType;
    uint32_t pad04;
    BSPathingDoor* spDoor;
};

typedef void (*FUN_VTABLE_DTOR)(BSPathingDoor*, int);

extern "C" MovementAvoidBoxResultSignal_Result* MovementAvoidBoxResultSignal_Result_operator_assign(MovementAvoidBoxResultSignal_Result* self, MovementAvoidBoxResultSignal_Result* arResult)
{
    self->eType = arResult->eType;
    BSPathingDoor* newPtr = arResult->spDoor;
    BSPathingDoor* oldPtr = self->spDoor;
    if (newPtr != oldPtr) {
        if (newPtr != nullptr) {
            _InterlockedIncrement(&newPtr->uiRefCount);
        }
        self->spDoor = newPtr;
        if (oldPtr != nullptr) {
            if (_InterlockedDecrement(&oldPtr->uiRefCount) == 0) {
                FUN_VTABLE_DTOR dtor =
                    reinterpret_cast<FUN_VTABLE_DTOR>(oldPtr->vtable[0]);
                dtor(oldPtr, 1);
            }
        }
    }
    return self;
}
}   // namespace ns_MovementAvoidBoxResultSignal_Result_operator_assign

// @f4 0x1425319a0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPathingLocation_dtor(void*, int);

void* MovementAvoidBoxOperation_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSPathingLocation_dtor((char*)apArg1 + 8, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x142531ae0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_MovementAvoidBoxOperation {
struct MovementAvoidBoxOperation;  // MovementAvoidBoxOperation

// BSTArray<MovementAvoidBoxOperation, BSTArrayHeapAllocator>
struct MovementAvoidBoxOperationArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t MovementAvoidBoxOperationArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 80  /* sizeof(MovementAvoidBoxOperation) */);
}
}   // namespace ns_BSTArray_AddUninitialized_MovementAvoidBoxOperation

// @f4 0x142531b20  bscore/BSTArray.inl:1188
namespace ns_BSTArray_MovementAvoidBoxOperation_BSTArrayHeapAllocator_Clear {
extern "C" void BSPathingLocation_dtor(void* member);

struct Elem {
    uint8_t pad00[0x8];
    uint8_t member[0x48];
    ~Elem() { BSPathingLocation_dtor(member); }
};

struct ElementArray : BSTArrayHeapAllocator, BSTArrayBase {
    static __forceinline void DestroyItems(Elem* p, uint32_t count) {
        for (size_t i = count; i > 0; --i) {
            p->~Elem();
            ++p;
        }
    }

    void ClearElements(bool dealloc);
};

// Destroys all array elements via BSPathingLocation_dtor and optionally frees the buffer.
// src: reasoned name
void ElementArray::ClearElements(bool abFreeMemory) {
    if (data) {
        if (size) {
            DestroyItems((Elem*)data, size);
        }
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_MovementAvoidBoxOperation_BSTArrayHeapAllocator_Clear

// @f4 0x142531b90  bscore/BSTArray.inl:1452
namespace ns_BSTArray_MovementAvoidBoxOperation_BSTArrayHeapAllocator_DestructItems {
struct MovementAvoidBoxQuery;
extern void BSPathingLocation_dtor(MovementAvoidBoxQuery* location);

struct MovementAvoidBoxQuery {
    float position[3];
    unsigned char locationData[36];
    ~MovementAvoidBoxQuery() { BSPathingLocation_dtor(this); }
};

class MovementAvoidBoxOperation {
    unsigned char operationData[8];
    MovementAvoidBoxQuery location;
    unsigned char boxData[24];
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <>
// src: PC_PDB_2019 0x142531b90
void BSTArray<MovementAvoidBoxOperation, BSTArrayHeapAllocator>::DestructItems(
    unsigned int aiStartIndex, unsigned int aiCount)
{
    MovementAvoidBoxOperation* ploc = static_cast<MovementAvoidBoxOperation*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        ploc[i].~MovementAvoidBoxOperation();
}
}   // namespace ns_BSTArray_MovementAvoidBoxOperation_BSTArrayHeapAllocator_DestructItems

// @f4 0x142531bd0  bscore/BSTArray.inl:1478
// src: PDB 1.10.155 name BSTArray::MoveItems; description (ours): moves the requested elements in the array’s allocated storage.
void BSTArray_MovementAvoidBoxOperation_BSTArrayHeapAllocator_MoveItems(uint8_t* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount) {
    reinterpret_cast<BSTArrayBase*>(array + 0x10)->MoveItems(reinterpret_cast<BSTArrayHeapAllocator*>(array)->data, aiDestIndex, aiSrcIndex, aiCount, 0x50);
}

// @f4 0x142531c30  bscore/BSTArray.inl:1040
namespace ns_BSTArray_MovementAvoidBoxOperation_BSTArrayHeapAllocator_Remove {
class MovementAvoidBoxResultSignal;

struct BSPathingLocation {
    float Location[3];
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
    ~BSPathingLocation();
};
struct MovementAvoidBoxQuery {
    BSPathingLocation data;
    float x, y, z;
};
class MovementAvoidBoxOperation {
    unsigned int iSenderID;
    MovementAvoidBoxQuery Query;
    MovementAvoidBoxResultSignal* pResult;
};
template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    void Remove(unsigned aiIndex, unsigned aiHowMany);
};

template <>
// src: PC_PDB_2019 0x142531c30
void BSTArray<MovementAvoidBoxOperation, BSTArrayHeapAllocator>::Remove(unsigned aiIndex, unsigned aiHowMany)
{
    if (aiHowMany == size) {
        MovementAvoidBoxOperation* item = static_cast<MovementAvoidBoxOperation*>(data);
        if (item) {
            const unsigned total = size;
            for (unsigned i = 0; i < total; ++i)
                item[i].~MovementAvoidBoxOperation();
            size = 0;
        }
    } else {
        MovementAvoidBoxOperation* item = static_cast<MovementAvoidBoxOperation*>(data) + aiIndex;
        if (aiHowMany) {
            size_t count = aiHowMany;
            do {
                item->~MovementAvoidBoxOperation();
                ++item;
            } while (--count);
        }
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(MovementAvoidBoxOperation));
        size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_MovementAvoidBoxOperation_BSTArrayHeapAllocator_Remove

// @f4 0x142531d00  bspathfinding/MovementAvoidBoxResultSignal.h:120
namespace ns_MovementAvoidBoxResultSignal_Set {
// src: PC_PDB_2019 0x142531d00

class BSPathingDoor
{
public:
    virtual ~BSPathingDoor();  // vtable +0x00

    long m_refCount;                    // +0x08
};

// Keeps the door alive while the signal holds it.
template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}

    T* pPtr;     // +0x00

    void Assign(T* pNew)
    {
        if (pNew != pPtr)
        {
            T* pOld = pPtr;
            if (pNew)
                _InterlockedIncrement(&pNew->m_refCount);
            pPtr = pNew;
            if (pOld && _InterlockedDecrement(&pOld->m_refCount) == 0)
                delete pOld;
        }
    }
};

class MovementAvoidBoxResultSignal
{
public:
    // What the signal carries, copied as a whole into the signal.
    struct Result
    {
        enum RESULT_TYPE
        {
            RESULT_NONE = 0,
            RESULT_SUCCESS = 1
        };

        RESULT_TYPE eType;                              // +0x00
        BSTSmartPointer<BSPathingDoor> spDoor;          // +0x08
    };

    void Set(const Result& arValue);

private:
    Result Value;       // +0x00
    long   eState;      // +0x10
};

// Stores the result while the other readers are kept out.
void MovementAvoidBoxResultSignal::Set(const MovementAvoidBoxResultSignal::Result& arValue)
{
    while (_InterlockedCompareExchange(&eState, -1, 0) != 0)
    {
    }

    Value.eType = arValue.eType;
    Value.spDoor.Assign(arValue.spDoor.pPtr);

    _InterlockedExchange(&eState, 1);
}
}   // namespace ns_MovementAvoidBoxResultSignal_Set

// @f4 0x142b3c130  bscore/bscoremath.h:44
extern float DEG_TO_RAD_MovementAvoidBoxManager;
extern float DEG_1_MovementAvoidBoxManager;

void init_DEG_1_MovementAvoidBoxManager()
{
    DEG_1_MovementAvoidBoxManager = DEG_TO_RAD_MovementAvoidBoxManager;
}

// @f4 0x142b3c150  bscore/bscoremath.h:49
namespace ns_init_DEG_45_MovementAvoidBoxManager {
extern float DEG_1_MovementAvoidBoxManager;
extern float DEG_45_MovementAvoidBoxManager;

void init_DEG_45_MovementAvoidBoxManager()
{
	DEG_45_MovementAvoidBoxManager = 45.0f * DEG_1_MovementAvoidBoxManager;
}
}   // namespace ns_init_DEG_45_MovementAvoidBoxManager

// @f4 0x142b3c170  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_MovementAvoidBoxManager;
extern float fBS2HkScaleSC_MovementAvoidBoxManager;

void init_bhkConvert_fBS2HkScaleSC_MovementAvoidBoxManager()
{
	fBS2HkScaleSC_MovementAvoidBoxManager = 1.0f / fHk2BSScaleSC_MovementAvoidBoxManager;
}

// @f4 0x142b3c190  bspathfinding/MovementAvoidBoxManager.cpp:36
namespace ns_init_iMaxAvoidBoxCheckPerFrame {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting iMaxAvoidBoxCheckPerFrame;   // INISetting "iMaxAvoidBoxCheckPerFrame:Pathfinding"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_iMaxAvoidBoxCheckPerFrame();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iMaxAvoidBoxCheckPerFrame:Pathfinding": registers it with the INISettingCollection.
// src: STRING "iMaxAvoidBoxCheckPerFrame:Pathfinding" (the key of the setting at iMaxAvoidBoxCheckPerFrame)
void InitINISetting_iMaxAvoidBoxCheckPerFrame_Pathfinding()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&iMaxAvoidBoxCheckPerFrame);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_iMaxAvoidBoxCheckPerFrame);
}
}   // namespace ns_init_iMaxAvoidBoxCheckPerFrame

// @f4 0x142b3c1f0  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_MovementAvoidBoxManager;
extern float vBS2HkScaleSC_MovementAvoidBoxManager;
extern float vBS2HkScaleSC_m128_f32_1_MovementAvoidBoxManager;
extern float vBS2HkScaleSC_m128_f32_2_MovementAvoidBoxManager;

void init_bhkConvert_vBS2HkScaleSC_MovementAvoidBoxManager()
{
	vBS2HkScaleSC_MovementAvoidBoxManager = fBS2HkScaleSC_MovementAvoidBoxManager;
	vBS2HkScaleSC_m128_f32_1_MovementAvoidBoxManager = fBS2HkScaleSC_MovementAvoidBoxManager;
	vBS2HkScaleSC_m128_f32_2_MovementAvoidBoxManager = fBS2HkScaleSC_MovementAvoidBoxManager;
}

// @f4 0x142b3c220  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_MovementAvoidBoxManager {
extern float fHk2BSScaleSC_MovementAvoidBoxManager;
extern float vHk2BSScaleSC_MovementAvoidBoxManager;
extern float vHk2BSScaleSC_m128_f32_1_MovementAvoidBoxManager;
extern float vHk2BSScaleSC_m128_f32_2_MovementAvoidBoxManager;

void init_bhkConvert_vHk2BSScaleSC_MovementAvoidBoxManager()
{
	vHk2BSScaleSC_MovementAvoidBoxManager = fHk2BSScaleSC_MovementAvoidBoxManager;
	vHk2BSScaleSC_m128_f32_1_MovementAvoidBoxManager = fHk2BSScaleSC_MovementAvoidBoxManager;
	vHk2BSScaleSC_m128_f32_2_MovementAvoidBoxManager = fHk2BSScaleSC_MovementAvoidBoxManager;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_MovementAvoidBoxManager

// @f4 0x142c030a0


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* iMaxAvoidBoxCheckPerFrame;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "iMaxAvoidBoxCheckPerFrame:Pathfinding" (the key of the setting at iMaxAvoidBoxCheckPerFrame)
void DestroyINISetting_iMaxAvoidBoxCheckPerFrame_Pathfinding()
{
	iMaxAvoidBoxCheckPerFrame = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&iMaxAvoidBoxCheckPerFrame));
	Setting_dtor(&iMaxAvoidBoxCheckPerFrame);
}
