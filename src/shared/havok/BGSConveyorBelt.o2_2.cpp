// Functions of shared/havok/BGSConveyorBelt in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1429a2a70
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSConveyorBelt {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSConveyorBelt();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BGSConveyorBelt()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSConveyorBelt);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSConveyorBelt

// @f4 0x1429a2a80
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSConveyorBelt_2 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSConveyorBelt_2();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BGSConveyorBelt_2()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSConveyorBelt_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSConveyorBelt_2

// @f4 0x1429a2a90
namespace ns_init_BGSConveyorBelt_ConveyorBeltVelocityNodeNameSC {
struct BSFixedString;
extern BSFixedString ConveyorBeltVelocityNodeNameSC;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BGSConveyorBelt_ConveyorBeltVelocityNodeNameSC();
int atexit_atonexit(void (*function)());

// Builds the global "ConveyorBeltVelocityNode" string and schedules its release.  src: STRING "ConveyorBeltVelocityNode"
int init_BGSConveyorBelt_ConveyorBeltVelocityNodeNameSC()
{
    BSFixedString_ctor_char(&ConveyorBeltVelocityNodeNameSC, "ConveyorBeltVelocityNode");
    return atexit_atonexit(atexit_BGSConveyorBelt_ConveyorBeltVelocityNodeNameSC);
}
}   // namespace ns_init_BGSConveyorBelt_ConveyorBeltVelocityNodeNameSC

// @f4 0x1429a2ac0
namespace ns_init_BGSConveyorBelt_ConveyorBeltsNodeNameSC {
struct BSFixedString;
extern BSFixedString ConveyorBeltsNodeNameSC;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BGSConveyorBelt_ConveyorBeltsNodeNameSC();
int atexit_atonexit(void (*function)());

// Builds the global "ConveyorBeltsNode" string and schedules its release.  src: STRING "ConveyorBeltsNode"
int init_BGSConveyorBelt_ConveyorBeltsNodeNameSC()
{
    BSFixedString_ctor_char(&ConveyorBeltsNodeNameSC, "ConveyorBeltsNode");
    return atexit_atonexit(atexit_BGSConveyorBelt_ConveyorBeltsNodeNameSC);
}
}   // namespace ns_init_BGSConveyorBelt_ConveyorBeltsNodeNameSC

