// Functions of game/script/BGSGameScriptArgumentHelpers in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "TESObjectREFR.h"
#include "BSFixedString.h"

// @f4 0x1412c5df0
namespace ns_BSScript_Internal_CreateVarFromValue_Actor_BGSGameScriptArgumentHelpers {
struct _1412c5df0_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _1412c5df0_TypePtr {
    _1412c5df0_TypeInfo* ptr;
    _1412c5df0_TypePtr() : ptr(0) {}
    ~_1412c5df0_TypePtr() {
        _1412c5df0_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _1412c5df0_VarType {
    union {
        uint64_t raw64;
        uint32_t raw;
    };
};

struct _1412c5df0_Variable {
    _1412c5df0_VarType type;
    uint64_t value;
};

struct _1412c5df0_Policy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct _1412c5df0_VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _1412c5df0_TypeInfo** out);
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
    virtual _1412c5df0_Policy* GetPolicy();
};

extern "C" {
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
_1412c5df0_VarType* BSScript_TypeInfo_ctor_BSScriptTypeInfo(_1412c5df0_VarType* out, _1412c5df0_TypePtr* ptr, bool arr);
uint8_t* BSScript_TypeInfo_GetObjectTypeInfo(_1412c5df0_VarType* vt);
const char* BSFixedString_QString(void* p);
void BSScript_Internal_BindCObject_Actor_BGSGameScriptArgumentHelpers(void** objPtr, void* obj, _1412c5df0_Policy* pol, _1412c5df0_VM* vm);
_1412c5df0_VarType* BSScript_TypeInfo_ctor_BSScript_ObjectTypeInfo_bool(_1412c5df0_VarType* out, uint8_t* info, bool arr);
void BSScript_Variable_Cleanup(_1412c5df0_Variable* v);
void BSScript_Variable_FromObject_BSScriptVariable(_1412c5df0_Variable* dst, void** objPtr);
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

struct _1412c5df0_ObjPtr {
    void* ptr;
    _1412c5df0_ObjPtr() : ptr(0) {}
    ~_1412c5df0_ObjPtr() {
        void* p = ptr;
        if (p && BSScript_Object_DecRef(p) == 0) {
            BSScript_Object_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

static inline void InitType(_1412c5df0_VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar(_1412c5df0_Variable* v, const _1412c5df0_VarType& t) {
    _1412c5df0_Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    BSScript_Variable_Cleanup(&old);
}

// Binds a script object of VM type 0x41 and stores it in the output variable.
// src: reasoned name
_1412c5df0_Variable* BindScriptObject(_1412c5df0_Variable* out, void* obj, _1412c5df0_VM* vm) {
    InitType(&out->type);
    out->value = 0;
    if (obj) {
        _1412c5df0_VarType vt;
        {
            _1412c5df0_TypePtr tp;
            _1412c5df0_VarType tmp;
            _1412c5df0_VarType def;
            _1412c5df0_VarType* p;
            if (vm->ResolveType(0x41, &tp.ptr)) {
                p = BSScript_TypeInfo_ctor_BSScriptTypeInfo(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = BSScript_TypeInfo_GetObjectTypeInfo(&vt);
        _1412c5df0_ObjPtr objPtr;
        void* handle = vm->GetPolicy()->GetHandle(0x41, obj);
        const char* clsName = BSFixedString_QString(info + 0x10);
        if (!vm->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                BSScript_Internal_BindCObject_Actor_BGSGameScriptArgumentHelpers(&objPtr.ptr, obj, vm->GetPolicy(), vm);
            }
        }
        if (objPtr.ptr) {
            _1412c5df0_VarType tmp2;
            ResetVar(out, *BSScript_TypeInfo_ctor_BSScript_ObjectTypeInfo_bool(&tmp2, info, false));
            BSScript_Variable_FromObject_BSScriptVariable(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace ns_BSScript_Internal_CreateVarFromValue_Actor_BGSGameScriptArgumentHelpers

// @f4 0x1412c6340
namespace ns_BSScript_TypeTraits_Actor_QTypeInfo_BGSGameScriptArgumentHelpers {
struct _1412c6340_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _1412c6340_TypePtr {
    _1412c6340_TypeInfo* ptr;
    _1412c6340_TypePtr() : ptr(0) {}
    ~_1412c6340_TypePtr() {
        _1412c6340_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _1412c6340_VM {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _1412c6340_TypeInfo** out);
};

struct _1412c6340_VarType {
    uint32_t raw;
    uint32_t pad;
};

extern "C" _1412c6340_VarType* BSScript_TypeInfo_ctor_BSScriptTypeInfo(_1412c6340_VarType* out, _1412c6340_TypePtr* ptr, bool arr);

// Resolves script object type 0x41 with fallback to raw type 1.
// src: reasoned name
_1412c6340_VarType* ResolveScriptVarType(_1412c6340_VarType* out, _1412c6340_VM* vm) {
    _1412c6340_TypePtr tp;
    _1412c6340_VarType tmp;
    _1412c6340_VarType def;
    _1412c6340_VarType* p;
    if (vm->ResolveType(0x41, &tp.ptr)) {
        p = BSScript_TypeInfo_ctor_BSScriptTypeInfo(&tmp, &tp, false);
    } else {
        *(uint64_t*)&def = 0;
        def.raw = 1;
        p = &def;
    }
    *out = *p;
    return out;
}
}   // namespace ns_BSScript_TypeTraits_Actor_QTypeInfo_BGSGameScriptArgumentHelpers

// @f4 0x1412c63c0
namespace ns_BSScript_TypeTraits_TESObjectREFR_QTypeInfo_BGSGameScriptArgumentHelpers {
struct _1412c63c0_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _1412c63c0_TypePtr {
    _1412c63c0_TypeInfo* ptr;
    _1412c63c0_TypePtr() : ptr(0) {}
    ~_1412c63c0_TypePtr() {
        _1412c63c0_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _1412c63c0_VM {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _1412c63c0_TypeInfo** out);
};

struct _1412c63c0_VarType {
    uint32_t raw;
    uint32_t pad;
};

extern "C" _1412c63c0_VarType* BSScript_TypeInfo_ctor_BSScriptTypeInfo(_1412c63c0_VarType* out, _1412c63c0_TypePtr* ptr, bool arr);

// Resolves script object type 0x40 with fallback to raw type 1.
// src: reasoned name
_1412c63c0_VarType* ResolveScriptVarType(_1412c63c0_VarType* out, _1412c63c0_VM* vm) {
    _1412c63c0_TypePtr tp;
    _1412c63c0_VarType tmp;
    _1412c63c0_VarType def;
    _1412c63c0_VarType* p;
    if (vm->ResolveType(0x40, &tp.ptr)) {
        p = BSScript_TypeInfo_ctor_BSScriptTypeInfo(&tmp, &tp, false);
    } else {
        *(uint64_t*)&def = 0;
        def.raw = 1;
        p = &def;
    }
    *out = *p;
    return out;
}
}   // namespace ns_BSScript_TypeTraits_TESObjectREFR_QTypeInfo_BGSGameScriptArgumentHelpers
