// Functions of game/interface/menus/CreditsMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x14126a380
namespace ns_CreditsMenu_dtor {
uint64_t InterfaceStrings_QMainMenu();
uint64_t BSUIMessageData_SendUIBoolMessage(uint64_t, uint32_t, uint8_t);
uint64_t GameMenuBase_dtor(uint64_t);
class DispatchInterface_5a {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface_44 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char CreditsMenu_vftable_SWFToCodeFunctionHandler[];
extern unsigned char CreditsMenu_vftable_BSInputEventUser[];

uint64_t CreditsMenu_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(CreditsMenu_vftable_SWFToCodeFunctionHandler);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = reinterpret_cast<uintptr_t>(CreditsMenu_vftable_BSInputEventUser);
    const uint64_t callResult1 = InterfaceStrings_QMainMenu();
    BSUIMessageData_SendUIBoolMessage(callResult1, 0, 1);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe8);
    if (value5 == 0) {
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe0);
        if (value6 == 0) {
            return GameMenuBase_dtor(arg1);
        }
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value6);
        const uint64_t callResult3 = reinterpret_cast<DispatchInterface_5a*>(value6)->Invoke(1);
        return GameMenuBase_dtor(arg1);
    }
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface_44*>(value5)->Invoke(1);
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe0);
    if (value8 == 0) {
        return GameMenuBase_dtor(arg1);
    }
    reinterpret_cast<DispatchInterface_5a*>(value8)->Invoke(1);
    return GameMenuBase_dtor(arg1);
}
}   // namespace ns_CreditsMenu_dtor

// @f4 0x14126a3f0
namespace ns_CreditsMenu_ProcessMessage {
struct EventState
{
	uint32_t m_code;  // 00
};

struct EventData
{
	void* unk00;            // 00
	void* unk08;            // 08
	void* unk10;            // 10
	EventState* m_state;    // 18
};

struct InputEvent
{
	virtual ~InputEvent();
	virtual void Unk01();
	virtual EventData* GetData();

	void* unk08;        // 08
	uint32_t m_type;    // 10
};

struct EventHandler;
uint32_t IMenu_ProcessMessage(EventHandler* a_handler, InputEvent* a_event);

struct EventHandler
{
	uint32_t CreditsMenu_ProcessMessage(InputEvent* a_event);
};

// Passes every event on to IMenu_ProcessMessage; for an event of type 5 whose state code is 3 the result is 2, for other
// events of type 5 it is 0, and other events return what IMenu_ProcessMessage returns.
uint32_t EventHandler::CreditsMenu_ProcessMessage(InputEvent* a_event)
{
	uint32_t result = 0;
	if (a_event->m_type != 5) {
		return IMenu_ProcessMessage(this, a_event);
	}
	if (a_event->GetData()->m_state->m_code == 3) {
		result = 2;
	}
	IMenu_ProcessMessage(this, a_event);
	return result;
}
}   // namespace ns_CreditsMenu_ProcessMessage

// @f4 0x14126a460
namespace ns_CreditsMenu_MapCodeObjectFunctions {
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(void*, const char*, int);

void CreditsMenu_MapCodeObjectFunctions(void* apArg1)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "requestCredits", 0);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "getScrollSpeed", 1);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "closeMenu", 2);
}
}   // namespace ns_CreditsMenu_MapCodeObjectFunctions

// @f4 0x14126a4b0
namespace ns_CreditsMenu_Call {
struct ValueHolder
{
    void* handle;
    uint32_t flags;
    uint32_t unk0c;
    double value;
};

struct Object
{
    ValueHolder* holder;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t kind;
};

extern void* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern float fCreditsScrollSpeed_uValue_str;
extern void* sCreditsFile_uValue_str;

void CreditsMenu_SendCreditsText(void* object, void* fallback);
void* InterfaceStrings_QCreditsMenu(void* object, Object* config);
void UIMessageQueue_AddMessage(void* target, void* result, uint32_t value);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* handle, ValueHolder* holder, uint64_t bits);

void CreditsMenu_Call(void* object, Object* config)
{
    switch (config->kind)
    {
    case 0:
        return CreditsMenu_SendCreditsText(object, sCreditsFile_uValue_str);
    case 1:
        {
            ValueHolder* holder = config->holder;
            double unit = fCreditsScrollSpeed_uValue_str;
            if (((uint8_t)(holder->flags >> 6) & 1) != 0)
            {
                Scaleform_GFx_Value_ObjectInterface_ObjectRelease(holder->handle, holder, *(uint64_t*)&holder->value);
                holder->handle = 0;
            }
            holder->value = unit;
            holder->flags = 5;
        }
        return;
    case 2:
        {
            void* target = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
            void* result = InterfaceStrings_QCreditsMenu(object, config);
            UIMessageQueue_AddMessage(target, result, 3);
        }
        return;
    }
}
}   // namespace ns_CreditsMenu_Call

