// Functions of bsanimation/BSiStateTaggingListenerSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <locale.h>
#include <windows.h>
#include <emmintrin.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1416fd500
namespace ns_BSiStateTaggingListenerSingleton_ctor {
// BSiStateTaggingListenerSingleton::BSiStateTaggingListenerSingleton  // src: PDB 1.10.155
// Singleton constructor: when self == -8 (static init sentinel), clears the instance pointer;
// otherwise stores self as the instance. Both paths set the vtable.

struct BSiStateTaggingListenerSingleton {  // src: PDB 1.10.155
    void* vftable;
};

extern "C" unsigned __int64 BSTSingletonSDMBase_pinstanceS_BSiStateTaggingListenerSingleton;
extern "C" const unsigned __int8 BSiStateTaggingListenerSingleton_vftable[];

BSiStateTaggingListenerSingleton* BSiStateTaggingListenerSingleton_ctor(BSiStateTaggingListenerSingleton* self)
{
    __int64 base = (__int64)self + 8;
    if (base != 0) {
        BSTSingletonSDMBase_pinstanceS_BSiStateTaggingListenerSingleton = (unsigned __int64)(base - 8);
        self->vftable = (void*)BSiStateTaggingListenerSingleton_vftable;
        return self;
    }
    BSTSingletonSDMBase_pinstanceS_BSiStateTaggingListenerSingleton = 0;
    self->vftable = (void*)BSiStateTaggingListenerSingleton_vftable;
    return self;
}
}   // namespace ns_BSiStateTaggingListenerSingleton_ctor

