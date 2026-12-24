#include "f4_common.h"

struct CheckResult_14217d820 {
    bool Result;
};

struct ASStringNode_14217d820 {
    uint8_t pad00[0x18];
    uint32_t RefCount;
};

struct ASString_14217d820 {
    ASStringNode_14217d820* pNode;
    __forceinline ASString_14217d820(ASStringNode_14217d820* n) : pNode(n) {
        pNode->RefCount++;
    }
    __forceinline ~ASString_14217d820();
};

struct VMError_14217d820 {
    int32_t ID;
    uint32_t pad04;
    ASStringNode_14217d820* pMessageNode;
    __forceinline ~VMError_14217d820();
};

struct StringDataPtr_14217d820 {
    const char* pStr;
    size_t Size;
};

struct Value_14217d820 {
    uint8_t pad00[0x10];
    union {
        int32_t VInt;
        uint32_t VUint;
        double VNumber;
    };
};

struct StringManagerHolder_14217d820 {
    uint8_t pad00[0x208];
    void* pStringManager;
};

struct VM_14217d820 {
    uint8_t pad00[0x10];
    StringManagerHolder_14217d820* pStringManagerHolder;
};

struct DoubleFormatter_14217d820 {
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

    __forceinline DoubleFormatter_14217d820(double v);
    __forceinline ~DoubleFormatter_14217d820();
};

extern "C" {
extern void* Scaleform_String_InitStruct_vftable[];
CheckResult_14217d820* __fastcall Scaleform_GFx_AS3_Value_Convert2UInt32(const Value_14217d820* self, CheckResult_14217d820* ret, uint32_t* out);
void __fastcall Scaleform_DoubleFormatter_ctor(DoubleFormatter_14217d820* self, double v);
StringDataPtr_14217d820* __fastcall Scaleform_DoubleFormatter_GetResult(const DoubleFormatter_14217d820* self, StringDataPtr_14217d820* ret);
size_t __fastcall Scaleform_DoubleFormatter_GetSize(const DoubleFormatter_14217d820* self);
ASStringNode_14217d820* __fastcall Scaleform_GFx_ASStringManager_CreateStringNode_char_u_int64(void* mgr, const char* str, size_t len);
void __fastcall Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_ASString(Value_14217d820* dst, const ASString_14217d820* str);
void __fastcall Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode_14217d820* node);
void __fastcall Scaleform_Formatter_dtor(DoubleFormatter_14217d820* self);
VMError_14217d820* __fastcall Scaleform_GFx_AS3_VM_Error_ctor(VMError_14217d820* err, int32_t id, VM_14217d820* vm);
void __fastcall Scaleform_GFx_AS3_VM_ThrowRangeError(VM_14217d820* vm, const VMError_14217d820* err);
}

__forceinline ASString_14217d820::~ASString_14217d820() {
    ASStringNode_14217d820* n = pNode;
    if (--n->RefCount == 0) {
        Scaleform_GFx_ASStringNode_ReleaseNode(n);
    }
}

__forceinline VMError_14217d820::~VMError_14217d820() {
    ASStringNode_14217d820* n = pMessageNode;
    if (--n->RefCount == 0) {
        Scaleform_GFx_ASStringNode_ReleaseNode(n);
    }
}

__forceinline DoubleFormatter_14217d820::DoubleFormatter_14217d820(double v) {
    Scaleform_DoubleFormatter_ctor(this, v);
}

__forceinline DoubleFormatter_14217d820::~DoubleFormatter_14217d820() {
    numericVtable = Scaleform_String_InitStruct_vftable;
    Scaleform_Formatter_dtor(this);
}

// Formats a floating point number AS3 value using DoubleFormatter for toFixed and assigns the resulting string.
// src: PC_PDB_2019 0x14217d820
void AS3toFixed_Number_14217d820(const void* ti, VM_14217d820* vm, const Value_14217d820* _this, Value_14217d820* result, uint32_t argc, const Value_14217d820* argv) {
    (void)ti;
    uint32_t precision = 0;
    if (argc > 0) {
        CheckResult_14217d820 cr;
        if (!Scaleform_GFx_AS3_Value_Convert2UInt32(&argv[0], &cr, &precision)->Result) {
            return;
        }
    }
    if (precision <= 20) {
        DoubleFormatter_14217d820 f(_this->VNumber);
        f.Type = 0;
        f.Precision = precision;
        typedef void (__fastcall *ConvertFn)(void*);
        ((ConvertFn)f.vtable[3])(&f);
        StringDataPtr_14217d820 res;
        StringDataPtr_14217d820* r = Scaleform_DoubleFormatter_GetResult(&f, &res);
        StringManagerHolder_14217d820* holder = vm->pStringManagerHolder;
        const char* pStr = r->pStr;
        size_t len = Scaleform_DoubleFormatter_GetSize(&f);
        void* mgr = holder->pStringManager;
        ASStringNode_14217d820* node = Scaleform_GFx_ASStringManager_CreateStringNode_char_u_int64(mgr, pStr, len);
        ASString_14217d820 str(node);
        Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_ASString(result, &str);
    } else {
        VMError_14217d820 err;
        Scaleform_GFx_AS3_VM_ThrowRangeError(vm, Scaleform_GFx_AS3_VM_Error_ctor(&err, 0x3ea, vm));
    }
}


