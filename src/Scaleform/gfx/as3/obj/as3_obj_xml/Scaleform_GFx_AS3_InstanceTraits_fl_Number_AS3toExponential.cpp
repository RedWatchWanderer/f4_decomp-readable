#include "f4_common.h"

struct CheckResult_142159030 {
    bool Result;
};

struct ASStringNode_142159030 {
    uint8_t pad00[0x18];
    uint32_t RefCount;
};

struct ASString_142159030 {
    ASStringNode_142159030* pNode;
    __forceinline ASString_142159030(ASStringNode_142159030* n) : pNode(n) {
        pNode->RefCount++;
    }
    __forceinline ~ASString_142159030();
};

struct VMError_142159030 {
    int32_t ID;
    uint32_t pad04;
    ASStringNode_142159030* pMessageNode;
    __forceinline ~VMError_142159030();
};

struct StringDataPtr_142159030 {
    const char* pStr;
    size_t Size;
};

struct Value_142159030 {
    uint8_t pad00[0x10];
    union {
        int32_t VInt;
        uint32_t VUint;
        double VNumber;
    };
};

struct StringManagerHolder_142159030 {
    uint8_t pad00[0x208];
    void* pStringManager;
};

struct VM_142159030 {
    uint8_t pad00[0x10];
    StringManagerHolder_142159030* pStringManagerHolder;
};

struct DoubleFormatter_142159030 {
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

    __forceinline DoubleFormatter_142159030(double v);
    __forceinline ~DoubleFormatter_142159030();
};

extern "C" {
extern void* Scaleform_String_InitStruct_vftable[];
CheckResult_142159030* __fastcall Scaleform_GFx_AS3_Value_Convert2UInt32(const Value_142159030* self, CheckResult_142159030* ret, uint32_t* out);
void __fastcall Scaleform_DoubleFormatter_ctor(DoubleFormatter_142159030* self, double v);
StringDataPtr_142159030* __fastcall Scaleform_DoubleFormatter_GetResult(const DoubleFormatter_142159030* self, StringDataPtr_142159030* ret);
size_t __fastcall Scaleform_DoubleFormatter_GetSize(const DoubleFormatter_142159030* self);
ASStringNode_142159030* __fastcall Scaleform_GFx_ASStringManager_CreateStringNode_char_u_int64(void* mgr, const char* str, size_t len);
void __fastcall Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_ASString(Value_142159030* dst, const ASString_142159030* str);
void __fastcall Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode_142159030* node);
void __fastcall Scaleform_Formatter_dtor(DoubleFormatter_142159030* self);
VMError_142159030* __fastcall Scaleform_GFx_AS3_VM_Error_ctor(VMError_142159030* err, int32_t id, VM_142159030* vm);
void __fastcall Scaleform_GFx_AS3_VM_ThrowRangeError(VM_142159030* vm, const VMError_142159030* err);
}

__forceinline ASString_142159030::~ASString_142159030() {
    ASStringNode_142159030* n = pNode;
    if (--n->RefCount == 0) {
        Scaleform_GFx_ASStringNode_ReleaseNode(n);
    }
}

__forceinline VMError_142159030::~VMError_142159030() {
    ASStringNode_142159030* n = pMessageNode;
    if (--n->RefCount == 0) {
        Scaleform_GFx_ASStringNode_ReleaseNode(n);
    }
}

__forceinline DoubleFormatter_142159030::DoubleFormatter_142159030(double v) {
    Scaleform_DoubleFormatter_ctor(this, v);
}

__forceinline DoubleFormatter_142159030::~DoubleFormatter_142159030() {
    numericVtable = Scaleform_String_InitStruct_vftable;
    Scaleform_Formatter_dtor(this);
}

// Formats a floating point number AS3 value using DoubleFormatter for toExponential and assigns the resulting string.
// src: PC_PDB_2019 0x142159030
void AS3toExponential_Number_142159030(const void* ti, VM_142159030* vm, const Value_142159030* _this, Value_142159030* result, uint32_t argc, const Value_142159030* argv) {
    (void)ti;
    uint32_t precision = 0;
    if (argc > 0) {
        CheckResult_142159030 cr;
        if (!Scaleform_GFx_AS3_Value_Convert2UInt32(&argv[0], &cr, &precision)->Result) {
            return;
        }
    }
    if (precision <= 20) {
        DoubleFormatter_142159030 f(_this->VNumber);
        f.Type = 1;
        f.Precision = precision;
        typedef void (__fastcall *ConvertFn)(void*);
        ((ConvertFn)f.vtable[3])(&f);
        StringDataPtr_142159030 res;
        StringDataPtr_142159030* r = Scaleform_DoubleFormatter_GetResult(&f, &res);
        StringManagerHolder_142159030* holder = vm->pStringManagerHolder;
        const char* pStr = r->pStr;
        size_t len = Scaleform_DoubleFormatter_GetSize(&f);
        void* mgr = holder->pStringManager;
        ASStringNode_142159030* node = Scaleform_GFx_ASStringManager_CreateStringNode_char_u_int64(mgr, pStr, len);
        ASString_142159030 str(node);
        Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_ASString(result, &str);
    } else {
        VMError_142159030 err;
        Scaleform_GFx_AS3_VM_ThrowRangeError(vm, Scaleform_GFx_AS3_VM_Error_ctor(&err, 0x3ea, vm));
    }
}


