// Functions of game/ai/combat/CombatBehaviorFlankingMovement in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142abd6b0
namespace ns_init_DEG_1_CombatBehaviorFlankingMovement {
extern float DEG_TO_RAD_CombatBehaviorFlankingMovement;
extern float DEG_1_CombatBehaviorFlankingMovement;

void init_DEG_1_CombatBehaviorFlankingMovement()
{
    DEG_1_CombatBehaviorFlankingMovement = DEG_TO_RAD_CombatBehaviorFlankingMovement;
}
}   // namespace ns_init_DEG_1_CombatBehaviorFlankingMovement

// @f4 0x142abd6d0
namespace ns_init_DEG_360_CombatBehaviorFlankingMovement {
extern float DEG_1_CombatBehaviorFlankingMovement;
extern float DEG_360_CombatBehaviorFlankingMovement;

// Derives one global setting from another at startup.
void init_DEG_360_CombatBehaviorFlankingMovement()
{
    DEG_360_CombatBehaviorFlankingMovement = DEG_1_CombatBehaviorFlankingMovement * 360.0f;
}
}   // namespace ns_init_DEG_360_CombatBehaviorFlankingMovement

// @f4 0x142abd6f0
namespace ns_init_DEG_45_CombatBehaviorFlankingMovement {
extern float DEG_1_CombatBehaviorFlankingMovement;
extern float DEG_45_CombatBehaviorFlankingMovement;

// Derives one global setting from another at startup.
void init_DEG_45_CombatBehaviorFlankingMovement()
{
    DEG_45_CombatBehaviorFlankingMovement = DEG_1_CombatBehaviorFlankingMovement * 45.0f;
}
}   // namespace ns_init_DEG_45_CombatBehaviorFlankingMovement

// @f4 0x142abd710
namespace ns_init_DEG_60_CombatBehaviorFlankingMovement {
extern float DEG_1_CombatBehaviorFlankingMovement;
extern float DEG_60_CombatBehaviorFlankingMovement;

// Derives one global setting from another at startup.
void init_DEG_60_CombatBehaviorFlankingMovement()
{
    DEG_60_CombatBehaviorFlankingMovement = DEG_1_CombatBehaviorFlankingMovement * 60.0f;
}
}   // namespace ns_init_DEG_60_CombatBehaviorFlankingMovement

// @f4 0x142abd730
namespace ns_init_DEG_90_CombatBehaviorFlankingMovement {
extern float DEG_1_CombatBehaviorFlankingMovement;
extern float DEG_90_CombatBehaviorFlankingMovement;

// Derives one global setting from another at startup.
void init_DEG_90_CombatBehaviorFlankingMovement()
{
    DEG_90_CombatBehaviorFlankingMovement = DEG_1_CombatBehaviorFlankingMovement * 90.0f;
}
}   // namespace ns_init_DEG_90_CombatBehaviorFlankingMovement

