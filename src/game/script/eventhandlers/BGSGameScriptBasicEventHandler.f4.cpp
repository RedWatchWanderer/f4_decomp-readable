// Functions of game/script/eventhandlers/BGSGameScriptBasicEventHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <functional>
#include <stdint.h>
#include <memory>
#include <new>
#include "Actor.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "BSScrapArray.h"
#include <stdlib.h>
#include <utility>
#include "BSTArray.h"
#include "Setting.h"
#include "BSSpinLock.h"

// @f4 0x141458a60
namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSLocationLoadedEvent_BSTEventSource_BGSLocationLoadedEvent {
struct FuncBase {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard {
    ~SmallBufGuard() {}
};

struct ScrapFunc {
    void* storage[3];
    FuncBase* impl;

    ScrapFunc() : impl(0) {}
    ScrapFunc(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard() : SmallBufGuard());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase*>(storage);
    }
    ~ScrapFunc() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS_2;
    extern void* sOnLocationLoadedEventC;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t std_Func_impl_vftable_21;
    extern uint8_t BSScript_ZeroFunctionArguments;
}

struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS_2) {
        etMemContextS_2 = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS_2 = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr {
    CallbackObj* ptr;
    SmartPtr() : ptr(0) {}
    ~SmartPtr() {
        CallbackObj* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event {
    Form* form;
};

struct BasicEventHandler {
    uint8_t pad00[0x1f8];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;

    uint32_t ProcessEvent(const Event& ev, void* source);
};

// Dispatches a Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x141458a60
uint32_t BasicEventHandler::ProcessEvent(const Event& ev, void* source) {
    (void)source;
    MemoryContextTracker tracker(0x12);
    Form* obj = ev.form;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc filterFunc;
    ScrapFunc argFunc(&std_Func_impl_vftable_21, &BSScript_ZeroFunctionArguments);
    SmartPtr callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnLocationLoadedEventC, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSLocationLoadedEvent_BSTEventSource_BGSLocationLoadedEvent

// @f4 0x141458b90
namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSGameScriptBasicEventHandler_2 {
struct FuncBase {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard {
    ~SmallBufGuard() {}
};

struct ScrapFunc {
    void* storage[3];
    FuncBase* impl;

    ScrapFunc() : impl(0) {}
    ScrapFunc(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard() : SmallBufGuard());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase*>(storage);
    }
    ~ScrapFunc() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS_2;
    extern void* sOnCompanionDismissEventC;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t std_Func_impl_vftable_21;
    extern uint8_t BSScript_ZeroFunctionArguments;
}

struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS_2) {
        etMemContextS_2 = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS_2 = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr {
    CallbackObj* ptr;
    SmartPtr() : ptr(0) {}
    ~SmartPtr() {
        CallbackObj* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event {
    Form* form;
};

struct BasicEventHandler {
    uint8_t pad00[0x1f0];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;

    uint32_t ProcessEvent(const Event& ev, void* source);
};

// Dispatches a Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x141458b90
uint32_t BasicEventHandler::ProcessEvent(const Event& ev, void* source) {
    (void)source;
    MemoryContextTracker tracker(0x12);
    Form* obj = ev.form;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc filterFunc;
    ScrapFunc argFunc(&std_Func_impl_vftable_21, &BSScript_ZeroFunctionArguments);
    SmartPtr callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnCompanionDismissEventC, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSGameScriptBasicEventHandler_2

// @f4 0x141458e40
namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSGameScriptBasicEventHandler_4 {
struct FuncBase {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct ScrapFunc {
    void* storage[3];
    FuncBase* impl;

    ScrapFunc() : impl(0) {}
    ~ScrapFunc() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase*>(storage));
            impl = 0;
        }
    }
};

struct RefTarget {
    virtual void v0() = 0;
    virtual void DeleteThis() = 0;
    volatile long refCount;
};

struct SingleArg;

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS_2;
    extern void* pPlayer_2;
    extern void* sOnPlayerEnterVertibirdEventC;
    extern SingleArg* GameScript_SingleObjectRefrHandleArgument_ctor_NiPointer_TESObjectREFR_BSScript_IVirtualMachine(SingleArg* self, const void* ev, void* ivm);
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
}
extern ScrapFunc BSCore_CreateThreadScrapFunction_GameScript_SingleObjectRefrHandleArgument(SingleArg* arg);

// src: reasoned name
struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS_2) {
        etMemContextS_2 = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS_2 = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct SingleArg {
    uint8_t* refr;
    void* ivm;

    ~SingleArg() {
        uint8_t* p = refr;
        if (p) {
            RefTarget* rc = reinterpret_cast<RefTarget*>(p + 0x20);
            if ((_InterlockedDecrement(&rc->refCount) & 0x3ff) == 0) {
                rc->DeleteThis();
            }
        }
    }
};

struct CallbackObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr {
    CallbackObj* ptr;
    SmartPtr() : ptr(0) {}
    ~SmartPtr() {
        CallbackObj* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct BasicEventHandler {
    uint8_t pad00[0x1e8];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;
    uint8_t pad_ivm[0x8];
    void* ivm;

    // Dispatches a Papyrus basic event with a single argument functor.
    // src: PC_PDB_2019 0x141458e40
    uint32_t ProcessEvent(const void* ev, void* source);
};

// src: PC_PDB_2019 0x141458e40
uint32_t BasicEventHandler::ProcessEvent(const void* ev, void* source) {
    (void)source;
    MemoryContextTracker tracker(0x12);
    Form* obj = static_cast<Form*>(pPlayer_2);
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc filterFunc;
    SingleArg arg;
    ScrapFunc argFunc = BSCore_CreateThreadScrapFunction_GameScript_SingleObjectRefrHandleArgument(GameScript_SingleObjectRefrHandleArgument_ctor_NiPointer_TESObjectREFR_BSScript_IVirtualMachine(&arg, ev, ivm));
    SmartPtr callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnPlayerEnterVertibirdEventC, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSGameScriptBasicEventHandler_4

// @f4 0x1414592b0
namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSGameScriptBasicEventHandler_7 {
struct FuncBase {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct ScrapFunc {
    void* storage[3];
    FuncBase* impl;

    ScrapFunc() : impl(0) {}
    ~ScrapFunc() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase*>(storage));
            impl = 0;
        }
    }
};

struct RefTarget {
    virtual void v0() = 0;
    virtual void DeleteThis() = 0;
    volatile long refCount;
};

struct SingleArg;

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS_2;
    extern void* pPlayer_2;
    extern void* sOnPlayerHealTeammateEventC;
    extern SingleArg* GameScript_SingleActorArgument_ctor_NiPointer_TESObjectREFR_BSScript_IVirtualMachine(SingleArg* self, const void* ev, void* ivm);
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
}
extern ScrapFunc BSCore_CreateThreadScrapFunction_GameScript_SingleActorArgument(SingleArg* arg);

// src: reasoned name
struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS_2) {
        etMemContextS_2 = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS_2 = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct SingleArg {
    uint8_t* refr;
    void* ivm;

    ~SingleArg() {
        uint8_t* p = refr;
        if (p) {
            RefTarget* rc = reinterpret_cast<RefTarget*>(p + 0x20);
            if ((_InterlockedDecrement(&rc->refCount) & 0x3ff) == 0) {
                rc->DeleteThis();
            }
        }
    }
};

struct CallbackObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr {
    CallbackObj* ptr;
    SmartPtr() : ptr(0) {}
    ~SmartPtr() {
        CallbackObj* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct BasicEventHandler {
    uint8_t pad00[0x1d0];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;
    uint8_t pad_ivm[0x8];
    void* ivm;

    // Dispatches a Papyrus basic event with a single argument functor.
    // src: PC_PDB_2019 0x1414592b0
    uint32_t ProcessEvent(const void* ev, void* source);
};

// src: PC_PDB_2019 0x1414592b0
uint32_t BasicEventHandler::ProcessEvent(const void* ev, void* source) {
    (void)source;
    MemoryContextTracker tracker(0x12);
    Form* obj = static_cast<Form*>(pPlayer_2);
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc filterFunc;
    SingleArg arg;
    ScrapFunc argFunc = BSCore_CreateThreadScrapFunction_GameScript_SingleActorArgument(GameScript_SingleActorArgument_ctor_NiPointer_TESObjectREFR_BSScript_IVirtualMachine(&arg, ev, ivm));
    SmartPtr callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnPlayerHealTeammateEventC, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSGameScriptBasicEventHandler_7

// @f4 0x141459720
namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSGameScriptBasicEventHandler_10 {
struct FuncBase {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard {
    ~SmallBufGuard() {}
};

struct ScrapFunc {
    void* storage[3];
    FuncBase* impl;

    ScrapFunc() : impl(0) {}
    ScrapFunc(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard() : SmallBufGuard());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase*>(storage);
    }
    ~ScrapFunc() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS_2;
    extern void* sOnPlayerSwimmingEventC;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t std_Func_impl_vftable_21;
    extern uint8_t BSScript_ZeroFunctionArguments;
    extern void* pPlayer_2;
}

struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS_2) {
        etMemContextS_2 = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS_2 = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr {
    CallbackObj* ptr;
    SmartPtr() : ptr(0) {}
    ~SmartPtr() {
        CallbackObj* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event {
    Form* form;
};

struct BasicEventHandler {
    uint8_t pad00[0x1b0];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;

    uint32_t ProcessEvent(const Event& ev, void* source);
};

// Dispatches a player Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x141459720
uint32_t BasicEventHandler::ProcessEvent(const Event& ev, void* source) {
    (void)source;
    (void)ev;
    MemoryContextTracker tracker(0x12);
    Form* obj = static_cast<Form*>(pPlayer_2);
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc filterFunc;
    ScrapFunc argFunc(&std_Func_impl_vftable_21, &BSScript_ZeroFunctionArguments);
    SmartPtr callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnPlayerSwimmingEventC, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSGameScriptBasicEventHandler_10

// @f4 0x141459860
namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSGameScriptBasicEventHandler_11 {
struct FuncBase {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct ScrapFunc {
    void* storage[3];
    FuncBase* impl;

    ScrapFunc() : impl(0) {}
    ~ScrapFunc() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase*>(storage));
            impl = 0;
        }
    }
};

struct RefTarget {
    virtual void v0() = 0;
    virtual void DeleteThis() = 0;
    volatile long refCount;
};

struct SingleArg;

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS_2;
    extern void* pPlayer_2;
    extern void* sOnPlayerUseWorkBenchEventC;
    extern SingleArg* GameScript_SingleObjectRefrHandleArgument_ctor_NiPointer_TESObjectREFR_BSScript_IVirtualMachine(SingleArg* self, const void* ev, void* ivm);
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
}
extern ScrapFunc BSCore_CreateThreadScrapFunction_GameScript_SingleObjectRefrHandleArgument(SingleArg* arg);

// src: reasoned name
struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS_2) {
        etMemContextS_2 = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS_2 = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct SingleArg {
    uint8_t* refr;
    void* ivm;

    ~SingleArg() {
        uint8_t* p = refr;
        if (p) {
            RefTarget* rc = reinterpret_cast<RefTarget*>(p + 0x20);
            if ((_InterlockedDecrement(&rc->refCount) & 0x3ff) == 0) {
                rc->DeleteThis();
            }
        }
    }
};

struct CallbackObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr {
    CallbackObj* ptr;
    SmartPtr() : ptr(0) {}
    ~SmartPtr() {
        CallbackObj* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct BasicEventHandler {
    uint8_t pad00[0x1a8];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;
    uint8_t pad_ivm[0x8];
    void* ivm;

    // Dispatches a Papyrus basic event with a single argument functor.
    // src: PC_PDB_2019 0x141459860
    uint32_t ProcessEvent(const void* ev, void* source);
};

// src: PC_PDB_2019 0x141459860
uint32_t BasicEventHandler::ProcessEvent(const void* ev, void* source) {
    (void)source;
    MemoryContextTracker tracker(0x12);
    Form* obj = static_cast<Form*>(pPlayer_2);
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc filterFunc;
    SingleArg arg;
    ScrapFunc argFunc = BSCore_CreateThreadScrapFunction_GameScript_SingleObjectRefrHandleArgument(GameScript_SingleObjectRefrHandleArgument_ctor_NiPointer_TESObjectREFR_BSScript_IVirtualMachine(&arg, ev, ivm));
    SmartPtr callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnPlayerUseWorkBenchEventC, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSGameScriptBasicEventHandler_11

// @f4 0x1414599d0
namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSGameScriptBasicEventHandler_12 {
struct FuncBase {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct ScrapFunc {
    void* storage[3];
    FuncBase* impl;

    ScrapFunc() : impl(0) {}
    ~ScrapFunc() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase*>(storage));
            impl = 0;
        }
    }
};

struct RefTarget {
    virtual void v0() = 0;
    virtual void DeleteThis() = 0;
    volatile long refCount;
};

struct SingleArg;

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS_2;
    extern void* pPlayer_2;
    extern void* sOnSpeechChallengeAvailableC;
    extern SingleArg* GameScript_SingleObjectRefrHandleArgument_ctor_NiPointer_TESObjectREFR_BSScript_IVirtualMachine(SingleArg* self, const void* ev, void* ivm);
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
}
extern ScrapFunc BSCore_CreateThreadScrapFunction_GameScript_SingleObjectRefrHandleArgument(SingleArg* arg);

// src: reasoned name
struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS_2) {
        etMemContextS_2 = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS_2 = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct SingleArg {
    uint8_t* refr;
    void* ivm;

    ~SingleArg() {
        uint8_t* p = refr;
        if (p) {
            RefTarget* rc = reinterpret_cast<RefTarget*>(p + 0x20);
            if ((_InterlockedDecrement(&rc->refCount) & 0x3ff) == 0) {
                rc->DeleteThis();
            }
        }
    }
};

struct CallbackObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr {
    CallbackObj* ptr;
    SmartPtr() : ptr(0) {}
    ~SmartPtr() {
        CallbackObj* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct BasicEventHandler {
    uint8_t pad00[0x1a0];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;
    uint8_t pad_ivm[0x8];
    void* ivm;

    // Dispatches a Papyrus basic event with a single argument functor.
    // src: PC_PDB_2019 0x1414599d0
    uint32_t ProcessEvent(const void* ev, void* source);
};

// src: PC_PDB_2019 0x1414599d0
uint32_t BasicEventHandler::ProcessEvent(const void* ev, void* source) {
    (void)source;
    MemoryContextTracker tracker(0x12);
    Form* obj = static_cast<Form*>(pPlayer_2);
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc filterFunc;
    SingleArg arg;
    ScrapFunc argFunc = BSCore_CreateThreadScrapFunction_GameScript_SingleObjectRefrHandleArgument(GameScript_SingleObjectRefrHandleArgument_ctor_NiPointer_TESObjectREFR_BSScript_IVirtualMachine(&arg, ev, ivm));
    SmartPtr callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnSpeechChallengeAvailableC, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSGameScriptBasicEventHandler_12

// @f4 0x141459cc0
namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSGameScriptBasicEventHandler_14 {
class ScrapHeap;

class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap() throw();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context
extern char sOnPipboyRadioDetectionEventC;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state) throw();
void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t size, uint32_t alignment) throw();

namespace BSScript { class Variable; }

template <class T>
class BSScrapArray;

// STL allocator drawing from the calling thread's scrap heap.
template <class T>
class BSTThreadScrapSTLAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef size_t size_type;

    template <class U>
    struct rebind
    {
        typedef BSTThreadScrapSTLAllocator<U> other;
    };

    BSTThreadScrapSTLAllocator() throw() {}
    template <class U>
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) throw() {}

    pointer allocate(size_type count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return (pointer)ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_Instance_cbuffer.GetThreadScrapHeap(), count * sizeof(T), __alignof(T));
    }
    void deallocate(pointer p, size_type count);
    void destroy(pointer p) { p->~T(); }
    ~BSTThreadScrapSTLAllocator() throw() {}
};

namespace GameScript
{
    template <class T>
    class SingleSimpleArgument
    {
    public:
        SingleSimpleArgument(T value, void* context) : value(value), context(context) {}
        SingleSimpleArgument(const SingleSimpleArgument& other) : value(other.value), context(other.context) {}
        bool operator()(BSScrapArray<BSScript::Variable>& args);

        T value;
        void* context;
    };
}

typedef std::function<bool (BSScrapArray<BSScript::Variable>&)> ScriptArgumentFunction;

class RefCountedResult
{
public:
    virtual ~RefCountedResult() throw();

    volatile long refCount;   // 0x08
};

struct ResultPtr
{
    ResultPtr() throw() : ptr(0) {}
    ~ResultPtr() throw()
    {
        RefCountedResult* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            delete p;
    }

    RefCountedResult* ptr;
};


void GameVM_SendEventToObjectAndRelated(void* vm, void* object, void* eventName, const ScriptArgumentFunction& args,
                   const ScriptArgumentFunction& callback, ResultPtr* result) throw();

class Form
{
public:
    uint8_t GetFormType() const { return formType; }

    char pad00[0x1a];
    uint8_t formType;   // 0x1a
};

struct Event
{
    Form* form;   // 0x00
    bool flag;              // 0x08
};

class HandlePolicy
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void* GetObject(uint8_t type, Form* form) throw();
};

class BasicEventHandler
{
public:
    int GameScript_BasicEventHandler_ProcessEvent_BGSGameScriptBasicEventHandler_6(const Event& event);

    char pad000[0x190];
    void* vm;                           // 0x190
    char pad198[0x1a0 - 0x198];
    HandlePolicy* policy;     // 0x1a0
    char pad1a8[0x1b0 - 0x1a8];
    void* context;                      // 0x1b0
};

// Sets the thread's memory context for the lifetime of the object.
struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }

    uint32_t saved;
};

int BasicEventHandler::GameScript_BasicEventHandler_ProcessEvent_BGSGameScriptBasicEventHandler_6(const Event& event)
{
    ScopedMemoryContext memoryContext(0x12);
    {
        void* object = policy->GetObject(event.form->GetFormType(), event.form);
        ScriptArgumentFunction callback;
        GameScript::SingleSimpleArgument<bool> argument(event.flag, context);
        ScriptArgumentFunction args(argument, BSTThreadScrapSTLAllocator<void>());
        ResultPtr result;
        GameVM_SendEventToObjectAndRelated(vm, object, &sOnPipboyRadioDetectionEventC, args, callback, &result);
    }
    return 0;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSGameScriptBasicEventHandler_14

// @f4 0x141459e50
namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESActivateEvent_BSTEventSource_TESActivateEvent {
struct FuncBase {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct ScrapFunc {
    void* storage[3];
    FuncBase* impl;

    ScrapFunc() : impl(0) {}
    ~ScrapFunc() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase*>(storage));
            impl = 0;
        }
    }
};

struct RefTarget {
    virtual void v0() = 0;
    virtual void DeleteThis() = 0;
    volatile long refCount;
};

struct SingleArg;

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS_2;
    extern void* sOnActivateEventC;
    extern SingleArg* GameScript_SingleObjectRefrHandleArgument_ctor_NiPointer_TESObjectREFR_BSScript_IVirtualMachine(SingleArg* self, const void* ev, void* ivm);
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
}
extern ScrapFunc BSCore_CreateThreadScrapFunction_GameScript_SingleObjectRefrHandleArgument(SingleArg* arg);

// src: reasoned name
struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS_2) {
        etMemContextS_2 = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS_2 = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct SingleArg {
    uint8_t* refr;
    void* ivm;

    ~SingleArg() {
        uint8_t* p = refr;
        if (p) {
            RefTarget* rc = reinterpret_cast<RefTarget*>(p + 0x20);
            if ((_InterlockedDecrement(&rc->refCount) & 0x3ff) == 0) {
                rc->DeleteThis();
            }
        }
    }
};

struct CallbackObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr {
    CallbackObj* ptr;
    SmartPtr() : ptr(0) {}
    ~SmartPtr() {
        CallbackObj* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event {
    Form* form;
    void* arg;
};
struct BasicEventHandler {
    uint8_t pad00[0x180];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;
    uint8_t pad_ivm[0x8];
    void* ivm;

    // Dispatches a Papyrus basic event with a single argument functor.
    // src: PC_PDB_2019 0x141459e50
    uint32_t ProcessEvent(const Event& ev, void* source);
};

// src: PC_PDB_2019 0x141459e50
uint32_t BasicEventHandler::ProcessEvent(const Event& ev, void* source) {
    (void)source;
    MemoryContextTracker tracker(0x12);
    Form* obj = ev.form;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc filterFunc;
    SingleArg arg;
    ScrapFunc argFunc = BSCore_CreateThreadScrapFunction_GameScript_SingleObjectRefrHandleArgument(GameScript_SingleObjectRefrHandleArgument_ctor_NiPointer_TESObjectREFR_BSScript_IVirtualMachine(&arg, &ev.arg, ivm));
    SmartPtr callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnActivateEventC, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESActivateEvent_BSTEventSource_TESActivateEvent

// @f4 0x14145a140
namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESBookReadEvent_BSTEventSource_TESBookReadEvent {
struct TESForm {
  void *methods;
  void *sourceFiles;
  unsigned formFlags;
  unsigned formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
};
struct TESBookReadEvent {
  TESForm *reference;
  unsigned ownerID;
  unsigned short uniqueID;
};
struct HandlePolicy;
struct HandleMethods {
  void (*precedingMethods[7])();
  uint64_t (*getHandle)(const HandlePolicy *, unsigned, const TESForm *);
};
struct HandlePolicy {
  const HandleMethods *methods;
};
struct GameVM;
// Secondary event-sink subobject in GameScript::BasicEventHandler.
struct BookReadEventSink {
  void *eventSinks[46];
  GameVM *gameVM;
  void *fragmentSystem;
  HandlePolicy *handles;
  void *bindPolicy;
  struct VirtualMachine *vm;
};
namespace BSScript {
class Variable;
}
template <class T> class BSScrapArray;
typedef BSScrapArray<BSScript::Variable> Arguments;
namespace BSScript {
class Object;
}
struct ScriptObjectPtr {
  BSScript::Object *ptr;
};
struct FixedString {
  const char *data;
};
extern FixedString sOnReadEventC;
extern bool BSScript_ZeroFunctionArguments(Arguments &);

struct ScrapHeap {
  void *ScrapHeap_Allocate_u_int64_u_int64(size_t, size_t);
  void ScrapHeap_Deallocate(void *);
};
struct MemoryManager {
  void MemoryManager_UpdateInitState(int *);
  ScrapHeap *MemoryManager_GetThreadScrapHeap();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
inline ScrapHeap *currentScrapHeap() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
  return MemoryManager_Instance_cbuffer.MemoryManager_GetThreadScrapHeap();
}
template <class T> class BSTThreadScrapSTLAllocator : public std::allocator<T> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
  BSTThreadScrapSTLAllocator() {}
  template <class U>
  BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U> &) {}
  ~BSTThreadScrapSTLAllocator() {}
  T *allocate(size_t count) {
    return static_cast<T *>(
        currentScrapHeap()->ScrapHeap_Allocate_u_int64_u_int64(count * sizeof(T), __alignof(T)));
  }
  void deallocate(T *ptr, size_t) { currentScrapHeap()->ScrapHeap_Deallocate(ptr); }
};
template <>
class BSTThreadScrapSTLAllocator<void> : public std::allocator<void> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
};
template <class F> class ScrapFunction : public std::function<F> {
public:
  ScrapFunction() throw() {}
  ScrapFunction(F *fn) throw()
      : std::function<F>(std::allocator_arg, BSTThreadScrapSTLAllocator<void>(),
                         fn) {}
};
typedef ScrapFunction<bool(Arguments &)> ArgumentBuilder;
typedef ScrapFunction<bool(const ScriptObjectPtr &)> EventFilter;
struct StackCallback {
  virtual ~StackCallback();
  volatile long references;
};
struct CallbackPtr {
  StackCallback *ptr;
  CallbackPtr() : ptr(0) {}
  ~CallbackPtr() throw() {
    StackCallback *callback = ptr;
    if (callback && !_InterlockedDecrement(&callback->references))
      delete callback;
  }
};
extern void GameVM_SendEventToObjectAndRelated(GameVM *, uint64_t, const FixedString &,
                          const ArgumentBuilder &, const EventFilter &,
                          const CallbackPtr &) throw();
extern void GameVM_SendEventToRelated(GameVM *, uint64_t, const FixedString &,
                          const ArgumentBuilder &, const EventFilter &,
                          const CallbackPtr &) throw();
extern uint64_t GameScript_HandlePolicy_GetHandleForInventoryID(unsigned short, unsigned);
struct VirtualMachineMethods {
  void (*precedingMethods[43])();
  void (*sendEvent)(VirtualMachine *, uint64_t, const FixedString &,
                    const ArgumentBuilder &, const EventFilter &,
                    const CallbackPtr &);
};
struct VirtualMachine {
  VirtualMachineMethods *methods;
};
extern __declspec(thread) unsigned etMemContextS_2;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned category) : previous(etMemContextS_2) {
    etMemContextS_2 = category;
  }
  void restore() const { etMemContextS_2 = previous; }
};
template <class T> class BSTEventSource;
enum BSEventNotifyControl { Continue, Stop };

// src: RTTI GameScript::BasicEventHandler, event string "OnRead".
BSEventNotifyControl GameScript_BasicEventHandler_ProcessEvent_TESBookReadEvent_BSTEventSource_TESBookReadEvent(BookReadEventSink *sink,
                                   const TESBookReadEvent &event,
                                   BSTEventSource<TESBookReadEvent> *) {
  MemoryContext context(18);
  bool hasInstance = event.uniqueID != 0;
  if (hasInstance) {
    uint64_t instanceHandle = GameScript_HandlePolicy_GetHandleForInventoryID(event.uniqueID, event.ownerID);
    EventFilter filter;
    ArgumentBuilder arguments(BSScript_ZeroFunctionArguments);
    sink->vm->methods->sendEvent(sink->vm, instanceHandle, sOnReadEventC,
                                 arguments, filter, CallbackPtr());
  }
  if (event.reference) {
    uint64_t handle = sink->handles->methods->getHandle(
        sink->handles, event.reference->formType, event.reference);
    if (hasInstance) {
      EventFilter filter;
      ArgumentBuilder arguments(BSScript_ZeroFunctionArguments);
      GameVM_SendEventToRelated(sink->gameVM, handle, sOnReadEventC, arguments, filter,
                    CallbackPtr());
    } else {
      EventFilter filter;
      ArgumentBuilder arguments(BSScript_ZeroFunctionArguments);
      GameVM_SendEventToObjectAndRelated(sink->gameVM, handle, sOnReadEventC, arguments, filter,
                    CallbackPtr());
    }
  }
  context.restore();
  return Continue;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESBookReadEvent_BSTEventSource_TESBookReadEvent

// @f4 0x14145a3e0
namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSGameScriptBasicEventHandler_16 {
struct FuncBase {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard {
    ~SmallBufGuard() {}
};

struct ScrapFunc {
    void* storage[3];
    FuncBase* impl;

    ScrapFunc() : impl(0) {}
    ScrapFunc(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard() : SmallBufGuard());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase*>(storage);
    }
    ~ScrapFunc() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS_2;
    extern void* sOnCellDetachEventC;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern void* sOnCellAttachEventC;
    extern uint8_t std_Func_impl_vftable_21;
    extern uint8_t BSScript_ZeroFunctionArguments_address;
    extern void GameScript_HandlePolicy_UpdatePersistence(void* policy);
}

struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS_2) {
        etMemContextS_2 = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS_2 = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr {
    CallbackObj* ptr;
    SmartPtr() : ptr(0) {}
    ~SmartPtr() {
        CallbackObj* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event {
    Form* form;
    uint8_t flag;
};

struct BasicEventHandler {
    uint8_t pad00[0x168];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;

    uint32_t ProcessEvent(const Event& ev, void* source);
};

// Dispatches a cell attach or detach Papyrus event and updates policy on detach.
// src: PC_PDB_2019 0x14145a3e0
uint32_t BasicEventHandler::ProcessEvent(const Event& ev, void* source) {
    (void)source;
    MemoryContextTracker tracker(0x12);
    Form* obj = ev.form;
    if (obj) {
        uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
        {
            const void* evName = ev.flag ? &sOnCellAttachEventC : &sOnCellDetachEventC;
            ScrapFunc filterFunc;
            ScrapFunc argFunc(&std_Func_impl_vftable_21, &BSScript_ZeroFunctionArguments_address);
            SmartPtr callback;
            GameVM_SendEventToObjectAndRelated(vm, handle, evName, &argFunc, &filterFunc, &callback);
        }
        if (!ev.flag) {
            GameScript_HandlePolicy_UpdatePersistence(handlePolicy);
        }
    }
    return 0;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSGameScriptBasicEventHandler_16

// @f4 0x14145a910
namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSGameScriptBasicEventHandler_19 {
struct FuncBase {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard {
    ~SmallBufGuard() {}
};

struct ScrapFunc {
    void* storage[3];
    FuncBase* impl;

    ScrapFunc() : impl(0) {}
    ScrapFunc(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard() : SmallBufGuard());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase*>(storage);
    }
    ~ScrapFunc() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS_2;
    extern void* sOnCommandModeEnterEventC;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t std_Func_impl_vftable_21;
    extern uint8_t BSScript_ZeroFunctionArguments_address;
}

struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS_2) {
        etMemContextS_2 = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS_2 = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr {
    CallbackObj* ptr;
    SmartPtr() : ptr(0) {}
    ~SmartPtr() {
        CallbackObj* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event {
    Form* form;
};

struct BasicEventHandler {
    uint8_t pad00[0x148];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;

    uint32_t ProcessEvent(const Event& ev, void* source);
};

// Dispatches a Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x14145a910
uint32_t BasicEventHandler::ProcessEvent(const Event& ev, void* source) {
    (void)source;
    MemoryContextTracker tracker(0x12);
    Form* obj = ev.form;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc filterFunc;
    ScrapFunc argFunc(&std_Func_impl_vftable_21, &BSScript_ZeroFunctionArguments_address);
    SmartPtr callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnCommandModeEnterEventC, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSGameScriptBasicEventHandler_19

// @f4 0x14145aa40
namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSGameScriptBasicEventHandler_20 {
struct FuncBase {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard {
    ~SmallBufGuard() {}
};

struct ScrapFunc {
    void* storage[3];
    FuncBase* impl;

    ScrapFunc() : impl(0) {}
    ScrapFunc(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard() : SmallBufGuard());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase*>(storage);
    }
    ~ScrapFunc() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS_2;
    extern void* sOnCommandModeExitEventC;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t std_Func_impl_vftable_21;
    extern uint8_t BSScript_ZeroFunctionArguments_address;
}

struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS_2) {
        etMemContextS_2 = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS_2 = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr {
    CallbackObj* ptr;
    SmartPtr() : ptr(0) {}
    ~SmartPtr() {
        CallbackObj* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event {
    Form* form;
};

struct BasicEventHandler {
    uint8_t pad00[0x140];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;

    uint32_t ProcessEvent(const Event& ev, void* source);
};

// Dispatches a Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x14145aa40
uint32_t BasicEventHandler::ProcessEvent(const Event& ev, void* source) {
    (void)source;
    MemoryContextTracker tracker(0x12);
    Form* obj = ev.form;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc filterFunc;
    ScrapFunc argFunc(&std_Func_impl_vftable_21, &BSScript_ZeroFunctionArguments_address);
    SmartPtr callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnCommandModeExitEventC, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSGameScriptBasicEventHandler_20

// @f4 0x14145b020
namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESDeferredKillEvent_BSTEventSource_TESDeferredKillEvent {
struct FuncBase {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct ScrapFunc {
    void* storage[3];
    FuncBase* impl;

    ScrapFunc() : impl(0) {}
    ~ScrapFunc() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase*>(storage));
            impl = 0;
        }
    }
};

struct RefTarget {
    virtual void v0() = 0;
    virtual void DeleteThis() = 0;
    volatile long refCount;
};

struct SingleArg;

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS_2;
    extern void* sOnDeferredKill;
    extern SingleArg* GameScript_SingleActorArgument_ctor_NiPointer_TESObjectREFR_BSScript_IVirtualMachine(SingleArg* self, const void* ev, void* ivm);
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
}
extern ScrapFunc BSCore_CreateThreadScrapFunction_GameScript_SingleActorArgument(SingleArg* arg);

// src: reasoned name
struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS_2) {
        etMemContextS_2 = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS_2 = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct SingleArg {
    uint8_t* refr;
    void* ivm;

    ~SingleArg() {
        uint8_t* p = refr;
        if (p) {
            RefTarget* rc = reinterpret_cast<RefTarget*>(p + 0x20);
            if ((_InterlockedDecrement(&rc->refCount) & 0x3ff) == 0) {
                rc->DeleteThis();
            }
        }
    }
};

struct CallbackObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr {
    CallbackObj* ptr;
    SmartPtr() : ptr(0) {}
    ~SmartPtr() {
        CallbackObj* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event {
    Form* form;
    void* arg;
};
struct BasicEventHandler {
    uint8_t pad00[0x128];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;
    uint8_t pad_ivm[0x8];
    void* ivm;

    // Dispatches a Papyrus basic event with a single argument functor.
    // src: PC_PDB_2019 0x14145b020
    uint32_t ProcessEvent(const Event& ev, void* source);
};

// src: PC_PDB_2019 0x14145b020
uint32_t BasicEventHandler::ProcessEvent(const Event& ev, void* source) {
    (void)source;
    MemoryContextTracker tracker(0x12);
    Form* obj = ev.form;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc filterFunc;
    SingleArg arg;
    ScrapFunc argFunc = BSCore_CreateThreadScrapFunction_GameScript_SingleActorArgument(GameScript_SingleActorArgument_ctor_NiPointer_TESObjectREFR_BSScript_IVirtualMachine(&arg, &ev.arg, ivm));
    SmartPtr callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnDeferredKill, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESDeferredKillEvent_BSTEventSource_TESDeferredKillEvent

// @f4 0x14145b310
namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESEnterBleedoutEvent_BSTEventSource_TESEnterBleedoutEvent {
struct FuncBase {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard {
    ~SmallBufGuard() {}
};

struct ScrapFunc {
    void* storage[3];
    FuncBase* impl;

    ScrapFunc() : impl(0) {}
    ScrapFunc(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard() : SmallBufGuard());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase*>(storage);
    }
    ~ScrapFunc() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS_2;
    extern void* sOnEnterBleedoutEventC;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t std_Func_impl_vftable_21;
    extern uint8_t BSScript_ZeroFunctionArguments;
}

struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS_2) {
        etMemContextS_2 = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS_2 = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr {
    CallbackObj* ptr;
    SmartPtr() : ptr(0) {}
    ~SmartPtr() {
        CallbackObj* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event {
    Form* form;
};

struct BasicEventHandler {
    uint8_t pad00[0x118];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;

    uint32_t ProcessEvent(const Event& ev, void* source);
};

// Dispatches a Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x14145b310
uint32_t BasicEventHandler::ProcessEvent(const Event& ev, void* source) {
    (void)source;
    MemoryContextTracker tracker(0x12);
    Form* obj = ev.form;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc filterFunc;
    ScrapFunc argFunc(&std_Func_impl_vftable_21, &BSScript_ZeroFunctionArguments);
    SmartPtr callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnEnterBleedoutEventC, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESEnterBleedoutEvent_BSTEventSource_TESEnterBleedoutEvent

// @f4 0x14145b440
namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESEnterSneakingEvent_BSTEventSource_TESEnterSneakingEvent {
struct FuncBase {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard {
    ~SmallBufGuard() {}
};

struct ScrapFunc {
    void* storage[3];
    FuncBase* impl;

    ScrapFunc() : impl(0) {}
    ScrapFunc(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard() : SmallBufGuard());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase*>(storage);
    }
    ~ScrapFunc() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS_2;
    extern void* sOnEnterSneakingEventC;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t std_Func_impl_vftable_21;
    extern uint8_t BSScript_ZeroFunctionArguments;
}

struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS_2) {
        etMemContextS_2 = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS_2 = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr {
    CallbackObj* ptr;
    SmartPtr() : ptr(0) {}
    ~SmartPtr() {
        CallbackObj* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event {
    Form* form;
};

struct BasicEventHandler {
    uint8_t pad00[0x110];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;

    uint32_t ProcessEvent(const Event& ev, void* source);
};

// Dispatches a Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x14145b440
uint32_t BasicEventHandler::ProcessEvent(const Event& ev, void* source) {
    (void)source;
    MemoryContextTracker tracker(0x12);
    Form* obj = ev.form;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc filterFunc;
    ScrapFunc argFunc(&std_Func_impl_vftable_21, &BSScript_ZeroFunctionArguments);
    SmartPtr callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnEnterSneakingEventC, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESEnterSneakingEvent_BSTEventSource_TESEnterSneakingEvent

// @f4 0x14145b570
namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSGameScriptBasicEventHandler_23 {
struct FuncBase {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard {
    ~SmallBufGuard() {}
};

struct ScrapFunc {
    void* storage[3];
    FuncBase* impl;

    ScrapFunc() : impl(0) {}
    ScrapFunc(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard() : SmallBufGuard());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase*>(storage);
    }
    ~ScrapFunc() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS_2;
    extern void* sOnEscortWaitStartEventC;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t std_Func_impl_vftable_21;
    extern uint8_t BSScript_ZeroFunctionArguments;
}

struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS_2) {
        etMemContextS_2 = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS_2 = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr {
    CallbackObj* ptr;
    SmartPtr() : ptr(0) {}
    ~SmartPtr() {
        CallbackObj* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event {
    Form* form;
};

struct BasicEventHandler {
    uint8_t pad00[0x108];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;

    uint32_t ProcessEvent(const Event& ev, void* source);
};

// Dispatches a Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x14145b570
uint32_t BasicEventHandler::ProcessEvent(const Event& ev, void* source) {
    (void)source;
    MemoryContextTracker tracker(0x12);
    Form* obj = ev.form;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc filterFunc;
    ScrapFunc argFunc(&std_Func_impl_vftable_21, &BSScript_ZeroFunctionArguments);
    SmartPtr callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnEscortWaitStartEventC, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSGameScriptBasicEventHandler_23

// @f4 0x14145b6a0
namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESEscortWaitStopEvent_BSTEventSource_TESEscortWaitStopEvent {
struct FuncBase {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard {
    ~SmallBufGuard() {}
};

struct ScrapFunc {
    void* storage[3];
    FuncBase* impl;

    ScrapFunc() : impl(0) {}
    ScrapFunc(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard() : SmallBufGuard());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase*>(storage);
    }
    ~ScrapFunc() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS_2;
    extern void* sOnEscortWaitStopEventC;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t std_Func_impl_vftable_21;
    extern uint8_t BSScript_ZeroFunctionArguments;
}

struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS_2) {
        etMemContextS_2 = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS_2 = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr {
    CallbackObj* ptr;
    SmartPtr() : ptr(0) {}
    ~SmartPtr() {
        CallbackObj* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event {
    Form* form;
};

struct BasicEventHandler {
    uint8_t pad00[0x100];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;

    uint32_t ProcessEvent(const Event& ev, void* source);
};

// Dispatches a Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x14145b6a0
uint32_t BasicEventHandler::ProcessEvent(const Event& ev, void* source) {
    (void)source;
    MemoryContextTracker tracker(0x12);
    Form* obj = ev.form;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc filterFunc;
    ScrapFunc argFunc(&std_Func_impl_vftable_21, &BSScript_ZeroFunctionArguments);
    SmartPtr callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnEscortWaitStopEventC, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESEscortWaitStopEvent_BSTEventSource_TESEscortWaitStopEvent

// @f4 0x14145b7d0
namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESExitFurnitureEvent_BSTEventSource_TESExitFurnitureEvent {
struct FuncBase {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct ScrapFunc {
    void* storage[3];
    FuncBase* impl;

    ScrapFunc() : impl(0) {}
    ~ScrapFunc() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase*>(storage));
            impl = 0;
        }
    }
};

struct RefTarget {
    virtual void v0() = 0;
    virtual void DeleteThis() = 0;
    volatile long refCount;
};

struct SingleArg;

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS_2;
    extern void* sOnExitFurnitureEventC;
    extern SingleArg* GameScript_SingleObjectRefrHandleArgument_ctor_NiPointer_TESObjectREFR_BSScript_IVirtualMachine(SingleArg* self, const void* ev, void* ivm);
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
}
extern ScrapFunc BSCore_CreateThreadScrapFunction_GameScript_SingleObjectRefrHandleArgument(SingleArg* arg);

// src: reasoned name
struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS_2) {
        etMemContextS_2 = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS_2 = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct SingleArg {
    uint8_t* refr;
    void* ivm;

    ~SingleArg() {
        uint8_t* p = refr;
        if (p) {
            RefTarget* rc = reinterpret_cast<RefTarget*>(p + 0x20);
            if ((_InterlockedDecrement(&rc->refCount) & 0x3ff) == 0) {
                rc->DeleteThis();
            }
        }
    }
};

struct CallbackObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr {
    CallbackObj* ptr;
    SmartPtr() : ptr(0) {}
    ~SmartPtr() {
        CallbackObj* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event {
    Form* form;
    void* arg;
};
struct BasicEventHandler {
    uint8_t pad00[0xf8];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;
    uint8_t pad_ivm[0x8];
    void* ivm;

    // Dispatches a Papyrus basic event with a single argument functor.
    // src: PC_PDB_2019 0x14145b7d0
    uint32_t ProcessEvent(const Event& ev, void* source);
};

// src: PC_PDB_2019 0x14145b7d0
uint32_t BasicEventHandler::ProcessEvent(const Event& ev, void* source) {
    (void)source;
    MemoryContextTracker tracker(0x12);
    Form* obj = ev.form;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc filterFunc;
    SingleArg arg;
    ScrapFunc argFunc = BSCore_CreateThreadScrapFunction_GameScript_SingleObjectRefrHandleArgument(GameScript_SingleObjectRefrHandleArgument_ctor_NiPointer_TESObjectREFR_BSScript_IVirtualMachine(&arg, &ev.arg, ivm));
    SmartPtr callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnExitFurnitureEventC, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESExitFurnitureEvent_BSTEventSource_TESExitFurnitureEvent

// @f4 0x14145b940
namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESFurnitureEvent_BSTEventSource_TESFurnitureEvent {
struct FuncBase {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct ScrapFunc {
    void* storage[3];
    FuncBase* impl;

    ScrapFunc() : impl(0) {}
    ~ScrapFunc() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase*>(storage));
            impl = 0;
        }
    }
};

struct RefTarget {
    virtual void v0() = 0;
    virtual void DeleteThis() = 0;
    volatile long refCount;
};

struct SingleArg;

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS_2;
    extern uint64_t sOnSitEventC;
    extern uint64_t sOnGetUpEventC;
    extern void GameScript_HandlePolicy_UpdatePersistence(void* policy);
    extern SingleArg* GameScript_SingleObjectRefrHandleArgument_ctor_NiPointer_TESObjectREFR_BSScript_IVirtualMachine(SingleArg* self, const void* ev, void* ivm);
    extern void GameVM_SendEventToObjectAndRelated(void* vm, uint64_t handle, const void* evName, const void* argFunc, const void* filterFunc, const void* callback);
}
extern ScrapFunc BSCore_CreateThreadScrapFunction_GameScript_SingleObjectRefrHandleArgument(SingleArg* arg);

struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS_2) {
        etMemContextS_2 = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS_2 = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct SingleArg {
    uint8_t* refr;
    void* ivm;

    ~SingleArg() {
        uint8_t* p = refr;
        if (p) {
            RefTarget* rc = reinterpret_cast<RefTarget*>(p + 0x20);
            if ((_InterlockedDecrement(&rc->refCount) & 0x3ff) == 0) {
                rc->DeleteThis();
            }
        }
    }
};

struct CallbackObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr {
    CallbackObj* ptr;
    SmartPtr() : ptr(0) {}
    ~SmartPtr() {
        CallbackObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct Form {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event {
    Form* form;
    void* arg;
    uint32_t evType;
};

struct BasicEventHandler {
    uint8_t pad00[0xf0];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;
    uint8_t pad_ivm[0x8];
    void* ivm;

    uint32_t ProcessEvent(const Event& ev, void* source);
};

// Dispatches a Papyrus basic event with a single object handle argument.
// src: reasoned name
uint32_t BasicEventHandler::ProcessEvent(const Event& ev, void* source) {
    (void)source;
    MemoryContextTracker tracker(0x12);
    {
        Form* obj = ev.form;
        uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
        ScrapFunc filterFunc;
        SingleArg arg;
        ScrapFunc argFunc = BSCore_CreateThreadScrapFunction_GameScript_SingleObjectRefrHandleArgument(GameScript_SingleObjectRefrHandleArgument_ctor_NiPointer_TESObjectREFR_BSScript_IVirtualMachine(&arg, &ev.arg, ivm));
        SmartPtr callback;
        const uint64_t* evName = (ev.evType == 0) ? &sOnSitEventC : &sOnGetUpEventC;
        GameVM_SendEventToObjectAndRelated(vm, handle, evName, &argFunc, &filterFunc, &callback);
    }
    if (ev.evType == 1) {
        GameScript_HandlePolicy_UpdatePersistence(handlePolicy);
    }
    return 0;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESFurnitureEvent_BSTEventSource_TESFurnitureEvent

// @f4 0x14145bad0
namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESGrabReleaseEvent_BSTEventSource_TESGrabReleaseEvent {
struct FuncBase {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard {
    ~SmallBufGuard() {}
};

struct ScrapFunc {
    void* storage[3];
    FuncBase* impl;

    ScrapFunc() : impl(0) {}
    ScrapFunc(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard() : SmallBufGuard());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase*>(storage);
    }
    ~ScrapFunc() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS_2;
    extern void* sOnReleaseEventC;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern void* sOnGrabEventC;
    extern uint8_t std_Func_impl_vftable_21;
    extern uint8_t BSScript_ZeroFunctionArguments;
}

struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS_2) {
        etMemContextS_2 = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS_2 = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr {
    CallbackObj* ptr;
    SmartPtr() : ptr(0) {}
    ~SmartPtr() {
        CallbackObj* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event {
    Form* form;
    uint8_t flag;
};

struct BasicEventHandler {
    uint8_t pad00[0xe8];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;

    uint32_t ProcessEvent(const Event& ev, void* source);
};

// Dispatches a conditional Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x14145bad0
uint32_t BasicEventHandler::ProcessEvent(const Event& ev, void* source) {
    (void)source;
    MemoryContextTracker tracker(0x12);
    Form* obj = ev.form;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    const void* evName = ev.flag ? &sOnGrabEventC : &sOnReleaseEventC;
    ScrapFunc filterFunc;
    ScrapFunc argFunc(&std_Func_impl_vftable_21, &BSScript_ZeroFunctionArguments);
    SmartPtr callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, evName, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESGrabReleaseEvent_BSTEventSource_TESGrabReleaseEvent

// @f4 0x14145bda0
namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESLimbCrippleEvent_BSTEventSource_TESLimbCrippleEvent {
typedef unsigned __int64 VMHandle;
enum BSEventNotifyControl { kContinue, kStop };
template <class E> class BSTEventSource;
template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const E &, BSTEventSource<E> *);
};
class BSFixedString;
class GameVM;
class TESForm {
public:
  char formData[0x1a];
  unsigned char formType;
};
struct TESLimbCrippleEvent {
  TESForm *pActor;
  void *pLimbValue;
  unsigned char eLimb;
  bool bCrippled;
};

struct HandlePolicy {
  void **methods;
  VMHandle GetHandle(unsigned type, const TESForm *form) {
    typedef VMHandle (*Get)(HandlePolicy *, unsigned, const TESForm *);
    return reinterpret_cast<Get>(methods[7])(this, type, form);
  }
};

extern __declspec(thread) unsigned etMemContextS_2;
struct ScriptContext {
  unsigned previous;
  ScriptContext() : previous(etMemContextS_2) { etMemContextS_2 = 18; }
  ~ScriptContext() { etMemContextS_2 = previous; }
};

class ScrapHeap;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void *, int *);
extern ScrapHeap *MemoryManager_GetThreadScrapHeap(void *);
extern void *ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap *, size_t, size_t);

struct FunctionMethods;
struct FunctionBody {
  FunctionMethods *methods;
};
struct FunctionMethods {
  void *callMethods[4];
  void (*Delete)(FunctionBody *, bool);
};
extern FunctionMethods std_Func_impl_vftable_148;

template <class T> class BSTThreadScrapSTLAllocator : public std::allocator<T> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
  BSTThreadScrapSTLAllocator() {}
  template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U> &) {}
  ~BSTThreadScrapSTLAllocator() {}
  T *allocate(size_t n) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return static_cast<T *>(ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), n * sizeof(T), 8));
  }
  void deallocate(T *, size_t);
};
template <> class BSTThreadScrapSTLAllocator<void> : public std::allocator<void> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
  BSTThreadScrapSTLAllocator() {}
  template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U> &) {}
  ~BSTThreadScrapSTLAllocator() {}
};

namespace GameScript {
class BasicEventHandler;
}
struct CrippleCaptures {
  const TESLimbCrippleEvent *pEvt;
  GameScript::BasicEventHandler *pHandler;
};
static inline FunctionMethods *tableOf(const CrippleCaptures &) { return &std_Func_impl_vftable_148; }

template <class F> struct BoundFunction {
  union {
    void *storage[3];
    char bytes[24];
    long double alignment;
  } space;
  FunctionBody *impl;
  BoundFunction() : impl(0) {}
  void set(FunctionBody *v) { impl = v; }
  template <class Fn, class Alloc> struct Implementation {
    FunctionMethods *methods;
    struct Callable {
      Fn value;
      Callable(Fn &f) : value(f) {}
    } closure;
    Alloc allocator;
    Implementation(Fn &fn, const Alloc &alloc) : methods(tableOf(fn)), closure(fn), allocator(alloc) {}
    Implementation(Fn &fn) : methods(tableOf(fn)), closure(fn) {}
  };
  template <class Fn, class A> void reset(Fn &fn, A alloc) {
    typedef Implementation<Fn, A> Stored;
    Stored *p;
    if (sizeof(Stored) <= sizeof(space))
      p = ::new (&space) Stored(fn);
    else {
      typename A::template rebind<Stored>::other rebound(alloc);
      void *mem = rebound.allocate(1);
      p = ::new (mem) Stored(fn, rebound);
    }
    set(reinterpret_cast<FunctionBody *>(p));
  }
  template <class Fn, class A> BoundFunction(std::allocator_arg_t, const A &alloc, Fn fn) { reset(fn, alloc); }
  ~BoundFunction() {
    if (impl) {
      impl->methods->Delete(impl, static_cast<void *>(impl) != &space);
      impl = 0;
    }
  }
};
template <class F> struct BSTThreadScrapFunction {
  BoundFunction<F> Functor;
  BSTThreadScrapFunction() {}
  template <class Fn>
  BSTThreadScrapFunction(const Fn &fn) : Functor(std::allocator_arg, BSTThreadScrapSTLAllocator<void>(), fn) {}
};
namespace BSScript {
class Object;
class Variable;
class IStackCallbackFunctor {
public:
  virtual ~IStackCallbackFunctor();
  long refs;
};
}  // namespace BSScript
template <class T> class BSScrapArray;
template <class T> class BSTSmartPointer;
typedef BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable> &)> Arguments;
typedef BSTThreadScrapFunction<bool(const BSTSmartPointer<BSScript::Object> &)> Filter;
struct Callback {
  BSScript::IStackCallbackFunctor *ptr;
  Callback() : ptr(0) {}
  ~Callback() {
    BSScript::IStackCallbackFunctor *held = ptr;
    if (held && !_InterlockedDecrement(&held->refs))
      delete held;
  }
};
extern void GameVM_SendEventToObjectAndRelated(const GameVM *, VMHandle, const BSFixedString &, const Arguments &, const Filter &,
                          const Callback &);
extern BSFixedString sOnPartialCrippleEventC, sOnCrippleEventC;

struct PriorEventSinks {
  virtual ~PriorEventSinks();
  char sinks[0x118];
};
struct LaterEventSinks {
  virtual ~LaterEventSinks();
  char sinks[0xc0];
};
namespace GameScript {
class BasicEventHandler : public PriorEventSinks,
                          public BSTEventSink<TESLimbCrippleEvent>,
                          public LaterEventSinks {
  char singleton;
  GameVM &rGameVM;
  void *rFragmentSystem;
  HandlePolicy &rHandlePolicy;
  void *rObjectBindPolicy;
  void *pVM;

public:
  virtual BSEventNotifyControl ProcessEvent(const TESLimbCrippleEvent &arEvt,
                                            BSTEventSource<TESLimbCrippleEvent> *);
};

// src: PC_PDB_2019 0x14145bda0
BSEventNotifyControl BasicEventHandler::ProcessEvent(const TESLimbCrippleEvent &arEvt,
                                                     BSTEventSource<TESLimbCrippleEvent> *) {
  ScriptContext context;
  VMHandle handle = rHandlePolicy.GetHandle(arEvt.pActor->formType, arEvt.pActor);
  {
    Filter filter;
    CrippleCaptures captures = {&arEvt, this};
    Arguments args(captures);
    GameVM_SendEventToObjectAndRelated(&rGameVM, handle, arEvt.bCrippled ? sOnPartialCrippleEventC : sOnCrippleEventC, args, filter, Callback());
  }
  return kContinue;
}
}  // namespace GameScript
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESLimbCrippleEvent_BSTEventSource_TESLimbCrippleEvent

// @f4 0x14145bf30
namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESLoadGameEvent_BSTEventSource_TESLoadGameEvent {
struct FuncBase {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard {
    ~SmallBufGuard() {}
};

struct ScrapFunc {
    void* storage[3];
    FuncBase* impl;

    ScrapFunc() : impl(0) {}
    ScrapFunc(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard() : SmallBufGuard());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase*>(storage);
    }
    ~ScrapFunc() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS_2;
    extern void* sOnPlayerLoadGameEventC;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t std_Func_impl_vftable_21;
    extern uint8_t BSScript_ZeroFunctionArguments;
    extern void* pPlayer_2;
}

struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS_2) {
        etMemContextS_2 = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS_2 = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr {
    CallbackObj* ptr;
    SmartPtr() : ptr(0) {}
    ~SmartPtr() {
        CallbackObj* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event {
    Form* form;
};

struct BasicEventHandler {
    uint8_t pad00[0xd0];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;

    uint32_t ProcessEvent(const Event& ev, void* source);
};

// Dispatches a player Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x14145bf30
uint32_t BasicEventHandler::ProcessEvent(const Event& ev, void* source) {
    (void)source;
    (void)ev;
    MemoryContextTracker tracker(0x12);
    Form* obj = static_cast<Form*>(pPlayer_2);
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc filterFunc;
    ScrapFunc argFunc(&std_Func_impl_vftable_21, &BSScript_ZeroFunctionArguments);
    SmartPtr callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnPlayerLoadGameEventC, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESLoadGameEvent_BSTEventSource_TESLoadGameEvent

// @f4 0x14145c070
namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSGameScriptBasicEventHandler_24 {
struct FuncBase {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard {
    ~SmallBufGuard() {}
};

struct ScrapFunc {
    void* storage[3];
    FuncBase* impl;

    ScrapFunc() : impl(0) {}
    ScrapFunc(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard() : SmallBufGuard());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase*>(storage);
    }
    ~ScrapFunc() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS_2;
    extern void* sOnLocationClearedEventC;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t std_Func_impl_vftable_21;
    extern uint8_t BSScript_ZeroFunctionArguments;
}

struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS_2) {
        etMemContextS_2 = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS_2 = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr {
    CallbackObj* ptr;
    SmartPtr() : ptr(0) {}
    ~SmartPtr() {
        CallbackObj* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form {
    uint8_t pad00[0x1a];
    uint8_t formType;
    uint8_t pad1b[0x119];
    uint8_t cleared;
};

struct Event {
    Form* form;
};

struct BasicEventHandler {
    uint8_t pad00[0xc8];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;

    uint32_t ProcessEvent(const Event& ev, void* source);
};

// Dispatches a location cleared Papyrus event when the location flag is set.
// src: PC_PDB_2019 0x14145c070
uint32_t BasicEventHandler::ProcessEvent(const Event& ev, void* source) {
    (void)source;
    if (ev.form->cleared != 0) {
        MemoryContextTracker tracker(0x12);
        Form* obj = ev.form;
        uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
        ScrapFunc filterFunc;
        ScrapFunc argFunc(&std_Func_impl_vftable_21, &BSScript_ZeroFunctionArguments);
        SmartPtr callback;
        GameVM_SendEventToObjectAndRelated(vm, handle, &sOnLocationClearedEventC, &argFunc, &filterFunc, &callback);
    }
    return 0;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSGameScriptBasicEventHandler_24

// @f4 0x14145c1c0
namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESLockChangedEvent_BSTEventSource_TESLockChangedEvent {
struct FuncBase {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard {
    ~SmallBufGuard() {}
};

struct ScrapFunc {
    void* storage[3];
    FuncBase* impl;

    ScrapFunc() : impl(0) {}
    ScrapFunc(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard() : SmallBufGuard());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase*>(storage);
    }
    ~ScrapFunc() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS_2;
    extern void* sOnLockStateChangedEventC;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t std_Func_impl_vftable_21;
    extern uint8_t BSScript_ZeroFunctionArguments;
}

struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS_2) {
        etMemContextS_2 = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS_2 = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr {
    CallbackObj* ptr;
    SmartPtr() : ptr(0) {}
    ~SmartPtr() {
        CallbackObj* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event {
    Form* form;
};

struct BasicEventHandler {
    uint8_t pad00[0xc0];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;

    uint32_t ProcessEvent(const Event& ev, void* source);
};

// Dispatches a Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x14145c1c0
uint32_t BasicEventHandler::ProcessEvent(const Event& ev, void* source) {
    (void)source;
    MemoryContextTracker tracker(0x12);
    Form* obj = ev.form;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc filterFunc;
    ScrapFunc argFunc(&std_Func_impl_vftable_21, &BSScript_ZeroFunctionArguments);
    SmartPtr callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnLockStateChangedEventC, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESLockChangedEvent_BSTEventSource_TESLockChangedEvent

// @f4 0x14145c750
namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSGameScriptBasicEventHandler_26 {
struct FuncBase {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard {
    ~SmallBufGuard() {}
};

struct ScrapFunc {
    void* storage[3];
    FuncBase* impl;

    ScrapFunc() : impl(0) {}
    ScrapFunc(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard() : SmallBufGuard());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase*>(storage);
    }
    ~ScrapFunc() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS_2;
    extern void* sOnPlayerDialogueTargetEventC;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t std_Func_impl_vftable_21;
    extern uint8_t BSScript_ZeroFunctionArguments;
}

struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS_2) {
        etMemContextS_2 = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS_2 = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr {
    CallbackObj* ptr;
    SmartPtr() : ptr(0) {}
    ~SmartPtr() {
        CallbackObj* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event {
    Form* form;
};

struct BasicEventHandler {
    uint8_t pad00[0xa8];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;

    uint32_t ProcessEvent(const Event& ev, void* source);
};

// Dispatches a Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x14145c750
uint32_t BasicEventHandler::ProcessEvent(const Event& ev, void* source) {
    (void)source;
    MemoryContextTracker tracker(0x12);
    Form* obj = ev.form;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc filterFunc;
    ScrapFunc argFunc(&std_Func_impl_vftable_21, &BSScript_ZeroFunctionArguments);
    SmartPtr callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnPlayerDialogueTargetEventC, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSGameScriptBasicEventHandler_26

// @f4 0x14145c880
namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESOpenCloseEvent_BSTEventSource_TESOpenCloseEvent {
struct FuncBase {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct ScrapFunc {
    void* storage[3];
    FuncBase* impl;

    ScrapFunc() : impl(0) {}
    ~ScrapFunc() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase*>(storage));
            impl = 0;
        }
    }
};

struct RefTarget {
    virtual void v0() = 0;
    virtual void DeleteThis() = 0;
    volatile long refCount;
};

struct SingleArg;

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS_2;
    extern uint64_t sOnOpenEventC;
    extern uint64_t sOnCloseEventC;
    extern SingleArg* GameScript_SingleObjectRefrHandleArgument_ctor_NiPointer_TESObjectREFR_BSScript_IVirtualMachine(SingleArg* self, const void* ev, void* ivm);
    extern void GameVM_SendEventToObjectAndRelated(void* vm, uint64_t handle, const void* evName, const void* argFunc, const void* filterFunc, const void* callback);
}
extern ScrapFunc BSCore_CreateThreadScrapFunction_GameScript_SingleObjectRefrHandleArgument(SingleArg* arg);

struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS_2) {
        etMemContextS_2 = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS_2 = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct SingleArg {
    uint8_t* refr;
    void* ivm;

    ~SingleArg() {
        uint8_t* p = refr;
        if (p) {
            RefTarget* rc = reinterpret_cast<RefTarget*>(p + 0x20);
            if ((_InterlockedDecrement(&rc->refCount) & 0x3ff) == 0) {
                rc->DeleteThis();
            }
        }
    }
};

struct CallbackObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr {
    CallbackObj* ptr;
    SmartPtr() : ptr(0) {}
    ~SmartPtr() {
        CallbackObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct Form {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event {
    Form* form;
    void* arg;
    uint8_t bFlag;
};

struct BasicEventHandler {
    uint8_t pad00[0xa0];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;
    uint8_t pad_ivm[0x8];
    void* ivm;

    uint32_t ProcessEvent(const Event& ev, void* source);
};

// Dispatches a Papyrus basic event with a single object handle argument.
// src: reasoned name
uint32_t BasicEventHandler::ProcessEvent(const Event& ev, void* source) {
    (void)source;
    MemoryContextTracker tracker(0x12);
    Form* obj = ev.form;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc filterFunc;
    SingleArg arg;
    ScrapFunc argFunc = BSCore_CreateThreadScrapFunction_GameScript_SingleObjectRefrHandleArgument(GameScript_SingleObjectRefrHandleArgument_ctor_NiPointer_TESObjectREFR_BSScript_IVirtualMachine(&arg, &ev.arg, ivm));
    SmartPtr callback;
    const uint64_t* evName = ev.bFlag ? &sOnOpenEventC : &sOnCloseEventC;
    GameVM_SendEventToObjectAndRelated(vm, handle, evName, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESOpenCloseEvent_BSTEventSource_TESOpenCloseEvent

// @f4 0x14145ca00
namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSGameScriptBasicEventHandler_27 {
struct FuncBase {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard {
    ~SmallBufGuard() {}
};

struct ScrapFunc {
    void* storage[3];
    FuncBase* impl;

    ScrapFunc() : impl(0) {}
    ScrapFunc(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard() : SmallBufGuard());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase*>(storage);
    }
    ~ScrapFunc() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS_2;
    extern void* PickPocketFailedEventC;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t std_Func_impl_vftable_21;
    extern uint8_t BSScript_ZeroFunctionArguments;
}

struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS_2) {
        etMemContextS_2 = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS_2 = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr {
    CallbackObj* ptr;
    SmartPtr() : ptr(0) {}
    ~SmartPtr() {
        CallbackObj* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event {
    Form* form;
};

struct BasicEventHandler {
    uint8_t pad00[0x98];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;

    uint32_t ProcessEvent(const Event& ev, void* source);
};

// Dispatches a Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x14145ca00
uint32_t BasicEventHandler::ProcessEvent(const Event& ev, void* source) {
    (void)source;
    MemoryContextTracker tracker(0x12);
    Form* obj = ev.form;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc filterFunc;
    ScrapFunc argFunc(&std_Func_impl_vftable_21, &BSScript_ZeroFunctionArguments);
    SmartPtr callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &PickPocketFailedEventC, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSGameScriptBasicEventHandler_27

// @f4 0x14145ce60
namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESResetEvent_BSTEventSource_TESResetEvent {
struct FuncBase {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard {
    ~SmallBufGuard() {}
};

struct ScrapFunc {
    void* storage[3];
    FuncBase* impl;

    ScrapFunc() : impl(0) {}
    ScrapFunc(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard() : SmallBufGuard());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase*>(storage);
    }
    ~ScrapFunc() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS_2;
    extern void* sOnResetEventC;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t std_Func_impl_vftable_21;
    extern uint8_t BSScript_ZeroFunctionArguments;
}

struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS_2) {
        etMemContextS_2 = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS_2 = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr {
    CallbackObj* ptr;
    SmartPtr() : ptr(0) {}
    ~SmartPtr() {
        CallbackObj* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct IVM {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual void v7() = 0;
    virtual void v8() = 0;
    virtual void v9() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void v13() = 0;
    virtual void v14() = 0;
    virtual void v15() = 0;
    virtual void v16() = 0;
    virtual void v17() = 0;
    virtual void v18() = 0;
    virtual void v19() = 0;
    virtual void v20() = 0;
    virtual void v21() = 0;
    virtual void v22() = 0;
    virtual void v23() = 0;
    virtual void v24() = 0;
    virtual void v25() = 0;
    virtual void v26() = 0;
    virtual void v27() = 0;
    virtual void v28() = 0;
    virtual void v29() = 0;
    virtual void v30() = 0;
    virtual void v31() = 0;
    virtual void v32() = 0;
    virtual void OnReset(uint64_t handle) = 0;
};

struct Form {
    uint8_t pad00[0x10];
    uint32_t flags;
    uint8_t pad14[6];
    uint8_t formType;
    bool IsDeleted() const { return (flags >> 5) & 1; }
};

struct Event {
    Form* form;
};

struct BasicEventHandler {
    uint8_t pad00[0x88];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;
    uint8_t pad_ivm[0x8];
    IVM* ivm;

    uint32_t ProcessEvent(const Event& ev, void* source);
};

// Notifies the VM and dispatches a reset Papyrus event for non-deleted forms.
// src: PC_PDB_2019 0x14145ce60
uint32_t BasicEventHandler::ProcessEvent(const Event& ev, void* source) {
    (void)source;
    MemoryContextTracker tracker(0x12);
    Form* obj = ev.form;
    if (!obj->IsDeleted()) {
        uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
        ivm->OnReset(handle);
        ScrapFunc filterFunc;
        ScrapFunc argFunc(&std_Func_impl_vftable_21, &BSScript_ZeroFunctionArguments);
        SmartPtr callback;
        GameVM_SendEventToObjectAndRelated(vm, handle, &sOnResetEventC, &argFunc, &filterFunc, &callback);
    }
    return 0;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESResetEvent_BSTEventSource_TESResetEvent

// @f4 0x14145cfc0
namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESSellEvent_BSTEventSource_TESSellEvent {
extern __declspec(thread) uint32_t etMemContextS_2;

struct Unknown_ContextScope {
    Unknown_ContextScope(uint32_t value) : saved(etMemContextS_2) { etMemContextS_2 = value; }
    ~Unknown_ContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

// The callable held by an Unknown_Function; slot 4 destroys it.
class Unknown_Callable {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20(bool deallocate);
};

// A function object with small inline storage; the callable lives in the storage or on the heap.
struct Unknown_Function {
    ~Unknown_Function()
    {
        if (unk18) {
            unk18->Unk20(unk18 != reinterpret_cast<Unknown_Callable*>(this));
            unk18 = nullptr;
        }
    }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Unknown_Callable* unk18;
};

struct Unknown_EmptyFunction : Unknown_Function {
    Unknown_EmptyFunction() { unk18 = nullptr; }
};

class Unknown_Counted {
public:
    virtual void Unk00();
    virtual void Unk08();

    uint32_t unk08;

    void Release()
    {
        uint32_t count = _InterlockedExchangeAdd(reinterpret_cast<long*>(&unk08), -1) - 1;
        if (!(count & 0x3ff)) {
            Unk08();
        }
    }
};

class Unknown_ObjectBase {
public:
    virtual ~Unknown_ObjectBase();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

class Unknown_Object : public Unknown_ObjectBase, public Unknown_Counted {
};

struct Unknown_ObjectPtr {
    ~Unknown_ObjectPtr()
    {
        if (unk00) {
            static_cast<Unknown_Counted*>(unk00)->Release();
        }
    }

    Unknown_Object* unk00;
    uint64_t unk08;
};

class Unknown_Result {
public:
    virtual ~Unknown_Result();

    uint32_t unk08;
};

struct Unknown_ResultPtr {
    Unknown_ResultPtr() : unk00(nullptr) {}
    ~Unknown_ResultPtr()
    {
        Unknown_Result* result = unk00;
        if (result && !_InterlockedDecrement(reinterpret_cast<long*>(&result->unk08))) {
            delete result;
        }
    }

    Unknown_Result* unk00;
};

struct Unknown_Arg {
    uint64_t unk00;
    uint32_t unk08;
    uint16_t unk0C;
};

class Unknown_Type;
class Unknown_Source;
class Unknown_Handler;
class Unknown145adf4c8;
extern Unknown145adf4c8 sOnSellEventC;

Unknown_Type* GameScript_HandlePolicy_GetHandleForInventoryID(uint16_t kind, uint32_t id);
Unknown_ObjectPtr* GameScript_SingleActorArgument_ctor_NiPointer_TESObjectREFR_BSScript_IVirtualMachine(Unknown_ObjectPtr* result, Unknown_Arg* arg, Unknown_Source* source);
void BSCore_CreateThreadScrapFunction_GameScript_SingleActorArgument(Unknown_Function* function, Unknown_ObjectPtr* object);
void GameVM_SendEventToObjectAndRelated(Unknown_Handler* handler, Unknown_Type* type, Unknown145adf4c8* name, Unknown_Function* function, Unknown_Function* callback, Unknown_ResultPtr* result);

class Unknown14145cfc0 {
public:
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
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    Unknown_Handler* unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    Unknown_Source* unkA0;

    uint32_t GameScript_BasicEventHandler_ProcessEvent_TESSellEvent_BSTEventSource_TESSellEvent(Unknown_Arg* arg);
};

uint32_t Unknown14145cfc0::GameScript_BasicEventHandler_ProcessEvent_TESSellEvent_BSTEventSource_TESSellEvent(Unknown_Arg* arg)
{
    Unknown_ContextScope context(0x12);
    Unknown_Type* type = GameScript_HandlePolicy_GetHandleForInventoryID(arg->unk0C, arg->unk08);
    Unknown_EmptyFunction callback;
    Unknown_ObjectPtr object;
    Unknown_Function function;
    BSCore_CreateThreadScrapFunction_GameScript_SingleActorArgument(&function, GameScript_SingleActorArgument_ctor_NiPointer_TESObjectREFR_BSScript_IVirtualMachine(&object, arg, unkA0));
    Unknown_ResultPtr result;
    GameVM_SendEventToObjectAndRelated(unk80, type, &sOnSellEventC, &function, &callback, &result);
    return 0;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESSellEvent_BSTEventSource_TESSellEvent

// @f4 0x14145d2a0
namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSGameScriptBasicEventHandler_28 {
struct FuncBase {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard {
    ~SmallBufGuard() {}
};

struct ScrapFunc {
    void* storage[3];
    FuncBase* impl;

    ScrapFunc() : impl(0) {}
    ScrapFunc(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard() : SmallBufGuard());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase*>(storage);
    }
    ~ScrapFunc() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS_2;
    extern void* sOnRaceSwitchCompleteEventC;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t std_Func_impl_vftable_21;
    extern uint8_t BSScript_ZeroFunctionArguments;
}

struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS_2) {
        etMemContextS_2 = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS_2 = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr {
    CallbackObj* ptr;
    SmartPtr() : ptr(0) {}
    ~SmartPtr() {
        CallbackObj* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event {
    Form* form;
};

struct BasicEventHandler {
    uint8_t pad00[0x70];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;

    uint32_t ProcessEvent(const Event& ev, void* source);
};

// Dispatches a Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x14145d2a0
uint32_t BasicEventHandler::ProcessEvent(const Event& ev, void* source) {
    (void)source;
    MemoryContextTracker tracker(0x12);
    Form* obj = ev.form;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc filterFunc;
    ScrapFunc argFunc(&std_Func_impl_vftable_21, &BSScript_ZeroFunctionArguments);
    SmartPtr callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnRaceSwitchCompleteEventC, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSGameScriptBasicEventHandler_28

// @f4 0x14145d660
namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESTriggerEnterEvent_BSTEventSource_TESTriggerEnterEvent {
struct FuncBase {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct ScrapFunc {
    void* storage[3];
    FuncBase* impl;

    ScrapFunc() : impl(0) {}
    ~ScrapFunc() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase*>(storage));
            impl = 0;
        }
    }
};

struct RefTarget {
    virtual void v0() = 0;
    virtual void DeleteThis() = 0;
    volatile long refCount;
};

struct SingleArg;

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS_2;
    extern void* sOnTriggerEnterEventC;
    extern SingleArg* GameScript_SingleObjectRefrHandleArgument_ctor_NiPointer_TESObjectREFR_BSScript_IVirtualMachine(SingleArg* self, const void* ev, void* ivm);
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
}
extern ScrapFunc BSCore_CreateThreadScrapFunction_GameScript_SingleObjectRefrHandleArgument(SingleArg* arg);

// src: reasoned name
struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS_2) {
        etMemContextS_2 = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS_2 = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct SingleArg {
    uint8_t* refr;
    void* ivm;

    ~SingleArg() {
        uint8_t* p = refr;
        if (p) {
            RefTarget* rc = reinterpret_cast<RefTarget*>(p + 0x20);
            if ((_InterlockedDecrement(&rc->refCount) & 0x3ff) == 0) {
                rc->DeleteThis();
            }
        }
    }
};

struct CallbackObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr {
    CallbackObj* ptr;
    SmartPtr() : ptr(0) {}
    ~SmartPtr() {
        CallbackObj* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event {
    Form* form;
    void* arg;
};
struct BasicEventHandler {
    uint8_t pad00[0x60];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;
    uint8_t pad_ivm[0x8];
    void* ivm;

    // Dispatches a Papyrus basic event with a single argument functor.
    // src: PC_PDB_2019 0x14145d660
    uint32_t ProcessEvent(const Event& ev, void* source);
};

// src: PC_PDB_2019 0x14145d660
uint32_t BasicEventHandler::ProcessEvent(const Event& ev, void* source) {
    (void)source;
    MemoryContextTracker tracker(0x12);
    Form* obj = ev.form;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc filterFunc;
    SingleArg arg;
    ScrapFunc argFunc = BSCore_CreateThreadScrapFunction_GameScript_SingleObjectRefrHandleArgument(GameScript_SingleObjectRefrHandleArgument_ctor_NiPointer_TESObjectREFR_BSScript_IVirtualMachine(&arg, &ev.arg, ivm));
    SmartPtr callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnTriggerEnterEventC, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESTriggerEnterEvent_BSTEventSource_TESTriggerEnterEvent

// @f4 0x14145d7c0
namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESTriggerLeaveEvent_BSTEventSource_TESTriggerLeaveEvent {
struct FuncBase {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct ScrapFunc {
    void* storage[3];
    FuncBase* impl;

    ScrapFunc() : impl(0) {}
    ~ScrapFunc() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase*>(storage));
            impl = 0;
        }
    }
};

struct RefTarget {
    virtual void v0() = 0;
    virtual void DeleteThis() = 0;
    volatile long refCount;
};

struct SingleArg;

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS_2;
    extern void* sOnTriggerLeaveEventC;
    extern SingleArg* GameScript_SingleObjectRefrHandleArgument_ctor_NiPointer_TESObjectREFR_BSScript_IVirtualMachine(SingleArg* self, const void* ev, void* ivm);
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
}
extern ScrapFunc BSCore_CreateThreadScrapFunction_GameScript_SingleObjectRefrHandleArgument(SingleArg* arg);

// src: reasoned name
struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS_2) {
        etMemContextS_2 = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS_2 = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct SingleArg {
    uint8_t* refr;
    void* ivm;

    ~SingleArg() {
        uint8_t* p = refr;
        if (p) {
            RefTarget* rc = reinterpret_cast<RefTarget*>(p + 0x20);
            if ((_InterlockedDecrement(&rc->refCount) & 0x3ff) == 0) {
                rc->DeleteThis();
            }
        }
    }
};

struct CallbackObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr {
    CallbackObj* ptr;
    SmartPtr() : ptr(0) {}
    ~SmartPtr() {
        CallbackObj* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event {
    Form* form;
    void* arg;
};
struct BasicEventHandler {
    uint8_t pad00[0x58];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;
    uint8_t pad_ivm[0x8];
    void* ivm;

    // Dispatches a Papyrus basic event with a single argument functor.
    // src: PC_PDB_2019 0x14145d7c0
    uint32_t ProcessEvent(const Event& ev, void* source);
};

// src: PC_PDB_2019 0x14145d7c0
uint32_t BasicEventHandler::ProcessEvent(const Event& ev, void* source) {
    (void)source;
    MemoryContextTracker tracker(0x12);
    Form* obj = ev.form;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc filterFunc;
    SingleArg arg;
    ScrapFunc argFunc = BSCore_CreateThreadScrapFunction_GameScript_SingleObjectRefrHandleArgument(GameScript_SingleObjectRefrHandleArgument_ctor_NiPointer_TESObjectREFR_BSScript_IVirtualMachine(&arg, &ev.arg, ivm));
    SmartPtr callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnTriggerLeaveEventC, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESTriggerLeaveEvent_BSTEventSource_TESTriggerLeaveEvent

// @f4 0x14145d920
namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSGameScriptBasicEventHandler_29 {
typedef unsigned __int64 VMHandle;
enum BSEventNotifyControl { kContinue, kStop };
template <class E> class BSTEventSource;
template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const E &, BSTEventSource<E> *);
};
class BSFixedString;
class GameVM;
class TESForm {
public:
  char formData[0x1a];
  unsigned char formType;
};
struct RefCountBase {
  virtual ~RefCountBase();
  virtual void DeleteThis();
  long refs;
};
class TESObjectREFR : public TESForm {
public:
  char formLinks[5];
  RefCountBase handleRef;
};
template <class T> class NiPointer {
public:
  T *ptr;
};
namespace BSScript {
class Object;
class Variable;
class IStackCallbackFunctor {
public:
  virtual ~IStackCallbackFunctor();
  long refs;
  unsigned DecRefCount() { return _InterlockedDecrement(&refs); }
};
} // namespace BSScript
template <class T> class BSScrapArray;
template <class T> class ScriptPointer {
  T *ptr;
  static void ReleaseIfSet(T *p) {
    if (p && p->DecRefCount() == 0)
      delete p;
  }

public:
  ScriptPointer() : ptr(0) {}
  ~ScriptPointer() { ReleaseIfSet(ptr); }
};
namespace GameScript {
class SingleObjectRefrHandleArgument;
}
using GameScript::SingleObjectRefrHandleArgument;
typedef std::function<bool(BSScrapArray<BSScript::Variable> &)> ArgFunction;
extern ArgFunction BSCore_CreateThreadScrapFunction_GameScript_SingleObjectRefrHandleArgument(SingleObjectRefrHandleArgument &&);
struct Arguments {
  ArgFunction fn;
  Arguments(SingleObjectRefrHandleArgument &&a)
      : fn(BSCore_CreateThreadScrapFunction_GameScript_SingleObjectRefrHandleArgument(static_cast<SingleObjectRefrHandleArgument &&>(a))) {}
};
struct Filter {
  std::function<bool(const ScriptPointer<BSScript::Object> &)> fn;
};
typedef ScriptPointer<BSScript::IStackCallbackFunctor> Callback;
namespace BSScript {
class IVirtualMachine;
} // namespace BSScript
using BSScript::IVirtualMachine;
struct HandlePolicy {
  void **methods;
  VMHandle GetHandle(unsigned type, const TESForm *form) {
    typedef VMHandle (*Get)(HandlePolicy *, unsigned, const TESForm *);
    return reinterpret_cast<Get>(methods[7])(this, type, form);
  }
};
namespace GameScript {
class SingleObjectRefrHandleArgument {
public:
  TESObjectREFR *object;
  IVirtualMachine *vm;
  SingleObjectRefrHandleArgument(const NiPointer<TESObjectREFR> &,
                                 IVirtualMachine &);
  ~SingleObjectRefrHandleArgument() {
    if (object) {
      RefCountBase *base = &object->handleRef;
      long count = _InterlockedExchangeAdd(&base->refs, -1) - 1;
      if ((count & 0x3ff) == 0)
        base->DeleteThis();
    }
  }
};
} // namespace GameScript

extern void GameVM_SendEventToObjectAndRelated(const GameVM *, VMHandle, const BSFixedString &,
                          const Arguments &, const Filter &, const Callback &);
extern void GameScript_HandlePolicy_UpdatePersistence(void *self);
extern BSFixedString sOnWorkshopObjectDestroyedEventC;
extern __declspec(thread) unsigned etMemContextS_2;

struct ScriptContext {
  unsigned previous;
  ScriptContext() : previous(etMemContextS_2) { etMemContextS_2 = 18; }
  ~ScriptContext() { etMemContextS_2 = previous; }
};

namespace Workshop {
struct ItemDestroyedEvent;
struct ItemMovedEvent;
struct ItemRepairedEvent;
struct ItemGrabbedEvent;
struct PowerOffEvent;
struct PowerOnEvent;
struct ItemPlacedEvent {
  NiPointer<TESObjectREFR> workshop, item;
};
struct ItemDestroyedEvent {
  NiPointer<TESObjectREFR> workshop, item;
};
} // namespace Workshop
struct PriorEventSinks {
  virtual ~PriorEventSinks();
  char sinks[416];
};
namespace GameScript {
class BasicEventHandler : public PriorEventSinks,
                          public BSTEventSink<Workshop::ItemDestroyedEvent>,
                          public BSTEventSink<Workshop::ItemMovedEvent>,
                          public BSTEventSink<Workshop::ItemPlacedEvent>,
                          public BSTEventSink<Workshop::ItemRepairedEvent>,
                          public BSTEventSink<Workshop::ItemGrabbedEvent>,
                          public BSTEventSink<Workshop::PowerOffEvent>,
                          public BSTEventSink<Workshop::PowerOnEvent> {
  void *transferAndModeSinks[2];
  char singleton;
  GameVM &rGameVM;
  void *rFragmentSystem;
  HandlePolicy &rHandlePolicy;
  void *rObjectBindPolicy;
  IVirtualMachine *pVM;

public:
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemDestroyedEvent &arEvt,
               BSTEventSource<Workshop::ItemDestroyedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemMovedEvent &arEvt,
               BSTEventSource<Workshop::ItemMovedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemPlacedEvent &arEvt,
               BSTEventSource<Workshop::ItemPlacedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemRepairedEvent &arEvt,
               BSTEventSource<Workshop::ItemRepairedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemGrabbedEvent &arEvt,
               BSTEventSource<Workshop::ItemGrabbedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::PowerOffEvent &arEvt,
               BSTEventSource<Workshop::PowerOffEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::PowerOnEvent &arEvt,
               BSTEventSource<Workshop::PowerOnEvent> *);
};

// src: PC_PDB_2019 0x14145d920
BSEventNotifyControl
BasicEventHandler::ProcessEvent(const Workshop::ItemDestroyedEvent &arEvt,
                                BSTEventSource<Workshop::ItemDestroyedEvent> *) {
  ScriptContext context;
  if (arEvt.workshop.ptr) {
    VMHandle workshop = rHandlePolicy.GetHandle(arEvt.workshop.ptr->formType,
                                                arEvt.workshop.ptr);
    {
      Filter filter;
      GameVM_SendEventToObjectAndRelated(&rGameVM, workshop, sOnWorkshopObjectDestroyedEventC,
                    SingleObjectRefrHandleArgument(arEvt.item, *pVM), filter,
                    Callback());
    }
    VMHandle item =
        rHandlePolicy.GetHandle(arEvt.item.ptr->formType, arEvt.item.ptr);
    {
      Filter filter;
      GameVM_SendEventToObjectAndRelated(&rGameVM, item, sOnWorkshopObjectDestroyedEventC,
                    SingleObjectRefrHandleArgument(arEvt.workshop, *pVM),
                    filter, Callback());
    }
    GameScript_HandlePolicy_UpdatePersistence(&rHandlePolicy);
  }
  return kContinue;
}
} // namespace GameScript
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSGameScriptBasicEventHandler_29

// @f4 0x14145db70
namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSGameScriptBasicEventHandler_30 {
typedef unsigned __int64 VMHandle;
enum BSEventNotifyControl { kContinue, kStop };
template <class E> class BSTEventSource;
template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const E &, BSTEventSource<E> *);
};
class BSFixedString;
class GameVM;
class TESForm {
public:
  char formData[0x1a];
  unsigned char formType;
};
struct RefCountBase {
  virtual ~RefCountBase();
  virtual void DeleteThis();
  long refs;
};
class TESObjectREFR : public TESForm {
public:
  char formLinks[5];
  RefCountBase handleRef;
};
template <class T> class NiPointer {
public:
  T *ptr;
};
namespace BSScript {
class Object;
class Variable;
class IStackCallbackFunctor {
public:
  virtual ~IStackCallbackFunctor();
  long refs;
  unsigned DecRefCount() { return _InterlockedDecrement(&refs); }
};
} // namespace BSScript
template <class T> class BSScrapArray;
template <class T> class ScriptPointer {
  T *ptr;
  static void ReleaseIfSet(T *p) {
    if (p && p->DecRefCount() == 0)
      delete p;
  }

public:
  ScriptPointer() : ptr(0) {}
  ~ScriptPointer() { ReleaseIfSet(ptr); }
};
namespace GameScript {
class SingleObjectRefrHandleArgument;
}
using GameScript::SingleObjectRefrHandleArgument;
typedef std::function<bool(BSScrapArray<BSScript::Variable> &)> ArgFunction;
extern ArgFunction BSCore_CreateThreadScrapFunction_GameScript_SingleObjectRefrHandleArgument(SingleObjectRefrHandleArgument &&);
struct Arguments {
  ArgFunction fn;
  Arguments(SingleObjectRefrHandleArgument &&a)
      : fn(BSCore_CreateThreadScrapFunction_GameScript_SingleObjectRefrHandleArgument(static_cast<SingleObjectRefrHandleArgument &&>(a))) {}
};
struct Filter {
  std::function<bool(const ScriptPointer<BSScript::Object> &)> fn;
};
typedef ScriptPointer<BSScript::IStackCallbackFunctor> Callback;
namespace BSScript {
class IVirtualMachine;
} // namespace BSScript
using BSScript::IVirtualMachine;
struct HandlePolicy {
  void **methods;
  VMHandle GetHandle(unsigned type, const TESForm *form) {
    typedef VMHandle (*Get)(HandlePolicy *, unsigned, const TESForm *);
    return reinterpret_cast<Get>(methods[7])(this, type, form);
  }
};
namespace GameScript {
class SingleObjectRefrHandleArgument {
public:
  TESObjectREFR *object;
  IVirtualMachine *vm;
  SingleObjectRefrHandleArgument(const NiPointer<TESObjectREFR> &,
                                 IVirtualMachine &);
  ~SingleObjectRefrHandleArgument() {
    if (object) {
      RefCountBase *base = &object->handleRef;
      long count = _InterlockedExchangeAdd(&base->refs, -1) - 1;
      if ((count & 0x3ff) == 0)
        base->DeleteThis();
    }
  }
};
} // namespace GameScript

extern void GameVM_SendEventToObjectAndRelated(const GameVM *, VMHandle, const BSFixedString &,
                          const Arguments &, const Filter &, const Callback &);
extern BSFixedString sOnWorkshopObjectMovedEventC;
extern __declspec(thread) unsigned etMemContextS_2;

struct ScriptContext {
  unsigned previous;
  ScriptContext() : previous(etMemContextS_2) { etMemContextS_2 = 18; }
  ~ScriptContext() { etMemContextS_2 = previous; }
};

namespace Workshop {
struct ItemDestroyedEvent;
struct ItemPlacedEvent;
struct ItemRepairedEvent;
struct ItemGrabbedEvent;
struct PowerOffEvent;
struct PowerOnEvent;
struct ItemMovedEvent {
  NiPointer<TESObjectREFR> workshop, item;
};
} // namespace Workshop
struct PriorEventSinks {
  virtual ~PriorEventSinks();
  char sinks[416];
};
namespace GameScript {
class BasicEventHandler : public PriorEventSinks,
                          public BSTEventSink<Workshop::ItemDestroyedEvent>,
                          public BSTEventSink<Workshop::ItemMovedEvent>,
                          public BSTEventSink<Workshop::ItemPlacedEvent>,
                          public BSTEventSink<Workshop::ItemRepairedEvent>,
                          public BSTEventSink<Workshop::ItemGrabbedEvent>,
                          public BSTEventSink<Workshop::PowerOffEvent>,
                          public BSTEventSink<Workshop::PowerOnEvent> {
  void *transferAndModeSinks[2];
  char singleton;
  GameVM &rGameVM;
  void *rFragmentSystem;
  HandlePolicy &rHandlePolicy;
  void *rObjectBindPolicy;
  IVirtualMachine *pVM;

public:
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemDestroyedEvent &arEvt,
               BSTEventSource<Workshop::ItemDestroyedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemMovedEvent &arEvt,
               BSTEventSource<Workshop::ItemMovedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemPlacedEvent &arEvt,
               BSTEventSource<Workshop::ItemPlacedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemRepairedEvent &arEvt,
               BSTEventSource<Workshop::ItemRepairedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemGrabbedEvent &arEvt,
               BSTEventSource<Workshop::ItemGrabbedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::PowerOffEvent &arEvt,
               BSTEventSource<Workshop::PowerOffEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::PowerOnEvent &arEvt,
               BSTEventSource<Workshop::PowerOnEvent> *);
};

// src: PC_PDB_2019 0x14145db70
BSEventNotifyControl
BasicEventHandler::ProcessEvent(const Workshop::ItemMovedEvent &arEvt,
                                BSTEventSource<Workshop::ItemMovedEvent> *) {
  ScriptContext context;
  if (arEvt.workshop.ptr) {
    VMHandle workshop = rHandlePolicy.GetHandle(arEvt.workshop.ptr->formType,
                                                arEvt.workshop.ptr);
    {
      Filter filter;
      GameVM_SendEventToObjectAndRelated(&rGameVM, workshop, sOnWorkshopObjectMovedEventC,
                    SingleObjectRefrHandleArgument(arEvt.item, *pVM), filter,
                    Callback());
    }
    VMHandle item =
        rHandlePolicy.GetHandle(arEvt.item.ptr->formType, arEvt.item.ptr);
    {
      Filter filter;
      GameVM_SendEventToObjectAndRelated(&rGameVM, item, sOnWorkshopObjectMovedEventC,
                    SingleObjectRefrHandleArgument(arEvt.workshop, *pVM),
                    filter, Callback());
    }
  }
  return kContinue;
}
} // namespace GameScript
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSGameScriptBasicEventHandler_30

// @f4 0x14145ddb0
namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSGameScriptBasicEventHandler_31 {
typedef unsigned __int64 VMHandle;
enum BSEventNotifyControl { kContinue, kStop };
template <class E> class BSTEventSource;
template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const E &, BSTEventSource<E> *);
};
class BSFixedString;
class GameVM;
class TESForm {
public:
  char formData[0x1a];
  unsigned char formType;
};
struct RefCountBase {
  virtual ~RefCountBase();
  virtual void DeleteThis();
  long refs;
};
class TESObjectREFR : public TESForm {
public:
  char formLinks[5];
  RefCountBase handleRef;
};
template <class T> class NiPointer {
public:
  T *ptr;
};
namespace BSScript {
class Object;
class Variable;
class IStackCallbackFunctor {
public:
  virtual ~IStackCallbackFunctor();
  long refs;
  unsigned DecRefCount() { return _InterlockedDecrement(&refs); }
};
} // namespace BSScript
template <class T> class BSScrapArray;
template <class T> class ScriptPointer {
  T *ptr;
  static void ReleaseIfSet(T *p) {
    if (p && p->DecRefCount() == 0)
      delete p;
  }

public:
  ScriptPointer() : ptr(0) {}
  ~ScriptPointer() { ReleaseIfSet(ptr); }
};
namespace GameScript {
class SingleObjectRefrHandleArgument;
}
using GameScript::SingleObjectRefrHandleArgument;
typedef std::function<bool(BSScrapArray<BSScript::Variable> &)> ArgFunction;
extern ArgFunction BSCore_CreateThreadScrapFunction_GameScript_SingleObjectRefrHandleArgument(SingleObjectRefrHandleArgument &&);
struct Arguments {
  ArgFunction fn;
  Arguments(SingleObjectRefrHandleArgument &&a)
      : fn(BSCore_CreateThreadScrapFunction_GameScript_SingleObjectRefrHandleArgument(static_cast<SingleObjectRefrHandleArgument &&>(a))) {}
};
struct Filter {
  std::function<bool(const ScriptPointer<BSScript::Object> &)> fn;
};
typedef ScriptPointer<BSScript::IStackCallbackFunctor> Callback;
namespace BSScript {
class IVirtualMachine;
} // namespace BSScript
using BSScript::IVirtualMachine;
struct HandlePolicy {
  void **methods;
  VMHandle GetHandle(unsigned type, const TESForm *form) {
    typedef VMHandle (*Get)(HandlePolicy *, unsigned, const TESForm *);
    return reinterpret_cast<Get>(methods[7])(this, type, form);
  }
};
namespace GameScript {
class SingleObjectRefrHandleArgument {
public:
  TESObjectREFR *object;
  IVirtualMachine *vm;
  SingleObjectRefrHandleArgument(const NiPointer<TESObjectREFR> &,
                                 IVirtualMachine &);
  ~SingleObjectRefrHandleArgument() {
    if (object) {
      RefCountBase *base = &object->handleRef;
      long count = _InterlockedExchangeAdd(&base->refs, -1) - 1;
      if ((count & 0x3ff) == 0)
        base->DeleteThis();
    }
  }
};
} // namespace GameScript

extern void GameVM_SendEventToObjectAndRelated(const GameVM *, VMHandle, const BSFixedString &,
                          const Arguments &, const Filter &, const Callback &);
extern BSFixedString sOnWorkshopObjectPlacedEventC;
extern __declspec(thread) unsigned etMemContextS_2;

struct ScriptContext {
  unsigned previous;
  ScriptContext() : previous(etMemContextS_2) { etMemContextS_2 = 18; }
  ~ScriptContext() { etMemContextS_2 = previous; }
};

namespace Workshop {
struct ItemDestroyedEvent;
struct ItemMovedEvent;
struct ItemRepairedEvent;
struct ItemGrabbedEvent;
struct PowerOffEvent;
struct PowerOnEvent;
struct ItemPlacedEvent {
  NiPointer<TESObjectREFR> workshop, item;
};
} // namespace Workshop
struct PriorEventSinks {
  virtual ~PriorEventSinks();
  char sinks[416];
};
namespace GameScript {
class BasicEventHandler : public PriorEventSinks,
                          public BSTEventSink<Workshop::ItemDestroyedEvent>,
                          public BSTEventSink<Workshop::ItemMovedEvent>,
                          public BSTEventSink<Workshop::ItemPlacedEvent>,
                          public BSTEventSink<Workshop::ItemRepairedEvent>,
                          public BSTEventSink<Workshop::ItemGrabbedEvent>,
                          public BSTEventSink<Workshop::PowerOffEvent>,
                          public BSTEventSink<Workshop::PowerOnEvent> {
  void *transferAndModeSinks[2];
  char singleton;
  GameVM &rGameVM;
  void *rFragmentSystem;
  HandlePolicy &rHandlePolicy;
  void *rObjectBindPolicy;
  IVirtualMachine *pVM;

public:
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemDestroyedEvent &arEvt,
               BSTEventSource<Workshop::ItemDestroyedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemMovedEvent &arEvt,
               BSTEventSource<Workshop::ItemMovedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemPlacedEvent &arEvt,
               BSTEventSource<Workshop::ItemPlacedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemRepairedEvent &arEvt,
               BSTEventSource<Workshop::ItemRepairedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemGrabbedEvent &arEvt,
               BSTEventSource<Workshop::ItemGrabbedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::PowerOffEvent &arEvt,
               BSTEventSource<Workshop::PowerOffEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::PowerOnEvent &arEvt,
               BSTEventSource<Workshop::PowerOnEvent> *);
};

// src: PC_PDB_2019 0x14145ddb0
BSEventNotifyControl
BasicEventHandler::ProcessEvent(const Workshop::ItemPlacedEvent &arEvt,
                                BSTEventSource<Workshop::ItemPlacedEvent> *) {
  ScriptContext context;
  if (arEvt.workshop.ptr) {
    VMHandle workshop = rHandlePolicy.GetHandle(arEvt.workshop.ptr->formType,
                                                arEvt.workshop.ptr);
    {
      Filter filter;
      GameVM_SendEventToObjectAndRelated(&rGameVM, workshop, sOnWorkshopObjectPlacedEventC,
                    SingleObjectRefrHandleArgument(arEvt.item, *pVM), filter,
                    Callback());
    }
    VMHandle item =
        rHandlePolicy.GetHandle(arEvt.item.ptr->formType, arEvt.item.ptr);
    {
      Filter filter;
      GameVM_SendEventToObjectAndRelated(&rGameVM, item, sOnWorkshopObjectPlacedEventC,
                    SingleObjectRefrHandleArgument(arEvt.workshop, *pVM),
                    filter, Callback());
    }
  }
  return kContinue;
}
} // namespace GameScript
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSGameScriptBasicEventHandler_31

// @f4 0x14145dff0
namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSGameScriptBasicEventHandler_32 {
typedef unsigned __int64 VMHandle;
enum BSEventNotifyControl { kContinue, kStop };
template <class E> class BSTEventSource;
template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const E &, BSTEventSource<E> *);
};
class BSFixedString;
class GameVM;
class TESForm {
public:
  char formData[0x1a];
  unsigned char formType;
};
struct RefCountBase {
  virtual ~RefCountBase();
  virtual void DeleteThis();
  long refs;
};
class TESObjectREFR : public TESForm {
public:
  char formLinks[5];
  RefCountBase handleRef;
};
template <class T> class NiPointer {
public:
  T *ptr;
};
namespace BSScript {
class Object;
class Variable;
class IStackCallbackFunctor {
public:
  virtual ~IStackCallbackFunctor();
  long refs;
  unsigned DecRefCount() { return _InterlockedDecrement(&refs); }
};
} // namespace BSScript
template <class T> class BSScrapArray;
template <class T> class ScriptPointer {
  T *ptr;
  static void ReleaseIfSet(T *p) {
    if (p && p->DecRefCount() == 0)
      delete p;
  }

public:
  ScriptPointer() : ptr(0) {}
  ~ScriptPointer() { ReleaseIfSet(ptr); }
};
namespace GameScript {
class SingleObjectRefrHandleArgument;
}
using GameScript::SingleObjectRefrHandleArgument;
typedef std::function<bool(BSScrapArray<BSScript::Variable> &)> ArgFunction;
extern ArgFunction BSCore_CreateThreadScrapFunction_GameScript_SingleObjectRefrHandleArgument(SingleObjectRefrHandleArgument &&);
struct Arguments {
  ArgFunction fn;
  Arguments(SingleObjectRefrHandleArgument &&a)
      : fn(BSCore_CreateThreadScrapFunction_GameScript_SingleObjectRefrHandleArgument(static_cast<SingleObjectRefrHandleArgument &&>(a))) {}
};
struct Filter {
  std::function<bool(const ScriptPointer<BSScript::Object> &)> fn;
};
typedef ScriptPointer<BSScript::IStackCallbackFunctor> Callback;
namespace BSScript {
class IVirtualMachine;
} // namespace BSScript
using BSScript::IVirtualMachine;
struct HandlePolicy {
  void **methods;
  VMHandle GetHandle(unsigned type, const TESForm *form) {
    typedef VMHandle (*Get)(HandlePolicy *, unsigned, const TESForm *);
    return reinterpret_cast<Get>(methods[7])(this, type, form);
  }
};
namespace GameScript {
class SingleObjectRefrHandleArgument {
public:
  TESObjectREFR *object;
  IVirtualMachine *vm;
  SingleObjectRefrHandleArgument(const NiPointer<TESObjectREFR> &,
                                 IVirtualMachine &);
  ~SingleObjectRefrHandleArgument() {
    if (object) {
      RefCountBase *base = &object->handleRef;
      long count = _InterlockedExchangeAdd(&base->refs, -1) - 1;
      if ((count & 0x3ff) == 0)
        base->DeleteThis();
    }
  }
};
} // namespace GameScript

extern void GameVM_SendEventToObjectAndRelated(const GameVM *, VMHandle, const BSFixedString &,
                          const Arguments &, const Filter &, const Callback &);
extern BSFixedString sOnWorkshopObjectRepairedEventC;
extern __declspec(thread) unsigned etMemContextS_2;

struct ScriptContext {
  unsigned previous;
  ScriptContext() : previous(etMemContextS_2) { etMemContextS_2 = 18; }
  ~ScriptContext() { etMemContextS_2 = previous; }
};

namespace Workshop {
struct ItemDestroyedEvent;
struct ItemMovedEvent;
struct ItemPlacedEvent;
struct ItemGrabbedEvent;
struct PowerOffEvent;
struct PowerOnEvent;
struct ItemRepairedEvent {
  NiPointer<TESObjectREFR> workshop, item;
};
} // namespace Workshop
struct PriorEventSinks {
  virtual ~PriorEventSinks();
  char sinks[416];
};
namespace GameScript {
class BasicEventHandler : public PriorEventSinks,
                          public BSTEventSink<Workshop::ItemDestroyedEvent>,
                          public BSTEventSink<Workshop::ItemMovedEvent>,
                          public BSTEventSink<Workshop::ItemPlacedEvent>,
                          public BSTEventSink<Workshop::ItemRepairedEvent>,
                          public BSTEventSink<Workshop::ItemGrabbedEvent>,
                          public BSTEventSink<Workshop::PowerOffEvent>,
                          public BSTEventSink<Workshop::PowerOnEvent> {
  void *transferAndModeSinks[2];
  char singleton;
  GameVM &rGameVM;
  void *rFragmentSystem;
  HandlePolicy &rHandlePolicy;
  void *rObjectBindPolicy;
  IVirtualMachine *pVM;

public:
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemDestroyedEvent &arEvt,
               BSTEventSource<Workshop::ItemDestroyedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemMovedEvent &arEvt,
               BSTEventSource<Workshop::ItemMovedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemPlacedEvent &arEvt,
               BSTEventSource<Workshop::ItemPlacedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemRepairedEvent &arEvt,
               BSTEventSource<Workshop::ItemRepairedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemGrabbedEvent &arEvt,
               BSTEventSource<Workshop::ItemGrabbedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::PowerOffEvent &arEvt,
               BSTEventSource<Workshop::PowerOffEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::PowerOnEvent &arEvt,
               BSTEventSource<Workshop::PowerOnEvent> *);
};

// src: PC_PDB_2019 0x14145dff0
BSEventNotifyControl
BasicEventHandler::ProcessEvent(const Workshop::ItemRepairedEvent &arEvt,
                                BSTEventSource<Workshop::ItemRepairedEvent> *) {
  ScriptContext context;
  if (arEvt.workshop.ptr) {
    VMHandle workshop = rHandlePolicy.GetHandle(arEvt.workshop.ptr->formType,
                                                arEvt.workshop.ptr);
    {
      Filter filter;
      GameVM_SendEventToObjectAndRelated(&rGameVM, workshop, sOnWorkshopObjectRepairedEventC,
                    SingleObjectRefrHandleArgument(arEvt.item, *pVM), filter,
                    Callback());
    }
    VMHandle item =
        rHandlePolicy.GetHandle(arEvt.item.ptr->formType, arEvt.item.ptr);
    {
      Filter filter;
      GameVM_SendEventToObjectAndRelated(&rGameVM, item, sOnWorkshopObjectRepairedEventC,
                    SingleObjectRefrHandleArgument(arEvt.workshop, *pVM),
                    filter, Callback());
    }
  }
  return kContinue;
}
} // namespace GameScript
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSGameScriptBasicEventHandler_32

// @f4 0x14145e230
namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSGameScriptBasicEventHandler_33 {
typedef unsigned __int64 VMHandle;
enum BSEventNotifyControl { kContinue, kStop };
template <class E> class BSTEventSource;
template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const E &, BSTEventSource<E> *);
};
class BSFixedString;
class GameVM;
class TESForm {
public:
  char formData[0x1a];
  unsigned char formType;
};
struct RefCountBase {
  virtual ~RefCountBase();
  virtual void DeleteThis();
  long refs;
};
class TESObjectREFR : public TESForm {
public:
  char formLinks[5];
  RefCountBase handleRef;
};
template <class T> class NiPointer {
public:
  T *ptr;
};
namespace BSScript {
class Object;
class Variable;
class IStackCallbackFunctor {
public:
  virtual ~IStackCallbackFunctor();
  long refs;
  unsigned DecRefCount() { return _InterlockedDecrement(&refs); }
};
} // namespace BSScript
template <class T> class BSScrapArray;
template <class T> class ScriptPointer {
  T *ptr;
  static void ReleaseIfSet(T *p) {
    if (p && p->DecRefCount() == 0)
      delete p;
  }

public:
  ScriptPointer() : ptr(0) {}
  ~ScriptPointer() { ReleaseIfSet(ptr); }
};
namespace GameScript {
class SingleObjectRefrHandleArgument;
}
using GameScript::SingleObjectRefrHandleArgument;
typedef std::function<bool(BSScrapArray<BSScript::Variable> &)> ArgFunction;
extern ArgFunction BSCore_CreateThreadScrapFunction_GameScript_SingleObjectRefrHandleArgument(SingleObjectRefrHandleArgument &&);
struct Arguments {
  ArgFunction fn;
  Arguments(SingleObjectRefrHandleArgument &&a)
      : fn(BSCore_CreateThreadScrapFunction_GameScript_SingleObjectRefrHandleArgument(static_cast<SingleObjectRefrHandleArgument &&>(a))) {}
};
struct Filter {
  std::function<bool(const ScriptPointer<BSScript::Object> &)> fn;
};
typedef ScriptPointer<BSScript::IStackCallbackFunctor> Callback;
namespace BSScript {
class IVirtualMachine;
} // namespace BSScript
using BSScript::IVirtualMachine;
struct HandlePolicy {
  void **methods;
  VMHandle GetHandle(unsigned type, const TESForm *form) {
    typedef VMHandle (*Get)(HandlePolicy *, unsigned, const TESForm *);
    return reinterpret_cast<Get>(methods[7])(this, type, form);
  }
};
namespace GameScript {
class SingleObjectRefrHandleArgument {
public:
  TESObjectREFR *object;
  IVirtualMachine *vm;
  SingleObjectRefrHandleArgument(const NiPointer<TESObjectREFR> &,
                                 IVirtualMachine &);
  ~SingleObjectRefrHandleArgument() {
    if (object) {
      RefCountBase *base = &object->handleRef;
      long count = _InterlockedExchangeAdd(&base->refs, -1) - 1;
      if ((count & 0x3ff) == 0)
        base->DeleteThis();
    }
  }
};
} // namespace GameScript

extern void GameVM_SendEventToObjectAndRelated(const GameVM *, VMHandle, const BSFixedString &,
                          const Arguments &, const Filter &, const Callback &);
extern BSFixedString sOnWorkshopObjectGrabbedEventC;
extern __declspec(thread) unsigned etMemContextS_2;

struct ScriptContext {
  unsigned previous;
  ScriptContext() : previous(etMemContextS_2) { etMemContextS_2 = 18; }
  ~ScriptContext() { etMemContextS_2 = previous; }
};

namespace Workshop {
struct ItemDestroyedEvent;
struct ItemMovedEvent;
struct ItemPlacedEvent;
struct ItemRepairedEvent;
struct PowerOffEvent;
struct PowerOnEvent;
struct ItemGrabbedEvent {
  NiPointer<TESObjectREFR> workshop, item;
};
} // namespace Workshop
struct PriorEventSinks {
  virtual ~PriorEventSinks();
  char sinks[416];
};
namespace GameScript {
class BasicEventHandler : public PriorEventSinks,
                          public BSTEventSink<Workshop::ItemDestroyedEvent>,
                          public BSTEventSink<Workshop::ItemMovedEvent>,
                          public BSTEventSink<Workshop::ItemPlacedEvent>,
                          public BSTEventSink<Workshop::ItemRepairedEvent>,
                          public BSTEventSink<Workshop::ItemGrabbedEvent>,
                          public BSTEventSink<Workshop::PowerOffEvent>,
                          public BSTEventSink<Workshop::PowerOnEvent> {
  void *transferAndModeSinks[2];
  char singleton;
  GameVM &rGameVM;
  void *rFragmentSystem;
  HandlePolicy &rHandlePolicy;
  void *rObjectBindPolicy;
  IVirtualMachine *pVM;

public:
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemDestroyedEvent &arEvt,
               BSTEventSource<Workshop::ItemDestroyedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemMovedEvent &arEvt,
               BSTEventSource<Workshop::ItemMovedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemPlacedEvent &arEvt,
               BSTEventSource<Workshop::ItemPlacedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemRepairedEvent &arEvt,
               BSTEventSource<Workshop::ItemRepairedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemGrabbedEvent &arEvt,
               BSTEventSource<Workshop::ItemGrabbedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::PowerOffEvent &arEvt,
               BSTEventSource<Workshop::PowerOffEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::PowerOnEvent &arEvt,
               BSTEventSource<Workshop::PowerOnEvent> *);
};

// src: PC_PDB_2019 0x14145e230
BSEventNotifyControl
BasicEventHandler::ProcessEvent(const Workshop::ItemGrabbedEvent &arEvt,
                                BSTEventSource<Workshop::ItemGrabbedEvent> *) {
  ScriptContext context;
  if (arEvt.workshop.ptr) {
    VMHandle workshop = rHandlePolicy.GetHandle(arEvt.workshop.ptr->formType,
                                                arEvt.workshop.ptr);
    {
      Filter filter;
      GameVM_SendEventToObjectAndRelated(&rGameVM, workshop, sOnWorkshopObjectGrabbedEventC,
                    SingleObjectRefrHandleArgument(arEvt.item, *pVM), filter,
                    Callback());
    }
    VMHandle item =
        rHandlePolicy.GetHandle(arEvt.item.ptr->formType, arEvt.item.ptr);
    {
      Filter filter;
      GameVM_SendEventToObjectAndRelated(&rGameVM, item, sOnWorkshopObjectGrabbedEventC,
                    SingleObjectRefrHandleArgument(arEvt.workshop, *pVM),
                    filter, Callback());
    }
  }
  return kContinue;
}
} // namespace GameScript
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSGameScriptBasicEventHandler_33

// @f4 0x14145e470
namespace ns_GameScript_BasicEventHandler_ProcessEvent_Workshop_PowerOffEvent_BSTEventSource_Workshop_PowerOffEvent {
struct FuncBase {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard {
    ~SmallBufGuard() {}
};

struct ScrapFunc {
    void* storage[3];
    FuncBase* impl;

    ScrapFunc() : impl(0) {}
    ScrapFunc(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard() : SmallBufGuard());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase*>(storage);
    }
    ~ScrapFunc() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS_2;
    extern void* sOnPowerOffEventC;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t std_Func_impl_vftable_21;
    extern uint8_t BSScript_ZeroFunctionArguments;
}

struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS_2) {
        etMemContextS_2 = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS_2 = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr {
    CallbackObj* ptr;
    SmartPtr() : ptr(0) {}
    ~SmartPtr() {
        CallbackObj* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event {
    Form* form;
};

struct BasicEventHandler {
    uint8_t pad00[0x28];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;

    uint32_t ProcessEvent(const Event& ev, void* source);
};

// Dispatches a Papyrus basic event when the target form is non-null.
// src: PC_PDB_2019 0x14145e470
uint32_t BasicEventHandler::ProcessEvent(const Event& ev, void* source) {
    (void)source;
    MemoryContextTracker tracker(0x12);
    Form* obj = ev.form;
    if (obj) {
        uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
        ScrapFunc filterFunc;
        ScrapFunc argFunc(&std_Func_impl_vftable_21, &BSScript_ZeroFunctionArguments);
        SmartPtr callback;
        GameVM_SendEventToObjectAndRelated(vm, handle, &sOnPowerOffEventC, &argFunc, &filterFunc, &callback);
    }
    return 0;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_Workshop_PowerOffEvent_BSTEventSource_Workshop_PowerOffEvent

// @f4 0x14145e5b0
namespace ns_GameScript_BasicEventHandler_ProcessEvent_Workshop_PowerOnEvent_BSTEventSource_Workshop_PowerOnEvent {
struct FuncBase {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct ScrapFunc {
    void* storage[3];
    FuncBase* impl;

    ScrapFunc() : impl(0) {}
    ~ScrapFunc() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase*>(storage));
            impl = 0;
        }
    }
};

struct RefTarget {
    virtual void v0() = 0;
    virtual void DeleteThis() = 0;
    volatile long refCount;
};

struct SingleArg;

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS_2;
    extern uint64_t sOnPowerOnEventC;
    extern SingleArg* GameScript_SingleObjectRefrHandleArgument_ctor_NiPointer_TESObjectREFR_BSScript_IVirtualMachine(SingleArg* self, const void* ev, void* ivm);
    extern void GameVM_SendEventToObjectAndRelated(void* vm, uint64_t handle, const void* evName, const void* argFunc, const void* filterFunc, const void* callback);
}
extern ScrapFunc BSCore_CreateThreadScrapFunction_GameScript_SingleObjectRefrHandleArgument(SingleArg* arg);

struct MemoryContextTracker {
    uint32_t prev;
    MemoryContextTracker(uint32_t ctx) : prev(etMemContextS_2) {
        etMemContextS_2 = ctx;
    }
    ~MemoryContextTracker() {
        etMemContextS_2 = prev;
    }
};

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct SingleArg {
    uint8_t* refr;
    void* ivm;

    ~SingleArg() {
        uint8_t* p = refr;
        if (p) {
            RefTarget* rc = reinterpret_cast<RefTarget*>(p + 0x20);
            if ((_InterlockedDecrement(&rc->refCount) & 0x3ff) == 0) {
                rc->DeleteThis();
            }
        }
    }
};

struct CallbackObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr {
    CallbackObj* ptr;
    SmartPtr() : ptr(0) {}
    ~SmartPtr() {
        CallbackObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct Form {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event {
    Form* form;
    void* arg;
};

struct BasicEventHandler {
    uint8_t pad00[0x20];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy* handlePolicy;
    uint8_t pad_ivm[0x8];
    void* ivm;

    uint32_t ProcessEvent(const Event& ev, void* source);
};

// Dispatches a Papyrus basic event with a single object handle argument.
// src: reasoned name
uint32_t BasicEventHandler::ProcessEvent(const Event& ev, void* source) {
    (void)source;
    MemoryContextTracker tracker(0x12);
    Form* obj = ev.form;
    if (obj) {
        uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
        ScrapFunc filterFunc;
        SingleArg arg;
        ScrapFunc argFunc = BSCore_CreateThreadScrapFunction_GameScript_SingleObjectRefrHandleArgument(GameScript_SingleObjectRefrHandleArgument_ctor_NiPointer_TESObjectREFR_BSScript_IVirtualMachine(&arg, &ev.arg, ivm));
        SmartPtr callback;
        GameVM_SendEventToObjectAndRelated(vm, handle, &sOnPowerOnEventC, &argFunc, &filterFunc, &callback);
    }
    return 0;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_Workshop_PowerOnEvent_BSTEventSource_Workshop_PowerOnEvent

// @f4 0x14145e8a0
namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSGameScriptBasicEventHandler_35 {
typedef unsigned __int64 VMHandle;
enum BSEventNotifyControl { kContinue, kStop };
template <class E> class BSTEventSource;
template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const E &, BSTEventSource<E> *);
};
class BSFixedString;
class GameVM;
class TESForm {
public:
  char formData[0x1a];
  unsigned char formType;
};
namespace Workshop {
struct WorkshopModeEvent {
  TESForm *pWorkshop;
  bool bStarting;
};
}

struct HandlePolicy {
  void **methods;
  VMHandle GetHandle(unsigned type, const TESForm *form) {
    typedef VMHandle (*Get)(HandlePolicy *, unsigned, const TESForm *);
    return reinterpret_cast<Get>(methods[7])(this, type, form);
  }
};

extern __declspec(thread) unsigned etMemContextS_2;
struct ScriptContext {
  unsigned previous;
  ScriptContext() : previous(etMemContextS_2) { etMemContextS_2 = 18; }
  ~ScriptContext() { etMemContextS_2 = previous; }
};

class ScrapHeap;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void *, int *);
extern ScrapHeap *MemoryManager_GetThreadScrapHeap(void *);
extern void *ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap *, size_t, size_t);

struct FunctionMethods;
struct FunctionBody {
  FunctionMethods *methods;
};
struct FunctionMethods {
  void *callMethods[4];
  void (*Delete)(FunctionBody *, bool);
};
extern FunctionMethods std_Func_impl_vftable_140;

template <class T> class BSTThreadScrapSTLAllocator : public std::allocator<T> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
  BSTThreadScrapSTLAllocator() {}
  template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U> &) {}
  ~BSTThreadScrapSTLAllocator() {}
  T *allocate(size_t n) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return static_cast<T *>(ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), n * sizeof(T), 8));
  }
  void deallocate(T *, size_t);
};
template <> class BSTThreadScrapSTLAllocator<void> : public std::allocator<void> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
  BSTThreadScrapSTLAllocator() {}
  template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U> &) {}
  ~BSTThreadScrapSTLAllocator() {}
};

namespace GameScript {
class BasicEventHandler;
}
struct BoolArgument {
  BoolArgument(bool v, void *machine) : value(v), pVM(machine) {}
  BoolArgument(const BoolArgument &other) : value(other.value), pVM(other.pVM) {}
  bool value;
  void *pVM;
};
static inline FunctionMethods *tableOf(const BoolArgument &) { return &std_Func_impl_vftable_140; }

template <class F> struct BoundFunction {
  union {
    void *storage[3];
    char bytes[24];
    long double alignment;
  } space;
  FunctionBody *impl;
  BoundFunction() : impl(0) {}
  void set(FunctionBody *v) { impl = v; }
  template <class Fn, class Alloc> struct Implementation {
    FunctionMethods *methods;
    struct Callable {
      Fn value;
      Callable(Fn &f) : value(f) {}
    } closure;
    Alloc allocator;
    Implementation(Fn &fn, const Alloc &alloc) : methods(tableOf(fn)), closure(fn), allocator(alloc) {}
    Implementation(Fn &fn) : methods(tableOf(fn)), closure(fn) {}
  };
  template <class Fn, class A> __forceinline void reset(Fn &fn, A alloc) {
    typedef Implementation<Fn, A> Stored;
    Stored *p;
    if (sizeof(Stored) <= sizeof(space))
      p = ::new (&space) Stored(fn);
    else {
      typename A::template rebind<Stored>::other rebound(alloc);
      void *mem = rebound.allocate(1);
      p = ::new (mem) Stored(fn, rebound);
    }
    set(reinterpret_cast<FunctionBody *>(p));
  }
  template <class Fn, class A> BoundFunction(std::allocator_arg_t, const A &alloc, Fn fn) { reset(fn, alloc); }
  ~BoundFunction() {
    if (impl) {
      impl->methods->Delete(impl, static_cast<void *>(impl) != &space);
      impl = 0;
    }
  }
};
template <class F> struct BSTThreadScrapFunction {
  BoundFunction<F> Functor;
  BSTThreadScrapFunction() {}
  template <class Fn>
  BSTThreadScrapFunction(const Fn &fn) : Functor(std::allocator_arg, BSTThreadScrapSTLAllocator<void>(), fn) {}
};
namespace BSScript {
class Object;
class Variable;
class IStackCallbackFunctor {
public:
  virtual ~IStackCallbackFunctor();
  long refs;
};
}  // namespace BSScript
template <class T> class BSScrapArray;
template <class T> class BSTSmartPointer;
typedef BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable> &)> Arguments;
typedef BSTThreadScrapFunction<bool(const BSTSmartPointer<BSScript::Object> &)> Filter;
struct Callback {
  BSScript::IStackCallbackFunctor *ptr;
  Callback() : ptr(0) {}
  ~Callback() {
    BSScript::IStackCallbackFunctor *held = ptr;
    if (held && !_InterlockedDecrement(&held->refs))
      delete held;
  }
};
extern void GameVM_SendEventToObjectAndRelated(const GameVM *, VMHandle, const BSFixedString &, const Arguments &, const Filter &,
                          const Callback &);
extern BSFixedString sOnWorkshopModeEvent;

struct PriorEventSinks {
  virtual ~PriorEventSinks();
  char sinks[480];
};
namespace GameScript {
class BasicEventHandler : public PriorEventSinks, public BSTEventSink<Workshop::WorkshopModeEvent> {
  char singleton;
  GameVM &rGameVM;
  void *rFragmentSystem;
  HandlePolicy &rHandlePolicy;
  void *rObjectBindPolicy;
  void *pVM;

public:
  virtual BSEventNotifyControl ProcessEvent(const Workshop::WorkshopModeEvent &arEvt,
                                            BSTEventSource<Workshop::WorkshopModeEvent> *);
};

// src: PC_PDB_2019 0x14145e8a0
BSEventNotifyControl BasicEventHandler::ProcessEvent(const Workshop::WorkshopModeEvent &arEvt,
                                                     BSTEventSource<Workshop::WorkshopModeEvent> *) {
  ScriptContext context;
  if (arEvt.pWorkshop) {
    VMHandle handle = rHandlePolicy.GetHandle(arEvt.pWorkshop->formType, arEvt.pWorkshop);
    {
      Filter filter;
      BoolArgument captures(arEvt.bStarting, pVM);
      Arguments args(captures);
      GameVM_SendEventToObjectAndRelated(&rGameVM, handle, sOnWorkshopModeEvent, args, filter, Callback());
    }
  }
  return kContinue;
}
}  // namespace GameScript
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_BGSGameScriptBasicEventHandler_35

// @f4 0x14145eb90
namespace ns_lambda_20bd48cc_operator_call {
extern __declspec(thread) int etMemContextS_2;

// Switches the thread's memory context for the lifetime of the object.
struct MemoryContextTracker
{
    explicit MemoryContextTracker(int context) : savedContext(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextTracker() { etMemContextS_2 = savedContext; }

    int savedContext;
};

class BSScrapArrayAllocator;

namespace BSScript
{
// src: PC_PDB_2019 (BSScript::TypeInfo)
class TypeInfo
{
public:
    enum RawType
    {
        kNoType = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    TypeInfo(RawType aeType)
    {
        uiData = 0;
        eRawType = aeType;
    }
    RawType GetRawType() const;

    union
    {
        unsigned int eRawType;
        unsigned __int64 uiData;
    };
};

// src: PC_PDB_2019 (BSScript::Variable)
class Variable
{
public:
    Variable(const TypeInfo& arType) : varType(arType) { value.u = 0; }
    ~Variable() { Cleanup(); }

    void SetFloat(float afValue)
    {
        if (varType.GetRawType() == TypeInfo::kFloat)
            value.u = *reinterpret_cast<const unsigned int*>(&afValue);
    }

    Variable& operator=(Variable& arRHS)
    {
        TypeInfo kType = arRHS.varType;
        arRHS.varType = varType;
        varType = kType;
        unsigned __int64 uiValue = arRHS.value.u;
        arRHS.value.u = value.u;
        value.u = uiValue;
        return *this;
    }

    TypeInfo varType;
    union
    {
        float f;
        unsigned __int64 u;
    } value;

private:
    void Cleanup();
};
} // namespace BSScript

// src: PC_PDB_2019 (BSTArray<BSScript::Variable,BSScrapArrayAllocator>)
template <class T, class Allocator> class BSTArray
{
public:
    bool SetSize(unsigned int auiSize);
    T& operator[](unsigned int auiIndex) { return pData[auiIndex]; }

    void* pAllocator;
    T* pData;
    unsigned int uiCapacity;
    unsigned int uiSize;
};

// Packs one float argument for a script event.  src: reasoned (lambda in BGSGameScriptBasicEventHandler.cpp)
struct PackFloatArgFunctor
{
    bool lambda_20bd48cc_operator_call(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const;

    const float* pfValue;
};

// src: PC_PDB_2019 0x14145eb90
bool PackFloatArgFunctor::lambda_20bd48cc_operator_call(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const
{
    MemoryContextTracker tracker(0x12);
    arArgs.SetSize(1);
    float fValue = *pfValue;
    BSScript::Variable kArg(BSScript::TypeInfo::kFloat);
    kArg.SetFloat(fValue);
    arArgs[0] = kArg;
    return true;
}
}   // namespace ns_lambda_20bd48cc_operator_call

// @f4 0x14145eea0
namespace ns_lambda_a7f34831_operator_call {
extern __declspec(thread) int etMemContextS_2;

// inline TLS memory-context guard (same form as verified 0x14005c1d0)
struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(etMemContextS_2) { etMemContextS_2 = aiContext; }
    ~AutoMemContext() { etMemContextS_2 = iOld; }
    int iOld;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize);
    T& operator[](unsigned int auiIndex) { return ((T*)this->data)[auiIndex]; }
};

namespace BSScript
{
    class IVirtualMachine;

    class TypeInfo
    {
    public:
        TypeInfo() : uiData(0) { eType = 0; }

        union
        {
            unsigned int eType;
            unsigned __int64 uiData;
        };
    };

    class Variable
    {
    public:
        Variable() { kValue.p = 0; }
        ~Variable() { Cleanup(); }

        Variable& operator=(const Variable& arOther)
        {
            Assign(arOther);
            return *this;
        }
        // move assignment swaps type and value with the temporary, whose destructor (Cleanup) then releases the old value
        Variable& operator=(Variable&& arOther)
        {
            std::swap(arOther.kType, kType);
            std::swap(arOther.kValue.p, kValue.p);
            return *this;
        }

    private:
        void Assign(const Variable& arOther);
        void Cleanup();

        TypeInfo kType;   // 00
        union
        {
            int i;
            unsigned int u;
            float f;
            bool b;
            void* p;
        } kValue;         // 08
    };
}

// TESForm::As<Actor>() as the image inlines it (form type 0x41 = ACHR)
inline Actor* AsActor(TESObjectREFR* apRef)
{
    return apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0;
}

namespace BGSMod
{
    namespace Attachment
    {
        class Mod;
    }
}

// BSScript::Internal::CreateVarFromValue<Actor> / <BGSMod::Attachment::Mod> (no decorated names in the shared symbol map)
BSScript::Variable BSScript_Internal_CreateVarFromValue_Actor_BGSGameScriptBasicEventHandler(Actor* apValue, BSScript::IVirtualMachine& arVM);
BSScript::Variable BSScript_Internal_CreateVarFromValue_BGSMod_Attachment_Mod(BGSMod::Attachment::Mod* apValue, BSScript::IVirtualMachine& arVM);

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (BSScript_Variable_QNoneValue_noneVar), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();

inline const BSScript::Variable& GetNoneVar()
{
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1))
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        ::new (static_cast<void*>(&BSScript_Variable_QNoneValue_noneVar)) BSScript::Variable;
        atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

// stand-in for the event the handler forwards (the actor and the mod)
struct ModEvent
{
    TESObjectREFR* pActor;              // 00
    BGSMod::Attachment::Mod* pMod;      // 08
};

// stand-in for BGSGameScriptBasicEventHandler (only the VM it keeps)
struct Handler
{
    uint8_t pad00[0x218];
    BSScript::IVirtualMachine* pVM;   // 218
};

// closure of <lambda_a7f34831f1a4f8719fb3c49ce8627133> (captures &aEvent, this)
struct Closure
{
    const ModEvent* pEvent;
    Handler* pThis;
};

// src: PC_PDB_2019 0x14145eea0
// <lambda_a7f34831f1a4f8719fb3c49ce8627133>::operator()(BSScrapArray<BSScript::Variable>& arArgs)
bool lambda_a7f34831_operator_call(const Closure* apClosure, BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs)
{
    AutoMemContext kContext(0x12);
    arArgs.SetSize(2);
    TESObjectREFR* pRef = apClosure->pEvent->pActor;
    if (pRef && AsActor(pRef))
    {
        BSScript::Variable kVar = BSScript_Internal_CreateVarFromValue_Actor_BGSGameScriptBasicEventHandler(static_cast<Actor*>(pRef), *apClosure->pThis->pVM);
        arArgs[0] = static_cast<BSScript::Variable&&>(kVar);
    }
    else
    {
        arArgs[0] = GetNoneVar();
    }
    {
        BSScript::Variable kVar = BSScript_Internal_CreateVarFromValue_BGSMod_Attachment_Mod(apClosure->pEvent->pMod, *apClosure->pThis->pVM);
        arArgs[1] = static_cast<BSScript::Variable&&>(kVar);
    }
    return true;
}
}   // namespace ns_lambda_a7f34831_operator_call

// @f4 0x14145f030
namespace ns_lambda_0bc91e0e_operator_call {
extern __declspec(thread) int etMemContextS_2;   // current memory context

// stand-in for the scoped memory-context switch (as verified 0x14066dc80)
struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(etMemContextS_2) { etMemContextS_2 = aiContext; }
    ~AutoMemContext() { etMemContextS_2 = iOld; }
    int iOld;
};

namespace BSScript
{
    class IVirtualMachine;

    class TypeInfo
    {
    public:
        TypeInfo() : uiData(0) { eType = 0; }

        union
        {
            unsigned int eType;
            unsigned __int64 uiData;
        };
    };

    class Variable
    {
    public:
        Variable() { kValue.p = 0; }
        ~Variable() { Cleanup(); }

        Variable& operator=(const Variable& arOther)
        {
            Assign(arOther);
            return *this;
        }
        Variable& operator=(Variable&& arOther)
        {
            TypeInfo kTmpType = arOther.kType;
            arOther.kType = kType;
            kType = kTmpType;
            void* pTmp = arOther.kValue.p;
            arOther.kValue.p = kValue.p;
            kValue.p = pTmp;
            return *this;
        }

    private:
        void Cleanup();
        void Assign(const Variable& arOther);

        TypeInfo kType;   // 00
        union
        {
            int i;
            unsigned int u;
            float f;
            bool b;
            void* p;
        } kValue;         // 08
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize);
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

inline Actor* AsActor(TESObjectREFR* apRef) { return apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0; }

// BSScript::Internal::CreateVarFromValue<Actor>
BSScript::Variable BSScript_Internal_CreateVarFromValue_Actor_BGSGameScriptBasicEventHandler(Actor* apValue, BSScript::IVirtualMachine& arVM);

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (BSScript_Variable_QNoneValue_noneVar), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();

// stand-in for the event the handler forwards (two references)
struct ActorPairEvent
{
    TESObjectREFR* pRef00;   // 00
    TESObjectREFR* pRef08;   // 08
};

// stand-in for the owner whose virtual machine the lambda uses
struct EventHandlerOwner
{
    uint8_t pad000[0x218];
    BSScript::IVirtualMachine* pVM;   // 218
};

// the lambda's closure: captures the event and the owner by reference
struct EventArgsLambda
{
    bool lambda_0bc91e0e_operator_call(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const;

    const ActorPairEvent& rEvent;
    EventHandlerOwner& rOwner;
};

// src: PC_PDB_2019 0x14145f030 (lambda in BGSGameScriptBasicEventHandler.cpp)
bool EventArgsLambda::lambda_0bc91e0e_operator_call(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const
{
    AutoMemContext kContext(0x12);
    arArgs.SetSize(2);

    TESObjectREFR* pRef0 = rEvent.pRef08;
    if (pRef0 && AsActor(pRef0))
    {
        BSScript::Variable kVar = BSScript_Internal_CreateVarFromValue_Actor_BGSGameScriptBasicEventHandler(static_cast<Actor*>(pRef0), *rOwner.pVM);
        arArgs[0] = static_cast<BSScript::Variable&&>(kVar);
    }
    else
    {
        if (!(BSScript_Variable_QNoneValue_local_static_guard & 1))
        {
            BSScript_Variable_QNoneValue_local_static_guard |= 1;
            ::new (static_cast<void*>(&BSScript_Variable_QNoneValue_noneVar)) BSScript::Variable;
            atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
        }
        arArgs[0] = BSScript_Variable_QNoneValue_noneVar;
    }

    TESObjectREFR* pRef1 = rEvent.pRef00;
    if (pRef1 && AsActor(pRef1))
    {
        BSScript::Variable kVar = BSScript_Internal_CreateVarFromValue_Actor_BGSGameScriptBasicEventHandler(static_cast<Actor*>(pRef1), *rOwner.pVM);
        arArgs[1] = static_cast<BSScript::Variable&&>(kVar);
    }
    else
    {
        if (!(BSScript_Variable_QNoneValue_local_static_guard & 1))
        {
            BSScript_Variable_QNoneValue_local_static_guard |= 1;
            ::new (static_cast<void*>(&BSScript_Variable_QNoneValue_noneVar)) BSScript::Variable;
            atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
        }
        arArgs[1] = BSScript_Variable_QNoneValue_noneVar;
    }
    return true;
}
}   // namespace ns_lambda_0bc91e0e_operator_call

// @f4 0x14145f220
namespace ns_lambda_2111e863_operator_call {
struct _14145f220_VM;
struct Variable;

struct TypeInfo
{
    union
    {
        uint32_t rawType;
        uint64_t data;
    };
};

struct _14145f220_Variable_14145f220
{
    void Swap(_14145f220_Variable_14145f220& other)
    {
        std::swap(type, other.type);
        std::swap(value, other.value);
    }

    TypeInfo type;    // 0x00
    uint64_t value;   // 0x08
};

struct ResultSlots
{
    _14145f220_Variable_14145f220 first;    // 0x00
    _14145f220_Variable_14145f220 second;   // 0x10
};

struct ResultBuffer
{
    uint64_t unk00;
    ResultSlots* slots;   // 0x08
};

struct VMOwner
{
    uint8_t pad00[0x218];
    _14145f220_VM* vm;              // 0x218
};

struct Sources
{
    uint64_t unk00;
    void* firstObject;              // 0x08
    void* secondObject;             // 0x10
};

struct Functor
{
    Sources* sources;     // 0x00
    VMOwner* owner;       // 0x08
};

extern __declspec(thread) int32_t etMemContextS_2;  // this thread's allocation context

void BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(ResultBuffer* results, int32_t count);
void BSScript_Variable_Cleanup(Variable* variable);
_14145f220_Variable_14145f220* BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptBasicEventHandler(_14145f220_Variable_14145f220* out, void* object, _14145f220_VM* vm);

struct ContextScope
{
    ContextScope(int32_t context)
    {
        previous = etMemContextS_2;
        etMemContextS_2 = context;
    }

    ~ContextScope() { etMemContextS_2 = previous; }

    int32_t previous;
};

bool lambda_2111e863_operator_call(Functor* functor, ResultBuffer* results)
{
    ContextScope scope(0x12);
    BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(results, 2);

    _14145f220_Variable_14145f220 bound;
    BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptBasicEventHandler(&bound, functor->sources->firstObject, functor->owner->vm);
    bound.Swap(results->slots->first);
    BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(&bound));

    BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptBasicEventHandler(&bound, functor->sources->secondObject, functor->owner->vm);
    bound.Swap(results->slots->second);
    BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(&bound));

    return true;
}
}   // namespace ns_lambda_2111e863_operator_call

// @f4 0x14145f340
namespace ns_lambda_cf63525a_operator_call {
struct FuncBase {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard {
    ~SmallBufGuard() {}
};

struct ScrapFunc {
    void* storage[3];
    FuncBase* impl;

    ScrapFunc() : impl(0) {}
    ScrapFunc(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard() : SmallBufGuard());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase*>(storage);
    }
    ~ScrapFunc() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern void* sOnCellLoadEventC;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t std_Func_impl_vftable_21;
    extern uint8_t BSScript_ZeroFunctionArguments;
}

struct HandlePolicy {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr {
    CallbackObj* ptr;
    SmartPtr() : ptr(0) {}
    ~SmartPtr() {
        CallbackObj* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form {
    uint8_t pad00[0x10];
    uint32_t formFlags;
    uint8_t pad14[0x06];
    uint8_t formType;
};

struct Inner {
    uint8_t pad00[0x1f8];
    void* vm;
    uint8_t pad200[0x08];
    HandlePolicy* handlePolicy;
};

struct Visitor {
    Inner* owner;

    uint32_t Visit(Form* form);
};

// Dispatches a Papyrus event for non-deleted forms visited during iteration.
// src: PC_PDB_2019 0x14145f340
uint32_t Visitor::Visit(Form* form) {
    if (form && !((uint8_t)(form->formFlags >> 5) & 1)) {
        uint64_t handle = owner->handlePolicy->GetHandleForObject(form->formType, form);
        ScrapFunc filterFunc;
        ScrapFunc argFunc(&std_Func_impl_vftable_21, &BSScript_ZeroFunctionArguments);
        SmartPtr callback;
        GameVM_SendEventToObjectAndRelated(owner->vm, handle, &sOnCellLoadEventC, &argFunc, &filterFunc, &callback);
    }
    return 1;
}
}   // namespace ns_lambda_cf63525a_operator_call

// @f4 0x14145fec0
#pragma push_macro("EVENT_STATE_SLOTS")
namespace ns_lambda_ebb41638_operator_call {
namespace BSScript
{
class IVirtualMachine;

// src: PC_PDB_2019 (class), reasoned name (raw type field)
class TypeInfo
{
    uint64_t rawType;
};

// src: PC_PDB_2019 (class and Cleanup), reasoned names (fields)
class Variable
{
public:
    ~Variable() { Cleanup(); }

    Variable& operator=(Variable&& other)
    {
        std::swap(other.type, type);
        std::swap(other.data, data);
        return *this;
    }

private:
    void Cleanup();

    TypeInfo type;
    uint64_t data;
};
}

// src: PC_PDB_2019 (class and SetSize)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t size);
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

// src: RTTI
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: RTTI (form factory types and their numeric IDs)
enum FormType : uint8_t
{
    kEnchantment = 24,
    kSpell = 25,
    kIngredient = 33,
    kAlchemyItem = 48
};

// src: modding community (form layout), PC_PDB_2019 (lookup)
class TESForm
{
public:
    virtual ~TESForm();
    static TESForm* GetFormByNumericID(uint32_t formID);

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFlags;
    FormType formType;
};

class TESObjectREFR;

// src: RTTI (event type), reasoned names (fields)
struct TESSpellCastEvent
{
    TESObjectREFR* caster;
    uint32_t spellFormID;
};

// src: RTTI (class), reasoned name (script virtual machine field)
class GameVM
{
#define EVENT_STATE_SLOTS uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
#undef EVENT_STATE_SLOTS
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;

public:
    BSScript::IVirtualMachine* virtualMachine;
};

BSScript::Variable BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptBasicEventHandler(TESForm* form, BSScript::IVirtualMachine& vm);

// src: PC_PDB_2019 (class), reasoned name (saved context field)
class AutoMemContext
{
public:
    explicit AutoMemContext(uint32_t context) : previousContext(etMemContextS_2)
    {
        etMemContextS_2 = context;
    }

    ~AutoMemContext() { etMemContextS_2 = previousContext; }

private:
    uint32_t previousContext;
};

// src: RTTI (closure class), reasoned names (captures)
class lambda_ebb4163806b7c3891829b7867c6fae15
{
public:
    bool operator()(BSScrapArray<BSScript::Variable>& arArgs) const;

private:
    const TESSpellCastEvent& event;
    GameVM* gameVM;
};

// src: PC_PDB_2019 0x14145fec0
bool lambda_ebb4163806b7c3891829b7867c6fae15::operator()(
    BSScrapArray<BSScript::Variable>& arArgs) const
{
    AutoMemContext context(18);

    TESForm* spell = nullptr;
    if (event.spellFormID != 0)
    {
        spell = TESForm::GetFormByNumericID(event.spellFormID);
        switch (spell->formType)
        {
        case kEnchantment:
        case kSpell:
        case kIngredient:
        case kAlchemyItem:
            break;
        default:
            spell = nullptr;
            break;
        }
    }

    arArgs.SetSize(1);
    BSScript::Variable argument = BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptBasicEventHandler(spell, *gameVM->virtualMachine);
    arArgs[0] = std::move(argument);

    return true;
}
}   // namespace ns_lambda_ebb41638_operator_call
#pragma pop_macro("EVENT_STATE_SLOTS")

// @f4 0x141460460
namespace ns_lambda_88f19725_operator_call {
struct _141461560_VM;
struct Variable;

struct TypeInfo
{
    union
    {
        uint32_t rawType;
        uint64_t data;
    };
};

struct _141461560_Variable
{
    void Swap(_141461560_Variable& other)
    {
        std::swap(type, other.type);
        std::swap(value, other.value);
    }

    TypeInfo type;    // 0x00
    uint64_t value;   // 0x08
};

struct ResultSlots
{
    _141461560_Variable first;    // 0x00
    _141461560_Variable second;   // 0x10
};

struct ResultBuffer
{
    uint64_t unk00;
    ResultSlots* slots;   // 0x08
};

struct VMOwner
{
    uint8_t pad00[0x218];
    _141461560_VM* vm;              // 0x218
};

struct Sources
{
    uint64_t unk00;
    void* firstObject;              // 0x08
    void* secondObject;             // 0x10
};

struct Functor
{
    Sources* sources;     // 0x00
    VMOwner* owner;       // 0x08
};

extern __declspec(thread) int32_t etMemContextS_2;  // this thread's allocation context

void BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(ResultBuffer* results, int32_t count);
void BSScript_Variable_Cleanup(Variable* variable);
_141461560_Variable* BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptBasicEventHandler(_141461560_Variable* out, void* object, _141461560_VM* vm);
_141461560_Variable* BindScriptObject(_141461560_Variable* out, void* object, _141461560_VM* vm);

struct ContextScope
{
    ContextScope(int32_t context)
    {
        previous = etMemContextS_2;
        etMemContextS_2 = context;
    }

    ~ContextScope() { etMemContextS_2 = previous; }

    int32_t previous;
};

bool lambda_88f19725_operator_call(Functor* functor, ResultBuffer* results)
{
    ContextScope scope(0x12);
    BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(results, 2);

    _141461560_Variable bound;
    BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptBasicEventHandler(&bound, functor->sources->firstObject, functor->owner->vm);
    bound.Swap(results->slots->first);
    BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(&bound));

    BindScriptObject(&bound, functor->sources->secondObject, functor->owner->vm);
    bound.Swap(results->slots->second);
    BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(&bound));

    return true;
}
}   // namespace ns_lambda_88f19725_operator_call

// @f4 0x141460a70
namespace ns_BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptBasicEventHandler {
struct _141460a70_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _141460a70_TypePtr {
    _141460a70_TypeInfo* ptr;
    _141460a70_TypePtr() : ptr(0) {}
    ~_141460a70_TypePtr() {
        _141460a70_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _141460a70_VarType {
    union {
        uint64_t raw64;
        uint32_t raw;
    };
};

struct _141460a70_Variable {
    _141460a70_VarType type;
    uint64_t value;
};

struct _141460a70_Policy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct _141460a70_VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _141460a70_TypeInfo** out);
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22();
    virtual bool CreateObject(void* namePtr, void** outObj);
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30();
    virtual bool FindBoundObject(void* handle, const char* name, uint32_t a, void** outObj, bool b);
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50();
    virtual _141460a70_Policy* GetPolicy();
};

extern "C" {
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
_141460a70_VarType* BSScript_TypeInfo_ctor_BSScriptTypeInfo(_141460a70_VarType* out, _141460a70_TypePtr* ptr, bool arr);
uint8_t* BSScript_TypeInfo_GetObjectTypeInfo(_141460a70_VarType* vt);
const char* BSFixedString_QString(void* p);
void BSScript_Internal_BindCObject_TESForm_BGSGameScriptBasicEventHandler(void** objPtr, void* obj, _141460a70_Policy* pol, _141460a70_VM* vm);
_141460a70_VarType* BSScript_TypeInfo_ctor_BSScript_ObjectTypeInfo_bool(_141460a70_VarType* out, uint8_t* info, bool arr);
void BSScript_Variable_Cleanup(_141460a70_Variable* v);
void BSScript_Variable_FromObject_BSScriptVariable(_141460a70_Variable* dst, void** objPtr);
int BSScript_Object_DecRef(void* p);
void BSScript_Object_dtor(void* p);
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct _141460a70_ObjPtr {
    void* ptr;
    _141460a70_ObjPtr() : ptr(0) {}
    ~_141460a70_ObjPtr() {
        void* p = ptr;
        if (p && BSScript_Object_DecRef(p) == 0) {
            BSScript_Object_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

static inline void InitType(_141460a70_VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar(_141460a70_Variable* v, const _141460a70_VarType& t) {
    _141460a70_Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    BSScript_Variable_Cleanup(&old);
}

// Binds a script object of VM type 0x0 and stores it in the output variable.
// src: reasoned name
_141460a70_Variable* BindScriptObject(_141460a70_Variable* out, void* obj, _141460a70_VM* vm) {
    InitType(&out->type);
    out->value = 0;
    if (obj) {
        _141460a70_VarType vt;
        {
            _141460a70_TypePtr tp;
            _141460a70_VarType tmp;
            _141460a70_VarType def;
            _141460a70_VarType* p;
            if (vm->ResolveType(0x0, &tp.ptr)) {
                p = BSScript_TypeInfo_ctor_BSScriptTypeInfo(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = BSScript_TypeInfo_GetObjectTypeInfo(&vt);
        _141460a70_ObjPtr objPtr;
        void* handle = vm->GetPolicy()->GetHandle(0x0, obj);
        const char* clsName = BSFixedString_QString(info + 0x10);
        if (!vm->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                BSScript_Internal_BindCObject_TESForm_BGSGameScriptBasicEventHandler(&objPtr.ptr, obj, vm->GetPolicy(), vm);
            }
        }
        if (objPtr.ptr) {
            _141460a70_VarType tmp2;
            ResetVar(out, *BSScript_TypeInfo_ctor_BSScript_ObjectTypeInfo_bool(&tmp2, info, false));
            BSScript_Variable_FromObject_BSScriptVariable(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace ns_BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptBasicEventHandler

// @f4 0x141461100
namespace ns_BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptBasicEventHandler {
struct _141461100_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _141461100_TypePtr {
    _141461100_TypeInfo* ptr;
    _141461100_TypePtr() : ptr(0) {}
    ~_141461100_TypePtr() {
        _141461100_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _141461100_VarType {
    union {
        uint64_t raw64;
        uint32_t raw;
    };
};

struct _141461100_Variable {
    _141461100_VarType type;
    uint64_t value;
};

struct _141461100_Policy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct _141461100_VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _141461100_TypeInfo** out);
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22();
    virtual bool CreateObject(void* namePtr, void** outObj);
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30();
    virtual bool FindBoundObject(void* handle, const char* name, uint32_t a, void** outObj, bool b);
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50();
    virtual _141461100_Policy* GetPolicy();
};

extern "C" {
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
_141461100_VarType* BSScript_TypeInfo_ctor_BSScriptTypeInfo(_141461100_VarType* out, _141461100_TypePtr* ptr, bool arr);
uint8_t* BSScript_TypeInfo_GetObjectTypeInfo(_141461100_VarType* vt);
const char* BSFixedString_QString(void* p);
void BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptBasicEventHandler(void** objPtr, void* obj, _141461100_Policy* pol, _141461100_VM* vm);
_141461100_VarType* BSScript_TypeInfo_ctor_BSScript_ObjectTypeInfo_bool(_141461100_VarType* out, uint8_t* info, bool arr);
void BSScript_Variable_Cleanup(_141461100_Variable* v);
void BSScript_Variable_FromObject_BSScriptVariable(_141461100_Variable* dst, void** objPtr);
int BSScript_Object_DecRef(void* p);
void BSScript_Object_dtor(void* p);
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct _141461100_ObjPtr {
    void* ptr;
    _141461100_ObjPtr() : ptr(0) {}
    ~_141461100_ObjPtr() {
        void* p = ptr;
        if (p && BSScript_Object_DecRef(p) == 0) {
            BSScript_Object_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

static inline void InitType(_141461100_VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar(_141461100_Variable* v, const _141461100_VarType& t) {
    _141461100_Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    BSScript_Variable_Cleanup(&old);
}

// Binds a script object of VM type 0x40 and stores it in the output variable.
// src: reasoned name
_141461100_Variable* BindScriptObject(_141461100_Variable* out, void* obj, _141461100_VM* vm) {
    InitType(&out->type);
    out->value = 0;
    if (obj) {
        _141461100_VarType vt;
        {
            _141461100_TypePtr tp;
            _141461100_VarType tmp;
            _141461100_VarType def;
            _141461100_VarType* p;
            if (vm->ResolveType(0x40, &tp.ptr)) {
                p = BSScript_TypeInfo_ctor_BSScriptTypeInfo(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = BSScript_TypeInfo_GetObjectTypeInfo(&vt);
        _141461100_ObjPtr objPtr;
        void* handle = vm->GetPolicy()->GetHandle(0x40, obj);
        const char* clsName = BSFixedString_QString(info + 0x10);
        if (!vm->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptBasicEventHandler(&objPtr.ptr, obj, vm->GetPolicy(), vm);
            }
        }
        if (objPtr.ptr) {
            _141461100_VarType tmp2;
            ResetVar(out, *BSScript_TypeInfo_ctor_BSScript_ObjectTypeInfo_bool(&tmp2, info, false));
            BSScript_Variable_FromObject_BSScriptVariable(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace ns_BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptBasicEventHandler

// @f4 0x141461330
namespace ns_BSScript_Internal_CreateVarFromValue_ActorValueInfo_BGSGameScriptBasicEventHandler {
struct _141461330_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _141461330_TypePtr {
    _141461330_TypeInfo* ptr;
    _141461330_TypePtr() : ptr(0) {}
    ~_141461330_TypePtr() {
        _141461330_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _141461330_VarType {
    union {
        uint64_t raw64;
        uint32_t raw;
    };
};

struct _141461330_Variable {
    _141461330_VarType type;
    uint64_t value;
};

struct _141461330_Policy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct _141461330_VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _141461330_TypeInfo** out);
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22();
    virtual bool CreateObject(void* namePtr, void** outObj);
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30();
    virtual bool FindBoundObject(void* handle, const char* name, uint32_t a, void** outObj, bool b);
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50();
    virtual _141461330_Policy* GetPolicy();
};

extern "C" {
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
_141461330_VarType* BSScript_TypeInfo_ctor_BSScriptTypeInfo(_141461330_VarType* out, _141461330_TypePtr* ptr, bool arr);
uint8_t* BSScript_TypeInfo_GetObjectTypeInfo(_141461330_VarType* vt);
const char* BSFixedString_QString(void* p);
void BSScript_Internal_BindCObject_ActorValueInfo_BGSGameScriptBasicEventHandler(void** objPtr, void* obj, _141461330_Policy* pol, _141461330_VM* vm);
_141461330_VarType* BSScript_TypeInfo_ctor_BSScript_ObjectTypeInfo_bool(_141461330_VarType* out, uint8_t* info, bool arr);
void BSScript_Variable_Cleanup(_141461330_Variable* v);
void BSScript_Variable_FromObject_BSScriptVariable(_141461330_Variable* dst, void** objPtr);
int BSScript_Object_DecRef(void* p);
void BSScript_Object_dtor(void* p);
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct _141461330_ObjPtr {
    void* ptr;
    _141461330_ObjPtr() : ptr(0) {}
    ~_141461330_ObjPtr() {
        void* p = ptr;
        if (p && BSScript_Object_DecRef(p) == 0) {
            BSScript_Object_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

static inline void InitType(_141461330_VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar(_141461330_Variable* v, const _141461330_VarType& t) {
    _141461330_Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    BSScript_Variable_Cleanup(&old);
}

// Binds a script object of VM type 0x62 and stores it in the output variable.
// src: reasoned name
_141461330_Variable* BindScriptObject(_141461330_Variable* out, void* obj, _141461330_VM* vm) {
    InitType(&out->type);
    out->value = 0;
    if (obj) {
        _141461330_VarType vt;
        {
            _141461330_TypePtr tp;
            _141461330_VarType tmp;
            _141461330_VarType def;
            _141461330_VarType* p;
            if (vm->ResolveType(0x62, &tp.ptr)) {
                p = BSScript_TypeInfo_ctor_BSScriptTypeInfo(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = BSScript_TypeInfo_GetObjectTypeInfo(&vt);
        _141461330_ObjPtr objPtr;
        void* handle = vm->GetPolicy()->GetHandle(0x62, obj);
        const char* clsName = BSFixedString_QString(info + 0x10);
        if (!vm->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                BSScript_Internal_BindCObject_ActorValueInfo_BGSGameScriptBasicEventHandler(&objPtr.ptr, obj, vm->GetPolicy(), vm);
            }
        }
        if (objPtr.ptr) {
            _141461330_VarType tmp2;
            ResetVar(out, *BSScript_TypeInfo_ctor_BSScript_ObjectTypeInfo_bool(&tmp2, info, false));
            BSScript_Variable_FromObject_BSScriptVariable(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace ns_BSScript_Internal_CreateVarFromValue_ActorValueInfo_BGSGameScriptBasicEventHandler

// @f4 0x141461560
namespace ns_BSScript_Internal_CreateVarFromValue_BGSKeyword_BGSGameScriptBasicEventHandler {
struct _141461560_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _141461560_TypePtr {
    _141461560_TypeInfo* ptr;
    _141461560_TypePtr() : ptr(0) {}
    ~_141461560_TypePtr() {
        _141461560_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _141461560_VarType {
    union {
        uint64_t raw64;
        uint32_t raw;
    };
};

struct _141461560_Variable {
    _141461560_VarType type;
    uint64_t value;
};

struct _141461560_Policy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct _141461560_VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _141461560_TypeInfo** out);
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22();
    virtual bool CreateObject(void* namePtr, void** outObj);
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30();
    virtual bool FindBoundObject(void* handle, const char* name, uint32_t a, void** outObj, bool b);
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50();
    virtual _141461560_Policy* GetPolicy();
};

extern "C" {
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
_141461560_VarType* BSScript_TypeInfo_ctor_BSScriptTypeInfo(_141461560_VarType* out, _141461560_TypePtr* ptr, bool arr);
uint8_t* BSScript_TypeInfo_GetObjectTypeInfo(_141461560_VarType* vt);
const char* BSFixedString_QString(void* p);
void BSScript_Internal_BindCObject_BGSKeyword_BGSGameScriptBasicEventHandler(void** objPtr, void* obj, _141461560_Policy* pol, _141461560_VM* vm);
_141461560_VarType* BSScript_TypeInfo_ctor_BSScript_ObjectTypeInfo_bool(_141461560_VarType* out, uint8_t* info, bool arr);
void BSScript_Variable_Cleanup(_141461560_Variable* v);
void BSScript_Variable_FromObject_BSScriptVariable(_141461560_Variable* dst, void** objPtr);
int BSScript_Object_DecRef(void* p);
void BSScript_Object_dtor(void* p);
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct _141461560_ObjPtr {
    void* ptr;
    _141461560_ObjPtr() : ptr(0) {}
    ~_141461560_ObjPtr() {
        void* p = ptr;
        if (p && BSScript_Object_DecRef(p) == 0) {
            BSScript_Object_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

static inline void InitType(_141461560_VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar(_141461560_Variable* v, const _141461560_VarType& t) {
    _141461560_Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    BSScript_Variable_Cleanup(&old);
}

// Binds a script object of VM type 0x4 and stores it in the output variable.
// src: reasoned name
_141461560_Variable* BindScriptObject(_141461560_Variable* out, void* obj, _141461560_VM* vm) {
    InitType(&out->type);
    out->value = 0;
    if (obj) {
        _141461560_VarType vt;
        {
            _141461560_TypePtr tp;
            _141461560_VarType tmp;
            _141461560_VarType def;
            _141461560_VarType* p;
            if (vm->ResolveType(0x4, &tp.ptr)) {
                p = BSScript_TypeInfo_ctor_BSScriptTypeInfo(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = BSScript_TypeInfo_GetObjectTypeInfo(&vt);
        _141461560_ObjPtr objPtr;
        void* handle = vm->GetPolicy()->GetHandle(0x4, obj);
        const char* clsName = BSFixedString_QString(info + 0x10);
        if (!vm->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                BSScript_Internal_BindCObject_BGSKeyword_BGSGameScriptBasicEventHandler(&objPtr.ptr, obj, vm->GetPolicy(), vm);
            }
        }
        if (objPtr.ptr) {
            _141461560_VarType tmp2;
            ResetVar(out, *BSScript_TypeInfo_ctor_BSScript_ObjectTypeInfo_bool(&tmp2, info, false));
            BSScript_Variable_FromObject_BSScriptVariable(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace ns_BSScript_Internal_CreateVarFromValue_BGSKeyword_BGSGameScriptBasicEventHandler

// @f4 0x141464ee0
namespace ns_TESObjectCELL_ForEachReference_lambda_cf63525a {
void BSSpinLock_Lock(BSSpinLock* lock, int spinCount);
int lambda_cf63525a_operator_call(void* context, void* item);

struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct LockedContainer {
    char field_00[0x70];
    ItemArray items;
    char field_88[0x38];
    BSSpinLock lock;
};

struct SpinLockGuard {
    BSSpinLock* lock;

    SpinLockGuard(BSSpinLock* target) : lock(target)
    {
        BSSpinLock_Lock(lock, 0);
    }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

// Calls a function on each element, last to first, while it keeps returning one.
int TESObjectCELL_ForEachReference_lambda_cf63525a(LockedContainer* container, void* context)
{
    SpinLockGuard guard(&container->lock);
    int result = 1;
    for (int64_t index = static_cast<int>(container->items.base.size) - 1; index >= 0 && result == 1; --index) {
        void* item = static_cast<void**>(container->items.allocator.data)[index];
        result = lambda_cf63525a_operator_call(context, item);
    }
    return result;
}
}   // namespace ns_TESObjectCELL_ForEachReference_lambda_cf63525a

// @f4 0x141467c50
namespace ns_GameScript_SingleSimpleArgument_bool_operator_call {
// src: PDB 1.10.155
extern unsigned tls_index;
extern __declspec(thread) int etMemContextS_2;

extern unsigned int BSScript_TypeInfo_GetRawType(const void* typeInfo);
extern void BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(void* array, unsigned int newSize);
extern void BSScript_Variable_Cleanup(void* variable);

struct AllocationTagScope
{
    int saved;
    AllocationTagScope(int tag) throw() : saved(etMemContextS_2) { etMemContextS_2 = tag; }
    ~AllocationTagScope() throw() { etMemContextS_2 = saved; }
};

struct BSScript_TypeInfo {
    union {
        void* pComplexTypeInfo;
        uint32_t eRawType;
    } uData;

    BSScript_TypeInfo(uint32_t rawType = 0) {
        uData.pComplexTypeInfo = 0;
        uData.eRawType = rawType;
    }

    uint32_t GetRawType() const {
        return BSScript_TypeInfo_GetRawType(this);
    }
};

struct BSScript_Variable {
    BSScript_TypeInfo VarType;
    uint64_t uiValue;

    void Swap(BSScript_Variable& other) {
        BSScript_TypeInfo tempType = VarType;
        VarType = other.VarType;
        other.VarType = tempType;

        uint64_t tempVal = uiValue;
        uiValue = other.uiValue;
        other.uiValue = tempVal;
    }
};

template <typename T>
struct TypeTraits;

template <>
struct TypeTraits<bool> {
    static BSScript_Variable* CreateVarFromValue(BSScript_Variable* result, bool value) {
        result->VarType = BSScript_TypeInfo(5);
        result->uiValue = 0;
        if (result->VarType.GetRawType() == 5) {
            result->uiValue = value ? 1 : 0;
        }
        return result;
    }
};

struct BSScrapArray_Variable {
    void* pScrapHeap;
    BSScript_Variable* pBuffer;
    uint32_t uiAllocSize;
    uint32_t pad14;
    uint32_t size;
};

namespace GameScript {
    template <typename T>
    struct SingleSimpleArgument {
        const T TheValue;
        void* rVM;

        bool operator()(BSScrapArray_Variable& arArgs);
    };
}

// GameScript::SingleSimpleArgument<bool>::operator()  // src: PDB 1.10.155
bool GameScript::SingleSimpleArgument<bool>::operator()(BSScrapArray_Variable& arArgs)
{
    AllocationTagScope scope(18);

    BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(&arArgs, 1);

    BSScript_Variable var;
    TypeTraits<bool>::CreateVarFromValue(&var, TheValue);

    var.Swap(arArgs.pBuffer[0]);

    BSScript_Variable_Cleanup(&var);

    return true;
}
}   // namespace ns_GameScript_SingleSimpleArgument_bool_operator_call
