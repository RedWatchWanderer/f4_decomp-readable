// Functions of game/interface/menus/PlayBinkMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include "TESForm.h"

// @f4 0x140ba13b0
namespace ns_PlayBinkMenu_dtor {
void GameMenuBase_dtor(char*);
void BSFixedString_dtor(char*);
extern char BSTEventSink_BinkMovieStoppedPlayingEvent_vftable[];
extern char PlayBinkMenu_vftable_SWFToCodeFunctionHandler[];
extern char PlayBinkMenu_vftable_BSInputEventUser[];
extern char PlayBinkMenu_vftable[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void PlayBinkMenu_dtor(char* arg0)
{
    *reinterpret_cast<char**>(((arg0 + 0xF8) - 0xF8)) = PlayBinkMenu_vftable_SWFToCodeFunctionHandler;
    *reinterpret_cast<char**>(((arg0 + 0xF8) - 0xE8)) = PlayBinkMenu_vftable_BSInputEventUser;
    *reinterpret_cast<char**>(((arg0 + 0xF8) - 0x18)) = PlayBinkMenu_vftable;
    BSFixedString_dtor((arg0 + 0xF8));
    *reinterpret_cast<char**>((arg0 + 0xE0)) = BSTEventSink_BinkMovieStoppedPlayingEvent_vftable;
    GameMenuBase_dtor(arg0);
}
}   // namespace ns_PlayBinkMenu_dtor

// @f4 0x140ba1780
namespace ns_PlayBinkMenu_ShouldHandleEvent {
// src: modding community (BSFixedString: one pooled string pointer, compared by pointer)
struct BinkControlName {
    const char* data;
};

// src: reasoned layout: the object at +0x18 of the UI singleton, its count at +0x30
struct BinkMenuStack {
    uint8_t unk00[0x30];
    uint32_t count;  // 30

    bool HasEntries() const
    {
        return count != 0;
    }
};

// src: reasoned layout from this function (a UI singleton)
struct BinkUIView {
    void* unk00;
    void* unk08;
    void* unk10;
    BinkMenuStack* stack;  // 18
    uint8_t unk20[0x21];
    bool unk41;            // 41

    bool HasMenus() const
    {
        return stack ? stack->HasEntries() : false;
    }
};

extern BinkUIView* pMoviePlayer;

// src: modding community (InputEvent: its event type at +0x10; slot 2 gives the user-event name)
class BinkInputEvent {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual const BinkControlName* GetUserEvent();  // slot 2

    void* unk08;
    int eventType;  // 10
};

const BinkControlName* UserEvents_QYButton();  // the control name the menu waits for

// src: RTTI (.?AVPlayBinkMenu@@, its BSInputEventUser part); fields from this function
struct PlayBinkMenuInputView {
    void* vtable;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    uint64_t unkE0;  // E0
    void* unkE8;
    uint32_t flagsF0;  // F0
};

// src: modding community (BSInputEventUser::ShouldHandleEvent, slot 1) and RTTI (PlayBinkMenu). Takes button
// (type 0) and type-3 events while the UI's stack has entries and the menu's flag is set; when the menu has a count
// at +0xE0 only the event whose name is the wanted control.
bool ShouldHandleEvent(PlayBinkMenuInputView* menu, BinkInputEvent* event)
{
    BinkUIView* ui = pMoviePlayer;
    if (ui->HasMenus() && !ui->unk41 && (menu->flagsF0 & 1)) {
        if (event->eventType == 0 || event->eventType == 3) {
            const BinkControlName* name = event->GetUserEvent();
            if (menu->unkE0 > 0 && name->data != UserEvents_QYButton()->data) {
                return false;
            }
            return true;
        }
    }
    return false;
}
}   // namespace ns_PlayBinkMenu_ShouldHandleEvent

// @f4 0x140ba18d0
namespace ns_PlayBinkMenu_ProcessEvent {
uint64_t InterfaceStrings_QPlayBinkMenu();
uint64_t UIMessageQueue_AddMessage(uint64_t, uint64_t, uint32_t);
uint64_t SendUIMessage_SetImmediateWhiteFullFade();

extern uint64_t BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

uint32_t PlayBinkMenu_ProcessEvent(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x20);
    if ((static_cast<uint8_t>((value1 >> 4)) & 1) == 0) {
        const uint64_t value2 = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
        const uint64_t callResult1 = InterfaceStrings_QPlayBinkMenu();
        const uint64_t callResult2 = UIMessageQueue_AddMessage(value2, callResult1, 3);
        return 0;
    }
    const uint64_t callResult1 = SendUIMessage_SetImmediateWhiteFullFade();
    const uint64_t value3 = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    const uint64_t callResult2 = InterfaceStrings_QPlayBinkMenu();
    UIMessageQueue_AddMessage(value3, callResult2, 3);
    return 0;
}
}   // namespace ns_PlayBinkMenu_ProcessEvent