// @f4 0x142abd750
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorFlankingMovement {
extern unsigned char EmptyIdentifierSC_CombatBehaviorFlankingMovement[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorFlankingMovement()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_CombatBehaviorFlankingMovement, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorFlankingMovement

// @f4 0x142abd760
namespace ns_init_FlankingMovementTree {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeFlankingMovement {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeFlankingMovement FlankingMovementTree;
// vtable of CombatBehaviorTreeFlankingMovement (src: RTTI)
extern const void* const CombatBehaviorTreeFlankingMovement_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void atexit_FlankingMovementTree();
int atexit_atonexit(void (*func)());

// src: RTTI + STRING "FlankingMovement": dynamic initializer of the global CombatBehaviorTreeFlankingMovement
void InitCombatBehaviorTreeFlankingMovement()
{
    CombatBehaviorTree_ctor(&FlankingMovementTree, "FlankingMovement");
    FlankingMovementTree.vtable = CombatBehaviorTreeFlankingMovement_vftable;
    atexit_atonexit(atexit_FlankingMovementTree);
}
}   // namespace ns_init_FlankingMovementTree

// @f4 0x142abd7a0
namespace ns_init_autoRegisterCombatPathDistract {

struct StaticSlot {
    void* vtable;
};

int CombatPathingRequestGeneric_GetClassType_CombatBehaviorFlankingMovement();
void AutoRegisterSmartPtrDerivedPathingType_ctor_CombatBehaviorFlankingMovement(StaticSlot* slot, int value);
void AutoRegisterPathBuilderFactory_ctor_CombatBehaviorFlankingMovement(StaticSlot* slot, int value);
void AutoRegisterCombatPathingRequestGenericPath_ctor_CombatBehaviorFlankingMovement(StaticSlot* slot);
int atexit_atonexit(void (*callback)());
void atexit_autoRegisterCombatPathDistract();

extern StaticSlot autoRegisterCombatPathDistract;
extern StaticSlot autoRegisterCombatPathDistract_at_8;
extern StaticSlot autoRegisterCombatPathDistract_at_10;
extern StaticSlot autoRegisterCombatPathDistract_at_18;
extern StaticSlot autoRegisterCombatPathDistract_at_20;
extern StaticSlot autoRegisterCombatPathDistract_at_28;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_49;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_50;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_51;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_52;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_53;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_54;

// Static initialiser: sets up six registered slots and their vtables, then registers cleanup.
void init_autoRegisterCombatPathDistract() {
    AutoRegisterSmartPtrDerivedPathingType_ctor_CombatBehaviorFlankingMovement(&autoRegisterCombatPathDistract, CombatPathingRequestGeneric_GetClassType_CombatBehaviorFlankingMovement());
    AutoRegisterPathBuilderFactory_ctor_CombatBehaviorFlankingMovement(&autoRegisterCombatPathDistract_at_8, CombatPathingRequestGeneric_GetClassType_CombatBehaviorFlankingMovement());
    AutoRegisterCombatPathingRequestGenericPath_ctor_CombatBehaviorFlankingMovement(&autoRegisterCombatPathDistract_at_10);
    autoRegisterCombatPathDistract.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_49;
    autoRegisterCombatPathDistract_at_8.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_50;
    autoRegisterCombatPathDistract_at_10.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_51;
    autoRegisterCombatPathDistract_at_18.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_52;
    autoRegisterCombatPathDistract_at_20.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_53;
    autoRegisterCombatPathDistract_at_28.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_54;
    atexit_atonexit(atexit_autoRegisterCombatPathDistract);
}
}   // namespace ns_init_autoRegisterCombatPathDistract

// @f4 0x142abd840
namespace ns_init_autoRegisterCombatPathFlank {
// Registers the combat-pathing request specialization whose goal/selection/destination
// policies are all the flanking variants.  src: RTTI 0x1437d4f40

extern "C" {
extern void* autoRegisterCombatPathFlank;
extern void* autoRegisterCombatPathFlank_at_8;
extern void* autoRegisterCombatPathFlank_at_10;
extern void* autoRegisterCombatPathFlank_at_18;
extern void* autoRegisterCombatPathFlank_at_20;
extern void* autoRegisterCombatPathFlank_at_28;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_37[];
extern char AutoRegisterCombatPathingRequestGeneric_vftable_38[];
extern char AutoRegisterCombatPathingRequestGeneric_vftable_39[];
extern char AutoRegisterCombatPathingRequestGeneric_vftable_40[];
extern char AutoRegisterCombatPathingRequestGeneric_vftable_41[];
extern char AutoRegisterCombatPathingRequestGeneric_vftable_42[];
extern char atexit_autoRegisterCombatPathFlank[];

unsigned int CombatPathingRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_2();
void AutoRegisterSmartPtrDerivedPathingType_ctor_CombatBehaviorFlankingMovement_2(void* slot, unsigned int id);
void AutoRegisterPathBuilderFactory_ctor_CombatBehaviorFlankingMovement_2(void* slot, unsigned int id);
void AutoRegisterCombatPathingRequestGenericPath_ctor_CombatBehaviorFlankingMovement_2(void* slot);
void atexit_atonexit(void* instance);
}

void init_autoRegisterCombatPathFlank()
{
    unsigned int firstId = CombatPathingRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_2();
    AutoRegisterSmartPtrDerivedPathingType_ctor_CombatBehaviorFlankingMovement_2(&autoRegisterCombatPathFlank, firstId);
    unsigned int secondId = CombatPathingRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_2();
    AutoRegisterPathBuilderFactory_ctor_CombatBehaviorFlankingMovement_2(&autoRegisterCombatPathFlank_at_8, secondId);
    AutoRegisterCombatPathingRequestGenericPath_ctor_CombatBehaviorFlankingMovement_2(&autoRegisterCombatPathFlank_at_10);

    autoRegisterCombatPathFlank = AutoRegisterCombatPathingRequestGeneric_vftable_37;
    autoRegisterCombatPathFlank_at_8 = AutoRegisterCombatPathingRequestGeneric_vftable_38;
    autoRegisterCombatPathFlank_at_10 = AutoRegisterCombatPathingRequestGeneric_vftable_39;
    autoRegisterCombatPathFlank_at_18 = AutoRegisterCombatPathingRequestGeneric_vftable_40;
    autoRegisterCombatPathFlank_at_20 = AutoRegisterCombatPathingRequestGeneric_vftable_41;
    autoRegisterCombatPathFlank_at_28 = AutoRegisterCombatPathingRequestGeneric_vftable_42;

    atexit_atonexit(&atexit_autoRegisterCombatPathFlank);
}
}   // namespace ns_init_autoRegisterCombatPathFlank

// @f4 0x142abd8e0
namespace ns_init_autoRegisterCombatPathingGoalPolicyFlankDistant {

struct StaticSlot {
    void* vtable;
};

int CombatPathingRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_3();
void AutoRegisterSmartPtrDerivedPathingType_ctor_CombatBehaviorFlankingMovement_3(StaticSlot* slot, int value);
void AutoRegisterPathBuilderFactory_ctor_CombatBehaviorFlankingMovement_3(StaticSlot* slot, int value);
void AutoRegisterCombatPathingRequestGenericPath_ctor_CombatBehaviorFlankingMovement_3(StaticSlot* slot);
int atexit_atonexit(void (*callback)());
void atexit_autoRegisterCombatPathingGoalPolicyFlankDistant();

extern StaticSlot autoRegisterCombatPathingGoalPolicyFlankDistant;
extern StaticSlot autoRegisterCombatPathingGoalPolicyFlankDistant_at_8;
extern StaticSlot autoRegisterCombatPathingGoalPolicyFlankDistant_at_10;
extern StaticSlot autoRegisterCombatPathingGoalPolicyFlankDistant_at_18;
extern StaticSlot autoRegisterCombatPathingGoalPolicyFlankDistant_at_20;
extern StaticSlot autoRegisterCombatPathingGoalPolicyFlankDistant_at_28;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_43;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_44;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_45;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_46;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_47;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_48;

// Static initialiser: sets up six registered slots and their vtables, then registers cleanup.
void init_autoRegisterCombatPathingGoalPolicyFlankDistant() {
    AutoRegisterSmartPtrDerivedPathingType_ctor_CombatBehaviorFlankingMovement_3(&autoRegisterCombatPathingGoalPolicyFlankDistant, CombatPathingRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_3());
    AutoRegisterPathBuilderFactory_ctor_CombatBehaviorFlankingMovement_3(&autoRegisterCombatPathingGoalPolicyFlankDistant_at_8, CombatPathingRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_3());
    AutoRegisterCombatPathingRequestGenericPath_ctor_CombatBehaviorFlankingMovement_3(&autoRegisterCombatPathingGoalPolicyFlankDistant_at_10);
    autoRegisterCombatPathingGoalPolicyFlankDistant.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_43;
    autoRegisterCombatPathingGoalPolicyFlankDistant_at_8.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_44;
    autoRegisterCombatPathingGoalPolicyFlankDistant_at_10.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_45;
    autoRegisterCombatPathingGoalPolicyFlankDistant_at_18.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_46;
    autoRegisterCombatPathingGoalPolicyFlankDistant_at_20.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_47;
    autoRegisterCombatPathingGoalPolicyFlankDistant_at_28.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_48;
    atexit_atonexit(atexit_autoRegisterCombatPathingGoalPolicyFlankDistant);
}
}   // namespace ns_init_autoRegisterCombatPathingGoalPolicyFlankDistant

// @f4 0x142abd980
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorFlankingMovement {
extern float fHk2BSScaleSC_CombatBehaviorFlankingMovement;
extern float fBS2HkScaleSC_CombatBehaviorFlankingMovement;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatBehaviorFlankingMovement()
{
    fBS2HkScaleSC_CombatBehaviorFlankingMovement = 1.0f / fHk2BSScaleSC_CombatBehaviorFlankingMovement;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorFlankingMovement

// @f4 0x142abd9a0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorFlankingMovement {
extern float DEG_15_CombatBehaviorFlankingMovement;
extern float fMaxAngleToConsiderForwardC_CombatBehaviorFlankingMovement;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorFlankingMovement()
{
    fMaxAngleToConsiderForwardC_CombatBehaviorFlankingMovement = DEG_15_CombatBehaviorFlankingMovement;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorFlankingMovement

// @f4 0x142abd9c0
namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorFlankingMovement {
extern float DEG_1_CombatBehaviorFlankingMovement;
extern float fSmallAngleS_CombatBehaviorFlankingMovement;

void init_Movement_Constants_fSmallAngleS_CombatBehaviorFlankingMovement()
{
    fSmallAngleS_CombatBehaviorFlankingMovement = DEG_1_CombatBehaviorFlankingMovement;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorFlankingMovement

// @f4 0x142abd9e0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorFlankingMovement {
extern float DEG_1_CombatBehaviorFlankingMovement;
extern float fSmallAngleSpeedS_CombatBehaviorFlankingMovement;

void init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorFlankingMovement()
{
    fSmallAngleSpeedS_CombatBehaviorFlankingMovement = DEG_1_CombatBehaviorFlankingMovement;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorFlankingMovement

// @f4 0x142abda00
namespace ns_init_registerCombatFlankingSearchData {
struct GlobalObject;
extern GlobalObject registerCombatFlankingSearchData;
void AutoRegisterCombatObject_CombatFlankingSearchData_ctor(GlobalObject* object);
void atexit_registerCombatFlankingSearchData();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatFlankingSearchData()
{
    AutoRegisterCombatObject_CombatFlankingSearchData_ctor(&registerCombatFlankingSearchData);
    return atexit_atonexit(atexit_registerCombatFlankingSearchData);
}
}   // namespace ns_init_registerCombatFlankingSearchData

// @f4 0x142abda20
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorFlankingMovement {
extern float fBS2HkScaleSC_CombatBehaviorFlankingMovement;
extern float vBS2HkScaleSC_CombatBehaviorFlankingMovement;
extern float vBS2HkScaleSC_m128_f32_1_CombatBehaviorFlankingMovement;
extern float vBS2HkScaleSC_m128_f32_2_CombatBehaviorFlankingMovement;

void init_bhkConvert_vBS2HkScaleSC_CombatBehaviorFlankingMovement()
{
	vBS2HkScaleSC_CombatBehaviorFlankingMovement = fBS2HkScaleSC_CombatBehaviorFlankingMovement;
	vBS2HkScaleSC_m128_f32_1_CombatBehaviorFlankingMovement = fBS2HkScaleSC_CombatBehaviorFlankingMovement;
	vBS2HkScaleSC_m128_f32_2_CombatBehaviorFlankingMovement = fBS2HkScaleSC_CombatBehaviorFlankingMovement;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorFlankingMovement

// @f4 0x142abda50
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorFlankingMovement {
extern float fHk2BSScaleSC_CombatBehaviorFlankingMovement;
extern float vHk2BSScaleSC_CombatBehaviorFlankingMovement;
extern float vHk2BSScaleSC_m128_f32_1_CombatBehaviorFlankingMovement;
extern float vHk2BSScaleSC_m128_f32_2_CombatBehaviorFlankingMovement;

void init_bhkConvert_vHk2BSScaleSC_CombatBehaviorFlankingMovement()
{
	vHk2BSScaleSC_CombatBehaviorFlankingMovement = fHk2BSScaleSC_CombatBehaviorFlankingMovement;
	vHk2BSScaleSC_m128_f32_1_CombatBehaviorFlankingMovement = fHk2BSScaleSC_CombatBehaviorFlankingMovement;
	vHk2BSScaleSC_m128_f32_2_CombatBehaviorFlankingMovement = fHk2BSScaleSC_CombatBehaviorFlankingMovement;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorFlankingMovement

// @f4 0x142bec1a0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorFlankingMovement {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorFlankingMovement()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorFlankingMovement

// @f4 0x142bec200
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorFlankingMovement {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorFlankingMovement()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorFlankingMovement

// @f4 0x142bec210
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorFlankingMovement_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorFlankingMovement_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorFlankingMovement_2

// @f4 0x142bec220
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorFlankingMovement_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorFlankingMovement_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorFlankingMovement_3

// @f4 0x142bec230
namespace ns_atexit_FlankingMovementTree {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FlankingMovementTree;
void CombatBehaviorTree_dtor(void *object);

void atexit_FlankingMovementTree() { CombatBehaviorTree_dtor(&FlankingMovementTree); }
}   // namespace ns_atexit_FlankingMovementTree

// @f4 0x142bec240
namespace ns_atexit_autoRegisterCombatPathDistract {
class BSPathingRequest;
class CombatObjectBase;

// Creates objects of one kind for a factory.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Creates the path builder of one kind of request.
class IPathBuilderFactoryBase
{
public:
    virtual ~IPathBuilderFactoryBase() {}
};

// Objects that register combat path and creator types while the program starts.
struct CreatorRegistrations
{
    IBSTCreator<BSPathingRequest> creator0;
    IPathBuilderFactoryBase creator1;
    IBSTCreator<CombatObjectBase> creator2;
    IBSTCreator<CombatObjectBase> creator3;
    IBSTCreator<CombatObjectBase> creator4;
    IBSTCreator<CombatObjectBase> creator5;
};
extern CreatorRegistrations autoRegisterCombatPathDistract;

// Exit-time destructor of the registrations: the last one is destroyed first.
void atexit_autoRegisterCombatPathDistract()
{
    autoRegisterCombatPathDistract.~CreatorRegistrations();
}
}   // namespace ns_atexit_autoRegisterCombatPathDistract

// @f4 0x142bec280
namespace ns_atexit_autoRegisterCombatPathFlank {
class BSPathingRequest;
class CombatObjectBase;

// Creates objects of one kind for a factory.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Creates the path builder of one kind of request.
class IPathBuilderFactoryBase
{
public:
    virtual ~IPathBuilderFactoryBase() {}
};

// Objects that register combat path and creator types while the program starts.
struct CreatorRegistrations
{
    IBSTCreator<BSPathingRequest> creator0;
    IPathBuilderFactoryBase creator1;
    IBSTCreator<CombatObjectBase> creator2;
    IBSTCreator<CombatObjectBase> creator3;
    IBSTCreator<CombatObjectBase> creator4;
    IBSTCreator<CombatObjectBase> creator5;
};
extern CreatorRegistrations autoRegisterCombatPathFlank;

// Exit-time destructor of the registrations: the last one is destroyed first.
void atexit_autoRegisterCombatPathFlank()
{
    autoRegisterCombatPathFlank.~CreatorRegistrations();
}
}   // namespace ns_atexit_autoRegisterCombatPathFlank

// @f4 0x142bec2c0
namespace ns_atexit_autoRegisterCombatPathingGoalPolicyFlankDistant {
class BSPathingRequest;
class CombatObjectBase;

// Creates objects of one kind for a factory.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Creates the path builder of one kind of request.
class IPathBuilderFactoryBase
{
public:
    virtual ~IPathBuilderFactoryBase() {}
};

// Objects that register combat path and creator types while the program starts.
struct CreatorRegistrations
{
    IBSTCreator<BSPathingRequest> creator0;
    IPathBuilderFactoryBase creator1;
    IBSTCreator<CombatObjectBase> creator2;
    IBSTCreator<CombatObjectBase> creator3;
    IBSTCreator<CombatObjectBase> creator4;
    IBSTCreator<CombatObjectBase> creator5;
};
extern CreatorRegistrations autoRegisterCombatPathingGoalPolicyFlankDistant;

// Exit-time destructor of the registrations: the last one is destroyed first.
void atexit_autoRegisterCombatPathingGoalPolicyFlankDistant()
{
    autoRegisterCombatPathingGoalPolicyFlankDistant.~CreatorRegistrations();
}
}   // namespace ns_atexit_autoRegisterCombatPathingGoalPolicyFlankDistant

// @f4 0x142bec300
namespace ns_atexit_BSTSingletonImplicit_instance_CombatBehaviorFlankingMovement {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray BSTSingletonImplicit_instance_35;
void BSTArray_DestructItems_CombatBehaviorChargingMovement_2(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_BSTSingletonImplicit_instance_CombatBehaviorFlankingMovement()
{
    if (BSTSingletonImplicit_instance_35.heap.data) {
        BSTArray_DestructItems_CombatBehaviorChargingMovement_2(&BSTSingletonImplicit_instance_35, 0, BSTSingletonImplicit_instance_35.base.size);
        BSTSingletonImplicit_instance_35.heap.Deallocate();
        BSTSingletonImplicit_instance_35.base.size = 0;
    }
    BSTArrayBase_dtor(&BSTSingletonImplicit_instance_35.base);
    BSTArrayHeapAllocator_dtor(&BSTSingletonImplicit_instance_35.heap);
}
}   // namespace ns_atexit_BSTSingletonImplicit_instance_CombatBehaviorFlankingMovement

// @f4 0x142bec360
namespace ns_atexit_registerCombatFlankingSearchData {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatFlankingSearchData;

void atexit_registerCombatFlankingSearchData()
{
    registerCombatFlankingSearchData = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatFlankingSearchData

// @f4 0x142bec370
namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFlankingMovement {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeConditionalNode_type_17;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFlankingMovement() { BSFixedString_dtor(&CombatBehaviorTreeConditionalNode_type_17); }
}   // namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFlankingMovement

// @f4 0x142bec380
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlankingMovement {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorChase_GetClassType_type;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlankingMovement() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_CombatBehaviorChase_GetClassType_type); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlankingMovement

// @f4 0x142bec390
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlankingMovement_2 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_61;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlankingMovement_2() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_61); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlankingMovement_2

// @f4 0x142bec3a0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlankingMovement_3 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_GetClassType_type;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlankingMovement_3() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_GetClassType_type); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlankingMovement_3

// @f4 0x142bec3b0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlankingMovement_4 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_62;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlankingMovement_4() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_62); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlankingMovement_4

// @f4 0x142bec3c0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlankingMovement_5 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorStalk_GetClassType_type;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlankingMovement_5() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_CombatBehaviorStalk_GetClassType_type); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlankingMovement_5

// @f4 0x142bec3d0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlankingMovement_6 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_63;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlankingMovement_6() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_63); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlankingMovement_6
