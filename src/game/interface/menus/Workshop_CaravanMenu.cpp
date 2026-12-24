// Functions of game/interface/menus/Workshop_CaravanMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <cstdint>
#include <new>
#include <string.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"

// @f4 0x140c00a10
namespace ns_lambda_3917b636_operator_call_Workshop_CaravanMenu {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_operator_call_Workshop_CaravanMenu(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3917b636_operator_call_Workshop_CaravanMenu

// @f4 0x140c00a60
namespace ns_lambda_4b841932_operator_call_Workshop_CaravanMenu {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_Workshop_CaravanMenu(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_4b841932_operator_call_Workshop_CaravanMenu

// @f4 0x140c00c60
namespace ns_Workshop_CaravanMenu_dtor {
extern "C" void* Workshop_CaravanMenu_vftable;
extern "C" void* Workshop_CaravanMenu_vftable_2;
extern "C" void* HUDMode_QWorkshopCaravanMode();
extern "C" void SendHUDMessage_PopHudMode(void* self);
extern "C" void nsWS_Caravan_MessageData_dtor(void* self);
extern "C" void GameMenuBase_dtor(void* self);

extern "C" void Workshop_CaravanMenu_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &Workshop_CaravanMenu_vftable;
    *reinterpret_cast<void**>(p + 0x10) = &Workshop_CaravanMenu_vftable_2;
    void* obj = HUDMode_QWorkshopCaravanMode();
    SendHUDMessage_PopHudMode(obj);
    nsWS_Caravan_MessageData_dtor(p + 0xE0);
    GameMenuBase_dtor(p);
}
}   // namespace ns_Workshop_CaravanMenu_dtor

// @f4 0x140c00f20
namespace ns_Workshop_CaravanMenu_MapCodeObjectFunctions {
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(void*, const char*, int);

void Workshop_CaravanMenu_MapCodeObjectFunctions(void* apArg1)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "populateCaravanList", 0);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "onLocationConfirm", 1);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "closeMenu", 2);
}
}   // namespace ns_Workshop_CaravanMenu_MapCodeObjectFunctions

// @f4 0x140c02020
namespace ns_lambda_378a8eb0_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_378a8eb0_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_378a8eb0_operator_call

// @f4 0x140c02040
namespace ns_lambda_378a8eb0_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_378a8eb0_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, sink);
    return true;
}
}   // namespace ns_lambda_378a8eb0_helper_func_cdecl

// @f4 0x140c02090
namespace ns_lambda_b3e6f338_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b3e6f338_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_b3e6f338_operator_call

// @f4 0x140c020e0
namespace ns_lambda_b3e6f338_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b3e6f338_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_b3e6f338_helper_func_cdecl

// @f4 0x140c02140
namespace ns_lambda_60e3b341_operator_call {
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
bool lambda_60e3b341_operator_call(void* context, Entry** item)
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
}   // namespace ns_lambda_60e3b341_operator_call

// @f4 0x140c02190
namespace ns_lambda_60e3b341_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_60e3b341_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_60e3b341_helper_func_cdecl

// @f4 0x140c02c10
namespace ns_BSScript_Internal_BindCObject_BGSLocation_Workshop_CaravanMenu {
struct Ref {
    virtual ~Ref() {}
    volatile long refCount;
    uint32_t unk0c;
    uint64_t val;

    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }
};

struct A1_140c02c10 {
    uint64_t unk00;
    Ref* ref;
};

struct A3_140c02c10 {
    virtual void V0() {}
    virtual bool V1(uint32_t, void*) { return false; }
    virtual void V2() {}
    virtual void V3() {}
    virtual void V4() {}
    virtual void V5() {}
    virtual void* V6() { return 0; }
    virtual void* V7(uint32_t, void*) { return 0; }
};

