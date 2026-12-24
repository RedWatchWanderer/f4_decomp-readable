// Functions of shared/camera/CameraCaster in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <emmintrin.h>
#include <utility>

// @f4 0x140822cf0
namespace ns_lambda_3917b636_operator_call_CameraCaster {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_4;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_3917b636_operator_call_CameraCaster(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_CameraCaster

// @f4 0x140822d40
namespace ns_lambda_4b841932_operator_call_CameraCaster {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_CameraCaster(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_CameraCaster

// @f4 0x1408263f0
namespace ns_lambda_4f119525_operator_call {
class VisitedItem;

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t lambda_4f119525_operator_call(VisitedItem* const& item)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(item);
    return 1;
}
}   // namespace ns_lambda_4f119525_operator_call

// @f4 0x140826420
namespace ns_lambda_218c895b_operator_call {
class VisitedItem;

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t lambda_218c895b_operator_call(VisitedItem* const& item)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(item);
    return 1;
}
}   // namespace ns_lambda_218c895b_operator_call

// @f4 0x140826440
namespace ns_IsValidCollision {
struct Handle {
    uint32_t value;
};

struct RefCounter {
    virtual void unk00();
    virtual void Release();
    long refCount;
};

struct Reference {
    uint8_t unk00[0x1a];
    uint8_t kind;
    uint8_t unk1b[5];
    RefCounter counter;
    uint8_t unk30[0xa0];
    uint32_t x;
    uint32_t y;
    uint32_t z;
};

struct AVObject {
    uint8_t unk00[0xb8];
    uint32_t z;
    float distance;
    uint8_t unkc0[0x48];
    uint8_t flag108;
};

struct Vector3 {
    uint32_t x;
    uint32_t y;
    uint32_t z;
};

struct ShapeCastResult {
    uint8_t unk00[0x4c];
    int32_t flags;
};

struct World {};
struct Camera {};
struct Global {
    uint8_t unk00[0x40];
    uint32_t flag;
};

extern Reference* TESObjectREFR_pPlayerRefr;
extern Global* BSTSingletonSDMBase_pinstanceS_57;
extern Camera* BSTSingletonSDMBase_pinstanceS_6;
extern float fActorFadeOutBoundMax_uValue_str;

Reference* TESObjectREFR_FindReferenceFor3D(AVObject* av);
bool PlayerCamera_QCameraEquals(Camera* camera, uint32_t value);
Handle* TESObjectREFR_GetHandle(Reference* ref, Handle* out);
void HK2NI_NiPoint3_hkVector4f(Vector3* point, ShapeCastResult* result);
bool bhkUtilFunctions_IsShapecastResultBackfaceHit(ShapeCastResult* result, World* world);

static inline void AddRef(Reference* ref)
{
    if (ref)
        _InterlockedIncrement(&ref->counter.refCount);
}

static inline void ReleaseRef(Reference* ref)
{
    RefCounter* counter = &ref->counter;
    if ((_InterlockedDecrement(&counter->refCount) & 0x3ff) == 0)
        counter->Release();
}

// src: PC_PDB_2019 0x140826440 (anonymous namespace)::IsValidCollision
bool IsValidCollision(ShapeCastResult* arShapeCastResult,
                   World* apWorld,
                   AVObject* apAv,
                   Handle* ahCameraTarget,
                   Handle* ahCameraTargetFurniture,
                   Reference** apClosestActor,
                   AVObject** apClosestActorAV,
                   Vector3* aClosestActorCollisionPt)
{
    int32_t type = arShapeCastResult->flags & 0x7f;
    bool valid = true;

    if (type != 0x11 && (!apAv || (apAv->flag108 & 1)))
        valid = false;
    else
    {
        switch (type)
        {
        case 5: case 8: case 0x13: case 0x14: case 0x19: case 0x1e:
        case 0x20: case 0x21: case 0x23:
            if (apAv)
            {
                Reference* ref = TESObjectREFR_FindReferenceFor3D(apAv);
                if (ref)
                {
                    AddRef(ref);
                    Reference* checkRef = (ref->kind == 0x41) ? ref : 0;
                    if (checkRef)
                    {
                        if (ref == TESObjectREFR_pPlayerRefr)
                        {
                            valid = false;
                        }
                        else
                        {
                            if (BSTSingletonSDMBase_pinstanceS_57->flag == 1 || PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_6, 12))
                            {
                                Handle handle1;
                                Handle* found = TESObjectREFR_GetHandle(ref, &handle1);
                                if (found->value == ahCameraTarget->value)
                                    valid = false;
                            }
                            if (type != 0x20)
                            {
                                if (*apClosestActor == 0)
                                {
                                    *apClosestActor = ref;
                                    *apClosestActorAV = apAv;
                                    if (!(fActorFadeOutBoundMax_uValue_str >= apAv->distance))
                                    {
                                        aClosestActorCollisionPt->x = ref->x;
                                        aClosestActorCollisionPt->y = ref->y;
                                        aClosestActorCollisionPt->z = ref->z;
                                        aClosestActorCollisionPt->z = apAv->z;
                                    }
                                    else
                                    {
                                        HK2NI_NiPoint3_hkVector4f(aClosestActorCollisionPt, arShapeCastResult);
                                    }
                                }
                                valid = false;
                            }
                        }
                    }
                    ReleaseRef(ref);
                }
            }
            break;

        case 1:
            if (apAv)
            {
                Reference* ref = TESObjectREFR_FindReferenceFor3D(apAv);
                if (ref)
                    AddRef(ref);
                if (PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_6, 12))
                {
                    if (ref)
                    {
                        Handle handle1;
                        Handle* found = TESObjectREFR_GetHandle(ref, &handle1);
                        if (found->value == ahCameraTarget->value)
                            valid = false;
                    }
                }
                if (ref)
                {
                    Handle handle2;
                    Handle* found = TESObjectREFR_GetHandle(ref, &handle2);
                    if (found->value == ahCameraTargetFurniture->value)
                        valid = false;
                    ReleaseRef(ref);
                }
            }
            if (bhkUtilFunctions_IsShapecastResultBackfaceHit(arShapeCastResult, apWorld))
                valid = false;
            break;

        default:
            break;
        }
    }

    return valid;
}
}   // namespace ns_IsValidCollision

// @f4 0x1408266d0
namespace ns_GetCameraTargets {
struct HandleRefObject
{
    virtual void unk00();
    virtual void DeleteThis();

