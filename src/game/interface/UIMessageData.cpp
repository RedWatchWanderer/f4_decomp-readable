// Functions of game/interface/UIMessageData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <new>

// @f4 0x1412b92a0
namespace ns_UIMessageData_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool UIMessageData_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_UIMessageData_lambda_3917b636_operator_call

// @f4 0x1412b92f0
namespace ns_UIMessageData_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool UIMessageData_lambda_4b841932_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_UIMessageData_lambda_4b841932_operator_call

// @f4 0x1412b9340
namespace ns_ConsoleData_dtor {
// The derived and base virtual tables this destructor installs.
extern const void* const ConsoleData_vftable[];
extern const void* const IUIMessageData_vftable[];

extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, void* block, int mode);

// Returns a block to the shared heap.
static inline void Free(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
}

struct OwnedMember
{
    virtual ~OwnedMember();
};

// A block holding one separately allocated buffer.
struct BufferHolder
{
    void* buffer;
};

struct Message
{
    const void* const* vtable;       // 0x00
    uint8_t unk08[0x18];
    BufferHolder* holder;  // 0x20
    uint64_t unk28;
    OwnedMember* member;   // 0x30

};

void UIMessage_dtor(Message* message);

void ConsoleData_dtor(Message* message)
{
    message->vtable = ConsoleData_vftable;

    BufferHolder* owned = message->holder;
    if (owned)
    {
        void* buf = owned->buffer;
        if (buf)
        {
            Free(buf);
            owned->buffer = 0;
        }
        Free(owned);
    }

    if (message->member)
        delete message->member;

    message->vtable = IUIMessageData_vftable;
    UIMessage_dtor(message);
}
}   // namespace ns_ConsoleData_dtor

// @f4 0x1412b95b0
namespace ns_SendUIMessage_SetImmediateWhiteFullFade {
struct MemoryManager;
struct FaderMessage;
struct FixedString;
struct UIMessageQueue;

struct MessageDispatch
{
    void (*destroy)(FaderMessage* message, uint32_t flags);
};

struct UIMessage
{
    const MessageDispatch* dispatch;
    const char* menuName;
    uint32_t type;
};

struct FaderMessage : UIMessage
{
    struct FadeState
    {
        void* callback;
        uint32_t flags;
        uint32_t fadeId;

        void Clear()
        {
            callback = 0;
            flags = 0;
            fadeId = 0;
        }
    } state;
    float opacity;
    uint8_t fadeMode;
    bool fadeIn;
    bool pause;
    bool hold;
    bool reset;
    bool applyImmediately;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const MessageDispatch FaderData_vftable;
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern __declspec(thread) int32_t etMemContextS;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
UIMessage* UIMessage_ctor(UIMessage* message);
const FixedString* InterfaceStrings_QFaderMenu();
void UIMessageQueue_AddMessage_FaderData(UIMessageQueue* queue, const FixedString* menu, uint32_t operation,
    FaderMessage** message);

inline FaderMessage* InitializeFaderMessage(FaderMessage* message)
{
    UIMessage_ctor(message);
    message->dispatch = &FaderData_vftable;
    message->state.Clear();
    message->opacity = 1.0f;
    message->fadeMode = 6;
    message->fadeIn = true;
    message->pause = true;
    message->hold = false;
    message->reset = false;
    message->applyImmediately = true;
    return message;
}

struct AllocationContextScope
{
    int32_t previous;
    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

void SendUIMessage_SetImmediateWhiteFullFade()
{
    AllocationContextScope context;
    context.Enter(0x42);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    FaderMessage* memory = static_cast<FaderMessage*>(
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(FaderMessage), 0, false));
    FaderMessage* data = memory ? InitializeFaderMessage(memory) : 0;
    data->state.flags |= 2;
    FaderMessage* message = data;
    UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    const FixedString* menu = InterfaceStrings_QFaderMenu();
    UIMessageQueue_AddMessage_FaderData(queue, menu, 1, &message);
    if (message)
        message->dispatch->destroy(message, 1);
    context.Leave();
}
}   // namespace ns_SendUIMessage_SetImmediateWhiteFullFade

// @f4 0x1412b9ca0
namespace ns_DialogueMenuUtils_OpenMenu {
class BSFixedString;

enum UI_MESSAGE_TYPE
{
    UI_MESSAGE_TYPE_UPDATE = 0,
    UI_MESSAGE_TYPE_SHOW = 1
};

namespace InterfaceStrings
{
    const BSFixedString& QWorkshopMenu() throw();
    const BSFixedString& QDialogueMenu() throw();
}

class UI
{
public:
    bool GetMenuOpen(const BSFixedString& name) throw();
};

class UIMessageQueue
{
public:
    void AddMessage(const BSFixedString& menuName, UI_MESSAGE_TYPE type) throw();
};

class WorkshopMenu
{
public:
    static void CloseWorkshop(bool force) throw();
};

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern __declspec(thread) unsigned int etMemContextS;

class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(unsigned int context) throw() : previous(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = previous; }

private:
    unsigned int previous;
};

namespace DialogueMenuUtils
{
// src: PC_PDB_2019 0x1412b9ca0
void OpenMenu()
{
    const ScopedMemoryContext context(0x42);
    UI* ui = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    if (ui->GetMenuOpen(InterfaceStrings::QWorkshopMenu()))
        WorkshopMenu::CloseWorkshop(false);
    UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    queue->AddMessage(InterfaceStrings::QDialogueMenu(), UI_MESSAGE_TYPE_SHOW);
}
}
}   // namespace ns_DialogueMenuUtils_OpenMenu

