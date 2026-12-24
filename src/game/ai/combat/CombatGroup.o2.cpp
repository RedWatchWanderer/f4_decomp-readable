// Functions of game/ai/combat/CombatGroup in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x142ab8d50
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatGroup_2 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatGroup_2();

void init_BSResource_StreamerTraits_MaxKeyValue_CombatGroup_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatGroup_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatGroup_2

// @f4 0x142ab8d60
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatGroup_3 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatGroup_3();

void init_BSResource_StreamerTraits_MaxKeyValue_CombatGroup_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatGroup_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatGroup_3

// @f4 0x142ab8d70
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatGroup_4 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatGroup_4();

void init_BSResource_StreamerTraits_MaxKeyValue_CombatGroup_4()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatGroup_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatGroup_4

// @f4 0x142ab8d80
namespace ns_init_CombatEventT_CombatActorKilledEvent_uiEventID_CombatGroup {
extern uint32_t CombatEvent_GenerateEventID_uiEventTypeCounter;
extern uint32_t CombatEventT_CombatActorKilledEvent_uiEventID;

void init_CombatEventT_CombatActorKilledEvent_uiEventID_CombatGroup() {
    const uint32_t nextId = CombatEvent_GenerateEventID_uiEventTypeCounter;
    CombatEventT_CombatActorKilledEvent_uiEventID = nextId;
    CombatEvent_GenerateEventID_uiEventTypeCounter = nextId + 1;
}
}   // namespace ns_init_CombatEventT_CombatActorKilledEvent_uiEventID_CombatGroup

// @f4 0x142ab8da0
namespace ns_init_CombatEventT_CombatGroupMergedEvent_uiEventID_CombatGroup {
extern "C" uint32_t CombatEvent_GenerateEventID_uiEventTypeCounter;
extern "C" uint32_t CombatEventT_CombatGroupMergedEvent_uiEventID;

extern "C" uint32_t init_CombatEventT_CombatGroupMergedEvent_uiEventID_CombatGroup()
{
    uint32_t value = CombatEvent_GenerateEventID_uiEventTypeCounter;
    CombatEventT_CombatGroupMergedEvent_uiEventID = value;
    value++;
    CombatEvent_GenerateEventID_uiEventTypeCounter = value;

    return value;
}
}   // namespace ns_init_CombatEventT_CombatGroupMergedEvent_uiEventID_CombatGroup

