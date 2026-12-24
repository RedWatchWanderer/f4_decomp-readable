// Functions of game/script/bindings/BGSInputEnableLayerBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "Setting.h"

// @f4 0x1413cfe20
namespace ns_GameScript_st_InputEnableLayer_Create {
namespace BSScript { class IVirtualMachine; }

class BSInputEnableLayer {
public:
    unsigned int DecRef();
};

extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern const char BSInputEnableManager_DebugNameFunctor_lambda_3f645720_vftable;

void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
void MemoryManager_Deallocate(void* manager, void* address, bool aligned);

template <class T>
class IntrusivePointer {
public:
    IntrusivePointer() : object(0) {}

    ~IntrusivePointer() {
        T* current = object;
        if (current && current->DecRef() == 0) {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, current, false);
        }
    }

    T* get() const { return object; }

private:
    T* object;
};

struct StackNameCapture {
    const unsigned int& stackID;
};

struct StackNameFunctor {
    explicit StackNameFunctor(const StackNameCapture& capture)
        : dispatchTable(&BSInputEnableManager_DebugNameFunctor_lambda_3f645720_vftable), capture(capture) {}

    const void* dispatchTable;
    const StackNameCapture& capture;
};

class BSInputEnableManager {
public:
    bool AllocateNewLayerImpl(IntrusivePointer<BSInputEnableLayer>& layer, const StackNameFunctor& name);
};

extern BSInputEnableManager* BSTSingletonSDMBase_pinstanceS_20;

namespace GameScript {
class HandlePolicy {
public:
    virtual ~HandlePolicy();
    virtual void Release();
    virtual void GetHandleType();
    virtual void IsHandleType();
    virtual void IsHandleObjectAvailable();
    virtual void EmptyHandle();
    virtual void ResolveHandle();
    virtual uint64_t GetHandleForObject(uint32_t type, BSInputEnableLayer* layer);

    void TemporaryPersistHandle(uint64_t handle);
};

struct VirtualMachine {
    uint8_t scriptState[0x1e0];
    HandlePolicy handlePolicy;
};

extern VirtualMachine* BSTSingletonSDMBase_pinstanceS_45;

namespace {
// src: PC_PDB_2019 0x1413cfe20
BSInputEnableLayer* st_InputEnableLayer_Create(BSScript::IVirtualMachine* virtualMachine, unsigned int auiStackID, void* scriptContext)
{
    StackNameCapture capture = { auiStackID };
    StackNameFunctor name(capture);
    IntrusivePointer<BSInputEnableLayer> layer;
    BSTSingletonSDMBase_pinstanceS_20->AllocateNewLayerImpl(layer, name);

    if (layer.get()) {
        VirtualMachine* machine = BSTSingletonSDMBase_pinstanceS_45;
        const uint64_t handle = machine->handlePolicy.GetHandleForObject(0xa4, layer.get());
        machine->handlePolicy.TemporaryPersistHandle(handle);
    }
    return layer.get();
}
}
}
}   // namespace ns_GameScript_st_InputEnableLayer_Create

// @f4 0x1413d3410
namespace ns_BSScript_TypeTraits_QTypeInfo_BGSInputEnableLayerBindings {
struct _1413d3410_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _1413d3410_TypePtr {
    _1413d3410_TypeInfo* ptr;
    _1413d3410_TypePtr() : ptr(0) {}
    ~_1413d3410_TypePtr() {
        _1413d3410_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _1413d3410_VM {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _1413d3410_TypeInfo** out);
};

struct _1413d3410_VarType {
    uint32_t raw;
    uint32_t pad;
};

extern "C" _1413d3410_VarType* BSScript_TypeInfo_ctor_BSScriptTypeInfo(_1413d3410_VarType* out, _1413d3410_TypePtr* ptr, bool arr);

// Resolves script object type 0xa4 with fallback to raw type 1.
// src: reasoned name
_1413d3410_VarType* ResolveScriptVarType(_1413d3410_VarType* out, _1413d3410_VM* vm) {
    _1413d3410_TypePtr tp;
    _1413d3410_VarType tmp;
    _1413d3410_VarType def;
    _1413d3410_VarType* p;
    if (vm->ResolveType(0xa4, &tp.ptr)) {
        p = BSScript_TypeInfo_ctor_BSScriptTypeInfo(&tmp, &tp, false);
    } else {
        *(uint64_t*)&def = 0;
        def.raw = 1;
        p = &def;
    }
    *out = *p;
    return out;
}
}   // namespace ns_BSScript_TypeTraits_QTypeInfo_BGSInputEnableLayerBindings

// @f4 0x1413d34b0
namespace ns_BSScript_TypeTraits_QTypeInfo_BGSInputEnableLayerBindings_2 {
struct _1413d34b0_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _1413d34b0_TypePtr {
    _1413d34b0_TypeInfo* ptr;
    _1413d34b0_TypePtr() : ptr(0) {}
    ~_1413d34b0_TypePtr() {
        _1413d34b0_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _1413d34b0_VM {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _1413d34b0_TypeInfo** out);
};

struct _1413d34b0_VarType {
    uint32_t raw;
    uint32_t pad;
};

extern "C" _1413d34b0_VarType* BSScript_TypeInfo_ctor_BSScriptTypeInfo(_1413d34b0_VarType* out, _1413d34b0_TypePtr* ptr, bool arr);

// Resolves script object type 0xa4 with fallback to raw type 1.
// src: reasoned name
_1413d34b0_VarType* ResolveScriptVarType(_1413d34b0_VarType* out, _1413d34b0_VM* vm) {
    _1413d34b0_TypePtr tp;
    _1413d34b0_VarType tmp;
    _1413d34b0_VarType def;
    _1413d34b0_VarType* p;
    if (vm->ResolveType(0xa4, &tp.ptr)) {
        p = BSScript_TypeInfo_ctor_BSScriptTypeInfo(&tmp, &tp, false);
    } else {
        *(uint64_t*)&def = 0;
        def.raw = 1;
        p = &def;
    }
    *out = *p;
    return out;
}
}   // namespace ns_BSScript_TypeTraits_QTypeInfo_BGSInputEnableLayerBindings_2
