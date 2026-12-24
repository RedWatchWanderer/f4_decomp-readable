// Functions of bspathfinding/MovementControllerAI in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <xmmintrin.h>
#include <utility>

// @f4 0x1424ec5a0
namespace ns_MovementControllerAI_UpdateSmallDelta {
class NiPoint3 {
public:
    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    float x, y, z;
};

class __declspec(align(16)) NiPoint3A {
public:
    NiPoint3A& operator=(const NiPoint3A& other)
    {
        _mm_store_ps(lanes, _mm_load_ps(other.lanes));
        return *this;
    }

private:
    float lanes[4];
};

struct MovementHandlerOutputDataSmallDelta {
    NiPoint3A movementAngles;
    NiPoint3A angularVelocity;
    __declspec(align(16)) float speed;
    __declspec(align(16)) float deltaTime;

    MovementHandlerOutputDataSmallDelta& operator=(const MovementHandlerOutputDataSmallDelta& other)
    {
        movementAngles = other.movementAngles;
        angularVelocity = other.angularVelocity;
        speed = other.speed;
        deltaTime = other.deltaTime;
        return *this;
    }
};

struct MovementTweenerOutputData {
    NiPoint3 additiveVelocity;
    NiPoint3 additiveRotation;
};

namespace VelocityObstacle {
class ObstacleMovingSphere;
class ObstaclePolygon;
}

struct BSTObjectArenaScrapAlloc;

template <class T, class Allocator, unsigned Capacity>
class BSTObjectArena {
public:
    ~BSTObjectArena();

private:
    char arenaStorage[0x40];
};

struct MovementUpdateDataSmallDelta {
    explicit MovementUpdateDataSmallDelta(float deltaTime);

    char updateHeader[0x10];
    BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32> movingObstacles;
    BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32> polygonObstacles;
    char handlerData[0x60];
    MovementHandlerOutputDataSmallDelta handlerOutput;
    MovementTweenerOutputData tweenerOutput;
};

class BSFixedString;
struct IMovementControllerRegisterInterface;
struct IMovementInterface;
struct MovementHandlerOutputDataLargeDelta;

class MovementArbiter {
public:
    virtual ~MovementArbiter();
    virtual const BSFixedString& GetArbiterType() const;
    virtual const BSFixedString& GetArbiterName() const;
    virtual uint8_t GetSaveType() const;
    virtual void RegisterWithController(IMovementControllerRegisterInterface& controller);
    virtual void UnregisterFromController(IMovementControllerRegisterInterface& controller);
    virtual void Activate();
    virtual void Deactivate();
    virtual void UpdateSmallDelta(MovementUpdateDataSmallDelta& update);
};

class MovementPostUpdateArbiter {
public:
    virtual ~MovementPostUpdateArbiter();
    virtual void UpdateSmallDelta(MovementUpdateDataSmallDelta& update);
};

template <unsigned Bytes>
class BSTSmallArrayHeapAllocator {
protected:
    const void* GetData() const { return usesLocalStorage ? local : heap; }

private:
    uint32_t capacity : 31;
    uint32_t usesLocalStorage : 1;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
};

template <class T, unsigned N>
class BSTSmallArray : private BSTSmallArrayHeapAllocator<sizeof(T) * N>, private BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(GetData())[index]; }
};

class MovementControllerAI {
public:
    virtual ~MovementControllerAI();
    virtual void Reset();
    virtual const IMovementInterface* GetInterface(const BSFixedString&) const;
    virtual void RegisterInterface();
    virtual void UnregisterInterface(const BSFixedString&);
    virtual void GetMovementState();
    virtual void Update();
    virtual void UpdateSmallDelta(float deltaTime, MovementHandlerOutputDataSmallDelta& handlerOutput,
                                  MovementTweenerOutputData& tweenerOutput);
    virtual void UpdateLargeDelta(float deltaTime, MovementHandlerOutputDataLargeDelta& output);
    virtual void BeginUpdate();
    virtual void EndUpdate();

private:
    class ActiveArbiterSmartPtr {
    public:
        MovementArbiter* Get() const { return reinterpret_cast<MovementArbiter*>(pointerAndActive & ~uintptr_t(1)); }
        bool IsActive() const { return (pointerAndActive & 1) != 0; }

