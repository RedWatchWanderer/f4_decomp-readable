// Functions of game/ai/combat/CombatPathUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include "NiPoint3.h"
#include <math.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14123b270
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_60 {
int CombatPathDestinationRefs_Update(uint8_t* field, void* object);
void CombatPath_SetState(void* object, int value);
void CombatPath_Restart(void* object);

struct Object
{
    uint8_t unknown000[0x40];
    uint8_t unknown040;
};

void CombatPathT_UpdateDestination_CombatPathUtilities_59(Object* object)
{
    int status = CombatPathDestinationRefs_Update(&object->unknown040, object);
    switch (status)
    {
    case 1:
        CombatPath_SetState(object, 6);
        break;
    case 2:
        CombatPath_Restart(object);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_60

// @f4 0x14123b2c0
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_61 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatPathUtilities_60(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_61

// @f4 0x14123b2f0
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_62 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatPathUtilities_61(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_62

// @f4 0x14123b320
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_63 {
int CombatPathDestinationRef_Update(uint8_t* field, void* object);
void CombatPath_SetState(void* object, int value);
void CombatPath_Restart(void* object);

struct Object
{
    uint8_t unknown000[0x40];
    uint8_t unknown040;
};

void CombatPathT_UpdateDestination_CombatPathUtilities_62(Object* object)
{
    int status = CombatPathDestinationRef_Update(&object->unknown040, object);
    switch (status)
    {
    case 1:
        CombatPath_SetState(object, 6);
        break;
    case 2:
        CombatPath_Restart(object);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_63

// @f4 0x14123b370
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_64 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatPathUtilities_63(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_64

// @f4 0x14123b3a0
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_65 {
int CombatPathDestinationRef_Update(void* request, void* path);
void CombatPath_SetState(void* path, int state);
void CombatPath_Restart(void* path);

// src: RTTI CombatPathT; REASONED dispatches the embedded request's state.
void UpdateCombatPathRequestState(void* path) {
    switch (CombatPathDestinationRef_Update(static_cast<unsigned char*>(path) + 0x40, path)) {
    case 1:
        CombatPath_SetState(path, 6);
        break;
    case 2:
        CombatPath_Restart(path);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_65

// @f4 0x14123b3f0
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_66 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatPathUtilities_64(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_66

// @f4 0x14123b420
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_67 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatPathUtilities_65(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_67

// @f4 0x14123b450
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_68 {
int CombatPathDestinationRefs_Update(uint8_t* field, void* object);
void CombatPath_SetState(void* object, int value);
void CombatPath_Restart(void* object);

struct Object
{
    uint8_t unknown000[0x40];
    uint8_t unknown040;
};

void CombatPathT_UpdateDestination_CombatPathUtilities_66(Object* object)
{
    int status = CombatPathDestinationRefs_Update(&object->unknown040, object);
    switch (status)
    {
    case 1:
        CombatPath_SetState(object, 6);
        break;
    case 2:
        CombatPath_Restart(object);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_68

// @f4 0x142ac0b30
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatPathUtilities {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatPathUtilities();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatPathUtilities() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatPathUtilities);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatPathUtilities

// @f4 0x142ac0b60
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatPathUtilities {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatPathUtilities()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatPathUtilities

// @f4 0x142ac0b70
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatPathUtilities {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatPathUtilities();

void init_BSResource_StreamerTraits_MaxKeyValue_CombatPathUtilities()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatPathUtilities);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatPathUtilities

// @f4 0x142ac0b80
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatPathUtilities_2 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatPathUtilities_2();

void init_BSResource_StreamerTraits_MaxKeyValue_CombatPathUtilities_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatPathUtilities_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatPathUtilities_2

// @f4 0x142ac0b90
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatPathUtilities_3 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatPathUtilities_3();

void init_BSResource_StreamerTraits_MaxKeyValue_CombatPathUtilities_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatPathUtilities_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatPathUtilities_3

// @f4 0x142ac0ba0
namespace ns_init_CombatEventT_CombatPathTeleportEvent_uiEventID_CombatPathUtilities {
extern uint32_t CombatEvent_GenerateEventID_uiEventTypeCounter;
extern uint32_t CombatEventT_CombatPathTeleportEvent_uiEventID;

void init_CombatEventT_CombatPathTeleportEvent_uiEventID_CombatPathUtilities()
{
    uint32_t value = CombatEvent_GenerateEventID_uiEventTypeCounter;
    CombatEventT_CombatPathTeleportEvent_uiEventID = value;
    CombatEvent_GenerateEventID_uiEventTypeCounter = value + 1;
}
}   // namespace ns_init_CombatEventT_CombatPathTeleportEvent_uiEventID_CombatPathUtilities

// @f4 0x142ac0bc0
namespace ns_init_DEG_15_CombatPathUtilities {
extern float DEG_1_CombatPathUtilities;
extern float real_41700000;
extern float DEG_15_CombatPathUtilities;

void init_DEG_15_CombatPathUtilities()
{
	DEG_15_CombatPathUtilities = real_41700000 * DEG_1_CombatPathUtilities;
}
}   // namespace ns_init_DEG_15_CombatPathUtilities

// @f4 0x142ac0be0
namespace ns_init_DEG_1_CombatPathUtilities {
extern float DEG_TO_RAD_CombatPathUtilities;
extern float DEG_1_CombatPathUtilities;

void init_DEG_1_CombatPathUtilities()
{
    DEG_1_CombatPathUtilities = DEG_TO_RAD_CombatPathUtilities;
}
}   // namespace ns_init_DEG_1_CombatPathUtilities

// @f4 0x142ac0c00
namespace ns_init_DEG_360_CombatPathUtilities {
extern float DEG_1_CombatPathUtilities;
extern float real_43b40000;
extern float DEG_360_CombatPathUtilities;

void init_DEG_360_CombatPathUtilities()
{
	DEG_360_CombatPathUtilities = real_43b40000 * DEG_1_CombatPathUtilities;
}
}   // namespace ns_init_DEG_360_CombatPathUtilities

// @f4 0x142ac0c20
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatPathUtilities {
extern unsigned char EmptyIdentifierSC_CombatPathUtilities[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatPathUtilities()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_CombatPathUtilities, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatPathUtilities

// @f4 0x142ac0c30
namespace ns_init_autoRegisterCombatPathMovementMessageTeleportEvent {
uint32_t CombatPathMovementMessageEvent_CombatPathTeleportEvent_GetClassType();
void AutoRegisterPathing_ctor_CombatPathUtilities(void* object, uint32_t value);
int atexit_atonexit(void (*handler)());
void atexit_autoRegisterCombatPathMovementMessageTeleportEvent();

extern char autoRegisterCombatPathMovementMessageTeleportEvent;

// Static initializer: constructs the global object from the current value and registers its exit-time destructor.
void init_autoRegisterCombatPathMovementMessageTeleportEvent()
{
    AutoRegisterPathing_ctor_CombatPathUtilities(&autoRegisterCombatPathMovementMessageTeleportEvent, CombatPathMovementMessageEvent_CombatPathTeleportEvent_GetClassType());
    atexit_atonexit(atexit_autoRegisterCombatPathMovementMessageTeleportEvent);
}
}   // namespace ns_init_autoRegisterCombatPathMovementMessageTeleportEvent

// @f4 0x142ac0c60
namespace ns_init_autoRegisterCombatPathingRequestFollowActor {
struct StaticSlot {
    void* vtable;
};

int CombatPathingRequestGeneric_GetClassType_CombatPathUtilities();
void AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathUtilities(StaticSlot* slot, int value);
void AutoRegisterPathBuilderFactory_ctor_CombatPathUtilities(StaticSlot* slot, int value);
void AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathUtilities(StaticSlot* slot);
int atexit_atonexit(void (*callback)());
void atexit_autoRegisterCombatPathingRequestFollowActor();

extern StaticSlot autoRegisterCombatPathingRequestFollowActor;
extern StaticSlot autoRegisterCombatPathingRequestFollowActor_at_8;
extern StaticSlot autoRegisterCombatPathingRequestFollowActor_at_10;
extern StaticSlot autoRegisterCombatPathingRequestFollowActor_at_18;
extern StaticSlot autoRegisterCombatPathingRequestFollowActor_at_20;
extern StaticSlot autoRegisterCombatPathingRequestFollowActor_at_28;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_103;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_104;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_105;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_106;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_107;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_108;

// Static initialiser: sets up six registered slots and their vtables, then registers cleanup.
void init_autoRegisterCombatPathingRequestFollowActor() {
    AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathUtilities(&autoRegisterCombatPathingRequestFollowActor, CombatPathingRequestGeneric_GetClassType_CombatPathUtilities());
    AutoRegisterPathBuilderFactory_ctor_CombatPathUtilities(&autoRegisterCombatPathingRequestFollowActor_at_8, CombatPathingRequestGeneric_GetClassType_CombatPathUtilities());
    AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathUtilities(&autoRegisterCombatPathingRequestFollowActor_at_10);
    autoRegisterCombatPathingRequestFollowActor.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_103;
    autoRegisterCombatPathingRequestFollowActor_at_8.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_104;
    autoRegisterCombatPathingRequestFollowActor_at_10.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_105;
    autoRegisterCombatPathingRequestFollowActor_at_18.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_106;
    autoRegisterCombatPathingRequestFollowActor_at_20.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_107;
    autoRegisterCombatPathingRequestFollowActor_at_28.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_108;
    atexit_atonexit(atexit_autoRegisterCombatPathingRequestFollowActor);
}
}   // namespace ns_init_autoRegisterCombatPathingRequestFollowActor

// @f4 0x142ac0d00
namespace ns_init_autoRegisterCombatPathingRequestRetreat {
struct StaticSlot {
    void* vtable;
};

int CombatPathingRequestGeneric_GetClassType_CombatBehaviorCloseMovement();
void AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathUtilities_2(StaticSlot* slot, int value);
void AutoRegisterPathBuilderFactory_ctor_CombatPathUtilities_2(StaticSlot* slot, int value);
void AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathUtilities_2(StaticSlot* slot);
int atexit_atonexit(void (*callback)());
void atexit_autoRegisterCombatPathingRequestRetreat();

extern StaticSlot autoRegisterCombatPathingRequestRetreat;
extern StaticSlot autoRegisterCombatPathingRequestRetreat_at_8;
extern StaticSlot autoRegisterCombatPathingRequestRetreat_at_10;
extern StaticSlot autoRegisterCombatPathingRequestRetreat_at_18;
extern StaticSlot autoRegisterCombatPathingRequestRetreat_at_20;
extern StaticSlot autoRegisterCombatPathingRequestRetreat_at_28;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_97;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_98;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_99;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_100;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_101;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_102;

// Static initialiser: sets up six registered slots and their vtables, then registers cleanup.
void init_autoRegisterCombatPathingRequestRetreat() {
    AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathUtilities_2(&autoRegisterCombatPathingRequestRetreat, CombatPathingRequestGeneric_GetClassType_CombatBehaviorCloseMovement());
    AutoRegisterPathBuilderFactory_ctor_CombatPathUtilities_2(&autoRegisterCombatPathingRequestRetreat_at_8, CombatPathingRequestGeneric_GetClassType_CombatBehaviorCloseMovement());
    AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathUtilities_2(&autoRegisterCombatPathingRequestRetreat_at_10);
    autoRegisterCombatPathingRequestRetreat.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_97;
    autoRegisterCombatPathingRequestRetreat_at_8.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_98;
    autoRegisterCombatPathingRequestRetreat_at_10.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_99;
    autoRegisterCombatPathingRequestRetreat_at_18.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_100;
    autoRegisterCombatPathingRequestRetreat_at_20.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_101;
    autoRegisterCombatPathingRequestRetreat_at_28.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_102;
    atexit_atonexit(atexit_autoRegisterCombatPathingRequestRetreat);
}
}   // namespace ns_init_autoRegisterCombatPathingRequestRetreat

// @f4 0x142ac0e00
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatPathUtilities {
extern float fHk2BSScaleSC_CombatPathUtilities;
extern float fBS2HkScaleSC_CombatPathUtilities;

float init_bhkConvert_fBS2HkScaleSC_CombatPathUtilities()
{
    fBS2HkScaleSC_CombatPathUtilities = 1.0f / fHk2BSScaleSC_CombatPathUtilities;
    return 1.0f / fHk2BSScaleSC_CombatPathUtilities;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatPathUtilities

// @f4 0x142ac0e20
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatPathUtilities {
extern float DEG_15_CombatPathUtilities;
extern float fMaxAngleToConsiderForwardC_CombatPathUtilities;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatPathUtilities()
{
    fMaxAngleToConsiderForwardC_CombatPathUtilities = DEG_15_CombatPathUtilities;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatPathUtilities

// @f4 0x142ac0e40
namespace ns_init_Movement_Constants_fSmallAngleS_CombatPathUtilities {
extern float DEG_1_CombatPathUtilities;
extern float fSmallAngleS_CombatPathUtilities;

void init_Movement_Constants_fSmallAngleS_CombatPathUtilities()
{
    fSmallAngleS_CombatPathUtilities = DEG_1_CombatPathUtilities;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatPathUtilities

// @f4 0x142ac0e60
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatPathUtilities {
extern float DEG_1_CombatPathUtilities;
extern float fSmallAngleSpeedS_CombatPathUtilities;

void init_Movement_Constants_fSmallAngleSpeedS_CombatPathUtilities()
{
    fSmallAngleSpeedS_CombatPathUtilities = DEG_1_CombatPathUtilities;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatPathUtilities

// @f4 0x142ac0e80
namespace ns_init_registerCombatApproachTargetPathController {
extern unsigned char registerCombatApproachTargetPathController[];
void AutoRegisterCombatObject_CombatApproachTargetPathController_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_registerCombatApproachTargetPathController();

void init_registerCombatApproachTargetPathController()
{
    AutoRegisterCombatObject_CombatApproachTargetPathController_ctor(registerCombatApproachTargetPathController);
    atexit_atonexit(atexit_registerCombatApproachTargetPathController);
}
}   // namespace ns_init_registerCombatApproachTargetPathController

// @f4 0x142ac0ea0
namespace ns_init_registerCombatFollowTargetPathController {
extern unsigned char registerCombatFollowTargetPathController[];
void AutoRegisterCombatObject_CombatFollowTargetPathController_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_registerCombatFollowTargetPathController();

void init_registerCombatFollowTargetPathController()
{
    AutoRegisterCombatObject_CombatFollowTargetPathController_ctor(registerCombatFollowTargetPathController);
    atexit_atonexit(atexit_registerCombatFollowTargetPathController);
}
}   // namespace ns_init_registerCombatFollowTargetPathController

// @f4 0x142ac0ec0
namespace ns_init_registerCombatPath_Flight_Actor {
struct StaticObject {
    void* vtable;
};

extern StaticObject registerCombatPath_Flight_Actor;
extern StaticObject registerCombatPath_Flight_Actor_at_8;
extern StaticObject registerCombatPath_Flight_Actor_at_10;
extern StaticObject registerCombatPath_Flight_Actor_at_18;
extern char AutoRegisterCombatPath_vftable_45;
extern char AutoRegisterCombatPath_vftable_46;
extern char AutoRegisterCombatPath_vftable_47;
extern char AutoRegisterCombatPath_vftable_48;

void atexit_registerCombatPath_Flight_Actor();

void AutoRegisterCombatObject_ctor_CombatPathUtilities_57(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathUtilities_39(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathUtilities_21(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathUtilities_3(StaticObject* object);
int atexit_atonexit(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int init_registerCombatPath_Flight_Actor()
{
    AutoRegisterCombatObject_ctor_CombatPathUtilities_57(&registerCombatPath_Flight_Actor);
    AutoRegisterCombatObject_ctor_CombatPathUtilities_39(&registerCombatPath_Flight_Actor_at_8);
    AutoRegisterCombatObject_ctor_CombatPathUtilities_21(&registerCombatPath_Flight_Actor_at_10);
    AutoRegisterCombatObject_ctor_CombatPathUtilities_3(&registerCombatPath_Flight_Actor_at_18);
    registerCombatPath_Flight_Actor.vtable = &AutoRegisterCombatPath_vftable_45;
    registerCombatPath_Flight_Actor_at_8.vtable = &AutoRegisterCombatPath_vftable_46;
    registerCombatPath_Flight_Actor_at_10.vtable = &AutoRegisterCombatPath_vftable_47;
    registerCombatPath_Flight_Actor_at_18.vtable = &AutoRegisterCombatPath_vftable_48;
    return atexit_atonexit(atexit_registerCombatPath_Flight_Actor);
}
}   // namespace ns_init_registerCombatPath_Flight_Actor

// @f4 0x142ac0f40
namespace ns_init_registerCombatPath_Flight_Location {
struct StaticObject {
    void* vtable;
};

extern StaticObject registerCombatPath_Flight_Location;
extern StaticObject registerCombatPath_Flight_Location_at_8;
extern StaticObject registerCombatPath_Flight_Location_at_10;
extern StaticObject registerCombatPath_Flight_Location_at_18;
extern char AutoRegisterCombatPath_vftable_37;
extern char AutoRegisterCombatPath_vftable_38;
extern char AutoRegisterCombatPath_vftable_39;
extern char AutoRegisterCombatPath_vftable_40;

void atexit_registerCombatPath_Flight_Location();

void AutoRegisterCombatObject_ctor_CombatPathUtilities_58(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathUtilities_40(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathUtilities_22(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathUtilities_4(StaticObject* object);
int atexit_atonexit(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int init_registerCombatPath_Flight_Location()
{
    AutoRegisterCombatObject_ctor_CombatPathUtilities_58(&registerCombatPath_Flight_Location);
    AutoRegisterCombatObject_ctor_CombatPathUtilities_40(&registerCombatPath_Flight_Location_at_8);
    AutoRegisterCombatObject_ctor_CombatPathUtilities_22(&registerCombatPath_Flight_Location_at_10);
    AutoRegisterCombatObject_ctor_CombatPathUtilities_4(&registerCombatPath_Flight_Location_at_18);
    registerCombatPath_Flight_Location.vtable = &AutoRegisterCombatPath_vftable_37;
    registerCombatPath_Flight_Location_at_8.vtable = &AutoRegisterCombatPath_vftable_38;
    registerCombatPath_Flight_Location_at_10.vtable = &AutoRegisterCombatPath_vftable_39;
    registerCombatPath_Flight_Location_at_18.vtable = &AutoRegisterCombatPath_vftable_40;
    return atexit_atonexit(atexit_registerCombatPath_Flight_Location);
}
}   // namespace ns_init_registerCombatPath_Flight_Location

// @f4 0x142ac0fc0
namespace ns_init_registerCombatPath_Flight_Ref {
struct StaticObject {
    void* vtable;
};

extern StaticObject registerCombatPath_Flight_Ref;
extern StaticObject registerCombatPath_Flight_Ref_at_8;
extern StaticObject registerCombatPath_Flight_Ref_at_10;
extern StaticObject registerCombatPath_Flight_Ref_at_18;
extern char AutoRegisterCombatPath_vftable_41;
extern char AutoRegisterCombatPath_vftable_42;
extern char AutoRegisterCombatPath_vftable_43;
extern char AutoRegisterCombatPath_vftable_44;

void atexit_registerCombatPath_Flight_Ref();

void AutoRegisterCombatObject_ctor_CombatPathUtilities_59(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathUtilities_41(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathUtilities_23(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathUtilities_5(StaticObject* object);
int atexit_atonexit(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int init_registerCombatPath_Flight_Ref()
{
    AutoRegisterCombatObject_ctor_CombatPathUtilities_59(&registerCombatPath_Flight_Ref);
    AutoRegisterCombatObject_ctor_CombatPathUtilities_41(&registerCombatPath_Flight_Ref_at_8);
    AutoRegisterCombatObject_ctor_CombatPathUtilities_23(&registerCombatPath_Flight_Ref_at_10);
    AutoRegisterCombatObject_ctor_CombatPathUtilities_5(&registerCombatPath_Flight_Ref_at_18);
    registerCombatPath_Flight_Ref.vtable = &AutoRegisterCombatPath_vftable_41;
    registerCombatPath_Flight_Ref_at_8.vtable = &AutoRegisterCombatPath_vftable_42;
    registerCombatPath_Flight_Ref_at_10.vtable = &AutoRegisterCombatPath_vftable_43;
    registerCombatPath_Flight_Ref_at_18.vtable = &AutoRegisterCombatPath_vftable_44;
    return atexit_atonexit(atexit_registerCombatPath_Flight_Ref);
}
}   // namespace ns_init_registerCombatPath_Flight_Ref

// @f4 0x142ac1040
namespace ns_init_registerCombatPath_FlyingAttack_None {
struct CombatPathRegistration
{
    const void* const* dispatch;
};

extern CombatPathRegistration registerCombatPath_FlyingAttack_None;
extern CombatPathRegistration registerCombatPath_FlyingAttack_None_at_8;
extern CombatPathRegistration registerCombatPath_FlyingAttack_None_at_10;
extern CombatPathRegistration registerCombatPath_FlyingAttack_None_at_18;
extern const void* const AutoRegisterCombatPath_vftable_61[];
extern const void* const AutoRegisterCombatPath_vftable_62[];
extern const void* const AutoRegisterCombatPath_vftable_63[];
extern const void* const AutoRegisterCombatPath_vftable_64[];

void AutoRegisterCombatObject_ctor_CombatPathUtilities_60(CombatPathRegistration* registration);
void AutoRegisterCombatObject_ctor_CombatPathUtilities_42(CombatPathRegistration* registration);
void AutoRegisterCombatObject_ctor_CombatPathUtilities_24(CombatPathRegistration* registration);
void AutoRegisterCombatObject_ctor_CombatPathUtilities_6(CombatPathRegistration* registration);
void atexit_registerCombatPath_FlyingAttack_None();
int atexit_atonexit(void (*cleanup)());

int init_registerCombatPath_FlyingAttack_None()
{
    AutoRegisterCombatObject_ctor_CombatPathUtilities_60(&registerCombatPath_FlyingAttack_None);
    AutoRegisterCombatObject_ctor_CombatPathUtilities_42(&registerCombatPath_FlyingAttack_None_at_8);
    AutoRegisterCombatObject_ctor_CombatPathUtilities_24(&registerCombatPath_FlyingAttack_None_at_10);
    AutoRegisterCombatObject_ctor_CombatPathUtilities_6(&registerCombatPath_FlyingAttack_None_at_18);

    registerCombatPath_FlyingAttack_None.dispatch = AutoRegisterCombatPath_vftable_61;
    registerCombatPath_FlyingAttack_None_at_8.dispatch = AutoRegisterCombatPath_vftable_62;
    registerCombatPath_FlyingAttack_None_at_10.dispatch = AutoRegisterCombatPath_vftable_63;
    registerCombatPath_FlyingAttack_None_at_18.dispatch = AutoRegisterCombatPath_vftable_64;
    return atexit_atonexit(atexit_registerCombatPath_FlyingAttack_None);
}
}   // namespace ns_init_registerCombatPath_FlyingAttack_None

// @f4 0x142ac10c0
namespace ns_init_registerCombatPath_Hover_None {

struct StaticObject {
    void* vtable;
};

extern StaticObject registerCombatPath_Hover_None;
extern StaticObject registerCombatPath_Hover_None_at_8;
extern StaticObject registerCombatPath_Hover_None_at_10;
extern StaticObject registerCombatPath_Hover_None_at_18;
extern char AutoRegisterCombatPath_vftable_57;
extern char AutoRegisterCombatPath_vftable_58;
extern char AutoRegisterCombatPath_vftable_59;
extern char AutoRegisterCombatPath_vftable_60;

void atexit_registerCombatPath_Hover_None();

void AutoRegisterCombatObject_ctor_CombatPathUtilities_61(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathUtilities_43(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathUtilities_25(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathUtilities_7(StaticObject* object);
int atexit_atonexit(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int init_registerCombatPath_Hover_None()
{
    AutoRegisterCombatObject_ctor_CombatPathUtilities_61(&registerCombatPath_Hover_None);
    AutoRegisterCombatObject_ctor_CombatPathUtilities_43(&registerCombatPath_Hover_None_at_8);
    AutoRegisterCombatObject_ctor_CombatPathUtilities_25(&registerCombatPath_Hover_None_at_10);
    AutoRegisterCombatObject_ctor_CombatPathUtilities_7(&registerCombatPath_Hover_None_at_18);
    registerCombatPath_Hover_None.vtable = &AutoRegisterCombatPath_vftable_57;
    registerCombatPath_Hover_None_at_8.vtable = &AutoRegisterCombatPath_vftable_58;
    registerCombatPath_Hover_None_at_10.vtable = &AutoRegisterCombatPath_vftable_59;
    registerCombatPath_Hover_None_at_18.vtable = &AutoRegisterCombatPath_vftable_60;
    return atexit_atonexit(atexit_registerCombatPath_Hover_None);
}
}   // namespace ns_init_registerCombatPath_Hover_None

// @f4 0x142ac1140
namespace ns_init_registerCombatPath_Landing_Location {

struct StaticObject {
    void* vtable;
};

extern StaticObject registerCombatPath_Landing_Location;
extern StaticObject registerCombatPath_Landing_Location_at_8;
extern StaticObject registerCombatPath_Landing_Location_at_10;
extern StaticObject registerCombatPath_Landing_Location_at_18;
extern char AutoRegisterCombatPath_vftable_53;
extern char AutoRegisterCombatPath_vftable_54;
extern char AutoRegisterCombatPath_vftable_55;
extern char AutoRegisterCombatPath_vftable_56;

void atexit_registerCombatPath_Landing_Location();

void AutoRegisterCombatObject_ctor_CombatPathUtilities_62(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathUtilities_44(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathUtilities_26(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathUtilities_8(StaticObject* object);
int atexit_atonexit(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int init_registerCombatPath_Landing_Location()
{
    AutoRegisterCombatObject_ctor_CombatPathUtilities_62(&registerCombatPath_Landing_Location);
    AutoRegisterCombatObject_ctor_CombatPathUtilities_44(&registerCombatPath_Landing_Location_at_8);
    AutoRegisterCombatObject_ctor_CombatPathUtilities_26(&registerCombatPath_Landing_Location_at_10);
    AutoRegisterCombatObject_ctor_CombatPathUtilities_8(&registerCombatPath_Landing_Location_at_18);
    registerCombatPath_Landing_Location.vtable = &AutoRegisterCombatPath_vftable_53;
    registerCombatPath_Landing_Location_at_8.vtable = &AutoRegisterCombatPath_vftable_54;
    registerCombatPath_Landing_Location_at_10.vtable = &AutoRegisterCombatPath_vftable_55;
    registerCombatPath_Landing_Location_at_18.vtable = &AutoRegisterCombatPath_vftable_56;
    return atexit_atonexit(atexit_registerCombatPath_Landing_Location);
}
}   // namespace ns_init_registerCombatPath_Landing_Location

// @f4 0x142ac11c0
namespace ns_init_registerCombatPath_Multi_Locations {

struct StaticObject {
    void* vtable;
};

extern StaticObject registerCombatPath_Multi_Locations;
extern StaticObject registerCombatPath_Multi_Locations_at_8;
extern StaticObject registerCombatPath_Multi_Locations_at_10;
extern StaticObject registerCombatPath_Multi_Locations_at_18;
extern char AutoRegisterCombatPath_vftable_13;
extern char AutoRegisterCombatPath_vftable_14;
extern char AutoRegisterCombatPath_vftable_15;
extern char AutoRegisterCombatPath_vftable_16;

void atexit_registerCombatPath_Multi_Locations();

void AutoRegisterCombatObject_ctor_CombatPathUtilities_63(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathUtilities_45(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathUtilities_27(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathUtilities_9(StaticObject* object);
int atexit_atonexit(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int init_registerCombatPath_Multi_Locations()
{
    AutoRegisterCombatObject_ctor_CombatPathUtilities_63(&registerCombatPath_Multi_Locations);
    AutoRegisterCombatObject_ctor_CombatPathUtilities_45(&registerCombatPath_Multi_Locations_at_8);
    AutoRegisterCombatObject_ctor_CombatPathUtilities_27(&registerCombatPath_Multi_Locations_at_10);
    AutoRegisterCombatObject_ctor_CombatPathUtilities_9(&registerCombatPath_Multi_Locations_at_18);
    registerCombatPath_Multi_Locations.vtable = &AutoRegisterCombatPath_vftable_13;
    registerCombatPath_Multi_Locations_at_8.vtable = &AutoRegisterCombatPath_vftable_14;
    registerCombatPath_Multi_Locations_at_10.vtable = &AutoRegisterCombatPath_vftable_15;
    registerCombatPath_Multi_Locations_at_18.vtable = &AutoRegisterCombatPath_vftable_16;
    return atexit_atonexit(atexit_registerCombatPath_Multi_Locations);
}
}   // namespace ns_init_registerCombatPath_Multi_Locations

// @f4 0x142ac1240
namespace ns_init_registerCombatPath_Multi_Refs {

struct StaticObject {
    void* vtable;
};

extern StaticObject registerCombatPath_Multi_Refs;
extern StaticObject registerCombatPath_Multi_Refs_at_8;
extern StaticObject registerCombatPath_Multi_Refs_at_10;
extern StaticObject registerCombatPath_Multi_Refs_at_18;
extern char AutoRegisterCombatPath_vftable_17;
extern char AutoRegisterCombatPath_vftable_18;
extern char AutoRegisterCombatPath_vftable_19;
extern char AutoRegisterCombatPath_vftable_20;

void atexit_registerCombatPath_Multi_Refs();

void AutoRegisterCombatObject_ctor_CombatPathUtilities_64(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathUtilities_46(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathUtilities_28(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathUtilities_10(StaticObject* object);
int atexit_atonexit(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int init_registerCombatPath_Multi_Refs()
{
    AutoRegisterCombatObject_ctor_CombatPathUtilities_64(&registerCombatPath_Multi_Refs);
    AutoRegisterCombatObject_ctor_CombatPathUtilities_46(&registerCombatPath_Multi_Refs_at_8);
    AutoRegisterCombatObject_ctor_CombatPathUtilities_28(&registerCombatPath_Multi_Refs_at_10);
    AutoRegisterCombatObject_ctor_CombatPathUtilities_10(&registerCombatPath_Multi_Refs_at_18);
    registerCombatPath_Multi_Refs.vtable = &AutoRegisterCombatPath_vftable_17;
    registerCombatPath_Multi_Refs_at_8.vtable = &AutoRegisterCombatPath_vftable_18;
    registerCombatPath_Multi_Refs_at_10.vtable = &AutoRegisterCombatPath_vftable_19;
    registerCombatPath_Multi_Refs_at_18.vtable = &AutoRegisterCombatPath_vftable_20;
    return atexit_atonexit(atexit_registerCombatPath_Multi_Refs);
}
}   // namespace ns_init_registerCombatPath_Multi_Refs

// @f4 0x142ac12c0
namespace ns_init_registerCombatPath_Orbit_Location {

struct StaticObject {
    void* vtable;
};

extern StaticObject registerCombatPath_Orbit_Location;
extern StaticObject registerCombatPath_Orbit_Location_at_8;
extern StaticObject registerCombatPath_Orbit_Location_at_10;
extern StaticObject registerCombatPath_Orbit_Location_at_18;
extern char AutoRegisterCombatPath_vftable_49;
extern char AutoRegisterCombatPath_vftable_50;
extern char AutoRegisterCombatPath_vftable_51;
extern char AutoRegisterCombatPath_vftable_52;

void atexit_registerCombatPath_Orbit_Location();

void AutoRegisterCombatObject_ctor_CombatPathUtilities_65(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathUtilities_47(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathUtilities_29(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathUtilities_11(StaticObject* object);
int atexit_atonexit(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int init_registerCombatPath_Orbit_Location()
{
    AutoRegisterCombatObject_ctor_CombatPathUtilities_65(&registerCombatPath_Orbit_Location);
    AutoRegisterCombatObject_ctor_CombatPathUtilities_47(&registerCombatPath_Orbit_Location_at_8);
    AutoRegisterCombatObject_ctor_CombatPathUtilities_29(&registerCombatPath_Orbit_Location_at_10);
    AutoRegisterCombatObject_ctor_CombatPathUtilities_11(&registerCombatPath_Orbit_Location_at_18);
    registerCombatPath_Orbit_Location.vtable = &AutoRegisterCombatPath_vftable_49;
    registerCombatPath_Orbit_Location_at_8.vtable = &AutoRegisterCombatPath_vftable_50;
    registerCombatPath_Orbit_Location_at_10.vtable = &AutoRegisterCombatPath_vftable_51;
    registerCombatPath_Orbit_Location_at_18.vtable = &AutoRegisterCombatPath_vftable_52;
    return atexit_atonexit(atexit_registerCombatPath_Orbit_Location);
}
}   // namespace ns_init_registerCombatPath_Orbit_Location

// @f4 0x142ac1340
namespace ns_init_registerCombatPath_Rotate_Location {

struct StaticObject {
    void* vtable;
};

extern StaticObject registerCombatPath_Rotate_Location;
extern StaticObject registerCombatPath_Rotate_Location_at_8;
extern StaticObject registerCombatPath_Rotate_Location_at_10;
extern StaticObject registerCombatPath_Rotate_Location_at_18;
extern char AutoRegisterCombatPath_vftable_33;
extern char AutoRegisterCombatPath_vftable_34;
extern char AutoRegisterCombatPath_vftable_35;
extern char AutoRegisterCombatPath_vftable_36;

void atexit_registerCombatPath_Rotate_Location();

void AutoRegisterCombatObject_ctor_CombatPathUtilities_66(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathUtilities_48(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathUtilities_30(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathUtilities_12(StaticObject* object);
int atexit_atonexit(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int init_registerCombatPath_Rotate_Location()
{
    AutoRegisterCombatObject_ctor_CombatPathUtilities_66(&registerCombatPath_Rotate_Location);
    AutoRegisterCombatObject_ctor_CombatPathUtilities_48(&registerCombatPath_Rotate_Location_at_8);
    AutoRegisterCombatObject_ctor_CombatPathUtilities_30(&registerCombatPath_Rotate_Location_at_10);
    AutoRegisterCombatObject_ctor_CombatPathUtilities_12(&registerCombatPath_Rotate_Location_at_18);
    registerCombatPath_Rotate_Location.vtable = &AutoRegisterCombatPath_vftable_33;
    registerCombatPath_Rotate_Location_at_8.vtable = &AutoRegisterCombatPath_vftable_34;
    registerCombatPath_Rotate_Location_at_10.vtable = &AutoRegisterCombatPath_vftable_35;
    registerCombatPath_Rotate_Location_at_18.vtable = &AutoRegisterCombatPath_vftable_36;
    return atexit_atonexit(atexit_registerCombatPath_Rotate_Location);
}
}   // namespace ns_init_registerCombatPath_Rotate_Location

// @f4 0x142ac13c0
namespace ns_init_registerCombatPath_Standard_Actor {

struct StaticObject {
    void* vtable;
};

extern StaticObject registerCombatPath_Standard_Actor;
extern StaticObject registerCombatPath_Standard_Actor_at_8;
extern StaticObject registerCombatPath_Standard_Actor_at_10;
extern StaticObject registerCombatPath_Standard_Actor_at_18;
extern char AutoRegisterCombatPath_vftable_9;
extern char AutoRegisterCombatPath_vftable_10;
extern char AutoRegisterCombatPath_vftable_11;
extern char AutoRegisterCombatPath_vftable_12;

void atexit_registerCombatPath_Standard_Actor();

void AutoRegisterCombatObject_ctor_CombatPathUtilities_67(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathUtilities_49(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathUtilities_31(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathUtilities_13(StaticObject* object);
int atexit_atonexit(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int init_registerCombatPath_Standard_Actor()
{
    AutoRegisterCombatObject_ctor_CombatPathUtilities_67(&registerCombatPath_Standard_Actor);
    AutoRegisterCombatObject_ctor_CombatPathUtilities_49(&registerCombatPath_Standard_Actor_at_8);
    AutoRegisterCombatObject_ctor_CombatPathUtilities_31(&registerCombatPath_Standard_Actor_at_10);
    AutoRegisterCombatObject_ctor_CombatPathUtilities_13(&registerCombatPath_Standard_Actor_at_18);
    registerCombatPath_Standard_Actor.vtable = &AutoRegisterCombatPath_vftable_9;
    registerCombatPath_Standard_Actor_at_8.vtable = &AutoRegisterCombatPath_vftable_10;
    registerCombatPath_Standard_Actor_at_10.vtable = &AutoRegisterCombatPath_vftable_11;
    registerCombatPath_Standard_Actor_at_18.vtable = &AutoRegisterCombatPath_vftable_12;
    return atexit_atonexit(atexit_registerCombatPath_Standard_Actor);
}
}   // namespace ns_init_registerCombatPath_Standard_Actor

// @f4 0x142ac1440
namespace ns_init_registerCombatPath_Standard_Location {

struct StaticObject {
    void* vtable;
};

extern StaticObject registerCombatPath_Standard_Location;
extern StaticObject registerCombatPath_Standard_Location_at_8;
extern StaticObject registerCombatPath_Standard_Location_at_10;
extern StaticObject registerCombatPath_Standard_Location_at_18;
extern char AutoRegisterCombatPath_vftable;
extern char AutoRegisterCombatPath_vftable_2;
extern char AutoRegisterCombatPath_vftable_3;
extern char AutoRegisterCombatPath_vftable_4;

void atexit_registerCombatPath_Standard_Location();

void AutoRegisterCombatObject_ctor_CombatPathUtilities_68(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathUtilities_50(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathUtilities_32(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathUtilities_14(StaticObject* object);
int atexit_atonexit(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int init_registerCombatPath_Standard_Location()
{
    AutoRegisterCombatObject_ctor_CombatPathUtilities_68(&registerCombatPath_Standard_Location);
    AutoRegisterCombatObject_ctor_CombatPathUtilities_50(&registerCombatPath_Standard_Location_at_8);
    AutoRegisterCombatObject_ctor_CombatPathUtilities_32(&registerCombatPath_Standard_Location_at_10);
    AutoRegisterCombatObject_ctor_CombatPathUtilities_14(&registerCombatPath_Standard_Location_at_18);
    registerCombatPath_Standard_Location.vtable = &AutoRegisterCombatPath_vftable;
    registerCombatPath_Standard_Location_at_8.vtable = &AutoRegisterCombatPath_vftable_2;
    registerCombatPath_Standard_Location_at_10.vtable = &AutoRegisterCombatPath_vftable_3;
    registerCombatPath_Standard_Location_at_18.vtable = &AutoRegisterCombatPath_vftable_4;
    return atexit_atonexit(atexit_registerCombatPath_Standard_Location);
}
}   // namespace ns_init_registerCombatPath_Standard_Location

// @f4 0x142ac14c0
namespace ns_init_registerCombatPath_Standard_Ref {

struct StaticObject {
    void* vtable;
};

extern StaticObject registerCombatPath_Standard_Ref;
extern StaticObject registerCombatPath_Standard_Ref_at_8;
extern StaticObject registerCombatPath_Standard_Ref_at_10;
extern StaticObject registerCombatPath_Standard_Ref_at_18;
extern char AutoRegisterCombatPath_vftable_5;
extern char AutoRegisterCombatPath_vftable_6;
extern char AutoRegisterCombatPath_vftable_7;
extern char AutoRegisterCombatPath_vftable_8;

void atexit_registerCombatPath_Standard_Ref();

void AutoRegisterCombatObject_ctor_CombatPathUtilities_69(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathUtilities_51(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathUtilities_33(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathUtilities_15(StaticObject* object);
int atexit_atonexit(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int init_registerCombatPath_Standard_Ref()
{
    AutoRegisterCombatObject_ctor_CombatPathUtilities_69(&registerCombatPath_Standard_Ref);
    AutoRegisterCombatObject_ctor_CombatPathUtilities_51(&registerCombatPath_Standard_Ref_at_8);
    AutoRegisterCombatObject_ctor_CombatPathUtilities_33(&registerCombatPath_Standard_Ref_at_10);
    AutoRegisterCombatObject_ctor_CombatPathUtilities_15(&registerCombatPath_Standard_Ref_at_18);
    registerCombatPath_Standard_Ref.vtable = &AutoRegisterCombatPath_vftable_5;
    registerCombatPath_Standard_Ref_at_8.vtable = &AutoRegisterCombatPath_vftable_6;
    registerCombatPath_Standard_Ref_at_10.vtable = &AutoRegisterCombatPath_vftable_7;
    registerCombatPath_Standard_Ref_at_18.vtable = &AutoRegisterCombatPath_vftable_8;
    return atexit_atonexit(atexit_registerCombatPath_Standard_Ref);
}
}   // namespace ns_init_registerCombatPath_Standard_Ref

// @f4 0x142ac1540
namespace ns_init_registerCombatPath_Straight_Location {

struct StaticObject {
    void* vtable;
};

extern StaticObject registerCombatPath_Straight_Location;
extern StaticObject registerCombatPath_Straight_Location_at_8;
extern StaticObject registerCombatPath_Straight_Location_at_10;
extern StaticObject registerCombatPath_Straight_Location_at_18;
extern char AutoRegisterCombatPath_vftable_29;
extern char AutoRegisterCombatPath_vftable_30;
extern char AutoRegisterCombatPath_vftable_31;
extern char AutoRegisterCombatPath_vftable_32;

void atexit_registerCombatPath_Straight_Location();

void AutoRegisterCombatObject_ctor_CombatPathUtilities_70(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathUtilities_52(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathUtilities_34(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathUtilities_16(StaticObject* object);
int atexit_atonexit(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int init_registerCombatPath_Straight_Location()
{
    AutoRegisterCombatObject_ctor_CombatPathUtilities_70(&registerCombatPath_Straight_Location);
    AutoRegisterCombatObject_ctor_CombatPathUtilities_52(&registerCombatPath_Straight_Location_at_8);
    AutoRegisterCombatObject_ctor_CombatPathUtilities_34(&registerCombatPath_Straight_Location_at_10);
    AutoRegisterCombatObject_ctor_CombatPathUtilities_16(&registerCombatPath_Straight_Location_at_18);
    registerCombatPath_Straight_Location.vtable = &AutoRegisterCombatPath_vftable_29;
    registerCombatPath_Straight_Location_at_8.vtable = &AutoRegisterCombatPath_vftable_30;
    registerCombatPath_Straight_Location_at_10.vtable = &AutoRegisterCombatPath_vftable_31;
    registerCombatPath_Straight_Location_at_18.vtable = &AutoRegisterCombatPath_vftable_32;
    return atexit_atonexit(atexit_registerCombatPath_Straight_Location);
}
}   // namespace ns_init_registerCombatPath_Straight_Location

// @f4 0x142ac15c0
namespace ns_init_registerCombatPath_WeightedMulti_Locations {

struct StaticObject {
    void* vtable;
};

extern StaticObject registerCombatPath_WeightedMulti_Locations;
extern StaticObject registerCombatPath_WeightedMulti_Locations_at_8;
extern StaticObject registerCombatPath_WeightedMulti_Locations_at_10;
extern StaticObject registerCombatPath_WeightedMulti_Locations_at_18;
extern char AutoRegisterCombatPath_vftable_21;
extern char AutoRegisterCombatPath_vftable_22;
extern char AutoRegisterCombatPath_vftable_23;
extern char AutoRegisterCombatPath_vftable_24;

void atexit_registerCombatPath_WeightedMulti_Locations();

void AutoRegisterCombatObject_ctor_CombatPathUtilities_71(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathUtilities_53(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathUtilities_35(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathUtilities_17(StaticObject* object);
int atexit_atonexit(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int init_registerCombatPath_WeightedMulti_Locations()
{
    AutoRegisterCombatObject_ctor_CombatPathUtilities_71(&registerCombatPath_WeightedMulti_Locations);
    AutoRegisterCombatObject_ctor_CombatPathUtilities_53(&registerCombatPath_WeightedMulti_Locations_at_8);
    AutoRegisterCombatObject_ctor_CombatPathUtilities_35(&registerCombatPath_WeightedMulti_Locations_at_10);
    AutoRegisterCombatObject_ctor_CombatPathUtilities_17(&registerCombatPath_WeightedMulti_Locations_at_18);
    registerCombatPath_WeightedMulti_Locations.vtable = &AutoRegisterCombatPath_vftable_21;
    registerCombatPath_WeightedMulti_Locations_at_8.vtable = &AutoRegisterCombatPath_vftable_22;
    registerCombatPath_WeightedMulti_Locations_at_10.vtable = &AutoRegisterCombatPath_vftable_23;
    registerCombatPath_WeightedMulti_Locations_at_18.vtable = &AutoRegisterCombatPath_vftable_24;
    return atexit_atonexit(atexit_registerCombatPath_WeightedMulti_Locations);
}
}   // namespace ns_init_registerCombatPath_WeightedMulti_Locations

// @f4 0x142ac1640
namespace ns_init_registerCombatPath_WeightedMulti_Refs {

struct StaticObject {
    void* vtable;
};

extern StaticObject registerCombatPath_WeightedMulti_Refs;
extern StaticObject registerCombatPath_WeightedMulti_Refs_at_8;
extern StaticObject registerCombatPath_WeightedMulti_Refs_at_10;
extern StaticObject registerCombatPath_WeightedMulti_Refs_at_18;
extern char AutoRegisterCombatPath_vftable_25;
extern char AutoRegisterCombatPath_vftable_26;
extern char AutoRegisterCombatPath_vftable_27;
extern char AutoRegisterCombatPath_vftable_28;

void atexit_registerCombatPath_WeightedMulti_Refs();

void AutoRegisterCombatObject_ctor_CombatPathUtilities_72(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathUtilities_54(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathUtilities_36(StaticObject* object);
void AutoRegisterCombatObject_ctor_CombatPathUtilities_18(StaticObject* object);
int atexit_atonexit(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int init_registerCombatPath_WeightedMulti_Refs()
{
    AutoRegisterCombatObject_ctor_CombatPathUtilities_72(&registerCombatPath_WeightedMulti_Refs);
    AutoRegisterCombatObject_ctor_CombatPathUtilities_54(&registerCombatPath_WeightedMulti_Refs_at_8);
    AutoRegisterCombatObject_ctor_CombatPathUtilities_36(&registerCombatPath_WeightedMulti_Refs_at_10);
    AutoRegisterCombatObject_ctor_CombatPathUtilities_18(&registerCombatPath_WeightedMulti_Refs_at_18);
    registerCombatPath_WeightedMulti_Refs.vtable = &AutoRegisterCombatPath_vftable_25;
    registerCombatPath_WeightedMulti_Refs_at_8.vtable = &AutoRegisterCombatPath_vftable_26;
    registerCombatPath_WeightedMulti_Refs_at_10.vtable = &AutoRegisterCombatPath_vftable_27;
    registerCombatPath_WeightedMulti_Refs_at_18.vtable = &AutoRegisterCombatPath_vftable_28;
    return atexit_atonexit(atexit_registerCombatPath_WeightedMulti_Refs);
}
}   // namespace ns_init_registerCombatPath_WeightedMulti_Refs

// @f4 0x142ac16c0
namespace ns_init_registerCombatPathingTweener {
extern unsigned char registerCombatPathingTweener[];
void AutoRegisterCombatObject_CombatPathingTweener_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_registerCombatPathingTweener();

void init_registerCombatPathingTweener()
{
    AutoRegisterCombatObject_CombatPathingTweener_ctor(registerCombatPathingTweener);
    atexit_atonexit(atexit_registerCombatPathingTweener);
}
}   // namespace ns_init_registerCombatPathingTweener

// @f4 0x142ac16e0
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatPathUtilities {
extern float fBS2HkScaleSC_CombatPathUtilities;
extern float vBS2HkScaleSC_CombatPathUtilities;
extern float vBS2HkScaleSC_m128_f32_1_CombatPathUtilities;
extern float vBS2HkScaleSC_m128_f32_2_CombatPathUtilities;

void init_bhkConvert_vBS2HkScaleSC_CombatPathUtilities()
{
	vBS2HkScaleSC_CombatPathUtilities = fBS2HkScaleSC_CombatPathUtilities;
	vBS2HkScaleSC_m128_f32_1_CombatPathUtilities = fBS2HkScaleSC_CombatPathUtilities;
	vBS2HkScaleSC_m128_f32_2_CombatPathUtilities = fBS2HkScaleSC_CombatPathUtilities;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatPathUtilities

// @f4 0x142ac1710
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatPathUtilities {
extern float fHk2BSScaleSC_CombatPathUtilities;
extern float vHk2BSScaleSC_CombatPathUtilities;
extern float vHk2BSScaleSC_m128_f32_1_CombatPathUtilities;
extern float vHk2BSScaleSC_m128_f32_2_CombatPathUtilities;

void init_bhkConvert_vHk2BSScaleSC_CombatPathUtilities()
{
	vHk2BSScaleSC_CombatPathUtilities = fHk2BSScaleSC_CombatPathUtilities;
	vHk2BSScaleSC_m128_f32_1_CombatPathUtilities = fHk2BSScaleSC_CombatPathUtilities;
	vHk2BSScaleSC_m128_f32_2_CombatPathUtilities = fHk2BSScaleSC_CombatPathUtilities;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatPathUtilities

// @f4 0x142bedaa0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatPathUtilities {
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
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatPathUtilities()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatPathUtilities

// @f4 0x142bedb00
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatPathUtilities {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatPathUtilities()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatPathUtilities

// @f4 0x142bedb10
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatPathUtilities_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatPathUtilities_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatPathUtilities_2

// @f4 0x142bedb20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatPathUtilities_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatPathUtilities_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatPathUtilities_3

// @f4 0x142bedb30
namespace ns_atexit_autoRegisterCombatPathMovementMessageTeleportEvent {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementMessage_vftable;
extern void* autoRegisterCombatPathMovementMessageTeleportEvent;

void atexit_autoRegisterCombatPathMovementMessageTeleportEvent()
{
    autoRegisterCombatPathMovementMessageTeleportEvent = &IBSTCreator_MovementMessage_vftable;
}
}   // namespace ns_atexit_autoRegisterCombatPathMovementMessageTeleportEvent

// @f4 0x142bedb40
namespace ns_atexit_autoRegisterCombatPathingRequestFollowActor {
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
extern CreatorRegistrations autoRegisterCombatPathingRequestFollowActor;

// Exit-time destructor of the registrations: the last one is destroyed first.
void atexit_autoRegisterCombatPathingRequestFollowActor()
{
    autoRegisterCombatPathingRequestFollowActor.~CreatorRegistrations();
}
}   // namespace ns_atexit_autoRegisterCombatPathingRequestFollowActor

// @f4 0x142bedb80
namespace ns_atexit_autoRegisterCombatPathingRequestRetreat {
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
extern CreatorRegistrations autoRegisterCombatPathingRequestRetreat;

// Exit-time destructor of the registrations: the last one is destroyed first.
void atexit_autoRegisterCombatPathingRequestRetreat()
{
    autoRegisterCombatPathingRequestRetreat.~CreatorRegistrations();
}
}   // namespace ns_atexit_autoRegisterCombatPathingRequestRetreat

// @f4 0x142bedc00
namespace ns_atexit_registerCombatApproachTargetPathController {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatApproachTargetPathController;

void atexit_registerCombatApproachTargetPathController()
{
    registerCombatApproachTargetPathController = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatApproachTargetPathController

// @f4 0x142bedc10
namespace ns_atexit_registerCombatFollowTargetPathController {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatFollowTargetPathController;

void atexit_registerCombatFollowTargetPathController()
{
    registerCombatFollowTargetPathController = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatFollowTargetPathController

// @f4 0x142bedc20
namespace ns_atexit_registerCombatPath_Flight_Actor {
class CombatObjectBase;

// Creates objects of one kind for a factory.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Objects that register combat path and creator types while the program starts.
struct CreatorRegistrations
{
    IBSTCreator<CombatObjectBase> creator0;
    IBSTCreator<CombatObjectBase> creator1;
    IBSTCreator<CombatObjectBase> creator2;
    IBSTCreator<CombatObjectBase> creator3;
};
extern CreatorRegistrations registerCombatPath_Flight_Actor;

// Exit-time destructor of the registrations: the last one is destroyed first.
void atexit_registerCombatPath_Flight_Actor()
{
    registerCombatPath_Flight_Actor.~CreatorRegistrations();
}
}   // namespace ns_atexit_registerCombatPath_Flight_Actor

// @f4 0x142bedc50
namespace ns_atexit_registerCombatPath_Flight_Location {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatPath_Flight_Location;
extern void* registerCombatPath_Flight_Location_at_8;
extern void* registerCombatPath_Flight_Location_at_10;
extern void* registerCombatPath_Flight_Location_at_18;

void* atexit_registerCombatPath_Flight_Location()
{
    registerCombatPath_Flight_Location_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Flight_Location_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Flight_Location_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Flight_Location = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatPath_Flight_Location

// @f4 0x142bedc80
namespace ns_atexit_registerCombatPath_Flight_Ref {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatPath_Flight_Ref;
extern void* registerCombatPath_Flight_Ref_at_8;
extern void* registerCombatPath_Flight_Ref_at_10;
extern void* registerCombatPath_Flight_Ref_at_18;

void* atexit_registerCombatPath_Flight_Ref()
{
    registerCombatPath_Flight_Ref_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Flight_Ref_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Flight_Ref_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Flight_Ref = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatPath_Flight_Ref

// @f4 0x142bedcb0
namespace ns_atexit_registerCombatPath_FlyingAttack_None {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatPath_FlyingAttack_None;
extern void* registerCombatPath_FlyingAttack_None_at_8;
extern void* registerCombatPath_FlyingAttack_None_at_10;
extern void* registerCombatPath_FlyingAttack_None_at_18;

void* atexit_registerCombatPath_FlyingAttack_None()
{
    registerCombatPath_FlyingAttack_None_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_FlyingAttack_None_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_FlyingAttack_None_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_FlyingAttack_None = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatPath_FlyingAttack_None

// @f4 0x142bedce0
namespace ns_atexit_registerCombatPath_Hover_None {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatPath_Hover_None;
extern void* registerCombatPath_Hover_None_at_8;
extern void* registerCombatPath_Hover_None_at_10;
extern void* registerCombatPath_Hover_None_at_18;

void* atexit_registerCombatPath_Hover_None()
{
    registerCombatPath_Hover_None_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Hover_None_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Hover_None_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Hover_None = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatPath_Hover_None

// @f4 0x142bedd10
namespace ns_atexit_registerCombatPath_Landing_Location {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatPath_Landing_Location;
extern void* registerCombatPath_Landing_Location_at_8;
extern void* registerCombatPath_Landing_Location_at_10;
extern void* registerCombatPath_Landing_Location_at_18;

void* atexit_registerCombatPath_Landing_Location()
{
    registerCombatPath_Landing_Location_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Landing_Location_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Landing_Location_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Landing_Location = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatPath_Landing_Location

// @f4 0x142bedd40
namespace ns_atexit_registerCombatPath_Multi_Locations {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatPath_Multi_Locations;
extern void* registerCombatPath_Multi_Locations_at_8;
extern void* registerCombatPath_Multi_Locations_at_10;
extern void* registerCombatPath_Multi_Locations_at_18;

void* atexit_registerCombatPath_Multi_Locations()
{
    registerCombatPath_Multi_Locations_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Multi_Locations_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Multi_Locations_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Multi_Locations = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatPath_Multi_Locations

// @f4 0x142bedd70
namespace ns_atexit_registerCombatPath_Multi_Refs {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatPath_Multi_Refs;
extern void* registerCombatPath_Multi_Refs_at_8;
extern void* registerCombatPath_Multi_Refs_at_10;
extern void* registerCombatPath_Multi_Refs_at_18;

void* atexit_registerCombatPath_Multi_Refs()
{
    registerCombatPath_Multi_Refs_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Multi_Refs_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Multi_Refs_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Multi_Refs = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatPath_Multi_Refs

// @f4 0x142bedda0
namespace ns_atexit_registerCombatPath_Orbit_Location {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatPath_Orbit_Location;
extern void* registerCombatPath_Orbit_Location_at_8;
extern void* registerCombatPath_Orbit_Location_at_10;
extern void* registerCombatPath_Orbit_Location_at_18;

void* atexit_registerCombatPath_Orbit_Location()
{
    registerCombatPath_Orbit_Location_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Orbit_Location_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Orbit_Location_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Orbit_Location = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatPath_Orbit_Location

// @f4 0x142beddd0
namespace ns_atexit_registerCombatPath_Rotate_Location {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatPath_Rotate_Location;
extern void* registerCombatPath_Rotate_Location_at_8;
extern void* registerCombatPath_Rotate_Location_at_10;
extern void* registerCombatPath_Rotate_Location_at_18;

void* atexit_registerCombatPath_Rotate_Location()
{
    registerCombatPath_Rotate_Location_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Rotate_Location_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Rotate_Location_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Rotate_Location = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatPath_Rotate_Location

// @f4 0x142bede00
namespace ns_atexit_registerCombatPath_Standard_Actor {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatPath_Standard_Actor;
extern void* registerCombatPath_Standard_Actor_at_8;
extern void* registerCombatPath_Standard_Actor_at_10;
extern void* registerCombatPath_Standard_Actor_at_18;

void* atexit_registerCombatPath_Standard_Actor()
{
    registerCombatPath_Standard_Actor_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Standard_Actor_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Standard_Actor_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Standard_Actor = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatPath_Standard_Actor

// @f4 0x142bede30
namespace ns_atexit_registerCombatPath_Standard_Location {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatPath_Standard_Location;
extern void* registerCombatPath_Standard_Location_at_8;
extern void* registerCombatPath_Standard_Location_at_10;
extern void* registerCombatPath_Standard_Location_at_18;

void* atexit_registerCombatPath_Standard_Location()
{
    registerCombatPath_Standard_Location_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Standard_Location_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Standard_Location_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Standard_Location = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatPath_Standard_Location

// @f4 0x142bede60
namespace ns_atexit_registerCombatPath_Standard_Ref {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatPath_Standard_Ref;
extern void* registerCombatPath_Standard_Ref_at_8;
extern void* registerCombatPath_Standard_Ref_at_10;
extern void* registerCombatPath_Standard_Ref_at_18;

void* atexit_registerCombatPath_Standard_Ref()
{
    registerCombatPath_Standard_Ref_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Standard_Ref_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Standard_Ref_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Standard_Ref = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatPath_Standard_Ref

// @f4 0x142bede90
namespace ns_atexit_registerCombatPath_Straight_Location {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatPath_Straight_Location;
extern void* registerCombatPath_Straight_Location_at_8;
extern void* registerCombatPath_Straight_Location_at_10;
extern void* registerCombatPath_Straight_Location_at_18;

void* atexit_registerCombatPath_Straight_Location()
{
    registerCombatPath_Straight_Location_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Straight_Location_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Straight_Location_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_Straight_Location = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatPath_Straight_Location

// @f4 0x142bedec0
namespace ns_atexit_registerCombatPath_WeightedMulti_Locations {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatPath_WeightedMulti_Locations;
extern void* registerCombatPath_WeightedMulti_Locations_at_8;
extern void* registerCombatPath_WeightedMulti_Locations_at_10;
extern void* registerCombatPath_WeightedMulti_Locations_at_18;

void* atexit_registerCombatPath_WeightedMulti_Locations()
{
    registerCombatPath_WeightedMulti_Locations_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_WeightedMulti_Locations_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_WeightedMulti_Locations_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_WeightedMulti_Locations = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatPath_WeightedMulti_Locations

// @f4 0x142bedef0
namespace ns_atexit_registerCombatPath_WeightedMulti_Refs {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* registerCombatPath_WeightedMulti_Refs;
extern void* registerCombatPath_WeightedMulti_Refs_at_8;
extern void* registerCombatPath_WeightedMulti_Refs_at_10;
extern void* registerCombatPath_WeightedMulti_Refs_at_18;

void* atexit_registerCombatPath_WeightedMulti_Refs()
{
    registerCombatPath_WeightedMulti_Refs_at_18 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_WeightedMulti_Refs_at_10 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_WeightedMulti_Refs_at_8 = IBSTCreator_CombatObjectBase_vftable;
    registerCombatPath_WeightedMulti_Refs = IBSTCreator_CombatObjectBase_vftable;
    return IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatPath_WeightedMulti_Refs

// @f4 0x142bedf20
namespace ns_atexit_registerCombatPathingTweener {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatPathingTweener;

void atexit_registerCombatPathingTweener()
{
    registerCombatPathingTweener = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatPathingTweener
