// Functions of game/ai/movement/MovementHandlerAgentSprintActionTrigger in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "Setting.h"

// @f4 0x142aaefe0
namespace ns_init_autoRegisterMovementHandlerAgentSprintActionTrigger {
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
extern uint32_t S2_MovementHandlerAgentSprintActionTrigger;
extern BSFixedString typeString_MovementHandlerAgentSprintActionTrigger;
extern void* autoRegisterMovementHandlerAgentSprintActionTrigger;
extern const void* AutoRegisterFactory_vftable_MovementHandlerAgentSprintActionTrigger;
extern const void* AutoRegisterMovementAgentCreator_vftable_MovementHandlerAgentSprintActionTrigger;
void atexit_MovementHandlerAgentSprintActionTrigger_QClassAgentType_typeString();
void atexit_autoRegisterMovementHandlerAgentSprintActionTrigger();
int atexit(void (*func)(void));
BSTFactoryManager& BSTSingletonImplicit_QInstance_MovementAgent();
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerAgentAnimationDrive(BSTScatterTable* table, void* entries, uint32_t hash, const BSFixedString& key, void* const& value, NoOpPreviousValueFunctor& functor);
void BSTScatterTableBase_Rehash_MovementAgent(BSTScatterTable* table);
}

static inline uint32_t HashFixedString(const BSFixedString& str) {
    uint32_t crc;
    BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(str.data), 0);
    return crc;
}

static inline void InsertEntry(BSTScatterTable* table, const BSFixedString& key, void* const& value) {
    uint32_t hash = HashFixedString(key);
    NoOpPreviousValueFunctor functor;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerAgentAnimationDrive(table, table->entries, hash, key, value, functor)) {
        BSTScatterTableBase_Rehash_MovementAgent(table);
    }
}

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementHandlerAgentSprintActionTrigger>.
// src: PC_PDB_2019 0x142aaefe0
int InitMovementHandlerAgentSprintActionTriggerCreator() {
    {
        if ((S2_MovementHandlerAgentSprintActionTrigger & 1) == 0) {
            S2_MovementHandlerAgentSprintActionTrigger |= 1;
            new (&typeString_MovementHandlerAgentSprintActionTrigger) BSFixedString("Sprint Action Trigger");
            atexit(atexit_MovementHandlerAgentSprintActionTrigger_QClassAgentType_typeString);
        }
        autoRegisterMovementHandlerAgentSprintActionTrigger = const_cast<void*>(static_cast<const void*>(&AutoRegisterFactory_vftable_MovementHandlerAgentSprintActionTrigger));
        void* creator = &autoRegisterMovementHandlerAgentSprintActionTrigger;
        BSTFactoryManager& mgr = BSTSingletonImplicit_QInstance_MovementAgent();
        InsertEntry(&mgr.table, typeString_MovementHandlerAgentSprintActionTrigger, creator);
        autoRegisterMovementHandlerAgentSprintActionTrigger = const_cast<void*>(static_cast<const void*>(&AutoRegisterMovementAgentCreator_vftable_MovementHandlerAgentSprintActionTrigger));
        MovementAgent::RegisterSaveType(134, typeString_MovementHandlerAgentSprintActionTrigger);
    }
    return atexit(atexit_autoRegisterMovementHandlerAgentSprintActionTrigger);
}
}   // namespace ns_init_autoRegisterMovementHandlerAgentSprintActionTrigger

// @f4 0x142be52f0
namespace ns_atexit_fSprintAccelerationMultSC {
// src: PC_PDB_2019 0x142aaf180: fSprintAccelerationMultSC. One definition, two functions: its dynamic initializer 0x142aaf180 and its atexit
// destructor 0x142be52f0.
SettingT<INISettingCollection> fSprintAccelerationMultSC("fSprintAccelerationMult:Pathfinding", 10.0f);
}   // namespace ns_atexit_fSprintAccelerationMultSC

// @f4 0x142be5330
namespace ns_atexit_fSprintAngleToPathThresholdSC {
// src: PC_PDB_2019 0x142aaf1f0: fSprintAngleToPathThresholdSC. One definition, two functions: its dynamic initializer 0x142aaf1f0 and its atexit
// destructor 0x142be5330.
SettingT<INISettingCollection> fSprintAngleToPathThresholdSC("fSprintAngleToPathThreshold:Pathfinding", 5.0f);
}   // namespace ns_atexit_fSprintAngleToPathThresholdSC

// @f4 0x142be5370
namespace ns_atexit_fSprintDistToPathThresholdRadiusMultSC {
// src: PC_PDB_2019 0x142aaf260: fSprintDistToPathThresholdRadiusMultSC. One definition, two functions: its dynamic initializer 0x142aaf260 and its atexit
// destructor 0x142be5370.
SettingT<INISettingCollection> fSprintDistToPathThresholdRadiusMultSC("fSprintDistToPathThresholdRadiusMult:Pathfinding", 0.5f);
}   // namespace ns_atexit_fSprintDistToPathThresholdRadiusMultSC
