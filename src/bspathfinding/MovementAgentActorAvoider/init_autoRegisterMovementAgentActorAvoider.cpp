#include "f4_common.h"
#include <new>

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
extern uint32_t S4_MovementAgentActorAvoider;
extern BSFixedString TypeString_MovementAgentActorAvoider;
extern void* autoRegisterMovementAgentActorAvoider;
extern const void* AutoRegisterFactory_vftable_586;
extern const void* AutoRegisterMovementAgentCreator_MovementAgentActorAvoider_vftable;
void atexit_MovementAgentActorAvoider_QClassAgentType_TypeString();
void atexit_autoRegisterMovementAgentActorAvoider();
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

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementAgentActorAvoider>.
// src: PC_PDB_2019 0x142b3d890
int InitMovementAgentActorAvoiderCreator_142b3d890() {
    {
        if ((S4_MovementAgentActorAvoider & 1) == 0) {
            S4_MovementAgentActorAvoider |= 1;
            new (&TypeString_MovementAgentActorAvoider) BSFixedString("Actor Avoider");
            atexit(atexit_MovementAgentActorAvoider_QClassAgentType_TypeString);
        }
        autoRegisterMovementAgentActorAvoider = const_cast<void*>(static_cast<const void*>(&AutoRegisterFactory_vftable_586));
        void* creator = &autoRegisterMovementAgentActorAvoider;
        BSTFactoryManager& mgr = BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven();
        InsertEntry(&mgr.table, TypeString_MovementAgentActorAvoider, creator);
        autoRegisterMovementAgentActorAvoider = const_cast<void*>(static_cast<const void*>(&AutoRegisterMovementAgentCreator_MovementAgentActorAvoider_vftable));
        MovementAgent::RegisterSaveType(11, TypeString_MovementAgentActorAvoider);
    }
    return atexit(atexit_autoRegisterMovementAgentActorAvoider);
}
