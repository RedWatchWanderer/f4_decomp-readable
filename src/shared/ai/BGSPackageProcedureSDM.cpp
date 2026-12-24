// Functions of shared/ai/BGSPackageProcedureSDM in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include <stdint.h>
#include <new>
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x1406b2da0
namespace ns_lambda_3763db3e_ctor_BGSPackageProcedureSDM {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor_BGSPackageProcedureSDM(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_lambda_3763db3e_ctor_BGSPackageProcedureSDM

// @f4 0x1406b2dc0
namespace ns_lambda_3763db3e_operator_call_BGSPackageProcedureSDM {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_operator_call_BGSPackageProcedureSDM(void **item);
};

bool HolderStub::lambda_3763db3e_operator_call_BGSPackageProcedureSDM(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_lambda_3763db3e_operator_call_BGSPackageProcedureSDM

// @f4 0x1406b2e00
namespace ns_lambda_3917b636_ctor_BGSPackageProcedureSDM {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor_BGSPackageProcedureSDM(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_lambda_3917b636_ctor_BGSPackageProcedureSDM

// @f4 0x1406b2e10
namespace ns_lambda_3917b636_operator_call_BGSPackageProcedureSDM {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_operator_call_BGSPackageProcedureSDM(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(&BSTSingletonSDMBase_pinstanceS_4->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_BGSPackageProcedureSDM

// @f4 0x1406b2e60
namespace ns_lambda_4b841932_operator_call_BGSPackageProcedureSDM {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(DispatchSink* sink, Record* record);

bool lambda_4b841932_operator_call_BGSPackageProcedureSDM(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_4;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_BGSPackageProcedureSDM

// @f4 0x1406b2eb0
namespace ns_BGSPackageProcedureSDM_InitSDM {
struct FixedString { const char* text; };
struct Creator { const void* dispatch; };
struct Entry { FixedString key; Creator* creator; Entry* next; };
struct KeyPolicy {};
template <size_t Count> struct FactoryMap {
    uint32_t allocationFlags, capacity, freeCount, freeHint;
    const Entry* sentinel;
    Entry inlineEntries[Count];
    Entry* entries;
};
template <size_t Count> struct FactoryRegistry {
    const void* dispatch;
    FactoryMap<Count> factories;
};
extern bool bBGSPackagesAndProceduresInitialized;
FixedString* BSFixedString_ctor_char(FixedString*, const char*);
void BSFixedString_operator_assign_BSFixedString(FixedString*, const FixedString*);
void BSFixedString_dtor(FixedString*);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t*, const char*, uint32_t);
int atexit_atonexit(void (*)());

inline void SetName(FixedString& name, const char* text) {
    FixedString temporary;
    BSFixedString_operator_assign_BSFixedString(&name, BSFixedString_ctor_char(&temporary, text));
    BSFixedString_dtor(&temporary);
}
extern FixedString BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName;
extern uint32_t S14_BGSPackageProcedureSDM;
extern Creator regBGSAIWorldLocationRefRadius;
void atexit_BGSPackageProcedureSDM_InitSDM_regBGSAIWorldLocationRefRadius();
extern const void* const AutoRegisterFactory_vftable_28[]; // BGSAIWorldLocationRefRadius
extern const void* const AutoRegisterCreator_vftable_27[]; // BGSAIWorldLocationRefRadius
FactoryRegistry<16>* BSTSingletonImplicit_QInstance_BGSAIWorldLocation();
bool BSTScatterTableKernel_SetAt_BGSPackageProcedureSDM(FactoryMap<16>*, Entry*, uint32_t, const FixedString&, Creator* const&, const KeyPolicy&);
void BSTScatterTableBase_Rehash_BGSPackageProcedureSDM(FactoryMap<16>*);
extern FixedString BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName;
extern Creator regBGSAIWorldLocationPointRadius;
void atexit_BGSPackageProcedureSDM_InitSDM_regBGSAIWorldLocationPointRadius();
extern const void* const AutoRegisterFactory_vftable_29[]; // BGSAIWorldLocationPointRadius
extern const void* const AutoRegisterCreator_vftable_28[]; // BGSAIWorldLocationPointRadius
extern FixedString BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_TypeName;
extern Creator regBGSAIWorldLocationInteriorCell;
void atexit_BGSPackageProcedureSDM_InitSDM_regBGSAIWorldLocationInteriorCell();
extern const void* const AutoRegisterFactory_vftable_30[]; // BGSAIWorldLocationInteriorCell
extern const void* const AutoRegisterCreator_vftable_29[]; // BGSAIWorldLocationInteriorCell
extern FixedString BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName;
extern Creator regBGSAIWorldLocationPrimitive;
void atexit_BGSPackageProcedureSDM_InitSDM_regBGSAIWorldLocationPrimitive();
extern const void* const AutoRegisterFactory_vftable_31[]; // BGSAIWorldLocationPrimitive
extern const void* const AutoRegisterCreator_vftable_30[]; // BGSAIWorldLocationPrimitive
extern Creator* BGSAIWorldLocationRefRadius_LocFactory;
extern Creator* BGSAIWorldLocationPointRadius_LocFactory;
extern Creator* BGSAIWorldLocationInteriorCell_LocFactory;
extern Creator* BGSAIWorldLocationPrimitive_LocFactory;
void RegisterPackageDataTopicFactory();
extern FixedString BGSTypedItem_TypeName;
extern Creator regBGSProcedureTreeProcedure;
void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureTreeProcedure();
extern const void* const AutoRegisterFactory_vftable_32[]; // BGSProcedureTreeProcedure
extern const void* const AutoRegisterCreator_vftable_31[]; // BGSProcedureTreeProcedure
FactoryRegistry<32>* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM_2();
bool BSTScatterTableKernel_SetAt_BGSPackageProcedureSDM_3(FactoryMap<32>*, Entry*, uint32_t, const FixedString&, Creator* const&, const KeyPolicy&);
void BSTScatterTableBase_Rehash_BGSPackageProcedureSDM_3(FactoryMap<32>*);
extern FixedString BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
extern Creator regBGSProcedureTreeSequence;
void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureTreeSequence();
extern const void* const AutoRegisterFactory_vftable_33[]; // BGSProcedureTreeSequence
extern const void* const AutoRegisterCreator_vftable_32[]; // BGSProcedureTreeSequence
extern FixedString BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
extern Creator regBGSProcedureTreeStacked;
void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureTreeStacked();
extern const void* const AutoRegisterFactory_vftable_34[]; // BGSProcedureTreeStacked
extern const void* const AutoRegisterCreator_vftable_33[]; // BGSProcedureTreeStacked
extern FixedString BGSTypedItem_TypeName_4;
extern Creator regBGSProcedureTreeSimultaneous;
void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureTreeSimultaneous();
extern const void* const AutoRegisterFactory_vftable_35[]; // BGSProcedureTreeSimultaneous
extern const void* const AutoRegisterCreator_vftable_34[]; // BGSProcedureTreeSimultaneous
extern FixedString BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
extern Creator regBGSProcedureTreeRandom;
void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureTreeRandom();
extern const void* const AutoRegisterFactory_vftable_36[]; // BGSProcedureTreeRandom
extern const void* const AutoRegisterCreator_vftable_35[]; // BGSProcedureTreeRandom
void RegisterProcedureAcquireFactory();
void RegisterProcedureActivateFactory();
void RegisterProcedureDialogueFactory();
void RegisterProcedureDialogueActivateFactory();
void RegisterProcedureDoneFactory();
void RegisterProcedureEatFactory();
void RegisterProcedureEscortFactory();
void RegisterProcedureFindFactory();
void RegisterProcedureFleeFactory();
void RegisterProcedureFlightGrabFactory();
void RegisterProcedureFollowFactory();
void RegisterProcedureFollowToFactory();
void RegisterProcedureForceGreetFactory();
void RegisterProcedureGuardFactory();
void RegisterProcedureGuardAreaFactory();
void RegisterProcedureHeadtrackFactory();
void RegisterProcedureHoldPositionFactory();
void RegisterProcedureHoverFactory();
void RegisterProcedureKeepAnEyeOnFactory();
void RegisterProcedureLockFactory();
void RegisterProcedureOrbitFactory();
void RegisterProcedurePatrolFactory();
void RegisterProcedurePlayIdleFactory();
void BGSProcedurePursue_InitSDM();
void RegisterProcedureSandboxFactory();
void RegisterProcedureSayFactory();
void RegisterProcedureSitFactory();
void RegisterProcedureSleepFactory();
void RegisterProcedureStayAwayFactory();
void RegisterProcedureTravelFactory();
void RegisterProcedureUnlockFactory();
void RegisterProcedureUseIdleMarkerFactory();
void RegisterProcedureUseMagicFactory();
void RegisterProcedureUseWeaponFactory();
void RegisterProcedureWanderFactory();
void RegisterProcedureWaitFactory();
void RegisterProcedureRangeFactory();
extern FixedString BGSTypedItem_TypeName_2;
extern Creator regBGSProcedureTreeSequenceExecState;
void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureTreeSequenceExecState();
extern const void* const AutoRegisterFactory_vftable_37[]; // BGSProcedureTreeSequenceExecState
extern const void* const AutoRegisterCreator_vftable_36[]; // BGSProcedureTreeSequenceExecState
FactoryRegistry<256>* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM();
bool BSTScatterTableKernel_SetAt_BGSPackageProcedureSDM_2(FactoryMap<256>*, Entry*, uint32_t, const FixedString&, Creator* const&, const KeyPolicy&);
void BSTScatterTableBase_Rehash_BGSPackageProcedureSDM_2(FactoryMap<256>*);
extern FixedString BGSTypedItem_TypeName_3;
extern Creator regBGSProcedureTreeStackedExecState;
void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureTreeStackedExecState();
extern const void* const AutoRegisterFactory_vftable_38[]; // BGSProcedureTreeStackedExecState
extern const void* const AutoRegisterCreator_vftable_37[]; // BGSProcedureTreeStackedExecState
extern FixedString BGSTypedItem_TypeName_5;
extern Creator regBGSProcedureTreeSimultaneousExecState;
void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureTreeSimultaneousExecState();
extern const void* const AutoRegisterFactory_vftable_39[]; // BGSProcedureTreeSimultaneousExecState
extern const void* const AutoRegisterCreator_vftable_38[]; // BGSProcedureTreeSimultaneousExecState
extern FixedString BGSTypedItem_TypeName_6;
extern Creator regBGSProcedureTreeRandomExecState;
void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureTreeRandomExecState();
extern const void* const AutoRegisterFactory_vftable_40[]; // BGSProcedureTreeRandomExecState
extern const void* const AutoRegisterCreator_vftable_39[]; // BGSProcedureTreeRandomExecState
extern FixedString BGSTypedItem_TypeName_12;
extern Creator regBGSProcedureAcquireExecState;
void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureAcquireExecState();
extern const void* const AutoRegisterFactory_vftable_41[]; // BGSProcedureAcquireExecState
extern const void* const AutoRegisterCreator_vftable_40[]; // BGSProcedureAcquireExecState
extern FixedString BGSTypedItem_TypeName_13;
extern Creator regBGSProcedureActivateExecState;
void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureActivateExecState();
extern const void* const AutoRegisterFactory_vftable_42[]; // BGSProcedureActivateExecState
extern const void* const AutoRegisterCreator_vftable_41[]; // BGSProcedureActivateExecState
extern FixedString BGSTypedItem_TypeName_15;
extern Creator regBGSProcedureDialogueActivateExecState;
void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureDialogueActivateExecState();
extern const void* const AutoRegisterFactory_vftable_43[]; // BGSProcedureDialogueActivateExecState
extern const void* const AutoRegisterCreator_vftable_42[]; // BGSProcedureDialogueActivateExecState
extern FixedString BGSTypedItem_TypeName_14;
extern Creator regBGSProcedureDialogueExecState;
void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureDialogueExecState();
extern const void* const AutoRegisterFactory_vftable_44[]; // BGSProcedureDialogueExecState
extern const void* const AutoRegisterCreator_vftable_43[]; // BGSProcedureDialogueExecState
extern FixedString BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
extern Creator regBGSProcedureDoneExecState;
void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureDoneExecState();
extern const void* const AutoRegisterFactory_vftable_45[]; // BGSProcedureDoneExecState
extern const void* const AutoRegisterCreator_vftable_44[]; // BGSProcedureDoneExecState
extern FixedString BGSTypedItem_BGSProcedureEatExecState_IProcedureTreeExecState_TypeName;
extern Creator regBGSProcedureEatExecState;
void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureEatExecState();
extern const void* const AutoRegisterFactory_vftable_46[]; // BGSProcedureEatExecState
extern const void* const AutoRegisterCreator_vftable_45[]; // BGSProcedureEatExecState
extern FixedString BGSTypedItem_TypeName_16;
extern Creator regBGSProcedureEscortExecState;
void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureEscortExecState();
extern const void* const AutoRegisterFactory_vftable_47[]; // BGSProcedureEscortExecState
extern const void* const AutoRegisterCreator_vftable_46[]; // BGSProcedureEscortExecState
extern FixedString BGSTypedItem_BGSProcedureFindExecState_IProcedureTreeExecState_TypeName;
extern Creator regBGSProcedureFindExecState;
void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureFindExecState();
extern const void* const AutoRegisterFactory_vftable_48[]; // BGSProcedureFindExecState
extern const void* const AutoRegisterCreator_vftable_47[]; // BGSProcedureFindExecState
extern FixedString BGSTypedItem_BGSProcedureFleeExecState_IProcedureTreeExecState_TypeName;
extern Creator regBGSProcedureFleeExecState;
void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureFleeExecState();
extern const void* const AutoRegisterFactory_vftable_49[]; // BGSProcedureFleeExecState
extern const void* const AutoRegisterCreator_vftable_48[]; // BGSProcedureFleeExecState
extern FixedString BGSTypedItem_TypeName_17;
extern Creator regBGSProcedureFlightGrabExecState;
void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureFlightGrabExecState();
extern const void* const AutoRegisterFactory_vftable_50[]; // BGSProcedureFlightGrabExecState
extern const void* const AutoRegisterCreator_vftable_49[]; // BGSProcedureFlightGrabExecState
extern FixedString BGSTypedItem_TypeName_18;
extern Creator regBGSProcedureFollowExecState;
void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureFollowExecState();
extern const void* const AutoRegisterFactory_vftable_51[]; // BGSProcedureFollowExecState
extern const void* const AutoRegisterCreator_vftable_50[]; // BGSProcedureFollowExecState
extern FixedString BGSTypedItem_BGSProcedureGuardExecState_IProcedureTreeExecState_TypeName;
extern Creator regBGSProcedureGuardExecState;
void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureGuardExecState();
extern const void* const AutoRegisterFactory_vftable_52[]; // BGSProcedureGuardExecState
extern const void* const AutoRegisterCreator_vftable_51[]; // BGSProcedureGuardExecState
extern FixedString BGSTypedItem_TypeName_7;
extern Creator regBGSProcedureHeadtrackExecState;
void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureHeadtrackExecState();
extern const void* const AutoRegisterFactory_vftable_53[]; // BGSProcedureHeadtrackExecState
extern const void* const AutoRegisterCreator_vftable_52[]; // BGSProcedureHeadtrackExecState
extern FixedString BGSTypedItem_TypeName_19;
extern Creator regBGSProcedureHoldPositionExecState;
void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureHoldPositionExecState();
extern const void* const AutoRegisterFactory_vftable_54[]; // BGSProcedureHoldPositionExecState
extern const void* const AutoRegisterCreator_vftable_53[]; // BGSProcedureHoldPositionExecState
extern FixedString BGSTypedItem_BGSProcedureHoverExecState_IProcedureTreeExecState_TypeName;
extern Creator regBGSProcedureHoverExecState;
void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureHoverExecState();
extern const void* const AutoRegisterFactory_vftable_55[]; // BGSProcedureHoverExecState
extern const void* const AutoRegisterCreator_vftable_54[]; // BGSProcedureHoverExecState
extern FixedString BGSTypedItem_TypeName_20;
extern Creator regBGSProcedureKeepAnEyeOnExecState;
void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureKeepAnEyeOnExecState();
extern const void* const AutoRegisterFactory_vftable_56[]; // BGSProcedureKeepAnEyeOnExecState
extern const void* const AutoRegisterCreator_vftable_55[]; // BGSProcedureKeepAnEyeOnExecState
extern FixedString BGSTypedItem_TypeName_21;
extern Creator regBGSProcedureLockUnlockExecState;
void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureLockUnlockExecState();
extern const void* const AutoRegisterFactory_vftable_57[]; // BGSProcedureLockUnlockExecState
extern const void* const AutoRegisterCreator_vftable_56[]; // BGSProcedureLockUnlockExecState
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(FactoryMap<256>*, const FixedString&, Creator* const&);
extern FixedString BGSTypedItem_BGSProcedureOrbitExecState_IProcedureTreeExecState_TypeName;
extern Creator regBGSProcedureOrbitExecState;
void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureOrbitExecState();
extern const void* const AutoRegisterFactory_vftable_58[]; // BGSProcedureOrbitExecState
extern const void* const AutoRegisterCreator_vftable_57[]; // BGSProcedureOrbitExecState
extern FixedString BGSTypedItem_TypeName_22;
extern Creator regBGSProcedurePatrolExecState;
void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedurePatrolExecState();
extern const void* const AutoRegisterFactory_vftable_59[]; // BGSProcedurePatrolExecState
extern const void* const AutoRegisterCreator_vftable_58[]; // BGSProcedurePatrolExecState
extern FixedString BGSTypedItem_TypeName_8;
extern uint32_t S15_BGSPackageProcedureSDM;
extern Creator regBGSProcedurePlayIdleExecState;
void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedurePlayIdleExecState();
extern const void* const AutoRegisterFactory_vftable_60[]; // BGSProcedurePlayIdleExecState
extern const void* const AutoRegisterCreator_vftable_59[]; // BGSProcedurePlayIdleExecState
extern FixedString BGSTypedItem_TypeName_11;
extern Creator regBGSProcedureSandboxExecState;
void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureSandboxExecState();
extern const void* const AutoRegisterFactory_vftable_61[]; // BGSProcedureSandboxExecState
extern const void* const AutoRegisterCreator_vftable_60[]; // BGSProcedureSandboxExecState
extern FixedString BGSTypedItem_BGSProcedureSayExecState_IProcedureTreeExecState_TypeName;
extern Creator regBGSProcedureSayExecState;
void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureSayExecState();
extern const void* const AutoRegisterFactory_vftable_62[]; // BGSProcedureSayExecState
extern const void* const AutoRegisterCreator_vftable_61[]; // BGSProcedureSayExecState
extern FixedString BGSTypedItem_TypeName_23;
extern Creator regBGSProcedureSitSleepExecState;
void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureSitSleepExecState();
extern const void* const AutoRegisterFactory_vftable_63[]; // BGSProcedureSitSleepExecState
extern const void* const AutoRegisterCreator_vftable_62[]; // BGSProcedureSitSleepExecState
extern FixedString BGSTypedItem_TypeName_9;
extern Creator regBGSProcedureStayAwayExecState;
void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureStayAwayExecState();
extern const void* const AutoRegisterFactory_vftable_64[]; // BGSProcedureStayAwayExecState
extern const void* const AutoRegisterCreator_vftable_63[]; // BGSProcedureStayAwayExecState
extern FixedString BGSTypedItem_TypeName_10;
extern Creator regBGSProcedureTravelExecState;
void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureTravelExecState();
extern const void* const AutoRegisterFactory_vftable_65[]; // BGSProcedureTravelExecState
extern const void* const AutoRegisterCreator_vftable_64[]; // BGSProcedureTravelExecState
extern FixedString BGSTypedItem_TypeName_24;
extern Creator regBGSProcedureUseIdleMarkerExecState;
void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureUseIdleMarkerExecState();
extern const void* const AutoRegisterFactory_vftable_66[]; // BGSProcedureUseIdleMarkerExecState
extern const void* const AutoRegisterCreator_vftable_65[]; // BGSProcedureUseIdleMarkerExecState
extern FixedString BGSTypedItem_TypeName_25;
extern Creator regBGSProcedureUseMagicExecState;
void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureUseMagicExecState();
extern const void* const AutoRegisterFactory_vftable_67[]; // BGSProcedureUseMagicExecState
extern const void* const AutoRegisterCreator_vftable_66[]; // BGSProcedureUseMagicExecState
extern FixedString BGSTypedItem_TypeName_26;
extern Creator regBGSProcedureUseWeaponExecState;
void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureUseWeaponExecState();
extern const void* const AutoRegisterFactory_vftable_68[]; // BGSProcedureUseWeaponExecState
extern const void* const AutoRegisterCreator_vftable_67[]; // BGSProcedureUseWeaponExecState
extern FixedString BGSTypedItem_BGSProcedureWaitExecState_IProcedureTreeExecState_TypeName;
extern Creator regBGSProcedureWaitExecState;
void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureWaitExecState();
extern const void* const AutoRegisterFactory_vftable_69[]; // BGSProcedureWaitExecState
extern const void* const AutoRegisterCreator_vftable_68[]; // BGSProcedureWaitExecState
extern FixedString BGSTypedItem_TypeName_27;
extern Creator regBGSProcedureWanderExecState;
void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureWanderExecState();
extern const void* const AutoRegisterFactory_vftable_70[]; // BGSProcedureWanderExecState
extern const void* const AutoRegisterCreator_vftable_69[]; // BGSProcedureWanderExecState
extern FixedString BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName;
extern Creator regBGSProcedureRangeExecState;
void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureRangeExecState();
extern const void* const AutoRegisterFactory_vftable_71[]; // BGSProcedureRangeExecState
extern const void* const AutoRegisterCreator_vftable_70[]; // BGSProcedureRangeExecState

void BGSPackageProcedureSDM_InitSDM() {
    if (!bBGSPackagesAndProceduresInitialized) {
        SetName(BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName, "LocRef");
        if (!(S14_BGSPackageProcedureSDM & 0x1u)) {
            S14_BGSPackageProcedureSDM |= 0x1u;
            regBGSAIWorldLocationRefRadius.dispatch = AutoRegisterFactory_vftable_28;
            Creator* creator = &regBGSAIWorldLocationRefRadius;
            FactoryMap<16>* map = &BSTSingletonImplicit_QInstance_BGSAIWorldLocation()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt_BGSPackageProcedureSDM(map, map->entries, keyHash, BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName, creator, policy))
                BSTScatterTableBase_Rehash_BGSPackageProcedureSDM(map);
            regBGSAIWorldLocationRefRadius.dispatch = AutoRegisterCreator_vftable_27;
            atexit_atonexit(atexit_BGSPackageProcedureSDM_InitSDM_regBGSAIWorldLocationRefRadius);
        }
        SetName(BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName, "LocPt");
        if (!(S14_BGSPackageProcedureSDM & 0x2u)) {
            S14_BGSPackageProcedureSDM |= 0x2u;
            regBGSAIWorldLocationPointRadius.dispatch = AutoRegisterFactory_vftable_29;
            Creator* creator = &regBGSAIWorldLocationPointRadius;
            FactoryMap<16>* map = &BSTSingletonImplicit_QInstance_BGSAIWorldLocation()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt_BGSPackageProcedureSDM(map, map->entries, keyHash, BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName, creator, policy))
                BSTScatterTableBase_Rehash_BGSPackageProcedureSDM(map);
            regBGSAIWorldLocationPointRadius.dispatch = AutoRegisterCreator_vftable_28;
            atexit_atonexit(atexit_BGSPackageProcedureSDM_InitSDM_regBGSAIWorldLocationPointRadius);
        }
        SetName(BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_TypeName, "LocCell");
        if (!(S14_BGSPackageProcedureSDM & 0x4u)) {
            S14_BGSPackageProcedureSDM |= 0x4u;
            regBGSAIWorldLocationInteriorCell.dispatch = AutoRegisterFactory_vftable_30;
            Creator* creator = &regBGSAIWorldLocationInteriorCell;
            FactoryMap<16>* map = &BSTSingletonImplicit_QInstance_BGSAIWorldLocation()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_TypeName.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt_BGSPackageProcedureSDM(map, map->entries, keyHash, BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_TypeName, creator, policy))
                BSTScatterTableBase_Rehash_BGSPackageProcedureSDM(map);
            regBGSAIWorldLocationInteriorCell.dispatch = AutoRegisterCreator_vftable_29;
            atexit_atonexit(atexit_BGSPackageProcedureSDM_InitSDM_regBGSAIWorldLocationInteriorCell);
        }
        SetName(BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName, "Prim");
        if (!(S14_BGSPackageProcedureSDM & 0x8u)) {
            S14_BGSPackageProcedureSDM |= 0x8u;
            regBGSAIWorldLocationPrimitive.dispatch = AutoRegisterFactory_vftable_31;
            Creator* creator = &regBGSAIWorldLocationPrimitive;
            FactoryMap<16>* map = &BSTSingletonImplicit_QInstance_BGSAIWorldLocation()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt_BGSPackageProcedureSDM(map, map->entries, keyHash, BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName, creator, policy))
                BSTScatterTableBase_Rehash_BGSPackageProcedureSDM(map);
            regBGSAIWorldLocationPrimitive.dispatch = AutoRegisterCreator_vftable_30;
            atexit_atonexit(atexit_BGSPackageProcedureSDM_InitSDM_regBGSAIWorldLocationPrimitive);
        }
        BGSAIWorldLocationRefRadius_LocFactory = &regBGSAIWorldLocationRefRadius;
        BGSAIWorldLocationPointRadius_LocFactory = &regBGSAIWorldLocationPointRadius;
        BGSAIWorldLocationInteriorCell_LocFactory = &regBGSAIWorldLocationInteriorCell;
        BGSAIWorldLocationPrimitive_LocFactory = &regBGSAIWorldLocationPrimitive;
        RegisterPackageDataTopicFactory();
        SetName(BGSTypedItem_TypeName, "Procedure");
        if (!(S14_BGSPackageProcedureSDM & 0x10u)) {
            S14_BGSPackageProcedureSDM |= 0x10u;
            regBGSProcedureTreeProcedure.dispatch = AutoRegisterFactory_vftable_32;
            Creator* creator = &regBGSProcedureTreeProcedure;
            FactoryMap<32>* map = &BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM_2()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, BGSTypedItem_TypeName.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt_BGSPackageProcedureSDM_3(map, map->entries, keyHash, BGSTypedItem_TypeName, creator, policy))
                BSTScatterTableBase_Rehash_BGSPackageProcedureSDM_3(map);
            regBGSProcedureTreeProcedure.dispatch = AutoRegisterCreator_vftable_31;
            atexit_atonexit(atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureTreeProcedure);
        }
        SetName(BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName, "Sequence");
        if (!(S14_BGSPackageProcedureSDM & 0x20u)) {
            S14_BGSPackageProcedureSDM |= 0x20u;
            regBGSProcedureTreeSequence.dispatch = AutoRegisterFactory_vftable_33;
            Creator* creator = &regBGSProcedureTreeSequence;
            FactoryMap<32>* map = &BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM_2()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt_BGSPackageProcedureSDM_3(map, map->entries, keyHash, BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName, creator, policy))
                BSTScatterTableBase_Rehash_BGSPackageProcedureSDM_3(map);
            regBGSProcedureTreeSequence.dispatch = AutoRegisterCreator_vftable_32;
            atexit_atonexit(atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureTreeSequence);
        }
        SetName(BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName, "Stacked");
        if (!(S14_BGSPackageProcedureSDM & 0x40u)) {
            S14_BGSPackageProcedureSDM |= 0x40u;
            regBGSProcedureTreeStacked.dispatch = AutoRegisterFactory_vftable_34;
            Creator* creator = &regBGSProcedureTreeStacked;
            FactoryMap<32>* map = &BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM_2()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt_BGSPackageProcedureSDM_3(map, map->entries, keyHash, BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName, creator, policy))
                BSTScatterTableBase_Rehash_BGSPackageProcedureSDM_3(map);
            regBGSProcedureTreeStacked.dispatch = AutoRegisterCreator_vftable_33;
            atexit_atonexit(atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureTreeStacked);
        }
        SetName(BGSTypedItem_TypeName_4, "Simultaneous");
        if (!(S14_BGSPackageProcedureSDM & 0x80u)) {
            S14_BGSPackageProcedureSDM |= 0x80u;
            regBGSProcedureTreeSimultaneous.dispatch = AutoRegisterFactory_vftable_35;
            Creator* creator = &regBGSProcedureTreeSimultaneous;
            FactoryMap<32>* map = &BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM_2()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, BGSTypedItem_TypeName_4.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt_BGSPackageProcedureSDM_3(map, map->entries, keyHash, BGSTypedItem_TypeName_4, creator, policy))
                BSTScatterTableBase_Rehash_BGSPackageProcedureSDM_3(map);
            regBGSProcedureTreeSimultaneous.dispatch = AutoRegisterCreator_vftable_34;
            atexit_atonexit(atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureTreeSimultaneous);
        }
        SetName(BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName, "Random");
        if (!(S14_BGSPackageProcedureSDM & 0x100u)) {
            S14_BGSPackageProcedureSDM |= 0x100u;
            regBGSProcedureTreeRandom.dispatch = AutoRegisterFactory_vftable_36;
            Creator* creator = &regBGSProcedureTreeRandom;
            FactoryMap<32>* map = &BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM_2()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt_BGSPackageProcedureSDM_3(map, map->entries, keyHash, BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName, creator, policy))
                BSTScatterTableBase_Rehash_BGSPackageProcedureSDM_3(map);
            regBGSProcedureTreeRandom.dispatch = AutoRegisterCreator_vftable_35;
            atexit_atonexit(atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureTreeRandom);
        }
        RegisterProcedureAcquireFactory();
        RegisterProcedureActivateFactory();
        RegisterProcedureDialogueFactory();
        RegisterProcedureDialogueActivateFactory();
        RegisterProcedureDoneFactory();
        RegisterProcedureEatFactory();
        RegisterProcedureEscortFactory();
        RegisterProcedureFindFactory();
        RegisterProcedureFleeFactory();
        RegisterProcedureFlightGrabFactory();
        RegisterProcedureFollowFactory();
        RegisterProcedureFollowToFactory();
        RegisterProcedureForceGreetFactory();
        RegisterProcedureGuardFactory();
        RegisterProcedureGuardAreaFactory();
        RegisterProcedureHeadtrackFactory();
        RegisterProcedureHoldPositionFactory();
        RegisterProcedureHoverFactory();
        RegisterProcedureKeepAnEyeOnFactory();
        RegisterProcedureLockFactory();
        RegisterProcedureOrbitFactory();
        RegisterProcedurePatrolFactory();
        RegisterProcedurePlayIdleFactory();
        BGSProcedurePursue_InitSDM();
        RegisterProcedureSandboxFactory();
        RegisterProcedureSayFactory();
        RegisterProcedureSitFactory();
        RegisterProcedureSleepFactory();
        RegisterProcedureStayAwayFactory();
        RegisterProcedureTravelFactory();
        RegisterProcedureUnlockFactory();
        RegisterProcedureUseIdleMarkerFactory();
        RegisterProcedureUseMagicFactory();
        RegisterProcedureUseWeaponFactory();
        RegisterProcedureWanderFactory();
        RegisterProcedureWaitFactory();
        RegisterProcedureRangeFactory();
        SetName(BGSTypedItem_TypeName_2, "Sequence");
        if (!(S14_BGSPackageProcedureSDM & 0x200u)) {
            S14_BGSPackageProcedureSDM |= 0x200u;
            regBGSProcedureTreeSequenceExecState.dispatch = AutoRegisterFactory_vftable_37;
            Creator* creator = &regBGSProcedureTreeSequenceExecState;
            FactoryMap<256>* map = &BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, BGSTypedItem_TypeName_2.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt_BGSPackageProcedureSDM_2(map, map->entries, keyHash, BGSTypedItem_TypeName_2, creator, policy))
                BSTScatterTableBase_Rehash_BGSPackageProcedureSDM_2(map);
            regBGSProcedureTreeSequenceExecState.dispatch = AutoRegisterCreator_vftable_36;
            atexit_atonexit(atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureTreeSequenceExecState);
        }
        SetName(BGSTypedItem_TypeName_3, "Stacked");
        if (!(S14_BGSPackageProcedureSDM & 0x400u)) {
            S14_BGSPackageProcedureSDM |= 0x400u;
            regBGSProcedureTreeStackedExecState.dispatch = AutoRegisterFactory_vftable_38;
            Creator* creator = &regBGSProcedureTreeStackedExecState;
            FactoryMap<256>* map = &BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, BGSTypedItem_TypeName_3.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt_BGSPackageProcedureSDM_2(map, map->entries, keyHash, BGSTypedItem_TypeName_3, creator, policy))
                BSTScatterTableBase_Rehash_BGSPackageProcedureSDM_2(map);
            regBGSProcedureTreeStackedExecState.dispatch = AutoRegisterCreator_vftable_37;
            atexit_atonexit(atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureTreeStackedExecState);
        }
        SetName(BGSTypedItem_TypeName_5, "Simultaneous");
        if (!(S14_BGSPackageProcedureSDM & 0x800u)) {
            S14_BGSPackageProcedureSDM |= 0x800u;
            regBGSProcedureTreeSimultaneousExecState.dispatch = AutoRegisterFactory_vftable_39;
            Creator* creator = &regBGSProcedureTreeSimultaneousExecState;
            FactoryMap<256>* map = &BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, BGSTypedItem_TypeName_5.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt_BGSPackageProcedureSDM_2(map, map->entries, keyHash, BGSTypedItem_TypeName_5, creator, policy))
                BSTScatterTableBase_Rehash_BGSPackageProcedureSDM_2(map);
            regBGSProcedureTreeSimultaneousExecState.dispatch = AutoRegisterCreator_vftable_38;
            atexit_atonexit(atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureTreeSimultaneousExecState);
        }
        SetName(BGSTypedItem_TypeName_6, "Random");
        if (!(S14_BGSPackageProcedureSDM & 0x1000u)) {
            S14_BGSPackageProcedureSDM |= 0x1000u;
            regBGSProcedureTreeRandomExecState.dispatch = AutoRegisterFactory_vftable_40;
            Creator* creator = &regBGSProcedureTreeRandomExecState;
            FactoryMap<256>* map = &BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, BGSTypedItem_TypeName_6.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt_BGSPackageProcedureSDM_2(map, map->entries, keyHash, BGSTypedItem_TypeName_6, creator, policy))
                BSTScatterTableBase_Rehash_BGSPackageProcedureSDM_2(map);
            regBGSProcedureTreeRandomExecState.dispatch = AutoRegisterCreator_vftable_39;
            atexit_atonexit(atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureTreeRandomExecState);
        }
        SetName(BGSTypedItem_TypeName_12, "Acquire");
        if (!(S14_BGSPackageProcedureSDM & 0x2000u)) {
            S14_BGSPackageProcedureSDM |= 0x2000u;
            regBGSProcedureAcquireExecState.dispatch = AutoRegisterFactory_vftable_41;
            Creator* creator = &regBGSProcedureAcquireExecState;
            FactoryMap<256>* map = &BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, BGSTypedItem_TypeName_12.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt_BGSPackageProcedureSDM_2(map, map->entries, keyHash, BGSTypedItem_TypeName_12, creator, policy))
                BSTScatterTableBase_Rehash_BGSPackageProcedureSDM_2(map);
            regBGSProcedureAcquireExecState.dispatch = AutoRegisterCreator_vftable_40;
            atexit_atonexit(atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureAcquireExecState);
        }
        SetName(BGSTypedItem_TypeName_13, "Activate");
        if (!(S14_BGSPackageProcedureSDM & 0x4000u)) {
            S14_BGSPackageProcedureSDM |= 0x4000u;
            regBGSProcedureActivateExecState.dispatch = AutoRegisterFactory_vftable_42;
            Creator* creator = &regBGSProcedureActivateExecState;
            FactoryMap<256>* map = &BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, BGSTypedItem_TypeName_13.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt_BGSPackageProcedureSDM_2(map, map->entries, keyHash, BGSTypedItem_TypeName_13, creator, policy))
                BSTScatterTableBase_Rehash_BGSPackageProcedureSDM_2(map);
            regBGSProcedureActivateExecState.dispatch = AutoRegisterCreator_vftable_41;
            atexit_atonexit(atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureActivateExecState);
        }
        SetName(BGSTypedItem_TypeName_15, "DialogueActivate");
        if (!(S14_BGSPackageProcedureSDM & 0x8000u)) {
            S14_BGSPackageProcedureSDM |= 0x8000u;
            regBGSProcedureDialogueActivateExecState.dispatch = AutoRegisterFactory_vftable_43;
            Creator* creator = &regBGSProcedureDialogueActivateExecState;
            FactoryMap<256>* map = &BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, BGSTypedItem_TypeName_15.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt_BGSPackageProcedureSDM_2(map, map->entries, keyHash, BGSTypedItem_TypeName_15, creator, policy))
                BSTScatterTableBase_Rehash_BGSPackageProcedureSDM_2(map);
            regBGSProcedureDialogueActivateExecState.dispatch = AutoRegisterCreator_vftable_42;
            atexit_atonexit(atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureDialogueActivateExecState);
        }
        SetName(BGSTypedItem_TypeName_14, "Dialogue");
        if (!(S14_BGSPackageProcedureSDM & 0x10000u)) {
            S14_BGSPackageProcedureSDM |= 0x10000u;
            regBGSProcedureDialogueExecState.dispatch = AutoRegisterFactory_vftable_44;
            Creator* creator = &regBGSProcedureDialogueExecState;
            FactoryMap<256>* map = &BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, BGSTypedItem_TypeName_14.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt_BGSPackageProcedureSDM_2(map, map->entries, keyHash, BGSTypedItem_TypeName_14, creator, policy))
                BSTScatterTableBase_Rehash_BGSPackageProcedureSDM_2(map);
            regBGSProcedureDialogueExecState.dispatch = AutoRegisterCreator_vftable_43;
            atexit_atonexit(atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureDialogueExecState);
        }
        SetName(BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName, "Done");
        if (!(S14_BGSPackageProcedureSDM & 0x20000u)) {
            S14_BGSPackageProcedureSDM |= 0x20000u;
            regBGSProcedureDoneExecState.dispatch = AutoRegisterFactory_vftable_45;
            Creator* creator = &regBGSProcedureDoneExecState;
            FactoryMap<256>* map = &BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt_BGSPackageProcedureSDM_2(map, map->entries, keyHash, BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName, creator, policy))
                BSTScatterTableBase_Rehash_BGSPackageProcedureSDM_2(map);
            regBGSProcedureDoneExecState.dispatch = AutoRegisterCreator_vftable_44;
            atexit_atonexit(atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureDoneExecState);
        }
        SetName(BGSTypedItem_BGSProcedureEatExecState_IProcedureTreeExecState_TypeName, "Eat");
        if (!(S14_BGSPackageProcedureSDM & 0x40000u)) {
            S14_BGSPackageProcedureSDM |= 0x40000u;
            regBGSProcedureEatExecState.dispatch = AutoRegisterFactory_vftable_46;
            Creator* creator = &regBGSProcedureEatExecState;
            FactoryMap<256>* map = &BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, BGSTypedItem_BGSProcedureEatExecState_IProcedureTreeExecState_TypeName.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt_BGSPackageProcedureSDM_2(map, map->entries, keyHash, BGSTypedItem_BGSProcedureEatExecState_IProcedureTreeExecState_TypeName, creator, policy))
                BSTScatterTableBase_Rehash_BGSPackageProcedureSDM_2(map);
            regBGSProcedureEatExecState.dispatch = AutoRegisterCreator_vftable_45;
            atexit_atonexit(atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureEatExecState);
        }
        SetName(BGSTypedItem_TypeName_16, "Escort");
        if (!(S14_BGSPackageProcedureSDM & 0x80000u)) {
            S14_BGSPackageProcedureSDM |= 0x80000u;
            regBGSProcedureEscortExecState.dispatch = AutoRegisterFactory_vftable_47;
            Creator* creator = &regBGSProcedureEscortExecState;
            FactoryMap<256>* map = &BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, BGSTypedItem_TypeName_16.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt_BGSPackageProcedureSDM_2(map, map->entries, keyHash, BGSTypedItem_TypeName_16, creator, policy))
                BSTScatterTableBase_Rehash_BGSPackageProcedureSDM_2(map);
            regBGSProcedureEscortExecState.dispatch = AutoRegisterCreator_vftable_46;
            atexit_atonexit(atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureEscortExecState);
        }
        SetName(BGSTypedItem_BGSProcedureFindExecState_IProcedureTreeExecState_TypeName, "Find");
        if (!(S14_BGSPackageProcedureSDM & 0x100000u)) {
            S14_BGSPackageProcedureSDM |= 0x100000u;
            regBGSProcedureFindExecState.dispatch = AutoRegisterFactory_vftable_48;
            Creator* creator = &regBGSProcedureFindExecState;
            FactoryMap<256>* map = &BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, BGSTypedItem_BGSProcedureFindExecState_IProcedureTreeExecState_TypeName.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt_BGSPackageProcedureSDM_2(map, map->entries, keyHash, BGSTypedItem_BGSProcedureFindExecState_IProcedureTreeExecState_TypeName, creator, policy))
                BSTScatterTableBase_Rehash_BGSPackageProcedureSDM_2(map);
            regBGSProcedureFindExecState.dispatch = AutoRegisterCreator_vftable_47;
            atexit_atonexit(atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureFindExecState);
        }
        SetName(BGSTypedItem_BGSProcedureFleeExecState_IProcedureTreeExecState_TypeName, "Flee");
        if (!(S14_BGSPackageProcedureSDM & 0x200000u)) {
            S14_BGSPackageProcedureSDM |= 0x200000u;
            regBGSProcedureFleeExecState.dispatch = AutoRegisterFactory_vftable_49;
            Creator* creator = &regBGSProcedureFleeExecState;
            FactoryMap<256>* map = &BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, BGSTypedItem_BGSProcedureFleeExecState_IProcedureTreeExecState_TypeName.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt_BGSPackageProcedureSDM_2(map, map->entries, keyHash, BGSTypedItem_BGSProcedureFleeExecState_IProcedureTreeExecState_TypeName, creator, policy))
                BSTScatterTableBase_Rehash_BGSPackageProcedureSDM_2(map);
            regBGSProcedureFleeExecState.dispatch = AutoRegisterCreator_vftable_48;
            atexit_atonexit(atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureFleeExecState);
        }
        SetName(BGSTypedItem_TypeName_17, "FlightGrab");
        if (!(S14_BGSPackageProcedureSDM & 0x400000u)) {
            S14_BGSPackageProcedureSDM |= 0x400000u;
            regBGSProcedureFlightGrabExecState.dispatch = AutoRegisterFactory_vftable_50;
            Creator* creator = &regBGSProcedureFlightGrabExecState;
            FactoryMap<256>* map = &BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, BGSTypedItem_TypeName_17.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt_BGSPackageProcedureSDM_2(map, map->entries, keyHash, BGSTypedItem_TypeName_17, creator, policy))
                BSTScatterTableBase_Rehash_BGSPackageProcedureSDM_2(map);
            regBGSProcedureFlightGrabExecState.dispatch = AutoRegisterCreator_vftable_49;
            atexit_atonexit(atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureFlightGrabExecState);
        }
        SetName(BGSTypedItem_TypeName_18, "Follow");
        if (!(S14_BGSPackageProcedureSDM & 0x800000u)) {
            S14_BGSPackageProcedureSDM |= 0x800000u;
            regBGSProcedureFollowExecState.dispatch = AutoRegisterFactory_vftable_51;
            Creator* creator = &regBGSProcedureFollowExecState;
            FactoryMap<256>* map = &BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, BGSTypedItem_TypeName_18.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt_BGSPackageProcedureSDM_2(map, map->entries, keyHash, BGSTypedItem_TypeName_18, creator, policy))
                BSTScatterTableBase_Rehash_BGSPackageProcedureSDM_2(map);
            regBGSProcedureFollowExecState.dispatch = AutoRegisterCreator_vftable_50;
            atexit_atonexit(atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureFollowExecState);
        }
        SetName(BGSTypedItem_BGSProcedureGuardExecState_IProcedureTreeExecState_TypeName, "Guard");
        if (!(S14_BGSPackageProcedureSDM & 0x1000000u)) {
            S14_BGSPackageProcedureSDM |= 0x1000000u;
            regBGSProcedureGuardExecState.dispatch = AutoRegisterFactory_vftable_52;
            Creator* creator = &regBGSProcedureGuardExecState;
            FactoryMap<256>* map = &BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, BGSTypedItem_BGSProcedureGuardExecState_IProcedureTreeExecState_TypeName.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt_BGSPackageProcedureSDM_2(map, map->entries, keyHash, BGSTypedItem_BGSProcedureGuardExecState_IProcedureTreeExecState_TypeName, creator, policy))
                BSTScatterTableBase_Rehash_BGSPackageProcedureSDM_2(map);
            regBGSProcedureGuardExecState.dispatch = AutoRegisterCreator_vftable_51;
            atexit_atonexit(atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureGuardExecState);
        }
        SetName(BGSTypedItem_TypeName_7, "Headtrack");
        if (!(S14_BGSPackageProcedureSDM & 0x2000000u)) {
            S14_BGSPackageProcedureSDM |= 0x2000000u;
            regBGSProcedureHeadtrackExecState.dispatch = AutoRegisterFactory_vftable_53;
            Creator* creator = &regBGSProcedureHeadtrackExecState;
            FactoryMap<256>* map = &BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, BGSTypedItem_TypeName_7.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt_BGSPackageProcedureSDM_2(map, map->entries, keyHash, BGSTypedItem_TypeName_7, creator, policy))
                BSTScatterTableBase_Rehash_BGSPackageProcedureSDM_2(map);
            regBGSProcedureHeadtrackExecState.dispatch = AutoRegisterCreator_vftable_52;
            atexit_atonexit(atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureHeadtrackExecState);
        }
        SetName(BGSTypedItem_TypeName_19, "HoldPosition");
        if (!(S14_BGSPackageProcedureSDM & 0x4000000u)) {
            S14_BGSPackageProcedureSDM |= 0x4000000u;
            regBGSProcedureHoldPositionExecState.dispatch = AutoRegisterFactory_vftable_54;
            Creator* creator = &regBGSProcedureHoldPositionExecState;
            FactoryMap<256>* map = &BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, BGSTypedItem_TypeName_19.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt_BGSPackageProcedureSDM_2(map, map->entries, keyHash, BGSTypedItem_TypeName_19, creator, policy))
                BSTScatterTableBase_Rehash_BGSPackageProcedureSDM_2(map);
            regBGSProcedureHoldPositionExecState.dispatch = AutoRegisterCreator_vftable_53;
            atexit_atonexit(atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureHoldPositionExecState);
        }
        SetName(BGSTypedItem_BGSProcedureHoverExecState_IProcedureTreeExecState_TypeName, "Hover");
        if (!(S14_BGSPackageProcedureSDM & 0x8000000u)) {
            S14_BGSPackageProcedureSDM |= 0x8000000u;
            regBGSProcedureHoverExecState.dispatch = AutoRegisterFactory_vftable_55;
            Creator* creator = &regBGSProcedureHoverExecState;
            FactoryMap<256>* map = &BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, BGSTypedItem_BGSProcedureHoverExecState_IProcedureTreeExecState_TypeName.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt_BGSPackageProcedureSDM_2(map, map->entries, keyHash, BGSTypedItem_BGSProcedureHoverExecState_IProcedureTreeExecState_TypeName, creator, policy))
                BSTScatterTableBase_Rehash_BGSPackageProcedureSDM_2(map);
            regBGSProcedureHoverExecState.dispatch = AutoRegisterCreator_vftable_54;
            atexit_atonexit(atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureHoverExecState);
        }
        SetName(BGSTypedItem_TypeName_20, "KeepAnEyeOn");
        if (!(S14_BGSPackageProcedureSDM & 0x10000000u)) {
            S14_BGSPackageProcedureSDM |= 0x10000000u;
            regBGSProcedureKeepAnEyeOnExecState.dispatch = AutoRegisterFactory_vftable_56;
            Creator* creator = &regBGSProcedureKeepAnEyeOnExecState;
            FactoryMap<256>* map = &BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()->factories;
            uint32_t hash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, BGSTypedItem_TypeName_20.text, 0);
            const uint32_t keyHash = hash;
            KeyPolicy policy;
            while (!BSTScatterTableKernel_SetAt_BGSPackageProcedureSDM_2(map, map->entries, keyHash, BGSTypedItem_TypeName_20, creator, policy))
                BSTScatterTableBase_Rehash_BGSPackageProcedureSDM_2(map);
            regBGSProcedureKeepAnEyeOnExecState.dispatch = AutoRegisterCreator_vftable_55;
            atexit_atonexit(atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureKeepAnEyeOnExecState);
        }
        SetName(BGSTypedItem_TypeName_21, "LockUnlock");
        if (!(S14_BGSPackageProcedureSDM & 0x20000000u)) {
            S14_BGSPackageProcedureSDM |= 0x20000000u;
            regBGSProcedureLockUnlockExecState.dispatch = AutoRegisterFactory_vftable_57;
            Creator* creator = &regBGSProcedureLockUnlockExecState;
            BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(&BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()->factories, BGSTypedItem_TypeName_21, creator);
            regBGSProcedureLockUnlockExecState.dispatch = AutoRegisterCreator_vftable_56;
            atexit_atonexit(atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureLockUnlockExecState);
        }
        SetName(BGSTypedItem_BGSProcedureOrbitExecState_IProcedureTreeExecState_TypeName, "Orbit");
        if (!(S14_BGSPackageProcedureSDM & 0x40000000u)) {
            S14_BGSPackageProcedureSDM |= 0x40000000u;
            regBGSProcedureOrbitExecState.dispatch = AutoRegisterFactory_vftable_58;
            Creator* creator = &regBGSProcedureOrbitExecState;
            BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(&BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()->factories, BGSTypedItem_BGSProcedureOrbitExecState_IProcedureTreeExecState_TypeName, creator);
            regBGSProcedureOrbitExecState.dispatch = AutoRegisterCreator_vftable_57;
            atexit_atonexit(atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureOrbitExecState);
        }
        SetName(BGSTypedItem_TypeName_22, "Patrol");
        if (!(S14_BGSPackageProcedureSDM & 0x80000000u)) {
            S14_BGSPackageProcedureSDM |= 0x80000000u;
            regBGSProcedurePatrolExecState.dispatch = AutoRegisterFactory_vftable_59;
            Creator* creator = &regBGSProcedurePatrolExecState;
            BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(&BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()->factories, BGSTypedItem_TypeName_22, creator);
            regBGSProcedurePatrolExecState.dispatch = AutoRegisterCreator_vftable_58;
            atexit_atonexit(atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedurePatrolExecState);
        }
        SetName(BGSTypedItem_TypeName_8, "PlayIdle");
        if (!(S15_BGSPackageProcedureSDM & 0x1u)) {
            S15_BGSPackageProcedureSDM |= 0x1u;
            regBGSProcedurePlayIdleExecState.dispatch = AutoRegisterFactory_vftable_60;
            Creator* creator = &regBGSProcedurePlayIdleExecState;
            BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(&BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()->factories, BGSTypedItem_TypeName_8, creator);
            regBGSProcedurePlayIdleExecState.dispatch = AutoRegisterCreator_vftable_59;
            atexit_atonexit(atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedurePlayIdleExecState);
        }
        SetName(BGSTypedItem_TypeName_11, "Sandbox");
        if (!(S15_BGSPackageProcedureSDM & 0x2u)) {
            S15_BGSPackageProcedureSDM |= 0x2u;
            regBGSProcedureSandboxExecState.dispatch = AutoRegisterFactory_vftable_61;
            Creator* creator = &regBGSProcedureSandboxExecState;
            BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(&BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()->factories, BGSTypedItem_TypeName_11, creator);
            regBGSProcedureSandboxExecState.dispatch = AutoRegisterCreator_vftable_60;
            atexit_atonexit(atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureSandboxExecState);
        }
        SetName(BGSTypedItem_BGSProcedureSayExecState_IProcedureTreeExecState_TypeName, "Say");
        if (!(S15_BGSPackageProcedureSDM & 0x4u)) {
            S15_BGSPackageProcedureSDM |= 0x4u;
            regBGSProcedureSayExecState.dispatch = AutoRegisterFactory_vftable_62;
            Creator* creator = &regBGSProcedureSayExecState;
            BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(&BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()->factories, BGSTypedItem_BGSProcedureSayExecState_IProcedureTreeExecState_TypeName, creator);
            regBGSProcedureSayExecState.dispatch = AutoRegisterCreator_vftable_61;
            atexit_atonexit(atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureSayExecState);
        }
        SetName(BGSTypedItem_TypeName_23, "SitSleep");
        if (!(S15_BGSPackageProcedureSDM & 0x8u)) {
            S15_BGSPackageProcedureSDM |= 0x8u;
            regBGSProcedureSitSleepExecState.dispatch = AutoRegisterFactory_vftable_63;
            Creator* creator = &regBGSProcedureSitSleepExecState;
            BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(&BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()->factories, BGSTypedItem_TypeName_23, creator);
            regBGSProcedureSitSleepExecState.dispatch = AutoRegisterCreator_vftable_62;
            atexit_atonexit(atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureSitSleepExecState);
        }
        SetName(BGSTypedItem_TypeName_9, "StayAway");
        if (!(S15_BGSPackageProcedureSDM & 0x10u)) {
            S15_BGSPackageProcedureSDM |= 0x10u;
            regBGSProcedureStayAwayExecState.dispatch = AutoRegisterFactory_vftable_64;
            Creator* creator = &regBGSProcedureStayAwayExecState;
            BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(&BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()->factories, BGSTypedItem_TypeName_9, creator);
            regBGSProcedureStayAwayExecState.dispatch = AutoRegisterCreator_vftable_63;
            atexit_atonexit(atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureStayAwayExecState);
        }
        SetName(BGSTypedItem_TypeName_10, "Travel");
        if (!(S15_BGSPackageProcedureSDM & 0x20u)) {
            S15_BGSPackageProcedureSDM |= 0x20u;
            regBGSProcedureTravelExecState.dispatch = AutoRegisterFactory_vftable_65;
            Creator* creator = &regBGSProcedureTravelExecState;
            BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(&BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()->factories, BGSTypedItem_TypeName_10, creator);
            regBGSProcedureTravelExecState.dispatch = AutoRegisterCreator_vftable_64;
            atexit_atonexit(atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureTravelExecState);
        }
        SetName(BGSTypedItem_TypeName_24, "UseIdleMarker");
        if (!(S15_BGSPackageProcedureSDM & 0x40u)) {
            S15_BGSPackageProcedureSDM |= 0x40u;
            regBGSProcedureUseIdleMarkerExecState.dispatch = AutoRegisterFactory_vftable_66;
            Creator* creator = &regBGSProcedureUseIdleMarkerExecState;
            BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(&BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()->factories, BGSTypedItem_TypeName_24, creator);
            regBGSProcedureUseIdleMarkerExecState.dispatch = AutoRegisterCreator_vftable_65;
            atexit_atonexit(atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureUseIdleMarkerExecState);
        }
        SetName(BGSTypedItem_TypeName_25, "UseMagic");
        if (!(S15_BGSPackageProcedureSDM & 0x80u)) {
            S15_BGSPackageProcedureSDM |= 0x80u;
            regBGSProcedureUseMagicExecState.dispatch = AutoRegisterFactory_vftable_67;
            Creator* creator = &regBGSProcedureUseMagicExecState;
            BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(&BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()->factories, BGSTypedItem_TypeName_25, creator);
            regBGSProcedureUseMagicExecState.dispatch = AutoRegisterCreator_vftable_66;
            atexit_atonexit(atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureUseMagicExecState);
        }
        SetName(BGSTypedItem_TypeName_26, "UseWeapon");
        if (!(S15_BGSPackageProcedureSDM & 0x100u)) {
            S15_BGSPackageProcedureSDM |= 0x100u;
            regBGSProcedureUseWeaponExecState.dispatch = AutoRegisterFactory_vftable_68;
            Creator* creator = &regBGSProcedureUseWeaponExecState;
            BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(&BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()->factories, BGSTypedItem_TypeName_26, creator);
            regBGSProcedureUseWeaponExecState.dispatch = AutoRegisterCreator_vftable_67;
            atexit_atonexit(atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureUseWeaponExecState);
        }
        SetName(BGSTypedItem_BGSProcedureWaitExecState_IProcedureTreeExecState_TypeName, "Wait");
        if (!(S15_BGSPackageProcedureSDM & 0x200u)) {
            S15_BGSPackageProcedureSDM |= 0x200u;
            regBGSProcedureWaitExecState.dispatch = AutoRegisterFactory_vftable_69;
            Creator* creator = &regBGSProcedureWaitExecState;
            BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(&BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()->factories, BGSTypedItem_BGSProcedureWaitExecState_IProcedureTreeExecState_TypeName, creator);
            regBGSProcedureWaitExecState.dispatch = AutoRegisterCreator_vftable_68;
            atexit_atonexit(atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureWaitExecState);
        }
        SetName(BGSTypedItem_TypeName_27, "Wander");
        if (!(S15_BGSPackageProcedureSDM & 0x400u)) {
            S15_BGSPackageProcedureSDM |= 0x400u;
            regBGSProcedureWanderExecState.dispatch = AutoRegisterFactory_vftable_70;
            Creator* creator = &regBGSProcedureWanderExecState;
            BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(&BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()->factories, BGSTypedItem_TypeName_27, creator);
            regBGSProcedureWanderExecState.dispatch = AutoRegisterCreator_vftable_69;
            atexit_atonexit(atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureWanderExecState);
        }
        SetName(BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName, "Range");
        if (!(S15_BGSPackageProcedureSDM & 0x800u)) {
            S15_BGSPackageProcedureSDM |= 0x800u;
            regBGSProcedureRangeExecState.dispatch = AutoRegisterFactory_vftable_71;
            Creator* creator = &regBGSProcedureRangeExecState;
            BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(&BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()->factories, BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName, creator);
            regBGSProcedureRangeExecState.dispatch = AutoRegisterCreator_vftable_70;
            atexit_atonexit(atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureRangeExecState);
        }
        bBGSPackagesAndProceduresInitialized = true;
    }
}
}   // namespace ns_BGSPackageProcedureSDM_InitSDM

