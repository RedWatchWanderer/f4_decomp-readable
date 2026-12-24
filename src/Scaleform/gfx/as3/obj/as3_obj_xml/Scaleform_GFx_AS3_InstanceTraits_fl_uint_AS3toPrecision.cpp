#include "f4_common.h"

struct CheckResult {
    bool Result;
};

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;
};

struct ASString {
    ASStringNode* pNode;
    __forceinline ASString(ASStringNode* n) : pNode(n) {
        pNode->RefCount++;
    }
    __forceinline ~ASString();
};

struct VMError {
    int32_t ID;
    uint32_t pad04;
    ASStringNode* pMessageNode;
    __forceinline ~VMError();
};

struct StringDataPtr {
    const char* pStr;
    size_t Size;
};

struct LocalValue {
    uint8_t pad00[0x10];
    union {
        int32_t VInt;
        uint32_t VUint;
        double VNumber;
    };
};

struct StringManagerHolder {
    uint8_t pad00[0x208];
    void* pStringManager;
};

struct LocalVM {
    uint8_t pad00[0x10];
    StringManagerHolder* pStringManagerHolder;
};

struct LocalDoubleFormatter {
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

    __forceinline LocalDoubleFormatter(double v);
    __forceinline ~LocalDoubleFormatter();
};

extern "C" {
extern void* Scaleform_String_InitStruct_vftable[];
CheckResult* __fastcall Scaleform_GFx_AS3_Value_Convert2UInt32(const LocalValue* self, CheckResult* ret, uint32_t* out);
void __fastcall Scaleform_DoubleFormatter_ctor(LocalDoubleFormatter* self, double v);
StringDataPtr* __fastcall Scaleform_DoubleFormatter_GetResult(const LocalDoubleFormatter* self, StringDataPtr* ret);
size_t __fastcall Scaleform_DoubleFormatter_GetSize(const LocalDoubleFormatter* self);
ASStringNode* __fastcall Scaleform_GFx_ASStringManager_CreateStringNode_char_uint64_2(void* mgr, const char* str, size_t len);
void __fastcall Scaleform_GFx_AS3_Value_Assign_ASString(LocalValue* dst, const ASString* str);
void __fastcall Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);
void __fastcall Scaleform_Formatter_dtor(LocalDoubleFormatter* self);
VMError* __fastcall Scaleform_GFx_AS3_VM_Error_ctor(VMError* err, int32_t id, LocalVM* vm);
void __fastcall Scaleform_GFx_AS3_VM_ThrowRangeError(LocalVM* vm, const VMError* err);
}

__forceinline ASString::~ASString() {
    ASStringNode* n = pNode;
    if (--n->RefCount == 0) {
        Scaleform_GFx_ASStringNode_ReleaseNode(n);
    }
}

__forceinline VMError::~VMError() {
    ASStringNode* n = pMessageNode;
    if (--n->RefCount == 0) {
        Scaleform_GFx_ASStringNode_ReleaseNode(n);
    }
}

__forceinline LocalDoubleFormatter::LocalDoubleFormatter(double v) {
    Scaleform_DoubleFormatter_ctor(this, v);
}

__forceinline LocalDoubleFormatter::~LocalDoubleFormatter() {
    numericVtable = Scaleform_String_InitStruct_vftable;
    Scaleform_Formatter_dtor(this);
}

// Formats a unsigned 32-bit integer AS3 value using DoubleFormatter for toPrecision and assigns the resulting string.
// src: PC_PDB_2019 0x14217e0c0
void AS3toPrecision_uint(const void* ti, LocalVM* vm, const LocalValue* _this, LocalValue* result, uint32_t argc, const LocalValue* argv) {
    (void)ti;
    uint32_t precision = 0;
    if (argc > 0) {
        CheckResult cr;
        if (!Scaleform_GFx_AS3_Value_Convert2UInt32(&argv[0], &cr, &precision)->Result) {
            return;
        }
    }
    if (precision >= 1 && precision <= 21) {
        LocalDoubleFormatter f((double)_this->VUint);
        f.Type = 2;
        f.Precision = precision;
        typedef void (__fastcall *ConvertFn)(void*);
        ((ConvertFn)f.vtable[3])(&f);
        StringDataPtr res;
        StringDataPtr* r = Scaleform_DoubleFormatter_GetResult(&f, &res);
        StringManagerHolder* holder = vm->pStringManagerHolder;
        const char* pStr = r->pStr;
        size_t len = Scaleform_DoubleFormatter_GetSize(&f);
        void* mgr = holder->pStringManager;
        ASStringNode* node = Scaleform_GFx_ASStringManager_CreateStringNode_char_uint64_2(mgr, pStr, len);
        ASString str(node);
        Scaleform_GFx_AS3_Value_Assign_ASString(result, &str);
    } else {
        VMError err;
        Scaleform_GFx_AS3_VM_ThrowRangeError(vm, Scaleform_GFx_AS3_VM_Error_ctor(&err, 0x3ea, vm));
    }
}


