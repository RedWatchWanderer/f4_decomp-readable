// Functions of game/ai/movement/MovementHandlerAgentDirectControl in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x140f38550
namespace ns_MovementHandlerAgentDirectControl_RampToRotationSpeed {
class BSReadWriteLock
{
public:
    void LockForWrite() throw();     // LockForWrite
    void UnlockWrite() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* lock) throw() : lock(lock) { lock->LockForWrite(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

struct Vec3
{
    float x, y, z;
};

extern const float real_3c23d70a;

class Object
{
public:
    void MovementHandlerAgentDirectControl_RampToRotationSpeed(const Vec3* value, float amount);
    void MovementHandlerAgentDirectControl_SetRotationSpeed(const Vec3* value) throw();

    char pad00[0x44];
    float amount;               // 0x44
    char pad48[0x50 - 0x48];
    BSReadWriteLock lock;       // 0x50
    char pad58[0x68 - 0x58];
    Vec3 stored;      // 0x68
};

void Object::MovementHandlerAgentDirectControl_RampToRotationSpeed(const Vec3* value, float newAmount)
{
    BSAutoWriteLock guard(&lock);
    if (newAmount < real_3c23d70a)
    {
        MovementHandlerAgentDirectControl_SetRotationSpeed(value);
    }
    else
    {
        stored.x = value->x;
        stored.y = value->y;
        stored.z = value->z;
        amount = newAmount;
    }
}
}   // namespace ns_MovementHandlerAgentDirectControl_RampToRotationSpeed