// @f4 0x142ab8dc0
namespace ns_init_CombatGroupMemberKilledSetKey {
extern char string_900;

struct KeyObject {
    void* vtable;
};

extern KeyObject CombatGroupMemberKilledSetKey;
extern char CombatBlackboardKey_vftable_2;
extern __declspec(thread) int etMemContextS_2;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_CombatBlackboardManager_QInstance();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void atexit_CombatGroupMemberKilledSetKey();
int atexit_atonexit(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_CombatGroupMemberKilledSetKey() {
    CombatBlackboardMemberBase_ctor(&CombatGroupMemberKilledSetKey, &string_900);
    CombatGroupMemberKilledSetKey.vtable = &CombatBlackboardKey_vftable_2;
    int saved = etMemContextS_2;
    etMemContextS_2 = 0x71;
    void* manager = BSTSingletonImplicit_CombatBlackboardManager_QInstance();
    CombatBlackboardManager_AddMember(manager, &CombatGroupMemberKilledSetKey);
    etMemContextS_2 = saved;
    return atexit_atonexit(atexit_CombatGroupMemberKilledSetKey);
}
}   // namespace ns_init_CombatGroupMemberKilledSetKey

// @f4 0x142ab8e40
namespace ns_init_DEG_15_CombatGroup {
extern float DEG_1_CombatGroup;
extern float DEG_15_CombatGroup;

// Derives one global setting from another at startup.
void init_DEG_15_CombatGroup()
{
    DEG_15_CombatGroup = DEG_1_CombatGroup * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatGroup

// @f4 0x142ab8e60
namespace ns_init_DEG_180_CombatGroup {
extern float DEG_1_CombatGroup;
extern float DEG_180_CombatGroup;

// Derives one global setting from another at startup.
void init_DEG_180_CombatGroup()
{
    DEG_180_CombatGroup = DEG_1_CombatGroup * 180.0f;
}
}   // namespace ns_init_DEG_180_CombatGroup

// @f4 0x142ab8e80
namespace ns_init_DEG_1_CombatGroup {
extern float DEG_TO_RAD_CombatGroup;
extern float DEG_1_CombatGroup;

void init_DEG_1_CombatGroup()
{
    DEG_1_CombatGroup = DEG_TO_RAD_CombatGroup;
}
}   // namespace ns_init_DEG_1_CombatGroup

// @f4 0x142ab8ea0
namespace ns_init_DEG_360_CombatGroup {
extern float DEG_1_CombatGroup;
extern float DEG_360_CombatGroup;

// Derives one global setting from another at startup.
void init_DEG_360_CombatGroup()
{
    DEG_360_CombatGroup = DEG_1_CombatGroup * 360.0f;
}
}   // namespace ns_init_DEG_360_CombatGroup

// @f4 0x142ab8ec0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatGroup {
extern unsigned char EmptyIdentifierSC_CombatGroup[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatGroup()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_CombatGroup, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatGroup

// @f4 0x142ab8ed0
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatGroup {
extern float fHk2BSScaleSC_CombatGroup;
extern float fBS2HkScaleSC_CombatGroup;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatGroup()
{
    fBS2HkScaleSC_CombatGroup = 1.0f / fHk2BSScaleSC_CombatGroup;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatGroup

// @f4 0x142ab8ef0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatGroup {
extern float DEG_15_CombatGroup;
extern float fMaxAngleToConsiderForwardC_CombatGroup;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatGroup()
{
    fMaxAngleToConsiderForwardC_CombatGroup = DEG_15_CombatGroup;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatGroup

// @f4 0x142ab8f10
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatGroup {
extern float DEG_15_CombatGroup;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatGroup;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatGroup()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatGroup = DEG_15_CombatGroup;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatGroup

// @f4 0x142ab8f30
namespace ns_init_Movement_Constants_fSmallAngleS_CombatGroup {
extern float DEG_1_CombatGroup;
extern float fSmallAngleS_CombatGroup;

void init_Movement_Constants_fSmallAngleS_CombatGroup()
{
    fSmallAngleS_CombatGroup = DEG_1_CombatGroup;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatGroup

// @f4 0x142ab8f50
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatGroup {
extern float DEG_1_CombatGroup;
extern float fSmallAngleSpeedS_CombatGroup;

void init_Movement_Constants_fSmallAngleSpeedS_CombatGroup()
{
    fSmallAngleSpeedS_CombatGroup = DEG_1_CombatGroup;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatGroup

// @f4 0x142ab8f70
namespace ns_init_registerCombatCluster {
struct CombatClusterRegistration;

extern CombatClusterRegistration registerCombatCluster;
void atexit_registerCombatCluster();

void AutoRegisterCombatObject_CombatCluster_ctor(CombatClusterRegistration* registration);
int atexit_atonexit(void (*cleanup)());

void init_registerCombatCluster()
{
    AutoRegisterCombatObject_CombatCluster_ctor(&registerCombatCluster);
    atexit_atonexit(&atexit_registerCombatCluster);
}
}   // namespace ns_init_registerCombatCluster

// @f4 0x142ab8f90
namespace ns_init_usCombatClusterShapeIDConst {
extern unsigned short usCombatClusterShapeIDConst;
unsigned short CombatObjectBase_GenerateClassType(const char*);

void init_usCombatClusterShapeIDConst()
{
    usCombatClusterShapeIDConst = CombatObjectBase_GenerateClassType("Combat Cluster Shape");
}
}   // namespace ns_init_usCombatClusterShapeIDConst

// @f4 0x142ab8fb0
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatGroup {
extern float fBS2HkScaleSC_CombatGroup;
extern float vBS2HkScaleSC_CombatGroup;
extern float vBS2HkScaleSC_m128_f32_1_CombatGroup;
extern float vBS2HkScaleSC_m128_f32_2_CombatGroup;

void init_bhkConvert_vBS2HkScaleSC_CombatGroup()
{
	vBS2HkScaleSC_CombatGroup = fBS2HkScaleSC_CombatGroup;
	vBS2HkScaleSC_m128_f32_1_CombatGroup = fBS2HkScaleSC_CombatGroup;
	vBS2HkScaleSC_m128_f32_2_CombatGroup = fBS2HkScaleSC_CombatGroup;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatGroup

// @f4 0x142ab8fe0
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatGroup {
extern float fHk2BSScaleSC_CombatGroup;
extern float vHk2BSScaleSC_CombatGroup;
extern float vHk2BSScaleSC_m128_f32_1_CombatGroup;
extern float vHk2BSScaleSC_m128_f32_2_CombatGroup;

void init_bhkConvert_vHk2BSScaleSC_CombatGroup()
{
	vHk2BSScaleSC_CombatGroup = fHk2BSScaleSC_CombatGroup;
	vHk2BSScaleSC_m128_f32_1_CombatGroup = fHk2BSScaleSC_CombatGroup;
	vHk2BSScaleSC_m128_f32_2_CombatGroup = fHk2BSScaleSC_CombatGroup;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatGroup

// @f4 0x142bea450
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatGroup {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_3[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_3;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatGroup

// @f4 0x142bea4b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatGroup {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatGroup()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatGroup

// @f4 0x142bea4c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatGroup_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatGroup_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatGroup_2

// @f4 0x142bea4d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatGroup_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatGroup_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatGroup_3

// @f4 0x142bea4e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatGroup_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatGroup_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatGroup_4

// @f4 0x142bea4f0
namespace ns_atexit_CombatGroupMemberKilledSetKey {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatGroupMemberKilledSetKey;
void CombatBlackboardMemberBase_dtor(void *object);

void atexit_CombatGroupMemberKilledSetKey() { CombatBlackboardMemberBase_dtor(&CombatGroupMemberKilledSetKey); }
}   // namespace ns_atexit_CombatGroupMemberKilledSetKey

// @f4 0x142bea500
namespace ns_atexit_registerCombatCluster {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatCluster;

void atexit_registerCombatCluster()
{
    registerCombatCluster = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatCluster
