// Functions of shared/havok/BGSMotorAction in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1429a2c50
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSMotorAction {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSMotorAction();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BGSMotorAction()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSMotorAction);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSMotorAction

// @f4 0x1429a2c60
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSMotorAction_2 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSMotorAction_2();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BGSMotorAction_2()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSMotorAction_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSMotorAction_2

// @f4 0x1429a2c70
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSMotorAction {
extern unsigned char EmptyIdentifierSC_BGSMotorAction[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSMotorAction()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BGSMotorAction, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSMotorAction

// @f4 0x1429a2c80
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSMotorAction {
extern float fHk2BSScaleSC_BGSMotorAction;
extern float fBS2HkScaleSC_BGSMotorAction;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSMotorAction()
{
    fBS2HkScaleSC_BGSMotorAction = 1.0f / fHk2BSScaleSC_BGSMotorAction;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSMotorAction

// @f4 0x1429a2ca0
namespace ns_init_BGSMotorAction_registerFanMotor {
struct BSTScatterTable {
    uint8_t pad[0x198];
    void* entries;
};

struct BSTFactoryManager_1429a2ca0 {
    uint64_t pad;
    BSTScatterTable table;
};

struct NoOpPreviousValueFunctor {};

extern "C" {
    extern void* BGSMotorAction_registerFanMotor;
    extern const uint32_t BGSMotorAction_FanMotor_TypeC;
    extern const void* AutoRegisterCreator_vftable_6[];
    void atexit_BGSMotorAction_registerFanMotor();
    int atexit(void (*func)(void));
    BSTFactoryManager_1429a2ca0& BSTSingletonImplicit_QInstance_ExtraInitActions();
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
// src: PC_PDB_2019 0x1429a2ca0
int InitCreator() {
    {
        void* creator = &BGSMotorAction_registerFanMotor;
        BSTFactoryManager_1429a2ca0& mgr = BSTSingletonImplicit_QInstance_ExtraInitActions();
        InsertEntry(&mgr.table, 1, BGSMotorAction_FanMotor_TypeC, creator);
        BGSMotorAction_registerFanMotor = const_cast<void*>(static_cast<const void*>(AutoRegisterCreator_vftable_6));
    }
    return atexit(atexit_BGSMotorAction_registerFanMotor);
}
}   // namespace ns_init_BGSMotorAction_registerFanMotor

// @f4 0x1429a2d70
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSMotorAction {
extern "C" float fBS2HkScaleSC_BGSMotorAction;
extern "C" float vBS2HkScaleSC_BGSMotorAction;
extern "C" float vBS2HkScaleSC_m128_f32_1_BGSMotorAction;
extern "C" float vBS2HkScaleSC_m128_f32_2_BGSMotorAction;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_BGSMotorAction()
{
    float v = fBS2HkScaleSC_BGSMotorAction;
    vBS2HkScaleSC_BGSMotorAction = v;
    vBS2HkScaleSC_m128_f32_1_BGSMotorAction = v;
    vBS2HkScaleSC_m128_f32_2_BGSMotorAction = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSMotorAction

// @f4 0x1429a2da0
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSMotorAction {
extern "C" float fHk2BSScaleSC_BGSMotorAction;
extern "C" float vHk2BSScaleSC_BGSMotorAction;
extern "C" float vHk2BSScaleSC_m128_f32_1_BGSMotorAction;
extern "C" float vHk2BSScaleSC_m128_f32_2_BGSMotorAction;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_BGSMotorAction()
{
    float v = fHk2BSScaleSC_BGSMotorAction;
    vHk2BSScaleSC_BGSMotorAction = v;
    vHk2BSScaleSC_m128_f32_1_BGSMotorAction = v;
    vHk2BSScaleSC_m128_f32_2_BGSMotorAction = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSMotorAction

// @f4 0x142b529e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSMotorAction {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSMotorAction()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSMotorAction

// @f4 0x142b529f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSMotorAction_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSMotorAction_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSMotorAction_2

// @f4 0x142b52a00
namespace ns_atexit_BGSMotorAction_registerFanMotor {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_InitActionI_vftable;
extern void* BGSMotorAction_registerFanMotor;

void atexit_BGSMotorAction_registerFanMotor()
{
    BGSMotorAction_registerFanMotor = &IBSTCreator_InitActionI_vftable;
}
}   // namespace ns_atexit_BGSMotorAction_registerFanMotor