// @f4 0x140ba1920
namespace ns_GetSuffixForLanguage {
extern unsigned char BSSysInfoSystemUtility_LanguageStringsA[];
void BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(void*, void*);
void BSStringT_char_260_FixedLengthMemoryManagementPol_Set(void*, const char*, int) throw();
__forceinline void Help_1(void* apArg2, int apArg1)
{
    auto t1 = (void**)BSSysInfoSystemUtility_LanguageStringsA;
    BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(apArg2, ((((t1))))[(__int64)apArg1]);
}

__forceinline void Help_2(void*& apArg2, int& apArg1)
{
    Help_1(apArg2, apArg1);
}

static __forceinline bool Cond_1(int apArg1)
{
    return ((unsigned int)(apArg1 - 1)) > 4;
}

static __forceinline void Help_3(void* apArg2)
{
    BSStringT_char_260_FixedLengthMemoryManagementPol_Set(apArg2, "_", 0);
}

__forceinline bool Cond_2(int apArg1)
{
    return Cond_1(apArg1);
}

__forceinline void Help_4(void*& apArg2, int& apArg1)
{
    Help_3(apArg2);
    Help_2(apArg2, apArg1);
}

static __forceinline void Help_5(void* apArg2, int apArg1, bool& ret_p2)
{
    ret_p2 = true;
    Help_4(apArg2, apArg1);
}

bool GetSuffixForLanguage(int apArg1, void* apArg2)
{
    bool ret_p2;
    if (Cond_2(apArg1))
    {
        Help_5(apArg2, apArg1, ret_p2); goto exit_p2;
    }
    ret_p2 = false;
    exit_p2:
    return ret_p2;
}
}   // namespace ns_GetSuffixForLanguage

// @f4 0x140ba1980
namespace ns_nsPlayBinkMenu_GetInitDataFromMessage {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* nsPlayBinkMenu_GetInitDataFromMessage(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* result2 = (*reinterpret_cast<char* (***)(char*)>(arg0))[1](arg0);
    return (result2 + 0x18);
}
}   // namespace ns_nsPlayBinkMenu_GetInitDataFromMessage

// @f4 0x140ba19b0
namespace ns_PlayBinkMenu_lambda_fb5c2ee6_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool PlayBinkMenu_lambda_fb5c2ee6_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_PlayBinkMenu_lambda_fb5c2ee6_operator_call

// @f4 0x140ba1a30
namespace ns_PlayBinkMenu_lambda_b85ec746_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool PlayBinkMenu_lambda_b85ec746_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_PlayBinkMenu_lambda_b85ec746_operator_call

// @f4 0x140ba1ac0
namespace ns_PlayBinkMenu_lambda_23a33e4c_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PlayBinkMenu_lambda_23a33e4c_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_PlayBinkMenu_lambda_23a33e4c_operator_call

// @f4 0x140ba1b10
namespace ns_PlayBinkMenu_lambda_23a33e4c_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PlayBinkMenu_lambda_23a33e4c_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_PlayBinkMenu_lambda_23a33e4c_helper_func_cdecl