    private:
        uintptr_t pointerAndActive;
    };

    uint32_t refCount;
    BSTSmallArray<ActiveArbiterSmartPtr, 2> arbiters;
    char controllerData[0xe8];
    MovementPostUpdateArbiter* postUpdateArbiter;
};

// src: PC_PDB_2019 0x1424ec5a0
void MovementControllerAI::UpdateSmallDelta(float deltaTime, MovementHandlerOutputDataSmallDelta& handlerOutput,
                                            MovementTweenerOutputData& tweenerOutput)
{
    BeginUpdate();
    MovementUpdateDataSmallDelta update(deltaTime);
    for (uint32_t index = 0; index < arbiters.GetSize(); ++index) {
        MovementArbiter* arbiter = arbiters[index].Get();
        if (arbiters[index].IsActive())
            arbiter->UpdateSmallDelta(update);
    }
    if (postUpdateArbiter)
        postUpdateArbiter->UpdateSmallDelta(update);

    handlerOutput = update.handlerOutput;
    tweenerOutput = update.tweenerOutput;
    EndUpdate();
}
}   // namespace ns_MovementControllerAI_UpdateSmallDelta

// @f4 0x1424ec720
namespace ns_MovementControllerAI_UpdateLargeDelta {
class BSFixedString {
public:
    ~BSFixedString();

private:
    const char* text;
};

// The shared bases do not yet declare their constructors or destructors.
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* array);
extern "C" void BSTArrayBase_dtor(BSTArrayBase* array);
extern "C" void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
    }

    ~BSTArray()
    {
        if (data) {
            DestructItems(0, size);
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }

    void Swap(BSTArray& other)
    {
        std::swap(size, other.size);
        std::swap(capacity, other.capacity);
        std::swap(data, other.data);
    }

private:
    void DestructItems(uint32_t index, uint32_t count)
    {
        if (count) {
            T* item = static_cast<T*>(data) + index;
            size_t remaining = count;
            do {
                item->~T();
                ++item;
            } while (--remaining);
        }
    }
};

struct MovementVector4 {
    explicit MovementVector4(float delta) : time(delta), x(0.0f), y(0.0f), z(0.0f) {}

    float time;
    float x, y, z;
};

struct MovementHandlerOutputDataLargeDelta {
    BSTArray<BSFixedString> events;
};

struct MovementUpdateDataLargeDelta {
    explicit MovementUpdateDataLargeDelta(float delta)
        : deltaTime(delta), stepCount(1), stepDeltaTime(delta), movement(delta)
    {
    }

    float deltaTime;
    uint32_t stepCount;
    float stepDeltaTime;
    MovementVector4 movement;
    MovementHandlerOutputDataLargeDelta output;
};

struct MovementUpdateDataSmallDelta;
struct IMovementControllerRegisterInterface;
class MovementArbiter {
public:
    virtual ~MovementArbiter();
    virtual const BSFixedString& GetArbiterType() const;
    virtual const BSFixedString& GetArbiterName() const;
    virtual uint8_t GetSaveType() const;
    virtual void RegisterWithController(IMovementControllerRegisterInterface& controller);
    virtual void UnregisterFromController(IMovementControllerRegisterInterface& controller);
    virtual void Activate();
    virtual void Deactivate();
    virtual void UpdateSmallDelta(MovementUpdateDataSmallDelta& update);
    virtual void UpdateLargeDelta(MovementUpdateDataLargeDelta& update);
};

template <unsigned Bytes>
class BSTSmallArrayHeapAllocator {
protected:
    const void* GetData() const { return usesLocalStorage ? local : heap; }

private:
    uint32_t capacity : 31;
    uint32_t usesLocalStorage : 1;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
};

template <class T, unsigned N>
class BSTSmallArray : private BSTSmallArrayHeapAllocator<sizeof(T) * N>, private BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(GetData())[index]; }
};

