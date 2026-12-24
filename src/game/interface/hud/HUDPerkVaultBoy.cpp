// Functions of game/interface/hud/HUDPerkVaultBoy in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <atomic>

// @f4 0x140a764d0
namespace ns_HUDPerkVaultBoy_ctor {
struct MenuContext;
struct MovieView;
struct MenuDefinition;
struct MovieCallback;

struct MovieCallbackList
{
    MovieCallback** entries;
    uint32_t capacity;
    uint32_t count;
    uint32_t nextIndex;
};

extern const void* HUDPerkVaultBoy_vftable_BSGFxDisplayObject[];
extern const void* HUDPerkVaultBoy_vftable_BSTEventSink[];

class ShowingPerkVaultBoyState
{
public:
    bool showing;
    bool hasValue;

    ShowingPerkVaultBoyState() : showing(false), hasValue(true) {}
};

template <class State>
struct BSTValueEventSource
{
    virtual ~BSTValueEventSource();
    State state;
    uint32_t ownerThread;
    uint32_t lockCount;

    typedef const volatile uint64_t LockSnapshot;
    typedef volatile uint32_t LockWord;

    BSTValueEventSource() : state()
    {
        static_cast<LockWord&>(ownerThread) = 0;
        static_cast<LockWord&>(lockCount) = 0;
        *reinterpret_cast<LockSnapshot*>(&ownerThread);
    }
};

typedef BSTValueEventSource<ShowingPerkVaultBoyState> ShowingPerkVaultBoyEvent;

struct PerkDisplayEventList
{
    void* entries;
    size_t capacity;
};

struct PerkDisplayEventSource
{
    void* dispatch;
    void* sourceState;
    PerkDisplayEventList listeners;
};

struct UIEventRegistry
{
    void* dispatch;
    void* registryState;
    void* events;
};

struct PerkDisplayAnimation
{
    void* dispatch;
    void* eventTarget;
    void* eventSource;
    void* requestSource;
    bool hasDisplayEvent;
    void* displayState;
    uint32_t ownerThread;
    uint32_t lockCount;
};

struct ShaderEffectState
{
    void* shaderTarget;
    void* foregroundColor;
    void* backgroundColor;
    void* highlightColor;
    void* shadowColor;
    void* effectContext;
    float opacity;
    uint32_t flags;
    void* filters;
    uint32_t filterCapacity;
    uint32_t filterCount;
    uint32_t nextFilter;
    void* shadedBackground;
};

struct HUDComponentState
{
    void* component;
    void* componentRoot;
    bool initialized;
    void* definition;
    void* stage;
    void* componentName;
    void* componentContext;
    float opacity;
    uint32_t flags;
    bool visible;
    bool updating;
    bool hidden;
};

struct HUDPerkVaultBoy
{
    const void* const* dispatch;
    void* menuName;
    MovieView* movie;
    void* menuParent;
    void* menuRoot;
    MovieCallbackList callbacks;
    void* callbackOwner;
    void* callbackContext;
    const void* const* eventSinkDispatch;
    ShaderEffectState shaderEffect;
    HUDComponentState component;
    ShowingPerkVaultBoyEvent showingEvent;
    PerkDisplayAnimation animation;
    bool animationPlaying;

    void onLastFrame();
};

struct AnimationCallback
{
    void (HUDPerkVaultBoy::*method)();
    int32_t baseAdjustment;
};

struct InternedName
{
    const char* text;
};

extern UIEventRegistry* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern PerkDisplayEventSource* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingPerkVaultBoyState;
extern PerkDisplayEventSource BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingPerkVaultBoyState;

MenuDefinition* nsHUDModes_QPerkVaultBoyModesA();
void HUDComponentBase_ctor(HUDPerkVaultBoy* menu, MenuContext* context, MovieView* movie, MenuDefinition* definition);
PerkDisplayEventSource* BSTGlobalEvent_EventSource_ctor_ShowingPerkVaultBoyState(PerkDisplayEventSource* source, void** events);
void BSTEventSource_RegisterSink_ShowingPerkVaultBoyState(PerkDisplayEventList* listeners, ShowingPerkVaultBoyEvent* showingEvent);
void BSTValueEventSource_ShowingPerkVaultBoyState_BroadcastEvent(ShowingPerkVaultBoyEvent* showingEvent);
void BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent_ctor(PerkDisplayAnimation* animation);
InternedName* BSFixedStringCS_ctor_char(InternedName* name, const char* text);
void BSFixedStringCS_dtor(InternedName* name);
void UsesBSGFXFunctionHandler_AddFunction_HUDPerkVaultBoy(MovieCallbackList* callbacks, HUDPerkVaultBoy* menu, AnimationCallback callback, InternedName* name);
void HUDComponentBase_DisableWidgetDisplay(HUDPerkVaultBoy* menu);

inline PerkDisplayEventSource* GetPerkDisplayEventSource()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingPerkVaultBoyState)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingPerkVaultBoyState = BSTGlobalEvent_EventSource_ctor_ShowingPerkVaultBoyState(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingPerkVaultBoyState, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->events);
    }
    return BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingPerkVaultBoyState;
}

HUDPerkVaultBoy* HUDPerkVaultBoy_ctor(HUDPerkVaultBoy* menu, MenuContext* context, MovieView* movie)
{
    HUDComponentBase_ctor(menu, context, movie, nsHUDModes_QPerkVaultBoyModesA());
    menu->dispatch = HUDPerkVaultBoy_vftable_BSGFxDisplayObject;
    menu->eventSinkDispatch = HUDPerkVaultBoy_vftable_BSTEventSink;
    ShowingPerkVaultBoyEvent* showingEvent = &menu->showingEvent;
    showingEvent->BSTValueEventSource<ShowingPerkVaultBoyState>::BSTValueEventSource();
    BSTEventSource_RegisterSink_ShowingPerkVaultBoyState(&GetPerkDisplayEventSource()->listeners, showingEvent);
    BSTValueEventSource_ShowingPerkVaultBoyState_BroadcastEvent(showingEvent);
    BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent_ctor(&menu->animation);
    AnimationCallback callback = { &HUDPerkVaultBoy::onLastFrame, 0 };
    menu->animationPlaying = false;
    InternedName name;
    UsesBSGFXFunctionHandler_AddFunction_HUDPerkVaultBoy(&menu->callbacks, menu, callback, BSFixedStringCS_ctor_char(&name, "onLastFrame"));
    BSFixedStringCS_dtor(&name);
    HUDComponentBase_DisableWidgetDisplay(menu);
    return menu;
}
}   // namespace ns_HUDPerkVaultBoy_ctor

// @f4 0x140a76a20
namespace ns_HUDPerkVaultBoy_lambda_bf099880_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDPerkVaultBoy_lambda_bf099880_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_HUDPerkVaultBoy_lambda_bf099880_operator_call

// @f4 0x140a76aa0
namespace ns_HUDPerkVaultBoy_lambda_6f57ac2b_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDPerkVaultBoy_lambda_6f57ac2b_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_HUDPerkVaultBoy_lambda_6f57ac2b_operator_call

// @f4 0x140a76b30
namespace ns_HUDPerkVaultBoy_lambda_70e9ece3_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDPerkVaultBoy_lambda_70e9ece3_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_HUDPerkVaultBoy_lambda_70e9ece3_operator_call

// @f4 0x140a76b80
namespace ns_HUDPerkVaultBoy_lambda_70e9ece3_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDPerkVaultBoy_lambda_70e9ece3_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_HUDPerkVaultBoy_lambda_70e9ece3_helper_func_cdecl

// @f4 0x140a76c00
namespace ns_HUDPerkVaultBoy_lambda_bb76c8ec_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool HUDPerkVaultBoy_lambda_bb76c8ec_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_HUDPerkVaultBoy_lambda_bb76c8ec_operator_call

// @f4 0x140a76c20
namespace ns_HUDPerkVaultBoy_lambda_bb76c8ec_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool HUDPerkVaultBoy_lambda_bb76c8ec_helper_func_cdecl(void* object) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, object);
    return true;
}
}   // namespace ns_HUDPerkVaultBoy_lambda_bb76c8ec_helper_func_cdecl