    long refCount;             // 0x08
};

struct Reference
{
    char unk00[0x20];
    HandleRefObject handleRef; // 0x20
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

struct ObjectHandle;
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(ObjectHandle* handle, Reference* reference);

// A handle to a reference: the invalid handle when the reference has no handle count yet.
struct ObjectHandle
{
    uint32_t value;

    ObjectHandle(Reference* reference)
    {
        if (reference && !(reference->handleRef.refCount & 0x3ff))
            value = BSUntypedPointerHandle_21_5_hNull;
        else
            BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(this, reference);
    }
};

// Owning pointer to a reference: Release drops the handle count it holds.
struct ReferencePtr
{
    Reference* pointer;

    void Release()
    {
        if (pointer) {
            HandleRefObject* object = &pointer->handleRef;
            if ((_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
                object->DeleteThis();
        }
    }
};

struct RefCounted
{
    virtual ~RefCounted();

    char unk08[0x08];
    long refCount;             // 0x10
    char unk14[0x0c];
    int type;                  // 0x20
    char unk24[0x15c];
    Reference* target;         // 0x180
};

struct Owner
{
    char unk00[0x28];
    RefCounted* current;       // 0x28
};

struct Controller
{
    char unk00[0x40];
    int mode;                  // 0x40
    char unk44[0x4c];
    Reference* fallback;       // 0x90
};

struct Selection
{
    char unk00[0x08];
    uint32_t handle;           // 0x08
};

extern Controller* BSTSingletonSDMBase_pinstanceS_57;
extern Owner* BSTSingletonSDMBase_pinstanceS_6;
extern Reference* pPlayer_2;

bool PlayerCamera_QCameraEquals(Owner* owner, uint32_t kind);
void PlayerCamera_GetCameraTarget(Owner* owner, ReferencePtr* reference);
bool VATS_GetCurrentAction(Controller* controller, Selection** selection);
void BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(Selection* selection);
uint32_t* Actor_GetInteractionHandle(Reference* reference, uint32_t* handle);

// src: PC_PDB_2019 0x1408266d0
void GetCameraTargets_CameraCaster(ObjectHandle* targetHandle, uint32_t* playerHandle)
{
    bool controlled = BSTSingletonSDMBase_pinstanceS_57->mode == 1;
    bool hasKind = PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_6, 0xc);
    ReferencePtr reference;
    reference.pointer = 0;
    PlayerCamera_GetCameraTarget(BSTSingletonSDMBase_pinstanceS_6, &reference);
    *targetHandle = ObjectHandle(reference.pointer);

    if (controlled) {
        Selection* selection = 0;
        if (VATS_GetCurrentAction(BSTSingletonSDMBase_pinstanceS_57, &selection))
            targetHandle->value = selection->handle;
        else
            *targetHandle = ObjectHandle(BSTSingletonSDMBase_pinstanceS_57->fallback);
        if (!targetHandle->value)
            *targetHandle = ObjectHandle(pPlayer_2);
        BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(selection);
    } else if (hasKind) {
        // Take a count on the current object, then build the handle from it.
        RefCounted* current = BSTSingletonSDMBase_pinstanceS_6->current;
        RefCounted* object = BSTSingletonSDMBase_pinstanceS_6->current;
        if (current)
            _InterlockedIncrement(&current->refCount);
        if (object) {
            if (object->type == 0xc)
                *targetHandle = ObjectHandle(object->target);
            if (_InterlockedDecrement(&object->refCount) == 0)
                delete object;
        }
    } else {
        uint32_t handle;
        *playerHandle = *Actor_GetInteractionHandle(pPlayer_2, &handle);
    }
    reference.Release();
}
}   // namespace ns_GetCameraTargets

// @f4 0x1408268f0
namespace ns_lambda_7092d318_operator_call {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_2;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_7092d318_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_lambda_7092d318_operator_call

// @f4 0x140826970
namespace ns_lambda_1182435e_operator_call {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_1182435e_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_lambda_1182435e_operator_call

// @f4 0x140826a00
namespace ns_lambda_6da7e401_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_6da7e401_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_6da7e401_operator_call

// @f4 0x140826a20
namespace ns_lambda_6da7e401_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_6da7e401_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, item);
    return true;
}
}   // namespace ns_lambda_6da7e401_helper_func_cdecl

// @f4 0x140826a70
namespace ns_lambda_346b8658_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_346b8658_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_346b8658_operator_call

// @f4 0x140826ac0
namespace ns_lambda_346b8658_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_346b8658_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_346b8658_helper_func_cdecl

// @f4 0x140826b60
namespace ns_lambda_6d8ae5cd_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_6d8ae5cd_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, slot);
    return 1;
}
}   // namespace ns_lambda_6d8ae5cd_operator_call

// @f4 0x140826ba0
namespace ns_lambda_ac35425d_operator_call {
class VisitedItem;

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item its holder points at to the handler and
// asks for the next.
uint32_t lambda_ac35425d_operator_call(VisitedItem* const* const& holder)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*holder);
    return 1;
}
}   // namespace ns_lambda_ac35425d_operator_call

// @f4 0x140826be0
namespace ns_lambda_7d5d5e28_operator_call {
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
int lambda_7d5d5e28_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, slot);
    return 1;
}
}   // namespace ns_lambda_7d5d5e28_operator_call

// @f4 0x140826c10
namespace ns_isCollisionEnabled_2_hknpShapeCastQuery_CameraCaster {
struct EventKey
{
    uint16_t type;
    uint32_t id;
    void* source;
};

struct EventData
{
    void* unk00;
    void* unk08;
    void* unk10;
    uint32_t unk18;
};

struct EventInfo
{
    EventKey key;
    EventData data;
    void* target;

    EventInfo(const EventKey& eventKey, const EventData& eventData, void* eventTarget)
    {
        key.type = eventKey.type;
        key.id = eventKey.id;
        key.source = eventKey.source;
        data.unk00 = eventData.unk00;
        data.unk08 = eventData.unk08;
        data.unk10 = eventData.unk10;
        data.unk18 = eventData.unk18;
        target = eventTarget;
    }
};

struct EventHandler
{
    virtual ~EventHandler();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual bool Handle(uint32_t kind, bool enabled, const EventInfo& current, const EventInfo& previous);
};

struct EventSender
{
    EventHandler* handler;
    EventKey key;
    void* unk18;
    void* target;