class MovementControllerAI {
public:
    virtual void UpdateLargeDelta(float delta, MovementHandlerOutputDataLargeDelta& output);

private:
    class ActiveArbiterSmartPtr {
    public:
        bool IsActive() const { return (pointerAndActive & 1) != 0; }
        MovementArbiter* operator->() const
        {
            return reinterpret_cast<MovementArbiter*>(pointerAndActive & ~uintptr_t(1));
        }

    private:
        uintptr_t pointerAndActive;
    };

    uint32_t refCount;
    BSTSmallArray<ActiveArbiterSmartPtr, 2> arbiters;
};

// src: PC_PDB_2019 0x1424ec720
void MovementControllerAI::UpdateLargeDelta(float delta, MovementHandlerOutputDataLargeDelta& output)
{
    MovementUpdateDataLargeDelta update(delta);
    for (uint32_t index = 0; index < arbiters.GetSize(); ++index) {
        if (arbiters[index].IsActive())
            arbiters[index]->UpdateLargeDelta(update);
    }
    update.output.events.Swap(output.events);
}
}   // namespace ns_MovementControllerAI_UpdateLargeDelta

// @f4 0x1424ec860
namespace ns_MovementControllerAI_RegisterInterface {
void BSReadWriteLock_LockForWrite(void* lock);
void BSReadWriteLock_UnlockWrite(void* lock);
bool BSTArray_Add_BSFixedString_IMovementInterface(void* table, void* key, void* value);

struct LockGuard {
    LockGuard(void* lock) : held(lock)
    {
        BSReadWriteLock_LockForWrite(lock);
    }

    ~LockGuard()
    {
        if (held != 0)
            BSReadWriteLock_UnlockWrite(held);
    }

    void* held;
};

struct Node {
    char unk000[0x48];
    char table[0xc0];
    char unk108[0x08];
};

bool MovementControllerAI_RegisterInterface(Node* self, void* key, void* value)
{
    LockGuard guard(&self->unk108);
    BSTArray_Add_BSFixedString_IMovementInterface(&self->table, key, value);
    return true;
}
}   // namespace ns_MovementControllerAI_RegisterInterface

// @f4 0x1424eca50
namespace ns_MovementControllerAI_UnregisterInterface {
void BSReadWriteLock_LockForWrite(void*);
void BSReadWriteLock_UnlockWrite(void*);

// A pooled string handle: equal strings share one entry.
struct Object {
    void* pData;
};

// One registered interface: its type name and the interface.
struct InterfaceEntry {
    Object type;
    void* pInterface;
};

// The interface list: a small array whose high capacity bit marks the inline buffer in use.
struct InterfaceArray {
    uint32_t capacity;
    uint32_t pad04;
    union {
        InterfaceEntry* heap;
        InterfaceEntry local[11];
    };
    uint32_t size;
};

void BSTArray_Remove_MovementControllerAI(InterfaceArray* array, uint32_t index, uint32_t count);

// Holds a read-write lock for writing while in scope.
struct WriteLockGuard {
    explicit WriteLockGuard(void* lock) : pLock(lock) { BSReadWriteLock_LockForWrite(pLock); }
    ~WriteLockGuard() { if (pLock) BSReadWriteLock_UnlockWrite(pLock); }
    void* pLock;
};

// The movement controller's interface registry.
struct MovementController {
    void MovementControllerAI_UnregisterInterface(const Object& arInterfaceType);

    uint8_t pad00[0x48];
    InterfaceArray Interfaces;
    uint8_t InterfacesLock[8];
};

// src: PC_PDB_2019 0x1424eca50
// Removes the interface registered under the given type name.
void MovementController::MovementControllerAI_UnregisterInterface(const Object& arInterfaceType)
{
    WriteLockGuard guard(InterfacesLock);
    InterfaceArray& interfaces = Interfaces;
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < interfaces.size && index == 0xFFFFFFFF; ++i) {
        InterfaceEntry* items = (interfaces.capacity & 0x80000000) ? interfaces.local : interfaces.heap;
        if (arInterfaceType.pData == items[i].type.pData) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        BSTArray_Remove_MovementControllerAI(&interfaces, index, 1);
    }
}
}   // namespace ns_MovementControllerAI_UnregisterInterface
