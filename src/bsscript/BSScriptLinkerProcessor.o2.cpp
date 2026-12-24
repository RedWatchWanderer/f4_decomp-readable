// Functions of bsscript/BSScriptLinkerProcessor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <stdlib.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1427ac250
namespace ns_std_Callable_base_lambda_ba854661_0_Get_BSScriptLinkerProcessor_2 {
void* std_Callable_base_lambda_ba854661_0_Get_BSScriptLinkerProcessor_2(void* self) {
    return self;
}
}   // namespace ns_std_Callable_base_lambda_ba854661_0_Get_BSScriptLinkerProcessor_2

// @f4 0x1427ac260
namespace ns_std_Func_impl_Get_BSScriptLinkerProcessor {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BSScriptLinkerProcessor(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BSScriptLinkerProcessor

// @f4 0x1427ac270
namespace ns_std_Func_impl_Get_BSScriptLinkerProcessor_2 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BSScriptLinkerProcessor_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BSScriptLinkerProcessor_2

// @f4 0x1427ac280
namespace ns_std_Func_impl_Get_BSScriptLinkerProcessor_3 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BSScriptLinkerProcessor_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BSScriptLinkerProcessor_3

// @f4 0x1427ac290
namespace ns_std_Func_class_Local_BSScriptLinkerProcessor {
class NiPointer {
public:
    bool std_Func_class_Local_BSScriptLinkerProcessor();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_BSScriptLinkerProcessor()
{
    return pointer == this;
}
}   // namespace ns_std_Func_class_Local_BSScriptLinkerProcessor

// @f4 0x1427ac2a0
namespace ns_std_Func_impl_Move_BSScriptLinkerProcessor {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_208;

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

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_193429bc9a476f2b0613b82566cacb70>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_193429bc_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_208;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_BSScriptLinkerProcessor

// @f4 0x1427ac320
namespace ns_std_Func_impl_Move_BSScriptLinkerProcessor_2 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_210;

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

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_42508bb0ea655875a10b84da51e7510d>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_42508bb0_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_210;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_BSScriptLinkerProcessor_2

// @f4 0x1427ac3a0
namespace ns_std_Func_impl_Move_BSScriptLinkerProcessor_3 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_209;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_ba8546611bc871ec2a1ca3d>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_ba854661_Move(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_209;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_BSScriptLinkerProcessor_3

// @f4 0x1427ac430
namespace ns_std_Func_impl_Target_type_BSScriptLinkerProcessor {
// src: reasoned name

extern unsigned char lambda_193429bc_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BSScriptLinkerProcessor()
{
    return lambda_193429bc_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BSScriptLinkerProcessor

// @f4 0x1427ac440
namespace ns_std_Func_impl_Target_type_BSScriptLinkerProcessor_2 {
// src: reasoned name

extern unsigned char lambda_42508bb0_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BSScriptLinkerProcessor_2()
{
    return lambda_42508bb0_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BSScriptLinkerProcessor_2

// @f4 0x1427ac450
namespace ns_std_Func_impl_Target_type_BSScriptLinkerProcessor_3 {
// src: reasoned name

extern unsigned char lambda_ba854661_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BSScriptLinkerProcessor_3()
{
    return lambda_ba854661_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BSScriptLinkerProcessor_3

// @f4 0x1427ac460
namespace ns_std_Func_class_Tidy_BSScriptLinkerProcessor {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_BSScriptLinkerProcessor(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_BSScriptLinkerProcessor

// @f4 0x1427ac490
namespace ns_BSTThreadScrapSTLAllocator_allocate_BSScriptLinkerProcessor {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BSScriptLinkerProcessor(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BSScriptLinkerProcessor

// @f4 0x1427ac4e0
namespace ns_BSTThreadScrapSTLAllocator_allocate_BSScriptLinkerProcessor_2 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BSScriptLinkerProcessor_2(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BSScriptLinkerProcessor_2

// @f4 0x1427ac530
namespace ns_BSTThreadScrapSTLAllocator_allocate_BSScriptLinkerProcessor_3 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BSScriptLinkerProcessor_3(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 24;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BSScriptLinkerProcessor_3

// @f4 0x1427ac600
namespace ns_BSTThreadScrapSTLAllocator_deallocate_BSScriptLinkerProcessor {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_BSScriptLinkerProcessor(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_BSScriptLinkerProcessor

// @f4 0x1427ac650
namespace ns_BSTThreadScrapSTLAllocator_deallocate_BSScriptLinkerProcessor_2 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_BSScriptLinkerProcessor_2(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_BSScriptLinkerProcessor_2

// @f4 0x1427ac6a0
namespace ns_BSTThreadScrapSTLAllocator_deallocate_BSScriptLinkerProcessor_3 {
struct MemoryManager;
struct Heap;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
Heap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
void ScrapHeap_Deallocate(Heap* heap, void* allocation);

struct HeapAllocator
{
    void BSTThreadScrapSTLAllocator_deallocate_BSScriptLinkerProcessor_3(void* allocation);
};

void HeapAllocator::BSTThreadScrapSTLAllocator_deallocate_BSScriptLinkerProcessor_3(void* allocation)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Heap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Deallocate(heap, allocation);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_BSScriptLinkerProcessor_3

// @f4 0x142b495b0
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BSScriptLinkerProcessor {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BSScriptLinkerProcessor;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BSScriptLinkerProcessor();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BSScriptLinkerProcessor()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BSScriptLinkerProcessor, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BSScriptLinkerProcessor);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BSScriptLinkerProcessor

// @f4 0x142b495e0
namespace ns_init_BSScript_sBoolTypeC_BSScriptLinkerProcessor {
class BSFixedString;

extern BSFixedString sBoolTypeC_BSScriptLinkerProcessor;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_sBoolTypeC_BSScriptLinkerProcessor();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_sBoolTypeC_BSScriptLinkerProcessor()
{
    BSFixedString_ctor_char(&sBoolTypeC_BSScriptLinkerProcessor, "BOOL");
    atexit_atonexit(atexit_BSScript_sBoolTypeC_BSScriptLinkerProcessor);
}
}   // namespace ns_init_BSScript_sBoolTypeC_BSScriptLinkerProcessor

// @f4 0x142b49610
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BSScriptLinkerProcessor {
extern unsigned char string_2[];
extern unsigned char sEmptyStateNameC_BSScriptLinkerProcessor[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BSScriptLinkerProcessor();

void init_BSScript_Constants_sEmptyStateNameC_BSScriptLinkerProcessor()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BSScriptLinkerProcessor, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BSScriptLinkerProcessor);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BSScriptLinkerProcessor

// @f4 0x142b49640
namespace ns_init_BSScript_sFloatTypeC_BSScriptLinkerProcessor {
class BSFixedString;

extern BSFixedString sFloatTypeC_BSScriptLinkerProcessor;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_sFloatTypeC_BSScriptLinkerProcessor();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_sFloatTypeC_BSScriptLinkerProcessor()
{
    BSFixedString_ctor_char(&sFloatTypeC_BSScriptLinkerProcessor, "FLOAT");
    atexit_atonexit(atexit_BSScript_sFloatTypeC_BSScriptLinkerProcessor);
}
}   // namespace ns_init_BSScript_sFloatTypeC_BSScriptLinkerProcessor

// @f4 0x142b49670
namespace ns_init_BSScript_sIntTypeC_BSScriptLinkerProcessor {
extern unsigned char sIntTypeC_BSScriptLinkerProcessor[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_BSScript_sIntTypeC_BSScriptLinkerProcessor();

void init_BSScript_sIntTypeC_BSScriptLinkerProcessor()
{
    BSFixedString_ctor_char(sIntTypeC_BSScriptLinkerProcessor, "INT");
    atexit_atonexit(atexit_BSScript_sIntTypeC_BSScriptLinkerProcessor);
}
}   // namespace ns_init_BSScript_sIntTypeC_BSScriptLinkerProcessor

// @f4 0x142b496a0
namespace ns_init_BSScript_sNoneTypeC_BSScriptLinkerProcessor {
class BSFixedString;

extern BSFixedString sNoneTypeC_BSScriptLinkerProcessor;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_sNoneTypeC_BSScriptLinkerProcessor();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_sNoneTypeC_BSScriptLinkerProcessor()
{
    BSFixedString_ctor_char(&sNoneTypeC_BSScriptLinkerProcessor, "NONE");
    atexit_atonexit(atexit_BSScript_sNoneTypeC_BSScriptLinkerProcessor);
}
}   // namespace ns_init_BSScript_sNoneTypeC_BSScriptLinkerProcessor

// @f4 0x142b496d0
namespace ns_init_BSScript_sPropertyAutoArg1C {
class BSFixedString;

extern BSFixedString sPropertyAutoArg1C;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSScript_sPropertyAutoArg1C();

// src: The initializer's string literal supplies the name.
void InitializeArg1FixedString()
{
    BSFixedString_ctor_char(&sPropertyAutoArg1C, "arg1");
    atexit_atonexit(atexit_BSScript_sPropertyAutoArg1C);
}
}   // namespace ns_init_BSScript_sPropertyAutoArg1C

// @f4 0x142b49700
namespace ns_init_BSScript_Constants_sSelfVarNameC_BSScriptLinkerProcessor {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BSScriptLinkerProcessor;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BSScriptLinkerProcessor();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BSScriptLinkerProcessor()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BSScriptLinkerProcessor, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BSScriptLinkerProcessor);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BSScriptLinkerProcessor

// @f4 0x142b49730
namespace ns_init_BSScript_Constants_sStateVarNameC_BSScriptLinkerProcessor {
class BSFixedString;

extern BSFixedString sStateVarNameC_BSScriptLinkerProcessor;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BSScriptLinkerProcessor();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BSScriptLinkerProcessor()
{
    BSFixedString_ctor_char(&sStateVarNameC_BSScriptLinkerProcessor, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BSScriptLinkerProcessor);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BSScriptLinkerProcessor

// @f4 0x142b49760
namespace ns_init_BSScript_sStringTypeC_BSScriptLinkerProcessor {
class BSFixedString;

extern BSFixedString sStringTypeC_BSScriptLinkerProcessor;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_sStringTypeC_BSScriptLinkerProcessor();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_sStringTypeC_BSScriptLinkerProcessor()
{
    BSFixedString_ctor_char(&sStringTypeC_BSScriptLinkerProcessor, "STRING");
    atexit_atonexit(atexit_BSScript_sStringTypeC_BSScriptLinkerProcessor);
}
}   // namespace ns_init_BSScript_sStringTypeC_BSScriptLinkerProcessor

// @f4 0x142b49790
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptLinkerProcessor {
extern unsigned char string_2[];
extern unsigned char sUngroupedPropertyGroupNameC_BSScriptLinkerProcessor[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptLinkerProcessor();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptLinkerProcessor()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BSScriptLinkerProcessor, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptLinkerProcessor);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptLinkerProcessor

// @f4 0x142b497c0
namespace ns_init_BSScript_sVarTypeC_BSScriptLinkerProcessor {
extern unsigned char sVarTypeC_BSScriptLinkerProcessor[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_BSScript_sVarTypeC_BSScriptLinkerProcessor();

void init_BSScript_sVarTypeC_BSScriptLinkerProcessor()
{
    BSFixedString_ctor_char(sVarTypeC_BSScriptLinkerProcessor, "VAR");
    atexit_atonexit(atexit_BSScript_sVarTypeC_BSScriptLinkerProcessor);
}
}   // namespace ns_init_BSScript_sVarTypeC_BSScriptLinkerProcessor

// @f4 0x142c07d20
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BSScriptLinkerProcessor {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BSScriptLinkerProcessor;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BSScriptLinkerProcessor() { BSFixedString_dtor(&sBaseObjectNameC_BSScriptLinkerProcessor); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BSScriptLinkerProcessor

// @f4 0x142c07d30
namespace ns_atexit_BSScript_sBoolTypeC_BSScriptLinkerProcessor {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBoolTypeC_BSScriptLinkerProcessor;
void BSFixedString_dtor(void *object);

void atexit_BSScript_sBoolTypeC_BSScriptLinkerProcessor() { BSFixedString_dtor(&sBoolTypeC_BSScriptLinkerProcessor); }
}   // namespace ns_atexit_BSScript_sBoolTypeC_BSScriptLinkerProcessor

// @f4 0x142c07d40
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BSScriptLinkerProcessor {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BSScriptLinkerProcessor;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BSScriptLinkerProcessor() { BSFixedString_dtor(&sEmptyStateNameC_BSScriptLinkerProcessor); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BSScriptLinkerProcessor

// @f4 0x142c07d50
namespace ns_atexit_BSScript_sFloatTypeC_BSScriptLinkerProcessor {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sFloatTypeC_BSScriptLinkerProcessor;
void BSFixedString_dtor(void *object);

void atexit_BSScript_sFloatTypeC_BSScriptLinkerProcessor() { BSFixedString_dtor(&sFloatTypeC_BSScriptLinkerProcessor); }
}   // namespace ns_atexit_BSScript_sFloatTypeC_BSScriptLinkerProcessor

// @f4 0x142c07d60
namespace ns_atexit_BSScript_sIntTypeC_BSScriptLinkerProcessor {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sIntTypeC_BSScriptLinkerProcessor;
void BSFixedString_dtor(void *object);

void atexit_BSScript_sIntTypeC_BSScriptLinkerProcessor() { BSFixedString_dtor(&sIntTypeC_BSScriptLinkerProcessor); }
}   // namespace ns_atexit_BSScript_sIntTypeC_BSScriptLinkerProcessor

// @f4 0x142c07d70
namespace ns_atexit_BSScript_sNoneTypeC_BSScriptLinkerProcessor {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sNoneTypeC_BSScriptLinkerProcessor;
void BSFixedString_dtor(void *object);

void atexit_BSScript_sNoneTypeC_BSScriptLinkerProcessor() { BSFixedString_dtor(&sNoneTypeC_BSScriptLinkerProcessor); }
}   // namespace ns_atexit_BSScript_sNoneTypeC_BSScriptLinkerProcessor

// @f4 0x142c07d80
namespace ns_atexit_BSScript_sPropertyAutoArg1C {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sPropertyAutoArg1C;
void BSFixedString_dtor(void *object);

void atexit_BSScript_sPropertyAutoArg1C() { BSFixedString_dtor(&sPropertyAutoArg1C); }
}   // namespace ns_atexit_BSScript_sPropertyAutoArg1C

// @f4 0x142c07d90
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BSScriptLinkerProcessor {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BSScriptLinkerProcessor;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BSScriptLinkerProcessor() { BSFixedString_dtor(&sSelfVarNameC_BSScriptLinkerProcessor); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BSScriptLinkerProcessor

// @f4 0x142c07da0
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BSScriptLinkerProcessor {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BSScriptLinkerProcessor;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BSScriptLinkerProcessor() { BSFixedString_dtor(&sStateVarNameC_BSScriptLinkerProcessor); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BSScriptLinkerProcessor

// @f4 0x142c07db0
namespace ns_atexit_BSScript_sStringTypeC_BSScriptLinkerProcessor {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStringTypeC_BSScriptLinkerProcessor;
void BSFixedString_dtor(void *object);

void atexit_BSScript_sStringTypeC_BSScriptLinkerProcessor() { BSFixedString_dtor(&sStringTypeC_BSScriptLinkerProcessor); }
}   // namespace ns_atexit_BSScript_sStringTypeC_BSScriptLinkerProcessor

// @f4 0x142c07dc0
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptLinkerProcessor {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BSScriptLinkerProcessor;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptLinkerProcessor() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BSScriptLinkerProcessor); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptLinkerProcessor

// @f4 0x142c07dd0
namespace ns_atexit_BSScript_sVarTypeC_BSScriptLinkerProcessor {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sVarTypeC_BSScriptLinkerProcessor;
void BSFixedString_dtor(void *object);

void atexit_BSScript_sVarTypeC_BSScriptLinkerProcessor() { BSFixedString_dtor(&sVarTypeC_BSScriptLinkerProcessor); }
}   // namespace ns_atexit_BSScript_sVarTypeC_BSScriptLinkerProcessor