// @f4 0x1412ba3d0
namespace ns_UIMessageData_lambda_2a1f3e69_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool UIMessageData_lambda_2a1f3e69_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_UIMessageData_lambda_2a1f3e69_operator_call

// @f4 0x1412ba450
namespace ns_UIMessageData_lambda_9bb256e5_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool UIMessageData_lambda_9bb256e5_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_UIMessageData_lambda_9bb256e5_operator_call

// @f4 0x1412ba4d0
namespace ns_UIMessageData_lambda_4617e4ed_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool UIMessageData_lambda_4617e4ed_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_UIMessageData_lambda_4617e4ed_operator_call

// @f4 0x1412ba550
namespace ns_UIMessageData_lambda_b35d5f2f_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool UIMessageData_lambda_b35d5f2f_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_UIMessageData_lambda_b35d5f2f_operator_call

// @f4 0x1412ba5d0
namespace ns_UIMessageData_lambda_0049365a_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* apList, void* apObject, unsigned int auiValue);

bool UIMessageData_lambda_0049365a_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSShaderData(BSTSingletonSDMBase_pinstanceS_BSMaterialDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_UIMessageData_lambda_0049365a_operator_call

// @f4 0x1412ba660
namespace ns_UIMessageData_lambda_0221c6aa_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool UIMessageData_lambda_0221c6aa_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_UIMessageData_lambda_0221c6aa_operator_call

// @f4 0x1412ba6b0
namespace ns_UIMessageData_lambda_0221c6aa_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool UIMessageData_lambda_0221c6aa_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_UIMessageData_lambda_0221c6aa_helper_func_cdecl

// @f4 0x1412ba730
namespace ns_UIMessageData_lambda_b054ebab_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool UIMessageData_lambda_b054ebab_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_UIMessageData_lambda_b054ebab_operator_call

// @f4 0x1412ba750
namespace ns_UIMessageData_lambda_b054ebab_helper_func_cdecl {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

// BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>::Force // src: PDB 1.10.155
void __fastcall BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(unsigned __int64 instance, const void* handle);

// <lambda_b054ebabbe446e1aa9fccf3fc9228e37>::<helper_func_cdecl> // src: PDB 1.10.155
char __fastcall UIMessageData_lambda_b054ebab_helper_func_cdecl(const void* handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return 1;
}
}   // namespace ns_UIMessageData_lambda_b054ebab_helper_func_cdecl

// @f4 0x1412ba780
namespace ns_UIMessageData_lambda_86ef61b1_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool UIMessageData_lambda_86ef61b1_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_UIMessageData_lambda_86ef61b1_operator_call

// @f4 0x1412ba7d0
namespace ns_UIMessageData_lambda_86ef61b1_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool UIMessageData_lambda_86ef61b1_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_UIMessageData_lambda_86ef61b1_helper_func_cdecl

// @f4 0x1412ba830
namespace ns_UIMessageData_lambda_155c5172_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool UIMessageData_lambda_155c5172_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, handle);
    return true;
}
}   // namespace ns_UIMessageData_lambda_155c5172_operator_call

// @f4 0x1412ba850
namespace ns_UIMessageData_lambda_155c5172_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* owner, void* entry);

bool UIMessageData_lambda_155c5172_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, entry);
    return true;
}
}   // namespace ns_UIMessageData_lambda_155c5172_helper_func_cdecl

// @f4 0x1412ba880
namespace ns_UIMessageData_lambda_267a5cbf_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool UIMessageData_lambda_267a5cbf_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, handle);
    return true;
}
}   // namespace ns_UIMessageData_lambda_267a5cbf_operator_call

// @f4 0x1412ba8a0
namespace ns_UIMessageData_lambda_267a5cbf_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* owner, void* entry);

bool UIMessageData_lambda_267a5cbf_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, entry);
    return true;
}
}   // namespace ns_UIMessageData_lambda_267a5cbf_helper_func_cdecl

// @f4 0x1412baec0
namespace ns_UIMessageDataFactory_CreateT_FaderData {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* UIMessageDataFactory_CreateT_FaderData();
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    void* m20; // +0x20
    int m28; // +0x28
    int m2c; // +0x2c
    uint8_t m30;
    uint8_t m30_hi; // +0x30
};

extern int MemoryManager_Instance_uiinitFence;
extern bool FaderData_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
Object2* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* UIMessage_ctor(Object2*);

void* Object::UIMessageDataFactory_CreateT_FaderData()
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Object2* __restrict result2 = (Object2*)(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x38, 0, 0));
    if (result2)
    {
        UIMessage_ctor(result2);
        this->m0 = result2;
        result2->m0 = FaderData_vftable;
        (&result2->m18)[0] = 0;
        result2->m20 = 0;
        result2->m28 = 0x3f800000;
        result2->m2c = 0x10106;
        result2->m30 = 0x0; (&result2->m30_hi)[0] = 0x1;
        return this;
    }
    this->m0 = result2;
    return this;
}
}   // namespace ns_UIMessageDataFactory_CreateT_FaderData

// @f4 0x1412bb000
namespace ns_UIMessageDataFactory_CreateT_InventoryUpdateData {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    int m18; // +0x18
    uint8_t pad1c[0x4];
    void* m20; // +0x20
};

extern int MemoryManager_Instance_uiinitFence;
extern int BSUntypedPointerHandle_21_5_hNull;
extern unsigned char InventoryUpdateData_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
Object2* MemoryManager_Allocate(void*, int, int32_t, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* UIMessage_ctor(Object2*);

void* UIMessageDataFactory_CreateT_InventoryUpdateData(Object* __restrict apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Object2* result2;
    result2 = (Object2*)(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x28, 0, 0));
    if (0 != result2)
    {
        UIMessage_ctor(result2);
        (&apArg1->m0)[0] = result2;
        result2->m0 = InventoryUpdateData_vftable;
        (&result2->m18)[0] = BSUntypedPointerHandle_21_5_hNull;
        result2->m20 = 0;
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace ns_UIMessageDataFactory_CreateT_InventoryUpdateData

// @f4 0x1412bb090
namespace ns_UIMessageDataFactory_CreateT_LoadingMenuData {
struct MemoryManager;
struct FixedString
{
    const char* text;
};
struct UIMessage
{
    const void* vtable;
    FixedString menuName;
    uint32_t type;
};
struct LoadingMenuData
{
    UIMessage message;
    FixedString loadingText;
    uint64_t payload;
    uint64_t payloadState;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* LoadingMenuData_vftable[];
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
UIMessage* UIMessage_ctor(UIMessage* message);
FixedString* BSFixedString_ctor(FixedString* string);

inline LoadingMenuData* InitializeLoadingMenuData(LoadingMenuData* data)
{
    UIMessage_ctor(&data->message);
    data->message.vtable = LoadingMenuData_vftable;
    BSFixedString_ctor(&data->loadingText);
    return data;
}

LoadingMenuData** UIMessageDataFactory_CreateT_LoadingMenuData(LoadingMenuData** result)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    LoadingMenuData* data = static_cast<LoadingMenuData*>(
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(LoadingMenuData), 0, false));
    *result = data ? InitializeLoadingMenuData(data) : 0;
    return result;
}
}   // namespace ns_UIMessageDataFactory_CreateT_LoadingMenuData

// @f4 0x1412bb120
namespace ns_UIMessageDataFactory_CreateT_RefHandleUIData {
struct ConstructedObject;

extern const void* const RefHandleUIData_vftable[];

extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

// src: RTTI
struct RefHandleUIData
{
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    int unk18;
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, int alignment, int flags);
void UIMessage_ctor(ConstructedObject*);

RefHandleUIData** UIMessageDataFactory_CreateT_RefHandleUIData(RefHandleUIData** out)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    RefHandleUIData* data = (RefHandleUIData*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
    if (data)
    {
        UIMessage_ctor((ConstructedObject*)data);
        *out = data;
        data->vtable = RefHandleUIData_vftable;
        data->unk18 = 0;
    }
    else
    {
        *out = 0;
    }

    return out;
}
}   // namespace ns_UIMessageDataFactory_CreateT_RefHandleUIData

// @f4 0x1412bb1b0
namespace ns_UIMessageDataFactory_CreateT_TESFormUIData {
// src: PC_PDB_2019 0x1412bb1b0
extern const char TESFormUIData_vftable;
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

struct TESFormUIData
{
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};
struct ConstructedObject;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, int alignment, int flags);
void UIMessage_ctor(ConstructedObject* data);

TESFormUIData** UIMessageDataFactory_CreateT_TESFormUIData(TESFormUIData** out)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    TESFormUIData* data = (TESFormUIData*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
    if (data)
    {
        UIMessage_ctor((ConstructedObject*)data);
        *out = data;
        data->vtable = (const void* const*)&TESFormUIData_vftable;
    }
    else
    {
        *out = 0;
    }

    return out;
}
}   // namespace ns_UIMessageDataFactory_CreateT_TESFormUIData

// @f4 0x1412bb230
namespace ns_BSTGlobalEvent_Notify_InventoryUpdateEvent {
struct Registry {
    void BSTEventSource_InventoryUpdateEvent_Notify(void* item);
};

struct Holder {
    uint64_t unk00;
    uint64_t unk08;
    Registry registry;
};

struct Settings {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t name;
};

struct HolderTable;
extern HolderTable BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_InventoryUpdateEvent;
extern Settings* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Holder* BSTSingletonSDMBase_pinstanceS_EventSource_InventoryUpdateEvent;

Holder* BSTGlobalEvent_EventSource_InventoryUpdateEvent_ctor(HolderTable* table, uint64_t* name);

// The shared holder, looked up by the settings' name on first use.
inline Holder* GetHolder()
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_InventoryUpdateEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_InventoryUpdateEvent = BSTGlobalEvent_EventSource_InventoryUpdateEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_InventoryUpdateEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->name);
    }
    return BSTSingletonSDMBase_pinstanceS_EventSource_InventoryUpdateEvent;
}

// Passes the item on to the shared holder's registry.
void BSTGlobalEvent_Notify_InventoryUpdateEvent(void* item)
{
    GetHolder()->registry.BSTEventSource_InventoryUpdateEvent_Notify(item);
}
}   // namespace ns_BSTGlobalEvent_Notify_InventoryUpdateEvent

// @f4 0x1412bb4e0
namespace ns_FaderData_ctor {
class UIMessage {
protected:
    UIMessage();

public:
    virtual ~UIMessage();

    BSFixedString menu;
    uint32_t type;
};

class IUIMessageData : public UIMessage {
};

class IFadeDoneCallback;

template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}

    T* pObject;
};

struct FaderData : public IUIMessageData {
    FaderData();

    BSTSmartPointer<IFadeDoneCallback> spCallback;
    uint32_t DataFlags;
    float fMinSeconds;
    float fFadeDurationSecs;
    uint8_t ucFaderDepth;
    bool bFadeOut;
    bool bBlackFade;
    bool bRemainVisible;
    bool bFreezeFrame;
    bool bBlockPlayerInput;
};

// src: PC_PDB_2019 0x1412bb4e0
FaderData::FaderData()
    : DataFlags(0), fMinSeconds(0.0f), fFadeDurationSecs(1.0f), ucFaderDepth(6), bFadeOut(true), bBlackFade(true), bRemainVisible(false), bFreezeFrame(false), bBlockPlayerInput(true)
{
}
}   // namespace ns_FaderData_ctor

// @f4 0x1412bb530
namespace ns_LoadingMenuData_ctor {
struct Member18
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	Member18 k18;
};
void UIMessage_ctor(Object* apThis);
extern void* LoadingMenuData_vftable[];
void BSFixedString_ctor(void* apThis);

Object* LoadingMenuData_ctor(Object* apThis)
{
	UIMessage_ctor(apThis);
	apThis->pVtable = LoadingMenuData_vftable;
	BSFixedString_ctor(&apThis->k18);
	return apThis;
}
}   // namespace ns_LoadingMenuData_ctor

// @f4 0x1412bb560
namespace ns_RefHandleUIData_ctor {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	volatile unsigned int uiValue;
};
extern void* RefHandleUIData_vftable[];
void UIMessage_ctor(Object* apThis);

Object* RefHandleUIData_ctor(Object* apThis)
{
	UIMessage_ctor(apThis);
	apThis->pVtable = RefHandleUIData_vftable;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace ns_RefHandleUIData_ctor

// @f4 0x1412bb590
namespace ns_TESFormUIData_ctor {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void UIMessage_ctor(ConstructedObject* object);

extern const char TESFormUIData_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* TESFormUIData_ctor(ConstructedObject* object)
{
    UIMessage_ctor(object);
    object->vtable = &TESFormUIData_vftable;
    return object;
}
}   // namespace ns_TESFormUIData_ctor

// @f4 0x1412bb680
namespace ns_DialogueMenuUtils_DialogueMessageData_dtor {
struct BSFixedString { void* data; ~BSFixedString(); };
struct PoolState { int state; };
struct MemoryManager { unsigned char pad[0x10]; void Deallocate(void*, bool); };
extern MemoryManager MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, PoolState*);
class IUIMessageData {
public:
    virtual ~IUIMessageData() {}
    char pad[0x18];
};
void UIMessage_dtor(IUIMessageData*);
class NameMessage : public IUIMessageData {
public:
    void* buffer; char pad2[8]; BSFixedString name;
    void DialogueMenuUtils_DialogueMessageData_dtor();
};
void NameMessage::DialogueMenuUtils_DialogueMessageData_dtor() {
    name.~BSFixedString();
    void* p = buffer;
    if (p) {
        if (MemoryManager_Instance_uiinitFence.state != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(p, false);
        buffer = 0;
    }
    this->IUIMessageData::~IUIMessageData();
    UIMessage_dtor(this);
}
}   // namespace ns_DialogueMenuUtils_DialogueMessageData_dtor

// @f4 0x1412bb700
namespace ns_FaderData_dtor {
void UIMessage_dtor(char*);
extern char IUIMessageData_vftable[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FaderData_dtor(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x18));
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>((value1 + 0x8)));
        if (value2 == 0) {
            char* value3 = *reinterpret_cast<char**>(value1);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 1);
        }
    }
    *reinterpret_cast<char**>(arg0) = IUIMessageData_vftable;
    UIMessage_dtor(arg0);
}
}   // namespace ns_FaderData_dtor

// @f4 0x1412bb750
namespace ns_LoadingMenuData_dtor {
extern "C" {
    void BSFixedString_dtor(void* param);
    void UIMessage_dtor(void* param);
}

extern "C" {
    const void* IUIMessageData_vftable[];
}

void LoadingMenuData_dtor(void* param) {
    BSFixedString_dtor((uint8_t*)param + 0x18);
    *(const void**)param = IUIMessageData_vftable;
    UIMessage_dtor(param);
}
}   // namespace ns_LoadingMenuData_dtor

// @f4 0x1412bb910
namespace ns_DialogueMenuUtils_DialogueMessageData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void DialogueMenuUtils_DialogueMessageData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* DialogueMenuUtils_DialogueMessageData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    DialogueMenuUtils_DialogueMessageData_dtor(apArg1, apArg2);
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
}   // namespace ns_DialogueMenuUtils_DialogueMessageData_scalar_deleting_dtor

// @f4 0x1412bb970
namespace ns_FaderData_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    Object2* m18; // +0x18
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char IUIMessageData_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* UIMessage_dtor(void*);

void* FaderData_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->m18 != 0)
    {
        Object2* value = apArg1->m18;
        if (_InterlockedDecrement((long*)&apArg1->m18->m8) == 0)
        {
            value->vf0(1);
        }
    }
    apArg1->m0 = IUIMessageData_vftable;
    UIMessage_dtor(apArg1);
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
}   // namespace ns_FaderData_scalar_deleting_dtor

// @f4 0x1412bb9f0
namespace ns_LoadingMenuData_scalar_deleting_dtor {
class IUIMessageData;
struct BSFixedString;

void BSFixedString_dtor(BSFixedString* str) throw();
void UIMessage_dtor(IUIMessageData* data) throw();
void MemoryManager_UpdateInitState(void* pool, int32_t* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int32_t alignment);

extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];

// Interned engine string handle.  src: modding community
struct BSFixedString {
    const char* data;
    ~BSFixedString() { BSFixedString_dtor(this); }
};

// Payload attached to a UI message.  src: RTTI
class IUIMessageData {
public:
    virtual ~IUIMessageData() { UIMessage_dtor(this); }

    uint64_t type;
    uint64_t unknown10;
};

// UI message data carrying one string.  src: RTTI (BSUIMessageData layout)
class StringUIMessageData : public IUIMessageData {
public:
    BSFixedString text;
};

// Scalar deleting destructor of a UI message data object that carries one string.  src: reasoned name
StringUIMessageData* LoadingMenuData_scalar_deleting_dtor(StringUIMessageData* data, uint32_t flags)
{
    data->StringUIMessageData::~StringUIMessageData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, data, 0);
    }
    return data;
}
}   // namespace ns_LoadingMenuData_scalar_deleting_dtor

// @f4 0x1412bba60
namespace ns_RefHandleUIData_scalar_deleting_dtor {
class IUIMessageData {
public:
    virtual ~IUIMessageData() {}
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void UIMessage_dtor(IUIMessageData*);
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, IUIMessageData*, int);

IUIMessageData* RefHandleUIData_scalar_deleting_dtor(IUIMessageData* self, uint32_t flags)
{
    self->IUIMessageData::IUIMessageData();
    UIMessage_dtor(self);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_RefHandleUIData_scalar_deleting_dtor

// @f4 0x1412bbac0
namespace ns_TESFormUIData_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void UIMessage_dtor(void* object);

// src: RTTI (IUIMessageData, vtable slot 0 is its scalar deleting destructor)
class IUIMessageData
{
public:
	virtual ~IUIMessageData() { UIMessage_dtor(this); }

	void* TESFormUIData_scalar_deleting_dtor(unsigned int flags);
};

void* IUIMessageData::TESFormUIData_scalar_deleting_dtor(unsigned int flags)
{
	this->IUIMessageData::~IUIMessageData();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_TESFormUIData_scalar_deleting_dtor

// @f4 0x1412bbb20
namespace ns_FaderData_Init {
// src: reasoned (a reference-counted object, deleting destructor in slot 0)
struct Object
{
    virtual void DeleteThis(uint32_t free); // slot 0

    volatile long refCount; // 0x08
};

// src: reasoned
struct Settings
{
    void FaderData_Init();

    uint8_t           unk00[0x18];
    Object* object; // 0x18
    void*             unk20;  // 0x20
    float             scale;  // 0x28
    uint8_t           mode;   // 0x2C
    bool              flag2D; // 0x2D
    bool              flag2E; // 0x2E
    bool              flag2F; // 0x2F
    bool              flag30; // 0x30
    bool              flag31; // 0x31
};

// Resets the settings to their defaults and drops the object.
void Settings::FaderData_Init()
{
    Object* old = object;
    if (old)
    {
        object = NULL;
        if (_InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis(1);
    }
    unk20 = NULL;
    scale = 1.0f;
    mode = 6;
    flag2D = true;
    flag2E = true;
    flag2F = false;
    flag30 = false;
    flag31 = true;
}
}   // namespace ns_FaderData_Init

// @f4 0x1412bbb70
namespace ns_BSTEventSource_InventoryUpdateEvent_Notify {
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

    void BSTEventSource_InventoryUpdateEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_InventoryUpdateEvent_Notify(const UnknownEvent* event)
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
}   // namespace ns_BSTEventSource_InventoryUpdateEvent_Notify

// @f4 0x142ad1230
namespace ns_init_DEG_15_UIMessageData {
extern float DEG_1_UIMessageData;
extern float DEG_15_UIMessageData;

// Derives one global setting from another at startup.
void init_DEG_15_UIMessageData()
{
    DEG_15_UIMessageData = DEG_1_UIMessageData * 15.0f;
}
}   // namespace ns_init_DEG_15_UIMessageData

// @f4 0x142ad1250
namespace ns_init_DEG_1_UIMessageData {
extern float DEG_TO_RAD_UIMessageData;
extern float DEG_1_UIMessageData;

void init_DEG_1_UIMessageData()
{
    DEG_1_UIMessageData = DEG_TO_RAD_UIMessageData;
}
}   // namespace ns_init_DEG_1_UIMessageData

// @f4 0x142ad1270
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_UIMessageData {
extern unsigned char EmptyIdentifierSC_UIMessageData[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_UIMessageData()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_UIMessageData, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_UIMessageData

// @f4 0x142ad1280
namespace ns_init_bhkConvert_fBS2HkScaleSC_UIMessageData {
extern float fHk2BSScaleSC_UIMessageData;
extern float fBS2HkScaleSC_UIMessageData;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_UIMessageData()
{
    fBS2HkScaleSC_UIMessageData = 1.0f / fHk2BSScaleSC_UIMessageData;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_UIMessageData

// @f4 0x142ad12a0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_UIMessageData {
extern float DEG_15_UIMessageData;
extern float fMaxAngleToConsiderForwardC_UIMessageData;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_UIMessageData()
{
    fMaxAngleToConsiderForwardC_UIMessageData = DEG_15_UIMessageData;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_UIMessageData

// @f4 0x142ad12c0
namespace ns_init_Movement_Constants_fSmallAngleS_UIMessageData {
extern float DEG_1_UIMessageData;
extern float fSmallAngleS_UIMessageData;

void init_Movement_Constants_fSmallAngleS_UIMessageData()
{
    fSmallAngleS_UIMessageData = DEG_1_UIMessageData;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_UIMessageData

// @f4 0x142ad12e0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_UIMessageData {
extern float DEG_1_UIMessageData;
extern float fSmallAngleSpeedS_UIMessageData;

void init_Movement_Constants_fSmallAngleSpeedS_UIMessageData()
{
    fSmallAngleSpeedS_UIMessageData = DEG_1_UIMessageData;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_UIMessageData

// @f4 0x142ad1300
namespace ns_init_bhkConvert_vBS2HkScaleSC_UIMessageData {
extern float fBS2HkScaleSC_UIMessageData;
extern float vBS2HkScaleSC_UIMessageData;
extern float vBS2HkScaleSC_m128_f32_1_UIMessageData;
extern float vBS2HkScaleSC_m128_f32_2_UIMessageData;

void init_bhkConvert_vBS2HkScaleSC_UIMessageData()
{
	vBS2HkScaleSC_UIMessageData = fBS2HkScaleSC_UIMessageData;
	vBS2HkScaleSC_m128_f32_1_UIMessageData = fBS2HkScaleSC_UIMessageData;
	vBS2HkScaleSC_m128_f32_2_UIMessageData = fBS2HkScaleSC_UIMessageData;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_UIMessageData

// @f4 0x142ad1330
namespace ns_init_bhkConvert_vHk2BSScaleSC_UIMessageData {
extern float fHk2BSScaleSC_UIMessageData;
extern float vHk2BSScaleSC_UIMessageData;
extern float vHk2BSScaleSC_m128_f32_1_UIMessageData;
extern float vHk2BSScaleSC_m128_f32_2_UIMessageData;

void init_bhkConvert_vHk2BSScaleSC_UIMessageData()
{
	vHk2BSScaleSC_UIMessageData = fHk2BSScaleSC_UIMessageData;
	vHk2BSScaleSC_m128_f32_1_UIMessageData = fHk2BSScaleSC_UIMessageData;
	vHk2BSScaleSC_m128_f32_2_UIMessageData = fHk2BSScaleSC_UIMessageData;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_UIMessageData

// @f4 0x142bf67c0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_UIMessageData {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_UIMessageData
