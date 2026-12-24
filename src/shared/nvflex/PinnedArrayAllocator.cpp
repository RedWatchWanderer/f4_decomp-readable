// Functions of shared/nvflex/PinnedArrayAllocator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x14026b040
namespace ns_lambda_d1671a3f_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d1671a3f_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_d1671a3f_helper_func_cdecl

// @f4 0x14026b0c0
namespace ns_lambda_3ee16899_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_3ee16899_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_3ee16899_operator_call

// @f4 0x14026b0e0
namespace ns_lambda_3ee16899_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_3ee16899_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_3ee16899_helper_func_cdecl

// @f4 0x1429bdcd0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PinnedArrayAllocator {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_PinnedArrayAllocator;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_PinnedArrayAllocator(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_PinnedArrayAllocator);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PinnedArrayAllocator

// @f4 0x1429bdce0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PinnedArrayAllocator_2 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_PinnedArrayAllocator_2;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_PinnedArrayAllocator_2(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_PinnedArrayAllocator_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PinnedArrayAllocator_2

// @f4 0x1429bdcf0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_PinnedArrayAllocator {
extern unsigned char EmptyIdentifierSC_PinnedArrayAllocator[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PinnedArrayAllocator()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_PinnedArrayAllocator, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_PinnedArrayAllocator

// @f4 0x142b61070
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PinnedArrayAllocator {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_PinnedArrayAllocator()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PinnedArrayAllocator

// @f4 0x142b61080
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PinnedArrayAllocator_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_PinnedArrayAllocator_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PinnedArrayAllocator_2
