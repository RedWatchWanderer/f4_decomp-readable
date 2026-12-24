// Functions of shared/ai/ActorValueOwner in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <stdint.h>
#include <xmemory>
#include <memory>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x1406a1f60
namespace ns_ActorValueOwner_GetIsPlayerOwner {
class ActorValueOwner;

bool ActorValueOwner_GetIsPlayerOwner(const ActorValueOwner*)
{
    return false;
}
}   // namespace ns_ActorValueOwner_GetIsPlayerOwner

// @f4 0x1406a1f70
namespace ns_ActorValueOwner_GetClampedActorValue {
struct ActorValueOwner_GetClampedActorValue_Target;
void ActorValueInfo_ClampActorValue(ActorValueOwner_GetClampedActorValue_Target* target, float value);

// Reasoned: passes this object's value (virtual at 0x08) to the target.
class ActorValueOwner_GetClampedActorValue_Object
{
public:
    virtual void  Unk000();
    virtual float GetValue(); // 0x08

    void ActorValueOwner_GetClampedActorValue(ActorValueOwner_GetClampedActorValue_Target* target);
};

void ActorValueOwner_GetClampedActorValue_Object::ActorValueOwner_GetClampedActorValue(ActorValueOwner_GetClampedActorValue_Target* target)
{
    ActorValueInfo_ClampActorValue(target, GetValue());
}
}   // namespace ns_ActorValueOwner_GetClampedActorValue

// @f4 0x1406a1fb0
namespace ns_ActorValueOwner_lambda_1252c717_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool ActorValueOwner_lambda_1252c717_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_ActorValueOwner_lambda_1252c717_operator_call

// @f4 0x1406a2040
namespace ns_ActorValueOwner_lambda_eed14540_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool ActorValueOwner_lambda_eed14540_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_ActorValueOwner_lambda_eed14540_operator_call

// @f4 0x1406a2060
namespace ns_ActorValueOwner_lambda_eed14540_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool ActorValueOwner_lambda_eed14540_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_ActorValueOwner_lambda_eed14540_helper_func_cdecl

// @f4 0x142a55a60
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ActorValueOwner {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_ActorValueOwner;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_ActorValueOwner(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_ActorValueOwner);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ActorValueOwner

// @f4 0x142bb8150
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ActorValueOwner {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_ActorValueOwner()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ActorValueOwner
