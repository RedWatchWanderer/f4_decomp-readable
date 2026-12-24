// Functions of bspathfinding/MovementAgentActorState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "Setting.h"

// @f4 0x142502b90
namespace ns_MovementAgentActorState_SetFaceTarget_BSPathingFaceTarget_float_float {
class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

private:
    unsigned int owningThread;
    volatile unsigned int lockCount;
};

template <class LockType> struct BSAutoLockWritePolicy {
    static void Lock(LockType& lock) { lock.LockForWrite(); }
    static void Unlock(LockType& lock) { lock.UnlockWrite(); }
};

struct BSPathingFaceTarget {
    bool HasFaceTarget() const;

    BSPathingFaceTarget& operator=(const BSPathingFaceTarget& target)
    {
        type = target.type;
        angle = target.angle;
        position = target.position;
        angleTolerance = target.angleTolerance;
        distanceTolerance = target.distanceTolerance;
        return *this;
    }

    unsigned int type;
    NiPoint3 position;
    float angle;
    float angleTolerance;
    float distanceTolerance;
};

struct MovementActorStateData {
    unsigned char beforeRotationSpeed[0x10];
    NiPoint3 rotationSpeed;
    unsigned char beforeRotationTolerance[0xc];
    float rotationTolerance;
};

class MovementAgentActorState {
public:
    virtual void SetFaceTarget(const BSPathingFaceTarget& target, float speed, float tolerance);

private:
    enum FaceTargetState { kClearTarget = 1, kIgnoreClearTarget = 2 };
    unsigned char beforeFaceTarget[0x8];
    BSPathingFaceTarget faceTarget;
    unsigned char beforeFaceTargetState[0xc];
    FaceTargetState faceTargetState;
    MovementActorStateData* stateData;
    BSReadWriteLock stateLock;
};

// src: PC_PDB_2019 0x142502b90
void MovementAgentActorState::SetFaceTarget(const BSPathingFaceTarget& target, float speed, float tolerance)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWritePolicy> guard(stateLock);
    faceTarget = target;
    stateData->rotationSpeed.x = speed;
    stateData->rotationSpeed.y = speed;
    stateData->rotationSpeed.z = speed;
    stateData->rotationTolerance = tolerance;
    if (faceTargetState != kIgnoreClearTarget && !faceTarget.HasFaceTarget())
        faceTargetState = kClearTarget;
}
}   // namespace ns_MovementAgentActorState_SetFaceTarget_BSPathingFaceTarget_float_float

// @f4 0x142b3ab10
namespace ns_init_autoRegisterMovementAgentActorState {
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
extern uint32_t S4_MovementAgentActorState;
extern BSFixedString typeString_MovementAgentActorState;
extern void* autoRegisterMovementAgentActorState;
extern const void* AutoRegisterFactory_vftable_568;
extern const void* AutoRegisterMovementAgentCreator_MovementAgentActorState_vftable;
void atexit_MovementAgentActorState_QClassAgentType_typeString();
void atexit_autoRegisterMovementAgentActorState();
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

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementAgentActorState>.
// src: PC_PDB_2019 0x142b3ab10
int InitMovementAgentActorStateCreator() {
    {
        if ((S4_MovementAgentActorState & 1) == 0) {
            S4_MovementAgentActorState |= 1;
            new (&typeString_MovementAgentActorState) BSFixedString("Actor State");
            atexit(atexit_MovementAgentActorState_QClassAgentType_typeString);
        }
        autoRegisterMovementAgentActorState = const_cast<void*>(static_cast<const void*>(&AutoRegisterFactory_vftable_568));
        void* creator = &autoRegisterMovementAgentActorState;
        BSTFactoryManager& mgr = BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven();
        InsertEntry(&mgr.table, typeString_MovementAgentActorState, creator);
        autoRegisterMovementAgentActorState = const_cast<void*>(static_cast<const void*>(&AutoRegisterMovementAgentCreator_MovementAgentActorState_vftable));
        MovementAgent::RegisterSaveType(10, typeString_MovementAgentActorState);
    }
    return atexit(atexit_autoRegisterMovementAgentActorState);
}
}   // namespace ns_init_autoRegisterMovementAgentActorState

// @f4 0x142c027d0
namespace ns_atexit_fBackPedalAngle {
// src: PC_PDB_2019 0x142b3ac30: fBackPedalAngle. One definition, two functions: its dynamic initializer 0x142b3ac30 and its atexit
// destructor 0x142c027d0.
SettingT<INISettingCollection> fBackPedalAngle("fBackPedalAngle:Pathfinding", 160.0f);
}   // namespace ns_atexit_fBackPedalAngle