// @f4 0x1406b54b0
namespace ns_BGSPackageProcedureSDM_KillSDM {
extern uint8_t bBGSPackagesAndProceduresInitialized;

void BGSPackageProcedureSDM_KillSDM()
{
    bBGSPackagesAndProceduresInitialized = 0;
}
}   // namespace ns_BGSPackageProcedureSDM_KillSDM

// @f4 0x1406b54c0
namespace ns_lambda_132ad914_ctor {
void* lambda_132ad914_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace ns_lambda_132ad914_ctor

// @f4 0x1406b54d0
namespace ns_lambda_132ad914_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_132ad914_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_lambda_132ad914_operator_call

// @f4 0x1406b5500
namespace ns_lambda_180ca4f8_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_180ca4f8_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_lambda_180ca4f8_operator_call

// @f4 0x1406b5530
namespace ns_lambda_0e0dce73_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_0e0dce73_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(&BSTSingletonSDMBase_pinstanceS_2->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_0e0dce73_operator_call

// @f4 0x1406b55b0
namespace ns_lambda_84f669c3_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_84f669c3_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(&BSTSingletonSDMBase_pinstanceS->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_84f669c3_operator_call

// @f4 0x1406b5660
namespace ns_lambda_862526aa_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_862526aa_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_862526aa_operator_call

// @f4 0x1406b5680
namespace ns_lambda_862526aa_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_862526aa_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, item);
    return true;
}
}   // namespace ns_lambda_862526aa_helper_func_cdecl