// @f4 0x1429a2af0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSConveyorBelt {
extern unsigned char EmptyIdentifierSC_BGSConveyorBelt[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSConveyorBelt()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BGSConveyorBelt, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSConveyorBelt

// @f4 0x1429a2b00
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSConveyorBelt {
extern float fHk2BSScaleSC_BGSConveyorBelt;
extern float fBS2HkScaleSC_BGSConveyorBelt;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSConveyorBelt()
{
    fBS2HkScaleSC_BGSConveyorBelt = 1.0f / fHk2BSScaleSC_BGSConveyorBelt;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSConveyorBelt

// @f4 0x1429a2b20
namespace ns_init_BGSConveyorBelt_registerConveyorBelt {
struct BSTScatterTable {
    uint8_t pad[0x198];
    void* entries;
};

struct BSTFactoryManager_1429a2b20 {
    uint64_t pad;
    BSTScatterTable table;
};

struct NoOpPreviousValueFunctor {};

extern "C" {
    extern void* BGSConveyorBelt_registerConveyorBelt;
    extern const uint32_t BGSConveyorBelt_ConveyorBelt_TypeC;
    extern const void* AutoRegisterCreator_vftable_5[];
    void atexit_BGSConveyorBelt_registerConveyorBelt();
    int atexit(void (*func)(void));
    BSTFactoryManager_1429a2b20& BSTSingletonImplicit_QInstance_ExtraInitActions();
    void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t& outHash, uint32_t key, uint32_t seed);
    bool BSTScatterTableKernel_SetAt_BGSConveyorBelt(BSTScatterTable* tbl, void* entries, uint32_t hash, const uint32_t& key, void* const& val, NoOpPreviousValueFunctor& functor);
    void BSTScatterTableBase_Rehash_BGSConveyorBelt(BSTScatterTable* tbl);
}

static inline void InsertEntry(BSTScatterTable* table, uint32_t keyVal, const uint32_t& keyRef, void* const& value) {
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(hash, keyVal, 0);
    uint32_t hh = hash;
    NoOpPreviousValueFunctor functor;
    if (!BSTScatterTableKernel_SetAt_BGSConveyorBelt(table, table->entries, hh, keyRef, value, functor)) {
        do {
            BSTScatterTableBase_Rehash_BGSConveyorBelt(table);
        } while (!BSTScatterTableKernel_SetAt_BGSConveyorBelt(table, table->entries, hh, keyRef, value, functor));
    }
}

// Dynamic initializer registering an AutoRegisterCreator into BSTFactoryManager.
// src: PC_PDB_2019 0x1429a2b20
int InitCreator() {
    {
        void* creator = &BGSConveyorBelt_registerConveyorBelt;
        BSTFactoryManager_1429a2b20& mgr = BSTSingletonImplicit_QInstance_ExtraInitActions();
        InsertEntry(&mgr.table, 2, BGSConveyorBelt_ConveyorBelt_TypeC, creator);
        BGSConveyorBelt_registerConveyorBelt = const_cast<void*>(static_cast<const void*>(AutoRegisterCreator_vftable_5));
    }
    return atexit(atexit_BGSConveyorBelt_registerConveyorBelt);
}
}   // namespace ns_init_BGSConveyorBelt_registerConveyorBelt

// @f4 0x1429a2bf0
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSConveyorBelt {
extern "C" float fBS2HkScaleSC_BGSConveyorBelt;
extern "C" float vBS2HkScaleSC_BGSConveyorBelt;
extern "C" float vBS2HkScaleSC_m128_f32_1_BGSConveyorBelt;
extern "C" float vBS2HkScaleSC_m128_f32_2_BGSConveyorBelt;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_BGSConveyorBelt()
{
    float v = fBS2HkScaleSC_BGSConveyorBelt;
    vBS2HkScaleSC_BGSConveyorBelt = v;
    vBS2HkScaleSC_m128_f32_1_BGSConveyorBelt = v;
    vBS2HkScaleSC_m128_f32_2_BGSConveyorBelt = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSConveyorBelt

// @f4 0x1429a2c20
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSConveyorBelt {
extern "C" float fHk2BSScaleSC_BGSConveyorBelt;
extern "C" float vHk2BSScaleSC_BGSConveyorBelt;
extern "C" float vHk2BSScaleSC_m128_f32_1_BGSConveyorBelt;
extern "C" float vHk2BSScaleSC_m128_f32_2_BGSConveyorBelt;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_BGSConveyorBelt()
{
    float v = fHk2BSScaleSC_BGSConveyorBelt;
    vHk2BSScaleSC_BGSConveyorBelt = v;
    vHk2BSScaleSC_m128_f32_1_BGSConveyorBelt = v;
    vHk2BSScaleSC_m128_f32_2_BGSConveyorBelt = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSConveyorBelt

// @f4 0x142b52990
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSConveyorBelt {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSConveyorBelt()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSConveyorBelt

// @f4 0x142b529a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSConveyorBelt_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSConveyorBelt_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSConveyorBelt_2

// @f4 0x142b529b0
namespace ns_atexit_BGSConveyorBelt_ConveyorBeltVelocityNodeNameSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ConveyorBeltVelocityNodeNameSC;
void BSFixedString_dtor(void *object);

void atexit_BGSConveyorBelt_ConveyorBeltVelocityNodeNameSC() { BSFixedString_dtor(&ConveyorBeltVelocityNodeNameSC); }
}   // namespace ns_atexit_BGSConveyorBelt_ConveyorBeltVelocityNodeNameSC

// @f4 0x142b529c0
namespace ns_atexit_BGSConveyorBelt_ConveyorBeltsNodeNameSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ConveyorBeltsNodeNameSC;
void BSFixedString_dtor(void *object);

void atexit_BGSConveyorBelt_ConveyorBeltsNodeNameSC() { BSFixedString_dtor(&ConveyorBeltsNodeNameSC); }
}   // namespace ns_atexit_BGSConveyorBelt_ConveyorBeltsNodeNameSC

// @f4 0x142b529d0
namespace ns_atexit_BGSConveyorBelt_registerConveyorBelt {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_InitActionI_vftable;
extern void* BGSConveyorBelt_registerConveyorBelt;

void atexit_BGSConveyorBelt_registerConveyorBelt()
{
    BGSConveyorBelt_registerConveyorBelt = &IBSTCreator_InitActionI_vftable;
}
}   // namespace ns_atexit_BGSConveyorBelt_registerConveyorBelt
