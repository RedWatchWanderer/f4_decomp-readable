// Functions of shared/tesforms/gameplay/TESScriptFunctions_Console in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <algorithm>
#include <stdio.h>
#include <stdarg.h>
#include <xutility>
#include "MemoryManager.h"
#include <atomic>
#include "BSFixedString.h"
#include <functional>
#include <vector>
#include <string.h>
#include "SCRIPT_PARAMETER.h"
#include "ScriptLocals.h"
#include "TESObjectREFR.h"
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x140551b50
namespace ns_std_Func_impl_Copy_TESScriptFunctions_Console_2 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_13e98d26...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 0: _Copy (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* std_Func_impl_vftable_33;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate_u_int64_u_int64(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda13e98d26
{
};

struct Lambda13e98d26FuncImpl
{
    template <class Other>
    Lambda13e98d26FuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&std_Func_impl_vftable_33), callee(func), allocator(al)
    {
    }
    Lambda13e98d26FuncImpl* _Copy(void* where);

    const void* vftable;
    Lambda13e98d26 callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambda13e98d26FuncImpl* Lambda13e98d26FuncImpl::_Copy(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambda13e98d26FuncImpl(callee);
    return static_cast<Lambda13e98d26FuncImpl*>(where);
}
}   // namespace ns_std_Func_impl_Copy_TESScriptFunctions_Console_2

// @f4 0x140551bc0
namespace ns_std_Func_impl_Copy_TESScriptFunctions_Console_3 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_22;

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

// The stored function object: the vtable followed by the lambda's six captures.
struct ScriptArrayCallbackImpl6 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    void* capture4;
    void* capture5;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_2d6b8ee094eebaded7bb8a988c4d0739>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl6* ThreadScrapFunction_2d6b8ee0_Copy(const ScriptArrayCallbackImpl6* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl6* copy = static_cast<ScriptArrayCallbackImpl6*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl6*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl6)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_22;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
        copy->capture4 = impl->capture4;
        copy->capture5 = impl->capture5;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_TESScriptFunctions_Console_3

// @f4 0x140551c60
namespace ns_std_Func_impl_Copy_TESScriptFunctions_Console_4 {
// vtable of std::_Func_impl<_Callable_obj<lambda>, BSTThreadScrapSTLAllocator<void>, bool,
// BSScrapArray<BSScript::Variable>&> for this lambda
extern const void* const std_Func_impl_vftable_19;

// The stored function object: the vtable followed by the lambda's capture.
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

struct ScriptArrayCallbackImpl {
    const void* vtable;
    void* capture;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<...lambda..., BSTThreadScrapSTLAllocator<void>, ...>::_Copy): copies the stored lambda
// into the given storage, or into a block from the thread's scrap heap
ScriptArrayCallbackImpl* std_Func_impl_Copy_TESScriptFunctions_Console_2(const ScriptArrayCallbackImpl* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl* copy = static_cast<ScriptArrayCallbackImpl*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_19;
        copy->capture = impl->capture;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_TESScriptFunctions_Console_4

// @f4 0x140551ce0
namespace ns_std_Func_impl_Copy_TESScriptFunctions_Console_5 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_37beb9fc...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 0: _Copy (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* std_Func_impl_vftable_34;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate_u_int64_u_int64(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda37beb9fc
{
};

struct Lambda37beb9fcFuncImpl
{
    template <class Other>
    Lambda37beb9fcFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&std_Func_impl_vftable_34), callee(func), allocator(al)
    {
    }
    Lambda37beb9fcFuncImpl* _Copy(void* where);

    const void* vftable;
    Lambda37beb9fc callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambda37beb9fcFuncImpl* Lambda37beb9fcFuncImpl::_Copy(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambda37beb9fcFuncImpl(callee);
    return static_cast<Lambda37beb9fcFuncImpl*>(where);
}
}   // namespace ns_std_Func_impl_Copy_TESScriptFunctions_Console_5

// @f4 0x140551d50
namespace ns_std_Func_impl_Copy_TESScriptFunctions_Console_6 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_48efb91e...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 0: _Copy (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* std_Func_impl_vftable_35;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate_u_int64_u_int64(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda48efb91e
{
};

struct Lambda48efb91eFuncImpl
{
    template <class Other>
    Lambda48efb91eFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&std_Func_impl_vftable_35), callee(func), allocator(al)
    {
    }
    Lambda48efb91eFuncImpl* _Copy(void* where);

    const void* vftable;
    Lambda48efb91e callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambda48efb91eFuncImpl* Lambda48efb91eFuncImpl::_Copy(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambda48efb91eFuncImpl(callee);
    return static_cast<Lambda48efb91eFuncImpl*>(where);
}
}   // namespace ns_std_Func_impl_Copy_TESScriptFunctions_Console_6

// @f4 0x140551dc0
namespace ns_std_Func_impl_Copy_TESScriptFunctions_Console_7 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_27;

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

// The stored function object: the vtable followed by the lambda's six captures.
struct ScriptArrayCallbackImpl6 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    void* capture4;
    void* capture5;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_4ebcbf817bc4f7282d9d2977d2448ad1>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl6* ThreadScrapFunction_4ebcbf81_Copy(const ScriptArrayCallbackImpl6* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl6* copy = static_cast<ScriptArrayCallbackImpl6*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl6*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl6)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_27;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
        copy->capture4 = impl->capture4;
        copy->capture5 = impl->capture5;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_TESScriptFunctions_Console_7

// @f4 0x140551e60
namespace ns_std_Func_impl_Copy_TESScriptFunctions_Console_8 {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* std_Func_impl_vftable_16[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

struct RenderCallback
{
    const void* dispatch;
    uint8_t callable;
    uint8_t allocator;

    RenderCallback* std_Func_impl_Copy_TESScriptFunctions_Console_3(void* destination) const;
};

RenderCallback* RenderCallback::std_Func_impl_Copy_TESScriptFunctions_Console_3(void* destination) const
{
    if (!destination)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        destination = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(RenderCallback), 0, false);
        if (!destination)
            std::_Xbad_alloc();
    }
    RenderCallback* copy = static_cast<RenderCallback*>(destination);
    copy->dispatch = std_Func_impl_vftable_16;
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_TESScriptFunctions_Console_8

// @f4 0x140551ec0
namespace ns_std_Func_impl_Copy_TESScriptFunctions_Console_9 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_8011a55e...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 0: _Copy (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* std_Func_impl_vftable_30;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate_u_int64_u_int64(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda8011a55e
{
};

struct Lambda8011a55eFuncImpl
{
    template <class Other>
    Lambda8011a55eFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&std_Func_impl_vftable_30), callee(func), allocator(al)
    {
    }
    Lambda8011a55eFuncImpl* _Copy(void* where);

    const void* vftable;
    Lambda8011a55e callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambda8011a55eFuncImpl* Lambda8011a55eFuncImpl::_Copy(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambda8011a55eFuncImpl(callee);
    return static_cast<Lambda8011a55eFuncImpl*>(where);
}
}   // namespace ns_std_Func_impl_Copy_TESScriptFunctions_Console_9

// @f4 0x140551f30
namespace ns_std_Func_impl_Copy_TESScriptFunctions_Console_10 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_80b87164...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 0: _Copy (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* std_Func_impl_vftable_32;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate_u_int64_u_int64(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda80b87164
{
};

struct Lambda80b87164FuncImpl
{
    template <class Other>
    Lambda80b87164FuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&std_Func_impl_vftable_32), callee(func), allocator(al)
    {
    }
    Lambda80b87164FuncImpl* _Copy(void* where);

    const void* vftable;
    Lambda80b87164 callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambda80b87164FuncImpl* Lambda80b87164FuncImpl::_Copy(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambda80b87164FuncImpl(callee);
    return static_cast<Lambda80b87164FuncImpl*>(where);
}
}   // namespace ns_std_Func_impl_Copy_TESScriptFunctions_Console_10

// @f4 0x140551fa0
namespace ns_std_Func_impl_Copy_TESScriptFunctions_Console_11 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_26[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate_u_int64_u_int64(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Lambda
{
	void* f0;
	void* f8;
	void* f10;
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(std_Func_impl_vftable_26), kCallable(a) {}
};

void* std_Func_impl_Copy_TESScriptFunctions_Console_4(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate_u_int64_u_int64(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace ns_std_Func_impl_Copy_TESScriptFunctions_Console_11

// @f4 0x140552030
namespace ns_std_Func_impl_Copy_TESScriptFunctions_Console_12 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_9ef11ac1...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 0: _Copy (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* std_Func_impl_vftable_29;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate_u_int64_u_int64(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda9ef11ac1
{
};

struct Lambda9ef11ac1FuncImpl
{
    template <class Other>
    Lambda9ef11ac1FuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&std_Func_impl_vftable_29), callee(func), allocator(al)
    {
    }
    Lambda9ef11ac1FuncImpl* _Copy(void* where);

    const void* vftable;
    Lambda9ef11ac1 callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambda9ef11ac1FuncImpl* Lambda9ef11ac1FuncImpl::_Copy(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambda9ef11ac1FuncImpl(callee);
    return static_cast<Lambda9ef11ac1FuncImpl*>(where);
}
}   // namespace ns_std_Func_impl_Copy_TESScriptFunctions_Console_12

// @f4 0x1405520a0
namespace ns_std_Func_impl_Copy_TESScriptFunctions_Console_13 {
// vtable of std::_Func_impl<_Callable_obj<lambda>, BSTThreadScrapSTLAllocator<void>, BSContainer::ForEachResult,
// unsigned int, float> for this capture-less lambda
extern const void* const std_Func_impl_vftable_36;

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

struct ForEachResultCallbackImpl {
    const void* vtable;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<...lambda..., BSTThreadScrapSTLAllocator<void>, BSContainer::ForEachResult, ...>::_Copy):
// copies the stored lambda into the given storage, or into a block from the thread's scrap heap
ForEachResultCallbackImpl* std_Func_impl_Copy_TESScriptFunctions_Console_5(const ForEachResultCallbackImpl* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ForEachResultCallbackImpl* copy = static_cast<ForEachResultCallbackImpl*>(where);
    if (!copy) {
        copy = static_cast<ForEachResultCallbackImpl*>(allocator.allocate(sizeof(ForEachResultCallbackImpl)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_36;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_TESScriptFunctions_Console_13

// @f4 0x140552110
namespace ns_std_Func_impl_Copy_TESScriptFunctions_Console_14 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_b0b33eca...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 0: _Copy (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* std_Func_impl_vftable_28;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate_u_int64_u_int64(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdab0b33eca
{
};

struct Lambdab0b33ecaFuncImpl
{
    template <class Other>
    Lambdab0b33ecaFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&std_Func_impl_vftable_28), callee(func), allocator(al)
    {
    }
    Lambdab0b33ecaFuncImpl* _Copy(void* where);

    const void* vftable;
    Lambdab0b33eca callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambdab0b33ecaFuncImpl* Lambdab0b33ecaFuncImpl::_Copy(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambdab0b33ecaFuncImpl(callee);
    return static_cast<Lambdab0b33ecaFuncImpl*>(where);
}
}   // namespace ns_std_Func_impl_Copy_TESScriptFunctions_Console_14

// @f4 0x140552180
namespace ns_std_Func_impl_Copy_TESScriptFunctions_Console_15 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_23;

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

// The stored function object: the vtable followed by the lambda's six captures.
struct ScriptArrayCallbackImpl6 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    void* capture4;
    void* capture5;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_ba9be308207c335d9f716b9c88a731e2>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl6* ThreadScrapFunction_ba9be308_Copy(const ScriptArrayCallbackImpl6* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl6* copy = static_cast<ScriptArrayCallbackImpl6*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl6*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl6)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_23;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
        copy->capture4 = impl->capture4;
        copy->capture5 = impl->capture5;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_TESScriptFunctions_Console_15

// @f4 0x140552220
namespace ns_std_Func_impl_Copy_TESScriptFunctions_Console_16 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char std_Func_impl_vftable_17;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Copy_TESScriptFunctions_Console_6(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Copy_TESScriptFunctions_Console_6(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

		dest = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &std_Func_impl_vftable_17;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace ns_std_Func_impl_Copy_TESScriptFunctions_Console_16

// @f4 0x1405522a0
namespace ns_std_Func_impl_Copy_TESScriptFunctions_Console_17 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_beab7441...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 0: _Copy (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* std_Func_impl_vftable_37;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate_u_int64_u_int64(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdabeab7441
{
};

struct Lambdabeab7441FuncImpl
{
    template <class Other>
    Lambdabeab7441FuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&std_Func_impl_vftable_37), callee(func), allocator(al)
    {
    }
    Lambdabeab7441FuncImpl* _Copy(void* where);

    const void* vftable;
    Lambdabeab7441 callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambdabeab7441FuncImpl* Lambdabeab7441FuncImpl::_Copy(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambdabeab7441FuncImpl(callee);
    return static_cast<Lambdabeab7441FuncImpl*>(where);
}
}   // namespace ns_std_Func_impl_Copy_TESScriptFunctions_Console_17

// @f4 0x140552310
namespace ns_std_Func_impl_Copy_TESScriptFunctions_Console_18 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_24;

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

// The stored function object: the vtable followed by the lambda's six captures.
struct ScriptArrayCallbackImpl6 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    void* capture4;
    void* capture5;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_d628282d615ee146795c281527b66ba1>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl6* ThreadScrapFunction_d628282d_Copy(const ScriptArrayCallbackImpl6* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl6* copy = static_cast<ScriptArrayCallbackImpl6*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl6*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl6)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_24;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
        copy->capture4 = impl->capture4;
        copy->capture5 = impl->capture5;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_TESScriptFunctions_Console_18

// @f4 0x1405523b0
namespace ns_std_Func_impl_Copy_TESScriptFunctions_Console_19 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_18;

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

// The stored function object: the vtable followed by the lambda's four captures.
struct ScriptArrayCallbackImpl4 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_de5fa4cfc080620cf719239da513c45b>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl4* ThreadScrapFunction_de5fa4cf_Copy(const ScriptArrayCallbackImpl4* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl4* copy = static_cast<ScriptArrayCallbackImpl4*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl4*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl4)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_18;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_TESScriptFunctions_Console_19

// @f4 0x140552440
namespace ns_std_Func_impl_Copy_TESScriptFunctions_Console_20 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_25;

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

// The stored function object: the vtable followed by the lambda's six captures.
struct ScriptArrayCallbackImpl6 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    void* capture4;
    void* capture5;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_e6a7dd0792c8290a0b473794b0ea4e78>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl6* ThreadScrapFunction_e6a7dd07_Copy(const ScriptArrayCallbackImpl6* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl6* copy = static_cast<ScriptArrayCallbackImpl6*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl6*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl6)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_25;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
        copy->capture4 = impl->capture4;
        copy->capture5 = impl->capture5;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_TESScriptFunctions_Console_20

// @f4 0x1405524e0
namespace ns_std_Func_impl_Copy_TESScriptFunctions_Console_21 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_eea0087e...>, BSTThreadScrapSTLAllocator<void>,
// BSContainer::ForEachResult, unsigned int, float>, virtual slot 0: _Copy (VS2012 <functional>: clone into the
// given storage or a fresh thread scrap heap block).

extern const void* std_Func_impl_vftable_31;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate_u_int64_u_int64(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct ForEachLambda
{
};

struct ForEachLambdaFuncImpl
{
    template <class Other>
    ForEachLambdaFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&std_Func_impl_vftable_31), callee(func), allocator(al)
    {
    }
    ForEachLambdaFuncImpl* _Copy(void* where);

    const void* vftable;
    ForEachLambda callee;
    BSTThreadScrapSTLAllocator allocator;
};

ForEachLambdaFuncImpl* ForEachLambdaFuncImpl::_Copy(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) ForEachLambdaFuncImpl(callee);
    return static_cast<ForEachLambdaFuncImpl*>(where);
}
}   // namespace ns_std_Func_impl_Copy_TESScriptFunctions_Console_21

// @f4 0x140552550
namespace ns_std_Func_impl_Copy_TESScriptFunctions_Console_22 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<SetPapyrusVarFunctor>, BSTThreadScrapSTLAllocator<void>,
// BSContainer::ForEachResult, BSScript::Object*>, virtual slot 0: _Copy (clone into the given storage or a
// thread scrap heap block).

extern const void* std_Func_impl_vftable_20;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate_u_int64_u_int64(void* heap, size_t size, uint32_t alignment);

struct BSFixedString;
void BSFixedString_ctor_BSFixedString(BSFixedString* self, const BSFixedString* rhs) throw();   // BSFixedString copy constructor

struct BSIntrusiveRefCounted
{
    void* vtable;
    volatile long refCount;
};

struct ObjectPtr
{
    ObjectPtr(const ObjectPtr& rhs) : ptr(rhs.ptr)
    {
        if (rhs.ptr)
            _InterlockedIncrement(&rhs.ptr->refCount);
    }
    BSIntrusiveRefCounted* ptr;
};

struct BSFixedString
{
    BSFixedString(const BSFixedString& rhs) { BSFixedString_ctor_BSFixedString(this, &rhs); }
    const char* data;
};

struct SetPapyrusVarFunctor
{
    ObjectPtr object;
    BSFixedString name;
    void* value;
};

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x28, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct SetPapyrusVarFunctorFuncImpl
{
    template <class Other>
    SetPapyrusVarFunctorFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&std_Func_impl_vftable_20), callee(func), allocator(al)
    {
    }
    SetPapyrusVarFunctorFuncImpl* _Copy(void* where);

    const void* vftable;
    SetPapyrusVarFunctor callee;
    BSTThreadScrapSTLAllocator allocator;
};

SetPapyrusVarFunctorFuncImpl* SetPapyrusVarFunctorFuncImpl::_Copy(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) SetPapyrusVarFunctorFuncImpl(callee);
    return static_cast<SetPapyrusVarFunctorFuncImpl*>(where);
}
}   // namespace ns_std_Func_impl_Copy_TESScriptFunctions_Console_22

// @f4 0x140552630
namespace ns_std_Func_impl_Delete_this_TESScriptFunctions_Console {
// src: RTTI. std::_Func_impl<std::_Callable_fun<bool (*)(BSScrapArray<BSScript::Variable>&)>,
// BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>, virtual slot 4: _Delete_this
// (VS2012 <functional>: destroy through the virtual destructor, then hand the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct ScrapArrayFuncImpl
{
    virtual ScrapArrayFuncImpl* _Copy(void* where) = 0;
    virtual ScrapArrayFuncImpl* _Move(void* where) = 0;
    virtual bool _Do_call(void* array) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~ScrapArrayFuncImpl() {}

    bool (*callee)(void* array);
    BSTThreadScrapSTLAllocator allocator;
};

void ScrapArrayFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_TESScriptFunctions_Console

// @f4 0x140552690
namespace ns_std_Func_impl_Delete_this_TESScriptFunctions_Console_2 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_13e98d26...>, BSTThreadScrapSTLAllocator<void>,
// BSContainer::ForEachResult, unsigned int, float>, virtual slot 4: _Delete_this (VS2012 <functional>: destroy
// through the virtual destructor, then hand the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct ForEachUIntFloatLambdaFuncImpl
{
    virtual ForEachUIntFloatLambdaFuncImpl* _Copy(void* where) = 0;
    virtual ForEachUIntFloatLambdaFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~ForEachUIntFloatLambdaFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void ForEachUIntFloatLambdaFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_TESScriptFunctions_Console_2

// @f4 0x1405526f0
namespace ns_std_Func_impl_Delete_this_TESScriptFunctions_Console_3 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_2d6b8ee0...>, BSTThreadScrapSTLAllocator<void>,
// BSContainer::ForEachResult, BSScript::Object*>, virtual slot 4: _Delete_this (VS2012 <functional>: destroy
// through the virtual destructor, then hand the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct ForEachObjectLambda2d6bFuncImpl
{
    virtual ForEachObjectLambda2d6bFuncImpl* _Copy(void* where) = 0;
    virtual ForEachObjectLambda2d6bFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~ForEachObjectLambda2d6bFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void ForEachObjectLambda2d6bFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_TESScriptFunctions_Console_3

// @f4 0x140552750
namespace ns_std_Func_impl_Delete_this_TESScriptFunctions_Console_4 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_3265f8f8...>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>, virtual slot 4: _Delete_this (VS2012 <functional>: destroy
// through the virtual destructor, then hand the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct ScrapArrayLambda3265FuncImpl
{
    virtual ScrapArrayLambda3265FuncImpl* _Copy(void* where) = 0;
    virtual ScrapArrayLambda3265FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~ScrapArrayLambda3265FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void ScrapArrayLambda3265FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_TESScriptFunctions_Console_4

// @f4 0x1405527b0
namespace ns_std_Func_impl_Delete_this_TESScriptFunctions_Console_5 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_37beb9fc...>, BSTThreadScrapSTLAllocator<void>,
// BSContainer::ForEachResult, unsigned int, float>, virtual slot 4: _Delete_this (VS2012 <functional>: destroy
// through the virtual destructor, then hand the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct ForEachUIntFloatLambda37beFuncImpl
{
    virtual ForEachUIntFloatLambda37beFuncImpl* _Copy(void* where) = 0;
    virtual ForEachUIntFloatLambda37beFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~ForEachUIntFloatLambda37beFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void ForEachUIntFloatLambda37beFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_TESScriptFunctions_Console_5

// @f4 0x140552810
namespace ns_std_Func_impl_Delete_this_TESScriptFunctions_Console_6 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_48efb91e...>, BSTThreadScrapSTLAllocator<void>,
// BSContainer::ForEachResult, unsigned int, float>, virtual slot 4: _Delete_this (VS2012 <functional>: destroy
// through the virtual destructor, then hand the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct ForEachUIntFloatLambda48efFuncImpl
{
    virtual ForEachUIntFloatLambda48efFuncImpl* _Copy(void* where) = 0;
    virtual ForEachUIntFloatLambda48efFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~ForEachUIntFloatLambda48efFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void ForEachUIntFloatLambda48efFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_TESScriptFunctions_Console_6

// @f4 0x140552870
namespace ns_std_Func_impl_Delete_this_TESScriptFunctions_Console_7 {
struct MemoryManager;
struct ThreadScrapHeap;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
ThreadScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
void ScrapHeap_Deallocate(ThreadScrapHeap* heap, void* storage);

struct ScriptVisitor
{
    typedef void (*DestroyCallback)(ScriptVisitor*, uint32_t);
    static const size_t destroySlot = 5;
    const DestroyCallback* dispatch;

    void std_Func_impl_Delete_this_TESScriptFunctions_Console(bool releaseStorage);
};

void ScriptVisitor::std_Func_impl_Delete_this_TESScriptFunctions_Console(bool releaseStorage)
{
    dispatch[destroySlot](this, 0);
    if (releaseStorage)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ThreadScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
        ScrapHeap_Deallocate(heap, this);
    }
}
}   // namespace ns_std_Func_impl_Delete_this_TESScriptFunctions_Console_7

// @f4 0x1405528d0
namespace ns_std_Func_impl_Delete_this_TESScriptFunctions_Console_8 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_541a261e...>, std::allocator<std::function<void
// (Interface3D::Renderer*)>>, void, Interface3D::Renderer*>, virtual slot 4: _Delete_this (VS2012 <functional>:
// destroy through the virtual destructor, then free the block through the MemoryManager).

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

struct RendererLambda541aFuncImpl
{
    virtual RendererLambda541aFuncImpl* _Copy(void* where) = 0;
    virtual RendererLambda541aFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(void* renderer) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RendererLambda541aFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void RendererLambda541aFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_TESScriptFunctions_Console_8

// @f4 0x140552930
namespace ns_std_Func_impl_Delete_this_TESScriptFunctions_Console_9 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_8011a55e...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda8011a55eFuncImpl
{
    virtual Lambda8011a55eFuncImpl* _Copy(void* where) = 0;
    virtual Lambda8011a55eFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda8011a55eFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda8011a55eFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_TESScriptFunctions_Console_9

// @f4 0x140552990
namespace ns_std_Func_impl_Delete_this_TESScriptFunctions_Console_10 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_80b87164...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda80b87164FuncImpl
{
    virtual Lambda80b87164FuncImpl* _Copy(void* where) = 0;
    virtual Lambda80b87164FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda80b87164FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda80b87164FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_TESScriptFunctions_Console_10

// @f4 0x1405529f0
namespace ns_std_Func_impl_Delete_this_TESScriptFunctions_Console_11 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_8698aa50...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda8698aa50FuncImpl
{
    virtual Lambda8698aa50FuncImpl* _Copy(void* where) = 0;
    virtual Lambda8698aa50FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda8698aa50FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda8698aa50FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_TESScriptFunctions_Console_11

// @f4 0x140552a50
namespace ns_std_Func_impl_Delete_this_TESScriptFunctions_Console_12 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_9ef11ac1...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda9ef11ac1FuncImpl
{
    virtual Lambda9ef11ac1FuncImpl* _Copy(void* where) = 0;
    virtual Lambda9ef11ac1FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda9ef11ac1FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda9ef11ac1FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_TESScriptFunctions_Console_12

// @f4 0x140552ab0
namespace ns_std_Func_impl_Delete_this_TESScriptFunctions_Console_13 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_a268fc89...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdaa268fc89FuncImpl
{
    virtual Lambdaa268fc89FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaa268fc89FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaa268fc89FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaa268fc89FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_TESScriptFunctions_Console_13

// @f4 0x140552b10
namespace ns_std_Func_impl_Delete_this_TESScriptFunctions_Console_14 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_b0b33eca...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdab0b33ecaFuncImpl
{
    virtual Lambdab0b33ecaFuncImpl* _Copy(void* where) = 0;
    virtual Lambdab0b33ecaFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdab0b33ecaFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdab0b33ecaFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_TESScriptFunctions_Console_14

// @f4 0x140552b70
namespace ns_std_Func_impl_Delete_this_TESScriptFunctions_Console_15 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_ba9be308...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdaba9be308FuncImpl
{
    virtual Lambdaba9be308FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaba9be308FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaba9be308FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaba9be308FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_TESScriptFunctions_Console_15

// @f4 0x140552bd0
namespace ns_std_Func_impl_Delete_this_TESScriptFunctions_Console_16 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_bddc1f6b...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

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

struct Lambdabddc1f6bFuncImpl
{
    virtual Lambdabddc1f6bFuncImpl* _Copy(void* where) = 0;
    virtual Lambdabddc1f6bFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdabddc1f6bFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdabddc1f6bFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_TESScriptFunctions_Console_16

// @f4 0x140552c30
namespace ns_std_Func_impl_Delete_this_TESScriptFunctions_Console_17 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_beab7441...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdabeab7441FuncImpl
{
    virtual Lambdabeab7441FuncImpl* _Copy(void* where) = 0;
    virtual Lambdabeab7441FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdabeab7441FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdabeab7441FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_TESScriptFunctions_Console_17

// @f4 0x140552c90
namespace ns_std_Func_impl_Delete_this_TESScriptFunctions_Console_18 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_d628282d...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdad628282dFuncImpl
{
    virtual Lambdad628282dFuncImpl* _Copy(void* where) = 0;
    virtual Lambdad628282dFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdad628282dFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdad628282dFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_TESScriptFunctions_Console_18

// @f4 0x140552cf0
namespace ns_std_Func_impl_Delete_this_TESScriptFunctions_Console_19 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_de5fa4cf...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdade5fa4cfFuncImpl
{
    virtual Lambdade5fa4cfFuncImpl* _Copy(void* where) = 0;
    virtual Lambdade5fa4cfFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdade5fa4cfFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdade5fa4cfFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_TESScriptFunctions_Console_19

// @f4 0x140552d50
namespace ns_std_Func_impl_Delete_this_TESScriptFunctions_Console_20 {
struct ManagedObject
{
    virtual ~ManagedObject();
    virtual void Update();
    virtual void Load();
    virtual void Save();
    virtual void Reset();
    virtual void Destroy(uint32_t flags);
};

struct MemoryManager;
struct ObjectHeap;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
ObjectHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
void ScrapHeap_Deallocate(ObjectHeap* heap, ManagedObject* object);

void std_Func_impl_Delete_this_TESScriptFunctions_Console_2(ManagedObject* object, bool releaseMemory)
{
    object->Destroy(0);
    if (releaseMemory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), object);
    }
}
}   // namespace ns_std_Func_impl_Delete_this_TESScriptFunctions_Console_20

// @f4 0x140552db0
namespace ns_std_Func_impl_Delete_this_TESScriptFunctions_Console_21 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_eea0087e...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdaeea0087eFuncImpl
{
    virtual Lambdaeea0087eFuncImpl* _Copy(void* where) = 0;
    virtual Lambdaeea0087eFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaeea0087eFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaeea0087eFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_TESScriptFunctions_Console_21

// @f4 0x140552e10
namespace ns_std_Func_impl_Delete_this_TESScriptFunctions_Console_22 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<SetPapyrusVarFunctor>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct SetPapyrusVarFunctorFuncImpl
{
    virtual SetPapyrusVarFunctorFuncImpl* _Copy(void* where) = 0;
    virtual SetPapyrusVarFunctorFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~SetPapyrusVarFunctorFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void SetPapyrusVarFunctorFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_TESScriptFunctions_Console_22

// @f4 0x140552e70
namespace ns_std_Func_impl_Do_call_TESScriptFunctions_Console {
// std::_Func_impl wrapping a plain function pointer.  src: RTTI (class key)
// The stored callable is a function pointer at offset 8, after the vtable pointer.
namespace BSScript {
class Variable;
}
template <class T>
class BSScrapArray;

class FuncImpl {
public:
    virtual bool std_Func_impl_Do_call_TESScriptFunctions_Console(BSScrapArray<BSScript::Variable>& arg);

    bool (*fn)(BSScrapArray<BSScript::Variable>&);
};

// Forwards the argument to the stored function pointer in tail position.
bool FuncImpl::std_Func_impl_Do_call_TESScriptFunctions_Console(BSScrapArray<BSScript::Variable>& arg)
{
    return fn(arg);
}
}   // namespace ns_std_Func_impl_Do_call_TESScriptFunctions_Console

// @f4 0x140552e80
namespace ns_std_Func_impl_Do_call_TESScriptFunctions_Console_2 {
// console log the timer dump prints to
extern void* BSTSingletonSDMBase_pinstanceS_54;
// "\tGame-time timer %u expires in %.2f hours"
extern const char string_388[];
// formatted print to the console log
void ConsoleLog_PrintLine(void* log, const char* format, ...);

// src: STRING "\tGame-time timer %u expires in %.2f hours": per-timer callback of a timer dump (prints one line,
// keeps iterating)
uint32_t PrintGameTimeTimer(const void* context, const uint32_t& timerID, const float& remaining)
{
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_54, string_388, timerID, remaining);
    return 1;
}
}   // namespace ns_std_Func_impl_Do_call_TESScriptFunctions_Console_2

// @f4 0x140552ec0
namespace ns_std_Func_impl_Do_call_TESScriptFunctions_Console_3 {
void lambda_2d6b8ee0_operator_call(void*, void*);

void std_Func_impl_Do_call_TESScriptFunctions_Console_2(void* rcx, void* rdx)
{
    rdx = *(void**)rdx;
    rcx = (void*)((uintptr_t)rcx + 8);
    lambda_2d6b8ee0_operator_call(rcx, rdx);
}
}   // namespace ns_std_Func_impl_Do_call_TESScriptFunctions_Console_3

// @f4 0x140552f20
namespace ns_std_Func_impl_Do_call_TESScriptFunctions_Console_5 {
// console log the timer dump prints to
extern void* BSTSingletonSDMBase_pinstanceS_54;
// "\tReal-time timer %u expires in %.2f seconds"
extern const char string_387[];
// formatted print to the console log
void ConsoleLog_PrintLine(void* log, const char* format, ...);

// src: STRING "\tReal-time timer %u expires in %.2f seconds": per-timer callback of a timer dump (prints one line,
// keeps iterating)
uint32_t PrintRealTimeTimer(const void* context, const uint32_t& timerID, const float& remaining)
{
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_54, string_387, timerID, remaining);
    return 1;
}
}   // namespace ns_std_Func_impl_Do_call_TESScriptFunctions_Console_5

// @f4 0x140552f60
namespace ns_std_Func_impl_Do_call_TESScriptFunctions_Console_6 {
// console log the timer dump prints to
extern void* BSTSingletonSDMBase_pinstanceS_54;
// "\tGame-time timer %u expires in %.2f hours"
extern const char string_388[];
// formatted print to the console log
void ConsoleLog_PrintLine(void* log, const char* format, ...);

// src: STRING "\tGame-time timer %u expires in %.2f hours": per-timer callback of a timer dump (prints one line,
// keeps iterating)
uint32_t PrintGameTimeTimer(const void* context, const uint32_t& timerID, const float& remaining)
{
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_54, string_388, timerID, remaining);
    return 1;
}
}   // namespace ns_std_Func_impl_Do_call_TESScriptFunctions_Console_6

// @f4 0x140552fa0
namespace ns_std_Func_impl_Do_call_TESScriptFunctions_Console_7 {
void lambda_4ebcbf81_operator_call(void*, void*);

void std_Func_impl_Do_call_TESScriptFunctions_Console_4(void* rcx, void* rdx)
{
    rdx = *(void**)rdx;
    rcx = (void*)((uintptr_t)rcx + 8);
    lambda_4ebcbf81_operator_call(rcx, rdx);
}
}   // namespace ns_std_Func_impl_Do_call_TESScriptFunctions_Console_7

// @f4 0x140552fb0
namespace ns_std_Func_impl_Do_call_Interface3D_Renderer {
class SubObject
{
public:
    const char* BSFixedString_QString();
};

struct Node
{
    unsigned char unknown000[0x4c];
    uint8_t enabled;
    unsigned char unknown04D[0x1bb];
    SubObject unknown208;
};

extern char string_2[];
extern void* BSTSingletonSDMBase_pinstanceS_54;

void ConsoleLog_PrintLine(void* logger, const char* format, const char* name, const char* status);

void std_Func_impl_Do_call_Interface3D_Renderer(void* context, Node* const& object)
{
    Node* node = object;
    SubObject* sub = &node->unknown208;
    uint8_t enabled = node->enabled;
    const char* name = sub->BSFixedString_QString();
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_54, "   %s %s", name, enabled ? ": ENABLED" : string_2);
}
}   // namespace ns_std_Func_impl_Do_call_Interface3D_Renderer

// @f4 0x140553000
namespace ns_std_Func_impl_Do_call_TESScriptFunctions_Console_8 {
// console log the timer dump prints to
extern void* BSTSingletonSDMBase_pinstanceS_54;
// "\tReal-time timer %u expires in %.2f seconds"
extern const char string_387[];
// formatted print to the console log
void ConsoleLog_PrintLine(void* log, const char* format, ...);

// src: STRING "\tReal-time timer %u expires in %.2f seconds": per-timer callback of a timer dump (prints one line,
// keeps iterating)
uint32_t PrintRealTimeTimer(const void* context, const uint32_t& timerID, const float& remaining)
{
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_54, string_387, timerID, remaining);
    return 1;
}
}   // namespace ns_std_Func_impl_Do_call_TESScriptFunctions_Console_8

// @f4 0x140553040
namespace ns_std_Func_impl_Do_call_TESScriptFunctions_Console_9 {
// console log the timer dump prints to
extern void* BSTSingletonSDMBase_pinstanceS_54;
// "\tReal-time timer %u expires in %.2f seconds"
extern const char string_387[];
// formatted print to the console log
void ConsoleLog_PrintLine(void* log, const char* format, ...);

// src: STRING "\tReal-time timer %u expires in %.2f seconds": per-timer callback of a timer dump (prints one line,
// keeps iterating)
uint32_t PrintRealTimeTimer(const void* context, const uint32_t& timerID, const float& remaining)
{
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_54, string_387, timerID, remaining);
    return 1;
}
}   // namespace ns_std_Func_impl_Do_call_TESScriptFunctions_Console_9

// @f4 0x140553080
namespace ns_std_Func_impl_Do_call_void_TESScriptFunctions_Console {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_8698aa50_operator_call(void*);

void std_Func_impl_Do_call_void_TESScriptFunctions_Console(Object* apArg1)
{
    lambda_8698aa50_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_void_TESScriptFunctions_Console

// @f4 0x140553090
namespace ns_std_Func_impl_Do_call_TESScriptFunctions_Console_10 {
// console log the timer dump prints to
extern void* BSTSingletonSDMBase_pinstanceS_54;
// "\tGame-time timer %u expires in %.2f hours"
extern const char string_388[];
// formatted print to the console log
void ConsoleLog_PrintLine(void* log, const char* format, ...);

// src: STRING "\tGame-time timer %u expires in %.2f hours": per-timer callback of a timer dump (prints one line,
// keeps iterating)
uint32_t PrintGameTimeTimer(const void* context, const uint32_t& timerID, const float& remaining)
{
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_54, string_388, timerID, remaining);
    return 1;
}
}   // namespace ns_std_Func_impl_Do_call_TESScriptFunctions_Console_10

// @f4 0x1405530d0
namespace ns_std_Func_impl_Do_call_TESScriptFunctions_Console_11 {
// console log the timer dump prints to
extern void* BSTSingletonSDMBase_pinstanceS_54;
// "\tReal-time timer %u expires in %.2f seconds"
extern const char string_387[];
// formatted print to the console log
void ConsoleLog_PrintLine(void* log, const char* format, ...);

// src: STRING "\tReal-time timer %u expires in %.2f seconds": per-timer callback of a timer dump (prints one line,
// keeps iterating)
uint32_t PrintRealTimeTimer(const void* context, const uint32_t& timerID, const float& remaining)
{
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_54, string_387, timerID, remaining);
    return 1;
}
}   // namespace ns_std_Func_impl_Do_call_TESScriptFunctions_Console_11

// @f4 0x140553110
namespace ns_std_Func_impl_Do_call_TESScriptFunctions_Console_12 {
// console log the timer dump prints to
extern void* BSTSingletonSDMBase_pinstanceS_54;
// "\tReal-time timer %u expires in %.2f seconds"
extern const char string_387[];
// formatted print to the console log
void ConsoleLog_PrintLine(void* log, const char* format, ...);

// src: STRING "\tReal-time timer %u expires in %.2f seconds": per-timer callback of a timer dump (prints one line,
// keeps iterating)
uint32_t PrintRealTimeTimer(const void* context, const uint32_t& timerID, const float& remaining)
{
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_54, string_387, timerID, remaining);
    return 1;
}
}   // namespace ns_std_Func_impl_Do_call_TESScriptFunctions_Console_12

// @f4 0x140553150
namespace ns_std_Func_impl_Do_call_TESScriptFunctions_Console_13 {
void lambda_ba9be308_operator_call(void*, void*);

void std_Func_impl_Do_call_TESScriptFunctions_Console_5(void* rcx, void* rdx)
{
    rdx = *(void**)rdx;
    rcx = (void*)((uintptr_t)rcx + 8);
    lambda_ba9be308_operator_call(rcx, rdx);
}
}   // namespace ns_std_Func_impl_Do_call_TESScriptFunctions_Console_13

// @f4 0x140553160
namespace ns_std_Func_impl_Do_call_char_char {
struct Arg2;
struct Arg1;

struct Arg2
{
	unsigned __int64 u0;
};

struct Arg1
{
	unsigned __int64 u0;
};

void lambda_bddc1f6b_operator_call(unsigned __int64, unsigned __int64, unsigned __int64);

void std_Func_impl_Do_call_char_char(unsigned __int64 auiArg0, Arg1* apArg1, Arg2* apArg2)
{
	lambda_bddc1f6b_operator_call(auiArg0 + 8, apArg1->u0, apArg2->u0);
}
}   // namespace ns_std_Func_impl_Do_call_char_char

// @f4 0x140553170
namespace ns_std_Func_impl_Do_call_TESScriptFunctions_Console_14 {
// console log the timer dump prints to
extern void* BSTSingletonSDMBase_pinstanceS_54;
// "\tGame-time timer %u expires in %.2f hours"
extern const char string_388[];
// formatted print to the console log
void ConsoleLog_PrintLine(void* log, const char* format, ...);

// src: STRING "\tGame-time timer %u expires in %.2f hours": per-timer callback of a timer dump (prints one line,
// keeps iterating)
uint32_t PrintGameTimeTimer(const void* context, const uint32_t& timerID, const float& remaining)
{
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_54, string_388, timerID, remaining);
    return 1;
}
}   // namespace ns_std_Func_impl_Do_call_TESScriptFunctions_Console_14

// @f4 0x1405531b0
namespace ns_std_Func_impl_Do_call_TESScriptFunctions_Console_15 {
void lambda_d628282d_operator_call(void*, void*);

void std_Func_impl_Do_call_TESScriptFunctions_Console_6(void* rcx, void* rdx)
{
    rdx = *(void**)rdx;
    rcx = (void*)((uintptr_t)rcx + 8);
    lambda_d628282d_operator_call(rcx, rdx);
}
}   // namespace ns_std_Func_impl_Do_call_TESScriptFunctions_Console_15

// @f4 0x1405531c0
namespace ns_std_Func_impl_Do_call_TESScriptFunctions_Console_16 {
void lambda_de5fa4cf_operator_call(void*, void*);

void std_Func_impl_Do_call_TESScriptFunctions_Console_7(void* rcx, void* rdx)
{
    rdx = *(void**)rdx;
    rcx = (void*)((uintptr_t)rcx + 8);
    lambda_de5fa4cf_operator_call(rcx, rdx);
}
}   // namespace ns_std_Func_impl_Do_call_TESScriptFunctions_Console_16

// @f4 0x1405531d0
namespace ns_std_Func_impl_Do_call_TESScriptFunctions_Console_17 {
void lambda_e6a7dd07_operator_call(void*, void*);

void std_Func_impl_Do_call_TESScriptFunctions_Console_8(void* rcx, void* rdx)
{
    rdx = *(void**)rdx;
    rcx = (void*)((uintptr_t)rcx + 8);
    lambda_e6a7dd07_operator_call(rcx, rdx);
}
}   // namespace ns_std_Func_impl_Do_call_TESScriptFunctions_Console_17

// @f4 0x1405531e0
namespace ns_std_Func_impl_Do_call_TESScriptFunctions_Console_18 {
// console log the timer dump prints to
extern void* BSTSingletonSDMBase_pinstanceS_54;
// "\tGame-time timer %u expires in %.2f hours"
extern const char string_388[];
// formatted print to the console log
void ConsoleLog_PrintLine(void* log, const char* format, ...);

// src: STRING "\tGame-time timer %u expires in %.2f hours": per-timer callback of a timer dump (prints one line,
// keeps iterating)
uint32_t PrintGameTimeTimer(const void* context, const uint32_t& timerID, const float& remaining)
{
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_54, string_388, timerID, remaining);
    return 1;
}
}   // namespace ns_std_Func_impl_Do_call_TESScriptFunctions_Console_18

// @f4 0x140553220
namespace ns_std_Func_impl_Do_call_TESScriptFunctions_Console_19 {
void SetPapyrusVarFunctor_operator_call(void*, void*);

void std_Func_impl_Do_call_TESScriptFunctions_Console_9(void* rcx, void* rdx)
{
    rdx = *(void**)rdx;
    rcx = (void*)((uintptr_t)rcx + 8);
    SetPapyrusVarFunctor_operator_call(rcx, rdx);
}
}   // namespace ns_std_Func_impl_Do_call_TESScriptFunctions_Console_19

// @f4 0x140553230
namespace ns_std_Func_class_Empty_TESScriptFunctions_Console {
class NiRefObject {
public:
    bool std_Func_class_Empty_TESScriptFunctions_Console();

    void* vtable;
    uint8_t pad8[0x10];
    void* reference;
};

bool NiRefObject::std_Func_class_Empty_TESScriptFunctions_Console()
{
    return reference == 0;
}
}   // namespace ns_std_Func_class_Empty_TESScriptFunctions_Console

// @f4 0x140553240
namespace ns_std_Callable_base_bool_cdecl_BSScrapArray_BSScript_Variable_0_Get {
// Returns the object itself.
void* std_Callable_base_bool_cdecl_BSScrapArray_BSScript_Variable_0_Get(void* self) { return self; }
}   // namespace ns_std_Callable_base_bool_cdecl_BSScrapArray_BSScript_Variable_0_Get

// @f4 0x140553250
namespace ns_std_Callable_base_lambda_13e98d26_0_Get_TESScriptFunctions_Console {
// Returns the object itself.
void* std_Callable_base_lambda_13e98d26_0_Get_TESScriptFunctions_Console(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_13e98d26_0_Get_TESScriptFunctions_Console

// @f4 0x140553260
namespace ns_std_Callable_base_lambda_13e98d26_0_Get_TESScriptFunctions_Console_2 {
// Returns the object itself.
void* std_Callable_base_lambda_13e98d26_0_Get_TESScriptFunctions_Console_2(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_13e98d26_0_Get_TESScriptFunctions_Console_2

// @f4 0x140553270
namespace ns_std_Callable_base_lambda_37beb9fc_0_Get_TESScriptFunctions_Console {
// Returns the object itself.
void* std_Callable_base_lambda_37beb9fc_0_Get_TESScriptFunctions_Console(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_37beb9fc_0_Get_TESScriptFunctions_Console

// @f4 0x140553280
namespace ns_std_Callable_base_lambda_37beb9fc_0_Get_TESScriptFunctions_Console_2 {
// Returns the object itself.
void* std_Callable_base_lambda_37beb9fc_0_Get_TESScriptFunctions_Console_2(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_37beb9fc_0_Get_TESScriptFunctions_Console_2

// @f4 0x140553290
namespace ns_std_Callable_base_lambda_2d6b8ee0_0_Get_TESScriptFunctions_Console {
// Returns the object itself.
void* std_Callable_base_lambda_2d6b8ee0_0_Get_TESScriptFunctions_Console(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_2d6b8ee0_0_Get_TESScriptFunctions_Console

// @f4 0x1405532a0
namespace ns_std_Callable_base_lambda_2d6b8ee0_0_Get_TESScriptFunctions_Console_2 {
// Returns the object itself.
void* std_Callable_base_lambda_2d6b8ee0_0_Get_TESScriptFunctions_Console_2(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_2d6b8ee0_0_Get_TESScriptFunctions_Console_2

// @f4 0x1405532b0
namespace ns_std_Callable_base_lambda_de5fa4cf_0_Get_TESScriptFunctions_Console {
// Returns the object itself.
void* std_Callable_base_lambda_de5fa4cf_0_Get_TESScriptFunctions_Console(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_de5fa4cf_0_Get_TESScriptFunctions_Console

// @f4 0x1405532c0
namespace ns_std_Callable_base_lambda_de5fa4cf_0_Get_TESScriptFunctions_Console_2 {
// Returns the object itself.
void* std_Callable_base_lambda_de5fa4cf_0_Get_TESScriptFunctions_Console_2(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_de5fa4cf_0_Get_TESScriptFunctions_Console_2

// @f4 0x1405532d0
namespace ns_std_Callable_base_lambda_48efb91e_0_Get_TESScriptFunctions_Console {
// Returns the object itself.
void* std_Callable_base_lambda_48efb91e_0_Get_TESScriptFunctions_Console(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_48efb91e_0_Get_TESScriptFunctions_Console

// @f4 0x1405532e0
namespace ns_std_Callable_base_lambda_48efb91e_0_Get_TESScriptFunctions_Console_2 {
// Returns the object itself.
void* std_Callable_base_lambda_48efb91e_0_Get_TESScriptFunctions_Console_2(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_48efb91e_0_Get_TESScriptFunctions_Console_2

// @f4 0x1405532f0
namespace ns_std_Callable_base_lambda_80b87164_0_Get_TESScriptFunctions_Console {
// Returns the object itself.
void* std_Callable_base_lambda_80b87164_0_Get_TESScriptFunctions_Console(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_80b87164_0_Get_TESScriptFunctions_Console

// @f4 0x140553300
namespace ns_std_Callable_base_lambda_80b87164_0_Get_TESScriptFunctions_Console_2 {
// Returns the object itself.
void* std_Callable_base_lambda_80b87164_0_Get_TESScriptFunctions_Console_2(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_80b87164_0_Get_TESScriptFunctions_Console_2

// @f4 0x140553310
namespace ns_std_Callable_base_lambda_541a261e_0_Get_TESScriptFunctions_Console {
// Returns the object itself.
void* std_Callable_base_lambda_541a261e_0_Get_TESScriptFunctions_Console(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_541a261e_0_Get_TESScriptFunctions_Console

// @f4 0x140553320
namespace ns_std_Callable_base_lambda_541a261e_0_Get_TESScriptFunctions_Console_2 {
// Returns the object itself.
void* std_Callable_base_lambda_541a261e_0_Get_TESScriptFunctions_Console_2(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_541a261e_0_Get_TESScriptFunctions_Console_2

// @f4 0x140553330
namespace ns_std_Callable_base_lambda_8011a55e_0_Get_TESScriptFunctions_Console {
// Returns the object itself.
void* std_Callable_base_lambda_8011a55e_0_Get_TESScriptFunctions_Console(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_8011a55e_0_Get_TESScriptFunctions_Console

// @f4 0x140553340
namespace ns_std_Callable_base_lambda_8011a55e_0_Get_TESScriptFunctions_Console_2 {
// Returns the object itself.
void* std_Callable_base_lambda_8011a55e_0_Get_TESScriptFunctions_Console_2(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_8011a55e_0_Get_TESScriptFunctions_Console_2

// @f4 0x140553350
namespace ns_std_Callable_base_lambda_b0b33eca_0_Get_TESScriptFunctions_Console {
// Returns the object itself.
void* std_Callable_base_lambda_b0b33eca_0_Get_TESScriptFunctions_Console(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_b0b33eca_0_Get_TESScriptFunctions_Console

// @f4 0x140553360
namespace ns_std_Callable_base_lambda_b0b33eca_0_Get_TESScriptFunctions_Console_2 {
// Returns the object itself.
void* std_Callable_base_lambda_b0b33eca_0_Get_TESScriptFunctions_Console_2(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_b0b33eca_0_Get_TESScriptFunctions_Console_2

// @f4 0x140553370
namespace ns_std_Callable_base_lambda_a268fc89_0_Get_TESScriptFunctions_Console {
// Returns the object itself.
void* std_Callable_base_lambda_a268fc89_0_Get_TESScriptFunctions_Console(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_a268fc89_0_Get_TESScriptFunctions_Console

// @f4 0x140553380
namespace ns_std_Callable_base_lambda_a268fc89_0_Get_TESScriptFunctions_Console_2 {
// Returns the object itself.
void* std_Callable_base_lambda_a268fc89_0_Get_TESScriptFunctions_Console_2(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_a268fc89_0_Get_TESScriptFunctions_Console_2

// @f4 0x140553390
namespace ns_std_Callable_base_lambda_4ebcbf81_0_Get_TESScriptFunctions_Console {
// Returns the object itself.
void* std_Callable_base_lambda_4ebcbf81_0_Get_TESScriptFunctions_Console(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_4ebcbf81_0_Get_TESScriptFunctions_Console

// @f4 0x1405533a0
namespace ns_std_Callable_base_lambda_4ebcbf81_0_Get_TESScriptFunctions_Console_2 {
// Returns the object itself.
void* std_Callable_base_lambda_4ebcbf81_0_Get_TESScriptFunctions_Console_2(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_4ebcbf81_0_Get_TESScriptFunctions_Console_2

// @f4 0x1405533b0
namespace ns_std_Callable_base_lambda_ba9be308_0_Get_TESScriptFunctions_Console {
// Returns the object itself.
void* std_Callable_base_lambda_ba9be308_0_Get_TESScriptFunctions_Console(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_ba9be308_0_Get_TESScriptFunctions_Console

// @f4 0x1405533c0
namespace ns_std_Callable_base_lambda_ba9be308_0_Get_TESScriptFunctions_Console_2 {
// Returns the object itself.
void* std_Callable_base_lambda_ba9be308_0_Get_TESScriptFunctions_Console_2(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_ba9be308_0_Get_TESScriptFunctions_Console_2

// @f4 0x1405533d0
namespace ns_std_Callable_base_lambda_8698aa50_0_Get_TESScriptFunctions_Console {
// Returns the object itself.
void* std_Callable_base_lambda_8698aa50_0_Get_TESScriptFunctions_Console(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_8698aa50_0_Get_TESScriptFunctions_Console

// @f4 0x1405533e0
namespace ns_std_Callable_base_lambda_8698aa50_0_Get_TESScriptFunctions_Console_2 {
// Returns the object itself.
void* std_Callable_base_lambda_8698aa50_0_Get_TESScriptFunctions_Console_2(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_8698aa50_0_Get_TESScriptFunctions_Console_2

// @f4 0x1405533f0
namespace ns_std_Callable_base_lambda_9ef11ac1_0_Get_TESScriptFunctions_Console {
// Returns the object itself.
void* std_Callable_base_lambda_9ef11ac1_0_Get_TESScriptFunctions_Console(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_9ef11ac1_0_Get_TESScriptFunctions_Console

// @f4 0x140553400
namespace ns_std_Callable_base_lambda_9ef11ac1_0_Get_TESScriptFunctions_Console_2 {
// Returns the object itself.
void* std_Callable_base_lambda_9ef11ac1_0_Get_TESScriptFunctions_Console_2(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_9ef11ac1_0_Get_TESScriptFunctions_Console_2

// @f4 0x140553410
namespace ns_std_Callable_base_lambda_e6a7dd07_0_Get_TESScriptFunctions_Console {
// Returns the object itself.
void* std_Callable_base_lambda_e6a7dd07_0_Get_TESScriptFunctions_Console(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_e6a7dd07_0_Get_TESScriptFunctions_Console

// @f4 0x140553420
namespace ns_std_Callable_base_lambda_e6a7dd07_0_Get_TESScriptFunctions_Console_2 {
// Returns the object itself.
void* std_Callable_base_lambda_e6a7dd07_0_Get_TESScriptFunctions_Console_2(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_e6a7dd07_0_Get_TESScriptFunctions_Console_2

// @f4 0x140553430
namespace ns_std_Callable_base_lambda_bddc1f6b_0_Get_TESScriptFunctions_Console {
// Returns the object itself.
void* std_Callable_base_lambda_bddc1f6b_0_Get_TESScriptFunctions_Console(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_bddc1f6b_0_Get_TESScriptFunctions_Console

// @f4 0x140553440
namespace ns_std_Callable_base_lambda_bddc1f6b_0_Get_TESScriptFunctions_Console_2 {
// Returns the object itself.
void* std_Callable_base_lambda_bddc1f6b_0_Get_TESScriptFunctions_Console_2(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_bddc1f6b_0_Get_TESScriptFunctions_Console_2

// @f4 0x140553450
namespace ns_std_Callable_base_lambda_d628282d_0_Get_TESScriptFunctions_Console {
// Returns the object itself.
void* std_Callable_base_lambda_d628282d_0_Get_TESScriptFunctions_Console(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_d628282d_0_Get_TESScriptFunctions_Console

// @f4 0x140553460
namespace ns_std_Callable_base_lambda_d628282d_0_Get_TESScriptFunctions_Console_2 {
// Returns the object itself.
void* std_Callable_base_lambda_d628282d_0_Get_TESScriptFunctions_Console_2(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_d628282d_0_Get_TESScriptFunctions_Console_2

// @f4 0x140553470
namespace ns_std_Callable_base_lambda_beab7441_0_Get_TESScriptFunctions_Console {
// Returns the object itself.
void* std_Callable_base_lambda_beab7441_0_Get_TESScriptFunctions_Console(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_beab7441_0_Get_TESScriptFunctions_Console

// @f4 0x140553480
namespace ns_std_Callable_base_lambda_beab7441_0_Get_TESScriptFunctions_Console_2 {
// Returns the object itself.
void* std_Callable_base_lambda_beab7441_0_Get_TESScriptFunctions_Console_2(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_beab7441_0_Get_TESScriptFunctions_Console_2

// @f4 0x140553490
namespace ns_std_Callable_base_lambda_3265f8f8_0_Get_TESScriptFunctions_Console {
// Returns the object itself.
void* std_Callable_base_lambda_3265f8f8_0_Get_TESScriptFunctions_Console(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_3265f8f8_0_Get_TESScriptFunctions_Console

// @f4 0x1405534a0
namespace ns_std_Callable_base_lambda_3265f8f8_0_Get_TESScriptFunctions_Console_2 {
// Returns the object itself.
void* std_Callable_base_lambda_3265f8f8_0_Get_TESScriptFunctions_Console_2(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_3265f8f8_0_Get_TESScriptFunctions_Console_2

// @f4 0x1405534b0
namespace ns_std_Callable_base_lambda_eea0087e_0_Get_TESScriptFunctions_Console {
// Returns the object itself.
void* std_Callable_base_lambda_eea0087e_0_Get_TESScriptFunctions_Console(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_eea0087e_0_Get_TESScriptFunctions_Console

// @f4 0x1405534c0
namespace ns_std_Callable_base_lambda_eea0087e_0_Get_TESScriptFunctions_Console_2 {
// Returns the object itself.
void* std_Callable_base_lambda_eea0087e_0_Get_TESScriptFunctions_Console_2(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_eea0087e_0_Get_TESScriptFunctions_Console_2

// @f4 0x1405534d0
namespace ns_std_Callable_base_SetPapyrusVarFunctor_0_Get_TESScriptFunctions_Console {
// Returns the object itself.
void* std_Callable_base_SetPapyrusVarFunctor_0_Get_TESScriptFunctions_Console(void* self) { return self; }
}   // namespace ns_std_Callable_base_SetPapyrusVarFunctor_0_Get_TESScriptFunctions_Console

// @f4 0x1405534e0
namespace ns_std_Callable_base_SetPapyrusVarFunctor_0_Get_TESScriptFunctions_Console_2 {
// Returns the object itself.
void* std_Callable_base_SetPapyrusVarFunctor_0_Get_TESScriptFunctions_Console_2(void* self) { return self; }
}   // namespace ns_std_Callable_base_SetPapyrusVarFunctor_0_Get_TESScriptFunctions_Console_2

// @f4 0x1405534f0
namespace ns_std_Func_impl_Get_TESScriptFunctions_Console {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_TESScriptFunctions_Console(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_TESScriptFunctions_Console

// @f4 0x140553500
namespace ns_std_Func_impl_Get_TESScriptFunctions_Console_2 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_TESScriptFunctions_Console_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_TESScriptFunctions_Console_2

// @f4 0x140553510
namespace ns_std_Func_impl_Get_TESScriptFunctions_Console_3 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_TESScriptFunctions_Console_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_TESScriptFunctions_Console_3

// @f4 0x140553520
namespace ns_std_Func_impl_Get_TESScriptFunctions_Console_4 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_TESScriptFunctions_Console_4(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_TESScriptFunctions_Console_4

// @f4 0x140553530
namespace ns_std_Func_impl_Get_TESScriptFunctions_Console_5 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_TESScriptFunctions_Console_5(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_TESScriptFunctions_Console_5

// @f4 0x140553540
namespace ns_std_Func_impl_Get_TESScriptFunctions_Console_6 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_TESScriptFunctions_Console_6(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_TESScriptFunctions_Console_6

// @f4 0x140553550
namespace ns_std_Func_impl_Get_TESScriptFunctions_Console_7 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_TESScriptFunctions_Console_7(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_TESScriptFunctions_Console_7

// @f4 0x140553560
namespace ns_std_Func_impl_Get_TESScriptFunctions_Console_8 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_TESScriptFunctions_Console_8(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_TESScriptFunctions_Console_8

// @f4 0x140553570
namespace ns_std_Func_impl_Get_TESScriptFunctions_Console_9 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_TESScriptFunctions_Console_9(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_TESScriptFunctions_Console_9

// @f4 0x140553580
namespace ns_std_Func_impl_Get_TESScriptFunctions_Console_10 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_TESScriptFunctions_Console_10(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_TESScriptFunctions_Console_10

// @f4 0x140553590
namespace ns_std_Func_impl_Get_TESScriptFunctions_Console_11 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_TESScriptFunctions_Console_11(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_TESScriptFunctions_Console_11

// @f4 0x1405535a0
namespace ns_std_Func_impl_Get_TESScriptFunctions_Console_12 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_TESScriptFunctions_Console_12(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_TESScriptFunctions_Console_12

// @f4 0x1405535b0
namespace ns_std_Func_impl_Get_TESScriptFunctions_Console_13 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_TESScriptFunctions_Console_13(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_TESScriptFunctions_Console_13

// @f4 0x1405535c0
namespace ns_std_Func_impl_Get_TESScriptFunctions_Console_14 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_TESScriptFunctions_Console_14(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_TESScriptFunctions_Console_14

// @f4 0x1405535d0
namespace ns_std_Func_impl_Get_TESScriptFunctions_Console_15 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_TESScriptFunctions_Console_15(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_TESScriptFunctions_Console_15

// @f4 0x1405535e0
namespace ns_std_Func_impl_Get_TESScriptFunctions_Console_16 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_TESScriptFunctions_Console_16(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_TESScriptFunctions_Console_16

// @f4 0x1405535f0
namespace ns_std_Func_impl_Get_TESScriptFunctions_Console_17 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_TESScriptFunctions_Console_17(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_TESScriptFunctions_Console_17

// @f4 0x140553600
namespace ns_std_Func_impl_Get_TESScriptFunctions_Console_18 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_TESScriptFunctions_Console_18(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_TESScriptFunctions_Console_18

// @f4 0x140553610
namespace ns_std_Func_impl_Get_TESScriptFunctions_Console_19 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_TESScriptFunctions_Console_19(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_TESScriptFunctions_Console_19

// @f4 0x140553620
namespace ns_std_Func_impl_Get_TESScriptFunctions_Console_20 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_TESScriptFunctions_Console_20(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_TESScriptFunctions_Console_20

// @f4 0x140553630
namespace ns_std_Func_impl_Get_TESScriptFunctions_Console_21 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_TESScriptFunctions_Console_21(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_TESScriptFunctions_Console_21

// @f4 0x140553640
namespace ns_std_Func_impl_Get_TESScriptFunctions_Console_22 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_TESScriptFunctions_Console_22(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_TESScriptFunctions_Console_22

// @f4 0x140553650
namespace ns_std_basic_stringbuf_Getstate {
uint32_t std_basic_stringbuf_Getstate(uint64_t argument1,uint8_t argument2)

{

  uint32_t value1;

  value1 = 0;

  if ((argument2 & 1) == 0) {

    value1 = 4;

  }

  if ((argument2 & 2) == 0) {

    value1 = value1 | 2;

  }

  if ((argument2 & 8) != 0) {

    value1 = value1 | 8;

  }

  if ((argument2 & 4) != 0) {

    value1 = value1 | 0x10;

  }

  return value1;

}
}   // namespace ns_std_basic_stringbuf_Getstate

// @f4 0x140553680
namespace ns_std_basic_stringbuf_char_std_char_traits_char_std_allocator_char_Init {
extern void (*imp_setg_basic_streambuf_DU_char_traits_D_std_std_IEAAXPEAD00_Z)(void* streambuf, char* begin, char* current, char* end);
extern void (*imp_setp_basic_streambuf_DU_char_traits_D_std_std_IEAAXPEAD00_Z)(void* streambuf, char* begin, char* current, char* end);
extern char* (*imp_gptr_basic_streambuf_DU_char_traits_D_std_std_IEBAPEADXZ)(void* streambuf);

char* std_allocator_char_allocate_Debris(void* buffer, size_t count);

struct StreamBuf
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    char* endPtr;
    uint32_t mode;
    uint32_t unk74;
};

void std_basic_stringbuf_char_std_char_traits_char_std_allocator_char_Init(StreamBuf* object, const char* source, size_t count, uint32_t mode)
{
    object->endPtr = 0;
    object->mode = mode;
    if (count == 0)
        return;
    if ((mode & 6) == 6)
        return;
    char* buffer = std_allocator_char_allocate_Debris(&object->unk74, count);
    memcpy(buffer, source, count);
    char* end = buffer + count;
    object->endPtr = end;
    if (!(object->mode & 4))
        imp_setg_basic_streambuf_DU_char_traits_D_std_std_IEAAXPEAD00_Z(object, buffer, buffer, end);
    uint32_t flags = object->mode;
    if (!(flags & 2)) {
        imp_setp_basic_streambuf_DU_char_traits_D_std_std_IEAAXPEAD00_Z(object, buffer, (flags & 0x10) ? end : buffer, end);
        if (imp_gptr_basic_streambuf_DU_char_traits_D_std_std_IEBAPEADXZ(object) == 0)
            imp_setg_basic_streambuf_DU_char_traits_D_std_std_IEAAXPEAD00_Z(object, buffer, 0, buffer);
    }
    object->mode |= 1;
}
}   // namespace ns_std_basic_stringbuf_char_std_char_traits_char_std_allocator_char_Init

// @f4 0x1405537b0
namespace ns_std_Func_impl_Move_TESScriptFunctions_Console {
// src: RTTI -- std::_Func_impl<std::_Callable_fun<bool (*)(BSScrapArray<BSScript::Variable>&)>,
// BSTThreadScrapSTLAllocator, ...>::_Copy, virtual function slot 1.
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern char std_Func_impl_vftable_21[];   // vtable of this _Func_impl (src: executable RTTI)
void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate_u_int64_u_int64(void* allocator, uint32_t bytes, uint32_t alignment);
}

struct FuncImpl {
    void* vtable;
    uint64_t callable;
    uint64_t allocator;
};

typedef volatile uint32_t shared_word;

FuncImpl* std_Func_impl_Move_TESScriptFunctions_Console(FuncImpl* self, FuncImpl* where)
{
    uint32_t scratch = 0;
    *(shared_word*)&scratch = 0;
    if (where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
        where = static_cast<FuncImpl*>(ScrapHeap_Allocate_u_int64_u_int64(heap, sizeof(FuncImpl), 8));
    }
    if (where) {
        where->vtable = std_Func_impl_vftable_21;
        where->callable = self->callable;
    }
    (void)scratch;
    return where;
}
}   // namespace ns_std_Func_impl_Move_TESScriptFunctions_Console

// @f4 0x140553830
namespace ns_std_Func_impl_Move_TESScriptFunctions_Console_2 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_13e98d26...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 1: _Move (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* std_Func_impl_vftable_33;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate_u_int64_u_int64(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda13e98d26
{
};

struct Lambda13e98d26FuncImpl
{
    template <class Other>
    Lambda13e98d26FuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&std_Func_impl_vftable_33), callee(func), allocator(al)
    {
    }
    Lambda13e98d26FuncImpl* _Move(void* where);

    const void* vftable;
    Lambda13e98d26 callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambda13e98d26FuncImpl* Lambda13e98d26FuncImpl::_Move(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambda13e98d26FuncImpl(callee);
    return static_cast<Lambda13e98d26FuncImpl*>(where);
}
}   // namespace ns_std_Func_impl_Move_TESScriptFunctions_Console_2

// @f4 0x1405538a0
namespace ns_std_Func_impl_Move_TESScriptFunctions_Console_3 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_22;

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

// The stored function object: the vtable followed by the lambda's six captures.
struct ScriptArrayCallbackImpl6 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    void* capture4;
    void* capture5;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_2d6b8ee094eebaded7bb8a988c4d0739>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl6* ThreadScrapFunction_2d6b8ee0_Move(const ScriptArrayCallbackImpl6* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl6* copy = static_cast<ScriptArrayCallbackImpl6*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl6*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl6)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_22;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
        copy->capture4 = impl->capture4;
        copy->capture5 = impl->capture5;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_TESScriptFunctions_Console_3

// @f4 0x140553940
namespace ns_std_Func_impl_Move_TESScriptFunctions_Console_4 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_19;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_3265f8f8f18f753faed2cfea48d6fee5>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_3265f8f8_Move(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_19;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_TESScriptFunctions_Console_4

// @f4 0x1405539c0
namespace ns_std_Func_impl_Move_TESScriptFunctions_Console_5 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_37beb9fc...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 1: _Move (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* std_Func_impl_vftable_34;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate_u_int64_u_int64(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda37beb9fc
{
};

struct Lambda37beb9fcFuncImpl
{
    template <class Other>
    Lambda37beb9fcFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&std_Func_impl_vftable_34), callee(func), allocator(al)
    {
    }
    Lambda37beb9fcFuncImpl* _Move(void* where);

    const void* vftable;
    Lambda37beb9fc callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambda37beb9fcFuncImpl* Lambda37beb9fcFuncImpl::_Move(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambda37beb9fcFuncImpl(callee);
    return static_cast<Lambda37beb9fcFuncImpl*>(where);
}
}   // namespace ns_std_Func_impl_Move_TESScriptFunctions_Console_5

// @f4 0x140553a30
namespace ns_std_Func_impl_Move_TESScriptFunctions_Console_6 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_48efb91e...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 1: _Move (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* std_Func_impl_vftable_35;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate_u_int64_u_int64(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda48efb91e
{
};

struct Lambda48efb91eFuncImpl
{
    template <class Other>
    Lambda48efb91eFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&std_Func_impl_vftable_35), callee(func), allocator(al)
    {
    }
    Lambda48efb91eFuncImpl* _Move(void* where);

    const void* vftable;
    Lambda48efb91e callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambda48efb91eFuncImpl* Lambda48efb91eFuncImpl::_Move(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambda48efb91eFuncImpl(callee);
    return static_cast<Lambda48efb91eFuncImpl*>(where);
}
}   // namespace ns_std_Func_impl_Move_TESScriptFunctions_Console_6

// @f4 0x140553aa0
namespace ns_std_Func_impl_Move_TESScriptFunctions_Console_7 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_27;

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

// The stored function object: the vtable followed by the lambda's six captures.
struct ScriptArrayCallbackImpl6 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    void* capture4;
    void* capture5;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_4ebcbf817bc4f7282d9d2977d2448ad1>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl6* ThreadScrapFunction_4ebcbf81_Move(const ScriptArrayCallbackImpl6* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl6* copy = static_cast<ScriptArrayCallbackImpl6*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl6*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl6)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_27;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
        copy->capture4 = impl->capture4;
        copy->capture5 = impl->capture5;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_TESScriptFunctions_Console_7

// @f4 0x140553b40
namespace ns_std_Func_impl_Move_TESScriptFunctions_Console_8 {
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
	char pad08[0x8];
};
extern void* std_Func_impl_vftable_16[];

Object* std_Func_impl_Move_TESScriptFunctions_Console_2(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		apWhere = MemoryManager_Instance_cbuffer.Allocate(0x10, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = std_Func_impl_vftable_16;
	return pObject;
}
}   // namespace ns_std_Func_impl_Move_TESScriptFunctions_Console_8

// @f4 0x140553ba0
namespace ns_std_Func_impl_Move_TESScriptFunctions_Console_9 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_8011a55e...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 1: _Move (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* std_Func_impl_vftable_30;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate_u_int64_u_int64(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda8011a55e
{
};

struct Lambda8011a55eFuncImpl
{
    template <class Other>
    Lambda8011a55eFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&std_Func_impl_vftable_30), callee(func), allocator(al)
    {
    }
    Lambda8011a55eFuncImpl* _Move(void* where);

    const void* vftable;
    Lambda8011a55e callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambda8011a55eFuncImpl* Lambda8011a55eFuncImpl::_Move(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambda8011a55eFuncImpl(callee);
    return static_cast<Lambda8011a55eFuncImpl*>(where);
}
}   // namespace ns_std_Func_impl_Move_TESScriptFunctions_Console_9

// @f4 0x140553c10
namespace ns_std_Func_impl_Move_TESScriptFunctions_Console_10 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_80b87164...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 1: _Move (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* std_Func_impl_vftable_32;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate_u_int64_u_int64(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda80b87164
{
};

struct Lambda80b87164FuncImpl
{
    template <class Other>
    Lambda80b87164FuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&std_Func_impl_vftable_32), callee(func), allocator(al)
    {
    }
    Lambda80b87164FuncImpl* _Move(void* where);

    const void* vftable;
    Lambda80b87164 callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambda80b87164FuncImpl* Lambda80b87164FuncImpl::_Move(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambda80b87164FuncImpl(callee);
    return static_cast<Lambda80b87164FuncImpl*>(where);
}
}   // namespace ns_std_Func_impl_Move_TESScriptFunctions_Console_10

// @f4 0x140553c80
namespace ns_std_Func_impl_Move_TESScriptFunctions_Console_11 {
// Clone of a std::function implementation object that holds a three-pointer lambda and a thread
// scrap-heap allocator (vtable: src: RTTI). Allocates from the thread's scrap heap when no
// storage is given, then copies the vtable and the captured values.
class HeapManager;
class ScrapHeap;
extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(HeapManager* manager, int* state);
ScrapHeap* MemoryManager_GetThreadScrapHeap(HeapManager* manager);
void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, uint32_t size, uint32_t alignment);

extern const void* std_Func_impl_vftable_26[];

struct CapturedValues
{
    void* unk00;
    void* unk08;
    void* unk10;
};

// Stands in for BSTThreadScrapSTLAllocator: allocates from the calling thread's scrap heap.
struct ScrapAllocator
{
    ~ScrapAllocator() {}
    void* Allocate(uint32_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), size, 8);
    }
};

struct ScrapFunctionImpl
{
    const void* const* vtable;
    CapturedValues callee;
    void* allocator;

    ScrapFunctionImpl* std_Func_impl_Move_TESScriptFunctions_Console_3(void* where) const;
};

ScrapFunctionImpl* ScrapFunctionImpl::std_Func_impl_Move_TESScriptFunctions_Console_3(void* where) const
{
    where = where ? where : ScrapAllocator().Allocate(sizeof(ScrapFunctionImpl));
    ScrapFunctionImpl* copy = static_cast<ScrapFunctionImpl*>(where);
    if (copy)
    {
        copy->vtable = std_Func_impl_vftable_26;
        copy->callee = callee;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_TESScriptFunctions_Console_11

// @f4 0x140553d10
namespace ns_std_Func_impl_Move_TESScriptFunctions_Console_12 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_9ef11ac1...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 1: _Move (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* std_Func_impl_vftable_29;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate_u_int64_u_int64(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda9ef11ac1
{
};

struct Lambda9ef11ac1FuncImpl
{
    template <class Other>
    Lambda9ef11ac1FuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&std_Func_impl_vftable_29), callee(func), allocator(al)
    {
    }
    Lambda9ef11ac1FuncImpl* _Move(void* where);

    const void* vftable;
    Lambda9ef11ac1 callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambda9ef11ac1FuncImpl* Lambda9ef11ac1FuncImpl::_Move(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambda9ef11ac1FuncImpl(callee);
    return static_cast<Lambda9ef11ac1FuncImpl*>(where);
}
}   // namespace ns_std_Func_impl_Move_TESScriptFunctions_Console_12

// @f4 0x140553d80
namespace ns_std_Func_impl_Move_TESScriptFunctions_Console_13 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_a268fc89...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 1: _Move (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* std_Func_impl_vftable_36;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate_u_int64_u_int64(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdaa268fc89
{
};

struct Lambdaa268fc89FuncImpl
{
    template <class Other>
    Lambdaa268fc89FuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&std_Func_impl_vftable_36), callee(func), allocator(al)
    {
    }
    Lambdaa268fc89FuncImpl* _Move(void* where);

    const void* vftable;
    Lambdaa268fc89 callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambdaa268fc89FuncImpl* Lambdaa268fc89FuncImpl::_Move(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambdaa268fc89FuncImpl(callee);
    return static_cast<Lambdaa268fc89FuncImpl*>(where);
}
}   // namespace ns_std_Func_impl_Move_TESScriptFunctions_Console_13

// @f4 0x140553df0
namespace ns_std_Func_impl_Move_TESScriptFunctions_Console_14 {
struct ScrapHeap;

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern const unsigned char std_Func_impl_vftable_28[];

void MemoryManager_UpdateInitState(void* buffer, unsigned* fence);
ScrapHeap* MemoryManager_GetThreadScrapHeap(void* buffer);
void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t size, size_t alignment);

// Stateless scrap-heap allocator used by the std::function implementation.  // src: PDB 1.10.155
struct ThreadScrapAllocator
{
    uint32_t allocationCount;

    ThreadScrapAllocator() {}
    ThreadScrapAllocator(const ThreadScrapAllocator&) {}

    void* Allocate(size_t bytes, size_t alignment) const
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), bytes, alignment);
    }
};

// Callable held by the ForEachResult(unsigned, float) std::function.  // src: PDB 1.10.155
struct ForEachCallable
{
    const void* vftable;
    ThreadScrapAllocator allocator;
};

// Base of the callable, the type returned by _Move.  // src: PDB 1.10.155
struct FuncBase
{
    const void* vftable;
};

// _Move of the ForEachResult(unsigned, float) lambda functor: relocate into
// caller storage when provided, otherwise clone into a fresh scrap block.  // src: PDB 1.10.155
FuncBase* std_Func_impl_Move_TESScriptFunctions_Console_4(ForEachCallable* self, FuncBase* storage)
{
    int initState;
    reinterpret_cast<std::atomic<int>*>(&initState)->store(0, std::memory_order_relaxed);

    if (!storage)
        storage = static_cast<FuncBase*>(self->allocator.Allocate(sizeof(ForEachCallable), __alignof(ForEachCallable)));

    if (storage)
        storage->vftable = std_Func_impl_vftable_28;

    return storage;
}
}   // namespace ns_std_Func_impl_Move_TESScriptFunctions_Console_14

// @f4 0x140553e60
namespace ns_std_Func_impl_Move_TESScriptFunctions_Console_15 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_23;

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

// The stored function object: the vtable followed by the lambda's six captures.
struct ScriptArrayCallbackImpl6 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    void* capture4;
    void* capture5;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_ba9be308207c335d9f716b9c88a731e2>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl6* ThreadScrapFunction_ba9be308_Move(const ScriptArrayCallbackImpl6* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl6* copy = static_cast<ScriptArrayCallbackImpl6*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl6*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl6)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_23;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
        copy->capture4 = impl->capture4;
        copy->capture5 = impl->capture5;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_TESScriptFunctions_Console_15

// @f4 0x140553f00
namespace ns_std_Func_impl_Move_TESScriptFunctions_Console_16 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char std_Func_impl_vftable_17;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Move_TESScriptFunctions_Console_5(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Move_TESScriptFunctions_Console_5(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

		dest = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &std_Func_impl_vftable_17;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace ns_std_Func_impl_Move_TESScriptFunctions_Console_16

// @f4 0x140553f80
namespace ns_std_Func_impl_Move_TESScriptFunctions_Console_17 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_beab7441...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 1: _Move (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* std_Func_impl_vftable_37;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate_u_int64_u_int64(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdabeab7441
{
};

struct Lambdabeab7441FuncImpl
{
    template <class Other>
    Lambdabeab7441FuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&std_Func_impl_vftable_37), callee(func), allocator(al)
    {
    }
    Lambdabeab7441FuncImpl* _Move(void* where);

    const void* vftable;
    Lambdabeab7441 callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambdabeab7441FuncImpl* Lambdabeab7441FuncImpl::_Move(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambdabeab7441FuncImpl(callee);
    return static_cast<Lambdabeab7441FuncImpl*>(where);
}
}   // namespace ns_std_Func_impl_Move_TESScriptFunctions_Console_17

// @f4 0x140553ff0
namespace ns_std_Func_impl_Move_TESScriptFunctions_Console_18 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_24;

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

// The stored function object: the vtable followed by the lambda's six captures.
struct ScriptArrayCallbackImpl6 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    void* capture4;
    void* capture5;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_d628282d615ee146795c281527b66ba1>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl6* ThreadScrapFunction_d628282d_Move(const ScriptArrayCallbackImpl6* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl6* copy = static_cast<ScriptArrayCallbackImpl6*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl6*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl6)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_24;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
        copy->capture4 = impl->capture4;
        copy->capture5 = impl->capture5;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_TESScriptFunctions_Console_18

// @f4 0x140554090
namespace ns_std_Func_impl_Move_TESScriptFunctions_Console_19 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_18;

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

// The stored function object: the vtable followed by the lambda's four captures.
struct ScriptArrayCallbackImpl4 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_de5fa4cfc080620cf719239da513c45b>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl4* ThreadScrapFunction_de5fa4cf_Move(const ScriptArrayCallbackImpl4* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl4* copy = static_cast<ScriptArrayCallbackImpl4*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl4*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl4)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_18;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_TESScriptFunctions_Console_19

// @f4 0x140554120
namespace ns_std_Func_impl_Move_TESScriptFunctions_Console_20 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_25;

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

// The stored function object: the vtable followed by the lambda's six captures.
struct ScriptArrayCallbackImpl6 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    void* capture4;
    void* capture5;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_e6a7dd0792c8290a0b473794b0ea4e78>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl6* ThreadScrapFunction_e6a7dd07_Move(const ScriptArrayCallbackImpl6* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl6* copy = static_cast<ScriptArrayCallbackImpl6*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl6*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl6)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_25;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
        copy->capture4 = impl->capture4;
        copy->capture5 = impl->capture5;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_TESScriptFunctions_Console_20

// @f4 0x1405541c0
namespace ns_std_Func_impl_Move_TESScriptFunctions_Console_21 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_eea0087e...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 1: _Move (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* std_Func_impl_vftable_31;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate_u_int64_u_int64(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdaeea0087e
{
};

struct Lambdaeea0087eFuncImpl
{
    template <class Other>
    Lambdaeea0087eFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&std_Func_impl_vftable_31), callee(func), allocator(al)
    {
    }
    Lambdaeea0087eFuncImpl* _Move(void* where);

    const void* vftable;
    Lambdaeea0087e callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambdaeea0087eFuncImpl* Lambdaeea0087eFuncImpl::_Move(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambdaeea0087eFuncImpl(callee);
    return static_cast<Lambdaeea0087eFuncImpl*>(where);
}
}   // namespace ns_std_Func_impl_Move_TESScriptFunctions_Console_21

// @f4 0x140554230
namespace ns_std_Func_impl_Move_TESScriptFunctions_Console_22 {
// src: PC_PDB_2019 0x140554230

extern "C" {
    extern char MemoryManager_Instance_cbuffer[];
    extern unsigned int MemoryManager_Instance_uiinitFence;
    extern const void* std_Func_impl_vftable_20;

    void MemoryManager_UpdateInitState(void* cbuffer, unsigned int* fence);
    void* MemoryManager_GetThreadScrapHeap(void* cbuffer);
    void* ScrapHeap_Allocate_u_int64_u_int64(void* heap, size_t size, size_t alignment);
    void* BSFixedString_ctor_BSFixedString(void* dst, const void* src);
}

struct RefCounted {
    void* vtbl;
    volatile long refCount;
};

struct SetPapyrusVarFunctor {
    RefCounted* ref;
    BSFixedString string;
    void* value;
};

struct SetPapyrusVarFunctorImpl {
    const void* vtbl;
    SetPapyrusVarFunctor functor;
    void* _Move(void* _Where);
};

struct BSTThreadScrapSTLAllocator {
    volatile unsigned int pad;
    BSTThreadScrapSTLAllocator() : pad(0) {}
};

void* SetPapyrusVarFunctorImpl::_Move(void* _Where)
{
    BSTThreadScrapSTLAllocator alloc;
    SetPapyrusVarFunctorImpl* obj = (SetPapyrusVarFunctorImpl*)_Where;
    if (!obj)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
        obj = (SetPapyrusVarFunctorImpl*)ScrapHeap_Allocate_u_int64_u_int64(heap, 0x28, 8);
    }

    if (obj)
    {
        obj->vtbl = &std_Func_impl_vftable_20;

        obj->functor.ref = this->functor.ref;
        if (this->functor.ref)
        {
            _InterlockedIncrement(&this->functor.ref->refCount);
        }

        BSFixedString_ctor_BSFixedString(&obj->functor.string, &this->functor.string);

        obj->functor.value = this->functor.value;
    }

    return obj;
}
}   // namespace ns_std_Func_impl_Move_TESScriptFunctions_Console_22

// @f4 0x1405542e0
namespace ns_std_Func_class_Resetm_TESScriptFunctions_Console {
struct FunctionStorage
{
    typedef std::_Get_function_impl<void()>::type::_Ptrt Callable;

    uintptr_t inlineStorage[3];
    Callable* implementation;

    bool IsLocal() const
    {
        return static_cast<const void*>(implementation) == inlineStorage;
    }

    void Clear()
    {
        if (implementation)
        {
            implementation->_Delete_this(!IsLocal());
            implementation = 0;
        }
    }

    void std_Func_class_Resetm_TESScriptFunctions_Console(FunctionStorage&& source);
};

void FunctionStorage::std_Func_class_Resetm_TESScriptFunctions_Console(FunctionStorage&& source)
{
    if (!source.implementation)
        implementation = 0;
    else if (source.IsLocal())
    {
        implementation = source.implementation->_Move(inlineStorage);
        source.Clear();
    }
    else
    {
        implementation = source.implementation;
        source.implementation = 0;
    }
}
}   // namespace ns_std_Func_class_Resetm_TESScriptFunctions_Console

// @f4 0x1405543b0
namespace ns_std_Func_impl_Target_type_TESScriptFunctions_Console {
extern void* bool_cdecl_BSScrapArray_BSScript_Variable_RTTI_Type_Descriptor;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f13d0.
void* std_Func_impl_Target_type_TESScriptFunctions_Console()
{
    return &bool_cdecl_BSScrapArray_BSScript_Variable_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_TESScriptFunctions_Console

// @f4 0x1405543c0
namespace ns_std_Func_impl_Target_type_TESScriptFunctions_Console_2 {
extern void* lambda_13e98d26_RTTI_Type_Descriptor;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f16e0.
void* std_Func_impl_Target_type_TESScriptFunctions_Console_2()
{
    return &lambda_13e98d26_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_TESScriptFunctions_Console_2

// @f4 0x1405543d0
namespace ns_std_Func_impl_Target_type_TESScriptFunctions_Console_3 {
extern void* lambda_2d6b8ee0_RTTI_Type_Descriptor;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f1420.
void* std_Func_impl_Target_type_TESScriptFunctions_Console_3()
{
    return &lambda_2d6b8ee0_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_TESScriptFunctions_Console_3

// @f4 0x1405543e0
namespace ns_std_Func_impl_Target_type_TESScriptFunctions_Console_4 {
extern void* lambda_3265f8f8_RTTI_Type_Descriptor;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f1350.
void* std_Func_impl_Target_type_TESScriptFunctions_Console_4()
{
    return &lambda_3265f8f8_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_TESScriptFunctions_Console_4

// @f4 0x1405543f0
namespace ns_std_Func_impl_Target_type_TESScriptFunctions_Console_5 {
extern void* lambda_37beb9fc_RTTI_Type_Descriptor;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f1720.
void* std_Func_impl_Target_type_TESScriptFunctions_Console_5()
{
    return &lambda_37beb9fc_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_TESScriptFunctions_Console_5

// @f4 0x140554400
namespace ns_std_Func_impl_Target_type_TESScriptFunctions_Console_6 {
extern void* lambda_48efb91e_RTTI_Type_Descriptor;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f1760.
void* std_Func_impl_Target_type_TESScriptFunctions_Console_6()
{
    return &lambda_48efb91e_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_TESScriptFunctions_Console_6

// @f4 0x140554410
namespace ns_std_Func_impl_Target_type_TESScriptFunctions_Console_7 {
extern void* lambda_4ebcbf81_RTTI_Type_Descriptor;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f1560.
void* std_Func_impl_Target_type_TESScriptFunctions_Console_7()
{
    return &lambda_4ebcbf81_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_TESScriptFunctions_Console_7

// @f4 0x140554420
namespace ns_std_Func_impl_Target_type_TESScriptFunctions_Console_8 {
extern void* lambda_541a261e_RTTI_Type_Descriptor;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f1290.
void* std_Func_impl_Target_type_TESScriptFunctions_Console_8()
{
    return &lambda_541a261e_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_TESScriptFunctions_Console_8

// @f4 0x140554430
namespace ns_std_Func_impl_Target_type_TESScriptFunctions_Console_9 {
extern void* lambda_8011a55e_RTTI_Type_Descriptor;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f1620.
void* std_Func_impl_Target_type_TESScriptFunctions_Console_9()
{
    return &lambda_8011a55e_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_TESScriptFunctions_Console_9

// @f4 0x140554440
namespace ns_std_Func_impl_Target_type_TESScriptFunctions_Console_10 {
extern void* lambda_80b87164_RTTI_Type_Descriptor;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f16a0.
void* std_Func_impl_Target_type_TESScriptFunctions_Console_10()
{
    return &lambda_80b87164_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_TESScriptFunctions_Console_10

// @f4 0x140554450
namespace ns_std_Func_impl_Target_type_TESScriptFunctions_Console_11 {
extern void* lambda_8698aa50_RTTI_Type_Descriptor;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f1520.
void* std_Func_impl_Target_type_TESScriptFunctions_Console_11()
{
    return &lambda_8698aa50_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_TESScriptFunctions_Console_11

// @f4 0x140554460
namespace ns_std_Func_impl_Target_type_TESScriptFunctions_Console_12 {
extern void* lambda_9ef11ac1_RTTI_Type_Descriptor;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f15e0.
void* std_Func_impl_Target_type_TESScriptFunctions_Console_12()
{
    return &lambda_9ef11ac1_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_TESScriptFunctions_Console_12

// @f4 0x140554470
namespace ns_std_Func_impl_Target_type_TESScriptFunctions_Console_13 {
extern void* lambda_a268fc89_RTTI_Type_Descriptor;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f17a0.
void* std_Func_impl_Target_type_TESScriptFunctions_Console_13()
{
    return &lambda_a268fc89_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_TESScriptFunctions_Console_13

// @f4 0x140554480
namespace ns_std_Func_impl_Target_type_TESScriptFunctions_Console_14 {
extern void* lambda_b0b33eca_RTTI_Type_Descriptor;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f15a0.
void* std_Func_impl_Target_type_TESScriptFunctions_Console_14()
{
    return &lambda_b0b33eca_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_TESScriptFunctions_Console_14

// @f4 0x140554490
namespace ns_std_Func_impl_Target_type_TESScriptFunctions_Console_15 {
extern void* lambda_ba9be308_RTTI_Type_Descriptor;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f1460.
void* std_Func_impl_Target_type_TESScriptFunctions_Console_15()
{
    return &lambda_ba9be308_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_TESScriptFunctions_Console_15

// @f4 0x1405544a0
namespace ns_std_Func_impl_Target_type_TESScriptFunctions_Console_16 {
extern void* lambda_bddc1f6b_RTTI_Type_Descriptor;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f12d0.
void* std_Func_impl_Target_type_TESScriptFunctions_Console_16()
{
    return &lambda_bddc1f6b_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_TESScriptFunctions_Console_16

// @f4 0x1405544b0
namespace ns_std_Func_impl_Target_type_TESScriptFunctions_Console_17 {
extern void* lambda_beab7441_RTTI_Type_Descriptor;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f17e0.
void* std_Func_impl_Target_type_TESScriptFunctions_Console_17()
{
    return &lambda_beab7441_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_TESScriptFunctions_Console_17

// @f4 0x1405544c0
namespace ns_std_Func_impl_Target_type_TESScriptFunctions_Console_18 {
extern void* lambda_d628282d_RTTI_Type_Descriptor;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f14a0.
void* std_Func_impl_Target_type_TESScriptFunctions_Console_18()
{
    return &lambda_d628282d_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_TESScriptFunctions_Console_18

// @f4 0x1405544d0
namespace ns_std_Func_impl_Target_type_TESScriptFunctions_Console_19 {
extern void* lambda_de5fa4cf_RTTI_Type_Descriptor;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f1310.
void* std_Func_impl_Target_type_TESScriptFunctions_Console_19()
{
    return &lambda_de5fa4cf_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_TESScriptFunctions_Console_19

// @f4 0x1405544e0
namespace ns_std_Func_impl_Target_type_TESScriptFunctions_Console_20 {
extern void* lambda_e6a7dd07_RTTI_Type_Descriptor;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f14e0.
void* std_Func_impl_Target_type_TESScriptFunctions_Console_20()
{
    return &lambda_e6a7dd07_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_TESScriptFunctions_Console_20

// @f4 0x1405544f0
namespace ns_std_Func_impl_Target_type_TESScriptFunctions_Console_21 {
extern void* lambda_eea0087e_RTTI_Type_Descriptor;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f1660.
void* std_Func_impl_Target_type_TESScriptFunctions_Console_21()
{
    return &lambda_eea0087e_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_TESScriptFunctions_Console_21

// @f4 0x140554500
namespace ns_std_Func_impl_Target_type_TESScriptFunctions_Console_22 {
extern void* SetPapyrusVarFunctor_RTTI_Type_Descriptor;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f1390.
void* std_Func_impl_Target_type_TESScriptFunctions_Console_22()
{
    return &SetPapyrusVarFunctor_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_TESScriptFunctions_Console_22

// @f4 0x140554510
namespace ns_std_Func_class_Tidy_TESScriptFunctions_Console {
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
void std_Func_class_Tidy_TESScriptFunctions_Console(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_TESScriptFunctions_Console

// @f4 0x140554540
namespace ns_std_Func_class_Tidy_TESScriptFunctions_Console_2 {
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
void std_Func_class_Tidy_TESScriptFunctions_Console_2(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_TESScriptFunctions_Console_2

// @f4 0x140554570
namespace ns_std_Func_class_Tidy_TESScriptFunctions_Console_3 {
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
void std_Func_class_Tidy_TESScriptFunctions_Console_3(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_TESScriptFunctions_Console_3

// @f4 0x1405545a0
namespace ns_std_Func_class_Tidy_TESScriptFunctions_Console_4 {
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
void std_Func_class_Tidy_TESScriptFunctions_Console_4(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_TESScriptFunctions_Console_4

// @f4 0x1405545d0
namespace ns_std_Func_class_Tidy_TESScriptFunctions_Console_5 {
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
void std_Func_class_Tidy_TESScriptFunctions_Console_5(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_TESScriptFunctions_Console_5

// @f4 0x1405546b0
namespace ns_BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 24;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console

// @f4 0x140554700
namespace ns_BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console_2 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console_2(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 16;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console_2

// @f4 0x140554750
namespace ns_BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console_3 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console_3(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 64;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console_3

// @f4 0x1405547a0
namespace ns_BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console_4 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console_4(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 24;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console_4

// @f4 0x1405547f0
namespace ns_BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console_5 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console_5(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 16;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console_5

// @f4 0x140554840
namespace ns_BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console_6 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console_6(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 16;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console_6

// @f4 0x140554890
namespace ns_BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console_7 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console_7(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 64;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console_7

// @f4 0x1405548e0
namespace ns_BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console_8 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console_8(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 16;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console_8

// @f4 0x140554930
namespace ns_BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console_9 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console_9(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 16;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console_9

// @f4 0x140554980
namespace ns_BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console_10 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console_10(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 40;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console_10

// @f4 0x1405549d0
namespace ns_BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console_11 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console_11(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 16;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console_11

// @f4 0x140554a20
namespace ns_BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console_12 {
struct ArrayAllocator;
struct MemoryManager;
struct ScratchHeap;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
ScratchHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
void* ScrapHeap_Allocate_u_int64_u_int64(ScratchHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console_12(ArrayAllocator*, size_t count)
{
    const size_t bytes = count * 16;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ScratchHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console_12

// @f4 0x140554a70
namespace ns_BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console_13 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console_13(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 16;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console_13

// @f4 0x140554ac0
namespace ns_BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console_14 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console_14(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 64;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console_14

// @f4 0x140554b10
namespace ns_BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console_15 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console_15(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 16;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console_15

// @f4 0x140554b60
namespace ns_BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console_16 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console_16(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 64;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console_16

// @f4 0x140554bb0
namespace ns_BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console_17 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console_17(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 48;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console_17

// @f4 0x140554c00
namespace ns_BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console_18 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console_18(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 64;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console_18

// @f4 0x140554c50
namespace ns_BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console_19 {
struct ArrayAllocator;
struct MemoryManager;
struct ScratchHeap;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
ScratchHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
void* ScrapHeap_Allocate_u_int64_u_int64(ScratchHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console_19(ArrayAllocator* allocator, size_t count)
{
    const size_t bytes = count * 16;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ScratchHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console_19

// @f4 0x140554ca0
namespace ns_BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console_20 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console_20(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 40;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_TESScriptFunctions_Console_20

// @f4 0x140554cf0
namespace ns_std_allocator_allocate_TESScriptFunctions_Console {
// std_allocator_allocate_TESScriptFunctions_Console: allocates room for a_count 16-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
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
    Item* std_allocator_allocate_TESScriptFunctions_Console(size_t a_count);
};

Item* Allocator::std_allocator_allocate_TESScriptFunctions_Console(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < a_count ||
               (block = HeapAllocate(a_count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_allocator_allocate_TESScriptFunctions_Console

// @f4 0x140554d60
namespace ns_std_allocator_allocate_TESScriptFunctions_Console_2 {
// std_allocator_allocate_TESScriptFunctions_Console_2: allocates room for a_count 32-byte items from the engine heap; throws bad_alloc when the size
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
    Item* std_allocator_allocate_TESScriptFunctions_Console_2(size_t a_count);
};

Item* Allocator::std_allocator_allocate_TESScriptFunctions_Console_2(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < a_count ||
               (block = HeapAllocate(a_count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_allocator_allocate_TESScriptFunctions_Console_2

// @f4 0x140554ef0
namespace ns_BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console

// @f4 0x140554f40
namespace ns_BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console_2 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console_2(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console_2

// @f4 0x140554f90
namespace ns_BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console_3 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console_3(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console_3

// @f4 0x140554fe0
namespace ns_BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console_4 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console_4(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console_4

// @f4 0x140555030
namespace ns_BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console_5 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console_5(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console_5

// @f4 0x140555080
namespace ns_BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console_6 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console_6(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console_6

// @f4 0x1405550d0
namespace ns_BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console_7 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console_7(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console_7

// @f4 0x140555120
namespace ns_BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console_8 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console_8(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console_8

// @f4 0x140555170
namespace ns_BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console_9 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console_9(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console_9

// @f4 0x1405551c0
namespace ns_BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console_10 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console_10(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console_10

// @f4 0x140555210
namespace ns_BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console_11 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console_11(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console_11

// @f4 0x140555260
namespace ns_BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console_12 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console_12(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console_12

// @f4 0x1405552b0
namespace ns_BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console_13 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console_13(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console_13

// @f4 0x140555300
namespace ns_BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console_14 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console_14(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console_14

// @f4 0x140555350
namespace ns_BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console_15 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console_15(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console_15

// @f4 0x1405553a0
namespace ns_BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console_16 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console_16(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console_16

// @f4 0x1405553f0
namespace ns_BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console_17 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console_17(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console_17

// @f4 0x140555440
namespace ns_BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console_18 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console_18(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console_18

// @f4 0x140555490
namespace ns_BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console_19 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console_19(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console_19

// @f4 0x1405554e0
namespace ns_BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console_20 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console_20(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_TESScriptFunctions_Console_20

// @f4 0x140555530
namespace ns_std_allocator_deallocate_TESScriptFunctions_Console {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_TESScriptFunctions_Console(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_allocator_deallocate_TESScriptFunctions_Console

// @f4 0x140555570
namespace ns_std_allocator_deallocate_TESScriptFunctions_Console_2 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_TESScriptFunctions_Console_2(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_allocator_deallocate_TESScriptFunctions_Console_2

// @f4 0x1405558c0
namespace ns_std_basic_stringbuf_overflow {
// The parts of the C++ library's stream buffer this unit uses: msvcp110 exports basic_streambuf<char>, so its
// accessors are imported calls.  src: PC_PDB_2019 (class and member names)
namespace std {
    template <class Elem>
    struct char_traits;

    template <class T>
    class allocator {
    public:
        T* allocate(size_t _Count);
    };

    template <class Elem, class Traits>
    class basic_streambuf {
    public:
        virtual ~basic_streambuf();

    protected:
        __declspec(dllimport) Elem* eback() const;
        __declspec(dllimport) Elem* gptr() const;
        __declspec(dllimport) Elem* pbase() const;
        __declspec(dllimport) Elem* pptr() const;
        __declspec(dllimport) Elem* epptr() const;
        __declspec(dllimport) Elem* _Pninc();
        __declspec(dllimport) void setg(Elem* _First, Elem* _Next, Elem* _Last);
        __declspec(dllimport) void setp(Elem* _First, Elem* _Last);
        __declspec(dllimport) void setp(Elem* _First, Elem* _Next, Elem* _Last);

        uint8_t unk08[0x68 - 0x08];
    };
}

// std::basic_stringbuf<char>'s state after the streambuf base.  src: PC_PDB_2019 (layout of std::basic_stringbuf<char>)
class ConsoleStringBuf : public std::basic_streambuf<char, std::char_traits<char> > {
public:
    enum {
        kAllocated = 1,  // the buffer was allocated here
        kConstant = 2,   // the buffer may not be written
        kNoread = 4,     // the buffer may not be read
        kAppend = 8      // writes go to the end
    };

    virtual int overflow(int _Meta);

    char* _Seekhigh;
    int _Mystate;
    std::allocator<char> _Al;
};

// std::allocator<char>::deallocate (shared code, bound in the shared symbol map)
void std_allocator_char_deallocate_GlobalFunc(std::allocator<char>* apAllocator, char* _Ptr, size_t _Count);

// src: PC_PDB_2019 0x1405558c0 (std::basic_stringbuf<char>::overflow)
int ConsoleStringBuf::overflow(int _Meta)
{
    const int eof = -1;
    if (_Mystate & kConstant) {
        return eof;
    } else if (_Meta == eof) {
        return 0;
    }

    if ((_Mystate & kAppend) && pptr() != nullptr && pptr() < _Seekhigh) {
        setp(pbase(), _Seekhigh, epptr());
    }

    if (pptr() != nullptr && pptr() < epptr()) {
        *_Pninc() = static_cast<char>(_Meta);
        return _Meta;
    }

    // Grow the buffer by half (at least 32 characters, staying under INT_MAX) and store the character.
    const size_t _Oldsize = pptr() == nullptr ? 0 : epptr() - eback();
    size_t _Newsize = _Oldsize;
    size_t _Inc = _Newsize / 2 < 32 ? 32 : _Newsize / 2;
    while (0 < _Inc && 0x7fffffff - _Inc < _Newsize) {
        _Inc /= 2;
    }
    if (_Inc == 0) {
        return eof;
    }

    _Newsize += _Inc;
    char* _Newptr = _Al.allocate(_Newsize);
    char* _Oldptr = eback();
    if (0 < _Oldsize) {
        memcpy(_Newptr, _Oldptr, _Oldsize);
    }

    if (_Oldsize == 0) {
        _Seekhigh = _Newptr;
        setp(_Newptr, _Newptr + _Newsize);
        if (_Mystate & kNoread) {
            setg(_Newptr, nullptr, _Newptr);
        } else {
            setg(_Newptr, _Newptr, _Newptr + 1);
        }
    } else {
        _Seekhigh = _Newptr + (_Seekhigh - _Oldptr);
        setp(_Newptr + (pbase() - _Oldptr), _Newptr + (pptr() - _Oldptr), _Newptr + _Newsize);
        if (_Mystate & kNoread) {
            setg(_Newptr, nullptr, _Newptr);
        } else {
            setg(_Newptr, _Newptr + (gptr() - _Oldptr), pptr() + 1);
        }
    }

    if (_Mystate & kAllocated) {
        std_allocator_char_deallocate_GlobalFunc(&_Al, _Oldptr, _Oldsize);
    }
    _Mystate |= kAllocated;

    *_Pninc() = static_cast<char>(_Meta);
    return _Meta;
}
}   // namespace ns_std_basic_stringbuf_overflow

// @f4 0x140555b60
namespace ns_std_basic_stringbuf_pbackfail {
// The parts of the C++ library's stream buffer this unit uses: msvcp110 exports basic_streambuf<char>, so its
// accessors are imported calls.  src: PC_PDB_2019 (class and member names)
namespace std {
    template <class Elem>
    struct char_traits;

    template <class Elem, class Traits>
    class basic_streambuf {
    public:
        virtual ~basic_streambuf();

    protected:
        __declspec(dllimport) Elem* eback() const;
        __declspec(dllimport) Elem* gptr() const;
        __declspec(dllimport) void gbump(int _Off);

        uint8_t unk08[0x68 - 0x08];
    };
}

// std::basic_stringbuf<char>'s state after the streambuf base.  src: PC_PDB_2019 (layout of std::basic_stringbuf<char>)
class ConsoleStringBuf : public std::basic_streambuf<char, std::char_traits<char> > {
public:
    enum {
        kConstant = 2   // the buffer may not be written
    };

    virtual int pbackfail(int _Meta);

    char* _Seekhigh;
    int _Mystate;
};

// src: PC_PDB_2019 0x140555b60 (std::basic_stringbuf<char>::pbackfail)
int ConsoleStringBuf::pbackfail(int _Meta)
{
    const int eof = -1;
    if (gptr() == nullptr || gptr() <= eback()) {
        return eof;
    }
    if (_Meta != eof && static_cast<char>(_Meta) != gptr()[-1] && (_Mystate & kConstant)) {
        return eof;
    }
    gbump(-1);
    if (_Meta != eof) {
        *gptr() = static_cast<char>(_Meta);
    } else {
        _Meta = 0;
    }
    return _Meta;
}
}   // namespace ns_std_basic_stringbuf_pbackfail

// @f4 0x140555c30
namespace ns_std_basic_stringbuf_char_std_char_traits_char_std_allocator_char_seekoff {
// The parts of the C++ library's stream buffer this unit uses: msvcp110 exports basic_streambuf<char>, so its
// accessors are imported calls.  src: PC_PDB_2019 (class and member names)
namespace std {
    template <class Elem>
    struct char_traits;

    template <class T>
    class allocator {
    };

    __declspec(dllimport) extern const long long _BADOFF;   // the invalid stream offset

    // A stream position: offset, file position, conversion state.  src: PC_PDB_2019 (std::fpos<int>)
    template <class State>
    class fpos {
    public:
        fpos(long long _Off) : _Myoff(_Off), _Fpos(0), _Mystate(0) {}

        long long _Myoff;
        long long _Fpos;
        State _Mystate;
    };

    template <class Elem, class Traits>
    class basic_streambuf {
    public:
        virtual ~basic_streambuf();

    protected:
        __declspec(dllimport) Elem* eback() const;
        __declspec(dllimport) Elem* gptr() const;
        __declspec(dllimport) Elem* pbase() const;
        __declspec(dllimport) Elem* pptr() const;
        __declspec(dllimport) Elem* epptr() const;
        __declspec(dllimport) Elem* _Pninc();
        __declspec(dllimport) void setg(Elem* _First, Elem* _Next, Elem* _Last);
        __declspec(dllimport) void setp(Elem* _First, Elem* _Last);
        __declspec(dllimport) void setp(Elem* _First, Elem* _Next, Elem* _Last);
        __declspec(dllimport) void gbump(int _Off);
        __declspec(dllimport) void pbump(int _Off);

        uint8_t unk08[0x68 - 0x08];
    };
}

// std::basic_stringbuf<char>'s state after the streambuf base.  src: PC_PDB_2019 (layout of std::basic_stringbuf<char>)
class ConsoleStringBuf : public std::basic_streambuf<char, std::char_traits<char> > {
public:
    enum {
        kIn = 1,    // ios_base::in
        kOut = 2    // ios_base::out
    };
    enum {
        kBeg = 0,   // ios_base::beg
        kCur = 1,   // ios_base::cur
        kEnd = 2    // ios_base::end
    };

    virtual std::fpos<int> seekoff(long long _Off, int _Way, int _Which);

    char* _Seekhigh;
    int _Mystate;
    std::allocator<char> _Al;
};

// src: PC_PDB_2019 0x140555c30 (std::basic_stringbuf<char>::seekoff)
std::fpos<int> ConsoleStringBuf::seekoff(long long _Off, int _Way, int _Which)
{
    if (pptr() != nullptr && _Seekhigh < pptr()) {
        _Seekhigh = pptr();
    }

    if ((_Which & kIn) && gptr() != nullptr) {
        if (_Way == kEnd) {
            _Off += _Seekhigh - eback();
        } else if (_Way == kCur && (_Which & kOut) == 0) {
            _Off += gptr() - eback();
        } else if (_Way != kBeg) {
            _Off = std::_BADOFF;
        }

        if (0 <= _Off && _Off <= _Seekhigh - eback()) {
            gbump(static_cast<int>(eback() - gptr() + _Off));
            if ((_Which & kOut) && pptr() != nullptr) {
                setp(pbase(), gptr(), epptr());
            }
        } else {
            _Off = std::_BADOFF;
        }
    } else if ((_Which & kOut) && pptr() != nullptr) {
        if (_Way == kEnd) {
            _Off += _Seekhigh - eback();
        } else if (_Way == kCur) {
            _Off += pptr() - eback();
        } else if (_Way != kBeg) {
            _Off = std::_BADOFF;
        }

        if (0 <= _Off && _Off <= _Seekhigh - eback()) {
            pbump(static_cast<int>(eback() - pptr() + _Off));
        } else {
            _Off = std::_BADOFF;
        }
    } else if (_Off != 0) {
        _Off = std::_BADOFF;
    }
    return std::fpos<int>(_Off);
}
}   // namespace ns_std_basic_stringbuf_char_std_char_traits_char_std_allocator_char_seekoff

// @f4 0x140555e60
namespace ns_std_basic_stringbuf_char_std_char_traits_char_std_allocator_char_seekpos {
// The parts of the C++ library's stream buffer this unit uses: msvcp110 exports basic_streambuf<char>, so its
// accessors are imported calls.  src: PC_PDB_2019 (class and member names)
namespace std {
    template <class Elem>
    struct char_traits;

    template <class T>
    class allocator {
    };

    __declspec(dllimport) extern const long long _BADOFF;   // the invalid stream offset

    // A stream position: offset, file position, conversion state.  src: PC_PDB_2019 (std::fpos<int>)
    template <class State>
    class fpos {
    public:
        fpos(long long _Off) : _Myoff(_Off), _Fpos(0), _Mystate(0) {}
        operator long long() const { return _Myoff + _Fpos; }

        long long _Myoff;
        long long _Fpos;
        State _Mystate;
    };

    template <class Elem, class Traits>
    class basic_streambuf {
    public:
        virtual ~basic_streambuf();

    protected:
        __declspec(dllimport) Elem* eback() const;
        __declspec(dllimport) Elem* gptr() const;
        __declspec(dllimport) Elem* pbase() const;
        __declspec(dllimport) Elem* pptr() const;
        __declspec(dllimport) Elem* epptr() const;
        __declspec(dllimport) Elem* _Pninc();
        __declspec(dllimport) void setg(Elem* _First, Elem* _Next, Elem* _Last);
        __declspec(dllimport) void setp(Elem* _First, Elem* _Last);
        __declspec(dllimport) void setp(Elem* _First, Elem* _Next, Elem* _Last);
        __declspec(dllimport) void gbump(int _Off);
        __declspec(dllimport) void pbump(int _Off);

        uint8_t unk08[0x68 - 0x08];
    };
}

// std::basic_stringbuf<char>'s state after the streambuf base.  src: PC_PDB_2019 (layout of std::basic_stringbuf<char>)
class ConsoleStringBuf : public std::basic_streambuf<char, std::char_traits<char> > {
public:
    enum {
        kIn = 1,    // ios_base::in
        kOut = 2    // ios_base::out
    };
    enum {
        kBeg = 0,   // ios_base::beg
        kCur = 1,   // ios_base::cur
        kEnd = 2    // ios_base::end
    };

    virtual std::fpos<int> seekpos(std::fpos<int> _Ptr, int _Mode);

    char* _Seekhigh;
    int _Mystate;
    std::allocator<char> _Al;
};

// src: PC_PDB_2019 0x140555e60 (std::basic_stringbuf<char>::seekpos)
std::fpos<int> ConsoleStringBuf::seekpos(std::fpos<int> _Ptr, int _Mode)
{
    long long _Off = static_cast<long long>(_Ptr);
    if (pptr() != nullptr && _Seekhigh < pptr()) {
        _Seekhigh = pptr();
    }

    if (_Off == std::_BADOFF) {
    } else if ((_Mode & kIn) && gptr() != nullptr) {
        if (0 <= _Off && _Off <= _Seekhigh - eback()) {
            gbump(static_cast<int>(eback() - gptr() + _Off));
            if ((_Mode & kOut) && pptr() != nullptr) {
                setp(pbase(), gptr(), epptr());
            }
        } else {
            _Off = std::_BADOFF;
        }
    } else if ((_Mode & kOut) && pptr() != nullptr) {
        if (0 <= _Off && _Off <= _Seekhigh - eback()) {
            pbump(static_cast<int>(eback() - pptr() + _Off));
        } else {
            _Off = std::_BADOFF;
        }
    } else {
        _Off = std::_BADOFF;
    }
    return std::fpos<int>(_Off);
}
}   // namespace ns_std_basic_stringbuf_char_std_char_traits_char_std_allocator_char_seekpos

// @f4 0x140556000
namespace ns_std_basic_stringbuf_underflow {
// The parts of the C++ library's stream buffer this unit uses: msvcp110 exports basic_streambuf<char>, so its
// accessors are imported calls.  src: PC_PDB_2019 (class and member names)
namespace std {
    template <class Elem>
    struct char_traits;

    template <class Elem, class Traits>
    class basic_streambuf {
    public:
        virtual ~basic_streambuf();

    protected:
        __declspec(dllimport) Elem* eback() const;
        __declspec(dllimport) Elem* gptr() const;
        __declspec(dllimport) Elem* egptr() const;
        __declspec(dllimport) Elem* pptr() const;
        __declspec(dllimport) void gbump(int _Off);
        __declspec(dllimport) void setg(Elem* _First, Elem* _Next, Elem* _Last);

        uint8_t unk08[0x68 - 0x08];
    };
}

// std::basic_stringbuf<char>'s state after the streambuf base.  src: PC_PDB_2019 (layout of std::basic_stringbuf<char>)
class ConsoleStringBuf : public std::basic_streambuf<char, std::char_traits<char> > {
public:
    enum {
        kConstant = 2,  // the buffer may not be written
        kNoread = 4     // the buffer may not be read
    };

    virtual int underflow();

    char* _Seekhigh;
    int _Mystate;
};

// src: PC_PDB_2019 0x140556000 (std::basic_stringbuf<char>::underflow)
int ConsoleStringBuf::underflow()
{
    const int eof = -1;
    if (gptr() == nullptr) {
        return eof;
    } else if (gptr() < egptr()) {
        return static_cast<unsigned char>(*gptr());
    } else if ((_Mystate & kNoread) || pptr() == nullptr || (pptr() <= gptr() && _Seekhigh <= gptr())) {
        return eof;
    } else {
        if (_Seekhigh < pptr()) {
            _Seekhigh = pptr();
        }
        setg(eback(), gptr(), _Seekhigh);
        return static_cast<unsigned char>(*gptr());
    }
}
}   // namespace ns_std_basic_stringbuf_underflow

// @f4 0x1429d1da0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESScriptFunctions_Console {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESScriptFunctions_Console();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESScriptFunctions_Console() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESScriptFunctions_Console);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESScriptFunctions_Console

// @f4 0x1429d1dd0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESScriptFunctions_Console {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESScriptFunctions_Console()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESScriptFunctions_Console

// @f4 0x1429d1de0
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_TESScriptFunctions_Console {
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
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_TESScriptFunctions_Console

// @f4 0x1429d1e30
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console

// @f4 0x1429d1e40
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_2 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_2();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_2

// @f4 0x1429d1e50
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_3 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_3();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_3

// @f4 0x1429d1e60
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_4 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_4();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_4()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_4

// @f4 0x1429d1e70
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_5 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_5();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_5()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_5);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_5

// @f4 0x1429d1e80
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_6 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_6();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_6()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_6);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_6

// @f4 0x1429d1e90
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_7 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_7();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_7()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_7);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_7

// @f4 0x1429d1ea0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_8 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_8();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_8()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_8);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_8

// @f4 0x1429d1eb0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_9 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_9();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_9()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_9);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_9

// @f4 0x1429d1ec0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_10 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_10();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_10()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_10);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_10

// @f4 0x1429d1ed0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_11 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_11();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_11()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_11);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_11

// @f4 0x1429d1ee0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_12 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_12();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_12()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_12);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_12

// @f4 0x1429d1ef0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_13 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_13();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_13()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_13);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_13

// @f4 0x1429d1f00
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_14 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_14();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_14()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_14);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_14

// @f4 0x1429d1f10
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_15 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_15();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_15()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_15);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_15

// @f4 0x1429d1f20
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_TESScriptFunctions_Console {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_TESScriptFunctions_Console();
extern uint64_t BGSProcedureTyped_ProcedureTypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_TESScriptFunctions_Console() {
    BSFixedString_ctor_void(&BGSProcedureTyped_ProcedureTypeName);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_TESScriptFunctions_Console);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_TESScriptFunctions_Console

// @f4 0x1429d1f40
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_TESScriptFunctions_Console_2 {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_TESScriptFunctions_Console_2();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_7;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_TESScriptFunctions_Console_2() {
    BSFixedString_ctor_void(&BGSProcedureTyped_ProcedureTypeName_7);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_TESScriptFunctions_Console_2);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_TESScriptFunctions_Console_2

// @f4 0x1429d1f60
namespace ns_init_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_TESScriptFunctions_Console {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_TESScriptFunctions_Console();
extern uint64_t BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_TESScriptFunctions_Console() {
    BSFixedString_ctor_void(&BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_TESScriptFunctions_Console);
}
}   // namespace ns_init_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_TESScriptFunctions_Console

// @f4 0x1429d1f80
namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_TESScriptFunctions_Console {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_TESScriptFunctions_Console();
extern uint64_t BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_TESScriptFunctions_Console() {
    BSFixedString_ctor_void(&BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_TESScriptFunctions_Console);
}
}   // namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_TESScriptFunctions_Console

// @f4 0x1429d1fa0
namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_TESScriptFunctions_Console {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_TESScriptFunctions_Console();
extern uint64_t BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_TESScriptFunctions_Console() {
    BSFixedString_ctor_void(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_TESScriptFunctions_Console);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_TESScriptFunctions_Console

// @f4 0x1429d1fc0
namespace ns_init_BGSTypedItem_TypeName_TESScriptFunctions_Console {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_TESScriptFunctions_Console();
extern uint64_t BGSTypedItem_TypeName_11;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_TESScriptFunctions_Console() {
    BSFixedString_ctor_void(&BGSTypedItem_TypeName_11);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_TESScriptFunctions_Console);
}
}   // namespace ns_init_BGSTypedItem_TypeName_TESScriptFunctions_Console

// @f4 0x1429d1fe0
namespace ns_init_BGSTypedItem_TypeName_TESScriptFunctions_Console_2 {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_TESScriptFunctions_Console_2();
extern uint64_t BGSTypedItem_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_TESScriptFunctions_Console_2() {
    BSFixedString_ctor_void(&BGSTypedItem_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_TESScriptFunctions_Console_2);
}
}   // namespace ns_init_BGSTypedItem_TypeName_TESScriptFunctions_Console_2

// @f4 0x1429d2000
namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_TESScriptFunctions_Console {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_TESScriptFunctions_Console();
extern uint64_t BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_TESScriptFunctions_Console() {
    BSFixedString_ctor_void(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_TESScriptFunctions_Console);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_TESScriptFunctions_Console

// @f4 0x1429d2020
namespace ns_init_BGSTypedItem_TypeName_TESScriptFunctions_Console_3 {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_TESScriptFunctions_Console_3();
extern uint64_t BGSTypedItem_TypeName_6;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_TESScriptFunctions_Console_3() {
    BSFixedString_ctor_void(&BGSTypedItem_TypeName_6);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_TESScriptFunctions_Console_3);
}
}   // namespace ns_init_BGSTypedItem_TypeName_TESScriptFunctions_Console_3

// @f4 0x1429d2040
namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_TESScriptFunctions_Console {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_TESScriptFunctions_Console();
extern uint64_t BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_TESScriptFunctions_Console() {
    BSFixedString_ctor_void(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_TESScriptFunctions_Console);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_TESScriptFunctions_Console

// @f4 0x1429d2060
namespace ns_init_BGSTypedItem_TypeName_TESScriptFunctions_Console_4 {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_TESScriptFunctions_Console_4();
extern uint64_t BGSTypedItem_TypeName_2;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_TESScriptFunctions_Console_4() {
    BSFixedString_ctor_void(&BGSTypedItem_TypeName_2);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_TESScriptFunctions_Console_4);
}
}   // namespace ns_init_BGSTypedItem_TypeName_TESScriptFunctions_Console_4

// @f4 0x1429d2080
namespace ns_init_BGSTypedItem_TypeName_TESScriptFunctions_Console_5 {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_TESScriptFunctions_Console_5();
extern uint64_t BGSTypedItem_TypeName_4;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_TESScriptFunctions_Console_5() {
    BSFixedString_ctor_void(&BGSTypedItem_TypeName_4);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_TESScriptFunctions_Console_5);
}
}   // namespace ns_init_BGSTypedItem_TypeName_TESScriptFunctions_Console_5

// @f4 0x1429d20a0
namespace ns_init_BGSTypedItem_TypeName_TESScriptFunctions_Console_6 {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_TESScriptFunctions_Console_6();
extern uint64_t BGSTypedItem_TypeName_5;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_TESScriptFunctions_Console_6() {
    BSFixedString_ctor_void(&BGSTypedItem_TypeName_5);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_TESScriptFunctions_Console_6);
}
}   // namespace ns_init_BGSTypedItem_TypeName_TESScriptFunctions_Console_6

// @f4 0x1429d20c0
namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_TESScriptFunctions_Console {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_TESScriptFunctions_Console();
extern uint64_t BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_TESScriptFunctions_Console() {
    BSFixedString_ctor_void(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_TESScriptFunctions_Console);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_TESScriptFunctions_Console

// @f4 0x1429d20e0
namespace ns_init_BGSTypedItem_TypeName_TESScriptFunctions_Console_7 {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_TESScriptFunctions_Console_7();
extern uint64_t BGSTypedItem_TypeName_3;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_TESScriptFunctions_Console_7() {
    BSFixedString_ctor_void(&BGSTypedItem_TypeName_3);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_TESScriptFunctions_Console_7);
}
}   // namespace ns_init_BGSTypedItem_TypeName_TESScriptFunctions_Console_7

// @f4 0x1429d2110
namespace ns_init_DEG_15_TESScriptFunctions_Console {
extern float DEG_1_TESScriptFunctions_Console;
extern float real_41700000;
extern float DEG_15_TESScriptFunctions_Console;

void init_DEG_15_TESScriptFunctions_Console()
{
	DEG_15_TESScriptFunctions_Console = real_41700000 * DEG_1_TESScriptFunctions_Console;
}
}   // namespace ns_init_DEG_15_TESScriptFunctions_Console

// @f4 0x1429d2130
namespace ns_init_DEG_1_TESScriptFunctions_Console {
extern float DEG_TO_RAD_TESScriptFunctions_Console;
extern float DEG_1_TESScriptFunctions_Console;

void init_DEG_1_TESScriptFunctions_Console()
{
    DEG_1_TESScriptFunctions_Console = DEG_TO_RAD_TESScriptFunctions_Console;
}
}   // namespace ns_init_DEG_1_TESScriptFunctions_Console

// @f4 0x1429d2150
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESScriptFunctions_Console {
extern unsigned char EmptyIdentifierSC_TESScriptFunctions_Console[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESScriptFunctions_Console()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_TESScriptFunctions_Console, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESScriptFunctions_Console

// @f4 0x1429d2160
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESScriptFunctions_Console {
extern float fHk2BSScaleSC_TESScriptFunctions_Console;
extern float fBS2HkScaleSC_TESScriptFunctions_Console;

float init_bhkConvert_fBS2HkScaleSC_TESScriptFunctions_Console()
{
    fBS2HkScaleSC_TESScriptFunctions_Console = 1.0f / fHk2BSScaleSC_TESScriptFunctions_Console;
    return 1.0f / fHk2BSScaleSC_TESScriptFunctions_Console;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESScriptFunctions_Console

// @f4 0x1429d2180
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESScriptFunctions_Console {
extern float DEG_15_TESScriptFunctions_Console;
extern float fMaxAngleToConsiderForwardC_TESScriptFunctions_Console;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESScriptFunctions_Console()
{
    fMaxAngleToConsiderForwardC_TESScriptFunctions_Console = DEG_15_TESScriptFunctions_Console;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESScriptFunctions_Console

// @f4 0x1429d21a0
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESScriptFunctions_Console {
extern float DEG_15_TESScriptFunctions_Console;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESScriptFunctions_Console;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESScriptFunctions_Console()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESScriptFunctions_Console = DEG_15_TESScriptFunctions_Console;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESScriptFunctions_Console

// @f4 0x1429d21c0
namespace ns_init_Movement_Constants_fSmallAngleS_TESScriptFunctions_Console {
extern float DEG_1_TESScriptFunctions_Console;
extern float fSmallAngleS_TESScriptFunctions_Console;

void init_Movement_Constants_fSmallAngleS_TESScriptFunctions_Console()
{
    fSmallAngleS_TESScriptFunctions_Console = DEG_1_TESScriptFunctions_Console;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESScriptFunctions_Console

// @f4 0x1429d21e0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESScriptFunctions_Console {
extern float DEG_1_TESScriptFunctions_Console;
extern float fSmallAngleSpeedS_TESScriptFunctions_Console;

void init_Movement_Constants_fSmallAngleSpeedS_TESScriptFunctions_Console()
{
    fSmallAngleSpeedS_TESScriptFunctions_Console = DEG_1_TESScriptFunctions_Console;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESScriptFunctions_Console

// @f4 0x1429d2200
namespace ns_init_BSScript_Constants_sBaseObjectNameC_TESScriptFunctions_Console {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_TESScriptFunctions_Console;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_TESScriptFunctions_Console();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_TESScriptFunctions_Console()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_TESScriptFunctions_Console, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_TESScriptFunctions_Console);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_TESScriptFunctions_Console

// @f4 0x1429d2230
namespace ns_init_BSScript_Constants_sEmptyStateNameC_TESScriptFunctions_Console {
extern unsigned char string_2[];
extern unsigned char sEmptyStateNameC_TESScriptFunctions_Console[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_TESScriptFunctions_Console();

void init_BSScript_Constants_sEmptyStateNameC_TESScriptFunctions_Console()
{
    BSFixedString_ctor_char(sEmptyStateNameC_TESScriptFunctions_Console, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_TESScriptFunctions_Console);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_TESScriptFunctions_Console

// @f4 0x1429d2260
namespace ns_init_BSScript_Constants_sSelfVarNameC_TESScriptFunctions_Console {
class BSFixedString;

extern BSFixedString sSelfVarNameC_TESScriptFunctions_Console;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_TESScriptFunctions_Console();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_TESScriptFunctions_Console()
{
    BSFixedString_ctor_char(&sSelfVarNameC_TESScriptFunctions_Console, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_TESScriptFunctions_Console);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_TESScriptFunctions_Console

// @f4 0x1429d2290
namespace ns_init_BSScript_Constants_sStateVarNameC_TESScriptFunctions_Console {
class BSFixedString;

extern BSFixedString sStateVarNameC_TESScriptFunctions_Console;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_TESScriptFunctions_Console();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_TESScriptFunctions_Console()
{
    BSFixedString_ctor_char(&sStateVarNameC_TESScriptFunctions_Console, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_TESScriptFunctions_Console);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_TESScriptFunctions_Console

// @f4 0x1429d22c0
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_TESScriptFunctions_Console {
extern unsigned char string_2[];
extern unsigned char sUngroupedPropertyGroupNameC_TESScriptFunctions_Console[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_TESScriptFunctions_Console();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_TESScriptFunctions_Console()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_TESScriptFunctions_Console, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_TESScriptFunctions_Console);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_TESScriptFunctions_Console

// @f4 0x1429d22f0
namespace ns_init_ScriptShared_sUserFlagConditional_TESScriptFunctions_Console {
class BSFixedString;

extern BSFixedString sUserFlagConditional_TESScriptFunctions_Console;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_ScriptShared_sUserFlagConditional_TESScriptFunctions_Console();
extern int atexit_atonexit(void (*cleanup)());

void init_ScriptShared_sUserFlagConditional_TESScriptFunctions_Console()
{
    BSFixedString_ctor_char(&sUserFlagConditional_TESScriptFunctions_Console, "conditional");
    atexit_atonexit(atexit_ScriptShared_sUserFlagConditional_TESScriptFunctions_Console);
}
}   // namespace ns_init_ScriptShared_sUserFlagConditional_TESScriptFunctions_Console

// @f4 0x1429d2320
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESScriptFunctions_Console {
extern float fBS2HkScaleSC_TESScriptFunctions_Console;
extern float vBS2HkScaleSC_TESScriptFunctions_Console;
extern float vBS2HkScaleSC_m128_f32_1_TESScriptFunctions_Console;
extern float vBS2HkScaleSC_m128_f32_2_TESScriptFunctions_Console;

void init_bhkConvert_vBS2HkScaleSC_TESScriptFunctions_Console()
{
	vBS2HkScaleSC_TESScriptFunctions_Console = fBS2HkScaleSC_TESScriptFunctions_Console;
	vBS2HkScaleSC_m128_f32_1_TESScriptFunctions_Console = fBS2HkScaleSC_TESScriptFunctions_Console;
	vBS2HkScaleSC_m128_f32_2_TESScriptFunctions_Console = fBS2HkScaleSC_TESScriptFunctions_Console;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESScriptFunctions_Console

// @f4 0x1429d2350
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESScriptFunctions_Console {
extern float fHk2BSScaleSC_TESScriptFunctions_Console;
extern float vHk2BSScaleSC_TESScriptFunctions_Console;
extern float vHk2BSScaleSC_m128_f32_1_TESScriptFunctions_Console;
extern float vHk2BSScaleSC_m128_f32_2_TESScriptFunctions_Console;

void init_bhkConvert_vHk2BSScaleSC_TESScriptFunctions_Console()
{
	vHk2BSScaleSC_TESScriptFunctions_Console = fHk2BSScaleSC_TESScriptFunctions_Console;
	vHk2BSScaleSC_m128_f32_1_TESScriptFunctions_Console = fHk2BSScaleSC_TESScriptFunctions_Console;
	vHk2BSScaleSC_m128_f32_2_TESScriptFunctions_Console = fHk2BSScaleSC_TESScriptFunctions_Console;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESScriptFunctions_Console

// @f4 0x142b6c8a0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESScriptFunctions_Console {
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
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESScriptFunctions_Console()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESScriptFunctions_Console

// @f4 0x142b6c900
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console

// @f4 0x142b6c910
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_2

// @f4 0x142b6c920
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_3

// @f4 0x142b6c930
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_4

// @f4 0x142b6c940
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_5 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_5()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_5

// @f4 0x142b6c950
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_6 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_6()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_6

// @f4 0x142b6c960
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_7 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_7()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_7

// @f4 0x142b6c970
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_8 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_8()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_8

// @f4 0x142b6c980
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_9 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_9()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_9

// @f4 0x142b6c990
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_10()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_10

// @f4 0x142b6c9a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_11 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_11()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_11

// @f4 0x142b6c9b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_12 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_12()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_12

// @f4 0x142b6c9c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_13 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_13()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_13

// @f4 0x142b6c9d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_14 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_14()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_14

// @f4 0x142b6c9e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_15 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_15()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESScriptFunctions_Console_15

// @f4 0x142b6c9f0
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_TESScriptFunctions_Console {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_TESScriptFunctions_Console() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_TESScriptFunctions_Console

// @f4 0x142b6ca00
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_TESScriptFunctions_Console_2 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_7;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_TESScriptFunctions_Console_2() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_7); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_TESScriptFunctions_Console_2

// @f4 0x142b6ca10
namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_TESScriptFunctions_Console {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_TESScriptFunctions_Console() { BSFixedString_dtor(&BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_TESScriptFunctions_Console

// @f4 0x142b6ca20
namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_TESScriptFunctions_Console {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_TESScriptFunctions_Console() { BSFixedString_dtor(&BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_TESScriptFunctions_Console

// @f4 0x142b6ca30
namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_TESScriptFunctions_Console {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_TESScriptFunctions_Console() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_TESScriptFunctions_Console

// @f4 0x142b6ca40
namespace ns_atexit_BGSTypedItem_TypeName_TESScriptFunctions_Console {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_11;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_TESScriptFunctions_Console() { BSFixedString_dtor(&BGSTypedItem_TypeName_11); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_TESScriptFunctions_Console

// @f4 0x142b6ca50
namespace ns_atexit_BGSTypedItem_TypeName_TESScriptFunctions_Console_2 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_TESScriptFunctions_Console_2() { BSFixedString_dtor(&BGSTypedItem_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_TESScriptFunctions_Console_2

// @f4 0x142b6ca60
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_TESScriptFunctions_Console {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_TESScriptFunctions_Console() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_TESScriptFunctions_Console

// @f4 0x142b6ca70
namespace ns_atexit_BGSTypedItem_TypeName_TESScriptFunctions_Console_3 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_6;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_TESScriptFunctions_Console_3() { BSFixedString_dtor(&BGSTypedItem_TypeName_6); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_TESScriptFunctions_Console_3

// @f4 0x142b6ca80
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_TESScriptFunctions_Console {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_TESScriptFunctions_Console() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_TESScriptFunctions_Console

// @f4 0x142b6ca90
namespace ns_atexit_BGSTypedItem_TypeName_TESScriptFunctions_Console_4 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_2;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_TESScriptFunctions_Console_4() { BSFixedString_dtor(&BGSTypedItem_TypeName_2); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_TESScriptFunctions_Console_4

// @f4 0x142b6caa0
namespace ns_atexit_BGSTypedItem_TypeName_TESScriptFunctions_Console_5 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_4;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_TESScriptFunctions_Console_5() { BSFixedString_dtor(&BGSTypedItem_TypeName_4); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_TESScriptFunctions_Console_5

// @f4 0x142b6cab0
namespace ns_atexit_BGSTypedItem_TypeName_TESScriptFunctions_Console_6 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_5;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_TESScriptFunctions_Console_6() { BSFixedString_dtor(&BGSTypedItem_TypeName_5); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_TESScriptFunctions_Console_6

// @f4 0x142b6cac0
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_TESScriptFunctions_Console {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_TESScriptFunctions_Console() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_TESScriptFunctions_Console

// @f4 0x142b6cad0
namespace ns_atexit_BGSTypedItem_TypeName_TESScriptFunctions_Console_7 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_3;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_TESScriptFunctions_Console_7() { BSFixedString_dtor(&BGSTypedItem_TypeName_3); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_TESScriptFunctions_Console_7

// @f4 0x142b6caf0
namespace ns_atexit_Script_ShowLightBounds_objname {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char objname_TESScriptFunctions_Console;
void BSFixedString_dtor(void *object);

void atexit_Script_ShowLightBounds_objname() { BSFixedString_dtor(&objname_TESScriptFunctions_Console); }
}   // namespace ns_atexit_Script_ShowLightBounds_objname

// @f4 0x142b6cb00
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_TESScriptFunctions_Console {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_TESScriptFunctions_Console;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_TESScriptFunctions_Console() { BSFixedString_dtor(&sBaseObjectNameC_TESScriptFunctions_Console); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_TESScriptFunctions_Console

// @f4 0x142b6cb10
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_TESScriptFunctions_Console {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_TESScriptFunctions_Console;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_TESScriptFunctions_Console() { BSFixedString_dtor(&sEmptyStateNameC_TESScriptFunctions_Console); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_TESScriptFunctions_Console

// @f4 0x142b6cb20
namespace ns_atexit_anonymous_namespace_PapyrusObjectStringToVar_sNoneValueC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char anonymous_namespace_PapyrusObjectStringToVar_lambda_cd91c756_sNoneValueC;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_PapyrusObjectStringToVar_sNoneValueC() { BSFixedString_dtor(&anonymous_namespace_PapyrusObjectStringToVar_lambda_cd91c756_sNoneValueC); }
}   // namespace ns_atexit_anonymous_namespace_PapyrusObjectStringToVar_sNoneValueC

// @f4 0x142b6cb30
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_TESScriptFunctions_Console {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_TESScriptFunctions_Console;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_TESScriptFunctions_Console() { BSFixedString_dtor(&sSelfVarNameC_TESScriptFunctions_Console); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_TESScriptFunctions_Console

// @f4 0x142b6cb40
namespace ns_atexit_BSScript_Constants_sStateVarNameC_TESScriptFunctions_Console {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_TESScriptFunctions_Console;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_TESScriptFunctions_Console() { BSFixedString_dtor(&sStateVarNameC_TESScriptFunctions_Console); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_TESScriptFunctions_Console

// @f4 0x142b6cb50
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_TESScriptFunctions_Console {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_TESScriptFunctions_Console;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_TESScriptFunctions_Console() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_TESScriptFunctions_Console); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_TESScriptFunctions_Console

// @f4 0x142b6cb60
namespace ns_atexit_ScriptShared_sUserFlagConditional_TESScriptFunctions_Console {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_TESScriptFunctions_Console;
void BSFixedString_dtor(void *object);

void atexit_ScriptShared_sUserFlagConditional_TESScriptFunctions_Console() { BSFixedString_dtor(&sUserFlagConditional_TESScriptFunctions_Console); }
}   // namespace ns_atexit_ScriptShared_sUserFlagConditional_TESScriptFunctions_Console