// @f4 0x1406b56d0
namespace ns_lambda_cc5fa404_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(DispatchSink* sink, Record* record);

bool lambda_cc5fa404_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_lambda_cc5fa404_operator_call

// @f4 0x1406b5720
namespace ns_lambda_cc5fa404_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_cc5fa404_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_cc5fa404_helper_func_cdecl

// @f4 0x1406b57a0
namespace ns_lambda_d1c87def_operator_call {
class TESForm;
class FormEntryArray;

struct FormEntry {
    TESForm* form;
};

struct FormTypeCollector {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormEntryArray* output, const FormEntry* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType(FormTypeCollector* collector, const FormEntry& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace ns_lambda_d1c87def_operator_call

// @f4 0x1406b57e0
namespace ns_lambda_b823099a_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int lambda_b823099a_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_lambda_b823099a_operator_call

// @f4 0x1406b5820
namespace ns_lambda_ed48c094_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_ed48c094_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, slot);
    return 1;
}
}   // namespace ns_lambda_ed48c094_operator_call

// @f4 0x1406b5880
namespace ns_BSTScatterTableKernel_GetAt_BGSPackageProcedureSDM {
// Hash lookup: walks one bucket chain of 24-byte entries and hands back the
// value of the entry whose key matches.
// src: reasoned name (hash bucket lookup)

struct HashEntry {
    void* key;        // 0x00
    void* value;      // 0x08
    HashEntry* next;  // 0x10
};

struct HashTable {
    uint32_t unk00;       // 0x00
    uint32_t bucketCount; // 0x04
    uint32_t unk08;       // 0x08
    uint32_t unk0c;       // 0x0c
    HashEntry* end;       // 0x10
};

bool BSTScatterTableKernel_GetAt_BGSPackageProcedureSDM(HashTable* table, HashEntry* buckets, uint32_t hash, void** key, void** out)
{
    HashEntry* found = 0;
    if (buckets != 0) {
        HashEntry* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            void* wanted = *key;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok)
        *out = found->value;
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSPackageProcedureSDM

// @f4 0x1406b58f0
namespace ns_BSTScatterTableBase_KillTable_void_BSFixedString_IBSTCreator_IProcedureTreeExecState_bool {
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,
//     IBSTCreator<IProcedureTreeExecState> const *, ...>, 256>::KillTable
// src: PDB 1.10.155

// BSFixedString holds a reference-counted string pointer. // src: PDB 1.10.155
struct KillTableFixedString
{
    const char *data;
};

// BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedureTreeExecState> const *,
//     BSTScatterTableDefaultKVStorage> // src: PDB 1.10.155
struct KillTableEntry
{
    KillTableFixedString Key; // +0
    const void *Value;        // +8
    KillTableEntry *pNext;    // +0x10
};

// The scatter table base for this instantiation. // src: PDB 1.10.155
struct KillTableScatterTable
{
    char pad_0;
    unsigned int uiSize;     // +4
    unsigned int uiFree;     // +8
    unsigned int uiLastFree; // +0xC
    char pad_10[0x1808];
    KillTableEntry *pTable;  // +0x1818
};

typedef void (__fastcall *KillTableFunctor)(const KillTableFixedString *key, const void *const *value);

void __fastcall BSFixedString_dtor(KillTableFixedString *str); // BSFixedString::~BSFixedString // src: PDB 1.10.155

void __fastcall BSTScatterTableBase_KillTable_void_BSFixedString_IBSTCreator_IProcedureTreeExecState_bool(KillTableScatterTable *table, KillTableFunctor functor, bool abFreeMemory)
{
    KillTableEntry *pTable = table->pTable;
    if (pTable != nullptr)
    {
        unsigned int i = table->uiSize;
        for (; i != 0; ++pTable)
        {
            --i;
            if (pTable->pNext != nullptr)
            {
                functor(&pTable->Key, &pTable->Value);
                pTable->pNext = nullptr;
                BSFixedString_dtor(&pTable->Key);
            }
        }
        if (abFreeMemory)
        {
            table->uiSize = 0;
            table->pTable = nullptr;
        }
    }
    else
    {
        table->uiSize = 0;
    }
    unsigned int uiSize = table->uiSize;
    table->uiFree = uiSize;
    table->uiLastFree = uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_BSFixedString_IBSTCreator_IProcedureTreeExecState_bool

// @f4 0x1406b5990
namespace ns_BSTScatterTableBase_KillTable_void_BSFixedString_IBSTCreator_IProcedureTreeItem_bool {
// BSTScatterTableBase_KillTable_void_BSFixedString_IBSTCreator_IProcedureTreeItem_bool: empties a scatter table keyed by fixed strings that keeps its entries in a fixed block inside the
// table: hands each entry in use (its key and value) to the callback, marks it free and destroys its key; when asked,
// also lets go of the entry block. Every slot is free afterwards. The table is a private stand-in of BSTScatterTable
// (field names after CommonLibF4 BSTHashMap.h); BSFixedString's destructor is bound by name.

class BSFixedString
{
public:
    ~BSFixedString();

    uint8_t unknown000[0x8];
};

class ScatterTable
{
public:
    struct Pair
    {
        BSFixedString key;
        void* value;
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    typedef void (*EntryCallback)(BSFixedString* key, void** value);

    void BSTScatterTableBase_KillTable_void_BSFixedString_IBSTCreator_IProcedureTreeItem_bool(EntryCallback callback, bool release);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    unsigned char unknown010[0x308];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_KillTable_void_BSFixedString_IBSTCreator_IProcedureTreeItem_bool(EntryCallback callback, bool release)
{
    if (entries)
    {
        Entry* entry = entries;
        uint32_t count = capacity;
        while (count--)
        {
            if (entry->next)
            {
                callback(&entry->pair.key, &entry->pair.value);
                entry->next = 0;
                entry->pair.~Pair();
            }
            ++entry;
        }
        if (release)
        {
            capacity = 0;
            entries = 0;
        }
    }
    else
    {
        capacity = 0;
    }
    freeCount = capacity;
    freeIndex = capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_BSFixedString_IBSTCreator_IProcedureTreeItem_bool

// @f4 0x1406b5a30
namespace ns_BSTScatterTableKernel_SetAt_BGSPackageProcedureSDM {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry* m_next;     // 10

	ScatterEntry(const BSFixedString& a_key, void* const& a_value, ScatterEntry* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_BGSPackageProcedureSDM(ScatterEntry* a_entry, ScatterEntry* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry* m_eolPtr;   // 10

	ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSPackageProcedureSDM(ScatterEntry* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry* Find(ScatterEntry* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_BGSPackageProcedureSDM(ScatterEntry* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable::BSTScatterTableKernel_SetAt_BGSPackageProcedureSDM(ScatterEntry* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSPackageProcedureSDM(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_BGSPackageProcedureSDM(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_BGSPackageProcedureSDM(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSPackageProcedureSDM

// @f4 0x1406b5ba0
namespace ns_BSTScatterTableKernel_SetAt_BGSPackageProcedureSDM_2 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry* m_next;     // 10

	ScatterEntry(const BSFixedString& a_key, void* const& a_value, ScatterEntry* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_BGSPackageProcedureSDM_2(ScatterEntry* a_entry, ScatterEntry* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry* m_eolPtr;   // 10

	ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSPackageProcedureSDM_2(ScatterEntry* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry* Find(ScatterEntry* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_BGSPackageProcedureSDM_2(ScatterEntry* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable::BSTScatterTableKernel_SetAt_BGSPackageProcedureSDM_2(ScatterEntry* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSPackageProcedureSDM_2(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_BGSPackageProcedureSDM_2(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_BGSPackageProcedureSDM_2(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSPackageProcedureSDM_2

// @f4 0x1406b5d10
namespace ns_BSTScatterTableKernel_SetAt_BGSPackageProcedureSDM_3 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry* m_next;     // 10

	ScatterEntry(const BSFixedString& a_key, void* const& a_value, ScatterEntry* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_BGSPackageProcedureSDM_3(ScatterEntry* a_entry, ScatterEntry* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry* m_eolPtr;   // 10

	ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSPackageProcedureSDM_3(ScatterEntry* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry* Find(ScatterEntry* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_BGSPackageProcedureSDM_3(ScatterEntry* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable::BSTScatterTableKernel_SetAt_BGSPackageProcedureSDM_3(ScatterEntry* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSPackageProcedureSDM_3(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_BGSPackageProcedureSDM_3(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_BGSPackageProcedureSDM_3(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSPackageProcedureSDM_3

// @f4 0x1406b5e80
namespace ns_BSTScatterTableBase_SetAtImpl_BGSPackageProcedureSDM {
// BSCRC32::GenerateCRC // src: PDB 1.10.155
extern "C" void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int* outCRC, const char* str, unsigned int seed);

// BSTScatterTableKernel<...>::SetAt<NoOpPreviousValueFunctor> // src: PDB 1.10.155
extern "C" bool BSTScatterTableKernel_SetAt_BGSPackageProcedureSDM(void* self, void* pTable, unsigned int hash,
                              const void* key, const void* value, void* previousValue);

// BSTScatterTableBase<...>::Rehash // src: PDB 1.10.155
extern "C" void BSTScatterTableBase_Rehash_BGSPackageProcedureSDM(void* self);

struct BSFixedString {
    const char* pData;
};

struct ScatterTableBase {
    char pad[0x198];
    void* pTable;
};

// BSTScatterTableBase<...>::SetAtImpl<NoOpPreviousValueFunctor> // src: PDB 1.10.155
bool BSTScatterTableBase_SetAtImpl_BGSPackageProcedureSDM(ScatterTableBase* self, const BSFixedString* aKey,
                   const void* aValue, void* arPreviousValue)
{
    unsigned int crc;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&crc, aKey->pData, 0);
    unsigned int hash = crc;

    bool result;
    for (result = BSTScatterTableKernel_SetAt_BGSPackageProcedureSDM(self, self->pTable, hash, aKey, aValue, arPreviousValue);
         !result;
         result = BSTScatterTableKernel_SetAt_BGSPackageProcedureSDM(self, self->pTable, hash, aKey, aValue, arPreviousValue))
    {
        BSTScatterTableBase_Rehash_BGSPackageProcedureSDM(self);
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSPackageProcedureSDM

// @f4 0x1406b5f20
namespace ns_BSTScatterTableBase_SetAtImpl_BGSPackageProcedureSDM_2 {
extern "C" {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int* outSlot, void*, unsigned int);
unsigned char BSTScatterTableKernel_SetAt_BGSPackageProcedureSDM_2(void* self, void* list, unsigned int index, void* item, void* arg5, void* arg6);
void BSTScatterTableBase_Rehash_BGSPackageProcedureSDM_2(void* self);
}

struct EntryOwner
{
    char pad_0[0x1818];
    void* entryList_1818;
};

// src: reasoned name
unsigned char ResolveEntryAndInvoke(EntryOwner* self, void** item, void* arg3, void* arg4)
{
    unsigned int slot;
    unsigned int index;
    unsigned char result;

    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&slot, *item, 0);
    index = slot;
    result = BSTScatterTableKernel_SetAt_BGSPackageProcedureSDM_2(self, self->entryList_1818, index, item, arg3, arg4);
    while (result == 0)
    {
        BSTScatterTableBase_Rehash_BGSPackageProcedureSDM_2(self);
        result = BSTScatterTableKernel_SetAt_BGSPackageProcedureSDM_2(self, self->entryList_1818, index, item, arg3, arg4);
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSPackageProcedureSDM_2

// @f4 0x1406b5fc0
namespace ns_BSTScatterTableBase_SetAtImpl_BGSPackageProcedureSDM_3 {
extern "C" {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int* outSlot, void*, unsigned int);
unsigned char BSTScatterTableKernel_SetAt_BGSPackageProcedureSDM_3(void* self, void* list, unsigned int index, void* item, void* arg5, void* arg6);
void BSTScatterTableBase_Rehash_BGSPackageProcedureSDM_3(void* self);
}

struct EntryOwner
{
    char pad_0[0x318];
    void* entryList_318;
};

// src: reasoned name
unsigned char ResolveEntryAndInvoke(EntryOwner* self, void** item, void* arg3, void* arg4)
{
    unsigned int slot;
    unsigned int index;
    unsigned char result;

    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&slot, *item, 0);
    index = slot;
    result = BSTScatterTableKernel_SetAt_BGSPackageProcedureSDM_3(self, self->entryList_318, index, item, arg3, arg4);
    while (result == 0)
    {
        BSTScatterTableBase_Rehash_BGSPackageProcedureSDM_3(self);
        result = BSTScatterTableKernel_SetAt_BGSPackageProcedureSDM_3(self, self->entryList_318, index, item, arg3, arg4);
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSPackageProcedureSDM_3

// @f4 0x1406b6060
namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationInteriorCell, IAIWorldLocation>, BGSAIWorldLocationFactory>
extern const void* const AutoRegisterFactory_vftable_30;
// vtable of AutoRegisterCreator<BGSAIWorldLocationInteriorCell, BGSAIWorldLocationFactory>
extern const void* const AutoRegisterCreator_vftable_29;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_BGSAIWorldLocation();
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IAIWorldLocation(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSAIWorldLocationInteriorCell, BGSAIWorldLocationFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IAIWorldLocation
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSAIWorldLocationInteriorCell(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_30;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IAIWorldLocation(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSAIWorldLocation()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_29;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM

// @f4 0x1406b60b0
namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_2 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationPointRadius, IAIWorldLocation>, BGSAIWorldLocationFactory>
extern const void* const AutoRegisterFactory_vftable_29;
// vtable of AutoRegisterCreator<BGSAIWorldLocationPointRadius, BGSAIWorldLocationFactory>
extern const void* const AutoRegisterCreator_vftable_28;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_BGSAIWorldLocation();
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IAIWorldLocation(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSAIWorldLocationPointRadius, BGSAIWorldLocationFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IAIWorldLocation
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSAIWorldLocationPointRadius(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_29;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IAIWorldLocation(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSAIWorldLocation()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_28;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_2

// @f4 0x1406b6100
namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_3 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationPrimitive, IAIWorldLocation>, BGSAIWorldLocationFactory>
extern const void* const AutoRegisterFactory_vftable_31;
// vtable of AutoRegisterCreator<BGSAIWorldLocationPrimitive, BGSAIWorldLocationFactory>
extern const void* const AutoRegisterCreator_vftable_30;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_BGSAIWorldLocation();
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IAIWorldLocation(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSAIWorldLocationPrimitive, BGSAIWorldLocationFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IAIWorldLocation
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSAIWorldLocationPrimitive(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_31;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IAIWorldLocation(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSAIWorldLocation()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_30;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_3

// @f4 0x1406b6150
namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_4 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationRefRadius, IAIWorldLocation>, BGSAIWorldLocationFactory>
extern const void* const AutoRegisterFactory_vftable_28;
// vtable of AutoRegisterCreator<BGSAIWorldLocationRefRadius, BGSAIWorldLocationFactory>
extern const void* const AutoRegisterCreator_vftable_27;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_BGSAIWorldLocation();
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IAIWorldLocation(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSAIWorldLocationRefRadius, BGSAIWorldLocationFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IAIWorldLocation
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSAIWorldLocationRefRadius(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_28;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IAIWorldLocation(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSAIWorldLocation()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_27;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_4

// @f4 0x1406b61a0
namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_5 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureAcquireExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterFactory_vftable_41;
// vtable of AutoRegisterCreator<BGSProcedureAcquireExecState, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterCreator_vftable_40;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM();
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureAcquireExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IProcedureTreeExecState
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureAcquireExecState(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_41;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_40;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_5

// @f4 0x1406b61f0
namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_6 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureActivateExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterFactory_vftable_42;
// vtable of AutoRegisterCreator<BGSProcedureActivateExecState, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterCreator_vftable_41;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM();
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureActivateExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IProcedureTreeExecState
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureActivateExecState(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_42;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_41;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_6

// @f4 0x1406b6240
namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_7 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogueActivateExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterFactory_vftable_43;
// vtable of AutoRegisterCreator<BGSProcedureDialogueActivateExecState, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterCreator_vftable_42;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM();
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureDialogueActivateExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IProcedureTreeExecState
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureDialogueActivateExecState(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_43;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_42;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_7

// @f4 0x1406b6290
namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_8 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogueExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterFactory_vftable_44;
// vtable of AutoRegisterCreator<BGSProcedureDialogueExecState, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterCreator_vftable_43;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM();
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureDialogueExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IProcedureTreeExecState
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureDialogueExecState(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_44;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_43;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_8

// @f4 0x1406b62e0
namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_9 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDoneExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterFactory_vftable_45;
// vtable of AutoRegisterCreator<BGSProcedureDoneExecState, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterCreator_vftable_44;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM();
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureDoneExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IProcedureTreeExecState
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureDoneExecState(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_45;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_44;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_9

// @f4 0x1406b6330
namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_10 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureEatExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterFactory_vftable_46;
// vtable of AutoRegisterCreator<BGSProcedureEatExecState, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterCreator_vftable_45;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM();
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureEatExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IProcedureTreeExecState
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureEatExecState(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_46;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_45;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_10

// @f4 0x1406b6380
namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_11 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureEscortExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterFactory_vftable_47;
// vtable of AutoRegisterCreator<BGSProcedureEscortExecState, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterCreator_vftable_46;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM();
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureEscortExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IProcedureTreeExecState
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureEscortExecState(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_47;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_46;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_11

// @f4 0x1406b63d0
namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_12 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFindExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterFactory_vftable_48;
// vtable of AutoRegisterCreator<BGSProcedureFindExecState, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterCreator_vftable_47;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM();
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureFindExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IProcedureTreeExecState
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureFindExecState(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_48;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_47;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_12

// @f4 0x1406b6420
namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_13 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFleeExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterFactory_vftable_49;
// vtable of AutoRegisterCreator<BGSProcedureFleeExecState, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterCreator_vftable_48;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM();
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureFleeExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IProcedureTreeExecState
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureFleeExecState(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_49;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_48;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_13

// @f4 0x1406b6470
namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_14 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFlightGrabExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterFactory_vftable_50;
// vtable of AutoRegisterCreator<BGSProcedureFlightGrabExecState, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterCreator_vftable_49;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM();
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureFlightGrabExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IProcedureTreeExecState
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureFlightGrabExecState(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_50;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_49;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_14

// @f4 0x1406b64c0
namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_15 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFollowExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterFactory_vftable_51;
// vtable of AutoRegisterCreator<BGSProcedureFollowExecState, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterCreator_vftable_50;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM();
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureFollowExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IProcedureTreeExecState
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureFollowExecState(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_51;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_50;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_15

// @f4 0x1406b6510
namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_16 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureGuardExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterFactory_vftable_52;
// vtable of AutoRegisterCreator<BGSProcedureGuardExecState, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterCreator_vftable_51;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM();
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureGuardExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureGuardExecState(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_52;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_51;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_16

// @f4 0x1406b6560
namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_17 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHeadtrackExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterFactory_vftable_53;
// vtable of AutoRegisterCreator<BGSProcedureHeadtrackExecState, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterCreator_vftable_52;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM();
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureHeadtrackExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureHeadtrackExecState(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_53;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_52;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_17

// @f4 0x1406b65b0
namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_18 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHoldPositionExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterFactory_vftable_54;
// vtable of AutoRegisterCreator<BGSProcedureHoldPositionExecState, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterCreator_vftable_53;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM();
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureHoldPositionExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureHoldPositionExecState(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_54;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_53;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_18

// @f4 0x1406b6600
namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_19 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHoverExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterFactory_vftable_55;
// vtable of AutoRegisterCreator<BGSProcedureHoverExecState, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterCreator_vftable_54;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM();
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureHoverExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureHoverExecState(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_55;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_54;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_19

// @f4 0x1406b6650
namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_20 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureKeepAnEyeOnExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterFactory_vftable_56;
// vtable of AutoRegisterCreator<BGSProcedureKeepAnEyeOnExecState, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterCreator_vftable_55;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM();
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureKeepAnEyeOnExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureKeepAnEyeOnExecState(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_56;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_55;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_20

// @f4 0x1406b66a0
namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_21 {
struct ProcedureName
{
    const char* text;
};
struct ProcedureCreatorTable;
struct ProcedureCreator
{
    const ProcedureCreatorTable* vtable;
};
struct ProcedureRegistry
{
    uint32_t capacity;
};
struct ProcedureFactory
{
    void* factoryState;
    ProcedureRegistry registry;
};

extern const ProcedureCreatorTable AutoRegisterFactory_vftable_57;
extern const ProcedureCreatorTable AutoRegisterCreator_vftable_56;

ProcedureFactory* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM();
bool BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(ProcedureRegistry* registry, const ProcedureName* name,
                   ProcedureCreator** creator);

ProcedureCreator* AutoRegisterCreator_ctor_BGSPackageProcedureSDM(ProcedureCreator* creator, const ProcedureName* name)
{
    creator->vtable = &AutoRegisterFactory_vftable_57;
    ProcedureCreator* registration = creator;
    ProcedureFactory* factory = BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM();
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(&factory->registry, name, &registration);
    creator->vtable = &AutoRegisterCreator_vftable_56;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_21

// @f4 0x1406b66f0
namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_22 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureOrbitExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterFactory_vftable_58;
// vtable of AutoRegisterCreator<BGSProcedureOrbitExecState, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterCreator_vftable_57;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM();
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureOrbitExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureOrbitExecState(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_58;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_57;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_22

// @f4 0x1406b6740
namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_23 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedurePatrolExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterFactory_vftable_59;
// vtable of AutoRegisterCreator<BGSProcedurePatrolExecState, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterCreator_vftable_58;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM();
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedurePatrolExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedurePatrolExecState(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_59;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_58;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_23

// @f4 0x1406b6790
namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_24 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedurePlayIdleExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterFactory_vftable_60;
// vtable of AutoRegisterCreator<BGSProcedurePlayIdleExecState, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterCreator_vftable_59;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM();
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedurePlayIdleExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedurePlayIdleExecState(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_60;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_59;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_24

// @f4 0x1406b67e0
namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_25 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureRangeExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterFactory_vftable_71;
// vtable of AutoRegisterCreator<BGSProcedureRangeExecState, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterCreator_vftable_70;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM();
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureRangeExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureRangeExecState(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_71;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_70;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_25

// @f4 0x1406b6830
namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_26 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSandboxExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterFactory_vftable_61;
// vtable of AutoRegisterCreator<BGSProcedureSandboxExecState, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterCreator_vftable_60;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM();
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureSandboxExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureSandboxExecState(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_61;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_60;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_26

// @f4 0x1406b6880
namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_27 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSayExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterFactory_vftable_62;
// vtable of AutoRegisterCreator<BGSProcedureSayExecState, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterCreator_vftable_61;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM();
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureSayExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureSayExecState(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_62;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_61;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_27

// @f4 0x1406b68d0
namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_28 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSitSleepExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterFactory_vftable_63;
// vtable of AutoRegisterCreator<BGSProcedureSitSleepExecState, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterCreator_vftable_62;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM();
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureSitSleepExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureSitSleepExecState(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_63;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_62;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_28

// @f4 0x1406b6920
namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_29 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureStayAwayExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterFactory_vftable_64;
// vtable of AutoRegisterCreator<BGSProcedureStayAwayExecState, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterCreator_vftable_63;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM();
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureStayAwayExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureStayAwayExecState(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_64;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_63;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_29

// @f4 0x1406b6970
namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_30 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTravelExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterFactory_vftable_65;
// vtable of AutoRegisterCreator<BGSProcedureTravelExecState, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterCreator_vftable_64;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM();
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureTravelExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureTravelExecState(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_65;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_64;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_30

// @f4 0x1406b69c0
namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_31 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTreeProcedure, IProcedureTreeItem>, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
extern const void* const AutoRegisterFactory_vftable_32;
// vtable of AutoRegisterCreator<BGSProcedureTreeProcedure, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
extern const void* const AutoRegisterCreator_vftable_31;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM_2();
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeItem(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureTreeProcedure, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// IProcedureTreeItem factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureTreeProcedure(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_32;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeItem(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM_2()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_31;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_31

// @f4 0x1406b6a10
namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_32 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTreeRandom, IProcedureTreeItem>, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
extern const void* const AutoRegisterFactory_vftable_36;
// vtable of AutoRegisterCreator<BGSProcedureTreeRandom, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
extern const void* const AutoRegisterCreator_vftable_35;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM_2();
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeItem(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureTreeRandom, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// IProcedureTreeItem factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureTreeRandom(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_36;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeItem(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM_2()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_35;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_32

// @f4 0x1406b6a60
namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_33 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTreeRandomExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterFactory_vftable_40;
// vtable of AutoRegisterCreator<BGSProcedureTreeRandomExecState, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterCreator_vftable_39;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM();
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureTreeRandomExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureTreeRandomExecState(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_40;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_39;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_33

// @f4 0x1406b6ab0
namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_34 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTreeSequence, IProcedureTreeItem>, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
extern const void* const AutoRegisterFactory_vftable_33;
// vtable of AutoRegisterCreator<BGSProcedureTreeSequence, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
extern const void* const AutoRegisterCreator_vftable_32;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM_2();
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeItem(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureTreeSequence, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// IProcedureTreeItem factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureTreeSequence(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_33;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeItem(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM_2()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_32;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_34

// @f4 0x1406b6b00
namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_35 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTreeSequenceExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterFactory_vftable_37;
// vtable of AutoRegisterCreator<BGSProcedureTreeSequenceExecState, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterCreator_vftable_36;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM();
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureTreeSequenceExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureTreeSequenceExecState(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_37;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_36;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_35

// @f4 0x1406b6b50
namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_36 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTreeSimultaneous, IProcedureTreeItem>, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
extern const void* const AutoRegisterFactory_vftable_35;
// vtable of AutoRegisterCreator<BGSProcedureTreeSimultaneous, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
extern const void* const AutoRegisterCreator_vftable_34;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM_2();
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeItem(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureTreeSimultaneous, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// IProcedureTreeItem factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureTreeSimultaneous(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_35;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeItem(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM_2()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_34;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_36

// @f4 0x1406b6ba0
namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_37 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTreeSimultaneousExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterFactory_vftable_39;
// vtable of AutoRegisterCreator<BGSProcedureTreeSimultaneousExecState, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterCreator_vftable_38;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM();
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureTreeSimultaneousExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureTreeSimultaneousExecState(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_39;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_38;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_37

// @f4 0x1406b6bf0
namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_38 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTreeStacked, IProcedureTreeItem>, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
extern const void* const AutoRegisterFactory_vftable_34;
// vtable of AutoRegisterCreator<BGSProcedureTreeStacked, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
extern const void* const AutoRegisterCreator_vftable_33;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM_2();
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeItem(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureTreeStacked, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// IProcedureTreeItem factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureTreeStacked(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_34;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeItem(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM_2()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_33;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_38

// @f4 0x1406b6c40
namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_39 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTreeStackedExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterFactory_vftable_38;
// vtable of AutoRegisterCreator<BGSProcedureTreeStackedExecState, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterCreator_vftable_37;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM();
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureTreeStackedExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureTreeStackedExecState(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_38;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_37;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_39

// @f4 0x1406b6c90
namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_40 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseIdleMarkerExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterFactory_vftable_66;
// vtable of AutoRegisterCreator<BGSProcedureUseIdleMarkerExecState, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterCreator_vftable_65;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM();
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureUseIdleMarkerExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureUseIdleMarkerExecState(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_66;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_65;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_40

// @f4 0x1406b6ce0
namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_41 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseMagicExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterFactory_vftable_67;
// vtable of AutoRegisterCreator<BGSProcedureUseMagicExecState, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterCreator_vftable_66;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM();
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureUseMagicExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureUseMagicExecState(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_67;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_66;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_41

// @f4 0x1406b6d30
namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_42 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseWeaponExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterFactory_vftable_68;
// vtable of AutoRegisterCreator<BGSProcedureUseWeaponExecState, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterCreator_vftable_67;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM();
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureUseWeaponExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureUseWeaponExecState(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_68;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_67;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_42

// @f4 0x1406b6d80
namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_43 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureWaitExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterFactory_vftable_69;
// vtable of AutoRegisterCreator<BGSProcedureWaitExecState, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterCreator_vftable_68;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM();
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureWaitExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureWaitExecState(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_69;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_68;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_43

// @f4 0x1406b6dd0
namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_44 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureWanderExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterFactory_vftable_70;
// vtable of AutoRegisterCreator<BGSProcedureWanderExecState, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterCreator_vftable_69;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM();
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureWanderExecState, BGSProcedureTreeExecStateFactory>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the
// BGSProcedureTreeExecStateFactory, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureWanderExecState(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_70;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_69;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSPackageProcedureSDM_44

// @f4 0x1406b6e20
namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationInteriorCell, IAIWorldLocation>, BGSAIWorldLocationFactory>
extern const void* const AutoRegisterFactory_vftable_30;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_BGSAIWorldLocation();
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IAIWorldLocation(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationInteriorCell, IAIWorldLocation>, BGSAIWorldLocationFactory>
// (constructor): registers the creator under its key with the BGSAIWorldLocationFactory.
const void** AutoRegisterFactory_BGSAIWorldLocationInteriorCell(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_30;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IAIWorldLocation(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSAIWorldLocation()) + 8, key, &self);
    return creator;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM

// @f4 0x1406b6e70
namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_2 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationPointRadius, IAIWorldLocation>, BGSAIWorldLocationFactory>
extern const void* const AutoRegisterFactory_vftable_29;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_BGSAIWorldLocation();
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IAIWorldLocation(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationPointRadius, IAIWorldLocation>, BGSAIWorldLocationFactory>
// (constructor): registers the creator under its key with the BGSAIWorldLocationFactory.
const void** AutoRegisterFactory_BGSAIWorldLocationPointRadius(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_29;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IAIWorldLocation(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSAIWorldLocation()) + 8, key, &self);
    return creator;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_2

// @f4 0x1406b6ec0
namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_3 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationPrimitive, IAIWorldLocation>, BGSAIWorldLocationFactory>
extern const void* const AutoRegisterFactory_vftable_31;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_BGSAIWorldLocation();
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IAIWorldLocation(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationPrimitive, IAIWorldLocation>, BGSAIWorldLocationFactory>
// (constructor): registers the creator under its key with the BGSAIWorldLocationFactory.
const void** AutoRegisterFactory_BGSAIWorldLocationPrimitive(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_31;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IAIWorldLocation(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSAIWorldLocation()) + 8, key, &self);
    return creator;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_3

// @f4 0x1406b6f10
namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_4 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationRefRadius, IAIWorldLocation>, BGSAIWorldLocationFactory>
extern const void* const AutoRegisterFactory_vftable_28;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_BGSAIWorldLocation();
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IAIWorldLocation(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationRefRadius, IAIWorldLocation>, BGSAIWorldLocationFactory>
// (constructor): registers the creator under its key with the BGSAIWorldLocationFactory.
const void** AutoRegisterFactory_BGSAIWorldLocationRefRadius(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_28;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IAIWorldLocation(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSAIWorldLocation()) + 8, key, &self);
    return creator;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_4

// @f4 0x1406b6f60
namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_5 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureAcquireExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterFactory_vftable_41;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM();
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSProcedureAcquireExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
// (constructor): registers the creator under its key with the BGSProcedureTreeExecStateFactory.
const void** AutoRegisterFactory_BGSProcedureAcquireExecState(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_41;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()) + 8, key, &self);
    return creator;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_5

// @f4 0x1406b6fb0
namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_6 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureActivateExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterFactory_vftable_42;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM();
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSProcedureActivateExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
// (constructor): registers the creator under its key with the BGSProcedureTreeExecStateFactory.
const void** AutoRegisterFactory_BGSProcedureActivateExecState(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_42;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()) + 8, key, &self);
    return creator;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_6

// @f4 0x1406b7000
namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_7 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogueActivateExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
extern const void* const AutoRegisterFactory_vftable_43;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM();
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogueActivateExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
// (constructor): registers the creator under its key with the BGSProcedureTreeExecStateFactory.
const void** AutoRegisterFactory_BGSProcedureDialogueActivateExecState(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_43;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()) + 8, key, &self);
    return creator;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_7

// @f4 0x1406b7050
namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_8 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_44;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSPackageProcedureSDM(AutoRegisterFactory* object, void* manager) {
    object->vtable = &AutoRegisterFactory_vftable_44;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(object);
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(&base->field_08, manager, &self);
    return object;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_8

// @f4 0x1406b70a0
namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_9 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_45;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSPackageProcedureSDM_2(AutoRegisterFactory* object, void* manager) {
    object->vtable = &AutoRegisterFactory_vftable_45;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(object);
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(&base->field_08, manager, &self);
    return object;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_9

// @f4 0x1406b70f0
namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_10 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_46;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSPackageProcedureSDM_3(AutoRegisterFactory* object, void* manager) {
    object->vtable = &AutoRegisterFactory_vftable_46;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(object);
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(&base->field_08, manager, &self);
    return object;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_10

// @f4 0x1406b7140
namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_11 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_47;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSPackageProcedureSDM_4(AutoRegisterFactory* object, void* manager) {
    object->vtable = &AutoRegisterFactory_vftable_47;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(object);
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(&base->field_08, manager, &self);
    return object;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_11

// @f4 0x1406b7190
namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_12 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_48;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSPackageProcedureSDM_5(AutoRegisterFactory* object, void* manager) {
    object->vtable = &AutoRegisterFactory_vftable_48;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(object);
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(&base->field_08, manager, &self);
    return object;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_12

// @f4 0x1406b71e0
namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_13 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_49;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSPackageProcedureSDM_6(AutoRegisterFactory* object, void* manager) {
    object->vtable = &AutoRegisterFactory_vftable_49;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(object);
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(&base->field_08, manager, &self);
    return object;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_13

// @f4 0x1406b7230
namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_14 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_50;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSPackageProcedureSDM_7(AutoRegisterFactory* object, void* manager) {
    object->vtable = &AutoRegisterFactory_vftable_50;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(object);
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(&base->field_08, manager, &self);
    return object;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_14

// @f4 0x1406b7280
namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_15 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_51;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSPackageProcedureSDM_8(AutoRegisterFactory* object, void* manager) {
    object->vtable = &AutoRegisterFactory_vftable_51;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(object);
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(&base->field_08, manager, &self);
    return object;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_15

// @f4 0x1406b72d0
namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_16 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_52;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSPackageProcedureSDM_9(AutoRegisterFactory* object, void* manager) {
    object->vtable = &AutoRegisterFactory_vftable_52;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(object);
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(&base->field_08, manager, &self);
    return object;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_16

// @f4 0x1406b7320
namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_17 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_53;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSPackageProcedureSDM_10(AutoRegisterFactory* object, void* manager) {
    object->vtable = &AutoRegisterFactory_vftable_53;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(object);
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(&base->field_08, manager, &self);
    return object;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_17

// @f4 0x1406b7370
namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_18 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_54;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSPackageProcedureSDM_11(AutoRegisterFactory* object, void* manager) {
    object->vtable = &AutoRegisterFactory_vftable_54;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(object);
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(&base->field_08, manager, &self);
    return object;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_18

// @f4 0x1406b73c0
namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_19 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_55;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSPackageProcedureSDM_12(AutoRegisterFactory* object, void* manager) {
    object->vtable = &AutoRegisterFactory_vftable_55;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(object);
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(&base->field_08, manager, &self);
    return object;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_19

// @f4 0x1406b7410
namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_20 {
class BGSProcedureKeepAnEyeOnExecState;
class IProcedureTreeExecState;
class BSFixedString;

// src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator;

// The name-to-creator map; its layout is not known yet.
struct FactoryMap
{
    uint64_t unk00;
};

// src: RTTI
class BGSProcedureTreeExecStateFactory
{
public:
    uint64_t   unk00;
    FactoryMap creators; // 0x08
};

BGSProcedureTreeExecStateFactory* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM();

// src: RTTI
template <class Creator, class Factory>
class AutoRegisterFactory
{
public:
    AutoRegisterFactory(const BSFixedString& name);
    virtual ~AutoRegisterFactory();
};

void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(FactoryMap* creators, const BSFixedString& name,
                   AutoRegisterFactory<BSTDerivedCreator<BGSProcedureKeepAnEyeOnExecState, IProcedureTreeExecState>,
                                       BGSProcedureTreeExecStateFactory>** creator);

// Registers this creator with the exec state factory under the given name.
template <>
AutoRegisterFactory<BSTDerivedCreator<BGSProcedureKeepAnEyeOnExecState, IProcedureTreeExecState>,
                    BGSProcedureTreeExecStateFactory>::AutoRegisterFactory(const BSFixedString& name)
{
    AutoRegisterFactory* self = this;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(&BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()->creators, name, &self);
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_20

// @f4 0x1406b7460
namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_21 {
struct ProcedureName
{
    const void* entry;
};

struct ProcedureCreatorDispatch;
struct ProcedureCreator
{
    const ProcedureCreatorDispatch* dispatch;
};

struct ProcedureRegistry
{
    uint32_t capacity;
};

struct ProcedureFactory
{
    void* dispatch;
    ProcedureRegistry registry;
};

extern const ProcedureCreatorDispatch AutoRegisterFactory_vftable_57;

ProcedureFactory* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM();
bool BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(ProcedureRegistry* registry, const ProcedureName& name,
                   ProcedureCreator** creator);

ProcedureCreator* AutoRegisterFactory_ctor_BGSPackageProcedureSDM_13(ProcedureCreator* creator, const ProcedureName& name)
{
    creator->dispatch = &AutoRegisterFactory_vftable_57;
    ProcedureCreator* registration = creator;
    ProcedureFactory* factory = BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM();
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(&factory->registry, name, &registration);
    return creator;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_21

// @f4 0x1406b74b0
namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_22 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_58;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSPackageProcedureSDM_14(AutoRegisterFactory* object, void* manager) {
    object->vtable = &AutoRegisterFactory_vftable_58;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(object);
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(&base->field_08, manager, &self);
    return object;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_22

// @f4 0x1406b7500
namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_23 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_59;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSPackageProcedureSDM_15(AutoRegisterFactory* object, void* manager) {
    object->vtable = &AutoRegisterFactory_vftable_59;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(object);
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(&base->field_08, manager, &self);
    return object;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_23

// @f4 0x1406b7550
namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_24 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_60;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSPackageProcedureSDM_16(AutoRegisterFactory* object, void* manager) {
    object->vtable = &AutoRegisterFactory_vftable_60;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(object);
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(&base->field_08, manager, &self);
    return object;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_24

// @f4 0x1406b75a0
namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_25 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_71;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSPackageProcedureSDM_17(AutoRegisterFactory* object, void* manager) {
    object->vtable = &AutoRegisterFactory_vftable_71;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(object);
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(&base->field_08, manager, &self);
    return object;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_25

// @f4 0x1406b75f0
namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_26 {
class BGSProcedureSandboxExecState;
class IProcedureTreeExecState;
template<class Derived, class Base> struct BSTDerivedCreator;

struct ProcedureCreatorTable {};
class BGSProcedureTreeExecStateFactory {
public:
    void* dispatch;
    ProcedureCreatorTable creators;
};

extern BGSProcedureTreeExecStateFactory* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM();

template<class Creator, class Manager>
class AutoRegisterFactory {
public:
    virtual IProcedureTreeExecState* Create();

    explicit AutoRegisterFactory(const uint32_t& type) {
        AutoRegisterFactory* factory = this;
        BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(&BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()->creators, &type, &factory);
    }

private:
    friend void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(ProcedureCreatorTable*, const uint32_t*, AutoRegisterFactory**);
};

typedef BSTDerivedCreator<BGSProcedureSandboxExecState, IProcedureTreeExecState> SandboxCreator;
typedef AutoRegisterFactory<SandboxCreator, BGSProcedureTreeExecStateFactory> SandboxFactory;

SandboxFactory* AutoRegisterFactory_ctor_BGSPackageProcedureSDM_18(SandboxFactory* factory, const uint32_t& type) {
    factory->SandboxFactory::AutoRegisterFactory(type);
    return factory;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_26

// @f4 0x1406b7640
namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_27 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_62;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSPackageProcedureSDM_19(AutoRegisterFactory* object, void* manager) {
    object->vtable = &AutoRegisterFactory_vftable_62;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(object);
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(&base->field_08, manager, &self);
    return object;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_27

// @f4 0x1406b7690
namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_28 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_63;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSPackageProcedureSDM_20(AutoRegisterFactory* object, void* manager) {
    object->vtable = &AutoRegisterFactory_vftable_63;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(object);
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(&base->field_08, manager, &self);
    return object;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_28

// @f4 0x1406b76e0
namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_29 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_64;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSPackageProcedureSDM_21(AutoRegisterFactory* object, void* manager) {
    object->vtable = &AutoRegisterFactory_vftable_64;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(object);
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(&base->field_08, manager, &self);
    return object;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_29

// @f4 0x1406b7730
namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_30 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_65;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSPackageProcedureSDM_22(AutoRegisterFactory* object, void* manager) {
    object->vtable = &AutoRegisterFactory_vftable_65;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(object);
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(&base->field_08, manager, &self);
    return object;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_30

// @f4 0x1406b7780
namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_31 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_32;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM_2(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeItem(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSPackageProcedureSDM_23(AutoRegisterFactory* object, void* manager) {
    object->vtable = &AutoRegisterFactory_vftable_32;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM_2(object);
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeItem(&base->field_08, manager, &self);
    return object;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_31

// @f4 0x1406b77d0
namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_32 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_36;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM_2(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeItem(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSPackageProcedureSDM_24(AutoRegisterFactory* object, void* manager) {
    object->vtable = &AutoRegisterFactory_vftable_36;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM_2(object);
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeItem(&base->field_08, manager, &self);
    return object;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_32

// @f4 0x1406b7820
namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_33 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_40;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSPackageProcedureSDM_25(AutoRegisterFactory* object, void* manager) {
    object->vtable = &AutoRegisterFactory_vftable_40;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(object);
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(&base->field_08, manager, &self);
    return object;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_33

// @f4 0x1406b7870
namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_34 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_33;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM_2(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeItem(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSPackageProcedureSDM_26(AutoRegisterFactory* object, void* manager) {
    object->vtable = &AutoRegisterFactory_vftable_33;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM_2(object);
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeItem(&base->field_08, manager, &self);
    return object;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_34

// @f4 0x1406b78c0
namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_35 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_37;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSPackageProcedureSDM_27(AutoRegisterFactory* object, void* manager) {
    object->vtable = &AutoRegisterFactory_vftable_37;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(object);
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(&base->field_08, manager, &self);
    return object;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_35

// @f4 0x1406b7910
namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_36 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_35;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM_2(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeItem(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSPackageProcedureSDM_28(AutoRegisterFactory* object, void* manager) {
    object->vtable = &AutoRegisterFactory_vftable_35;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM_2(object);
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeItem(&base->field_08, manager, &self);
    return object;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_36

// @f4 0x1406b7960
namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_37 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_39;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSPackageProcedureSDM_29(AutoRegisterFactory* object, void* manager) {
    object->vtable = &AutoRegisterFactory_vftable_39;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(object);
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(&base->field_08, manager, &self);
    return object;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_37

// @f4 0x1406b79b0
namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_38 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_34;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM_2(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeItem(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSPackageProcedureSDM_30(AutoRegisterFactory* object, void* manager) {
    object->vtable = &AutoRegisterFactory_vftable_34;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM_2(object);
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeItem(&base->field_08, manager, &self);
    return object;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_38

// @f4 0x1406b7a00
namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_39 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_38;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSPackageProcedureSDM_31(AutoRegisterFactory* object, void* manager) {
    object->vtable = &AutoRegisterFactory_vftable_38;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(object);
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(&base->field_08, manager, &self);
    return object;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_39

// @f4 0x1406b7a50
namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_40 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_66;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSPackageProcedureSDM_32(AutoRegisterFactory* object, void* manager) {
    object->vtable = &AutoRegisterFactory_vftable_66;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(object);
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(&base->field_08, manager, &self);
    return object;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_40

// @f4 0x1406b7aa0
namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_41 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_67;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSPackageProcedureSDM_33(AutoRegisterFactory* object, void* manager) {
    object->vtable = &AutoRegisterFactory_vftable_67;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(object);
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(&base->field_08, manager, &self);
    return object;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_41

// @f4 0x1406b7af0
namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_42 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_68;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSPackageProcedureSDM_34(AutoRegisterFactory* object, void* manager) {
    object->vtable = &AutoRegisterFactory_vftable_68;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(object);
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(&base->field_08, manager, &self);
    return object;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_42

// @f4 0x1406b7b40
namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_43 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_69;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSPackageProcedureSDM_35(AutoRegisterFactory* object, void* manager) {
    object->vtable = &AutoRegisterFactory_vftable_69;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(object);
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(&base->field_08, manager, &self);
    return object;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_43

// @f4 0x1406b7b90
namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_44 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_70;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSPackageProcedureSDM_36(AutoRegisterFactory* object, void* manager) {
    object->vtable = &AutoRegisterFactory_vftable_70;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM(object);
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedureTreeExecState(&base->field_08, manager, &self);
    return object;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSPackageProcedureSDM_44

// @f4 0x1406b7c50
namespace ns_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_ctor {
struct ConditionList;
struct ArrayHeap;
struct ArrayCount;
void TESCondition_ctor(ConditionList* list) throw();
void BSTArrayHeapAllocator_ctor(ArrayHeap* heap) throw();
void BSTArrayBase_ctor(ArrayCount* count) throw();

// The item's conditions.  src: reasoned name
struct ConditionList {
    void* head;
    ConditionList() { TESCondition_ctor(this); }
};

// The heap block of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayHeap {
    void* data;
    uint32_t capacity;
    ArrayHeap() { BSTArrayHeapAllocator_ctor(this); }
};

// The count of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
    ArrayCount() { BSTArrayBase_ctor(this); }
};

// The branch's children.  src: reasoned name
struct ChildArray {
    ArrayHeap heap;
    ArrayCount count;
};

// src: RTTI
class BGSProcedureTreeConditionalItem {
public:
    BGSProcedureTreeConditionalItem() {}
    virtual ~BGSProcedureTreeConditionalItem();

    ConditionList conditions;
};

// src: RTTI
class BGSProcedureTreeBranch : public BGSProcedureTreeConditionalItem {
public:
    BGSProcedureTreeBranch() {}
    virtual ~BGSProcedureTreeBranch();

    ChildArray children;
};

// src: RTTI
class BGSProcedureTreeRandom;

// A branch tagged with its concrete type.  src: RTTI
template <class T, class Base>
class BGSTypedItem : public Base {
public:
    BGSTypedItem();
    virtual ~BGSTypedItem();

    uint32_t unknown028;
};

template <>
BGSTypedItem<BGSProcedureTreeRandom, BGSProcedureTreeBranch>::BGSTypedItem()
    : unknown028(0)
{
}
}   // namespace ns_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_ctor

// @f4 0x1406b7cd0
namespace ns_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_ctor {
struct ConditionList;
struct ArrayHeap;
struct ArrayCount;
void TESCondition_ctor(ConditionList* list) throw();
void BSTArrayHeapAllocator_ctor(ArrayHeap* heap) throw();
void BSTArrayBase_ctor(ArrayCount* count) throw();

// The item's conditions.  src: reasoned name
struct ConditionList {
    void* head;
    ConditionList() { TESCondition_ctor(this); }
};

// The heap block of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayHeap {
    void* data;
    uint32_t capacity;
    ArrayHeap() { BSTArrayHeapAllocator_ctor(this); }
};

// The count of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
    ArrayCount() { BSTArrayBase_ctor(this); }
};

// The branch's children.  src: reasoned name
struct ChildArray {
    ArrayHeap heap;
    ArrayCount count;
};

// src: RTTI
class BGSProcedureTreeConditionalItem {
public:
    BGSProcedureTreeConditionalItem() {}
    virtual ~BGSProcedureTreeConditionalItem();

    ConditionList conditions;
};

// src: RTTI
class BGSProcedureTreeBranch : public BGSProcedureTreeConditionalItem {
public:
    BGSProcedureTreeBranch() {}
    virtual ~BGSProcedureTreeBranch();

    ChildArray children;
};

// src: RTTI
class BGSProcedureTreeSequence;

// A branch tagged with its concrete type.  src: RTTI
template <class T, class Base>
class BGSTypedItem : public Base {
public:
    BGSTypedItem();
    virtual ~BGSTypedItem();

    uint32_t unknown028;
};

template <>
BGSTypedItem<BGSProcedureTreeSequence, BGSProcedureTreeBranch>::BGSTypedItem()
    : unknown028(0)
{
}
}   // namespace ns_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_ctor

// @f4 0x1406b7d50
namespace ns_BGSTypedItem_BGSProcedureTreeSimultaneous_BGSProcedureTreeBranch_ctor {
struct ConditionList;
struct ArrayHeap;
struct ArrayCount;
void TESCondition_ctor(ConditionList* list) throw();
void BSTArrayHeapAllocator_ctor(ArrayHeap* heap) throw();
void BSTArrayBase_ctor(ArrayCount* count) throw();

// The item's conditions.  src: reasoned name
struct ConditionList {
    void* head;
    ConditionList() { TESCondition_ctor(this); }
};

// The heap block of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayHeap {
    void* data;
    uint32_t capacity;
    ArrayHeap() { BSTArrayHeapAllocator_ctor(this); }
};

// The count of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
    ArrayCount() { BSTArrayBase_ctor(this); }
};

// The branch's children.  src: reasoned name
struct ChildArray {
    ArrayHeap heap;
    ArrayCount count;
};

// src: RTTI
class BGSProcedureTreeConditionalItem {
public:
    BGSProcedureTreeConditionalItem() {}
    virtual ~BGSProcedureTreeConditionalItem();

    ConditionList conditions;
};

// src: RTTI
class BGSProcedureTreeBranch : public BGSProcedureTreeConditionalItem {
public:
    BGSProcedureTreeBranch() {}
    virtual ~BGSProcedureTreeBranch();

    ChildArray children;
};

// src: RTTI
class BGSProcedureTreeSimultaneous;

// A branch tagged with its concrete type.  src: RTTI
template <class T, class Base>
class BGSTypedItem : public Base {
public:
    BGSTypedItem();
    virtual ~BGSTypedItem();

    uint32_t unknown028;
};

template <>
BGSTypedItem<BGSProcedureTreeSimultaneous, BGSProcedureTreeBranch>::BGSTypedItem()
    : unknown028(0)
{
}
}   // namespace ns_BGSTypedItem_BGSProcedureTreeSimultaneous_BGSProcedureTreeBranch_ctor

// @f4 0x1406b7dc0
namespace ns_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_ctor {
struct ConditionList;
struct ArrayHeap;
struct ArrayCount;
void TESCondition_ctor(ConditionList* list) throw();
void BSTArrayHeapAllocator_ctor(ArrayHeap* heap) throw();
void BSTArrayBase_ctor(ArrayCount* count) throw();

// The item's conditions.  src: reasoned name
struct ConditionList {
    void* head;
    ConditionList() { TESCondition_ctor(this); }
};

// The heap block of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayHeap {
    void* data;
    uint32_t capacity;
    ArrayHeap() { BSTArrayHeapAllocator_ctor(this); }
};

// The count of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
    ArrayCount() { BSTArrayBase_ctor(this); }
};

// The branch's children.  src: reasoned name
struct ChildArray {
    ArrayHeap heap;
    ArrayCount count;
};

// src: RTTI
class BGSProcedureTreeConditionalItem {
public:
    BGSProcedureTreeConditionalItem() {}
    virtual ~BGSProcedureTreeConditionalItem();

    ConditionList conditions;
};

// src: RTTI
class BGSProcedureTreeBranch : public BGSProcedureTreeConditionalItem {
public:
    BGSProcedureTreeBranch() {}
    virtual ~BGSProcedureTreeBranch();

    ChildArray children;
};

// src: RTTI
class BGSProcedureTreeStacked;

// A branch tagged with its concrete type.  src: RTTI
template <class T, class Base>
class BGSTypedItem : public Base {
public:
    BGSTypedItem();
    virtual ~BGSTypedItem();

    uint32_t unknown028;
};

template <>
BGSTypedItem<BGSProcedureTreeStacked, BGSProcedureTreeBranch>::BGSTypedItem()
    : unknown028(0)
{
}
}   // namespace ns_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_ctor

// @f4 0x1406b7e50
namespace ns_BSTArray_IProcedureTreeItem_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_IProcedureTreeItem_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_IProcedureTreeItem_BSTArrayHeapAllocator_ctor

// @f4 0x1406b7e70
namespace ns_BSTArray_ctor_BGSPackageProcedureSDM {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BGSPackageProcedureSDM(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BGSPackageProcedureSDM

// @f4 0x1406b82b0
namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSFixedString_IBSTCreator_IAIWorldLocation {
void BSFixedString_ctor_BSFixedString(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor_BSFixedString_IBSTCreator_IAIWorldLocation(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor_BSFixedString(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSFixedString_IBSTCreator_IAIWorldLocation

// @f4 0x1406b82e0
namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSFixedString_IBSTCreator_IProcedureTreeExecState {
void BSFixedString_ctor_BSFixedString(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor_BSFixedString_IBSTCreator_IProcedureTreeExecState(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor_BSFixedString(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSFixedString_IBSTCreator_IProcedureTreeExecState

// @f4 0x1406b8310
namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSFixedString_IBSTCreator_IProcedureTreeItem {
void BSFixedString_ctor_BSFixedString(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor_BSFixedString_IBSTCreator_IProcedureTreeItem(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor_BSFixedString(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSFixedString_IBSTCreator_IProcedureTreeItem

// @f4 0x1406b8340
namespace ns_BSTScatterTableEntry_ctor_BGSPackageProcedureSDM {
extern "C" {
void BSFixedString_ctor_BSFixedString(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor_BGSPackageProcedureSDM(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor_BGSPackageProcedureSDM(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor_BSFixedString(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BGSPackageProcedureSDM

// @f4 0x1406b8380
namespace ns_BSTScatterTableEntry_ctor_BGSPackageProcedureSDM_2 {
extern "C" {
void BSFixedString_ctor_BSFixedString(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor_BGSPackageProcedureSDM_2(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor_BGSPackageProcedureSDM_2(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor_BSFixedString(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BGSPackageProcedureSDM_2

// @f4 0x1406b83c0
namespace ns_BSTScatterTableEntry_ctor_BGSPackageProcedureSDM_3 {
extern "C" {
void BSFixedString_ctor_BSFixedString(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor_BGSPackageProcedureSDM_3(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor_BGSPackageProcedureSDM_3(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor_BSFixedString(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BGSPackageProcedureSDM_3

// @f4 0x1406b8510
namespace ns_BGSProcedureDialogueExecState_ctor {
extern "C" void* BGSProcedureDialogueExecState_vftable;
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;
extern "C" void BGSTopicSubtypeUnion_ctor(void* self);

struct BGSProcedureDialogueExecState {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint8_t unk1c;
};

extern "C" BGSProcedureDialogueExecState* BGSProcedureDialogueExecState_ctor(BGSProcedureDialogueExecState* self)
{
    self->unk08 = 0;
    self->vtable = &BGSProcedureDialogueExecState_vftable;
    self->unk0c = BSUntypedPointerHandle_21_5_hNull;
    self->unk10 = BSUntypedPointerHandle_21_5_hNull;
    BGSTopicSubtypeUnion_ctor(&self->unk14);
    self->unk1c = 0;
    return self;
}
}   // namespace ns_BGSProcedureDialogueExecState_ctor

// @f4 0x1406b8610
namespace ns_BGSProcedureTreeBranch_ctor {
struct ArrayHeap;
struct ArrayCount;
struct Condition;
void BSTArrayHeapAllocator_ctor(ArrayHeap* heap) throw();
void BSTArrayBase_ctor(ArrayCount* count) throw();
void TESCondition_ctor(Condition* condition) throw();

// src: RTTI BGSProcedureTreeConditionalItem
extern void* BGSProcedureTreeConditionalItem_vftable[];
// src: RTTI BGSProcedureTreeBranch
extern void* BGSProcedureTreeBranch_vftable[];

// src: BSTArray.h note
struct ArrayHeap {
    void* data;
    uint32_t capacity;
    ArrayHeap() { BSTArrayHeapAllocator_ctor(this); }
};

// src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
    ArrayCount() { BSTArrayBase_ctor(this); }
};

// src: reasoned name
struct Array {
    ArrayHeap heap;
    ArrayCount count;
};

// src: reasoned name
struct Condition {
    void* data;
    Condition() { TESCondition_ctor(this); }
};

// src: RTTI BGSProcedureTreeConditionalItem
struct ConditionalItemHead {
    void** vtable;
    ConditionalItemHead() { vtable = BGSProcedureTreeConditionalItem_vftable; }
};

// src: RTTI BGSProcedureTreeConditionalItem
struct ConditionalItem : ConditionalItemHead {
    Condition condition;
};

// src: RTTI BGSProcedureTreeBranch
struct BranchHead : ConditionalItem {
    BranchHead() { vtable = BGSProcedureTreeBranch_vftable; }
};

// A procedure tree branch.  src: RTTI BGSProcedureTreeBranch
struct Branch : BranchHead {
    Array children;
    uint32_t flags;

    Branch();
};

Branch::Branch()
    : flags(0)
{
}
}   // namespace ns_BGSProcedureTreeBranch_ctor

// @f4 0x1406b8670
namespace ns_BGSProcedureTreeConditionalItem_ctor {
extern void* BGSProcedureTreeConditionalItem_vftable[];
void TESCondition_ctor(void* apThis);

void** BGSProcedureTreeConditionalItem_ctor(void** apThis)
{
	*apThis = BGSProcedureTreeConditionalItem_vftable;
	TESCondition_ctor(apThis + 1);
	return apThis;
}
}   // namespace ns_BGSProcedureTreeConditionalItem_ctor

// @f4 0x1406b86c0
namespace ns_BGSProcedureTreeRandom_ctor {
// src: PC_PDB_2019 0x1406b86c0

void BSTArrayHeapAllocator_ctor(void* apThis);
void BSTArrayBase_ctor(void* apThis);

class TESCondition
{
public:
    TESCondition();

private:
    uint32_t m_unk00; // +0x00
    uint32_t m_unk04; // +0x04
};

class BGSProcedureTreeConditionalItem
{
public:
    BGSProcedureTreeConditionalItem() {}
    virtual void Unk00();

private:
    TESCondition m_kCondition; // +0x08
};

template <class T>
class BSTArray
{
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&m_kAllocator);
        BSTArrayBase_ctor(&m_kBase);
    }

private:
    BSTArrayHeapAllocator m_kAllocator; // +0x00
    BSTArrayBase m_kBase;               // +0x10
};

class BGSProcedureTreeBranch : public BGSProcedureTreeConditionalItem
{
public:
    BGSProcedureTreeBranch() {}
    virtual void Unk01();

private:
    BSTArray<void*> m_kChildren; // +0x10
};

class BGSProcedureTreeRandom : public BGSProcedureTreeBranch
{
public:
    BGSProcedureTreeRandom();
    virtual void Unk02();

private:
    int32_t m_iUnk28;               // +0x28
    int32_t m_iUnk2c;               // +0x2c
    bool m_bTryEachBeforeRepeating; // +0x30
};

BGSProcedureTreeRandom::BGSProcedureTreeRandom()
    : m_iUnk28(0)
    , m_bTryEachBeforeRepeating(true)
{
}
}   // namespace ns_BGSProcedureTreeRandom_ctor

// @f4 0x1406b87a0
namespace ns_BGSProcedureTreeSequence_ctor {
// The constructor of BGSProcedureTreeSequence: a procedure-tree branch that runs its children one after another.
// src: RTTI (the three vtables it stores)

class TESCondition_1406b87a0 {
public:
    void* head;  // 00
};

void TESCondition_ctor(TESCondition_1406b87a0* a_condition);  // TESCondition's constructor
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);   // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

// The branch's child list: a BSTArray of procedure-tree items.
struct ChildArray {
    ChildArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~ChildArray();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// One item of an AI procedure tree.  src: RTTI
class IProcedureTreeItem {
public:
    virtual void Unk00();
};

// A procedure-tree item with conditions.  src: RTTI
class BGSProcedureTreeConditionalItem : public IProcedureTreeItem {
public:
    BGSProcedureTreeConditionalItem() { TESCondition_ctor(&conditions); }

    TESCondition_1406b87a0 conditions;  // 08
};

// A procedure-tree item with child items.  src: RTTI
class BGSProcedureTreeBranch : public BGSProcedureTreeConditionalItem {
public:
    BGSProcedureTreeBranch() {}

    ChildArray children;  // 10
};

// Runs its children in order.  src: RTTI
class BGSProcedureTreeSequence : public BGSProcedureTreeBranch {
public:
    BGSProcedureTreeSequence();

    uint32_t current;  // 28
};

BGSProcedureTreeSequence::BGSProcedureTreeSequence() : current(0)
{
}
}   // namespace ns_BGSProcedureTreeSequence_ctor

// @f4 0x1406b8890
namespace ns_BGSProcedureTreeSimultaneousExecState_ctor {
// The state's virtual table.  src: reasoned name
extern "C" char BGSProcedureTreeSimultaneousExecState_vftable[];

// Initialises the first sub-record.  src: reasoned name
extern "C" void* BSTArrayHeapAllocator_ctor(void* aField);

// Initialises the second sub-record.  src: reasoned name
extern "C" void* BSTArrayBase_ctor(void* aField);

// The exec state object.  src: reasoned name
struct Self
{
    void* m_pVtbl;        // 0x00
    char m_a08[0x10];     // 0x08
    char m_a18[0x08];     // 0x18
};

// Initialises the simultaneous exec state.
// src: reasoned name
Self* BGSProcedureTreeSimultaneousExecState_ctor(Self* self)
{
    self->m_pVtbl = BGSProcedureTreeSimultaneousExecState_vftable;
    char* sub = (char*)self + 8;
    BSTArrayHeapAllocator_ctor(sub);
    BSTArrayBase_ctor(sub + 0x10);
    return self;
}
}   // namespace ns_BGSProcedureTreeSimultaneousExecState_ctor

// @f4 0x1406b88d0
namespace ns_BGSProcedureTreeStacked_ctor {
struct ConditionList;
struct ArrayHeap;
struct ArrayCount;
void TESCondition_ctor(ConditionList* list) throw();
void BSTArrayHeapAllocator_ctor(ArrayHeap* heap) throw();
void BSTArrayBase_ctor(ArrayCount* count) throw();

// The item's conditions.  src: reasoned name
struct ConditionList {
    void* head;
    ConditionList() { TESCondition_ctor(this); }
};

// The heap block of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayHeap {
    void* data;
    uint32_t capacity;
    ArrayHeap() { BSTArrayHeapAllocator_ctor(this); }
};

// The count of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
    ArrayCount() { BSTArrayBase_ctor(this); }
};

// The branch's children.  src: reasoned name
struct ChildArray {
    ArrayHeap heap;
    ArrayCount count;
};

// src: RTTI
class BGSProcedureTreeConditionalItem {
public:
    BGSProcedureTreeConditionalItem() {}
    virtual ~BGSProcedureTreeConditionalItem();

    ConditionList conditions;
};

// src: RTTI
class BGSProcedureTreeBranch : public BGSProcedureTreeConditionalItem {
public:
    BGSProcedureTreeBranch() {}
    virtual ~BGSProcedureTreeBranch();

    ChildArray children;
};

// src: RTTI
class BGSProcedureTreeStacked : public BGSProcedureTreeBranch {
public:
    BGSProcedureTreeStacked();
    virtual ~BGSProcedureTreeStacked();

    uint32_t unknown028;
};

// src: PC_PDB_2019 0x1406b88d0
BGSProcedureTreeStacked::BGSProcedureTreeStacked()
    : unknown028(0)
{
}
}   // namespace ns_BGSProcedureTreeStacked_ctor

// @f4 0x1406b9000
namespace ns_BSTArray_IProcedureTreeItem_BSTArrayHeapAllocator_dtor {
struct IProcedureTreeItem;  // IProcedureTreeItem
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<IProcedureTreeItem*, BSTArrayHeapAllocator>
struct IProcedureTreeItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_IProcedureTreeItem_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void IProcedureTreeItemPtrArray::BSTArray_IProcedureTreeItem_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_IProcedureTreeItem_BSTArrayHeapAllocator_dtor

// @f4 0x1406b9040
namespace ns_BSTArray_dtor_BGSPackageProcedureSDM {
struct BGSProcedureTreeSimultaneousExecState_ChildInfo;  // BGSProcedureTreeSimultaneousExecState::ChildInfo
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>
struct BGSProcedureTreeSimultaneousExecState_ChildInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BGSPackageProcedureSDM();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureTreeSimultaneousExecState_ChildInfoArray::BSTArray_dtor_BGSPackageProcedureSDM()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BGSPackageProcedureSDM

// @f4 0x1406b93e0
namespace ns_BSTScatterTableBase_dtor_BGSPackageProcedureSDM {
class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

struct Entry {
    BSFixedString key;
    uint64_t unk08;
    void* ptr10;
};

extern "C" void BSTScatterTableKernel_NoOpFunctor_BSFixedString_IBSTCreator_IProcedureTreeExecState(Entry* entry, uint64_t* out);

struct Map {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10[769];
    Entry* items;

    void BSTScatterTableBase_dtor_BGSPackageProcedureSDM();
};

void Map::BSTScatterTableBase_dtor_BGSPackageProcedureSDM() {
    Entry* cur = items;
    if (cur != nullptr) {
        uint32_t n = count;
        if (n != 0) {
            do {
                --n;
                if (cur->ptr10 != nullptr) {
                    BSTScatterTableKernel_NoOpFunctor_BSFixedString_IBSTCreator_IProcedureTreeExecState(cur, &cur->unk08);
                    cur->ptr10 = nullptr;
                    cur->key.~BSFixedString();
                }
                ++cur;
            } while (n != 0);
        }
        count = 0;
        unk08 = 0;
        items = nullptr;
        unk0c = 0;
    } else {
        count = 0;
        unk08 = 0;
        unk0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSPackageProcedureSDM

// @f4 0x1406b9480
namespace ns_BSTScatterTableBase_dtor_BGSPackageProcedureSDM_2 {
struct NamedScatterEntry;

// One slot of the table: a BSFixedString key, its value and the chain link.
struct NamedScatterEntry {
    const char* key;
    void* value;
    NamedScatterEntry* next;
};

// A scatter table keyed by BSFixedString whose slots live in a fixed inline buffer.
struct NamedScatterTable {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    char storage[0x308];
    NamedScatterEntry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BSFixedString_IBSTCreator_IProcedureTreeItem(NamedScatterEntry* entry, void** value);
void BSFixedString_dtor(NamedScatterEntry* key);  // BSFixedString destructor

// src: reasoned name (destroys every used slot and empties the table)
void BSTScatterTableBase_dtor_BGSPackageProcedureSDM_2(NamedScatterTable* table)
{
    NamedScatterEntry* entry = table->entries;
    if (entry) {
        uint32_t count = table->capacity;
        while (count) {
            --count;
            if (entry->next) {
                BSTScatterTableKernel_NoOpFunctor_BSFixedString_IBSTCreator_IProcedureTreeItem(entry, &entry->value);
                entry->next = 0;
                BSFixedString_dtor(entry);
            }
            ++entry;
        }
        table->capacity = 0;
        table->free = 0;
        table->entries = 0;
        table->lastFree = 0;
    } else {
        table->capacity = 0;
        table->free = 0;
        table->lastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSPackageProcedureSDM_2

// @f4 0x1406b9620
namespace ns_BGSProcedureTreeConditionalItem_dtor {
// Object with the vtable pointer at 0 and a stored member at 0x8.
struct ImplObject {
    void* vtable;
    char storage_0008;
};

extern char BGSProcedureTreeConditionalItem_vftable;
extern char IProcedureTreeItem_vftable;
void TESCondition_dtor(void* storage);

// Destroys the stored member, then leaves the object with the base vtable.
void BGSProcedureTreeConditionalItem_dtor(ImplObject* object) {
    object->vtable = &BGSProcedureTreeConditionalItem_vftable;
    TESCondition_dtor(&object->storage_0008);
    object->vtable = &IProcedureTreeItem_vftable;
}
}   // namespace ns_BGSProcedureTreeConditionalItem_dtor

// @f4 0x1406b9650
namespace ns_BGSProcedureTreeOneChildExecState_dtor {
extern "C" void* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM();
extern "C" void* BSTFactoryManager_GetFactory_BGSPackageProcedureSDM(void* self, void* arg);
extern "C" void* BGSProcedureTreeOneChildExecState_vftable;
extern "C" void* IProcedureTreeExecState_vftable;

struct Cls {
    void* vtable;
    void* unk08;
};

extern "C" void BGSProcedureTreeOneChildExecState_dtor(Cls* self)
{
    void* rsi = self->unk08;
    self->vtable = &BGSProcedureTreeOneChildExecState_vftable;
    if (rsi != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(rsi);
        void* rbx = reinterpret_cast<void*(*)(void*)>(vtbl[5])(rsi);
        void* rax = BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM();
        void* result = BSTFactoryManager_GetFactory_BGSPackageProcedureSDM(rax, rbx);
        if (result != nullptr) {
            void** vtbl2 = *reinterpret_cast<void***>(result);
            reinterpret_cast<void(*)(void*, void*)>(vtbl2[2])(result, rsi);
        }
    }
    self->unk08 = nullptr;
    self->vtable = &IProcedureTreeExecState_vftable;
}
}   // namespace ns_BGSProcedureTreeOneChildExecState_dtor

// @f4 0x1406b96e0
namespace ns_BGSProcedureTreeRandomExecState_dtor {
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// A BSTArray: the heap block, then the count.  src: modding community (BSTArray layout)
struct HeapArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    // Frees the block and tears both halves down.
    void Destroy()
    {
        if (heap.data) {
            heap.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&heap);
    }
};

// An object whose array sits at +0x18.  src: reasoned name
struct ArrayOwner {
    char unknown000[0x18];
    HeapArray array;

    void BGSProcedureTreeRandomExecState_dtor();
};

void BGSProcedureTreeOneChildExecState_dtor(ArrayOwner* owner);

// Tears the array down, then runs the base teardown.
void ArrayOwner::BGSProcedureTreeRandomExecState_dtor()
{
    array.Destroy();
    BGSProcedureTreeOneChildExecState_dtor(this);
}
}   // namespace ns_BGSProcedureTreeRandomExecState_dtor

// @f4 0x1406b9870
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM {
class IAIWorldLocation;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSAIWorldLocationInteriorCell, BGSAIWorldLocationFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IAIWorldLocation>* AutoRegisterCreator_BGSAIWorldLocationInteriorCell_ScalarDeletingDestructor(IBSTCreator<IAIWorldLocation>* creator, uint32_t flags)
{
    creator->IBSTCreator<IAIWorldLocation>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM

// @f4 0x1406b98c0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_2 {
// IBSTCreator<IAIWorldLocation> vftable, addressed directly (checker compares resolved addresses).
extern char IBSTCreator_IAIWorldLocation_vftable;

extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* vtbl;         // +0x00

    Cls* AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM(int flags);
};

Cls* Cls::AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM(int flags)
{
    vtbl = &IBSTCreator_IAIWorldLocation_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_2

// @f4 0x1406b9910
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_3 {
class IAIWorldLocation;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSAIWorldLocationPrimitive, BGSAIWorldLocationFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IAIWorldLocation>* AutoRegisterCreator_BGSAIWorldLocationPrimitive_ScalarDeletingDestructor(IBSTCreator<IAIWorldLocation>* creator, uint32_t flags)
{
    creator->IBSTCreator<IAIWorldLocation>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_3

// @f4 0x1406b9960
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_4 {
class IAIWorldLocation;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSAIWorldLocationRefRadius, BGSAIWorldLocationFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IAIWorldLocation>* AutoRegisterCreator_BGSAIWorldLocationRefRadius_ScalarDeletingDestructor(IBSTCreator<IAIWorldLocation>* creator, uint32_t flags)
{
    creator->IBSTCreator<IAIWorldLocation>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_4

// @f4 0x1406b99b0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_5 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureAcquireExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureAcquireExecState_BGSProcedureTreeExecStateFactory_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* object, uint32_t flags)
{
    object->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_5

// @f4 0x1406b9a00
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_6 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureActivateExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureActivateExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_6

// @f4 0x1406b9a50
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_7 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureDialogueActivateExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureDialogueActivateExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_7

// @f4 0x1406b9aa0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_8 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureDialogueExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureDialogueExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_8

// @f4 0x1406b9af0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_9 {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* object, bool aligned);

class IProcedureTreeExecState;

template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
    virtual T* Create() = 0;
};

class ProcedureTreeExecStateCreator : public IBSTCreator<IProcedureTreeExecState>
{
public:
    virtual ~ProcedureTreeExecStateCreator() {}
    virtual IProcedureTreeExecState* Create() { return 0; }
};

ProcedureTreeExecStateCreator* AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_2(ProcedureTreeExecStateCreator* creator, unsigned int flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, creator, false);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_9

// @f4 0x1406b9b40
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_10 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: reasoned name (an exec-state creator scalar deleting destructor; the base IBSTCreator destructor is inline)
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_3(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_10

// @f4 0x1406b9b90
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_11 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureEscortExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureEscortExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_11

// @f4 0x1406b9be0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_12 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureFindExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureFindExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_12

// @f4 0x1406b9c30
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_13 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureFleeExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureFleeExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_13

// @f4 0x1406b9c80
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_14 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureFlightGrabExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureFlightGrabExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_14

// @f4 0x1406b9cd0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_15 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureFollowExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureFollowExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_15

// @f4 0x1406b9d20
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_16 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureGuardExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureGuardExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_16

// @f4 0x1406b9d70
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_17 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureHeadtrackExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureHeadtrackExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_17

// @f4 0x1406b9dc0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_18 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureHoldPositionExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureHoldPositionExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_18

// @f4 0x1406b9e10
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_19 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI (AutoRegisterCreator<BGSProcedureHoverExecState, BGSProcedureTreeExecStateFactory> vtable slot 0, the
// scalar deleting destructor)
IBSTCreator<IProcedureTreeExecState>* HoverExecStateCreator_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_19

// @f4 0x1406b9e60
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_20 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureKeepAnEyeOnExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureKeepAnEyeOnExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_20

// @f4 0x1406b9eb0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_21 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureLockUnlockExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureLockUnlockExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_21

// @f4 0x1406b9f00
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_22 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureOrbitExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureOrbitExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_22

// @f4 0x1406b9f50
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_23 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedurePatrolExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedurePatrolExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_23

// @f4 0x1406b9fa0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_24 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedurePlayIdleExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedurePlayIdleExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_24

// @f4 0x1406b9ff0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_25 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_4(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_IProcedureTreeExecState_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_25

// @f4 0x1406ba040
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_26 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureSandboxExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureSandboxExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_26

// @f4 0x1406ba090
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_27 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureSayExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureSayExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_27

// @f4 0x1406ba0e0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_28 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI (AutoRegisterCreator<BGSProcedureSitSleepExecState, BGSProcedureTreeExecStateFactory> vtable slot 0, the
// scalar deleting destructor)
IBSTCreator<IProcedureTreeExecState>* SitSleepExecStateCreator_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_28

// @f4 0x1406ba130
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_29 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureStayAwayExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureStayAwayExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_29

// @f4 0x1406ba180
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_30 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureTravelExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureTravelExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_30

// @f4 0x1406ba1d0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_31 {
class IProcedureTreeItem;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureTreeProcedure, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeItem>* AutoRegisterCreator_BGSProcedureTreeProcedure_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeItem>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeItem>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_31

// @f4 0x1406ba220
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_32 {
class IProcedureTreeItem;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureTreeRandom, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeItem>* AutoRegisterCreator_BGSProcedureTreeRandom_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeItem>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeItem>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_32

// @f4 0x1406ba270
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_33 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureTreeRandomExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureTreeRandomExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_33

// @f4 0x1406ba2c0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_34 {
class IProcedureTreeItem;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureTreeSequence, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeItem>* AutoRegisterCreator_BGSProcedureTreeSequence_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeItem>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeItem>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_34

// @f4 0x1406ba310
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_35 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureTreeSequenceExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureTreeSequenceExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_35

// @f4 0x1406ba360
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_36 {
class IProcedureTreeItem;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureTreeSimultaneous, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeItem>* AutoRegisterCreator_BGSProcedureTreeSimultaneous_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeItem>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeItem>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_36

// @f4 0x1406ba3b0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_37 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureTreeSimultaneousExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureTreeSimultaneousExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_37

// @f4 0x1406ba400
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_38 {
class IProcedureTreeItem;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureTreeStacked, BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeItem>* AutoRegisterCreator_BGSProcedureTreeStacked_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeItem>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeItem>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_38

// @f4 0x1406ba450
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_39 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureTreeStackedExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureTreeStackedExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_39

// @f4 0x1406ba4a0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_40 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureUseIdleMarkerExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureUseIdleMarkerExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_40

// @f4 0x1406ba4f0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_41 {
extern "C" void MemoryManager_UpdateInitState(void *pool, int *state);
extern "C" void MemoryManager_Deallocate(void *pool, void *item, unsigned int mode);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" unsigned char MemoryManager_Instance_cbuffer[8];
extern "C" char IBSTCreator_IProcedureTreeExecState_vftable;

struct CreatorStub
{
    // src: RTTI vtable ??_7?$IBSTCreator@VIProcedureTreeExecState@@@@6B@ - IBSTCreatorDestructor
    // block through the shared pool when the low bit of the flag asks for it.
    void *IBSTCreatorDestructor_IProcedureTreeExecState(unsigned char flag);
};

void *CreatorStub::IBSTCreatorDestructor_IProcedureTreeExecState(unsigned char flag)
{
    *(void **)this = &IBSTCreator_IProcedureTreeExecState_vftable;

    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }

    return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_41

// @f4 0x1406ba540
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_42 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureUseWeaponExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureUseWeaponExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_42

// @f4 0x1406ba590
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_43 {
struct ProcedureStateCreator
{
    const void* dispatch;

    ProcedureStateCreator* AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_5(uint32_t flags);
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* const IBSTCreator_IProcedureTreeExecState_vftable[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

ProcedureStateCreator* ProcedureStateCreator::AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_5(uint32_t flags)
{
    dispatch = IBSTCreator_IProcedureTreeExecState_vftable;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_43

// @f4 0x1406ba5e0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_44 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureWanderExecState, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterCreator_BGSProcedureWanderExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_44

// @f4 0x1406ba630
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM {
extern "C" void MemoryManager_UpdateInitState(void *pool, int *state);
extern "C" void MemoryManager_Deallocate(void *pool, void *item, unsigned int mode);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" unsigned char MemoryManager_Instance_cbuffer[8];
extern "C" char IBSTCreator_IAIWorldLocation_vftable;

struct CreatorStub
{
    // src: RTTI vtable ??_7?$IBSTCreator@VIAIWorldLocation@@@@6B@ - IBSTCreatorDestructor
    // block through the shared pool when the low bit of the flag asks for it.
    void *IBSTCreatorDestructor_IAIWorldLocation(unsigned char flag);
};

void *CreatorStub::IBSTCreatorDestructor_IAIWorldLocation(unsigned char flag)
{
    *(void **)this = &IBSTCreator_IAIWorldLocation_vftable;

    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }

    return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM

// @f4 0x1406ba680
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_2 {
class IAIWorldLocation;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationPointRadius, IAIWorldLocation>, BGSAIWorldLocationFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IAIWorldLocation>* AutoRegisterFactory_BSTDerivedCreator_BGSAIWorldLocationPointRadius_IAIWorldLocation_ScalarDeletingDestructor(IBSTCreator<IAIWorldLocation>* object, uint32_t flags)
{
    object->IBSTCreator<IAIWorldLocation>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_2

// @f4 0x1406ba6d0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_3 {
class IAIWorldLocation;

template <class Product>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

struct WorldLocationCreator : IBSTCreator<IAIWorldLocation>
{
    WorldLocationCreator* AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM(uint32_t deletionFlags);
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

WorldLocationCreator* WorldLocationCreator::AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM(uint32_t deletionFlags)
{
    IBSTCreator<IAIWorldLocation>::~IBSTCreator();
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_3

// @f4 0x1406ba720
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_4 {
class IAIWorldLocation;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSAIWorldLocationRefRadius, IAIWorldLocation>, BGSAIWorldLocationFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IAIWorldLocation>* AutoRegisterFactory_BSTDerivedCreator_BGSAIWorldLocationRefRadius_IAIWorldLocation_ScalarDeletingDestructor(IBSTCreator<IAIWorldLocation>* object, uint32_t flags)
{
    object->IBSTCreator<IAIWorldLocation>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_4

// @f4 0x1406ba770
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_5 {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

class IProcedureTreeExecState;

// Factory interface that creates objects of a base type.  src: RTTI
template <class Base>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
    virtual Base* Create() = 0;
};

// Creator of the acquire procedure execution state (BSTDerivedCreator, RTTI).
class AcquireExecStateCreator : public IBSTCreator<IProcedureTreeExecState>
{
public:
    IProcedureTreeExecState* Create();

    AcquireExecStateCreator* AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_2(uint32_t flags);
};

// Deleting destructor: tears down to the creator interface and frees the object when asked to.
AcquireExecStateCreator* AcquireExecStateCreator::AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_2(uint32_t flags)
{
    this->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_5

// @f4 0x1406ba7c0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_6 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSProcedureActivateExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterFactory_BSTDerivedCreator_BGSProcedureActivateExecState_IProcedureTreeExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* object, uint32_t flags)
{
    object->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_6

// @f4 0x1406ba810
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_7 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogueActivateExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterFactory_BSTDerivedCreator_BGSProcedureDialogueActivateExecState_IProcedureTreeExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* object, uint32_t flags)
{
    object->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_7

// @f4 0x1406ba860
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_8 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogueExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterFactory_BSTDerivedCreator_BGSProcedureDialogueExecState_IProcedureTreeExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* object, uint32_t flags)
{
    object->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_8

// @f4 0x1406ba8b0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_9 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDoneExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterFactory_BSTDerivedCreator_BGSProcedureDoneExecState_IProcedureTreeExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* object, uint32_t flags)
{
    object->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_9

// @f4 0x1406ba900
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_10 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSProcedureEatExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterFactory_BSTDerivedCreator_BGSProcedureEatExecState_IProcedureTreeExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* object, uint32_t flags)
{
    object->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_10

// @f4 0x1406ba950
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_11 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSProcedureEscortExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterFactory_BSTDerivedCreator_BGSProcedureEscortExecState_IProcedureTreeExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* object, uint32_t flags)
{
    object->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_11

// @f4 0x1406ba9a0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_12 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFindExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterFactory_BSTDerivedCreator_BGSProcedureFindExecState_IProcedureTreeExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* object, uint32_t flags)
{
    object->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_12

// @f4 0x1406ba9f0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_13 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_3(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_IProcedureTreeExecState_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_13

// @f4 0x1406baa40
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_14 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFlightGrabExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterFactory_BSTDerivedCreator_BGSProcedureFlightGrabExecState_IProcedureTreeExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* object, uint32_t flags)
{
    object->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_14

// @f4 0x1406baa90
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_15 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFollowExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterFactory_BSTDerivedCreator_BGSProcedureFollowExecState_IProcedureTreeExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* object, uint32_t flags)
{
    object->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_15

// @f4 0x1406baae0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_16 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSProcedureGuardExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterFactory_BSTDerivedCreator_BGSProcedureGuardExecState_IProcedureTreeExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* object, uint32_t flags)
{
    object->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_16

// @f4 0x1406bab30
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_17 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHeadtrackExecState, IProcedureTreeExecState>, BGSProcedureTreeExecStateFactory>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* AutoRegisterFactory_BSTDerivedCreator_BGSProcedureHeadtrackExecState_IProcedureTreeExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* object, uint32_t flags)
{
    object->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_17

// @f4 0x1406bab80
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_18 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_4(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_IProcedureTreeExecState_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_18

// @f4 0x1406babd0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_19 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_5(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_IProcedureTreeExecState_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_19

// @f4 0x1406bac20
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_20 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_6(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_IProcedureTreeExecState_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_20

// @f4 0x1406bac70
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_21 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_7(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_IProcedureTreeExecState_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_21

// @f4 0x1406bacc0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_22 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_8(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_IProcedureTreeExecState_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_22

// @f4 0x1406bad10
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_23 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_9(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_IProcedureTreeExecState_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_23

// @f4 0x1406bad60
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_24 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_10(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_IProcedureTreeExecState_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_24

// @f4 0x1406badb0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_25 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_11(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_IProcedureTreeExecState_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_25

// @f4 0x1406bae00
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_26 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_12(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_IProcedureTreeExecState_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_26

// @f4 0x1406bae50
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_27 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_13(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_IProcedureTreeExecState_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}

}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_27

// @f4 0x1406baea0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_28 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_14(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_IProcedureTreeExecState_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}

}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_28

// @f4 0x1406baef0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_29 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_15(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_IProcedureTreeExecState_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}

}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_29

// @f4 0x1406baf40
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_30 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_16(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_IProcedureTreeExecState_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}

}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_30

// @f4 0x1406baf90
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_31 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedureTreeItem_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_17(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_IProcedureTreeItem_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}

}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_31

// @f4 0x1406bafe0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_32 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedureTreeItem_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_18(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_IProcedureTreeItem_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}

}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_32

// @f4 0x1406bb030
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_33 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_19(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_IProcedureTreeExecState_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_33

// @f4 0x1406bb080
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_34 {
struct MemoryManager;

struct ProcedureTreeFactory
{
    const void* dispatch;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* const IBSTCreator_IProcedureTreeItem_vftable[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* object, bool aligned);

ProcedureTreeFactory* AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_20(ProcedureTreeFactory* factory, uint32_t deleteFlags)
{
    factory->dispatch = IBSTCreator_IProcedureTreeItem_vftable;
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, factory, false);
    }
    return factory;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_34

// @f4 0x1406bb0d0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_35 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_21(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_IProcedureTreeExecState_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_35

// @f4 0x1406bb120
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_36 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedureTreeItem_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_22(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_IProcedureTreeItem_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_36

// @f4 0x1406bb170
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_37 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_23(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_IProcedureTreeExecState_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_37

// @f4 0x1406bb1c0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_38 {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* IBSTCreator_IProcedureTreeItem_vftable[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct ProcedureTreeCreator
{
    const void** vtable;

    ProcedureTreeCreator* AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_24(uint8_t deleteFlags);
};

ProcedureTreeCreator* ProcedureTreeCreator::AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_24(uint8_t deleteFlags)
{
    vtable = IBSTCreator_IProcedureTreeItem_vftable;
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_38

// @f4 0x1406bb210
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_39 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_25(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_IProcedureTreeExecState_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_39

// @f4 0x1406bb260
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_40 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_26(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_IProcedureTreeExecState_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_40

// @f4 0x1406bb2b0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_41 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_27(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_IProcedureTreeExecState_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_41

// @f4 0x1406bb300
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_42 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_28(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_IProcedureTreeExecState_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_42

// @f4 0x1406bb350
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_43 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_29(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_IProcedureTreeExecState_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_43

// @f4 0x1406bb3a0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_44 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_30(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_IProcedureTreeExecState_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageProcedureSDM_44

// @f4 0x1406bb3f0
namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSPackageProcedureSDM {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSTypedItem_scalar_deleting_dtor_BGSPackageProcedureSDM(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IProcedureTreeExecState_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}

}   // namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSPackageProcedureSDM

// @f4 0x1406bb440
namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSPackageProcedureSDM_2 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSTypedItem_scalar_deleting_dtor_BGSPackageProcedureSDM_2(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IProcedureTreeExecState_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}

}   // namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSPackageProcedureSDM_2

// @f4 0x1406bb490
namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSPackageProcedureSDM_3 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSTypedItem_scalar_deleting_dtor_BGSPackageProcedureSDM_3(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IProcedureTreeExecState_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}

}   // namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSPackageProcedureSDM_3

// @f4 0x1406bb4e0
namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSPackageProcedureSDM_4 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSTypedItem_scalar_deleting_dtor_BGSPackageProcedureSDM_4(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IProcedureTreeExecState_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}

}   // namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSPackageProcedureSDM_4

// @f4 0x1406bb530
namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSPackageProcedureSDM_5 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSTypedItem_scalar_deleting_dtor_BGSPackageProcedureSDM_5(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IProcedureTreeExecState_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}

}   // namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSPackageProcedureSDM_5

// @f4 0x1406bb580
namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSPackageProcedureSDM_6 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSTypedItem_scalar_deleting_dtor_BGSPackageProcedureSDM_6(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IProcedureTreeExecState_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}

}   // namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSPackageProcedureSDM_6

// @f4 0x1406bb5d0
namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSPackageProcedureSDM_7 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSTypedItem_scalar_deleting_dtor_BGSPackageProcedureSDM_7(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IProcedureTreeExecState_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}

}   // namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSPackageProcedureSDM_7

// @f4 0x1406bb620
namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSPackageProcedureSDM_8 {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSProcedureTreeBranch_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSTypedItem_scalar_deleting_dtor_BGSPackageProcedureSDM_8(void* object, uint32_t flags)
{
    BGSProcedureTreeBranch_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSPackageProcedureSDM_8

// @f4 0x1406bb680
namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSPackageProcedureSDM_9 {
// Virtual slot 0 (scalar deleting destructor) of a procedure-tree exec state item: destroys the object and, when
// bit 0 of a_flags is set, returns its memory to the pooled heap.

struct HeapPool
{
	void MemoryManager_UpdateInitState(int32_t* a_initState);
	void MemoryManager_Deallocate(void* a_memory, int32_t a_flags);
};

extern HeapPool MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

struct PooledObject
{
	void BGSProcedureTreeOneChildExecState_dtor();
	PooledObject* BGSTypedItem_scalar_deleting_dtor_BGSPackageProcedureSDM_9(uint32_t a_flags);

	uint64_t unk00;  // 00
};

PooledObject* PooledObject::BGSTypedItem_scalar_deleting_dtor_BGSPackageProcedureSDM_9(uint32_t a_flags)
{
	BGSProcedureTreeOneChildExecState_dtor();
	if (a_flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(this, 0);
	}
	return this;
}
}   // namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSPackageProcedureSDM_9

// @f4 0x1406bb6e0
namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSPackageProcedureSDM_10 {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSProcedureTreeBranch_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSTypedItem_scalar_deleting_dtor_BGSPackageProcedureSDM_10(void* object, uint32_t flags)
{
    BGSProcedureTreeBranch_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSPackageProcedureSDM_10

// @f4 0x1406bb740
namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSPackageProcedureSDM_11 {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSProcedureTreeOneChildExecState_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSTypedItem_scalar_deleting_dtor_BGSPackageProcedureSDM_11(void* object, uint32_t flags)
{
    BGSProcedureTreeOneChildExecState_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSPackageProcedureSDM_11

// @f4 0x1406bb7a0
namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSPackageProcedureSDM_12 {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSProcedureTreeBranch_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSTypedItem_scalar_deleting_dtor_BGSPackageProcedureSDM_12(void* object, uint32_t flags)
{
    BGSProcedureTreeBranch_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSPackageProcedureSDM_12

// @f4 0x1406bb800
namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSPackageProcedureSDM_13 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSTypedItem_scalar_deleting_dtor_BGSPackageProcedureSDM_13(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IProcedureTreeExecState_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}

}   // namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSPackageProcedureSDM_13

// @f4 0x1406bb850
namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSPackageProcedureSDM_14 {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSProcedureTreeBranch_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSTypedItem_scalar_deleting_dtor_BGSPackageProcedureSDM_14(void* object, uint32_t flags)
{
    BGSProcedureTreeBranch_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSPackageProcedureSDM_14

// @f4 0x1406bb8b0
namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSPackageProcedureSDM_15 {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSProcedureTreeOneChildExecState_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSTypedItem_scalar_deleting_dtor_BGSPackageProcedureSDM_15(void* object, uint32_t flags)
{
    BGSProcedureTreeOneChildExecState_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSPackageProcedureSDM_15

// @f4 0x1406bb910
namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSPackageProcedureSDM_16 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSTypedItem_scalar_deleting_dtor_BGSPackageProcedureSDM_16(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IProcedureTreeExecState_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}

}   // namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSPackageProcedureSDM_16

// @f4 0x1406bb960
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM {
class IAIWorldLocation;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI (BSTDerivedCreator<BGSAIWorldLocationInteriorCell, IAIWorldLocation> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IAIWorldLocation>* BSTDerivedCreator_BGSAIWorldLocationInteriorCell_ScalarDeletingDestructor(IBSTCreator<IAIWorldLocation>* creator, uint32_t flags)
{
    creator->IBSTCreator<IAIWorldLocation>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM

// @f4 0x1406bb9b0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_2 {
class IAIWorldLocation;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI (BSTDerivedCreator<BGSAIWorldLocationPointRadius, IAIWorldLocation> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IAIWorldLocation>* BSTDerivedCreator_BGSAIWorldLocationPointRadius_ScalarDeletingDestructor(IBSTCreator<IAIWorldLocation>* creator, uint32_t flags)
{
    creator->IBSTCreator<IAIWorldLocation>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_2

// @f4 0x1406bba00
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_3 {
class IAIWorldLocation;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI (BSTDerivedCreator<BGSAIWorldLocationPrimitive, IAIWorldLocation> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IAIWorldLocation>* BSTDerivedCreator_BGSAIWorldLocationPrimitive_ScalarDeletingDestructor(IBSTCreator<IAIWorldLocation>* creator, uint32_t flags)
{
    creator->IBSTCreator<IAIWorldLocation>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_3

// @f4 0x1406bba50
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_4 {
class IAIWorldLocation;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI (BSTDerivedCreator<BGSAIWorldLocationRefRadius, IAIWorldLocation> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IAIWorldLocation>* BSTDerivedCreator_BGSAIWorldLocationRefRadius_ScalarDeletingDestructor(IBSTCreator<IAIWorldLocation>* creator, uint32_t flags)
{
    creator->IBSTCreator<IAIWorldLocation>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_4

// @f4 0x1406bbaa0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_5 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI (BSTDerivedCreator<BGSProcedureAcquireExecState, IProcedureTreeExecState> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureAcquireExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_5

// @f4 0x1406bbaf0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_6 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI (BSTDerivedCreator<BGSProcedureActivateExecState, IProcedureTreeExecState> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureActivateExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_6

// @f4 0x1406bbb40
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_7 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI (BSTDerivedCreator<BGSProcedureDialogueActivateExecState, IProcedureTreeExecState> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureDialogueActivateExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_7

// @f4 0x1406bbb90
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_8 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI (BSTDerivedCreator<BGSProcedureDialogueExecState, IProcedureTreeExecState> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureDialogueExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_8

// @f4 0x1406bbbe0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_9 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI (BSTDerivedCreator<BGSProcedureDoneExecState, IProcedureTreeExecState> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureDoneExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_9

// @f4 0x1406bbc30
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_10 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI (BSTDerivedCreator<BGSProcedureEatExecState, IProcedureTreeExecState> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureEatExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_10

// @f4 0x1406bbc80
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_11 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI (BSTDerivedCreator<BGSProcedureEscortExecState, IProcedureTreeExecState> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureEscortExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_11

// @f4 0x1406bbcd0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_12 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI (BSTDerivedCreator<BGSProcedureFindExecState, IProcedureTreeExecState> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureFindExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_12

// @f4 0x1406bbd20
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_13 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI (BSTDerivedCreator<BGSProcedureFleeExecState, IProcedureTreeExecState> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureFleeExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_13

// @f4 0x1406bbd70
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_14 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureFlightGrabExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureFlightGrabExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_14

// @f4 0x1406bbdc0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_15 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureFollowExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureFollowExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_15

// @f4 0x1406bbe10
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_16 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureGuardExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureGuardExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_16

// @f4 0x1406bbe60
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_17 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureHeadtrackExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureHeadtrackExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_17

// @f4 0x1406bbeb0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_18 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureHoldPositionExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureHoldPositionExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_18

// @f4 0x1406bbf00
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_19 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureHoverExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureHoverExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_19

// @f4 0x1406bbf50
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_20 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureKeepAnEyeOnExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureKeepAnEyeOnExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_20

// @f4 0x1406bbfa0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_21 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureLockUnlockExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureLockUnlockExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_21

// @f4 0x1406bbff0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_22 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureOrbitExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureOrbitExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_22

// @f4 0x1406bc040
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_23 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedurePatrolExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedurePatrolExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_23

// @f4 0x1406bc090
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_24 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedurePlayIdleExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedurePlayIdleExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_24

// @f4 0x1406bc0e0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_25 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureRangeExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureRangeExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_25

// @f4 0x1406bc130
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_26 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureSandboxExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureSandboxExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_26

// @f4 0x1406bc180
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_27 {
class IProcedureTreeExecState;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);

inline void ReleaseMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    IBSTCreator* BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM(uint8_t deleteFlags)
    {
        this->IBSTCreator::~IBSTCreator();
        if (deleteFlags & 1)
        {
            ReleaseMemory(this);
        }
        return this;
    }
};

template class IBSTCreator<IProcedureTreeExecState>;
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_27

// @f4 0x1406bc1d0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_28 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureSitSleepExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureSitSleepExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_28

// @f4 0x1406bc220
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_29 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureStayAwayExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureStayAwayExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_29

// @f4 0x1406bc270
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_30 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureTravelExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureTravelExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_30

// @f4 0x1406bc2c0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_31 {
class IProcedureTreeItem;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureTreeProcedure, IProcedureTreeItem>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeItem>* BSTDerivedCreator_BGSProcedureTreeProcedure_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeItem>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeItem>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_31

// @f4 0x1406bc310
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_32 {
struct CreatorDispatch;
struct MemoryManager;

extern const CreatorDispatch IBSTCreator_IProcedureTreeItem_vftable;
extern int32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

struct RandomProcedureCreator {
    const CreatorDispatch* dispatch;

    RandomProcedureCreator* BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_2(uint32_t destructionFlags);
};

RandomProcedureCreator* RandomProcedureCreator::BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_2(uint32_t destructionFlags)
{
    dispatch = &IBSTCreator_IProcedureTreeItem_vftable;
    if (destructionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_32

// @f4 0x1406bc360
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_33 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureTreeRandomExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureTreeRandomExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_33

// @f4 0x1406bc3b0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_34 {
class IProcedureTreeItem;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureTreeSequence, IProcedureTreeItem>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeItem>* BSTDerivedCreator_BGSProcedureTreeSequence_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeItem>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeItem>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_34

// @f4 0x1406bc400
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_35 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureTreeSequenceExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureTreeSequenceExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_35

// @f4 0x1406bc450
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_36 {
class IProcedureTreeItem;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureTreeSimultaneous, IProcedureTreeItem>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeItem>* BSTDerivedCreator_BGSProcedureTreeSimultaneous_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeItem>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeItem>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_36

// @f4 0x1406bc4a0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_37 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureTreeSimultaneousExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureTreeSimultaneousExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_37

// @f4 0x1406bc4f0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_38 {
class IProcedureTreeItem;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureTreeStacked, IProcedureTreeItem>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeItem>* BSTDerivedCreator_BGSProcedureTreeStacked_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeItem>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeItem>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_38

// @f4 0x1406bc540
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_39 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureTreeStackedExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureTreeStackedExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_39

// @f4 0x1406bc590
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_40 {
class IProcedureTreeExecState;

// The creator interface for one product type.  src: RTTI
template <class T>
struct IBSTCreator {
    const void* const* vtable;
};

struct HeapManager;

extern const void* IBSTCreator_IProcedureTreeExecState_vftable[];
extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(HeapManager* manager, int* state);
void MemoryManager_Deallocate(HeapManager* manager, void* memory, bool aligned);

// Scalar deleting destructor of an exec-state creator: resets the vtable to the interface and frees the object when asked.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_3(IBSTCreator<IProcedureTreeExecState>* creator, unsigned int flags)
{
    creator->vtable = IBSTCreator_IProcedureTreeExecState_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, creator, false);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_40

// @f4 0x1406bc5e0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_41 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureUseMagicExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureUseMagicExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_41

// @f4 0x1406bc630
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_42 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureUseWeaponExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureUseWeaponExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_42

// @f4 0x1406bc680
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_43 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureWaitExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureWaitExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_43

// @f4 0x1406bc6d0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_44 {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureWanderExecState, IProcedureTreeExecState>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedureTreeExecState>* BSTDerivedCreator_BGSProcedureWanderExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageProcedureSDM_44

// @f4 0x1406bc720
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSPackageProcedureSDM {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSPackageProcedureSDM(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSPackageProcedureSDM

// @f4 0x1406bc780
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSPackageProcedureSDM_2 {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

extern "C" void BSFixedString_dtor(void* string);
extern "C" void MemoryManager_UpdateInitState(char* buffer, unsigned* fence);
extern "C" void MemoryManager_Deallocate(char* buffer, void* block, bool freeIt);

struct ProcedureItemCreatorEntry
{
	void* Key;
	void* Value;
	ProcedureItemCreatorEntry* pNext;
};

// BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedureTreeItem> const *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor' // src: PDB 1.10.155
ProcedureItemCreatorEntry* BSTScatterTableEntry_scalar_deleting_dtor_BGSPackageProcedureSDM_2(ProcedureItemCreatorEntry* entry, int flags)
{
	entry->pNext = nullptr;
	BSFixedString_dtor(entry);
	if (flags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState((char*)MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate((char*)MemoryManager_Instance_cbuffer, entry, false);
	}
	return entry;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSPackageProcedureSDM_2

// @f4 0x1406bc7e0
namespace ns_IBSTCreator_IAIWorldLocation_scalar_deleting_dtor {
class IAIWorldLocation;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI (IBSTCreator<IAIWorldLocation> vtable slot 0, the scalar deleting destructor)
IBSTCreator<IAIWorldLocation>* IBSTCreator_IAIWorldLocation_ScalarDeletingDestructor(IBSTCreator<IAIWorldLocation>* creator, uint32_t flags)
{
    creator->IBSTCreator<IAIWorldLocation>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_IBSTCreator_IAIWorldLocation_scalar_deleting_dtor

// @f4 0x1406bc830
namespace ns_IBSTCreator_IProcedureTreeExecState_scalar_deleting_dtor {
class IProcedureTreeExecState;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI (IBSTCreator<IProcedureTreeExecState> vtable slot 0, the scalar deleting destructor)
IBSTCreator<IProcedureTreeExecState>* IBSTCreator_IProcedureTreeExecState_ScalarDeletingDestructor(IBSTCreator<IProcedureTreeExecState>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedureTreeExecState>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_IBSTCreator_IProcedureTreeExecState_scalar_deleting_dtor

// @f4 0x1406bc880
namespace ns_IBSTCreator_IProcedureTreeItem_scalar_deleting_dtor {
// MemoryManager globals and functions // src: PDB 1.10.155
extern const void * const IBSTCreator_IProcedureTreeItem_vftable;
extern void *MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

void *MemoryManager_UpdateInitState(void *a1, void *a2);
void *MemoryManager_Deallocate(void *a1, void *a2, int a3);

struct IBSTCreator_IProcedureTreeItem {
    const void *vftable;
};

void *IBSTCreator_IProcedureTreeItem_scalar_deleting_dtor(IBSTCreator_IProcedureTreeItem *thisPtr, int a2)
{
    thisPtr->vftable = &IBSTCreator_IProcedureTreeItem_vftable;
    if (a2 & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, thisPtr, 0);
    }
    return thisPtr;
}
}   // namespace ns_IBSTCreator_IProcedureTreeItem_scalar_deleting_dtor

// @f4 0x1406bc8d0
namespace ns_BGSProcedureDialogueExecState_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSProcedureDialogueExecState_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSProcedureDialogueExecState_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSProcedureDialogueExecState_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSProcedureDialogueExecState_scalar_deleting_dtor

// @f4 0x1406bc930
namespace ns_BGSProcedureDoneExecState_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSProcedureDoneExecState_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IProcedureTreeExecState_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BGSProcedureDoneExecState_scalar_deleting_dtor

// @f4 0x1406bc980
namespace ns_BGSProcedureEatExecState_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSProcedureEatExecState_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureEatExecState_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSProcedureEatExecState_dtor(apArg1, apArg2);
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
}   // namespace ns_BGSProcedureEatExecState_scalar_deleting_dtor

// @f4 0x1406bc9e0
namespace ns_BGSProcedureFindExecState_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSProcedureFindExecState_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureFindExecState_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSProcedureFindExecState_dtor(apArg1, apArg2);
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
}   // namespace ns_BGSProcedureFindExecState_scalar_deleting_dtor

// @f4 0x1406bca40
namespace ns_BGSProcedureHoldPositionExecState_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void MemoryManager_Deallocate(MemoryManager*, void*, bool);

struct PackageData
{
    PackageData* BGSProcedureHoldPositionExecState_scalar_deleting_dtor(uint32_t deletionFlags);
};

void BGSProcedureHoldPositionExecState_dtor(PackageData* data);

PackageData* PackageData::BGSProcedureHoldPositionExecState_scalar_deleting_dtor(uint32_t deletionFlags)
{
    BGSProcedureHoldPositionExecState_dtor(this);
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BGSProcedureHoldPositionExecState_scalar_deleting_dtor

// @f4 0x1406bcaa0
namespace ns_BGSProcedureKeepAnEyeOnExecState_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSProcedureKeepAnEyeOnExecState_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureKeepAnEyeOnExecState_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSProcedureKeepAnEyeOnExecState_dtor(apArg1, apArg2);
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
}   // namespace ns_BGSProcedureKeepAnEyeOnExecState_scalar_deleting_dtor

// @f4 0x1406bcb00
namespace ns_BGSProcedureSayExecState_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSProcedureSayExecState_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureSayExecState_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSProcedureSayExecState_dtor(apArg1, apArg2);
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
}   // namespace ns_BGSProcedureSayExecState_scalar_deleting_dtor

// @f4 0x1406bcb60
namespace ns_BGSProcedureTreeBranch_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSProcedureTreeBranch_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureTreeBranch_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSProcedureTreeBranch_dtor(apArg1, apArg2);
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
}   // namespace ns_BGSProcedureTreeBranch_scalar_deleting_dtor

// @f4 0x1406bcbc0
namespace ns_BGSProcedureTreeConditionalItem_scalar_deleting_dtor {
extern const void* const BGSProcedureTreeConditionalItem_vftable[];
void TESCondition_dtor(void* subobject);
extern const void* const IProcedureTreeItem_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BGSProcedureTreeConditionalItem; REASONED destroys the object and conditionally releases its storage.
void* DeleteBGSProcedureTreeConditionalItem(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = BGSProcedureTreeConditionalItem_vftable;
    TESCondition_dtor(static_cast<unsigned char*>(object) + 8);
    *static_cast<const void* const**>(object) = IProcedureTreeItem_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BGSProcedureTreeConditionalItem_scalar_deleting_dtor

// @f4 0x1406bcc30
namespace ns_BGSProcedureTreeOneChildExecState_scalar_deleting_dtor {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Execution state of a one-child procedure tree node (BGSProcedureTreeOneChildExecState).
struct ProcedureTreeOneChildExecState
{
    ProcedureTreeOneChildExecState* BGSProcedureTreeOneChildExecState_scalar_deleting_dtor(uint32_t flags);
};

void BGSProcedureTreeOneChildExecState_dtor(ProcedureTreeOneChildExecState* controller);

// Deleting destructor: runs the base destructor and frees the object when asked to.
ProcedureTreeOneChildExecState* ProcedureTreeOneChildExecState::BGSProcedureTreeOneChildExecState_scalar_deleting_dtor(uint32_t flags)
{
    BGSProcedureTreeOneChildExecState_dtor(this);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_BGSProcedureTreeOneChildExecState_scalar_deleting_dtor

// @f4 0x1406bcc90
namespace ns_BGSProcedureTreeRandom_scalar_deleting_dtor {
struct MemoryManager;

class BGSProcedureTreeRandom
{
public:
    BGSProcedureTreeRandom* BGSProcedureTreeRandom_scalar_deleting_dtor(uint32_t deletionFlags);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BGSProcedureTreeBranch_dtor(BGSProcedureTreeRandom* tree);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

BGSProcedureTreeRandom* BGSProcedureTreeRandom::BGSProcedureTreeRandom_scalar_deleting_dtor(uint32_t deletionFlags)
{
    BGSProcedureTreeBranch_dtor(this);
    const uint32_t freeStorage = 1;
    if (deletionFlags & freeStorage)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BGSProcedureTreeRandom_scalar_deleting_dtor

// @f4 0x1406bccf0
namespace ns_BGSProcedureTreeRandomExecState_scalar_deleting_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
    uint8_t pad20[0x8];
    int m28; // +0x28
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BGSProcedureTreeOneChildExecState_dtor(Object*);
void* MemoryManager_Deallocate(void*, Object*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*, int);
void* BSTArrayHeapAllocator_dtor(void*);

Object* BGSProcedureTreeRandomExecState_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->m18 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->m18, apArg2);
        apArg1->m28 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m28);
    BSTArrayHeapAllocator_dtor(&apArg1->m18);
    BGSProcedureTreeOneChildExecState_dtor(apArg1);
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
}   // namespace ns_BGSProcedureTreeRandomExecState_scalar_deleting_dtor

// @f4 0x1406bcd80
namespace ns_BGSProcedureTreeSequence_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSProcedureTreeBranch_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureTreeSequence_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSProcedureTreeBranch_dtor(apArg1, apArg2);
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
}   // namespace ns_BGSProcedureTreeSequence_scalar_deleting_dtor

// @f4 0x1406bcde0
namespace ns_BGSProcedureTreeSequenceExecState_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSProcedureTreeOneChildExecState_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureTreeSequenceExecState_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSProcedureTreeOneChildExecState_dtor(apArg1, apArg2);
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
}   // namespace ns_BGSProcedureTreeSequenceExecState_scalar_deleting_dtor

// @f4 0x1406bce40
namespace ns_BGSProcedureTreeSimultaneous_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSProcedureTreeBranch_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureTreeSimultaneous_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSProcedureTreeBranch_dtor(apArg1, apArg2);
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
}   // namespace ns_BGSProcedureTreeSimultaneous_scalar_deleting_dtor

// @f4 0x1406bcea0
namespace ns_BGSProcedureTreeSimultaneousExecState_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    int m18; // +0x18
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char IProcedureTreeExecState_vftable[];
extern unsigned char BGSProcedureTreeSimultaneousExecState_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BGSProcedureTreeSimultaneousExecState_RecycleChildren(Object*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);

void* BGSProcedureTreeSimultaneousExecState_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = BGSProcedureTreeSimultaneousExecState_vftable;
    BGSProcedureTreeSimultaneousExecState_RecycleChildren(apArg1, apArg2);
    if (apArg1->m8 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->m8);
        apArg1->m18 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m18);
    BSTArrayHeapAllocator_dtor(&apArg1->m8);
    apArg1->m0 = IProcedureTreeExecState_vftable;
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
}   // namespace ns_BGSProcedureTreeSimultaneousExecState_scalar_deleting_dtor

// @f4 0x1406bcf40
namespace ns_BGSProcedureTreeStacked_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSProcedureTreeBranch_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureTreeStacked_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSProcedureTreeBranch_dtor(apArg1, apArg2);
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
}   // namespace ns_BGSProcedureTreeStacked_scalar_deleting_dtor

// @f4 0x1406bcfa0
namespace ns_BGSProcedureTreeStackedExecState_scalar_deleting_dtor {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

class BGSProcedureTreeStackedExecState
{
public:
    BGSProcedureTreeStackedExecState* BGSProcedureTreeStackedExecState_scalar_deleting_dtor(uint32_t flags);
};

void BGSProcedureTreeOneChildExecState_dtor(BGSProcedureTreeStackedExecState* object);

// Deleting destructor: runs the destructor and frees the object when asked to.
BGSProcedureTreeStackedExecState* BGSProcedureTreeStackedExecState::BGSProcedureTreeStackedExecState_scalar_deleting_dtor(uint32_t flags)
{
    BGSProcedureTreeOneChildExecState_dtor(this);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_BGSProcedureTreeStackedExecState_scalar_deleting_dtor

// @f4 0x1406bd000
namespace ns_BGSProcedureWaitExecState_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSProcedureWaitExecState_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureWaitExecState_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSProcedureWaitExecState_dtor(apArg1, apArg2);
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
}   // namespace ns_BGSProcedureWaitExecState_scalar_deleting_dtor

// @f4 0x1406bd060
namespace ns_IProcedureTreeItem_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IProcedureTreeItem_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* IProcedureTreeItem_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IProcedureTreeItem_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_IProcedureTreeItem_scalar_deleting_dtor

// @f4 0x1406bd0b0
namespace ns_BSTArray_IProcedureTreeItem_BSTArrayHeapAllocator_Add_BGSPackageProcedureSDM {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_IProcedureTreeItem_BSTArrayHeapAllocator_Add_BGSPackageProcedureSDM(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_IProcedureTreeItem_BSTArrayHeapAllocator_Add_BGSPackageProcedureSDM

// @f4 0x1406bd110
namespace ns_BGSProcedureTreeBranch_AddChild {
// src: RTTI (BGSProcedureTreeBranch, virtual slot 18) and a reasoned name: appends a child item to the branch's
// child array (+0x10).

class IProcedureTreeItem;

struct ChildArray : BSTArrayHeapAllocator, BSTArrayBase
{
    void push_back(IProcedureTreeItem* item)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(IProcedureTreeItem*));
        if (index != 0xffffffff)
            ::new ((void*)&((IProcedureTreeItem**)data)[index]) IProcedureTreeItem*(item);
    }
};

// src: RTTI (BGSProcedureTreeBranch)
class BGSProcedureTreeBranch
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void AddChild(IProcedureTreeItem* child);

    void* unk08;                    // 08
    ChildArray children;   // 10
};

void BGSProcedureTreeBranch::AddChild(IProcedureTreeItem* child)
{
    children.push_back(child);
}
}   // namespace ns_BGSProcedureTreeBranch_AddChild

// @f4 0x1406bd170
namespace ns_BSTArray_IProcedureTreeItem_BSTArrayHeapAllocator_AddUninitialized {
struct IProcedureTreeItem;  // IProcedureTreeItem

// BSTArray<IProcedureTreeItem*, BSTArrayHeapAllocator>
struct IProcedureTreeItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t IProcedureTreeItemPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(IProcedureTreeItem*));
}
}   // namespace ns_BSTArray_IProcedureTreeItem_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1406bd1e0
namespace ns_BGSProcedureTreeBranch_CanHaveFlagOverrides {
class BGSProcedureTreeBranch;

bool BGSProcedureTreeBranch_CanHaveFlagOverrides(const BGSProcedureTreeBranch*)
{
    return false;
}
}   // namespace ns_BGSProcedureTreeBranch_CanHaveFlagOverrides

// @f4 0x1406bd1f0
namespace ns_BGSProcedureTreeSimultaneous_CanHaveFlagOverrides {
class BGSProcedureTreeSimultaneous;

bool BGSProcedureTreeSimultaneous_CanHaveFlagOverrides(const BGSProcedureTreeSimultaneous*)
{
    return true;
}
}   // namespace ns_BGSProcedureTreeSimultaneous_CanHaveFlagOverrides

// @f4 0x1406bd200
namespace ns_BGSProcedureDoneExecState_CleanUp {
// src: RTTI .?AVBGSProcedureDoneExecState@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureDoneExecState {
public:
    virtual void CleanUp();  // vtable slot 1
    virtual void BGSProcedureDoneExecState_RecycleChildren();  // vtable slot 2
};

// Does nothing in this class.
void BGSProcedureDoneExecState::CleanUp()
{
}
}   // namespace ns_BGSProcedureDoneExecState_CleanUp

// @f4 0x1406bd210
namespace ns_BGSProcedureTreeOneChildExecState_CleanUp {
struct VirtualObject {
  virtual void Unknown00();
  virtual void Unknown08();
};

struct Holder {
  void *unk00;
  VirtualObject *object;
};

void BGSProcedureTreeOneChildExecState_CleanUp(Holder *holder) {
  VirtualObject *object = holder->object;
  if (object) {
    object->Unknown08();
  }
}
}   // namespace ns_BGSProcedureTreeOneChildExecState_CleanUp

// @f4 0x1406bd230
namespace ns_BGSProcedureTreeSimultaneousExecState_CleanUp {
class Object
{
public:
    virtual void unknown000();
    virtual void unknown008(void* handler);
};

struct Item
{
    uint8_t unknown000[8];
    Object* object;
};

struct Collection
{
    uint8_t unknown000[8];
    Item* data;
    uint8_t unknown010[8];
    uint32_t count;
};

void BGSProcedureTreeSimultaneousExecState_CleanUp(Collection* collection, void* handler)
{
    uint32_t count = collection->count;
    Item* end = 0;
    Item* begin = 0;
    if (count != 0)
    {
        begin = collection->data;
        end = begin + count;
    }
    for (Item* item = begin; item != end; ++item)
        item->object->unknown008(handler);
}
}   // namespace ns_BGSProcedureTreeSimultaneousExecState_CleanUp

// @f4 0x1406bd290
namespace ns_BSTArray_IProcedureTreeItem_BSTArrayHeapAllocator_Clear {
struct IProcedureTreeItem;  // IProcedureTreeItem

// BSTArray<IProcedureTreeItem*, BSTArrayHeapAllocator>
struct IProcedureTreeItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void IProcedureTreeItemPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_IProcedureTreeItem_BSTArrayHeapAllocator_Clear

// @f4 0x1406bd2c0
namespace ns_BSTArray_Clear_BGSPackageProcedureSDM {
struct BGSProcedureTreeSimultaneousExecState_ChildInfo;  // BGSProcedureTreeSimultaneousExecState::ChildInfo

// BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>
struct BGSProcedureTreeSimultaneousExecState_ChildInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSProcedureTreeSimultaneousExecState_ChildInfoArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BGSPackageProcedureSDM

// @f4 0x1406bd2f0
namespace ns_BSTScatterTableKernel_ConstructEntry_BGSPackageProcedureSDM {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void BSFixedString_ctor_BSFixedString(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry_BGSPackageProcedureSDM(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    BSFixedString_ctor_BSFixedString(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BGSPackageProcedureSDM

// @f4 0x1406bd340
namespace ns_BSTScatterTableKernel_ConstructEntry_BGSPackageProcedureSDM_2 {
extern "C" void BSFixedString_ctor_BSFixedString(void* self, const void* other);

struct BSFixedString {
    void* data;
};

struct Target {
    BSFixedString str;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void BSTScatterTableKernel_ConstructEntry_BGSPackageProcedureSDM_2(Target* self, uint64_t a2, const void* a3, const uint64_t* a4)
{
    if (self == nullptr) {
        return;
    }
    BSFixedString_ctor_BSFixedString(&self->str, a3);
    uint64_t v = *a4;
    self->unk10 = a2;
    self->unk08 = v;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BGSPackageProcedureSDM_2

// @f4 0x1406bd390
namespace ns_BSTScatterTableKernel_ConstructEntry_BGSPackageProcedureSDM_3 {
extern "C" void BSFixedString_ctor_BSFixedString(void* self, const void* other);

struct BSFixedString {
    void* data;
};

struct Target {
    BSFixedString str;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void BSTScatterTableKernel_ConstructEntry_BGSPackageProcedureSDM_3(Target* self, uint64_t a2, const void* a3, const uint64_t* a4)
{
    if (self == nullptr) {
        return;
    }
    BSFixedString_ctor_BSFixedString(&self->str, a3);
    uint64_t v = *a4;
    self->unk10 = a2;
    self->unk08 = v;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BGSPackageProcedureSDM_3

// @f4 0x1406bd3e0
namespace ns_BSTDerivedCreator_BGSAIWorldLocationInteriorCell_IAIWorldLocation_Create {
class MemoryManager;
class BGSAIWorldLocationInteriorCell;
class IAIWorldLocation;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSAIWorldLocationInteriorCell* BGSAIWorldLocationInteriorCell_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSAIWorldLocationInteriorCell, IAIWorldLocation> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSAIWorldLocationInteriorCell* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSAIWorldLocationInteriorCell* BSTDerivedCreator<BGSAIWorldLocationInteriorCell, IAIWorldLocation>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x20;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BGSAIWorldLocationInteriorCell_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_BGSAIWorldLocationInteriorCell_IAIWorldLocation_Create

// @f4 0x1406bd430
namespace ns_BSTDerivedCreator_BGSAIWorldLocationPointRadius_IAIWorldLocation_Create {
class MemoryManager;
class BGSAIWorldLocationPointRadius;
class IAIWorldLocation;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSAIWorldLocationPointRadius* BGSAIWorldLocationPointRadius_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSAIWorldLocationPointRadius, IAIWorldLocation> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSAIWorldLocationPointRadius* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSAIWorldLocationPointRadius* BSTDerivedCreator<BGSAIWorldLocationPointRadius, IAIWorldLocation>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x38;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BGSAIWorldLocationPointRadius_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_BGSAIWorldLocationPointRadius_IAIWorldLocation_Create

// @f4 0x1406bd480
namespace ns_BSTDerivedCreator_BGSAIWorldLocationPrimitive_IAIWorldLocation_Create {
class MemoryManager;
class BGSAIWorldLocationPrimitive;
class IAIWorldLocation;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSAIWorldLocationPrimitive* BGSAIWorldLocationPrimitive_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSAIWorldLocationPrimitive, IAIWorldLocation> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSAIWorldLocationPrimitive* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSAIWorldLocationPrimitive* BSTDerivedCreator<BGSAIWorldLocationPrimitive, IAIWorldLocation>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x80;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BGSAIWorldLocationPrimitive_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_BGSAIWorldLocationPrimitive_IAIWorldLocation_Create

// @f4 0x1406bd4d0
namespace ns_BSTDerivedCreator_BGSAIWorldLocationRefRadius_IAIWorldLocation_Create {
class MemoryManager;
class BGSAIWorldLocationRefRadius;
class IAIWorldLocation;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSAIWorldLocationRefRadius* BGSAIWorldLocationRefRadius_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSAIWorldLocationRefRadius, IAIWorldLocation> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSAIWorldLocationRefRadius* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSAIWorldLocationRefRadius* BSTDerivedCreator<BGSAIWorldLocationRefRadius, IAIWorldLocation>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x20;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BGSAIWorldLocationRefRadius_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_BGSAIWorldLocationRefRadius_IAIWorldLocation_Create

// @f4 0x1406bd520
namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void BGSProcedureAcquireExecState_ctor(void*);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTDerivedCreator_Create_BGSPackageProcedureSDM()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 72, 0, 0);
    if (result != 0) {
        BGSProcedureAcquireExecState_ctor(result);
    }
}
}   // namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM

// @f4 0x1406bd570
namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_2 {
class MemoryManager;
class BGSProcedureActivateExecState;
class IProcedureTreeExecState;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProcedureActivateExecState* BGSProcedureActivateExecState_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSProcedureActivateExecState, IProcedureTreeExecState> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureActivateExecState* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSProcedureActivateExecState* BSTDerivedCreator<BGSProcedureActivateExecState, IProcedureTreeExecState>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x68;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BGSProcedureActivateExecState_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_2

// @f4 0x1406bd5c0
namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_3 {
class MemoryManager;
class BGSProcedureDialogueActivateExecState;
class IProcedureTreeExecState;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProcedureDialogueActivateExecState* BGSProcedureDialogueActivateExecState_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSProcedureDialogueActivateExecState, IProcedureTreeExecState> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureDialogueActivateExecState* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSProcedureDialogueActivateExecState* BSTDerivedCreator<BGSProcedureDialogueActivateExecState, IProcedureTreeExecState>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x40;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BGSProcedureDialogueActivateExecState_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_3

// @f4 0x1406bd690
namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_5 {
class MemoryManager {
public:
  void *Allocate(size_t bytes, uint32_t alignment, bool zero);
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *manager, uint32_t *state);
class IProcedureTreeExecState {
public:
  virtual ~IProcedureTreeExecState();
};
class BGSProcedureDoneExecState : public IProcedureTreeExecState {
public:
  BGSProcedureDoneExecState() {}
  virtual ~BGSProcedureDoneExecState();
};
// src: RTTI for the derived procedure-state creator, reasoned allocation and
// construction.
IProcedureTreeExecState *CreateProcedureDoneExecState(void *creator) {
  (void)creator;
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  void *memory =
      MemoryManager_Instance_cbuffer.Allocate(sizeof(BGSProcedureDoneExecState), 0, false);
  return new (memory) BGSProcedureDoneExecState();
}
}   // namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_5

// @f4 0x1406bd6e0
namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_6 {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};

class TESBoundObject;
template<class T, class Base> class BGSTypedItem : public Base {};

class BGSProcedureEatExecState : public BGSTypedItem<BGSProcedureEatExecState, IProcedureTreeExecState> {
public:
    BGSProcedureEatExecState() : pTargetFoodObject(0), uiTargetFoodType(0), bAteRealFood(false), bCreateFakeFood(true) {}
    virtual ~BGSProcedureEatExecState();
private:
    TESBoundObject* pTargetFoodObject;
    unsigned uiTargetFoodType;
    bool bAteRealFood;
    bool bCreateFakeFood;
};

template<class Base>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<class Derived, class Base>
// src: PC_PDB_2019 0x1406bd6e0
Base* BSTDerivedCreator<Derived, Base>::Create() const {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(Derived), 0, false);
    return new (storage) Derived;
}

template IProcedureTreeExecState* BSTDerivedCreator<BGSProcedureEatExecState, IProcedureTreeExecState>::Create() const;
}   // namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_6

// @f4 0x1406bd750
namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_7 {
class MemoryManager;
class BGSProcedureEscortExecState;
class IProcedureTreeExecState;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProcedureEscortExecState* BGSProcedureEscortExecState_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSProcedureEscortExecState, IProcedureTreeExecState> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureEscortExecState* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSProcedureEscortExecState* BSTDerivedCreator<BGSProcedureEscortExecState, IProcedureTreeExecState>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x80;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BGSProcedureEscortExecState_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_7

// @f4 0x1406bd7a0
namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_8 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t      MemoryManager_Instance_uiinitFence; // 2 once the heap is initialised

void  MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state) throw();
void* MemoryManager_Allocate(MemoryManager* manager, uint64_t size, uint32_t alignment, bool aligned) throw();
void  MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned) throw();

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: RTTI
class IProcedureTreeExecState
{
public:
    IProcedureTreeExecState() throw() {}
    virtual ~IProcedureTreeExecState();
};

// src: RTTI
class BGSProcedureFindExecState : public IProcedureTreeExecState
{
public:
    BGSProcedureFindExecState() throw() : unk08(NULL), unk10(0), unk14(true) {}
    virtual ~BGSProcedureFindExecState();

    void*    unk08; // 0x08
    uint32_t unk10; // 0x10
    bool     unk14; // 0x14
};

// src: RTTI (BSTDerivedCreator<BGSProcedureFindExecState, IProcedureTreeExecState>)
struct FindExecStateCreator
{
    virtual void Unk00();
    virtual IProcedureTreeExecState* Create(); // slot 1
};

// Virtual slot 1: creates a new find state.
IProcedureTreeExecState* FindExecStateCreator::Create()
{
    void* memory = MemoryManager_Allocate(&MemoryManager::GetSingleton(), sizeof(BGSProcedureFindExecState), 0, false);
    return new (memory) BGSProcedureFindExecState();
}
}   // namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_8

// @f4 0x1406bd810
namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_9 {
class MemoryManager;
class BGSProcedureFleeExecState;
class IProcedureTreeExecState;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProcedureFleeExecState* BGSProcedureFleeExecState_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSProcedureFleeExecState, IProcedureTreeExecState> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureFleeExecState* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSProcedureFleeExecState* BSTDerivedCreator<BGSProcedureFleeExecState, IProcedureTreeExecState>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x68;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BGSProcedureFleeExecState_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_9

// @f4 0x1406bd860
namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_10 {
class MemoryManager;
class BGSProcedureFlightGrabExecState;
class IProcedureTreeExecState;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProcedureFlightGrabExecState* BGSProcedureFlightGrabExecState_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSProcedureFlightGrabExecState, IProcedureTreeExecState> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureFlightGrabExecState* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSProcedureFlightGrabExecState* BSTDerivedCreator<BGSProcedureFlightGrabExecState, IProcedureTreeExecState>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x20;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BGSProcedureFlightGrabExecState_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_10

// @f4 0x1406bd8b0
namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_11 {
class MemoryManager;
class BGSProcedureFollowExecState;
class IProcedureTreeExecState;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProcedureFollowExecState* BGSProcedureFollowExecState_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSProcedureFollowExecState, IProcedureTreeExecState> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureFollowExecState* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSProcedureFollowExecState* BSTDerivedCreator<BGSProcedureFollowExecState, IProcedureTreeExecState>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x70;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BGSProcedureFollowExecState_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_11

// @f4 0x1406bd900
namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_12 {
class MemoryManager;
class BGSProcedureGuardExecState;
class IProcedureTreeExecState;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProcedureGuardExecState* BGSProcedureGuardExecState_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSProcedureGuardExecState, IProcedureTreeExecState> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureGuardExecState* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSProcedureGuardExecState* BSTDerivedCreator<BGSProcedureGuardExecState, IProcedureTreeExecState>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x30;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BGSProcedureGuardExecState_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_12

// @f4 0x1406bd950
namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_13 {
class MemoryManager;
class BGSProcedureHeadtrackExecState;
class IProcedureTreeExecState;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProcedureHeadtrackExecState* BGSProcedureHeadtrackExecState_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSProcedureHeadtrackExecState, IProcedureTreeExecState> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureHeadtrackExecState* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSProcedureHeadtrackExecState* BSTDerivedCreator<BGSProcedureHeadtrackExecState, IProcedureTreeExecState>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x10;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BGSProcedureHeadtrackExecState_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_13

// @f4 0x1406bd9a0
namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_14 {
// MemoryManager::Instance's scratch allocator state and the new state's vftable.
extern const unsigned char BGSProcedureHoldPositionExecState_vftable[]; // BGSProcedureHoldPositionExecState vftable  // src: RTTI
extern unsigned char MemoryManager_Instance_cbuffer[];       // MemoryManager::Instance cbuffer
extern unsigned MemoryManager_Instance_uiinitFence;              // MemoryManager::Instance uiinitFence

void MemoryManager_UpdateInitState(__int64 cbuffer, __int64 fence);
__int64 MemoryManager_Allocate(__int64 cbuffer, int size, int alignment, int zeroInit);

struct BGSProcedureHoldPositionExecState // src: PDB 1.10.155
{
    const void* vftable;
    void* field_8;
    void* field_10;
    void* field_18;

    static void* operator new(size_t size);
    BGSProcedureHoldPositionExecState();
};

void* BGSProcedureHoldPositionExecState::operator new(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState((__int64)MemoryManager_Instance_cbuffer, (__int64)&MemoryManager_Instance_uiinitFence);
    return (void*)MemoryManager_Allocate((__int64)MemoryManager_Instance_cbuffer, (int)size, 0, 0);
}

BGSProcedureHoldPositionExecState::BGSProcedureHoldPositionExecState()
    : vftable(BGSProcedureHoldPositionExecState_vftable), field_8(nullptr), field_10(nullptr), field_18(nullptr) {}

// BSTDerivedCreator<BGSProcedureHoldPositionExecState,IProcedureTreeExecState>::Create  // src: PDB 1.10.155
__int64 BSTDerivedCreator_Create_BGSPackageProcedureSDM_2(__int64 creator)
{
    return (__int64) new BGSProcedureHoldPositionExecState();
}
}   // namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_14

// @f4 0x1406bda10
namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_15 {
class MemoryManager;
class BGSProcedureHoverExecState;
class IProcedureTreeExecState;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProcedureHoverExecState* BGSProcedureHoverExecState_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSProcedureHoverExecState, IProcedureTreeExecState> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureHoverExecState* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSProcedureHoverExecState* BSTDerivedCreator<BGSProcedureHoverExecState, IProcedureTreeExecState>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x20;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BGSProcedureHoverExecState_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_15

// @f4 0x1406bda60
namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_16 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// The interface the creator returns.  src: modding community (Buffout 4 PDB, name)
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};

// What the keep-an-eye-on procedure keeps while it runs.  src: RTTI (vtable name); layout src: reasoned
class BGSProcedureKeepAnEyeOnExecState : public IProcedureTreeExecState {
public:
    BGSProcedureKeepAnEyeOnExecState() : target(0), location(0)
    {
    }
    ~BGSProcedureKeepAnEyeOnExecState();

    void* target;
    void* location;
};

// Allocates and constructs a new BGSProcedureKeepAnEyeOnExecState.  src: modding community (Buffout 4 PDB)
template <>
IProcedureTreeExecState* BSTDerivedCreator<BGSProcedureKeepAnEyeOnExecState, IProcedureTreeExecState>::Create()
{
    void* memory = GetMemoryManager().MemoryManager_Allocate(0x18, 0, false);  // sizeof(BGSProcedureKeepAnEyeOnExecState)
    return memory ? new (memory) BGSProcedureKeepAnEyeOnExecState : 0;
}
}   // namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_16

// @f4 0x1406bdac0
namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_17 {
struct MemoryManager;

struct LockUnlockExecState
{
    const void* vtable;
    void* currentRequest;
    uint16_t phase;
    bool active;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
LockUnlockExecState* BGSProcedureLockUnlockExecState_ctor(void* memory);

LockUnlockExecState* BSTDerivedCreator_Create_BGSPackageProcedureSDM_3()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(LockUnlockExecState), 0, false);
    return memory ? BGSProcedureLockUnlockExecState_ctor(memory) : nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_17

// @f4 0x1406bdb10
namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_18 {
class MemoryManager;
class BGSProcedureOrbitExecState;
class IProcedureTreeExecState;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProcedureOrbitExecState* BGSProcedureOrbitExecState_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSProcedureOrbitExecState, IProcedureTreeExecState> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureOrbitExecState* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSProcedureOrbitExecState* BSTDerivedCreator<BGSProcedureOrbitExecState, IProcedureTreeExecState>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x20;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BGSProcedureOrbitExecState_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_18

// @f4 0x1406bdb60
namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_19 {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void BGSProcedurePatrolExecState_ctor(void*);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTDerivedCreator_Create_BGSPackageProcedureSDM_4()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 128, 0, 0);
    if (result != 0) {
        BGSProcedurePatrolExecState_ctor(result);
    }
}
}   // namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_19

// @f4 0x1406bdbb0
namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_20 {
class MemoryManager;
class BGSProcedurePlayIdleExecState;
class IProcedureTreeExecState;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProcedurePlayIdleExecState* BGSProcedurePlayIdleExecState_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSProcedurePlayIdleExecState, IProcedureTreeExecState> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSProcedurePlayIdleExecState* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSProcedurePlayIdleExecState* BSTDerivedCreator<BGSProcedurePlayIdleExecState, IProcedureTreeExecState>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x28;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BGSProcedurePlayIdleExecState_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_20

// @f4 0x1406bdc00
namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_21 {
// Creates a VBGSProcedureRangeExecState through its BSTDerivedCreator virtual slot 1.
// src: RTTI (?$BSTDerivedCreator@VBGSProcedureRangeExecState@@VIProcedureTreeExecState, slot 1 Create)

extern "C" int32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

extern "C" void MemoryManager_UpdateInitState(void* manager, void* state);
extern "C" void* MemoryManager_Allocate(void* manager, size_t bytes, uint32_t a3, uint32_t a4);
extern "C" void* BGSProcedureRangeExecState_ctor(void* object);

void* CreateVBGSProcedureRangeExecState()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* object = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x100, 0, 0);
    if (object)
        return BGSProcedureRangeExecState_ctor(object);
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_21

// @f4 0x1406bdc50
namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_22 {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// Allocates from the game heap, setting the heap up first if needed.
inline void* GameHeapAllocate(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

class IProcedureTreeExecState;
class BGSProcedureSandboxExecState;

IProcedureTreeExecState* BGSProcedureSandboxExecState_ctor(void* memory);

// BSTDerivedCreator<BGSProcedureSandboxExecState, IProcedureTreeExecState>.
class SandboxExecStateCreator
{
public:
    IProcedureTreeExecState* BSTDerivedCreator_Create_BGSPackageProcedureSDM_5();
};

// Creates a new sandbox exec state on the game heap.
IProcedureTreeExecState* SandboxExecStateCreator::BSTDerivedCreator_Create_BGSPackageProcedureSDM_5()
{
    void* memory = GameHeapAllocate(0xf0);
    return memory ? BGSProcedureSandboxExecState_ctor(memory) : 0;
}
}   // namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_22

// @f4 0x1406bdca0
namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_23 {
class BGSProcedureSayExecState {
public:
    BGSProcedureSayExecState() : unk08(false) {}
    virtual ~BGSProcedureSayExecState() {}
    bool unk08;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* mm, int* guard);

void* BSTDerivedCreator_Create_BGSPackageProcedureSDM_6() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Instance_cbuffer.Allocate(0x10, 0, false);
    if (mem != nullptr) {
        return new (mem) BGSProcedureSayExecState();
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_23

// @f4 0x1406bdd00
namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_24 {
class MemoryManager;
class BGSProcedureSitSleepExecState;
class IProcedureTreeExecState;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProcedureSitSleepExecState* BGSProcedureSitSleepExecState_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSProcedureSitSleepExecState, IProcedureTreeExecState> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureSitSleepExecState* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSProcedureSitSleepExecState* BSTDerivedCreator<BGSProcedureSitSleepExecState, IProcedureTreeExecState>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x28;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BGSProcedureSitSleepExecState_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_24

// @f4 0x1406bdd50
namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_25 {
class MemoryManager;
class BGSProcedureStayAwayExecState;
class IProcedureTreeExecState;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProcedureStayAwayExecState* BGSProcedureStayAwayExecState_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSProcedureStayAwayExecState, IProcedureTreeExecState> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureStayAwayExecState* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSProcedureStayAwayExecState* BSTDerivedCreator<BGSProcedureStayAwayExecState, IProcedureTreeExecState>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x40;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BGSProcedureStayAwayExecState_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_25

// @f4 0x1406bdda0
namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_26 {
class MemoryManager;
class BGSProcedureTravelExecState;
class IProcedureTreeExecState;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProcedureTravelExecState* BGSProcedureTravelExecState_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSProcedureTravelExecState, IProcedureTreeExecState> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureTravelExecState* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSProcedureTravelExecState* BSTDerivedCreator<BGSProcedureTravelExecState, IProcedureTreeExecState>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x30;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BGSProcedureTravelExecState_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_26

// @f4 0x1406bddf0
namespace ns_BSTDerivedCreator_BGSProcedureTreeProcedure_IProcedureTreeItem_Create {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// src: RTTI (class key)
class IProcedureTreeItem;

// src: RTTI (class key)
class BGSProcedureTreeProcedure {
public:
    // BGSProcedureTreeProcedure::BGSProcedureTreeProcedure  // src: reasoned (the constructor: it returns the object)
    IProcedureTreeItem* BGSProcedureTreeProcedure_ctor();
};

// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// Allocates and constructs a new BGSProcedureTreeProcedure.  src: modding community (Buffout 4 PDB)
template <>
IProcedureTreeItem* BSTDerivedCreator<BGSProcedureTreeProcedure, IProcedureTreeItem>::Create()
{
    void* memory = GetMemoryManager().MemoryManager_Allocate(0x18, 0, false);  // sizeof(BGSProcedureTreeProcedure)
    if (memory) {
        return static_cast<BGSProcedureTreeProcedure*>(memory)->BGSProcedureTreeProcedure_ctor();
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureTreeProcedure_IProcedureTreeItem_Create

// @f4 0x1406bde40
namespace ns_BSTDerivedCreator_BGSProcedureTreeRandom_IProcedureTreeItem_Create {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// src: RTTI (class key)
class IProcedureTreeItem;

// src: RTTI (class key)
class BGSProcedureTreeRandom {
public:
    // BGSProcedureTreeRandom::BGSProcedureTreeRandom  // src: reasoned (the constructor: it returns the object)
    IProcedureTreeItem* BGSProcedureTreeRandom_ctor();
};

// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// Allocates and constructs a new BGSProcedureTreeRandom.  src: modding community (Buffout 4 PDB)
template <>
IProcedureTreeItem* BSTDerivedCreator<BGSProcedureTreeRandom, IProcedureTreeItem>::Create()
{
    void* memory = GetMemoryManager().MemoryManager_Allocate(0x38, 0, false);  // sizeof(BGSProcedureTreeRandom)
    if (memory) {
        return static_cast<BGSProcedureTreeRandom*>(memory)->BGSProcedureTreeRandom_ctor();
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureTreeRandom_IProcedureTreeItem_Create

// @f4 0x1406bde90
namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_27 {
class MemoryManager;
class BGSProcedureTreeRandomExecState;
class IProcedureTreeExecState;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProcedureTreeRandomExecState* BGSProcedureTreeRandomExecState_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSProcedureTreeRandomExecState, IProcedureTreeExecState> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureTreeRandomExecState* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSProcedureTreeRandomExecState* BSTDerivedCreator<BGSProcedureTreeRandomExecState, IProcedureTreeExecState>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x30;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BGSProcedureTreeRandomExecState_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_27

// @f4 0x1406bdee0
namespace ns_BSTDerivedCreator_BGSProcedureTreeSequence_IProcedureTreeItem_Create {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void BGSProcedureTreeSequence_ctor(void*);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTDerivedCreator_BGSProcedureTreeSequence_IProcedureTreeItem_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 48, 0, 0);
    if (result != 0) {
        BGSProcedureTreeSequence_ctor(result);
    }
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureTreeSequence_IProcedureTreeItem_Create

// @f4 0x1406bdf30
namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_28 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// The interface the creator returns.  src: modding community (Buffout 4 PDB, name)
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};

// Runs the procedures of a sequence one after another.  src: RTTI (vtable name); layout src: reasoned
class BGSProcedureTreeSequenceExecState : public IProcedureTreeExecState {
public:
    BGSProcedureTreeSequenceExecState() : current(0), index(0)
    {
    }
    ~BGSProcedureTreeSequenceExecState();

    void* current;
    uint32_t index;
};

// Allocates and constructs a new BGSProcedureTreeSequenceExecState.  src: modding community (Buffout 4 PDB)
template <>
IProcedureTreeExecState* BSTDerivedCreator<BGSProcedureTreeSequenceExecState, IProcedureTreeExecState>::Create()
{
    void* memory = GetMemoryManager().MemoryManager_Allocate(0x18, 0, false);  // sizeof(BGSProcedureTreeSequenceExecState)
    return memory ? new (memory) BGSProcedureTreeSequenceExecState : 0;
}
}   // namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_28

// @f4 0x1406bdf90
namespace ns_BSTDerivedCreator_BGSProcedureTreeSimultaneous_IProcedureTreeItem_Create {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];

extern "C" {
    void* MemoryManager_UpdateInitState(void* aManager, int* aState);
    void* MemoryManager_Allocate(void* aManager, uint32_t aSize, uint32_t aAlign, bool aZero);
    void* BGSProcedureTreeSimultaneous_ctor(void* aObject);
}

// BSTDerivedCreator<VBGSProcedureTreeSimultaneous, IProcedureTreeItem>::Create (virtual slot 1).
// src: RTTI owner class; sibling ?Create@@... BSTDerivedCreator symbols in the shared symbol map.
void* Create() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* object = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x40, 0, false);
    if (object) {
        return BGSProcedureTreeSimultaneous_ctor(object);
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureTreeSimultaneous_IProcedureTreeItem_Create

// @f4 0x1406be060
namespace ns_BSTDerivedCreator_BGSProcedureTreeStacked_IProcedureTreeItem_Create {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void BGSProcedureTreeStacked_ctor(void*);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTDerivedCreator_BGSProcedureTreeStacked_IProcedureTreeItem_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 48, 0, 0);
    if (result != 0) {
        BGSProcedureTreeStacked_ctor(result);
    }
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureTreeStacked_IProcedureTreeItem_Create

// @f4 0x1406be0b0
namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_30 {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateMemory(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState() {}
    virtual IProcedureTreeExecState* Create() = 0;
    void* unk08;
    uint32_t unk10;
};

class BGSProcedureTreeStackedExecState : public IProcedureTreeExecState
{
public:
    BGSProcedureTreeStackedExecState()
    {
        unk08 = 0;
        unk10 = 0;
    }
    virtual IProcedureTreeExecState* Create();
};

// Allocates and constructs a stacked execution state.
IProcedureTreeExecState* BSTDerivedCreator_Create_BGSPackageProcedureSDM_7()
{
    void* memory = AllocateMemory(sizeof(BGSProcedureTreeStackedExecState));
    return memory ? new (memory) BGSProcedureTreeStackedExecState : 0;
}
}   // namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_30

// @f4 0x1406be110
namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_31 {
class MemoryManager;
class BGSProcedureUseIdleMarkerExecState;
class IProcedureTreeExecState;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProcedureUseIdleMarkerExecState* BGSProcedureUseIdleMarkerExecState_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSProcedureUseIdleMarkerExecState, IProcedureTreeExecState> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureUseIdleMarkerExecState* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSProcedureUseIdleMarkerExecState* BSTDerivedCreator<BGSProcedureUseIdleMarkerExecState, IProcedureTreeExecState>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x48;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BGSProcedureUseIdleMarkerExecState_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_31

// @f4 0x1406be160
namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_32 {
class MemoryManager;
class BGSProcedureUseMagicExecState;
class IProcedureTreeExecState;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProcedureUseMagicExecState* BGSProcedureUseMagicExecState_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSProcedureUseMagicExecState, IProcedureTreeExecState> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureUseMagicExecState* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSProcedureUseMagicExecState* BSTDerivedCreator<BGSProcedureUseMagicExecState, IProcedureTreeExecState>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x60;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BGSProcedureUseMagicExecState_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_32

// @f4 0x1406be1b0
namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_33 {
class MemoryManager;
class BGSProcedureUseWeaponExecState;
class IProcedureTreeExecState;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProcedureUseWeaponExecState* BGSProcedureUseWeaponExecState_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSProcedureUseWeaponExecState, IProcedureTreeExecState> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureUseWeaponExecState* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSProcedureUseWeaponExecState* BSTDerivedCreator<BGSProcedureUseWeaponExecState, IProcedureTreeExecState>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x50;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BGSProcedureUseWeaponExecState_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_33

// @f4 0x1406be200
namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_34 {
// src: RTTI (?$BSTDerivedCreator@VBGSProcedureWaitExecState@@ virtual slot 1)

class BGSProcedureWaitExecState {
public:
    BGSProcedureWaitExecState() : unk08(-1.0f) {}
    virtual ~BGSProcedureWaitExecState() {}

    float unk08;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, void* guard);

BGSProcedureWaitExecState* BSTDerivedCreator_Create_BGSPackageProcedureSDM_8()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Instance_cbuffer.Allocate(0x10, 0, false);
    if (mem != 0) {
        return new (mem) BGSProcedureWaitExecState();
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_34

// @f4 0x1406be260
namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_35 {
class MemoryManager;
class BGSProcedureWanderExecState;
class IProcedureTreeExecState;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProcedureWanderExecState* BGSProcedureWanderExecState_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSProcedureWanderExecState, IProcedureTreeExecState> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureWanderExecState* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSProcedureWanderExecState* BSTDerivedCreator<BGSProcedureWanderExecState, IProcedureTreeExecState>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x30;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BGSProcedureWanderExecState_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_BGSPackageProcedureSDM_35

// @f4 0x1406be2d0
namespace ns_BSTCreateFactoryManager_Destroy {
// src: RTTI (class key)
class IProcedureTreeExecState;

// class key unknown (no RTTI)
class BSFixedString;

// Makes and destroys objects of type T.  src: modding community (Buffout 4 PDB)
template <class T>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    // src: reasoned (creator slot 1)
    virtual T* CreateImpl() const = 0;
    // src: reasoned (creator slot 2)
    virtual void DestroyImpl(T* object) const = 0;
};

// src: modding community (Buffout 4 PDB)
template <class T>
class BSTSingletonImplicit;

// The creators registered for each key.  src: modding community (Buffout 4 PDB)
template <class Key, class Factory, uint32_t Size, template <class> class Singleton>
class BSTFactoryManager;

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeExecState>, 256, BSTSingletonImplicit> IProcedureTreeExecStateFactoryManager;

template <>
class BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeExecState>, 256, BSTSingletonImplicit> {
public:
    // BSTFactoryManager::GetFactory  // src: modding community (Buffout 4 PDB)
    IBSTCreator<IProcedureTreeExecState>* BSTFactoryManager_GetFactory_BGSPackageProcedureSDM(BSFixedString& key);
};

template <>
class BSTSingletonImplicit<IProcedureTreeExecStateFactoryManager> {
public:
    // BSTSingletonImplicit::QInstance  // src: modding community (Buffout 4 PDB)
    static IProcedureTreeExecStateFactoryManager* BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM();
};

// Creates and destroys objects through the creator registered for a key.  src: modding community (Buffout 4 PDB)
template <class Key, class T, uint32_t Size>
class BSTCreateFactoryManager {
public:
    static T* Create(Key& key);
    static void Destroy(Key& key, T* object);
};

// Destroys a IProcedureTreeExecState with the creator registered for key.  src: modding community (Buffout 4 PDB)
template <>
void BSTCreateFactoryManager<BSFixedString, IProcedureTreeExecState, 256>::Destroy(BSFixedString& key, IProcedureTreeExecState* object)
{
    IBSTCreator<IProcedureTreeExecState>* factory = BSTSingletonImplicit<IProcedureTreeExecStateFactoryManager>::BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM()->BSTFactoryManager_GetFactory_BGSPackageProcedureSDM(key);
    if (factory) {
        factory->DestroyImpl(object);
    }
}
}   // namespace ns_BSTCreateFactoryManager_Destroy

// @f4 0x1406be310
#pragma push_macro("IAIWorldLocation_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_IAIWorldLocation {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IAIWorldLocation_DESTRUCTOR_DECLARED
#define IAIWorldLocation_DESTRUCTOR_DECLARED
class IAIWorldLocation {
public:
    virtual ~IAIWorldLocation();
};
#endif

void BSTDerivedCreator_Destroy_IAIWorldLocation(void*, IAIWorldLocation* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_IAIWorldLocation
#pragma pop_macro("IAIWorldLocation_DESTRUCTOR_DECLARED")

// @f4 0x1406be330
#pragma push_macro("IAIWorldLocation_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_BGSAIWorldLocationPointRadius_IAIWorldLocation_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IAIWorldLocation_DESTRUCTOR_DECLARED
#define IAIWorldLocation_DESTRUCTOR_DECLARED
class IAIWorldLocation {
public:
    virtual ~IAIWorldLocation();
};
#endif

void BSTDerivedCreator_BGSAIWorldLocationPointRadius_IAIWorldLocation_Destroy(void*, IAIWorldLocation* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_BGSAIWorldLocationPointRadius_IAIWorldLocation_Destroy
#pragma pop_macro("IAIWorldLocation_DESTRUCTOR_DECLARED")

// @f4 0x1406be350
#pragma push_macro("IAIWorldLocation_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_BGSAIWorldLocationPrimitive_IAIWorldLocation_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IAIWorldLocation_DESTRUCTOR_DECLARED
#define IAIWorldLocation_DESTRUCTOR_DECLARED
class IAIWorldLocation {
public:
    virtual ~IAIWorldLocation();
};
#endif

void BSTDerivedCreator_BGSAIWorldLocationPrimitive_IAIWorldLocation_Destroy(void*, IAIWorldLocation* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_BGSAIWorldLocationPrimitive_IAIWorldLocation_Destroy
#pragma pop_macro("IAIWorldLocation_DESTRUCTOR_DECLARED")

// @f4 0x1406be370
#pragma push_macro("IAIWorldLocation_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_BGSAIWorldLocationRefRadius_IAIWorldLocation_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IAIWorldLocation_DESTRUCTOR_DECLARED
#define IAIWorldLocation_DESTRUCTOR_DECLARED
class IAIWorldLocation {
public:
    virtual ~IAIWorldLocation();
};
#endif

void BSTDerivedCreator_BGSAIWorldLocationRefRadius_IAIWorldLocation_Destroy(void*, IAIWorldLocation* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_BGSAIWorldLocationRefRadius_IAIWorldLocation_Destroy
#pragma pop_macro("IAIWorldLocation_DESTRUCTOR_DECLARED")

// @f4 0x1406be390
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_BGSPackageProcedureSDM {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_BGSPackageProcedureSDM(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_BGSPackageProcedureSDM
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be3b0
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_2 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_2(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_2
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be3d0
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_3 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_3(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_3
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be3f0
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_4 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_4(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_4
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be410
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_5 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_5(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_5
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be430
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_6 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_6(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_6
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be450
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_7 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_7(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_7
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be470
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_8 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_8(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_8
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be490
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_9 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_9(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_9
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be4b0
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_10 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_10(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_10
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be4d0
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_11 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_11(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_11
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be4f0
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_12 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_12(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_12
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be510
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_13 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_13(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_13
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be530
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_14 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_14(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_14
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be550
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_15 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_15(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_15
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be570
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_16 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_16(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_16
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be590
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_17 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_17(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_17
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be5b0
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_18 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_18(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_18
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be5d0
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_19 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_19(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_19
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be5f0
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_20 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_20(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_20
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be610
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_21 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_21(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_21
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be630
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_22 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_22(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_22
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be650
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_23 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_23(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_23
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be670
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_24 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_24(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_24
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be690
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_25 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_25(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_BGSPackageProcedureSDM_25
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