// @f4 0x1416fd550
namespace ns_BSiStateTaggingListenerSingleton_dtor {
struct Object;

struct Object
{
	void** pVtable;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BSiStateTaggingListenerSingleton;
extern void* BSiStateTaggingListenerSingleton_vftable[];
unsigned __int64 IiStateTaggingListenerSingleton_dtor();

void BSiStateTaggingListenerSingleton_dtor(Object* apThis)
{
	apThis->pVtable = BSiStateTaggingListenerSingleton_vftable;
	unsigned __int64 r0 = IiStateTaggingListenerSingleton_dtor();
	unsigned __int64 v0 = r0;
	BSTSingletonSDMBase_pinstanceS_BSiStateTaggingListenerSingleton = 0;
}
}   // namespace ns_BSiStateTaggingListenerSingleton_dtor

// @f4 0x1416fd580
namespace ns_BSiStateTaggingListenerSingleton_OnStateListenerEnterImpl {
struct Node
{
    uint8_t unknown000[0x30];
    Node* next;
};

struct Manager
{
    uint8_t unknown000[0x80];
    Node* target;
};

struct Holder
{
    Manager* manager;
    Node* node;
};

void BShkbAnimationGraph_PushiState(Node* node, uint32_t value, uint32_t index, void* data);

void BSiStateTaggingListenerSingleton_OnStateListenerEnterImpl(void* object, Holder* holder, void* data, uint32_t value, uint32_t index)
{
    Node* node = holder->node;
    uint32_t saved = value;
    if (node == 0)
    {
        node = holder->manager->target;
        if (node == 0)
            return;
    }
    Node* current = node->next;
    if (current == 0)
        return;
    BShkbAnimationGraph_PushiState(current, saved, index, data);
}
}   // namespace ns_BSiStateTaggingListenerSingleton_OnStateListenerEnterImpl

// @f4 0x1416fd5c0
namespace ns_BSiStateTaggingListenerSingleton_OnStateListenerExitImpl {
struct Node
{
    uint8_t unknown000[0x30];
    Node* next;
};

struct Manager
{
    uint8_t unknown000[0x80];
    Node* target;
};

struct Holder
{
    Manager* manager;
    Node* node;
};

void BShkbAnimationGraph_PopiState(Node* node, uint32_t value, uint32_t index, void* data);

void BSiStateTaggingListenerSingleton_OnStateListenerExitImpl(void* object, Holder* holder, void* data, uint32_t value, uint32_t index)
{
    Node* node = holder->node;
    uint32_t saved = value;
    if (node == 0)
    {
        node = holder->manager->target;
        if (node == 0)
            return;
    }
    Node* current = node->next;
    if (current == 0)
        return;
    BShkbAnimationGraph_PopiState(current, saved, index, data);
}
}   // namespace ns_BSiStateTaggingListenerSingleton_OnStateListenerExitImpl

// @f4 0x1416fd600
namespace ns_BSiStateTaggingListenerSingleton_lambda_c4abaa04_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BSiStateTaggingListenerSingleton_lambda_c4abaa04_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_BSiStateTaggingListenerSingleton_lambda_c4abaa04_ctor

// @f4 0x1416fd610
namespace ns_BSiStateTaggingListenerSingleton_lambda_c4abaa04_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BSiStateTaggingListenerSingleton_lambda_c4abaa04_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_BSiStateTaggingListenerSingleton_lambda_c4abaa04_operator_call

// @f4 0x1416fd6a0
namespace ns_BSiStateTaggingListenerSingleton_lambda_de6effba_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSiStateTaggingListenerSingleton_lambda_de6effba_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BSiStateTaggingListenerSingleton_lambda_de6effba_operator_call

// @f4 0x1416fd6f0
namespace ns_BSiStateTaggingListenerSingleton_lambda_de6effba_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSiStateTaggingListenerSingleton_lambda_de6effba_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BSiStateTaggingListenerSingleton_lambda_de6effba_helper_func_cdecl

// @f4 0x1416fd800
namespace ns_BSiStateTaggingListenerSingleton_scalar_deleting_dtor {
// The singleton's virtual interface.  src: reasoned name
struct BSiStateTaggingListenerSingletonVtable {
    void* slot0;
};

// The singleton object.  src: RTTI (BSiStateTaggingListenerSingleton)
struct BSiStateTaggingListenerSingleton {
    BSiStateTaggingListenerSingletonVtable* vtable;  // +0x00
};

// The BSiStateTaggingListenerSingleton vtable.  src: RTTI
extern "C" char BSiStateTaggingListenerSingleton_vftable[];

// Restores the base interface's vtable.  src: reasoned name
extern "C" void IiStateTaggingListenerSingleton_dtor(void* self);

// Clears the process-wide singleton pointer.  src: reasoned name
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSiStateTaggingListenerSingleton;

// The engine memory manager and its one-time-init state.  src: reasoned name
extern "C" int32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" void MemoryManager_UpdateInitState(void* manager, int32_t* state);

// Releases a block through the manager.  src: symbol
// (?Deallocate@MemoryManager@@QEAAXPEAX_N@Z)
extern "C" void MemoryManager_Deallocate(void* manager, void* block, bool aligned);

// Destroys the singleton and frees it when the scalar-deleting flag is set.
// src: reasoned name (BSiStateTaggingListenerSingleton, virtual slot 0)
BSiStateTaggingListenerSingleton* DestroySingleton(BSiStateTaggingListenerSingleton* self,
                                                   uint32_t flags)
{
    *(void**)self = BSiStateTaggingListenerSingleton_vftable;
    IiStateTaggingListenerSingleton_dtor(self);
    BSTSingletonSDMBase_pinstanceS_BSiStateTaggingListenerSingleton = NULL;

    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, false);
    }

    return self;
}
}   // namespace ns_BSiStateTaggingListenerSingleton_scalar_deleting_dtor

// @f4 0x1416fd870
namespace ns_IiStateTaggingListenerSingleton_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void IiStateTaggingListenerSingleton_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* IiStateTaggingListenerSingleton_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    IiStateTaggingListenerSingleton_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_IiStateTaggingListenerSingleton_scalar_deleting_dtor

// @f4 0x142ae0ff0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSiStateTaggingListenerSingleton {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSiStateTaggingListenerSingleton();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSiStateTaggingListenerSingleton()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSiStateTaggingListenerSingleton);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSiStateTaggingListenerSingleton

// @f4 0x142ae1000
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSiStateTaggingListenerSingleton {
extern unsigned char EmptyIdentifierSC_BSiStateTaggingListenerSingleton[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSiStateTaggingListenerSingleton()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BSiStateTaggingListenerSingleton, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSiStateTaggingListenerSingleton

// @f4 0x142bfc890
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSiStateTaggingListenerSingleton {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSiStateTaggingListenerSingleton()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSiStateTaggingListenerSingleton
