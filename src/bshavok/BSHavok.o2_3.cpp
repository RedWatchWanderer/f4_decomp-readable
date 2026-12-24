// Functions of bshavok/BSHavok in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"

// @f4 0x141dbacf0
namespace ns_BSHavok_InitSDM {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

// src: RTTI (anonymous-namespace vtable name); event sink that sets up Havok memory for new threads.
struct HavokThreadMemorySink;

// The sink singleton and its static storage.
extern HavokThreadMemorySink* BSTSingletonSDMBase_pinstanceS_354;
extern char BSTSingletonSDMOpStaticBuffer_HavokThreadMemorySink_QBuffer_cBuffer[];

// Havok base system start-up (runs in its own memory context).
void bhkWorld_InitSystem() throw();
// HavokThreadMemorySink constructor (also records itself as the singleton); returns the object.
HavokThreadMemorySink* HavokThreadMemorySink_ctor(void* where) throw();

// src: reasoned name; starts the Havok base system, then creates the thread memory sink once.
void InitializeHavokSystem()
{
    MemoryContextScope scope(0x32);
    bhkWorld_InitSystem();
    if (!BSTSingletonSDMBase_pinstanceS_354)
        BSTSingletonSDMBase_pinstanceS_354 = HavokThreadMemorySink_ctor(BSTSingletonSDMOpStaticBuffer_HavokThreadMemorySink_QBuffer_cBuffer);
}
}   // namespace ns_BSHavok_InitSDM

// @f4 0x141dbad60
namespace ns_BSHavok_KillSDM {
struct Instance {
    virtual void Destroy(uint32_t flags);
};

extern Instance* BSTSingletonSDMBase_pinstanceS_354;  // the current instance

void bhkWorld_QuitSystem();

// Destroys the current instance BSTSingletonSDMBase_pinstanceS_354 (its first virtual function, flags 0) and clears it, then runs
// bhkWorld_QuitSystem.
void BSHavok_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_354) {
        BSTSingletonSDMBase_pinstanceS_354->Destroy(0);
        BSTSingletonSDMBase_pinstanceS_354 = 0;
    }
    bhkWorld_QuitSystem();
}
}   // namespace ns_BSHavok_KillSDM