struct A4_140c02c10 {
    virtual void V0() {}
    virtual void V1() {}
    virtual void V2() {}
    virtual void V3() {}
    virtual void V4() {}
    virtual void V5() {}
    virtual void V6() {}
    virtual void V7() {}
    virtual void V8() {}
    virtual void V9() {}
    virtual void V10() {}
    virtual void V11() {}
    virtual bool V12(void*, uint32_t*) { return false; }
    virtual void V13() {}
    virtual void V14() {}
    virtual void V15() {}
    virtual void V16() {}
    virtual void V17() {}
    virtual void V18() {}
    virtual void V19() {}
    virtual void V20() {}
    virtual void V21() {}
    virtual void V22() {}
    virtual void V23() {}
    virtual void V24() {}
    virtual void V25() {}
    virtual void V26() {}
    virtual void V27() {}
    virtual void V28() {}
    virtual void V29() {}
    virtual void V30() {}
    virtual void V31() {}
    virtual void V32() {}
    virtual void V33() {}
    virtual void V34() {}
    virtual void V35() {}
    virtual void V36() {}
    virtual void V37() {}
    virtual void V38() {}
    virtual void V39() {}
    virtual void V40() {}
    virtual void V41() {}
    virtual void V42() {}
    virtual void V43() {}
    virtual void V44() {}
    virtual void V45() {}
    virtual void V46() {}
    virtual void V47() {}
    virtual void V48() {}
    virtual void V49() {}
    virtual void V50() {}
    virtual void V51() {}
    virtual void V52() {}
    virtual void* V53() { return 0; }
};

extern void BSScript_ObjectBindPolicy_BindObject(void* obj, A1_140c02c10** a1, void* p);

void BSScript_Internal_BindCObject_BGSLocation_Workshop_CaravanMenu(A1_140c02c10** a1, void* a2, A3_140c02c10* a3, A4_140c02c10* a4) {
    Ref* sp = 0;
    uint32_t tmp = 0;
    if ((*a1)->ref) {
        sp = (*a1)->ref;
        _InterlockedIncrement(&sp->refCount);
    }
    if (a4->V12(&sp->val, &tmp)) {
        void* p = a3->V7(0x6b, a2);
        if (a3->V1(tmp, p) || p == a3->V6()) {
            BSScript_ObjectBindPolicy_BindObject(a4->V53(), a1, p);
        }
    }
    if (sp) {
        sp->DecRef();
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_BGSLocation_Workshop_CaravanMenu

// @f4 0x140c02d00
namespace ns_lambda_2a8c18b8_operator_call {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_2a8c18b8_operator_call(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* value2 = *reinterpret_cast<char**>(value1);
    char* value3 = *reinterpret_cast<char**>((value2 + 0x50));
    uint8_t result4 = (*reinterpret_cast<uint8_t (***)(char*, char*, uint32_t)>((value2 + 0x50)))[1]((value2 + 0x50), arg1, 0);
    if (result4 != 0) {
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x8));
        *reinterpret_cast<uint8_t*>(value5) = 1;
    }
    char* value7 = *reinterpret_cast<char**>((arg0 + 0x8));
    uint8_t value8 = *reinterpret_cast<uint8_t*>(value7);
    bool value9 = value8 == 0;
    return value9;
}
}   // namespace ns_lambda_2a8c18b8_operator_call

// @f4 0x140c02d60
namespace ns_lambda_e850dae1_operator_call {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_e850dae1_operator_call(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* value2 = *reinterpret_cast<char**>(value1);
    char* value3 = *reinterpret_cast<char**>((value2 + 0x50));
    uint8_t result4 = (*reinterpret_cast<uint8_t (***)(char*, char*, uint32_t)>((value2 + 0x50)))[1]((value2 + 0x50), arg1, 0);
    if (result4 != 0) {
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x8));
        *reinterpret_cast<uint8_t*>(value5) = 1;
    }
    char* value7 = *reinterpret_cast<char**>((arg0 + 0x8));
    uint8_t value8 = *reinterpret_cast<uint8_t*>(value7);
    bool value9 = value8 == 0;
    return value9;
}
}   // namespace ns_lambda_e850dae1_operator_call

