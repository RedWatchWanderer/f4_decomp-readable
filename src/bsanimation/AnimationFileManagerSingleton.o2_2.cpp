// Functions of bsanimation/AnimationFileManagerSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <locale.h>
#include <windows.h>

// @f4 0x142ae09a0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AnimationFileManagerSingleton {
void atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationFileManagerSingleton();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_AnimationFileManagerSingleton()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationFileManagerSingleton);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AnimationFileManagerSingleton

// @f4 0x142ae09b0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_AnimationFileManagerSingleton {
extern unsigned char EmptyIdentifierSC_AnimationFileManagerSingleton[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_AnimationFileManagerSingleton()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_AnimationFileManagerSingleton, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_AnimationFileManagerSingleton

// @f4 0x142ae09c0
namespace ns_init_LoadedHandleAndBindingA {
extern unsigned char LoadedHandleAndBindingA_2[];
extern unsigned char LoadedHandleAndBindingA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_LoadedHandleAndBindingA();

void init_LoadedHandleAndBindingA()
{
    BSTArrayHeapAllocator_ctor(LoadedHandleAndBindingA_2);
    BSTArrayBase_ctor(LoadedHandleAndBindingA_iSize);
    atexit_atonexit(atexit_LoadedHandleAndBindingA);
}
}   // namespace ns_init_LoadedHandleAndBindingA

// @f4 0x142ae09f0
namespace ns_init_LoadedIdleLock {
extern unsigned char LoadedIdleLock_2[];
void BSReadWriteLock_ctor(void*);

void init_LoadedIdleLock()
{
    BSReadWriteLock_ctor(LoadedIdleLock_2);
}
}   // namespace ns_init_LoadedIdleLock

// @f4 0x142ae0a00
namespace ns_init_LoadingQueue {
extern unsigned char LoadingQueue[];
extern unsigned char LoadingQueue_LoadingHandleAndBindingQueue_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_LoadingQueue();

void init_LoadingQueue()
{
    BSTArrayHeapAllocator_ctor(LoadingQueue);
    BSTArrayBase_ctor(LoadingQueue_LoadingHandleAndBindingQueue_iSize);
    atexit_atonexit(atexit_LoadingQueue);
}
}   // namespace ns_init_LoadingQueue

// @f4 0x142ae0a30
namespace ns_init_WaitingForEventSendAS {
extern unsigned char WaitingForEventSendAS[];
extern unsigned char WaitingForEventSendAS_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_WaitingForEventSendAS();

void init_WaitingForEventSendAS()
{
    BSTArrayHeapAllocator_ctor(WaitingForEventSendAS);
    BSTArrayBase_ctor(WaitingForEventSendAS_iSize);
    atexit_atonexit(atexit_WaitingForEventSendAS);
}
}   // namespace ns_init_WaitingForEventSendAS
