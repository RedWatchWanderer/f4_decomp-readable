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

class MovementArbiter {
public:
    static void RegisterSaveType(uint8_t saveType, const BSFixedString& name);
};

struct NoOpPreviousValueFunctor {
    uint8_t dummy;
};

struct BSTScatterTable {
    uint8_t pad[0x318];
    void* entries;
};

struct BSTFactoryManager {
    uint64_t pad;
    BSTScatterTable table;
};

extern "C" {
extern uint32_t S4_MovementPostUpdateArbiter;
extern BSFixedString typeString_MovementPostUpdateArbiter;
extern void* autoRegisterMovementPostUpdateArbiter;
extern const void* AutoRegisterFactory_vftable_581;
extern const void* AutoRegisterMovementArbiterCreator_MovementPostUpdateArbiter_vftable;
void atexit_MovementPostUpdateArbiter_QClassArbiterType_typeString();
void atexit_autoRegisterMovementPostUpdateArbiter();
int atexit(void (*func)(void));
BSTFactoryManager& BSTSingletonImplicit_QInstance_MovementControllerNPC_2();
bool BSTScatterTableKernel_SetAt_MovementHandlerArbiter(BSTScatterTable* table, void* entries, uint32_t hash, const BSFixedString& key, void* const& value, NoOpPreviousValueFunctor& functor);
void BSTScatterTableBase_Rehash_MovementHandlerArbiter(BSTScatterTable* table);
}

static inline uint32_t HashFixedString(const BSFixedString& str) {
    uint32_t crc;
    BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(str.data), 0);
    return crc;
}

static inline void InsertEntry(BSTScatterTable* table, const BSFixedString& key, void* const& value) {
    uint32_t hash = HashFixedString(key);
    NoOpPreviousValueFunctor functor;
    while (!BSTScatterTableKernel_SetAt_MovementHandlerArbiter(table, table->entries, hash, key, value, functor)) {
        BSTScatterTableBase_Rehash_MovementHandlerArbiter(table);
    }
}

// Dynamic initializer for AutoRegisterMovementArbiterCreator<MovementPostUpdateArbiter>.
// src: PC_PDB_2019 0x142b3c960
int InitMovementPostUpdateArbiterCreator_142b3c960() {
    {
        if ((S4_MovementPostUpdateArbiter & 1) == 0) {
            S4_MovementPostUpdateArbiter |= 1;
            new (&typeString_MovementPostUpdateArbiter) BSFixedString("Post Update Arbiter");
            atexit(atexit_MovementPostUpdateArbiter_QClassArbiterType_typeString);
        }
        autoRegisterMovementPostUpdateArbiter = const_cast<void*>(static_cast<const void*>(&AutoRegisterFactory_vftable_581));
        void* creator = &autoRegisterMovementPostUpdateArbiter;
        BSTFactoryManager& mgr = BSTSingletonImplicit_QInstance_MovementControllerNPC_2();
        InsertEntry(&mgr.table, typeString_MovementPostUpdateArbiter, creator);
        autoRegisterMovementPostUpdateArbiter = const_cast<void*>(static_cast<const void*>(&AutoRegisterMovementArbiterCreator_MovementPostUpdateArbiter_vftable));
        MovementArbiter::RegisterSaveType(3, typeString_MovementPostUpdateArbiter);
    }
    return atexit(atexit_autoRegisterMovementPostUpdateArbiter);
}