    bool isCollisionEnabled_2_hknpShapeCastQuery_CameraCaster(const EventData& data, void* otherTarget, const EventKey& otherKey, const EventData& otherData, bool disabled);
};

// Passes both event records to the handler; with no handler the event counts as handled.
bool EventSender::isCollisionEnabled_2_hknpShapeCastQuery_CameraCaster(const EventData& data, void* otherTarget, const EventKey& otherKey, const EventData& otherData, bool disabled)
{
    if (handler)
    {
        EventInfo current(key, data, target);
        EventInfo previous(otherKey, otherData, otherTarget);
        if (!handler->Handle(2, !disabled, current, previous))
            return false;
    }
    return true;
}
}   // namespace ns_isCollisionEnabled_2_hknpShapeCastQuery_CameraCaster

// @f4 0x140826cf0
namespace ns_isCollisionEnabled_4_hknpClosestPointsQuery_CameraCaster {
struct Object;
struct Localm78;
struct Arg1;
struct Arg3;
struct Arg4;
class Type5_0;

struct Object
{
	Type5_0* p0;
	unsigned short u8;
	char pad0a[0x2];
	unsigned int uc;
	unsigned __int64 u10;
	char pad18[0x8];
	unsigned __int64 u20;
};

struct Localm78
{
	unsigned short u0;
	char pad02[0x2];
	unsigned int u4;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned int u28;
	char pad2c[0x4];
	unsigned __int64 u30;
	unsigned short u38;
	char pad3a[0x2];
	unsigned int u3c;
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned __int64 u50;
	unsigned __int64 u58;
	unsigned int u60;
	char pad64[0x4];
	unsigned __int64 u68;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
};

struct Arg3
{
	unsigned short u0;
	char pad02[0x2];
	unsigned int u4;
	unsigned __int64 u8;
};

struct Arg4
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
};

class Type5_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual unsigned char V5(unsigned int, unsigned char, void*, void*);
};

unsigned char isCollisionEnabled_4_hknpClosestPointsQuery_CameraCaster(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2, Arg3* apArg3, Arg4* apArg4, unsigned char auiArg5)
{
	Localm78 kLocalm78;
	Type5_0* v0 = apThis->p0;
	if (v0)
	{
	kLocalm78.u38 = (unsigned short)apThis->u8;
	kLocalm78.u3c = apThis->uc;
	kLocalm78.u40 = apThis->u10;
	kLocalm78.u48 = apArg1->u0;
	kLocalm78.u50 = apArg1->u8;
	kLocalm78.u58 = apArg1->u10;
	kLocalm78.u60 = apArg1->u18;
	kLocalm78.u68 = apThis->u20;
	kLocalm78.u0 = (unsigned short)apArg3->u0;
	kLocalm78.u4 = apArg3->u4;
	kLocalm78.u8 = apArg3->u8;
	kLocalm78.u10 = apArg4->u0;
	kLocalm78.u18 = apArg4->u8;
	kLocalm78.u20 = apArg4->u10;
	kLocalm78.u28 = apArg4->u18;
	kLocalm78.u30 = auiArg2;
	unsigned char r0 = v0->V5(4, !(unsigned char)auiArg5, &kLocalm78.u38, &kLocalm78);
	if (!(unsigned char)r0)
	{
	return (unsigned char)r0;
	}
	}
	return 1;
}
}   // namespace ns_isCollisionEnabled_4_hknpClosestPointsQuery_CameraCaster

// @f4 0x140826dd0
namespace ns_hknpCastShapeFuncs_castShapeFunc_hknpCompressedMeshShape_CameraCaster {
void hknpCompressedMeshShape_castShapeImpl(void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, bool a8, void* a9, void* a10);  // the call forwarded to

// src: reasoned name. Forwards the call, leaving out the seventh argument this overload does not use.
void hknpCastShapeFuncs_castShapeFunc_hknpCompressedMeshShape_CameraCaster(void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, void* unused7, bool a8, void* a9,
                   void* a10)
{
    hknpCompressedMeshShape_castShapeImpl(a1, a2, a3, a4, a5, a6, a8, a9, a10);
}
}   // namespace ns_hknpCastShapeFuncs_castShapeFunc_hknpCompressedMeshShape_CameraCaster

// @f4 0x140826e20
namespace ns_hknpCastShapeFuncs_castShapeFunc_hknpDynamicCompoundShape_CameraCaster {
void hknpDynamicCompoundShape_castShapeImpl(void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, bool a8, void* a9, void* a10);  // the call forwarded to

// src: reasoned name. Forwards the call, leaving out the seventh argument this overload does not use.
void hknpCastShapeFuncs_castShapeFunc_hknpDynamicCompoundShape_CameraCaster(void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, void* unused7, bool a8, void* a9,
                   void* a10)
{
    hknpDynamicCompoundShape_castShapeImpl(a1, a2, a3, a4, a5, a6, a8, a9, a10);
}
}   // namespace ns_hknpCastShapeFuncs_castShapeFunc_hknpDynamicCompoundShape_CameraCaster

// @f4 0x140826e70
namespace ns_hknpCastShapeFuncs_castShapeFunc_hknpExternMeshShape_CameraCaster {
void hknpExternMeshShape_castShapeImpl(void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, bool a8, void* a9, void* a10);  // the call forwarded to

// src: reasoned name. Forwards the call, leaving out the seventh argument this overload does not use.
void hknpCastShapeFuncs_castShapeFunc_hknpExternMeshShape_CameraCaster(void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, void* unused7, bool a8, void* a9,
                   void* a10)
{
    hknpExternMeshShape_castShapeImpl(a1, a2, a3, a4, a5, a6, a8, a9, a10);
}
}   // namespace ns_hknpCastShapeFuncs_castShapeFunc_hknpExternMeshShape_CameraCaster

// @f4 0x140826ec0
namespace ns_hknpCastShapeFuncs_castShapeFunc_hknpHeightFieldShape_CameraCaster {
void hknpHeightFieldShape_castShapeImpl(void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, bool a8, void* a9, void* a10);  // the call forwarded to

// src: reasoned name. Forwards the call, leaving out the seventh argument this overload does not use.
void hknpCastShapeFuncs_castShapeFunc_hknpHeightFieldShape_CameraCaster(void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, void* unused7, bool a8, void* a9,
                   void* a10)
{
    hknpHeightFieldShape_castShapeImpl(a1, a2, a3, a4, a5, a6, a8, a9, a10);
}
}   // namespace ns_hknpCastShapeFuncs_castShapeFunc_hknpHeightFieldShape_CameraCaster

// @f4 0x140826f10
namespace ns_hknpCastShapeFuncs_castShapeFunc_hknpStaticCompoundShape_CameraCaster {
void hknpStaticCompoundShape_castShapeImpl(void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, bool a8, void* a9, void* a10);  // the call forwarded to

// src: reasoned name. Forwards the call, leaving out the seventh argument this overload does not use.
void hknpCastShapeFuncs_castShapeFunc_hknpStaticCompoundShape_CameraCaster(void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, void* unused7, bool a8, void* a9,
                   void* a10)
{
    hknpStaticCompoundShape_castShapeImpl(a1, a2, a3, a4, a5, a6, a8, a9, a10);
}
}   // namespace ns_hknpCastShapeFuncs_castShapeFunc_hknpStaticCompoundShape_CameraCaster

// @f4 0x140826f60
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_CameraCaster {
struct hkVector4
{
    __m128 m_quad;
};

struct hkTransform
{
    hkVector4 m_col0;
    hkVector4 m_col1;
    hkVector4 m_col2;
    hkVector4 m_translation;
};

struct QueryFilterData
{
    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
};

struct CollisionQuery
{
    uint64_t unk00;
    QueryFilterData filterData;
    uint64_t unk18;
    void* shapeInfo;
    uint64_t unk28;
    uint64_t unk30;
};

extern const hkVector4 g_vectorfConstants_34_m128_f32_0;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = g_vectorfConstants_34_m128_f32_0.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4 m_earlyOutHitFraction;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction.m_quad = m_childCollector->m_earlyOutHitFraction.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

struct CollisionDetector
{
    uint64_t unk00;
    uint64_t unk08;
    void* shapeA;
    void* shapeB;
};

void hknpClosestPointFuncs_compoundVsShape_CameraCaster(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData* queryFilterData, void* targetShape, hkTransform* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void hknpClosestPointFuncs_getClosestPointsFlipped_CameraCaster(CollisionDetector* detector, const CollisionQuery* query, void* queryShape, void* targetShapeInfo,
                   const QueryFilterData* targetFilterData, void* queryInfo, const hkTransform* queryToTarget,
                   bool flipped, hknpCollisionQueryCollector* collector)
{
    hkTransform targetToQuery;
    __m128 c0 = queryToTarget->m_col0.m_quad;
    __m128 c1 = queryToTarget->m_col1.m_quad;
    __m128 c2 = queryToTarget->m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_col0.m_quad = c0;
    targetToQuery.m_col1.m_quad = c1;
    targetToQuery.m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShapeInfo;
    flippedQuery.filterData.materialId = targetFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(detector->shapeA, detector->shapeB);

    hknpClosestPointFuncs_compoundVsShape_CameraCaster(detector, &flippedQuery, queryInfo, query->shapeInfo, &query->filterData,
                  queryShape, &targetToQuery, !flipped, &flippedCollector);

    std::swap(detector->shapeA, detector->shapeB);
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_CameraCaster

// @f4 0x14082d090
namespace ns_initializeGetClosestPoints_CameraCaster {
// Fills a square table of handler pointers: defaults first, then entries enabled by the type mask.
struct HandlerTable {
    void* entry[11][11];
};

extern char notImplementedClosestPoints_CameraCaster;
extern char hknpClosestPointFuncs_convexVsCompressedMesh_CameraCaster;
extern char hknpClosestPointFuncs_convexVsExternMesh_CameraCaster;
extern char hknpClosestPointFuncs_convexVsStaticCompound_CameraCaster;
extern char hknpClosestPointFuncs_convexVsDynamicCompound_CameraCaster;
extern char hknpClosestPointFuncs_convexVsHeightField_CameraCaster;
extern char hknpClosestPointFuncs_compressedMeshVsCompressedMesh_CameraCaster;
extern char hknpClosestPointFuncs_heightFieldVsCompressedMesh_CameraCaster;
extern char hknpClosestPointFuncs_heightFieldVsHeightfield_CameraCaster;
extern char nopClosestPoints_CameraCaster;
extern char hknpClosestPointFuncs_convexVsConvex_CameraCaster;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_CameraCaster_2;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_CameraCaster_4;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_CameraCaster_6;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_CameraCaster_3;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_CameraCaster_5;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_CameraCaster_8;
extern char hknpClosestPointFuncs_externMeshVsShape_CameraCaster;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_CameraCaster_7;
extern char hknpClosestPointFuncs_compoundVsShape_CameraCaster;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_CameraCaster;
extern char hknpClosestPointFuncs_compoundVsCompound_CameraCaster;
extern char unwrapMaskedShapeClosestPointsFunc_0_CameraCaster;
extern char unwrapMaskedShapeClosestPointsFunc_1_CameraCaster;
extern char unwrapLodShapeClosestPointsFunc_0_CameraCaster;
extern char unwrapLodShapeClosestPointsFunc_1_CameraCaster;
extern char unwrapScaledConvexShapeClosestPointsFunc_0_CameraCaster;
extern char unwrapScaledConvexShapeClosestPointsFunc_1_CameraCaster;
extern char unwrapMaskedShapeClosestPointsFunc_2_CameraCaster;
extern char unwrapLodShapeClosestPointsFunc_2_CameraCaster;
extern char unwrapScaledConvexShapeClosestPointsFunc_2_CameraCaster;

inline void RegisterEntry(unsigned int mask, HandlerTable* table, int a, int b, void* fn)
{
    int bits = (1 << a) | (1 << b);
    if ((mask & bits) == bits) {
        table->entry[a][b] = fn;
    }
}

void initializeGetClosestPoints_CameraCaster(unsigned int mask, HandlerTable* table)
{
    for (int row = 0; row < 11; ++row) {
        for (int column = 0; column < 11; ++column) {
            RegisterEntry(0xFFFFFFFFu, table, row, column, &notImplementedClosestPoints_CameraCaster);
        }
        table->entry[row][0] = &nopClosestPoints_CameraCaster;
        table->entry[0][row] = &nopClosestPoints_CameraCaster;
    }
    RegisterEntry(mask, table, 1, 1, &hknpClosestPointFuncs_convexVsConvex_CameraCaster);
    RegisterEntry(mask, table, 1, 2, &hknpClosestPointFuncs_convexVsCompressedMesh_CameraCaster);
    RegisterEntry(mask, table, 2, 1, &hknpClosestPointFuncs_getClosestPointsFlipped_CameraCaster_2);
    RegisterEntry(mask, table, 1, 3, &hknpClosestPointFuncs_convexVsExternMesh_CameraCaster);
    RegisterEntry(mask, table, 3, 1, &hknpClosestPointFuncs_getClosestPointsFlipped_CameraCaster_4);
    RegisterEntry(mask, table, 1, 4, &hknpClosestPointFuncs_convexVsStaticCompound_CameraCaster);
    RegisterEntry(mask, table, 4, 1, &hknpClosestPointFuncs_getClosestPointsFlipped_CameraCaster_6);
    RegisterEntry(mask, table, 1, 5, &hknpClosestPointFuncs_convexVsDynamicCompound_CameraCaster);
    RegisterEntry(mask, table, 5, 1, &hknpClosestPointFuncs_getClosestPointsFlipped_CameraCaster_3);
    RegisterEntry(mask, table, 1, 6, &hknpClosestPointFuncs_convexVsHeightField_CameraCaster);
    RegisterEntry(mask, table, 6, 1, &hknpClosestPointFuncs_getClosestPointsFlipped_CameraCaster_5);
    RegisterEntry(mask, table, 2, 2, &hknpClosestPointFuncs_compressedMeshVsCompressedMesh_CameraCaster);
    RegisterEntry(mask, table, 6, 2, &hknpClosestPointFuncs_heightFieldVsCompressedMesh_CameraCaster);
    RegisterEntry(mask, table, 2, 6, &hknpClosestPointFuncs_getClosestPointsFlipped_CameraCaster_8);
    RegisterEntry(mask, table, 6, 6, &hknpClosestPointFuncs_heightFieldVsHeightfield_CameraCaster);
    RegisterEntry(mask, table, 3, 3, &hknpClosestPointFuncs_externMeshVsShape_CameraCaster);
    RegisterEntry(mask, table, 3, 2, &hknpClosestPointFuncs_externMeshVsShape_CameraCaster);
    RegisterEntry(mask, table, 2, 3, &hknpClosestPointFuncs_getClosestPointsFlipped_CameraCaster_7);
    RegisterEntry(mask, table, 3, 6, &hknpClosestPointFuncs_externMeshVsShape_CameraCaster);
    RegisterEntry(mask, table, 6, 3, &hknpClosestPointFuncs_getClosestPointsFlipped_CameraCaster_7);
    RegisterEntry(mask, table, 4, 2, &hknpClosestPointFuncs_compoundVsShape_CameraCaster);
    RegisterEntry(mask, table, 2, 4, &hknpClosestPointFuncs_getClosestPointsFlipped_CameraCaster);
    RegisterEntry(mask, table, 4, 3, &hknpClosestPointFuncs_compoundVsShape_CameraCaster);
    RegisterEntry(mask, table, 3, 4, &hknpClosestPointFuncs_getClosestPointsFlipped_CameraCaster);
    RegisterEntry(mask, table, 4, 6, &hknpClosestPointFuncs_compoundVsShape_CameraCaster);
    RegisterEntry(mask, table, 6, 4, &hknpClosestPointFuncs_getClosestPointsFlipped_CameraCaster);
    RegisterEntry(mask, table, 4, 4, &hknpClosestPointFuncs_compoundVsCompound_CameraCaster);
    RegisterEntry(mask, table, 4, 5, &hknpClosestPointFuncs_compoundVsCompound_CameraCaster);
    RegisterEntry(mask, table, 5, 2, &hknpClosestPointFuncs_compoundVsShape_CameraCaster);
    RegisterEntry(mask, table, 2, 5, &hknpClosestPointFuncs_getClosestPointsFlipped_CameraCaster);
    RegisterEntry(mask, table, 5, 3, &hknpClosestPointFuncs_compoundVsShape_CameraCaster);
    RegisterEntry(mask, table, 3, 5, &hknpClosestPointFuncs_getClosestPointsFlipped_CameraCaster);
    RegisterEntry(mask, table, 5, 4, &hknpClosestPointFuncs_compoundVsCompound_CameraCaster);
    RegisterEntry(mask, table, 5, 5, &hknpClosestPointFuncs_compoundVsCompound_CameraCaster);
    RegisterEntry(mask, table, 5, 6, &hknpClosestPointFuncs_compoundVsShape_CameraCaster);
    RegisterEntry(mask, table, 6, 5, &hknpClosestPointFuncs_getClosestPointsFlipped_CameraCaster);
    for (int index = 0; index < 11; ++index) {
        RegisterEntry(mask, table, 8, index, &unwrapMaskedShapeClosestPointsFunc_0_CameraCaster);
        RegisterEntry(mask, table, index, 8, &unwrapMaskedShapeClosestPointsFunc_1_CameraCaster);
        RegisterEntry(mask, table, 7, index, &unwrapLodShapeClosestPointsFunc_0_CameraCaster);
        RegisterEntry(mask, table, index, 7, &unwrapLodShapeClosestPointsFunc_1_CameraCaster);
        RegisterEntry(mask, table, 9, index, &unwrapScaledConvexShapeClosestPointsFunc_0_CameraCaster);
        RegisterEntry(mask, table, index, 9, &unwrapScaledConvexShapeClosestPointsFunc_1_CameraCaster);
    }
    RegisterEntry(mask, table, 8, 8, &unwrapMaskedShapeClosestPointsFunc_2_CameraCaster);
    RegisterEntry(mask, table, 7, 7, &unwrapLodShapeClosestPointsFunc_2_CameraCaster);
    RegisterEntry(mask, table, 9, 9, &unwrapScaledConvexShapeClosestPointsFunc_2_CameraCaster);
}
}   // namespace ns_initializeGetClosestPoints_CameraCaster

// @f4 0x14082d460
namespace ns_initializeShapeCast_CameraCaster {
extern "C" {
void notImplementedShapeCast_CameraCaster();
void nopShapeCast_CameraCaster();
void hknpCastShapeFuncs_castShapeConvex_CameraCaster();
void hknpCastShapeFuncs_shapeCastFlipped_CameraCaster_4();
void hknpCastShapeFuncs_castShapeFunc_hknpHeightFieldShape_CameraCaster();
void hknpCastShapeFuncs_shapeCastFlipped_CameraCaster();
void hknpCastShapeFuncs_castShapeFunc_hknpCompressedMeshShape_CameraCaster();
void hknpCastShapeFuncs_shapeCastFlipped_CameraCaster_3();
void hknpCastShapeFuncs_castShapeFunc_hknpExternMeshShape_CameraCaster();
void hknpCastShapeFuncs_shapeCastFlipped_CameraCaster_5();
void hknpCastShapeFuncs_castShapeFunc_hknpStaticCompoundShape_CameraCaster();
void hknpCastShapeFuncs_shapeCastFlipped_CameraCaster_2();
void hknpCastShapeFuncs_castShapeFunc_hknpDynamicCompoundShape_CameraCaster();
void unwrapMaskedShapeShapeCastFunc_0_CameraCaster();
void unwrapMaskedShapeShapeCastFunc_1_CameraCaster();
void unwrapLodShapeShapeCastFunc_0_CameraCaster();
void unwrapLodShapeShapeCastFunc_1_CameraCaster();
void unwrapScaledConvexShapeShapeCastFunc_0_CameraCaster();
void unwrapScaledConvexShapeShapeCastFunc_1_CameraCaster();
void unwrapMaskedShapeShapeCastFunc_2_CameraCaster();
void unwrapLodShapeShapeCastFunc_2_CameraCaster();
void unwrapScaledConvexShapeShapeCastFunc_2_CameraCaster();
}

typedef void (*DispatchFn)();

struct DispatchTable {
    DispatchFn entries[11][11];

    inline void set(int mask, int a, int b, DispatchFn fn) {
        int req = (1 << a) | (1 << b);
        if ((mask & req) == req) {
            entries[a][b] = fn;
        }
    }

    inline void setSymmetric(int mask, int a, int b, DispatchFn fnAB, DispatchFn fnBA) {
        set(mask, a, b, fnAB);
        set(mask, b, a, fnBA);
    }
};

static __forceinline void SetCastBlock(int shapeMask, DispatchTable& table, int col, DispatchFn fnPair1, DispatchFn fnCol) {
    int bit = 1 << col;
    if (shapeMask & bit) {
        for (int i = 0; i < 10; ++i) {
            if (i == 1) {
                table.set(shapeMask, col, 1, fnPair1);
            }
            table.set(shapeMask, i, col, fnCol);
        }
    }
}

// Initializes the 11x11 Havok shape-cast dispatch table from the enabled shape type bitmask.
// src: reasoned name
void InitializeCastShapeFunctions(int shapeMask, DispatchTable& table) {
    for (int i = 0; i < 11; ++i) {
        for (int j = 0; j < 11; ++j) {
            table.set(-1, i, j, notImplementedShapeCast_CameraCaster);
        }
        table.set(-1, i, 0, nopShapeCast_CameraCaster);
        table.set(-1, 0, i, nopShapeCast_CameraCaster);
    }
    table.set(shapeMask, 1, 1, hknpCastShapeFuncs_castShapeConvex_CameraCaster);

    SetCastBlock(shapeMask, table, 6, hknpCastShapeFuncs_shapeCastFlipped_CameraCaster_4, hknpCastShapeFuncs_castShapeFunc_hknpHeightFieldShape_CameraCaster);
    SetCastBlock(shapeMask, table, 2, hknpCastShapeFuncs_shapeCastFlipped_CameraCaster, hknpCastShapeFuncs_castShapeFunc_hknpCompressedMeshShape_CameraCaster);
    SetCastBlock(shapeMask, table, 3, hknpCastShapeFuncs_shapeCastFlipped_CameraCaster_3, hknpCastShapeFuncs_castShapeFunc_hknpExternMeshShape_CameraCaster);
    SetCastBlock(shapeMask, table, 4, hknpCastShapeFuncs_shapeCastFlipped_CameraCaster_5, hknpCastShapeFuncs_castShapeFunc_hknpStaticCompoundShape_CameraCaster);
    SetCastBlock(shapeMask, table, 5, hknpCastShapeFuncs_shapeCastFlipped_CameraCaster_2, hknpCastShapeFuncs_castShapeFunc_hknpDynamicCompoundShape_CameraCaster);

    for (int i = 0; i < 11; ++i) {
        table.setSymmetric(shapeMask, 8, i, unwrapMaskedShapeShapeCastFunc_0_CameraCaster, unwrapMaskedShapeShapeCastFunc_1_CameraCaster);
        table.setSymmetric(shapeMask, 7, i, unwrapLodShapeShapeCastFunc_0_CameraCaster, unwrapLodShapeShapeCastFunc_1_CameraCaster);
        table.setSymmetric(shapeMask, 9, i, unwrapScaledConvexShapeShapeCastFunc_0_CameraCaster, unwrapScaledConvexShapeShapeCastFunc_1_CameraCaster);
    }
    table.set(shapeMask, 8, 8, unwrapMaskedShapeShapeCastFunc_2_CameraCaster);
    table.set(shapeMask, 7, 7, unwrapLodShapeShapeCastFunc_2_CameraCaster);
    table.set(shapeMask, 9, 9, unwrapScaledConvexShapeShapeCastFunc_2_CameraCaster);
}
}   // namespace ns_initializeShapeCast_CameraCaster

// @f4 0x14082d780
namespace ns_initializeUnwrapClosestPointsFunctions_CameraCaster {
class hknpCollisionQueryContext;
struct hknpClosestPointsQuery;
struct hknpShapeQueryInfo;
class hknpShape;
struct hknpQueryFilterData;
class hkTransformf;
class hknpCollisionQueryCollector;

class hknpCollisionQueryDispatcherBase
{
public:
    enum
    {
        kShapeTypeCount = 11  // reasoned name: row length of the table
    };

    template <class FUNC>
    struct DispatchTable
    {
        FUNC aFunctions[kShapeTypeCount][kShapeTypeCount];  // reasoned name; [shape type A][shape type B]
    };
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
                              const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                              const hkTransformf&, bool, hknpCollisionQueryCollector*);

void unwrapMaskedShapeClosestPointsFunc_0_CameraCaster(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void unwrapMaskedShapeClosestPointsFunc_1_CameraCaster(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void unwrapLodShapeClosestPointsFunc_0_CameraCaster(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void unwrapLodShapeClosestPointsFunc_1_CameraCaster(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeClosestPointsFunc_0_CameraCaster(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeClosestPointsFunc_1_CameraCaster(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void unwrapMaskedShapeClosestPointsFunc_2_CameraCaster(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void unwrapLodShapeClosestPointsFunc_2_CameraCaster(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeClosestPointsFunc_2_CameraCaster(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);

namespace
{
// Sets one table entry when both shape types are in shapeMask (reasoned helper name).
inline void SetPairFunction(hknpCollisionQueryDispatcherBase::DispatchTable<ClosestPointsFunc>& dispatchTable,
                         unsigned int shapeMask, int typeA, int typeB, ClosestPointsFunc func)
{
    unsigned int pairMask = (1 << typeA) | (1 << typeB);
    if ((shapeMask & pairMask) == pairMask)
        dispatchTable.aFunctions[typeA][typeB] = func;
}

// Fills the closest-points dispatch table for the shape types 7, 8 and 9 (paired with every type) when both
// types of a pair are in shapeMask.
// src: PC_PDB_2019 0x14082d780
void _initializeUnwrapClosestPointsFunctions(
    unsigned int shapeMask, hknpCollisionQueryDispatcherBase::DispatchTable<ClosestPointsFunc>& dispatchTable)
{
    for (int i = 0; i < hknpCollisionQueryDispatcherBase::kShapeTypeCount; ++i)
    {
        SetPairFunction(dispatchTable, shapeMask, 8, i, unwrapMaskedShapeClosestPointsFunc_0_CameraCaster);
        SetPairFunction(dispatchTable, shapeMask, i, 8, unwrapMaskedShapeClosestPointsFunc_1_CameraCaster);
        SetPairFunction(dispatchTable, shapeMask, 7, i, unwrapLodShapeClosestPointsFunc_0_CameraCaster);
        SetPairFunction(dispatchTable, shapeMask, i, 7, unwrapLodShapeClosestPointsFunc_1_CameraCaster);
        SetPairFunction(dispatchTable, shapeMask, 9, i, unwrapScaledConvexShapeClosestPointsFunc_0_CameraCaster);
        SetPairFunction(dispatchTable, shapeMask, i, 9, unwrapScaledConvexShapeClosestPointsFunc_1_CameraCaster);
    }

    SetPairFunction(dispatchTable, shapeMask, 8, 8, unwrapMaskedShapeClosestPointsFunc_2_CameraCaster);
    SetPairFunction(dispatchTable, shapeMask, 7, 7, unwrapLodShapeClosestPointsFunc_2_CameraCaster);
    SetPairFunction(dispatchTable, shapeMask, 9, 9, unwrapScaledConvexShapeClosestPointsFunc_2_CameraCaster);
}
}
}   // namespace ns_initializeUnwrapClosestPointsFunctions_CameraCaster

// @f4 0x14082d8b0
namespace ns_initializeUnwrapShapeCastFunctions_CameraCaster {
class hknpCollisionQueryContext;
struct hknpShapeCastQuery;
struct hknpShapeQueryInfo;
class hknpShape;
struct hknpQueryFilterData;
class hkTransformf;
class hknpCollisionQueryCollector;

class hknpCollisionQueryDispatcherBase
{
public:
    enum
    {
        kShapeTypeCount = 11  // reasoned name: row length of the table
    };

    template <class FUNC>
    struct DispatchTable
    {
        FUNC aFunctions[kShapeTypeCount][kShapeTypeCount];  // reasoned name; [shape type A][shape type B]
    };
};

typedef void (*ShapeCastFunc)(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&,
                              const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                              const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

void unwrapMaskedShapeShapeCastFunc_0_CameraCaster(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapMaskedShapeShapeCastFunc_1_CameraCaster(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapLodShapeShapeCastFunc_0_CameraCaster(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapLodShapeShapeCastFunc_1_CameraCaster(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeShapeCastFunc_0_CameraCaster(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeShapeCastFunc_1_CameraCaster(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapMaskedShapeShapeCastFunc_2_CameraCaster(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapLodShapeShapeCastFunc_2_CameraCaster(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeShapeCastFunc_2_CameraCaster(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

namespace
{
// Sets one table entry when both shape types are in shapeMask (reasoned helper name).
inline void SetPairFunction(hknpCollisionQueryDispatcherBase::DispatchTable<ShapeCastFunc>& dispatchTable,
                         unsigned int shapeMask, int typeA, int typeB, ShapeCastFunc func)
{
    unsigned int pairMask = (1 << typeA) | (1 << typeB);
    if ((shapeMask & pairMask) == pairMask)
        dispatchTable.aFunctions[typeA][typeB] = func;
}

// Fills the shape cast dispatch table for the shape types 7, 8 and 9 (paired with every type) when both
// types of a pair are in shapeMask.
// src: PC_PDB_2019 0x14082d8b0
void _initializeUnwrapShapeCastFunctions(
    unsigned int shapeMask, hknpCollisionQueryDispatcherBase::DispatchTable<ShapeCastFunc>& dispatchTable)
{
    for (int i = 0; i < hknpCollisionQueryDispatcherBase::kShapeTypeCount; ++i)
    {
        SetPairFunction(dispatchTable, shapeMask, 8, i, unwrapMaskedShapeShapeCastFunc_0_CameraCaster);
        SetPairFunction(dispatchTable, shapeMask, i, 8, unwrapMaskedShapeShapeCastFunc_1_CameraCaster);
        SetPairFunction(dispatchTable, shapeMask, 7, i, unwrapLodShapeShapeCastFunc_0_CameraCaster);
        SetPairFunction(dispatchTable, shapeMask, i, 7, unwrapLodShapeShapeCastFunc_1_CameraCaster);
        SetPairFunction(dispatchTable, shapeMask, 9, i, unwrapScaledConvexShapeShapeCastFunc_0_CameraCaster);
        SetPairFunction(dispatchTable, shapeMask, i, 9, unwrapScaledConvexShapeShapeCastFunc_1_CameraCaster);
    }

    SetPairFunction(dispatchTable, shapeMask, 8, 8, unwrapMaskedShapeShapeCastFunc_2_CameraCaster);
    SetPairFunction(dispatchTable, shapeMask, 7, 7, unwrapLodShapeShapeCastFunc_2_CameraCaster);
    SetPairFunction(dispatchTable, shapeMask, 9, 9, unwrapScaledConvexShapeShapeCastFunc_2_CameraCaster);
}
}
}   // namespace ns_initializeUnwrapShapeCastFunctions_CameraCaster

// @f4 0x142a6cbd0
namespace ns_init_CameraCollisionRigImpl_fColSpreadRad {
extern float DEG_1_CameraCaster;
extern float CameraCollisionRigImpl_fColSpreadRad;

// Derives one global setting from another at startup.
void init_CameraCollisionRigImpl_fColSpreadRad()
{
    CameraCollisionRigImpl_fColSpreadRad = DEG_1_CameraCaster * 24.0f;
}
}   // namespace ns_init_CameraCollisionRigImpl_fColSpreadRad

// @f4 0x142a6cbf0
namespace ns_init_CameraCollisionRigImpl_fRowSpreadRad {
extern float DEG_1_CameraCaster;
extern float CameraCollisionRigImpl_fRowSpreadRad;

// Derives one global setting from another at startup.
void init_CameraCollisionRigImpl_fRowSpreadRad()
{
    CameraCollisionRigImpl_fRowSpreadRad = DEG_1_CameraCaster * 15.0f;
}
}   // namespace ns_init_CameraCollisionRigImpl_fRowSpreadRad

// @f4 0x142a6cc10
namespace ns_init_CameraCollisionRigImpl_fStartColOffsetRad {
extern float CameraCollisionRigImpl_fColSpreadRad;
extern float CameraCollisionRigImpl_fStartColOffsetRad;

float init_CameraCollisionRigImpl_fStartColOffsetRad()
{
    CameraCollisionRigImpl_fStartColOffsetRad = CameraCollisionRigImpl_fColSpreadRad * 4.0f * -0.5f;
    return CameraCollisionRigImpl_fColSpreadRad * 4.0f * -0.5f;
}
}   // namespace ns_init_CameraCollisionRigImpl_fStartColOffsetRad

// @f4 0x142a6cc40
namespace ns_init_CameraCollisionRigImpl_fStartRowOffsetRad {
extern float CameraCollisionRigImpl_fRowSpreadRad;
extern float CameraCollisionRigImpl_fStartRowOffsetRad;

float init_CameraCollisionRigImpl_fStartRowOffsetRad()
{
    CameraCollisionRigImpl_fStartRowOffsetRad = CameraCollisionRigImpl_fRowSpreadRad * 3.0f * -0.5f;
    return CameraCollisionRigImpl_fRowSpreadRad * 3.0f * -0.5f;
}
}   // namespace ns_init_CameraCollisionRigImpl_fStartRowOffsetRad

// @f4 0x142a6cc70
namespace ns_init_DEG_15_CameraCaster {
extern float DEG_1_CameraCaster;
extern float DEG_15_CameraCaster;

// Derives one global setting from another at startup.
void init_DEG_15_CameraCaster()
{
    DEG_15_CameraCaster = DEG_1_CameraCaster * 15.0f;
}
}   // namespace ns_init_DEG_15_CameraCaster

// @f4 0x142a6cc90
namespace ns_init_DEG_1_CameraCaster {
extern float DEG_TO_RAD_CameraCaster;
extern float DEG_1_CameraCaster;

void init_DEG_1_CameraCaster()
{
    DEG_1_CameraCaster = DEG_TO_RAD_CameraCaster;
}
}   // namespace ns_init_DEG_1_CameraCaster

// @f4 0x142a6ccb0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CameraCaster {
extern unsigned char EmptyIdentifierSC_CameraCaster[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CameraCaster()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_CameraCaster, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CameraCaster

// @f4 0x142a6cda0
namespace ns_init_bhkConvert_fBS2HkScaleSC_CameraCaster {
extern float fHk2BSScaleSC_CameraCaster; // game units per metre (69.99125)
extern float fBS2HkScaleSC_CameraCaster; // metres per game unit

// Start-up initialiser: stores the inverse of the units-per-metre scale.
void init_bhkConvert_fBS2HkScaleSC_CameraCaster()
{
    fBS2HkScaleSC_CameraCaster = 1.0f / fHk2BSScaleSC_CameraCaster;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CameraCaster

// @f4 0x142a6cf80
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CameraCaster {
extern float DEG_15_CameraCaster;
extern float fMaxAngleToConsiderForwardC_CameraCaster;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CameraCaster()
{
    fMaxAngleToConsiderForwardC_CameraCaster = DEG_15_CameraCaster;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CameraCaster

// @f4 0x142a6cfa0
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CameraCaster {
extern float DEG_15_CameraCaster;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_CameraCaster;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CameraCaster()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_CameraCaster = DEG_15_CameraCaster;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CameraCaster

// @f4 0x142a6cfc0
namespace ns_init_Movement_Constants_fSmallAngleS_CameraCaster {
extern float DEG_1_CameraCaster;
extern float fSmallAngleS_CameraCaster;

void init_Movement_Constants_fSmallAngleS_CameraCaster()
{
    fSmallAngleS_CameraCaster = DEG_1_CameraCaster;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CameraCaster

// @f4 0x142a6cfe0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CameraCaster {
extern float DEG_1_CameraCaster;
extern float fSmallAngleSpeedS_CameraCaster;

void init_Movement_Constants_fSmallAngleSpeedS_CameraCaster()
{
    fSmallAngleSpeedS_CameraCaster = DEG_1_CameraCaster;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CameraCaster

// @f4 0x142a6d000
namespace ns_init_bhkConvert_vBS2HkScaleSC_CameraCaster {
extern float fBS2HkScaleSC_CameraCaster;
extern float vBS2HkScaleSC_CameraCaster;
extern float vBS2HkScaleSC_m128_f32_1_CameraCaster;
extern float vBS2HkScaleSC_m128_f32_2_CameraCaster;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_CameraCaster()
{
    vBS2HkScaleSC_CameraCaster = fBS2HkScaleSC_CameraCaster;
    vBS2HkScaleSC_m128_f32_1_CameraCaster = fBS2HkScaleSC_CameraCaster;
    vBS2HkScaleSC_m128_f32_2_CameraCaster = fBS2HkScaleSC_CameraCaster;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CameraCaster

// @f4 0x142a6d030
namespace ns_init_bhkConvert_vHk2BSScaleSC_CameraCaster {
extern float fHk2BSScaleSC_CameraCaster;
extern float vHk2BSScaleSC_CameraCaster;
extern float vHk2BSScaleSC_m128_f32_1_CameraCaster;
extern float vHk2BSScaleSC_m128_f32_2_CameraCaster;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_CameraCaster()
{
    vHk2BSScaleSC_CameraCaster = fHk2BSScaleSC_CameraCaster;
    vHk2BSScaleSC_m128_f32_1_CameraCaster = fHk2BSScaleSC_CameraCaster;
    vHk2BSScaleSC_m128_f32_2_CameraCaster = fHk2BSScaleSC_CameraCaster;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CameraCaster

// @f4 0x142bc2bc0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CameraCaster {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CameraCaster