// @f4 0x140ba1b90
namespace ns_PlayBinkMenu_lambda_c3dba1ed_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PlayBinkMenu_lambda_c3dba1ed_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_PlayBinkMenu_lambda_c3dba1ed_operator_call

// @f4 0x140ba1bb0
namespace ns_PlayBinkMenu_lambda_c3dba1ed_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool PlayBinkMenu_lambda_c3dba1ed_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, sink);
    return true;
}
}   // namespace ns_PlayBinkMenu_lambda_c3dba1ed_helper_func_cdecl

// @f4 0x140ba1d60
namespace ns_Find_BinkMovieStoppedPlayingEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BinkMovieStoppedPlayingEvent_ArrayEqualFunctor(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BinkMovieStoppedPlayingEvent_ArrayEqualFunctor

// @f4 0x140ba1db0
namespace ns_Find_BSTEventSink_BinkMovieStoppedPlayingEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_BinkMovieStoppedPlayingEvent(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BinkMovieStoppedPlayingEvent

// @f4 0x140ba1e00
namespace ns_BSTSingletonSDM_InitSDM_BinkMovieStoppedPlayingEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BinkMovieStoppedPlayingEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_BinkMovieStoppedPlayingEvent;
void* BSTGlobalEvent_EventSource_BinkMovieStoppedPlayingEvent_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_BinkMovieStoppedPlayingEvent(void* apArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BinkMovieStoppedPlayingEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BinkMovieStoppedPlayingEvent = BSTGlobalEvent_EventSource_BinkMovieStoppedPlayingEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BinkMovieStoppedPlayingEvent, apArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BinkMovieStoppedPlayingEvent

// @f4 0x140ba1e30
namespace ns_BSTSingletonSDMBase_InitSDM_BinkMovieStoppedPlayingEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BinkMovieStoppedPlayingEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_BinkMovieStoppedPlayingEvent;
void* BSTGlobalEvent_EventSource_BinkMovieStoppedPlayingEvent_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_BinkMovieStoppedPlayingEvent(void* apArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BinkMovieStoppedPlayingEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BinkMovieStoppedPlayingEvent = BSTGlobalEvent_EventSource_BinkMovieStoppedPlayingEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BinkMovieStoppedPlayingEvent, apArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BinkMovieStoppedPlayingEvent

// @f4 0x140ba1e60
namespace ns_IsInArray_BinkMovieStoppedPlayingEvent_ArrayEqualFunctor {
struct BSTEventSinkBinkMovieStoppedPlayingEvent;  // BSTEventSink<BinkMovieStoppedPlayingEvent>

// BSTArray<BSTEventSink<BinkMovieStoppedPlayingEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBinkMovieStoppedPlayingEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BinkMovieStoppedPlayingEvent>*, BSTEventSink<BinkMovieStoppedPlayingEvent>*>: tells whether two items are the same.
struct BSTEventSinkBinkMovieStoppedPlayingEventEqualFunctor {
    bool operator()(const BSTEventSinkBinkMovieStoppedPlayingEvent* a, const BSTEventSinkBinkMovieStoppedPlayingEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBinkMovieStoppedPlayingEventPtrArray& array, BSTEventSinkBinkMovieStoppedPlayingEvent*& key, BSTEventSinkBinkMovieStoppedPlayingEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBinkMovieStoppedPlayingEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BinkMovieStoppedPlayingEvent_ArrayEqualFunctor

// @f4 0x140ba1ec0
namespace ns_IsInArray_BSTEventSink_BinkMovieStoppedPlayingEvent {
struct BSTEventSinkBinkMovieStoppedPlayingEvent;  // BSTEventSink<BinkMovieStoppedPlayingEvent>

// BSTArray<BSTEventSink<BinkMovieStoppedPlayingEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBinkMovieStoppedPlayingEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBinkMovieStoppedPlayingEventPtrArray& array, BSTEventSinkBinkMovieStoppedPlayingEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBinkMovieStoppedPlayingEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BinkMovieStoppedPlayingEvent

// @f4 0x140ba1f20
namespace ns_BSTGlobalEvent_RegisterSink_BinkMovieStoppedPlayingEvent {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_BinkMovieStoppedPlayingEvent;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BinkMovieStoppedPlayingEvent[];
Manager* BSTGlobalEvent_EventSource_BinkMovieStoppedPlayingEvent_ctor(void* storage, void* source);
void BSTEventSource_BinkMovieStoppedPlayingEvent_RegisterSink(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_RegisterSink_BinkMovieStoppedPlayingEvent(void* item)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_BinkMovieStoppedPlayingEvent;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_BinkMovieStoppedPlayingEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BinkMovieStoppedPlayingEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_BinkMovieStoppedPlayingEvent = manager;
    }
    BSTEventSource_BinkMovieStoppedPlayingEvent_RegisterSink(manager->items, item);
}
}   // namespace ns_BSTGlobalEvent_RegisterSink_BinkMovieStoppedPlayingEvent

// @f4 0x140ba1fb0
namespace ns_BSTArray_ctor_BinkMovieStoppedPlayingEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BinkMovieStoppedPlayingEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BinkMovieStoppedPlayingEvent

// @f4 0x140ba1fe0
namespace ns_BSTEventSource_BinkMovieStoppedPlayingEvent_ctor {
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
struct LockedLists140BA1FE0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140BA1FE0();
};

// Starts unlocked with empty lists.
LockedLists140BA1FE0::LockedLists140BA1FE0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BinkMovieStoppedPlayingEvent_ctor

// @f4 0x140ba2170
namespace ns_TMenuFactory_PlayBinkMenu_g_pPlayBinkMenuNameA_ctor {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern UIPool BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_PlayBinkMenu_g_pPlayBinkMenuNameA_CreateMenu(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the PlayBinkMenu creator with the UI, creating the UI on first use.  src: STRING "PlayBinkMenu"
Registration* TMenuFactory_PlayBinkMenu_g_pPlayBinkMenuNameA_ctor(Registration* registration, Argument* argument)
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "PlayBinkMenu", TMenuFactory_PlayBinkMenu_g_pPlayBinkMenuNameA_CreateMenu, argument);
    return registration;
}
}   // namespace ns_TMenuFactory_PlayBinkMenu_g_pPlayBinkMenuNameA_ctor

// @f4 0x140ba2200
namespace ns_nsPlayBinkMenu_InitData_ctor {
void BSFixedString_ctor_2(void*, void*);

void* nsPlayBinkMenu_InitData_ctor(void* apArg1, void* apArg2)
{
    BSFixedString_ctor_2(apArg1, apArg2);
    int32_t value = *(int32_t*)((uint8_t*)apArg2 + 8);
    *(int32_t*)((uint8_t*)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace ns_nsPlayBinkMenu_InitData_ctor

// @f4 0x140ba2230
namespace ns_nsPlayBinkMenu_InitDataMessage_ctor {
// src: RTTI (nsPlayBinkMenu::InitDataMessage : IUIMessageData). Constructor from the menu's init data: the message
// base part (UIMessage_ctor), then the movie name and the play flags.

// src: symbol map (BSFixedString copy constructor is bound)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& rhs) throw();

    const char* data;
};

class IUIMessageData;
void UIMessage_ctor(IUIMessageData* data) throw();   // IUIMessageData::IUIMessageData

// src: RTTI (IUIMessageData)
class __declspec(novtable) IUIMessageData
{
public:
    IUIMessageData() { UIMessage_ctor(this); }
    virtual ~IUIMessageData() throw();

    char unk08[0x18 - 0x08];
};

namespace nsPlayBinkMenu {

struct InitData
{
    BSFixedString movieName;   // 00
    uint32_t flags;            // 08
};

// src: RTTI (nsPlayBinkMenu::InitDataMessage)
class InitDataMessage : public IUIMessageData
{
public:
    InitDataMessage(const InitData& data);
    virtual ~InitDataMessage() throw();

    InitData data;    // 18
};

InitDataMessage::InitDataMessage(const InitData& initData) : data(initData)
{
}

}   // nsPlayBinkMenu
}   // namespace ns_nsPlayBinkMenu_InitDataMessage_ctor

// @f4 0x140ba2280
namespace ns_BSTArray_dtor_BinkMovieStoppedPlayingEvent {
struct BSTEventSinkBinkMovieStoppedPlayingEvent;  // BSTEventSink<BinkMovieStoppedPlayingEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BinkMovieStoppedPlayingEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBinkMovieStoppedPlayingEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BinkMovieStoppedPlayingEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBinkMovieStoppedPlayingEventPtrArray::BSTArray_dtor_BinkMovieStoppedPlayingEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BinkMovieStoppedPlayingEvent

// @f4 0x140ba22d0
namespace ns_BSTEventSource_BinkMovieStoppedPlayingEvent_dtor {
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
void BSTEventSource_BinkMovieStoppedPlayingEvent_dtor(Object* object) {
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
}   // namespace ns_BSTEventSource_BinkMovieStoppedPlayingEvent_dtor

// @f4 0x140ba23a0
namespace ns_BSTGlobalEvent_EventSource_BinkMovieStoppedPlayingEvent_dtor {
struct RegisteredObject { const void* dispatch; void* state; unsigned char cleanupMember; };
void BSTEventSource_BinkMovieStoppedPlayingEvent_dtor(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_BinkMovieStoppedPlayingEvent;

void BSTGlobalEvent_EventSource_BinkMovieStoppedPlayingEvent_dtor(RegisteredObject* self)
{
    BSTEventSource_BinkMovieStoppedPlayingEvent_dtor(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BinkMovieStoppedPlayingEvent = nullptr;
}
}   // namespace ns_BSTGlobalEvent_EventSource_BinkMovieStoppedPlayingEvent_dtor

// @f4 0x140ba2400
namespace ns_nsPlayBinkMenu_InitDataMessage_dtor {
// Stand-in for the IUIMessageData base; its vftable symbol comes from the executable's RTTI.  src: RTTI
class IUIMessageData {
public:
    IUIMessageData() {}
    virtual void messageDataMethod();
    unsigned char reserved[0x10];
};

struct MessageHolder {
    IUIMessageData header;
    unsigned char payload[0x8];
};

void BSFixedString_dtor(void* p);
void* UIMessage_dtor(MessageHolder* p);

// Installs the message-data interface on a holder whose payload has just been constructed.
void* nsPlayBinkMenu_InitDataMessage_dtor(MessageHolder* self)
{
    __assume(self != 0);
    BSFixedString_dtor(&self->payload);
    ::new ((void*)self) IUIMessageData();
    return UIMessage_dtor(self);
}
}   // namespace ns_nsPlayBinkMenu_InitDataMessage_dtor

// @f4 0x140ba2490
namespace ns_BSTEventSink_BinkMovieStoppedPlayingEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

struct BinkMovieStoppedPlayingEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UBinkMovieStoppedPlayingEvent@@@@)
template <>
class BSTEventSink<BinkMovieStoppedPlayingEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BinkMovieStoppedPlayingEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BinkMovieStoppedPlayingEvent>* object, unsigned int flags)
{
    object->BSTEventSink<BinkMovieStoppedPlayingEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_BinkMovieStoppedPlayingEvent_scalar_deleting_dtor

// @f4 0x140ba24e0
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_BinkMovieStoppedPlayingEvent {
extern void* BSTSingletonSDMBase_pinstanceS_BinkMovieStoppedPlayingEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_BinkMovieStoppedPlayingEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfBinkMovieStoppedPlayingEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfBinkMovieStoppedPlayingEvent(void* object, uint32_t flags) {
    BSTEventSource_BinkMovieStoppedPlayingEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BinkMovieStoppedPlayingEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_BinkMovieStoppedPlayingEvent

// @f4 0x140ba2550
namespace ns_nsPlayBinkMenu_InitDataMessage_scalar_deleting_dtor {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void UIMessage_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* IUIMessageData_vftable;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

extern "C" void* nsPlayBinkMenu_InitDataMessage_scalar_deleting_dtor(void* self, int flags)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSFixedString_dtor(p + 0x18);
    *reinterpret_cast<void**>(p) = &IUIMessageData_vftable;
    UIMessage_dtor(p);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
    }
    return p;
}
}   // namespace ns_nsPlayBinkMenu_InitDataMessage_scalar_deleting_dtor

// @f4 0x140ba25c0
namespace ns_PlayBinkMenu_scalar_deleting_dtor {
// The primary vtable of PlayBinkMenu.  src: RTTI
extern "C" void* PlayBinkMenu_vftable_SWFToCodeFunctionHandler[];

// The BSInputEventUser base vtable.  src: RTTI
extern "C" void* PlayBinkMenu_vftable_BSInputEventUser[];

// The BinkMovieStoppedPlayingEvent sink vtable.  src: RTTI
extern "C" void* PlayBinkMenu_vftable[];

// The base BSTEventSink vtable restored before the base destructor.  src: RTTI
extern "C" void* BSTEventSink_BinkMovieStoppedPlayingEvent_vftable[];

// The global allocation manager.  src: reasoned name
extern "C" void* Scaleform_Memory_pGlobalHeap;

// Destroys the base PlayBinkMenu part.  src: traced callee
extern "C" void GameMenuBase_dtor(void* self);

// The engine fixed string, only its destructor is needed.  src: RTTI
struct BSFixedString {
    ~BSFixedString();
};

// The menu being destroyed.  src: RTTI
struct PlayBinkMenu {
    void** vtable;          // 0x000
    uint8_t pad08[0x08];    // 0x008
    void** inputVtable;     // 0x010
    uint8_t pad18[0xc8];    // 0x018
    void** sinkVtable;      // 0x0e0
    uint8_t padE8[0x10];    // 0x0e8
    BSFixedString string;   // 0x0f8
};

// The deleter interface of the global manager.  src: reasoned name
struct ManagerVtable {
    uint8_t pad00[0x60];
    void (*release)(void* manager, void* object);  // 0x60
};

// The global manager object.  src: reasoned name
struct Manager {
    ManagerVtable* vtable;  // 0x00
};

// Scalar deleting destructor of PlayBinkMenu.  src: RTTI
PlayBinkMenu* PlayBinkMenu_Destroy(PlayBinkMenu* self, uint32_t flag)
{
    self->vtable = PlayBinkMenu_vftable_SWFToCodeFunctionHandler;
    self->inputVtable = PlayBinkMenu_vftable_BSInputEventUser;
    self->sinkVtable = PlayBinkMenu_vftable;

    self->string.~BSFixedString();

    self->sinkVtable = BSTEventSink_BinkMovieStoppedPlayingEvent_vftable;
    GameMenuBase_dtor(self);

    if ((flag & 1) != 0) {
        Manager* manager = (Manager*)Scaleform_Memory_pGlobalHeap;
        manager->vtable->release(manager, self);
    }

    return self;
}
}   // namespace ns_PlayBinkMenu_scalar_deleting_dtor

// @f4 0x140ba2640
namespace ns_BSTArray_Add_BinkMovieStoppedPlayingEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_BinkMovieStoppedPlayingEvent(PointerArray* array, void* const& item) {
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
}   // namespace ns_BSTArray_Add_BinkMovieStoppedPlayingEvent

// @f4 0x140ba26a0
namespace ns_BSTArray_AddUninitialized_BinkMovieStoppedPlayingEvent {
struct BSTEventSinkBinkMovieStoppedPlayingEvent;  // BSTEventSink<BinkMovieStoppedPlayingEvent>

// BSTArray<BSTEventSink<BinkMovieStoppedPlayingEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBinkMovieStoppedPlayingEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBinkMovieStoppedPlayingEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBinkMovieStoppedPlayingEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BinkMovieStoppedPlayingEvent

// @f4 0x140ba26f0
namespace ns_BSTArray_Clear_BinkMovieStoppedPlayingEvent {
struct BSTEventSinkBinkMovieStoppedPlayingEvent;  // BSTEventSink<BinkMovieStoppedPlayingEvent>

// BSTArray<BSTEventSink<BinkMovieStoppedPlayingEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBinkMovieStoppedPlayingEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBinkMovieStoppedPlayingEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BinkMovieStoppedPlayingEvent

// @f4 0x140ba27d0
namespace ns_BSTSingletonSDM_KillSDM_BinkMovieStoppedPlayingEvent {
// BSTGlobalEvent::EventSource<BinkMovieStoppedPlayingEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBinkMovieStoppedPlayingEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBinkMovieStoppedPlayingEvent();
};

extern BSTGlobalEvent_EventSourceBinkMovieStoppedPlayingEvent* BSTSingletonSDMBase_pinstanceS_BinkMovieStoppedPlayingEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BinkMovieStoppedPlayingEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBinkMovieStoppedPlayingEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBinkMovieStoppedPlayingEventSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BinkMovieStoppedPlayingEvent_global) {
        BSTSingletonSDMBase_pinstanceS_BinkMovieStoppedPlayingEvent_global->~BSTGlobalEvent_EventSourceBinkMovieStoppedPlayingEvent();
        BSTSingletonSDMBase_pinstanceS_BinkMovieStoppedPlayingEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BinkMovieStoppedPlayingEvent

// @f4 0x140ba2800
namespace ns_BSTSingletonSDMBase_KillSDM_BinkMovieStoppedPlayingEvent {
// BSTGlobalEvent::EventSource<BinkMovieStoppedPlayingEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBinkMovieStoppedPlayingEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBinkMovieStoppedPlayingEvent();
};

extern BSTGlobalEvent_EventSourceBinkMovieStoppedPlayingEvent* BSTSingletonSDMBase_pinstanceS_BinkMovieStoppedPlayingEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BinkMovieStoppedPlayingEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BinkMovieStoppedPlayingEvent>>>>
struct BSTGlobalEvent_EventSourceBinkMovieStoppedPlayingEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBinkMovieStoppedPlayingEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BinkMovieStoppedPlayingEvent_global) {
        BSTSingletonSDMBase_pinstanceS_BinkMovieStoppedPlayingEvent_global->~BSTGlobalEvent_EventSourceBinkMovieStoppedPlayingEvent();
        BSTSingletonSDMBase_pinstanceS_BinkMovieStoppedPlayingEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BinkMovieStoppedPlayingEvent

// @f4 0x140ba2830
namespace ns_BSTArray_MoveItems_BinkMovieStoppedPlayingEvent {
struct BSTEventSinkBinkMovieStoppedPlayingEvent;  // BSTEventSink<BinkMovieStoppedPlayingEvent>

// BSTArray<BSTEventSink<BinkMovieStoppedPlayingEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBinkMovieStoppedPlayingEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBinkMovieStoppedPlayingEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBinkMovieStoppedPlayingEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BinkMovieStoppedPlayingEvent

// @f4 0x140ba2860
namespace ns_BSTGlobalEvent_EventSource_BinkMovieStoppedPlayingEvent_ProcessEvent {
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

struct BinkMovieStoppedPlayingEvent;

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

extern BSTGlobalEvent::EventSource<BinkMovieStoppedPlayingEvent >* BSTSingletonSDMBase_pinstanceS_BinkMovieStoppedPlayingEvent_global;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BinkMovieStoppedPlayingEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_BinkMovieStoppedPlayingEvent_global) {
        BSTSingletonSDMBase_pinstanceS_BinkMovieStoppedPlayingEvent_global->~EventSource();
        BSTSingletonSDMBase_pinstanceS_BinkMovieStoppedPlayingEvent_global = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_BinkMovieStoppedPlayingEvent_ProcessEvent

// @f4 0x140ba2900
namespace ns_BSTEventSource_BinkMovieStoppedPlayingEvent_RegisterSink {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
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
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void RegisterSink(BSTEventSink* sink);
};

void BSTEventSource::RegisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingRegisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingRegisters.Push(sink);
        }
    } else {
        if (sinks.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            sinks.Push(sink);
        }
    }

    uint32_t unregIdx = pendingUnregisters.Find(sink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingUnregisters.RemoveFast(unregIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_BinkMovieStoppedPlayingEvent_RegisterSink

// @f4 0x140ba2ab0
namespace ns_BSTArray_RemoveFast_BinkMovieStoppedPlayingEvent {
void BSTArray_RemoveFast_BinkMovieStoppedPlayingEvent(void* storage, uint32_t first, uint32_t count)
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
}   // namespace ns_BSTArray_RemoveFast_BinkMovieStoppedPlayingEvent

// @f4 0x140ba2b10
namespace ns_BSTEventSource_BinkMovieStoppedPlayingEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BinkMovieStoppedPlayingEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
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

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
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
            BSTArray_RemoveFast_BinkMovieStoppedPlayingEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_BinkMovieStoppedPlayingEvent_UnregisterSink

// @f4 0x142a89d10
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PlayBinkMenu {
struct HandleTarget;

struct HandleEntry
{
    uint32_t state;
    HandleTarget* object;
};

const int32_t kHandleCapacity = 0x200000;
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[kHandleCapacity];

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PlayBinkMenu();
int atexit_atonexit(void (*cleanup)());

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PlayBinkMenu()
{
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries;
    int32_t remaining = kHandleCapacity - 1;
    do
    {
        entry->object = 0;
        ++entry;
    }
    while (--remaining >= 0);

    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PlayBinkMenu);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PlayBinkMenu

// @f4 0x142a89d40
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PlayBinkMenu {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PlayBinkMenu()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PlayBinkMenu

// @f4 0x142a89d50
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_PlayBinkMenu {
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_PlayBinkMenu

// @f4 0x142a89da0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PlayBinkMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PlayBinkMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PlayBinkMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PlayBinkMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PlayBinkMenu

// @f4 0x142a89db0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PlayBinkMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PlayBinkMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PlayBinkMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PlayBinkMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PlayBinkMenu

// @f4 0x142a89dc0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_PlayBinkMenu {
struct GlobalObject;

extern GlobalObject EmptyIdentifierSC_PlayBinkMenu;

void SubgraphIdentifier_ctor_uint64(GlobalObject* object, int value);

// Initializes the global object at startup.
void init_SubgraphDataUtils_EmptyIdentifierSC_PlayBinkMenu()
{
    SubgraphIdentifier_ctor_uint64(&EmptyIdentifierSC_PlayBinkMenu, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_PlayBinkMenu

// @f4 0x142a89dd0
namespace ns_init_g_PlayBinkMenuFactory {
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
void* UI_ctor(const char* registry);
uint64_t UI_RegisterMenu(void* manager, const char* name, void* callback, int flags);
void TMenuFactory_PlayBinkMenu_g_pPlayBinkMenuNameA_CreateMenu();

uint64_t init_g_PlayBinkMenuFactory()
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
    {
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    }

    return UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "PlayBinkMenu", (void*)&TMenuFactory_PlayBinkMenu_g_pPlayBinkMenuNameA_CreateMenu, 0);
}
}   // namespace ns_init_g_PlayBinkMenuFactory

// @f4 0x142bcfa50
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PlayBinkMenu {
// Object whose reference count is kept in the low ten bits of a flags word.
struct CountedObject
{
    virtual ~CountedObject();
    virtual void DeleteThis();

    long refCountAndFlags;  // 0x08

    void DecRef()
    {
        if (((_InterlockedExchangeAdd(&refCountAndFlags, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

// One slot of the global table.
struct TableSlot
{
    CountedObject* object;
    uint64_t data;

    ~TableSlot()
    {
        if (object)
            object->DecRef();
    }
};

extern TableSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// Releases the global table's slots at exit, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PlayBinkMenu()
{
    int i = 0x1fffff;
    TableSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --slot;
        slot->~TableSlot();
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PlayBinkMenu

// @f4 0x142bcfab0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PlayBinkMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PlayBinkMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PlayBinkMenu

// @f4 0x142bcfac0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PlayBinkMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PlayBinkMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PlayBinkMenu
