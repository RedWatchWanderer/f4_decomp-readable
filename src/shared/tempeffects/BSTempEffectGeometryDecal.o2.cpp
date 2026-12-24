// Functions of shared/tempeffects/BSTempEffectGeometryDecal in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <intrin.h>

// @f4 0x1407305a0
namespace ns_lambda_3917b636_operator_call_BSTempEffectGeometryDecal {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_operator_call_BSTempEffectGeometryDecal(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(&BSTSingletonSDMBase_pinstanceS_4->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_BSTempEffectGeometryDecal

// @f4 0x1407305f0
namespace ns_lambda_4b841932_operator_call_BSTempEffectGeometryDecal {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_4;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_operator_call_BSTempEffectGeometryDecal(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_4;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_BSTempEffectGeometryDecal

// @f4 0x140730640
namespace ns_SkinnedDecalCSData_DeleteBuffers {
struct Pool { char data[8]; };
extern Pool BSGraphics_gRenderer;

void BSGraphics_Renderer_DecRef_BSGraphics_StructuredBuffer(Pool* pool, void* item);
void NiAlignedFree(void* item);

struct Owner
{
    char pad[0x18];
    void* a;
    void* b;
    void* c;
    void* d;
    void* e;
    void* f;

    void SkinnedDecalCSData_DeleteBuffers();
};

void Owner::SkinnedDecalCSData_DeleteBuffers()
{
    BSGraphics_Renderer_DecRef_BSGraphics_StructuredBuffer(&BSGraphics_gRenderer, d);
    NiAlignedFree(a);
    BSGraphics_Renderer_DecRef_BSGraphics_StructuredBuffer(&BSGraphics_gRenderer, e);
    NiAlignedFree(b);
    BSGraphics_Renderer_DecRef_BSGraphics_StructuredBuffer(&BSGraphics_gRenderer, f);
    NiAlignedFree(c);
}
}   // namespace ns_SkinnedDecalCSData_DeleteBuffers

// @f4 0x1407306a0
namespace ns_BSTempEffectGeometryDecal_ctor_void {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
    void* m48; // +0x48
    void* m50; // +0x50
    void* m58; // +0x58
    void* m60; // +0x60
    uint8_t pad68[0x50];
    __int64 mb8; // +0xb8
    int mc0; // +0xc0
    float mc4; // +0xc4
    uint8_t mc8;
    uint8_t mc8_hi; // +0xc8
    unsigned char mca; // +0xca
};

extern unsigned char BSTempEffectGeometryDecal_vftable[];
void BSTempEffect_ctor_TESObjectCELL_float(void*, int, float);
float BSRandom_FloatTwoPi();

void* BSTempEffectGeometryDecal_ctor_void(Object* apArg1)
{
    BSTempEffect_ctor_TESObjectCELL_float(apArg1, 0, 0.0f);
    apArg1->m0 = BSTempEffectGeometryDecal_vftable;
    apArg1->m30 = 0;
    apArg1->m38 = 0;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    apArg1->m60 = 0;
    (&apArg1->mb8)[0] = 0x3f800000;
    apArg1->mc0 = 0;
    float result2 = BSRandom_FloatTwoPi();
    apArg1->mc8 = 0xff; apArg1->mc8_hi = 0x0;
    apArg1->mca = 0;
    apArg1->mc4 = result2;
    return apArg1;
}
}   // namespace ns_BSTempEffectGeometryDecal_ctor_void

// @f4 0x140731cf0
namespace ns_BSTempEffectGeometryDecal_GetWaitingOnCSWrite {
extern uint8_t BSGraphics_gRenderer[];
extern uint32_t BSGraphics_Renderer_IsBufferWritePending(uint64_t, uint64_t);

uint8_t BSTempEffectGeometryDecal_GetWaitingOnCSWrite(int64_t argument1)
{
  char value1;

  if (*(int64_t *)(argument1 + 0x30) != 0) {
    value1 = BSGraphics_Renderer_IsBufferWritePending((uint64_t)(BSGraphics_gRenderer), (uint64_t)(*(uint64_t *)(*(int64_t *)(argument1 + 0x30) + 0x30)));
    if (value1 != '\0') {
      value1 = BSGraphics_Renderer_IsBufferWritePending((uint64_t)(BSGraphics_gRenderer), (uint64_t)(*(uint64_t *)(*(int64_t *)(argument1 + 0x30) + 0x38)));
      if (value1 != '\0') {
        value1 = BSGraphics_Renderer_IsBufferWritePending((uint64_t)(BSGraphics_gRenderer), (uint64_t)(*(uint64_t *)(*(int64_t *)(argument1 + 0x30) + 0x40)));
        if (value1 != '\0') {
          return 1;
        }
      }
    }
  }
  return 0;
}
}   // namespace ns_BSTempEffectGeometryDecal_GetWaitingOnCSWrite

// @f4 0x140731f90
namespace ns_BSTempEffectGeometryDecal_Get3D {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* BSTempEffectGeometryDecal_Get3D(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_BSTempEffectGeometryDecal_Get3D

// @f4 0x140731fa0
namespace ns_BSTempEffectGeometryDecal_StartFading {
struct Object
{
	char pad00[0x10];
	unsigned int u10;
	char pad14[0xc];
	unsigned int u20;
	char pad24[0xa6];
	unsigned char uca;
};


void BSTempEffectGeometryDecal_StartFading(Object* apThis)
{
	apThis->u20 = 0;
	apThis->u10 = 0x3f800000;
	apThis->uca = 1;
}
}   // namespace ns_BSTempEffectGeometryDecal_StartFading

// @f4 0x142a63f10
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTempEffectGeometryDecal {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTempEffectGeometryDecal();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTempEffectGeometryDecal()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTempEffectGeometryDecal);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTempEffectGeometryDecal

// @f4 0x142a63f20
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTempEffectGeometryDecal_2 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTempEffectGeometryDecal_2();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTempEffectGeometryDecal_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTempEffectGeometryDecal_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTempEffectGeometryDecal_2

// @f4 0x142a63f30
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTempEffectGeometryDecal_3 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTempEffectGeometryDecal_3();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTempEffectGeometryDecal_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTempEffectGeometryDecal_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTempEffectGeometryDecal_3

// @f4 0x142a63f40
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTempEffectGeometryDecal_4 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTempEffectGeometryDecal_4();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTempEffectGeometryDecal_4()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTempEffectGeometryDecal_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTempEffectGeometryDecal_4

// @f4 0x142a63f50
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTempEffectGeometryDecal_5 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTempEffectGeometryDecal_5();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTempEffectGeometryDecal_5()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTempEffectGeometryDecal_5);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTempEffectGeometryDecal_5

// @f4 0x142a63f60
namespace ns_init_BSTempEffectGeometryDecal_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSTempEffectGeometryDecal_ms_RTTI;
extern TypeInfo BSTempEffect_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSTempEffectGeometryDecal type by name.  src: STRING "BSTempEffectGeometryDecal"
void init_BSTempEffectGeometryDecal_ms_RTTI()
{
    NiRTTI_ctor(&BSTempEffectGeometryDecal_ms_RTTI, "BSTempEffectGeometryDecal", &BSTempEffect_ms_RTTI);
}
}   // namespace ns_init_BSTempEffectGeometryDecal_ms_RTTI

// @f4 0x142a63f80
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSTempEffectGeometryDecal {
extern unsigned char EmptyIdentifierSC_BSTempEffectGeometryDecal[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSTempEffectGeometryDecal()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BSTempEffectGeometryDecal, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSTempEffectGeometryDecal

// @f4 0x142a63ff0
namespace ns_init_sSkinnedDecalTempEffectFactory {
extern unsigned char sSkinnedDecalTempEffectFactory[];
void ITempEffectFactory_RegisterFactory(unsigned char, void*);
void atexit_atonexit(void (*)());
void atexit_sSkinnedDecalTempEffectFactory();

void init_sSkinnedDecalTempEffectFactory()
{
    ITempEffectFactory_RegisterFactory(3, sSkinnedDecalTempEffectFactory);
    atexit_atonexit(atexit_sSkinnedDecalTempEffectFactory);
}
}   // namespace ns_init_sSkinnedDecalTempEffectFactory

// @f4 0x142bbd3e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTempEffectGeometryDecal {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTempEffectGeometryDecal()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTempEffectGeometryDecal

// @f4 0x142bbd3f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTempEffectGeometryDecal_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTempEffectGeometryDecal_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTempEffectGeometryDecal_2

// @f4 0x142bbd400
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTempEffectGeometryDecal_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTempEffectGeometryDecal_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTempEffectGeometryDecal_3

// @f4 0x142bbd410
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTempEffectGeometryDecal_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTempEffectGeometryDecal_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTempEffectGeometryDecal_4

// @f4 0x142bbd420
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTempEffectGeometryDecal_5 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTempEffectGeometryDecal_5()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTempEffectGeometryDecal_5

// @f4 0x142bbd470
namespace ns_atexit_sSkinnedDecalTempEffectFactory {
extern unsigned char ITempEffectFactory_vftable[];
extern unsigned char ConcreteTempEffectFactory_BSTempEffectGeometryDecal_3_vftable[];
extern void* sSkinnedDecalTempEffectFactory;
void ITempEffectFactory_UnregisterFactory(unsigned char);

void* atexit_sSkinnedDecalTempEffectFactory()
{
    sSkinnedDecalTempEffectFactory = ConcreteTempEffectFactory_BSTempEffectGeometryDecal_3_vftable;
    ITempEffectFactory_UnregisterFactory(3);
    sSkinnedDecalTempEffectFactory = ITempEffectFactory_vftable;
    return ITempEffectFactory_vftable;
}
}   // namespace ns_atexit_sSkinnedDecalTempEffectFactory
