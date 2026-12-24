#include "f4_common.h"

struct CheckResult_142155fd0 {
    bool Result;
};

struct ASStringNode_142155fd0 {
    uint8_t pad00[0x18];
    uint32_t RefCount;
};

struct ASString_142155fd0 {
    ASStringNode_142155fd0* pNode;
    __forceinline ASString_142155fd0(ASStringNode_142155fd0* n) : pNode(n) {
        pNode->RefCount++;
    }
    __forceinline ~ASString_142155fd0();
};

struct VMError_142155fd0 {
    int32_t ID;
    uint32_t pad04;
    ASStringNode_142155fd0* pMessageNode;
    __forceinline ~VMError_142155fd0();
};

struct StringDataPtr_142155fd0 {
    const char* pStr;
    size_t Size;
};

struct Value_142155fd0 {
    uint8_t pad00[0x10];
    union {
        int32_t VInt;
        uint32_t VUint;
        double VNumber;
    };
};

struct StringManagerHolder_142155fd0 {
    uint8_t pad00[0x208];
    void* pStringManager;
};

struct VM_142155fd0 {
    uint8_t pad00[0x10];
    StringManagerHolder_142155fd0* pStringManagerHolder;
};

struct DoubleFormatter_142155fd0 {
    void** vtable;
    uint8_t pad08[0x10];
    void* numericVtable;
    uint32_t Precision : 5;
    uint32_t padFlags : 27;
    uint8_t pad24[0x0c];
    uint32_t Type;
    uint32_t pad34;
    double Value;
    uint64_t pad40;
    char buf[0x15c];

    __forceinline DoubleFormatter_142155fd0(double v);
    __forceinline ~DoubleFormatter_142155fd0();
};

extern "C" {
extern void* Scaleform_String_InitStruct_vftable[];
CheckResult_142155fd0* __fastcall Scaleform_GFx_AS3_Value_Convert2UInt32(const Value_142155fd0* self, CheckResult_142155fd0* ret, uint32_t* out);
void __fastcall Scaleform_DoubleFormatter_ctor(DoubleFormatter_142155fd0* self, double v);
StringDataPtr_142155fd0* __fastcall Scaleform_DoubleFormatter_GetResult(const DoubleFormatter_142155fd0* self, StringDataPtr_142155fd0* ret);
size_t __fastcall Scaleform_DoubleFormatter_GetSize(const DoubleFormatter_142155fd0* self);
ASStringNode_142155fd0* __fastcall Scaleform_GFx_ASStringManager_CreateStringNode_char_u_int64(void* mgr, const char* str, size_t len);
void __fastcall Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_ASString(Value_142155fd0* dst, const ASString_142155fd0* str);
void __fastcall Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode_142155fd0* node);
void __fastcall Scaleform_Formatter_dtor(DoubleFormatter_142155fd0* self);
VMError_142155fd0* __fastcall Scaleform_GFx_AS3_VM_Error_ctor(VMError_142155fd0* err, int32_t id, VM_142155fd0* vm);
void __fastcall Scaleform_GFx_AS3_VM_ThrowRangeError(VM_142155fd0* vm, const VMError_142155fd0* err);
}

__forceinline ASString_142155fd0::~ASString_142155fd0() {
    ASStringNode_142155fd0* n = pNode;
    if (--n->RefCount == 0) {
        Scaleform_GFx_ASStringNode_ReleaseNode(n);
    }
}

__forceinline VMError_142155fd0::~VMError_142155fd0() {
    ASStringNode_142155fd0* n = pMessageNode;
    if (--n->RefCount == 0) {
        Scaleform_GFx_ASStringNode_ReleaseNode(n);
    }
}

__forceinline DoubleFormatter_142155fd0::DoubleFormatter_142155fd0(double v) {
    Scaleform_DoubleFormatter_ctor(this, v);
}

__forceinline DoubleFormatter_142155fd0::~DoubleFormatter_142155fd0() {
    numericVtable = Scaleform_String_InitStruct_vftable;
    Scaleform_Formatter_dtor(this);
}

// Formats a signed 32-bit integer AS3 value using DoubleFormatter for toExponential and assigns the resulting string.
// src: PC_PDB_2019 0x142155fd0
void AS3toExponential_int_142155fd0(const void* ti, VM_142155fd0* vm, const Value_142155fd0* _this, Value_142155fd0* result, uint32_t argc, const Value_142155fd0* argv) {
    (void)ti;
    uint32_t precision = 0;
    if (argc > 0) {
        CheckResult_142155fd0 cr;
        if (!Scaleform_GFx_AS3_Value_Convert2UInt32(&argv[0], &cr, &precision)->Result) {
            return;
        }
    }
    if (precision <= 20) {
        DoubleFormatter_142155fd0 f((double)_this->VInt);
        f.Type = 1;
        f.Precision = precision;
        typedef void (__fastcall *ConvertFn)(void*);
        ((ConvertFn)f.vtable[3])(&f);
        StringDataPtr_142155fd0 res;
        StringDataPtr_142155fd0* r = Scaleform_DoubleFormatter_GetResult(&f, &res);
        StringManagerHolder_142155fd0* holder = vm->pStringManagerHolder;
        const char* pStr = r->pStr;
        size_t len = Scaleform_DoubleFormatter_GetSize(&f);
        void* mgr = holder->pStringManager;
        ASStringNode_142155fd0* node = Scaleform_GFx_ASStringManager_CreateStringNode_char_u_int64(mgr, pStr, len);
        ASString_142155fd0 str(node);
        Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_ASString(result, &str);
    } else {
        VMError_142155fd0 err;
        Scaleform_GFx_AS3_VM_ThrowRangeError(vm, Scaleform_GFx_AS3_VM_Error_ctor(&err, 0x3ea, vm));
    }
}


