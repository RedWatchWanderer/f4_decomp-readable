// Functions of game/ai/movement/GameMovementAgentSaveLoadCompatibility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x1409c2e90
namespace ns_GameMovementAgentSaveLoadCompatibility_InitSDM {
// src: PC_PDB_2019 0x141b41d40
class BSFixedString {
public:
    BSFixedString(const char* text);

    const char* data;  // src: Interned string pointer used by the hash.
};

class MovementAgent {
public:
    static void RegisterSaveType(unsigned char type, const BSFixedString& name);
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed);
}

namespace MovementAgentSaveLoadCompatibility {
void InitSDM();
}

// src: The factory's fixed-capacity scatter table holds 64 key, value and chain entries.
struct MovementAgentCreator {
    const void* vtable;
};

struct MovementAgentFactoryEntry {
    BSFixedString key;
    const MovementAgentCreator* creator;
    MovementAgentFactoryEntry* next;
};

struct MovementAgentFactoryTable {
    MovementAgentFactoryEntry storage[64];
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    MovementAgentFactoryEntry* end;
    MovementAgentFactoryEntry* entries;
};

struct MovementAgentFactory {
    const void* vtable;
    MovementAgentFactoryTable creators;
};

struct NoOpPreviousValueFunctor {};

MovementAgentFactory& BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven();
void BSTScatterTableBase_Rehash_MovementHandlerAgentAnimationDriven(MovementAgentFactoryTable& table);
bool BSTScatterTableKernel_SetAt_MovementHandlerAgentAnimationDriven(MovementAgentFactoryTable& table, MovementAgentFactoryEntry* entries, unsigned int hash,
                   const BSFixedString& name, const MovementAgentCreator* const& creator,
                   NoOpPreviousValueFunctor& previous);

void atexit_GameMovementAgentSaveLoadCompatibility_InitSDM_autoRegisterMovementPlannerAgentHorseControlsLoadScrapper();
void atexit_GameMovementAgentSaveLoadCompatibility_InitSDM_autoRegisterMovementPlannerAgentKeepOffsetLoadScrapper();
void atexit_anonymous_namespace_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType_typeString();
void atexit_anonymous_namespace_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType_typeString();

extern BSFixedString anonymous_namespace_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType_typeString;
extern unsigned int anonymous_namespace_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType_local_static_guard;
extern BSFixedString anonymous_namespace_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType_typeString;
extern unsigned int anonymous_namespace_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType_local_static_guard;
extern MovementAgentCreator autoRegisterMovementPlannerAgentHorseControlsLoadScrapper;
extern unsigned int S2_GameMovementAgentSaveLoadCompatibility;
extern MovementAgentCreator autoRegisterMovementPlannerAgentKeepOffsetLoadScrapper;
extern const void* const AutoRegisterFactory_vftable_142[];
extern const void* const AutoRegisterMovementAgentCreator_vftable_4[];
extern const void* const AutoRegisterFactory_vftable_143[];
extern const void* const AutoRegisterMovementAgentCreator_vftable_5[];

// src: Saves and restores the calling thread's allocation context.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t context) : previousContext(etMemContextS_2)
    {
        etMemContextS_2 = context;
    }

    ~ScopedMemoryContext() { etMemContextS_2 = previousContext; }

private:
    uint32_t previousContext;
};

namespace GameMovementAgentSaveLoadCompatibility {
// src: PC_PDB_2019 0x1409c2e90
void InitSDM()
{
    ScopedMemoryContext memoryContext(76);
    MovementAgentSaveLoadCompatibility::InitSDM();

    if (!(S2_GameMovementAgentSaveLoadCompatibility & 1)) {
        S2_GameMovementAgentSaveLoadCompatibility |= 1;
        if (!(anonymous_namespace_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType_local_static_guard & 1)) {
            anonymous_namespace_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType_local_static_guard |= 1;
            new (&anonymous_namespace_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType_typeString) BSFixedString("Planner Horse Controls");
            atexit(atexit_anonymous_namespace_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType_typeString);
        }

        autoRegisterMovementPlannerAgentHorseControlsLoadScrapper.vtable = AutoRegisterFactory_vftable_142;
        const MovementAgentCreator* creator = &autoRegisterMovementPlannerAgentHorseControlsLoadScrapper;
        MovementAgentFactoryTable& table = BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven().creators;
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(anonymous_namespace_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType_typeString.data), 0);
        const unsigned int hash = crc;
        NoOpPreviousValueFunctor previous;
        while (!BSTScatterTableKernel_SetAt_MovementHandlerAgentAnimationDriven(table, table.entries, hash, anonymous_namespace_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType_typeString, creator, previous)) {
            BSTScatterTableBase_Rehash_MovementHandlerAgentAnimationDriven(table);
        }

        autoRegisterMovementPlannerAgentHorseControlsLoadScrapper.vtable = AutoRegisterMovementAgentCreator_vftable_4;
        MovementAgent::RegisterSaveType(0x89, anonymous_namespace_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType_typeString);
        atexit(atexit_GameMovementAgentSaveLoadCompatibility_InitSDM_autoRegisterMovementPlannerAgentHorseControlsLoadScrapper);
    }

    if (!(S2_GameMovementAgentSaveLoadCompatibility & 2)) {
        S2_GameMovementAgentSaveLoadCompatibility |= 2;
        if (!(anonymous_namespace_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType_local_static_guard & 1)) {
            anonymous_namespace_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType_local_static_guard |= 1;
            new (&anonymous_namespace_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType_typeString) BSFixedString("Planner Keep Offset");
            atexit(atexit_anonymous_namespace_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType_typeString);
        }

        autoRegisterMovementPlannerAgentKeepOffsetLoadScrapper.vtable = AutoRegisterFactory_vftable_143;
        const MovementAgentCreator* creator = &autoRegisterMovementPlannerAgentKeepOffsetLoadScrapper;
        MovementAgentFactoryTable& table = BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven().creators;
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(anonymous_namespace_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType_typeString.data), 0);
        const unsigned int hash = crc;
        NoOpPreviousValueFunctor previous;
        while (!BSTScatterTableKernel_SetAt_MovementHandlerAgentAnimationDriven(table, table.entries, hash, anonymous_namespace_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType_typeString, creator, previous)) {
            BSTScatterTableBase_Rehash_MovementHandlerAgentAnimationDriven(table);
        }

        autoRegisterMovementPlannerAgentKeepOffsetLoadScrapper.vtable = AutoRegisterMovementAgentCreator_vftable_5;
        MovementAgent::RegisterSaveType(0x8a, anonymous_namespace_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType_typeString);
        atexit(atexit_GameMovementAgentSaveLoadCompatibility_InitSDM_autoRegisterMovementPlannerAgentKeepOffsetLoadScrapper);
    }

}
}
}   // namespace ns_GameMovementAgentSaveLoadCompatibility_InitSDM
