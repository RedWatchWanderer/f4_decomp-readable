// Functions of game/ai/movement/MovementPlannerAgentDirectControl in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>
#include <new>

// @f4 0x140f3bd50
namespace ns_MovementPlannerAgentDirectControl_ctor {
class BSReadWriteLock {
public:
    BSReadWriteLock();

    volatile uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

class MovementAgent {
public:
    virtual ~MovementAgent();

    void* unk08;
    void* unk10;
};

class IMovementPlannerAgent {
public:
    virtual ~IMovementPlannerAgent();
};

class MovementPlannerAgent : public MovementAgent, public IMovementPlannerAgent {
public:
    MovementPlannerAgent();
};

class IMovementQueryState {
public:
    virtual ~IMovementQueryState();
    virtual bool CanIgnoreFaceTarget() const = 0;
};

class IMovementControllerRegisterInterface;

extern NiPoint3 NiPoint3_ZERO_2;
extern NiPoint3 NiPoint3_INFINITY_POINT3;

struct __declspec(align(16)) MovementVector {
    MovementVector() : eType(0)
    {
        Vector.x = NiPoint3_ZERO_2.x;
        Vector.y = NiPoint3_ZERO_2.y;
        Vector.z = NiPoint3_ZERO_2.z;
    }

    NiPoint3 Vector;
    float unk0C;
    uint32_t eType;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
};

struct BSPathingFaceTarget {
    BSPathingFaceTarget() : eType(0)
    {
        // Q14: the reference stands in for NiPoint3's copy constructor, which the shared header does not declare yet.
        NiPoint3& point = Point;
        point.x = NiPoint3_INFINITY_POINT3.x;
        point.y = NiPoint3_INFINITY_POINT3.y;
        point.z = NiPoint3_INFINITY_POINT3.z;
        fAngle = 0.0f;
        unk14 = FLT_MAX;
        unk18 = FLT_MAX;
    }

    uint32_t eType;
    NiPoint3 Point;
    float fAngle;
    float unk14;
    float unk18;
    uint32_t unk1C;
};

class MovementPlannerAgentDirectControl : public MovementPlannerAgent, public IMovementQueryState {
public:
    MovementPlannerAgentDirectControl();
    virtual ~MovementPlannerAgentDirectControl();
    virtual bool CanIgnoreFaceTarget() const;

    IMovementControllerRegisterInterface* pRegisterInterface;
    BSReadWriteLock Lock;
    MovementVector TargetVector;
    BSPathingFaceTarget Target;
};

// src: PC_PDB_2019 0x140f3bd50
MovementPlannerAgentDirectControl::MovementPlannerAgentDirectControl()
    : pRegisterInterface(0)
{
}
}   // namespace ns_MovementPlannerAgentDirectControl_ctor

// @f4 0x142aaf700
namespace ns_init_autoRegisterMovementPlannerAgentDirectControl {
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
extern uint32_t S2_MovementPlannerAgentDirectControl;
extern BSFixedString typeString_MovementPlannerAgentDirectControl;
extern void* autoRegisterMovementPlannerAgentDirectControl;
extern const void* AutoRegisterFactory_vftable_153;
extern const void* AutoRegisterMovementAgentCreator_vftable_10;
void atexit_MovementPlannerAgentDirectControl_QClassAgentType_typeString();
void atexit_autoRegisterMovementPlannerAgentDirectControl();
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

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementPlannerAgentDirectControl>.
// src: PC_PDB_2019 0x142aaf700
int InitMovementPlannerAgentDirectControlCreator() {
    {
        if ((S2_MovementPlannerAgentDirectControl & 1) == 0) {
            S2_MovementPlannerAgentDirectControl |= 1;
            new (&typeString_MovementPlannerAgentDirectControl) BSFixedString("Planner Direct Control");
            atexit(atexit_MovementPlannerAgentDirectControl_QClassAgentType_typeString);
        }
        autoRegisterMovementPlannerAgentDirectControl = const_cast<void*>(static_cast<const void*>(&AutoRegisterFactory_vftable_153));
        void* creator = &autoRegisterMovementPlannerAgentDirectControl;
        BSTFactoryManager& mgr = BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven();
        InsertEntry(&mgr.table, typeString_MovementPlannerAgentDirectControl, creator);
        autoRegisterMovementPlannerAgentDirectControl = const_cast<void*>(static_cast<const void*>(&AutoRegisterMovementAgentCreator_vftable_10));
        MovementAgent::RegisterSaveType(136, typeString_MovementPlannerAgentDirectControl);
    }
    return atexit(atexit_autoRegisterMovementPlannerAgentDirectControl);
}
}   // namespace ns_init_autoRegisterMovementPlannerAgentDirectControl
