// Functions of bsplatform/BSModsManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <functional>
#include <algorithm>
#include <cstring>
#include <cstdint>
#include <vector>
#include <intrin.h>
#include <atomic>
#include <xutility>
#include <stdexcept>
#include <type_traits>
#include <new>
#include <string.h>
#include <utility>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x142592290
namespace ns_bnet_UniquePtr_operator_assign_BSModsManager {
typedef void (*ReleaseFunc)(void*);

struct Handle
{
    void* object;
    ReleaseFunc release;
};

Handle* bnet_UniquePtr_operator_assign(Handle* left, Handle* right)
{
    ReleaseFunc oldRightRelease = right->release;
    ReleaseFunc oldLeftRelease = left->release;
    left->release = oldRightRelease;

    void* oldRightObject = right->object;
    right->release = oldLeftRelease;
    void* oldLeftObject = left->object;
    left->object = oldRightObject;
    right->object = oldLeftObject;

    if (right->release != NULL)
        right->release(right->object);

    right->object = NULL;

    return left;
}
}   // namespace ns_bnet_UniquePtr_operator_assign_BSModsManager

// @f4 0x142592300
namespace ns_bnet_UniquePtr_operator_assign_BSModsManager_2 {
struct CallbackOwnedPointer {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer* MoveCallbackOwnedPointer(CallbackOwnedPointer* destination, CallbackOwnedPointer* source)
{
    const CallbackOwnedPointer::Release sourceRelease = source->release;
    const CallbackOwnedPointer::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace ns_bnet_UniquePtr_operator_assign_BSModsManager_2

// @f4 0x142592370
namespace ns_bnet_UniquePtr_bnet_FileChunk_operator_assign {
struct CallbackOwnedPointer {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer* MoveCallbackOwnedPointer(CallbackOwnedPointer* destination, CallbackOwnedPointer* source)
{
    const CallbackOwnedPointer::Release sourceRelease = source->release;
    const CallbackOwnedPointer::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace ns_bnet_UniquePtr_bnet_FileChunk_operator_assign

// @f4 0x1425923e0
namespace ns_bnet_UniquePtr_bnet_UgcChunkUploadResult_operator_assign {
// An owned data pointer together with the routine that frees it.  src: reasoned from code
struct Owned {
    void* data;
    void (*release)(void*);
};

// Give the first object the second object's contents and free the first object's old data.  src: reasoned from code
Owned& takeOver(Owned& a, Owned& b) {
    void (*oldRelease)(void*) = a.release;
    a.release = b.release;
    b.release = oldRelease;
    void* oldData = a.data;
    a.data = b.data;
    b.data = oldData;
    if (b.release) {
        b.release(b.data);
        b.data = nullptr;
        return a;
    }
    b.data = nullptr;
    return a;
}
}   // namespace ns_bnet_UniquePtr_bnet_UgcChunkUploadResult_operator_assign

// @f4 0x142592450
namespace ns_bnet_UniquePtr_bnet_UgcContent_operator_assign {
struct CallbackOwnedPointer {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer* MoveCallbackOwnedPointer(CallbackOwnedPointer* destination, CallbackOwnedPointer* source)
{
    const CallbackOwnedPointer::Release sourceRelease = source->release;
    const CallbackOwnedPointer::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace ns_bnet_UniquePtr_bnet_UgcContent_operator_assign

// @f4 0x1425924c0
namespace ns_bnet_UniquePtr_bnet_UgcCreationResult_operator_assign {
struct CallbackOwnedPointer {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer* MoveCallbackOwnedPointer(CallbackOwnedPointer* destination, CallbackOwnedPointer* source)
{
    const CallbackOwnedPointer::Release sourceRelease = source->release;
    const CallbackOwnedPointer::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace ns_bnet_UniquePtr_bnet_UgcCreationResult_operator_assign

// @f4 0x142592530
namespace ns_bnet_UniquePtr_bnet_UgcListCategoriesResult_operator_assign {
struct CallbackOwnedPointer {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer* MoveCallbackOwnedPointer(CallbackOwnedPointer* destination, CallbackOwnedPointer* source)
{
    const CallbackOwnedPointer::Release sourceRelease = source->release;
    const CallbackOwnedPointer::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace ns_bnet_UniquePtr_bnet_UgcListCategoriesResult_operator_assign

// @f4 0x1425925a0
namespace ns_bnet_UniquePtr_bnet_UgcPagedContentListResult_operator_assign {
struct CompletionContext
{
    typedef void (*Cleanup)(void* context);

    void* context;
    Cleanup cleanup;

    CompletionContext& bnet_UniquePtr_bnet_UgcPagedContentListResult_operator_assign(CompletionContext&& incoming);
};

CompletionContext& CompletionContext::bnet_UniquePtr_bnet_UgcPagedContentListResult_operator_assign(CompletionContext&& incoming)
{
    Cleanup previousCleanup = cleanup;
    cleanup = incoming.cleanup;
    void* nextContext = incoming.context;
    incoming.cleanup = previousCleanup;
    void* previousContext = context;
    context = nextContext;
    Cleanup release = incoming.cleanup;
    incoming.context = previousContext;
    if (release)
        release(previousContext);
    incoming.context = 0;
    return *this;
}
}   // namespace ns_bnet_UniquePtr_bnet_UgcPagedContentListResult_operator_assign

// @f4 0x142592610
namespace ns_std_unique_ptr_operator_assign_unique_ptr_u_char_0_default_delete_u_char_0 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();

struct Holder
{
    void* data;

    Holder* std_unique_ptr_operator_assign_unique_ptr_u_char_0_default_delete_u_char_0(Holder* other);
};

Holder* Holder::std_unique_ptr_operator_assign_unique_ptr_u_char_0_default_delete_u_char_0(Holder* other)
{
    if (this != other)
    {
        void* incoming = other->data;
        other->data = 0;
        void* old = data;
        if (incoming != old)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(old, false);
            data = incoming;
        }
    }
    return this;
}
}   // namespace ns_std_unique_ptr_operator_assign_unique_ptr_u_char_0_default_delete_u_char_0

// @f4 0x142592690
namespace ns_std_unique_ptr_BSStorage_std_default_delete_BSStorage_operator_assign_unique_ptr_BSStorage_default_delete_BSStorage {
struct _142592690_Base {
    virtual void* ScalarDtor(uint32_t flags) = 0;
};

struct _142592690_Ptr {
    _142592690_Base* p;

    // src: reasoned name
    _142592690_Ptr* __fastcall MoveAssign(_142592690_Ptr* rhs);
};

_142592690_Ptr* __fastcall _142592690_Ptr::MoveAssign(_142592690_Ptr* rhs) {
    if (this != rhs) {
        _142592690_Base* np = rhs->p;
        rhs->p = 0;
        _142592690_Base* cur = p;
        if (np != cur) {
            if (cur) {
                cur->ScalarDtor(1);
            }
            p = np;
        }
    }
    return this;
}
}   // namespace ns_std_unique_ptr_BSStorage_std_default_delete_BSStorage_operator_assign_unique_ptr_BSStorage_default_delete_BSStorage

// @f4 0x1425926e0
namespace ns_std_vector_char_bnet_impl_StdAllocator_char_operator_assign {
extern "C" void* imp_Orphan_all_Container_base0_std_QEAAXXZ;
extern "C" void* imp_Swap_all_Container_base0_std_QEAAXAEAU12_Z;
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

struct Container {
    void* first;
    void* last;
    void* end;
};

extern "C" Container* std_vector_char_bnet_impl_StdAllocator_char_operator_assign(Container* self, Container* other)
{
    if (self != other) {
        if (self->first != nullptr) {
            reinterpret_cast<void(*)(Container*)>(imp_Orphan_all_Container_base0_std_QEAAXXZ)(self);
            reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(self->first);
            self->first = nullptr;
            self->last = nullptr;
            self->end = nullptr;
        }
        reinterpret_cast<void(*)(Container*, Container*)>(imp_Swap_all_Container_base0_std_QEAAXAEAU12_Z)(self, other);
        self->first = other->first;
        self->last = other->last;
        self->end = other->end;
        other->first = nullptr;
        other->last = nullptr;
        other->end = nullptr;
    }
    return self;
}
}   // namespace ns_std_vector_char_bnet_impl_StdAllocator_char_operator_assign

// @f4 0x142592a20
namespace ns_std_Func_class_operator_call_BSModsManager {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2(void* apA, void* apB);
};

void std_Func_class_operator_call_BSModsManager(char* apThis, int aiA, void* apB)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2(&aiA, &apB);
}
}   // namespace ns_std_Func_class_operator_call_BSModsManager

// @f4 0x142592a60
namespace ns_std_Func_class_operator_call_BSModsManager_2 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2(void* apA, void* apB);
};

void std_Func_class_operator_call_BSModsManager_2(char* apThis, int aiA, void* apB)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2(&aiA, &apB);
}
}   // namespace ns_std_Func_class_operator_call_BSModsManager_2

// @f4 0x142592aa0
namespace ns_std_Func_class_operator_call_BSPlatform_BNetResult_u_int64_BSPlatform_BSUserContent {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2(void* apA, void* apB);
};

void std_Func_class_operator_call_BSPlatform_BNetResult_u_int64_BSPlatform_BSUserContent(char* apThis, int aiA, void* apB)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2(&aiA, &apB);
}
}   // namespace ns_std_Func_class_operator_call_BSPlatform_BNetResult_u_int64_BSPlatform_BSUserContent

// @f4 0x142592ae0
namespace ns_std_Func_class_operator_call_BSPlatform_BNetResult_u_int64_char {
// The callable behind a std::function: slot 2 invokes it with each argument by reference.
struct Callable
{
    virtual void unk00();
    virtual void unk01();
    virtual void Invoke(uint32_t& a, void*& b, void*& c); // slot 2
};

struct Function
{
    void std_Func_class_operator_call_BSPlatform_BNetResult_u_int64_char(uint32_t a, void* b, void* c);

    uint8_t             unk00[0x18];
    Callable* impl; // 0x18
};

// std::function call operator: throws bad_function_call when empty.
void Function::std_Func_class_operator_call_BSPlatform_BNetResult_u_int64_char(uint32_t a, void* b, void* c)
{
    if (!impl)
    {
        std::_Xbad_function_call();
    }
    impl->Invoke(a, b, c);
}
}   // namespace ns_std_Func_class_operator_call_BSPlatform_BNetResult_u_int64_char

// @f4 0x142592b20
namespace ns_std_Func_class_operator_call_BSPlatform_BNetResult_u_int64 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2(void* apA, void* apB);
};

void std_Func_class_operator_call_BSPlatform_BNetResult_u_int64(char* apThis, int aiA, void* apB)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2(&aiA, &apB);
}
}   // namespace ns_std_Func_class_operator_call_BSPlatform_BNetResult_u_int64

// @f4 0x142592b60
namespace ns_std_Pmf_wrap_operator_call_BSModsManager {
struct CallbackContext;
struct RequestData;
struct CallbackData;
struct CallbackResult;
struct CompletionData;

struct Callback
{
    typedef void (*Handler)(CallbackContext*, uint32_t, const RequestData*,
                            const CallbackData*, CallbackResult*, const CompletionData*);
    Handler invoke;
};

void std_Pmf_wrap_operator_call_BSModsManager(const Callback* callback, CallbackContext* context, uint32_t event,
                   const RequestData* request, const CallbackData* data,
                   CallbackResult* result, const CompletionData* completion)
{
    callback->invoke(context, event, request, data, result, completion);
}
}   // namespace ns_std_Pmf_wrap_operator_call_BSModsManager

// @f4 0x142592bb0
namespace ns_std_Pmf_wrap_operator_call_BSModsManager_2 {
extern "C" void std_Pmf_wrap_operator_call_BSModsManager_2(void* self, void* a2, uint32_t a3, void* a4, void* a5, void* a6, void* a7)
{
    typedef void (*Fn)(void*, uint32_t, void*, void*, void*, void*);
    Fn fn = *reinterpret_cast<Fn*>(self);
    fn(a2, a3, a4, a5, a6, a7);
}
}   // namespace ns_std_Pmf_wrap_operator_call_BSModsManager_2

// @f4 0x142592c00
namespace ns_std_Pmf_wrap_operator_call_BSModsManager_3 {
typedef void (*std_Pmf_wrap_operator_call_BSModsManager_3_Function)(void* first, uint32_t second, void* third, void* fourth, void* fifth, void* sixth);

struct std_Pmf_wrap_operator_call_BSModsManager_3_Callable {
    std_Pmf_wrap_operator_call_BSModsManager_3_Function function;
};

// Invokes the stored function with the arguments, dropping the callable itself.
void std_Pmf_wrap_operator_call_BSModsManager_3(std_Pmf_wrap_operator_call_BSModsManager_3_Callable* callable, void* first, uint32_t second, void* third, void* fourth, void* fifth, void* sixth)
{
    callable->function(first, second, third, fourth, fifth, sixth);
}
}   // namespace ns_std_Pmf_wrap_operator_call_BSModsManager_3

// @f4 0x142592c50
namespace ns_std_Pmf_wrap_operator_call_BSModsManager_4 {
struct Dispatcher
{
    void (*invoke)(void* context, uint32_t value, void* data, void* extra);
};

void std_Pmf_wrap_operator_call_BSModsManager_4(Dispatcher* object, void* context, uint32_t value, void* data, void* extra)
{
    object->invoke(context, value, data, extra);
}
}   // namespace ns_std_Pmf_wrap_operator_call_BSModsManager_4

// @f4 0x142592c80
namespace ns_std_Pmf_wrap_operator_call_BSModsManager_5 {
struct DispatchObject
{
    void (*handler)(void* target, int index, void* arg4, void* arg5, void* arg6);
};

void std_Pmf_wrap_operator_call_BSModsManager_5(DispatchObject* self, void* target, int index, void* arg4, void* arg5, void* arg6)
{
    self->handler(target, index, arg4, arg5, arg6);
}
}   // namespace ns_std_Pmf_wrap_operator_call_BSModsManager_5

// @f4 0x142592cc0
namespace ns_std_Pmf_wrap_operator_call_BSModsManager_6 {
// Holds a callback invoked with the six arguments following the holder pointer.
struct Callback {
    void* fn;
};

// Forwards args 2-7 of the call to the callback stored at offset 0 of the holder.
int std_Pmf_wrap_operator_call_BSModsManager_6(Callback* self, void* a, int b, void* c,
                  void* h, void* i, void* j) {
    typedef int (*Fn)(void* a, int b, void* c, void* h, void* i, void* j);
    return ((Fn)self->fn)(a, b, c, h, i, j);
}
}   // namespace ns_std_Pmf_wrap_operator_call_BSModsManager_6

// @f4 0x142592d90
namespace ns_BSPlatform_BSAsyncRequest_scalar_deleting_dtor_BSModsManager {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPlatform_BSAsyncRequest_dtor_BSModsManager(void*, int);

void* BSPlatform_BSAsyncRequest_scalar_deleting_dtor_BSModsManager(void* apArg1, int apArg2)
{
    BSPlatform_BSAsyncRequest_dtor_BSModsManager(apArg1, apArg2);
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
}   // namespace ns_BSPlatform_BSAsyncRequest_scalar_deleting_dtor_BSModsManager

// @f4 0x142592df0
namespace ns_BSPlatform_BSAsyncRequest_scalar_deleting_dtor_BSModsManager_2 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPlatform_BSAsyncRequest_dtor_BSModsManager_2(void*, int);

void* BSPlatform_BSAsyncRequest_scalar_deleting_dtor_BSModsManager_2(void* apArg1, int apArg2)
{
    BSPlatform_BSAsyncRequest_dtor_BSModsManager_2(apArg1, apArg2);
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
}   // namespace ns_BSPlatform_BSAsyncRequest_scalar_deleting_dtor_BSModsManager_2

// @f4 0x142592e50
namespace ns_BSPlatform_BSAsyncRequest_scalar_deleting_dtor_BSModsManager_3 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPlatform_BSAsyncRequest_dtor_BSModsManager_3(void*, int);

void* BSPlatform_BSAsyncRequest_scalar_deleting_dtor_BSModsManager_3(void* apArg1, int apArg2)
{
    BSPlatform_BSAsyncRequest_dtor_BSModsManager_3(apArg1, apArg2);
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
}   // namespace ns_BSPlatform_BSAsyncRequest_scalar_deleting_dtor_BSModsManager_3

// @f4 0x142592eb0
namespace ns_BSPlatform_BSAsyncRequest_scalar_deleting_dtor_BSModsManager_4 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPlatform_BSAsyncRequest_dtor_BSModsManager_4(void*, int);

void* BSPlatform_BSAsyncRequest_scalar_deleting_dtor_BSModsManager_4(void* apArg1, int apArg2)
{
    BSPlatform_BSAsyncRequest_dtor_BSModsManager_4(apArg1, apArg2);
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
}   // namespace ns_BSPlatform_BSAsyncRequest_scalar_deleting_dtor_BSModsManager_4

// @f4 0x142592f10
namespace ns_BSPlatform_BSAsyncRequest_scalar_deleting_dtor_BSModsManager_5 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPlatform_BSAsyncRequest_dtor_BSModsManager_5(void*, int);

void* BSPlatform_BSAsyncRequest_scalar_deleting_dtor_BSModsManager_5(void* apArg1, int apArg2)
{
    BSPlatform_BSAsyncRequest_dtor_BSModsManager_5(apArg1, apArg2);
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
}   // namespace ns_BSPlatform_BSAsyncRequest_scalar_deleting_dtor_BSModsManager_5

// @f4 0x142592f70
namespace ns_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_scalar_deleting_dtor {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t      MemoryManager_Instance_uiinitFence; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned); // frees a block

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

namespace bnet
{
    // src: RTTI
    class BaseCallback
    {
    public:
        virtual ~BaseCallback() {}

        BaseCallback* bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_scalar_deleting_dtor(uint32_t flags);
    };

    // Deleting destructor: runs the destructor and frees the callback when bit 0 is set.
    BaseCallback* BaseCallback::bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_scalar_deleting_dtor(uint32_t flags)
    {
        this->BaseCallback::~BaseCallback();
        if (flags & 1)
        {
            MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, false);
        }
        return this;
    }
}
}   // namespace ns_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_scalar_deleting_dtor

// @f4 0x142594070
namespace ns_bnet_UgcEditInfo_AddCategory {
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

// The heap half of the string: frees its block when anything after it fails.
struct CharBlock_std_vector_char_bnet_impl_StdAllocator_char_dtor_BSModsManager : std::_Container_base0
{
    CharBlock_std_vector_char_bnet_impl_StdAllocator_char_dtor_BSModsManager() : m_begin(0), m_end(0), m_limit(0) {}
    ~CharBlock_std_vector_char_bnet_impl_StdAllocator_char_dtor_BSModsManager()
    {
        if (m_begin)
        {
            _Orphan_all();
            bnet_impl_detail_ToValue_ctor_helper(m_begin);
        }
    }
    void Clear()
    {
        _Orphan_all();
        m_end = m_begin;
    }

    char* m_begin;
    char* m_end;
    char* m_limit;
};

namespace bnet
{
	enum LoggerSeverity
	{
		kSeverityError = 4
	};

	class BdkMemoryLogT;

	struct Logger
	{
		template <class T>
		static void Log(LoggerSeverity a_severity, const char* a_tag, ...);
	};

namespace _impl
{
template <class T>
class StdAllocator
{
public:
    StdAllocator() {}
};
}
}

struct LoggerState
{
	int unk00;
	int unk04;
};

extern void* bnet_Logger_s_logFct;
extern const char string_2710[];
extern LoggerState bnet_Logger_s_minSeverity;
unsigned long long bnet_impl_StringUtil_CodePointLength_char(const char* a_text);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

namespace bnet
{
namespace _impl
{
namespace _detail
{
template <class C, int N, int A, int B, class Alloc>
class FixedString
{
public:
    CharBlock_std_vector_char_bnet_impl_StdAllocator_char_dtor_BSModsManager m_block;
    unsigned long long m_length;
    C m_buffer[N];

    FixedString(const C* apData) : m_length(0)
    {
        m_buffer[0] = 0;
        m_block.Clear();
        if (apData == 0) {
            if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity.unk00 <= 4 && bnet_Logger_s_minSeverity.unk04 >= 0)
                bnet::Logger::Log<bnet::BdkMemoryLogT>(bnet::kSeverityError, string_2710, "Appending FixedString with nullptr");
        } else {
            Append(apData, bnet_impl_StringUtil_CodePointLength_char(apData));
        }
    }

    ~FixedString() {}

private:
    void Append(const C* apData, size_t auiCount);
};
}

template <int N, int A, int B, class Alloc>
class FixedString : public _detail::FixedString<char, N, A, B, Alloc>
{
public:
    FixedString(const char* apData) : _detail::FixedString<char, N, A, B, Alloc>(apData) {}
    ~FixedString() {}
};

template <class T, int N, int A, class Alloc>
class FixedVector
{
public:
    char* m_first;
    char* m_last;
    char* m_end;
    unsigned __int64 m_size;
    unsigned char m_buffer[N * sizeof(T)];

    void push_back(T&& arValue);
};
}

class UgcEditInfo
{
public:
    _impl::FixedString<128, 1, 1, _impl::StdAllocator<char> > m_title;
    bool m_titleSet;
    _impl::FixedString<512, 1, 0, _impl::StdAllocator<char> > m_description;
    bool m_descriptionSet;
    _impl::FixedVector<_impl::FixedString<64, 1, 1, _impl::StdAllocator<char> >, 40, 1, _impl::StdAllocator<_impl::FixedString<64, 1, 1, _impl::StdAllocator<char> > > > m_categories;
    bool m_categoriesSet;

    void AddCategory(const char* category);
};
}

void bnet::UgcEditInfo::AddCategory(const char* category)
{
    m_categories.push_back(_impl::FixedString<64, 1, 1, _impl::StdAllocator<char> >(category));
    m_categoriesSet = true;
}
}   // namespace ns_bnet_UgcEditInfo_AddCategory

// @f4 0x142594150
namespace ns_bnet_detail_UgcFilterInfo_AddCategory {
namespace std
{
struct _Container_base0
{
    __declspec(dllimport) void _Orphan_all();
};
}

extern void (*bnet_impl_detail_ToValue_ctor_helper)(char*);

// The heap half of the string: frees its block when anything after it fails.
struct CharBlock_std_vector_char_bnet_impl_StdAllocator_char_dtor_BSModsManager : std::_Container_base0
{
    CharBlock_std_vector_char_bnet_impl_StdAllocator_char_dtor_BSModsManager() : m_begin(0), m_end(0), m_limit(0) {}
    ~CharBlock_std_vector_char_bnet_impl_StdAllocator_char_dtor_BSModsManager()
    {
        if (m_begin)
        {
            _Orphan_all();
            bnet_impl_detail_ToValue_ctor_helper(m_begin);
        }
    }
    void Clear()
    {
        _Orphan_all();
        m_end = m_begin;
    }

    char* m_begin;
    char* m_end;
    char* m_limit;
};

namespace bnet
{
namespace _impl
{
template<class T> class StdAllocator;
namespace _detail
{
// Layout from Append (0x142594c00): heap vector at 0x00, length at 0x18, inline text at 0x20.
// Field names, Assign and ClearBuffer are inferred names.
template<class Char, int Capacity, bool AllowOverflow, bool NullTerminate, class Allocator>
class FixedString
{
public:
    FixedString() : m_length(0)
    {
        m_buffer[0] = 0;
        m_block.Clear();
    }

    ~FixedString() {}

    void Assign(const Char* value)
    {
        m_length = 0;
        m_buffer[0] = 0;
        m_block.Clear();
        Append(value);
    }

private:
    void Append(const Char* value);

    CharBlock_std_vector_char_bnet_impl_StdAllocator_char_dtor_BSModsManager m_block;
    size_t m_length;          // characters in m_buffer (Append keeps it)
    Char m_buffer[Capacity];  // inline text, used while m_limit == m_begin
};
}

template<int Capacity, bool AllowOverflow, bool NullTerminate, class Allocator>
class FixedString : public _detail::FixedString<char, Capacity, AllowOverflow, NullTerminate, Allocator>
{
};

template<class T, int N, bool B, class A>
class FixedVector
{
public:
    bool UsesHeap() const { return pFirst != pLast; }
    T& back() { return UsesHeap() ? pFirst[uiSize - 1] : ((T*)aStorage)[uiSize - 1]; }

    void push_back(T&& arValue);

    T* pFirst;
    T* pLast;
    T* pEnd;
    uint64_t uiSize;
    char aStorage[N * sizeof(T)];   // inline storage for the first N items
};
}

namespace _detail
{
class UgcFilterInfo
{
public:
    void AddCategory(const char* category);

private:
    typedef _impl::FixedString<64, true, true, _impl::StdAllocator<char> > Category;
    typedef _impl::FixedVector<Category, 40, true, _impl::StdAllocator<Category> > Categories;