// @f4 0x140c02fa0
namespace ns_lambda_e7c2bb6b_operator_call {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_e7c2bb6b_operator_call(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* value2 = *reinterpret_cast<char**>(value1);
    char* value3 = *reinterpret_cast<char**>((value2 + 0x50));
    uint8_t result4 = (*reinterpret_cast<uint8_t (***)(char*, char*, uint32_t)>((value2 + 0x50)))[1]((value2 + 0x50), arg1, 0);
    if (result4 != 0) {
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x8));
        *reinterpret_cast<uint8_t*>(value5) = 1;
    }
    char* value7 = *reinterpret_cast<char**>((arg0 + 0x8));
    uint8_t value8 = *reinterpret_cast<uint8_t*>(value7);
    bool value9 = value8 == 0;
    return value9;
}
}   // namespace ns_lambda_e7c2bb6b_operator_call

// @f4 0x140c04000
namespace ns_BSScript_Variable_QNoneValue {
extern uint64_t BSScript_Variable_QNoneValue_noneVar;
extern uint64_t noneVar_uiValue;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern const char atexit_BSScript_Variable_QNoneValue_noneVar;

void atexit_atonexit(const char* name);

uint64_t* BSScript_Variable_QNoneValue()
{
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar = 0;
        *(uint32_t*)&BSScript_Variable_QNoneValue_noneVar = 0;
        noneVar_uiValue = 0;
        atexit_atonexit(&atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return &BSScript_Variable_QNoneValue_noneVar;
}
}   // namespace ns_BSScript_Variable_QNoneValue

// @f4 0x140c04050
namespace ns_BSScript_TypeTraits_BGSLocation_QTypeInfo_Workshop_CaravanMenu {
extern "C" uint64_t* BSScript_TypeInfo_ctor_BSScriptTypeInfo(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_BGSLocation_QTypeInfo_Workshop_CaravanMenu(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[0x48 / 8](obj, 0x6b, &p)) {
        src = BSScript_TypeInfo_ctor_BSScriptTypeInfo(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace ns_BSScript_TypeTraits_BGSLocation_QTypeInfo_Workshop_CaravanMenu

// @f4 0x142a8e5a0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Workshop_CaravanMenu {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Workshop_CaravanMenu();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Workshop_CaravanMenu() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Workshop_CaravanMenu);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Workshop_CaravanMenu

// @f4 0x142a8e5d0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Workshop_CaravanMenu {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Workshop_CaravanMenu()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Workshop_CaravanMenu

// @f4 0x142a8e5e0
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_Workshop_CaravanMenu {
struct Matrix34
{
    float entry[3][4];
};

extern Matrix34 Scaleform_Render_Matrix3x4_float_Identity;

// Sets Scaleform_Render_Matrix3x4_float_Identity to the identity rotation.
void init_Scaleform_Render_Matrix3x4_float_Identity_Workshop_CaravanMenu()
{
    for (int row = 0; row < 3; ++row)
        for (int column = 0; column < 4; ++column)
            Scaleform_Render_Matrix3x4_float_Identity.entry[row][column] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_Workshop_CaravanMenu

// @f4 0x142a8e630
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Workshop_CaravanMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_Workshop_CaravanMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_Workshop_CaravanMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_Workshop_CaravanMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Workshop_CaravanMenu

// @f4 0x142a8e640
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Workshop_CaravanMenu_2 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_Workshop_CaravanMenu_2();

void init_BSResource_StreamerTraits_MaxKeyValue_Workshop_CaravanMenu_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_Workshop_CaravanMenu_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Workshop_CaravanMenu_2

// @f4 0x142a8e650
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Workshop_CaravanMenu_3 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_Workshop_CaravanMenu_3();

void init_BSResource_StreamerTraits_MaxKeyValue_Workshop_CaravanMenu_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_Workshop_CaravanMenu_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Workshop_CaravanMenu_3

// @f4 0x142a8e660
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Workshop_CaravanMenu_4 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_Workshop_CaravanMenu_4();

void init_BSResource_StreamerTraits_MaxKeyValue_Workshop_CaravanMenu_4()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_Workshop_CaravanMenu_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Workshop_CaravanMenu_4

// @f4 0x142a8e670
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Workshop_CaravanMenu_5 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_Workshop_CaravanMenu_5();

void init_BSResource_StreamerTraits_MaxKeyValue_Workshop_CaravanMenu_5()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_Workshop_CaravanMenu_5);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Workshop_CaravanMenu_5

// @f4 0x142a8e680
namespace ns_init_DEG_15_Workshop_CaravanMenu {
extern float DEG_1_Workshop_CaravanMenu;
extern float DEG_15_Workshop_CaravanMenu;

// Derives one global setting from another at startup.
void init_DEG_15_Workshop_CaravanMenu()
{
    DEG_15_Workshop_CaravanMenu = DEG_1_Workshop_CaravanMenu * 15.0f;
}
}   // namespace ns_init_DEG_15_Workshop_CaravanMenu

// @f4 0x142a8e6a0
namespace ns_init_DEG_1_Workshop_CaravanMenu {
extern float DEG_TO_RAD_Workshop_CaravanMenu;
extern float DEG_1_Workshop_CaravanMenu;

void init_DEG_1_Workshop_CaravanMenu()
{
    DEG_1_Workshop_CaravanMenu = DEG_TO_RAD_Workshop_CaravanMenu;
}
}   // namespace ns_init_DEG_1_Workshop_CaravanMenu

// @f4 0x142a8e6c0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_Workshop_CaravanMenu {
extern unsigned char EmptyIdentifierSC_Workshop_CaravanMenu[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_Workshop_CaravanMenu()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_Workshop_CaravanMenu, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_Workshop_CaravanMenu

// @f4 0x142a8e6d0
namespace ns_init_bhkConvert_fBS2HkScaleSC_Workshop_CaravanMenu {
extern float fHk2BSScaleSC_Workshop_CaravanMenu;
extern float fBS2HkScaleSC_Workshop_CaravanMenu;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_Workshop_CaravanMenu()
{
    fBS2HkScaleSC_Workshop_CaravanMenu = 1.0f / fHk2BSScaleSC_Workshop_CaravanMenu;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_Workshop_CaravanMenu

// @f4 0x142a8e6f0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_Workshop_CaravanMenu {
extern float DEG_15_Workshop_CaravanMenu;
extern float fMaxAngleToConsiderForwardC_Workshop_CaravanMenu;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_Workshop_CaravanMenu()
{
    fMaxAngleToConsiderForwardC_Workshop_CaravanMenu = DEG_15_Workshop_CaravanMenu;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_Workshop_CaravanMenu

// @f4 0x142a8e710
namespace ns_init_Movement_Constants_fSmallAngleS_Workshop_CaravanMenu {
extern float DEG_1_Workshop_CaravanMenu;
extern float fSmallAngleS_Workshop_CaravanMenu;

void init_Movement_Constants_fSmallAngleS_Workshop_CaravanMenu()
{
    fSmallAngleS_Workshop_CaravanMenu = DEG_1_Workshop_CaravanMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_Workshop_CaravanMenu

// @f4 0x142a8e730
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_Workshop_CaravanMenu {
extern float DEG_1_Workshop_CaravanMenu;
extern float fSmallAngleSpeedS_Workshop_CaravanMenu;

void init_Movement_Constants_fSmallAngleSpeedS_Workshop_CaravanMenu()
{
    fSmallAngleSpeedS_Workshop_CaravanMenu = DEG_1_Workshop_CaravanMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_Workshop_CaravanMenu

// @f4 0x142a8e750
namespace ns_init_g_Workshop_CaravanMenuFactory {
struct MenuRegistry;
struct MenuRegistryStorage;
struct CaravanMenu;

extern MenuRegistry* BSTSingletonSDMBase_pinstanceS_26;
extern MenuRegistryStorage BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;

MenuRegistry* UI_ctor(MenuRegistryStorage* storage);
CaravanMenu* TMenuFactory_CreateMenu_Workshop_CaravanMenu();
void UI_RegisterMenu(MenuRegistry* registry, const char* name, CaravanMenu* (*create)(), void* context);

void init_g_Workshop_CaravanMenuFactory()
{
    MenuRegistry* registry = BSTSingletonSDMBase_pinstanceS_26;
    if (!registry)
        BSTSingletonSDMBase_pinstanceS_26 = registry = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);

    return UI_RegisterMenu(registry, "Workshop_CaravanMenu", TMenuFactory_CreateMenu_Workshop_CaravanMenu, 0);
}
}   // namespace ns_init_g_Workshop_CaravanMenuFactory

// @f4 0x142a8e790
namespace ns_init_BSScript_Constants_sBaseObjectNameC_Workshop_CaravanMenu {
struct BSFixedString;
extern BSFixedString sBaseObjectNameC_Workshop_CaravanMenu;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BSScript_Constants_sBaseObjectNameC_Workshop_CaravanMenu();
int atexit_atonexit(void (*function)());

// Builds the global "ScriptObject" string and schedules its release.  src: STRING "ScriptObject"
int init_BSScript_Constants_sBaseObjectNameC_Workshop_CaravanMenu()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_Workshop_CaravanMenu, "ScriptObject");
    return atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_Workshop_CaravanMenu);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_Workshop_CaravanMenu

// @f4 0x142a8e7c0
namespace ns_init_BSScript_Constants_sEmptyStateNameC_Workshop_CaravanMenu {
extern unsigned char string_2[];
extern unsigned char sEmptyStateNameC_Workshop_CaravanMenu[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_Workshop_CaravanMenu();

void init_BSScript_Constants_sEmptyStateNameC_Workshop_CaravanMenu()
{
    BSFixedString_ctor_char(sEmptyStateNameC_Workshop_CaravanMenu, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_Workshop_CaravanMenu);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_Workshop_CaravanMenu

// @f4 0x142a8e7f0
namespace ns_init_BSScript_Constants_sSelfVarNameC_Workshop_CaravanMenu {
struct BSFixedString;
extern BSFixedString sSelfVarNameC_Workshop_CaravanMenu;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BSScript_Constants_sSelfVarNameC_Workshop_CaravanMenu();
int atexit_atonexit(void (*function)());

// Builds the global "self" string and schedules its release.  src: STRING "self"
int init_BSScript_Constants_sSelfVarNameC_Workshop_CaravanMenu()
{
    BSFixedString_ctor_char(&sSelfVarNameC_Workshop_CaravanMenu, "self");
    return atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_Workshop_CaravanMenu);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_Workshop_CaravanMenu

// @f4 0x142a8e820
namespace ns_init_BSScript_Constants_sStateVarNameC_Workshop_CaravanMenu {
struct BSFixedString;
extern BSFixedString sStateVarNameC_Workshop_CaravanMenu;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BSScript_Constants_sStateVarNameC_Workshop_CaravanMenu();
int atexit_atonexit(void (*function)());

// Builds the global "::State" string and schedules its release.  src: STRING "::State"
int init_BSScript_Constants_sStateVarNameC_Workshop_CaravanMenu()
{
    BSFixedString_ctor_char(&sStateVarNameC_Workshop_CaravanMenu, "::State");
    return atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_Workshop_CaravanMenu);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_Workshop_CaravanMenu

// @f4 0x142a8e850
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_Workshop_CaravanMenu {
extern unsigned char string_2[];
extern unsigned char sUngroupedPropertyGroupNameC_Workshop_CaravanMenu[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_Workshop_CaravanMenu();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_Workshop_CaravanMenu()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_Workshop_CaravanMenu, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_Workshop_CaravanMenu);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_Workshop_CaravanMenu

// @f4 0x142a8e880
namespace ns_init_bhkConvert_vBS2HkScaleSC_Workshop_CaravanMenu {
extern float fBS2HkScaleSC_Workshop_CaravanMenu;
extern float vBS2HkScaleSC_Workshop_CaravanMenu;
extern float vBS2HkScaleSC_m128_f32_1_Workshop_CaravanMenu;
extern float vBS2HkScaleSC_m128_f32_2_Workshop_CaravanMenu;

void init_bhkConvert_vBS2HkScaleSC_Workshop_CaravanMenu()
{
    const float value = fBS2HkScaleSC_Workshop_CaravanMenu;
    vBS2HkScaleSC_Workshop_CaravanMenu = value;
    vBS2HkScaleSC_m128_f32_1_Workshop_CaravanMenu = value;
    vBS2HkScaleSC_m128_f32_2_Workshop_CaravanMenu = value;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_Workshop_CaravanMenu

// @f4 0x142a8e8b0
namespace ns_init_bhkConvert_vHk2BSScaleSC_Workshop_CaravanMenu {
extern float fHk2BSScaleSC_Workshop_CaravanMenu;
extern float vHk2BSScaleSC_Workshop_CaravanMenu;
extern float vHk2BSScaleSC_m128_f32_1_Workshop_CaravanMenu;
extern float vHk2BSScaleSC_m128_f32_2_Workshop_CaravanMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_Workshop_CaravanMenu()
{
    vHk2BSScaleSC_Workshop_CaravanMenu = fHk2BSScaleSC_Workshop_CaravanMenu;
    vHk2BSScaleSC_m128_f32_1_Workshop_CaravanMenu = fHk2BSScaleSC_Workshop_CaravanMenu;
    vHk2BSScaleSC_m128_f32_2_Workshop_CaravanMenu = fHk2BSScaleSC_Workshop_CaravanMenu;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_Workshop_CaravanMenu

// @f4 0x142bd2310
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Workshop_CaravanMenu {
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
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Workshop_CaravanMenu()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Workshop_CaravanMenu

// @f4 0x142bd2370
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Workshop_CaravanMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_Workshop_CaravanMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Workshop_CaravanMenu

// @f4 0x142bd2380
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Workshop_CaravanMenu_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_Workshop_CaravanMenu_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Workshop_CaravanMenu_2

// @f4 0x142bd2390
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Workshop_CaravanMenu_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_Workshop_CaravanMenu_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Workshop_CaravanMenu_3

// @f4 0x142bd23a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Workshop_CaravanMenu_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_Workshop_CaravanMenu_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Workshop_CaravanMenu_4

// @f4 0x142bd23b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Workshop_CaravanMenu_5 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_Workshop_CaravanMenu_5()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Workshop_CaravanMenu_5

// @f4 0x142bd23c0
namespace ns_atexit_BSScript_Variable_QNoneValue_noneVar {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSScript_Variable_QNoneValue_noneVar;
void BSScript_Variable_Cleanup(void *object);

void atexit_BSScript_Variable_QNoneValue_noneVar() { BSScript_Variable_Cleanup(&BSScript_Variable_QNoneValue_noneVar); }
}   // namespace ns_atexit_BSScript_Variable_QNoneValue_noneVar

// @f4 0x142bd23d0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_Workshop_CaravanMenu {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_Workshop_CaravanMenu;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_Workshop_CaravanMenu() { BSFixedString_dtor(&sBaseObjectNameC_Workshop_CaravanMenu); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_Workshop_CaravanMenu

// @f4 0x142bd23e0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_Workshop_CaravanMenu {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_Workshop_CaravanMenu;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_Workshop_CaravanMenu() { BSFixedString_dtor(&sEmptyStateNameC_Workshop_CaravanMenu); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_Workshop_CaravanMenu

// @f4 0x142bd23f0
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_Workshop_CaravanMenu {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_Workshop_CaravanMenu;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_Workshop_CaravanMenu() { BSFixedString_dtor(&sSelfVarNameC_Workshop_CaravanMenu); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_Workshop_CaravanMenu

// @f4 0x142bd2400
namespace ns_atexit_BSScript_Constants_sStateVarNameC_Workshop_CaravanMenu {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_Workshop_CaravanMenu;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_Workshop_CaravanMenu() { BSFixedString_dtor(&sStateVarNameC_Workshop_CaravanMenu); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_Workshop_CaravanMenu

// @f4 0x142bd2410
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_Workshop_CaravanMenu {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_Workshop_CaravanMenu;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_Workshop_CaravanMenu() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_Workshop_CaravanMenu); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_Workshop_CaravanMenu