// @f4 0x14126a560
namespace ns_CreditsMenu_SendCreditsText {
struct CreditContext
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
    uint32_t unk28;
    uint32_t unk2c;
    void* unk30;
};

struct ParseState
{
    void* result;
    uint32_t flags;
    uint32_t unk0c;
    char* line;
    uint64_t unk18;
};

struct FileReader
{
    virtual void unk00();
    virtual bool IsReady();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

extern "C" void BSResourceNiBinaryStream_ctor_char(FileReader* reader, void* source, uint32_t arg3, uint32_t arg4, bool arg5);
extern "C" void BSResourceNiBinaryStream_dtor(FileReader* reader);
extern "C" uint32_t BSResourceNiBinaryStream_GetLine(FileReader* reader, char* buffer, uint32_t size, uint32_t delimiter);
struct ValueHolder;
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* handle, ValueHolder* holder, uint64_t bits);
extern "C" void Scaleform_GFx_Value_ObjectInterface_Invoke(void* arg1, void* arg2, uint32_t mode, const char* command, ParseState* state, uint64_t count, bool flag);

static inline FileReader* ReaderPtr(uint64_t* storage)
{
    return reinterpret_cast<FileReader*>(storage);
}

static inline void ReleaseResult(ParseState& state)
{
    uint32_t bits = state.flags;
    bits >>= 6;
    uint8_t owned = static_cast<uint8_t>(bits & 1);
    if (owned)
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(state.result, reinterpret_cast<ValueHolder*>(&state), reinterpret_cast<uint64_t>(state.line));
}

static inline void ReleaseAndClear(ParseState& state)
{
    uint32_t bits = state.flags;
    bits >>= 6;
    uint8_t owned = static_cast<uint8_t>(bits & 1);
    if (owned)
    {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(state.result, reinterpret_cast<ValueHolder*>(&state), reinterpret_cast<uint64_t>(state.line));
        state.result = 0;
    }
}

void CreditsMenu_SendCreditsText(CreditContext* context, void* source)
{
    ParseState state;
    uint64_t readerStorage[6];
    char line[0x104];

    BSResourceNiBinaryStream_ctor_char(ReaderPtr(readerStorage), source, 0, 0, false);

    if (ReaderPtr(readerStorage)->IsReady())
    {
        line[0] = 0;
        memset(line + 1, 0, sizeof(line) - 1);

        state.result = 0;
        state.flags = 0;

        if (BSResourceNiBinaryStream_GetLine(ReaderPtr(readerStorage), line, sizeof(line), 10) != 0)
        {
            do
            {
                ReleaseAndClear(state);

                void* arg1 = context->unk20;
                void* arg2 = context->unk30;
                state.line = line;
                uint32_t raw = context->unk28;
                uint32_t masked = raw & 0x8f;
                state.flags = 6;
                bool flag = (masked == 0xa);
                Scaleform_GFx_Value_ObjectInterface_Invoke(arg1, arg2, 0, "appendCredits", &state, 1, flag);
            } while (BSResourceNiBinaryStream_GetLine(ReaderPtr(readerStorage), line, sizeof(line), 10) != 0);
        }

        ReleaseResult(state);
    }

    BSResourceNiBinaryStream_dtor(ReaderPtr(readerStorage));
}
}   // namespace ns_CreditsMenu_SendCreditsText

// @f4 0x14126a6e0
namespace ns_CreditsMenu_lambda_32b8b680_operator_call {
struct Manager {
    char pad000[0x200];
    char handles[8];  // 200
};
extern Manager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Register (id, object) in the manager's handle table.
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* handles, void* object, uint32_t id);

// Visitor: register each object under the visitor's id; always continue (returns 0 = keep going).
struct LocalVisitor {
    uint32_t id;

    bool CreditsMenu_lambda_32b8b680_operator_call(void* const* object);
};

bool LocalVisitor::CreditsMenu_lambda_32b8b680_operator_call(void* const* object)
{
    if (*object != NULL)
    {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->handles, *object, id);
    }
    return false;
}
}   // namespace ns_CreditsMenu_lambda_32b8b680_operator_call

// @f4 0x14126a760
namespace ns_CreditsMenu_lambda_953bc5b7_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool CreditsMenu_lambda_953bc5b7_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_CreditsMenu_lambda_953bc5b7_operator_call

// @f4 0x14126a7f0
namespace ns_CreditsMenu_lambda_0cb85053_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CreditsMenu_lambda_0cb85053_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_CreditsMenu_lambda_0cb85053_operator_call

// @f4 0x14126a840
namespace ns_CreditsMenu_lambda_0cb85053_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CreditsMenu_lambda_0cb85053_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_CreditsMenu_lambda_0cb85053_helper_func_cdecl

// @f4 0x14126a8c0
namespace ns_CreditsMenu_lambda_9ca78ead_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CreditsMenu_lambda_9ca78ead_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_CreditsMenu_lambda_9ca78ead_operator_call

// @f4 0x14126a8e0
namespace ns_CreditsMenu_lambda_9ca78ead_helper_func_cdecl {
// The engine-wide object the registration is sent to.
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool CreditsMenu_lambda_9ca78ead_helper_func_cdecl(void* item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_CreditsMenu_lambda_9ca78ead_helper_func_cdecl

// @f4 0x14126a910
namespace ns_BSGFxObject_make_unique_ptr_char_17 {
struct Object {
    virtual void* Destroy(unsigned int flags);
};

Object* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* source, void* argument);
void* MemoryManager_Allocate(void* heap, unsigned __int64 size, unsigned int alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Constructs a new object from a source and stores it in a smart-pointer slot, releasing the old one.
void BSGFxObject_make_unique_ptr_char_17(Object** slot, char* source, void* argument)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    Object* created;
    if (memory) {
        if (source)
            source += 8;
        created = BSGFxShaderFXTarget_ctor_Value_char(memory, source, argument);
    } else {
        created = 0;
    }
    void* self = &slot;
    if (slot != self) {
        if (created != *slot) {
            if (*slot)
                (*slot)->Destroy(1);
            *slot = created;
        }
    } else if (created) {
        created->Destroy(1);
    }
}
}   // namespace ns_BSGFxObject_make_unique_ptr_char_17

// @f4 0x14126a9e0
namespace ns_TMenuFactory_CreditsMenu_g_pCreditsMenuNameA_ctor {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer[];
void* UI_ctor(void* initData);
void UI_RegisterMenu(void* manager, const char* name, void* creator, void* userData);
void TMenuFactory_CreditsMenu_g_pCreditsMenuNameA_CreateMenu();
}

// Lazily creates the menu manager, then registers the credits menu with it.
void* TMenuFactory_CreditsMenu_g_pCreditsMenuNameA_ctor(void* self, void* userData)
{
    void* manager = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    if (!manager) {
        manager = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = manager;
    }
    UI_RegisterMenu(manager, "CreditsMenu", (void*)&TMenuFactory_CreditsMenu_g_pCreditsMenuNameA_CreateMenu, userData);
    return self;
}
}   // namespace ns_TMenuFactory_CreditsMenu_g_pCreditsMenuNameA_ctor

// @f4 0x14126aa50
namespace ns_CreditsMenu_scalar_deleting_dtor {
extern "C" void CreditsMenu_dtor(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *CreditsMenu_scalar_deleting_dtor(unsigned int flag);
};

void *ObjectStub::CreditsMenu_scalar_deleting_dtor(unsigned int flag)
{
    CreditsMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_CreditsMenu_scalar_deleting_dtor

// @f4 0x142ac7bd0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CreditsMenu {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CreditsMenu();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CreditsMenu() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CreditsMenu);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CreditsMenu

// @f4 0x142ac7c00
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CreditsMenu {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CreditsMenu()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CreditsMenu

// @f4 0x142ac7c10
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_CreditsMenu {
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
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_CreditsMenu

// @f4 0x142ac7c60
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CreditsMenu {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CreditsMenu();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CreditsMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CreditsMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CreditsMenu

// @f4 0x142ac7c70
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CreditsMenu {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CreditsMenu();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CreditsMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CreditsMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CreditsMenu

// @f4 0x142ac7c80
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CreditsMenu {
extern unsigned char EmptyIdentifierSC_CreditsMenu[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CreditsMenu()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CreditsMenu, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CreditsMenu

// @f4 0x142ac7c90
namespace ns_init_g_CreditsMenuFactory {
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
void* UI_ctor(const char* registry);
uint64_t UI_RegisterMenu(void* manager, const char* name, void* callback, int flags);
void TMenuFactory_CreditsMenu_g_pCreditsMenuNameA_CreateMenu();

uint64_t init_g_CreditsMenuFactory()
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
    {
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    }

    return UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "CreditsMenu", (void*)&TMenuFactory_CreditsMenu_g_pCreditsMenuNameA_CreateMenu, 0);
}
}   // namespace ns_init_g_CreditsMenuFactory

// @f4 0x142bf1080
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CreditsMenu {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CreditsMenu

// @f4 0x142bf10e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CreditsMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CreditsMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CreditsMenu

// @f4 0x142bf10f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CreditsMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CreditsMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CreditsMenu