    _impl::FixedString<256, true, true, _impl::StdAllocator<char> > m_searchText;
    Categories m_categories;
};

// src: PC_PDB_2019 0x142594150
void UgcFilterInfo::AddCategory(const char* category)
{
    m_categories.push_back(Category());
    m_categories.back().Assign(category);
}
}
}
}   // namespace ns_bnet_detail_UgcFilterInfo_AddCategory

// @f4 0x142594230
namespace ns_bnet_UgcEditInfo_AddPublicPlatform {
struct ArrayList
{
    uint8_t* begin;
    uint8_t* end;
    uint8_t* capacity;
    union
    {
        uint64_t count;
        struct
        {
            uint32_t countLow;
            uint32_t slots[11];
        } storage;
    };
};

struct Owner
{
    uint8_t unk00[0x1fa8];
    ArrayList list;
    uint8_t changed;
};

void bnet_impl_FixedVector_CopyStaticToDynamic_BSModsManager_2(ArrayList* list, uint64_t count);
void std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_push_back_BSModsManager_2(ArrayList* list, uint32_t* value);

void bnet_UgcEditInfo_AddPublicPlatform(Owner* owner, uint32_t value)
{
    ArrayList* list = &owner->list;

    if (list->begin == list->end)
    {
        uint64_t index = list->count + 1;
        if (index > 10)
            bnet_impl_FixedVector_CopyStaticToDynamic_BSModsManager_2(list, index);
        else
        {
            uint32_t* slot = &list->storage.slots[index];
            if (slot != 0)
                *slot = value;
            ++list->count;
            owner->changed = 1;
            return;
        }
    }

    std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_push_back_BSModsManager_2(list, &value);
    list->count = (list->end - list->begin) >> 2;
    owner->changed = 1;
}
}   // namespace ns_bnet_UgcEditInfo_AddPublicPlatform

// @f4 0x1425942c0
namespace ns_bnet_impl_detail_FixedString_Append_BSModsManager {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char string_2710[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
size_t bnet_impl_StringUtil_CodePointLength_char(const char* str);
void bnet_impl_detail_FixedString_Append_BSModsManager_2(void* self, const char* src, size_t count);
}

void bnet_impl_detail_FixedString_Append_BSModsManager(void* self, const char* src) {
    if (!src) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = bnet_impl_StringUtil_CodePointLength_char(src);
    bnet_impl_detail_FixedString_Append_BSModsManager_2(self, src, len);
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_BSModsManager

// @f4 0x142594330
namespace ns_bnet_impl_detail_FixedString_Append_BSModsManager_2 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char string_2710[];
extern const char string_2732[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 9;
    }

    void bnet_impl_detail_FixedString_Append_BSModsManager_2(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[16];
};

void FixedString::bnet_impl_detail_FixedString_Append_BSModsManager_2(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(string_2732);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_BSModsManager_2

// @f4 0x142594520
namespace ns_bnet_impl_detail_FixedString_Append_BSModsManager_3 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char string_2710[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
size_t bnet_impl_StringUtil_CodePointLength_char(const char* str);
void bnet_impl_detail_FixedString_Append_BSModsManager_4(void* self, const char* src, size_t count);
}

void bnet_impl_detail_FixedString_Append_BSModsManager_3(void* self, const char* src) {
    if (!src) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = bnet_impl_StringUtil_CodePointLength_char(src);
    bnet_impl_detail_FixedString_Append_BSModsManager_4(self, src, len);
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_BSModsManager_3

// @f4 0x142594590
namespace ns_bnet_impl_detail_FixedString_Append_BSModsManager_4 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char string_2710[];
extern const char string_2732[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 255;
    }

    void bnet_impl_detail_FixedString_Append_BSModsManager_4(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[256];
};

void FixedString::bnet_impl_detail_FixedString_Append_BSModsManager_4(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(string_2732);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_BSModsManager_4

// @f4 0x142594780
namespace ns_bnet_impl_detail_FixedString_Append_BSModsManager_5 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char string_2710[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
size_t bnet_impl_StringUtil_CodePointLength_char(const char* str);
void bnet_impl_detail_FixedString_Append_BSModsManager_6(void* self, const char* src, size_t count);
}

void bnet_impl_detail_FixedString_Append_BSModsManager_5(void* self, const char* src) {
    if (!src) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = bnet_impl_StringUtil_CodePointLength_char(src);
    bnet_impl_detail_FixedString_Append_BSModsManager_6(self, src, len);
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_BSModsManager_5

// @f4 0x1425947f0
namespace ns_bnet_impl_detail_FixedString_Append_BSModsManager_6 {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern char string_2710[];
extern void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* tag, const char* msg);

struct DynFixedString {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0x200];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0x1ff);
    }

    // src: reasoned name (append character range to inline-or-heap fixed string)
    void Append(const char* src, size_t count);
};

extern void std_vector_char_bnet_impl_StdAllocator_char_resize(DynFixedString* self, size_t needed);

void DynFixedString::Append(const char* src, size_t count) {
    if (src) {
        if (count == 0) {
            return;
        }
        bool isHeap = (m_heapEnd - m_heapStart) != 0;
        size_t newLen = m_length + count;
        if (isHeap || newLen > Capacity()) {
            std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
            if (!isHeap) {
                memcpy(m_heapStart, m_inlineBuf, m_length + 1);
                m_inlineBuf[0] = '\0';
            }
            memcpy(m_heapStart + m_length, src, count);
            m_heapStart[newLen] = '\0';
            m_length = newLen;
        } else {
            size_t copyLen = std::min(Capacity() - m_length, count);
            memcpy(m_inlineBuf + m_length, src, copyLen);
            m_length += copyLen;
            m_inlineBuf[m_length] = '\0';
        }
    } else if (count != 0) {
        if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, "Appending FixedString with nullptr");
        }
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_BSModsManager_6

// @f4 0x142594930
namespace ns_bnet_impl_detail_FixedString_Append_BSModsManager_7 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char string_2710[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
size_t bnet_impl_StringUtil_CodePointLength_char(const char* str);
void bnet_impl_detail_FixedString_Append_BSModsManager_8(void* self, const char* src, size_t count);
}

void bnet_impl_detail_FixedString_Append_BSModsManager_7(void* self, const char* src) {
    if (!src) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = bnet_impl_StringUtil_CodePointLength_char(src);
    bnet_impl_detail_FixedString_Append_BSModsManager_8(self, src, len);
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_BSModsManager_7

// @f4 0x1425949a0
namespace ns_bnet_impl_detail_FixedString_Append_BSModsManager_8 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char string_2710[];
extern const char string_2732[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 49;
    }

    void bnet_impl_detail_FixedString_Append_BSModsManager_8(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[50];
};

void FixedString::bnet_impl_detail_FixedString_Append_BSModsManager_8(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(string_2732);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_BSModsManager_8

// @f4 0x142594b90
namespace ns_bnet_impl_detail_FixedString_Append_BSModsManager_9 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char string_2710[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
size_t bnet_impl_StringUtil_CodePointLength_char(const char* str);
void bnet_impl_detail_FixedString_Append_BSModsManager_10(void* self, const char* src, size_t count);
}

void bnet_impl_detail_FixedString_Append_BSModsManager_9(void* self, const char* src) {
    if (!src) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = bnet_impl_StringUtil_CodePointLength_char(src);
    bnet_impl_detail_FixedString_Append_BSModsManager_10(self, src, len);
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_BSModsManager_9

// @f4 0x142594c00
namespace ns_bnet_impl_detail_FixedString_Append_BSModsManager_10 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char string_2710[];
extern const char string_2732[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 63;
    }

    void bnet_impl_detail_FixedString_Append_BSModsManager_10(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[64];
};

void FixedString::bnet_impl_detail_FixedString_Append_BSModsManager_10(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(string_2732);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_BSModsManager_10

// @f4 0x142594df0
namespace ns_bnet_impl_detail_FixedString_Append_BSModsManager_11 {
struct FixedString;
struct StringLog;
extern StringLog* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char string_2710[];

size_t bnet_impl_StringUtil_CodePointLength_char(const char* text);
void bnet_impl_detail_FixedString_Append_BSModsManager_12(FixedString* destination, const char* text, size_t length);
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* category, const char* message, ...);

void bnet_impl_detail_FixedString_Append_BSModsManager_11(FixedString* destination, const char* suffix)
{
    if (!suffix)
    {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, "Appending FixedString with nullptr");
    }
    else
    {
        const size_t length = bnet_impl_StringUtil_CodePointLength_char(suffix);
        bnet_impl_detail_FixedString_Append_BSModsManager_12(destination, suffix, length);
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_BSModsManager_11

// @f4 0x142594e60
namespace ns_bnet_impl_detail_FixedString_Append_BSModsManager_12 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char string_2710[];
extern const char string_2732[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 127;
    }

    void bnet_impl_detail_FixedString_Append_BSModsManager_12(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[128];
};

void FixedString::bnet_impl_detail_FixedString_Append_BSModsManager_12(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(string_2732);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_BSModsManager_12

// @f4 0x1425951d0
namespace ns_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_BaseClone {
// src: PC_PDB_2019 0x1425951d0

namespace bnet_std {
    struct void_t {};
}

namespace bnet {

class HttpResponseInfo {
    uint8_t pad[0x428];
};

class BNetError {
    uint8_t pad[8];
};

template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(void*);

    template <class U>
    UniquePtr(UniquePtr<U>&& other)
        : m_ptr(other.m_ptr)
        , m_deleter(other.m_deleter) {
        other.m_ptr = nullptr;
        other.m_deleter = nullptr;
    }

    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
    }

    T* m_ptr;
    Deleter m_deleter;
};

class BaseCallback {
public:
    virtual ~BaseCallback();
    virtual void Slot1();
    virtual UniquePtr<BaseCallback> BaseClone() const = 0;
    virtual void Slot3();
};

template <class T, class U>
class Callback : public BaseCallback {
public:
    virtual UniquePtr<BaseCallback> BaseClone() const;
    virtual UniquePtr<Callback<T, U>> Clone() const = 0;

    uint64_t m_operationId;
    bool m_dataSet;
    T m_data;
    BNetError m_error;
    U m_status;
};

template <class T, class U>
UniquePtr<BaseCallback> Callback<T, U>::BaseClone() const {
    return Clone();
}

template UniquePtr<BaseCallback> Callback<bnet_std::void_t, HttpResponseInfo>::BaseClone() const;

} // namespace bnet
}   // namespace ns_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_BaseClone

// @f4 0x142595240
namespace ns_bnet_Callback_BaseClone_BSModsManager {
// src: PC_PDB_2019 0x142595240

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback::BaseClone() const
{
    return Clone();
}
}   // namespace ns_bnet_Callback_BaseClone_BSModsManager

// @f4 0x1425952b0
namespace ns_bnet_Callback_BaseClone_BSModsManager_2 {
// src: PC_PDB_2019 0x1425952b0

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback::BaseClone() const
{
    return Clone();
}
}   // namespace ns_bnet_Callback_BaseClone_BSModsManager_2

// @f4 0x142595320
namespace ns_bnet_Callback_BaseClone_BSModsManager_3 {
// src: PC_PDB_2019 0x142595320

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback::BaseClone() const
{
    return Clone();
}
}   // namespace ns_bnet_Callback_BaseClone_BSModsManager_3

// @f4 0x142595390
namespace ns_bnet_Callback_BaseClone_BSModsManager_4 {
// src: PC_PDB_2019 0x142595390

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback::BaseClone() const
{
    return Clone();
}
}   // namespace ns_bnet_Callback_BaseClone_BSModsManager_4

// @f4 0x142595400
namespace ns_bnet_Callback_BaseClone_BSModsManager_5 {
// src: PC_PDB_2019 0x142595400

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback::BaseClone() const
{
    return Clone();
}
}   // namespace ns_bnet_Callback_BaseClone_BSModsManager_5

// @f4 0x142595470
namespace ns_bnet_Callback_BaseClone_BSModsManager_6 {
// src: PC_PDB_2019 0x142595470

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback::BaseClone() const
{
    return Clone();
}
}   // namespace ns_bnet_Callback_BaseClone_BSModsManager_6

// @f4 0x1425954e0
namespace ns_bnet_Callback_BaseClone_BSModsManager_7 {
// src: PC_PDB_2019 0x1425954e0

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback::BaseClone() const
{
    return Clone();
}
}   // namespace ns_bnet_Callback_BaseClone_BSModsManager_7

// @f4 0x142595550
namespace ns_bnet_Callback_BaseClone_BSModsManager_8 {
// src: PC_PDB_2019 0x142595550

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback::BaseClone() const
{
    return Clone();
}
}   // namespace ns_bnet_Callback_BaseClone_BSModsManager_8

// @f4 0x1425955c0
namespace ns_bnet_CallbackBind_Call_BSModsManager {
bool bnet_impl_OnAssertFail(const char* apExpression, const char* apMessage, const char* apFile, int aiLine);

namespace BSPlatform { class BSModsManager; }

struct ModsCallbackBind
{
    void* vtable;
    int64_t iOperationId;
    char cPad10;
    char kResult[7];
    void* pUserData;
    char kResponse[0x448 - 0x20];
    BSPlatform::BSModsManager* pTarget;
    void (*pfnCallback)(BSPlatform::BSModsManager* apTarget, int64_t aiOperationId, const char* apResult, void* apUserData, const char* apResponse);

    void bnet_CallbackBind_Call_BSModsManager();
};

void ModsCallbackBind::bnet_CallbackBind_Call_BSModsManager()
{
    if (iOperationId == -1)
    {
        if (bnet_impl_OnAssertFail("this->GetOperationId() != INVALID_OPERATION_ID", "OperationId not set.", "g:\\_f4\\code\\gamesln\\sdk\\bethesdanet\\bnet-sdk-cpp\\include\\Callback/CallbackBind.h", 0x3c))
            __debugbreak();
    }
    pfnCallback(pTarget, iOperationId, kResult, pUserData, kResponse);
}
}   // namespace ns_bnet_CallbackBind_Call_BSModsManager

// @f4 0x142595620
namespace ns_bnet_CallbackBind_Call_BSModsManager_2 {
extern "C" {
    extern const char string_2719[];
    extern const char string_2720[];
    extern const char string_2721[];
    bool bnet_impl_OnAssertFail(const char* cond, const char* file, const char* func, int line);
}

struct CallbackMove {
    void* m_ctx;
    void (*m_fn)(void*);

    CallbackMove() : m_ctx(0), m_fn(0) {}
    void Take(void*& ctx, void (*&fn)(void*)) {
        void (*tmp_fn)(void*) = fn;
        fn = 0;
        m_fn = tmp_fn;
        void* tmp_ctx = ctx;
        ctx = 0;
        m_ctx = tmp_ctx;
    }
    ~CallbackMove() {
        if (m_fn) {
            m_fn(0);
        }
    }
};

struct CallbackBind {
    void* vftable;
    long long m_id;
    unsigned char m_called;
    char unk11[7];
    void* m_ctx;
    void (*m_fn)(void*);
    void* m_arg28;
    char m_arg30[0x428];
    void* m_target;
    void (*m_invoke)(void* target, long long id, void* cb, void* arg28, void* arg30);

    void Call();
};

// src: PC_PDB_2019 0x142595620
void CallbackBind::Call() {
    bool valid = (m_id != -1);
    if (!valid && bnet_impl_OnAssertFail(string_2721, string_2720, string_2719, 0x3c)) {
        __debugbreak();
    }
    void* a28 = m_arg28;
    if (!m_called) {
        CallbackMove tmp;
        tmp.Take(m_ctx, m_fn);
        if (tmp.m_fn) {
            tmp.m_fn(tmp.m_ctx);
        }
    }
    m_invoke(m_target, m_id, &m_ctx, a28, m_arg30);
}
}   // namespace ns_bnet_CallbackBind_Call_BSModsManager_2

// @f4 0x1425956e0
namespace ns_bnet_CallbackBind_Call_BSModsManager_3 {
extern "C" {
    extern const char string_2719[];
    extern const char string_2720[];
    extern const char string_2721[];
    bool bnet_impl_OnAssertFail(const char* cond, const char* file, const char* func, int line);
}

struct CallbackMove {
    void* m_ctx;
    void (*m_fn)(void*);

    CallbackMove() : m_ctx(0), m_fn(0) {}
    void Take(void*& ctx, void (*&fn)(void*)) {
        void (*tmp_fn)(void*) = fn;
        fn = 0;
        m_fn = tmp_fn;
        void* tmp_ctx = ctx;
        ctx = 0;
        m_ctx = tmp_ctx;
    }
    ~CallbackMove() {
        if (m_fn) {
            m_fn(0);
        }
    }
};

struct CallbackBind {
    void* vftable;
    long long m_id;
    unsigned char m_called;
    char unk11[7];
    void* m_ctx;
    void (*m_fn)(void*);
    void* m_arg28;
    char m_arg30[0x428];
    void* m_target;
    void (*m_invoke)(void* target, long long id, void* cb, void* arg28, void* arg30);

    void Call();
};

// src: PC_PDB_2019 0x1425956e0
void CallbackBind::Call() {
    bool valid = (m_id != -1);
    if (!valid && bnet_impl_OnAssertFail(string_2721, string_2720, string_2719, 0x3c)) {
        __debugbreak();
    }
    void* a28 = m_arg28;
    if (!m_called) {
        CallbackMove tmp;
        tmp.Take(m_ctx, m_fn);
        if (tmp.m_fn) {
            tmp.m_fn(tmp.m_ctx);
        }
    }
    m_invoke(m_target, m_id, &m_ctx, a28, m_arg30);
}
}   // namespace ns_bnet_CallbackBind_Call_BSModsManager_3

// @f4 0x1425957a0
namespace ns_bnet_CallbackBind_Call_BSModsManager_4 {
extern "C" {
    extern const char string_2719[];
    extern const char string_2720[];
    extern const char string_2721[];
    bool bnet_impl_OnAssertFail(const char* cond, const char* file, const char* func, int line);
}

struct CallbackMove {
    void* m_ctx;
    void (*m_fn)(void*);

    CallbackMove() : m_ctx(0), m_fn(0) {}
    void Take(void*& ctx, void (*&fn)(void*)) {
        void (*tmp_fn)(void*) = fn;
        fn = 0;
        m_fn = tmp_fn;
        void* tmp_ctx = ctx;
        ctx = 0;
        m_ctx = tmp_ctx;
    }
    ~CallbackMove() {
        if (m_fn) {
            m_fn(0);
        }
    }
};

struct CallbackBind {
    void* vftable;
    long long m_id;
    unsigned char m_called;
    char unk11[7];
    void* m_ctx;
    void (*m_fn)(void*);
    void* m_arg28;
    char m_arg30[0x428];
    void* m_target;
    void (*m_invoke)(void* target, long long id, void* cb, void* arg28, void* arg30);

    void Call();
};

// src: PC_PDB_2019 0x1425957a0
void CallbackBind::Call() {
    bool valid = (m_id != -1);
    if (!valid && bnet_impl_OnAssertFail(string_2721, string_2720, string_2719, 0x3c)) {
        __debugbreak();
    }
    void* a28 = m_arg28;
    if (!m_called) {
        CallbackMove tmp;
        tmp.Take(m_ctx, m_fn);
        if (tmp.m_fn) {
            tmp.m_fn(tmp.m_ctx);
        }
    }
    m_invoke(m_target, m_id, &m_ctx, a28, m_arg30);
}
}   // namespace ns_bnet_CallbackBind_Call_BSModsManager_4

// @f4 0x142595860
namespace ns_bnet_CallbackBind_Call_BSModsManager_5 {
extern "C" {
    extern const char string_2719[];
    extern const char string_2720[];
    extern const char string_2721[];
    bool bnet_impl_OnAssertFail(const char* cond, const char* file, const char* func, int line);
}

struct CallbackMove {
    void* m_ctx;
    void (*m_fn)(void*);

    CallbackMove() : m_ctx(0), m_fn(0) {}
    void Take(void*& ctx, void (*&fn)(void*)) {
        void (*tmp_fn)(void*) = fn;
        fn = 0;
        m_fn = tmp_fn;
        void* tmp_ctx = ctx;
        ctx = 0;
        m_ctx = tmp_ctx;
    }
    ~CallbackMove() {
        if (m_fn) {
            m_fn(0);
        }
    }
};

struct CallbackBind {
    void* vftable;
    long long m_id;
    unsigned char m_called;
    char unk11[7];
    void* m_ctx;
    void (*m_fn)(void*);
    void* m_arg28;
    char m_arg30[0x428];
    void* m_target;
    void (*m_invoke)(void* target, long long id, void* cb, void* arg28, void* arg30);

    void Call();
};

// src: PC_PDB_2019 0x142595860
void CallbackBind::Call() {
    bool valid = (m_id != -1);
    if (!valid && bnet_impl_OnAssertFail(string_2721, string_2720, string_2719, 0x3c)) {
        __debugbreak();
    }
    void* a28 = m_arg28;
    if (!m_called) {
        CallbackMove tmp;
        tmp.Take(m_ctx, m_fn);
        if (tmp.m_fn) {
            tmp.m_fn(tmp.m_ctx);
        }
    }
    m_invoke(m_target, m_id, &m_ctx, a28, m_arg30);
}
}   // namespace ns_bnet_CallbackBind_Call_BSModsManager_5

// @f4 0x142595920
namespace ns_bnet_CallbackBind_Call_BSModsManager_6 {
extern "C" {
    extern const char string_2719[];
    extern const char string_2720[];
    extern const char string_2721[];
    bool bnet_impl_OnAssertFail(const char* cond, const char* file, const char* func, int line);
}

struct CallbackMove {
    void* m_ctx;
    void (*m_fn)(void*);

    CallbackMove() : m_ctx(0), m_fn(0) {}
    void Take(void*& ctx, void (*&fn)(void*)) {
        void (*tmp_fn)(void*) = fn;
        fn = 0;
        m_fn = tmp_fn;
        void* tmp_ctx = ctx;
        ctx = 0;
        m_ctx = tmp_ctx;
    }
    ~CallbackMove() {
        if (m_fn) {
            m_fn(0);
        }
    }
};

struct CallbackBind {
    void* vftable;
    long long m_id;
    unsigned char m_called;
    char unk11[7];
    void* m_ctx;
    void (*m_fn)(void*);
    void* m_arg28;
    char m_arg30[0x428];
    void* m_target;
    void (*m_invoke)(void* target, long long id, void* cb, void* arg28, void* arg30);

    void Call();
};

// src: PC_PDB_2019 0x142595920
void CallbackBind::Call() {
    bool valid = (m_id != -1);
    if (!valid && bnet_impl_OnAssertFail(string_2721, string_2720, string_2719, 0x3c)) {
        __debugbreak();
    }
    void* a28 = m_arg28;
    if (!m_called) {
        CallbackMove tmp;
        tmp.Take(m_ctx, m_fn);
        if (tmp.m_fn) {
            tmp.m_fn(tmp.m_ctx);
        }
    }
    m_invoke(m_target, m_id, &m_ctx, a28, m_arg30);
}
}   // namespace ns_bnet_CallbackBind_Call_BSModsManager_6

// @f4 0x1425959e0
namespace ns_bnet_CallbackBind_Call_BSModsManager_7 {
extern "C" {
    extern const char string_2719[];
    extern const char string_2720[];
    extern const char string_2721[];
    bool bnet_impl_OnAssertFail(const char* cond, const char* file, const char* func, int line);
}

struct CallbackMove {
    void* m_ctx;
    void (*m_fn)(void*);

    CallbackMove() : m_ctx(0), m_fn(0) {}
    void Take(void*& ctx, void (*&fn)(void*)) {
        void (*tmp_fn)(void*) = fn;
        fn = 0;
        m_fn = tmp_fn;
        void* tmp_ctx = ctx;
        ctx = 0;
        m_ctx = tmp_ctx;
    }
    ~CallbackMove() {
        if (m_fn) {
            m_fn(0);
        }
    }
};

struct CallbackBind {
    void* vftable;
    long long m_id;
    unsigned char m_called;
    char unk11[7];
    void* m_ctx;
    void (*m_fn)(void*);
    void* m_arg28;
    char m_arg30[0x428];
    void* m_target;
    void (*m_invoke)(void* target, long long id, void* cb, void* arg28, void* arg30);

    void Call();
};

// src: PC_PDB_2019 0x1425959e0
void CallbackBind::Call() {
    bool valid = (m_id != -1);
    if (!valid && bnet_impl_OnAssertFail(string_2721, string_2720, string_2719, 0x3c)) {
        __debugbreak();
    }
    void* a28 = m_arg28;
    if (!m_called) {
        CallbackMove tmp;
        tmp.Take(m_ctx, m_fn);
        if (tmp.m_fn) {
            tmp.m_fn(tmp.m_ctx);
        }
    }
    m_invoke(m_target, m_id, &m_ctx, a28, m_arg30);
}
}   // namespace ns_bnet_CallbackBind_Call_BSModsManager_7

// @f4 0x142595aa0
namespace ns_bnet_CallbackBind_Call_BSModsManager_8 {
extern "C" {
    extern const char string_2719[];
    extern const char string_2720[];
    extern const char string_2721[];
    bool bnet_impl_OnAssertFail(const char* cond, const char* file, const char* func, int line);
}

struct CallbackMove {
    void* m_ctx;
    void (*m_fn)(void*);

    CallbackMove() : m_ctx(0), m_fn(0) {}
    void Take(void*& ctx, void (*&fn)(void*)) {
        void (*tmp_fn)(void*) = fn;
        fn = 0;
        m_fn = tmp_fn;
        void* tmp_ctx = ctx;
        ctx = 0;
        m_ctx = tmp_ctx;
    }
    ~CallbackMove() {
        if (m_fn) {
            m_fn(0);
        }
    }
};

struct CallbackBind {
    void* vftable;
    long long m_id;
    unsigned char m_called;
    char unk11[7];
    void* m_ctx;
    void (*m_fn)(void*);
    void* m_arg28;
    char m_arg30[0x428];
    void* m_target;
    void (*m_invoke)(void* target, long long id, void* cb, void* arg28, void* arg30);

    void Call();
};

// src: PC_PDB_2019 0x142595aa0
void CallbackBind::Call() {
    bool valid = (m_id != -1);
    if (!valid && bnet_impl_OnAssertFail(string_2721, string_2720, string_2719, 0x3c)) {
        __debugbreak();
    }
    void* a28 = m_arg28;
    if (!m_called) {
        CallbackMove tmp;
        tmp.Take(m_ctx, m_fn);
        if (tmp.m_fn) {
            tmp.m_fn(tmp.m_ctx);
        }
    }
    m_invoke(m_target, m_id, &m_ctx, a28, m_arg30);
}
}   // namespace ns_bnet_CallbackBind_Call_BSModsManager_8

// @f4 0x142595b60
namespace ns_bnet_CallbackBind_Call_BSModsManager_9 {
extern "C" {
    extern const char string_2719[];
    extern const char string_2720[];
    extern const char string_2721[];
    bool bnet_impl_OnAssertFail(const char* cond, const char* file, const char* func, int line);
}

struct CallbackMove {
    void* m_ctx;
    void (*m_fn)(void*);

    CallbackMove() : m_ctx(0), m_fn(0) {}
    void Take(void*& ctx, void (*&fn)(void*)) {
        void (*tmp_fn)(void*) = fn;
        fn = 0;
        m_fn = tmp_fn;
        void* tmp_ctx = ctx;
        ctx = 0;
        m_ctx = tmp_ctx;
    }
    ~CallbackMove() {
        if (m_fn) {
            m_fn(0);
        }
    }
};

struct CallbackBind {
    void* vftable;
    long long m_id;
    unsigned char m_called;
    char unk11[7];
    void* m_ctx;
    void (*m_fn)(void*);
    void* m_arg28;
    char m_arg30[0x428];
    void* m_target;
    void (*m_invoke)(void* target, long long id, void* cb, void* arg28, void* arg30);

    void Call();
};

// src: PC_PDB_2019 0x142595b60
void CallbackBind::Call() {
    bool valid = (m_id != -1);
    if (!valid && bnet_impl_OnAssertFail(string_2721, string_2720, string_2719, 0x3c)) {
        __debugbreak();
    }
    void* a28 = m_arg28;
    if (!m_called) {
        CallbackMove tmp;
        tmp.Take(m_ctx, m_fn);
        if (tmp.m_fn) {
            tmp.m_fn(tmp.m_ctx);
        }
    }
    m_invoke(m_target, m_id, &m_ctx, a28, m_arg30);
}
}   // namespace ns_bnet_CallbackBind_Call_BSModsManager_9

// @f4 0x142595c20
namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_BSModsManager {
// The C++ runtime's container base, as the game's DLL runtime exports it (iterator debugging off: no state).
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

// The release hook the vectors' storage goes back through (a global function pointer).
typedef void (*FreeHook)(void* a_block);
extern FreeHook bnet_impl_detail_ToValue_ctor_helper;

// A vector laid out as the runtime's vector: first, last, end of storage.
struct HookVector : std::_Container_base0
{
	void** m_first;  // 00
	void** m_last;   // 08
	void** m_end;    // 10

	void Tidy()
	{
		if (m_first) {
			_Orphan_all();
			bnet_impl_detail_ToValue_ctor_helper(m_first);
			m_first = 0;
			m_last = 0;
			m_end = 0;
		}
	}
};

// One entry: a vector and three more words.
struct Entry
{
	HookVector m_vector;  // 00
	void* m_unk18;                  // 18
	void* m_unk20;                  // 20
	void* m_unk28;                  // 28
};

// A count of entries followed by the entries themselves (the capacity is not known here).
struct EntryTable
{
	void* m_unk00;                  // 00
	void* m_unk08;                  // 08
	void* m_unk10;                  // 10
	unsigned long long m_count;     // 18
	Entry m_entries[1];   // 20

	void bnet_impl_FixedVector_ClearStaticBuffer_BSModsManager();
};

// Frees every entry's vector storage (the count is left as it is).
void EntryTable::bnet_impl_FixedVector_ClearStaticBuffer_BSModsManager()
{
	for (unsigned long long i = 0; i < m_count; ++i)
		m_entries[i].m_vector.Tidy();
}
}   // namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_BSModsManager

// @f4 0x142595c90
namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_BSModsManager_2 {
extern "C" void* imp_Orphan_all_Container_base0_std_QEAAXXZ;
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

struct Cls {
    uint8_t unk00[0x18];
    uint64_t count;
    uint8_t unk20[0x40];
};

struct Sub {
    void* ptr;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void bnet_impl_FixedVector_ClearStaticBuffer_BSModsManager_2(Cls* self)
{
    uint64_t i = 0;
    if (self->count > 0) {
        uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x20;
        do {
            Sub* sub = reinterpret_cast<Sub*>(p);
            if (sub->ptr != nullptr) {
                reinterpret_cast<void(*)(void*)>(imp_Orphan_all_Container_base0_std_QEAAXXZ)(sub);
                reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(sub->ptr);
                sub->ptr = nullptr;
                sub->unk08 = 0;
                sub->unk10 = 0;
            }
            ++i;
            p += 0x40;
        } while (i < self->count);
    }
}
}   // namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_BSModsManager_2

// @f4 0x142595d00
namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_BSModsManager_3 {
// The C++ runtime's container base, as the game's DLL runtime exports it (iterator debugging off: no state).
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

// The release hook the vectors' storage goes back through (a global function pointer).
typedef void (*FreeHook)(void* a_block);
extern FreeHook bnet_impl_detail_ToValue_ctor_helper;

// A vector laid out as the runtime's vector: first, last, end of storage.
struct HookVector : std::_Container_base0
{
	void** m_first;  // 00
	void** m_last;   // 08
	void** m_end;    // 10

	void Tidy()
	{
		if (m_first) {
			_Orphan_all();
			bnet_impl_detail_ToValue_ctor_helper(m_first);
			m_first = 0;
			m_last = 0;
			m_end = 0;
		}
	}
};

// One entry: a vector and nine more words.
struct Entry
{
	HookVector m_vector;  // 00
	void* m_unk18;                  // 18
	void* m_unk20;                  // 20
	void* m_unk28;                  // 28
	void* m_unk30;                  // 30
	void* m_unk38;                  // 38
	void* m_unk40;                  // 40
	void* m_unk48;                  // 48
	void* m_unk50;                  // 50
	void* m_unk58;                  // 58
};

// A count of entries followed by the entries themselves (the capacity is not known here).
struct EntryTable
{
	void* m_unk00;                  // 00
	void* m_unk08;                  // 08
	void* m_unk10;                  // 10
	unsigned long long m_count;     // 18
	Entry m_entries[1];   // 20

	void bnet_impl_FixedVector_ClearStaticBuffer_BSModsManager_3();
};

// Frees every entry's vector storage (the count is left as it is).
void EntryTable::bnet_impl_FixedVector_ClearStaticBuffer_BSModsManager_3()
{
	for (unsigned long long i = 0; i < m_count; ++i)
		m_entries[i].m_vector.Tidy();
}
}   // namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_BSModsManager_3

// @f4 0x142595d70
namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_BSModsManager_4 {
// Frees the buffer of the vector at the start of every entry (through the module's free hook) and leaves each vector
// empty.

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* a_memory);  // free hook

namespace std
{
	// The C++ runtime's container base as the game links it: _Orphan_all comes from the runtime DLL.
	struct __declspec(dllimport) _Container_base0
	{
		void _Orphan_all();
	};
}

// The storage part of a std::vector with the module's allocator.
struct HookedVector : std::_Container_base0
{
	void Tidy()
	{
		if (first) {
			_Orphan_all();
			bnet_impl_detail_ToValue_ctor_helper(first);
			first = 0;
			last = 0;
			end = 0;
		}
	}

	void* first;  // 00
	void* last;   // 08
	void* end;    // 10
};

struct VectorEntry
{
	HookedVector values;  // 00
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	uint64_t unk40;  // 40
	uint64_t unk48;  // 48
	uint64_t unk50;  // 50
	uint64_t unk58;  // 58
	uint64_t unk60;  // 60
	uint64_t unk68;  // 68
	uint64_t unk70;  // 70
	uint64_t unk78;  // 78
	uint64_t unk80;  // 80
	uint64_t unk88;  // 88
	uint64_t unk90;  // 90
	uint64_t unk98;  // 98
};

struct VectorEntryTable
{
	void bnet_impl_FixedVector_ClearStaticBuffer_BSModsManager_4();

	uint64_t unk00;          // 00
	uint64_t unk08;          // 08
	uint64_t unk10;          // 10
	uint64_t count;          // 18
	VectorEntry entries[1];  // 20 (count entries)
};

void VectorEntryTable::bnet_impl_FixedVector_ClearStaticBuffer_BSModsManager_4()
{
	for (uint64_t i = 0; i < count; ++i)
		entries[i].values.Tidy();
}
}   // namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_BSModsManager_4

// @f4 0x142595df0
namespace ns_bnet_CallbackBind_Clone_BSModsManager {
class CallbackBind_142595df0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142595df0* m_ptr;
    void (*m_deleter)(CallbackBind_142595df0*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_BSModsManager(const CallbackBind_142595df0& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_BSModsManager(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142595df0.
class CallbackBind_142595df0
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor Clone() const;
};

// src: PC_PDB_2019 0x142595df0
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor CallbackBind_142595df0::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_BSModsManager(bnet_CallbackFactory_Create_BSModsManager(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_BSModsManager

// @f4 0x142595e50
namespace ns_bnet_CallbackBind_Clone_BSModsManager_2 {
class CallbackBind_142595e50;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_BSModsManager_2
{
public:
    ~bnet_UniquePtr_dtor_BSModsManager_2();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142595e50* m_ptr;
    void (*m_deleter)(CallbackBind_142595e50*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_BSModsManager_3(const CallbackBind_142595e50& source);
bnet_UniquePtr_dtor_BSModsManager_2 bnet_impl_UniquePtrFactory_StaticCast_BSModsManager_2(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142595e50.
class CallbackBind_142595e50
{
public:
    virtual bnet_UniquePtr_dtor_BSModsManager_2 Clone() const;
};

// src: PC_PDB_2019 0x142595e50
bnet_UniquePtr_dtor_BSModsManager_2 CallbackBind_142595e50::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_BSModsManager_2(bnet_CallbackFactory_Create_BSModsManager_3(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_BSModsManager_2

// @f4 0x142595eb0
namespace ns_bnet_CallbackBind_Clone_BSModsManager_3 {
class CallbackBind_142595eb0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_BSModsManager_3
{
public:
    ~bnet_UniquePtr_dtor_BSModsManager_3();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142595eb0* m_ptr;
    void (*m_deleter)(CallbackBind_142595eb0*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_BSModsManager_5(const CallbackBind_142595eb0& source);
bnet_UniquePtr_dtor_BSModsManager_3 bnet_impl_UniquePtrFactory_StaticCast_BSModsManager_3(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142595eb0.
class CallbackBind_142595eb0
{
public:
    virtual bnet_UniquePtr_dtor_BSModsManager_3 Clone() const;
};

// src: PC_PDB_2019 0x142595eb0
bnet_UniquePtr_dtor_BSModsManager_3 CallbackBind_142595eb0::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_BSModsManager_3(bnet_CallbackFactory_Create_BSModsManager_5(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_BSModsManager_3

// @f4 0x142595f10
namespace ns_bnet_CallbackBind_Clone_BSModsManager_4 {
class CallbackBind_142595f10;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_BSModsManager_4
{
public:
    ~bnet_UniquePtr_dtor_BSModsManager_4();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142595f10* m_ptr;
    void (*m_deleter)(CallbackBind_142595f10*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_BSModsManager_7(const CallbackBind_142595f10& source);
bnet_UniquePtr_dtor_BSModsManager_4 bnet_impl_UniquePtrFactory_StaticCast_BSModsManager_4(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142595f10.
class CallbackBind_142595f10
{
public:
    virtual bnet_UniquePtr_dtor_BSModsManager_4 Clone() const;
};

// src: PC_PDB_2019 0x142595f10
bnet_UniquePtr_dtor_BSModsManager_4 CallbackBind_142595f10::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_BSModsManager_4(bnet_CallbackFactory_Create_BSModsManager_7(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_BSModsManager_4

// @f4 0x142595f70
namespace ns_bnet_CallbackBind_Clone_BSModsManager_5 {
class CallbackBind_142595f70;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_BSModsManager_5
{
public:
    ~bnet_UniquePtr_dtor_BSModsManager_5();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142595f70* m_ptr;
    void (*m_deleter)(CallbackBind_142595f70*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_BSModsManager_9(const CallbackBind_142595f70& source);
bnet_UniquePtr_dtor_BSModsManager_5 bnet_impl_UniquePtrFactory_StaticCast_BSModsManager_5(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142595f70.
class CallbackBind_142595f70
{
public:
    virtual bnet_UniquePtr_dtor_BSModsManager_5 Clone() const;
};

// src: PC_PDB_2019 0x142595f70
bnet_UniquePtr_dtor_BSModsManager_5 CallbackBind_142595f70::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_BSModsManager_5(bnet_CallbackFactory_Create_BSModsManager_9(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_BSModsManager_5

// @f4 0x142595fd0
namespace ns_bnet_CallbackBind_Clone_BSModsManager_6 {
namespace BSPlatform {
class BSModsManager;
}

namespace bnet {

class UgcContent;
class HttpResponseInfo;

template <class T>
class UniquePtr {
public:
    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* m_ptr;
    void (*m_deleter)(T*);
};

template <class A, class B>
class Callback {
public:
    virtual UniquePtr<Callback<A, B> > Clone() const = 0;
};

namespace _impl {
class UniquePtrFactory {
public:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& src);
};
}

class CallbackFactory {
public:
    template <class T, class Arg>
    static UniquePtr<T> Create(Arg arg);
};

template <class Cb, class Listener>
class CallbackBind : public Cb {
public:
    virtual UniquePtr<Cb> Clone() const;
};

// src: PC_PDB_2019 0x142595fd0
template <class Cb, class Listener>
UniquePtr<Cb> CallbackBind<Cb, Listener>::Clone() const {
    return _impl::UniquePtrFactory::StaticCast<Cb, CallbackBind<Cb, Listener> >(
        CallbackFactory::Create<CallbackBind<Cb, Listener>, const CallbackBind<Cb, Listener>&>(*this));
}

template UniquePtr<Callback<UniquePtr<UgcContent>, HttpResponseInfo> >
CallbackBind<Callback<UniquePtr<UgcContent>, HttpResponseInfo>, BSPlatform::BSModsManager>::Clone() const;

}
}   // namespace ns_bnet_CallbackBind_Clone_BSModsManager_6

// @f4 0x142596030
namespace ns_bnet_CallbackBind_Clone_BSModsManager_7 {
namespace BSPlatform {
class BSModsManager;
}

namespace bnet {

class UgcCreationResult;
class HttpResponseInfo;

template <class T>
class UniquePtr {
public:
    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* m_ptr;
    void (*m_deleter)(T*);
};

template <class A, class B>
class Callback {
public:
    virtual UniquePtr<Callback<A, B> > Clone() const = 0;
};

namespace _impl {
class UniquePtrFactory {
public:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& src);
};
}

class CallbackFactory {
public:
    template <class T, class Arg>
    static UniquePtr<T> Create(Arg arg);
};

template <class Cb, class Listener>
class CallbackBind : public Cb {
public:
    virtual UniquePtr<Cb> Clone() const;
};

// src: PC_PDB_2019 0x142596030
template <class Cb, class Listener>
UniquePtr<Cb> CallbackBind<Cb, Listener>::Clone() const {
    return _impl::UniquePtrFactory::StaticCast<Cb, CallbackBind<Cb, Listener> >(
        CallbackFactory::Create<CallbackBind<Cb, Listener>, const CallbackBind<Cb, Listener>&>(*this));
}

template UniquePtr<Callback<UniquePtr<UgcCreationResult>, HttpResponseInfo> >
CallbackBind<Callback<UniquePtr<UgcCreationResult>, HttpResponseInfo>, BSPlatform::BSModsManager>::Clone() const;

}
}   // namespace ns_bnet_CallbackBind_Clone_BSModsManager_7

// @f4 0x142596090
namespace ns_bnet_CallbackBind_Clone_BSModsManager_8 {
class CallbackBind_142596090;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_BSModsManager_8
{
public:
    ~bnet_UniquePtr_dtor_BSModsManager_8();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142596090* m_ptr;
    void (*m_deleter)(CallbackBind_142596090*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_BSModsManager_15(const CallbackBind_142596090& source);
bnet_UniquePtr_dtor_BSModsManager_8 bnet_impl_UniquePtrFactory_StaticCast_BSModsManager_8(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142596090.
class CallbackBind_142596090
{
public:
    virtual bnet_UniquePtr_dtor_BSModsManager_8 Clone() const;
};

// src: PC_PDB_2019 0x142596090
bnet_UniquePtr_dtor_BSModsManager_8 CallbackBind_142596090::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_BSModsManager_8(bnet_CallbackFactory_Create_BSModsManager_15(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_BSModsManager_8

// @f4 0x1425960f0
namespace ns_bnet_CallbackBind_Clone_BSModsManager_9 {
class CallbackBind_1425960f0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_BSModsManager_9
{
public:
    ~bnet_UniquePtr_dtor_BSModsManager_9();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1425960f0* m_ptr;
    void (*m_deleter)(CallbackBind_1425960f0*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_BSModsManager_17(const CallbackBind_1425960f0& source);
bnet_UniquePtr_dtor_BSModsManager_9 bnet_impl_UniquePtrFactory_StaticCast_BSModsManager_9(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1425960f0.
class CallbackBind_1425960f0
{
public:
    virtual bnet_UniquePtr_dtor_BSModsManager_9 Clone() const;
};

// src: PC_PDB_2019 0x1425960f0
bnet_UniquePtr_dtor_BSModsManager_9 CallbackBind_1425960f0::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_BSModsManager_9(bnet_CallbackFactory_Create_BSModsManager_17(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_BSModsManager_9

// @f4 0x142596150
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_BSModsManager {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
    struct _Container_base0 {
        __declspec(dllimport) void _Orphan_all();
    };
}

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* ptr);

struct VecMember : std::_Container_base0 {
    void* ptr;
    void* last;
    void* end;
};
struct Elem {
    VecMember vec;
    uint8_t post[0x48];
};

struct DynArray;
extern void std_vector_Reallocate_BSModsManager(DynArray* self, size_t count);
extern void std_vector_push_back_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char(DynArray* self, const Elem& val);

struct DynArray {
    Elem* m_first;
    Elem* m_last;
    Elem* m_end;
    size_t m_inlineSize;
    Elem m_inlineBuf[1];

    // src: reasoned name (migrate inline element buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0x2aaaaaaaaaaaaaaULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_BSModsManager(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        std_vector_push_back_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char(this, m_inlineBuf[i]);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        if (m_inlineBuf[i].vec.ptr) {
            m_inlineBuf[i].vec._Orphan_all();
            bnet_impl_detail_ToValue_ctor_helper(m_inlineBuf[i].vec.ptr);
            m_inlineBuf[i].vec.ptr = 0;
            m_inlineBuf[i].vec.last = 0;
            m_inlineBuf[i].vec.end = 0;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_BSModsManager

// @f4 0x142596240
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_BSModsManager_2 {
struct _142596240_Holder {
    uint32_t* myfirst;
    uint32_t* mylast;
    uint32_t* myend;
    size_t count;
    uint32_t items[1];

    // src: reasoned name
    void ReserveAndCopy(size_t cap);
};


extern "C" void __fastcall std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Reallocate(_142596240_Holder* self, size_t n);
extern "C" void __fastcall std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Reserve_u_int64(_142596240_Holder* self, size_t n);

// Reserves vector capacity and appends each stored item into the buffer.
void _142596240_Holder::ReserveAndCopy(size_t cap) {
    if ((size_t)(myend - myfirst) < cap) {
        if (cap > 0x3fffffffffffffffULL) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Reallocate(this, cap);
    }
    for (size_t i = 0; i < count; ++i) {
        const uint32_t* ptr = &items[i];
        uint32_t* last = mylast;
        if (ptr < last && myfirst <= ptr) {
            size_t off = ptr - myfirst;
            if (last == myend) {
                std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Reserve_u_int64(this, 1);
            }
            if (mylast) {
                *mylast = myfirst[off];
            }
        } else {
            if (last == myend) {
                std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Reserve_u_int64(this, 1);
            }
            if (mylast) {
                *mylast = *ptr;
            }
        }
        ++mylast;
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_BSModsManager_2

// @f4 0x142596330
namespace ns_bnet_detail_Optional_bool_DestroyData {
// The optional value: a flag in its second byte.
struct Optional
{
    unsigned char pad00;
    unsigned char hasData;  // 0x01
};

extern "C" bool bnet_impl_OnAssertFail(const char* expression, const char* message,
                              const char* file, uint32_t line);

static const char* const kExpression = "HasData()";
static const char* const kMessage = "Optional did not have valid data, fix the implementation!";
static const char* const kFile = "g:\\_f4\\code\\gamesln\\sdk\\bethesdanet\\bnet-sdk-cpp\\include\\Optional.h";

// Asserts that the optional still holds data, then clears the flag.
extern "C" void bnet_detail_Optional_bool_DestroyData(Optional* self)
{
    if (self->hasData == 0)
    {
        if (bnet_impl_OnAssertFail(kExpression, kMessage, kFile, 0x156))
            __debugbreak();
    }

    if (self->hasData == 0)
    {
        if (bnet_impl_OnAssertFail(kExpression, kMessage, kFile, 0x142))
            __debugbreak();
    }

    if (self->hasData == 0)
    {
        if (bnet_impl_OnAssertFail(kExpression, kMessage, kFile, 0x147))
            __debugbreak();
    }

    self->hasData = 0;
}
}   // namespace ns_bnet_detail_Optional_bool_DestroyData

// @f4 0x142596440
namespace ns_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_GetError {
// Accessor for the callback object (RTTI: bnet::Callback<bnet_std::void_t,
// bnet::HttpResponseInfo>, virtual slot 3): returns the pointer held at offset 0x18.
class Unk {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_GetError();
};

void* Unk::bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_GetError() {
    return unk18;
}
}   // namespace ns_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_GetError

// @f4 0x142596450
namespace ns_bnet_Callback_GetError_BSModsManager {
// The object whose pointer field this accessor returns.
struct LinkedObject {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
};

// Return the pointer stored at offset 0x28 of the object.
void* bnet_Callback_GetError_BSModsManager(LinkedObject* self)
{
    return self->unk28;
}
}   // namespace ns_bnet_Callback_GetError_BSModsManager

// @f4 0x142596460
namespace ns_bnet_Callback_GetError_BSModsManager_2 {
// A linked node whose forward link sits at offset 0x28.
struct LinkedObjectB {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
};

// Returns the node's link field.
void* bnet_Callback_GetError_BSModsManager_2(LinkedObjectB* self)
{
    return self->unk28;
}
}   // namespace ns_bnet_Callback_GetError_BSModsManager_2

// @f4 0x142596470
namespace ns_bnet_Callback_GetError_BSModsManager_3 {
struct Getter {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* value28;
};

void* bnet_Callback_GetError_BSModsManager_3(Getter* self) {
    return self->value28;
}
}   // namespace ns_bnet_Callback_GetError_BSModsManager_3

// @f4 0x142596480
namespace ns_bnet_Callback_GetError_BSModsManager_4 {
struct Getter {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* value28;
};

void* bnet_Callback_GetError_BSModsManager_4(Getter* self) {
    return self->value28;
}
}   // namespace ns_bnet_Callback_GetError_BSModsManager_4

// @f4 0x142596490
namespace ns_bnet_Callback_GetError_BSModsManager_5 {
struct Getter {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* value28;
};

void* bnet_Callback_GetError_BSModsManager_5(Getter* self) {
    return self->value28;
}
}   // namespace ns_bnet_Callback_GetError_BSModsManager_5

// @f4 0x1425964a0
namespace ns_bnet_Callback_GetError_BSModsManager_6 {
struct Getter {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* value28;
};

void* bnet_Callback_GetError_BSModsManager_6(Getter* self) {
    return self->value28;
}
}   // namespace ns_bnet_Callback_GetError_BSModsManager_6

// @f4 0x1425964b0
namespace ns_bnet_Callback_GetError_BSModsManager_7 {
struct Getter {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* value28;
};

void* bnet_Callback_GetError_BSModsManager_7(Getter* self) {
    return self->value28;
}
}   // namespace ns_bnet_Callback_GetError_BSModsManager_7

// @f4 0x1425964c0
namespace ns_bnet_Callback_GetError_BSModsManager_8 {
// src: RTTI (bnet::Callback<...> virtual slot); returns the member at offset 0x28.

struct UgcPagedContentListCallback {
    void* m_vftable;   // 0x00
    void* m_state;     // 0x08
    void* m_request;   // 0x10
    void* m_owner;     // 0x18
    void* m_context;   // 0x20
    void* m_result;    // 0x28
};

void* bnet_Callback_GetError_BSModsManager_8(UgcPagedContentListCallback* self) {
    return self->m_result;
}
}   // namespace ns_bnet_Callback_GetError_BSModsManager_8

// @f4 0x1425964d0
namespace ns_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_GetOperationId {
// src: reasoned name: accessor returning the pointer stored at offset 0x08.

struct UgcPagedContentListCallback {
    void* m_vftable;  // 0x00
    void* m_value;    // 0x08
};

void* bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_GetOperationId(UgcPagedContentListCallback* self) {
    return self->m_value;
}
}   // namespace ns_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_GetOperationId

// @f4 0x1425964e0
namespace ns_bnet_Callback_GetOperationId_BSModsManager {
// src: reasoned name: accessor returning the pointer stored at offset 0x08.

struct UgcPagedContentListCallback {
    void* m_vftable;  // 0x00
    void* m_value;    // 0x08
};

void* bnet_Callback_GetOperationId_BSModsManager(UgcPagedContentListCallback* self) {
    return self->m_value;
}
}   // namespace ns_bnet_Callback_GetOperationId_BSModsManager

// @f4 0x1425964f0
namespace ns_bnet_Callback_GetOperationId_BSModsManager_2 {
// src: reasoned name: accessor returning the pointer stored at offset 0x08.

struct UgcPagedContentListCallback {
    void* m_vftable;  // 0x00
    void* m_value;    // 0x08
};

void* bnet_Callback_GetOperationId_BSModsManager_2(UgcPagedContentListCallback* self) {
    return self->m_value;
}
}   // namespace ns_bnet_Callback_GetOperationId_BSModsManager_2

// @f4 0x142596500
namespace ns_bnet_Callback_GetOperationId_BSModsManager_3 {
// src: reasoned name: accessor returning the pointer stored at offset 0x08.

struct UgcPagedContentListCallback {
    void* m_vftable;  // 0x00
    void* m_value;    // 0x08
};

void* bnet_Callback_GetOperationId_BSModsManager_3(UgcPagedContentListCallback* self) {
    return self->m_value;
}
}   // namespace ns_bnet_Callback_GetOperationId_BSModsManager_3

// @f4 0x142596510
namespace ns_bnet_Callback_GetOperationId_BSModsManager_4 {
// src: reasoned name: accessor returning the pointer stored at offset 0x08.

struct UgcPagedContentListCallback {
    void* m_vftable;  // 0x00
    void* m_value;    // 0x08
};

void* bnet_Callback_GetOperationId_BSModsManager_4(UgcPagedContentListCallback* self) {
    return self->m_value;
}
}   // namespace ns_bnet_Callback_GetOperationId_BSModsManager_4

// @f4 0x142596520
namespace ns_bnet_Callback_GetOperationId_BSModsManager_5 {
// src: reasoned name: accessor returning the pointer stored at offset 0x08.

struct UgcPagedContentListCallback {
    void* m_vftable;  // 0x00
    void* m_value;    // 0x08
};

void* bnet_Callback_GetOperationId_BSModsManager_5(UgcPagedContentListCallback* self) {
    return self->m_value;
}
}   // namespace ns_bnet_Callback_GetOperationId_BSModsManager_5

// @f4 0x142596530
namespace ns_bnet_Callback_GetOperationId_BSModsManager_6 {
// src: reasoned name: accessor returning the pointer stored at offset 0x08.

struct UgcPagedContentListCallback {
    void* m_vftable;  // 0x00
    void* m_value;    // 0x08
};

void* bnet_Callback_GetOperationId_BSModsManager_6(UgcPagedContentListCallback* self) {
    return self->m_value;
}
}   // namespace ns_bnet_Callback_GetOperationId_BSModsManager_6

// @f4 0x142596540
namespace ns_bnet_Callback_GetOperationId_BSModsManager_7 {
// src: reasoned name: accessor returning the pointer stored at offset 0x08.

struct UgcPagedContentListCallback {
    void* m_vftable;  // 0x00
    void* m_value;    // 0x08
};

void* bnet_Callback_GetOperationId_BSModsManager_7(UgcPagedContentListCallback* self) {
    return self->m_value;
}
}   // namespace ns_bnet_Callback_GetOperationId_BSModsManager_7

// @f4 0x142596550
namespace ns_bnet_Callback_GetOperationId_BSModsManager_8 {
// Stand-in for the object this getter reads; only the first two pointer
// slots are known so far.
struct Unk {
    void* unk00;
    void* unk08;
};

// Returns the pointer stored in the object's second slot.
void* bnet_Callback_GetOperationId_BSModsManager_8(Unk* obj) {
    return obj->unk08;
}
}   // namespace ns_bnet_Callback_GetOperationId_BSModsManager_8

// @f4 0x142596560
namespace ns_bnet_AsyncOperationProxy_GetOperationId {
// src: reasoned name: accessor returning the pointer stored at offset 0x18.

struct Callback {
    void* m_vftable;  // 0x00
    void* m_field08;  // 0x08
    void* m_field10;  // 0x10
    void* m_owner;  // 0x18
};

void* bnet_AsyncOperationProxy_GetOperationId(Callback* self) {
    return self->m_owner;
}
}   // namespace ns_bnet_AsyncOperationProxy_GetOperationId

// @f4 0x142596570
namespace ns_bnet_UgcContent_GetProduct {
// src: reasoned name
struct Item {
    char unknown000[1];
};

// Two item pointers and inline storage.  src: reasoned name
struct Slots {
    char unknown000[0x2f0];
    Item* first;
    char unknown2f8[0x8];
    Item* other;
    char unknown308[0x8];
    Item storage;

    Item* bnet_UgcContent_GetProduct();
};

// The first item, or the inline storage when both pointers agree.
Item* Slots::bnet_UgcContent_GetProduct()
{
    return other != first ? first : &storage;
}
}   // namespace ns_bnet_UgcContent_GetProduct

// @f4 0x142596590
namespace ns_bnet_detail_Optional_bool_GetRefData_BSModsManager {
extern const char string_2700[];
extern const char string_2697[];
bool bnet_impl_OnAssertFail(const char* expression, const char* file, const char* function, int32_t line);

struct OptionalValue {
    OptionalValue* bnet_detail_Optional_bool_GetRefData_BSModsManager();

    uint8_t unk00;
    bool hasData;
};

// Asserts the value is present (twice, from two inlined accessors).
OptionalValue* OptionalValue::bnet_detail_Optional_bool_GetRefData_BSModsManager() {
    if (!hasData && bnet_impl_OnAssertFail("HasData()", string_2700, string_2697, 0x142)) {
        __debugbreak();
    }
    if (!hasData && bnet_impl_OnAssertFail("HasData()", string_2700, string_2697, 0x147)) {
        __debugbreak();
    }
    return this;
}
}   // namespace ns_bnet_detail_Optional_bool_GetRefData_BSModsManager

// @f4 0x142596600
namespace ns_bnet_detail_Optional_bool_GetRefData_BSModsManager_2 {
extern char string_2697;
extern char string_2700;

bool bnet_impl_OnAssertFail(const char* expression, const char* file, const char* message, int line);

struct DataHolder {
    uint8_t unk00;
    uint8_t hasData;
};

DataHolder* bnet_detail_Optional_bool_GetRefData_BSModsManager_2(DataHolder* holder)
{
    if (holder->hasData == 0) {
        if (bnet_impl_OnAssertFail("HasData()", &string_2700, &string_2697, 0x147)) {
            __debugbreak();
        }
    }
    return holder;
}
}   // namespace ns_bnet_detail_Optional_bool_GetRefData_BSModsManager_2

// @f4 0x1425967e0
namespace ns_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_MakePtr {
// bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_MakePtr: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result {
    Result();
    Result(const Result& a_other);

    uint64_t unk00;  // 00
};

class Object {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_MakePtr(void* a_arg1, void* a_arg2);
};

Result Object::bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_MakePtr(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace ns_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_MakePtr

// @f4 0x142596800
namespace ns_bnet_Callback_MakePtr_BSModsManager {
// bnet_Callback_MakePtr_BSModsManager: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result {
    Result();
    Result(const Result& a_other);

    uint64_t unk00;  // 00
};

class Object {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result bnet_Callback_MakePtr_BSModsManager(void* a_arg1, void* a_arg2);
};

Result Object::bnet_Callback_MakePtr_BSModsManager(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace ns_bnet_Callback_MakePtr_BSModsManager

// @f4 0x142596820
namespace ns_bnet_Callback_MakePtr_BSModsManager_2 {
// Virtual interface of the HTTP response callback; slots 0 to 4 are implemented elsewhere.
class HttpResponseCallback {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* first, void* second, void* third, int flags) = 0;
    virtual void* bnet_Callback_MakePtr_BSModsManager_2(void* first, void* second, void* third);
};

void* HttpResponseCallback::bnet_Callback_MakePtr_BSModsManager_2(void* first, void* second, void* third)
{
    Slot4(first, second, third, 0);
    return first;
}
}   // namespace ns_bnet_Callback_MakePtr_BSModsManager_2

// @f4 0x142596840
namespace ns_bnet_Callback_MakePtr_BSModsManager_3 {
// bnet_Callback_MakePtr_BSModsManager_3: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result {
    Result();
    Result(const Result& a_other);

    uint64_t unk00;  // 00
};

class Object {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result bnet_Callback_MakePtr_BSModsManager_3(void* a_arg1, void* a_arg2);
};

Result Object::bnet_Callback_MakePtr_BSModsManager_3(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace ns_bnet_Callback_MakePtr_BSModsManager_3

// @f4 0x142596860
namespace ns_bnet_Callback_MakePtr_BSModsManager_4 {
// bnet_Callback_MakePtr_BSModsManager_4: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result {
    Result();
    Result(const Result& a_other);

    uint64_t unk00;  // 00
};

class Object {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result bnet_Callback_MakePtr_BSModsManager_4(void* a_arg1, void* a_arg2);
};

Result Object::bnet_Callback_MakePtr_BSModsManager_4(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace ns_bnet_Callback_MakePtr_BSModsManager_4

// @f4 0x142596880
namespace ns_bnet_Callback_MakePtr_BSModsManager_5 {
// bnet_Callback_MakePtr_BSModsManager_5: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result {
    Result();
    Result(const Result& a_other);

    uint64_t unk00;  // 00
};

class Object {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result bnet_Callback_MakePtr_BSModsManager_5(void* a_arg1, void* a_arg2);
};

Result Object::bnet_Callback_MakePtr_BSModsManager_5(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace ns_bnet_Callback_MakePtr_BSModsManager_5

// @f4 0x1425968a0
namespace ns_bnet_Callback_MakePtr_BSModsManager_6 {
// bnet_Callback_MakePtr_BSModsManager_6: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result {
    Result();
    Result(const Result& a_other);

    uint64_t unk00;  // 00
};

class Object {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result bnet_Callback_MakePtr_BSModsManager_6(void* a_arg1, void* a_arg2);
};

Result Object::bnet_Callback_MakePtr_BSModsManager_6(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace ns_bnet_Callback_MakePtr_BSModsManager_6

// @f4 0x1425968c0
namespace ns_bnet_Callback_MakePtr_BSModsManager_7 {
// bnet_Callback_MakePtr_BSModsManager_7: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result {
    Result();
    Result(const Result& a_other);

    uint64_t unk00;  // 00
};

class Object {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result bnet_Callback_MakePtr_BSModsManager_7(void* a_arg1, void* a_arg2);
};

Result Object::bnet_Callback_MakePtr_BSModsManager_7(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace ns_bnet_Callback_MakePtr_BSModsManager_7

// @f4 0x1425968e0
namespace ns_bnet_Callback_MakePtr_BSModsManager_8 {
// bnet_Callback_MakePtr_BSModsManager_8: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result {
    Result();
    Result(const Result& a_other);

    uint64_t unk00;  // 00
};

class Object {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result bnet_Callback_MakePtr_BSModsManager_8(void* a_arg1, void* a_arg2);
};

Result Object::bnet_Callback_MakePtr_BSModsManager_8(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace ns_bnet_Callback_MakePtr_BSModsManager_8

// @f4 0x142596900
namespace ns_bnet_CallbackBind_MakePtr_BSModsManager {
class CallbackBind_142596900;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142596900* m_ptr;
    void (*m_deleter)(CallbackBind_142596900*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_BSModsManager_2(CallbackBind_142596900& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_BSModsManager(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142596900.
class CallbackBind_142596900
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor MakePtr();
};

// src: PC_PDB_2019 0x142596900
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor CallbackBind_142596900::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_BSModsManager(bnet_CallbackFactory_Create_BSModsManager_2(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_BSModsManager

// @f4 0x142596960
namespace ns_bnet_CallbackBind_MakePtr_BSModsManager_2 {
class CallbackBind_142596960;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_BSModsManager_2
{
public:
    ~bnet_UniquePtr_dtor_BSModsManager_2();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142596960* m_ptr;
    void (*m_deleter)(CallbackBind_142596960*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_BSModsManager_4(CallbackBind_142596960& source);
bnet_UniquePtr_dtor_BSModsManager_2 bnet_impl_UniquePtrFactory_StaticCast_BSModsManager_2(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142596960.
class CallbackBind_142596960
{
public:
    virtual bnet_UniquePtr_dtor_BSModsManager_2 MakePtr();
};

// src: PC_PDB_2019 0x142596960
bnet_UniquePtr_dtor_BSModsManager_2 CallbackBind_142596960::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_BSModsManager_2(bnet_CallbackFactory_Create_BSModsManager_4(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_BSModsManager_2

// @f4 0x1425969c0
namespace ns_bnet_CallbackBind_MakePtr_BSModsManager_3 {
class CallbackBind_1425969c0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_BSModsManager_3
{
public:
    ~bnet_UniquePtr_dtor_BSModsManager_3();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1425969c0* m_ptr;
    void (*m_deleter)(CallbackBind_1425969c0*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_BSModsManager_6(CallbackBind_1425969c0& source);
bnet_UniquePtr_dtor_BSModsManager_3 bnet_impl_UniquePtrFactory_StaticCast_BSModsManager_3(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1425969c0.
class CallbackBind_1425969c0
{
public:
    virtual bnet_UniquePtr_dtor_BSModsManager_3 MakePtr();
};

// src: PC_PDB_2019 0x1425969c0
bnet_UniquePtr_dtor_BSModsManager_3 CallbackBind_1425969c0::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_BSModsManager_3(bnet_CallbackFactory_Create_BSModsManager_6(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_BSModsManager_3

// @f4 0x142596a20
namespace ns_bnet_CallbackBind_MakePtr_BSModsManager_4 {
class CallbackBind_142596a20;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_BSModsManager_4
{
public:
    ~bnet_UniquePtr_dtor_BSModsManager_4();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142596a20* m_ptr;
    void (*m_deleter)(CallbackBind_142596a20*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_BSModsManager_8(CallbackBind_142596a20& source);
bnet_UniquePtr_dtor_BSModsManager_4 bnet_impl_UniquePtrFactory_StaticCast_BSModsManager_4(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142596a20.
class CallbackBind_142596a20
{
public:
    virtual bnet_UniquePtr_dtor_BSModsManager_4 MakePtr();
};

// src: PC_PDB_2019 0x142596a20
bnet_UniquePtr_dtor_BSModsManager_4 CallbackBind_142596a20::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_BSModsManager_4(bnet_CallbackFactory_Create_BSModsManager_8(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_BSModsManager_4

// @f4 0x142596a80
namespace ns_bnet_CallbackBind_MakePtr_BSModsManager_5 {
class CallbackBind_142596a80;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_BSModsManager_5
{
public:
    ~bnet_UniquePtr_dtor_BSModsManager_5();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142596a80* m_ptr;
    void (*m_deleter)(CallbackBind_142596a80*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_BSModsManager_10(CallbackBind_142596a80& source);
bnet_UniquePtr_dtor_BSModsManager_5 bnet_impl_UniquePtrFactory_StaticCast_BSModsManager_5(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142596a80.
class CallbackBind_142596a80
{
public:
    virtual bnet_UniquePtr_dtor_BSModsManager_5 MakePtr();
};

// src: PC_PDB_2019 0x142596a80
bnet_UniquePtr_dtor_BSModsManager_5 CallbackBind_142596a80::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_BSModsManager_5(bnet_CallbackFactory_Create_BSModsManager_10(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_BSModsManager_5

// @f4 0x142596ae0
namespace ns_bnet_CallbackBind_MakePtr_BSModsManager_6 {
namespace BSPlatform {
class BSModsManager;
}

namespace bnet {

class UgcContent;
class HttpResponseInfo;

template <class T>
class UniquePtr {
public:
    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* m_ptr;
    void (*m_deleter)(T*);
};

template <class A, class B>
class Callback {
public:
    virtual UniquePtr<Callback<A, B> > MakePtr() = 0;
};

namespace _impl {
class UniquePtrFactory {
public:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& src);
};
}

class CallbackFactory {
public:
    template <class T, class Arg>
    static UniquePtr<T> Create(Arg&& arg);
};

template <class Cb, class Listener>
class CallbackBind : public Cb {
public:
    virtual UniquePtr<Cb> MakePtr();
};

// src: PC_PDB_2019 0x142596ae0
template <class Cb, class Listener>
UniquePtr<Cb> CallbackBind<Cb, Listener>::MakePtr() {
    return _impl::UniquePtrFactory::StaticCast<Cb, CallbackBind<Cb, Listener> >(
        CallbackFactory::Create<CallbackBind<Cb, Listener>, CallbackBind<Cb, Listener> >(
            static_cast<CallbackBind<Cb, Listener>&&>(*this)));
}

template UniquePtr<Callback<UniquePtr<UgcContent>, HttpResponseInfo> >
CallbackBind<Callback<UniquePtr<UgcContent>, HttpResponseInfo>, BSPlatform::BSModsManager>::MakePtr();

}
}   // namespace ns_bnet_CallbackBind_MakePtr_BSModsManager_6

// @f4 0x142596b40
namespace ns_bnet_CallbackBind_MakePtr_BSModsManager_7 {
namespace BSPlatform {
class BSModsManager;
}

namespace bnet {

class UgcCreationResult;
class HttpResponseInfo;

template <class T>
class UniquePtr {
public:
    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* m_ptr;
    void (*m_deleter)(T*);
};

template <class A, class B>
class Callback {
public:
    virtual UniquePtr<Callback<A, B> > MakePtr() = 0;
};

namespace _impl {
class UniquePtrFactory {
public:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& src);
};
}

class CallbackFactory {
public:
    template <class T, class Arg>
    static UniquePtr<T> Create(Arg&& arg);
};

template <class Cb, class Listener>
class CallbackBind : public Cb {
public:
    virtual UniquePtr<Cb> MakePtr();
};

// src: PC_PDB_2019 0x142596b40
template <class Cb, class Listener>
UniquePtr<Cb> CallbackBind<Cb, Listener>::MakePtr() {
    return _impl::UniquePtrFactory::StaticCast<Cb, CallbackBind<Cb, Listener> >(
        CallbackFactory::Create<CallbackBind<Cb, Listener>, CallbackBind<Cb, Listener> >(
            static_cast<CallbackBind<Cb, Listener>&&>(*this)));
}

template UniquePtr<Callback<UniquePtr<UgcCreationResult>, HttpResponseInfo> >
CallbackBind<Callback<UniquePtr<UgcCreationResult>, HttpResponseInfo>, BSPlatform::BSModsManager>::MakePtr();

}
}   // namespace ns_bnet_CallbackBind_MakePtr_BSModsManager_7

// @f4 0x142596ba0
namespace ns_bnet_CallbackBind_MakePtr_BSModsManager_8 {
class CallbackBind_142596ba0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_BSModsManager_8
{
public:
    ~bnet_UniquePtr_dtor_BSModsManager_8();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142596ba0* m_ptr;
    void (*m_deleter)(CallbackBind_142596ba0*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_BSModsManager_16(CallbackBind_142596ba0& source);
bnet_UniquePtr_dtor_BSModsManager_8 bnet_impl_UniquePtrFactory_StaticCast_BSModsManager_8(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142596ba0.
class CallbackBind_142596ba0
{
public:
    virtual bnet_UniquePtr_dtor_BSModsManager_8 MakePtr();
};

// src: PC_PDB_2019 0x142596ba0
bnet_UniquePtr_dtor_BSModsManager_8 CallbackBind_142596ba0::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_BSModsManager_8(bnet_CallbackFactory_Create_BSModsManager_16(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_BSModsManager_8

// @f4 0x142596c00
namespace ns_bnet_CallbackBind_MakePtr_BSModsManager_9 {
class CallbackBind_142596c00;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_BSModsManager_9
{
public:
    ~bnet_UniquePtr_dtor_BSModsManager_9();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142596c00* m_ptr;
    void (*m_deleter)(CallbackBind_142596c00*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_BSModsManager_18(CallbackBind_142596c00& source);
bnet_UniquePtr_dtor_BSModsManager_9 bnet_impl_UniquePtrFactory_StaticCast_BSModsManager_9(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142596c00.
class CallbackBind_142596c00
{
public:
    virtual bnet_UniquePtr_dtor_BSModsManager_9 MakePtr();
};

// src: PC_PDB_2019 0x142596c00
bnet_UniquePtr_dtor_BSModsManager_9 CallbackBind_142596c00::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_BSModsManager_9(bnet_CallbackFactory_Create_BSModsManager_18(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_BSModsManager_9

// @f4 0x142596c70
namespace ns_bnet_Callback_MoveData_BSModsManager {
namespace bnet
{
namespace _impl
{
template <class T> struct StdAllocator { };
template <int N, int A, int B, class Alloc> struct FixedString { char data[N]; };
template <class T, int N, int A, class Alloc> struct FixedVector { T items[N]; };
}

template <class U>
inline U&& Move(U& u) { return static_cast<U&&>(u); }

template <class T>
class UniquePtr
{
public:
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}
    __forceinline void Take(UniquePtr& other)
    {
        auto takenDeleter = other.m_deleter;
        other.m_deleter = 0;
        m_deleter = takenDeleter;
        auto takenPtr = other.m_ptr;
        other.m_ptr = 0;
        m_ptr = takenPtr;
    }
    ~UniquePtr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }
    void Reset()
    {
        if (m_deleter)
            m_deleter(m_ptr);
        m_ptr = 0;
    }

    T* m_ptr;
    Deleter m_deleter;
};

struct HttpResponseInfo { char pad[0x420]; };

template <class T, class S>
class Callback
{
public:
    T&& MoveData();

    void* vtable;
    uint64_t m_operationId;     // 0x08
    bool m_dataSet;             // 0x10
    T m_data;                   // 0x18
};

typedef _impl::FixedString<10, 1, 1, _impl::StdAllocator<char> > Str;
typedef _impl::FixedVector<Str, 16, 1, _impl::StdAllocator<Str> > Vec;

// src: PC_PDB_2019 0x142596c70
template <>
UniquePtr<const Vec>&& Callback<UniquePtr<const Vec>, HttpResponseInfo>::MoveData()
{
    if (!m_dataSet)
    {
        UniquePtr<const Vec> old;
        old.Take(m_data);
        old.Reset();
    }
    return Move(m_data);
}
}
}   // namespace ns_bnet_Callback_MoveData_BSModsManager

// @f4 0x142596cd0
namespace ns_bnet_Callback_MoveData_BSModsManager_2 {
// src: PC_PDB_2019 0x142596cd0
// A Bethesda.net callback object's data accessor: when no data has been set it first clears the owning pointer
// (pointer and custom deleter moved into a local, released through the deleter, destructor runs it once more on
// null), then returns a reference to the owned pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x10];
	bool dataSet;
	char pad2[7];
	DeleterPtrStub owned;
};

DeleterPtrStub *bnet_Callback_MoveData_BSModsManager(CallbackStub *self)
{
	if (!self->dataSet) {
		DeleterPtrStub local;
		local.deleter = Take(self->owned.deleter);
		local.ptr = Take(self->owned.ptr);
		local.reset();
	}
	return &self->owned;
}
}   // namespace ns_bnet_Callback_MoveData_BSModsManager_2

// @f4 0x142596d30
namespace ns_bnet_Callback_MoveData_BSModsManager_3 {
// src: PC_PDB_2019 0x142596d30
// A Bethesda.net callback object's data accessor: when no data has been set it first clears the owning pointer
// (pointer and custom deleter moved into a local, released through the deleter, destructor runs it once more on
// null), then returns a reference to the owned pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x10];
	bool dataSet;
	char pad2[7];
	DeleterPtrStub owned;
};

DeleterPtrStub *bnet_Callback_MoveData_BSModsManager_2(CallbackStub *self)
{
	if (!self->dataSet) {
		DeleterPtrStub local;
		local.deleter = Take(self->owned.deleter);
		local.ptr = Take(self->owned.ptr);
		local.reset();
	}
	return &self->owned;
}
}   // namespace ns_bnet_Callback_MoveData_BSModsManager_3

// @f4 0x142596d90
namespace ns_bnet_Callback_MoveData_BSModsManager_4 {
// src: PC_PDB_2019 0x142596d90
// A Bethesda.net callback object's data accessor: when no data has been set it first clears the owning pointer
// (pointer and custom deleter moved into a local, released through the deleter, destructor runs it once more on
// null), then returns a reference to the owned pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x10];
	bool dataSet;
	char pad2[7];
	DeleterPtrStub owned;
};

DeleterPtrStub *bnet_Callback_MoveData_BSModsManager_3(CallbackStub *self)
{
	if (!self->dataSet) {
		DeleterPtrStub local;
		local.deleter = Take(self->owned.deleter);
		local.ptr = Take(self->owned.ptr);
		local.reset();
	}
	return &self->owned;
}
}   // namespace ns_bnet_Callback_MoveData_BSModsManager_4

// @f4 0x142596df0
namespace ns_bnet_Callback_MoveData_BSModsManager_5 {
namespace bnet
{
struct UgcContent;

template <class U>
inline U&& Move(U& u) { return static_cast<U&&>(u); }

template <class T>
class UniquePtr
{
public:
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}
    __forceinline void Take(UniquePtr& other)
    {
        auto takenDeleter = other.m_deleter;
        other.m_deleter = 0;
        m_deleter = takenDeleter;
        auto takenPtr = other.m_ptr;
        other.m_ptr = 0;
        m_ptr = takenPtr;
    }
    ~UniquePtr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }
    void Reset()
    {
        if (m_deleter)
            m_deleter(m_ptr);
        m_ptr = 0;
    }

    T* m_ptr;
    Deleter m_deleter;
};

struct HttpResponseInfo { char pad[0x420]; };

template <class T, class S>
class Callback
{
public:
    T&& MoveData();

    void* vtable;
    uint64_t m_operationId;     // 0x08
    bool m_dataSet;             // 0x10
    T m_data;                   // 0x18
};

// src: PC_PDB_2019 0x142596df0
template <>
UniquePtr<UgcContent>&& Callback<UniquePtr<UgcContent>, HttpResponseInfo>::MoveData()
{
    if (!m_dataSet)
    {
        UniquePtr<UgcContent> old;
        old.Take(m_data);
        old.Reset();
    }
    return Move(m_data);
}
}
}   // namespace ns_bnet_Callback_MoveData_BSModsManager_5

// @f4 0x142596e50
namespace ns_bnet_Callback_MoveData_BSModsManager_6 {
// src: PC_PDB_2019 0x142596e50
// A Bethesda.net callback object's data accessor: when no data has been set it first clears the owning pointer
// (pointer and custom deleter moved into a local, released through the deleter, destructor runs it once more on
// null), then returns a reference to the owned pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x10];
	bool dataSet;
	char pad2[7];
	DeleterPtrStub owned;
};

DeleterPtrStub *bnet_Callback_MoveData_BSModsManager_4(CallbackStub *self)
{
	if (!self->dataSet) {
		DeleterPtrStub local;
		local.deleter = Take(self->owned.deleter);
		local.ptr = Take(self->owned.ptr);
		local.reset();
	}
	return &self->owned;
}
}   // namespace ns_bnet_Callback_MoveData_BSModsManager_6

// @f4 0x142596eb0
namespace ns_bnet_Callback_MoveData_BSModsManager_7 {
// src: PC_PDB_2019 0x142596eb0
// A Bethesda.net callback object's data accessor: when no data has been set it first clears the owning pointer
// (pointer and custom deleter moved into a local, released through the deleter, destructor runs it once more on
// null), then returns a reference to the owned pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x10];
	bool dataSet;
	char pad2[7];
	DeleterPtrStub owned;
};

DeleterPtrStub *bnet_Callback_MoveData_BSModsManager_5(CallbackStub *self)
{
	if (!self->dataSet) {
		DeleterPtrStub local;
		local.deleter = Take(self->owned.deleter);
		local.ptr = Take(self->owned.ptr);
		local.reset();
	}
	return &self->owned;
}
}   // namespace ns_bnet_Callback_MoveData_BSModsManager_7

// @f4 0x142596f10
namespace ns_bnet_Callback_MoveData_BSModsManager_8 {
// src: PC_PDB_2019 0x142596f10
// A Bethesda.net callback object's data accessor: when no data has been set it first clears the owning pointer
// (pointer and custom deleter moved into a local, released through the deleter, destructor runs it once more on
// null), then returns a reference to the owned pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x10];
	bool dataSet;
	char pad2[7];
	DeleterPtrStub owned;
};

DeleterPtrStub *bnet_Callback_MoveData_BSModsManager_6(CallbackStub *self)
{
	if (!self->dataSet) {
		DeleterPtrStub local;
		local.deleter = Take(self->owned.deleter);
		local.ptr = Take(self->owned.ptr);
		local.reset();
	}
	return &self->owned;
}
}   // namespace ns_bnet_Callback_MoveData_BSModsManager_8

// @f4 0x142596f70
namespace ns_bnet_impl_Observable_OnObserverDestruction {
struct Lock
{
    char pad00[0x10];
    char lock10[8];
};

void bnet_impl_Mutex_lock(void* lock) throw();
void bnet_impl_Mutex_unlock(void* lock) throw();

struct Obj
{
    void bnet_impl_Observable_OnObserverDestruction();
    char pad00[0x10];
    void* field10;
    Lock* guard;     // 0x18
};

void Obj::bnet_impl_Observable_OnObserverDestruction()
{
    Lock* g = guard;
    if (g)
        bnet_impl_Mutex_lock(&g->lock10);
    field10 = 0;
    if (g)
        bnet_impl_Mutex_unlock(&g->lock10);
}
}   // namespace ns_bnet_impl_Observable_OnObserverDestruction

// @f4 0x142596fb0
namespace ns_bnet_PlatformEnumToString {
bool bnet_impl_OnAssertFail(const char* expression, const char* message, const char* file, int32_t line);

enum Platform
{
    kAndroid,
    kXboxOne,
    kPlayStation4,
    kWindows,
    kIOS,
    kLinux,
    kBethesdaNet,
    kNintendoNetwork,
    kUnspecified
};

const char* bnet_PlatformEnumToString(Platform platform)
{
    switch (platform)
    {
        case kAndroid: return "ANDROID";
        case kXboxOne: return "XB1";
        case kPlayStation4: return "PS4";
        case kWindows: return "WINDOWS";
        case kIOS: return "iOS";
        case kLinux: return "LINUX";
        case kBethesdaNet: return "BNET";
        case kNintendoNetwork: return "NINTENDONETWORK";
        case kUnspecified: break;
        default:
            if (bnet_impl_OnAssertFail("false", "Invalid platform specified",
                              "g:\\_f4\\code\\gamesln\\sdk\\bethesdanet\\bnet-sdk-cpp\\include\\Platform.h", 83))
            {
                __debugbreak();
            }
            break;
    }
    return "";
}
}   // namespace ns_bnet_PlatformEnumToString

// @f4 0x1425970d0
namespace ns_BSPlatform_BSSearchParams_QSearchOrder {
// Same code as 0x14014c150 (matched). Original name unknown.

int BSPlatform_BSSearchParams_QSearchOrder(int* record)
{
    return record[2];
}
}   // namespace ns_BSPlatform_BSSearchParams_QSearchOrder

// @f4 0x142597100
namespace ns_bnet_impl_Observer_Release {
namespace bnet
{

enum BNetError
{
};

namespace _impl
{

class Mutex;
class SharedMutex;
class AsyncOperation;

void bnet_impl_Mutex_lock(Mutex *mutex);
void bnet_impl_Mutex_unlock(Mutex *mutex);

// The game's allocator entry points live in a table of function pointers.
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void *block);

class Mutex
{
public:
    void lock() { bnet_impl_Mutex_lock(this); }
    void unlock() { bnet_impl_Mutex_unlock(this); }

private:
    unsigned char m_criticalSection[0x28];
};

class RefCount
{
public:
    // Virtual destructor slot: the object is torn down, then its block is returned separately.
    virtual void dtr_RefCount(unsigned int flags); // src: PDB 1.10.155

    std::atomic<int> m_counter;
};

class SharedMutex : public RefCount
{
public:
    Mutex m_mutex;
};

// Holds a shared mutex for the duration of a scope.
template <class T>
class ScopedMutex
{
public:
    explicit ScopedMutex(T *mutex) : m_mutex(mutex)
    {
        if (m_mutex != nullptr)
            m_mutex->m_mutex.lock();
    }

    ~ScopedMutex()
    {
        if (m_mutex != nullptr)
            m_mutex->m_mutex.unlock();
    }

private:
    T *m_mutex;
};

class AsyncOperation
{
public:
    virtual void Cancel();
    virtual float GetProgress();
    virtual ~AsyncOperation();

    unsigned __int64 m_operationId;
};

template <class T, class E>
class Observable;

template <class O>
class Observer
{
public:
    void Release();

    O *m_observable;
    BNetError m_terminationState;
    SharedMutex *m_mutex;
};

template <class T, class E>
class Observable : public T
{
public:
    Observer<Observable<T, E> > *m_observer;
    SharedMutex *m_mutex;
    E m_terminationState;
};

typedef Observable<AsyncOperation, BNetError> AsyncObservable;
typedef Observer<AsyncObservable> AsyncObserver;

// src: PC_PDB_2019 0x142597100
void AsyncObserver::Release()
{
    if (m_mutex != nullptr)
    {
        {
            ScopedMutex<SharedMutex> lock(m_mutex);
            AsyncObservable *observable = m_observable;
            if (observable != nullptr)
            {
                ScopedMutex<SharedMutex> observableLock(observable->m_mutex);
                observable->m_observer = nullptr;
            }
            m_observable = nullptr;
        }
        SharedMutex *mutex = m_mutex;
        if (--mutex->m_counter <= 0 && mutex != nullptr)
        {
            mutex->dtr_RefCount(0);
            bnet_impl_detail_ToValue_ctor_helper(mutex);
        }
        m_mutex = nullptr;
    }
}

} // namespace _impl
} // namespace bnet
}   // namespace ns_bnet_impl_Observer_Release

// @f4 0x1425971c0
namespace ns_bnet_impl_RefCount_Release {
extern "C" long _InterlockedDecrement(long* value);

struct Object
{
    virtual void unknown000(int flag);
    long refCount;
};

extern "C" void (*bnet_impl_detail_ToValue_ctor_helper)(Object* object);

void bnet_impl_RefCount_Release(Object* object)
{
    if (_InterlockedDecrement(&object->refCount) > 0)
        return;
    if (object != NULL)
    {
        object->unknown000(0);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_RefCount_Release

// @f4 0x142597200
namespace ns_bnet_impl_detail_FixedString_Reset_BSModsManager {
// The C++ runtime's container base, as the game's DLL runtime exports it (iterator debugging off: no state).
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

// A byte vector laid out as the runtime's vector: first, last, end of storage.
struct ByteVector : std::_Container_base0
{
	char* m_first;  // 00
	char* m_last;   // 08
	char* m_end;    // 10

	void clear()
	{
		_Orphan_all();
		m_last = m_first;
	}
};

// A read position in the buffer: a byte pointer with an assignment.
struct ByteCursor
{
	char* m_ptr;  // 00

	ByteCursor& operator=(char* a_ptr)
	{
		m_ptr = a_ptr;
		return *this;
	}
};

// A byte buffer: the vector, a read position and a flag after it.
struct ByteBuffer
{
	ByteVector m_data;  // 00
	ByteCursor m_cursor; // 18
	bool m_flag;                  // 20

	void bnet_impl_detail_FixedString_Reset_BSModsManager();
};

// Resets the buffer: no cursor, flag clear, the vector emptied.
void ByteBuffer::bnet_impl_detail_FixedString_Reset_BSModsManager()
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
}
}   // namespace ns_bnet_impl_detail_FixedString_Reset_BSModsManager

// @f4 0x142597230
namespace ns_bnet_impl_detail_FixedString_Reset_BSModsManager_2 {
// The C++ runtime's container base, as the game's DLL runtime exports it (iterator debugging off: no state).
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

// A byte vector laid out as the runtime's vector: first, last, end of storage.
struct ByteVector : std::_Container_base0
{
	char* m_first;  // 00
	char* m_last;   // 08
	char* m_end;    // 10

	void clear()
	{
		_Orphan_all();
		m_last = m_first;
	}
};

// A read position in the buffer: a byte pointer with an assignment.
struct ByteCursor
{
	char* m_ptr;  // 00

	ByteCursor& operator=(char* a_ptr)
	{
		m_ptr = a_ptr;
		return *this;
	}
};

// A byte buffer: the vector, a read position and a flag after it.
struct ByteBuffer
{
	ByteVector m_data;  // 00
	ByteCursor m_cursor; // 18
	bool m_flag;                  // 20

	void bnet_impl_detail_FixedString_Reset_BSModsManager_2();
};

// Resets the buffer: no cursor, flag clear, the vector emptied.
void ByteBuffer::bnet_impl_detail_FixedString_Reset_BSModsManager_2()
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
}
}   // namespace ns_bnet_impl_detail_FixedString_Reset_BSModsManager_2

// @f4 0x142597260
namespace ns_bnet_impl_detail_FixedString_Reset_BSModsManager_3 {
// The C++ runtime's container base, as the game's DLL runtime exports it (iterator debugging off: no state).
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

// A byte vector laid out as the runtime's vector: first, last, end of storage.
struct ByteVector : std::_Container_base0
{
	char* m_first;  // 00
	char* m_last;   // 08
	char* m_end;    // 10

	void clear()
	{
		_Orphan_all();
		m_last = m_first;
	}
};

// A read position in the buffer: a byte pointer with an assignment.
struct ByteCursor
{
	char* m_ptr;  // 00

	ByteCursor& operator=(char* a_ptr)
	{
		m_ptr = a_ptr;
		return *this;
	}
};

// A byte buffer: the vector, a read position and a flag after it.
struct ByteBuffer
{
	ByteVector m_data;  // 00
	ByteCursor m_cursor; // 18
	bool m_flag;                  // 20

	void bnet_impl_detail_FixedString_Reset_BSModsManager_3();
};

// Resets the buffer: no cursor, flag clear, the vector emptied.
void ByteBuffer::bnet_impl_detail_FixedString_Reset_BSModsManager_3()
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
}
}   // namespace ns_bnet_impl_detail_FixedString_Reset_BSModsManager_3

// @f4 0x142597290
namespace ns_bnet_impl_detail_FixedString_Reset_BSModsManager_4 {
// The C++ runtime's container base, as the game's DLL runtime exports it (iterator debugging off: no state).
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

// A byte vector laid out as the runtime's vector: first, last, end of storage.
struct ByteVector : std::_Container_base0
{
	char* m_first;  // 00
	char* m_last;   // 08
	char* m_end;    // 10

	void clear()
	{
		_Orphan_all();
		m_last = m_first;
	}
};

// A read position in the buffer: a byte pointer with an assignment.
struct ByteCursor
{
	char* m_ptr;  // 00

	ByteCursor& operator=(char* a_ptr)
	{
		m_ptr = a_ptr;
		return *this;
	}
};

// A byte buffer: the vector, a read position and a flag after it.
struct ByteBuffer
{
	ByteVector m_data;  // 00
	ByteCursor m_cursor; // 18
	bool m_flag;                  // 20

	void bnet_impl_detail_FixedString_Reset_BSModsManager_4();
};

// Resets the buffer: no cursor, flag clear, the vector emptied.
void ByteBuffer::bnet_impl_detail_FixedString_Reset_BSModsManager_4()
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
}
}   // namespace ns_bnet_impl_detail_FixedString_Reset_BSModsManager_4

// @f4 0x1425972c0
namespace ns_bnet_impl_detail_FixedString_Reset_BSModsManager_5 {
// The C++ runtime's container base, as the game's DLL runtime exports it (iterator debugging off: no state).
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

// A byte vector laid out as the runtime's vector: first, last, end of storage.
struct ByteVector : std::_Container_base0
{
	char* m_first;  // 00
	char* m_last;   // 08
	char* m_end;    // 10

	void clear()
	{
		_Orphan_all();
		m_last = m_first;
	}
};

// A read position in the buffer: a byte pointer with an assignment.
struct ByteCursor
{
	char* m_ptr;  // 00

	ByteCursor& operator=(char* a_ptr)
	{
		m_ptr = a_ptr;
		return *this;
	}
};

// A byte buffer: the vector, a read position and a flag after it.
struct ByteBuffer
{
	ByteVector m_data;  // 00
	ByteCursor m_cursor; // 18
	bool m_flag;                  // 20

	void bnet_impl_detail_FixedString_Reset_BSModsManager_5();
};

// Resets the buffer: no cursor, flag clear, the vector emptied.
void ByteBuffer::bnet_impl_detail_FixedString_Reset_BSModsManager_5()
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
}
}   // namespace ns_bnet_impl_detail_FixedString_Reset_BSModsManager_5

// @f4 0x1425972f0
namespace ns_bnet_impl_detail_FixedString_Reset_BSModsManager_6 {
// The C++ runtime's container base, as the game's DLL runtime exports it (iterator debugging off: no state).
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

// A byte vector laid out as the runtime's vector: first, last, end of storage.
struct ByteVector : std::_Container_base0
{
	char* m_first;  // 00
	char* m_last;   // 08
	char* m_end;    // 10

	void clear()
	{
		_Orphan_all();
		m_last = m_first;
	}
};

// A read position in the buffer: a byte pointer with an assignment.
struct ByteCursor
{
	char* m_ptr;  // 00

	ByteCursor& operator=(char* a_ptr)
	{
		m_ptr = a_ptr;
		return *this;
	}
};

// A byte buffer: the vector, a read position and a flag after it.
struct ByteBuffer
{
	ByteVector m_data;  // 00
	ByteCursor m_cursor; // 18
	bool m_flag;                  // 20

	void bnet_impl_detail_FixedString_Reset_BSModsManager_6();
};

// Resets the buffer: no cursor, flag clear, the vector emptied.
void ByteBuffer::bnet_impl_detail_FixedString_Reset_BSModsManager_6()
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
}
}   // namespace ns_bnet_impl_detail_FixedString_Reset_BSModsManager_6

// @f4 0x142597320
namespace ns_bnet_impl_detail_FixedString_Reset_BSModsManager_7 {
// The C++ runtime's container base, as the game's DLL runtime exports it (iterator debugging off: no state).
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

// A byte vector laid out as the runtime's vector: first, last, end of storage.
struct ByteVector : std::_Container_base0
{
	char* m_first;  // 00
	char* m_last;   // 08
	char* m_end;    // 10

	void clear()
	{
		_Orphan_all();
		m_last = m_first;
	}
};

// A read position in the buffer: a byte pointer with an assignment.
struct ByteCursor
{
	char* m_ptr;  // 00

	ByteCursor& operator=(char* a_ptr)
	{
		m_ptr = a_ptr;
		return *this;
	}
};

// A byte buffer: the vector, a read position and a flag after it.
struct ByteBuffer
{
	ByteVector m_data;  // 00
	ByteCursor m_cursor; // 18
	bool m_flag;                  // 20

	void bnet_impl_detail_FixedString_Reset_BSModsManager_7();
};

// Resets the buffer: no cursor, flag clear, the vector emptied.
void ByteBuffer::bnet_impl_detail_FixedString_Reset_BSModsManager_7()
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
}
}   // namespace ns_bnet_impl_detail_FixedString_Reset_BSModsManager_7

// @f4 0x142597350
namespace ns_bnet_detail_UgcAuthorFilterInfo_SetAuthorName {
namespace std {
// The container base of the standard vector (internal MSVC type).  src: reasoned name
class _Container_base0 {
public:
    __declspec(dllimport) void _Orphan_all();
};
}

// The object holding the container.  src: reasoned name
struct Container {
    void* begin;     // +0x00
    void* end;       // +0x08
    char pad10[0x08];
    void* field18;   // +0x18
    uint8_t field20; // +0x20
};

void bnet_impl_detail_FixedString_Append_BSModsManager_9(void* self, void* arg);

// Resets the container and forwards to the assignment helper.  src: reasoned name
void bnet_detail_UgcAuthorFilterInfo_SetAuthorName(Container* self, void* arg)
{
    void*& slot = self->field18;
    slot = NULL;
    self->field20 = 0;

    ((std::_Container_base0*)self)->_Orphan_all();

    self->end = self->begin;
    bnet_impl_detail_FixedString_Append_BSModsManager_9(self, arg);
}
}   // namespace ns_bnet_detail_UgcAuthorFilterInfo_SetAuthorName

// @f4 0x142597390
namespace ns_bnet_UgcEditInfo_SetDescription {
struct FixedString512
{
    char* pBegin;
    char* pEnd;
    char* pCapacity;
    uint64_t uiLength;
    char acBuffer[512];
};

extern void (*imp_Orphan_all_Container_base0_std_QEAAXXZ)(FixedString512* apContainer);
void bnet_impl_detail_FixedString_Append_BSModsManager_5(FixedString512* apString, const char* apText);

namespace bnet {
class UgcEditInfo
{
public:
    void SetDescription(const char* description);

    char pad0[0xa8];
    FixedString512 kDescription;
    bool bDescriptionSet;
};

// src: PC_PDB_2019 0x142597390
void UgcEditInfo::SetDescription(const char* description)
{
    FixedString512* pString = &kDescription;
    pString->uiLength = 0;
    pString->acBuffer[0] = 0;
    imp_Orphan_all_Container_base0_std_QEAAXXZ(pString);
    pString->pEnd = pString->pBegin;
    bnet_impl_detail_FixedString_Append_BSModsManager_5(pString, description);
    bDescriptionSet = true;
}
}
}   // namespace ns_bnet_UgcEditInfo_SetDescription

// @f4 0x1425973f0
namespace ns_bnet_detail_UgcFilterInfo_SetPlatform {
namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
enum Platform {};
const char* PlatformEnumToString(Platform platform);
}

struct CharVector : public std::_Container_base0 {
    void clear() { _Orphan_all(); _Mylast = _Myfirst; }

    char* _Myfirst;     // 0x00
    char* _Mylast;      // 0x08
    char* _Myend;       // 0x10
};

struct FixedString10 {
    void bnet_impl_detail_FixedString_Append_BSModsManager(const char* text);

    CharVector m_data;   // 0x00
    uint64_t m_length;             // 0x18
    char m_buffer[16];             // 0x20
};

struct UgcFilterInfo_1425973f0 {
    void bnet_detail_UgcFilterInfo_SetPlatform(bnet::Platform platform);

    uint8_t pad00[0x1180];
    FixedString10 m_platform;    // 0x1180
};

// src: PC_PDB_2019 0x1425973f0 (bnet::_detail::UgcFilterInfo::SetPlatform)
void UgcFilterInfo_1425973f0::bnet_detail_UgcFilterInfo_SetPlatform(bnet::Platform platform)
{
    const char* text = bnet::PlatformEnumToString(platform);
    FixedString10& s = m_platform;
    s.m_length = 0;
    s.m_buffer[0] = 0;
    s.m_data.clear();
    s.bnet_impl_detail_FixedString_Append_BSModsManager(text);
}
}   // namespace ns_bnet_detail_UgcFilterInfo_SetPlatform

// @f4 0x142597440
namespace ns_bnet_detail_UgcFilterInfo_SetProduct {
extern "C" void* imp_Orphan_all_Container_base0_std_QEAAXXZ;
extern "C" void bnet_impl_detail_FixedString_Append_BSModsManager_11(void* self, void* arg);

struct Container {
    void* unk00;
    void* unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

extern "C" void bnet_detail_UgcFilterInfo_SetProduct(void* self, void* arg)
{
    Container* c = reinterpret_cast<Container*>(reinterpret_cast<uint8_t*>(self) + 0x11B0);
    c->unk18 = 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    c->unk20 = 0;
    reinterpret_cast<void(__fastcall*)(void*)>(imp_Orphan_all_Container_base0_std_QEAAXXZ)(c);
    c->unk08 = c->unk00;
    bnet_impl_detail_FixedString_Append_BSModsManager_11(c, arg);
}
}   // namespace ns_bnet_detail_UgcFilterInfo_SetProduct

// @f4 0x142597490
namespace ns_bnet_UgcCreationInfo_SetProductName {
namespace std {
    struct _Container_base0 {
        __declspec(dllimport) void _Orphan_all();
    };
}

struct VectorData : std::_Container_base0 {
    void* first;
    void* last;
    uint64_t unk10;
    void* storage;
    uint8_t flag;
};

struct OwnerData {
    uint8_t unk000[0x1368];
    uint8_t active;
    uint8_t unk369[7];
    VectorData vector;
};

void bnet_impl_detail_FixedString_Append_BSModsManager_11(VectorData* self, void* arg);

void bnet_UgcCreationInfo_SetProductName(OwnerData* owner, void* arg)
{
    VectorData* vec = &owner->vector;
    owner->active = 1;
    vec->storage = 0;
    (&vec->flag)[0] = 0;
    vec->_Orphan_all();
    vec->last = vec->first;
    bnet_impl_detail_FixedString_Append_BSModsManager_11(vec, arg);
}
}   // namespace ns_bnet_UgcCreationInfo_SetProductName

// @f4 0x1425974e0
namespace ns_bnet_detail_UgcFilterInfo_SetSearchText {
extern "C" void* imp_Orphan_all_Container_base0_std_QEAAXXZ;
extern "C" void bnet_impl_detail_FixedString_Append_BSModsManager_3(void* self, void* arg);

struct Cls {
    void* data;
    void* unk08;
    uint8_t unk10[8];
    void* unk18;
    uint8_t unk20;
};

extern "C" void bnet_detail_UgcFilterInfo_SetSearchText(Cls* self, void* arg)
{
    self->unk18 = 0;
    (&self->unk20)[0] = 0;
    reinterpret_cast<void(__fastcall*)(void*)>(imp_Orphan_all_Container_base0_std_QEAAXXZ)(self);
    self->unk08 = self->data;
    bnet_impl_detail_FixedString_Append_BSModsManager_3(self, arg);
}
}   // namespace ns_bnet_detail_UgcFilterInfo_SetSearchText

// @f4 0x142597520
namespace ns_bnet_UgcEditInfo_SetTitle {
namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}

// Vector of pointers (std::vector layout): first, last, end.
struct PtrVectorStandIn : std::_Container_base0 {
    void **first;  // +0x00
    void **last;   // +0x08
    void **end;    // +0x10

    void clear()
    {
        this->_Orphan_all();
        last = first;
    }
};

struct ListStandIn {
    PtrVectorStandIn items;  // +0x00
    size_t count;            // +0x18
    volatile bool dirty;     // +0x20
    void *unk28;             // +0x28
    void *unk30;             // +0x30
    void *unk38;             // +0x38
    void *unk40;             // +0x40
    void *unk48;             // +0x48
    void *unk50;             // +0x50
    void *unk58;             // +0x58
    void *unk60;             // +0x60
    void *unk68;             // +0x68
    void *unk70;             // +0x70
    void *unk78;             // +0x78
    void *unk80;             // +0x80
    void *unk88;             // +0x88
    void *unk90;             // +0x90
    void *unk98;             // +0x98
    bool ready;              // +0xa0
};

void bnet_impl_detail_FixedString_Append_BSModsManager_11(ListStandIn *self, void *arg);

// Empty the list, rebuild it from the argument, then mark it ready.
void bnet_UgcEditInfo_SetTitle(ListStandIn *self, void *arg)
{
    self->count = 0;
    self->dirty = false;
    self->items.clear();
    bnet_impl_detail_FixedString_Append_BSModsManager_11(self, arg);
    self->ready = true;
}
}   // namespace ns_bnet_UgcEditInfo_SetTitle

// @f4 0x1425975d0
namespace ns_BSTArray_Swap_BSModsManager {
struct Record16 {
    uint8_t unknown000[0x10];
};

struct RecordArray {
    Record16* elements;
};

void BSTArrayInternal_SwapElements(Record16* first, Record16* second, Record16* result, uint64_t size);

void BSTArray_Swap_BSModsManager(RecordArray* object, uint32_t firstIndex, uint32_t secondIndex)
{
    Record16 result;
    BSTArrayInternal_SwapElements(object->elements + firstIndex, object->elements + secondIndex, &result, sizeof(Record16));
}
}   // namespace ns_BSTArray_Swap_BSModsManager

// @f4 0x142597610
namespace ns_BSTArrayInternal_SwapItems_Swap_BSModsManager {
struct Arg;

// The helper's scratch space.  src: reasoned name
struct Scratch {
    void* value;
    void* extra;
};

void BSTArrayInternal_SwapElements(Arg* a, Arg* b, Scratch* scratch, uint32_t count);

// Forwards both arguments with scratch space and a fixed count.
void BSTArrayInternal_SwapItems_Swap_BSModsManager(Arg* a, Arg* b)
{
    Scratch scratch;
    BSTArrayInternal_SwapElements(a, b, &scratch, 16);
}
}   // namespace ns_BSTArrayInternal_SwapItems_Swap_BSModsManager

// @f4 0x142597630
namespace ns_std_vector_char_bnet_impl_StdAllocator_char_Assign_rv {
namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Swap_all(_Container_base0& right);
};
}

// A std::vector of pointers, as laid out by the C++ library.
struct PointerVector : std::_Container_base0 {
    void** first;
    void** last;
    void** end;

    void AssignMove(PointerVector& right);
};

// src: reasoned name (std::vector move assignment: takes over the other vector's storage)
void PointerVector::AssignMove(PointerVector& right)
{
    _Swap_all(right);
    first = right.first;
    last = right.last;
    end = right.end;
    right.first = 0;
    right.last = 0;
    right.end = 0;
}
}   // namespace ns_std_vector_char_bnet_impl_StdAllocator_char_Assign_rv

// @f4 0x142597740
namespace ns_std_Func_impl_Copy_BSModsManager {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x18];
	unsigned __int64 u38;
	char pad40[0x8];
};
extern void* std_Func_impl_vftable_164[];

Object* std_Func_impl_Copy_BSModsManager(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		apWhere = MemoryManager_Instance_cbuffer.Allocate(0x48, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = std_Func_impl_vftable_164;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	pObject->u38 = apThis->u38;
	return pObject;
}
}   // namespace ns_std_Func_impl_Copy_BSModsManager

// @f4 0x1425977d0
namespace ns_std_Func_impl_Copy_BSModsManager_2 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x18];
	unsigned __int64 u38;
	char pad40[0x8];
};
extern void* std_Func_impl_vftable_163[];

Object* std_Func_impl_Copy_BSModsManager_2(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		apWhere = MemoryManager_Instance_cbuffer.Allocate(0x48, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = std_Func_impl_vftable_163;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	pObject->u38 = apThis->u38;
	return pObject;
}
}   // namespace ns_std_Func_impl_Copy_BSModsManager_2

// @f4 0x142597860
namespace ns_std_Func_impl_Copy_BSModsManager_3 {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Allocate from the heap: size, alignment, aligned.
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// vftable of std::_Func_impl<_Callable_obj<_Bind<..., BSPlatform::BSModsManager ...>>> (src: RTTI)
extern const void* const std_Func_impl_vftable_161[];

// Stand-in for the std::function implementation object holding
// std::bind(&BSPlatform::BSModsManager::<callback>, manager, _1, _2, _3, result, content).
struct ModsManagerBoundCallback
{
    const void* const* vftable;  // 00
    void* method;                // 08 member function pointer
    void* methodAdjust;          // 10
    void* manager;               // 18
    void* placeholders[3];       // 20
    void* boundArg;              // 38
    void* unused40;              // 40

    ModsManagerBoundCallback* Copy(void* where) const;
};

// src: RTTI - std::_Func_impl<...>::_Copy, virtual slot 0: copy the callable into `where`, or a new heap block.
ModsManagerBoundCallback* ModsManagerBoundCallback::Copy(void* where) const
{
    if (where == NULL)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        where = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(ModsManagerBoundCallback), 0, false);
        if (where == NULL)
        {
            std::_Xbad_alloc();
        }
    }
    ModsManagerBoundCallback* copy = static_cast<ModsManagerBoundCallback*>(where);
    copy->vftable = std_Func_impl_vftable_161;
    copy->method = method;
    copy->methodAdjust = methodAdjust;
    copy->manager = manager;
    copy->boundArg = boundArg;
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_BSModsManager_3

// @f4 0x1425978f0
namespace ns_std_Func_impl_Copy_BSModsManager_4 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	char pad18[0x10];
	unsigned __int64 u28;
	char pad30[0x8];
};
extern void* std_Func_impl_vftable_160[];

Object* std_Func_impl_Copy_BSModsManager_3(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		apWhere = MemoryManager_Instance_cbuffer.Allocate(0x38, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = std_Func_impl_vftable_160;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u28 = apThis->u28;
	return pObject;
}
}   // namespace ns_std_Func_impl_Copy_BSModsManager_4

// @f4 0x142597970
namespace ns_std_Func_impl_Copy_BSModsManager_5 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	char pad18[0x18];
	unsigned __int64 u30;
	char pad38[0x8];
};
extern void* std_Func_impl_vftable_162[];

Object* std_Func_impl_Copy_BSModsManager_4(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		apWhere = MemoryManager_Instance_cbuffer.Allocate(0x40, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = std_Func_impl_vftable_162;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u30 = apThis->u30;
	return pObject;
}
}   // namespace ns_std_Func_impl_Copy_BSModsManager_5

// @f4 0x1425979f0
namespace ns_std_Func_impl_Copy_BSModsManager_6 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x18];
	unsigned __int64 u38;
	char pad40[0x8];
};
extern void* std_Func_impl_vftable_159[];

Object* std_Func_impl_Copy_BSModsManager_5(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		apWhere = MemoryManager_Instance_cbuffer.Allocate(0x48, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = std_Func_impl_vftable_159;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	pObject->u38 = apThis->u38;
	return pObject;
}
}   // namespace ns_std_Func_impl_Copy_BSModsManager_6

// @f4 0x142597ae0
namespace ns_std_Func_impl_Delete_this_BSModsManager {
// src: RTTI. std::_Func_impl<std::_Callable_obj<std::_Bind<..., BSPlatform::BSModsManager member function, ...>>,
// std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSStringT<char>>&)>>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block
// through the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct ModsManagerStringArrayBindFuncImpl
{
    virtual ModsManagerStringArrayBindFuncImpl* _Copy(void* where) = 0;
    virtual ModsManagerStringArrayBindFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context, const void* strings) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~ModsManagerStringArrayBindFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void ModsManagerStringArrayBindFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BSModsManager

// @f4 0x142597b40
namespace ns_std_Func_impl_Delete_this_BSModsManager_2 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<std::_Bind<..., BSPlatform::BSModsManager member function, ...>>,
// std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSPlatform::BSUserContent>&)>>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block
// through the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct ModsManagerUserContentArrayBindFuncImpl
{
    virtual ModsManagerUserContentArrayBindFuncImpl* _Copy(void* where) = 0;
    virtual ModsManagerUserContentArrayBindFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context, const void* contents) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~ModsManagerUserContentArrayBindFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void ModsManagerUserContentArrayBindFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BSModsManager_2

// @f4 0x142597ba0
namespace ns_std_Func_impl_Delete_this_BSModsManager_3 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<std::_Bind<..., BSPlatform::BSModsManager member function, ...>>,
// std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSPlatform::BSUserContent&)>>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block
// through the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct ModsManagerUserContentBindFuncImpl
{
    virtual ModsManagerUserContentBindFuncImpl* _Copy(void* where) = 0;
    virtual ModsManagerUserContentBindFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context, const void* content) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~ModsManagerUserContentBindFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void ModsManagerUserContentBindFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BSModsManager_3

// @f4 0x142597c00
namespace ns_std_Func_impl_Delete_this_BSModsManager_4 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<std::_Bind<..., BSPlatform::BSModsManager member function, ...>>,
// std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64)>>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block
// through the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct ModsManagerResultBindFuncImpl
{
    virtual ModsManagerResultBindFuncImpl* _Copy(void* where) = 0;
    virtual ModsManagerResultBindFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~ModsManagerResultBindFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void ModsManagerResultBindFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BSModsManager_4

// @f4 0x142597c60
namespace ns_std_Func_impl_Delete_this_BSModsManager_5 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<std::_Bind<..., BSPlatform::BSModsManager member function, ...>>,
// std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64, const char*)>>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block
// through the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct ModsManagerStringBindFuncImpl
{
    virtual ModsManagerStringBindFuncImpl* _Copy(void* where) = 0;
    virtual ModsManagerStringBindFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context, const char* text) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~ModsManagerStringBindFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void ModsManagerStringBindFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BSModsManager_5

// @f4 0x142597cc0
namespace ns_std_Func_impl_Delete_this_BSModsManager_6 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<std::_Bind<..., BSModsManager member function, ...>>,
// std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64, const char*)>>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block
// through the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct ModsManagerStringResultOutBindFuncImpl
{
    virtual ModsManagerStringResultOutBindFuncImpl* _Copy(void* where) = 0;
    virtual ModsManagerStringResultOutBindFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context, const char* text) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~ModsManagerStringResultOutBindFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void ModsManagerStringResultOutBindFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BSModsManager_6

// @f4 0x142597d30
namespace ns_std_vector_Destroy_BSModsManager {
extern "C" {
    extern void (*imp_Orphan_all_Container_base0_std_QEAAXXZ)(void* p);
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* p);
}

struct Elem {
    void* buf;
    void* last;
    void* end;
    uint8_t pad18[0x18];

    void Destroy() {
        if (buf) {
            imp_Orphan_all_Container_base0_std_QEAAXXZ(this);
            bnet_impl_detail_ToValue_ctor_helper(buf);
            buf = NULL;
            last = NULL;
            end = NULL;
        }
    }
};


// src: reasoned name
void DestroyRange(void* unused, Elem* cur, Elem* end);


// Destroys and frees element buffers across [cur, end) with stride 0x30.
void DestroyRange(void* unused, Elem* cur, Elem* end)
{
    for (; cur != end; ++cur) {
        if (cur) {
            cur->Destroy();
        }
    }
}
}   // namespace ns_std_vector_Destroy_BSModsManager

// @f4 0x142597da0
namespace ns_std_vector_Destroy_BSModsManager_2 {
extern "C" {
    extern void (*imp_Orphan_all_Container_base0_std_QEAAXXZ)(void* p);
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* p);
}

struct Elem {
    void* buf;
    void* last;
    void* end;
    uint8_t pad18[0x28];

    void Destroy() {
        if (buf) {
            imp_Orphan_all_Container_base0_std_QEAAXXZ(this);
            bnet_impl_detail_ToValue_ctor_helper(buf);
            buf = NULL;
            last = NULL;
            end = NULL;
        }
    }
};


// src: reasoned name
void DestroyRange(void* unused, Elem* cur, Elem* end);


// Destroys and frees element buffers across [cur, end) with stride 0x40.
void DestroyRange(void* unused, Elem* cur, Elem* end)
{
    for (; cur != end; ++cur) {
        if (cur) {
            cur->Destroy();
        }
    }
}
}   // namespace ns_std_vector_Destroy_BSModsManager_2

// @f4 0x142597e10
namespace ns_std_vector_Destroy_BSModsManager_3 {
extern "C" {
    extern void (*imp_Orphan_all_Container_base0_std_QEAAXXZ)(void* p);
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* p);
}

struct Elem {
    void* buf;
    void* last;
    void* end;
    uint8_t pad18[0x48];

    void Destroy() {
        if (buf) {
            imp_Orphan_all_Container_base0_std_QEAAXXZ(this);
            bnet_impl_detail_ToValue_ctor_helper(buf);
            buf = NULL;
            last = NULL;
            end = NULL;
        }
    }
};


// src: reasoned name
void DestroyRange(void* unused, Elem* cur, Elem* end);


// Destroys and frees element buffers across [cur, end) with stride 0x60.
void DestroyRange(void* unused, Elem* cur, Elem* end)
{
    for (; cur != end; ++cur) {
        if (cur) {
            cur->Destroy();
        }
    }
}
}   // namespace ns_std_vector_Destroy_BSModsManager_3

// @f4 0x142597e80
namespace ns_std_vector_Destroy_BSModsManager_4 {
extern "C" {
    extern void (*imp_Orphan_all_Container_base0_std_QEAAXXZ)(void* p);
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* p);
}

struct Elem {
    void* buf;
    void* last;
    void* end;
    uint8_t pad18[0x88];

    void Destroy() {
        if (buf) {
            imp_Orphan_all_Container_base0_std_QEAAXXZ(this);
            bnet_impl_detail_ToValue_ctor_helper(buf);
            buf = NULL;
            last = NULL;
            end = NULL;
        }
    }
};


// src: reasoned name
void DestroyRange(void* unused, Elem* cur, Elem* end);


// Destroys and frees element buffers across [cur, end) with stride 0xa0.
void DestroyRange(void* unused, Elem* cur, Elem* end)
{
    for (; cur != end; ++cur) {
        if (cur) {
            cur->Destroy();
        }
    }
}
}   // namespace ns_std_vector_Destroy_BSModsManager_4

// @f4 0x142597f00
namespace ns_std_Func_impl_Do_call_BSModsManager {
struct Object {
    uint8_t unknown000[8];
    void (*unknown008)(void*, uint32_t, void*, void*, uint64_t, uint64_t);
    uint64_t unknown010;
    uint64_t unknown018;
    uint8_t unknown020[0x18];
    void* unknown038;
};

void std_Func_impl_Do_call_BSModsManager(Object* object, const uint32_t& value, void* const& source, void* context)
{
    object->unknown008(object->unknown038, value, source, context, object->unknown018, object->unknown010);
}
}   // namespace ns_std_Func_impl_Do_call_BSModsManager

// @f4 0x142597f30
namespace ns_std_Func_impl_Do_call_BSModsManager_2 {
struct Object {
    uint8_t unknown000[8];
    void (*unknown008)(void*, uint32_t, void*, void*, uint64_t, uint64_t);
    uint64_t unknown010;
    uint64_t unknown018;
    uint8_t unknown020[0x18];
    void* unknown038;
};

void std_Func_impl_Do_call_BSModsManager_2(Object* object, const uint32_t& value, void* const& source, void* context)
{
    object->unknown008(object->unknown038, value, source, context, object->unknown018, object->unknown010);
}
}   // namespace ns_std_Func_impl_Do_call_BSModsManager_2

// @f4 0x142597f60
namespace ns_std_Func_impl_Do_call_BSModsManager_3 {
struct Object {
    uint8_t unknown000[8];
    void (*unknown008)(void*, uint32_t, void*, void*, uint64_t, uint64_t);
    uint64_t unknown010;
    uint64_t unknown018;
    uint8_t unknown020[0x18];
    void* unknown038;
};

void std_Func_impl_Do_call_BSModsManager_3(Object* object, const uint32_t& value, void* const& source, void* context)
{
    object->unknown008(object->unknown038, value, source, context, object->unknown018, object->unknown010);
}
}   // namespace ns_std_Func_impl_Do_call_BSModsManager_3

// @f4 0x142597f90
namespace ns_std_Func_impl_Do_call_BSPlatform_BNetResult_u_int64_BSModsManager {
extern "C" {
}

void std_Func_impl_Do_call_BSPlatform_BNetResult_u_int64_BSModsManager(void* rcx, void* rdx, void* r8) {
    void* r9 = *(void**)((uint8_t*)rcx + 0x10);
    void* r8_ptr = *(void**)(r8);
    uint32_t edx = *(uint32_t*)(rdx);
    void* rax = rcx;
    void* rcx_new = *(void**)((uint8_t*)rcx + 0x28);

    void (*vtable_call)(void*, uint32_t, void*, void*) = (void (*)(void*, uint32_t, void*, void*))(*(void**)((uint8_t*)rax + 8));
    vtable_call(rcx_new, edx, r8_ptr, r9);
}
}   // namespace ns_std_Func_impl_Do_call_BSPlatform_BNetResult_u_int64_BSModsManager

// @f4 0x142597fb0
namespace ns_std_Func_impl_Do_call_BSModsManager_4 {
typedef void (*std_Func_impl_Do_call_BSModsManager_4_Fn)(void* target, uint32_t a, void* b, void* c, void* user);

// Reasoned: a bound callback; invokes it on the target (0x30) with the user data (0x10).
struct std_Func_impl_Do_call_BSModsManager_4_Callback
{
    void std_Func_impl_Do_call_BSModsManager_4(const uint32_t* a, void* const* b, void* const* c);

    uint64_t         unk00;
    std_Func_impl_Do_call_BSModsManager_4_Fn fn;     // 0x08
    void*            user;   // 0x10
    uint8_t          unk18[0x18];
    void*            target; // 0x30
};

void std_Func_impl_Do_call_BSModsManager_4_Callback::std_Func_impl_Do_call_BSModsManager_4(const uint32_t* a, void* const* b, void* const* c)
{
    fn(target, *a, *b, *c, user);
}
}   // namespace ns_std_Func_impl_Do_call_BSModsManager_4

// @f4 0x142597fe0
namespace ns_std_Func_impl_Do_call_BSModsManager_5 {
struct Object {
    uint8_t unknown000[8];
    void (*unknown008)(void*, uint32_t, void*, void*, uint64_t, uint64_t);
    uint64_t unknown010;
    uint64_t unknown018;
    uint8_t unknown020[0x18];
    void* unknown038;
};

void std_Func_impl_Do_call_BSModsManager_5(Object* object, const uint32_t& value, void* const& source, void* const& context)
{
    object->unknown008(object->unknown038, value, source, context, object->unknown018, object->unknown010);
}
}   // namespace ns_std_Func_impl_Do_call_BSModsManager_5

// @f4 0x142598160
namespace ns_std_Func_impl_Get_BSModsManager {
// A linked node whose second link field sits at offset 0x08.
struct LinkedObjectC {
    void* unk00;
    void* unk08;
};

// Returns the address of the node's second link field.
void** std_Func_impl_Get_BSModsManager(LinkedObjectC* self)
{
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BSModsManager

// @f4 0x142598170
namespace ns_std_Func_impl_Get_BSModsManager_2 {
// A linked node whose forward link sits at offset 0x08.
struct LinkedObjectD {
    void* unk00;
    void* unk08;
};

// Returns the address of the node's link field.
void** std_Func_impl_Get_BSModsManager_2(LinkedObjectD* self)
{
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BSModsManager_2

// @f4 0x142598180
namespace ns_std_Func_impl_Get_BSModsManager_3 {
// src: reasoned name: accessor returning the address of the member at offset 0x08.

struct StdFuncImpl {
    void* m_vftable;  // 0x00
    void* m_value;    // 0x08
};

void** std_Func_impl_Get_BSModsManager_3(StdFuncImpl* self) {
    return &self->m_value;
}
}   // namespace ns_std_Func_impl_Get_BSModsManager_3

// @f4 0x142598190
namespace ns_std_Func_impl_Get_BSModsManager_4 {
// src: reasoned name: accessor returning the address of the member at offset 0x08.

struct StdFuncImpl {
    void* m_vftable;  // 0x00
    void* m_value;    // 0x08
};

void** std_Func_impl_Get_BSModsManager_4(StdFuncImpl* self) {
    return &self->m_value;
}
}   // namespace ns_std_Func_impl_Get_BSModsManager_4

// @f4 0x1425981a0
namespace ns_std_Func_impl_Get_BSModsManager_5 {
// The callable node whose data pointer sits at offset 0x08.
struct FuncImplHolder {
    void* unk00;
    void* unk08;
};

// Returns the address of the node's second field.
void** std_Func_impl_Get_BSModsManager_5(FuncImplHolder* self)
{
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BSModsManager_5

// @f4 0x1425981b0
namespace ns_std_Func_impl_Get_BSModsManager_6 {
// src: reasoned name: accessor returning the address of the member at offset 0x08.

struct StdFuncImpl {
    void* m_vftable;  // 0x00
    void* m_value;  // 0x08
};

void** std_Func_impl_Get_BSModsManager_6(StdFuncImpl* self) {
    return &self->m_value;
}
}   // namespace ns_std_Func_impl_Get_BSModsManager_6

// @f4 0x1425981c0
namespace ns_std_tuple_Get_rest_BSModsManager {
void* std_tuple_Get_rest_BSModsManager(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager

// @f4 0x1425981d0
namespace ns_std_tuple_Get_rest_BSModsManager_2 {
void* std_tuple_Get_rest_BSModsManager_2(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_2

// @f4 0x1425981e0
namespace ns_std_tuple_Get_rest_BSModsManager_3 {
// Returns its argument unchanged.
void* std_tuple_Get_rest_BSModsManager_3(void* object)
{
    return object;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_3

// @f4 0x1425981f0
namespace ns_std_tuple_Get_rest_BSModsManager_4 {
void* std_tuple_Get_rest_BSModsManager_4(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_4

// @f4 0x142598200
namespace ns_std_tuple_Get_rest_BSModsManager_5 {
void* std_tuple_Get_rest_BSModsManager_5(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_5

// @f4 0x142598210
namespace ns_std_tuple_Get_rest_BSModsManager_6 {
void* std_tuple_Get_rest_BSModsManager_6(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_6

// @f4 0x142598220
namespace ns_std_tuple_Get_rest_BSModsManager_7 {
// Returns its argument unchanged.
void* std_tuple_Get_rest_BSModsManager_7(void* object)
{
    return object;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_7

// @f4 0x142598230
namespace ns_std_tuple_Get_rest_BSModsManager_8 {
// Returns its argument unchanged.
void* std_tuple_Get_rest_BSModsManager_8(void* object)
{
    return object;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_8

// @f4 0x142598240
namespace ns_std_tuple_Get_rest_BSModsManager_9 {
// Returns its argument unchanged.
void* std_tuple_Get_rest_BSModsManager_9(void* object)
{
    return object;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_9

// @f4 0x142598250
namespace ns_std_tuple_Get_rest_BSModsManager_10 {
// Returns its argument unchanged.
void* std_tuple_Get_rest_BSModsManager_10(void* object)
{
    return object;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_10

// @f4 0x142598260
namespace ns_std_tuple_Get_rest_BSModsManager_11 {
// Returns its argument unchanged.
void* std_tuple_Get_rest_BSModsManager_11(void* object)
{
    return object;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_11

// @f4 0x142598270
namespace ns_std_tuple_Get_rest_BSModsManager_12 {
void* std_tuple_Get_rest_BSModsManager_12(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_12

// @f4 0x142598280
namespace ns_std_tuple_Get_rest_BSModsManager_13 {
void* std_tuple_Get_rest_BSModsManager_13(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_13

// @f4 0x142598290
namespace ns_std_tuple_Get_rest_BSModsManager_14 {
void* std_tuple_Get_rest_BSModsManager_14(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_14

// @f4 0x1425982a0
namespace ns_std_tuple_Get_rest_BSModsManager_15 {
// Returns its argument unchanged.
void* std_tuple_Get_rest_BSModsManager_15(void* object)
{
    return object;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_15

// @f4 0x1425982b0
namespace ns_std_tuple_Get_rest_BSModsManager_16 {
void* std_tuple_Get_rest_BSModsManager_16(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_16

// @f4 0x1425982c0
namespace ns_std_tuple_Get_rest_BSModsManager_17 {
void* std_tuple_Get_rest_BSModsManager_17(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_17

// @f4 0x1425982d0
namespace ns_std_tuple_Get_rest_BSModsManager_18 {
void* std_tuple_Get_rest_BSModsManager_18(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_18

// @f4 0x1425982e0
namespace ns_std_tuple_Get_rest_BSModsManager_19 {
// Returns its argument unchanged.
void* std_tuple_Get_rest_BSModsManager_19(void* object)
{
    return object;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_19

// @f4 0x1425982f0
namespace ns_std_tuple_Get_rest_BSModsManager_20 {
void* std_tuple_Get_rest_BSModsManager_20(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_20

// @f4 0x142598300
namespace ns_std_tuple_Get_rest_BSModsManager_21 {
void* std_tuple_Get_rest_BSModsManager_21(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_21

// @f4 0x142598310
namespace ns_std_tuple_Get_rest_BSModsManager_22 {
// Returns its argument unchanged.
void* std_tuple_Get_rest_BSModsManager_22(void* object)
{
    return object;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_22

// @f4 0x142598320
namespace ns_std_tuple_Get_rest_BSModsManager_23 {
void* std_tuple_Get_rest_BSModsManager_23(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_23

// @f4 0x142598330
namespace ns_std_tuple_Get_rest_BSModsManager_24 {
void* std_tuple_Get_rest_BSModsManager_24(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_24

// @f4 0x142598340
namespace ns_std_tuple_Get_rest_BSModsManager_25 {
void* std_tuple_Get_rest_BSModsManager_25(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_25

// @f4 0x142598350
namespace ns_std_tuple_Get_rest_BSModsManager_26 {
// Returns its argument unchanged.
void* std_tuple_Get_rest_BSModsManager_26(void* object)
{
    return object;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_26

// @f4 0x142598360
namespace ns_std_tuple_Get_rest_BSModsManager_27 {
void* std_tuple_Get_rest_BSModsManager_27(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_27

// @f4 0x142598370
namespace ns_std_tuple_Get_rest_BSModsManager_28 {
void* std_tuple_Get_rest_BSModsManager_28(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_28

// @f4 0x142598380
namespace ns_std_tuple_Get_rest_BSModsManager_29 {
void* std_tuple_Get_rest_BSModsManager_29(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_29

// @f4 0x142598390
namespace ns_std_tuple_Get_rest_BSModsManager_30 {
// Returns its argument unchanged.
void* std_tuple_Get_rest_BSModsManager_30(void* object)
{
    return object;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_30

// @f4 0x1425983a0
namespace ns_std_tuple_Get_rest_BSModsManager_31 {
void* std_tuple_Get_rest_BSModsManager_31(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_31

// @f4 0x1425983b0
namespace ns_std_tuple_Get_rest_BSModsManager_32 {
void* std_tuple_Get_rest_BSModsManager_32(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_32

// @f4 0x1425983c0
namespace ns_std_tuple_Get_rest_BSModsManager_33 {
void* std_tuple_Get_rest_BSModsManager_33(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_33

// @f4 0x1425983d0
namespace ns_std_tuple_Get_rest_BSModsManager_34 {
// Returns its argument unchanged.
void* std_tuple_Get_rest_BSModsManager_34(void* object)
{
    return object;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_34

// @f4 0x1425983e0
namespace ns_std_tuple_Get_rest_BSModsManager_35 {
void* std_tuple_Get_rest_BSModsManager_35(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_35

// @f4 0x1425983f0
namespace ns_std_tuple_Get_rest_BSModsManager_36 {
void* std_tuple_Get_rest_BSModsManager_36(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_36

// @f4 0x142598400
namespace ns_std_tuple_Get_rest_BSModsManager_37 {
// Returns its argument unchanged.
void* std_tuple_Get_rest_BSModsManager_37(void* object)
{
    return object;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_37

// @f4 0x142598410
namespace ns_std_tuple_Get_rest_BSModsManager_38 {
void* std_tuple_Get_rest_BSModsManager_38(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_38

// @f4 0x142598420
namespace ns_std_tuple_Get_rest_BSModsManager_39 {
void* std_tuple_Get_rest_BSModsManager_39(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_39

// @f4 0x142598430
namespace ns_std_tuple_Get_rest_BSModsManager_40 {
void* std_tuple_Get_rest_BSModsManager_40(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_40

// @f4 0x142598440
namespace ns_std_tuple_Get_rest_BSModsManager_41 {
// Returns its argument unchanged.
void* std_tuple_Get_rest_BSModsManager_41(void* object)
{
    return object;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_41

// @f4 0x142598450
namespace ns_std_tuple_Get_rest_BSModsManager_42 {
void* std_tuple_Get_rest_BSModsManager_42(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_42

// @f4 0x142598460
namespace ns_std_tuple_Get_rest_BSModsManager_43 {
void* std_tuple_Get_rest_BSModsManager_43(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_43

// @f4 0x142598470
namespace ns_std_tuple_Get_rest_BSModsManager_44 {
void* std_tuple_Get_rest_BSModsManager_44(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_44

// @f4 0x142598480
namespace ns_std_tuple_Get_rest_BSModsManager_45 {
// Returns its argument unchanged.
void* std_tuple_Get_rest_BSModsManager_45(void* object)
{
    return object;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_45

// @f4 0x142598490
namespace ns_std_tuple_Get_rest_BSModsManager_46 {
void* std_tuple_Get_rest_BSModsManager_46(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_46

// @f4 0x1425984a0
namespace ns_std_tuple_Get_rest_BSModsManager_47 {
void* std_tuple_Get_rest_BSModsManager_47(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_47

// @f4 0x1425984b0
namespace ns_std_tuple_Get_rest_BSModsManager_48 {
void* std_tuple_Get_rest_BSModsManager_48(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_48

// @f4 0x1425984c0
namespace ns_std_tuple_Get_rest_BSModsManager_49 {
// Returns its argument unchanged.
void* std_tuple_Get_rest_BSModsManager_49(void* object)
{
    return object;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_49

// @f4 0x1425984d0
namespace ns_std_tuple_Get_rest_BSModsManager_50 {
void* std_tuple_Get_rest_BSModsManager_50(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_50

// @f4 0x1425984e0
namespace ns_std_tuple_Get_rest_BSModsManager_51 {
void* std_tuple_Get_rest_BSModsManager_51(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_51

// @f4 0x1425984f0
namespace ns_std_tuple_Get_rest_BSModsManager_52 {
// Returns its argument unchanged.
void* std_tuple_Get_rest_BSModsManager_52(void* object)
{
    return object;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_52

// @f4 0x142598500
namespace ns_std_tuple_Get_rest_BSModsManager_53 {
void* std_tuple_Get_rest_BSModsManager_53(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_53

// @f4 0x142598510
namespace ns_std_tuple_Get_rest_BSModsManager_54 {
void* std_tuple_Get_rest_BSModsManager_54(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_54

// @f4 0x142598520
namespace ns_std_tuple_Get_rest_BSModsManager_55 {
void* std_tuple_Get_rest_BSModsManager_55(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_55

// @f4 0x142598530
namespace ns_std_tuple_Get_rest_BSModsManager_56 {
// Returns its argument unchanged.
void* std_tuple_Get_rest_BSModsManager_56(void* object)
{
    return object;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_56

// @f4 0x142598540
namespace ns_std_tuple_Get_rest_BSModsManager_57 {
void* std_tuple_Get_rest_BSModsManager_57(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_57

// @f4 0x142598550
namespace ns_std_tuple_Get_rest_BSModsManager_58 {
void* std_tuple_Get_rest_BSModsManager_58(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_58

// @f4 0x142598560
namespace ns_std_tuple_Get_rest_BSModsManager_59 {
void* std_tuple_Get_rest_BSModsManager_59(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_59

// @f4 0x142598570
namespace ns_std_tuple_Get_rest_BSModsManager_60 {
// Returns its argument unchanged.
void* std_tuple_Get_rest_BSModsManager_60(void* object)
{
    return object;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_60

// @f4 0x142598580
namespace ns_std_tuple_Get_rest_BSModsManager_61 {
void* std_tuple_Get_rest_BSModsManager_61(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_61

// @f4 0x142598590
namespace ns_std_tuple_Get_rest_BSModsManager_62 {
void* std_tuple_Get_rest_BSModsManager_62(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_62

// @f4 0x1425985a0
namespace ns_std_tuple_Get_rest_BSModsManager_63 {
void* std_tuple_Get_rest_BSModsManager_63(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_63

// @f4 0x1425985b0
namespace ns_std_tuple_Get_rest_BSModsManager_64 {
// Returns its argument unchanged.
void* std_tuple_Get_rest_BSModsManager_64(void* object)
{
    return object;
}
}   // namespace ns_std_tuple_Get_rest_BSModsManager_64

// @f4 0x1425985c0
namespace ns_std_Vector_alloc_Getal_BSModsManager {
void* std_Vector_alloc_Getal_BSModsManager(const void* context, void* value)
{
    return value;
}
}   // namespace ns_std_Vector_alloc_Getal_BSModsManager

// @f4 0x1425985d0
namespace ns_std_Vector_alloc_Getal_BSModsManager_2 {
void* std_Vector_alloc_Getal_BSModsManager_2(const void* context, void* value)
{
    return value;
}
}   // namespace ns_std_Vector_alloc_Getal_BSModsManager_2

// @f4 0x1425985e0
namespace ns_std_Vector_alloc_Getal_BSModsManager_3 {
// Returns its second argument unchanged.
void* std_Vector_alloc_Getal_BSModsManager_3(void* object, void* value)
{
    return value;
}
}   // namespace ns_std_Vector_alloc_Getal_BSModsManager_3

// @f4 0x1425985f0
namespace ns_std_Vector_alloc_Getal_BSModsManager_4 {
void* std_Vector_alloc_Getal_BSModsManager_4(const void* context, void* value)
{
    return value;
}
}   // namespace ns_std_Vector_alloc_Getal_BSModsManager_4

// @f4 0x142598600
namespace ns_std_Vector_alloc_Getal_BSModsManager_5 {
void* std_Vector_alloc_Getal_BSModsManager_5(const void* context, void* value)
{
    return value;
}
}   // namespace ns_std_Vector_alloc_Getal_BSModsManager_5

// @f4 0x142598610
namespace ns_std_Vector_alloc_Getal_BSModsManager_6 {
void* std_Vector_alloc_Getal_BSModsManager_6(const void* context, void* value)
{
    return value;
}
}   // namespace ns_std_Vector_alloc_Getal_BSModsManager_6

// @f4 0x142598620
namespace ns_std_vector_char_bnet_impl_StdAllocator_char_Grow_to {
struct ByteBuffer
{
    const unsigned char* begin;
    const unsigned char* end;
    const unsigned char* limit;

    size_t std_vector_char_bnet_impl_StdAllocator_char_Grow_to(size_t minimum) const;
};

size_t ByteBuffer::std_vector_char_bnet_impl_StdAllocator_char_Grow_to(size_t minimum) const
{
    size_t capacity = static_cast<size_t>(limit - begin);
    const size_t extra = capacity / 2;
    capacity = size_t(-1) - extra < capacity ? 0 : capacity + extra;
    if (capacity < minimum)
        capacity = minimum;
    return capacity;
}
}   // namespace ns_std_vector_char_bnet_impl_StdAllocator_char_Grow_to

// @f4 0x142598660
namespace ns_std_vector_Grow_to_BSModsManager {
size_t std_vector_Grow_to_BSModsManager(const uint8_t* const* vec, size_t count)
{
    size_t cap = static_cast<size_t>((vec[2] - vec[0]) / 96);
    const size_t maxSize = 0x2aaaaaaaaaaaaaaULL;
    if (maxSize - cap / 2 < cap) {
        cap = 0;
    } else {
        cap += cap / 2;
    }
    if (cap < count) {
        cap = count;
    }
    return cap;
}
}   // namespace ns_std_vector_Grow_to_BSModsManager

// @f4 0x1425986c0
namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Grow_to {
struct Buffer
{
    uint32_t* begin;
    uint8_t unknown008[0x8];
    uint32_t* end;
};

uint64_t std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Grow_to(const Buffer* buffer, uint64_t value)
{
    uint64_t capacity = buffer->end - buffer->begin;
    uint64_t half = capacity >> 1;
    uint64_t limit = 0x3fffffffffffffffULL - half;
    if (limit < capacity)
        capacity = 0;
    else
        capacity += half;
    if (capacity < value)
        capacity = value;
    return capacity;
}
}   // namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Grow_to

// @f4 0x142598700
namespace ns_std_vector_Inside_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char {
struct Range
{
    uint64_t lower;
    uint64_t upper;
};

bool std_vector_Inside_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char(const Range* range, uint64_t value)
{
    if (value < range->upper && range->lower <= value)
        return true;
    return false;
}
}   // namespace ns_std_vector_Inside_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char

// @f4 0x142598720
namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Inside {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Inside(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Inside

// @f4 0x142598740
namespace ns_std_vector_char_bnet_impl_StdAllocator_char_Make_iter {
// An eight-byte result returned through memory.
struct Result
{
    Result(void* value) : value(value) {}

    void* value;
};

struct Object
{
    Result std_vector_char_bnet_impl_StdAllocator_char_Make_iter(void* value);
};

// Wraps the value.
Result Object::std_vector_char_bnet_impl_StdAllocator_char_Make_iter(void* value)
{
    return Result(value);
}
}   // namespace ns_std_vector_char_bnet_impl_StdAllocator_char_Make_iter

// @f4 0x142598750
namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Make_iter {
// Opaque handle wrapping a single pointer.
struct Handle
{
    void* value;
};

struct HandleFactory
{
    Handle std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Make_iter(void* value);
};

// Wraps the given pointer in a handle.
Handle HandleFactory::std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Make_iter(void* value)
{
    Handle handle;
    handle.value = value;
    return handle;
}
}   // namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Make_iter

// @f4 0x142598760
namespace ns_std_Func_impl_Move_BSModsManager {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x18];
	unsigned __int64 u38;
	char pad40[0x8];
};
extern void* std_Func_impl_vftable_164[];

Object* std_Func_impl_Move_BSModsManager(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		apWhere = MemoryManager_Instance_cbuffer.Allocate(0x48, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = std_Func_impl_vftable_164;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	pObject->u38 = apThis->u38;
	return pObject;
}
}   // namespace ns_std_Func_impl_Move_BSModsManager

// @f4 0x1425987f0
namespace ns_std_Func_impl_Move_BSModsManager_2 {
namespace std
{
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(void);
}

extern const unsigned char std_Func_impl_vftable_163[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* cbuffer, unsigned* initFence);                         // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void* MemoryManager_Allocate(void* cbuffer, size_t size, unsigned int align, bool zeroed); // MemoryManager::Allocate       // src: PDB 1.10.155

// Layout of the callable object stored by a std::function wrapper.
struct BoundCallable
{
    const void* vftable;          // 0x00
    const void* memberFunction;   // 0x08
    const void* firstBoundArg;    // 0x10
    const void* secondBoundArg;   // 0x18
    unsigned char reserved[0x18]; // 0x20 - 0x37
    const void* thirdBoundArg;    // 0x38
};

// Moves the wrapped callable into a heap storage block, allocating one when needed.
void* std_Func_impl_Move_BSModsManager_2(BoundCallable* self, BoundCallable* where)
{
    if (where == nullptr)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        where = (BoundCallable*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x48, 0, false);
        if (where == nullptr)
        {
            std::_Xbad_alloc();
            __debugbreak();
        }
    }
    where->vftable = std_Func_impl_vftable_163;
    where->memberFunction = self->memberFunction;
    where->firstBoundArg = self->firstBoundArg;
    where->secondBoundArg = self->secondBoundArg;
    where->thirdBoundArg = self->thirdBoundArg;
    return where;
}
}   // namespace ns_std_Func_impl_Move_BSModsManager_2

// @f4 0x142598880
namespace ns_std_Func_impl_Move_BSModsManager_3 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x18];
	unsigned __int64 u38;
	char pad40[0x8];
};
extern void* std_Func_impl_vftable_161[];

Object* std_Func_impl_Move_BSModsManager_3(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		apWhere = MemoryManager_Instance_cbuffer.Allocate(0x48, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = std_Func_impl_vftable_161;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	pObject->u38 = apThis->u38;
	return pObject;
}
}   // namespace ns_std_Func_impl_Move_BSModsManager_3

// @f4 0x142598910
namespace ns_std_Func_impl_Move_BSModsManager_4 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	char pad18[0x10];
	unsigned __int64 u28;
	char pad30[0x8];
};
extern void* std_Func_impl_vftable_160[];

Object* std_Func_impl_Move_BSModsManager_4(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		apWhere = MemoryManager_Instance_cbuffer.Allocate(0x38, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = std_Func_impl_vftable_160;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u28 = apThis->u28;
	return pObject;
}
}   // namespace ns_std_Func_impl_Move_BSModsManager_4

// @f4 0x142598990
namespace ns_std_Func_impl_Move_BSModsManager_5 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	char pad18[0x18];
	unsigned __int64 u30;
	char pad38[0x8];
};
extern void* std_Func_impl_vftable_162[];

Object* std_Func_impl_Move_BSModsManager_5(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		apWhere = MemoryManager_Instance_cbuffer.Allocate(0x40, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = std_Func_impl_vftable_162;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u30 = apThis->u30;
	return pObject;
}
}   // namespace ns_std_Func_impl_Move_BSModsManager_5

// @f4 0x142598a10
namespace ns_std_Func_impl_Move_BSModsManager_6 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x18];
	unsigned __int64 u38;
	char pad40[0x8];
};
extern void* std_Func_impl_vftable_159[];

Object* std_Func_impl_Move_BSModsManager_6(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		apWhere = MemoryManager_Instance_cbuffer.Allocate(0x48, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = std_Func_impl_vftable_159;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	pObject->u38 = apThis->u38;
	return pObject;
}
}   // namespace ns_std_Func_impl_Move_BSModsManager_6

// @f4 0x142598ad0
namespace ns_std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager {
extern char* (*bnet_impl_Memory_s_allocator)(unsigned __int64 count);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(char* block);

namespace bnet { namespace _impl {
    template <class T> class StdAllocator {
    public:
        T* allocate(unsigned __int64 count) { return (T*)bnet_impl_Memory_s_allocator(count); }
        void deallocate(T* block, unsigned __int64) { bnet_impl_detail_ToValue_ctor_helper((char*)block); }
    };
}}

namespace std {
    struct _Container_base0 {
        __declspec(dllimport) void _Orphan_all();
    };
    struct _Nonscalar_ptr_iterator_tag {};
    template <class A> struct _Wrap_alloc : public A {};

    template <class InIt, class FwdIt, class Alloc, class Val>
    FwdIt _Uninit_move(InIt first, InIt last, FwdIt dest, _Wrap_alloc<Alloc>& al, Val*, _Nonscalar_ptr_iterator_tag);

    template <class T, class A> class vector;

    template <> class vector<char, bnet::_impl::StdAllocator<char> > : public _Container_base0 {
    public:
        void _Reallocate(unsigned __int64 _Count);
    private:
        char* _Myfirst;
        char* _Mylast;
        char* _Myend;
    };
}

// src: PC_PDB_2019 0x142598ad0
void std::vector<char, bnet::_impl::StdAllocator<char> >::_Reallocate(unsigned __int64 _Count)
{
    _Wrap_alloc<bnet::_impl::StdAllocator<char> > _Alval;
    char* _Ptr = _Alval.allocate(_Count);
    try {
        std::_Uninit_move<char*, char*, bnet::_impl::StdAllocator<char>, char>(_Myfirst, _Mylast, _Ptr, _Alval, (char*)0, std::_Nonscalar_ptr_iterator_tag());
    } catch (...) {
        _Alval.deallocate(_Ptr, _Count);
        throw;
    }
    unsigned __int64 _Size = _Mylast - _Myfirst;
    if (_Myfirst != 0)
        _Alval.deallocate(_Myfirst, _Myend - _Myfirst);
    _Orphan_all();
    _Myend = _Ptr + _Count;
    _Mylast = _Ptr + _Size;
    _Myfirst = _Ptr;
}
}   // namespace ns_std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager

// @f4 0x142598b60
namespace ns_std_vector_Reallocate_BSModsManager {
namespace std
{
// src: PDB 1.10.155
class __declspec(dllimport) _Container_base0
{
public:
    void _Orphan_all();
};
}  // namespace std

namespace bnet
{
namespace _impl
{
// src: PDB 1.10.155
class StdAllocator
{
};

// src: PDB 1.10.155
template <unsigned int Size, unsigned int FlagA, unsigned int FlagB, class Allocator>
class FixedString
{
public:
    char storage[96];   // inline text buffer plus its length bookkeeping
};
}  // namespace _impl
}  // namespace bnet

typedef bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator> FixedString64;

// std::_Wrap_alloc<bnet::_impl::StdAllocator<FixedString64> >, an empty allocator wrapper  // src: PDB 1.10.155
struct VectorAllocator
{
};

// std::_Nonscalar_ptr_iterator_tag, an empty iterator-category tag  // src: PDB 1.10.155
struct NonscalarPtrIteratorTag
{
};

// The vector's three-past-the-store layout.  // src: PDB 1.10.155
class FixedStringVector : public std::_Container_base0
{
public:
    FixedString64* _Myfirst;
    FixedString64* _Mylast;
    FixedString64* _Myend;
};

typedef unsigned __int64 (*AllocateFn)(unsigned __int64 size);
typedef void (__cdecl* DeallocateFn)(void* pBlock);

extern AllocateFn bnet_impl_Memory_s_allocator;      // allocator entry that hands out raw blocks
extern DeallocateFn bnet_impl_detail_ToValue_ctor_helper;    // allocator entry that takes them back

extern "C"
{
// std::_Uninit_move<FixedString64 *, FixedString64 *, StdAllocator<FixedString64>, FixedString64>
FixedString64* std_Uninit_move_BSModsManager(FixedString64* first, FixedString64* last, FixedString64* dest,
    void* allocator, FixedString64* valueType, NonscalarPtrIteratorTag tag);

// std::vector<FixedString64>::_Destroy
void std_vector_Destroy_BSModsManager_3(FixedStringVector* self, FixedString64* first, FixedString64* last);
}

// std::_Ptr_cat: pointers to elements that are not scalars report the non-scalar category.
inline NonscalarPtrIteratorTag PtrCategory(FixedString64* first, FixedString64* dest)
{
    NonscalarPtrIteratorTag category;
    return category;
}

// std::_Umove: moves an element range into raw storage using the vector's allocator.
inline FixedString64* Umove(FixedString64* first, FixedString64* last, FixedString64* dest,
    VectorAllocator& allocator)
{
    return std_Uninit_move_BSModsManager(first, last, dest, &allocator, nullptr, PtrCategory(first, dest));
}

// Grows the vector to a store of count elements: the live range is moved into a fresh block,
// the old block is destroyed and freed, and the vector is repointed at the new one.
void std_vector_Reallocate_BSModsManager(FixedStringVector* self, unsigned __int64 count)
{
    FixedString64* newBlock = (FixedString64*)bnet_impl_Memory_s_allocator(count * sizeof(FixedString64));
    VectorAllocator allocator;
    try
    {
        Umove(self->_Myfirst, self->_Mylast, newBlock, allocator);
    }
    catch (...)
    {
        bnet_impl_detail_ToValue_ctor_helper(newBlock);
        throw;
    }

    __int64 liveCount = self->_Mylast - self->_Myfirst;
    if (self->_Myfirst != nullptr)
    {
        std_vector_Destroy_BSModsManager_3(self, self->_Myfirst, self->_Mylast);
        bnet_impl_detail_ToValue_ctor_helper(self->_Myfirst);
    }
    self->_Orphan_all();
    self->_Myend = newBlock + count;
    self->_Mylast = newBlock + liveCount;
    self->_Myfirst = newBlock;
}
}   // namespace ns_std_vector_Reallocate_BSModsManager

// @f4 0x142598c40
namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Reallocate {
namespace std {
struct _Container_base0
{
    __declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
enum Platform {};
}

extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct PlatformAllocator {};
struct NonscalarPointerIteratorTag {};

bnet::Platform* std_Uninit_move_BSModsManager_2(bnet::Platform* first, bnet::Platform* last,
    bnet::Platform* destination, PlatformAllocator& allocator, bnet::Platform*,
    NonscalarPointerIteratorTag);

class PlatformVector : public std::_Container_base0
{
public:
    void std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Reallocate(size_t count);

private:
    bnet::Platform* first;
    bnet::Platform* last;
    bnet::Platform* capacityEnd;
};

// src: PC_PDB_2019 0x142598c40
void PlatformVector::std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Reallocate(size_t count)
{
    bnet::Platform* storage = static_cast<bnet::Platform*>(bnet_impl_Memory_s_allocator(count * sizeof(bnet::Platform)));
    try {
        PlatformAllocator allocator;
        std_Uninit_move_BSModsManager_2(first, last, storage, allocator, 0, NonscalarPointerIteratorTag());
    } catch (...) {
        bnet_impl_detail_ToValue_ctor_helper(storage);
        throw;
    }

    const size_t size = last - first;
    if (first)
        bnet_impl_detail_ToValue_ctor_helper(first);
    _Orphan_all();
    capacityEnd = storage + count;
    last = storage + size;
    first = storage;
}
}   // namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Reallocate

// @f4 0x142598ce0
namespace ns_std_vector_char_bnet_impl_StdAllocator_char_Reserve_BSModsManager {
// std::vector<char,bnet::_impl::StdAllocator<char>>::_Reserve(unsigned___int64)  // src: modding community (Buffout 4 PDB)
struct char_bnet_impl_StdAllocator_char_Vector {
    // char,bnet::_impl::StdAllocator<char>: 1 bytes (from max_size()).  src: modding community (Buffout 4 PDB)
    struct Item {
        uint8_t bytes[1];
    };

    size_t size() const { return _Mylast - _Myfirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(Item); }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }
    size_t capacity() const { return _Myend - _Myfirst; }

    void _Reserve(size_t count);
    // Grows by half, or at least to count.  src: modding community (Buffout 4 PDB)
    size_t _Grow_to(size_t count) const
    {
        size_t newCapacity = capacity();
        newCapacity = max_size() - newCapacity / 2 < newCapacity ? 0 : newCapacity + newCapacity / 2;
        if (newCapacity < count)
            newCapacity = count;
        return newCapacity;
    }
    // std::vector::_Reallocate  // src: modding community (Buffout 4 PDB)
    void std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(size_t count);

    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;
};

// Makes room for count more elements, growing the block exponentially.  src: modding community (Buffout 4 PDB)
void char_bnet_impl_StdAllocator_char_Vector::_Reserve(size_t count)
{
    if (_Unused_capacity() < count) {
        if (max_size() - size() < count)
            std::_Xlength_error("vector<T> too long");
        std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(_Grow_to(size() + count));
    }
}
}   // namespace ns_std_vector_char_bnet_impl_StdAllocator_char_Reserve_BSModsManager

// @f4 0x142598d60
namespace ns_std_vector_Reserve_BSModsManager {
// std::vector<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char>>,bnet::_impl::StdAllocator<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char>>>>::_Reserve(unsigned___int64)  // src: modding community (Buffout 4 PDB)
struct bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_bnet_impl_StdAllocator_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_Vector {
    // bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char>>,bnet::_impl::StdAllocator<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char>>>: 96 bytes (from max_size()).  src: modding community (Buffout 4 PDB)
    struct Item {
        uint8_t bytes[96];
    };

    size_t size() const { return _Mylast - _Myfirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(Item); }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }
    size_t capacity() const { return _Myend - _Myfirst; }

    void _Reserve(size_t count);
    // std::vector::_Grow_to  // src: modding community (Buffout 4 PDB)
    size_t std_vector_Grow_to_BSModsManager(size_t count) const;
    // std::vector::_Reallocate  // src: modding community (Buffout 4 PDB)
    void std_vector_Reallocate_BSModsManager(size_t count);

    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;
};

// Makes room for count more elements, growing the block exponentially.  src: modding community (Buffout 4 PDB)
void bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_bnet_impl_StdAllocator_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_Vector::_Reserve(size_t count)
{
    if (_Unused_capacity() < count) {
        if (max_size() - size() < count)
            std::_Xlength_error("vector<T> too long");
        std_vector_Reallocate_BSModsManager(std_vector_Grow_to_BSModsManager(size() + count));
    }
}
}   // namespace ns_std_vector_Reserve_BSModsManager

// @f4 0x142598e00
namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Reserve_u_int64 {
extern "C" void std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Reallocate(void* vec, uint64_t newCap);

struct _VectorBuffer_142598e00 {
    uint32_t* first;
    uint32_t* last;
    uint32_t* end;

    void ReserveCapacity(uint64_t count);
};

// Ensures vector buffer has space for at least count additional elements.
// src: reasoned name
void _VectorBuffer_142598e00::ReserveCapacity(uint64_t count) {
    if ((uint64_t)(end - last) < count) {
        if (0x3fffffffffffffffULL - (uint64_t)(last - first) < count) {
            std::_Xlength_error("vector<T> too long");
        }
        uint64_t needed = (uint64_t)(last - first) + count;
        uint64_t cap = (uint64_t)(end - first);
        if (0x3fffffffffffffffULL - (cap >> 1) < cap) {
            cap = 0;
        } else {
            cap = cap + (cap >> 1);
        }
        if (cap < needed) {
            cap = needed;
        }
        std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Reallocate(this, cap);
    }
}
}   // namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Reserve_u_int64

// @f4 0x142598e90
namespace ns_std_Func_class_Resetm_BSModsManager {
struct Node {
    virtual Node* U0();
    virtual Node* Clone(Node* parent);
    virtual void U10();
    virtual void U18();
    virtual void Destroy(bool freeSelf);
    uint64_t u8;
    uint64_t u10;
    Node* child;
};
void std_Func_class_Resetm_BSModsManager(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        Node* sc = src->child;
        if (sc) {
            sc->Destroy(sc != src);
            src->child = 0;
        }
        return;
    }
    dst->child = c;
    src->child = 0;
}
}   // namespace ns_std_Func_class_Resetm_BSModsManager

// @f4 0x142598f10
namespace ns_std_Func_class_Resetm_BSModsManager_2 {
struct Node {
    virtual Node* U0();
    virtual Node* Clone(Node* parent);
    virtual void U10();
    virtual void U18();
    virtual void Destroy(bool freeSelf);
    uint64_t u8;
    uint64_t u10;
    Node* child;
};
void std_Func_class_Resetm_BSModsManager_2(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        Node* sc = src->child;
        if (sc) {
            sc->Destroy(sc != src);
            src->child = 0;
        }
        return;
    }
    dst->child = c;
    src->child = 0;
}
}   // namespace ns_std_Func_class_Resetm_BSModsManager_2

// @f4 0x142598f90
namespace ns_std_Func_class_Resetm_BSModsManager_3 {
struct Node {
    virtual Node* U0();
    virtual Node* Clone(Node* parent);
    virtual void U10();
    virtual void U18();
    virtual void Destroy(bool freeSelf);
    uint64_t u8;
    uint64_t u10;
    Node* child;
};
void std_Func_class_Resetm_BSModsManager_3(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        Node* sc = src->child;
        if (sc) {
            sc->Destroy(sc != src);
            src->child = 0;
        }
        return;
    }
    dst->child = c;
    src->child = 0;
}
}   // namespace ns_std_Func_class_Resetm_BSModsManager_3

// @f4 0x142599010
namespace ns_std_Func_class_Resetm_BSModsManager_4 {
struct Node {
    virtual Node* U0();
    virtual Node* Clone(Node* parent);
    virtual void U10();
    virtual void U18();
    virtual void Destroy(bool freeSelf);
    uint64_t u8;
    uint64_t u10;
    Node* child;
};
void std_Func_class_Resetm_BSModsManager_4(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        Node* sc = src->child;
        if (sc) {
            sc->Destroy(sc != src);
            src->child = 0;
        }
        return;
    }
    dst->child = c;
    src->child = 0;
}
}   // namespace ns_std_Func_class_Resetm_BSModsManager_4

// @f4 0x142599090
namespace ns_std_Func_class_Resetm_BSModsManager_5 {
struct Node {
    virtual Node* U0();
    virtual Node* Clone(Node* parent);
    virtual void U10();
    virtual void U18();
    virtual void Destroy(bool freeSelf);
    uint64_t u8;
    uint64_t u10;
    Node* child;
};
void std_Func_class_Resetm_BSModsManager_5(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        Node* sc = src->child;
        if (sc) {
            sc->Destroy(sc != src);
            src->child = 0;
        }
        return;
    }
    dst->child = c;
    src->child = 0;
}
}   // namespace ns_std_Func_class_Resetm_BSModsManager_5

// @f4 0x142599110
namespace ns_std_Func_impl_Target_type_BSModsManager {
// src: reasoned name

extern unsigned char std_Bind_7[];

void* std_Func_impl_Target_type_BSModsManager()
{
    return std_Bind_7;
}
}   // namespace ns_std_Func_impl_Target_type_BSModsManager

// @f4 0x142599120
namespace ns_std_Func_impl_Target_type_BSModsManager_2 {
// src: reasoned name

extern unsigned char std_Bind_6[];

void* std_Func_impl_Target_type_BSModsManager_2()
{
    return std_Bind_6;
}
}   // namespace ns_std_Func_impl_Target_type_BSModsManager_2

// @f4 0x142599130
namespace ns_std_Func_impl_Target_type_BSModsManager_3 {
// src: reasoned name

extern unsigned char std_Bind_4[];

void* std_Func_impl_Target_type_BSModsManager_3()
{
    return std_Bind_4;
}
}   // namespace ns_std_Func_impl_Target_type_BSModsManager_3

// @f4 0x142599140
namespace ns_std_Func_impl_Target_type_BSModsManager_4 {
// src: reasoned name

extern unsigned char std_Bind_3[];

void* std_Func_impl_Target_type_BSModsManager_4()
{
    return std_Bind_3;
}
}   // namespace ns_std_Func_impl_Target_type_BSModsManager_4

// @f4 0x142599150
namespace ns_std_Func_impl_Target_type_BSModsManager_5 {
// src: reasoned name

extern unsigned char std_Bind_5[];

void* std_Func_impl_Target_type_BSModsManager_5()
{
    return std_Bind_5;
}
}   // namespace ns_std_Func_impl_Target_type_BSModsManager_5

// @f4 0x142599160
namespace ns_std_Func_impl_Target_type_BSModsManager_6 {
// src: reasoned name

extern unsigned char std_Bind_2[];

void* std_Func_impl_Target_type_BSModsManager_6()
{
    return std_Bind_2;
}
}   // namespace ns_std_Func_impl_Target_type_BSModsManager_6

// @f4 0x142599170
namespace ns_std_vector_char_bnet_impl_StdAllocator_char_Tidy_BSModsManager {
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apMemory);

struct Vector3P : std::_Container_base0
{
	void* pFirst;
	void* pLast;
	void* pEnd;
};

void std_vector_char_bnet_impl_StdAllocator_char_Tidy_BSModsManager(Vector3P* apThis)
{
	if (apThis->pFirst)
	{
		apThis->_Orphan_all();
		bnet_impl_detail_ToValue_ctor_helper(apThis->pFirst);
		apThis->pFirst = 0;
		apThis->pLast = 0;
		apThis->pEnd = 0;
	}
}
}   // namespace ns_std_vector_char_bnet_impl_StdAllocator_char_Tidy_BSModsManager

// @f4 0x1425991b0
namespace ns_std_vector_Tidy_BSModsManager {
extern "C" void std_vector_Destroy_BSModsManager(void* self, void* ptr, void* end);
extern "C" void* imp_Orphan_all_Container_base0_std_QEAAXXZ;
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

struct Container {
    void* begin;
    void* end;
    void* capacity;
};

extern "C" void std_vector_Tidy_BSModsManager(Container* self)
{
    if (self->begin != nullptr) {
        reinterpret_cast<void(*)(Container*)>(imp_Orphan_all_Container_base0_std_QEAAXXZ)(self);
        std_vector_Destroy_BSModsManager(self, self->begin, self->end);
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(self->begin);
        self->begin = nullptr;
        self->end = nullptr;
        self->capacity = nullptr;
    }
}
}   // namespace ns_std_vector_Tidy_BSModsManager

// @f4 0x1425991f0
namespace ns_std_vector_Tidy_BSModsManager_2 {
extern "C" void std_vector_Destroy_BSModsManager_2(void* self, void* ptr, void* end);
extern "C" void* imp_Orphan_all_Container_base0_std_QEAAXXZ;
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

struct Container {
    void* begin;
    void* end;
    void* capacity;
};

extern "C" void std_vector_Tidy_BSModsManager_2(Container* self)
{
    if (self->begin != nullptr) {
        reinterpret_cast<void(*)(Container*)>(imp_Orphan_all_Container_base0_std_QEAAXXZ)(self);
        std_vector_Destroy_BSModsManager_2(self, self->begin, self->end);
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(self->begin);
        self->begin = nullptr;
        self->end = nullptr;
        self->capacity = nullptr;
    }
}
}   // namespace ns_std_vector_Tidy_BSModsManager_2

// @f4 0x142599230
namespace ns_std_vector_Tidy_BSModsManager_3 {
extern "C" void std_vector_Destroy_BSModsManager_3(void* self, void* ptr, void* end);
extern "C" void* imp_Orphan_all_Container_base0_std_QEAAXXZ;
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

struct Container {
    void* begin;
    void* end;
    void* capacity;
};

extern "C" void std_vector_Tidy_BSModsManager_3(Container* self)
{
    if (self->begin != nullptr) {
        reinterpret_cast<void(*)(Container*)>(imp_Orphan_all_Container_base0_std_QEAAXXZ)(self);
        std_vector_Destroy_BSModsManager_3(self, self->begin, self->end);
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(self->begin);
        self->begin = nullptr;
        self->end = nullptr;
        self->capacity = nullptr;
    }
}
}   // namespace ns_std_vector_Tidy_BSModsManager_3

// @f4 0x142599270
namespace ns_std_vector_Tidy_BSModsManager_4 {
namespace std {
// The container base of the standard vector (internal MSVC type).  src: reasoned name
class _Container_base0 {
public:
    __declspec(dllimport) void _Orphan_all();
};
}

// Destroys a range of vector elements.  src: reasoned name
extern "C" void std_vector_Destroy_BSModsManager_4(void* self, void* first, void* last);

// The allocator's block free entry point.  src: reasoned name
extern "C" void (*bnet_impl_detail_ToValue_ctor_helper)(void* block);

// The three pointers of a growable element array.  src: reasoned name
struct ElementArray {
    void* first;  // +0x00
    void* last;   // +0x08
    void* end;    // +0x10
};

// Destroys the elements, frees the storage and leaves the array empty.
void std_vector_Tidy_BSModsManager_4(ElementArray* self)
{
    if (self->first != NULL) {
        ((std::_Container_base0*)self)->_Orphan_all();
        std_vector_Destroy_BSModsManager_4(self, self->first, self->last);
        bnet_impl_detail_ToValue_ctor_helper(self->first);
        self->first = NULL;
        self->last = NULL;
        self->end = NULL;
    }
}
}   // namespace ns_std_vector_Tidy_BSModsManager_4

// @f4 0x1425992b0
namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Tidy {
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apMemory);

struct Vector3P : std::_Container_base0
{
	void* pFirst;
	void* pLast;
	void* pEnd;
};

void std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Tidy(Vector3P* apThis)
{
	if (apThis->pFirst)
	{
		apThis->_Orphan_all();
		bnet_impl_detail_ToValue_ctor_helper(apThis->pFirst);
		apThis->pFirst = 0;
		apThis->pLast = 0;
		apThis->pEnd = 0;
	}
}
}   // namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Tidy

// @f4 0x142599340
namespace ns_std_vector_char_bnet_impl_StdAllocator_char_Xlen_BSModsManager {
// std_vector_char_bnet_impl_StdAllocator_char_Xlen_BSModsManager: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_char_bnet_impl_StdAllocator_char_Xlen_BSModsManager()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace ns_std_vector_char_bnet_impl_StdAllocator_char_Xlen_BSModsManager

// @f4 0x142599360
namespace ns_std_vector_Xlen_BSModsManager {
// std_vector_Xlen_BSModsManager: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_BSModsManager()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace ns_std_vector_Xlen_BSModsManager

// @f4 0x142599380
namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Xlen {
// std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Xlen: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Xlen()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Xlen

// @f4 0x142599400
namespace ns_std_allocator_allocate_BSModsManager {
// std_allocator_allocate_BSModsManager: allocates room for a_count 72-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator {
    Item* std_allocator_allocate_BSModsManager(size_t a_count);
};

Item* Allocator::std_allocator_allocate_BSModsManager(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < a_count ||
               (block = HeapAllocate(a_count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_allocator_allocate_BSModsManager

// @f4 0x142599470
namespace ns_std_allocator_allocate_BSModsManager_2 {
struct MemoryManager;
struct Allocator;
typedef std::aligned_storage<0x48, 8>::type AllocatedEntry;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

inline void* Allocate(size_t bytes)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, bytes, 0, false);
}

AllocatedEntry* std_allocator_allocate_BSModsManager_2(Allocator*, size_t count)
{
    AllocatedEntry* entries = 0;
    if (count)
    {
        if (count > SIZE_MAX / sizeof(AllocatedEntry) ||
            !(entries = static_cast<AllocatedEntry*>(Allocate(count * sizeof(AllocatedEntry)))))
        {
            std::_Xbad_alloc();
        }
    }
    return entries;
}
}   // namespace ns_std_allocator_allocate_BSModsManager_2

// @f4 0x1425994e0
namespace ns_std_allocator_allocate_BSModsManager_3 {
// std_allocator_allocate_BSModsManager_3: allocates room for a_count 72-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator {
    Item* std_allocator_allocate_BSModsManager_3(size_t a_count);
};

Item* Allocator::std_allocator_allocate_BSModsManager_3(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < a_count ||
               (block = HeapAllocate(a_count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_allocator_allocate_BSModsManager_3

// @f4 0x142599550
namespace ns_std_allocator_allocate_BSModsManager_4 {
// std_allocator_allocate_BSModsManager_4: allocates room for a_count 56-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator {
    Item* std_allocator_allocate_BSModsManager_4(size_t a_count);
};

Item* Allocator::std_allocator_allocate_BSModsManager_4(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < a_count ||
               (block = HeapAllocate(a_count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_allocator_allocate_BSModsManager_4

// @f4 0x1425995c0
namespace ns_std_allocator_allocate_BSModsManager_5 {
// std_allocator_allocate_BSModsManager_5: allocates room for a_count 64-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator {
    Item* std_allocator_allocate_BSModsManager_5(size_t a_count);
};

Item* Allocator::std_allocator_allocate_BSModsManager_5(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < a_count ||
               (block = HeapAllocate(a_count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_allocator_allocate_BSModsManager_5

// @f4 0x142599630
namespace ns_std_allocator_allocate_BSModsManager_6 {
// std_allocator_allocate_BSModsManager_6: allocates room for a_count 72-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator {
    Item* std_allocator_allocate_BSModsManager_6(size_t a_count);
};

Item* Allocator::std_allocator_allocate_BSModsManager_6(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < a_count ||
               (block = HeapAllocate(a_count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_allocator_allocate_BSModsManager_6

// @f4 0x142599910
namespace ns_bnet_impl_FixedVector_clear_BSModsManager {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint8_t unknown010[0x8];
    uint64_t unknown018;
};

void bnet_impl_FixedVector_ClearStaticBuffer_BSModsManager(Object* object);
void std_vector_clear_BSModsManager(Object* object);

void bnet_impl_FixedVector_clear_BSModsManager(Object* object)
{
    uint64_t value = object->unknown008;
    if (object->unknown000 == value)
    {
        bnet_impl_FixedVector_ClearStaticBuffer_BSModsManager(object);
    }
    else
    {
        std_vector_clear_BSModsManager(object);
    }
    object->unknown018 = 0;
}
}   // namespace ns_bnet_impl_FixedVector_clear_BSModsManager

// @f4 0x142599950
namespace ns_bnet_impl_FixedVector_clear_BSModsManager_2 {
void bnet_impl_FixedVector_ClearStaticBuffer_BSModsManager_2();
void std_vector_clear_BSModsManager_2(void* a1);

void bnet_impl_FixedVector_clear_BSModsManager_2(void* a1)
{
    void* ptr1 = *(void**)((char*)a1 + 8);
    void* ptr2 = a1;
    if (*(void**)a1 == ptr1)
    {
        bnet_impl_FixedVector_ClearStaticBuffer_BSModsManager_2();
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
    else
    {
        std_vector_clear_BSModsManager_2(ptr2);
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
}
}   // namespace ns_bnet_impl_FixedVector_clear_BSModsManager_2

// @f4 0x142599990
namespace ns_bnet_impl_FixedVector_clear_BSModsManager_3 {
void bnet_impl_FixedVector_ClearStaticBuffer_BSModsManager_3();
void std_vector_clear_BSModsManager_3(void* a1);

void bnet_impl_FixedVector_clear_BSModsManager_3(void* a1)
{
    void* ptr1 = *(void**)((char*)a1 + 8);
    void* ptr2 = a1;
    if (*(void**)a1 == ptr1)
    {
        bnet_impl_FixedVector_ClearStaticBuffer_BSModsManager_3();
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
    else
    {
        std_vector_clear_BSModsManager_3(ptr2);
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
}
}   // namespace ns_bnet_impl_FixedVector_clear_BSModsManager_3

// @f4 0x1425999d0
namespace ns_bnet_impl_FixedVector_clear_BSModsManager_4 {
void bnet_impl_FixedVector_ClearStaticBuffer_BSModsManager_4();
void std_vector_clear_BSModsManager_4(void* a1);

void bnet_impl_FixedVector_clear_BSModsManager_4(void* a1)
{
    void* ptr1 = *(void**)((char*)a1 + 8);
    void* ptr2 = a1;
    if (*(void**)a1 == ptr1)
    {
        bnet_impl_FixedVector_ClearStaticBuffer_BSModsManager_4();
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
    else
    {
        std_vector_clear_BSModsManager_4(ptr2);
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
}
}   // namespace ns_bnet_impl_FixedVector_clear_BSModsManager_4

// @f4 0x142599a10
namespace ns_bnet_impl_FixedVector_clear_BSModsManager_5 {
extern "C" void* imp_Orphan_all_Container_base0_std_QEAAXXZ;

struct Container {
    void* begin;
    void* end;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void bnet_impl_FixedVector_clear_BSModsManager_5(Container* self)
{
    if (self->begin != self->end) {
        reinterpret_cast<void(*)(void*)>(imp_Orphan_all_Container_base0_std_QEAAXXZ)(self);
        void* begin = self->begin;
        self->unk18 = 0;
        self->end = begin;
    } else {
        self->unk18 = 0;
    }
}
}   // namespace ns_bnet_impl_FixedVector_clear_BSModsManager_5

// @f4 0x142599a50
namespace ns_std_vector_char_bnet_impl_StdAllocator_char_clear {
// std::_Container_base0 is the empty base of MSVC's non-debug STL containers.
// Declaring it dllimport keeps the _Orphan_all call that invalidates iterators.
namespace std {
    struct __declspec(dllimport) _Container_base0 {
        void _Orphan_all();
    };
}

// The three pointers of a release-mode vector: first element, one-past-last,
// and one-past-the-allocated-end.
struct VectorData {
    void* first;
    void* last;
    void* end;
};

// std_vector_char_bnet_impl_StdAllocator_char_clear: release-mode vector clear -- drop every element without
// destroying storage, then point last back at first.
void std_vector_char_bnet_impl_StdAllocator_char_clear(VectorData* v)
{
    ((std::_Container_base0*)v)->_Orphan_all();
    v->last = v->first;
}
}   // namespace ns_std_vector_char_bnet_impl_StdAllocator_char_clear

// @f4 0x142599a70
namespace ns_std_vector_clear_BSModsManager {
extern "C" void* imp_Orphan_all_Container_base0_std_QEAAXXZ;
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

struct Element {
    void* unk00;
    void* unk08;
    void* unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct Container {
    Element* begin;
    Element* end;
};

extern "C" void std_vector_clear_BSModsManager(Container* self)
{
    reinterpret_cast<void(*)(void*)>(imp_Orphan_all_Container_base0_std_QEAAXXZ)(self);
    Element* end = self->end;
    Element* it = self->begin;
    if (it != end) {
        do {
            if (it != nullptr && it->unk00 != nullptr) {
                reinterpret_cast<void(*)(void*)>(imp_Orphan_all_Container_base0_std_QEAAXXZ)(it);
                reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(it->unk00);
                it->unk00 = nullptr;
                it->unk08 = nullptr;
                it->unk10 = nullptr;
            }
            it += 1;
        } while (it != end);
        self->end = self->begin;
    } else {
        self->end = it;
    }
}
}   // namespace ns_std_vector_clear_BSModsManager

// @f4 0x142599b00
namespace ns_std_vector_clear_BSModsManager_2 {
extern "C" void* imp_Orphan_all_Container_base0_std_QEAAXXZ;
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

struct Cls {
    uint8_t* begin;
    uint8_t* end;
};

extern "C" void std_vector_clear_BSModsManager_2(Cls* self)
{
    reinterpret_cast<void(__fastcall*)(void*)>(imp_Orphan_all_Container_base0_std_QEAAXXZ)(self);
    uint8_t* rsi = self->end;
    uint8_t* rbx = self->begin;
    if (rbx != rsi) {
        do {
            if (rbx != nullptr && *reinterpret_cast<void**>(rbx) != nullptr) {
                reinterpret_cast<void(__fastcall*)(void*)>(imp_Orphan_all_Container_base0_std_QEAAXXZ)(rbx);
                reinterpret_cast<void(__fastcall*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(*reinterpret_cast<void**>(rbx));
                *reinterpret_cast<void**>(rbx) = nullptr;
                *reinterpret_cast<void**>(rbx + 8) = nullptr;
                *reinterpret_cast<void**>(rbx + 0x10) = nullptr;
            }
            rbx += 0x40;
        } while (rbx != rsi);
        self->end = self->begin;
    } else {
        self->end = rbx;
    }
}
}   // namespace ns_std_vector_clear_BSModsManager_2

// @f4 0x142599b90
namespace ns_std_vector_clear_BSModsManager_3 {
namespace std {
    struct _Container_base0 {
        __declspec(dllimport) void _Orphan_all();
    };
}

extern "C" void (*bnet_impl_detail_ToValue_ctor_helper)(void* p);

struct Elem {
    void* first;
    void* last;
    void* end;
};

struct Vec {
    Elem* first;
    Elem* last;
};

void std_vector_clear_BSModsManager_3(Vec* v)
{
    ((std::_Container_base0*)v)->_Orphan_all();
    Elem* end = v->last;
    Elem* it = v->first;
    while (it != end)
    {
        if (it && it->first != nullptr)
        {
            ((std::_Container_base0*)it)->_Orphan_all();
            bnet_impl_detail_ToValue_ctor_helper(it->first);
            it->first = nullptr;
            it->last = nullptr;
            it->end = nullptr;
        }
        it = (Elem*)((uint8_t*)it + 0x60);
    }
    v->last = v->first;
}
}   // namespace ns_std_vector_clear_BSModsManager_3

// @f4 0x142599c20
namespace ns_std_vector_clear_BSModsManager_4 {
extern "C" void* imp_Orphan_all_Container_base0_std_QEAAXXZ;
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

struct Elem {
    void* unk00;
    void* unk08;
    void* unk10;
    uint8_t unk18[0x88];
};

struct Cls {
    Elem* begin;
    Elem* end;
};

extern "C" void std_vector_clear_BSModsManager_4(Cls* self)
{
    reinterpret_cast<void(*)(void*)>(imp_Orphan_all_Container_base0_std_QEAAXXZ)(self);
    Elem* rsi = self->end;
    Elem* rbx = self->begin;
    if (rbx != rsi) {
        do {
            if (rbx != nullptr && rbx->unk00 != nullptr) {
                reinterpret_cast<void(*)(void*)>(imp_Orphan_all_Container_base0_std_QEAAXXZ)(rbx);
                reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(rbx->unk00);
                rbx->unk00 = nullptr;
                rbx->unk08 = nullptr;
                rbx->unk10 = nullptr;
            }
            rbx = reinterpret_cast<Elem*>(reinterpret_cast<uint8_t*>(rbx) + 0xa0);
        } while (rbx != rsi);
        self->end = self->begin;
        return;
    }
    self->end = rbx;
}
}   // namespace ns_std_vector_clear_BSModsManager_4

// @f4 0x142599cc0
namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_clear {
namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}

struct Vector : public std::_Container_base0 {
    void* first;
    void* last;
};

// Empties the vector: orphans its iterators and moves its end back to its start.
void std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_clear(Vector* vector)
{
    vector->_Orphan_all();
    vector->last = vector->first;
}
}   // namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_clear

// @f4 0x142599cf0
namespace ns_bnet_impl_StdAllocator_construct_BSModsManager {
// src: PC_PDB_2019 0x142599cf0
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void bnet_impl_detail_FixedString_ctor_BSModsManager(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { bnet_impl_detail_FixedString_ctor_BSModsManager(this, &other); }
};

void bnet_impl_StdAllocator_construct_BSModsManager(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace ns_bnet_impl_StdAllocator_construct_BSModsManager

// @f4 0x142599e70
namespace ns_std_allocator_deallocate_BSModsManager {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_BSModsManager(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_allocator_deallocate_BSModsManager

// @f4 0x142599eb0
namespace ns_std_allocator_deallocate_BSModsManager_2 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_BSModsManager_2(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_allocator_deallocate_BSModsManager_2

// @f4 0x142599ef0
namespace ns_std_allocator_deallocate_BSModsManager_3 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_BSModsManager_3(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_allocator_deallocate_BSModsManager_3

// @f4 0x142599f30
namespace ns_std_allocator_deallocate_BSModsManager_4 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_BSModsManager_4(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_allocator_deallocate_BSModsManager_4

// @f4 0x142599f70
namespace ns_std_allocator_deallocate_BSModsManager_5 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_BSModsManager_5(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_allocator_deallocate_BSModsManager_5

// @f4 0x142599fb0
namespace ns_std_allocator_deallocate_BSModsManager_6 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_BSModsManager_6(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_allocator_deallocate_BSModsManager_6

// @f4 0x14259a000
namespace ns_bnet_impl_StdAllocator_destroy_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char {
namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};
}

struct PointerVector : std::_Container_base0 {
    void* first;
    void* last;
    void* end;
};

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* block);

// src: reasoned name (releases a vector's storage and resets it to empty)
void bnet_impl_StdAllocator_destroy_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char(void* owner, PointerVector* vector) {
    if (vector) {
        if (vector->first) {
            vector->_Orphan_all();
            bnet_impl_detail_ToValue_ctor_helper(vector->first);
            vector->first = 0;
            vector->last = 0;
            vector->end = 0;
        }
    }
}
}   // namespace ns_bnet_impl_StdAllocator_destroy_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char

// @f4 0x14259a040
namespace ns_bnet_impl_StdAllocator_destroy_bnet_impl_FixedString_32_1_1_bnet_impl_StdAllocator_char {
namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};
}

struct PointerVector : std::_Container_base0 {
    void* first;
    void* last;
    void* end;
};

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* block);

// src: reasoned name (releases a vector's storage and resets it to empty)
void bnet_impl_StdAllocator_destroy_bnet_impl_FixedString_32_1_1_bnet_impl_StdAllocator_char(void* owner, PointerVector* vector) {
    if (vector) {
        if (vector->first) {
            vector->_Orphan_all();
            bnet_impl_detail_ToValue_ctor_helper(vector->first);
            vector->first = 0;
            vector->last = 0;
            vector->end = 0;
        }
    }
}
}   // namespace ns_bnet_impl_StdAllocator_destroy_bnet_impl_FixedString_32_1_1_bnet_impl_StdAllocator_char

// @f4 0x14259a080
namespace ns_bnet_impl_StdAllocator_destroy_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char {
namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};
}

struct PointerVector : std::_Container_base0 {
    void* first;
    void* last;
    void* end;
};

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* block);

// src: reasoned name (releases a vector's storage and resets it to empty)
void bnet_impl_StdAllocator_destroy_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char(void* owner, PointerVector* vector) {
    if (vector) {
        if (vector->first) {
            vector->_Orphan_all();
            bnet_impl_detail_ToValue_ctor_helper(vector->first);
            vector->first = 0;
            vector->last = 0;
            vector->end = 0;
        }
    }
}
}   // namespace ns_bnet_impl_StdAllocator_destroy_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char

// @f4 0x14259a0c0
namespace ns_bnet_impl_StdAllocator_destroy_bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char {
namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};
}

struct PointerVector : std::_Container_base0 {
    void* first;
    void* last;
    void* end;
};

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* block);

// src: reasoned name (releases a vector's storage and resets it to empty)
void bnet_impl_StdAllocator_destroy_bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char(void* owner, PointerVector* vector) {
    if (vector) {
        if (vector->first) {
            vector->_Orphan_all();
            bnet_impl_detail_ToValue_ctor_helper(vector->first);
            vector->first = 0;
            vector->last = 0;
            vector->end = 0;
        }
    }
}
}   // namespace ns_bnet_impl_StdAllocator_destroy_bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char

// @f4 0x14259a190
namespace ns_std_vector_char_bnet_impl_StdAllocator_char_erase {
// std::_Container_base0 is the empty base of MSVC's non-debug STL containers.
// Declaring it dllimport keeps the _Orphan_all call that invalidates iterators.
namespace std {
    struct __declspec(dllimport) _Container_base0 {
        void _Orphan_all();
    };
}

// A one-pointer iterator, as returned by vector::erase.
struct Iter { char* p; };

// The two live pointers of the byte vector: first element and one-past-the-last.
struct ByteVec : std::_Container_base0 {
    char* first;
    char* last;
};

// ByteVectorErase -- src: reasoned name; this is the release-mode
// std::vector<char>::erase(first, last) body: erase everything, else copy the
// tail down over the hole, and hand the returned iterator back through ret.
Iter* ByteVectorErase(ByteVec* v, Iter* ret, Iter first, Iter last)
{
    char* f = first.p;
    char* l = last.p;
    if (f == v->first && l == v->last) {
        v->_Orphan_all();
        v->last = v->first;
    } else if (f != l) {
        size_t count = (size_t)(v->last - l);
        memmove(f, l, count);
        v->last = f + count;
    }
    ret->p = first.p;
    return ret;
}
}   // namespace ns_std_vector_char_bnet_impl_StdAllocator_char_erase

// @f4 0x14259a240
namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_erase {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct ValueList;
extern void (*const imp_Orphan_all_Container_base0_std_QEAAXXZ)(ValueList*);

struct ValueIterator
{
    uint32_t* current;

    explicit ValueIterator(uint32_t* value) : current(value) {}
};

struct ValueList
{
    uint32_t* begin;
    uint32_t* end;
    uint32_t* allocationEnd;

    ValueIterator std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_erase(ValueIterator first, ValueIterator last);
};

// std::vector<enum bnet::Platform,bnet::_impl::StdAllocator<enum bnet::Platform> >::erase in the 2019 PC symbols; placeholder name kept (template: std::vector<enum bnet::Platform,bnet::_impl::StdAllocator<enum bnet::Platform> >::erase)
ValueIterator ValueList::std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_erase(ValueIterator first, ValueIterator last)
{
    if (first.current == begin && last.current == end)
    {
        // Orphan iterators before clearing the complete range.
        imp_Orphan_all_Container_base0_std_QEAAXXZ(this);
        end = begin;
    }
    else if (first.current != last.current)
    {
        uint32_t* destination = first.current;
        uint32_t* source = last.current;
        const ptrdiff_t remaining = end - source;
        const size_t bytes = static_cast<size_t>(remaining) * sizeof(uint32_t);
        memmove(destination, source, bytes);
        end = destination + remaining;
    }

    return first;
}
}   // namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_erase

// @f4 0x14259a4d0
namespace ns_std_chrono_system_clock_now {
extern "C" __declspec(dllimport) long long __cdecl _Xtime_get_ticks();

// Initialises the time stamp with the current tick count and returns it.
long long* std_chrono_system_clock_now(long long* stamp)
{
    *stamp = _Xtime_get_ticks();
    return stamp;
}
}   // namespace ns_std_chrono_system_clock_now

// @f4 0x14259a5f0
namespace ns_bnet_impl_FixedVector_push_back_BSModsManager {
extern "C" void bnet_impl_FixedVector_CopyStaticToDynamic_BSModsManager_2(void* self, uint64_t count);
extern "C" void std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_push_back_BSModsManager(void* self, void* value);

struct Container {
    uint64_t* begin;
    uint64_t* end;
    uint64_t unk10;
    int64_t count;
    uint32_t inlineData[10];
};

extern "C" void bnet_impl_FixedVector_push_back_BSModsManager(Container* self, void* value)
{
    uint64_t* end = self->end;
    if (self->begin == end) {
        uint64_t newCount = self->count + 1;
        if (newCount > 10) {
            bnet_impl_FixedVector_CopyStaticToDynamic_BSModsManager_2(self, newCount);
            std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_push_back_BSModsManager(self, value);
            self->count = ((uint8_t*)self->end - (uint8_t*)self->begin) >> 2;
            return;
        }
        uint32_t* slot = (uint32_t*)((uint8_t*)self + 0x1c + newCount * 4);
        if (slot != nullptr) {
            *slot = *(uint32_t*)value;
        }
        ++self->count;
        return;
    }
    std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_push_back_BSModsManager(self, value);
    self->count = ((uint8_t*)self->end - (uint8_t*)self->begin) >> 2;
}
}   // namespace ns_bnet_impl_FixedVector_push_back_BSModsManager

// @f4 0x14259a670
namespace ns_bnet_impl_FixedVector_push_back_BSModsManager_2 {
struct InlineIntVector {
    int* heapBegin;
    int* heapEnd;
    int* heapCapacityEnd;
    size_t inlineSize;
    int inlineValues[10];

    void bnet_impl_FixedVector_CopyStaticToDynamic_BSModsManager_2(size_t capacity);
    void std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_push_back_BSModsManager_2(const int& value);
    void PushBack(const int& value);
};

// src: reasoned name from inline insertion and fallback to heap storage.
void InlineIntVector::PushBack(const int& value) {
    if (heapBegin == heapEnd) {
        size_t newSize = inlineSize + 1;
        if (newSize > 10) {
            bnet_impl_FixedVector_CopyStaticToDynamic_BSModsManager_2(newSize);
            std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_push_back_BSModsManager_2(value);
            inlineSize = heapEnd - heapBegin;
        } else {
            new (inlineValues + newSize - 1) int(value);
            ++inlineSize;
        }
    } else {
        std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_push_back_BSModsManager_2(value);
        inlineSize = heapEnd - heapBegin;
    }
}
}   // namespace ns_bnet_impl_FixedVector_push_back_BSModsManager_2

// @f4 0x14259a6f0
namespace ns_std_vector_push_back_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char {
// The Bethesda.net client's fixed-capacity string.  src: PC_PDB_2019 (class names)
namespace bnet {
    namespace _impl {
        template <class T>
        class StdAllocator {
        public:
            template <class U, class Arg>
            void construct(U* p, Arg&& a_arg)
            {
                ::new (static_cast<void*>(p)) U(std::forward<Arg>(a_arg));
            }
        };

        namespace _detail {
            template <class Char, int Capacity, int A, int B, class Allocator>
            class FixedString {
            public:
                FixedString(FixedString&& a_rhs);

                uint8_t unk00[0x60];
            };
        }

        template <int Capacity, int A, int B, class Allocator>
        class FixedString : public _detail::FixedString<char, Capacity, A, B, Allocator> {
        public:
            typedef _detail::FixedString<char, Capacity, A, B, Allocator> Base;

            FixedString(FixedString&& a_rhs) : Base(std::move(static_cast<Base&>(a_rhs))) {}
        };
    }
}

typedef bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > ModString;

// std::vector<ModString, StdAllocator<ModString> > (first, last, end of storage).  src: PC_PDB_2019 (class name)
class ModStringVector {
public:
    // The allocator wrapper's construct, which forwards to the allocator's (std::_Wrap_alloc).
    struct WrapAlloc {
        template <class Arg>
        void construct(ModString* _Ptr, Arg&& _Arg)
        {
            bnet::_impl::StdAllocator<ModString> al;
            al.construct(_Ptr, std::forward<Arg>(_Arg));
        }
    };

    WrapAlloc _Getal() const { return WrapAlloc(); }

    void push_back(ModString&& _Val);

    bool _Inside(const ModString* _Ptr) const { return _Ptr < _Mylast && _Myfirst <= _Ptr; }

    ModString* _Myfirst;
    ModString* _Mylast;
    ModString* _Myend;
};

// std::vector<ModString>::_Reserve (bound in the shared symbol map)
void std_vector_Reserve_BSModsManager(ModStringVector* vector, size_t _Count);

// src: PC_PDB_2019 0x14259a6f0 (std::vector<ModString>::push_back(ModString&&))
void ModStringVector::push_back(ModString&& _Val)
{
    if (_Inside(&_Val)) {
        const size_t _Idx = &_Val - _Myfirst;
        if (_Mylast == _Myend) {
            std_vector_Reserve_BSModsManager(this, 1);
        }
        _Getal().construct(_Mylast, std::forward<ModString>(_Myfirst[_Idx]));
        ++_Mylast;
    } else {
        if (_Mylast == _Myend) {
            std_vector_Reserve_BSModsManager(this, 1);
        }
        _Getal().construct(_Mylast, std::forward<ModString>(_Val));
        ++_Mylast;
    }
}
}   // namespace ns_std_vector_push_back_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char

// @f4 0x14259a7c0
namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_push_back_BSModsManager {
// A std::vector<uint32_t> (VC11 layout: first, last, end).
struct UIntVector {
    uint32_t* first;  // 00
    uint32_t* last;   // 08
    uint32_t* end;    // 10

    void std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_push_back_BSModsManager(const uint32_t& value);
};
// vector::_Reserve(count).
void std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Reserve_u_int64(UIntVector* vector, size_t count);

// src: VC11 <vector> - std::vector<uint32_t>::push_back (handles a value that lives inside the vector).
void UIntVector::std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_push_back_BSModsManager(const uint32_t& value)
{
    if (&value < last && first <= &value)
    {
        size_t index = &value - first;
        if (last == end)
        {
            std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Reserve_u_int64(this, 1);
        }
        new (last) uint32_t(first[index]);
        ++last;
    }
    else
    {
        if (last == end)
        {
            std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Reserve_u_int64(this, 1);
        }
        new (last) uint32_t(value);
        ++last;
    }
}
}   // namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_push_back_BSModsManager

// @f4 0x14259a850
namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_push_back_BSModsManager_2 {
// A std::vector<uint32_t> (VC11 layout: first, last, end).
struct UIntVector {
    uint32_t* first;  // 00
    uint32_t* last;   // 08
    uint32_t* end;    // 10

    void std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_push_back_BSModsManager_2(const uint32_t& value);
};
// vector::_Reserve(count).
void std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Reserve_u_int64(UIntVector* vector, size_t count);

// src: VC11 <vector> - std::vector<uint32_t>::push_back (handles a value that lives inside the vector).
void UIntVector::std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_push_back_BSModsManager_2(const uint32_t& value)
{
    if (&value < last && first <= &value)
    {
        size_t index = &value - first;
        if (last == end)
        {
            std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Reserve_u_int64(this, 1);
        }
        new (last) uint32_t(first[index]);
        ++last;
    }
    else
    {
        if (last == end)
        {
            std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Reserve_u_int64(this, 1);
        }
        new (last) uint32_t(value);
        ++last;
    }
}
}   // namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_push_back_BSModsManager_2

// @f4 0x14259a920
namespace ns_std_vector_reserve_u_int64_BSModsManager {
struct _14259a920_Item {
    uint8_t data[0x60];
};

extern "C" void __fastcall std_vector_Reallocate_BSModsManager(void* v, size_t n);


struct _14259a920_Vec {
    _14259a920_Item* first;
    _14259a920_Item* last;
    _14259a920_Item* end;

    // src: reasoned name
    void Reserve(size_t n);
};


// Reserves capacity for at least n elements if below current capacity.
void _14259a920_Vec::Reserve(size_t n) {
    if (static_cast<size_t>(end - first) < n) {
        if (n > 0x2aaaaaaaaaaaaaaull) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_BSModsManager(this, n);
    }
}
}   // namespace ns_std_vector_reserve_u_int64_BSModsManager

// @f4 0x14259a980
namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_reserve_BSModsManager {
uint64_t std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Reallocate();

extern unsigned char string_117[];

uint64_t std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_reserve_BSModsManager(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(static_cast<uint64_t>((static_cast<int64_t>((value1 - value2)) >> 2)) >= arg2)) {
        if (!(arg2 <= 0x3fffffffffffffffULL)) {
            std::_Xlength_error(reinterpret_cast<const char*>(reinterpret_cast<uintptr_t>(string_117)));
        }
        return std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Reallocate();
    }
    return static_cast<uint64_t>((static_cast<int64_t>((value1 - value2)) >> 2));
}
}   // namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_reserve_BSModsManager

// @f4 0x14259a9c0
namespace ns_bnet_UniquePtr_reset_BSModsManager {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_BSModsManager(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_reset_BSModsManager

// @f4 0x14259aa00
namespace ns_bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_reset {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_reset(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_reset

// @f4 0x14259aa40
namespace ns_bnet_UniquePtr_reset_BSModsManager_2 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_BSModsManager_2(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_reset_BSModsManager_2

// @f4 0x14259aa80
namespace ns_bnet_UniquePtr_reset_BSModsManager_3 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_BSModsManager_3(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_reset_BSModsManager_3

// @f4 0x14259aac0
namespace ns_bnet_UniquePtr_reset_BSModsManager_4 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_BSModsManager_4(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_reset_BSModsManager_4

// @f4 0x14259ab00
namespace ns_bnet_UniquePtr_reset_BSModsManager_5 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_BSModsManager_5(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_reset_BSModsManager_5

// @f4 0x14259ab40
namespace ns_bnet_UniquePtr_reset_BSModsManager_6 {
// bnet_UniquePtr_reset_BSModsManager_6: frees the held pointer with its stored release callback, then clears it.
struct ReleaseHandle
{
	void* ptr;                      // 00
	void (*release)(void* ptr);     // 08

	void bnet_UniquePtr_reset_BSModsManager_6();
};

void ReleaseHandle::bnet_UniquePtr_reset_BSModsManager_6()
{
	if (release)
		release(ptr);
	ptr = 0;
}
}   // namespace ns_bnet_UniquePtr_reset_BSModsManager_6

// @f4 0x14259ab80
namespace ns_bnet_UniquePtr_reset_BSModsManager_7 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_BSModsManager_7(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_reset_BSModsManager_7

// @f4 0x14259abc0
namespace ns_bnet_UniquePtr_reset_BSModsManager_8 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_BSModsManager_8(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_reset_BSModsManager_8

// @f4 0x14259ac00
namespace ns_bnet_UniquePtr_reset_BSModsManager_9 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_BSModsManager_9(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_reset_BSModsManager_9

// @f4 0x14259ac40
namespace ns_bnet_UniquePtr_reset_BSModsManager_10 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_BSModsManager_10(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_reset_BSModsManager_10

// @f4 0x14259ac80
namespace ns_bnet_UniquePtr_reset_BSModsManager_11 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_BSModsManager_11(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_reset_BSModsManager_11

// @f4 0x14259acc0
namespace ns_bnet_UniquePtr_reset_BSModsManager_12 {
struct OwnedResource
{
    void* resource;
    void (*release)(void* resource);

    void bnet_UniquePtr_reset_BSModsManager_12();
};

void OwnedResource::bnet_UniquePtr_reset_BSModsManager_12()
{
    if (release)
        release(resource);
    resource = 0;
}
}   // namespace ns_bnet_UniquePtr_reset_BSModsManager_12

// @f4 0x14259ad00
namespace ns_bnet_UniquePtr_reset_BSModsManager_13 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_BSModsManager_13(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_reset_BSModsManager_13

// @f4 0x14259ad40
namespace ns_bnet_UniquePtr_reset_BSModsManager_14 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_BSModsManager_14(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_reset_BSModsManager_14

// @f4 0x14259ad80
namespace ns_bnet_UniquePtr_reset_BSModsManager_15 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_BSModsManager_15(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_reset_BSModsManager_15

// @f4 0x14259adc0
namespace ns_bnet_UniquePtr_reset_BSModsManager_16 {
struct OwnedResource
{
    void* resource;
    void (*release)(void* resource);

    void bnet_UniquePtr_reset_BSModsManager_16();
};

void OwnedResource::bnet_UniquePtr_reset_BSModsManager_16()
{
    if (release)
        release(resource);
    resource = 0;
}
}   // namespace ns_bnet_UniquePtr_reset_BSModsManager_16

// @f4 0x14259ae00
namespace ns_bnet_UniquePtr_reset_BSModsManager_17 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_BSModsManager_17(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_reset_BSModsManager_17

// @f4 0x14259ae40
namespace ns_bnet_UniquePtr_reset_BSModsManager_18 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_BSModsManager_18(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_reset_BSModsManager_18

// @f4 0x14259ae80
namespace ns_bnet_UniquePtr_reset_BSModsManager_19 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_BSModsManager_19(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_reset_BSModsManager_19

// @f4 0x14259aec0
namespace ns_bnet_UniquePtr_bnet_FileChunk_reset {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_bnet_FileChunk_reset(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_bnet_FileChunk_reset

// @f4 0x14259af00
namespace ns_bnet_UniquePtr_bnet_UgcChunkUploadResult_reset {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_bnet_UgcChunkUploadResult_reset(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_bnet_UgcChunkUploadResult_reset

// @f4 0x14259af40
namespace ns_bnet_UniquePtr_bnet_UgcContent_reset {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_bnet_UgcContent_reset(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_bnet_UgcContent_reset

// @f4 0x14259af80
namespace ns_bnet_UniquePtr_bnet_UgcCreationResult_reset {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_bnet_UgcCreationResult_reset(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_bnet_UgcCreationResult_reset

// @f4 0x14259afc0
namespace ns_bnet_UniquePtr_bnet_UgcListCategoriesResult_reset {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_bnet_UgcListCategoriesResult_reset(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_bnet_UgcListCategoriesResult_reset

// @f4 0x142b41460
namespace ns_init_DEG_10_BSModsManager {
extern float DEG_1_BSModsManager;
extern float DEG_10_BSModsManager;

// Derives one global setting from another at startup.
void init_DEG_10_BSModsManager()
{
    DEG_10_BSModsManager = DEG_1_BSModsManager * 10.0f;
}
}   // namespace ns_init_DEG_10_BSModsManager

// @f4 0x142b41480
namespace ns_init_DEG_120_BSModsManager {
extern float DEG_1_BSModsManager;
extern float DEG_120_BSModsManager;

// Derives one global setting from another at startup.
void init_DEG_120_BSModsManager()
{
    DEG_120_BSModsManager = DEG_1_BSModsManager * 120.0f;
}
}   // namespace ns_init_DEG_120_BSModsManager

// @f4 0x142b414a0
namespace ns_init_DEG_135_BSModsManager {
extern float DEG_1_BSModsManager;
extern float DEG_135_BSModsManager;

// Derives one global setting from another at startup.
void init_DEG_135_BSModsManager()
{
    DEG_135_BSModsManager = DEG_1_BSModsManager * 135.0f;
}
}   // namespace ns_init_DEG_135_BSModsManager

// @f4 0x142b414c0
namespace ns_init_DEG_150_BSModsManager {
extern float DEG_1_BSModsManager;
extern float DEG_150_BSModsManager;

// Derives one global setting from another at startup.
void init_DEG_150_BSModsManager()
{
    DEG_150_BSModsManager = DEG_1_BSModsManager * 150.0f;
}
}   // namespace ns_init_DEG_150_BSModsManager

// @f4 0x142b414e0
namespace ns_init_DEG_15_BSModsManager {
extern float DEG_1_BSModsManager;
extern float DEG_15_BSModsManager;

// Derives one global setting from another at startup.
void init_DEG_15_BSModsManager()
{
    DEG_15_BSModsManager = DEG_1_BSModsManager * 15.0f;
}
}   // namespace ns_init_DEG_15_BSModsManager

// @f4 0x142b41500
namespace ns_init_DEG_180_BSModsManager {
extern float DEG_1_BSModsManager;
extern float DEG_180_BSModsManager;

// Derives one global setting from another at startup.
void init_DEG_180_BSModsManager()
{
    DEG_180_BSModsManager = DEG_1_BSModsManager * 180.0f;
}
}   // namespace ns_init_DEG_180_BSModsManager

// @f4 0x142b41520
namespace ns_init_DEG_1_BSModsManager {
extern "C" float DEG_TO_RAD_BSModsManager;
extern "C" float DEG_1_BSModsManager;

void init_DEG_1_BSModsManager()
{
    float val = DEG_TO_RAD_BSModsManager;
    DEG_1_BSModsManager = val;
}
}   // namespace ns_init_DEG_1_BSModsManager

// @f4 0x142b41540
namespace ns_init_DEG_270_BSModsManager {
extern float DEG_1_BSModsManager;
extern float DEG_270_BSModsManager;

// Derives one global setting from another at startup.
void init_DEG_270_BSModsManager()
{
    DEG_270_BSModsManager = DEG_1_BSModsManager * 270.0f;
}
}   // namespace ns_init_DEG_270_BSModsManager

// @f4 0x142b41560
namespace ns_init_DEG_30_BSModsManager {
extern float DEG_1_BSModsManager;
extern float DEG_30_BSModsManager;

// Derives one global setting from another at startup.
void init_DEG_30_BSModsManager()
{
    DEG_30_BSModsManager = DEG_1_BSModsManager * 30.0f;
}
}   // namespace ns_init_DEG_30_BSModsManager

// @f4 0x142b41580
namespace ns_init_DEG_360_BSModsManager {
extern float DEG_1_BSModsManager;
extern float DEG_360_BSModsManager;

// Derives one global setting from another at startup.
void init_DEG_360_BSModsManager()
{
    DEG_360_BSModsManager = DEG_1_BSModsManager * 360.0f;
}
}   // namespace ns_init_DEG_360_BSModsManager

// @f4 0x142b415a0
namespace ns_init_DEG_45_BSModsManager {
extern float DEG_1_BSModsManager;
extern float DEG_45_BSModsManager;

// Derives one global setting from another at startup.
void init_DEG_45_BSModsManager()
{
    DEG_45_BSModsManager = DEG_1_BSModsManager * 45.0f;
}
}   // namespace ns_init_DEG_45_BSModsManager

// @f4 0x142b415c0
namespace ns_init_DEG_5_BSModsManager {
extern float DEG_1_BSModsManager;
extern float DEG_5_BSModsManager;

// Derives one global setting from another at startup.
void init_DEG_5_BSModsManager()
{
    DEG_5_BSModsManager = DEG_1_BSModsManager * 5.0f;
}
}   // namespace ns_init_DEG_5_BSModsManager

// @f4 0x142b415e0
namespace ns_init_DEG_60_BSModsManager {
extern float DEG_1_BSModsManager;
extern float DEG_60_BSModsManager;

// Derives one global setting from another at startup.
void init_DEG_60_BSModsManager()
{
    DEG_60_BSModsManager = DEG_1_BSModsManager * 60.0f;
}
}   // namespace ns_init_DEG_60_BSModsManager

// @f4 0x142b41600
namespace ns_init_DEG_75_BSModsManager {
extern float DEG_1_BSModsManager;
extern float DEG_75_BSModsManager;

// Derives one global setting from another at startup.
void init_DEG_75_BSModsManager()
{
    DEG_75_BSModsManager = DEG_1_BSModsManager * 75.0f;
}
}   // namespace ns_init_DEG_75_BSModsManager

// @f4 0x142b41620
namespace ns_init_DEG_90_BSModsManager {
extern float DEG_1_BSModsManager;
extern float DEG_90_BSModsManager;

// Derives one global setting from another at startup.
void init_DEG_90_BSModsManager()
{
    DEG_90_BSModsManager = DEG_1_BSModsManager * 90.0f;
}
}   // namespace ns_init_DEG_90_BSModsManager

// @f4 0x142b41640
namespace ns_init_uiDefaultNumSearchResults {
// src: placeholder name init_uiDefaultNumSearchResults (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b41640)

extern SettingT<INISettingCollection> uiDefaultNumSearchResults;
extern void atexit_uiDefaultNumSearchResults();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS_2) { etMemContextS_2 = value; }
    ~ContextScope() { etMemContextS_2 = previous; }
};

struct SettingLifetime {
    ~SettingLifetime();   // Setting::~Setting
};

struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&uiDefaultNumSearchResults);
    }
};

int init_uiDefaultNumSearchResults()
{
    reinterpret_cast<SettingInit &>(uiDefaultNumSearchResults).SettingInit::SettingInit();
    return atexit(atexit_uiDefaultNumSearchResults);
}
}   // namespace ns_init_uiDefaultNumSearchResults

// @f4 0x142b416b0
namespace ns_init_uiDownloadBufferSize {
// src: placeholder name init_uiDownloadBufferSize (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b416b0)

extern SettingT<INISettingCollection> uiDownloadBufferSize_2;
extern void atexit_uiDownloadBufferSize();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS_2) { etMemContextS_2 = value; }
    ~ContextScope() { etMemContextS_2 = previous; }
};

struct SettingLifetime {
    ~SettingLifetime();   // Setting::~Setting
};

struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&uiDownloadBufferSize_2);
    }
};

int init_uiDownloadBufferSize()
{
    reinterpret_cast<SettingInit &>(uiDownloadBufferSize_2).SettingInit::SettingInit();
    return atexit(atexit_uiDownloadBufferSize);
}
}   // namespace ns_init_uiDownloadBufferSize

// @f4 0x142b41720
namespace ns_init_uiUploadBufferSize {
// src: placeholder name init_uiUploadBufferSize (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b41720)

extern SettingT<INISettingCollection> uiUploadBufferSize_2;
extern void atexit_uiUploadBufferSize();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS_2) { etMemContextS_2 = value; }
    ~ContextScope() { etMemContextS_2 = previous; }
};

struct SettingLifetime {
    ~SettingLifetime();   // Setting::~Setting
};

struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&uiUploadBufferSize_2);
    }
};

int init_uiUploadBufferSize()
{
    reinterpret_cast<SettingInit &>(uiUploadBufferSize_2).SettingInit::SettingInit();
    return atexit(atexit_uiUploadBufferSize);
}
}   // namespace ns_init_uiUploadBufferSize

// @f4 0x142c04200
namespace ns_atexit_uiDefaultNumSearchResults {
// src: placeholder name atexit_uiDefaultNumSearchResults (dynamic atexit destructor of an INI setting; PC_PDB_2019 0x142c04200)

extern SettingT<INISettingCollection> uiDefaultNumSearchResults;

void atexit_uiDefaultNumSearchResults()
{
    uiDefaultNumSearchResults.~SettingT();
}
}   // namespace ns_atexit_uiDefaultNumSearchResults

// @f4 0x142c04250
namespace ns_atexit_uiDownloadBufferSize {
extern SettingT<INISettingCollection> uiDownloadBufferSize_2;

// Atexit destructor of the INI setting uiDownloadBufferSize (BSModsManager.cpp).
// src: PC_PDB_2019 0x142c04250
void atexit_uiDownloadBufferSize()
{
    uiDownloadBufferSize_2.~SettingT();
}
}   // namespace ns_atexit_uiDownloadBufferSize

// @f4 0x142c042a0
namespace ns_atexit_uiUploadBufferSize {
// `dynamic atexit destructor for 'uiUploadBufferSize'' (BSModsManager.cpp)
// src: PC_PDB_2019 0x142c042a0
// The object (key "uiUploadBufferSize:Bethesda.net") is not in the shared symbol map yet, so it is referenced by address.
extern SettingT<INISettingCollection> uiUploadBufferSize_2;

void atexit_uiUploadBufferSize()
{
    uiUploadBufferSize_2.~SettingT<INISettingCollection>();
}
}   // namespace ns_atexit_uiUploadBufferSize