// @f4 0x140a76c50
namespace ns_BSTArray_Add_HUDPerkVaultBoy {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_HUDPerkVaultBoy(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace ns_BSTArray_Add_HUDPerkVaultBoy

// @f4 0x140a76ee0
namespace ns_Find_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent_ArrayEqualFunctor(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent_ArrayEqualFunctor

// @f4 0x140a76f30
namespace ns_Find_BSTEventSink_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent

// @f4 0x140a76f80
namespace ns_Find_BSTValueRequestEvent_ShowingPerkVaultBoyState_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSTValueRequestEvent_ShowingPerkVaultBoyState_ArrayEqualFunctor(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTValueRequestEvent_ShowingPerkVaultBoyState_ArrayEqualFunctor

// @f4 0x140a76fd0
namespace ns_Find_BSTEventSink_BSTValueRequestEvent_ShowingPerkVaultBoyState {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_BSTValueRequestEvent_ShowingPerkVaultBoyState(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSTValueRequestEvent_ShowingPerkVaultBoyState

// @f4 0x140a77020
namespace ns_Find_HUDPerkVaultBoySwfDisplayEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_HUDPerkVaultBoySwfDisplayEvent_ArrayEqualFunctor(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_HUDPerkVaultBoySwfDisplayEvent_ArrayEqualFunctor

// @f4 0x140a77070
namespace ns_Find_BSTEventSink_HUDPerkVaultBoySwfDisplayEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_HUDPerkVaultBoySwfDisplayEvent(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_HUDPerkVaultBoySwfDisplayEvent

// @f4 0x140a770c0
namespace ns_Find_ShowingPerkVaultBoyState_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_ShowingPerkVaultBoyState_ArrayEqualFunctor(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_ShowingPerkVaultBoyState_ArrayEqualFunctor

// @f4 0x140a77110
namespace ns_Find_BSTEventSink_ShowingPerkVaultBoyState {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_ShowingPerkVaultBoyState(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_ShowingPerkVaultBoyState

// @f4 0x140a77160
namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent;
void* BSTGlobalEvent_EventSource_ctor_HUDPerkVaultBoySwfDisplayEvent(void*, void*);

void BSTSingletonSDM_InitSDM_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent(void* apArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent = BSTGlobalEvent_EventSource_ctor_HUDPerkVaultBoySwfDisplayEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent, apArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent

// @f4 0x140a77190
namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_ShowingPerkVaultBoyState {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingPerkVaultBoyState[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingPerkVaultBoyState;
void* BSTGlobalEvent_EventSource_ctor_ShowingPerkVaultBoyState(void*, void*);

void BSTSingletonSDM_InitSDM_BSTValueRequestEvent_ShowingPerkVaultBoyState(void* apArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingPerkVaultBoyState == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingPerkVaultBoyState = BSTGlobalEvent_EventSource_ctor_ShowingPerkVaultBoyState(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingPerkVaultBoyState, apArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_ShowingPerkVaultBoyState

// @f4 0x140a771c0
namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_HUDPerkVaultBoySwfDisplayEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDPerkVaultBoySwfDisplayEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_HUDPerkVaultBoySwfDisplayEvent;
void* BSTGlobalEvent_EventSource_HUDPerkVaultBoySwfDisplayEvent_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_BSTGlobalEvent_HUDPerkVaultBoySwfDisplayEvent(void* apArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDPerkVaultBoySwfDisplayEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDPerkVaultBoySwfDisplayEvent = BSTGlobalEvent_EventSource_HUDPerkVaultBoySwfDisplayEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDPerkVaultBoySwfDisplayEvent, apArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_HUDPerkVaultBoySwfDisplayEvent

// @f4 0x140a771f0
namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_ShowingPerkVaultBoyState {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingPerkVaultBoyState[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingPerkVaultBoyState;
void* BSTGlobalEvent_EventSource_ShowingPerkVaultBoyState_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_BSTGlobalEvent_ShowingPerkVaultBoyState(void* apArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingPerkVaultBoyState == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingPerkVaultBoyState = BSTGlobalEvent_EventSource_ShowingPerkVaultBoyState_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingPerkVaultBoyState, apArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_ShowingPerkVaultBoyState

// @f4 0x140a77220
namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent;
void* BSTGlobalEvent_EventSource_ctor_HUDPerkVaultBoySwfDisplayEvent(void*, void*);

void BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent(void* apArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent = BSTGlobalEvent_EventSource_ctor_HUDPerkVaultBoySwfDisplayEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent, apArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent

// @f4 0x140a77250
namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_ShowingPerkVaultBoyState {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingPerkVaultBoyState[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingPerkVaultBoyState;
void* BSTGlobalEvent_EventSource_ctor_ShowingPerkVaultBoyState(void*, void*);

void BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_ShowingPerkVaultBoyState(void* apArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingPerkVaultBoyState == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingPerkVaultBoyState = BSTGlobalEvent_EventSource_ctor_ShowingPerkVaultBoyState(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingPerkVaultBoyState, apArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_ShowingPerkVaultBoyState

// @f4 0x140a77280
namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_HUDPerkVaultBoySwfDisplayEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDPerkVaultBoySwfDisplayEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_HUDPerkVaultBoySwfDisplayEvent;
void* BSTGlobalEvent_EventSource_HUDPerkVaultBoySwfDisplayEvent_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_EventSource_HUDPerkVaultBoySwfDisplayEvent(void* apArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDPerkVaultBoySwfDisplayEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDPerkVaultBoySwfDisplayEvent = BSTGlobalEvent_EventSource_HUDPerkVaultBoySwfDisplayEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDPerkVaultBoySwfDisplayEvent, apArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_HUDPerkVaultBoySwfDisplayEvent

// @f4 0x140a772b0
namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_ShowingPerkVaultBoyState {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingPerkVaultBoyState[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingPerkVaultBoyState;
void* BSTGlobalEvent_EventSource_ShowingPerkVaultBoyState_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_EventSource_ShowingPerkVaultBoyState(void* apArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingPerkVaultBoyState == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingPerkVaultBoyState = BSTGlobalEvent_EventSource_ShowingPerkVaultBoyState_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingPerkVaultBoyState, apArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_ShowingPerkVaultBoyState

// @f4 0x140a772e0
namespace ns_BSGFxObject_InvokeT_char {
uint64_t BSGFxObject_Invoke_uint(uint64_t, uint64_t, uint32_t, uint64_t, uint32_t);
uint64_t Scaleform_GFx_Value_ObjectInterface_ObjectRelease(uint64_t, uint64_t, uint64_t);

void BSGFxObject_InvokeT_char(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint32_t value2;
        uint64_t value3;
    };
    LocalHelperState1 localState1;
    localState1.value3 = arg3;
    localState1.value1 = 0;
    localState1.value2 = 6;
    BSGFxObject_Invoke_uint(arg1, arg2, 0, reinterpret_cast<uintptr_t>(&localState1), 1);
    const uint32_t value5 = localState1.value2;
    if ((static_cast<uint8_t>((value5 >> 6)) & 1) == 0) {
        return;
    }
    const uint64_t value6 = localState1.value3;
    const uint64_t value7 = localState1.value1;
    Scaleform_GFx_Value_ObjectInterface_ObjectRelease(value7, reinterpret_cast<uintptr_t>(&localState1), value6);
    return;
}
}   // namespace ns_BSGFxObject_InvokeT_char

// @f4 0x140a77340
namespace ns_IsInArray_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent_ArrayEqualFunctor {
struct BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>*, BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>*>: tells whether two items are the same.
struct BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEventEqualFunctor {
    bool operator()(const BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent* a, const BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEventPtrArray& array, BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent*& key, BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent_ArrayEqualFunctor

// @f4 0x140a773a0
namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent {
struct BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEventPtrArray& array, BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent

// @f4 0x140a77400
namespace ns_IsInArray_BSTValueRequestEvent_ShowingPerkVaultBoyState_ArrayEqualFunctor {
struct BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyState;  // BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyStatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>>*, BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>>*>: tells whether two items are the same.
struct BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyStateEqualFunctor {
    bool operator()(const BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyState* a, const BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyState* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyStatePtrArray& array, BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyState*& key, BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyStateEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyState**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTValueRequestEvent_ShowingPerkVaultBoyState_ArrayEqualFunctor

// @f4 0x140a77460
namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_ShowingPerkVaultBoyState {
struct BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyState;  // BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyStatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyStatePtrArray& array, BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyState*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyState**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_ShowingPerkVaultBoyState

// @f4 0x140a774c0
namespace ns_IsInArray_HUDPerkVaultBoySwfDisplayEvent_ArrayEqualFunctor {
struct BSTEventSinkHUDPerkVaultBoySwfDisplayEvent;  // BSTEventSink<HUDPerkVaultBoySwfDisplayEvent>

// BSTArray<BSTEventSink<HUDPerkVaultBoySwfDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDPerkVaultBoySwfDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<HUDPerkVaultBoySwfDisplayEvent>*, BSTEventSink<HUDPerkVaultBoySwfDisplayEvent>*>: tells whether two items are the same.
struct BSTEventSinkHUDPerkVaultBoySwfDisplayEventEqualFunctor {
    bool operator()(const BSTEventSinkHUDPerkVaultBoySwfDisplayEvent* a, const BSTEventSinkHUDPerkVaultBoySwfDisplayEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkHUDPerkVaultBoySwfDisplayEventPtrArray& array, BSTEventSinkHUDPerkVaultBoySwfDisplayEvent*& key, BSTEventSinkHUDPerkVaultBoySwfDisplayEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkHUDPerkVaultBoySwfDisplayEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_HUDPerkVaultBoySwfDisplayEvent_ArrayEqualFunctor

// @f4 0x140a77520
namespace ns_IsInArray_BSTEventSink_HUDPerkVaultBoySwfDisplayEvent {
// Private type for IsInArray_HUDPerkVaultBoySwfDisplayEvent (shared headers do not define it yet — Q5 debt).
struct PointerArray {
    void** items;              // 0x000
    char pad0008[8];
    unsigned int count;        // 0x010
};

// True when one of the array's entries equals the referenced candidate;
// reports the first index in found.
bool IsInArray_HUDPerkVaultBoySwfDisplayEvent(PointerArray* self, void* const* candidate)
{
    int found = -1;

    for (unsigned int i = 0; i < self->count; ++i) {
        if (found != -1) {
            break;
        }
        if (self->items[i] == *candidate) {
            found = i;
        }
    }

    return found != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_HUDPerkVaultBoySwfDisplayEvent

// @f4 0x140a77580
namespace ns_IsInArray_ShowingPerkVaultBoyState_ArrayEqualFunctor {
struct BSTEventSinkShowingPerkVaultBoyState;  // BSTEventSink<ShowingPerkVaultBoyState>

// BSTArray<BSTEventSink<ShowingPerkVaultBoyState>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingPerkVaultBoyStatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ShowingPerkVaultBoyState>*, BSTEventSink<ShowingPerkVaultBoyState>*>: tells whether two items are the same.
struct BSTEventSinkShowingPerkVaultBoyStateEqualFunctor {
    bool operator()(const BSTEventSinkShowingPerkVaultBoyState* a, const BSTEventSinkShowingPerkVaultBoyState* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkShowingPerkVaultBoyStatePtrArray& array, BSTEventSinkShowingPerkVaultBoyState*& key, BSTEventSinkShowingPerkVaultBoyStateEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkShowingPerkVaultBoyState**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_ShowingPerkVaultBoyState_ArrayEqualFunctor

// @f4 0x140a775e0
namespace ns_IsInArray_BSTEventSink_ShowingPerkVaultBoyState {
struct BSTEventSinkShowingPerkVaultBoyState;  // BSTEventSink<ShowingPerkVaultBoyState>

// BSTArray<BSTEventSink<ShowingPerkVaultBoyState>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingPerkVaultBoyStatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkShowingPerkVaultBoyStatePtrArray& array, BSTEventSinkShowingPerkVaultBoyState*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkShowingPerkVaultBoyState**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_ShowingPerkVaultBoyState

// @f4 0x140a77640
namespace ns_BSTGlobalEvent_Notify_HUDPerkVaultBoy {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent;
Owner* BSTGlobalEvent_EventSource_ctor_HUDPerkVaultBoySwfDisplayEvent(Pool* pool, Part* part);
void BSTEventSource_Notify_HUDPerkVaultBoySwfDisplayEvent(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_HUDPerkVaultBoy(Item* item)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent)
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent = BSTGlobalEvent_EventSource_ctor_HUDPerkVaultBoySwfDisplayEvent(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_Notify_HUDPerkVaultBoySwfDisplayEvent(&BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent->part, item);
}
}   // namespace ns_BSTGlobalEvent_Notify_HUDPerkVaultBoy

// @f4 0x140a77690
namespace ns_BSTGlobalEvent_Notify_ShowingPerkVaultBoyState {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingPerkVaultBoyState;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingPerkVaultBoyState[];
Manager* BSTGlobalEvent_EventSource_ShowingPerkVaultBoyState_ctor(void* storage, void* source);
void BSTEventSource_ShowingPerkVaultBoyState_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_ShowingPerkVaultBoyState(void* item)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_EventSource_ShowingPerkVaultBoyState;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ShowingPerkVaultBoyState_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingPerkVaultBoyState, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingPerkVaultBoyState = manager;
    }
    BSTEventSource_ShowingPerkVaultBoyState_Notify(manager->items, item);
}
}   // namespace ns_BSTGlobalEvent_Notify_ShowingPerkVaultBoyState

// @f4 0x140a777c0
namespace ns_BSTArray_ctor_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* array);
struct HeapArrayStorage
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
// src: reasoned name; constructs the heap allocator and array count.
HeapArrayStorage* InitializeHeapArrayStorage(HeapArrayStorage* array)
{
    BSTArrayHeapAllocator_ctor(&array->allocator);
    BSTArrayBase_ctor(&array->base);
    return array;
}
}   // namespace ns_BSTArray_ctor_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent

// @f4 0x140a777e0
namespace ns_BSTArray_ctor_BSTValueRequestEvent_ShowingPerkVaultBoyState {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTValueRequestEvent_ShowingPerkVaultBoyState(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTValueRequestEvent_ShowingPerkVaultBoyState

// @f4 0x140a77800
namespace ns_BSTArray_ctor_BSTEventSink_HUDPerkVaultBoySwfDisplayEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_HUDPerkVaultBoySwfDisplayEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTEventSink_HUDPerkVaultBoySwfDisplayEvent

// @f4 0x140a77820
namespace ns_BSTArray_ctor_BSTEventSink_ShowingPerkVaultBoyState {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTEventSink_ShowingPerkVaultBoyState(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTEventSink_ShowingPerkVaultBoyState

// @f4 0x140a778a0
namespace ns_BSTEventSource_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A778A0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A778A0();
};

// Starts unlocked with empty lists.
LockedLists140A778A0::LockedLists140A778A0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent_ctor

// @f4 0x140a77910
namespace ns_BSTEventSource_BSTValueRequestEvent_ShowingPerkVaultBoyState_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A77910 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A77910();
};

// Starts unlocked with empty lists.
LockedLists140A77910::LockedLists140A77910() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_ShowingPerkVaultBoyState_ctor

// @f4 0x140a77980
namespace ns_BSTEventSource_HUDPerkVaultBoySwfDisplayEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A77980 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A77980();
};

// Starts unlocked with empty lists.
LockedLists140A77980::LockedLists140A77980() : flag(false)
{
}
}   // namespace ns_BSTEventSource_HUDPerkVaultBoySwfDisplayEvent_ctor

// @f4 0x140a779f0
namespace ns_BSTEventSource_ShowingPerkVaultBoyState_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A779F0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A779F0();
};

// Starts unlocked with empty lists.
LockedLists140A779F0::LockedLists140A779F0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_ShowingPerkVaultBoyState_ctor

// @f4 0x140a77a60
namespace ns_BSTFunction_HUDPerkVaultBoy_ctor {
extern uint8_t BSTFunction_HUDPerkVaultBoy_vftable[];
void BSGFxFunctionBase_ctor(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t *
BSTFunction_HUDPerkVaultBoy_ctor(uint64_t *argument1,int64_t argument2,uint64_t *argument3,uint64_t argument4,
             uint64_t argument5)

{
  int64_t value1;

  value1 = argument2;
  if (argument2 != 0) {
    value1 = argument2 + 0x28;
  }
  BSGFxFunctionBase_ctor((uint64_t)(argument1),(uint64_t)(value1),(uint64_t)(argument4),(uint64_t)(argument5));
  *argument1 = (uint64_t)BSTFunction_HUDPerkVaultBoy_vftable;
  argument1[4] = *argument3;
  argument1[5] = argument3[1];
  argument1[6] = argument2;
  return argument1;
}
}   // namespace ns_BSTFunction_HUDPerkVaultBoy_ctor

// @f4 0x140a77ad0
namespace ns_BSTOptional_HUDPerkVaultBoyData_ctor {
extern "C" void BSFixedString_ctor_2(void* self);

struct Cls {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
    uint8_t unk11;
    uint8_t unk12;
    uint8_t unk13[5];
    uint8_t flag18;
};

extern "C" Cls* BSTOptional_HUDPerkVaultBoyData_ctor(Cls* self, Cls* src)
{
    self->flag18 = 0;
    if (src->flag18 != 0) {
        BSFixedString_ctor_2(self);
        self->unk08 = src->unk08;
        self->unk10 = src->unk10;
        self->unk11 = src->unk11;
        self->unk12 = src->unk12;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        self->flag18 = 1;
    }
    return self;
}
}   // namespace ns_BSTOptional_HUDPerkVaultBoyData_ctor

// @f4 0x140a77cf0
namespace ns_BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent_ctor {
// vtable of BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent> (src: RTTI)
extern const void* const BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent_vftable[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot {
    const void* const* vtable;
    SinkVtableSlot() : vtable(BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent_vftable) {}
};

// A false-initialised flag byte.  src: reasoned
struct SinkFlag {
    bool value;
    SinkFlag() : value(false) {}
};

// Spin lock of the sink: two words zeroed by its constructor.  src: shared BSSpinLock layout
struct SinkLock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SinkLock() : owningThread(0), lockCount(0) {}
};

// BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent {
public: // members
    BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent();

    SinkVtableSlot vtable;
    uint8_t value[24];
    SinkFlag hasValue;
    uint8_t pad21[7];
    SinkFlag pending;
    uint8_t pad29[7];
    SinkLock lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* BSTSingletonSDMBase_pinstanceS_EventSource_HUDPerkVaultBoySwfDisplayEvent;
extern char* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDPerkVaultBoySwfDisplayEvent[];
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent[];
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
char* BSTGlobalEvent_EventSource_HUDPerkVaultBoySwfDisplayEvent_ctor(void* storage, void* heap);
char* BSTGlobalEvent_EventSource_ctor_HUDPerkVaultBoySwfDisplayEvent(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void BSTEventSource_HUDPerkVaultBoySwfDisplayEvent_RegisterSink(void* source, BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent* sink);
void BSTEventSource_Notify_HUDPerkVaultBoySwfDisplayEvent(void* source, BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent** sink);

// src: RTTI: constructor of BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent> (registers with the value event source)
BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent::BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent()
{
    char* source = BSTSingletonSDMBase_pinstanceS_EventSource_HUDPerkVaultBoySwfDisplayEvent;
    if (!source) {
        source = BSTGlobalEvent_EventSource_HUDPerkVaultBoySwfDisplayEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDPerkVaultBoySwfDisplayEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDPerkVaultBoySwfDisplayEvent = source;
    }
    BSTEventSource_HUDPerkVaultBoySwfDisplayEvent_RegisterSink(source + 0x10, this);
    BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent* self = this;
    char* requests = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent;
    if (!requests) {
        requests = BSTGlobalEvent_EventSource_ctor_HUDPerkVaultBoySwfDisplayEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent = requests;
    }
    BSTEventSource_Notify_HUDPerkVaultBoySwfDisplayEvent(requests + 0x10, &self);
}
}   // namespace ns_BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent_ctor

// @f4 0x140a78160
namespace ns_HUDPerkVaultBoyData_ctor {
// src: reasoned name. A string followed by plain fields.
struct NamedRecord8_3B {
    void* name;      // 00  string
    void* value;     // 08
    uint8_t flag0;   // 10
    uint8_t flag1;   // 11
    uint8_t flag2;   // 12
};

void BSFixedString_ctor_2(void* string, const void* other);  // copies the string

// src: reasoned name (one instance of a copy constructor, written out as a free function). Copies the string with
// 0x141b41d70 and the plain fields one by one; returns the copy.
NamedRecord8_3B* HUDPerkVaultBoyData_ctor(NamedRecord8_3B* record, const NamedRecord8_3B* other)
{
    BSFixedString_ctor_2(&record->name, &other->name);
    record->value = other->value;
    record->flag0 = other->flag0;
    record->flag1 = other->flag1;
    record->flag2 = other->flag2;
    return record;
}
}   // namespace ns_HUDPerkVaultBoyData_ctor

// @f4 0x140a781c0
namespace ns_BSTArray_dtor_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent {
struct BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEventPtrArray::BSTArray_dtor_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent

// @f4 0x140a78200
namespace ns_BSTArray_dtor_BSTValueRequestEvent_ShowingPerkVaultBoyState {
struct BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyState;  // BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyStatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTValueRequestEvent_ShowingPerkVaultBoyState();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyStatePtrArray::BSTArray_dtor_BSTValueRequestEvent_ShowingPerkVaultBoyState()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTValueRequestEvent_ShowingPerkVaultBoyState

// @f4 0x140a78240
namespace ns_BSTArray_dtor_BSTEventSink_HUDPerkVaultBoySwfDisplayEvent {
struct BSTEventSinkHUDPerkVaultBoySwfDisplayEvent;  // BSTEventSink<HUDPerkVaultBoySwfDisplayEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HUDPerkVaultBoySwfDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDPerkVaultBoySwfDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTEventSink_HUDPerkVaultBoySwfDisplayEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHUDPerkVaultBoySwfDisplayEventPtrArray::BSTArray_dtor_BSTEventSink_HUDPerkVaultBoySwfDisplayEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTEventSink_HUDPerkVaultBoySwfDisplayEvent

// @f4 0x140a78280
namespace ns_BSTArray_dtor_BSTEventSink_ShowingPerkVaultBoyState {
struct BSTEventSinkShowingPerkVaultBoyState;  // BSTEventSink<ShowingPerkVaultBoyState>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ShowingPerkVaultBoyState>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingPerkVaultBoyStatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTEventSink_ShowingPerkVaultBoyState();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkShowingPerkVaultBoyStatePtrArray::BSTArray_dtor_BSTEventSink_ShowingPerkVaultBoyState()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTEventSink_ShowingPerkVaultBoyState

// @f4 0x140a78320
namespace ns_BSTEventSource_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent_dtor {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent_dtor();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent_dtor

// @f4 0x140a783c0
namespace ns_BSTEventSource_BSTValueRequestEvent_ShowingPerkVaultBoyState_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_BSTValueRequestEvent_ShowingPerkVaultBoyState_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_ShowingPerkVaultBoyState_dtor

// @f4 0x140a78460
namespace ns_BSTEventSource_HUDPerkVaultBoySwfDisplayEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_HUDPerkVaultBoySwfDisplayEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_HUDPerkVaultBoySwfDisplayEvent_dtor

// @f4 0x140a78500
namespace ns_BSTEventSource_ShowingPerkVaultBoyState_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_ShowingPerkVaultBoyState_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_ShowingPerkVaultBoyState_dtor

// @f4 0x140a785b0
namespace ns_BSTOptional_HUDPerkVaultBoyData_dtor {
class NiAVObject {
public:
    uint8_t pad0[0x18];
    uint8_t unk18;
};

void BSFixedString_dtor(NiAVObject* object);

void BSTOptional_HUDPerkVaultBoyData_dtor(NiAVObject* apArg1)
{
    if (apArg1->unk18 != 0) {
        BSFixedString_dtor(apArg1);
        apArg1->unk18 = 0;
    }
}
}   // namespace ns_BSTOptional_HUDPerkVaultBoyData_dtor

// @f4 0x140a78690
namespace ns_BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent_dtor {
template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: RTTI (BSTValueEventSink<Event>, a BSTEventSink<Event>): a sink that keeps the latest value it was sent and
// takes itself off the value source when destroyed (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    ~BSTValueEventSink();
    uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source);

    Event value;    // 08
    bool hasValue;  // 09
};

// src: RTTI (HUDPerkVaultBoySwfDisplayEvent): the event, seen only as its 0x18 bytes.
class HUDPerkVaultBoySwfDisplayEvent {
public:
    char unk[0x18];
};

extern BSTValueEventSourceSingleton<HUDPerkVaultBoySwfDisplayEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_HUDPerkVaultBoySwfDisplayEvent;  // the event's value source

void BSTEventSource_HUDPerkVaultBoySwfDisplayEvent_UnregisterSink(void* eventSource, void* sink) throw();  // removes the sink from the event source
void BSFixedString_dtor(HUDPerkVaultBoySwfDisplayEvent* value) throw();  // destroys the value

// src: reasoned name. Destroys a sink's kept value, when there is one, as it goes out of scope.
struct KeptValueRelease_HUDPerkVaultBoySwfDisplayEvent {
    ~KeptValueRelease_HUDPerkVaultBoySwfDisplayEvent()
    {
        if (*present) {
            BSFixedString_dtor(value);
            *present = false;
        }
    }

    HUDPerkVaultBoySwfDisplayEvent* value;
    bool* present;
};

// Takes the sink off the value source; the kept value is destroyed last.
template <>
inline BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>::~BSTValueEventSink()
{
    KeptValueRelease_HUDPerkVaultBoySwfDisplayEvent release = { &value, &hasValue };
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDPerkVaultBoySwfDisplayEvent) {
        BSTEventSource_HUDPerkVaultBoySwfDisplayEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_HUDPerkVaultBoySwfDisplayEvent->eventSource, this);
    }
}

// src: RTTI (BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>'s destructor, written out as a free function).
void BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent_dtor(BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>* sink)
{
    sink->BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>::~BSTValueEventSink();
}
}   // namespace ns_BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent_dtor

// @f4 0x140a786f0
namespace ns_BSTValueEventSource_ShowingPerkVaultBoyState_dtor {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: reasoned name. An optional value of an event: the value and whether there is one; destroying or resetting
// it clears the flag.
template <class Event>
struct OptionalSourceValue {
    ~OptionalSourceValue() { Reset(); }
    void Reset()
    {
        if (present) {
            present = false;
        }
    }

    Event value;   // 00
    bool present;  // 01
};

// src: RTTI (BSTValueRequestEvent<Event>): a request for the current value of an event.
template <class Event>
class BSTValueRequestEvent {
public:
    void* requester;  // 00
};

// src: RTTI (BSTValueEventSource<Event>, a BSTEventSink<BSTValueRequestEvent<Event>>): holds the current value of
// an event under a lock and answers requests for it (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event>> {
public:
    ~BSTValueEventSource();
    uint32_t ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event>>* source);

    OptionalSourceValue<Event> value;  // 08
    char pad0A[2];                     // 0A
    BSSpinLock lock;                   // 0C
};

// src: RTTI (ShowingPerkVaultBoyState): the event; its value is one byte.
class ShowingPerkVaultBoyState {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<BSTValueRequestEvent<ShowingPerkVaultBoyState>>* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingPerkVaultBoyState;  // where requests come from

void BSTEventSource_UnregisterSink_ShowingPerkVaultBoyState(void* eventSource, void* sink) throw();                   // removes the sink from the request source
void BSTValueEventSource_ShowingPerkVaultBoyState_BroadcastEvent(BSTValueEventSource<ShowingPerkVaultBoyState>* source) throw();  // sends the (now empty) value

// Stops answering requests, then empties the value and tells the sinks, under the lock.
template <>
__forceinline BSTValueEventSource<ShowingPerkVaultBoyState>::~BSTValueEventSource()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingPerkVaultBoyState) {
        BSTEventSource_UnregisterSink_ShowingPerkVaultBoyState(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingPerkVaultBoyState->eventSource, this);
    }
    {
        BSAutoSpinLock locker(&lock);
        value.Reset();
        BSTValueEventSource_ShowingPerkVaultBoyState_BroadcastEvent(this);
    }
}

// src: RTTI (BSTValueEventSource<ShowingPerkVaultBoyState>'s destructor, written out as a free function).
void BSTValueEventSource_ShowingPerkVaultBoyState_dtor(BSTValueEventSource<ShowingPerkVaultBoyState>* source)
{
    source->BSTValueEventSource<ShowingPerkVaultBoyState>::~BSTValueEventSource();
}
}   // namespace ns_BSTValueEventSource_ShowingPerkVaultBoyState_dtor

// @f4 0x140a78780
namespace ns_BSTGlobalEvent_EventSource_dtor_HUDPerkVaultBoySwfDisplayEvent {
struct RegisteredObject { const void* dispatch; void* state; unsigned char cleanupMember; };
void BSTEventSource_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent_dtor(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent;

void BSTGlobalEvent_EventSource_dtor_HUDPerkVaultBoySwfDisplayEvent(RegisteredObject* self)
{
    BSTEventSource_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent_dtor(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent = nullptr;
}
}   // namespace ns_BSTGlobalEvent_EventSource_dtor_HUDPerkVaultBoySwfDisplayEvent

// @f4 0x140a787b0
namespace ns_BSTGlobalEvent_EventSource_dtor_ShowingPerkVaultBoyState {
struct RegisteredObject { const void* dispatch; void* state; unsigned char cleanupMember; };
void BSTEventSource_BSTValueRequestEvent_ShowingPerkVaultBoyState_dtor(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingPerkVaultBoyState;

void BSTGlobalEvent_EventSource_dtor_ShowingPerkVaultBoyState(RegisteredObject* self)
{
    BSTEventSource_BSTValueRequestEvent_ShowingPerkVaultBoyState_dtor(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingPerkVaultBoyState = nullptr;
}
}   // namespace ns_BSTGlobalEvent_EventSource_dtor_ShowingPerkVaultBoyState

// @f4 0x140a787e0
namespace ns_BSTGlobalEvent_EventSource_HUDPerkVaultBoySwfDisplayEvent_dtor {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_HUDPerkVaultBoySwfDisplayEvent;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_HUDPerkVaultBoySwfDisplayEvent_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_HUDPerkVaultBoySwfDisplayEvent_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void LocalEventSource::BSTGlobalEvent_EventSource_HUDPerkVaultBoySwfDisplayEvent_dtor()
{
    BSTEventSource_HUDPerkVaultBoySwfDisplayEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_HUDPerkVaultBoySwfDisplayEvent = NULL;
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDPerkVaultBoySwfDisplayEvent_dtor

// @f4 0x140a78810
namespace ns_BSTGlobalEvent_EventSource_ShowingPerkVaultBoyState_dtor {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingPerkVaultBoyState;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_ShowingPerkVaultBoyState_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_ShowingPerkVaultBoyState_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void LocalEventSource::BSTGlobalEvent_EventSource_ShowingPerkVaultBoyState_dtor()
{
    BSTEventSource_ShowingPerkVaultBoyState_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_ShowingPerkVaultBoyState = NULL;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ShowingPerkVaultBoyState_dtor

// @f4 0x140a78840
namespace ns_BSTValueEventSink_BSTEventValueData_dtor_HUDPerkVaultBoySwfDisplayEvent {
class NiAVObject {
public:
    uint8_t pad0[0x18];
    uint8_t unk18;
};

void BSFixedString_dtor(NiAVObject* object);

void BSTValueEventSink_BSTEventValueData_dtor_HUDPerkVaultBoySwfDisplayEvent(NiAVObject* apArg1)
{
    if (apArg1->unk18 != 0) {
        BSFixedString_dtor(apArg1);
        apArg1->unk18 = 0;
    }
}
}   // namespace ns_BSTValueEventSink_BSTEventValueData_dtor_HUDPerkVaultBoySwfDisplayEvent

// @f4 0x140a78880
namespace ns_BSTOptional_HUDPerkVaultBoyData_operator_assign {
// src: reasoned name. An optional value (0x18 bytes) with its flag at +0x18.
struct AssignedOptional18 {
    char value[0x18];  // 00
    bool present;        // 18
};

void BSTOptional_HUDPerkVaultBoyData_SetValue(AssignedOptional18* optional, const AssignedOptional18* other);  // takes the other's value
void BSFixedString_dtor(AssignedOptional18* optional);  // destroys the value

// src: reasoned name (one instance of an optional assignment template, written out). Takes the other's value when it
// has one; otherwise destroys ours and marks the optional empty. Returns it.
AssignedOptional18* BSTOptional_HUDPerkVaultBoyData_operator_assign(AssignedOptional18* optional, const AssignedOptional18* other)
{
    if (other != optional) {
        if (other->present) {
            BSTOptional_HUDPerkVaultBoyData_SetValue(optional, other);
        } else if (optional->present) {
            BSFixedString_dtor(optional);
            optional->present = false;
        }
    }
    return optional;
}
}   // namespace ns_BSTOptional_HUDPerkVaultBoyData_operator_assign

// @f4 0x140a788c0
namespace ns_HUDPerkVaultBoyData_operator_assign {
// src: reasoned name. A string followed by plain fields.
struct NamedRecord8_3B {
    void* name;      // 00  string
    void* value;     // 08
    uint8_t flag0;   // 10
    uint8_t flag1;   // 11
    uint8_t flag2;   // 12
};

void BSFixedString_operator_assign(void* string, const void* other);  // copies the string

// src: reasoned name (one instance of a copy constructor, written out as a free function). Copies the string with
// 0x141b41ed0 and the plain fields one by one; returns the copy.
NamedRecord8_3B* HUDPerkVaultBoyData_operator_assign(NamedRecord8_3B* record, const NamedRecord8_3B* other)
{
    BSFixedString_operator_assign(&record->name, &other->name);
    record->value = other->value;
    record->flag0 = other->flag0;
    record->flag1 = other->flag1;
    record->flag2 = other->flag2;
    return record;
}
}   // namespace ns_HUDPerkVaultBoyData_operator_assign

// @f4 0x140a789f0
namespace ns_BSTEventSink_scalar_deleting_dtor_ShowingPerkVaultBoyState {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTEventSink_BSTValueRequestEvent_ShowingPerkVaultBoyState_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTEventSink_scalar_deleting_dtor_ShowingPerkVaultBoyState(void** self, uint32_t flags) {
    *self = BSTEventSink_BSTValueRequestEvent_ShowingPerkVaultBoyState_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTEventSink_scalar_deleting_dtor_ShowingPerkVaultBoyState

// @f4 0x140a78a40
namespace ns_BSTEventSink_HUDPerkVaultBoySwfDisplayEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class HUDPerkVaultBoySwfDisplayEvent;

// src: RTTI (BSTEventSink<HUDPerkVaultBoySwfDisplayEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_HUDPerkVaultBoySwfDisplayEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<HUDPerkVaultBoySwfDisplayEvent>::BSTEventSink_HUDPerkVaultBoySwfDisplayEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_HUDPerkVaultBoySwfDisplayEvent_scalar_deleting_dtor

// @f4 0x140a78a90
namespace ns_BSTFunction_HUDPerkVaultBoy_scalar_deleting_dtor {
extern const void* const BSTFunction_HUDPerkVaultBoy_vftable[];
void BSGFxFunctionBase_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTFunctionOfHUDPerkVaultBoy; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTFunctionOfHUDPerkVaultBoy(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = BSTFunction_HUDPerkVaultBoy_vftable;
    BSGFxFunctionBase_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTFunction_HUDPerkVaultBoy_scalar_deleting_dtor

// @f4 0x140a78b90
namespace ns_BSTValueEventSource_ShowingPerkVaultBoyState_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTValueEventSource_ShowingPerkVaultBoyState_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSource_ShowingPerkVaultBoyState_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTValueEventSource_ShowingPerkVaultBoyState_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTValueEventSource_ShowingPerkVaultBoyState_scalar_deleting_dtor

// @f4 0x140a78bf0
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    LocalEventSource* BSTGlobalEvent_EventSource_scalar_deleting_dtor_HUDPerkVaultBoySwfDisplayEvent(uint32_t flags);
};
// BSTEventSource destructor.
void BSTEventSource_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent_dtor(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
LocalEventSource* LocalEventSource::BSTGlobalEvent_EventSource_scalar_deleting_dtor_HUDPerkVaultBoySwfDisplayEvent(uint32_t flags)
{
    BSTEventSource_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent = NULL;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent

// @f4 0x140a78c60
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_ShowingPerkVaultBoyState {
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingPerkVaultBoyState;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_BSTValueRequestEvent_ShowingPerkVaultBoyState_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventShowingPerkVaultBoyState; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventShowingPerkVaultBoyState(void* object, uint32_t flags) {
    BSTEventSource_BSTValueRequestEvent_ShowingPerkVaultBoyState_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingPerkVaultBoyState = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_ShowingPerkVaultBoyState

// @f4 0x140a78cd0
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_HUDPerkVaultBoySwfDisplayEvent {
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_HUDPerkVaultBoySwfDisplayEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_HUDPerkVaultBoySwfDisplayEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfHUDPerkVaultBoySwfDisplayEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfHUDPerkVaultBoySwfDisplayEvent(void* object, uint32_t flags) {
    BSTEventSource_HUDPerkVaultBoySwfDisplayEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_HUDPerkVaultBoySwfDisplayEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_HUDPerkVaultBoySwfDisplayEvent

// @f4 0x140a78d40
namespace ns_BSTGlobalEvent_EventSource_ShowingPerkVaultBoyState_scalar_deleting_dtor {
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingPerkVaultBoyState;
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;

void BSTEventSource_ShowingPerkVaultBoyState_dtor(void* registration);
void MemoryManager_UpdateInitState(void* heap, uint32_t* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

struct KillSDMEventSink {
    void* vtable;
    uint64_t field_08;
    uint64_t registration;
};

// Deleting destructor: tears down the registration, clears the global
// instance pointer and frees the object when bit 0 of flags is set.
void* BSTGlobalEvent_EventSource_ShowingPerkVaultBoyState_scalar_deleting_dtor(KillSDMEventSink* object, uint32_t flags)
{
    BSTEventSource_ShowingPerkVaultBoyState_dtor(&object->registration);
    object->vtable = &BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_ShowingPerkVaultBoyState = 0;
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ShowingPerkVaultBoyState_scalar_deleting_dtor

// @f4 0x140a78db0
namespace ns_HUDPerkVaultBoy_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void HUDPerkVaultBoy_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDPerkVaultBoy_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    HUDPerkVaultBoy_dtor(apArg1, apArg2);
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
}   // namespace ns_HUDPerkVaultBoy_scalar_deleting_dtor

// @f4 0x140a78e10
namespace ns_HUDPerkVaultBoyData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* HUDPerkVaultBoyData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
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
}   // namespace ns_HUDPerkVaultBoyData_scalar_deleting_dtor

// @f4 0x140a78e70
namespace ns_BSTArray_Add_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent(PointerArray* array, void* const& item) {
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
}   // namespace ns_BSTArray_Add_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent

// @f4 0x140a78ed0
namespace ns_BSTArray_Add_ShowingPerkVaultBoyState {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_ShowingPerkVaultBoyState(PointerArray* array, void* const& item) {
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
}   // namespace ns_BSTArray_Add_ShowingPerkVaultBoyState

// @f4 0x140a78f30
namespace ns_BSTArray_Add_BSTEventSink_HUDPerkVaultBoySwfDisplayEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_BSTEventSink_HUDPerkVaultBoySwfDisplayEvent(PointerArray* array, void* const& item) {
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
}   // namespace ns_BSTArray_Add_BSTEventSink_HUDPerkVaultBoySwfDisplayEvent

// @f4 0x140a78f90
namespace ns_BSTArray_BSTEventSink_ShowingPerkVaultBoyState_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_ShowingPerkVaultBoyState_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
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
}   // namespace ns_BSTArray_BSTEventSink_ShowingPerkVaultBoyState_BSTArrayHeapAllocator_Add

// @f4 0x140a78ff0
namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent {
struct BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent

// @f4 0x140a79030
namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_ShowingPerkVaultBoyState {
struct BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyState;  // BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyStatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyStatePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyState*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_ShowingPerkVaultBoyState

// @f4 0x140a79070
namespace ns_BSTArray_AddUninitialized_BSTEventSink_HUDPerkVaultBoySwfDisplayEvent {
struct BSTEventSinkHUDPerkVaultBoySwfDisplayEvent;  // BSTEventSink<HUDPerkVaultBoySwfDisplayEvent>

// BSTArray<BSTEventSink<HUDPerkVaultBoySwfDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDPerkVaultBoySwfDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkHUDPerkVaultBoySwfDisplayEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkHUDPerkVaultBoySwfDisplayEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSink_HUDPerkVaultBoySwfDisplayEvent

// @f4 0x140a790b0
namespace ns_BSTArray_AddUninitialized_BSTEventSink_ShowingPerkVaultBoyState {
struct BSTEventSinkShowingPerkVaultBoyState;  // BSTEventSink<ShowingPerkVaultBoyState>

// BSTArray<BSTEventSink<ShowingPerkVaultBoyState>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingPerkVaultBoyStatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkShowingPerkVaultBoyStatePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkShowingPerkVaultBoyState*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSink_ShowingPerkVaultBoyState

// @f4 0x140a790f0
namespace ns_BSTValueEventSource_ShowingPerkVaultBoyState_BroadcastEvent {
struct Request {
    uint8_t value;
    uint8_t hasValue;
};

struct Registry {
    char field_00[8];
};

struct Manager {
    char field_00[0x10];
    Registry registry;
};

struct LockedObject {
    char field_00[8];
    uint8_t value;
    uint8_t hasValue;
    char field_0a[2];
    BSSpinLock lock;
};

extern Manager* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingPerkVaultBoyState;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingPerkVaultBoyState;
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins);
Manager* BSTGlobalEvent_EventSource_ShowingPerkVaultBoyState_ctor(void* table, char* name);
void BSTEventSource_ShowingPerkVaultBoyState_Notify(Registry* registry, Request* request);

inline void Release(BSSpinLock* lock)
{
    if (lock) {
        uint32_t count = lock->lockCount;
        if (count - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, count);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
}

// Sends a request carrying the object's value, if it has one, to the shared manager while holding the lock.
void BSTValueEventSource_ShowingPerkVaultBoyState_BroadcastEvent(LockedObject* object)
{
    BSSpinLock* lock = &object->lock;
    BSSpinLock_Lock(lock, 0);
    if (object->hasValue) {
        Request request;
        request.value = object->value;
        request.hasValue = 1;
        if (!BSTSingletonSDMBase_pinstanceS_EventSource_ShowingPerkVaultBoyState)
            BSTSingletonSDMBase_pinstanceS_EventSource_ShowingPerkVaultBoyState = BSTGlobalEvent_EventSource_ShowingPerkVaultBoyState_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingPerkVaultBoyState, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTEventSource_ShowingPerkVaultBoyState_Notify(&BSTSingletonSDMBase_pinstanceS_EventSource_ShowingPerkVaultBoyState->registry, &request);
    } else {
        Request request;
        request.hasValue = 0;
        if (!BSTSingletonSDMBase_pinstanceS_EventSource_ShowingPerkVaultBoyState)
            BSTSingletonSDMBase_pinstanceS_EventSource_ShowingPerkVaultBoyState = BSTGlobalEvent_EventSource_ShowingPerkVaultBoyState_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingPerkVaultBoyState, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTEventSource_ShowingPerkVaultBoyState_Notify(&BSTSingletonSDMBase_pinstanceS_EventSource_ShowingPerkVaultBoyState->registry, &request);
    }
    Release(lock);
}
}   // namespace ns_BSTValueEventSource_ShowingPerkVaultBoyState_BroadcastEvent

// @f4 0x140a791c0
namespace ns_BSTFunction_HUDPerkVaultBoy_CallFlashFunction {
struct VirtualTable
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    int32_t unk28;
    void* unk30;
};

void BSTFunction_HUDPerkVaultBoy_CallFlashFunction(void* self)
{
    VirtualTable* vtable = static_cast<VirtualTable*>(self);
    void (*func)(void*) = static_cast<void (*)(void*)>(vtable->unk20);
    func(static_cast<char*>(vtable->unk30) + vtable->unk28);
}
}   // namespace ns_BSTFunction_HUDPerkVaultBoy_CallFlashFunction

// @f4 0x140a791d0
namespace ns_BSTArray_Clear_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent {
struct BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent

// @f4 0x140a79200
namespace ns_BSTArray_Clear_BSTValueRequestEvent_ShowingPerkVaultBoyState {
struct BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyState;  // BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyStatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyStatePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTValueRequestEvent_ShowingPerkVaultBoyState

// @f4 0x140a79230
namespace ns_BSTArray_Clear_BSTEventSink_HUDPerkVaultBoySwfDisplayEvent {
struct BSTEventSinkHUDPerkVaultBoySwfDisplayEvent;  // BSTEventSink<HUDPerkVaultBoySwfDisplayEvent>

// BSTArray<BSTEventSink<HUDPerkVaultBoySwfDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDPerkVaultBoySwfDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHUDPerkVaultBoySwfDisplayEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTEventSink_HUDPerkVaultBoySwfDisplayEvent

// @f4 0x140a79260
namespace ns_BSTArray_Clear_BSTEventSink_ShowingPerkVaultBoyState {
struct BSTEventSinkShowingPerkVaultBoyState;  // BSTEventSink<ShowingPerkVaultBoyState>

// BSTArray<BSTEventSink<ShowingPerkVaultBoyState>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingPerkVaultBoyStatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkShowingPerkVaultBoyStatePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTEventSink_ShowingPerkVaultBoyState

// @f4 0x140a79290
namespace ns_BSTOptional_HUDPerkVaultBoyData_ClearValue {
class NiAVObject {
public:
    uint8_t pad0[0x18];
    uint8_t unk18;
};

void BSFixedString_dtor(NiAVObject* object);

void BSTOptional_HUDPerkVaultBoyData_ClearValue(NiAVObject* apArg1)
{
    if (apArg1->unk18 != 0) {
        BSFixedString_dtor(apArg1);
        apArg1->unk18 = 0;
    }
}
}   // namespace ns_BSTOptional_HUDPerkVaultBoyData_ClearValue

// @f4 0x140a792b0
namespace ns_BSTValueEventSource_ShowingPerkVaultBoyState_ClearValue {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. A BSTValueEventSource<Event> seen as its fields: a 0x1-byte held value, its flag at
// +0x9 and the lock at +0xc.
struct ValueSourceFieldsF9LC {
    void* vtable;            // 00
    char value[0x1];        // 08
    bool present;            // 9
    char pada[0x2];     // a
    BSSpinLock lock;         // c
};

void BSTValueEventSource_ShowingPerkVaultBoyState_BroadcastEvent(ValueSourceFieldsF9LC* source) throw();  // sends the (now empty) value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, forgets the held value and tells the sinks.
void BSTValueEventSource_ShowingPerkVaultBoyState_ClearValue(ValueSourceFieldsF9LC* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->present = false;
    }
    BSTValueEventSource_ShowingPerkVaultBoyState_BroadcastEvent(source);
}
}   // namespace ns_BSTValueEventSource_ShowingPerkVaultBoyState_ClearValue

// @f4 0x140a79580
namespace ns_BSTOptional_HUDPerkVaultBoyData_DestructValue {
// An object with a byte flag at +0x18.  src: reasoned name
struct Object {
    char unknown000[0x18];
    uint8_t flag;

    void BSTOptional_HUDPerkVaultBoyData_DestructValue();
};

void BSFixedString_dtor(Object* object);

// Runs the shared step, then sets the flag to 0.
void Object::BSTOptional_HUDPerkVaultBoyData_DestructValue()
{
    BSFixedString_dtor(this);
    flag = 0;
}
}   // namespace ns_BSTOptional_HUDPerkVaultBoyData_DestructValue

// @f4 0x140a795c0
namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDPerkVaultBoySwfDisplayEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDPerkVaultBoySwfDisplayEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent

// @f4 0x140a795f0
namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_ShowingPerkVaultBoyState {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventShowingPerkVaultBoyState {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingPerkVaultBoyState();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventShowingPerkVaultBoyState* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingPerkVaultBoyState;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventShowingPerkVaultBoyStateSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventShowingPerkVaultBoyStateSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingPerkVaultBoyState) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingPerkVaultBoyState->~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingPerkVaultBoyState();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingPerkVaultBoyState = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_ShowingPerkVaultBoyState

// @f4 0x140a79620
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_HUDPerkVaultBoySwfDisplayEvent {
// BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDPerkVaultBoySwfDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDPerkVaultBoySwfDisplayEvent();
};

extern BSTGlobalEvent_EventSourceHUDPerkVaultBoySwfDisplayEvent* BSTSingletonSDMBase_pinstanceS_EventSource_HUDPerkVaultBoySwfDisplayEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceHUDPerkVaultBoySwfDisplayEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDPerkVaultBoySwfDisplayEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDPerkVaultBoySwfDisplayEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDPerkVaultBoySwfDisplayEvent->~BSTGlobalEvent_EventSourceHUDPerkVaultBoySwfDisplayEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDPerkVaultBoySwfDisplayEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_HUDPerkVaultBoySwfDisplayEvent

// @f4 0x140a79650
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_ShowingPerkVaultBoyState {
// BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceShowingPerkVaultBoyState {
public:
    virtual ~BSTGlobalEvent_EventSourceShowingPerkVaultBoyState();
};

extern BSTGlobalEvent_EventSourceShowingPerkVaultBoyState* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingPerkVaultBoyState_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceShowingPerkVaultBoyStateSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceShowingPerkVaultBoyStateSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingPerkVaultBoyState_global) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingPerkVaultBoyState_global->~BSTGlobalEvent_EventSourceShowingPerkVaultBoyState();
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingPerkVaultBoyState_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_ShowingPerkVaultBoyState

// @f4 0x140a79680
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDPerkVaultBoySwfDisplayEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDPerkVaultBoySwfDisplayEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent

// @f4 0x140a796b0
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_ShowingPerkVaultBoyState {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventShowingPerkVaultBoyState {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingPerkVaultBoyState();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventShowingPerkVaultBoyState* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingPerkVaultBoyState;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventShowingPerkVaultBoyStateSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventShowingPerkVaultBoyStateSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingPerkVaultBoyState) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingPerkVaultBoyState->~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingPerkVaultBoyState();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingPerkVaultBoyState = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_ShowingPerkVaultBoyState

// @f4 0x140a796e0
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_HUDPerkVaultBoySwfDisplayEvent {
// BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDPerkVaultBoySwfDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDPerkVaultBoySwfDisplayEvent();
};

extern BSTGlobalEvent_EventSourceHUDPerkVaultBoySwfDisplayEvent* BSTSingletonSDMBase_pinstanceS_EventSource_HUDPerkVaultBoySwfDisplayEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>>>>
struct BSTGlobalEvent_EventSourceHUDPerkVaultBoySwfDisplayEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDPerkVaultBoySwfDisplayEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDPerkVaultBoySwfDisplayEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDPerkVaultBoySwfDisplayEvent->~BSTGlobalEvent_EventSourceHUDPerkVaultBoySwfDisplayEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDPerkVaultBoySwfDisplayEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_HUDPerkVaultBoySwfDisplayEvent

// @f4 0x140a79710
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_ShowingPerkVaultBoyState {
// BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceShowingPerkVaultBoyState {
public:
    virtual ~BSTGlobalEvent_EventSourceShowingPerkVaultBoyState();
};

extern BSTGlobalEvent_EventSourceShowingPerkVaultBoyState* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingPerkVaultBoyState_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>>>>
struct BSTGlobalEvent_EventSourceShowingPerkVaultBoyStateSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceShowingPerkVaultBoyStateSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingPerkVaultBoyState_global) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingPerkVaultBoyState_global->~BSTGlobalEvent_EventSourceShowingPerkVaultBoyState();
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingPerkVaultBoyState_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_ShowingPerkVaultBoyState

// @f4 0x140a79740
namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent {
struct BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent

// @f4 0x140a79770
namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_ShowingPerkVaultBoyState {
struct BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyState;  // BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyStatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyStatePtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyState*));
}
}   // namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_ShowingPerkVaultBoyState

// @f4 0x140a797a0
namespace ns_BSTArray_MoveItems_BSTEventSink_HUDPerkVaultBoySwfDisplayEvent {
struct BSTEventSinkHUDPerkVaultBoySwfDisplayEvent;  // BSTEventSink<HUDPerkVaultBoySwfDisplayEvent>

// BSTArray<BSTEventSink<HUDPerkVaultBoySwfDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDPerkVaultBoySwfDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkHUDPerkVaultBoySwfDisplayEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkHUDPerkVaultBoySwfDisplayEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSTEventSink_HUDPerkVaultBoySwfDisplayEvent

// @f4 0x140a797d0
namespace ns_BSTArray_MoveItems_BSTEventSink_ShowingPerkVaultBoyState {
struct BSTEventSinkShowingPerkVaultBoyState;  // BSTEventSink<ShowingPerkVaultBoyState>

// BSTArray<BSTEventSink<ShowingPerkVaultBoyState>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingPerkVaultBoyStatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkShowingPerkVaultBoyStatePtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkShowingPerkVaultBoyState*));
}
}   // namespace ns_BSTArray_MoveItems_BSTEventSink_ShowingPerkVaultBoyState

// @f4 0x140a79800
namespace ns_BSTEventSource_Notify_HUDPerkVaultBoySwfDisplayEvent {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_HUDPerkVaultBoySwfDisplayEvent(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_Notify_HUDPerkVaultBoySwfDisplayEvent(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_Notify_HUDPerkVaultBoySwfDisplayEvent

// @f4 0x140a79b00
namespace ns_BSTEventSource_ShowingPerkVaultBoyState_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_ShowingPerkVaultBoyState_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_ShowingPerkVaultBoyState_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_ShowingPerkVaultBoyState_Notify

// @f4 0x140a79e20
namespace ns_BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent_OnEventReceived {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An optional event value whose first member is a BSFixedString, flag at +0x18.
struct OptionalStringValue18 {
    char value[0x18];  // 00
    bool present;      // 18
    char pad19[7];     // 19
};

// src: reasoned name. A value-event sink holding such a value, seen as its fields.
struct StringValueSinkFields {
    void* vtable;                 // 00
    OptionalStringValue18 value;  // 08
    bool changed;                 // 28
    char pad29[7];                // 29
    BSSpinLock lock;              // 30
};

void BSTOptional_HUDPerkVaultBoyData_SetValue(OptionalStringValue18* value, const OptionalStringValue18* other) throw();  // assigns a held value
void BSFixedString_dtor(void* string) throw();  // BSFixedString's destructor (releases the handle)

// src: reasoned name (one instance of the BSTValueEventSink<Event> template; which event is not recorded where it
// can be read). Under the lock, takes the value sent (or forgets the held one when the event has none) and marks
// it changed.
void BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent_OnEventReceived(StringValueSinkFields* sink, const OptionalStringValue18* event)
{
    BSAutoSpinLock locker(&sink->lock);
    OptionalStringValue18* held = &sink->value;
    if (event != held) {
        if (event->present) {
            BSTOptional_HUDPerkVaultBoyData_SetValue(held, event);
        } else if (held->present) {
            BSFixedString_dtor(held->value);
            held->present = false;
        }
    }
    sink->changed = true;
}
}   // namespace ns_BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent_OnEventReceived

// @f4 0x140a79eb0
namespace ns_BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent_ProcessEvent {
void BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent_OnEventReceived();

int BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent_ProcessEvent()
{
    BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent_OnEventReceived();
    return 0;
}
}   // namespace ns_BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent_ProcessEvent

// @f4 0x140a79ec0
namespace ns_BSTValueEventSource_ShowingPerkVaultBoyState_ProcessEvent {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: reasoned name. An optional value of an event: the value and whether there is one; destroying or resetting
// it clears the flag.
template <class Event>
struct OptionalSourceValue {
    ~OptionalSourceValue() { Reset(); }
    void Reset()
    {
        if (present) {
            present = false;
        }
    }

    Event value;   // 00
    bool present;  // 01
};

// src: RTTI (BSTValueRequestEvent<Event>): a request for the current value of an event.
template <class Event>
class BSTValueRequestEvent {
public:
    void* requester;  // 00
};

// src: RTTI (BSTValueEventSource<Event>, a BSTEventSink<BSTValueRequestEvent<Event>>): holds the current value of
// an event under a lock and answers requests for it (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event>> {
public:
    ~BSTValueEventSource();
    uint32_t ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event>>* source);

    OptionalSourceValue<Event> value;  // 08
    char pad0A[2];                     // 0A
    BSSpinLock lock;                   // 0C
};

// src: RTTI (ShowingPerkVaultBoyState): the event; its value is one byte.
class ShowingPerkVaultBoyState {
public:
    uint8_t value;
};

// src: RTTI (BSTValueEvent<Event>): a value event, carrying the value or saying there is none.
template <class Event>
class BSTValueEvent {
public:
    BSTValueEvent() : present(false) {}
    explicit BSTValueEvent(const Event& value) : value(value), present(true) {}

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. The sink that asked for the value, seen through its first two virtual slots (it is a
// BSTEventSink<BSTValueEvent<Event>>); the game keeps no unwind state across the call.
template <class Event>
class ValueEventReceiver {
public:
    virtual ~ValueEventReceiver();
    virtual uint32_t ProcessEvent(const BSTValueEvent<Event>& event, void* source) throw();

    // Hands the value to the sink that asked (no unwind state is kept across the call).
    static uint32_t Send(ValueEventReceiver* requester, const BSTValueEvent<Event>& event, void* source) throw()
    {
        return requester->ProcessEvent(event, source);
    }
};

// src: RTTI (slot 1 of BSTValueEventSource<ShowingPerkVaultBoyState>'s vtable, its ProcessEvent for value requests, written out as a
// free function). Under the lock, sends the current value (or "none") straight to the sink that asked; returns
// 0 (continue).
uint32_t BSTValueEventSource_ShowingPerkVaultBoyState_ProcessEvent(BSTValueEventSource<ShowingPerkVaultBoyState>* source, const BSTValueRequestEvent<ShowingPerkVaultBoyState>* request)
{
    BSAutoSpinLock locker(&source->lock);
    ValueEventReceiver<ShowingPerkVaultBoyState>* requester = static_cast<ValueEventReceiver<ShowingPerkVaultBoyState>*>(request->requester);
    if (source->value.present) {
        ValueEventReceiver<ShowingPerkVaultBoyState>::Send(requester, BSTValueEvent<ShowingPerkVaultBoyState>(source->value.value), 0);
    } else {
        ValueEventReceiver<ShowingPerkVaultBoyState>::Send(requester, BSTValueEvent<ShowingPerkVaultBoyState>(), 0);
    }
    return 0;
}
}   // namespace ns_BSTValueEventSource_ShowingPerkVaultBoyState_ProcessEvent

// @f4 0x140a79f60
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_HUDPerkVaultBoySwfDisplayEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

template <class T0>
class BSTValueRequestEvent;
class HUDPerkVaultBoySwfDisplayEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent > >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent > >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_HUDPerkVaultBoySwfDisplayEvent

// @f4 0x140a79fa0
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_ShowingPerkVaultBoyState {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

template <class T0>
class BSTValueRequestEvent;
class ShowingPerkVaultBoyState;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState > >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingPerkVaultBoyState;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState > >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingPerkVaultBoyState) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingPerkVaultBoyState->~EventSource();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingPerkVaultBoyState = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_ShowingPerkVaultBoyState

// @f4 0x140a79fe0
namespace ns_BSTGlobalEvent_EventSource_HUDPerkVaultBoySwfDisplayEvent_ProcessEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class HUDPerkVaultBoySwfDisplayEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent >* BSTSingletonSDMBase_pinstanceS_EventSource_HUDPerkVaultBoySwfDisplayEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDPerkVaultBoySwfDisplayEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDPerkVaultBoySwfDisplayEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDPerkVaultBoySwfDisplayEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDPerkVaultBoySwfDisplayEvent_ProcessEvent

// @f4 0x140a7a020
namespace ns_BSTGlobalEvent_EventSource_ShowingPerkVaultBoyState_ProcessEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class ShowingPerkVaultBoyState;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState >* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingPerkVaultBoyState;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingPerkVaultBoyState) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingPerkVaultBoyState->~EventSource();
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingPerkVaultBoyState = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ShowingPerkVaultBoyState_ProcessEvent

// @f4 0x140a7a240
namespace ns_BSTEventSource_RegisterSink_ShowingPerkVaultBoyState {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink_ShowingPerkVaultBoyState(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_RegisterSink_ShowingPerkVaultBoyState

// @f4 0x140a7a3f0
namespace ns_BSTEventSource_HUDPerkVaultBoySwfDisplayEvent_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_HUDPerkVaultBoySwfDisplayEvent_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_HUDPerkVaultBoySwfDisplayEvent_RegisterSink

// @f4 0x140a7a5a0
namespace ns_BSTArray_RemoveFast_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent {
void BSTArray_RemoveFast_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent

// @f4 0x140a7a600
namespace ns_BSTArray_RemoveFast_BSTValueRequestEvent_ShowingPerkVaultBoyState {
void BSTArray_RemoveFast_BSTValueRequestEvent_ShowingPerkVaultBoyState(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_BSTValueRequestEvent_ShowingPerkVaultBoyState

// @f4 0x140a7a660
namespace ns_BSTArray_RemoveFast_BSTEventSink_HUDPerkVaultBoySwfDisplayEvent {
void BSTArray_RemoveFast_BSTEventSink_HUDPerkVaultBoySwfDisplayEvent(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_BSTEventSink_HUDPerkVaultBoySwfDisplayEvent

// @f4 0x140a7a6c0
namespace ns_BSTArray_RemoveFast_BSTEventSink_ShowingPerkVaultBoyState {
void BSTArray_RemoveFast_BSTEventSink_ShowingPerkVaultBoyState(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_BSTEventSink_ShowingPerkVaultBoyState

// @f4 0x140a7a720
namespace ns_BSTOptional_HUDPerkVaultBoyData_SetValue {
// src: modding community (BSFixedString: one pooled string handle).
struct PooledFixedString {
    void* handle;  // 00
};

void BSFixedString_ctor_2(PooledFixedString* string, const PooledFixedString* other);  // BSFixedString's copy constructor
void BSFixedString_operator_assign(PooledFixedString* string, const PooledFixedString* other);  // BSFixedString's assignment

// src: reasoned name. The value kept by the optional, as its members are copied.
struct SetValue_s0_88_110_111_112 {
    PooledFixedString field00;  // 00
    uint64_t field08;  // 08
    uint8_t field10;  // 10
    uint8_t field11;  // 11
    uint8_t field12;  // 12
    char unk13[0x5];
};

// Constructs the value in place from the other one, member by member.
inline void ConstructCopy(SetValue_s0_88_110_111_112* self, const SetValue_s0_88_110_111_112* other)
{
    BSFixedString_ctor_2(&self->field00, &other->field00);
    self->field08 = other->field08;
    self->field10 = other->field10;
    self->field11 = other->field11;
    self->field12 = other->field12;
}

// src: reasoned name. An optional value with its flag at +0x18.
struct Optional_SetValue_s0_88_110_111_112 {
    SetValue_s0_88_110_111_112 value;  // 00
    bool present;  // 18
};

// src: reasoned name (one instance of an optional template, written out). Assigns the value member by member when
// one is held; otherwise constructs it member by member and marks it held.
void BSTOptional_HUDPerkVaultBoyData_SetValue(Optional_SetValue_s0_88_110_111_112* optional, const SetValue_s0_88_110_111_112* value)
{
    if (optional->present) {
        BSFixedString_operator_assign(&optional->value.field00, &value->field00);
        optional->value.field08 = value->field08;
        optional->value.field10 = value->field10;
        optional->value.field11 = value->field11;
        optional->value.field12 = value->field12;
    } else {
        ConstructCopy(&optional->value, value);
        optional->present = true;
    }
}
}   // namespace ns_BSTOptional_HUDPerkVaultBoyData_SetValue

// @f4 0x140a7a7a0
namespace ns_BSTValueEventSource_ShowingPerkVaultBoyState_SetValue {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. BSTValueEventSource<Event> for a one-byte event, seen as its fields: the held value, its
// flag and the lock guarding them.
struct ValueSourceFields1 {
    void* vtable;      // 00
    uint8_t value;     // 08
    bool present;      // 09
    char pad0A[2];     // 0A
    BSSpinLock lock;   // 0C
};

void BSTValueEventSource_ShowingPerkVaultBoyState_BroadcastEvent(ValueSourceFields1* source) throw();  // sends the new value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, stores the value (marking it held) and sends it to the sinks.
void BSTValueEventSource_ShowingPerkVaultBoyState_SetValue(ValueSourceFields1* source, const uint8_t* value)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->value = *value;
    } else {
        source->value = *value;
        source->present = true;
    }
    BSTValueEventSource_ShowingPerkVaultBoyState_BroadcastEvent(source);
}
}   // namespace ns_BSTValueEventSource_ShowingPerkVaultBoyState_SetValue

// @f4 0x140a7a840
namespace ns_BSTEventSource_UnregisterSink_ShowingPerkVaultBoyState {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTValueRequestEvent_ShowingPerkVaultBoyState(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_BSTValueRequestEvent_ShowingPerkVaultBoyState(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_UnregisterSink_ShowingPerkVaultBoyState

// @f4 0x140a7a9e0
namespace ns_BSTEventSource_HUDPerkVaultBoySwfDisplayEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTEventSink_HUDPerkVaultBoySwfDisplayEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_BSTEventSink_HUDPerkVaultBoySwfDisplayEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_HUDPerkVaultBoySwfDisplayEvent_UnregisterSink

// @f4 0x142a804b0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_HUDPerkVaultBoy {
extern unsigned char EmptyIdentifierSC_HUDPerkVaultBoy[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_HUDPerkVaultBoy()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_HUDPerkVaultBoy, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_HUDPerkVaultBoy

// @f4 0x142bca780
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDPerkVaultBoy {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDPerkVaultBoy
