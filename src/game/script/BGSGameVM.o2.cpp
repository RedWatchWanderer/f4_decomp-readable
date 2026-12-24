// Functions of game/script/BGSGameVM in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>

// @f4 0x1413842c0
namespace ns_std_Func_impl_Get_BGSGameVM_2 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameVM_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameVM_2

// @f4 0x1413842d0
namespace ns_std_Func_impl_Move_BGSGameVM {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_121;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate_u_int64_u_int64(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_6d02d13e57cb3dd99fefd56472403b09>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_6d02d13e_Move(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_121;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_BGSGameVM

// @f4 0x141384350
namespace ns_std_Func_impl_Move_BGSGameVM_2 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_122;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate_u_int64_u_int64(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_f3f42e8ea05bba59e9218dd3bb61c98d>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_f3f42e8e_Move(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_122;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_BGSGameVM_2

// @f4 0x1413843d0
namespace ns_std_Func_impl_Target_type_BGSGameVM {
// src: reasoned name

extern unsigned char lambda_6d02d13e_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BGSGameVM()
{
    return lambda_6d02d13e_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameVM

// @f4 0x1413843e0
namespace ns_std_Func_impl_Target_type_BGSGameVM_2 {
// src: reasoned name

extern unsigned char lambda_f3f42e8e_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BGSGameVM_2()
{
    return lambda_f3f42e8e_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameVM_2

// @f4 0x1413843f0
namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameVM {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BGSGameVM(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 24;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameVM

// @f4 0x141384440
namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameVM_2 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BGSGameVM_2(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 24;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameVM_2

// @f4 0x1413844b0
namespace ns_BSTObjectArena_begin_void_BGSGameVM {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_begin_void_BGSGameVM(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_begin_void_BGSGameVM

// @f4 0x141384520
namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameVM {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_BGSGameVM(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameVM

// @f4 0x141384570
namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameVM_2 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_BGSGameVM_2(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameVM_2

// @f4 0x1413846a0
namespace ns_std_unique_ptr_reset_BaseCallbackAdapter {
struct Deletable
{
	virtual void* Dtor(unsigned int auiFlags);
};

void std_unique_ptr_reset_BaseCallbackAdapter(Deletable** apThis, Deletable* apObject)
{
	if (apObject != *apThis)
	{
		if (*apThis)
			(*apThis)->Dtor(1);
		*apThis = apObject;
	}
}
}   // namespace ns_std_unique_ptr_reset_BaseCallbackAdapter

// @f4 0x142ad5340
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameVM {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameVM();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameVM() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameVM);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameVM

// @f4 0x142ad5370
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSGameVM {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSGameVM()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSGameVM

// @f4 0x142ad5380
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_BGSGameVM {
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
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_BGSGameVM

// @f4 0x142ad53d0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSGameVM {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameVM();

void init_BSResource_StreamerTraits_MaxKeyValue_BGSGameVM()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameVM);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSGameVM

// @f4 0x142ad53e0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSGameVM_2 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameVM_2();

void init_BSResource_StreamerTraits_MaxKeyValue_BGSGameVM_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameVM_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSGameVM_2

// @f4 0x142ad53f0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSGameVM_3 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameVM_3();

void init_BSResource_StreamerTraits_MaxKeyValue_BGSGameVM_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameVM_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSGameVM_3

// @f4 0x142ad5400
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSGameVM_4 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameVM_4();

void init_BSResource_StreamerTraits_MaxKeyValue_BGSGameVM_4()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameVM_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSGameVM_4

// @f4 0x142ad5410
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSGameVM_5 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameVM_5();

void init_BSResource_StreamerTraits_MaxKeyValue_BGSGameVM_5()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameVM_5);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSGameVM_5

// @f4 0x142ad5420
namespace ns_init_DEG_15_BGSGameVM {
extern float DEG_1_BGSGameVM;
extern float DEG_15_BGSGameVM;

// Derives one global setting from another at startup.
void init_DEG_15_BGSGameVM()
{
    DEG_15_BGSGameVM = DEG_1_BGSGameVM * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSGameVM

// @f4 0x142ad5440
namespace ns_init_DEG_1_BGSGameVM {
extern float DEG_TO_RAD_BGSGameVM;
extern float DEG_1_BGSGameVM;

void init_DEG_1_BGSGameVM()
{
    DEG_1_BGSGameVM = DEG_TO_RAD_BGSGameVM;
}
}   // namespace ns_init_DEG_1_BGSGameVM

// @f4 0x142ad5460
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSGameVM {
extern unsigned char EmptyIdentifierSC_BGSGameVM[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSGameVM()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BGSGameVM, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSGameVM

// @f4 0x142ad5470
namespace ns_init_ScriptExtIDC {
extern unsigned char ScriptExtIDC[];
void BSResource_ID_ctor_char(void*, const char*);

void init_ScriptExtIDC()
{
    BSResource_ID_ctor_char(ScriptExtIDC, ".pex");
}
}   // namespace ns_init_ScriptExtIDC

// @f4 0x142ad55b0
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSGameVM {
extern float fHk2BSScaleSC_BGSGameVM;
extern float fBS2HkScaleSC_BGSGameVM;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSGameVM()
{
    fBS2HkScaleSC_BGSGameVM = 1.0f / fHk2BSScaleSC_BGSGameVM;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSGameVM

// @f4 0x142ad55d0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSGameVM {
extern float DEG_15_BGSGameVM;
extern float fMaxAngleToConsiderForwardC_BGSGameVM;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSGameVM()
{
    fMaxAngleToConsiderForwardC_BGSGameVM = DEG_15_BGSGameVM;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSGameVM

// @f4 0x142ad55f0
namespace ns_init_Movement_Constants_fSmallAngleS_BGSGameVM {
extern float DEG_1_BGSGameVM;
extern float fSmallAngleS_BGSGameVM;

void init_Movement_Constants_fSmallAngleS_BGSGameVM()
{
    fSmallAngleS_BGSGameVM = DEG_1_BGSGameVM;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSGameVM

// @f4 0x142ad5610
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSGameVM {
extern float DEG_1_BGSGameVM;
extern float fSmallAngleSpeedS_BGSGameVM;

void init_Movement_Constants_fSmallAngleSpeedS_BGSGameVM()
{
    fSmallAngleSpeedS_BGSGameVM = DEG_1_BGSGameVM;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSGameVM

// @f4 0x142ad5900
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameVM {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSGameVM;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameVM();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSGameVM()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSGameVM, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSGameVM);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameVM

// @f4 0x142ad5930
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameVM {
extern unsigned char string_2[];
extern unsigned char sEmptyStateNameC_BGSGameVM[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameVM();

void init_BSScript_Constants_sEmptyStateNameC_BGSGameVM()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSGameVM, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSGameVM);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameVM

// @f4 0x142ad5960
namespace ns_init_sQuestScriptC {
class BSFixedString;
extern BSFixedString sQuestScriptC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sQuestScriptC();
int atexit_atonexit(void (*cleanup)());

void init_sQuestScriptC()
{
    BSFixedString_ctor_char(&sQuestScriptC, "Quest");
    atexit_atonexit(atexit_sQuestScriptC);
}
}   // namespace ns_init_sQuestScriptC

// @f4 0x142ad5990
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameVM {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSGameVM;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSGameVM();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSGameVM()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSGameVM, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSGameVM);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameVM

// @f4 0x142ad59c0
namespace ns_init_sSetStageFuncC {
class BSFixedString;
extern BSFixedString sSetStageFuncC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sSetStageFuncC();
int atexit_atonexit(void (*cleanup)());

void init_sSetStageFuncC()
{
    BSFixedString_ctor_char(&sSetStageFuncC, "SetCurrentStageID");
    atexit_atonexit(atexit_sSetStageFuncC);
}
}   // namespace ns_init_sSetStageFuncC

// @f4 0x142ad59f0
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameVM {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSGameVM;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSGameVM();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSGameVM()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSGameVM, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSGameVM);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameVM

// @f4 0x142ad5a20
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameVM {
extern unsigned char string_2[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSGameVM[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameVM();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameVM()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSGameVM, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameVM);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameVM

// @f4 0x142ad5a50
namespace ns_init_ScriptShared_sUserFlagConditional_BGSGameVM {
class BSFixedString;
extern BSFixedString sUserFlagConditional_BGSGameVM;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_ScriptShared_sUserFlagConditional_BGSGameVM();
int atexit_atonexit(void (*cleanup)());

void init_ScriptShared_sUserFlagConditional_BGSGameVM()
{
    BSFixedString_ctor_char(&sUserFlagConditional_BGSGameVM, "conditional");
    atexit_atonexit(atexit_ScriptShared_sUserFlagConditional_BGSGameVM);
}
}   // namespace ns_init_ScriptShared_sUserFlagConditional_BGSGameVM

// @f4 0x142ad5a80
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSGameVM {
extern float fBS2HkScaleSC_BGSGameVM;
extern float vBS2HkScaleSC_BGSGameVM;
extern float vBS2HkScaleSC_m128_f32_1_BGSGameVM;
extern float vBS2HkScaleSC_m128_f32_2_BGSGameVM;

void init_bhkConvert_vBS2HkScaleSC_BGSGameVM()
{
	vBS2HkScaleSC_BGSGameVM = fBS2HkScaleSC_BGSGameVM;
	vBS2HkScaleSC_m128_f32_1_BGSGameVM = fBS2HkScaleSC_BGSGameVM;
	vBS2HkScaleSC_m128_f32_2_BGSGameVM = fBS2HkScaleSC_BGSGameVM;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSGameVM

// @f4 0x142ad5ab0
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSGameVM {
extern float fHk2BSScaleSC_BGSGameVM;
extern float vHk2BSScaleSC_BGSGameVM;
extern float vHk2BSScaleSC_m128_f32_1_BGSGameVM;
extern float vHk2BSScaleSC_m128_f32_2_BGSGameVM;

void init_bhkConvert_vHk2BSScaleSC_BGSGameVM()
{
	vHk2BSScaleSC_BGSGameVM = fHk2BSScaleSC_BGSGameVM;
	vHk2BSScaleSC_m128_f32_1_BGSGameVM = fHk2BSScaleSC_BGSGameVM;
	vHk2BSScaleSC_m128_f32_2_BGSGameVM = fHk2BSScaleSC_BGSGameVM;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSGameVM

// @f4 0x142bf7ec0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameVM {
// An entry of the slot array released by this routine.  src: reasoned name from the
// layout decoded at the call site (16-byte stride, leading object pointer).
struct LockSlot {
    struct Lockable* object;   // +0
    uint64_t reserved;         // +8
};

// An object whose reference/lock count is released.  src: reasoned name; the second
// virtual slot is invoked when the decremented count reaches a 0x400 boundary.
struct Lockable {
    virtual void notifyA() = 0;                  // vtable slot 0
    virtual void notifyB() = 0;                  // vtable slot 1
    volatile long lockCount;                     // +8
};

// One-past-the-end marker of the slot array walked backwards by the cleanup loop.
extern LockSlot BSTSingletonSDMBase_pinstanceS_3;

// src: reasoned name - releases the lock count held on every populated slot.
void ReleaseAllSlotLocks()
{
    int i = 0x1fffff;
    LockSlot* slot = &BSTSingletonSDMBase_pinstanceS_3;
    for (; i >= 0; --i) {
        LockSlot* cur = --slot;
        Lockable* obj = cur->object;
        if (obj) {
            if ((_InterlockedDecrement(&obj->lockCount) & 0x3ff) == 0)
                obj->notifyB();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameVM

// @f4 0x142bf7f20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameVM {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameVM()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameVM

// @f4 0x142bf7f30
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameVM_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameVM_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameVM_2

// @f4 0x142bf7f40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameVM_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameVM_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameVM_3

// @f4 0x142bf7f50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameVM_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameVM_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameVM_4

// @f4 0x142bf7f60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameVM_5 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameVM_5()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameVM_5

// @f4 0x142bf81f0
namespace ns_atexit_BSTSingletonImplicit_instance_BGSGameVM {
extern "C" void* ScriptFoundCallback_vftable;
extern "C" void* BSResource_ArchiveFoundStreamCB_vftable;
extern "C" void* BSTSingletonImplicit_ScriptFoundCallback_QInstance_instance;
extern "C" void* instance_at_18;
extern "C" void BSTScatterTableBase_dtor_TESScriptFunctions_Console_2(void* self);

extern "C" void atexit_BSTSingletonImplicit_instance_BGSGameVM()
{
    BSTSingletonImplicit_ScriptFoundCallback_QInstance_instance = &ScriptFoundCallback_vftable;
    BSTScatterTableBase_dtor_TESScriptFunctions_Console_2(&instance_at_18);
    BSTSingletonImplicit_ScriptFoundCallback_QInstance_instance = &BSResource_ArchiveFoundStreamCB_vftable;
}
}   // namespace ns_atexit_BSTSingletonImplicit_instance_BGSGameVM

// @f4 0x142bf8230
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameVM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSGameVM;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameVM() { BSFixedString_dtor(&sBaseObjectNameC_BGSGameVM); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameVM

// @f4 0x142bf8240
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameVM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSGameVM;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameVM() { BSFixedString_dtor(&sEmptyStateNameC_BGSGameVM); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameVM

// @f4 0x142bf8250
namespace ns_atexit_sQuestScriptC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sQuestScriptC;
void BSFixedString_dtor(void *object);

void atexit_sQuestScriptC() { BSFixedString_dtor(&sQuestScriptC); }
}   // namespace ns_atexit_sQuestScriptC

// @f4 0x142bf8260
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameVM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSGameVM;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSGameVM() { BSFixedString_dtor(&sSelfVarNameC_BGSGameVM); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameVM

// @f4 0x142bf8270
namespace ns_atexit_sSetStageFuncC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSetStageFuncC;
void BSFixedString_dtor(void *object);

void atexit_sSetStageFuncC() { BSFixedString_dtor(&sSetStageFuncC); }
}   // namespace ns_atexit_sSetStageFuncC

// @f4 0x142bf8280
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameVM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSGameVM;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSGameVM() { BSFixedString_dtor(&sStateVarNameC_BGSGameVM); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameVM

// @f4 0x142bf8290
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameVM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSGameVM;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameVM() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSGameVM); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameVM

// @f4 0x142bf82a0
namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSGameVM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_BGSGameVM;
void BSFixedString_dtor(void *object);

void atexit_ScriptShared_sUserFlagConditional_BGSGameVM() { BSFixedString_dtor(&sUserFlagConditional_BGSGameVM); }
}   // namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSGameVM
