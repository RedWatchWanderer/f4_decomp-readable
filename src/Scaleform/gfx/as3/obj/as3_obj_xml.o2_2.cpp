// Functions of Scaleform/gfx/as3/obj/as3_obj_xml in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <new>
#include <stdarg.h>
#include <math.h>
#include <intrin.h>
#include <atomic>

// @f4 0x142185a90
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_EqualsInternal {
namespace Scaleform {

// src: PC_PDB_2019 array type; capacity follows the size.
struct ArrayDefaultPolicy
{
    size_t Capacity;
};

// src: PC_PDB_2019 type of the XML element arrays.
template <class T, int Stat, class Policy>
class ArrayLH
{
public:
    const T& operator[](size_t index) const { return Data[index]; }
    size_t GetSize() const { return Size; }
    const T* GetDataPtr() const { return Data; }

private:
    T* Data;
    size_t Size;
    Policy PolicyData;
};

namespace GFx {

struct ASStringNode;

// src: PC_PDB_2019 type name; equality compares interned string nodes.
class ASString
{
public:
    bool operator==(const ASString& other) const { return pNode == other.pNode; }

private:
    ASStringNode* pNode;
};

namespace AS3 {

class Traits;
class VM;

// src: reasoned names for the common object state preceding the XML fields.
class Object
{
public:
    virtual ~Object();

private:
    Object* pNext;
    Object* pPrev;
    uintptr_t RefCount;
    VM* pVM;
    Traits* pTraits;
    Object* pPrototype;
    void* pDynamicSlots;
};

// src: PC_PDB_2019 enum type; values inferred from the comparison paths.
enum Boolean3
{
    Boolean3_Undefined,
    Boolean3_True,
    Boolean3_False
};

// src: PC_PDB_2019 pointer type in the XML layouts.
template <class T>
class SPtr
{
public:
    T* GetPtr() const { return pObject; }
    T& operator*() const { return *pObject; }

private:
    T* pObject;
};

// src: PC_PDB_2019 return type of AbstractEqual.
class CheckResult
{
public:
    explicit CheckResult(bool succeeded) : Succeeded(succeeded) {}

private:
    bool Succeeded;
};

// src: PC_PDB_2019 member names; type and weak-reference masks identify retained values.
class Value
{
public:
    Value() : Flags(0), pWeakProxy(0) {}

    ~Value()
    {
        const uint32_t flags = Flags;
        const int kind = flags & KindMask;
        if (kind > LastPrimitiveKind)
        {
            const unsigned char weakRef = static_cast<unsigned char>(flags >> WeakRefShift);
            if (weakRef & 1)
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }

    void AssignUnsafe(Object* object) throw(); // Q14: These operations use the runtime's nonthrowing path.

private:
    enum
    {
        LastPrimitiveKind = 9,
        KindMask = 0x1f,
        WeakRefShift = 9
    };

    void ReleaseWeakRef() throw(); // Q14: These operations use the runtime's nonthrowing path.
    void ReleaseInternal() throw(); // Q14: These operations use the runtime's nonthrowing path.

    uint32_t Flags;
    void* pWeakProxy;
    uint64_t ValueData;
    uint64_t ExtraData;
};

CheckResult AbstractEqual(bool& result, const Value& left, const Value& right) throw(); // Q14: These operations use the runtime's nonthrowing path.

namespace Instances {
namespace fl {

// src: PC_PDB_2019 XML base class.
class Object : public AS3::Object
{
};

// src: PC_PDB_2019 type name; namespace equality compares the URI and kind.
class Namespace
{
public:
    bool operator==(const Namespace& other) const
    {
        return Uri == other.Uri && ((Flags ^ other.Flags) & KindMask) == 0;
    }

private:
    enum { KindMask = 0xf };

    virtual ~Namespace();

    Namespace* pNext;
    Namespace* pPrev;
    uintptr_t RefCount;
    VM* pVM;
    unsigned char Flags;
    unsigned UriHash;
    void* pFactory;
    ASString Uri;
};

// src: PC_PDB_2019 layout
class XML : public Object
{
public:
    virtual Boolean3 EqualsInternal(const XML& other);

protected:
    ASString Text;
    SPtr<XML> Parent;
};

// src: PC_PDB_2019 type name; content equality compares the name, namespace and text.
class XMLAttr : public XML
{
public:
    bool operator==(const XMLAttr& other) const
    {
        return Text == other.Text &&
               ((!Ns.GetPtr() && Ns.GetPtr() == other.Ns.GetPtr()) ||
                (Ns.GetPtr() && other.Ns.GetPtr() && *Ns == *other.Ns)) &&
               Data == other.Data;
    }

private:
    SPtr<Namespace> Ns;
    ASString Data;
};

// src: PC_PDB_2019 layout
class XMLElement : public XML
{
public:
    virtual Boolean3 EqualsInternal(const XML& other);

private:
    SPtr<Namespace> Ns;
    ArrayLH<SPtr<Namespace>, 2, ArrayDefaultPolicy> Namespaces;
    ArrayLH<SPtr<XMLAttr>, 2, ArrayDefaultPolicy> Attrs;
    ArrayLH<SPtr<XML>, 2, ArrayDefaultPolicy> Children;
};

// src: PC_PDB_2019 0x142185a90
Boolean3 XMLElement::EqualsInternal(const XML& other)
{
    Boolean3 result = XML::EqualsInternal(other);
    if (result == Boolean3_Undefined)
    {
        const XMLElement& element = static_cast<const XMLElement&>(other);
        if (!(*Ns == *element.Ns))
            return Boolean3_False;

        const size_t attrCount = Attrs.GetSize();
        if (attrCount != element.Attrs.GetSize())
            return Boolean3_False;
        const size_t childCount = Children.GetSize();
        if (childCount != element.Children.GetSize())
            return Boolean3_False;

        for (size_t index = 0; index < attrCount; ++index)
        {
            const XMLAttr& attr = *Attrs[index];
            bool found = false;
            for (size_t match = 0; match < attrCount; ++match)
            {
                if (attr == *element.Attrs[match])
                {
                    found = true;
                    break;
                }
            }

            if (!found)
                return Boolean3_False;
        }

        for (size_t childIndex = 0; childIndex < childCount; ++childIndex)
        {
            bool equal;
            {
                Value right;
                right.AssignUnsafe(element.Children[childIndex].GetPtr());
                Value left;
                left.AssignUnsafe(Children[childIndex].GetPtr());
                AbstractEqual(equal, left, right);
            }
            if (!equal)
                return Boolean3_False;
        }

        result = Boolean3_True;
    }
    return result;

}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_EqualsInternal

// @f4 0x142185c90
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLProcInstr_EqualsInternal {
namespace Scaleform { namespace GFx { namespace AS3 {
enum Boolean3 { undefined3, true3, false3 };
namespace Instances { namespace fl {
class XML {
public:
    virtual ~XML();
    virtual Boolean3 EqualsInternal(const XML& other);
};
class XMLProcInstr : public XML {
public:
    virtual Boolean3 EqualsInternal(const XML& other);
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    void* Target;   // 50 (ASString node)
};
}}
}}}

// src: PC_PDB_2019 0x142185c90
Scaleform::GFx::AS3::Boolean3 Scaleform::GFx::AS3::Instances::fl::XMLProcInstr::EqualsInternal(const XML& other) {
    Boolean3 result = XML::EqualsInternal(other);
    if (result == undefined3)
        result = Target == static_cast<const XMLProcInstr&>(other).Target ? true3 : false3;
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLProcInstr_EqualsInternal

// @f4 0x142185cd0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_EscapeAttributeValue {
struct TextBuffer
{
    const char* data;
    uint8_t unk08[0x18];
    uint32_t length;
};

struct TextHolder
{
    TextBuffer* text;
};

struct XmlOutput;

uint32_t Scaleform_UTF8Util_DecodeNextChar_Advance0(const char** position);
void Scaleform_StringBuffer_AppendString_char_int64(XmlOutput* output, const char* entity, uint32_t length);
void Scaleform_StringBuffer_AppendChar(XmlOutput* output, uint32_t codepoint);

void Scaleform_GFx_AS3_Instances_fl_XML_EscapeAttributeValue(XmlOutput* output, TextHolder* source)
{
    const TextBuffer* text = source->text;
    const char* position = text->data;
    const char* end = position + text->length;

    while (position < end)
    {
        uint32_t codepoint = Scaleform_UTF8Util_DecodeNextChar_Advance0(&position);
        switch (codepoint)
        {
        case 9:
            Scaleform_StringBuffer_AppendString_char_int64(output, "&#x9;", 5);
            break;
        case 10:
            Scaleform_StringBuffer_AppendString_char_int64(output, "&#xA;", 5);
            break;
        case 13:
            Scaleform_StringBuffer_AppendString_char_int64(output, "&#xD;", 5);
            break;
        case 60:
            Scaleform_StringBuffer_AppendString_char_int64(output, "&lt;", 4);
            break;
        case 34:
            Scaleform_StringBuffer_AppendString_char_int64(output, "&quot;", 6);
            break;
        case 39:
            Scaleform_StringBuffer_AppendString_char_int64(output, "&apos;", 6);
            break;
        case 38:
            Scaleform_StringBuffer_AppendString_char_int64(output, "&amp;", 5);
            break;
        default:
            Scaleform_StringBuffer_AppendChar(output, codepoint);
            break;
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_EscapeAttributeValue

// @f4 0x142185e50
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_EscapeElementValue {
namespace Scaleform {

class StringBuffer
{
public:
    void AppendChar(unsigned long uchar);
    void AppendString(const char* putf8str, long long lenInBytes = -1);
};

namespace UTF8Util {
unsigned long DecodeNextChar_Advance0(const char** putf8Buffer);
}

namespace GFx {

struct ASStringNode
{
    const char* pData;
    char pad08[0x18];
    unsigned long Size;
};

class ASConstString
{
public:
    ASStringNode* pNode;
};

class ASString : public ASConstString
{
};

namespace AS3 { namespace Instances { namespace fl {

class XML
{
public:
    static void EscapeElementValue(StringBuffer& buf, const ASString& v);
};

}}}}}

// src: PC_PDB_2019 0x142185e50
void Scaleform::GFx::AS3::Instances::fl::XML::EscapeElementValue(Scaleform::StringBuffer& buf, const Scaleform::GFx::ASString& v)
{
    const char* psrc = v.pNode->pData;
    const char* pend = psrc + v.pNode->Size;
    while (psrc < pend)
    {
        unsigned long c = Scaleform::UTF8Util::DecodeNextChar_Advance0(&psrc);
        switch (c)
        {
        case '"':
            buf.AppendString("&quot;", 6);
            break;
        case '&':
            buf.AppendString("&amp;", 5);
            break;
        case '\'':
            buf.AppendString("&apos;", 6);
            break;
        case '<':
            buf.AppendString("&lt;", 4);
            break;
        case '>':
            buf.AppendString("&gt;", 4);
            break;
        default:
            buf.AppendChar(c);
            break;
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_EscapeElementValue

// @f4 0x142185f20
namespace ns_Scaleform_GFx_AS3_Instances_CheckTypeTF_Execute {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x28];
    Object3* m28;
    uint8_t pad30[0x20];
    Object2* m50;
};

struct Object2
{
    uint8_t pad0[0x28];
    void* m28;
};

struct Object3
{
    uint8_t pad0[0x80];
    void* m80;
};

struct Object4
{
    uint8_t pad0[0x18];
    int m18;
};

struct StackObj30
{
    uint8_t pad0[0x8];
    Object4* m8;
};

extern "C" void* Scaleform_GFx_AS3_VM_Error_ctor(void*, int, void*);
extern "C" void* Scaleform_GFx_AS3_VM_GetClassTraits(void*, void*);
extern "C" bool Scaleform_GFx_AS3_ClassTraits_Traits_IsParentTypeOf(void*, void*);
extern "C" void Scaleform_GFx_AS3_VM_ThrowTypeError(void*, void*);
extern "C" void Scaleform_GFx_AS3_Instances_ThunkFunction_Execute(Object*, void*, int, void*, bool);
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(void*);

void Scaleform_GFx_AS3_Instances_CheckTypeTF_Execute(Object* apArg1, void* apArg2, int apArg3, void* apArg4, bool apArg5)
{
    StackObj30 tmp;
    Object2* dataType = apArg1->m50;
    void* value = dataType->m28;
    Object3* vmHolder = apArg1->m28;
    void* vm = vmHolder->m80;
    void* traits = Scaleform_GFx_AS3_VM_GetClassTraits(vm, apArg2);
    bool result2 = Scaleform_GFx_AS3_ClassTraits_Traits_IsParentTypeOf(value, traits);
    if (!result2)
    {
        Object3* vmHolder2 = apArg1->m28;
        void* vm2 = vmHolder2->m80;
        void* result3 = Scaleform_GFx_AS3_VM_Error_ctor(&tmp, 0x40a, vm2);
        Scaleform_GFx_AS3_VM_ThrowTypeError(vm2, result3);
        Object4* ref = tmp.m8;
        if (--ref->m18 != 0)
        {
            return;
        }
        Scaleform_GFx_ASStringNode_ReleaseNode(ref);
    }
    else
    {
        Scaleform_GFx_AS3_Instances_ThunkFunction_Execute(apArg1, apArg2, apArg3, apArg4, apArg5);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_CheckTypeTF_Execute

// @f4 0x142186310
namespace ns_Scaleform_GFx_AS3_Instances_FunctionBase_Execute {
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_Instances_FunctionBase_Execute() {
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_FunctionBase_Execute

// @f4 0x142186320
namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObject_Execute {
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_Instances_fl_GlobalObject_Execute() {
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObject_Execute

// @f4 0x1421866b0
namespace ns_Scaleform_GFx_AS3_Instances_ThunkFunction_Execute {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28;
    uint8_t pad30[0x18];
    void* m48;
};

struct Object2
{
    uint8_t pad0[0x80];
    void* m80;
};

struct ValueA
{
    uint32_t m0;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
    void* m18;
};

struct ValueB
{
    uint32_t m0;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
    void* m18;
};

extern "C" void Scaleform_GFx_AS3_Value_AddRefInternal(void*);
extern "C" void Scaleform_GFx_AS3_Value_AddRefWeakRef(void*);
extern "C" void Scaleform_GFx_AS3_VM_ExecuteInternalUnsafe(void*, void*, void*, void*, int, void*, unsigned char);
extern "C" void* Scaleform_GFx_AS3_Value_GetUndefined();
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void*);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(void*);

void Scaleform_GFx_AS3_Instances_ThunkFunction_Execute(Object* this_, void* _this, unsigned int argc, void* argv, bool discard_result)
{
    ValueB tmp;
    ValueA tmp2;
    void* thunk = this_->m48;
    tmp.m0 = 5;
    tmp.m8 = 0;
    tmp.m10 = thunk;
    void* vm = this_->m28->m80;
    ValueA* result = (ValueA*)Scaleform_GFx_AS3_Value_GetUndefined();
    tmp2.m0 = result->m0;
    tmp2.m8 = result->m8;
    tmp2.m10 = result->m10;
    tmp2.m18 = result->m18;
    uint32_t flags = result->m0;
    if ((int)(flags & 0x1f) > 9)
    {
        uint8_t shifted = (uint8_t)(flags >> 9);
        if ((shifted & 1) != 0)
        {
            Scaleform_GFx_AS3_Value_AddRefWeakRef(result);
        }
        else
        {
            Scaleform_GFx_AS3_Value_AddRefInternal(result);
        }
    }
    bool notDiscard = !discard_result;
    Scaleform_GFx_AS3_VM_ExecuteInternalUnsafe(vm, &tmp, _this, &tmp2, argc, argv, notDiscard);
    uint32_t flags2 = tmp2.m0;
    if ((int)(flags2 & 0x1f) > 9)
    {
        uint8_t shifted = (uint8_t)(flags2 >> 9);
        if ((shifted & 1) != 0)
        {
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&tmp2);
        }
        else
        {
            Scaleform_GFx_AS3_Value_ReleaseInternal(&tmp2);
        }
    }
    uint32_t flags3 = tmp.m0;
    if ((int)(flags3 & 0x1f) > 9)
    {
        uint8_t shifted = (uint8_t)(flags3 >> 9);
        if ((shifted & 1) != 0)
        {
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&tmp);
        }
        else
        {
            Scaleform_GFx_AS3_Value_ReleaseInternal(&tmp);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_ThunkFunction_Execute

// @f4 0x1421867d0
namespace ns_Scaleform_GFx_AS3_Instances_CheckTypeTF_ExecuteUnsafe {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x28];
    Object3* m28;
    uint8_t pad30[0x20];
    Object2* m50;
};

struct Object2
{
    uint8_t pad0[0x28];
    void* m28;
};

struct Object3
{
    uint8_t pad0[0x80];
    void* m80;
};

struct Object4
{
    uint8_t pad0[0x18];
    int m18;
};

struct StackObj30
{
    uint8_t pad0[0x8];
    Object4* m8;
};

extern "C" void* Scaleform_GFx_AS3_VM_GetClassTraits(void*, void*);
extern "C" unsigned char Scaleform_GFx_AS3_ClassTraits_Traits_IsParentTypeOf(void*, void*);
extern "C" void* Scaleform_GFx_AS3_VM_Error_ctor(void*, int, void*);
extern "C" void Scaleform_GFx_AS3_VM_ThrowTypeError(void*, void*);
extern "C" void Scaleform_GFx_AS3_Instances_ThunkFunction_ExecuteUnsafe(Object*, void*, void*, int, void*);
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(void*);

void Scaleform_GFx_AS3_Instances_CheckTypeTF_ExecuteUnsafe(Object* apArg1, void* apArg2, void* apArg3, int apArg4, void* apArg5)
{
    StackObj30 tmp;
    void* value = apArg1->m50->m28;
    void* vm = apArg1->m28->m80;
    void* result = Scaleform_GFx_AS3_VM_GetClassTraits(vm, apArg2);
    unsigned char result2 = Scaleform_GFx_AS3_ClassTraits_Traits_IsParentTypeOf(value, result);
    if (result2 == 0)
    {
        void* value4 = apArg1->m28->m80;
        void* result3 = Scaleform_GFx_AS3_VM_Error_ctor(&tmp, 0x40a, value4);
        Scaleform_GFx_AS3_VM_ThrowTypeError(value4, result3);
        Object4* ref = tmp.m8;
        if (--ref->m18 != 0)
        {
            return;
        }
        Scaleform_GFx_ASStringNode_ReleaseNode(ref);
    }
    else
    {
        Scaleform_GFx_AS3_Instances_ThunkFunction_ExecuteUnsafe(apArg1, apArg2, apArg3, apArg4, apArg5);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_CheckTypeTF_ExecuteUnsafe

// @f4 0x142186890
namespace ns_Scaleform_GFx_AS3_Instances_Function_ExecuteUnsafe {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    virtual void vf1();
    virtual void vf0();
    virtual void vf2();
    virtual void vf4();
    virtual void vf6();
    virtual void vf3();
    virtual void vf5();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void* vf21(void*, int, void*, unsigned char) throw();
    uint8_t pad8[0x18];
    int m20; // +0x20
    uint8_t pad24[0x4];
    Object2* m28; // +0x28
    void Scaleform_GFx_AS3_Instances_Function_ExecuteUnsafe(void* apArg2, void* apArg3, int apArg4, void* apArg5);
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0xa8];
    bool ma8; // +0xa8
};

void* Scaleform_GFx_AS3_VM_ExecuteCode(void*, int);
void* Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Object*);
void* Scaleform_GFx_AS3_Instances_FunctionBase_RetrieveResult(Object*, void*);

void Object::Scaleform_GFx_AS3_Instances_Function_ExecuteUnsafe(void* apArg2, void* apArg3, int apArg4, void* apArg5)
{
    this->vf21(apArg2, apArg4, apArg5, 0);
    if (this->m28->m80->ma8 == 0)
    {
        this->m20 = 0x8fbfffff & ((&this->m20)[0] + 1);
        Scaleform_GFx_AS3_VM_ExecuteCode((&this->m28->m80)[0], 1);
        if (!this->m28->m80->ma8)
        {
            Scaleform_GFx_AS3_Instances_FunctionBase_RetrieveResult(this, apArg3);
        }
        if ((((unsigned __int64)this) & 1) == 0 && (0x3fffff & this->m20) != 0)
        {
            auto t1 = this->m20;
            this->m20 = t1 - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(this);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_Function_ExecuteUnsafe

// @f4 0x142186940
namespace ns_Scaleform_GFx_AS3_Instances_FunctionBase_ExecuteUnsafe {
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_Instances_FunctionBase_ExecuteUnsafe() {
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_FunctionBase_ExecuteUnsafe

// @f4 0x142186950
namespace ns_Scaleform_GFx_AS3_Instances_ThunkFunction_ExecuteUnsafe {
struct StackObj40
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
};

struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28;
    uint8_t pad30[0x18];
    void* m48;
};

struct Object2
{
    uint8_t pad0[0x80];
    void* m80;
};

void Scaleform_GFx_AS3_VM_ExecuteInternalUnsafe(void*, void*, void*, void*, int, void*, unsigned char);
void Scaleform_GFx_AS3_Value_ReleaseInternal(void*);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(void*);

void Scaleform_GFx_AS3_Instances_ThunkFunction_ExecuteUnsafe(Object* apArg1, void* apArg2, void* apArg3, int apArg4, void* apArg5)
{
    StackObj40 tmp;
    Object2* value = apArg1->m28;
    tmp.m10 = apArg1->m48;
    tmp.m0 = 5;
    tmp.m8 = 0;
    Scaleform_GFx_AS3_VM_ExecuteInternalUnsafe(value->m80, &tmp, apArg2, apArg3, apArg4, apArg5, 0);
    unsigned int val = tmp.m0;
    int ty = val & 0x1f;
    if (ty > 9)
    {
        uint8_t shifted = (uint8_t)(val >> 9);
        if (shifted & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&tmp);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&tmp);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_ThunkFunction_ExecuteUnsafe

// @f4 0x1421869d0
namespace ns_Scaleform_Hash_Find_Scaleform_GFx_AS3_Object_DynAttrsKey {
void Scaleform_HashSetBase_FindAlt_Scaleform_GFx_AS3_Object_DynAttrsKey(void*, void*);

void* Scaleform_Hash_Find_Scaleform_GFx_AS3_Object_DynAttrsKey(void* apArg1, void* apArg2)
{
    Scaleform_HashSetBase_FindAlt_Scaleform_GFx_AS3_Object_DynAttrsKey(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_Hash_Find_Scaleform_GFx_AS3_Object_DynAttrsKey

// @f4 0x1421869f0
namespace ns_Scaleform_GFx_AS3_NamespaceArray_Find {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx { namespace AS3 {

class Value
{
    uint8_t unknown000[0x48];
};

bool StrictEqual(const Value& left, const Value& right);

struct NamespaceEntry
{
    uint8_t unknown000[0x38];
    const void* type;
    uint8_t unknown040[0x8];
    Value value;
};

struct NamespaceArray
{
    NamespaceEntry** entries;
    uint64_t count;
};

}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

struct Namespace
{
    uint8_t unknown000[0x38];
    const void* type;
    uint8_t unknown040[0x8];
    Value value;
};

}}}}}

bool Scaleform_GFx_AS3_NamespaceArray_Find(const Scaleform::GFx::AS3::NamespaceArray* object, const Scaleform::GFx::AS3::Instances::fl::Namespace& key)
{
    uint64_t count = object->count;
    for (uint64_t index = 0; index < count; ++index)
    {
        Scaleform::GFx::AS3::NamespaceEntry* entry = object->entries[index];
        if (entry->type == key.type && Scaleform::GFx::AS3::StrictEqual(entry->value, key.value))
            return true;
    }
    return false;
}
}   // namespace ns_Scaleform_GFx_AS3_NamespaceArray_Find

// @f4 0x142186b20
namespace ns_Scaleform_GFx_AS3_NamespaceArray_FindByPrefix {
// src: PC_PDB_2019 0x142186b20
namespace Scaleform { namespace GFx {

struct ASStringNode
{
    char pad[0x18];
    unsigned int RefCount;
    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }
};

class ASString
{
public:
    explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
    bool operator==(const ASString& str) const { return pNode == str.pNode; }
    ASStringNode* pNode;
};

namespace AS3 {

class Value
{
public:
    enum KindType { kUndefined = 0, kNamespace = 10, kObject = 12 };
    unsigned int Flags;
    void* Bonus;
    void* pValue;
    KindType GetKind() const { return (KindType)(Flags & 0x1F); }
    bool IsUndefined() const { return GetKind() == kUndefined; }
    bool IsNull() const
    {
        unsigned int k = GetKind();
        return ((k - kObject) <= 3 || k == kNamespace) && pValue == 0;
    }
    ASStringNode* GetStringNode() const { return (ASStringNode*)pValue; }
};

namespace Instances { namespace fl {
class Namespace
{
public:
    char pad[0x48];
    Value Prefix; // +0x48
    const Value& GetPrefix() const { return Prefix; }
};
} }

class NamespaceArray
{
public:
    Instances::fl::Namespace** Data;
    unsigned __int64 Size;
    unsigned __int64 Policy;
    void* pHeap;

    bool FindByPrefix(const ASString& pref) const;
};

bool NamespaceArray::FindByPrefix(const ASString& pref) const
{
    bool found = false;
    const unsigned __int64 size = Size;
    unsigned __int64 i = 0;
    do
    {
        if (i >= size)
            break;
        const Value& prefix = Data[i]->GetPrefix();
        if (!prefix.IsUndefined() && !prefix.IsNull())
            found = (ASString(prefix.GetStringNode()) == pref);
        ++i;
    } while (!found);
    return found;
}

} } }
}   // namespace ns_Scaleform_GFx_AS3_NamespaceArray_FindByPrefix

// @f4 0x142186f30
namespace ns_Scaleform_GFx_AS3_Object_FindFixedSlot_AS3_Obj_All {
// src: PC_PDB_2019 0x142186f30

namespace Scaleform
{
    namespace GFx
    {
        class ASString;

        namespace AS3
        {
            class SlotInfo;
            class Traits;

            namespace Instances
            {
                namespace fl
                {
                    class Namespace
                    {
                    };
                }
            }

            class Object;

            // The fixed-slot lookup shared by every object.
            SlotInfo const* FindFixedSlot(const Traits& traits, ASString const& name,
                                          Instances::fl::Namespace const& ns, unsigned __int64& index,
                                          Object* pObject);

            class Object
            {
            public:
                SlotInfo const* FindFixedSlot(ASString const& name, Instances::fl::Namespace const& ns,
                                             unsigned __int64& index);

            private:
                uint8_t m_reserved[0x28];
                Traits* pTraits;
            };

            // src: PC_PDB_2019 0x142186f30
            SlotInfo const* Object::FindFixedSlot(ASString const& name, Instances::fl::Namespace const& ns,
                                                 unsigned __int64& index)
            {
                return Scaleform::GFx::AS3::FindFixedSlot(*pTraits, name, ns, index, this);
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Object_FindFixedSlot_AS3_Obj_All

// @f4 0x142186f50
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_FindNamespaceByPrefix {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    const char* pData;
};

class ASString {
public:
    ASStringNode* pNode;
};

namespace AS3 {

namespace Instances {
namespace fl {
class Namespace;
}
}

class VM {
public:
    uint8_t pad0[0x1C8];
    Instances::fl::Namespace* XMLNamespace;
};

class Traits {
public:
    uint8_t pad0[0x80];
    VM* pVM;
};

namespace Instances {
namespace fl {

class XML {
public:
    uint8_t pad0[0x20];
    Traits* pTraits;
    uint8_t pad30[0x18];
    XML* Parent;

    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual Namespace* FindNamespaceByPrefix(const ASString& prefix, XML* lp) const;
};

// src: PC_PDB_2019 0x142186f50
Namespace* XML::FindNamespaceByPrefix(const ASString& prefix, XML* lp) const {
    if (Parent != lp) {
        return Parent->FindNamespaceByPrefix(prefix, lp);
    }

    if (strcmp(prefix.pNode->pData, "xml") == 0) {
        return pTraits->pVM->XMLNamespace;
    }

    return 0;
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_FindNamespaceByPrefix

// @f4 0x1421870d0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_FindNamespaceByURI {
struct Field {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void* unk180(void* arg2, void* arg3);
};

struct TextHolder {
    const uint8_t* text;
};

struct NameWrapper {
    TextHolder* holder;
};

struct Level3 {
    uint8_t unk000[0x1c8];
    void* result;
};

struct Level2 {
    uint8_t unk000[0x80];
    Level3* unk80;
};

struct Owner {
    uint8_t unk000[0x28];
    Level2* unk28;
    uint8_t unk030[0x18];
    Field* unk48;
};

extern const char* Scaleform_GFx_AS3_NS_XML;

// src: PC_PDB_2019 0x1421870d0
void* Scaleform_GFx_AS3_Instances_fl_XML_FindNamespaceByURI(Owner* owner, NameWrapper* wrapper, void* other)
{
    Field* field = owner->unk48;
    if (field != other)
        return field->unk180(wrapper, other);

    TextHolder* holder = wrapper->holder;
    const char* str2 = Scaleform_GFx_AS3_NS_XML;
    const char* str1 = (const char*)holder->text;

    if (strcmp(str1, str2) == 0)
        return owner->unk28->unk80->result;

    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_FindNamespaceByURI

// @f4 0x142187130
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_FindNamespaceByURI {
namespace Scaleform
{
template <class T>
class ArrayLH
{
public:
    T* Data;
    size_t Size;
    size_t Capacity;

    size_t GetSize() const { return Size; }
    const T& operator[](size_t index) const { return Data[index]; }
};

namespace GFx
{
struct ASStringNode
{
    const char* pData;
};

class ASConstString
{
public:
    ASStringNode* pNode;

    const char* ToCStr() const { return pNode->pData; }
    bool operator==(const ASConstString& other) const { return pNode == other.pNode; }
    bool operator==(const char* str) const { return strcmp(pNode->pData, str) == 0; }
};

class ASString : public ASConstString
{
};

namespace AS3
{
template <class T>
class SPtr
{
public:
    T* pObject;

    T* GetPtr() const { return pObject; }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
};

namespace Instances
{
namespace fl
{
class Namespace;
class XML;
}
}

class VM
{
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
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    Instances::fl::Namespace* pXMLNamespace;

    Instances::fl::Namespace* GetXMLNamespace() const { return pXMLNamespace; }
};

class Traits
{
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
    VM* pVM;

    VM& GetVM() const { return *pVM; }
};

namespace Instances
{
namespace fl
{
class Namespace
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    ASString Uri;

    const ASString& GetUri() const { return Uri; }
};

class XML
{
public:
    virtual void vfunc00();
    virtual void vfunc01();
    virtual void vfunc02();
    virtual void vfunc03();
    virtual void vfunc04();
    virtual void vfunc05();
    virtual void vfunc06();
    virtual void vfunc07();
    virtual void vfunc08();
    virtual void vfunc09();
    virtual void vfunc10();
    virtual void vfunc11();
    virtual void vfunc12();
    virtual void vfunc13();
    virtual void vfunc14();
    virtual void vfunc15();
    virtual void vfunc16();
    virtual void vfunc17();
    virtual void vfunc18();
    virtual void vfunc19();
    virtual void vfunc20();
    virtual void vfunc21();
    virtual void vfunc22();
    virtual void vfunc23();
    virtual void vfunc24();
    virtual void vfunc25();
    virtual void vfunc26();
    virtual void vfunc27();
    virtual void vfunc28();
    virtual void vfunc29();
    virtual void vfunc30();
    virtual void vfunc31();
    virtual void vfunc32();
    virtual void vfunc33();
    virtual void vfunc34();
    virtual void vfunc35();
    virtual void vfunc36();
    virtual void vfunc37();
    virtual void vfunc38();
    virtual void vfunc39();
    virtual void vfunc40();
    virtual void vfunc41();
    virtual void vfunc42();
    virtual void vfunc43();
    virtual void vfunc44();
    virtual void vfunc45();
    virtual void vfunc46();
    virtual Namespace* FindNamespaceByURI(const ASString& uri, XML* lp) const;

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Traits* pTraits;
    uint64_t unk30;
    uint64_t unk38;
    ASString Text;
    SPtr<XML> Parent;

    VM& GetVM() const { return pTraits->GetVM(); }
};

class XMLElement : public XML
{
public:
    virtual Namespace* FindNamespaceByURI(const ASString& uri, XML* lp) const;

    SPtr<Namespace> Ns;
    ArrayLH<SPtr<Namespace> > Namespaces;

    const SPtr<Namespace>* FindNamespace(const ASString& uri) const
    {
        for (size_t i = 0; i < Namespaces.GetSize(); ++i)
        {
            if (Namespaces[i]->GetUri() == uri)
            {
                return &Namespaces[i];
            }
        }
        return 0;
    }
};

// src: PC_PDB_2019 0x142187130
Namespace* XMLElement::FindNamespaceByURI(const ASString& uri, XML* lp) const
{
    Namespace* result = 0;
    const SPtr<Namespace>* pNs = FindNamespace(uri);
    if (pNs)
    {
        result = pNs->GetPtr();
    }
    else if (Parent != lp)
    {
        result = Parent->FindNamespaceByURI(uri, lp);
    }
    else if (uri == "xml")
    {
        result = GetVM().GetXMLNamespace();
    }
    return result;
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_FindNamespaceByURI

// @f4 0x1421871f0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_FindNamespaceByURI {
struct NodeVtable {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
};

struct Node : NodeVtable {
    uint8_t unk08[0x30];
    void* unk38;
    Node* unk40;
    uint8_t unk48[8];
    Node* unk50;
    uint8_t unk58[0x128];
    virtual void* unk180(void* arg, int flags);
};

struct Holder {
    uint8_t unk00[0x40];
    Node* node;
};

bool Scaleform_GFx_AS3_IsXMLObject_Scaleform_GFx_AS3_Object(Node* node);
bool Scaleform_GFx_AS3_IsXMLListObject_Scaleform_GFx_AS3_Object(Node* node);

void* Scaleform_GFx_AS3_Instances_fl_XMLList_FindNamespaceByURI(Holder* holder, void** key)
{
    Node* node = holder->node;
    while (node)
    {
        if (Scaleform_GFx_AS3_IsXMLObject_Scaleform_GFx_AS3_Object(node))
            return node->unk180(key, 0);

        if (!Scaleform_GFx_AS3_IsXMLListObject_Scaleform_GFx_AS3_Object(node))
            continue;

        Node* candidate = node->unk50;
        if (candidate && candidate->unk38 == *key)
            return candidate;

        node = node->unk40;
    }
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_FindNamespaceByURI

// @f4 0x142187270
namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_ForEach {
// src: PC_PDB_2019 0x142187270

typedef unsigned long long UPInt;
typedef unsigned int UInt32;
typedef long long SPInt;

namespace Scaleform { namespace GFx { namespace AS3 {

class Value {
public:
    unsigned int Flags;
    unsigned int Pad;
    unsigned __int64 D0, D1, D2;
};

namespace Impl {

class ArrayFunc {
public:
    virtual ~ArrayFunc() {}
    virtual void operator()(UInt32 ind, const Value& v) = 0;
};

typedef struct { size_t EntryCount; size_t SizeMask; } TableType;

struct HashNode {
    unsigned __int64 First;
    Value Second;
};

struct Entry {
    size_t NextInChain;
    size_t CachedHash;
    HashNode Val;
    bool IsEmpty() const { return NextInChain == (size_t)-2; }
};

class ValueArray {
public:
    Value* Data;
    UPInt Size;
    UPInt Capacity;
    UPInt pad;
    UPInt GetSize() const { return Size; }
    const Value& operator[](UPInt i) const { return Data[i]; }
};

class ValueHash {
public:
    TableType* pTable;
    const Entry& E(SPInt index) const { return ((Entry*)(pTable + 1))[index]; }

    struct ConstIterator {
        const ValueHash* pHash;
        SPInt Index;

        const HashNode* operator->() const { return &pHash->E(Index).Val; }

        bool IsEnd() const {
            return (pHash == NULL) || (pHash->pTable == NULL) ||
                   (Index > (SPInt)pHash->pTable->SizeMask);
        }

        void operator++() {
            if (Index <= (SPInt)pHash->pTable->SizeMask) {
                Index++;
                while ((UPInt)Index <= pHash->pTable->SizeMask && pHash->E(Index).IsEmpty())
                    Index++;
            }
        }

        ConstIterator() : pHash(NULL), Index(0) {}
        ConstIterator(const ValueHash* h, SPInt index) : pHash(h), Index(index) {}
    };

    struct Iterator : ConstIterator {
        Iterator(const ValueHash* h, SPInt index) : ConstIterator(h, index) {}
    };

    Iterator Begin() {
        if (pTable == 0)
            return Iterator(NULL, 0);
        UPInt i0 = 0;
        while (i0 <= pTable->SizeMask && E(i0).IsEmpty())
            i0++;
        return Iterator(this, i0);
    }
    ConstIterator Begin() const { return const_cast<ValueHash*>(this)->Begin(); }
};

class SparseArray {
    UPInt Length;
    UPInt ValueHLowInd;
    UPInt ValueHHighInd;
    char pad_default[32];
    ValueArray ValueA;
    ValueHash ValueH;
public:
    void ForEach(ArrayFunc& f) const;
};

void SparseArray::ForEach(ArrayFunc& f) const
{
    const UPInt sizeA = ValueA.GetSize();
    for (UInt32 i = 0; i < sizeA; ++i)
        f(i, ValueA[i]);

    ValueHash::ConstIterator it = ValueH.Begin();
    while (!it.IsEnd())
    {
        f(static_cast<UInt32>(it->First), it->Second);
        ++it;
    }
}

}}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_ForEach

// @f4 0x1421873a0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_ForEachAttr {
// src: PC_PDB_2019 0x1421873a0
namespace Scaleform { namespace GFx { namespace AS3 {

class Multiname
{
public:
    char pad[0x10];
    unsigned int Kind;
    bool IsAttr() const { return (Kind & 0x1f) == 10; }
};

namespace Instances { namespace fl {

class XML
{
public:
    bool Matches(const Multiname& prop_name) const;
};

class XMLElement : public XML
{
public:
    class CallBack
    {
    public:
        virtual ~CallBack();
        virtual bool Call(unsigned __int64 pos); // slot 1 (+0x08)
    };
    char pad[0x70];
    XML** AttrsData;                  // +0x70
    unsigned __int64 AttrsSize;       // +0x78

    unsigned long ForEachAttr(const Multiname& prop_name, CallBack& cb);
};

unsigned long XMLElement::ForEachAttr(const Multiname& prop_name, CallBack& cb)
{
    unsigned long res = 0;
    if (prop_name.IsAttr())
    {
        const unsigned __int64 size = AttrsSize;
        for (unsigned __int64 i = 0; i < size; ++i)
        {
            XML* attr = AttrsData[i];
            if (attr->Matches(prop_name))
            {
                ++res;
                if (!cb.Call(i))
                    break;
            }
        }
    }
    return res;
}

} }
} } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_ForEachAttr

// @f4 0x142187920
namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_ForEachChild_GC {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void Scaleform_GFx_AS3_Object_ForEachChild_GC(void*, void*, void*);
void Scaleform_GFx_AS3_Impl_SparseArray_ForEachChild_GC(void*, void*, void*);

void Scaleform_GFx_AS3_Instances_fl_Array_ForEachChild_GC(Object* apArg1, void* apArg2, void* apArg3)
{
    Scaleform_GFx_AS3_Object_ForEachChild_GC(apArg1, apArg2, apArg3);
    Scaleform_GFx_AS3_Impl_SparseArray_ForEachChild_GC(&apArg1->m40, apArg2, apArg3);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_ForEachChild_GC

// @f4 0x142187960
namespace ns_Scaleform_GFx_AS3_Instances_fl_Domain_ForEachChild_GC {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_Object_ForEachChild_GC(void);

void Scaleform_GFx_AS3_Instances_fl_Domain_ForEachChild_GC(int64_t argument1,uint64_t argument2,Callback2V argument3)
{
  Scaleform_GFx_AS3_Object_ForEachChild_GC();
  if (*(int64_t *)(argument1 + 0x40) != 0) {
    (*argument3)((uint64_t)(argument2), (uint64_t)(argument1 + 0x40));
  }
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Domain_ForEachChild_GC

// @f4 0x1421879a0
namespace ns_Scaleform_GFx_AS3_ClassTraits_Function_ForEachChild_GC {
// src: PC_PDB_2019 0x1421879a0

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct RefCountBaseGC {};
struct RefCountCollector {};

typedef void (*GCOp)(RefCountCollector*, const RefCountBaseGC**);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

using namespace Scaleform::GFx::AS3;

extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_ForEachChild_GC(void* self, RefCountCollector* prcc, GCOp op);

struct Function {
    char reserved[0xd0];
    const RefCountBaseGC* ThunkTraits;
    const RefCountBaseGC* ThunkFunctionTraits;
    const RefCountBaseGC* MethodIndTraits;
    const RefCountBaseGC* VTableTraits;
};

extern "C" void Scaleform_GFx_AS3_ClassTraits_Function_ForEachChild_GC(Function* self, RefCountCollector* prcc, GCOp op)
{
    Scaleform_GFx_AS3_ClassTraits_Traits_ForEachChild_GC(self, prcc, op);
    if (self->ThunkTraits)
        op(prcc, &self->ThunkTraits);
    if (self->ThunkFunctionTraits)
        op(prcc, &self->ThunkFunctionTraits);
    if (self->MethodIndTraits)
        op(prcc, &self->MethodIndTraits);
    if (self->VTableTraits)
        op(prcc, &self->VTableTraits);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_Function_ForEachChild_GC

// @f4 0x142187a20
namespace ns_Scaleform_GFx_AS3_InstanceTraits_Function_ForEachChild_GC {
struct Object
{
    uint8_t unk00[0xf8];
    void* unkF8;
    void* unk100;
};

typedef void (*Callback)(void* context, void** field);

void Scaleform_GFx_AS3_InstanceTraits_Traits_ForEachChild_GC(Object* object, void* context, Callback callback);

void Scaleform_GFx_AS3_InstanceTraits_Function_ForEachChild_GC(Object* object, void* context, Callback callback)
{
    Scaleform_GFx_AS3_InstanceTraits_Traits_ForEachChild_GC(object, context, callback);
    if (object->unkF8 != 0)
        callback(context, &object->unkF8);
    if (object->unk100 != 0)
        callback(context, &object->unk100);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_Function_ForEachChild_GC

// @f4 0x142187a80
namespace ns_Scaleform_GFx_AS3_Instances_Function_ForEachChild_GC {
struct Object;

struct Object
{
    uint8_t pad0[0x48];
    unsigned char m48; // +0x48
};

void Scaleform_GFx_AS3_ForEachChild_GC_AS3_All(void*, void*, void*);
void Scaleform_GFx_AS3_Object_ForEachChild_GC(void*, void*, void*);

void Scaleform_GFx_AS3_Instances_Function_ForEachChild_GC(Object* apArg1, void* apArg2, void* apArg3)
{
    Scaleform_GFx_AS3_Object_ForEachChild_GC(apArg1, apArg2, apArg3);
    Scaleform_GFx_AS3_ForEachChild_GC_AS3_All(apArg2, &apArg1->m48, apArg3);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_Function_ForEachChild_GC

// @f4 0x142187ac0
namespace ns_Scaleform_GFx_AS3_Instances_FunctionAOT_ForEachChild_GC {
struct Object;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
};

void Scaleform_GFx_AS3_ForEachChild_GC_AS3_All(void*, void*, void*);
void Scaleform_GFx_AS3_Object_ForEachChild_GC(void*, void*, void*);

void Scaleform_GFx_AS3_Instances_FunctionAOT_ForEachChild_GC(Object* apArg1, void* apArg2, void* apArg3)
{
    Scaleform_GFx_AS3_Object_ForEachChild_GC(apArg1, apArg2, apArg3);
    Scaleform_GFx_AS3_ForEachChild_GC_AS3_All(apArg2, &apArg1->m50, apArg3);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_FunctionAOT_ForEachChild_GC

// @f4 0x142187b00
namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_ForEachChild_GC {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_Object_ForEachChild_GC(void);

void Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_ForEachChild_GC(int64_t argument1,uint64_t argument2,Callback2V argument3)
{
  uint64_t value1;
  uint64_t value2;

  Scaleform_GFx_AS3_Object_ForEachChild_GC();
  value1 = *(uint64_t *)(argument1 + 0xd0);
  value2 = 0;
  if (value1 != 0) {
    do {
      if (*(int64_t *)(*(int64_t *)(argument1 + 200) + value2 * 8) != 0) {
        (*argument3)((uint64_t)(argument2), (uint64_t)(*(int64_t *)(argument1 + 200) + value2 * 8));
      }
      value2 = value2 + 1;
    } while (value2 < value1);
  }
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_ForEachChild_GC

// @f4 0x142187b80
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObjectScript_ForEachChild_GC {
struct Node
{
    char unk00[0xf0];
    void* unkF0;
};

void Scaleform_GFx_AS3_InstanceTraits_CTraits_ForEachChild_GC(Node* node);

void Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObjectScript_ForEachChild_GC(Node* node, void* arg, void (*callback)(void*, void**))
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_ForEachChild_GC(node);
    void** slot = &node->unkF0;
    if (*slot != 0)
        callback(arg, slot);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObjectScript_ForEachChild_GC

// @f4 0x142187bc0
namespace ns_Scaleform_GFx_AS3_Instances_fl_Namespace_ForEachChild_GC {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
template <unsigned int N>
class RefCountBaseGC;

template <unsigned int N>
class RefCountCollector;

class Value
{
public:
    unsigned long Flags;                    // +0x00
    unsigned char m_rest[0x1C];             // +0x04
};

void ForEachChild_GC_Internal(RefCountCollector<328>* prcc, const Value& value,
                              void (*callback)(RefCountCollector<328>*, const RefCountBaseGC<328>**));

namespace Instances
{
namespace fl
{
class Namespace
{
public:
    virtual void ForEachChild_GC(RefCountCollector<328>* prcc,
                                 void (*callback)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const;

    unsigned char m_pad_0008[0x40];         // +0x08
    Value Prefix;                           // +0x48
};

// src: PC_PDB_2019 0x142187bc0
void Namespace::ForEachChild_GC(RefCountCollector<328>* prcc,
                                void (*callback)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const
{
    const unsigned int flags = Prefix.Flags;
    const bool bIsGCObject = ((flags >> 9) & 1) != 0;
    if (static_cast<int>(flags & 0x1F) > 0xA && !bIsGCObject)
        ForEachChild_GC_Internal(prcc, Prefix, callback);
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Namespace_ForEachChild_GC

// @f4 0x142187bf0
namespace ns_Scaleform_GFx_AS3_Instances_fl_QName_ForEachChild_GC {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_Object_ForEachChild_GC(void);

void Scaleform_GFx_AS3_Instances_fl_QName_ForEachChild_GC(int64_t argument1,uint64_t argument2,Callback2V argument3)
{
  Scaleform_GFx_AS3_Object_ForEachChild_GC();
  if (*(int64_t *)(argument1 + 0x48) != 0) {
    (*argument3)((uint64_t)(argument2), (uint64_t)(argument1 + 0x48));
  }
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_QName_ForEachChild_GC

// @f4 0x142187c30
namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_ForEachChild_GC {
// src: PC_PDB_2019 0x142187c30

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N> class RefCountCollector;
template <int N> class RefCountBaseGC;

typedef void (*GCOp)(RefCountCollector<328>*, RefCountBaseGC<328> const**);

struct Value {
    uint32_t flags;
    uint8_t data[28];
};

struct HashNode {
    uint64_t key;
    uint64_t link;
    uint64_t spare;
    Value value;
};

struct HashData {
    void* table;
    uint64_t count;
    HashNode nodes[1];
};

struct Hash {
    HashData* data;
    uint64_t reserved;

    struct Iterator {
        Hash* hash;
        int64_t index;

        Iterator() : hash(0), index(0) {}
        Iterator(const Iterator& other) : hash(other.hash), index(other.index) {}
        bool Valid() const;
        const Value& ValueAt() const;
        void Next();
    };

    Iterator Begin() const;
};

inline Hash::Iterator Hash::Begin() const
{
    Iterator it;
    uint64_t index = 0;
    if (!data) {
        it.hash = 0;
    } else {
        const uint64_t count = data->count;
        const uint8_t* node = (const uint8_t*)data + 0x10;
        do {
            if (*(const uint64_t*)node != (uint64_t)-2)
                break;
            ++index;
            node += 0x38;
        } while (index <= count);
        it.hash = (Hash*)this;
    }
    it.index = (int64_t)index;
    return it;
}

inline bool Hash::Iterator::Valid() const
{
    return hash != 0 && hash->data != 0 && index <= (int64_t)hash->data->count;
}

inline const Value& Hash::Iterator::ValueAt() const
{
    return hash->data->nodes[index].value;
}

inline void Hash::Iterator::Next()
{
    const uint64_t count = hash->data->count;
    if (index > (int64_t)count)
        return;
    ++index;
    if ((uint64_t)index > count)
        return;
    const uint64_t offset = (uint64_t)index * 0x38 + 0x10;
    uint8_t* node = (uint8_t*)hash->data + offset;
    do {
        if (*(uint64_t*)node != (uint64_t)-2)
            break;
        ++index;
        node += 0x38;
    } while ((uint64_t)index <= count);
}

namespace Impl {

class SparseArray {
public:
    uint64_t Length;
    uint64_t ValueHLowInd;
    uint64_t ValueHHighInd;
    Value DefaultValue;
    uint8_t ValueA[32];
    Hash ValueH;

    void ForEachChild_GC(RefCountCollector<328>* prcc, GCOp op) const;
};

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void Scaleform_GFx_AS3_ForEachChild_GC_AS3_All(void* prcc, const void* values, void* op);
void Scaleform_GFx_AS3_ForEachChild_GC_Internal(void* prcc, const void* value, void* op);

// src: PC_PDB_2019 0x142187c30
void Scaleform::GFx::AS3::Impl::SparseArray::ForEachChild_GC(
    Scaleform::GFx::AS3::RefCountCollector<328>* prcc,
    Scaleform::GFx::AS3::GCOp op) const
{
    Scaleform_GFx_AS3_ForEachChild_GC_AS3_All(prcc, ValueA, op);

    Hash::Iterator it;
    it = ValueH.Begin();
    while (it.Valid()) {
        const Value& value = it.ValueAt();
        const uint32_t word = value.flags;
        const int kind = (int)(word & 0x1f);
        const uint8_t shifted = (uint8_t)(word >> 9);
        if (kind > 10 && (shifted & 1) == 0)
            Scaleform_GFx_AS3_ForEachChild_GC_Internal(prcc, &value, op);
        it.Next();
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_ForEachChild_GC

// @f4 0x142187d40
namespace ns_Scaleform_GFx_AS3_ClassTraits_UserDefined_ForEachChild_GC {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

struct Object2
{
    void* m0; // +0x0
};

void* Scaleform_GFx_AS3_ClassTraits_Traits_ForEachChild_GC(void*, void*, void*);

void Scaleform_GFx_AS3_ClassTraits_UserDefined_ForEachChild_GC(Object* apArg1, void* apArg2, void* apArg3)
{
    Scaleform_GFx_AS3_ClassTraits_Traits_ForEachChild_GC(apArg1, apArg2, apArg3);
    Object2* sub = (Object2*)&apArg1->md0;
    if (sub->m0 != 0)
    {
        ((void* (*)(void*, Object2*))apArg3)(apArg2, sub);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_UserDefined_ForEachChild_GC

// @f4 0x142187d80
namespace ns_Scaleform_GFx_AS3_InstanceTraits_UserDefined_ForEachChild_GC {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xd8];
    unsigned char md8; // +0xd8
};

struct Object2
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_InstanceTraits_Traits_ForEachChild_GC(void*, void*, void*);

void Scaleform_GFx_AS3_InstanceTraits_UserDefined_ForEachChild_GC(Object* apArg1, void* apArg2, void* apArg3)
{
    Scaleform_GFx_AS3_InstanceTraits_Traits_ForEachChild_GC(apArg1, apArg2, apArg3);
    Object2* sub = (Object2*)&apArg1->md8;
    if (sub->m0 != 0)
    {
        ((void (*)(void*, Object2*))apArg3)(apArg2, sub);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_UserDefined_ForEachChild_GC

// @f4 0x142187dc0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_ForEachChild_GC {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_Object_ForEachChild_GC(void);

void Scaleform_GFx_AS3_Instances_fl_XML_ForEachChild_GC(int64_t argument1,uint64_t argument2,Callback2V argument3)
{
  Scaleform_GFx_AS3_Object_ForEachChild_GC();
  if (*(int64_t *)(argument1 + 0x48) != 0) {
    (*argument3)((uint64_t)(argument2), (uint64_t)(argument1 + 0x48));
  }
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_ForEachChild_GC

// @f4 0x142187ec0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_ForEachChild_GC {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_Object_ForEachChild_GC(void);

void Scaleform_GFx_AS3_Instances_fl_XMLElement_ForEachChild_GC(int64_t argument1,uint64_t argument2,Callback2V argument3)
{
  uint64_t value1;
  uint64_t value2;
  uint64_t value3;

  Scaleform_GFx_AS3_Object_ForEachChild_GC();
  if (*(int64_t *)(argument1 + 0x48) != 0) {
    (*argument3)((uint64_t)(argument2), (uint64_t)(argument1 + 0x48));
  }
  if (*(int64_t *)(argument1 + 0x50) != 0) {
    (*argument3)((uint64_t)(argument2), (uint64_t)(argument1 + 0x50));
  }
  value1 = *(uint64_t *)(argument1 + 0x60);
  value2 = 0;
  value3 = 0;
  if (value1 != 0) {
    do {
      if (*(int64_t *)(*(int64_t *)(argument1 + 0x58) + value3 * 8) != 0) {
        (*argument3)((uint64_t)(argument2), (uint64_t)(*(int64_t *)(argument1 + 0x58) + value3 * 8));
      }
      value3 = value3 + 1;
    } while (value3 < value1);
  }
  value1 = *(uint64_t *)(argument1 + 0x78);
  value3 = 0;
  if (value1 != 0) {
    do {
      if (*(int64_t *)(*(int64_t *)(argument1 + 0x70) + value3 * 8) != 0) {
        (*argument3)((uint64_t)(argument2), (uint64_t)(*(int64_t *)(argument1 + 0x70) + value3 * 8));
      }
      value3 = value3 + 1;
    } while (value3 < value1);
  }
  value1 = *(uint64_t *)(argument1 + 0x90);
  if (value1 != 0) {
    do {
      if (*(int64_t *)(*(int64_t *)(argument1 + 0x88) + value2 * 8) != 0) {
        (*argument3)((uint64_t)(argument2), (uint64_t)(*(int64_t *)(argument1 + 0x88) + value2 * 8));
      }
      value2 = value2 + 1;
    } while (value2 < value1);
  }
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_ForEachChild_GC

// @f4 0x142187fc0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_ForEachChild_GC {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_Object_ForEachChild_GC(void);

void Scaleform_GFx_AS3_Instances_fl_XMLList_ForEachChild_GC(int64_t argument1,uint64_t argument2,Callback2V argument3)
{
  uint64_t value1;
  uint64_t value2;

  Scaleform_GFx_AS3_Object_ForEachChild_GC();
  if (*(int64_t *)(argument1 + 0x40) != 0) {
    (*argument3)((uint64_t)(argument2), (uint64_t)(argument1 + 0x40));
  }
  if (*(int64_t *)(argument1 + 0x50) != 0) {
    (*argument3)((uint64_t)(argument2), (uint64_t)(argument1 + 0x50));
  }
  value1 = *(uint64_t *)(argument1 + 0x60);
  value2 = 0;
  if (value1 != 0) {
    do {
      if (*(int64_t *)(*(int64_t *)(argument1 + 0x58) + value2 * 8) != 0) {
        (*argument3)((uint64_t)(argument2), (uint64_t)(*(int64_t *)(argument1 + 0x58) + value2 * 8));
      }
      value2 = value2 + 1;
    } while (value2 < value1);
  }
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_ForEachChild_GC

// @f4 0x1421880a0
namespace ns_Scaleform_HashsetCachedEntry_Free_AS3_Obj_All {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value
{
public:
    struct HashFunctor {};

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    void* value;
    void* pad18;

    void Scaleform_GFx_AS3_Value_ReleaseInternal() throw();      // Release
    bool IsWeakRef() const throw() { return (Flags >> 9) & 1; }

    ~Value() throw()
    {
        if ((int)(Flags & 0x1f) > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal();
        }
    }

private:
    void ReleaseWeakRef() throw();
};

}
}

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    void Free();

    __int64 NextInChain;        // 0x00
    unsigned __int64 HashValue; // 0x08
    C Value;                    // 0x10
};

// src: PC_PDB_2019 0x1421880a0
template <>
void HashsetCachedEntry<GFx::AS3::Value, GFx::AS3::Value::HashFunctor>::Free()
{
    Value.GFx::AS3::Value::~Value();
    NextInChain = -2;
}

}
}   // namespace ns_Scaleform_HashsetCachedEntry_Free_AS3_Obj_All

// @f4 0x142188100
namespace ns_Scaleform_HashsetCachedNodeEntry_Free_AS3_Obj_All {
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(uint32_t* flags, uint32_t value);
void Scaleform_GFx_AS3_Value_ReleaseInternal(uint32_t* flags, uint32_t value);

struct TaskState
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t flags;
};

void Scaleform_HashsetCachedNodeEntry_Free_AS3_Obj_All(TaskState* state)
{
    uint32_t flags = state->flags;
    if ((int32_t)(flags & 0x1f) > 9)
    {
        uint32_t value = flags >> 9;
        if ((value & 1) != 0)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&state->flags, value);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&state->flags, value);
    }
    state->unk00 = 0xfffffffffffffffeULL;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_Free_AS3_Obj_All

// @f4 0x142188160
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_All_24 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_10;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_52)(uint64_t, void*, Object*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_All_7(int32_t first, void* second, Object* object, void* value)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_52(Scaleform_GFx_AS3_ThunkFunc0_Method_part_10 + object->unknown010, value, object, value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_All_24

// @f4 0x142188230
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_All_26 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_11;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_54)(uint64_t, void*, Object*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_All_8(int32_t first, void* second, Object* object, void* value)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_54(Scaleform_GFx_AS3_ThunkFunc0_Method_part_11 + object->unknown010, value, object, value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_All_26

// @f4 0x142188560
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_All_34 {
// src: PC_PDB_2019 0x142188560
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_part_3;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_14)(void*, double*);
double Scaleform_GFx_NumberUtil_NaN(void*, void*, void*, void*);

struct Obj
{
    char m_pad[0x10];
    char* m_table;
};

struct Result
{
    int m_flags;
    char m_pad[0xc];
    double m_value;
    double m_bits;
};

struct Frame
{
    void* m_vm;
    void* m_result;
    double m_value;
};

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_All_9(void* info, void* vm, void* obj, void* result, void* args)
{
    Frame f;
    f.m_vm = vm;
    f.m_result = result;
    char* table = ((Obj*)obj)->m_table;
    f.m_value = Scaleform_GFx_NumberUtil_NaN(info, vm, obj, result);
    Scaleform_GFx_AS3_ThunkFunc0_Method_14(table + Scaleform_GFx_AS3_ThunkFunc0_Method_part_3, &f.m_value);
    if (*(bool*)((char*)f.m_vm + 0xa8))
        return;
    Result* r = (Result*)f.m_result;
    r->m_value = f.m_value;
    int flags = r->m_flags;
    flags = (flags & 0xffffffe4) | 4;
    r->m_flags = flags;
    r->m_bits = *(double*)&f.m_result;
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_All_34

// @f4 0x142189130
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_All_61 {
// src: PC_PDB_2019 0x142189130
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_part_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_46)(void*, double*);
double Scaleform_GFx_NumberUtil_NaN(void*, void*, void*, void*);

struct Obj
{
    char m_pad[0x10];
    char* m_table;
};

struct Result
{
    int m_flags;
    char m_pad[0xc];
    double m_value;
    double m_bits;
};

struct Frame
{
    void* m_vm;
    void* m_result;
    double m_value;
};

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_All_9(void* info, void* vm, void* obj, void* result, void* args)
{
    Frame f;
    f.m_vm = vm;
    f.m_result = result;
    char* table = ((Obj*)obj)->m_table;
    f.m_value = Scaleform_GFx_NumberUtil_NaN(info, vm, obj, result);
    Scaleform_GFx_AS3_ThunkFunc0_Method_46(table + Scaleform_GFx_AS3_ThunkFunc0_Method_part_8, &f.m_value);
    if (*(bool*)((char*)f.m_vm + 0xa8))
        return;
    Result* r = (Result*)f.m_result;
    r->m_value = f.m_value;
    int flags = r->m_flags;
    flags = (flags & 0xffffffe4) | 4;
    r->m_flags = flags;
    r->m_bits = *(double*)&f.m_result;
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_All_61

// @f4 0x142189e90
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_All_87 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_12;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_78)(uint64_t, void*, Object*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_All_14(int32_t first, void* second, Object* object, void* value)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_78(Scaleform_GFx_AS3_ThunkFunc0_Method_part_12 + object->unknown010, value, object, value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_All_87

// @f4 0x14218a750
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_All_102 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_15;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_98)(uint64_t, void*, Object*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_All_15(int32_t first, void* second, Object* object, void* value)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_98(Scaleform_GFx_AS3_ThunkFunc0_Method_part_15 + object->unknown010, value, object, value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_All_102

// @f4 0x14218ad80
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_All_25 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14218ad80 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_3;

struct UnboxArg {
    VM_14218ad80* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_14218ad80& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14218ad80
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_All_2(
    const void*,
    VM_14218ad80& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_3.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_3.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_All_25

// @f4 0x14218ae10
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_All_26 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14218ae10 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_4;

struct UnboxArg {
    VM_14218ae10* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_14218ae10& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14218ae10
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_All_3(
    const void*,
    VM_14218ae10& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_4.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_4.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_All_26

// @f4 0x14218aea0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_All_27 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14218aea0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_5;

struct UnboxArg {
    VM_14218aea0* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_14218aea0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14218aea0
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_All_4(
    const void*,
    VM_14218aea0& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_5.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_5.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_All_27

// @f4 0x14218af30
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_All_28 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14218af30 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_6;

struct UnboxArg {
    VM_14218af30* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_14218af30& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14218af30
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_All_5(
    const void*,
    VM_14218af30& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_6.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_6.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_All_28

// @f4 0x14218afc0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_All_29 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14218afc0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_7;

struct UnboxArg {
    VM_14218afc0* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_14218afc0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14218afc0
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_All_6(
    const void*,
    VM_14218afc0& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_7.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_7.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_All_29

// @f4 0x14218b050
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_All_30 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14218b050 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_8;

struct UnboxArg {
    VM_14218b050* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_14218b050& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14218b050
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_All_7(
    const void*,
    VM_14218b050& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_8.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_8.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_All_30

// @f4 0x14218b0e0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_All_31 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14218b0e0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_9;

struct UnboxArg {
    VM_14218b0e0* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_14218b0e0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14218b0e0
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_All_8(
    const void*,
    VM_14218b0e0& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_9.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_9.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_All_31

// @f4 0x14218b170
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_All_32 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14218b170 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_10;

struct UnboxArg {
    VM_14218b170* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_14218b170& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14218b170
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_All_9(
    const void*,
    VM_14218b170& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_10.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_10.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_All_32

// @f4 0x14218b200
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_All_33 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14218b200 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_11;

struct UnboxArg {
    VM_14218b200* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_14218b200& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14218b200
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_All_10(
    const void*,
    VM_14218b200& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_11.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_11.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_All_33

// @f4 0x14218b290
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_All_34 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14218b290 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_12;

struct UnboxArg {
    VM_14218b290* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_14218b290& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14218b290
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_All_11(
    const void*,
    VM_14218b290& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_12.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_12.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_All_34

// @f4 0x14218b320
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_All_35 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14218b320 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_13;

struct UnboxArg {
    VM_14218b320* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_14218b320& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14218b320
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_All_12(
    const void*,
    VM_14218b320& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_13.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_13.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_All_35

// @f4 0x14218b3b0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_All_36 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14218b3b0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_14;

struct UnboxArg {
    VM_14218b3b0* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_14218b3b0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14218b3b0
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_All_13(
    const void*,
    VM_14218b3b0& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_14.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_14.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_All_36

// @f4 0x14218b440
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_All_37 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14218b440 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_15;

struct UnboxArg {
    VM_14218b440* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_14218b440& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14218b440
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_All_14(
    const void*,
    VM_14218b440& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_15.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_15.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_All_37

// @f4 0x14218b4d0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_All_38 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14218b4d0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_16;

struct UnboxArg {
    VM_14218b4d0* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_14218b4d0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14218b4d0
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_All_15(
    const void*,
    VM_14218b4d0& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_16.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_16.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_All_38

// @f4 0x14218b560
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_All_39 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14218b560 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_17;

struct UnboxArg {
    VM_14218b560* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_14218b560& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14218b560
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_All_16(
    const void*,
    VM_14218b560& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_17.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_17.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_All_39

// @f4 0x14218c0a0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_All_49 {
// Scaleform GFx AS3 method thunk: converts the first argument to an unsigned integer and, unless that
// raised an exception, calls the native method, which writes the result value itself.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}

    bool Result;
};

class Value
{
public:
    void* GetObject() const { return value; }
    CheckResult Convert2Int32(long& result) const;
    CheckResult Convert2UInt32(unsigned long& result) const;

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

inline void Coerce(const Value& v, long& result) { v.Convert2Int32(result); }
inline void Coerce(const Value& v, unsigned long& result) { v.Convert2UInt32(result); }

// Converted arguments of a one-argument native method that writes its result value directly.
template <class A0>
struct UnboxArgV1
{
    UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv) : _vm(vm), Result(result), a0(0)
    {
        if (argc > 0)
            Coerce(argv[0], a0);
    }

    VM& _vm;
    Value& Result;
    A0 a0;
};

// The native-method thunk for method N of T, returning R and taking A0.
template <class T, size_t N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl {
class GlobalObjectCPP : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl::GlobalObjectCPP::*Scaleform_GFx_AS3_ThunkFunc1_Method_73)(Value& result, unsigned long a0);

// src: PC_PDB_2019 0x14218c0a0
template <>
void ThunkFunc1<Instances::fl::GlobalObjectCPP, 83, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl::GlobalObjectCPP* obj = static_cast<Instances::fl::GlobalObjectCPP*>(_this.GetObject());
    UnboxArgV1<unsigned long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*Scaleform_GFx_AS3_ThunkFunc1_Method_73)(args.Result, args.a0);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_All_49

// @f4 0x14218c110
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_All_50 {
// Scaleform GFx AS3 method thunk: converts the first argument to an unsigned integer and, unless that
// raised an exception, calls the native method, which writes the result value itself.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}

    bool Result;
};

class Value
{
public:
    void* GetObject() const { return value; }
    CheckResult Convert2Int32(long& result) const;
    CheckResult Convert2UInt32(unsigned long& result) const;

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

inline void Coerce(const Value& v, long& result) { v.Convert2Int32(result); }
inline void Coerce(const Value& v, unsigned long& result) { v.Convert2UInt32(result); }

// Converted arguments of a one-argument native method that writes its result value directly.
template <class A0>
struct UnboxArgV1
{
    UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv) : _vm(vm), Result(result), a0(0)
    {
        if (argc > 0)
            Coerce(argv[0], a0);
    }

    VM& _vm;
    Value& Result;
    A0 a0;
};

// The native-method thunk for method N of T, returning R and taking A0.
template <class T, size_t N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl {
class GlobalObjectCPP : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl::GlobalObjectCPP::*Scaleform_GFx_AS3_ThunkFunc1_Method_74)(Value& result, unsigned long a0);

// src: PC_PDB_2019 0x14218c110
template <>
void ThunkFunc1<Instances::fl::GlobalObjectCPP, 84, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl::GlobalObjectCPP* obj = static_cast<Instances::fl::GlobalObjectCPP*>(_this.GetObject());
    UnboxArgV1<unsigned long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*Scaleform_GFx_AS3_ThunkFunc1_Method_74)(args.Result, args.a0);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_All_50

// @f4 0x14218f3b0
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_10 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_22;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_24)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_8(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_24(Scaleform_GFx_AS3_ThunkFunc2_Method_part_22 + object->unknown010, third, fourth, fifth);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_10

// @f4 0x14218f3d0
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_11 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_23;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_25)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_9(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_25(Scaleform_GFx_AS3_ThunkFunc2_Method_part_23 + object->unknown010, third, fourth, fifth);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_11

// @f4 0x14218f540
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_13 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_24;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_27)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_10(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_27(Scaleform_GFx_AS3_ThunkFunc2_Method_part_24 + object->unknown010, third, fourth, fifth);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_13

// @f4 0x14218f560
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_14 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_25;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_28)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_11(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_28(Scaleform_GFx_AS3_ThunkFunc2_Method_part_25 + object->unknown010, third, fourth, fifth);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_14

// @f4 0x14218f830
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_16 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;
inline void addRef(const Value* value);

class Value {
public:
    unsigned long Flags;
    unsigned char gap[4];
    unsigned long long Bonus;
    union {
        unsigned long long words[2];
        unsigned char bytes[16];
    } value;

    Value() {}
    Value(const Value& other)
    {
        Flags = other.Flags;
        Bonus = other.Bonus;
        value.words[0] = other.value.words[0];
        value.words[1] = other.value.words[1];
        addRef(&other);
    }
    Value& operator=(const Value& other)
    {
        Flags = other.Flags;
        Bonus = other.Bonus;
        value = other.value;
        addRef(&other);
        return *this;
    }
};

extern "C" void Scaleform_GFx_AS3_Value_AddRefInternal(const Value* value);
extern "C" void Scaleform_GFx_AS3_Value_AddRefWeakRef(const Value* value);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value* value);
extern "C" const Value& Scaleform_GFx_AS3_Value_GetNull();
extern "C" const Value& Scaleform_GFx_AS3_Value_GetUndefined();

inline void addRef(const Value* value)
{
    unsigned long flags = value->Flags;
    if ((int)(flags & 0x1f) > 9)
    {
        unsigned char weak = (unsigned char)(flags >> 9);
        if (weak & 1)
            Scaleform_GFx_AS3_Value_AddRefWeakRef(value);
        else
            Scaleform_GFx_AS3_Value_AddRefInternal(value);
    }
}

inline void releaseValue(Value* value)
{
    unsigned long flags = value->Flags;
    if ((int)(flags & 0x1f) > 9)
    {
        unsigned char weak = (unsigned char)(flags >> 9);
        if (weak & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(value);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(value);
    }
}

struct ThunkInfo {
    unsigned char reserved[48];
};

struct VM {
    unsigned char reserved[0xa8];
    bool HandleException;
};

extern "C" int Scaleform_GFx_AS3_ThunkFunc2_Method_part_27;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_35)(void* self, Value& result, const Value* arg1, const Value* arg2);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x14218f830
void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_13(Scaleform::GFx::AS3::ThunkInfo const& ti,
                   Scaleform::GFx::AS3::VM& vm,
                   Scaleform::GFx::AS3::Value const& obj,
                   Scaleform::GFx::AS3::Value& result,
                   unsigned int argc,
                   Scaleform::GFx::AS3::Value const* argv)
{
    using namespace Scaleform::GFx::AS3;

    (void)ti;
    void* objValue = reinterpret_cast<void*>(obj.value.words[0]);

    Value nullValue = Scaleform_GFx_AS3_Value_GetNull();
    Value undefinedValue = Scaleform_GFx_AS3_Value_GetUndefined();

    Value def_ags[2];
    def_ags[0] = undefinedValue;
    def_ags[1] = nullValue;

    releaseValue(&undefinedValue);
    releaseValue(&nullValue);

    const Value* arg1 = (argc > 0) ? argv : &def_ags[0];
    const Value* arg2 = (argc > 1) ? argv + 1 : &def_ags[1];

    if (!vm.HandleException)
        Scaleform_GFx_AS3_ThunkFunc2_Method_35((unsigned char*)objValue + Scaleform_GFx_AS3_ThunkFunc2_Method_part_27, result, arg1, arg2);

    releaseValue(&def_ags[1]);
    releaseValue(&def_ags[0]);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_16

// @f4 0x14218ff40
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_19 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_26;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_29)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_16(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_29(Scaleform_GFx_AS3_ThunkFunc2_Method_part_26 + object->unknown010, third, fourth, fifth);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_19

// @f4 0x142190800
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_24 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_4;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_4)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_21(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_4(Scaleform_GFx_AS3_ThunkFunc2_Method_part_4 + object->unknown010, third, fourth, fifth);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_24

// @f4 0x142190820
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_25 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_5;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_5)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_22(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_5(Scaleform_GFx_AS3_ThunkFunc2_Method_part_5 + object->unknown010, third, fourth, fifth);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_25

// @f4 0x142190840
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_26 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_6;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_6)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_23(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_6(Scaleform_GFx_AS3_ThunkFunc2_Method_part_6 + object->unknown010, third, fourth, fifth);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_26

// @f4 0x142190860
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_27 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_7;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_7)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_24(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_7(Scaleform_GFx_AS3_ThunkFunc2_Method_part_7 + object->unknown010, third, fourth, fifth);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_27

// @f4 0x142190880
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_28 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_8)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_25(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_8(Scaleform_GFx_AS3_ThunkFunc2_Method_part_8 + object->unknown010, third, fourth, fifth);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_28

// @f4 0x1421908a0
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_29 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_9;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_9)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_26(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_9(Scaleform_GFx_AS3_ThunkFunc2_Method_part_9 + object->unknown010, third, fourth, fifth);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_29

// @f4 0x1421908c0
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_30 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_10;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_10)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_27(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_10(Scaleform_GFx_AS3_ThunkFunc2_Method_part_10 + object->unknown010, third, fourth, fifth);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_30

// @f4 0x1421908e0
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_31 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_11;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_11)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_28(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_11(Scaleform_GFx_AS3_ThunkFunc2_Method_part_11 + object->unknown010, third, fourth, fifth);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_31

// @f4 0x142190900
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_32 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_12;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_12)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_29(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_12(Scaleform_GFx_AS3_ThunkFunc2_Method_part_12 + object->unknown010, third, fourth, fifth);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_32

// @f4 0x142190920
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_33 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_13;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_13)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_30(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_13(Scaleform_GFx_AS3_ThunkFunc2_Method_part_13 + object->unknown010, third, fourth, fifth);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_33

// @f4 0x142190940
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_34 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_14;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_14)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_31(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_14(Scaleform_GFx_AS3_ThunkFunc2_Method_part_14 + object->unknown010, third, fourth, fifth);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_34

// @f4 0x142190960
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_35 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_15;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_15)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_32(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_15(Scaleform_GFx_AS3_ThunkFunc2_Method_part_15 + object->unknown010, third, fourth, fifth);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_35

// @f4 0x142190980
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_36 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_16;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_16)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_33(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_16(Scaleform_GFx_AS3_ThunkFunc2_Method_part_16 + object->unknown010, third, fourth, fifth);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_36

// @f4 0x1421909a0
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_37 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_17;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_17)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_34(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_17(Scaleform_GFx_AS3_ThunkFunc2_Method_part_17 + object->unknown010, third, fourth, fifth);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_37

// @f4 0x1421909c0
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_38 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_42;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_54)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_35(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_54(Scaleform_GFx_AS3_ThunkFunc2_Method_part_42 + object->unknown010, third, fourth, fifth);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_38

// @f4 0x1421909e0
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_39 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_43;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_55)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_36(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_55(Scaleform_GFx_AS3_ThunkFunc2_Method_part_43 + object->unknown010, third, fourth, fifth);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_39

// @f4 0x142190a00
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_40 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_44;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_56)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_37(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_56(Scaleform_GFx_AS3_ThunkFunc2_Method_part_44 + object->unknown010, third, fourth, fifth);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_40

// @f4 0x142190a20
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_41 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_45;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_57)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_38(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_57(Scaleform_GFx_AS3_ThunkFunc2_Method_part_45 + object->unknown010, third, fourth, fifth);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_41

// @f4 0x142190a40
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_42 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_46;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_58)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_39(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_58(Scaleform_GFx_AS3_ThunkFunc2_Method_part_46 + object->unknown010, third, fourth, fifth);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_42

// @f4 0x142190a60
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_43 {
struct CountedNode {
    uint8_t pad18[0x18];
    int32_t refCount;
};

struct Container {
    uint8_t pad00[0x40];
    CountedNode node;
};

struct Holder {
    uint8_t pad00[0x208];
    Container* container;
};

struct VmContext {
    uint8_t pad00[0x10];
    Holder* holder;
    uint8_t pad18[0x90];
    uint8_t flag;
};

struct ObjContext {
    uint8_t pad00[0x10];
    uint8_t* base;
};

extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(CountedNode* node);

struct ASString {
    CountedNode* pNode;
};

struct Args {
    uint64_t pad00;
    uint64_t arg0;
    uint64_t arg1;
    CountedNode* result;
};

struct DefArgs {
    uint64_t pad00;
    ASString result;
};

typedef void (*DispatchFn)(uint8_t*, uint64_t, uint64_t, CountedNode**);

extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_47;
extern "C" DispatchFn Scaleform_GFx_AS3_ThunkFunc2_Method_59;

extern "C" __declspec(noalias) void Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_All(Args* args, VmContext* vm, void* arg, uint32_t argc, void* argv, DefArgs* defArgs);

static inline void Help_1(Args& args)
{
    CountedNode* resultNode = args.result;
    if (--resultNode->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(resultNode);
}

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_40(void* formal, VmContext* vm, ObjContext* obj, void* result, uint32_t argc, const void* argv)
{
    ASString str;
    str.pNode = (CountedNode*)((uint8_t*)vm->holder->container + 0x40);
    void* arg = result;
    uint8_t* base = (&obj->base)[0];
    VmContext* vmCopy = vm;

    DefArgs defArgs;
    defArgs.pad00 = 0;
    defArgs.result = str;

    if (++str.pNode->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(str.pNode);

    {
      Args args;
      Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_All(&args, vmCopy, arg, argc, (void*)argv, &defArgs);

      if (vmCopy->flag == 0) {
          int64_t offset = Scaleform_GFx_AS3_ThunkFunc2_Method_part_47;
          auto t1 = args.arg1;
          Scaleform_GFx_AS3_ThunkFunc2_Method_59(base + offset, args.arg0, t1, &args.result);
      }

      Help_1(args);
    }

    if (--str.pNode->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(str.pNode);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_43

// @f4 0x142190c20
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_45 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_48;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_61)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_41(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_61(Scaleform_GFx_AS3_ThunkFunc2_Method_part_48 + object->unknown010, third, fourth, fifth);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_45

// @f4 0x142190c40
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_46 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_49;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_62)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_42(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_62(Scaleform_GFx_AS3_ThunkFunc2_Method_part_49 + object->unknown010, third, fourth, fifth);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_46

// @f4 0x142190c60
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_47 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_50;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_63)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_43(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_63(Scaleform_GFx_AS3_ThunkFunc2_Method_part_50 + object->unknown010, third, fourth, fifth);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_47

// @f4 0x142190c80
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_48 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_2;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_2)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_44(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_2(Scaleform_GFx_AS3_ThunkFunc2_Method_part_2 + object->unknown010, third, fourth, fifth);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_48

// @f4 0x142190ca0
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_49 {
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct ThunkInfo;
class Object;
class Value {
public:
    Object* GetObject() const { return pObj; }
    uint32_t Flags;
    void* Bonus;
    Object* pObj;
};
namespace Instances { namespace fl { class XML; } }
template <class T, int N, class R, class A0, class A1>
struct ThunkFunc2 {
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};
}}}

using namespace Scaleform::GFx::AS3;

// The bound method (Instances::fl::XML::*)(Value&, unsigned, const Value*) is stored as a
// 16-byte multiple-inheritance member pointer: code address + this adjustment.
extern void (*Scaleform_GFx_AS3_ThunkFunc2_Method_38)(void* self, Value& result, unsigned argc, const Value* argv);
extern int Scaleform_GFx_AS3_ThunkFunc2_Method_part_28;

// src: PC_PDB_2019 0x142190ca0
template <>
void ThunkFunc2<Instances::fl::XML, 16, Value, unsigned, const Value*>::Func(const ThunkInfo&, VM&, const Value& _this, Value& result, unsigned argc, const Value* argv) {
    Scaleform_GFx_AS3_ThunkFunc2_Method_38(reinterpret_cast<char*>(_this.GetObject()) + Scaleform_GFx_AS3_ThunkFunc2_Method_part_28, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_49

// @f4 0x142190cc0
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_50 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_30;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_40)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_45(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_40(Scaleform_GFx_AS3_ThunkFunc2_Method_part_30 + object->unknown010, third, fourth, fifth);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_50

// @f4 0x142190ce0
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_51 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;
inline void addRef(const Value* value);

class Value {
public:
    unsigned long Flags;
    unsigned char gap[4];
    unsigned long long Bonus;
    union {
        unsigned long long words[2];
        unsigned char bytes[16];
    } value;

    Value() {}
    Value(const Value& other)
    {
        Flags = other.Flags;
        Bonus = other.Bonus;
        value.words[0] = other.value.words[0];
        value.words[1] = other.value.words[1];
        addRef(&other);
    }
    Value& operator=(const Value& other)
    {
        Flags = other.Flags;
        Bonus = other.Bonus;
        value = other.value;
        addRef(&other);
        return *this;
    }
};

extern "C" void Scaleform_GFx_AS3_Value_AddRefInternal(const Value* value);
extern "C" void Scaleform_GFx_AS3_Value_AddRefWeakRef(const Value* value);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value* value);
extern "C" const Value& Scaleform_GFx_AS3_Value_GetUndefined();
extern "C" const Value& Scaleform_GFx_AS3_Value_GetUndefined();

inline void addRef(const Value* value)
{
    unsigned long flags = value->Flags;
    if ((int)(flags & 0x1f) > 9)
    {
        unsigned char weak = (unsigned char)(flags >> 9);
        if (weak & 1)
            Scaleform_GFx_AS3_Value_AddRefWeakRef(value);
        else
            Scaleform_GFx_AS3_Value_AddRefInternal(value);
    }
}

inline void releaseValue(Value* value)
{
    unsigned long flags = value->Flags;
    if ((int)(flags & 0x1f) > 9)
    {
        unsigned char weak = (unsigned char)(flags >> 9);
        if (weak & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(value);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(value);
    }
}

struct ThunkInfo {
    unsigned char reserved[48];
};

struct VM {
    unsigned char reserved[0xa8];
    bool HandleException;
};

extern "C" int Scaleform_GFx_AS3_ThunkFunc2_Method_part_31;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_41)(void* self, Value& result, const Value* arg1, const Value* arg2);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x14218f830
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl::XML,20,Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value const & __ptr64,Scaleform::GFx: in the 2019 PC symbols; placeholder name kept (template: Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl::XML,20,Scaleform::GFx::AS3::Value,Scalefor)
void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_46(Scaleform::GFx::AS3::ThunkInfo const& ti,
                   Scaleform::GFx::AS3::VM& vm,
                   Scaleform::GFx::AS3::Value const& obj,
                   Scaleform::GFx::AS3::Value& result,
                   unsigned int argc,
                   Scaleform::GFx::AS3::Value const* argv)
{
    using namespace Scaleform::GFx::AS3;

    (void)ti;
    void* objValue = reinterpret_cast<void*>(obj.value.words[0]);

    Value nullValue = Scaleform_GFx_AS3_Value_GetUndefined();
    Value undefinedValue = Scaleform_GFx_AS3_Value_GetUndefined();

    Value def_ags[2];
    def_ags[0] = undefinedValue;
    def_ags[1] = nullValue;

    releaseValue(&undefinedValue);
    releaseValue(&nullValue);

    const Value* arg1 = (argc > 0) ? argv : &def_ags[0];
    const Value* arg2 = (argc > 1) ? argv + 1 : &def_ags[1];

    if (!vm.HandleException)
        Scaleform_GFx_AS3_ThunkFunc2_Method_41((unsigned char*)objValue + Scaleform_GFx_AS3_ThunkFunc2_Method_part_31, result, arg1, arg2);

    releaseValue(&def_ags[1]);
    releaseValue(&def_ags[0]);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_51

// @f4 0x142191100
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_53 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_33;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_43)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_47(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_43(Scaleform_GFx_AS3_ThunkFunc2_Method_part_33 + object->unknown010, third, fourth, fifth);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_53

// @f4 0x142191120
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_54 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_34;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_44)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_48(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_44(Scaleform_GFx_AS3_ThunkFunc2_Method_part_34 + object->unknown010, third, fourth, fifth);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_54

// @f4 0x1421913f0
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_56 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_29;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_39)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_50(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_39(Scaleform_GFx_AS3_ThunkFunc2_Method_part_29 + object->unknown010, third, fourth, fifth);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_56

// @f4 0x142191410
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_57 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_35;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_46)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_51(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_46(Scaleform_GFx_AS3_ThunkFunc2_Method_part_35 + object->unknown010, third, fourth, fifth);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_57

// @f4 0x142191430
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_58 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_38;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_49)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_52(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_49(Scaleform_GFx_AS3_ThunkFunc2_Method_part_38 + object->unknown010, third, fourth, fifth);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_58

// @f4 0x142191450
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_59 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;
inline void addRef(const Value* value);

class Value {
public:
    unsigned long Flags;
    unsigned char gap[4];
    unsigned long long Bonus;
    union {
        unsigned long long words[2];
        unsigned char bytes[16];
    } value;

    Value() {}
    Value(const Value& other)
    {
        Flags = other.Flags;
        Bonus = other.Bonus;
        value.words[0] = other.value.words[0];
        value.words[1] = other.value.words[1];
        addRef(&other);
    }
    Value& operator=(const Value& other)
    {
        Flags = other.Flags;
        Bonus = other.Bonus;
        value = other.value;
        addRef(&other);
        return *this;
    }
};

extern "C" void Scaleform_GFx_AS3_Value_AddRefInternal(const Value* value);
extern "C" void Scaleform_GFx_AS3_Value_AddRefWeakRef(const Value* value);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value* value);
extern "C" const Value& Scaleform_GFx_AS3_Value_GetUndefined();

inline void addRef(const Value* value)
{
    unsigned long flags = value->Flags;
    if ((int)(flags & 0x1f) > 9)
    {
        unsigned char weak = (unsigned char)(flags >> 9);
        if (weak & 1)
            Scaleform_GFx_AS3_Value_AddRefWeakRef(value);
        else
            Scaleform_GFx_AS3_Value_AddRefInternal(value);
    }
}

inline void releaseValue(Value* value)
{
    unsigned long flags = value->Flags;
    if ((int)(flags & 0x1f) > 9)
    {
        unsigned char weak = (unsigned char)(flags >> 9);
        if (weak & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(value);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(value);
    }
}

struct ThunkInfo {
    unsigned char reserved[48];
};

struct VM {
    unsigned char reserved[0xa8];
    bool HandleException;
};

extern "C" int Scaleform_GFx_AS3_ThunkFunc2_Method_part_39;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_50)(void* self, Value& result, const Value* arg1, const Value* arg2);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x142191450
void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_53(Scaleform::GFx::AS3::ThunkInfo const& ti,
                   Scaleform::GFx::AS3::VM& vm,
                   Scaleform::GFx::AS3::Value const& obj,
                   Scaleform::GFx::AS3::Value& result,
                   unsigned int argc,
                   Scaleform::GFx::AS3::Value const* argv)
{
    using namespace Scaleform::GFx::AS3;

    (void)ti;
    void* objValue = reinterpret_cast<void*>(obj.value.words[0]);

    Value firstValue = Scaleform_GFx_AS3_Value_GetUndefined();
    Value undefinedValue = Scaleform_GFx_AS3_Value_GetUndefined();

    Value def_ags[2];
    def_ags[0] = undefinedValue;
    def_ags[1] = firstValue;

    releaseValue(&undefinedValue);
    releaseValue(&firstValue);

    const Value* arg1 = (argc > 0) ? argv : &def_ags[0];
    const Value* arg2 = (argc > 1) ? argv + 1 : &def_ags[1];

    if (!vm.HandleException)
        Scaleform_GFx_AS3_ThunkFunc2_Method_50((unsigned char*)objValue + Scaleform_GFx_AS3_ThunkFunc2_Method_part_39, result, arg1, arg2);

    releaseValue(&def_ags[1]);
    releaseValue(&def_ags[0]);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_59

// @f4 0x142191660
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_60 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;
inline void addRef(const Value* value);

class Value {
public:
    unsigned long Flags;
    unsigned char gap[4];
    unsigned long long Bonus;
    union {
        unsigned long long words[2];
        unsigned char bytes[16];
    } value;

    Value() {}
    Value(const Value& other)
    {
        Flags = other.Flags;
        Bonus = other.Bonus;
        value.words[0] = other.value.words[0];
        value.words[1] = other.value.words[1];
        addRef(&other);
    }
    Value& operator=(const Value& other)
    {
        Flags = other.Flags;
        Bonus = other.Bonus;
        value = other.value;
        addRef(&other);
        return *this;
    }
};

extern "C" void Scaleform_GFx_AS3_Value_AddRefInternal(const Value* value);
extern "C" void Scaleform_GFx_AS3_Value_AddRefWeakRef(const Value* value);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value* value);
extern "C" const Value& Scaleform_GFx_AS3_Value_GetUndefined();

inline void addRef(const Value* value)
{
    unsigned long flags = value->Flags;
    if ((int)(flags & 0x1f) > 9)
    {
        unsigned char weak = (unsigned char)(flags >> 9);
        if (weak & 1)
            Scaleform_GFx_AS3_Value_AddRefWeakRef(value);
        else
            Scaleform_GFx_AS3_Value_AddRefInternal(value);
    }
}

inline void releaseValue(Value* value)
{
    unsigned long flags = value->Flags;
    if ((int)(flags & 0x1f) > 9)
    {
        unsigned char weak = (unsigned char)(flags >> 9);
        if (weak & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(value);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(value);
    }
}

struct ThunkInfo {
    unsigned char reserved[48];
};

struct VM {
    unsigned char reserved[0xa8];
    bool HandleException;
};

extern "C" int Scaleform_GFx_AS3_ThunkFunc2_Method_part_40;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_51)(void* self, Value& result, const Value* arg1, const Value* arg2);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x142191660
void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_54(Scaleform::GFx::AS3::ThunkInfo const& ti,
                   Scaleform::GFx::AS3::VM& vm,
                   Scaleform::GFx::AS3::Value const& obj,
                   Scaleform::GFx::AS3::Value& result,
                   unsigned int argc,
                   Scaleform::GFx::AS3::Value const* argv)
{
    using namespace Scaleform::GFx::AS3;

    (void)ti;
    void* objValue = reinterpret_cast<void*>(obj.value.words[0]);

    Value firstValue = Scaleform_GFx_AS3_Value_GetUndefined();
    Value undefinedValue = Scaleform_GFx_AS3_Value_GetUndefined();

    Value def_ags[2];
    def_ags[0] = undefinedValue;
    def_ags[1] = firstValue;

    releaseValue(&undefinedValue);
    releaseValue(&firstValue);

    const Value* arg1 = (argc > 0) ? argv : &def_ags[0];
    const Value* arg2 = (argc > 1) ? argv + 1 : &def_ags[1];

    if (!vm.HandleException)
        Scaleform_GFx_AS3_ThunkFunc2_Method_51((unsigned char*)objValue + Scaleform_GFx_AS3_ThunkFunc2_Method_part_40, result, arg1, arg2);

    releaseValue(&def_ags[1]);
    releaseValue(&def_ags[0]);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_60

// @f4 0x142191870
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_61 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_41;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_52)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_55(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_52(Scaleform_GFx_AS3_ThunkFunc2_Method_part_41 + object->unknown010, third, fourth, fifth);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_61

// @f4 0x142191b40
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_63 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_36;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_47)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_57(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_47(Scaleform_GFx_AS3_ThunkFunc2_Method_part_36 + object->unknown010, third, fourth, fifth);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_63

// @f4 0x142191b60
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_64 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_37;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_48)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_58(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_48(Scaleform_GFx_AS3_ThunkFunc2_Method_part_37 + object->unknown010, third, fourth, fifth);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_All_64

// @f4 0x142191b80
namespace ns_Scaleform_Hash_Get_AS3_Obj_All {
struct Result
{
    uint64_t unk00;
    uint64_t value;
};

Result* Scaleform_HashSetBase_GetAlt_Scaleform_GFx_AS3_Instances_fl_ConstStringKey(void* a, void* b);

bool Scaleform_Hash_Get_AS3_Obj_All(void* a, void* b, uint64_t* out)
{
    Result* result = Scaleform_HashSetBase_GetAlt_Scaleform_GFx_AS3_Instances_fl_ConstStringKey(a, b);
    if (result)
    {
        if (out)
            *out = result->value;
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Hash_Get_AS3_Obj_All

// @f4 0x142191bb0
namespace ns_Scaleform_Hash_Get_Scaleform_GFx_AS3_Object_DynAttrsKey_AS3_Obj_All {
namespace Scaleform {

template <class T, int SID>
struct AllocatorLH {};

template <class C, class U, class HashF>
struct HashNode {
    struct NodeHashF {};
    struct NodeAltHashF {};

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry {
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    template <class K>
    const C* GetAlt(const K& key) const;

    void* pTable;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry> {
};

template <class C, class U, class HashF, class Allocator, class NodeType, class SetEntry, class Container>
class Hash {
public:
    const U* Get(const C& key) const;

    Container mHash;
};

// src: Scaleform GFx (Kernel/SF_Hash.h)
template <class C, class U, class HashF, class Allocator, class NodeType, class SetEntry, class Container>
const U* Hash<C, U, HashF, Allocator, NodeType, SetEntry, Container>::Get(const C& key) const {
    const NodeType* p = mHash.GetAlt(key);
    if (p)
        return &p->Second;
    return 0;
}

class ASString {
public:
    void* pNode;
};

namespace GFx {
namespace AS3 {

class Value {
public:
    uint32_t Flags;
    void* Bonus;
    void* value;
};

class Object {
public:
    struct DynAttrsKey {
        struct HashFunctor {};

        unsigned long Flags;
        ASString Name;
    };
};

}  // namespace AS3
}  // namespace GFx

typedef GFx::AS3::Object::DynAttrsKey DynKey;
typedef GFx::AS3::Value AS3Value;
typedef HashNode<DynKey, AS3Value, DynKey::HashFunctor> DynNode;
typedef AllocatorLH<DynKey, 2> DynAlloc;
typedef HashsetCachedNodeEntry<DynNode, DynNode::NodeHashF> DynEntry;
typedef HashSet<DynNode, DynNode::NodeHashF, DynNode::NodeAltHashF, DynAlloc, DynEntry> DynSet;

// src: PC_PDB_2019 0x142191bb0
template class Hash<DynKey, AS3Value, DynKey::HashFunctor, DynAlloc, DynNode, DynEntry, DynSet>;

}  // namespace Scaleform
}   // namespace ns_Scaleform_Hash_Get_Scaleform_GFx_AS3_Object_DynAttrsKey_AS3_Obj_All

// @f4 0x142191bd0
namespace ns_Scaleform_Hash_Get_u_int64 {
extern uint64_t Scaleform_HashSetBase_findIndexAlt_u_int64(void);

int64_t Scaleform_Hash_Get_u_int64(int64_t *argument1)
{
  int64_t value1;

  value1 = Scaleform_HashSetBase_findIndexAlt_u_int64();
  if ((value1 < 0) || (value1 = value1 * 0x38 + *argument1 + 0x20, value1 == 0)) {
    return 0;
  }
  return value1 + 8;
}
}   // namespace ns_Scaleform_Hash_Get_u_int64

// @f4 0x142191c10
namespace ns_Scaleform_Hash_Get_u_int64_Scaleform_GFx_AS3_Value {
namespace Scaleform {
namespace GFx { namespace AS3 {
class Value {
public:
    Value& operator=(const Value& o) { Assign(o); return *this; }
    void Assign(const Value& o);
    uint32_t Flags;
    uint64_t Bonus;
    uint64_t V1, V2;
};
}}
template <class C> class FixedSizeHash {};
template <class C, int SID> struct AllocatorDH {};
template <class C, class U, class HashF>
struct HashNode {
    struct NodeHashF {};
    struct NodeAltHashF {};
    C First;    // 00
    U Second;   // 08
};
template <class C, class HashF>
class HashsetCachedNodeEntry {
public:
    intptr_t NextInChain;
    uintptr_t HashValue;
    C Value;
};
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uintptr_t EntryCount;
        uintptr_t SizeMask;
    };
    Entry& E(intptr_t index) const { return reinterpret_cast<Entry*>(pTable + 1)[index]; }
    template <class K>
    const C* GetAlt(const K& key) const {
        intptr_t index = findIndexAlt(key);
        if (index >= 0)
            return &E(index).Value;
        return 0;
    }
private:
    template <class K> intptr_t findIndexAlt(const K& key) const;
    TableType* pTable;
};
template <class C, class HashF, class AltHashF, int SID, class Entry>
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry> {
};
template <class C, class U, class HashF, class Allocator, class HashNodeT, class Entry, class Container>
class Hash {
public:
    bool Get(const C& key, U* pvalue) const;
    Container mHash;
};
}

using namespace Scaleform;
using Scaleform::GFx::AS3::Value;
typedef HashNode<uint64_t, Value, FixedSizeHash<uint64_t> > ValueNode;
typedef HashsetCachedNodeEntry<ValueNode, ValueNode::NodeHashF> ValueEntry;
typedef HashSetDH<ValueNode, ValueNode::NodeHashF, ValueNode::NodeAltHashF, 2, ValueEntry> ValueSet;
typedef Hash<uint64_t, Value, FixedSizeHash<uint64_t>, AllocatorDH<uint64_t, 2>, ValueNode, ValueEntry, ValueSet> ValueHash;

// src: PC_PDB_2019 0x142191c10
template <>
bool ValueHash::Get(const uint64_t& key, Value* pvalue) const {
    const ValueNode* p = mHash.GetAlt(key);
    if (p) {
        if (pvalue)
            *pvalue = p->Second;
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Hash_Get_u_int64_Scaleform_GFx_AS3_Value

// @f4 0x142191c90
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_GetAttributes {
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_Instances_fl_XML_GetAttributes() {
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_GetAttributes

// @f4 0x142191e90
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_GetChildIndex {
namespace Scaleform { namespace GFx { namespace AS3 {

struct CheckResult { bool Result; };

namespace Instances { namespace fl {

class XML {
public:
    CheckResult* GetChildIndex(unsigned char& out) const;
};

// src: PC_PDB_2019 0x142191e90
CheckResult* XML::GetChildIndex(unsigned char& out) const {
    out = 0;
    return (CheckResult*)&out;
}

}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_GetChildIndex

// @f4 0x142191ea0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_GetChildIndex {
struct Container
{
    uint8_t unk00[0x48];
    void* owner;
};

struct Owner
{
    uint8_t unk00[0x88];
    void** items;
    uint64_t count;
};

bool* Scaleform_GFx_AS3_Instances_fl_XMLElement_GetChildIndex(Container* container, bool* result, uint64_t* index)
{
    Owner* owner = (Owner*)container->owner;
    if (owner != 0)
    {
        uint64_t count = owner->count;
        *index = 0;
        if (count != 0)
        {
            do
            {
                uint64_t i = *index;
                if (owner->items[i] == container)
                {
                    *result = true;
                    return result;
                }
                uint64_t next = i + 1;
                *index = next;
            } while (*index < count);
        }
    }
    *result = false;
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_GetChildIndex

// @f4 0x142191ef0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_GetChildren_AS3_Obj_All {
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_Instances_fl_XML_GetChildren_AS3_Obj_All() {
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_GetChildren_AS3_Obj_All

// @f4 0x142191f00
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_GetChildren_AS3_Obj_All_2 {
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_Instances_fl_XML_GetChildren_AS3_Obj_All_2() {
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_GetChildren_AS3_Obj_All_2

// @f4 0x142191f10
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_GetChildren_AS3_Obj_All {
// vtable of the GetChildren child collector (not in the symbol map)
extern const void* const Scaleform_GFx_AS3_Instances_fl_ChildGet_vftable[];

namespace Scaleform
{
    typedef size_t UPInt;
    typedef unsigned long UInt32;

    // src: Scaleform SDK (ArrayLH<T>: data, size, capacity)
    template <class T>
    class ArrayLH
    {
    public:
        UPInt GetSize() const { return Size; }
        T& operator[](UPInt i) { return Data[i]; }

        T* Data;        // 00
        UPInt Size;     // 08
        UPInt Policy;   // 10
    };

namespace GFx
{
namespace AS3
{
    // src: Scaleform SDK (CheckResult: a returned success flag)
    class CheckResult
    {
    public:
        CheckResult(bool v) : Result(v) {}
        operator bool() const { return Result; }

        bool Result;
    };

    // src: Scaleform SDK (AS3::SPtr<T>)
    template <class T>
    class SPtr
    {
    public:
        T& operator*() const { return *pObject; }

        T* pObject;
    };

    class Multiname;

    CheckResult GetVectorInd(const Multiname& prop_name, UInt32& ind);

namespace Instances
{
namespace fl
{
    // src: PC_PDB_2019 (Scaleform::GFx::AS3::Instances::fl::XML, reduced)
    class XML
    {
    public:
        virtual void GetChildren(class XMLList& list, const Multiname& prop_name);

        char XMLData[0x48];
    };

    // src: PC_PDB_2019 (Scaleform::GFx::AS3::Instances::fl::XMLList, reduced)
    class XMLList
    {
    public:
        void Apppend(XML& v);
    };

    // src: PC_PDB_2019 (Scaleform::GFx::AS3::Instances::fl::XMLElement, reduced)
    class XMLElement : public XML
    {
    public:
        // src: Scaleform SDK (XMLElement::CallBack: called for each matching child)
        class CallBack
        {
        public:
            CallBack(const void* const* vt) : vtable(vt) {}

            const void* const* vtable;
        };

        virtual void GetChildren(XMLList& list, const Multiname& prop_name);

        UInt32 ForEachChild(const Multiname& prop_name, CallBack& cb);

        char XMLElementData[0x38];
        ArrayLH<SPtr<XML> > Children;   // 88
    };

    // src: PC_PDB_2019 0x142191f10
    void XMLElement::GetChildren(XMLList& list, const Multiname& prop_name)
    {
        UInt32 ind;
        if (GetVectorInd(prop_name, ind))
        {
            if (ind <= Children.GetSize())
                list.Apppend(*Children[ind]);
        }
        else
        {
            // src: Scaleform SDK (appends every child that matches the name to the list)
            struct ChildCollector : public CallBack
            {
                ChildCollector(XMLElement& e, XMLList& l) : CallBack(Scaleform_GFx_AS3_Instances_fl_ChildGet_vftable), Elem(e), List(l) {}

                XMLElement& Elem;
                XMLList& List;
            };

            ChildCollector cb(*this, list);
            ForEachChild(prop_name, cb);
        }
    }
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_GetChildren_AS3_Obj_All

// @f4 0x142191fb0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_GetChildren_AS3_Obj_All_2 {
// src: PC_PDB_2019 0x142191fb0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, virtual slots, enum values, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (SFstrcmp)
    inline int SFstrcmp(const char* dest, const char* src)
    {
        return strcmp(dest, src);
    }

    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Id>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (members)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, operator=, GetSize, operator[])
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        const ArrayBase& operator=(const ArrayBase& other);

        unsigned __int64 GetSize() const { return Data.Size; }
        T& operator[](unsigned __int64 index) { return Data.Data[index]; }

        ArrayData<T, Allocation, Sizing> Data;
    };

    template <class T, int Id, class Sizing>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Id>, Sizing> >
    {
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (members)
        struct ASStringNode
        {
            const char* pData;
            uint8_t unknown008[0x18];
            unsigned int Size;
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base, GetBuffer, GetSize, IsEmpty)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            const char* GetBuffer() const { return pNode->pData; }
            unsigned int GetSize() const { return pNode->Size; }
            bool IsEmpty() const { return GetSize() == 0; }
        };

        // src: PDB 1.10.155 (base, operator==, operator!=)
        class ASString : public ASConstString
        {
        public:
            bool operator==(const char* str) const { return SFstrcmp(GetBuffer(), str) == 0; }
            bool operator!=(const ASString& other) const { return pNode != other.pNode; }
        };

        namespace AS3
        {
            // src: PDB 1.10.155 (slots, layout)
            class Object
            {
            public:
                virtual void unknown000();
                virtual ~Object();
                virtual void unknown010();
                virtual void unknown018();
                virtual void unknown020();
                virtual void unknown028();
                virtual void unknown030();
                virtual void unknown038();
                virtual void unknownVirtual040();
                virtual void unknown048();
                virtual void unknownVirtual050();
                virtual void unknown058();
                virtual void unknown060();
                virtual void unknown068();
                virtual void unknown070();
                virtual void unknown078();
                virtual void unknown080();
                virtual void unknown088();
                virtual void unknown090();
                virtual void unknown098();

                uint8_t unknown008[0x38];
            };

            class Instance : public Object
            {
            };

            template <class T> class SPtr;

            namespace Instances
            {
                namespace fl
                {
                    class XMLList;

                    class Object : public Instance
                    {
                    };

                    // src: PDB 1.10.155 (Kind, slots, layout)
                    class XML : public Object
                    {
                    public:
                        enum Kind
                        {
                            kNone = 0,
                            kElement = 1,
                            kText = 2,
                            kComment = 3,
                            kInstruction = 4,
                            kAttr = 5
                        };

                        virtual void unknown0a0();
                        virtual void unknown0a8();
                        virtual void unknown0b0();
                        virtual void unknown0b8();
                        virtual void unknown0c0();
                        virtual void unknown0c8();
                        virtual Kind GetKind() const;
                        virtual void unknown0d8();
                        virtual void unknown0e0();
                        virtual void unknown0e8();
                        virtual const ASString& GetName() const;
                        virtual void unknown0f8();
                        virtual void unknown100();
                        virtual void unknown108();
                        virtual void unknown110();
                        virtual void unknown118();
                        virtual void GetChildren(XMLList& list, Kind k, const ASString* name);

                        uint8_t unknown040[0x10];
                    };

                    class XMLProcInstr : public XML
                    {
                    };
                }
            }

            // src: PDB 1.10.155 (member, operator T*)
            template <>
            class SPtr<Instances::fl::XML>
            {
            public:
                operator Instances::fl::XML*() const { return pObject; }

                Instances::fl::XML* pObject;
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (base, member, Apppend)
                    class XMLList : public Object
                    {
                    public:
                        void Apppend(XML& node);

                        uint8_t unknown040[0x18];
                        ArrayLH<SPtr<XML>, 2, ArrayDefaultPolicy> List;
                    };

                    // src: PDB 1.10.155 (base, member, GetChildren)
                    class XMLElement : public XML
                    {
                    public:
                        virtual void GetChildren(XMLList& list, Kind k, const ASString* name);

                        uint8_t unknown050[0x38];
                        ArrayLH<SPtr<XML>, 2, ArrayDefaultPolicy> Children;
                    };

                    void XMLElement::GetChildren(XMLList& list, Kind k, const ASString* name)
                    {
                        if (k == kNone)
                        {
                            list.List = Children;
                        }
                        else
                        {
                            bool all = !name || name->IsEmpty() || (*name == "*");

                            const unsigned __int64 count = Children.GetSize();
                            for (unsigned __int64 i = 0; i < count; ++i)
                            {
                                XML* child = Children[i];
                                const Kind childKind = child->GetKind();

                                if (childKind == k)
                                {
                                    if (childKind == kInstruction && name)
                                    {
                                        XMLProcInstr* instruction = static_cast<XMLProcInstr*>(child);

                                        if (!all && instruction->GetName() != *name)
                                        {
                                            continue;
                                        }
                                    }

                                    list.Apppend(*child);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_GetChildren_AS3_Obj_All_2

// @f4 0x142192310
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_GetCurrNamespace {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x1a8];
    void* m1a8; // +0x1a8
};


void* Scaleform_GFx_AS3_Instances_fl_XML_GetCurrNamespace(Object* apArg1)
{
    return apArg1->m28->m80->m1a8;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_GetCurrNamespace

// @f4 0x142192330
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLAttr_GetCurrNamespace {
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 value;
};
unsigned __int64 Scaleform_GFx_AS3_Instances_fl_XMLAttr_GetCurrNamespace(const Record* record)
{
    return record->value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLAttr_GetCurrNamespace

// @f4 0x142192340
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_GetCurrNamespace {
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 value;
};
unsigned __int64 Scaleform_GFx_AS3_Instances_fl_XMLElement_GetCurrNamespace(const Record* record)
{
    return record->value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_GetCurrNamespace

// @f4 0x142192350
namespace ns_Scaleform_GFx_AS3_XMLParser_GetCurrNode {
// Accessor for the callback object (RTTI: bnet::Callback<bnet_std::void_t,
// bnet::HttpResponseInfo>, virtual slot 3): returns the pointer held at offset 0x18.
class Unk {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* Scaleform_GFx_AS3_XMLParser_GetCurrNode();
};

void* Unk::Scaleform_GFx_AS3_XMLParser_GetCurrNode() {
    return unk18;
}
}   // namespace ns_Scaleform_GFx_AS3_XMLParser_GetCurrNode

// @f4 0x142192410
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_GetDescendants {
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_Instances_fl_XML_GetDescendants() {
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_GetDescendants

// @f4 0x142192420
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_GetDescendants {
struct Element;
struct Helper;

struct Record
{
    uint32_t flags;
    uint8_t unk04[0x0c];
    uint32_t kind;
};

struct HelperTable
{
    void* unk00;
    bool (*matches)(Helper* self, uint64_t index);
};

extern "C" HelperTable Scaleform_GFx_AS3_Instances_fl_AttrGet_vftable;

struct Helper
{
    HelperTable* table;
    void* owner;
    void* target;
};

struct Element
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38(void* target, Record* record);
};

struct Owner
{
    uint8_t unk00[0x70];
    Element** array1;
    uint64_t count1;
    uint8_t unk80[0x08];
    Element** array2;
    uint64_t count2;
};

bool Scaleform_GFx_AS3_Instances_fl_XML_Matches(Element* element, Record* record);
void Scaleform_GFx_AS3_Instances_fl_XMLList_Apppend_Scaleform_GFx_AS3_Instances_fl_XML(void* target, Element* element);

void Scaleform_GFx_AS3_Instances_fl_XMLElement_GetDescendants(Owner* owner, void* target, Record* record)
{
    void* capturedTarget = target;
    uint64_t i = 0;

    if (((uint8_t)(record->flags >> 3) & 1) != 0) {
        Helper helper;
        helper.owner = owner;
        helper.target = target;
        helper.table = &Scaleform_GFx_AS3_Instances_fl_AttrGet_vftable;
        if ((record->kind & 0x1f) == 0xa) {
            uint64_t count = owner->count1;
            uint64_t j = i;
            for (; j < count; ++j) {
                Element* element = owner->array1[j];
                if (Scaleform_GFx_AS3_Instances_fl_XML_Matches(element, record)) {
                    if (!helper.table->matches(&helper, j))
                        break;
                }
            }
        }
    }

    uint64_t count2 = owner->count2;
    for (; i < count2; ++i) {
        Element* element = owner->array2[i];
        if (((uint8_t)(record->flags >> 3) & 1) == 0) {
            if (Scaleform_GFx_AS3_Instances_fl_XML_Matches(element, record))
                Scaleform_GFx_AS3_Instances_fl_XMLList_Apppend_Scaleform_GFx_AS3_Instances_fl_XML(capturedTarget, element);
        }
        element->unk38(capturedTarget, record);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_GetDescendants

// @f4 0x142192520
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_GetDescendants {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);

void Scaleform_GFx_AS3_Instances_fl_XMLList_GetDescendants(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint64_t value1;
  int64_t *value2;
  uint64_t value3;

  value1 = *(uint64_t *)(argument1 + 0x60);
  value3 = 0;
  if (value1 != 0) {
    do {
      value2 = *(int64_t **)(*(int64_t *)(argument1 + 0x58) + value3 * 8);
      ((Callback3V)(*(uint64_t *)(*value2 + 0x38)))((uint64_t)(value2), (uint64_t)(argument2), (uint64_t)(argument3));
      value3 = value3 + 1;
    } while (value3 < value1);
  }
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_GetDescendants

// @f4 0x142192590
namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_GetDynamicProperty {
// src: PC_PDB_2019 0x142192590
// Scaleform::GFx::AS3::Instances::fl::Array::GetDynamicProperty(AbsoluteIndex ind, Value& value)

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
public:
    void Assign(const Value& other);
};

namespace Impl {
class SparseArray {
public:
    const Value& At(unsigned __int64 index) const;
};
} // namespace Impl

class AbsoluteIndex {
public:
    unsigned int Index;
    unsigned int unk04;
};

namespace Instances {
namespace fl {

class Object {
public:
    void* vftable;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
};

class Array : public Object {
public:
    Impl::SparseArray SA;   // +0x40

    void GetDynamicProperty(AbsoluteIndex ind, Value& value);
};

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

using namespace Scaleform::GFx::AS3;
using namespace Scaleform::GFx::AS3::Instances::fl;

void Array::GetDynamicProperty(AbsoluteIndex ind, Value& value) {
    value.Assign(SA.At(ind.Index));
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_GetDynamicProperty

// @f4 0x1421925c0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_GetDynamicProperty {
// src: PC_PDB_2019 0x1421925c0

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Object
{
public:
    virtual ~Object();

private:
    unsigned char m_reserved[56];
};

class AbsoluteIndex
{
public:
    __int64 Index;
};

class Value
{
public:
    void Assign(Object* pObject);

private:
    unsigned long Flags;
    unsigned __int64 m_bonus;
    unsigned __int64 m_value0;
    unsigned __int64 m_value1;
};

struct ArrayDefaultPolicy
{
};

template <typename T, class Policy>
class ArrayBase
{
public:
    T* pData;
    unsigned __int64 Size;

    T& operator[](unsigned int index) const { return pData[index]; }
};

template <typename T, int N, class Policy>
class ArrayLH : public ArrayBase<T, Policy>
{
};

namespace Instances
{
namespace fl
{
class Object : public AS3::Object
{
};

class XMLList : public Object
{
public:
    virtual void GetDynamicProperty(AbsoluteIndex ind, Value& value);

private:
    void* TargetObject;
    void* TargetProperty;
    void* TargetNamespace;
    ArrayLH<AS3::Object*, 2, ArrayDefaultPolicy> List;
};

void XMLList::GetDynamicProperty(AbsoluteIndex ind, Value& value)
{
    value.Assign(List[(unsigned int)ind.Index]);
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_GetDynamicProperty

// @f4 0x142192620
namespace ns_Scaleform_GFx_AS3_InstanceTraits_UserDefined_GetFile {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0xd8];
    Object2* md8; // +0xd8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    uint8_t pad8[0x20];
    Object3* m28; // +0x28
    uint8_t pad30[0x10];
    unsigned char m40; // +0x40
};

struct Object3
{
    uint8_t pad0[0x80];
    Object4* m80; // +0x80
    uint8_t pad88[0x68];
    void* mf0; // +0xf0
};

struct Object4
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};

void Scaleform_GFx_AS3_VM_ExecuteCode(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_UserDefined_GetFile(Object* apArg1)
{
    void* value2 = apArg1->md8;
    if (apArg1->md8->m40 == 0)
    {
        Object2* value = apArg1->md8;
        apArg1->md8->vf20();
        if (value->m28->m80->ma8 == 0)
        {
            Scaleform_GFx_AS3_VM_ExecuteCode(value->m28->m80, 1);
        }
        value2 = value;
    }
    return apArg1->md8->m28->mf0;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_UserDefined_GetFile

// @f4 0x142192690
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObjectScript_GetFilePtr {
struct Object;

struct Object
{
    uint8_t pad0[0xf0];
    void* mf0; // +0xf0
};


void* Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObjectScript_GetFilePtr(Object* apArg1)
{
    return apArg1->mf0;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObjectScript_GetFilePtr

// @f4 0x1421926a0
namespace ns_Scaleform_GFx_AS3_ClassTraits_UserDefined_GetFilePtr {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    void* md0; // +0xd0
};


void* Scaleform_GFx_AS3_ClassTraits_UserDefined_GetFilePtr(Object* apArg1)
{
    return apArg1->md0;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_UserDefined_GetFilePtr

// @f4 0x1421926b0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_UserDefined_GetFilePtr {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0xd8];
    Object2* md8; // +0xd8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    uint8_t pad8[0x20];
    Object3* m28; // +0x28
    uint8_t pad30[0x10];
    unsigned char m40; // +0x40
};

struct Object3
{
    uint8_t pad0[0x80];
    Object4* m80; // +0x80
    uint8_t pad88[0x68];
    void* mf0; // +0xf0
};

struct Object4
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};

void Scaleform_GFx_AS3_VM_ExecuteCode(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_UserDefined_GetFilePtr(Object* apArg1)
{
    void* value2 = apArg1->md8;
    if (apArg1->md8->m40 == 0)
    {
        Object2* value = apArg1->md8;
        apArg1->md8->vf20();
        if (value->m28->m80->ma8 == 0)
        {
            Scaleform_GFx_AS3_VM_ExecuteCode(value->m28->m80, 1);
        }
        value2 = value;
    }
    return apArg1->md8->m28->mf0;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_UserDefined_GetFilePtr

// @f4 0x142192740
namespace ns_Scaleform_GFx_AS3_InstanceTraits_Activation_GetFixedMemSize {
// src: PC_PDB_2019 0x142192740
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace InstanceTraits {
namespace fl {

class GlobalObjectScript {
public:
    virtual unsigned int GetFixedMemSize() const;
};

unsigned int GlobalObjectScript::GetFixedMemSize() const
{
    return 0x40;
}

} // namespace fl
} // namespace InstanceTraits
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_Activation_GetFixedMemSize

// @f4 0x142192750
namespace ns_Scaleform_GFx_AS3_InstanceTraits_Function_GetFixedMemSize {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace InstanceTraits
{

class Function
{
public:
    // src: PC_PDB_2019 0x142192750
    virtual unsigned int GetFixedMemSize() const;
};

unsigned int Function::GetFixedMemSize() const
{
    return 104;
}

} // namespace InstanceTraits
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_Function_GetFixedMemSize

// @f4 0x142192760
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObjectScript_GetFixedMemSize {
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits {
class UserDefined { public: virtual unsigned int GetFixedMemSize() const; };
// src: PC_PDB_2019 0x142192760
unsigned int UserDefined::GetFixedMemSize() const { return 72; }
} } } }
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObjectScript_GetFixedMemSize

// @f4 0x142192770
namespace ns_Scaleform_GFx_AS3_ClassTraits_UserDefined_GetFixedMemSize {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace ClassTraits {

class UserDefined {
public:
    virtual unsigned int GetFixedMemSize() const;
};

} // namespace ClassTraits
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x142192770
unsigned int Scaleform::GFx::AS3::ClassTraits::UserDefined::GetFixedMemSize() const
{
    return 80u;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_UserDefined_GetFixedMemSize

// @f4 0x142192860
namespace ns_Scaleform_GFx_AS3_InstanceTraits_Function_GetGOS {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x100];
    Object2* m100; // +0x100
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    uint8_t pad8[0x20];
    Object3* m28; // +0x28
    uint8_t pad30[0x10];
    unsigned char m40; // +0x40
};

struct Object3
{
    uint8_t pad0[0x80];
    Object4* m80; // +0x80
};

struct Object4
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};

void Scaleform_GFx_AS3_VM_ExecuteCode(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_Function_GetGOS(Object* apArg1)
{
    if (apArg1->m100->m40 == 0)
    {
        Object2* value = apArg1->m100;
        apArg1->m100->vf20();
        if (value->m28->m80->ma8 == 0)
        {
            Scaleform_GFx_AS3_VM_ExecuteCode(value->m28->m80, 1);
        }
    }
    return apArg1->m100;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_Function_GetGOS

// @f4 0x1421928d0
namespace ns_Scaleform_GFx_AS3_ClassTraits_UserDefined_GetGlobalObjectScript {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xc8];
    Object2* mc8; // +0xc8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
};


void Scaleform_GFx_AS3_ClassTraits_UserDefined_GetGlobalObjectScript(Object* apArg1)
{
    apArg1->mc8->vf9();
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_UserDefined_GetGlobalObjectScript

// @f4 0x1421928e0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_UserDefined_GetGlobalObjectScript {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0xd8];
    Object2* md8; // +0xd8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    uint8_t pad8[0x20];
    Object3* m28; // +0x28
    uint8_t pad30[0x10];
    unsigned char m40; // +0x40
};

struct Object3
{
    uint8_t pad0[0x80];
    Object4* m80; // +0x80
};

struct Object4
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};

void Scaleform_GFx_AS3_VM_ExecuteCode(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_UserDefined_GetGlobalObjectScript(Object* apArg1)
{
    if (apArg1->md8->m40 == 0)
    {
        Object2* value = apArg1->md8;
        apArg1->md8->vf20();
        if (value->m28->m80->ma8 == 0)
        {
            Scaleform_GFx_AS3_VM_ExecuteCode(value->m28->m80, 1);
        }
    }
    return apArg1->md8;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_UserDefined_GetGlobalObjectScript

// @f4 0x142192a00
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_GetInScopeNamespaces {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_AS3_Instances_fl_XML_GetInScopeNamespaces();
};

int BGSActionData::Scaleform_GFx_AS3_Instances_fl_XML_GetInScopeNamespaces() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_GetInScopeNamespaces

// @f4 0x142192a10
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_GetInScopeNamespaces {
namespace Scaleform {
class ArrayDefaultPolicy;
template<class T,int Stat,class Policy> class ArrayLH { public: unsigned __int64 storage[3]; };
namespace GFx { namespace AS3 {
template<class T> class SPtr;
namespace Instances { namespace fl {
class Namespace;
typedef ArrayLH<SPtr<Namespace>,2,ArrayDefaultPolicy> NamespaceArray;
class XMLElement { public:
 unsigned __int64 baseXML[9]; void* Ns; NamespaceArray Namespaces;
 virtual const NamespaceArray* GetInScopeNamespaces() const;
};
// src: PC_PDB_2019 0x142192a10
const NamespaceArray* XMLElement::GetInScopeNamespaces() const { return &Namespaces; }
} } } } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_GetInScopeNamespaces

// @f4 0x142192a20
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Namespace_GetInternedInstance {
struct Object;

struct Object
{
    uint8_t pad0[0xf0];
    void* mf0; // +0xf0
};

void Scaleform_GFx_AS3_NamespaceInstanceFactory_GetNamespace(void*);

void Scaleform_GFx_AS3_InstanceTraits_fl_Namespace_GetInternedInstance(Object* apArg1)
{
    Scaleform_GFx_AS3_NamespaceInstanceFactory_GetNamespace(apArg1->mf0);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Namespace_GetInternedInstance

// @f4 0x142192a30
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_GetKind {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_AS3_Instances_fl_XML_GetKind();
};

int BGSActionData::Scaleform_GFx_AS3_Instances_fl_XML_GetKind() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_GetKind

// @f4 0x142192a40
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLAttr_GetKind {
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {
class XML { public: enum Kind { Element = 5 }; };
class XMLElement : public XML { public: virtual Kind GetKind() const; };
// src: PC_PDB_2019 0x142192a40
XML::Kind XMLElement::GetKind() const { return Element; }
} } } } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLAttr_GetKind

// @f4 0x142192a50
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLComment_GetKind {
// src: RTTI, NiColorInterpolator, virtual function slot 63.
int Scaleform_GFx_AS3_Instances_fl_XMLComment_GetKind()
{
    return 3;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLComment_GetKind

// @f4 0x142192a60
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_GetKind {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int Scaleform_GFx_AS3_Instances_fl_XMLElement_GetKind()
{
    return 1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_GetKind

// @f4 0x142192a70
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLProcInstr_GetKind {
// Fixed result: always reports four.
int Scaleform_GFx_AS3_Instances_fl_XMLProcInstr_GetKind()
{
    return 4;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLProcInstr_GetKind

// @f4 0x142192a80
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLText_GetKind {
// src: PC_PDB_2019 0x142192a80
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

struct XML {
    enum Kind {
        Kind_Text = 2
    };
    virtual Kind GetKind() const;
};

struct XMLText : XML {
    virtual Kind GetKind() const;
};

XML::Kind XMLText::GetKind() const {
    return Kind_Text;
}

}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLText_GetKind

// @f4 0x142192a90
namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_GetLeftEqualInd {
// src: PC_PDB_2019 0x142192a90
namespace Scaleform {
template <class K> class FixedSizeHash {
public:
    size_t operator()(K const& data) const {
        size_t i = sizeof(K); size_t hash = 0x1505;
        unsigned char const* bytes = (unsigned char const*)&data;
        do { --i; size_t product = hash * 0x1003f; hash = bytes[i] + product; } while (i);
        return hash;
    }
};
template <class C, class U, class H> struct HashNode {
    C First; U Second;
    template <class K> bool operator==(K const& src) const { return First == src; }
    template <class K> static unsigned __int64 CalcHash(K const& data) { return H()(data); }
    unsigned __int64 GetHash() const { return H()(First); }
    struct NodeHashF { template <class K> unsigned __int64 operator()(K const& data) const { return data.GetHash(); } };
    struct NodeAltHashF { template <class K> unsigned __int64 operator()(K const& data) const { return HashNode::CalcHash(data); } };
};
template <class C, class HashF> class HashsetCachedNodeEntry {
public:
    size_t NextInChain; size_t CachedHash; C Value;
    bool IsEmpty() const { return NextInChain == (size_t)-2; }
    size_t GetCachedHash(size_t) const { return CachedHash; }
};
typedef struct { size_t EntryCount; size_t SizeMask; } TableType;
namespace GFx { namespace AS3 {
class Value { public: unsigned int Flags; unsigned int Pad; unsigned __int64 D0, D1, D2; };
namespace Impl {
typedef HashNode<unsigned __int64, Scaleform::GFx::AS3::Value, Scaleform::FixedSizeHash<unsigned __int64> > Node_t;
typedef HashsetCachedNodeEntry<Node_t, Node_t::NodeHashF> Entry_t;
class HashSet {
public:
    TableType* pTable;
    const Entry_t& E(size_t index) const { return *(((const Entry_t*)(pTable + 1)) + index); }
};
class SparseArray {
    unsigned __int64 Length, ValueHLowInd, ValueHHighInd;
    char pad_default[32]; char pad_valueA[32]; HashSet ValueH;
private:
    unsigned __int64 GetLeftEqualInd(unsigned __int64 start_from) const;
};
unsigned __int64 SparseArray::GetLeftEqualInd(unsigned __int64 start_from) const
{
    if ((__int64)start_from < 0)
        return start_from;
    HashSet const& hs = ValueH;
    TableType* const tbl = hs.pTable;
    do
    {
        unsigned __int64 hval = start_from;
        if (!tbl)
            continue;
        size_t hashValue = Node_t::NodeAltHashF()(hval) & tbl->SizeMask;
        size_t index = hashValue;
        const Entry_t* e = &hs.E(index);
        if (e->IsEmpty())
            continue;
        if (e->GetCachedHash(tbl->SizeMask) != index)
            continue;
        for (;;)
        {
            if (e->GetCachedHash(tbl->SizeMask) == hashValue && e->Value.First == start_from)
            {
                if ((__int64)index < 0)
                    break;
                if (&hs.E(index).Value)
                    return start_from;
                break;
            }
            size_t next = e->NextInChain;
            if (next == (size_t)-1)
                break;
            index = next;
            e = &hs.E(index);
        }
    } while ((__int64)--start_from >= 0);
    return start_from;
}
}}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_GetLeftEqualInd

// @f4 0x142192b50
namespace ns_Scaleform_DelegatedFile_GetLength {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
};


void Scaleform_DelegatedFile_GetLength(Object* apArg1)
{
    apArg1->m10->vf6();
}
}   // namespace ns_Scaleform_DelegatedFile_GetLength

// @f4 0x142192bd0
namespace ns_Scaleform_GFx_AS3_ASVM_GetLogState {
namespace Scaleform {
class RefCountVImpl { public: virtual ~RefCountVImpl(); void Scaleform_RefCountImpl_Release() const; /* Release */ volatile int RefCount; };
template <class C>
class Ptr {
public:
    ~Ptr() { if (pObject) pObject->Scaleform_RefCountImpl_Release(); }
    C* GetPtr() const { return pObject; }
    C* pObject;
};
namespace GFx {
class LogState : public RefCountVImpl {};
class StateBag { public: Ptr<LogState> GetLogState() const; };
class MovieImpl { public: uint64_t unk00, unk08; StateBag States; };
class MovieRoot { public: uint64_t unk00, unk08; MovieImpl* pMovieImpl; };
namespace AS3 {
class ASVM {
public:
    LogState* GetLogState() const;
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
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    MovieRoot* pMovieRoot;   // 2d0
};
}
}}

// src: PC_PDB_2019 0x142192bd0
Scaleform::GFx::LogState* Scaleform::GFx::AS3::ASVM::GetLogState() const {
    return pMovieRoot->pMovieImpl->States.GetLogState().GetPtr();
}
}   // namespace ns_Scaleform_GFx_AS3_ASVM_GetLogState

// @f4 0x142192c60
namespace ns_Scaleform_GFx_AS3_Instances_Function_GetMaxParamNum {
// src: PC_PDB_2019 0x142192c60

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct MethodInfo;

template <class T>
struct ArrayLH_POD {
    T* Data;
    int Size;
    int Capacity;
    T operator[](int i) const { return Data[i]; }
};

struct MethodInfo {
    unsigned char Flags;
    int RetTypeInd;
    int MethodBodyInfoInd;
    ArrayLH_POD<unsigned int> ParamTypes;
};

struct MethodBodyInfo {
    unsigned char Prefix[0x18];
    int method_info_ind;
};

struct MethodTable {
    ArrayLH_POD<MethodInfo*> Info;
    unsigned char Rest[8];
};

struct MethodBodyTable {
    ArrayLH_POD<MethodBodyInfo*> Info;
    unsigned char Rest[8];
};

namespace Abc {
struct File {
    unsigned char Prefix[0xe0];
    MethodTable Methods;
    unsigned char Between[0x158 - 0xe0 - sizeof(MethodTable)];
    MethodBodyTable MethodBodies;
};
}

struct VMAbcFile {
    unsigned char Prefix[0x98];
    Abc::File* File;
};

namespace InstanceTraits {
struct Function {
    unsigned char Prefix[0xf0];
    int MethodInfoInd;
    VMAbcFile* File;
};
}

namespace Instances {
class Function {
public:
    virtual unsigned long GetMaxParamNum() const;
private:
    unsigned char Prefix[0x20];
    InstanceTraits::Function* pTraits;
};
}
}
}
}

using namespace Scaleform::GFx::AS3;

unsigned long Instances::Function::GetMaxParamNum() const
{
    InstanceTraits::Function* t = pTraits;
    const MethodInfo* mi = t->File->File->Methods.Info[t->MethodInfoInd];
    const MethodBodyInfo* mb = t->File->File->MethodBodies.Info[mi->MethodBodyInfoInd];
    const MethodInfo* def = pTraits->File->File->Methods.Info[mb->method_info_ind];

    return def->ParamTypes.Size;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_Function_GetMaxParamNum

// @f4 0x142192cc0
namespace ns_Scaleform_GFx_AS3_Instances_FunctionBase_GetMaxParamNum {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_AS3_Instances_FunctionBase_GetMaxParamNum();
};

int BGSActionData::Scaleform_GFx_AS3_Instances_FunctionBase_GetMaxParamNum() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_FunctionBase_GetMaxParamNum

// @f4 0x142192cd0
namespace ns_Scaleform_GFx_AS3_Abc_MethodInfo_GetMethodBodyInfo {
struct IndexedTable {
    uint32_t unk00;
    uint32_t unk04;
    int32_t index;
};

void* Scaleform_GFx_AS3_Abc_MethodInfo_GetMethodBodyInfo(IndexedTable* table, void*** arrayHolder)
{
    int64_t index = table->index;
    void** array = *arrayHolder;
    return array[index];
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_MethodInfo_GetMethodBodyInfo

// @f4 0x142192ce0
namespace ns_Scaleform_GFx_AS3_VMAbcFile_GetMethodBodyInfo {
uint64_t Scaleform_GFx_AS3_VMAbcFile_GetMethodBodyInfo(int64_t argument1,int argument2)
{
  return *(uint64_t *)
          (*(int64_t *)(*(int64_t *)(argument1 + 0x98) + 0x158) +
          (int64_t)
          *(int *)(*(int64_t *)
                    (*(int64_t *)(*(int64_t *)(argument1 + 0x98) + 0xe0) + (int64_t)argument2 * 8) +
                  8) * 8);
}
}   // namespace ns_Scaleform_GFx_AS3_VMAbcFile_GetMethodBodyInfo

// @f4 0x142192d10
namespace ns_Scaleform_GFx_AS3_InstanceTraits_Function_GetMethodBodyInfoInd {
namespace Scaleform
{

// Stand-in for the Scaleform ref-counted string handle (8 bytes, like the
// String member of Abc::File in the 2019-10-20 symbols).
class String
{
public:
    void* pData;
};

// Stand-in for the Scaleform smart pointer used by these classes; only the
// stored object pointer matters here.
template <class T>
class Ptr
{
public:
    T* pData;
    T& operator*() const { return *pData; }
    T* operator->() const { return pData; }
};

template <class T>
class SPtr
{
public:
    T* pData;
    T& operator*() const { return *pData; }
    T* operator->() const { return pData; }
};

namespace GFx
{
namespace AS3
{

namespace Abc
{

typedef long SInd;

// MethodInfo index
class MiInd
{
public:
    explicit MiInd(SInd ind = -1) : Ind(ind) {}

    SInd Get() const { return Ind; }
    bool IsValid() const { return Ind >= 0; }

private:
    SInd Ind;
};

// MethodBodyInfo index
class MbiInd
{
public:
    explicit MbiInd(SInd ind = -1) : Ind(ind) {}

    SInd Get() const { return Ind; }
    bool IsValid() const { return Ind >= 0; }

private:
    // Make sure the member variables stay with no padding
    SInd Ind;
};

// Linear (POD) array of Scaleform: the data pointer comes first, which is what
// the indexed loads below rely on.
template <class T>
class ArrayLH_POD
{
public:
    T* Data;
    unsigned long long Count;
    unsigned long long Capacity;

    unsigned long long GetSize() const { return Count; }
    T& operator[](unsigned long long i) const { return Data[i]; }
};

// AVM2 "method_info".
class MethodInfo
{
public:
    MbiInd GetMethodBodyInfoInd() const
    {
        return MbiInd(MethodBodyInfoInd);
    }

public:
    unsigned char Flags;
    SInd RetTypeInd;
    SInd MethodBodyInfoInd;
};

// MethodTable is an array of indexable MethodInfos stored in an ABC file
// Methods table (File::Methods).
class MethodTable
{
public:
    const MethodInfo& Get(Abc::MiInd ind) const
    {
        return *Info[ind.Get()];
    }

private:
    ArrayLH_POD<MethodInfo*> Info;
};

// The constant pool: string, number, namespace, multiname and trait tables.
class ConstPool
{
private:
    void* aPoolTables[25];
};

// A parsed ABC file; the parsed constant pool precedes the method table, which
// the 2019-10-20 symbols place at offset 0xe0.
class File
{
public:
    const MethodTable& GetMethods() const { return Methods; }

private:
    unsigned long DataSize;   // temporarily for parsing ...
    String Source;            // file name of the source ABC file
    unsigned short MinorVersion;
    unsigned short MajorVersion;
    ConstPool Const_Pool;
    MethodTable Methods;
};

} // namespace Abc

namespace Instances
{
namespace fl
{
class GlobalObjectScript;
}
}

class VMAbcFile;

namespace InstanceTraits
{

class CTraits
{
protected:
    // trait bookkeeping (ref-counted base, slots, name and scope tables) that
    // the 2019-10-20 symbols leave unnamed: 240 bytes up to the Function fields
    void* atraitReserved[30];
};

// A script function's traits.
class Function : public CTraits
{
public:
    VMAbcFile& GetFile() const;
    Abc::MiInd GetMethodInfoInd() const;

    Abc::MbiInd GetMethodBodyInfoInd() const;

private:
    const Abc::MiInd MethodInfoInd;
    const SPtr<VMAbcFile> File;
    const SPtr<Instances::fl::GlobalObjectScript> GOS;
};

} // namespace InstanceTraits

// A loaded ABC file in the VM.
class VMFile
{
protected:
    // VM, app domain, interned string/namespace and loaded-class tables:
    // 152 bytes up to the Abc::File handle in the 2019-10-20 symbols
    void* apvmReserved[19];
};

class VMAbcFile : public VMFile
{
public:
    const Abc::MethodTable& GetMethods() const { return File->GetMethods(); }
    const Abc::MethodInfo& GetMethodInfo(Abc::MiInd ind) const { return File->GetMethods().Get(ind); }
    Abc::MbiInd GetMethodBodyInfoInd(Abc::MiInd ind) const { return GetMethodInfo(ind).GetMethodBodyInfoInd(); }

private:
    Ptr<Abc::File> File;
};

inline VMAbcFile& InstanceTraits::Function::GetFile() const
{
    return *File;
}

inline Abc::MiInd InstanceTraits::Function::GetMethodInfoInd() const
{
    return MethodInfoInd;
}

// src: PC_PDB_2019 0x142192d10
Abc::MbiInd InstanceTraits::Function::GetMethodBodyInfoInd() const
{
    return GetFile().GetMethodBodyInfoInd(GetMethodInfoInd());
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_Function_GetMethodBodyInfoInd

// @f4 0x142192e40
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_GetName {
struct ASString {
	const char* pStr;
};

class XML {
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	ASString Text;
	void* unk48;
public:
	const ASString& GetName() const;
};

const ASString& XML::GetName() const { return Text; }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_GetName

// @f4 0x142192e50
namespace ns_Scaleform_GFx_AS3_NamespaceInstanceFactory_GetNamespace {
__int64 Scaleform_HashSetBase_findIndexCore_Scaleform_GFx_AS3_NamespaceKey_u_int64(__int64, __int64, __int64);
void Scaleform_GFx_ASStringNode_ReleaseNode(__int64, int);

__int64 Scaleform_GFx_AS3_NamespaceInstanceFactory_GetNamespace(__int64 a0, int a1, __int64 a2)
{
    __int64 v1023;
    struct { __int64 q[2]; } lframe;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    unsigned int v1010;
    __int64 v1014;
    __int64 v1011;
    unsigned int v1012;
    __int64 v1013;

    unsigned int v1015;
    __int64 v1016;
    __int64 v1017;
    __int64 v1018;

    __int64 v1032;
    __int64 v1033;
    __int64 v1034;
    unsigned int v1035;
    __int64 v1036;
    __int64 v1053;
    {
        __int64& v1006_in1 = v1006;
        __int64& a2_in1 = a2;
        __int64& v1007_in1 = v1007;
        __int64& a0_in1 = a0;
        v1006_in1 = (__int64)(*(__int64*)((char*)((__int64)(a2_in1))));
        v1007_in1 = (__int64)((__int64)(a0_in1));
    }
    v1008 = (__int64)((__int64)(a0) + (__int64)16);
    *(int*)((char*)(v1006) + 24) += (int)1;
    v1009 = (__int64)(*(__int64*)((char*)(v1008)));
    v1010 = (unsigned int)(*(int*)((char*)(v1006) + 24));
    v1011 = (unsigned int)((unsigned int)0);
    *(int*)((char*)((__int64)&lframe)) = (int)((unsigned int)(a1));
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1006);
    if (v1009 != (__int64)0) {
        v1012 = (unsigned int)(*(int*)((char*)(v1006) + 28));
        v1013 = (unsigned int)((unsigned int)(a1));
        v1014 = (__int64)((__int64)&lframe);
        v1015 = (unsigned int)(v1012 & (unsigned int)16777215);
        v1016 = (unsigned int)(v1015 << (unsigned char)2);
        v1017 = (__int64)(v1016 ^ v1013);
        v1018 = (__int64)(v1017 & (__int64)*(__int64*)((char*)(v1009) + 8));
        v1023 = (__int64)Scaleform_HashSetBase_findIndexCore_Scaleform_GFx_AS3_NamespaceKey_u_int64((__int64)(v1008), (__int64)(v1014), (__int64)(v1018));
        if (v1023 >= (__int64)0) {
            v1032 = (__int64)(v1023 + v1023);
            v1011 = (__int64)(*(__int64*)((char*)(v1009) + (v1032)*8 + 24));
            goto L142192ed6;
        }
    }
    v1033 = (__int64)(*(__int64*)((char*)(v1007) + 24));
    if (v1033 != (__int64)0) {
        v1034 = (__int64)(*(__int64*)((char*)(v1033) + 128));
        v1011 = (__int64)(*(__int64*)(424 + (char*)(v1034)));
        L142192ed6:;
    }

    v1035 = (unsigned int)(v1010 + (unsigned int)(-1));
    *(int*)((char*)(v1006) + 24) = (int)(v1035);
    if (v1035 == (unsigned int)0) {
        v1036 = (__int64)(v1006);
        Scaleform_GFx_ASStringNode_ReleaseNode((__int64)(v1036), (int)((int)(v1035)));
    }
    v1053 = (__int64)(v1011);
    return (__int64)(v1053);
}
}   // namespace ns_Scaleform_GFx_AS3_NamespaceInstanceFactory_GetNamespace

// @f4 0x142192f10
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_GetNamespace {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x1a8];
    void* m1a8; // +0x1a8
};


void* Scaleform_GFx_AS3_Instances_fl_XML_GetNamespace(Object* apArg1)
{
    return apArg1->m28->m80->m1a8;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_GetNamespace

// @f4 0x142192f30
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLAttr_GetNamespace {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {

class Namespace;

class XMLElement {
public:
    virtual void unkVirtual();
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    Namespace* Ns;

    virtual const Namespace& GetNamespace() const;
};

// src: PC_PDB_2019 0x142192f30
const Namespace& XMLElement::GetNamespace() const {
    return *Ns;
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLAttr_GetNamespace

// @f4 0x142192f40
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_GetNamespace {
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 value;
};
unsigned __int64 Scaleform_GFx_AS3_Instances_fl_XMLElement_GetNamespace(const Record* record)
{
    return record->value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_GetNamespace

// @f4 0x142192f50
namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_GetNextArrayIndex {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void Scaleform_GFx_AS3_Impl_SparseArray_GetNextArrayIndex(void*, void*);

void* Scaleform_GFx_AS3_Instances_fl_Array_GetNextArrayIndex(Object* apArg1, void* apArg2)
{
    Scaleform_GFx_AS3_Impl_SparseArray_GetNextArrayIndex(&apArg1->m40, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_GetNextArrayIndex

// @f4 0x142192f70
namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_GetNextArrayIndex {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142192f70
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
    const MemoryHeap* pHeap;
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<class C>
class FixedSizeHash
{
public:
    static inline UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
    {
        const UByte* data = (const UByte*) data_in;
        UPInt        h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (UPInt)data[size];
        }
        return h;
    }
    UPInt operator()(const C& data) const
    {
        unsigned char*  p = (unsigned char*) &data;
        int size = sizeof(C);
        return SDBM_Hash(p, size);
    }
};
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
public:
    template<class K>
    const C* GetAlt(const K& key) const
    {
        SPInt   index = findIndexAlt(key);
        if (index >= 0)
            return &E(index).Value;
        return 0;
    }
    UPInt GetSize() const
    {
        return pTable == 0 ? 0 : (UPInt)pTable->EntryCount;
    }
private:
    template<class K>
    SPInt findIndexAlt(const K& key) const
    {
        if (pTable == 0)
            return -1;
        UPInt hashValue = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }
    template<class K>
    SPInt findIndexCore(const K& key, UPInt hashValue) const
    {
        UPInt           index = hashValue;
        const Entry*    e     = &E(index);
        if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
            return -1;
        while(1)
        {
            if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
            {
                return index;
            }
            index = e->NextInChain;
            if (index == (UPInt)-1)
                break;
            e = &E(index);
        }
        return -1;
    }
    const Entry& E(UPInt index) const
    {
        return *(((Entry*) (pTable + 1)) + index);
    }
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };
    TableType*  pTable;
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
    C   First;
    U   Second;
    template<class K>
    bool operator == (const K& src) const   { return (First == src); }
    template<class K>
    static UPInt CalcHash(const K& data)   { return HashF()(data); }
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
        template<class K>
        UPInt operator()(const K& data) const { return HashNode<C,U,HashF>::CalcHash(data); }
    };
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    SPInt NextInChain;
    UPInt HashValue;
    C     Value;
    bool    IsEmpty() const            { return NextInChain == -2;  }
    UPInt   GetCachedHash(UPInt maskValue) const  { (maskValue); return HashValue; }
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
public:
    Container   mHash;
public:
    bool    Get(const C& key, U* pvalue) const
    {
        const HashNode* p = mHash.GetAlt(key);
        if (p)
        {
            if (pvalue)
                *pvalue = p->Second;
            return true;
        }
        return false;
    }
    inline UPInt   GetSize() const              { return mHash.GetSize(); }
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashDH
    : public Hash<C, U, HashF, AllocatorDH<C, SID>, HashNode, Entry,
                HashSetDH<HashNode, typename HashNode::NodeHashF,
                    typename HashNode::NodeAltHashF, SID, Entry> >
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template <typename T>
class Pickable
{
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx {
class   ASStringManager;
struct ASStringNode
{
};
struct ASStringNodeHolder
{
};
class ASConstString : protected ASStringNodeHolder
{
};
class ASString : public ASConstString
{
};
}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class VM;
namespace ClassTraits
{
    class Traits;
}
struct ThunkInfo;
namespace Abc
{
    typedef SInt32 SInd;
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Traits;
class WeakProxy;
namespace Instances
{
    class Function;
    class ThunkFunction;
}
namespace Instances {
    namespace fl
    {
        class Namespace;
    }
}
namespace InstanceTraits
{
    class Traits;
}
class Value
{
public:
    typedef Double Number;
    enum KindType
    {
        kUndefined = 0,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kMethodInd,
        kVTableInd,
        kInstanceTraits,
        kClassTraits,
        kString,
        kNamespace,
        kObject,
        kClass,
        kFunction,
        kThunkFunction,
        kThunkClosure,
        kVTableIndClosure,
    };
private:
    union Extra
    {
        Extra() : pWeakProxy(0) {}
        Extra(WeakProxy* v) : pWeakProxy(v) {}
        WeakProxy* pWeakProxy;
    };
    union V1U
    {
        bool VBool;
        SInt32 VInt;
        UInt32 VUInt;
        ASStringNode* VStr;
        Object* VObj;
        Class* VClass;
        Instances::Function* VFunct;
        const ThunkInfo* VThunk;
        Instances::ThunkFunction* VThunkFunct;
        Instances::fl::Namespace* VNs;
        InstanceTraits::Traits* ITr;
        ClassTraits::Traits* CTr;
    };
    union V2U
    {
        Object* VObj;
        const Traits* pTraits;
    };
    struct VStruct
    {
        V1U _1;
        V2U _2;
    };
    union VU
    {
    public:
        VU() {}
        VU(bool v) { VS._1.VBool = v; }
        VU(SInt32 v) { VS._1.VInt = v; }
        VU(UInt32 v) { VS._1.VUInt = v; }
        VU(float v) { VNumber = v; }
        VU(Number v) { VNumber = v; }
        VU(ASStringNode* v) { VS._1.VStr = v; }
        VU(Object* v) { VS._1.VObj = v; }
        VU(Class* v) { VS._1.VClass = v; }
        VU(Instances::Function* v) { VS._1.VFunct = v; }
        VU(const ThunkInfo& v) { VS._1.VThunk = &v; }
        VU(Instances::ThunkFunction* v) { VS._1.VThunkFunct = v; }
        VU(Instances::fl::Namespace* v) { VS._1.VNs = v; }
        VU(InstanceTraits::Traits& tr) { VS._1.ITr = &tr; }
        VU(ClassTraits::Traits& tr) { VS._1.CTr = &tr; }
        VU(Object* p, const ThunkInfo& f)
        {
            VS._2.VObj = p;
            VS._1.VThunk = &f;
        }
        VU(Object* p, SInt32 v)
        {
            VS._2.VObj = p;
            VS._1.VInt = v;
        }
        VU(SInt32 v, const Traits& tr)
        {
            VS._2.pTraits = &tr;
            VS._1.VInt = v;
        }
    public:
        operator bool&() { return VS._1.VBool; }
        operator bool() const { return VS._1.VBool; }
        operator SInt32&() { return VS._1.VInt; }
        operator SInt32() const { return VS._1.VInt; }
        operator UInt32&() { return VS._1.VUInt; }
        operator UInt32() const { return VS._1.VUInt; }
        operator UPInt() const { return VS._1.VUInt; }
        operator Number&() { return reinterpret_cast<Number&>(VNumber); }
        operator Number() const { return VNumber; }
        operator ASStringNode*() const { return VS._1.VStr; }
        operator Object*() const { return VS._1.VObj; }
        operator Class*() const { return VS._1.VClass; }
        operator Instances::Function*() const { return VS._1.VFunct; }
        operator const ThunkInfo&() const { return *VS._1.VThunk; }
        operator Instances::ThunkFunction*() const { return VS._1.VThunkFunct; }
        operator Instances::fl::Namespace*() const { return VS._1.VNs; }
        Instances::Function* GetFunct() const { return VS._1.VFunct; }
        const ThunkInfo& GetThunkFunct() const { return *VS._1.VThunk; }
        const Traits& GetTraits() const { return *VS._2.pTraits; }
    public:
        double  VNumber;
        VStruct VS;
    };
private:
    UInt32  Flags;
    Extra   Bonus;
    VU      value;
};
template <int Stat> class RefCountCollector;
typedef ArrayDH<Value>  ValueArrayDH;
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class AbsoluteIndex
{
public:
	typedef AbsoluteIndex SelfType;
    explicit AbsoluteIndex(SPInt ind)
    : Index(ind)
    {
    }
public:
    bool operator <(UPInt other)
    {
        return Index < 0 ? true : (UPInt)Index < other;
    }
    SelfType operator +(UPInt v)
    {
        return SelfType(Index + v);
    }
public:
    UInt32 Get() const
    {
        return static_cast<UInt32>(Index);
    }
    bool IsValid() const
    {
        return Index >= 0;
    }
protected:
    SPInt Index;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat>
{
};
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class MethodInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class TraitInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasCode : public HasTraits
{
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object : public GASRefCountBase
{
};
class Class : public Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Slots
{
};
class Traits : public GASRefCountBase, public Slots
{
};
namespace ClassTraits
{
    class Traits : public AS3::Traits
    {
    };
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
    };
    class CTraits : public Traits
    {
    };
}
class Instance : public AS3::Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits { namespace fl
{
    class Object : public CTraits
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Impl
{
class SparseArray
{
public:
    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const;
private:
    UPInt GetValueHLowInd() const
    {
        return ValueHLowInd;
    }
    UPInt GetValueHHighInd() const
    {
        return ValueHHighInd;
    }
private:
    typedef HashDH<UPInt, Value> ValueHashDH;
    UPInt           Length;
    UPInt           ValueHLowInd;
    UPInt           ValueHHighInd;
    const Value     DefaultValue;
    ValueArrayDH    ValueA;
    ValueHashDH     ValueH;
};
}
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Impl
{
AbsoluteIndex SparseArray::GetNextArrayIndex(AbsoluteIndex ind) const
{
    if (!ind.IsValid())
    {
        if (ValueA.GetSize() > 0)
            return AbsoluteIndex(0);
        else if (ValueH.GetSize() > 0)
            return AbsoluteIndex(GetValueHLowInd());
    }
    else
    {
        if (ind < ValueA.GetSize())
        {
            if (ind.Get() == ValueA.GetSize() - 1)
            {
                if (ValueH.GetSize() > 0)
                    return AbsoluteIndex(GetValueHLowInd());
            }
            else
                return ind + 1;
        } if (ind.Get() >= GetValueHLowInd() && ind.Get() <= GetValueHHighInd())
        {
            for (UPInt i = ind.Get() + 1; i <= GetValueHHighInd(); ++i)
            {
                if (ValueH.Get(i, 0))
                    return AbsoluteIndex(i);
            }
        }
    }
    return AbsoluteIndex(-1);
}
}
}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_GetNextArrayIndex

// @f4 0x142193100
namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_GetNextDynPropIndex {
namespace Scaleform { namespace GFx { namespace AS3 {

class AbsoluteIndex
{
public:
    AbsoluteIndex(__int64 i) throw() : Index(i) {}
    bool IsInvalid() const throw() { return Index < 0; }
    __int64 Index;
};

class GlobalSlotIndex
{
public:
    GlobalSlotIndex(unsigned long i) throw() : Index(i) {}
    unsigned long Get() const throw() { return Index; }
    unsigned long Index;
};

namespace Impl {
class SparseArray
{
public:
    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const throw();
    unsigned __int64 GetSize() const throw() { return Size; }
    unsigned __int64 Size;
};
}

class Object
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
    char pad[0x40 - 0x8];
};

namespace Instances { namespace fl {

class Array : public Object
{
public:
    virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
    Impl::SparseArray SA;    // 0x40
};

// src: PC_PDB_2019 0x142193100
GlobalSlotIndex Array::GetNextDynPropIndex(GlobalSlotIndex ind) const
{
    GlobalSlotIndex result(0);
    if (ind.Get() <= SA.GetSize())
    {
        AbsoluteIndex aind = SA.GetNextArrayIndex(AbsoluteIndex((__int64)ind.Get() - 1));
        if (!aind.IsInvalid())
        {
            result = GlobalSlotIndex((unsigned long)aind.Index + 1);
            return result;
        }
    }
    unsigned long dind = ind.Get();
    if (dind >= (unsigned long)SA.GetSize())
        dind -= (unsigned long)SA.GetSize();
    result = Object::GetNextDynPropIndex(GlobalSlotIndex(dind));
    if (result.Get() != 0)
        result = GlobalSlotIndex(result.Get() + (unsigned long)SA.GetSize());
    return result;
}

} }

}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_GetNextDynPropIndex

// @f4 0x142193190
namespace ns_Scaleform_GFx_AS3_Instances_fl_QName_GetNextDynPropIndex {
// Scaleform_GFx_AS3_Instances_fl_QName_GetNextDynPropIndex: advance a small counter, wrapping back to zero after 1,
// and return the location that received the new value.
unsigned int* Scaleform_GFx_AS3_Instances_fl_QName_GetNextDynPropIndex(int owner, unsigned int* out, unsigned int index)
{
    if (index <= 1)
        ++index;
    else
        index = 0;

    *out = index;
    return out;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_QName_GetNextDynPropIndex

// @f4 0x1421931b0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_GetNextDynPropIndex {
uint32_t* Scaleform_GFx_AS3_Instances_fl_XML_GetNextDynPropIndex(void* unused, uint32_t* output, uint32_t flag)
{
    if (flag != 0) {
        *output = 0;
        return output;
    }
    *output = 1;
    return output;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_GetNextDynPropIndex

// @f4 0x1421931d0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_GetNextDynPropIndex {
namespace Scaleform { namespace GFx { namespace AS3 {
class GlobalSlotIndex { public: explicit GlobalSlotIndex(unsigned ind) : Index(ind) {} unsigned Get() const { return Index; } unsigned Index; };
namespace Instances { namespace fl {
class XMLList {
public:
    virtual ~XMLList();
    GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;   // XMLList::GetNextDynPropIndex (unnamed)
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
    unsigned ListSize;   // 60
};
}}
}}}

using namespace Scaleform::GFx::AS3;

// unnamed: XMLList next dynamic property index
GlobalSlotIndex Instances::fl::XMLList::GetNextDynPropIndex(GlobalSlotIndex ind) const {
    if (ind.Get() < ListSize)
        return GlobalSlotIndex(ind.Get() + 1);
    return GlobalSlotIndex(0);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_GetNextDynPropIndex

// @f4 0x1421931f0
namespace ns_Scaleform_GFx_AS3_Instances_fl_Namespace_GetNextPropIndex {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class GlobalSlotIndex
{
public:
    unsigned long Index;
};

namespace Instances {
namespace fl {

class Namespace
{
public:
    GlobalSlotIndex GetNextPropIndex(GlobalSlotIndex ind) const;
};

// src: PC_PDB_2019 0x1421931f0
GlobalSlotIndex Namespace::GetNextPropIndex(GlobalSlotIndex ind) const
{
    GlobalSlotIndex result;
    if (ind.Index <= 1)
        result.Index = ind.Index + 1;
    else
        result.Index = 0;
    return result;
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Namespace_GetNextPropIndex

// @f4 0x142193210
namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_GetNextPropertyName {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        double dValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    unsigned int m_pad_0004;                // +0x04
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

class GlobalSlotIndex
{
public:
    unsigned int Index;                     // +0x00
};

namespace Instances
{
namespace fl
{
class Array
{
public:
    virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;

    unsigned char m_pad_0008[0x38];         // +0x08
    unsigned __int64 m_uiSize;              // +0x40
};
}
}
}
}
}

extern "C" void Scaleform_GFx_AS3_Object_GetNextPropertyName(void* apThis, void* apName, unsigned int auiIndex);
extern "C" void Scaleform_GFx_AS3_Value_SetUInt32(void* apName, unsigned int auiValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);

// src: PC_PDB_2019 0x142193210
void Scaleform::GFx::AS3::Instances::fl::Array::GetNextPropertyName(
    Scaleform::GFx::AS3::Value& name, Scaleform::GFx::AS3::GlobalSlotIndex ind) const
{
    if (ind.Index == 0)
    {
        if ((name.Flags & 0x1f) > 9)
        {
            const bool bWeak = (static_cast<unsigned int>(name.Flags) >> 9) & 1;
            if (bWeak)
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(&name);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(&name);
        }
        name.Flags &= 0xffffffe0;
        return;
    }
    if (static_cast<unsigned __int64>(ind.Index) <= m_uiSize)
    {
        Scaleform_GFx_AS3_Value_SetUInt32(&name, ind.Index - 1);
        return;
    }
    Scaleform_GFx_AS3_Object_GetNextPropertyName(const_cast<Scaleform::GFx::AS3::Instances::fl::Array*>(this), &name,
                  ind.Index - static_cast<unsigned int>(m_uiSize));
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_GetNextPropertyName

// @f4 0x142193320
namespace ns_Scaleform_GFx_AS3_Instances_fl_QName_GetNextPropertyName {
struct StringNode;
struct StringManager;
struct Value;
struct RefTarget;

struct Node;
Node* Scaleform_GFx_ASStringManager_CreateConstStringNode(void* data, void* context, int count, int flags);
void Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_ASString(void* context, Node** slot);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefTarget* node);

struct StringNode
{
    uint8_t unk00[0x18];
    uint32_t refCount;
};

struct Object
{
    StringNode* node;
};

struct StringManager
{
};

struct Level3
{
    uint8_t unk00[0x208];
    StringManager* stringManager;
};

struct Level2
{
    uint8_t unk00[0x10];
    Level3* unk10;
};

struct Level1
{
    uint8_t unk00[0x80];
    Level2* unk80;
};

struct State
{
    uint8_t unk00[0x28];
    Level1* unk28;
};

struct Value
{
};

extern const char string_2438[];

// src: PC_PDB_2019 0x142193320
void Scaleform_GFx_AS3_Instances_fl_QName_GetNextPropertyName(State* state, Value* name, uint32_t ind)
{
    Level3* level3 = state->unk28->unk80->unk10;
    Object str1;
    StringNode* node;
    uint32_t remaining;
    Object str2;

    switch (ind)
    {
    case 1:
        str2.node = reinterpret_cast<StringNode*>(Scaleform_GFx_ASStringManager_CreateConstStringNode(level3->stringManager, (void*)string_2438, 3, 0));
        ++str2.node->refCount;
        Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_ASString(name, reinterpret_cast<Node**>(&str2));
        node = str2.node;
        break;
    case 2:
        str1.node = reinterpret_cast<StringNode*>(Scaleform_GFx_ASStringManager_CreateConstStringNode(level3->stringManager, (void*)"localName", 9, 0));
        ++str1.node->refCount;
        Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_ASString(name, reinterpret_cast<Node**>(&str1));
        node = str1.node;
        break;
    default:
        return;
    }

    remaining = --node->refCount;
    if (remaining == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(reinterpret_cast<RefTarget*>(node));
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_QName_GetNextPropertyName

// @f4 0x1421933c0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_GetNextPropertyName {
struct RefTarget;

struct Tag {};

struct Node
{
    uint8_t unk00[0x10];
    Node* unk10;
    int refCount;
    uint8_t unk1C[0x1ec];
    void* unk208;
};

struct Mid
{
    uint8_t unk00[0x80];
    Node* unk80;
};

struct Outer
{
    uint8_t unk00[0x28];
    Mid* unk28;
};

extern uint8_t string_239;

Node* Scaleform_GFx_ASStringManager_CreateConstStringNode(void* data, void* context, int count, int flags);
void Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_ASString(void* context, Node** slot);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefTarget*);

static inline void releaseIfZero(Node* result)
{
    if (--result->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((RefTarget*)result);
}

void Scaleform_GFx_AS3_Instances_fl_XML_GetNextPropertyName(Outer* outer, void* context, int flag, Tag)
{
    Node* node = outer->unk28->unk80->unk10;

    if (flag)
    {
        void* data = node->unk208;
        Node* result = Scaleform_GFx_ASStringManager_CreateConstStringNode(data, &string_239, 1, 0);
        ++result->refCount;
        Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_ASString(context, &result);
        releaseIfZero(result);
    }
    else
    {
        Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_ASString(context, &node->unk10);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_GetNextPropertyName

// @f4 0x142193530
namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_GetNextPropertyValue {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    void Assign(const Value& arValue);

    int Flags;                              // +0x00
    unsigned char m_pad_0004[0x1c];         // +0x04
};

class GlobalSlotIndex
{
public:
    unsigned int Index;                     // +0x00
};

class Object
{
public:
    virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);

    unsigned char m_pad_0008[0x38];         // +0x08
};

namespace Impl
{
class SparseArray
{
public:
    const Value& At(unsigned __int64 auiIndex) const;

    unsigned __int64 Size;                  // +0x00
    unsigned char m_pad_0008[0x38];         // +0x08
};
}

namespace Instances
{
namespace fl
{
class Array : public Object
{
public:
    virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);

    Impl::SparseArray SA;                   // +0x40
};
}
}
}
}
}

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);

// src: PC_PDB_2019 0x142193530
void Scaleform::GFx::AS3::Instances::fl::Array::GetNextPropertyValue(Scaleform::GFx::AS3::Value& value,
                                                                    Scaleform::GFx::AS3::GlobalSlotIndex ind)
{
    if (ind.Index == 0)
    {
        if ((value.Flags & 0x1f) > 9)
        {
            const bool bWeak = (static_cast<unsigned int>(value.Flags) >> 9) & 1;
            if (bWeak)
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(&value);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(&value);
        }
        value.Flags &= 0xffffffe0;
        return;
    }
    if (static_cast<unsigned __int64>(ind.Index) <= SA.Size)
    {
        value.Assign(SA.At(ind.Index - 1));
        return;
    }
    Scaleform::GFx::AS3::GlobalSlotIndex nextIndex;
    nextIndex.Index = ind.Index - static_cast<unsigned int>(SA.Size);
    Object::GetNextPropertyValue(value, nextIndex);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_GetNextPropertyValue

// @f4 0x1421935b0
namespace ns_Scaleform_GFx_AS3_Instances_fl_Namespace_GetNextPropertyValue {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform
{
    namespace GFx
    {
        class ASString
        {
        public:
            uint8_t unknown000[0x10];
        };

        namespace AS3
        {
            class GlobalSlotIndex
            {
            public:
                uint32_t unknown000;
            };

            class Value
            {
            public:
                void Assign(const Value&);
                void Assign(const ASString&);
            };

            namespace Instances
            {
                namespace fl
                {
                    class Namespace
                    {
                    public:
                        uint8_t unknown000[0x38];
                        ASString unknown038;
                        Value unknown048;
                    };
                }
            }
        }
    }
}

void Scaleform_GFx_AS3_Instances_fl_Namespace_GetNextPropertyValue(
    Scaleform::GFx::AS3::Instances::fl::Namespace* object,
    Scaleform::GFx::AS3::Value& value,
    Scaleform::GFx::AS3::GlobalSlotIndex index)
{
    switch (index.unknown000)
    {
    case 1:
        value.Assign(object->unknown038);
        break;
    case 2:
        value.Assign(object->unknown048);
        break;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Namespace_GetNextPropertyValue

// @f4 0x1421935f0
namespace ns_Scaleform_GFx_AS3_Instances_fl_QName_GetNextPropertyValue {
namespace Scaleform {
namespace GFx {

class ASString {
public:
    unsigned long Flags;
    unsigned long Extra;
};

namespace AS3 {

class Value {
public:
    void Assign(const ASString& str);
    void SetNull();
};

class GlobalSlotIndex {
public:
    unsigned long Index;
};

namespace Instances {
namespace fl {

class Namespace {
public:
    unsigned long long m00, m08, m10, m18, m20, m28, m30;
    ASString Name;
};

class Object {
public:
    virtual ~Object();
    unsigned long long m08, m10, m18, m20, m28, m30, m38;
};

class QName : public Object {
public:
    ASString LocalName;
    Namespace* Ns;

    virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);
};

}
}
}
}
}

// src: PC_PDB_2019 0x1421935f0
void Scaleform::GFx::AS3::Instances::fl::QName::GetNextPropertyValue(Scaleform::GFx::AS3::Value& value, Scaleform::GFx::AS3::GlobalSlotIndex ind)
{
    switch (ind.Index) {
    case 1:
        if (Ns)
            value.Assign(Ns->Name);
        else
            value.SetNull();
        return;
    case 2:
        value.Assign(LocalName);
        return;
    default:
        return;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_QName_GetNextPropertyValue

// @f4 0x142193640
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_GetNextPropertyValue {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        double dValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    unsigned int m_pad_0004;                // +0x04
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

class GlobalSlotIndex
{
public:
    unsigned int Index;                     // +0x00
};

namespace Instances
{
namespace fl
{
class XML
{
public:
    virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);

    unsigned char m_pad_0008[0x08];         // +0x08
};
}
}
}
}
}

extern "C" void Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Object(void* apValue, void* apObject);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);

// src: PC_PDB_2019 0x142193640
void Scaleform::GFx::AS3::Instances::fl::XML::GetNextPropertyValue(Scaleform::GFx::AS3::Value& value,
                                                                  Scaleform::GFx::AS3::GlobalSlotIndex ind)
{
    if (ind.Index != 0)
    {
        Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Object(&value, this);
        return;
    }
    if ((value.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(value.Flags) >> 9) & 1;
        if (bWeak)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&value);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&value);
    }
    value.Flags &= 0xffffffe0;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_GetNextPropertyValue

// @f4 0x1421936a0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_GetNextPropertyValue {
namespace Scaleform { namespace GFx { namespace AS3 {
class Object;
class GlobalSlotIndex { public: unsigned Index; unsigned Get() const { return Index; } };
class Value {
public:
    enum KindType { kUndefined, kBoolean, kInt, kUInt, kNumber, kString, kVTableInd, kInstanceTraits, kClassTraits, kFunction, kObject };
    void Assign(Object* v);
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsRefCounted() const { return GetKind() > kFunction; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    void Release() {
        if (IsRefCounted()) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal();
        }
    }
    void SetUndefined() {
        Release();
        Flags &= ~0x1fu;
    }
private:
    void ReleaseWeakRef();
    void Scaleform_GFx_AS3_Value_ReleaseInternal();   // ReleaseInternal
public:
    uint32_t Flags;
    void* Bonus;
    void* value[2];
};
template <class T> class SPtr { public: T* GetPtr() const { return pObject; } T* pObject; };
namespace Instances { namespace fl {
class XML;
class XMLList {
public:
    virtual ~XMLList();
    virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);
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
    SPtr<Object>* ListData;   // 58
    unsigned ListSize;        // 60
};
}}
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1421936a0
void Instances::fl::XMLList::GetNextPropertyValue(Value& value, GlobalSlotIndex ind) {
    if (ind.Get() <= ListSize)
        value.Assign(ListData[ind.Get() - 1].GetPtr());
    else
        value.SetUndefined();
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_GetNextPropertyValue

// @f4 0x142193740
namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_GetProperty {
namespace Scaleform { namespace GFx { namespace AS3 {

class Multiname;

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    bool Result;
};

class Value
{
public:
    void Assign(const Value& v);
};

CheckResult GetArrayInd(const Multiname& prop_name, unsigned long& ind);

namespace Impl {

class SparseArray
{
public:
    const Value& At(unsigned long long ind) const;
};

}

class Object
{
public:
    virtual void vfn0();
    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
    char pad[0x38];
};

namespace Instances { namespace fl {

class Object : public AS3::Object
{
public:
};

class Array : public Object
{
public:
    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);

    Impl::SparseArray SA;   // 0x40
};

// src: PC_PDB_2019 0x142193740
CheckResult Array::GetProperty(const Multiname& prop_name, Value& value)
{
    unsigned long ind;
    if (GetArrayInd(prop_name, ind).Result)
    {
        value.Assign(SA.At(ind));
        return true;
    }
    return AS3::Object::GetProperty(prop_name, value);
}

}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_GetProperty

// @f4 0x1421937c0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_GetProperty_Scaleform_GFx_AS3_Multiname_Scaleform_GFx_AS3_Value {
struct Variant {
    int32_t bits;
    uint64_t value;
    uint64_t extra;
};

struct Result {
    uint8_t ok;
};

bool* Scaleform_GFx_AS3_GetVectorInd_Scaleform_GFx_AS3_Multiname_u_long(bool* out, void* key, uint32_t* index);
void Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Object(void* target, void* source);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variant* variant);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variant* variant);

Result* Scaleform_GFx_AS3_Instances_fl_XML_GetProperty_Scaleform_GFx_AS3_Multiname_Scaleform_GFx_AS3_Value(void* source, Result* result, void* key, Variant* variant)
{
    uint32_t index;
    bool found;
    if (*Scaleform_GFx_AS3_GetVectorInd_Scaleform_GFx_AS3_Multiname_u_long(&found, key, &index))
    {
        if (index == 0)
        {
            Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Object(variant, source);
            result->ok = 1;
            return result;
        }

        int bitsCopy = variant->bits;
        if ((bitsCopy & 0x1f) > 9)
        {
            if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(variant);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(variant);
        }
        variant->bits &= 0xffffffe0;
    }

    result->ok = 0;
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_GetProperty_Scaleform_GFx_AS3_Multiname_Scaleform_GFx_AS3_Value

// @f4 0x142193860
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_GetProperty_AS3_Obj_All {
struct Object;
struct Object2;

struct Object
{
    unsigned char m0;
};

struct Object2
{
    unsigned char m0;
};

void Scaleform_GFx_AS3_Instances_fl_XMLList_Apppend_Scaleform_GFx_AS3_Instances_fl_XML(void*, void*);
Object* Scaleform_GFx_AS3_GetVectorInd_Scaleform_GFx_AS3_Multiname_u_long(void*, void*, void*, void*);

void* Scaleform_GFx_AS3_Instances_fl_XML_GetProperty_AS3_Obj_All(void* apArg1, Object2* apArg2, void* apArg3, void* apArg4)
{
    unsigned char tmp;
    int ind;
    if ((Scaleform_GFx_AS3_GetVectorInd_Scaleform_GFx_AS3_Multiname_u_long(&tmp, apArg3, &ind, apArg4))->m0 != 0 && ind == 0)
    {
        Scaleform_GFx_AS3_Instances_fl_XMLList_Apppend_Scaleform_GFx_AS3_Instances_fl_XML(apArg4, apArg1);
        apArg2->m0 = 1;
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_GetProperty_AS3_Obj_All

// @f4 0x1421938d0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_GetProperty_Scaleform_GFx_AS3_Multiname_Scaleform_GFx_AS3_Value {
namespace Scaleform {
template <class T>
class Pickable {
public:
    T* GetPtr() const { return pV; }
    T* pV;
};
namespace GFx { namespace AS3 {
class Object;
class CheckResult {
public:
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
    bool Result;
};
class Value {
public:
    enum KindType { kUndefined = 0, kThunkFunction = 9 };
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    void Release() {
        if (IsRefCounted()) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal();
        }
    }
    void SetUndefined() {
        Release();
        Flags &= ~0x1f;
    }
    void Assign(Object* v);
    void Pick(Object* v);
private:
    void ReleaseWeakRef();
    void Scaleform_GFx_AS3_Value_ReleaseInternal();   // Value::ReleaseInternal
public:
    uint32_t Flags;     // 00
    void* pWeakProxy;   // 08
    void* VObj;         // 10
    void* VObj2;        // 18
};
class Multiname;
CheckResult GetVectorInd(const Multiname& m, unsigned long& ind);
class Object {
public:
    virtual ~Object();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
};
namespace Instances { namespace fl {
class XMLList : public Object {};
class XML : public Object {
public:
    virtual CheckResult GetProperty(const Multiname& prop_name, XMLList& list);   // 1b0
    Pickable<XMLList> MakeXMLListInstance(const Multiname& mn);
};
class XMLElement : public XML {
public:
    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
    virtual CheckResult GetProperty(const Multiname& prop_name, XMLList& list);
};
}}
}}}

using namespace Scaleform::GFx::AS3;
using namespace Scaleform::GFx::AS3::Instances::fl;

// src: PC_PDB_2019 0x1421938d0
CheckResult XMLElement::GetProperty(const Multiname& prop_name, Value& value) {
    unsigned long ind;
    if (GetVectorInd(prop_name, ind)) {
        if (ind == 0) {
            value.Assign(this);
            return true;
        }
        value.SetUndefined();
        return false;
    }
    XMLList* list = MakeXMLListInstance(prop_name).GetPtr();
    value.Pick(list);
    return GetProperty(prop_name, *list);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_GetProperty_Scaleform_GFx_AS3_Multiname_Scaleform_GFx_AS3_Value

// @f4 0x1421939b0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_GetProperty_AS3_Obj_All {
// Vtables of the attribute and child visitor callbacks used below.
extern const void* Scaleform_GFx_AS3_Instances_fl_AttrGet_vftable[];
extern const void* Scaleform_GFx_AS3_Instances_fl_ChildGet_vftable[];

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}
    operator bool() const { return Result; }

    bool Result;
};

class Multiname
{
public:
    bool IsAttr() const { return ((Kind >> 3) & 1) != 0; }

    unsigned int Kind;
};

CheckResult GetVectorInd(const Multiname& prop_name, unsigned long& ind);

namespace Instances
{
namespace fl
{
class XML
{
public:
    virtual ~XML();
};

class XMLList
{
public:
    void Apppend(XML& node);
};

class XMLElement : public XML
{
public:
    // Visitor handed to ForEachAttr / ForEachChild: vtable, the element, the result list.
    class CallBack
    {
    public:
        CallBack(const void* const* table, XMLElement* element, XMLList& list) : vtable(table), Element(element), List(list) {}

        const void* const* vtable;
        XMLElement* Element;
        XMLList& List;
    };

    unsigned long ForEachAttr(const Multiname& prop_name, CallBack& cb);
    unsigned long ForEachChild(const Multiname& prop_name, CallBack& cb);

protected:
    virtual CheckResult GetProperty(const Multiname& prop_name, XMLList& list);

public:
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    XML* Ns;
    XML** NamespacesData;
    size_t NamespacesSize;
    size_t NamespacesCapacity;
    XML** AttrsData;
    size_t AttrsSize;
    size_t AttrsCapacity;
    XML** ChildrenData;
    size_t ChildrenSize;
    size_t ChildrenCapacity;
};

// src: PC_PDB_2019 0x1421939b0
CheckResult XMLElement::GetProperty(const Multiname& prop_name, XMLList& list)
{
    unsigned long ind;
    if (GetVectorInd(prop_name, ind))
    {
        if (ind < ChildrenSize)
        {
            list.Apppend(*ChildrenData[ind]);
        }
        return true;
    }
    if (prop_name.IsAttr())
    {
        CallBack cb(Scaleform_GFx_AS3_Instances_fl_AttrGet_vftable, this, list);
        ForEachAttr(prop_name, cb);
        return true;
    }
    CallBack cb(Scaleform_GFx_AS3_Instances_fl_ChildGet_vftable, this, list);
    return ForEachChild(prop_name, cb) != 0;
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_GetProperty_AS3_Obj_All

// @f4 0x142193a90
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_GetProperty_AS3_Obj_All {
extern uint8_t Scaleform_GFx_AS3_Instances_fl_ListGet_vftable[];

struct Flags {
    uint32_t value;
};

struct Other {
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
};

struct Element {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0(bool* result, Flags* flags, Other* other);
};

struct Context {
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
    Element** elements;
    uint64_t count;
};

struct SearchParams {
    void* unk00;
    Context* context;
    Other* other;
};

extern "C" int Scaleform_GFx_AS3_Instances_fl_XMLList_ForEachChild(Context* context, Flags* flags, SearchParams* params);
__forceinline void Help_1(bool*& out, bool& result)
{
    *out = result;
}

bool* Scaleform_GFx_AS3_Instances_fl_XMLList_GetProperty(Context* context, bool* out, Flags* flags, Other* other)
{
    uint32_t flagBits = flags->value;
    bool result;
    if (((uint8_t)(flagBits >> 3) & 1) != 0) {
        uint64_t count = context->count;
        __declspec(align(16)) bool local;
        for (uint64_t i = 0; count > i; ++i) {
            (*(i + (context->elements)))->unk1b0(&local, flags, other);
        }
        result = other->unk60 != 0;
    } else {
        SearchParams params;
        params.context = context;
        params.other = other;
        params.unk00 = Scaleform_GFx_AS3_Instances_fl_ListGet_vftable;
        result = Scaleform_GFx_AS3_Instances_fl_XMLList_ForEachChild(context, flags, &params) != 0;
    }
    *out = result;
    return out;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_GetProperty_AS3_Obj_All

// @f4 0x142193b50
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_GetProperty_Scaleform_GFx_AS3_Multiname_Scaleform_GFx_AS3_Value {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142193b50
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH_POD : AllocatorBaseDH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<typename T>
class ConstructorPagedMovCC : public ConstructorMov<T>
{
};
template<typename T, int SID> struct AllocatorPagedCC : AllocatorBaseLH<SID>, ConstructorPagedMovCC<T> {};
template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator
{
};
template<typename T, int PageSh=6, int PtrPoolInc=64, int SID=Stat_Default_Mem>
class ArrayPagedCC :
    public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T, SID> >
{
};
}
namespace Scaleform {
template<class C>
class FixedSizeHash
{
};
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF>
class HashsetCachedEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
enum PickType { PickValue };
template <typename T>
class Pickable
{
public:
    Pickable() : pV(0) {}
public:
    T* GetPtr() const { return pV; }
    T& operator*() const
    {
        return *pV;
    }
private:
    T* pV;
};
template<class C>
class Ptr
{
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx {
class   ASStringManager;
struct ASStringNode
{
};
struct ASStringNodeHolder
{
};
class ASConstString : protected ASStringNodeHolder
{
};
class ASString : public ASConstString
{
};
template<class Builtin_Type, unsigned Builtin_Count>
class ASStringBuiltinManagerT
{
};
}}
namespace Scaleform { namespace GFx { namespace AS3 {
enum BuiltinType
{
    AS3Builtin_empty_,
    AS3Builtin_undefined,
    AS3Builtin_null,
    AS3Builtin_void,
    AS3Builtin_true,
    AS3Builtin_false,
    AS3Builtin_boolean,
    AS3Builtin_number,
    AS3Builtin_string,
    AS3Builtin_function,
    AS3Builtin_object,
    AS3Builtin_xml,
    AS3Builtin_unknown,
    AS3Builtin_hitArea,
    AS3Builtin_comma,
    AS3Builtin_zero,
    AS3Builtin_NaN,
    AS3Builtin_Infinity,
    AS3Builtin_minusInfinity_,
    AS3Builtin_objPrefix,
    AS3Builtin_squareBracketClose,
    AS3Builtin_namespace,
    AS3Builtin_global,
    AS3Builtin_length,
    AS3Builtin_toString,
    AS3Builtin_valueOf,
    AS3Builtin_Class,
    AS3Builtin_Date,
    AS3Builtin_activate,
    AS3Builtin_added,
    AS3Builtin_addedToStage,
    AS3Builtin_removed,
    AS3Builtin_removedFromStage,
    AS3Builtin_deactivate,
    AS3Builtin_enterFrame,
    AS3Builtin_frameConstructed,
    AS3Builtin_exitFrame,
    AS3Builtin_timer,
    AS3Builtin_timerComplete,
    AS3Builtin_complete,
    AS3Builtin_progress,
    AS3Builtin_socketData,
    AS3Builtin_open,
    AS3Builtin_init,
    AS3Builtin_render,
	AS3Builtin_resize,
    AS3Builtin_mouseCursorChange,
    AS3Builtin_click,
    AS3Builtin_doubleClick,
    AS3Builtin_mouseDown,
    AS3Builtin_mouseMove,
    AS3Builtin_mouseOut,
    AS3Builtin_mouseOver,
    AS3Builtin_mouseUp,
    AS3Builtin_mouseWheel,
    AS3Builtin_rollOut,
    AS3Builtin_rollOver,
    AS3Builtin_keyDown,
    AS3Builtin_keyUp,
    AS3Builtin_gamePadAnalogChange,
    AS3Builtin_update,
	AS3Builtin_status,
    AS3Builtin_textInput,
    AS3Builtin_change,
    AS3Builtin_scroll,
    AS3BuiltinConst_Count_
};
class StringManager
    : public ASStringBuiltinManagerT<BuiltinType, AS3BuiltinConst_Count_>
{
};
}}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class VM;
class VMAppDomain;
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
public:
    operator ObjType*() const
    {
        return pObject;
    }
private:
    mutable ObjType* pObject;
};
namespace ClassTraits
{
    class Traits;
}
namespace Abc
{
    enum NamespaceKind
    {
        NS_Undefined = -1,
        NS_Public,
        NS_Protected,
        NS_StaticProtected,
        NS_Private,
        NS_Explicit,
        NS_PackageInternal
    };
    typedef SInt32 SInd;
    class MbiInd
    {
    };
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Traits;
class WeakProxy;
namespace Instances
{
    class Function;
    class ThunkFunction;
}
namespace Instances {
    namespace fl
    {
        class Namespace;
    }
}
namespace InstanceTraits
{
    class Traits;
}
class CheckResult
{
public:
    CheckResult(bool r)
        : Result(r)
    {
    }
public:
    operator bool() const
    {
        return Result;
    }
private:
    bool Result;
};
struct ThunkInfo
{
};
class Value
{
public:
    typedef Double Number;
    enum KindType
    {
        kUndefined = 0,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kMethodInd,
        kVTableInd,
        kInstanceTraits,
        kClassTraits,
        kString,
        kNamespace,
        kObject,
        kClass,
        kFunction,
        kThunkFunction,
        kThunkClosure,
        kVTableIndClosure,
    };
public:
    void Assign(Object* v);
public:
    Value& operator =(Object* v) { Assign(v); return *this; }
public:
    template <typename OT>
    void Pick(Pickable<OT> v) { Pick(v.GetPtr()); }
    void Pick(Object* v);
public:
    template <typename OT>
    Value& operator =(Pickable<OT> v) { Pick(v); return *this; }
public:
    ASString AsString() const;
public:
    bool IsString() const ;
    bool IsUndefined() const ;
private:
    union V1U
    {
        bool VBool;
        SInt32 VInt;
        UInt32 VUInt;
        ASStringNode* VStr;
        Object* VObj;
        Class* VClass;
        Instances::Function* VFunct;
        const ThunkInfo* VThunk;
        Instances::ThunkFunction* VThunkFunct;
        Instances::fl::Namespace* VNs;
        InstanceTraits::Traits* ITr;
        ClassTraits::Traits* CTr;
    };
    union V2U
    {
        Object* VObj;
        const Traits* pTraits;
    };
    struct VStruct
    {
        V1U _1;
        V2U _2;
    };
};
template <int Stat> class RefCountCollector;
typedef ArrayDH<Value>  ValueArrayDH;
typedef ValueArrayDH    ScopeStackType;
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
public:
    typedef class RefCountCollector<Stat> Collector;
    typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild );
private:
    enum States
    {
        State_InUse     = 0,
        State_InCycle   = 1,
        State_Garbage   = 2,
        State_Root      = 3,
        State_Removed   = 4,
        State_TempInUse = 5
    };
    union
    {
        mutable Collector*            _pRCC;
        mutable UPInt                 pRCCRaw;
    };
    union
    {
        mutable const RefCountBaseGC* pNext;
        mutable const RefCountBaseGC* pNextRoot;
    };
    union
    {
        mutable const RefCountBaseGC* pPrev;
        mutable const RefCountBaseGC* pPrevRoot;
    };
    mutable UInt32                    RefCount;
private:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
};
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
enum MultinameKindBits
{
    MN_NS_Mask      = 0x03,
    MN_NS_Qualified = 0x00,
    MN_NS_Runtime   = 0x01,
    MN_NS_Multi     = 0x02,
    MN_NameLate     = 0x04,
    MN_Attr         = 0x08
};
enum MultinameKind
{
    MN_QName        = MN_NS_Qualified,
    MN_QNameA       = MN_NS_Qualified | MN_Attr,
    MN_RTQName      = MN_NS_Runtime,
    MN_RTQNameA     = MN_NS_Runtime | MN_Attr,
    MN_RTQNameL     = MN_NS_Runtime | MN_NameLate,
    MN_RTQNameLA    = MN_NS_Runtime | MN_NameLate | MN_Attr,
    MN_Multiname    = MN_NS_Multi,
    MN_MultinameA   = MN_NS_Multi | MN_Attr,
    MN_MultinameL   = MN_NS_Multi | MN_NameLate,
    MN_MultinameLA  = MN_NS_Multi | MN_NameLate | MN_Attr,
    MN_Typename     = 0x10,
    MN_Invalid      = 0x20
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class MethodBodyTable;
class File;
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class SlotInfo
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Multiname
{
public:
    bool IsQName() const;
public:
    bool IsAnyNamespace() const;
public:
    const Value& GetName() const;
    Instances::fl::Namespace& GetNamespace() const;
};
class Object : public GASRefCountBase
{
public:
    struct DynAttrsKey
    {
        struct HashFunctor
        {
        };
    };
    typedef HashLH<DynAttrsKey, Value, DynAttrsKey::HashFunctor> DynAttrsType;
public:
    VM& GetVM() const;
protected:
    struct UserDataHolder : public NewOverrideBase<StatMV_VM_Instance_Mem>
    {
    };
private:
    SPtr<Traits>    pTraits;
    DynAttrsType    DynAttrs;
    UserDataHolder* pUserDataHolder;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Slots
{
};
namespace Instances
{
    namespace fl
    {
        class GlobalObjectScript;
    }
}
class Traits : public GASRefCountBase, public Slots
{
};
namespace ClassTraits
{
    class Traits : public AS3::Traits
    {
    };
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
    };
    class CTraits : public Traits
    {
    };
}
class Instance : public AS3::Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Object : public Instance
    {
    };
}}
namespace InstanceTraits { namespace fl
{
    class Object : public CTraits
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class NamespaceInstanceFactory;
namespace InstanceTraits { namespace fl
{
    class Namespace;
}}
namespace Instances { namespace fl
{
    class Namespace : public GASRefCountBase
    {
    public:
        const Value& GetPrefix() const      ;
        const ASString& GetUri() const      ;
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VSBase
{
};
class ValueStack : public VSBase
{
};
class VRFBase
{
};
class ValueRegisterFile : public VRFBase
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VMFile : public GASRefCountBase
{
};
class VMAbcFile : public VMFile
{
};
class CallFrame : public NewOverrideBase<StatMV_VM_CallFrame_Mem>
{
};
CheckResult GetVectorInd(const Multiname& prop_name, UInt32& ind);
class VM : public NewOverrideBase<StatMV_VM_VM_Mem>
{
public:
    Instances::fl::Namespace& GetPublicNamespace() const;
    Instances::fl::Namespace* GetDefXMLNamespace() const;
};
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class XML : public Instances::fl::Object
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class XMLList : public Instances::fl::Object
    {
    public:
        Pickable<Instances::fl::XMLList> MakeInstance();
        Pickable<Instances::fl::XMLList> MakeInstance(const Multiname& mn);
        Pickable<Instances::fl::XMLList> MakeInstance(Instances::fl::Object& tgt_obj, const ASString& tgt_prop, Namespace& tgt_ns);
        CheckResult GetProperty(const Multiname& prop_name, XMLList& list);
        Namespace* FindNamespaceByURI(const ASString& uri) const;
    public:
        virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
    private:
        SPtr<Object>        TargetObject;
        ASStringNode*       TargetProperty;
        SPtr<Namespace>     TargetNamespace;
    public:
        ArrayLH<SPtr<XML> > List;
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    Pickable<Instances::fl::XMLList> XMLList::MakeInstance(const Multiname& mn)
    {
        Pickable<XMLList> result;
        if (mn.GetName().IsString())
        {
            Namespace* ns = 0;
            if (mn.IsQName() && !mn.IsAnyNamespace())
            {
                ns = &mn.GetNamespace();
                if (ns->GetPrefix().IsUndefined())
                {
                    Namespace* local_ns = FindNamespaceByURI(ns->GetUri());
                    if (local_ns)
                        ns = local_ns;
                }
            }
            else
            {
                ns = GetVM().GetDefXMLNamespace();
                if (ns == 0)
                    ns = &GetVM().GetPublicNamespace();
                else if (ns->GetPrefix().IsUndefined())
                {
                    Namespace* local_ns = FindNamespaceByURI(ns->GetUri());
                    if (local_ns)
                        ns = local_ns;
                }
            }
            result = MakeInstance(
                *this,
                mn.GetName().AsString(),
                *ns
                );
        }
        else
            result = MakeInstance();
        return result;
    }
    CheckResult XMLList::GetProperty(const Multiname& prop_name, Value& value)
    {
        UInt32 ind;
        if (GetVectorInd(prop_name, ind))
        {
            if (ind < List.GetSize())
            {
                value = List[ind];
                return true;
            }
            return false;
        }
        Pickable<Instances::fl::XMLList> result = MakeInstance(prop_name);
        value = result;
        return GetProperty(prop_name, *result);
    }
}}
}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_GetProperty_Scaleform_GFx_AS3_Multiname_Scaleform_GFx_AS3_Value

// @f4 0x142193d90
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_GetQName {
struct Object;

struct Object
{
    void* m0; // +0x0
};


Object* Scaleform_GFx_AS3_Instances_fl_XML_GetQName(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_GetQName

// @f4 0x142193da0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLAttr_GetQName {
struct RefCounted {
    uint8_t unk00[0x18];
    int refCount;
};

struct Shared {
    uint8_t unk00[0x20];
    uint32_t flags;
};

struct Created {
    void* vtable;
    uint8_t unk08[0x38];
    RefCounted* owner;
    Shared* shared;
};

struct Source {
    uint8_t unk00[0x28];
    void* unk28;
    uint8_t unk30[0x10];
    RefCounted* owner;
    uint8_t unk48[8];
    Shared* shared;
};

extern void* Scaleform_GFx_AS3_Instances_fl_QName_vftable;

void* Scaleform_GFx_AS3_Traits_Alloc(void* arg);
void Scaleform_GFx_AS3_Instance_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(void* created, void* arg);

Created** Scaleform_GFx_AS3_Instances_fl_XMLAttr_GetQName(Source* source, Created** out)
{
    void* unk28 = source->unk28;
    Shared* shared = source->shared;
    void* r8 = *(void**)((uint8_t*)unk28 + 0x80);
    void* rax = *(void**)((uint8_t*)r8 + 0x220);
    void* r14 = *(void**)((uint8_t*)rax + 0xc8);

    Created* created = (Created*)Scaleform_GFx_AS3_Traits_Alloc(r14);
    if (created)
    {
        Scaleform_GFx_AS3_Instance_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(created, r14);
        created->vtable = &Scaleform_GFx_AS3_Instances_fl_QName_vftable;
        RefCounted* owner = source->owner;
        created->owner = owner;
        owner->refCount++;
        created->shared = shared;
        if (shared)
        {
            uint32_t flags = shared->flags;
            flags++;
            flags &= 0x8fbfffff;
            shared->flags = flags;
        }
        *out = created;
    }
    else
    {
        *out = 0;
    }
    return out;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLAttr_GetQName

// @f4 0x142193e50
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_GetQName {
struct RefCounted {
    uint8_t unk00[0x18];
    int refCount;
};

struct Shared {
    uint8_t unk00[0x20];
    uint32_t flags;
};

struct Created {
    void* vtable;
    uint8_t unk08[0x38];
    RefCounted* owner;
    Shared* shared;
};

struct Source {
    uint8_t unk00[0x28];
    void* unk28;
    uint8_t unk30[0x10];
    RefCounted* owner;
    uint8_t unk48[8];
    Shared* shared;
};

extern void* Scaleform_GFx_AS3_Instances_fl_QName_vftable;

void* Scaleform_GFx_AS3_Traits_Alloc(void* arg);
void Scaleform_GFx_AS3_Instance_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(void* created, void* arg);

Created** Scaleform_GFx_AS3_Instances_fl_XMLElement_GetQName(Source* source, Created** out)
{
    void* unk28 = source->unk28;
    Shared* shared = source->shared;
    void* r8 = *(void**)((uint8_t*)unk28 + 0x80);
    void* rax = *(void**)((uint8_t*)r8 + 0x220);
    void* r14 = *(void**)((uint8_t*)rax + 0xc8);

    Created* created = (Created*)Scaleform_GFx_AS3_Traits_Alloc(r14);
    if (created)
    {
        Scaleform_GFx_AS3_Instance_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(created, r14);
        created->vtable = &Scaleform_GFx_AS3_Instances_fl_QName_vftable;
        RefCounted* owner = source->owner;
        created->owner = owner;
        owner->refCount++;
        created->shared = shared;
        if (shared)
        {
            uint32_t flags = shared->flags;
            flags++;
            flags &= 0x8fbfffff;
            shared->flags = flags;
        }
        *out = created;
    }
    else
    {
        *out = 0;
    }
    return out;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_GetQName

// @f4 0x142193f00
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLProcInstr_GetQName {
extern char Scaleform_GFx_AS3_Instances_fl_QName_vftable;

void* Scaleform_GFx_AS3_Traits_Alloc(void* traits) throw();
void Scaleform_GFx_AS3_Instance_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(void* object, void* traits) throw();

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {

class QName
{
public:
    void* vtable;
    uint8_t pad08[0x38];
    void* owner;
    void* flags;
};

template <class T>
class SPtr_193f00
{
public:
    T* pObject;
};

class XMLProcInstr
{
public:
    uint8_t pad00[0x28];
    void* traitsContext;
    uint8_t pad30[0x10];
    void* owner;
    uint8_t pad48[0x38];
    virtual SPtr_193f00<QName> GetQName();
};

}
}
}
}
}

using Scaleform::GFx::AS3::Instances::fl::QName;
using Scaleform::GFx::AS3::Instances::fl::SPtr_193f00;
using Scaleform::GFx::AS3::Instances::fl::XMLProcInstr;

struct TraitsContext
{
    uint8_t pad00[0x80];
    void* traits;
};

struct Traits
{
    uint8_t pad00[0x1a8];
    void* flags;
    uint8_t pad1b0[0x70];
    void* inner;
};

struct Inner
{
    uint8_t pad00[0xc8];
    void* traitsArg;
};

struct Owner
{
    uint8_t pad00[0x18];
    uint32_t refCount;
};

struct Flags
{
    uint8_t pad00[0x20];
    uint32_t flags;
};

// src: PC_PDB_2019 0x142193f00
SPtr_193f00<QName> XMLProcInstr::GetQName()
{
    SPtr_193f00<QName> result;
    TraitsContext* context = *(TraitsContext**)((uint8_t*)this + 0x28);
    Traits* traits = (Traits*)context->traits;
    Inner* inner = (Inner*)traits->inner;
    void* traitsArg = inner->traitsArg;
    Flags* flags = (Flags*)traits->flags;

    QName* object = (QName*)Scaleform_GFx_AS3_Traits_Alloc(traitsArg);
    if (object != 0)
    {
        Scaleform_GFx_AS3_Instance_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(object, traitsArg);
        object->vtable = &Scaleform_GFx_AS3_Instances_fl_QName_vftable;
        Owner* owner = *(Owner**)((uint8_t*)this + 0x40);
        object->owner = owner;
        owner->refCount++;
        object->flags = flags;
        if (flags != 0)
        {
            uint32_t value = flags->flags;
            value++;
            value &= 0x8fbfffff;
            flags->flags = value;
        }
        result.pObject = object;
    }
    else
    {
        result.pObject = 0;
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLProcInstr_GetQName

// @f4 0x142194020
namespace ns_Scaleform_GFx_AS3_InstanceTraits_Function_GetReturnType {
namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace Instances { namespace fl { class GlobalObjectScript; } }

template <class T>
class SPtr {
public:
    T* ptr;

    T* operator->() const { return ptr; }
};

namespace Abc {

class Multiname {
public:
    long Ind;
    long NextIndex;
    long NameIndex;
    uint32_t Kind;
};

class MethodInfo {
public:
    long unk00;
    long RetTypeInd;
    long MethodBodyInfoInd;
};

class MethodBodyInfo {
public:
    long unk00;
    long unk04;
    long unk08;
    long unk0c;
    long unk10;
    long unk14;
    long MethodInfoInd;
};

class File {
public:
    uint8_t unk00[0xb0];
    Multiname* Multinames;
    uint8_t unkB8[0x28];
    MethodInfo** MethodInfos;
    uint8_t unkE8[0x70];
    MethodBodyInfo** MethodBodyInfos;
};

typedef long MiInd;

}

class VMAbcFile {
public:
    uint8_t unk00[0x98];
    Abc::File* pFile;
};

namespace InstanceTraits {

class Function {
public:
    const Abc::Multiname& GetReturnType() const;

    uint8_t unkF0[0xf0];
    const Abc::MiInd MethodInfoInd;
    const SPtr<VMAbcFile> File;
    const SPtr<Instances::fl::GlobalObjectScript> GOS;
};

inline Abc::File* GetAbcFile(const SPtr<VMAbcFile>& f) { return f.ptr->pFile; }

}
}
}
}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x142194020
const Abc::Multiname& InstanceTraits::Function::GetReturnType() const
{
    const Abc::MiInd methodInfoInd = MethodInfoInd;
    Abc::MethodInfo* const methodInfo = GetAbcFile(File)->MethodInfos[methodInfoInd];
    Abc::File* const abcFile = GetAbcFile(File);
    Abc::MethodBodyInfo* const bodyInfo = abcFile->MethodBodyInfos[methodInfo->MethodBodyInfoInd];
    Abc::MethodInfo* const returnMethodInfo = abcFile->MethodInfos[bodyInfo->MethodInfoInd];
    return abcFile->Multinames[returnMethodInfo->RetTypeInd];
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_Function_GetReturnType

// @f4 0x142194070
namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_GetRightEqualInd {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;
    typedef unsigned char UByte;

    template <class T>
    class FixedSizeHash
    {
    public:
        static UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
        {
            const UByte* data = static_cast<const UByte*>(data_in);
            UPInt h = seed;
            while (size > 0)
            {
                size--;
                h = (h * 65599) + static_cast<UPInt>(data[size]);
            }
            return h;
        }

        UPInt operator()(const T& data) const { return SDBM_Hash(&data, sizeof(T)); }
    };

    namespace GFx
    {
        namespace AS3
        {
            class Value
            {
            public:
                uint32_t Flags;
                uint32_t Bonus;
                void* value1;
                void* value2;
                void* value3;
            };

            struct ValueHashEntry
            {
                SPInt NextInChain;
                UPInt HashValue;
                struct Node
                {
                    UPInt First;
                    Value Second;
                } Pair;

                bool IsEmpty() const { return NextInChain == -2; }
            };

            struct ValueHashTable
            {
                UPInt EntryCount;
                UPInt SizeMask;
                ValueHashEntry Entries[1];

                const ValueHashEntry& E(UPInt index) const { return Entries[index]; }
            };

            struct ValueHash
            {
                ValueHashTable* pTable;

                SPInt findIndex(const UPInt& key) const
                {
                    if (!pTable)
                        return -1;
                    UPInt hashValue = FixedSizeHash<UPInt>()(key) & pTable->SizeMask;
                    SPInt index = hashValue;
                    const ValueHashEntry* e = &pTable->E(index);
                    if (e->IsEmpty() || e->HashValue != hashValue)
                        return -1;
                    for (;;)
                    {
                        if (e->HashValue == hashValue && e->Pair.First == key)
                            return index;
                        index = e->NextInChain;
                        if (index == -1)
                            break;
                        e = &pTable->E(index);
                    }
                    return -1;
                }

                const ValueHashEntry::Node* Get(const UPInt& key) const
                {
                    SPInt index = findIndex(key);
                    if (index >= 0)
                        return &pTable->E(index).Pair;
                    return 0;
                }
            };

            namespace Impl
            {
                class SparseArray
                {
                public:
                    UPInt Length;
                    UPInt ValueHLowInd;
                    UPInt ValueHHighInd;
                    Value DefaultValue;
                    void* ValueA[4];
                    ValueHash ValueH;

                private:
                    UPInt GetRightEqualInd(UPInt start_from, UPInt end_ind) const;
                };

                // src: PC_PDB_2019 0x142194070
                UPInt SparseArray::GetRightEqualInd(UPInt start_from, UPInt end_ind) const
                {
                    UPInt index = start_from;
                    for (; index <= end_ind; ++index)
                    {
                        if (ValueH.Get(index))
                            break;
                    }
                    return index;
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_GetRightEqualInd

// @f4 0x142194130
namespace ns_Scaleform_GFx_AS3_XMLParser_GetRootNodes {
namespace Scaleform {

struct ArrayDefaultPolicy { uint64_t Capacity; };
template<class T, int N> struct AllocatorLH {};

namespace GFx {
namespace AS3 {

namespace Instances { namespace fl { class XML; } }

template <class T>
class SPtr
{
public:
    SPtr(const SPtr& o) throw() : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    T* pObject;
};

namespace Instances { namespace fl {

class XML
{
public:
    char pad00[0x20];
    uint32_t refCountFlags;         // 0x20

    void AddRef()
    {
        refCountFlags = (refCountFlags + 1) & 0x8fbfffff;
    }
};

} }

}}

template<class T, class A, class P>
class ArrayDataBase : public A
{
public:
    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize) throw();
    T* Data;
    unsigned __int64 Size;
    P Policy;

    void PushBack(const T& val) throw()
    {
        ResizeNoConstruct(this, Size + 1);
        ::new (Data + Size - 1) T(val);
    }
};

template <class T, int N, class P>
class ArrayLH
{
public:
    ArrayDataBase<T, AllocatorLH<T, N>, P> Data;
};

namespace GFx { namespace AS3 {

class XMLParser
{
public:
    void GetRootNodes(ArrayLH<SPtr<Instances::fl::XML>, 2, ArrayDefaultPolicy>& nodes) const;

    char pad00[0x20];
    SPtr<Instances::fl::XML>* RootData;     // 0x20
    unsigned __int64 RootSize;              // 0x28
};

// src: PC_PDB_2019 0x142194130
void XMLParser::GetRootNodes(ArrayLH<SPtr<Instances::fl::XML>, 2, ArrayDefaultPolicy>& nodes) const
{
    for (unsigned __int64 i = 0; i < RootSize; i++)
        nodes.Data.PushBack(RootData[i]);
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_XMLParser_GetRootNodes

// @f4 0x1421941f0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_UserDefined_GetScript {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0xd8];
    Object2* md8; // +0xd8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    uint8_t pad8[0x20];
    Object3* m28; // +0x28
    uint8_t pad30[0x10];
    unsigned char m40; // +0x40
};

struct Object3
{
    uint8_t pad0[0x80];
    Object4* m80; // +0x80
};

struct Object4
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};

void Scaleform_GFx_AS3_VM_ExecuteCode(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_UserDefined_GetScript(Object* apArg1)
{
    if (apArg1->md8->m40 == 0)
    {
        Object2* value = apArg1->md8;
        apArg1->md8->vf20();
        if (value->m28->m80->ma8 == 0)
        {
            Scaleform_GFx_AS3_VM_ExecuteCode(value->m28->m80, 1);
        }
    }
    return apArg1->md8;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_UserDefined_GetScript

// @f4 0x1421947d0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_HasOneItem {
struct RefTarget;

struct RefCounted {
    uint8_t unk00[0x18];
    long refCount;
};

struct Inner {
    uint8_t unk00[0x80];
    void* ptr80;
};

struct Owner {
    uint8_t unk00[0x28];
    Inner* inner;
    uint8_t unk30[0x30];
    uint64_t state60;
};

struct Temp {
    uint8_t unk00[8];
    RefCounted* ref;
};

void* Scaleform_GFx_AS3_VM_Error_ctor(Temp* out, int id, void* arg);
void Scaleform_GFx_AS3_VM_ThrowTypeError(void* arg, void* result);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefTarget*);

uint8_t* Scaleform_GFx_AS3_Instances_fl_XMLList_HasOneItem(Owner* owner, uint8_t* out)
{
    if (owner->state60 != 1) {
        void* arg = owner->inner->ptr80;
        Temp temp;
        void* result = Scaleform_GFx_AS3_VM_Error_ctor(&temp, 0x43e, arg);
        Scaleform_GFx_AS3_VM_ThrowTypeError(arg, result);

        RefCounted* ref = temp.ref;
        if (--ref->refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode((RefTarget*)ref);

        *out = 0;
        return out;
    }

    *out = 1;
    return out;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_HasOneItem

// @f4 0x142194840
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_HasOwnProperty {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_GFx_AS3_Instances_fl_XML_HasOwnProperty()
{
    return false;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_HasOwnProperty

// @f4 0x1421949e0
namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_HasProperty {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef long SInt32;
    typedef unsigned long UInt32;

    namespace GFx
    {
        struct ASStringNode;

        namespace AS3
        {
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            __declspec(noalias) CheckResult GetArrayInd(ASStringNode* sn, UInt32& ind);

            // stand-in: only the kind and the int/string payload are reached here
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kBoolean = 1,
                    kInt = 2,
                    kUInt = 3,
                    kString = 10
                };

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsInt() const { return GetKind() == kInt; }
                bool IsUInt() const { return GetKind() == kUInt; }
                bool IsString() const { return GetKind() == kString; }
                bool IsIntOrUInt() const { return GetKind() == kInt || GetKind() == kUInt; }
                SInt32 AsInt() const { return value.VInt; }
                ASStringNode* GetStringNode() const { return value.VStr; }

                unsigned Flags;
                void* Bonus;
                union
                {
                    SInt32 VInt;
                    ASStringNode* VStr;
                    void* VPtr[2];
                } value;
            };

            class Multiname
            {
            public:
                const Value& GetName() const { return Name; }

                int Kind;
                void* Obj;
                Value Name;
            };

            // stand-in: only the virtual reached here
            class Object
            {
            public:
                virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);

                char unk08[0x38];
            };

            namespace Impl
            {
                class SparseArray
                {
                public:
                    UPInt GetSize() const { return Length; }

                    UPInt Length;
                };
            }

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };

                    class Array : public Object
                    {
                    public:
                        virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);

                        Impl::SparseArray SA;
                    };

                    // src: PC_PDB_2019 0x1421949e0
                    bool Array::HasProperty(const Multiname& prop_name, bool check_prototype)
                    {
                        const Value& name = prop_name.GetName();
                        if (name.IsIntOrUInt())
                        {
                            const SInt32 ind = name.AsInt();
                            return ind >= 0 && (UPInt)ind < SA.GetSize();
                        }
                        if (name.IsString())
                        {
                            UInt32 ind = 0;
                            if (GetArrayInd(name.GetStringNode(), ind))
                                return ind < SA.GetSize();
                        }
                        return Object::HasProperty(prop_name, check_prototype);
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_HasProperty

// @f4 0x142194a90
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_HasProperty {
struct Tag {};

struct Object;
struct Object2;

struct Object
{
    unsigned char m0; // +0x0
};

struct Object2
{
    volatile unsigned int m0; // +0x0
};

struct StackObj28
{
    void* m0; // +0x0
    void* volatile m8; // +0x8
    ~StackObj28() {}
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_EmptyCallBack_vftable[];
Object* Scaleform_GFx_AS3_GetVectorInd_Scaleform_GFx_AS3_Multiname_u_long(void*, void*, void*);
int Scaleform_GFx_AS3_Instances_fl_XMLElement_ForEachAttr(void*, void*, void*);
int Scaleform_GFx_AS3_Instances_fl_XMLElement_ForEachChild(void*, void*, void*);

bool Scaleform_GFx_AS3_Instances_fl_XMLElement_HasProperty(void* apArg1, Object2* apArg2, Tag)
{
    char tmp2;
    {
      int tmp;
      {

        if ((Scaleform_GFx_AS3_GetVectorInd_Scaleform_GFx_AS3_Multiname_u_long(&tmp2, apArg2, &tmp))->m0 != 0)
        {
            return (tmp == 0);
        }
        StackObj28 tmp3;
        tmp3.m8 = apArg1;
        tmp3.m0 = Scaleform_GFx_AS3_Instances_fl_EmptyCallBack_vftable;
        if ((((uint8_t)(apArg2->m0 >> 3) & 1)) != 0)
        {
            return ((Scaleform_GFx_AS3_Instances_fl_XMLElement_ForEachAttr(apArg1, apArg2, &tmp3)) != 0);
        }
        if ((Scaleform_GFx_AS3_Instances_fl_XMLElement_ForEachChild(apArg1, apArg2, &tmp3)) != 0)
        {
            return true;
        }
      }
    }
    return false;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_HasProperty

// @f4 0x142194b30
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_HasProperty {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142194b30
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    enum MemReportType
    {
        MemReportBrief,
        MemReportFull,
        MemReportFileSummary,
        MemReportHeapDetailed
    };
public:
    void  MemReport(class StringBuffer& buffer, MemReportType detailed, bool xmlFormat = false);
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<typename T>
class ConstructorPagedMovCC : public ConstructorMov<T>
{
};
template<typename T, int SID> struct AllocatorPagedCC : AllocatorBaseLH<SID>, ConstructorPagedMovCC<T> {};
template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator
{
};
}
namespace Scaleform {
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template <typename T>
class Pickable
{
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx {
class   ASStringManager;
struct ASStringNode
{
};
struct ASStringNodeHolder
{
};
class ASConstString : protected ASStringNodeHolder
{
};
class ASString : public ASConstString
{
};
template<class Builtin_Type, unsigned Builtin_Count>
class ASStringBuiltinManagerT
{
};
}}
namespace Scaleform { namespace GFx { namespace AS3 {
enum BuiltinType
{
    AS3Builtin_empty_,
    AS3Builtin_undefined,
    AS3Builtin_null,
    AS3Builtin_void,
    AS3Builtin_true,
    AS3Builtin_false,
    AS3Builtin_boolean,
    AS3Builtin_number,
    AS3Builtin_string,
    AS3Builtin_function,
    AS3Builtin_object,
    AS3Builtin_xml,
    AS3Builtin_unknown,
    AS3Builtin_hitArea,
    AS3Builtin_comma,
    AS3Builtin_zero,
    AS3Builtin_NaN,
    AS3Builtin_Infinity,
    AS3Builtin_minusInfinity_,
    AS3Builtin_objPrefix,
    AS3Builtin_squareBracketClose,
    AS3Builtin_namespace,
    AS3Builtin_global,
    AS3Builtin_length,
    AS3Builtin_toString,
    AS3Builtin_valueOf,
    AS3Builtin_Class,
    AS3Builtin_Date,
    AS3Builtin_activate,
    AS3Builtin_added,
    AS3Builtin_addedToStage,
    AS3Builtin_removed,
    AS3Builtin_removedFromStage,
    AS3Builtin_deactivate,
    AS3Builtin_enterFrame,
    AS3Builtin_frameConstructed,
    AS3Builtin_exitFrame,
    AS3Builtin_timer,
    AS3Builtin_timerComplete,
    AS3Builtin_complete,
    AS3Builtin_progress,
    AS3Builtin_socketData,
    AS3Builtin_open,
    AS3Builtin_init,
    AS3Builtin_render,
	AS3Builtin_resize,
    AS3Builtin_mouseCursorChange,
    AS3Builtin_click,
    AS3Builtin_doubleClick,
    AS3Builtin_mouseDown,
    AS3Builtin_mouseMove,
    AS3Builtin_mouseOut,
    AS3Builtin_mouseOver,
    AS3Builtin_mouseUp,
    AS3Builtin_mouseWheel,
    AS3Builtin_rollOut,
    AS3Builtin_rollOver,
    AS3Builtin_keyDown,
    AS3Builtin_keyUp,
    AS3Builtin_gamePadAnalogChange,
    AS3Builtin_update,
	AS3Builtin_status,
    AS3Builtin_textInput,
    AS3Builtin_change,
    AS3Builtin_scroll,
    AS3BuiltinConst_Count_
};
}}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class VM;
class VMAppDomain;
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
public:
    operator ObjType*() const
    {
        return pObject;
    }
private:
    mutable ObjType* pObject;
};
namespace ClassTraits
{
    class Traits;
}
struct ThunkInfo;
namespace Abc
{
    typedef SInt32 SInd;
    class MiInd
    {
    };
    class MbiInd
    {
    };
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Traits;
class WeakProxy;
namespace Instances
{
    class Function;
    class ThunkFunction;
}
namespace Instances {
    namespace fl
    {
        class Namespace;
    }
}
namespace InstanceTraits
{
    class Traits;
}
class CheckResult
{
public:
    operator bool() const
    {
        return Result;
    }
private:
    bool Result;
};
class Value
{
public:
    typedef Double Number;
private:
    union V1U
    {
        bool VBool;
        SInt32 VInt;
        UInt32 VUInt;
        ASStringNode* VStr;
        Object* VObj;
        Class* VClass;
        Instances::Function* VFunct;
        const ThunkInfo* VThunk;
        Instances::ThunkFunction* VThunkFunct;
        Instances::fl::Namespace* VNs;
        InstanceTraits::Traits* ITr;
        ClassTraits::Traits* CTr;
    };
    union V2U
    {
        Object* VObj;
        const Traits* pTraits;
    };
    struct VStruct
    {
        V1U _1;
        V2U _2;
    };
    union VU
    {
    public:
        VU() {}
        VU(bool v) { VS._1.VBool = v; }
        VU(SInt32 v) { VS._1.VInt = v; }
        VU(UInt32 v) { VS._1.VUInt = v; }
        VU(float v) { VNumber = v; }
        VU(Number v) { VNumber = v; }
        VU(ASStringNode* v) { VS._1.VStr = v; }
        VU(Object* v) { VS._1.VObj = v; }
        VU(Class* v) { VS._1.VClass = v; }
        VU(Instances::Function* v) { VS._1.VFunct = v; }
        VU(const ThunkInfo& v) { VS._1.VThunk = &v; }
        VU(Instances::ThunkFunction* v) { VS._1.VThunkFunct = v; }
        VU(Instances::fl::Namespace* v) { VS._1.VNs = v; }
        VU(InstanceTraits::Traits& tr) { VS._1.ITr = &tr; }
        VU(ClassTraits::Traits& tr) { VS._1.CTr = &tr; }
        VU(Object* p, const ThunkInfo& f)
        {
            VS._2.VObj = p;
            VS._1.VThunk = &f;
        }
        VU(Object* p, SInt32 v)
        {
            VS._2.VObj = p;
            VS._1.VInt = v;
        }
        VU(SInt32 v, const Traits& tr)
        {
            VS._2.pTraits = &tr;
            VS._1.VInt = v;
        }
    public:
        operator bool&() { return VS._1.VBool; }
        operator bool() const { return VS._1.VBool; }
        operator SInt32&() { return VS._1.VInt; }
        operator SInt32() const { return VS._1.VInt; }
        operator UInt32&() { return VS._1.VUInt; }
        operator UInt32() const { return VS._1.VUInt; }
        operator UPInt() const { return VS._1.VUInt; }
        operator Number&() { return reinterpret_cast<Number&>(VNumber); }
        operator Number() const { return VNumber; }
        operator ASStringNode*() const { return VS._1.VStr; }
        operator Object*() const { return VS._1.VObj; }
        operator Class*() const { return VS._1.VClass; }
        operator Instances::Function*() const { return VS._1.VFunct; }
        operator const ThunkInfo&() const { return *VS._1.VThunk; }
        operator Instances::ThunkFunction*() const { return VS._1.VThunkFunct; }
        operator Instances::fl::Namespace*() const { return VS._1.VNs; }
        Instances::Function* GetFunct() const { return VS._1.VFunct; }
        const ThunkInfo& GetThunkFunct() const { return *VS._1.VThunk; }
        const Traits& GetTraits() const { return *VS._2.pTraits; }
    public:
        double  VNumber;
        VStruct VS;
    };
};
template <int Stat> class RefCountCollector;
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class AbsoluteIndex
{
public:
    explicit AbsoluteIndex(class GlobalSlotIndex ind);
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
public:
    typedef class RefCountCollector<Stat> Collector;
    typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild );
private:
    union
    {
        mutable Collector*            _pRCC;
        mutable UPInt                 pRCCRaw;
    };
    union
    {
        mutable const RefCountBaseGC* pNext;
        mutable const RefCountBaseGC* pNextRoot;
    };
    union
    {
        mutable const RefCountBaseGC* pPrev;
        mutable const RefCountBaseGC* pPrevRoot;
    };
    mutable UInt32                    RefCount;
private:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
protected:
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC() ;
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat>
{
};
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
    class VMAbcFile;
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class MethodInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasCode : public HasTraits
{
};
class MethodBodyInfo : public HasTraits
{
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class SlotInfo
{
public:
    enum
    {
        aReadOnlyOffset     = 0,
        aDontEnumOffset     = 1,
        aDontDeleteOffset   = 2,
        aInternalOffset     = 3,
        aCppBindingOffset   = 4,
        aBindingTypeOffset  = 5,
        aValueIndOffset     = 9
    };
    enum Attribute
    {
        aNone       = 0,
        aReadOnly   = 1 << aReadOnlyOffset,
        aDontEnum   = 1 << aDontEnumOffset,
        aDontDelete = 1 << aDontDeleteOffset,
        aInternal   = 1 << aInternalOffset,
        aCppBinding = 1 << aCppBindingOffset
    };
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class XMLList;
}}
class Multiname
{
};
class PropRef
{
};
class Object : public GASRefCountBase
{
public:
    struct DynAttrsKey
    {
        struct HashFunctor
        {
        };
    };
    typedef HashLH<DynAttrsKey, Value, DynAttrsKey::HashFunctor> DynAttrsType;
public:
    virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
    virtual void GetDynamicProperty(AbsoluteIndex ind, Value& value);
    virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);
    virtual void GetDescendants(Instances::fl::XMLList& list, const Multiname& prop_name);
    virtual CheckResult DeleteProperty(const Multiname& prop_name);
    virtual void Call(const Value& _this, Value& result, unsigned argc, const Value* const argv);
    virtual CheckResult ExecutePropertyUnsafe(const Multiname& prop_name, Value& result, unsigned argc, const Value* argv);
    virtual void AS3Constructor(unsigned argc, const Value* argv);
    virtual void Construct(Value& result, unsigned argc, const Value* argv, bool extCall = false) = 0;
    virtual void InitInstance(bool  = false) ;
public:
    virtual void AddDynamicSlotValuePair(const Value& prop_name, const Value& v,
        SlotInfo::Attribute a = SlotInfo::aNone);
public:
    virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
    virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
    virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);
public:
    virtual PropRef FindDynamicSlot(const Multiname& mn);
public:
    virtual const SlotInfo* InitializeOnDemand(
        const SlotInfo* si,
        const ASString& name,
        const Instances::fl::Namespace& ns,
        UPInt& index);
protected:
    struct UserDataHolder : public NewOverrideBase<StatMV_VM_Instance_Mem>
    {
    };
private:
    SPtr<Traits>    pTraits;
    DynAttrsType    DynAttrs;
    UserDataHolder* pUserDataHolder;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Slots
{
};
class Traits : public GASRefCountBase, public Slots
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
    };
    class CTraits : public Traits
    {
    };
}
class Instance : public AS3::Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Object : public Instance
    {
    };
}}
namespace InstanceTraits { namespace fl
{
    class Object : public CTraits
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VSBase
{
};
class VRFBase
{
};
class ValueRegisterFile : public VRFBase
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
CheckResult GetVectorInd(const Multiname& prop_name, UInt32& ind);
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
class NamespaceArray
{
};
namespace Instances { namespace fl
{
    class XML : public Instances::fl::Object
    {
    public:
        typedef ArrayLH<SPtr<Namespace> > NamespaceH;
        enum Kind {kNone, kElement, kText, kComment, kInstruction, kAttr};
    public:
        virtual const NamespaceH* GetInScopeNamespaces() const;
        virtual void AddInScopeNamespace(const Namespace& ns);
        virtual void AppendChild(const SPtr<XML>& child);
        virtual CheckResult AppendChild(const Value& child);
        virtual void ToString(StringBuffer& buf, SInt32 ident);
        virtual void ToXMLString(StringBuffer& buf, SInt32 ident, const NamespaceArray* ancestorNamespaces, const NamespaceArray* usedNotDeclared);
        virtual Kind GetKind() const;
    };
}}
namespace Instances { namespace fl
{
    class XMLElement : public XML
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class XMLList : public Instances::fl::Object
    {
    public:
        virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);
    private:
        SPtr<Object>        TargetObject;
        ASStringNode*       TargetProperty;
        SPtr<Namespace>     TargetNamespace;
    public:
        ArrayLH<SPtr<XML> > List;
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    bool XMLList::HasProperty(const Multiname& prop_name, bool check_prototype)
    {
        bool result = false;
        UInt32 ind;
        if (GetVectorInd(prop_name, ind))
        {
            if (ind < List.GetSize())
                result = true;
        }
        else
        {
            const UPInt size = List.GetSize();
            for (UPInt i = 0; i < size; ++i)
            {
                XML* xml = List[i];
                if (xml->GetKind() == XML::kElement)
                {
                    XMLElement* el = static_cast<XMLElement*>(xml);;
                    if (el->HasProperty(prop_name, check_prototype))
                    {
                        result = true;
                        break;
                    }
                }
            }
        }
        return result;
    }
}}
}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_HasProperty

// @f4 0x142194c10
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_HasSimpleContent {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_GFx_AS3_Instances_fl_XML_HasSimpleContent()
{
    return false;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_HasSimpleContent

// @f4 0x142194c20
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLAttr_HasSimpleContent {
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_GFx_AS3_Instances_fl_XMLAttr_HasSimpleContent()
{
    return true;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLAttr_HasSimpleContent

// @f4 0x142194c30
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_HasSimpleContent {
struct Element {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual int unkd0();
};

struct Container {
    uint8_t unk00[0x88];
    Element** items;
    uint64_t count;
};

bool Scaleform_GFx_AS3_Instances_fl_XMLElement_HasSimpleContent(Container* container)
{
    uint64_t count = container->count;
    uint64_t index = 0;
    if (count != 0) {
        do {
            Element* element = container->items[index];
            if (element->unkd0() == 1)
                return false;
            ++index;
        } while (index < count);
    }
    return true;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_HasSimpleContent

// @f4 0x142194ca0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLText_HasSimpleContent {
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_GFx_AS3_Instances_fl_XMLText_HasSimpleContent()
{
    return true;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLText_HasSimpleContent

// @f4 0x142194cb0
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_HourFromTime {
extern double real_4038000000000000;
extern double real_414b774000000000;

double floor_2(double value);
double fmod_2(double value, double divisor);

double Scaleform_GFx_AS3_Instances_fl_Date_HourFromTime(double hours)
{
    double result = fmod_2(floor_2(hours / real_414b774000000000), real_4038000000000000);

    if (0.0 > result)
        result += real_4038000000000000;

    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_HourFromTime

// @f4 0x142194cf0
namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectScript_InitOnDemand {
typedef void (*Callback0V)(void);
extern void Scaleform_GFx_AS3_VM_ExecuteCode(uint64_t, uint64_t);

void Scaleform_GFx_AS3_Instances_fl_GlobalObjectScript_InitOnDemand(int64_t *argument1)
{
  if ((char)argument1[8] == '\0') {
    ((Callback0V)(*(uint64_t *)(*argument1 + 0xa0)))();
    if (*(char *)(*(int64_t *)(argument1[5] + 0x80) + 0xa8) == '\0') {
      Scaleform_GFx_AS3_VM_ExecuteCode((uint64_t)(*(int64_t *)(argument1[5] + 0x80)), (uint64_t)(1));
      return;
    }
  }
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectScript_InitOnDemand

// @f4 0x142194d40
namespace ns_Scaleform_GFx_AS3_InstanceTraits_UserDefined_InitOnDemand {
typedef void (*Callback1V)(uint64_t);
extern void Scaleform_GFx_AS3_VM_ExecuteCode(uint64_t, uint64_t);

void Scaleform_GFx_AS3_InstanceTraits_UserDefined_InitOnDemand(int64_t argument1)
{
  int64_t *value1;

  value1 = *(int64_t **)(argument1 + 0xd8);
  if ((char)value1[8] == '\0') {
    ((Callback1V)(*(uint64_t *)(*value1 + 0xa0)))((uint64_t)(value1));
    if (*(char *)(*(int64_t *)(value1[5] + 0x80) + 0xa8) == '\0') {
      Scaleform_GFx_AS3_VM_ExecuteCode((uint64_t)(*(int64_t *)(value1[5] + 0x80)), (uint64_t)(1));
    }
  }
  value1 = *(int64_t **)(argument1 + 0xd8);
  if ((char)value1[8] == '\0') {
    ((Callback1V)(*(uint64_t *)(*value1 + 0xa0)))((uint64_t)(value1));
    if (*(char *)(*(int64_t *)(value1[5] + 0x80) + 0xa8) == '\0') {
      Scaleform_GFx_AS3_VM_ExecuteCode((uint64_t)(*(int64_t *)(value1[5] + 0x80)), (uint64_t)(1));
    }
  }
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_UserDefined_InitOnDemand

// @f4 0x142194f80
namespace ns_Scaleform_GFx_AS3_Classes_fl_Boolean_InitPrototype {
namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo
{
    char data[0x30];
};

class ClassTraits
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();      // 0xb8
};

namespace Classes { namespace fl { class Boolean; } }

class Object
{
protected:
    void AddDynamicFunc(const ThunkInfo& f);
    friend class Classes::fl::Boolean;
public:
    virtual void Dummy();
    char pad[0x40 - 8];
};

class Class
{
public:
    virtual void InitPrototype(Object& obj) const;
protected:
    void AddConstructor(Object& obj) const;
    char pad08[0x40 - 8];
    ClassTraits* pTraits;       // 0x40
    char pad48[0x50 - 0x48];
};

extern const ThunkInfo Scaleform_GFx_AS3_Classes_fl_Boolean_ti[2];

namespace Classes { namespace fl {

class Boolean : public Class
{
public:
    virtual void InitPrototype(Object& obj) const;
};

} }

} } }

// src: PC_PDB_2019 0x142194f80
void Scaleform::GFx::AS3::Classes::fl::Boolean::InitPrototype(Scaleform::GFx::AS3::Object& obj) const
{
    using namespace Scaleform::GFx::AS3;
    if (pTraits)
        pTraits->Slot23();
    for (int i = 0; i < 2; ++i)
        obj.AddDynamicFunc(Scaleform_GFx_AS3_Classes_fl_Boolean_ti[i]);
    AddConstructor(obj);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Boolean_InitPrototype

// @f4 0x142195000
namespace ns_Scaleform_GFx_AS3_Classes_fl_Error_InitPrototype {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    Object2* m40; // +0x40
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23(void*);
};

extern unsigned char Scaleform_GFx_AS3_Classes_fl_Error_ti[];
void Scaleform_GFx_AS3_Class_AddConstructor(void*, void*);
void Scaleform_GFx_AS3_Object_AddDynamicFunc(void*, void*);

void Scaleform_GFx_AS3_Classes_fl_Error_InitPrototype(Object* apArg1, void* apArg2)
{
    if (apArg1->m40 != 0)
    {
        apArg1->m40->vf23(apArg2);
    }
    Scaleform_GFx_AS3_Object_AddDynamicFunc(apArg2, Scaleform_GFx_AS3_Classes_fl_Error_ti);
    Scaleform_GFx_AS3_Class_AddConstructor(apArg1, apArg2);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Error_InitPrototype

// @f4 0x142195050
namespace ns_Scaleform_GFx_AS3_Classes_Function_InitPrototype {
struct Object_142195150;

class Object_142195050;

class Object_142195050
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
};

struct Owner
{
    uint8_t unk00[0x40];
    Object_142195050* object;
};

extern uint8_t Scaleform_GFx_AS3_Classes_Function_f;

void Scaleform_GFx_AS3_Object_AddDynamicFunc(void* arg, void* entry);
void Scaleform_GFx_AS3_Class_AddConstructor(Object_142195150*, void*);

void Scaleform_GFx_AS3_Classes_Function_InitPrototype(Owner* self, void* arg)
{
    Object_142195050* object = self->object;
    if (object != 0)
        object->unkb8();

    uint8_t* entry = &Scaleform_GFx_AS3_Classes_Function_f;
    for (int i = 0; i < 4; ++i)
    {
        Scaleform_GFx_AS3_Object_AddDynamicFunc(arg, entry);
        entry += 0x30;
    }

    Scaleform_GFx_AS3_Class_AddConstructor(reinterpret_cast<Object_142195150*>(self), arg);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_Function_InitPrototype

// @f4 0x1421950d0
namespace ns_Scaleform_GFx_AS3_Classes_fl_Namespace_InitPrototype {
namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo
{
    char data[0x30];
};

class ClassTraits
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();      // 0xb8
};

namespace Classes { namespace fl { class Namespace; } }

class Object
{
protected:
    void AddDynamicFunc(const ThunkInfo& f);
    friend class Classes::fl::Namespace;
public:
    virtual void Dummy();
    char pad[0x40 - 8];
};

class Class
{
public:
    virtual void InitPrototype(Object& obj) const;
protected:
    void AddConstructor(Object& obj) const;
    char pad08[0x40 - 8];
    ClassTraits* pTraits;       // 0x40
    char pad48[0x50 - 0x48];
};

extern const ThunkInfo Scaleform_GFx_AS3_Classes_fl_Namespace_ti[2];

namespace Classes { namespace fl {

class Namespace : public Class
{
public:
    virtual void InitPrototype(Object& obj) const;
};

} }

} } }

// src: PC_PDB_2019 0x1421950d0
void Scaleform::GFx::AS3::Classes::fl::Namespace::InitPrototype(Scaleform::GFx::AS3::Object& obj) const
{
    using namespace Scaleform::GFx::AS3;
    if (pTraits)
        pTraits->Slot23();
    for (int i = 0; i < 2; ++i)
        obj.AddDynamicFunc(Scaleform_GFx_AS3_Classes_fl_Namespace_ti[i]);
    AddConstructor(obj);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Namespace_InitPrototype

// @f4 0x142195150
namespace ns_Scaleform_GFx_AS3_Classes_fl_Number_InitPrototype {
struct Object_142195150;

struct Vtbl
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
};

struct Object_142195150
{
    uint8_t unk00[0x40];
    Vtbl* unk40;
};

extern uint8_t Scaleform_GFx_AS3_Classes_fl_Number_ti;

void Scaleform_GFx_AS3_Object_AddDynamicFunc(void* arg, void* entry);
void Scaleform_GFx_AS3_Class_AddConstructor(Object_142195150* self, void* arg);

void Scaleform_GFx_AS3_Classes_fl_Number_InitPrototype(Object_142195150* self, void* arg)
{
    Vtbl* vtbl = self->unk40;
    if (vtbl != 0)
        vtbl->unkb8();

    uint8_t* entry = &Scaleform_GFx_AS3_Classes_fl_Number_ti;
    for (int i = 0; i < 6; ++i)
    {
        Scaleform_GFx_AS3_Object_AddDynamicFunc(arg, entry);
        entry += 0x30;
    }

    Scaleform_GFx_AS3_Class_AddConstructor(self, arg);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Number_InitPrototype

// @f4 0x1421951d0
namespace ns_Scaleform_GFx_AS3_Classes_fl_Object_InitPrototype {
struct Object_142195150;

class Object_1421951d0
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
};

struct Owner
{
    uint8_t unk00[0x40];
    Object_1421951d0* object;
};

extern uint8_t Scaleform_GFx_AS3_Classes_fl_Object_ti;

void Scaleform_GFx_AS3_Object_AddDynamicFunc(void* arg, void* entry);
void Scaleform_GFx_AS3_Class_AddConstructor(Object_142195150*,void*);

void Scaleform_GFx_AS3_Classes_fl_Object_InitPrototype(Owner* self, void* arg)
{
    Object_1421951d0* object = self->object;
    if (object != 0)
        object->unkb8();

    uint8_t* entry = &Scaleform_GFx_AS3_Classes_fl_Object_ti;
    for (int i = 0; i < 7; ++i)
    {
        Scaleform_GFx_AS3_Object_AddDynamicFunc(arg, entry);
        entry += 0x30;
    }

    Scaleform_GFx_AS3_Class_AddConstructor((Object_142195150*)self, arg);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Object_InitPrototype

// @f4 0x142195250
namespace ns_Scaleform_GFx_AS3_Classes_fl_QName_InitPrototype {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    Object2* m40; // +0x40
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23(void*);
};

extern unsigned char Scaleform_GFx_AS3_Classes_fl_QName_ti[];
void Scaleform_GFx_AS3_Class_AddConstructor(void*, void*);
void Scaleform_GFx_AS3_Object_AddDynamicFunc(void*, void*);

void Scaleform_GFx_AS3_Classes_fl_QName_InitPrototype(Object* apArg1, void* apArg2)
{
    if (apArg1->m40 != 0)
    {
        apArg1->m40->vf23(apArg2);
    }
    Scaleform_GFx_AS3_Object_AddDynamicFunc(apArg2, Scaleform_GFx_AS3_Classes_fl_QName_ti);
    Scaleform_GFx_AS3_Class_AddConstructor(apArg1, apArg2);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_QName_InitPrototype

// @f4 0x1421952a0
namespace ns_Scaleform_GFx_AS3_Classes_fl_RegExp_InitPrototype {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    Object2* m40; // +0x40
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23(void*);
};

extern unsigned char f_AS3_Obj_All[];
void Scaleform_GFx_AS3_Class_InitPrototypeFromVTableCheckType(void*, void*);
void Scaleform_GFx_AS3_Object_AddDynamicFunc(void*, void*);

void Scaleform_GFx_AS3_Classes_fl_RegExp_InitPrototype(Object* apArg1, void* apArg2)
{
    if (apArg1->m40 != 0)
    {
        apArg1->m40->vf23(apArg2);
    }
    Scaleform_GFx_AS3_Class_InitPrototypeFromVTableCheckType(apArg1, apArg2);
    Scaleform_GFx_AS3_Object_AddDynamicFunc(apArg2, f_AS3_Obj_All);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_RegExp_InitPrototype

// @f4 0x1421952f0
namespace ns_Scaleform_GFx_AS3_Classes_fl_String_InitPrototype {
struct Object_142195150;

class Handler {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
};

struct Object_1421952f0 {
    uint8_t unk00[0x40];
    Handler* handler;
};

struct Descriptor {
    void* name;
    uint32_t index;
};

struct Object2 {
    uint8_t unk00[0x30];
};

extern uint8_t Scaleform_GFx_AS3_Class_ConvertCopy;
extern Object2 Scaleform_GFx_AS3_Classes_fl_String_f[2];

void Scaleform_GFx_AS3_Class_InitPrototypeFromVTable(Object_1421952f0* source, void* event, Descriptor descriptor);
void Scaleform_GFx_AS3_Object_AddDynamicFunc(void*,void*);
void Scaleform_GFx_AS3_Class_AddConstructor(Object_142195150*,void*);

void Scaleform_GFx_AS3_Classes_fl_String_InitPrototype(Object_1421952f0* source, void* event)
{
    Handler* handler = source->handler;
    if (handler != 0)
        handler->unkb8();

    Descriptor descriptor = { &Scaleform_GFx_AS3_Class_ConvertCopy, 0 };
    Scaleform_GFx_AS3_Class_InitPrototypeFromVTable(source, event, descriptor);

    for (uint32_t i = 0; i < 2; ++i)
        Scaleform_GFx_AS3_Object_AddDynamicFunc(event, (void*)(&Scaleform_GFx_AS3_Classes_fl_String_f[i]));

    return Scaleform_GFx_AS3_Class_AddConstructor((Object_142195150*)source, event);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_String_InitPrototype

// @f4 0x1421953a0
namespace ns_Scaleform_GFx_AS3_Classes_fl_XML_InitPrototype {
struct Object_142195150;

class Object_1421953a0;

class Object_1421953a0
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
};

struct Owner
{
    uint8_t unk00[0x40];
    Object_1421953a0* object;
};

extern uint8_t Scaleform_GFx_AS3_Classes_fl_XML_f;

void Scaleform_GFx_AS3_Class_InitPrototypeFromVTableCheckType(Owner* owner, void* arg);
void Scaleform_GFx_AS3_Object_AddDynamicFunc(void* arg, void* entry);
void Scaleform_GFx_AS3_Class_AddConstructor(Object_142195150*,void*);

void Scaleform_GFx_AS3_Classes_fl_XML_InitPrototype(Owner* owner, void* arg)
{
    Object_1421953a0* object = owner->object;
    if (object != 0)
        object->unkb8();

    Scaleform_GFx_AS3_Class_InitPrototypeFromVTableCheckType(owner, arg);

    uint8_t* entry = &Scaleform_GFx_AS3_Classes_fl_XML_f;
    for (int i = 0; i < 3; ++i)
    {
        Scaleform_GFx_AS3_Object_AddDynamicFunc(arg, entry);
        entry += 0x30;
    }

    Scaleform_GFx_AS3_Class_AddConstructor((Object_142195150*)owner, arg);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_XML_InitPrototype

// @f4 0x142195420
namespace ns_Scaleform_GFx_AS3_Classes_fl_XMLList_InitPrototype {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			namespace Classes
			{
				namespace fl
				{
					class XMLList;
				}
			}

			struct ThunkInfo
			{
				void* Method;
				const void* Name;
				const char* NamespaceName;
				uint64_t NamespaceKind;
				uint64_t MinArgNum;
				uint64_t MaxArgNum;
			};

			class Object
			{
				friend class Classes::fl::XMLList;

			protected:
				void AddDynamicFunc(const ThunkInfo& func);
			};

			class Class
			{
			public:
				virtual ~Class();
			virtual void V01();
			virtual void V02();
			virtual void V03();
			virtual void V04();
			virtual void V05();
			virtual void V06();
			virtual void V07();
			virtual void V08();
			virtual void V09();
			virtual void V10();
			virtual void V11();
			virtual void V12();
			virtual void V13();
			virtual void V14();
			virtual void V15();
			virtual void V16();
			virtual void V17();
			virtual void V18();
			virtual void V19();
			virtual void V20();
			virtual void V21();
			virtual void V22();
				virtual void InitPrototype(Object& obj) const;

				Class* GetParentClass() const { return pParentClass; }
				void InitPrototypeFromVTableCheckType(Object& obj) const;

			protected:
				void AddConstructor(Object& obj) const;

			public:
				uint64_t unk08;
				uint64_t unk10;
				uint64_t unk18;
				uint64_t unk20;
				uint64_t unk28;
				uint64_t unk30;
				uint64_t unk38;
				Class* pParentClass;
			};

			namespace Classes
			{
				namespace fl
				{
					extern const ThunkInfo Scaleform_GFx_AS3_Classes_fl_XMLList_f[2];

					class XMLList : public Class
					{
					private:
						virtual void InitPrototype(Object& obj) const;
					};

					// src: PC_PDB_2019 0x142195420
					void XMLList::InitPrototype(Object& obj) const
					{
						if (GetParentClass())
							GetParentClass()->InitPrototype(obj);
						InitPrototypeFromVTableCheckType(obj);
						for (size_t i = 0; i < sizeof(Scaleform_GFx_AS3_Classes_fl_XMLList_f) / sizeof(Scaleform_GFx_AS3_Classes_fl_XMLList_f[0]); ++i)
							obj.AddDynamicFunc(Scaleform_GFx_AS3_Classes_fl_XMLList_f[i]);
						AddConstructor(obj);
					}
				}
			}
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_XMLList_InitPrototype

// @f4 0x1421954a0
namespace ns_Scaleform_GFx_AS3_Classes_fl_int_InitPrototype {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    Object2* m40; // +0x40
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23(void*);
};

extern unsigned char Scaleform_GFx_AS3_Classes_fl_int_ti[];
void Scaleform_GFx_AS3_Class_AddConstructor(void*, void*);
void Scaleform_GFx_AS3_Object_AddDynamicFunc(void*, void*);

void Scaleform_GFx_AS3_Classes_fl_int_InitPrototype(Object* apArg1, void* apArg2)
{
    if (apArg1->m40 != 0)
    {
        apArg1->m40->vf23(apArg2);
    }
    void* cur = Scaleform_GFx_AS3_Classes_fl_int_ti;
    __int64 cur2 = 6;
    do
    {
        Scaleform_GFx_AS3_Object_AddDynamicFunc(apArg2, cur);
        cur = (uint8_t*)cur + 0x30;
        cur2 = cur2 - 1;
    } while ((cur2) != 0);
    Scaleform_GFx_AS3_Class_AddConstructor(apArg1, apArg2);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_int_InitPrototype

// @f4 0x142195520
namespace ns_Scaleform_GFx_AS3_Classes_fl_uint_InitPrototype {
struct Object_142195150;

struct Object_142195520;

struct Vtbl
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
};

struct Object_142195520
{
    uint8_t unk00[0x40];
    Vtbl* unk40;
};

extern uint8_t Scaleform_GFx_AS3_Classes_fl_uint_ti;

void Scaleform_GFx_AS3_Object_AddDynamicFunc(void* arg, void* entry);
void Scaleform_GFx_AS3_Class_AddConstructor(Object_142195150*,void*);

void Scaleform_GFx_AS3_Classes_fl_uint_InitPrototype(Object_142195520* self, void* arg)
{
    Vtbl* vtbl = self->unk40;
    if (vtbl != 0)
        vtbl->unkb8();

    uint8_t* entry = &Scaleform_GFx_AS3_Classes_fl_uint_ti;
    for (int i = 0; i < 6; ++i)
    {
        Scaleform_GFx_AS3_Object_AddDynamicFunc(arg, entry);
        entry += 0x30;
    }

    Scaleform_GFx_AS3_Class_AddConstructor((Object_142195150*)self, arg);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_uint_InitPrototype

// @f4 0x1421956f0
namespace ns_Scaleform_GFx_AS3_ClassTraits_UserDefined_Initialize {
struct VirtualObject
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void* unk50(uint32_t id, void* unused) = 0;
};

struct SubObject
{
    uint8_t unk00[0x30];
    VirtualObject* unk30;
    uint8_t unk38[0x70];
    uint8_t flagA8;
};

struct Target
{
    uint8_t unk00[0xc8];
    Target* unkC8;
};

struct Object
{
    uint8_t unk00[0x80];
    SubObject* unk80;
    void* unk88;
    void* unk90;
    uint8_t unk98[0x30];
    void* unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
};

Target* Scaleform_GFx_AS3_ClassTraits_UserDefined_GetSuperClassTraits(uint64_t first, uint64_t second);
void Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Traits_SetPtr(void** slot, Target* target);
Target* Scaleform_GFx_AS3_InstanceTraits_UserDefined_ctor(void* source, uint64_t first, Target* current, uint64_t second);
void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(Object* self, Target* value);
void Scaleform_GFx_AS3_ClassTraits_UserDefined_RegisterSlots(Object* self, bool* result);

bool* Scaleform_GFx_AS3_ClassTraits_UserDefined_Initialize(Object* self, bool* result)
{
    Target* target = Scaleform_GFx_AS3_ClassTraits_UserDefined_GetSuperClassTraits(self->unkD0, self->unkD8);
    if (self->unk80->flagA8 != 0) {
        *result = false;
        return result;
    }
    void** slot = &self->unk90;
    if (*slot == 0)
        Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Traits_SetPtr(slot, target);
    if (self->unkC8 != 0) {
        *result = true;
        return result;
    }
    Target* best = 0;
    Target* current = target;
    if (current != 0) {
        if (current->unkC8 == best) {
            void* context;
            Scaleform_GFx_AS3_ClassTraits_UserDefined_Initialize((Object*)current, (bool*)&context);
            if (self->unk80->flagA8 != 0) {
                *result = false;
                return result;
            }
        }
        current = current->unkC8;
    } else {
        current = best;
    }
    void* found = self->unk80->unk30->unk50(0xe8, 0);
    if (found != 0)
        best = Scaleform_GFx_AS3_InstanceTraits_UserDefined_ctor(found, self->unkD0, current, self->unkD8);
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(self, best);
    if (self->unk80->flagA8 != 0) {
        *result = false;
    } else {
        Scaleform_GFx_AS3_ClassTraits_UserDefined_RegisterSlots(self, result);
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_UserDefined_Initialize

// @f4 0x142195840
namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_InitializeOnDemand {
namespace Scaleform
{
    template <typename T>
    class Pickable
    {
    public:
        T* pV;
        explicit Pickable(T* p) : pV(p) {}
    };

    namespace GFx
    {
        class ASString;

        namespace AS3
        {
            class SlotInfo;
            class Class;
            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                }
            }

            class VMAppDomain;

            namespace ClassTraits
            {
                class Traits
                {
                public:
                    uint64_t unk00[0x19];
                    void* pITraits;
                };
            }

            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                }
            }

            class VM
            {
            public:
                uint64_t unk00[0x10];
                VM* pVM;

                VMAppDomain& GetFrameAppDomain() const;
                const ClassTraits::Traits* Resolve2ClassTraits(const ASString& name, const Instances::fl::Namespace& ns, VMAppDomain& appDomain);
            };

            namespace Instances
            {
                namespace fl
                {
                    class Namespace
                    {
                    public:
                        uint64_t unk00[4];
                        mutable uint32_t RefCount;
                        uint32_t unk24;
                        int64_t Kind : 4;
                        uint64_t IsInterface : 1;

                        enum NamespaceKind
                        {
                            NS_Public = 0
                        };

                        NamespaceKind GetKind() const
                        {
                            return static_cast<NamespaceKind>(Kind);
                        }

                        void AddRef() const
                        {
                            RefCount = (RefCount + 1) & 0x8fbfffffu;
                        }
                    };

                    class GlobalObject
                    {
                    public:
                        virtual ~GlobalObject();
                        uint64_t unk08[4];
                        VM* pTraits;
                    };

                    class GlobalObjectCPP : public GlobalObject
                    {
                    public:
                        const SlotInfo& AddFixedSlot(Class& cl, Pickable<const Namespace> ns, uint64_t& index);
                        virtual const SlotInfo* InitializeOnDemand(const SlotInfo* si, const ASString& name, const Namespace& ns, uint64_t& index);
                    };
                }
            }
        }
    }
}

extern Scaleform::GFx::AS3::Class& Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(void* apTraits);

// src: PC_PDB_2019 0x142195840
const Scaleform::GFx::AS3::SlotInfo* Scaleform::GFx::AS3::Instances::fl::GlobalObjectCPP::InitializeOnDemand(
    const Scaleform::GFx::AS3::SlotInfo* si,
    const Scaleform::GFx::ASString& name,
    const Scaleform::GFx::AS3::Instances::fl::Namespace& ns,
    uint64_t& index)
{
    if (si != nullptr || ns.GetKind() != Namespace::NS_Public)
        return si;
    VM* vm = pTraits->pVM;
    const ClassTraits::Traits* ct = vm->Resolve2ClassTraits(name, ns, vm->GetFrameAppDomain());
    if (ct != nullptr)
    {
        Class& cl = Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(ct->pITraits);
        ns.AddRef();
        si = &AddFixedSlot(cl, Pickable<const Namespace>(&ns), index);
    }
    return si;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_InitializeOnDemand

// @f4 0x142195900
namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectScript_InitializeOnDemand {
typedef void (*Callback0V)(void);
extern void Scaleform_GFx_AS3_VM_ExecuteCode(uint64_t, uint64_t);

int64_t Scaleform_GFx_AS3_Instances_fl_GlobalObjectScript_InitializeOnDemand(int64_t *argument1,int64_t argument2)
{
  if ((argument2 != 0) && ((char)argument1[8] == '\0')) {
    ((Callback0V)(*(uint64_t *)(*argument1 + 0xa0)))();
    if (*(char *)(*(int64_t *)(argument1[5] + 0x80) + 0xa8) == '\0') {
      Scaleform_GFx_AS3_VM_ExecuteCode((uint64_t)(*(int64_t *)(argument1[5] + 0x80)), (uint64_t)(1));
    }
  }
  return argument2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectScript_InitializeOnDemand

// @f4 0x142195960
namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_Insert {
// src: PC_PDB_2019 0x142195960 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Id>
    struct AllocatorDH
    {
    };

    // src: PDB 1.10.155 (members)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, member)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataDH : public ArrayDataBase<T, Allocation, Sizing>
    {
        void PushBack(const T& val);

        void* pHeap;
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, PushBack, InsertAt)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayDataDH<T, Allocation, Sizing> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        void PushBack(const T& val) { Data.PushBack(val); }
        void InsertAt(unsigned __int64 index, const T& val);

        ArrayDataDH<T, Allocation, Sizing> Data;
    };

    template <class T, int Id, class Sizing>
    class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, Id>, Sizing> >
    {
    };

    // src: PDB 1.10.155 (SDBM_Hash, operator())
    template <class T>
    class FixedSizeHash
    {
    public:
        static unsigned __int64 SDBM_Hash(const void* data_in, unsigned __int64 size, unsigned __int64 seed = 5381)
        {
            // the bytes from last to first, each step hash * 65599 + byte
            const unsigned char* bytes = static_cast<const unsigned char*>(data_in);
            unsigned __int64 hash = seed;
            while (size > 0)
            {
                size--;
                hash = hash * 65599 + bytes[size];
            }
            return hash;
        }

        unsigned __int64 operator()(const T& data) const { return SDBM_Hash(&data, sizeof(T)); }
    };

    // src: PDB 1.10.155 (members, NodeRef with its members, constructors, GetHash and conversion, NodeHashF, NodeAltHashF,
    // constructors, the assignment from a NodeRef)
    template <class Key, class Item, class Hashing>
    struct HashNode
    {
        struct NodeRef
        {
            NodeRef(const Key& f, const Item& s) : pFirst(&f), pSecond(&s) {}
            NodeRef(const NodeRef& other) : pFirst(other.pFirst), pSecond(other.pSecond) {}

            unsigned __int64 GetHash() const { return Hashing()(*pFirst); }
            operator const Key&() const { return *pFirst; }

            const Key* pFirst;
            const Item* pSecond;
        };

        struct NodeHashF
        {
            template <class Arg>
            unsigned __int64 operator()(const Arg& data) const { return data.GetHash(); }
        };

        struct NodeAltHashF
        {
        };

        HashNode(const NodeRef& other) : First(*other.pFirst), Second(*other.pSecond) {}
        HashNode(const HashNode& other) : First(other.First), Second(other.Second) {}

        void operator=(const NodeRef& other)
        {
            First = *other.pFirst;
            Second = *other.pSecond;
        }

        template <class Arg>
        bool operator==(const Arg& other) const { return First == other; }

        Key First;
        Item Second;
    };

    // src: PDB 1.10.155 (members, constructors, IsEmpty, GetCachedHash, SetCachedHash)
    template <class Node, class Hashing>
    class HashsetCachedNodeEntry
    {
    public:
        HashsetCachedNodeEntry(const typename Node::NodeRef& key, __int64 next) : NextInChain(next), Value(key) {}
        HashsetCachedNodeEntry(const HashsetCachedNodeEntry& other)
            : NextInChain(other.NextInChain), HashValue(other.HashValue), Value(other.Value)
        {
        }

        bool IsEmpty() const { return NextInChain == -2; }
        unsigned __int64 GetCachedHash(unsigned __int64) const { return HashValue; }
        void SetCachedHash(unsigned __int64 hashValue) { HashValue = hashValue; }

        __int64 NextInChain;
        unsigned __int64 HashValue;
        Node Value;
    };

    // src: PDB 1.10.155 (member, TableType, IsEmpty, Set and its parameters, E, findIndexCore, add, CheckExpand)
    template <class T, class Hasher, class AltHasher, class Allocation, class EntryType>
    class HashSetBase
    {
    public:
        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        bool IsEmpty() const { return pTable == 0 || pTable->EntryCount == 0; }

        template <class Ref>
        void Set(void* pmemAddr, const Ref& key)
        {
            const unsigned __int64 hashValue = Hasher()(key);
            __int64 index = -1;

            if (pTable != 0)
            {
                index = findIndexCore(key, hashValue & pTable->SizeMask);
            }

            if (index >= 0)
            {
                // the key is there already: it takes the new value
                E(index).Value = key;
            }
            else
            {
                add(pmemAddr, key, hashValue);
            }
        }

        TableType* pTable;

    private:
        // the entries follow the table's header
        EntryType& E(unsigned __int64 index) { return reinterpret_cast<EntryType*>(pTable + 1)[index]; }
        const EntryType& E(unsigned __int64 index) const { return reinterpret_cast<const EntryType*>(pTable + 1)[index]; }

        template <class Arg>
        __int64 findIndexCore(const Arg& key, unsigned __int64 hashValue) const
        {
            unsigned __int64 index = hashValue;
            const EntryType* entry = &E(index);

            // an empty slot, or one taken by another chain, means the key is not there
            if (entry->IsEmpty() || entry->GetCachedHash(pTable->SizeMask) != index)
            {
                return -1;
            }

            for (;;)
            {
                if (entry->GetCachedHash(pTable->SizeMask) == hashValue && entry->Value == key)
                {
                    return index;
                }

                index = entry->NextInChain;
                if (index == (unsigned __int64)-1)
                {
                    break;
                }

                entry = &E(index);
            }
            return -1;
        }

        void CheckExpand(void* pmemAddr);

        template <class Ref>
        void add(void* pmemAddr, const Ref& key, unsigned __int64 hashValue)
        {
            CheckExpand(pmemAddr);
            hashValue &= pTable->SizeMask;

            pTable->EntryCount++;

            const __int64 index = hashValue;
            EntryType* home = &E(index);

            if (home->IsEmpty())
            {
                ::new (home) EntryType(key, -1);
            }
            else
            {
                // the next free slot after the natural one
                __int64 freeIndex = index;
                do
                {
                    freeIndex = (freeIndex + 1) & pTable->SizeMask;
                } while (!E(freeIndex).IsEmpty());

                EntryType* freeEntry = &E(freeIndex);

                if (home->GetCachedHash(pTable->SizeMask) == (unsigned __int64)index)
                {
                    // the slot heads this key's own chain: its entry moves to the free slot and the new one goes first
                    ::new (freeEntry) EntryType(*home);
                    home->Value = key;
                    home->NextInChain = freeIndex;
                }
                else
                {
                    // the slot holds an entry of another chain: that entry moves to the free slot, its chain relinked
                    __int64 chainIndex = home->GetCachedHash(pTable->SizeMask);
                    for (;;)
                    {
                        EntryType* link = &E(chainIndex);
                        if (link->NextInChain == index)
                        {
                            ::new (freeEntry) EntryType(*home);
                            link->NextInChain = freeIndex;
                            break;
                        }
                        chainIndex = link->NextInChain;
                    }

                    home->Value = key;
                    home->NextInChain = -1;
                }
            }

            home->SetCachedHash(hashValue);
        }
    };

    // src: PDB 1.10.155 (base, member, Set)
    template <class T, class Hasher, class AltHasher, int Id, class EntryType>
    class HashSetDH : public HashSetBase<T, Hasher, AltHasher, AllocatorDH<T, Id>, EntryType>
    {
    public:
        template <class Ref>
        void Set(const Ref& key)
        {
            HashSetBase<T, Hasher, AltHasher, AllocatorDH<T, Id>, EntryType>::Set(pHeap, key);
        }

        void* pHeap;
    };

    // src: PDB 1.10.155 (member, Set, IsEmpty)
    template <class Key, class Item, class Hashing, class Allocation, class Node, class EntryType, class Container>
    class Hash
    {
    public:
        void Set(const Key& key, const Item& value)
        {
            typename Node::NodeRef entry(key, value);
            mHash.Set(entry);
        }
        bool IsEmpty() const { return mHash.IsEmpty(); }

        Container mHash;
    };

    // src: PDB 1.10.155 (base)
    template <class Key, class Item, class Hashing, int Id>
    class HashDH
        : public Hash<Key, Item, Hashing, AllocatorDH<Key, Id>, HashNode<Key, Item, Hashing>,
                      HashsetCachedNodeEntry<HashNode<Key, Item, Hashing>, typename HashNode<Key, Item, Hashing>::NodeHashF>,
                      HashSetDH<HashNode<Key, Item, Hashing>, typename HashNode<Key, Item, Hashing>::NodeHashF,
                                typename HashNode<Key, Item, Hashing>::NodeAltHashF, Id,
                                HashsetCachedNodeEntry<HashNode<Key, Item, Hashing>, typename HashNode<Key, Item, Hashing>::NodeHashF> > >
    {
    };

    namespace GFx
    {
        namespace AS3
        {
            // src: PDB 1.10.155 (layout, copy constructor, Assign, assignment)
            class Value
            {
            public:
                Value(const Value& other);

                void Assign(const Value& other);
                Value& operator=(const Value& other)
                {
                    Assign(other);
                    return *this;
                }

                uint8_t unknown000[0x20];
            };

            namespace Impl
            {
                // src: PDB 1.10.155 (members, Insert, GetValueHLowInd, GetValueHHighInd, MoveHashRight)
                class SparseArray
                {
                public:
                    unsigned __int64 GetValueHLowInd() const { return ValueHLowInd; }
                    unsigned __int64 GetValueHHighInd() const { return ValueHHighInd; }

                    void Insert(unsigned __int64 pos, unsigned int argc, const Value* argv);

                    unsigned __int64 Length;
                    unsigned __int64 ValueHLowInd;
                    unsigned __int64 ValueHHighInd;
                    uint8_t unknown018[0x20];
                    ArrayDH<Value, 2, ArrayDefaultPolicy> ValueA;
                    HashDH<unsigned __int64, Value, FixedSizeHash<unsigned __int64>, 2> ValueH;

                private:
                    void MoveHashRight(unsigned __int64 first_ind, unsigned __int64 offset);
                };

                void SparseArray::Insert(unsigned __int64 pos, unsigned int argc, const Value* argv)
                {
                    if (pos < ValueA.GetSize())
                    {
                        // inside the dense part: insert there and shift the hash's indices
                        for (unsigned int i = 0; i < argc; ++i)
                        {
                            ValueA.InsertAt(pos + i, argv[i]);
                        }

                        if (GetValueHLowInd() > 0)
                        {
                            MoveHashRight(GetValueHLowInd(), argc);

                            ValueHLowInd += argc;
                            ValueHHighInd += argc;
                        }
                    }
                    else if (pos == ValueA.GetSize())
                    {
                        // right after the dense part: append
                        for (unsigned int i = 0; i < argc; ++i)
                        {
                            ValueA.PushBack(argv[i]);
                        }

                        if (!ValueH.IsEmpty())
                        {
                            MoveHashRight(GetValueHLowInd(), argc);

                            ValueHLowInd += argc;
                            ValueHHighInd += argc;
                        }
                    }
                    else
                    {
                        // beyond the dense part: the values go into the hash
                        if (pos < GetValueHLowInd())
                        {
                            MoveHashRight(GetValueHLowInd(), argc);

                            ValueHLowInd = pos;
                            ValueHHighInd += argc;
                        }
                        else if (pos <= GetValueHHighInd())
                        {
                            MoveHashRight(pos, argc);

                            ValueHHighInd += argc;
                        }
                        else
                        {
                            ValueHHighInd = pos + argc - 1;
                        }

                        for (unsigned int i = 0; i < argc; ++i)
                        {
                            ValueH.Set(pos + i, argv[i]);
                        }
                    }

                    Length += argc;
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_Insert

// @f4 0x142195ac0
namespace ns_Scaleform_ArrayBase_InsertAt_AS3_Obj_All {
struct Tag {};

struct Element
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;
    uint32_t unk24;
};

struct Object
{
    Element** data;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_All_19(Object* array, Object* other, uint64_t newCount);
void* memmove_2(void* dest, const void* src, size_t bytes);

void Scaleform_ArrayBase_InsertAt_AS3_Obj_All(Object* array, uint64_t index, Element** value, Tag)
{
    uint64_t count = array->count;
    uint64_t newCount = count + 1;

    Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_All_19(array, array, newCount);

    if (newCount > count)
    {
        uint64_t remaining = newCount - count;
        Element** slot = &array->data[count];
        while (remaining)
        {
            if (slot)
                *slot = 0;
            ++slot;
            --remaining;
        }
    }

    uint64_t newSize = array->count;
    if (index < newSize - 1)
    {
        memmove_2(&array->data[index + 1], &array->data[index],
                (newSize - index - 1) * sizeof(Element*));
    }

    Element** target = &array->data[index];
    if (target)
    {
        Element* element = *value;
        *target = element;
        if (element)
            element->refCount = (element->refCount + 1) & 0x8fbfffffu;
    }
}
}   // namespace ns_Scaleform_ArrayBase_InsertAt_AS3_Obj_All

// @f4 0x142195c80
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_InsertChildAfter {
// src: PC_PDB_2019 0x142195c80
namespace Scaleform { namespace GFx { namespace AS3 {

struct Value { uint64_t Flags; uint64_t Bonus; uint64_t value[2]; };

struct CheckResult {
    bool Result;
    CheckResult() : Result(false) {}
};

namespace Instances { namespace fl {

struct XML {
    int unk00[20];
    virtual CheckResult InsertChildAfter(const Value& child1, const Value& child2);
};

CheckResult XML::InsertChildAfter(const Value& child1, const Value& child2) {
    CheckResult r;
    return r;
}

} } } } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_InsertChildAfter

// @f4 0x142195c90
#pragma push_macro("S")
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_InsertChildAfter {
// src: PC_PDB_2019 0x142195c90
// Scaleform/GFx/AS3/Obj/AS3_Obj_All.cpp
namespace Scaleform { namespace GFx { namespace AS3 {

class CheckResult {
public:
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
    bool Result;
};

class Object;

class Value {
public:
    enum KindType { kUndefined = 0, kString = 10, kObject = 12, kClass = 13, kFunction = 14, kNamespace = 15 };
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsObjectStrict() const { const KindType k = GetKind(); return k >= kObject && k <= kNamespace; }
    bool IsNull() const { return (IsObjectStrict() || GetKind() == kString) && value.pObj == 0; }
    bool IsUndefined() const { return GetKind() == kUndefined; }
    bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }

    unsigned long Flags;
    void* Bonus;
    union VU { Object* pObj; void* p; } value;
    void* pExtra;
};

template <class T> class SPtr { public: T* pObject; T* GetPtr() const { return pObject; } };

namespace Instances { namespace fl {
class Namespace; class XMLAttr; class XML;

template <class T> struct ArrayLHStub { T* Data; unsigned __int64 Size; unsigned __int64 Policy; };

class XML {
public:
#define S(n) virtual void VirtualSlot##n();
    S(0) S(1) S(2) S(3) S(4) S(5) S(6) S(7) S(8) S(9) S(10) S(11) S(12) S(13) S(14) S(15) S(16) S(17) S(18) S(19)
    S(20) S(21) S(22) S(23) S(24) S(25) S(26) S(27) S(28) S(29) S(30) S(31) S(32) S(33) S(34) S(35) S(36) S(37) S(38)
#undef S
    virtual CheckResult InsertChildAt(unsigned __int64 pos, const Value& child);
    void* pUnknown08; void* pUnknown10; void* pUnknown18; void* pUnknown20;
    void* pUnknown28; void* pUnknown30; void* pUnknown38; void* pUnknown40; void* pUnknown48;
};

class XMLElement : public XML {
public:
    virtual CheckResult InsertChildAfter(const Value& child1, const Value& child2);
    XML* ToXML(const Value& v) const;
    bool FindChild(XML* ch, unsigned int& ind) const {
        const unsigned __int64 n = Children.Size;
        for (unsigned __int64 i = 0; i < n; ++i) {
            if (Children.Data[i].GetPtr() == ch) { ind = static_cast<unsigned int>(i); return true; }
        }
        return false;
    }
    SPtr<Namespace> Ns;
    ArrayLHStub<SPtr<Namespace> > Namespaces;
    ArrayLHStub<SPtr<XMLAttr> > Attrs;
    ArrayLHStub<SPtr<XML> > Children;
};

CheckResult XMLElement::InsertChildAfter(const Value& child1, const Value& child2)
{
    bool result = false;
    if (child1.IsNullOrUndefined()) {
        result = InsertChildAt(0, child2);
    } else if (XML* ch1 = ToXML(child1)) {
        unsigned int ind;
        if (FindChild(ch1, ind))
            result = InsertChildAt(ind + 1, child2);
    }
    return result;
}
}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_InsertChildAfter
#pragma pop_macro("S")

// @f4 0x142195d60
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_InsertChildAt {
// src: PC_PDB_2019 0x142195d60
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
    unsigned long Flags;
};

class CheckResult {
public:
    bool Result;
};

namespace Instances {
namespace fl {

class XML {
public:
    virtual CheckResult InsertChildAt(unsigned __int64 pos, Value const& child);
};

CheckResult XML::InsertChildAt(unsigned __int64 pos, Value const& child) {
    CheckResult r;
    r.Result = false;
    return r;
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_InsertChildAt

// @f4 0x142196310
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_InsertChildBefore {
struct ScaleformValue
{
    unsigned long m_flags;  // 0x00
    void* m_bonus;          // 0x08
    void* m_value;          // 0x10
};

struct ScaleformCheckResult
{
    ScaleformCheckResult() : m_bResult(false) {}
    ScaleformCheckResult(bool bResult) : m_bResult(bResult) {}
    ScaleformCheckResult(const ScaleformCheckResult& other) : m_bResult(other.m_bResult) {}

    bool m_bResult; // 0x00
};

class ScaleformXML
{
public:
    // src: PC_PDB_2019 0x142196310
    ScaleformCheckResult InsertChildBefore(const ScaleformValue& arChild1, const ScaleformValue& arChild2);
};

ScaleformCheckResult ScaleformXML::InsertChildBefore(const ScaleformValue& arChild1, const ScaleformValue& arChild2)
{
    return ScaleformCheckResult(false);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_InsertChildBefore

// @f4 0x142196320
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_InsertChildBefore {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class CheckResult {
public:
    bool Result;
    CheckResult(bool r = true) : Result(r) {}
    operator bool() const { return Result; }
};

class Value {
public:
    unsigned int Flags; // +0x00
    unsigned int pad04;
    void* VWeak; // +0x08
    void* VObj1; // +0x10
    void* VObj2; // +0x18

    bool IsNullOrUndefined() const {
        unsigned int k = Flags & 0x1F;
        return k == 0 || (((k >= 12 && k <= 15) || k == 10) && VObj1 == 0);
    }
};

namespace Instances {
namespace fl {

class XML;

class XMLElement {
public:
    virtual void v00() {}
    virtual void v08() {}
    virtual void v10() {}
    virtual void v18() {}
    virtual void v20() {}
    virtual void v28() {}
    virtual void v30() {}
    virtual void v38() {}
    virtual void v40() {}
    virtual void v48() {}
    virtual void v50() {}
    virtual void v58() {}
    virtual void v60() {}
    virtual void v68() {}
    virtual void v70() {}
    virtual void v78() {}
    virtual void v80() {}
    virtual void v88() {}
    virtual void v90() {}
    virtual void v98() {}
    virtual void va0() {}
    virtual void va8() {}
    virtual void vb0() {}
    virtual void vb8() {}
    virtual void vc0() {}
    virtual void vc8() {}
    virtual void vd0() {}
    virtual void vd8() {}
    virtual void ve0() {}
    virtual void ve8() {}
    virtual void vf0() {}
    virtual void vf8() {}
    virtual void v100() {}
    virtual void v108() {}
    virtual void v110() {}
    virtual void v118() {}
    virtual void v120() {}
    virtual void v128() {}
    virtual void v130() {}
    virtual CheckResult InsertChildAt(unsigned __int64 pos, const Value& value) { return CheckResult(false); } // +0x138

    char pad08[0x80];
    XML** ChildrenData; // +0x88
    unsigned __int64 ChildrenSize; // +0x90

    XML* ToXML(const Value& v) const;

    CheckResult InsertChildBefore(const Value& child1, const Value& child2);
};

CheckResult XMLElement::InsertChildBefore(const Value& child1, const Value& child2) {
    bool result = false;
    if (child1.IsNullOrUndefined()) {
        result = InsertChildAt(static_cast<unsigned int>(ChildrenSize), child2);
    } else {
        XML* x = ToXML(child1);
        if (x) {
            unsigned __int64 n = ChildrenSize;
            for (unsigned __int64 i = 0; i < n; ++i) {
                if (ChildrenData[i] == x) {
                    result = InsertChildAt(static_cast<unsigned int>(i), child2);
                    break;
                }
            }
        }
    }
    return CheckResult(result);
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_InsertChildBefore

// @f4 0x1421964f0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObject_IsGlobal {
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObject_IsGlobal()
{
    return true;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObject_IsGlobal

// @f4 0x142196500
namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectScript_IsInitialized {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {

class GlobalObject {
public:
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
};

class GlobalObjectScript : public GlobalObject {
public:
    bool Initialized;

    bool IsInitialized() const; // src: PC_PDB_2019 0x142196500
};

bool GlobalObjectScript::IsInitialized() const // src: PC_PDB_2019 0x142196500
{
    return Initialized;
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectScript_IsInitialized

// @f4 0x142196510
namespace ns_Scaleform_GFx_AS3_Abc_Instance_IsInterface {
struct UnkObject {
    uint8_t unk00[0x20];
    uint8_t flags;
};

uint32_t Scaleform_GFx_AS3_Abc_Instance_IsInterface(const UnkObject* obj)
{
    return (obj->flags >> 2) & 1;
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_Instance_IsInterface

// @f4 0x142196520
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_IsLeapYear {
// src: PC_PDB_2019 0x142196520

bool IsLeapYear(int aiYear)
{
    return aiYear % 4 == 0 && (aiYear % 100 != 0 || aiYear % 400 == 0);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_IsLeapYear

// @f4 0x142196580
namespace ns_Scaleform_GFx_AS3_Value_IsMethodInd_void {
struct Object;

struct Object
{
    int m0; // +0x0
};


bool Scaleform_GFx_AS3_Value_IsMethodInd(Object* apArg1)
{
    return ((apArg1->m0 & 0x1f) == 6);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_IsMethodInd_void

// @f4 0x142196590
namespace ns_Scaleform_ConstructorMov_IsMovable_AS3_Obj_All {
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorMov_IsMovable_AS3_Obj_All()
{
    return true;
}
}   // namespace ns_Scaleform_ConstructorMov_IsMovable_AS3_Obj_All

// @f4 0x1421965a0
namespace ns_Scaleform_ConstructorMov_IsMovable_AS3_Obj_All_2 {
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorMov_IsMovable_AS3_Obj_All_2()
{
    return true;
}
}   // namespace ns_Scaleform_ConstructorMov_IsMovable_AS3_Obj_All_2

// @f4 0x1421965b0
namespace ns_Scaleform_ConstructorMov_IsMovable_AS3_Obj_All_3 {
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorMov_IsMovable_AS3_Obj_All_3()
{
    return true;
}
}   // namespace ns_Scaleform_ConstructorMov_IsMovable_AS3_Obj_All_3

// @f4 0x1421965c0
namespace ns_Scaleform_ConstructorMov_IsMovable_AS3_Obj_All_4 {
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorMov_IsMovable_AS3_Obj_All_4()
{
    return true;
}
}   // namespace ns_Scaleform_ConstructorMov_IsMovable_AS3_Obj_All_4

// @f4 0x1421965d0
namespace ns_Scaleform_ConstructorPOD_Scaleform_GFx_AS3_XMLParser_Kind_IsMovable {
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorPOD_Scaleform_GFx_AS3_XMLParser_Kind_IsMovable()
{
    return true;
}
}   // namespace ns_Scaleform_ConstructorPOD_Scaleform_GFx_AS3_XMLParser_Kind_IsMovable

// @f4 0x1421965e0
namespace ns_Scaleform_GFx_AS3_IsNCNameChar {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class CheckResult {
public:
    CheckResult(bool result) : Result(result) {}
    ~CheckResult() {}
    operator bool() const { return Result; }

    bool Result;
};

CheckResult IsNameStartChar(int c);

// src: PC_PDB_2019 0x1421965e0
CheckResult IsNCNameChar(int c)
{
    bool part = IsNameStartChar(c) || static_cast<unsigned>(c - '-') <= 1 || static_cast<unsigned>(c - '0') <= 9;
    if (!part)
    {
        if (c == 0xB7)
            part = true;
        else if (static_cast<unsigned>(c - 0x300) <= 0x6F || static_cast<unsigned>(c - 0x203F) <= 1)
            part = true;
    }
    return CheckResult(part && c != ':');
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_IsNCNameChar

// @f4 0x142196660
namespace ns_Scaleform_GFx_AS3_IsNCNameStartChar {
bool* Scaleform_GFx_AS3_IsNameStartChar(int* state);

bool* Scaleform_GFx_AS3_IsNCNameStartChar(bool* result, int ch)
{
    int state = 0;
    bool* flag = Scaleform_GFx_AS3_IsNameStartChar(&state);
    if (*flag && ch != 0x3a)
        *result = true;
    else
        *result = false;
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_IsNCNameStartChar

// @f4 0x1421966d0
namespace ns_Scaleform_GFx_AS3_IsNameChar {
struct Object;
struct Object2;

struct Object
{
    unsigned char m0; // +0x0
};

struct Object2
{
    unsigned char m0; // +0x0
};

Object* Scaleform_GFx_AS3_IsNameStartChar(void*, int);

void* Scaleform_GFx_AS3_IsNameChar(Object2* apArg1, int apArg2)
{
    int tmp;
    if (((((Scaleform_GFx_AS3_IsNameStartChar(&tmp, apArg2))->m0 == 0 && ((unsigned int)(apArg2 - 0x2d)) > 1) && ((unsigned int)(apArg2 - 0x30)) > 9) && apArg2 != 0xb7) && ((unsigned int)(apArg2 - 0x300)) > 0x6f)
    {
        if (((unsigned int)(apArg2 - 0x203f)) <= 1)
        {
            apArg1->m0 = 1;
            return apArg1;
        }
        apArg1->m0 = 0;
        return apArg1;
    }
    apArg1->m0 = 1;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_IsNameChar

// @f4 0x142196740
namespace ns_Scaleform_GFx_AS3_IsNameStartChar {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev


namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    bool Result; // +0x0
};

// src: PC_PDB_2019 0x142196740
CheckResult IsNameStartChar(int c)
{
    if ((((((((((((((c != 0x3a && c != 0x5f) && ((unsigned int)(c - 0x41)) > 0x19) && ((unsigned int)(c - 0x61)) > 0x19) && ((unsigned int)(c - 0xc0)) > 0x16) && ((unsigned int)(c - 0xd8)) > 0x1e) && ((unsigned int)(c - 0xf8)) > 0x207) && ((unsigned int)(c - 0x370)) > 0xd) && ((unsigned int)(c - 0x37f)) > 0x1c80) && ((unsigned int)(c - 0x200c)) > 1) && ((unsigned int)(c - 0x2070)) > 0x11f) && ((unsigned int)(c - 0x2c00)) > 0x3ef) && ((unsigned int)(c - 0x3001)) > 0xa7fe) && ((unsigned int)(c - 0xf900)) > 0x4cf) && ((unsigned int)(c - 0xfdf0)) > 0x20d)
    {
        if (((unsigned int)(c - 0x10000)) <= 0xdffff)
        {
            return CheckResult(true);
        }
        return CheckResult(false);
    }
    return CheckResult(true);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_IsNameStartChar

// @f4 0x142196820
namespace ns_Scaleform_GFx_AS3_IsNamespaceObject {
struct Object;

struct Object
{
    int m0; // +0x0
};


bool Scaleform_GFx_AS3_IsNamespaceObject(Object* apArg1)
{
    return ((apArg1->m0 & 0x1f) == 0xb);
}
}   // namespace ns_Scaleform_GFx_AS3_IsNamespaceObject

// @f4 0x142196830
namespace ns_Scaleform_GFx_AS3_IsNsDeclPref {
bool Scaleform_GFx_AS3_IsNsDeclPref(uint64_t length, const char* data)
{
    if (length > 4)
    {
        if (data[0] == 'x' && data[1] == 'm' && data[2] == 'l' && data[3] == 'n' && data[4] == 's')
            return true;
    }
    return false;
}
}   // namespace ns_Scaleform_GFx_AS3_IsNsDeclPref

// @f4 0x142196860
namespace ns_Scaleform_GFx_AS3_Value_IsPOSITIVE_INFINITY {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    double unk10;
};

bool Scaleform_GFx_AS3_Value_IsPOSITIVE_INFINITY(UnkObject* obj)
{
    double value = obj->unk10;
    uint64_t bits;
    memcpy(&bits, &value, sizeof(bits));
    return bits == 0x7ff0000000000000ULL;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_IsPOSITIVE_INFINITY

// @f4 0x142196880
namespace ns_Scaleform_GFx_AS3_Abc_Instance_IsSealed {
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc {

class Instance
{
public:
    enum
    {
        CONSTANT_ClassSealed = 0x01
    };

    bool IsSealed() const;

    char          HasCodeBase[0x20];  // HasCode base
    unsigned char flags;
    long          name_ind;
    long          super_name_ind;
    long          protected_namespace_ind;
};

// src: PC_PDB_2019 0x142196880
// True when the class was declared sealed (no dynamic properties).
bool Instance::IsSealed() const
{
    return (flags & CONSTANT_ClassSealed) != 0;
}

} } } }
}   // namespace ns_Scaleform_GFx_AS3_Abc_Instance_IsSealed

// @f4 0x142196890
namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_IsSparse {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {

struct Array
{
    uint8_t unknown000[0x40];
    uint64_t SA;
    uint8_t unknown048[0x38];
    uint64_t unknown080;
};

}
}
}
}
}

bool Scaleform_GFx_AS3_Instances_fl_Array_IsSparse(const Scaleform::GFx::AS3::Instances::fl::Array* object)
{
    return object->SA > object->unknown080;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_IsSparse

// @f4 0x1421968a0
namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_IsSparse {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
};


bool Scaleform_GFx_AS3_Impl_SparseArray_IsSparse(Object* apArg1)
{
    return (apArg1->m0 > apArg1->m40);
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_IsSparse

// @f4 0x1421968b0
namespace ns_Scaleform_GFx_AS3_Value_IsThunk_void {
struct Object;

struct Object
{
    int m0; // +0x0
};


bool Scaleform_GFx_AS3_Value_IsThunk_void(Object* apArg1)
{
    return ((apArg1->m0 & 0x1f) == 5);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_IsThunk_void

// @f4 0x1421968c0
namespace ns_Scaleform_GFx_AS3_Instances_fl_Namespace_IsVMPublic {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    uint8_t pad0[0x1a8];
    void* m1a8; // +0x1a8
};


bool Scaleform_GFx_AS3_Instances_fl_Namespace_IsVMPublic(Object* apArg1)
{
    return ((void*)apArg1 == (void*)apArg1->m30->m1a8);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Namespace_IsVMPublic

// @f4 0x1421968d0
namespace ns_Scaleform_GFx_AS3_Value_IsVTableInd_void {
struct Object;

struct Object
{
    int m0; // +0x0
};


bool Scaleform_GFx_AS3_Value_IsVTableInd_void(Object* apArg1)
{
    return ((apArg1->m0 & 0x1f) == 7);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_IsVTableInd_void

// @f4 0x1421968e0
namespace ns_Scaleform_GFx_AS3_IsValidName {
namespace Scaleform
{
namespace GFx
{

class ASStringNode
{
public:
    const char* pData;
};

class ASConstString
{
public:
    ASStringNode* pNode;
    unsigned GetLength() const;
    char operator[](unsigned index) const
    {
        return pNode->pData[index];
    }
};

class ASString : public ASConstString
{
};

namespace AS3
{

class CheckResult
{
public:
    CheckResult(bool r) : Result(r)
    {
    }
    ~CheckResult()
    {
    }
    bool Result;
};

__declspec(noalias) CheckResult IsNameStartChar(int c);

// src: PC_PDB_2019 0x1421968e0
CheckResult IsValidName(const ASString& name)
{
    if (name.GetLength() == 0)
        return CheckResult(false);

    if (!IsNameStartChar(name[0]).Result)
        return CheckResult(false);

    const unsigned nameSize = name.GetLength();
    for (unsigned i = 1; i < nameSize; ++i)
    {
        char ch = name[i];
        if (IsNameStartChar(ch).Result)
            continue;
        if ((unsigned)(ch - '-') <= 1)
            continue;
        if ((unsigned)(ch - '0') <= 9)
            continue;
        if (ch == 0xB7)
            continue;
        if ((unsigned)(ch - 0x300) <= 0x6F)
            continue;
        if ((unsigned)(ch - 0x203F) <= 1)
            continue;
        return CheckResult(false);
    }
    return CheckResult(true);
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_IsValidName

// @f4 0x1421969c0
namespace ns_Scaleform_GFx_AS3_Instances_fl_IsWhiteSpaceString {
bool Scaleform_GFx_ASUtils_IsWhiteSpace(int character);

struct StringResult {
    char* data;
    uint8_t unk08[0x18];
    uint32_t length;
};

struct StringHolder {
    StringResult* string;
};

bool Scaleform_GFx_AS3_Instances_fl_IsWhiteSpaceString(StringHolder* holder)
{
    uint32_t index = 0;
    uint32_t length = holder->string->length;
    if (index < length) {
        do {
            char character = holder->string->data[index];
            if (!Scaleform_GFx_ASUtils_IsWhiteSpace((int)(signed char)character))
                return false;
            index++;
        } while (index < holder->string->length);
    }
    return true;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_IsWhiteSpaceString

// @f4 0x142196a20
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_LocalTime {
extern uint64_t Scaleform_GFx_AS3_Instances_fl_Date_GetLocalTZA(void);

double Scaleform_GFx_AS3_Instances_fl_Date_LocalTime(int64_t argument1)
{
  int value1;

  value1 = (int)Scaleform_GFx_AS3_Instances_fl_Date_GetLocalTZA();
  return (double)value1 + *(double *)(argument1 + 0x48);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_LocalTime

// @f4 0x142196a50
namespace ns_Scaleform_GFx_ASString_LocaleCompare_CaseCheck {
struct Source
{
    void* unk00;
};

int Scaleform_GFx_ASConstString_GetLength(Source* source);
void Scaleform_GFx_ASConstString_LocaleCompare_CaseCheck(void* self, void* arg, int value, uint8_t flag);

void Scaleform_GFx_ASString_LocaleCompare_CaseCheck(void* self, Source* source, uint8_t flag)
{
    void** innerPtr = *(void***)source;
    void* inner = *innerPtr;
    int value = Scaleform_GFx_ASConstString_GetLength(source);
    Scaleform_GFx_ASConstString_LocaleCompare_CaseCheck(self, inner, value, flag);
}
}   // namespace ns_Scaleform_GFx_ASString_LocaleCompare_CaseCheck

// @f4 0x142196aa0
namespace ns_Scaleform_GFx_LogBase_Scaleform_GFx_LogState_LogWarning {
namespace Scaleform {
class LogMessageId {
    unsigned int value;
public:
    LogMessageId(unsigned int id) : value(id) {}
    LogMessageId(const LogMessageId& other) : value(other.value) {}
};
class Log {
public:
    virtual ~Log();
    virtual void LogMessageVarg(LogMessageId id, const char* format, va_list args);
};
namespace GFx {
class State {
    uintptr_t stateData[2];
public:
    virtual ~State();
};
template<class T> class LogBase {
public:
    virtual ~LogBase();
    void LogWarning(const char* format, ...) const;
};
class LogState : public State, public LogBase<LogState> {
    Log* log;
public:
    Log* GetLog() const { return log; }
};
}}

Scaleform::Log* Scaleform_Log_GetGlobalLog();

// src: PC_PDB_2019 0x142196aa0
template<> void Scaleform::GFx::LogBase<Scaleform::GFx::LogState>::LogWarning(const char* format, ...) const
{
    va_list args;
    va_start(args, format);
    const LogState* state = static_cast<const LogState*>(this);
    Log* log = state->GetLog() ? state->GetLog() : Scaleform_Log_GetGlobalLog();
    log->LogMessageVarg(LogMessageId(0x21000), format, args);
    va_end(args);
}
}   // namespace ns_Scaleform_GFx_LogBase_Scaleform_GFx_LogState_LogWarning

// @f4 0x142196b00
namespace ns_Scaleform_GFx_AS3_LookupNamespace {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x30];
    void* m30;
    unsigned char m38;
    uint8_t pad39[0xf];
    unsigned char m48;
};

struct Object2
{
    void* m0;
    void* m8;
};

struct Object3
{
    Object4* m0;
};

struct Object4
{
    uint8_t pad0[0x38];
    void* m38;
    uint8_t pad40[0x8];
    unsigned char m48;
};

struct Object5
{
    Object6* m0;
};

struct Object6
{
    uint8_t pad0[0x38];
    void* m38;
    uint8_t pad40[0x8];
    unsigned char m48;
};

void Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(void*, void*);
void* Scaleform_GFx_AS3_VM_MakeNamespace(void*, void*, int, void*, void*);

void* Scaleform_GFx_AS3_LookupNamespace(Object3* apArg1, Object* apArg2, Object2* apArg3)
{
    void* result;
    uint64_t i;
    Object5* current;
    void* namespaceValue;

    result = Scaleform_GFx_AS3_VM_MakeNamespace(apArg2->m30, apArg1, 0, &apArg2->m38, &apArg2->m48);
    if (apArg3 != nullptr)
    {
        uint64_t count = (uint64_t)apArg3->m8;
        i = 0;
        if (count != 0)
        {
            namespaceValue = apArg1->m0->m38;
            current = (Object5*)apArg3->m0;
            do
            {
                Object6* item = current->m0;
                if (item->m38 == namespaceValue)
                {
                    Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(&apArg1->m0->m48, (uint8_t*)item + 0x48);
                    break;
                }
                ++i;
                current = (Object5*)((uint8_t*)current + 8);
            } while (i < count);
        }
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_LookupNamespace

// @f4 0x142196b90
namespace ns_Scaleform_GFx_AS3_Classes_Function_MakeCheckTypeInstance {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
    uint8_t pad88[0x50];
    void* md8; // +0xd8
};

struct Object3
{
    uint8_t pad0[0x30];
    Object4* m30; // +0x30
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual Object5* vf10(int, int, void*);
};

struct Object5
{
    void* m0; // +0x0
    uint8_t pad8[0x40];
    void* m48; // +0x48
    void* m50; // +0x50
};

struct Object6
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Instances_CheckTypeTF_vftable[];
void Scaleform_GFx_AS3_Instances_FunctionBase_ctor(Object5*, void*);

void* Scaleform_GFx_AS3_Classes_Function_MakeCheckTypeInstance(Object* apArg1, Object6* apArg2, void* apArg3, void* apArg4)
{
    void* value = apArg1->m28->md8;
    Object5* result = (Object5*)(apArg1->m28->m80->m30->vf10(0 + 0x58, 0, apArg4));
    if (result != 0)
    {
        Scaleform_GFx_AS3_Instances_FunctionBase_ctor(result, value);
        result->m48 = apArg4;
        result->m0 = Scaleform_GFx_AS3_Instances_CheckTypeTF_vftable;
        result->m50 = apArg3;
        apArg2->m0 = result;
    }
    else
    {
        apArg2->m0 = 0;
    }
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_Function_MakeCheckTypeInstance

// @f4 0x142196d30
namespace ns_Scaleform_GFx_AS3_ClassTraits_Function_MakeClassTraits {
extern void* Scaleform_GFx_AS3_fl_FunctionCI;

void* Scaleform_GFx_AS3_ClassTraits_Function_ctor(void* object, void* key, void* typeInfo);

struct AllocatorHolder
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* allocator;
};

struct AllocatorVtable
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* (*unk50)(void* self, uint32_t size, uint32_t flags);
};

struct AllocatorObject
{
    AllocatorVtable* vtable;
};

void** Scaleform_GFx_AS3_ClassTraits_Function_MakeClassTraits(void** slot, AllocatorHolder* holder)
{
    AllocatorObject* allocator = (AllocatorObject*)holder->allocator;
    void* object = allocator->vtable->unk50(allocator, 0xf0, 0);

    if (object)
        *slot = Scaleform_GFx_AS3_ClassTraits_Function_ctor(object, holder, &Scaleform_GFx_AS3_fl_FunctionCI);
    else
        *slot = 0;

    return slot;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_Function_MakeClassTraits

// @f4 0x142196da0
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_DateHolder_MakeDate {
namespace Scaleform { namespace GFx {
namespace NumberUtil {
    double POSITIVE_INFINITY();
    inline bool IsNonFinite(double value) {
        const uint64_t exponent = 0x7ff0000000000000ULL;
        return (*reinterpret_cast<const uint64_t*>(&value) & exponent) == exponent;
    }
}
namespace AS3 { namespace Instances { namespace fl {
class Date {
public:
    static double MakeDay(double, double, double);
    struct DateHolder {
        double Entries[3];
        double TimeInDay, TZA;
        double MakeDate() const;
    };
};
// src: PC_PDB_2019 0x142196da0
 double Date::DateHolder::MakeDate() const
{
    double value = MakeDay(Entries[0], Entries[1], Entries[2]) * 86400000.0 + TimeInDay - TZA;
    if (NumberUtil::IsNonFinite(value) || fabs(value) > 8.64e15)
        return NumberUtil::POSITIVE_INFINITY();
    return value > 0.0 ? floor(value) : ceil(value);
}
}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_DateHolder_MakeDate

// @f4 0x142196e30
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_Parser_MakeDate {
namespace Scaleform {
namespace GFx {

namespace NumberUtil {
double POSITIVE_INFINITY();
}

namespace AS3 {
namespace Instances {
namespace fl {

class Date {
public:
    static double MakeTime(double hour, double minute, double second, double milli);
    static double MakeDay(double year, double month, double day);

    class Parser {
    public:
        bool Valid;
        bool HasYear;
        bool HasMonth;
        bool HasDay;
        bool HasTime;
        bool HasTZA;
        int Month;
        int Day;
        int Year;
        int DayOfWeek;
        int TZA;
        int Hour;
        int Minute;
        int Sec;

        double MakeDate(int localTZA) const;
    };
};

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x142196e30
double Scaleform::GFx::AS3::Instances::fl::Date::Parser::MakeDate(int localTZA) const
{
    if (!Valid)
        return Scaleform::GFx::NumberUtil::POSITIVE_INFINITY();

    int tza = localTZA;
    if (HasTZA)
        tza = TZA;

    double time = MakeTime((double)Hour, (double)Minute, (double)Sec, 0.0);
    double day = MakeDay((double)Year, (double)Month, (double)Day);
    double t = day * 86400000.0 + time - (double)tza;

    uint64_t bits;
    memcpy(&bits, &t, sizeof(bits));
    if ((bits & 0x7ff0000000000000ULL) == 0x7ff0000000000000ULL || fabs(t) > 8.64e15)
        return Scaleform::GFx::NumberUtil::POSITIVE_INFINITY();

    if (t > 0)
        return floor(t);
    return ceil(t);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_Parser_MakeDate

// @f4 0x142196f50
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_TimeHolder_MakeDate {
struct TimeData
{
    double unk00;
    double unk08;
    double unk10;
    double unk18;
    double unk20;
    double unk28;
};

extern "C" double real_4194997000000000;
extern "C" double real_433eb208c2dc0000;

extern "C" double Scaleform_GFx_AS3_Instances_fl_Date_MakeTime(double a, double b, double c, double d);
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" double fabs(double value);
extern "C" double floor(double value);
extern "C" double ceil(double value);

double Scaleform_GFx_AS3_Instances_fl_Date_TimeHolder_MakeDate(TimeData* data)
{
    double base = Scaleform_GFx_AS3_Instances_fl_Date_MakeTime(data->unk00, data->unk08, data->unk10, data->unk18);

    __m128d field = _mm_load_sd(&data->unk20);
    __m128d product = _mm_mul_sd(field, _mm_load_sd(&real_4194997000000000));
    double scaled = _mm_cvtsd_f64(product) + base - data->unk28;

    union { double d; uint64_t u; } bits;
    bits.d = scaled;
    if ((bits.u & 0x7ff0000000000000ULL) == 0x7ff0000000000000ULL || fabs(scaled) > real_433eb208c2dc0000)
        return Scaleform_GFx_NumberUtil_NaN();

    return scaled > 0.0 ? floor(scaled) : ceil(scaled);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_TimeHolder_MakeDate

// @f4 0x142196ff0
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_MakeDay {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142196ff0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef long                SInt32;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
};
}
namespace Scaleform {
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template <typename T>
class Pickable
{
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx {
class   ASStringManager;
struct ASStringNode
{
};
struct ASStringNodeHolder
{
};
class ASConstString : protected ASStringNodeHolder
{
};
class ASString : public ASConstString
{
};
}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class VM;
namespace ClassTraits
{
    class Traits;
}
struct ThunkInfo;
namespace Abc
{
    typedef SInt32 SInd;
    class MbiInd
    {
    };
}
}}}
namespace Scaleform {
namespace GFx {
    typedef Scaleform::Double Double;
}}
namespace Scaleform { namespace GFx {
namespace NumberUtil {
    GFx::Double __cdecl Scaleform_GFx_NumberUtil_NaN();
    inline bool __stdcall IsNaNOrInfinity(Double v)
    {
        typedef char assertion_failed___FILE___113[2*!!(sizeof(double) == sizeof(UInt64))-1] ;;
        union
        {
            UInt64  I;
            double  D;
        } u;
        u.D = v;
        return ((u.I & 0x7FF0000000000000) == 0x7FF0000000000000);
    }
}
}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Traits;
class WeakProxy;
namespace Instances
{
    class Function;
    class ThunkFunction;
}
namespace Instances {
    namespace fl
    {
        class Namespace;
    }
}
namespace InstanceTraits
{
    class Traits;
}
class Value
{
private:
    union V1U
    {
        bool VBool;
        SInt32 VInt;
        UInt32 VUInt;
        ASStringNode* VStr;
        Object* VObj;
        Class* VClass;
        Instances::Function* VFunct;
        const ThunkInfo* VThunk;
        Instances::ThunkFunction* VThunkFunct;
        Instances::fl::Namespace* VNs;
        InstanceTraits::Traits* ITr;
        ClassTraits::Traits* CTr;
    };
};
template <int Stat> class RefCountCollector;
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
};
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class SlotInfo
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object : public GASRefCountBase
{
};
class Class : public Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Slots
{
};
class Traits : public GASRefCountBase, public Slots
{
};
namespace ClassTraits
{
    class Traits : public AS3::Traits
    {
    };
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
    };
    class CTraits : public Traits
    {
    };
}
class Instance : public AS3::Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Object : public Instance
    {
    };
}}
namespace InstanceTraits { namespace fl
{
    class Object : public CTraits
    {
    };
}}
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Date : public Instances::fl::Object
    {
    public:
        static const int   Scaleform_GFx_AS3_Instances_fl_Date_Months[2][12];
        static bool     IsLeapYear(int year);
        static Double   DayFromYear(Double year);
        static Double   MakeDay(Double year, Double month, Double date);
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
// @f4-second-body 0x142196520
    bool Date::IsLeapYear(int y)
    {
        return (0 == (y % 4)) && ((y % 100) || (0 == (y % 400)));
    }
// @f4-second-body 0x142184620
    Double Date::DayFromYear(Double year)
    {
        return 365 * (year - 1970) +
               floor((year - 1969)/4) -
               floor((year - 1901)/100) +
               floor((year - 1601)/400);
    }
    Double Date::MakeDay(Double year, Double month, Double date)
    {
        if (NumberUtil::IsNaNOrInfinity(year + month + date))
            return NumberUtil::Scaleform_GFx_NumberUtil_NaN();
        year  = (Double)(int)year;
        month = (Double)(int)month;
        date  = (Double)(int)date;
        year += floor(month / 12);
        month = fmod(month, 12);
        if (month < 0)
            month += 12;
        Double daysInYear  = floor(DayFromYear(year));
        int    leapYear    = IsLeapYear((int)year) ? 1 : 0;
        int    monthIndex = (int)month;
        int    daysinMonth = (monthIndex == 0) ? 0 : Scaleform_GFx_AS3_Instances_fl_Date_Months[leapYear][monthIndex-1];
        return daysInYear + daysinMonth + date - 1;
    }
}}
}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_MakeDay

// @f4 0x1421971e0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Date_MakeInstance {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    int m40; // +0x40
    unsigned char m44; // +0x44
    uint8_t pad45[3];
    void* m48; // +0x48
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_Date_vftable[];
void Scaleform_GFx_AS3_Instance_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(Object2*, void*) throw();
Object2* Scaleform_GFx_AS3_Traits_Alloc(void*, void*) throw();
void* Scaleform_GFx_AS3_InstanceTraits_fl_Date_MakeInstance(Object* apArg1, void* apArg2)
{
    Object2* __restrict result;
    result = Scaleform_GFx_AS3_Traits_Alloc(apArg2, apArg2);
    if (0 != result)
    {
        Scaleform_GFx_AS3_Instance_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(result, apArg2);
        apArg1->m0 = result;
        result->m0 = Scaleform_GFx_AS3_Instances_fl_Date_vftable;
        result->m40 = 0;
        result->m44 = 0;
        result->m48 = 0;
        return apArg1;
    }
    apArg1->m0 = result;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Date_MakeInstance

// @f4 0x142197260
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Domain_MakeInstance {
// src: PC_PDB_2019 0x142197260 (declaration types; members are read and written at byte offsets)

struct VM142197260;
struct Domain { uint8_t pad00[0x20]; uint32_t RefCount; void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffffu; } };
struct Traits {
    uint8_t pad00[0x80];
    VM142197260* pVM;
    VM142197260& GetVM() const { return *pVM; }
};
extern const void* const Scaleform_GFx_AS3_Instances_fl_Domain_vftable[];
Domain* Scaleform_GFx_AS3_VM_GetFrameAppDomain(VM142197260&) throw();
uint8_t* Scaleform_GFx_AS3_Traits_Alloc(uint8_t*);
void Scaleform_GFx_AS3_Instance_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(void*, uint8_t*) throw();
void Scaleform_String_ctor_void(void*) throw();

struct Base {
    const void* vt;
    uint8_t pad08[0x20];
    Traits* pTraits;
    uint8_t pad30[0x10];
    Base(uint8_t* t) { Scaleform_GFx_AS3_Instance_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(this, t); }
    Traits& GetTraits() const { return *pTraits; }
    VM142197260& GetVM() const { return GetTraits().GetVM(); }
};
struct Obj : Base {
    Domain* VMDomain;
    uint8_t m48[8];
    uint64_t m50;
    uint64_t m58;
    uint64_t m60;
    Obj(uint8_t* t) : Base(t) {
        vt = Scaleform_GFx_AS3_Instances_fl_Domain_vftable;
        VMDomain = Scaleform_GFx_AS3_VM_GetFrameAppDomain(GetVM());
        if (VMDomain) VMDomain->AddRef();
        Scaleform_String_ctor_void(m48);
        m50 = 0;
        m58 = 0;
        m60 = 0;
    }
};

struct Pickable {
    Obj* pV;
    explicit Pickable(Obj* p) : pV(p) {}
};

Pickable Scaleform_GFx_AS3_InstanceTraits_fl_Domain_MakeInstance(uint8_t* a1)
{
    return Pickable(new (Scaleform_GFx_AS3_Traits_Alloc(a1)) Obj(a1));
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Domain_MakeInstance

// @f4 0x142197310
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Error_MakeInstance {
void *Scaleform_GFx_AS3_Traits_Alloc(void *key);
void *Scaleform_GFx_AS3_Instances_fl_Error_ctor(void *parent, void *key);

void **Scaleform_GFx_AS3_InstanceTraits_fl_Error_MakeInstance(void **slot, void *key)
{
    void *parent = Scaleform_GFx_AS3_Traits_Alloc(key);
    if (parent)
        *slot = Scaleform_GFx_AS3_Instances_fl_Error_ctor(parent, key);
    else
        *slot = 0;
    return slot;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Error_MakeInstance

// @f4 0x142197360
namespace ns_Scaleform_GFx_AS3_Classes_Function_MakeInstance {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void* Scaleform_GFx_AS3_Traits_Alloc(void*);
void* Scaleform_GFx_AS3_VMAbcFile_GetFunctionInstanceTraits(void*, void*, int, int);
void* Scaleform_GFx_AS3_Instances_Function_ctor(void*, void*, void*);

void* Scaleform_GFx_AS3_Classes_Function_MakeInstance(void* apArg1, Object* apArg2, void* apArg3, int apArg4, void* apArg5, void* apArg6)
{
    void* result = Scaleform_GFx_AS3_VMAbcFile_GetFunctionInstanceTraits(apArg3, apArg6, apArg4, apArg4);
    void* result2 = Scaleform_GFx_AS3_Traits_Alloc(result);
    if (result2 != 0)
    {
        void* result3 = Scaleform_GFx_AS3_Instances_Function_ctor(result2, result, apArg5);
        apArg2->m0 = result3;
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_Function_MakeInstance

// @f4 0x1421973d0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_Function_MakeInstance {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void* Scaleform_GFx_AS3_Traits_Alloc(void*, void*, void*);
void* Scaleform_GFx_AS3_Instances_FunctionBase_ctor(void*, void*);

void* Scaleform_GFx_AS3_InstanceTraits_Function_MakeInstance(void* apArg1, Object* apArg2, void* apArg3)
{
    void* result = Scaleform_GFx_AS3_Traits_Alloc(apArg3, apArg2, apArg3);
    if (result != 0)
    {
        void* result2 = Scaleform_GFx_AS3_Instances_FunctionBase_ctor(result, apArg1);
        apArg2->m0 = result2;
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_Function_MakeInstance

// @f4 0x142197420
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObjectScript_MakeInstance {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    unsigned char m40; // +0x40
};

struct Object2
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_GlobalObjectScript_vftable[];
void Scaleform_GFx_AS3_Instance_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(Object*, void*);
Object* Scaleform_GFx_AS3_Traits_Alloc(void*, void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObjectScript_MakeInstance(void* apArg1, Object2* apArg2)
{
    Object* result = Scaleform_GFx_AS3_Traits_Alloc(apArg1, apArg2);
    if (result != 0)
    {
        Scaleform_GFx_AS3_Instance_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(result, apArg1);
        result->m40 = 0;
        result->m0 = Scaleform_GFx_AS3_Instances_fl_GlobalObjectScript_vftable;
        apArg2->m0 = result;
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObjectScript_MakeInstance

// @f4 0x142197490
namespace ns_Scaleform_GFx_AS3_InstanceTraits_Interface_MakeInstance {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_Object_vftable[];
void Scaleform_GFx_AS3_Instance_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(Object2*, void*);
Object2* Scaleform_GFx_AS3_Traits_Alloc(void*, void*, void*);

void* Scaleform_GFx_AS3_InstanceTraits_Interface_MakeInstance(void* apArg1, Object* apArg2, void* apArg3)
{
    Object2* result = Scaleform_GFx_AS3_Traits_Alloc(apArg3, apArg2, apArg3);
    if (result != 0)
    {
        Scaleform_GFx_AS3_Instance_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(result, apArg3);
        apArg2->m0 = result;
        result->m0 = Scaleform_GFx_AS3_Instances_fl_Object_vftable;
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_Interface_MakeInstance

// @f4 0x142197500
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_QName_MakeInstance_AS3_Obj_All {
// src: PC_PDB_2019 0x142197500 (declaration types; members are read and written at byte offsets)

extern uint8_t Scaleform_GFx_AS3_Instances_fl_QName_vftable[];
uint8_t* Scaleform_GFx_AS3_Traits_Alloc(uint8_t*);
void Scaleform_GFx_AS3_Instance_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(uint8_t*, uint8_t*);

uint8_t* Scaleform_GFx_AS3_InstanceTraits_fl_QName_MakeInstance_AS3_Obj_All(uint8_t* self, uint8_t* a1, uint8_t* a2, uint8_t* a3, uint8_t* a4)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint8_t* r0;
    uint64_t t1;
    uint32_t t2;
    r0 = Scaleform_GFx_AS3_Traits_Alloc(a2);
    if (((uint64_t)r0 != (uint64_t)0)) {
        Scaleform_GFx_AS3_Instance_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(r0, a2);
        *(uint64_t*)(r0) = (uint64_t)Scaleform_GFx_AS3_Instances_fl_QName_vftable;
        t1 = *(uint64_t*)(a3);
        *(uint64_t*)(r0 + 0x40) = t1;
        *(uint32_t*)((uint8_t*)(uint8_t*)t1 + 0x18) = (*(uint32_t*)((uint8_t*)(uint8_t*)t1 + 0x18) + 1);
        *(uint64_t*)(r0 + 0x48) = (uint64_t)a4;
        if (((uint64_t)a4 != (uint64_t)0)) {
            t2 = *(uint32_t*)((uint8_t*)(uint8_t*)a4 + 0x20);
            *(uint32_t*)((uint8_t*)(uint8_t*)a4 + 0x20) = ((t2 + 1) & 0x8fbfffffu);
            v0 = (uint8_t*)((t2 + 1) & 0x8fbfffffu);
        } else {
            v0 = Scaleform_GFx_AS3_Instances_fl_QName_vftable;
        }
        *(uint64_t*)(a1) = (uint64_t)r0;
        v1 = r0;
        v2 = v0;
    } else {
        *(uint64_t*)(a1) = (uint64_t)0;
        v1 = 0;
        v2 = 0;
    }
    return a1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_QName_MakeInstance_AS3_Obj_All

// @f4 0x142197590
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_QName_MakeInstance_Scaleform_GFx_AS3_InstanceTraits_fl_QName {
void *Scaleform_GFx_AS3_Traits_Alloc(void *key);
void *Scaleform_GFx_AS3_Instances_fl_QName_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(void *parent, void *key);

void **Scaleform_GFx_AS3_InstanceTraits_fl_QName_MakeInstance_Scaleform_GFx_AS3_InstanceTraits_fl_QName(void **slot, void *key)
{
    void *parent = Scaleform_GFx_AS3_Traits_Alloc(key);
    if (parent)
        *slot = Scaleform_GFx_AS3_Instances_fl_QName_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(parent, key);
    else
        *slot = 0;
    return slot;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_QName_MakeInstance_Scaleform_GFx_AS3_InstanceTraits_fl_QName

// @f4 0x1421975e0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_RegExp_MakeInstance {
extern "C" const void* const Scaleform_GFx_AS3_Instances_fl_RegExp_vftable[];
extern "C" void Scaleform_String_ctor_void(void* self);

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}

private:
    T* pV;
};

class String
{
public:
    __declspec(nothrow) String();

private:
    void* pNode;
};

namespace GFx
{
namespace AS3
{
class Traits
{
public:
    void* Alloc() const;
};

namespace InstanceTraits { class Traits; }

class Instance
{
public:
    __declspec(nothrow) Instance(InstanceTraits::Traits& traits);
    const void* const* vtable;

private:
    char instanceState[0x38];
};

namespace Instances { namespace fl { class RegExp; } }

namespace InstanceTraits
{
class Traits : public AS3::Traits {};
namespace fl
{
class Object : public Traits {};
class RegExp : public Object
{
public:
    static Pickable<Instances::fl::RegExp> MakeInstance(RegExp& t);
};
}
}

namespace Instances
{
namespace fl
{
class RegExp : public Instance
{
public:
    __forceinline explicit RegExp(InstanceTraits::Traits& traits) : Instance(traits)
    {
        field40 = 0;
        field48 = -1;
        const void* const** vt = (const void* const**)this;
        *vt = Scaleform_GFx_AS3_Instances_fl_RegExp_vftable;
        field4c = 0;
        Scaleform_String_ctor_void(strBuf);
        field58 = 0;
        field5c = 0;
        field60 = 0x800;
        field64 = 0;
    }

private:
    __int64 field40;
    int field48;
    int field4c;
    char strBuf[8];
    char field58;
    char pad59[3];
    int field5c;
    int field60;
    char field64;
};
}
}

namespace InstanceTraits
{
namespace fl
{
// src: PC_PDB_2019 0x1421975e0
Pickable<Instances::fl::RegExp> RegExp::MakeInstance(RegExp& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl::RegExp>(
        storage ? new (storage) Instances::fl::RegExp(t) : 0);
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_RegExp_MakeInstance

// @f4 0x142197680
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_XML_MakeInstance_AS3_Obj_All {
extern "C" const void* const Scaleform_GFx_AS3_Instances_fl_XML_vftable[];

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}

private:
    T* pV;
};

namespace GFx
{
struct ASStringNode
{
    char nodeState[0x18];
    unsigned long RefCount;
};

struct ASString
{
    ASStringNode* pNode;

    ASString& operator=(const ASString& other)
    {
        pNode = other.pNode;
        ++pNode->RefCount;
        return *this;
    }
};

class MemoryHeap
{
public:
    virtual void slot08() {}
    virtual void slot10() {}
    virtual void slot18() {}
    virtual void slot20() {}
    virtual void slot28() {}
    virtual void slot30() {}
    virtual void slot38() {}
    virtual void slot40() {}
    virtual void slot48() {}
    virtual void slot50() {}
    virtual void* Alloc(unsigned int size, unsigned int flags) { return 0; }
};

struct VM
{
    char vmState[0x30];
    MemoryHeap* pHeap;
};

namespace AS3
{
class Traits
{
public:
    char traitsState[0x80];
    VM* pVM;
};

namespace InstanceTraits
{
class Traits : public AS3::Traits {};
namespace fl
{
class Object : public Traits {};
}
}

class Instance
{
public:
    __declspec(nothrow) explicit Instance(InstanceTraits::Traits& traits);

    const void* const* vtable;
    char instanceState[0x20];
    AS3::Traits* pTraits;
    char instanceTail[0x10];
};

namespace Instances
{
namespace fl
{
class Object : public AS3::Instance
{
public:
    __forceinline explicit Object(InstanceTraits::Traits& traits) : AS3::Instance(traits) {}
};

template <class T>
class SPtr
{
public:
    SPtr& operator=(T* value)
    {
        p = value;
        if (p)
        {
            unsigned int* counter = reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(p) + 0x20);
            unsigned int next = *counter + 1;
            *counter = next & 0x8fbfffff;
        }
        return *this;
    }

private:
    T* p;
};

class XML : public Object
{
public:
    __forceinline explicit XML(InstanceTraits::Traits& traits) : Object(traits)
    {
        ((const void**)this)[0] = Scaleform_GFx_AS3_Instances_fl_XML_vftable;
    }

    ASString Text;
    SPtr<XML> Parent;
};
}
}

namespace InstanceTraits
{
namespace fl
{
class XML : public Object
{
public:
    Pickable<Instances::fl::XML> MakeInstance(InstanceTraits::Traits& t, const ASString& n, Instances::fl::XML* p);
};

// src: PC_PDB_2019 0x142197680
Pickable<Instances::fl::XML> XML::MakeInstance(InstanceTraits::Traits& t, const ASString& n, Instances::fl::XML* p)
{
    void* storage = this->pVM->pHeap->Alloc(0x50, 0);
    if (storage)
    {
        Instances::fl::XML* obj = new (storage) Instances::fl::XML(t);
        obj->Text = n;
        obj->Parent = p;
        return Pickable<Instances::fl::XML>(obj);
    }
    return Pickable<Instances::fl::XML>(0);
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_XML_MakeInstance_AS3_Obj_All

// @f4 0x142197720
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_MakeInstance {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
};

void Scaleform_GFx_AS3_InstanceTraits_fl_XML_MakeInstance_Scaleform_GFx_AS3_InstanceTraits_fl_XML(void*, void*);

void* Scaleform_GFx_AS3_Instances_fl_XML_MakeInstance(Object* apArg1, void* apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_XML_MakeInstance_Scaleform_GFx_AS3_InstanceTraits_fl_XML(apArg2, apArg1->m28);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_MakeInstance

// @f4 0x142197740
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_XMLList_MakeInstance_AS3_Obj_All {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0;
    uint8_t pad8[0x38];
    void* m40;
    void* m48;
    void* m50;
    void* m58;
    void* m60;
    void* m68;
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    uint8_t pad0[0x48];
    Object5* m48;
    unsigned char m50;
};

struct Object4
{
    Object6* m0;
};

struct Object5
{
    uint8_t pad0[0x18];
    int m18;
};

struct Object6
{
    uint8_t pad0[0x18];
    int m18;
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_XMLList_vftable[];
void Scaleform_GFx_AS3_Instance_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(Object*, void*);
Object* Scaleform_GFx_AS3_Traits_Alloc(void*, void*, void*);
void* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace_SetPtr_AS3_All_2(void*, void*);
void* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Object_SetPtr(void*, void*);
void Scaleform_GFx_ASStringNode_ReleaseNode(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_XMLList_MakeInstance_AS3_Obj_All(void* apThis, Object2* t, void* target_obj, void* target_prop, Object4* target_ns, void* apArg6)
{
    Object* result = (Object*)(Scaleform_GFx_AS3_Traits_Alloc(target_obj, t, target_obj));
    if (result != 0)
    {
        Scaleform_GFx_AS3_Instance_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(result, target_obj);
        result->m0 = Scaleform_GFx_AS3_Instances_fl_XMLList_vftable;
        result->m40 = 0;
        result->m48 = 0;
        result->m50 = 0;
        result->m58 = 0;
        result->m60 = 0;
        result->m68 = 0;
    }
    else
    {
        result = 0;
    }
    t->m0 = (Object3*)result;
    Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Object_SetPtr(&result->m40, target_prop);
    Object3* value10 = t->m0;
    Object6* value9 = target_ns->m0;
    if (value10->m48 != 0)
    {
        void* value7 = value10->m48;
        if (--value10->m48->m18 == 0)
        {
            Scaleform_GFx_ASStringNode_ReleaseNode(value7);
        }
    }
    value10->m48 = (Object5*)value9;
    if (value9 != 0)
    {
        ++value9->m18;
    }
    Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace_SetPtr_AS3_All_2(&t->m0->m50, apArg6);
    return t;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_XMLList_MakeInstance_AS3_Obj_All

// @f4 0x142197810
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_MakeInstance_AS3_Obj_All {
extern void Scaleform_GFx_AS3_InstanceTraits_fl_XMLList_MakeInstance_AS3_Obj_All(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t Scaleform_GFx_AS3_Instances_fl_XMLList_MakeInstance_AS3_Obj_All(int64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4, uint64_t argument5)
{
  Scaleform_GFx_AS3_InstanceTraits_fl_XMLList_MakeInstance_AS3_Obj_All((uint64_t)(*(uint64_t *)(argument1 + 0x28)), (uint64_t)(argument2), (uint64_t)(*(uint64_t *)(argument1 + 0x28)), (uint64_t)(argument3), (uint64_t)(argument4), (uint64_t)(argument5));
  return argument2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_MakeInstance_AS3_Obj_All

// @f4 0x142197aa0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_MakeInstance_void {
extern void Scaleform_GFx_AS3_InstanceTraits_fl_XMLList_MakeInstance_Scaleform_GFx_AS3_InstanceTraits_fl_XMLList(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_InstanceTraits_fl_XMLList_MakeInstance_AS3_Obj_All(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
extern void Scaleform_GFx_ASStringNode_ReleaseNode(uint64_t);

uint64_t Scaleform_GFx_AS3_Instances_fl_XMLList_MakeInstance_void(int64_t argument1,uint64_t argument2)
{
  int *value1;
  uint64_t value2;
  int64_t value3;
  int64_t value4;
  int64_t home8;

  value2 = *(uint64_t *)(argument1 + 0x28);
  value3 = *(int64_t *)(argument1 + 0x50);
  if (((value3 == 0) || (*(int64_t *)(argument1 + 0x40) == 0)) ||
     (value4 = *(int64_t *)(argument1 + 0x48), value4 == 0)) {
    Scaleform_GFx_AS3_InstanceTraits_fl_XMLList_MakeInstance_Scaleform_GFx_AS3_InstanceTraits_fl_XMLList((uint64_t)(argument2), (uint64_t)(value2));
  }
  else {
    *(int *)(value4 + 0x18) = *(int *)(value4 + 0x18) + 1;
    home8 = value4;
    Scaleform_GFx_AS3_InstanceTraits_fl_XMLList_MakeInstance_AS3_Obj_All((uint64_t)(value2), (uint64_t)(argument2), (uint64_t)(value2), (uint64_t)(*(uint64_t *)(argument1 + 0x40)), (uint64_t)(&home8), (uint64_t)(value3));
    value1 = (int *)(value4 + 0x18);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      Scaleform_GFx_ASStringNode_ReleaseNode((uint64_t)(value4));
      return argument2;
    }
  }
  return argument2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_MakeInstance_void

// @f4 0x142197b30
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_XML_MakeInstanceAttr {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x80];
    Object2* m80; // +0x80
};

struct Object2
{
    uint8_t pad0[0x30];
    Object3* m30; // +0x30
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void* vf10(int, int, void*);
};

struct Object4
{
    void* m0; // +0x0
};

void* Scaleform_GFx_AS3_Instances_fl_XMLAttr_ctor(void*, void*, void*, void*, void*, void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_XML_MakeInstanceAttr(Object* apArg1, Object4* apArg2, void* apArg3, void* apArg4, void* apArg5, void* apArg6, void* apArg7)
{
    void* result = apArg1->m80->m30->vf10(0 + 0x60, 0, apArg4);
    if (result != 0)
    {
        void* result2 = Scaleform_GFx_AS3_Instances_fl_XMLAttr_ctor(result, apArg3, apArg4, apArg5, apArg6, apArg7);
        apArg2->m0 = result2;
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_XML_MakeInstanceAttr

// @f4 0x142197bc0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_XML_MakeInstanceComment {
// src: reasoned names for the XML and XMLComment dispatch tables
extern const uintptr_t Scaleform_GFx_AS3_Instances_fl_XML_vftable;
extern const uintptr_t Scaleform_GFx_AS3_Instances_fl_XMLComment_vftable;

namespace Scaleform
{
// src: PC_PDB_2019, Scaleform heap allocation interface
struct AllocInfo;
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapSlot1();
    virtual void HeapSlot2();
    virtual void HeapSlot3();
    virtual void HeapSlot4();
    virtual void HeapSlot5();
    virtual void HeapSlot6();
    virtual void HeapSlot7();
    virtual void HeapSlot8();
    virtual void HeapSlot9();
    virtual void* Alloc(size_t size, const AllocInfo* info = nullptr);
};

// src: PC_PDB_2019, ownership transfer result
template <class T>
class Pickable
{
public:
    Pickable() {}
    explicit Pickable(T* object) : pV(object) {}

private:
    T* pV;
};

// src: reasoned name for constructing an ownership transfer result
template <class T>
Pickable<T> MakePickable(T* object)
{
    return Pickable<T>(object);
}

namespace GFx
{
// src: PC_PDB_2019, string node and handle; node layout inferred from its reference count
struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    uint32_t RefCount;

    void AddRef() { ++RefCount; }
};

class ASConstString
{
protected:
    ASStringNode* pNode;
};

class ASString : public ASConstString
{
public:
    void Initialize(const ASString& text)
    {
        pNode = text.pNode;
        pNode->AddRef();
    }
};

namespace AS3
{
// src: reasoned partial VM layout for retrieving the allocation heap
class VM
{
    uintptr_t vmHeader0;
    uintptr_t vmHeader1;
    uintptr_t vmHeader2;
    uintptr_t vmHeader3;
    uintptr_t vmHeader4;
    uintptr_t vmHeader5;
    MemoryHeap* pHeap;

public:
    MemoryHeap* GetMemoryHeap() const { return pHeap; }
};

// src: reasoned partial layout for the VM link in the traits base
class Traits
{
    uintptr_t traitsHeader0;
    uintptr_t traitsHeader1;
    uintptr_t traitsHeader2;
    uintptr_t traitsHeader3;
    uintptr_t traitsHeader4;
    uintptr_t traitsHeader5;
    uintptr_t traitsHeader6;
    uintptr_t traitsHeader7;
    uintptr_t traitsHeader8;
    uintptr_t traitsHeader9;
    uintptr_t traitsHeader10;
    uintptr_t traitsHeader11;
    uintptr_t traitsHeader12;
    uintptr_t traitsHeader13;
    uintptr_t traitsHeader14;
    uintptr_t traitsHeader15;
    VM* pVM;

public:
    VM& GetVM() const { return *pVM; }
};

namespace InstanceTraits
{
// src: PC_PDB_2019, instance traits inherit the AS3 traits base
class Traits : public AS3::Traits
{};
}

// src: PC_PDB_2019 for the constructor; reference count and dispatch inferred from initialization
class Instance
{
public:
    explicit Instance(InstanceTraits::Traits& traits) throw();

    void AddRef()
    {
        const uint32_t referenceMask = 0x8FBFFFFF;
        RefCount = (RefCount + 1) & referenceMask;
    }

protected:
    const uintptr_t* pVtable;

private:
    uintptr_t instanceHeader1;
    uintptr_t instanceHeader2;
    uintptr_t instanceHeader3;
    uint32_t RefCount;
    uint32_t instanceHeaderFlags;
    uintptr_t instanceHeader5;
    uintptr_t instanceHeader6;
    uintptr_t instanceHeader7;
};

// src: PC_PDB_2019 for the smart pointer; retention inferred from XML parent initialization
template <class T>
class SPtr
{
public:
    void Initialize(T* object)
    {
        pObject = object;
        if (object)
            object->AddRef();
    }

private:
    T* pObject;
};

namespace Instances
{
namespace fl
{
// src: PC_PDB_2019, XML object inheritance and member layout
class Object : public Instance
{};

class XML : public Object
{
public:
    void InitializeText(const ASString& text)
    {
        pVtable = &Scaleform_GFx_AS3_Instances_fl_XML_vftable;
        Text.Initialize(text);
    }

    void InitializeParent(XML* parent)
    {
        Parent.Initialize(parent);
    }

private:
    ASString Text;
    SPtr<XML> Parent;
};

class XMLComment : public XML
{
public:
    void SetCommentDispatch() { pVtable = &Scaleform_GFx_AS3_Instances_fl_XMLComment_vftable; }
};
}
}

namespace InstanceTraits
{
namespace fl
{
class XML : public Traits
{
public:
    Pickable<Instances::fl::XMLComment> MakeInstanceComment(Traits& t, const ASString& n,
                                                            Instances::fl::XML* p);
};
}
}
}
}
}

using namespace Scaleform;
using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x142197bc0
Pickable<Instances::fl::XMLComment> InstanceTraits::fl::XML::MakeInstanceComment(
    Traits& t, const ASString& n, Instances::fl::XML* p)
{
    typedef Instances::fl::XMLComment Comment;
    Pickable<Comment> result;
    Comment* comment = static_cast<Comment*>(GetVM().GetMemoryHeap()->Alloc(sizeof(Comment)));
    if (comment)
    {
        new (static_cast<Instance*>(comment)) Instance(t);
        comment->InitializeText(n);
        comment->InitializeParent(p);
        result = MakePickable(comment);
        comment->SetCommentDispatch();
    }
    else
    {
        result = Pickable<Comment>(nullptr);
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_XML_MakeInstanceComment

// @f4 0x142197c70
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_XML_MakeInstanceElement {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace Scaleform {
template <class T>
class Pickable
{
public:
    Pickable(T* p) : pV(p) {}
    T* pV;
};

struct AllocInfo;

class MemoryHeap
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void* vf10(unsigned __int64 size, const AllocInfo* info);
};

namespace GFx {
class ASString;

namespace AS3 {
namespace Instances {
namespace fl {
class Namespace;
class XMLElement;
class XML;
}
}

struct Object2
{
    uint8_t pad0[0x30];
    MemoryHeap* m30;
};

namespace InstanceTraits {
class Traits;

namespace fl {
class XML
{
public:
    Pickable<Instances::fl::XMLElement> MakeInstanceElement(Traits& t, Instances::fl::Namespace& ns, ASString& n, Instances::fl::XML* p);
    uint8_t pad0[0x80];
    Object2* m80;
};
}
}
}
}
}

Scaleform::GFx::AS3::Instances::fl::XMLElement* Scaleform_GFx_AS3_Instances_fl_XMLElement_ctor(void*, Scaleform::GFx::AS3::InstanceTraits::Traits*, Scaleform::GFx::AS3::Instances::fl::Namespace*, Scaleform::GFx::ASString*, Scaleform::GFx::AS3::Instances::fl::XML*);

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace InstanceTraits {
namespace fl {
// src: PC_PDB_2019 0x142197c70
Pickable<Instances::fl::XMLElement> XML::MakeInstanceElement(Traits& t, Instances::fl::Namespace& ns, ASString& n, Instances::fl::XML* p)
{
    void* mem = m80->m30->vf10(0xa0, 0);
    if (mem != 0)
    {
        return Pickable<Instances::fl::XMLElement>(Scaleform_GFx_AS3_Instances_fl_XMLElement_ctor(mem, &t, &ns, &n, p));
    }
    return Pickable<Instances::fl::XMLElement>(0);
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_XML_MakeInstanceElement

// @f4 0x142197d00
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_XML_MakeInstanceProcInstr {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x80];
    Object2* m80; // +0x80
};

struct Object2
{
    uint8_t pad0[0x30];
    Object3* m30; // +0x30
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void* vf10(int, int, void*);
};

struct Object4
{
    void* m0; // +0x0
};

void* Scaleform_GFx_AS3_Instances_fl_XMLProcInstr_ctor(void*, void*, void*, void*, void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_XML_MakeInstanceProcInstr(Object* apArg1, Object4* apArg2, void* apArg3, void* apArg4, void* apArg5, void* apArg6)
{
    void* result = apArg1->m80->m30->vf10(0 + 0x58, 0, apArg4);
    if (result != 0)
    {
        void* result2 = Scaleform_GFx_AS3_Instances_fl_XMLProcInstr_ctor(result, apArg3, apArg4, apArg5, apArg6);
        apArg2->m0 = result2;
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_XML_MakeInstanceProcInstr

// @f4 0x142197d90
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_XML_MakeInstanceText_AS3_Obj_All {

// src: reasoned names for the XML and XMLText dispatch tables
extern const uintptr_t Scaleform_GFx_AS3_Instances_fl_XML_vftable;
extern const uintptr_t Scaleform_GFx_AS3_Instances_fl_XMLText_vftable;

namespace Scaleform
{
// src: PC_PDB_2019, Scaleform heap allocation interface
struct AllocInfo;
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapSlot1();
    virtual void HeapSlot2();
    virtual void HeapSlot3();
    virtual void HeapSlot4();
    virtual void HeapSlot5();
    virtual void HeapSlot6();
    virtual void HeapSlot7();
    virtual void HeapSlot8();
    virtual void HeapSlot9();
    virtual void* Alloc(size_t size, const AllocInfo* info = nullptr);
};

// src: PC_PDB_2019, ownership transfer result
template <class T>
class Pickable
{
public:
    Pickable() {}
    explicit Pickable(T* object) : pV(object) {}

private:
    T* pV;
};

// src: reasoned name for constructing an ownership transfer result
template <class T>
Pickable<T> MakePickable(T* object)
{
    return Pickable<T>(object);
}

namespace GFx
{
// src: PC_PDB_2019, string node and handle; node layout inferred from its reference count
struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    uint32_t RefCount;

    void AddRef() { ++RefCount; }
};

class ASConstString
{
protected:
    ASStringNode* pNode;
};

class ASString : public ASConstString
{
public:
    void Initialize(const ASString& text)
    {
        pNode = text.pNode;
        pNode->AddRef();
    }
};

namespace AS3
{
// src: reasoned partial VM layout for retrieving the allocation heap
class VM
{
    uintptr_t vmHeader0;
    uintptr_t vmHeader1;
    uintptr_t vmHeader2;
    uintptr_t vmHeader3;
    uintptr_t vmHeader4;
    uintptr_t vmHeader5;
    MemoryHeap* pHeap;

public:
    MemoryHeap* GetMemoryHeap() const { return pHeap; }
};

// src: reasoned partial layout for the VM link in the traits base
class Traits
{
    uintptr_t traitsHeader0;
    uintptr_t traitsHeader1;
    uintptr_t traitsHeader2;
    uintptr_t traitsHeader3;
    uintptr_t traitsHeader4;
    uintptr_t traitsHeader5;
    uintptr_t traitsHeader6;
    uintptr_t traitsHeader7;
    uintptr_t traitsHeader8;
    uintptr_t traitsHeader9;
    uintptr_t traitsHeader10;
    uintptr_t traitsHeader11;
    uintptr_t traitsHeader12;
    uintptr_t traitsHeader13;
    uintptr_t traitsHeader14;
    uintptr_t traitsHeader15;
    VM* pVM;

public:
    VM& GetVM() const { return *pVM; }
};

namespace InstanceTraits
{
// src: PC_PDB_2019, instance traits inherit the AS3 traits base
class Traits : public AS3::Traits
{};
}

// src: PC_PDB_2019 for the constructor; reference count and dispatch inferred from initialization
class Instance
{
public:
    explicit Instance(InstanceTraits::Traits& traits) throw();

    void AddRef()
    {
        const uint32_t referenceMask = 0x8FBFFFFF;
        RefCount = (RefCount + 1) & referenceMask;
    }

protected:
    const uintptr_t* pVtable;

private:
    uintptr_t instanceHeader1;
    uintptr_t instanceHeader2;
    uintptr_t instanceHeader3;
    uint32_t RefCount;
    uint32_t instanceHeaderFlags;
    uintptr_t instanceHeader5;
    uintptr_t instanceHeader6;
    uintptr_t instanceHeader7;
};

// src: PC_PDB_2019 for the smart pointer; retention inferred from XML parent initialization
template <class T>
class SPtr
{
public:
    void Initialize(T* object)
    {
        pObject = object;
        if (object)
            object->AddRef();
    }

private:
    T* pObject;
};

namespace Instances
{
namespace fl
{
// src: PC_PDB_2019, XML object inheritance and member layout
class Object : public Instance
{};

class XML : public Object
{
public:
    void InitializeText(const ASString& text)
    {
        pVtable = &Scaleform_GFx_AS3_Instances_fl_XML_vftable;
        Text.Initialize(text);
    }

    void InitializeParent(XML* parent)
    {
        Parent.Initialize(parent);
    }

private:
    ASString Text;
    SPtr<XML> Parent;
};

class XMLText : public XML
{
public:
    void SetCommentDispatch() { pVtable = &Scaleform_GFx_AS3_Instances_fl_XMLText_vftable; }
};
}
}

namespace InstanceTraits
{
namespace fl
{
class XML : public Traits
{
public:
    Pickable<Instances::fl::XMLText> MakeInstanceText(Traits& t, const ASString& n,
                                                            Instances::fl::XML* p);
};
}
}
}
}
}

using namespace Scaleform;
using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x142197d90
Pickable<Instances::fl::XMLText> InstanceTraits::fl::XML::MakeInstanceText(
    Traits& t, const ASString& n, Instances::fl::XML* p)
{
    typedef Instances::fl::XMLText Comment;
    Pickable<Comment> result;
    Comment* comment = static_cast<Comment*>(GetVM().GetMemoryHeap()->Alloc(sizeof(Comment)));
    if (comment)
    {
        new (static_cast<Instance*>(comment)) Instance(t);
        comment->InitializeText(n);
        comment->InitializeParent(p);
        result = MakePickable(comment);
        comment->SetCommentDispatch();
    }
    else
    {
        result = Pickable<Comment>(nullptr);
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_XML_MakeInstanceText_AS3_Obj_All

// @f4 0x142197e40
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_XML_MakeInstanceText_AS3_Obj_All_2 {
// MakeInstanceText of the XML instance traits: builds the string node for the
// text, allocates the instance from the VM heap and wires text and parent into it.
// src: PC_PDB_2019 0x142197e40

extern "C"
{
void  Scaleform_GFx_ASStringNode_ReleaseNode(void* node);                                                    // ReleaseNode
void  Scaleform_GFx_AS3_Instance_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(void* object, void* traits);                                    // Instance::Instance
extern const unsigned char Scaleform_GFx_AS3_Instances_fl_XML_vftable[];
extern const unsigned char Scaleform_GFx_AS3_Instances_fl_XMLText_vftable[];
}

struct StringDataPtr
{
    const char*        pStr;    // +0x00
    unsigned __int64   Size;    // +0x08
};

namespace Scaleform
{
namespace GFx
{
struct ASStringNode
{
    char pad00[0x18];
    int  RefCount;              // +0x18
};

struct ASStringManager
{
    char pad00[0x208];
    ASStringManager* pStringManager;    // +0x208

    ASStringNode* CreateStringNode(const char* pStr, unsigned __int64 size);
};
}
}

struct MemoryHeap;

struct MemoryHeapVtbl
{
    char pad00[0x50];
    void* (__fastcall* Alloc)(MemoryHeap* heap, unsigned __int64 size, unsigned __int64 align);  // +0x50
};

struct MemoryHeap
{
    MemoryHeapVtbl* vtable;     // +0x00
};

struct VM
{
    char pad00[0x10];
    Scaleform::GFx::ASStringManager* StringManagerRef;  // +0x10
    char pad18[0x18];
    MemoryHeap*      MHeap;             // +0x30
};

struct AS3Traits
{
    char pad00[0x80];
    VM*  pVM;                   // +0x80
};

struct ASString
{
    Scaleform::GFx::ASStringNode* pNode;    // +0x00
};

struct XMLInstance
{
    char pad00[0x20];
    unsigned int RefCount;      // +0x20
    char pad24[0x1C];
    Scaleform::GFx::ASStringNode* TextNode; // +0x40
    XMLInstance*  Parent;       // +0x48
};

struct XMLText
{
    void*        pVtbl;         // +0x00
    char pad08[0x18];
    unsigned int RefCount;      // +0x20
    char pad24[0x1C];
    Scaleform::GFx::ASStringNode* TextNode; // +0x40
    XMLInstance*  Parent;       // +0x48
};

template <class T>
class Pickable
{
public:
    T* pV;                      // +0x00

    Pickable(T* pv = 0) : pV(pv) {}
    Pickable(const Pickable& other) : pV(other.pV) {}
};

struct XML
{
    Pickable<XMLText> MakeInstanceText(AS3Traits* t, const StringDataPtr* txt, XMLInstance* p);
};

Pickable<XMLText> XML::MakeInstanceText(AS3Traits* t, const StringDataPtr* txt, XMLInstance* p)
{
    VM* pVM = t->pVM;
    Scaleform::GFx::ASStringManager* stringManager = pVM->StringManagerRef;
    Scaleform::GFx::ASStringManager* pool = stringManager->pStringManager;
    Scaleform::GFx::ASStringNode* node = pool->CreateStringNode(txt->pStr, txt->Size);
    ASString text;
    text.pNode = node;
    text.pNode->RefCount++;

    MemoryHeap* heap = pVM->MHeap;
    XMLText* obj = (XMLText*)heap->vtable->Alloc(heap, sizeof(XMLText), 0);
    if (obj)
    {
        Scaleform_GFx_AS3_Instance_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(obj, t);
        obj->pVtbl = (void*)Scaleform_GFx_AS3_Instances_fl_XML_vftable;
        obj->TextNode = text.pNode;
        text.pNode->RefCount++;
        obj->Parent = p;
        if (p)
            p->RefCount = (p->RefCount + 1) & 0x8FBFFFFF;
        obj->pVtbl = (void*)Scaleform_GFx_AS3_Instances_fl_XMLText_vftable;
    }
    else
        obj = nullptr;

    Pickable<XMLText> result(obj);
    if (--text.pNode->RefCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(text.pNode);
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_XML_MakeInstanceText_AS3_Obj_All_2

// @f4 0x142197f10
namespace ns_Scaleform_GFx_AS3_Classes_fl_Catch_MakeInstanceTraits {
struct Factory
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void* unk70(void* source, uint32_t size, uint32_t* capacity) = 0;
};

struct Nested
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
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    void* unk80;
};

struct Source
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Nested* nested;
};

struct Result
{
    void* value;
};

extern "C" Factory* Scaleform_Memory_pGlobalHeap;

void* Scaleform_GFx_AS3_InstanceTraits_fl_Catch_ctor_AS3_Obj_All(void* object, void* context, void* data, void* tag);

Result* Scaleform_GFx_AS3_Classes_fl_Catch_MakeInstanceTraits(Source* source, Result* result,
                                void* context, void* tag)
{
    uint32_t capacity = 0x148;
    void* created = Scaleform_Memory_pGlobalHeap->unk70(source, 0xf0, &capacity);

    if (created)
    {
        Nested* nested = source->nested;
        void* data = nested->unk80;
        result->value = Scaleform_GFx_AS3_InstanceTraits_fl_Catch_ctor_AS3_Obj_All(created, context, data, tag);
    }
    else
        result->value = 0;

    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Catch_MakeInstanceTraits

// @f4 0x142197fa0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Namespace_MakeInternedInstance {
namespace Scaleform {

template <class T> class Pickable {
public:
    T *pV;
    Pickable() : pV(0) {}
    explicit Pickable(T *p) : pV(p) {}
};

template <class T> class Ptr {
public:
    T *pPtr;
    T *operator->() const { return pPtr; }
    operator T *() const { return pPtr; }
};

namespace GFx {

class ASConstString {
    char m_data[8];
};

class ASString : public ASConstString {
};

namespace AS3 {

namespace Abc {
enum NamespaceKind {
    NAMESPACE_KIND_PUBLIC = 0,
    NAMESPACE_KIND_INTERNAL,
    NAMESPACE_KIND_PROTECTED,
    NAMESPACE_KIND_PRIVATE,
    NAMESPACE_KIND_EXPLICIT
};
}

class Value {
    unsigned long Flags;
    char m_bonus[8];
    char m_value[16];
};

namespace Instances {
namespace fl {
class Namespace;
}
}

class NamespaceInstanceFactory {
public:
    Pickable<Instances::fl::Namespace> MakeNamespace(Abc::NamespaceKind kind,
                                                      ASString const &uri,
                                                      Value const &prefix);
};

namespace InstanceTraits {
namespace fl {

class Namespace {
    char m_pad[0xf0];
    Ptr<NamespaceInstanceFactory> pNamespaceFactory;

public:
    Pickable<Instances::fl::Namespace> MakeInternedInstance(Abc::NamespaceKind kind,
                                                            ASString const &uri,
                                                            Value const &prefix);
};

// src: PC_PDB_2019 0x142197fa0
Pickable<Instances::fl::Namespace> Namespace::MakeInternedInstance(Abc::NamespaceKind kind,
                                                                   ASString const &uri,
                                                                   Value const &prefix)
{
    return pNamespaceFactory->MakeNamespace(kind, uri, prefix);
}

}
}

}
}

}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Namespace_MakeInternedInstance

// @f4 0x1421981a0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_MakeNsPrefix {
struct Value {
    uint32_t type;
    uint32_t unk04;
    uint64_t unk08;
};

struct StringData {
    const char* text;
    uint8_t unk08[0x18];
    uint32_t length;
};

struct StringCheck {
    uint8_t unk00[0x20];
    uint32_t count;
};

struct Namespace {
    uint8_t unk00[0x38];
    void* unk38;
    uint64_t unk40;
    Value value;
    StringData* name;
};

struct XmlContext;

struct XmlObject {
    uint8_t unk00[0x80];
    XmlContext* unk80;
};

struct XmlContext {
    uint8_t unk00[0x280];
    Namespace* defaultNs;
};

struct Element {
    uint8_t unk00[0x28];
    XmlObject* unk28;
};

struct StringBuffer {
    uint8_t unk00;
};

bool Scaleform_GFx_AS3_StrictEqual(const Value& lhs, const Value& rhs);
void Scaleform_StringBuffer_AppendString_char_int64(StringBuffer* buf, const char* text, uint32_t length);
void Scaleform_StringBuffer_AppendChar(StringBuffer* buf, unsigned long ch);

// src: PC_PDB_2019 0x1421981a0
void Scaleform_GFx_AS3_Instances_fl_XMLElement_MakeNsPrefix(Element* element, StringBuffer* buf, Namespace* ns, bool checkDefaultNs)
{
    if (checkDefaultNs)
    {
        Namespace* defaultNs = element->unk28->unk80->defaultNs;
        if (defaultNs != 0 && defaultNs->unk38 == ns->unk38 && Scaleform_GFx_AS3_StrictEqual(defaultNs->value, ns->value))
            return;
    }

    if ((ns->value.type & 0x1f) == 0xa)
    {
        StringData* data = ns->name;
        StringCheck* check = reinterpret_cast<StringCheck*>(ns->name);
        if (check->count != 0)
        {
            Scaleform_StringBuffer_AppendString_char_int64(buf, data->text, data->length);
            Scaleform_StringBuffer_AppendChar(buf, 0x3a);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_MakeNsPrefix

// @f4 0x142198230
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_MakeNsSuffix {
struct Payload {
    void* data;
    void* unk08;
    void* unk10;
    void* unk18;
    uint32_t count;
};

struct Candidate {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    uint32_t unk48;
};

struct Table {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    void* unkb8;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    void* unkd8;
    void* unke0;
    void* unke8;
    void* unkf0;
    void* unkf8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1a0;
    void* unk1a8;
    void* unk1b0;
    void* unk1b8;
    void* unk1c0;
    void* unk1c8;
    void* unk1d0;
    void* unk1d8;
    void* unk1e0;
    void* unk1e8;
    void* unk1f0;
    void* unk1f8;
    void* unk200;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* unk228;
    void* unk230;
    void* unk238;
    void* unk240;
    void* unk248;
    void* unk250;
    void* unk258;
    void* unk260;
    void* unk268;
    void* unk270;
    void* unk278;
    Candidate* unk280;
};

struct Link {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    Table* unk80;
};

struct Object {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    Link* unk28;
};

struct Item {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    uint32_t unk48;
    uint32_t unk4c;
    void* unk50;
    Payload* unk58;
};

bool Scaleform_GFx_AS3_StrictEqual(uint32_t* first, uint32_t* second);
void Scaleform_StringBuffer_AppendChar(void* target, int code);
void Scaleform_StringBuffer_AppendString_char_int64(void* target, void* data, uint32_t count);

void Scaleform_GFx_AS3_Instances_fl_XMLElement_MakeNsSuffix(Object* object, void* target, Item* item, bool useCandidate)
{
    if (useCandidate)
    {
        Candidate* candidate = object->unk28->unk80->unk280;
        if (candidate != 0 && candidate->unk38 == item->unk38)
        {
            if (Scaleform_GFx_AS3_StrictEqual(&candidate->unk48, &item->unk48))
                return;
        }
    }

    if ((item->unk48 & 0x1f) == 0xa)
    {
        Payload* payload = item->unk58;
        if (payload->count != 0)
        {
            Scaleform_StringBuffer_AppendChar(target, 0x3a);
            Scaleform_StringBuffer_AppendString_char_int64(target, payload->data, payload->count);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_MakeNsSuffix

// @f4 0x1421982c0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_Activation_MakeObject {
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_InstanceTraits_Activation_MakeObject() {
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_Activation_MakeObject

// @f4 0x1421982d0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Array_MakeObject {
void* Scaleform_GFx_AS3_Traits_Alloc(void* object);
void* Scaleform_GFx_AS3_Instances_fl_Array_ctor(void* object, void* source);
void* Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* destination, void* value);

void* Scaleform_GFx_AS3_InstanceTraits_fl_Array_MakeObject(void* object, void* destination, void* source)
{
    void* found = Scaleform_GFx_AS3_Traits_Alloc(source);
    if (found)
        found = Scaleform_GFx_AS3_Instances_fl_Array_ctor(found, source);
    return Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(destination, found);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Array_MakeObject

// @f4 0x142198310
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Boolean_MakeObject {
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_InstanceTraits_fl_Boolean_MakeObject() {
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Boolean_MakeObject

// @f4 0x142198320
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Catch_MakeObject {
extern unsigned char Scaleform_GFx_AS3_Instances_fl_Catch_vftable[];

struct CreatedObject
{
    unsigned char* unknown000;
};

CreatedObject* Scaleform_GFx_AS3_Traits_Alloc(void* source);
void Scaleform_GFx_AS3_Instance_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(CreatedObject* object, void* source);
void* Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* output, CreatedObject* object);

void* Scaleform_GFx_AS3_InstanceTraits_fl_Catch_MakeObject(void* object, void* output, void* source)
{
    CreatedObject* created = Scaleform_GFx_AS3_Traits_Alloc(source);
    if (created != NULL)
    {
        Scaleform_GFx_AS3_Instance_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(created, source);
        created->unknown000 = Scaleform_GFx_AS3_Instances_fl_Catch_vftable;
    }
    else
    {
        created = NULL;
    }
    return Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(output, created);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Catch_MakeObject

// @f4 0x142198380
namespace ns_Scaleform_GFx_AS3_ClassTraits_ClassClass_MakeObject {
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_ClassTraits_ClassClass_MakeObject() {
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_ClassClass_MakeObject

// @f4 0x142198390
namespace ns_Scaleform_GFx_AS3_InstanceTraits_ClassClass_MakeObject {
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_InstanceTraits_ClassClass_MakeObject() {
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_ClassClass_MakeObject

// @f4 0x1421983a0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Date_MakeObject {
struct Object {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t unk40;
    uint8_t unk44;
    uint64_t unk48;
};

extern void* Scaleform_GFx_AS3_Instances_fl_Date_vftable;

void* Scaleform_GFx_AS3_Traits_Alloc(void* arg);
void Scaleform_GFx_AS3_Instance_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(void* object, void* arg);
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* target, void* object);

void Scaleform_GFx_AS3_InstanceTraits_fl_Date_MakeObject(void* target, void* arg1, void* arg2)
{
    Object* object = (Object*)Scaleform_GFx_AS3_Traits_Alloc(arg2);
    if (object != 0)
    {
        Scaleform_GFx_AS3_Instance_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(object, arg2);
        object->vtable = &Scaleform_GFx_AS3_Instances_fl_Date_vftable;
        object->unk40 = 0;
        object->unk44 = 0;
        object->unk48 = 0;
    }
    else
    {
        object = 0;
    }
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(arg1, object);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Date_MakeObject

// @f4 0x142198410
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Domain_MakeObject {
// src: PC_PDB_2019 0x142198410 (declaration types; members are read and written at byte offsets)

extern uint8_t Scaleform_GFx_AS3_Instances_fl_Domain_vftable[];
uint8_t* Scaleform_GFx_AS3_Traits_Alloc(uint8_t*);
uint8_t* Scaleform_GFx_AS3_VM_GetFrameAppDomain(uint8_t*);
void Scaleform_GFx_AS3_Instance_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(uint8_t*, uint8_t*);
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(uint8_t*, uint8_t*);
void Scaleform_String_ctor_void(uint8_t*);

void Scaleform_GFx_AS3_InstanceTraits_fl_Domain_MakeObject(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint8_t* r0;
    uint64_t t1;
    uint64_t t2;
    uint8_t* r3;
    r0 = Scaleform_GFx_AS3_Traits_Alloc(a2);
    if (((uint64_t)r0 != (uint64_t)0)) {
        Scaleform_GFx_AS3_Instance_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(r0, a2);
        *(uint64_t*)(r0) = (uint64_t)Scaleform_GFx_AS3_Instances_fl_Domain_vftable;
        t1 = *(uint64_t*)(r0 + 0x28);
        t2 = *(uint64_t*)((uint8_t*)(uint8_t*)t1 + 0x80);
        r3 = Scaleform_GFx_AS3_VM_GetFrameAppDomain((uint8_t*)t2);
        *(uint64_t*)(r0 + 0x40) = (uint64_t)r3;
        if (((uint64_t)r3 != (uint64_t)0)) {
            *(uint32_t*)(r3 + 0x20) = ((*(uint32_t*)(r3 + 0x20) + 1) & 0x8fbfffffu);
            v0 = r3;
        } else {
            v0 = 0;
        }
        Scaleform_String_ctor_void((r0 + 0x48));
        *(uint64_t*)(r0 + 0x50) = (uint64_t)0;
        *(uint64_t*)(r0 + 0x58) = (uint64_t)0;
        *(uint64_t*)(r0 + 0x60) = (uint64_t)0;
        v1 = r0;
        v2 = 0;
    } else {
        v1 = 0;
        v2 = 0;
    }
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(a1, v1);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Domain_MakeObject

// @f4 0x1421984f0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_Function_MakeObject {
// src: PC_PDB_2019 0x1421984f0

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void*);

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;

class Traits {
public:
    virtual ~Traits();
    void* Alloc() const;
};

namespace InstanceTraits {
    class Traits;
    class Function;
}

namespace Instances {
    class FunctionBase {
        friend class InstanceTraits::Function;
    protected:
        FunctionBase(InstanceTraits::Traits& t) throw();
    };
}

namespace InstanceTraits {
    class Traits : public Scaleform::GFx::AS3::Traits {
    };

    class CTraits : public Traits {
    };

    class Function : public CTraits {
    public:
        virtual void MakeObject(Value& result, InstanceTraits::Traits& t);
    };
}

class Value {
public:
    struct VU {
        void* VObj;
        void* VRef;
        VU() {}
        VU(void* p) : VObj(p) {}
    };

    unsigned int Flags;
    void* Bonus;
    VU value;

private:
    void ReleaseWeakRef();

    bool IsWeakRef() const throw() {
        return (Flags >> 9) & 1;
    }

    void Release() throw() {
        if ((int)(Flags & 0x1F) > 9) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }

    void SetFunctionUnsafe(void* f) throw() {
        Flags = (Flags & ~0x1F) | 0x0E;
        value = VU(f);
    }

public:
    void Pick(void* f) throw() {
        Release();
        SetFunctionUnsafe(f);
    }
};

void InstanceTraits::Function::MakeObject(Value& result, InstanceTraits::Traits& t)
{
    Instances::FunctionBase* obj = (Instances::FunctionBase*)t.Alloc();
    if (obj)
        obj = new (obj) Instances::FunctionBase(*this);
    else
        obj = 0;
    result.Pick(obj);
}

} // AS3
} // GFx
} // Scaleform
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_Function_MakeObject

// @f4 0x142198560
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObject_MakeObject {
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObject_MakeObject() {
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObject_MakeObject

// @f4 0x142198570
namespace ns_Scaleform_GFx_AS3_InstanceTraits_Interface_MakeObject {
extern unsigned char Scaleform_GFx_AS3_Instances_fl_Object_vftable[];

struct CreatedObject
{
    unsigned char* unknown000;
};

CreatedObject* Scaleform_GFx_AS3_Traits_Alloc(void* source);
void Scaleform_GFx_AS3_Instance_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(CreatedObject* object, void* source);
void* Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* output, CreatedObject* object);

void* Scaleform_GFx_AS3_InstanceTraits_Interface_MakeObject(void* object, void* output, void* source)
{
    CreatedObject* created = Scaleform_GFx_AS3_Traits_Alloc(source);
    if (created != NULL)
    {
        Scaleform_GFx_AS3_Instance_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(created, source);
        created->unknown000 = Scaleform_GFx_AS3_Instances_fl_Object_vftable;
    }
    else
    {
        created = NULL;
    }
    return Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(output, created);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_Interface_MakeObject

// @f4 0x1421985d0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_MethodInd_MakeObject {
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_InstanceTraits_MethodInd_MakeObject() {
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_MethodInd_MakeObject

// @f4 0x1421985e0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Namespace_MakeObject {
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_InstanceTraits_fl_Namespace_MakeObject() {
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Namespace_MakeObject

// @f4 0x1421985f0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Number_MakeObject {
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_InstanceTraits_fl_Number_MakeObject() {
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Number_MakeObject

// @f4 0x142198600
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Object_MakeObject {
extern unsigned char Scaleform_GFx_AS3_Instances_fl_Object_vftable[];

struct CreatedObject
{
    unsigned char* unknown000;
};

CreatedObject* Scaleform_GFx_AS3_Traits_Alloc(void* source);
void Scaleform_GFx_AS3_Instance_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(CreatedObject* object, void* source);
void* Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* output, CreatedObject* object);

void* Scaleform_GFx_AS3_InstanceTraits_fl_Object_MakeObject(void* object, void* output, void* source)
{
    CreatedObject* created = Scaleform_GFx_AS3_Traits_Alloc(source);
    if (created != NULL)
    {
        Scaleform_GFx_AS3_Instance_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(created, source);
        created->unknown000 = Scaleform_GFx_AS3_Instances_fl_Object_vftable;
    }
    else
    {
        created = NULL;
    }
    return Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(output, created);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Object_MakeObject

// @f4 0x142198660
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_QName_MakeObject {
void* Scaleform_GFx_AS3_Traits_Alloc(void* object);
void* Scaleform_GFx_AS3_Instances_fl_QName_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(void* object, void* source);
void* Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* destination, void* value);

void* Scaleform_GFx_AS3_InstanceTraits_fl_QName_MakeObject(void* object, void* destination, void* source)
{
    void* found = Scaleform_GFx_AS3_Traits_Alloc(source);
    if (found)
        found = Scaleform_GFx_AS3_Instances_fl_QName_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(found, source);
    return Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(destination, found);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_QName_MakeObject

// @f4 0x1421986a0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_RegExp_MakeObject {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
    unsigned int m48; // +0x48
    int m4c; // +0x4c
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    unsigned char m58; // +0x58
    uint8_t pad59[0x3];
    int m5c; // +0x5c
    int m60; // +0x60
    unsigned char m64; // +0x64
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_RegExp_vftable[];
void Scaleform_GFx_AS3_Instance_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(Object*, void*);
Object* Scaleform_GFx_AS3_Traits_Alloc(void*, void*, void*);
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void*, Object*);
void Scaleform_String_ctor_void(void*);

void Scaleform_GFx_AS3_InstanceTraits_fl_RegExp_MakeObject(void* apArg1, void* apArg2, void* apArg3)
{
    Object* result = (Object*)(Scaleform_GFx_AS3_Traits_Alloc(apArg3, apArg2, apArg3));
    Object* value5;
    if (result != 0)
    {
        Scaleform_GFx_AS3_Instance_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(result, apArg3);
        result->m40 = 0;
        result->m48 = 0xffffffff;
        result->m0 = Scaleform_GFx_AS3_Instances_fl_RegExp_vftable;
        result->m4c = 0;
        Scaleform_String_ctor_void(&result->m50);
        result->m58 = 0;
        result->m5c = 0;
        result->m60 = 0x800;
        result->m64 = 0;
        value5 = result;
    }
    else
    {
        value5 = 0;
    }
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apArg2, value5);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_RegExp_MakeObject

// @f4 0x142198730
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_String_MakeObject {
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_InstanceTraits_fl_String_MakeObject() {
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_String_MakeObject

// @f4 0x142198740
namespace ns_Scaleform_GFx_AS3_InstanceTraits_Thunk_MakeObject {
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_InstanceTraits_Thunk_MakeObject() {
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_Thunk_MakeObject

// @f4 0x142198750
namespace ns_Scaleform_GFx_AS3_InstanceTraits_ThunkFunction_MakeObject {
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_InstanceTraits_ThunkFunction_MakeObject() {
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_ThunkFunction_MakeObject

// @f4 0x142198760
namespace ns_Scaleform_GFx_AS3_InstanceTraits_VTableInd_MakeObject {
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_InstanceTraits_VTableInd_MakeObject() {
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_VTableInd_MakeObject

// @f4 0x142198770
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_XML_MakeObject {
extern "C" void* Scaleform_GFx_AS3_Traits_Alloc(void*);
extern "C" void Scaleform_GFx_AS3_Instance_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(void*, void*);
extern "C" void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void*, void*);

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;
class Object;

namespace InstanceTraits {
class Traits;
}

class Traits
{
public:
    void* Alloc() const;
};

class Instance_198770
{
public:
    Instance_198770(InstanceTraits::Traits& t);
};

class Global
{
public:
    uint8_t pad00[0x10];
    void* Support;
};

namespace InstanceTraits {
class Traits : public Scaleform::GFx::AS3::Traits
{
public:
    uint8_t pad00[0x80];
    Global* GlobalObject;
};
}

namespace Instances {
namespace fl {
class XML_198770
{
public:
    void* VTable;
    uint8_t pad08[0x38];
    void* TextNode;
    void* Parent;
};
}
}

extern const char Scaleform_GFx_AS3_Instances_fl_XML_vftable[];

class Value
{
public:
    void Pick(Object* obj);
};

namespace InstanceTraits {
namespace fl {
class XML_198770
{
public:
    virtual void MakeObject(Value& result, InstanceTraits::Traits& t);
};
}
}

// src: PC_PDB_2019 0x142198770
void InstanceTraits::fl::XML_198770::MakeObject(Value& result, InstanceTraits::Traits& t)
{
    Instances::fl::XML_198770* obj = (Instances::fl::XML_198770*)Scaleform_GFx_AS3_Traits_Alloc(&t);
    Instances::fl::XML_198770* made;
    if (obj)
    {
        Scaleform_GFx_AS3_Instance_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(obj, &t);
        obj->VTable = (void*)Scaleform_GFx_AS3_Instances_fl_XML_vftable;
        void* support = t.GlobalObject->Support;
        obj->TextNode = (uint8_t*)*(void**)((uint8_t*)support + 0x208) + 0x40;
        ++*(uint32_t*)((uint8_t*)obj->TextNode + 0x18);
        obj->Parent = 0;
        made = obj;
    }
    else
    {
        made = 0;
    }
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(&result, made);
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_XML_MakeObject

// @f4 0x1421987f0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_XMLList_MakeObject {
extern unsigned char Scaleform_GFx_AS3_Instances_fl_XMLList_vftable[];

struct CreatedObject
{
    unsigned char* unknown000;
    uint8_t unknown008[0x38];
    uint64_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
    uint64_t unknown058;
    uint64_t unknown060;
    uint64_t unknown068;
};

CreatedObject* Scaleform_GFx_AS3_Traits_Alloc(void* context);
void Scaleform_GFx_AS3_Instance_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(CreatedObject* object, void* context);
void* Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* source, CreatedObject* object);

void* Scaleform_GFx_AS3_InstanceTraits_fl_XMLList_MakeObject(void* output, void* source, void* context)
{
    CreatedObject* created = Scaleform_GFx_AS3_Traits_Alloc(context);
    if (created != NULL)
    {
        Scaleform_GFx_AS3_Instance_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(created, context);
        created->unknown000 = Scaleform_GFx_AS3_Instances_fl_XMLList_vftable;
        created->unknown040 = 0;
        created->unknown048 = 0;
        created->unknown050 = 0;
        created->unknown058 = 0;
        created->unknown060 = 0;
        created->unknown068 = 0;
    }
    else
    {
        created = NULL;
    }
    return Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(source, created);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_XMLList_MakeObject

// @f4 0x142198870
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_int_MakeObject {
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_InstanceTraits_fl_int_MakeObject() {
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_int_MakeObject

// @f4 0x142198880
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_uint_MakeObject {
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_InstanceTraits_fl_uint_MakeObject() {
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_uint_MakeObject

// @f4 0x142198890
namespace ns_Scaleform_GFx_AS3_Classes_fl_Array_MakePrototype {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};

struct Object3
{
    void* m0; // +0x0
};

void* Scaleform_GFx_AS3_Traits_Alloc(void*, void*);
void* Scaleform_GFx_AS3_Instances_fl_Array_ctor(void*, void*);

void* Scaleform_GFx_AS3_Classes_fl_Array_MakePrototype(Object* apArg1, Object3* apArg2)
{
    void* value = apArg1->m28->mc8;
    void* result = Scaleform_GFx_AS3_Traits_Alloc(apArg1->m28->mc8, apArg2);
    if (result != 0)
    {
        void* result2 = Scaleform_GFx_AS3_Instances_fl_Array_ctor(result, value);
        apArg2->m0 = result2;
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Array_MakePrototype

// @f4 0x1421988f0
namespace ns_Scaleform_GFx_AS3_Classes_fl_Date_MakePrototype {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class Traits;
}
}
}
uint8_t * Scaleform_GFx_AS3_Classes_fl_Date_MakePrototype(uint8_t *self,uint8_t *a1);
namespace Scaleform {
namespace GFx {
namespace AS3 {
class Traits {
public:
    void * Alloc() const;
};
}
}
}

extern uint8_t* Scaleform_GFx_AS3_fl_DateCI;
extern uint8_t* Scaleform_GFx_AS3_Instances_fl_Date_vftable;
uint8_t Scaleform_GFx_AS3_Instance_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(uint8_t *, uint8_t *);
uint64_t Scaleform_GFx_AS3_InstanceTraits_Prototype_ctor_AS3_All(uint8_t *, uint8_t *, uint8_t *, uint8_t *);

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint8_t *);

inline uint8_t * acc_0x80_0(uint8_t *r) { return *(uint8_t * *)(r + 0x80); }

inline uint8_t * acc_200_1(uint8_t *r) { return *(uint8_t * *)(r + 200); }

uint8_t * Scaleform_GFx_AS3_Classes_fl_Date_MakePrototype(uint8_t *self,uint8_t *a1)
{
    int64_t *v1;
    uint8_t *this_00;
    uint8_t *this_01;
    uint8_t *this_02;

    v1 = *(int64_t **)(*(int64_t *)(*(int64_t *)(self + 0x28) + 0x80) + 0x30);
    this_00 = (uint8_t *)(*(uint64_t (**)(int64_t *, uint64_t, uint64_t))(*v1 + 0x50))(v1,0xf0,0);
    if (this_00 != (uint8_t *)0x0) {
        this_01 = (uint8_t *) Scaleform_GFx_AS3_InstanceTraits_Prototype_ctor_AS3_All(this_00,acc_0x80_0((uint8_t *)(*(int64_t *)(self + 0x28))), (uint8_t *)&Scaleform_GFx_AS3_fl_DateCI,(uint8_t *)self);
    }
    else {
        this_01 = (uint8_t *)0x0;
    }
    this_02 = ((uint8_t *)(((Scaleform::GFx::AS3::Traits *)(acc_200_1((uint8_t *)(*(int64_t *)(self + 0x28)))))->Alloc()));
    if (this_02 != (uint8_t *)0x0) {
        Scaleform_GFx_AS3_Instance_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(this_02,(uint8_t *)this_01);
        *(uint32_t *)(this_02 + 0x40) = 0;
        *(uint8_t ***)this_02 = &Scaleform_GFx_AS3_Instances_fl_Date_vftable;
        this_02[0x44] = (uint8_t)0x0;
        *(uint64_t *)(this_02 + 0x48) = 0;
    }
    else {
        this_02 = (uint8_t *)0x0;
    }
    *(uint8_t **)a1 = this_02;
    if (((this_01 != (uint8_t *)0x0) && (((uint64_t)this_01 & 1) == 0)) && ((*(uint32_t *)(this_01 + 0x20) & 0x3fffff) != 0)) {
        *(uint32_t *)(this_01 + 0x20) = *(uint32_t *)(this_01 + 0x20) - 1;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(this_01);
    }
    return a1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Date_MakePrototype

// @f4 0x1421989d0
namespace ns_Scaleform_GFx_AS3_Classes_fl_Error_MakePrototype {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};

struct Object3
{
    void* m0; // +0x0
};

void* Scaleform_GFx_AS3_Traits_Alloc(void*, void*);
void* Scaleform_GFx_AS3_Instances_fl_Error_ctor(void*, void*);

void* Scaleform_GFx_AS3_Classes_fl_Error_MakePrototype(Object* apArg1, Object3* apArg2)
{
    void* value = apArg1->m28->mc8;
    void* result = Scaleform_GFx_AS3_Traits_Alloc(apArg1->m28->mc8, apArg2);
    if (result != 0)
    {
        void* result2 = Scaleform_GFx_AS3_Instances_fl_Error_ctor(result, value);
        apArg2->m0 = result2;
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Error_MakePrototype

// @f4 0x142198a30
namespace ns_Scaleform_GFx_AS3_Classes_Function_MakePrototype {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};

struct Object3
{
    void* m0; // +0x0
};

void* Scaleform_GFx_AS3_Traits_Alloc(void*, void*);
void* Scaleform_GFx_AS3_Instances_FunctionBase_ctor(void*, void*);

void* Scaleform_GFx_AS3_Classes_Function_MakePrototype(Object* apArg1, Object3* apArg2)
{
    void* value = apArg1->m28->mc8;
    void* result = Scaleform_GFx_AS3_Traits_Alloc(apArg1->m28->mc8, apArg2);
    if (result != 0)
    {
        void* result2 = Scaleform_GFx_AS3_Instances_FunctionBase_ctor(result, value);
        apArg2->m0 = result2;
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_Function_MakePrototype

// @f4 0x142198a90
namespace ns_Scaleform_GFx_AS3_Classes_fl_RegExp_MakePrototype {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
    void* Scaleform_GFx_AS3_Classes_fl_RegExp_MakePrototype(Object4* apArg2);
};

struct Object2
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};

struct Object3
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
    unsigned int m48; // +0x48
    int m4c; // +0x4c
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    unsigned char m58; // +0x58
    uint8_t pad59[0x3];
    int m5c; // +0x5c
    int m60; // +0x60
    unsigned char m64; // +0x64
};

struct Object4
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_RegExp_vftable[];
void Scaleform_GFx_AS3_Instance_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(Object3*, void*);
Object3* Scaleform_GFx_AS3_Traits_Alloc(void*, void*);
void Scaleform_String_ctor_void(void*);

void* Object::Scaleform_GFx_AS3_Classes_fl_RegExp_MakePrototype(Object4* apArg2)
{
    Object3* __restrict result;
    void* value = this->m28->mc8;
    result = Scaleform_GFx_AS3_Traits_Alloc(this->m28->mc8, apArg2);
    if (result != 0)
    {
        Scaleform_GFx_AS3_Instance_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(result, value);
        result->m40 = 0;
        result->m48 = 0xffffffff;
        result->m0 = Scaleform_GFx_AS3_Instances_fl_RegExp_vftable;
        result->m4c = 0;
        Scaleform_String_ctor_void(&result->m50);
        result->m58 = 0;
        result->m5c = 0;
        result->m60 = 0x800;
        result->m64 = 0;
        apArg2->m0 = result;
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_RegExp_MakePrototype

// @f4 0x142198b30
namespace ns_Scaleform_GFx_AS3_Classes_Function_MakeThunkFunction {
struct Owner {
    char unk00[0x28];
    void* unk28;
};

struct Source {
    char unk00[0xd8];
    void* unkD8;
};

struct Result {
    void* vtable;
    char unk08[0x40];
    void* unk48;
};

extern char Scaleform_GFx_AS3_Instances_ThunkFunction_vftable;

void* Scaleform_GFx_AS3_Traits_Alloc(void* source);
void Scaleform_GFx_AS3_Instances_FunctionBase_ctor(Result* result, void* source);

Result** Scaleform_GFx_AS3_Classes_Function_MakeThunkFunction(Owner* owner, Result** out, void* arg)
{
    Source* source = *(Source**)((char*)owner->unk28 + 0xd8);
    Result* result = (Result*)Scaleform_GFx_AS3_Traits_Alloc(source);
    if (result)
    {
        Scaleform_GFx_AS3_Instances_FunctionBase_ctor(result, source);
        result->unk48 = arg;
        result->vtable = &Scaleform_GFx_AS3_Instances_ThunkFunction_vftable;
        *out = result;
    }
    else
    {
        *out = 0;
    }
    return out;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_Function_MakeThunkFunction

// @f4 0x142198bb0
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_MakeTime {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142198bb0
extern "C" double floor(double x);
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef long                SInt32;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template <typename T>
class Pickable
{
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx {
class   ASStringManager;
struct ASStringNode
{
};
struct ASStringNodeHolder
{
};
class ASConstString : protected ASStringNodeHolder
{
};
class ASString : public ASConstString
{
};
}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class VM;
namespace ClassTraits
{
    class Traits;
}
struct ThunkInfo;
struct ClassInfo
{
};
namespace Abc
{
    typedef SInt32 SInd;
    class MiInd
    {
    };
    class MbiInd
    {
    };
}
}}}
namespace Scaleform {
namespace GFx {
    typedef Scaleform::Double Double;
}}
namespace Scaleform { namespace GFx {
namespace NumberUtil {
    GFx::Double __cdecl NaN();
    inline bool __stdcall IsNaNOrInfinity(Double v)
    {
        typedef char assertion_failed___FILE___113[2*!!(sizeof(double) == sizeof(UInt64))-1] ;;
        union
        {
            UInt64  I;
            double  D;
        } u;
        u.D = v;
        return ((u.I & 0x7FF0000000000000) == 0x7FF0000000000000);
    }
}
}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Traits;
class WeakProxy;
namespace Instances
{
    class Function;
    class ThunkFunction;
}
namespace Instances {
    namespace fl
    {
        class Namespace;
    }
}
namespace InstanceTraits
{
    class Traits;
}
class Value
{
};
template <int Stat> class RefCountCollector;
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
};
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class MethodInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasCode : public HasTraits
{
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class SlotInfo
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object : public GASRefCountBase
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Slots
{
};
class Traits : public GASRefCountBase, public Slots
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
    };
}
class Instance : public AS3::Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Object : public Instance
    {
    };
}}
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Date : public Instances::fl::Object
    {
    public:
        enum {
            MsPerDay        = 86400000,
            HoursPerDay     = 24,
            MinutesPerHour  = 60,
            SecondsPerMinute= 60,
            MsPerSecond     = 1000,
            MsPerMinute     = MsPerSecond * SecondsPerMinute,
            MsPerHour       = MsPerMinute * MinutesPerHour
        };
        static Double   MakeTime(Double hour, Double minute, Double sec, Double ms);
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    static inline double toInt(double x)
    {
        return x > 0 ? floor(x) : -floor(-x);
    }
    Double Date::MakeTime(Double hour, Double minute, Double sec, Double ms)
    {
        if (NumberUtil::IsNaNOrInfinity(hour + minute + sec + ms))
            return NumberUtil::NaN();
        Double time = toInt(hour) * MsPerHour + toInt(minute) * MsPerMinute +
                      toInt(sec) * MsPerSecond + toInt(ms);
        return time;
    }
}}
}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_MakeTime

// @f4 0x142198d20
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_MakeXMLListInstance_AS3_Obj_All {
struct Inner {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void* unk60();
};

struct Middle {
    uint8_t unk00[0x38];
    Inner* inner;
};

struct Outer {
    uint8_t unk00[0x80];
    Middle* middle;
};

struct Root {
    uint8_t unk00[0x28];
    Outer* outer;
};

void Scaleform_GFx_AS3_InstanceTraits_fl_XMLList_MakeInstance_AS3_Obj_All(void* target, void* arg2, void* arg3, void* arg4, void* arg5, void* arg6);

void* Scaleform_GFx_AS3_Instances_fl_XML_MakeXMLListInstance(Root* root, void* arg2, void* arg3, void* arg4, void* arg5, void* arg6)
{
    Inner* inner = root->outer->middle->inner;
    void* result = inner->unk60();
    void* target = *(void**)((uint8_t*)result + 0xc8);
    Scaleform_GFx_AS3_InstanceTraits_fl_XMLList_MakeInstance_AS3_Obj_All(target, arg2, target, arg3, arg4, arg5);
    return arg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_MakeXMLListInstance_AS3_Obj_All

// @f4 0x142198f80
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_MakeXMLListInstance_void {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace Scaleform {
template <class T>
class Pickable
{
public:
    Pickable(T* p) : pV(p) {}
    T* pV;
};

namespace GFx {
namespace AS3 {
namespace InstanceTraits {
namespace fl {
class XMLList;
}
}

namespace Instances {
namespace fl {
class XMLList;
}
}

struct Object4
{
    uint8_t pad0[0xc8];
    InstanceTraits::fl::XMLList* mc8;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual Object4* vf12();
};

struct Object2
{
    uint8_t pad0[0x38];
    Object3* m38;
};

struct Object1
{
    uint8_t pad0[0x80];
    Object2* m80;
};

namespace Instances {
namespace fl {
class XML
{
public:
    Pickable<XMLList> MakeXMLListInstance();
    uint8_t pad0[0x28];
    Object1* m28;
};
}
}
}
}
}

Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::XMLList> Scaleform_GFx_AS3_InstanceTraits_fl_XMLList_MakeInstance_Scaleform_GFx_AS3_InstanceTraits_fl_XMLList(Scaleform::GFx::AS3::InstanceTraits::fl::XMLList*);

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
// src: PC_PDB_2019 0x142198f80
Pickable<XMLList> XML::MakeXMLListInstance()
{
    return Scaleform_GFx_AS3_InstanceTraits_fl_XMLList_MakeInstance_Scaleform_GFx_AS3_InstanceTraits_fl_XMLList(m28->m80->m38->vf12()->mc8);
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_MakeXMLListInstance_void

// @f4 0x1421991c0
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_MinFromTime {
extern double real_404e000000000000;
extern double real_40ed4c0000000000;

double floor_2(double value);
double fmod_2(double value, double divisor);

double Scaleform_GFx_AS3_Instances_fl_Date_MinFromTime(double hours)
{
    double result = fmod_2(floor_2(hours / real_40ed4c0000000000), real_404e000000000000);

    if (0.0 > result)
        result += real_404e000000000000;

    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_MinFromTime

// @f4 0x1421992d0
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_MonthFromYearDay {
// month-end day-of-year table, [leap][month]
extern const int Scaleform_GFx_AS3_Instances_fl_Date_Months[2][12];

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            namespace Instances
            {
                namespace fl
                {
                    class Date
                    {
                    public:
                        static bool IsLeapYear(int year)
                        {
                            return (year % 4 == 0) && ((year % 100 != 0) || (year % 400 == 0));
                        }
                        static int MonthFromYearDay(int year, int dayWithinYear);
                    };

                    // src: PC_PDB_2019 0x1421992d0
                    int Date::MonthFromYearDay(int year, int dayWithinYear)
                    {
                        int leap = IsLeapYear(year) ? 1 : 0;
                        int month;
                        for (month = 0; month < 12; month++)
                        {
                            if (Scaleform_GFx_AS3_Instances_fl_Date_Months[leap][month] > dayWithinYear)
                                break;
                        }
                        return month;
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_MonthFromYearDay

// @f4 0x142199510
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_MsFromTime {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

extern double real_408f400000000000;
extern "C" double fmod(double, double);

double Scaleform_GFx_AS3_Instances_fl_Date_MsFromTime(double time)
{
    double remainder = fmod(time, real_408f400000000000);
    if (remainder < 0.0)
        remainder += real_408f400000000000;
    return remainder;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_MsFromTime

// @f4 0x142199590
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_Normalize {
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_Instances_fl_XML_Normalize() {
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_Normalize

// @f4 0x1421995a0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_Normalize {
namespace Scaleform
{
struct ArrayDefaultPolicy;
template<class T, int Stat> struct AllocatorLH;
template<class T, class A, class P> struct ArrayData
{
    T* Data;
    size_t Size;
    size_t Capacity;
};
template<class D> class ArrayBase
{
public:
    D Data;
    void RemoveAt(size_t index);
};
template<class T, int Stat, class P> class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Stat>, P> > {};

namespace GFx
{
namespace ASUtils { bool IsWhiteSpace(unsigned long code); }

struct ASStringNode
{
    const char* pData;
    unsigned char nodeState[24];
    unsigned int Size;
};
class ASString
{
public:
    ASStringNode* pNode;
    void Append(const ASString& other);

};

namespace AS3
{
template<class T> class SPtr
{
public:
    T* pObject;
};

namespace Instances { namespace fl {
class XML
{
public:
    // Earlier virtual slots precede the node-kind query.
    virtual void Unknown0();
    virtual void Unknown1();
    virtual void Unknown2();
    virtual void Unknown3();
    virtual void Unknown4();
    virtual void Unknown5();
    virtual void Unknown6();
    virtual void Unknown7();
    virtual void Unknown8();
    virtual void Unknown9();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    enum Kind { TextNode = 2 };
    virtual Kind GetKind() const;
    unsigned char objectState[56];
    ASString Text;
    unsigned char xmlState[8];
};
class Namespace;
class XMLAttr;
class XMLElement : public XML
{
public:
    virtual void Normalize();
    SPtr<Namespace> Ns;
    ArrayLH<SPtr<Namespace>, 2, ArrayDefaultPolicy> Namespaces;
    ArrayLH<SPtr<XMLAttr>, 2, ArrayDefaultPolicy> Attrs;
    ArrayLH<SPtr<XML>, 2, ArrayDefaultPolicy> Children;
};

// src: PC_PDB_2019 0x1421995a0
void XMLElement::Normalize()
{
    XML* previous = 0;
    size_t count = Children.Data.Size;
    for (size_t i = 0; i < count; ++i)
    {
        XML* child = Children.Data.Data[i].pObject;
        if (child->GetKind() == XML::TextNode)
        {
            if (previous)
            {
                if (child->Text.pNode->Size != 0)
                    previous->Text.Append(child->Text);
                Children.RemoveAt(i);
                --i;
                --count;
            }
            else
            {
                bool whitespaceOnly = true;
                if (child->Text.pNode->Size != 0)
                {
                    for (unsigned int j = 0; j < child->Text.pNode->Size; ++j)
                    {
                        if (!ASUtils::IsWhiteSpace(child->Text.pNode->pData[j]))
                        {
                            whitespaceOnly = false;
                            break;
                        }
                    }
                }
                if (whitespaceOnly)
                {
                    Children.RemoveAt(i);
                    --i;
                    --count;
                }
                else
                    previous = child;
            }
        }
        else
            previous = 0;
    }
}
} } } } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_Normalize

// @f4 0x1421998b0
namespace ns_Scaleform_GFx_AS3_XMLParser_Parse {
struct XML_ParserStruct;
typedef XML_ParserStruct* XML_Parser;

enum XML_Status
{
    XML_STATUS_ERROR = 0,
    XML_STATUS_OK = 1
};

enum XML_Error
{
    XML_ERROR_NONE = 0,
    XML_ERROR_NO_MEMORY = 1,
    XML_ERROR_SYNTAX = 2,
    XML_ERROR_NO_ELEMENTS = 3,
    XML_ERROR_INVALID_TOKEN = 4,
    XML_ERROR_UNCLOSED_TOKEN = 5,
    XML_ERROR_PARTIAL_CHAR = 6,
    XML_ERROR_TAG_MISMATCH = 7,
    XML_ERROR_DUPLICATE_ATTRIBUTE = 8,
    XML_ERROR_JUNK_AFTER_DOC_ELEMENT = 9,
    XML_ERROR_UNCLOSED_CDATA_SECTION = 20,
    XML_ERROR_ABORTED = 35
};

extern "C" XML_Status XML_Parse(XML_Parser parser, const char* s, int len, int isFinal) throw();
extern "C" long XML_GetCurrentByteIndex(XML_Parser parser) throw();
// XML_GetErrorCode; the linker folded it with expat's errorProcessor
extern "C" XML_Error XML_GetErrorCode_2(XML_Parser parser) throw();

namespace Scaleform
{
    typedef size_t UPInt;

    struct StringDataPtr
    {
        const char* ToCStr() const { return pStr; }
        UPInt GetSize() const { return Size; }

        const char* pStr;
        UPInt Size;
    };

    namespace GFx
    {
        class ASStringNode
        {
        public:
            void ReleaseNode() throw();

            void Release() throw()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }

            const char* pData;
            void* pManager;
            ASStringNode* pNextAlloc;
            unsigned RefCount;
        };

        class ASString
        {
        public:
            ~ASString() throw() { pNode->Release(); }

            ASStringNode* pNode;
        };

        namespace AS3
        {
            class CheckResult
            {
            public:
                CheckResult(bool result) throw() : Result(result) {}

                bool Result;
            };

            class VM
            {
            public:
                enum ErrorID
                {
                    eOutOfMemoryError = 1000,
                    eXMLPrefixNotBound = 1085,
                    eXMLMarkupMustBeWellFormed = 1088,
                    eXMLMalformedElement = 1090,
                    eXMLUnterminatedCData = 1091,
                    eXMLUnterminatedElement = 1097,
                    eXMLDuplicateAttribute = 1104
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm) throw();

                    ErrorID ID;
                    ASString Message;
                };

                void ThrowUninitializedError(const Error& e) throw();
            };

            namespace Instances
            {
                namespace fl
                {
                    class XML
                    {
                    public:
                        enum Kind
                        {
                            kNone,
                            kElement,
                            kText,
                            kComment,
                            kInstruction,
                            kAttr
                        };

                        virtual ~XML();
                        virtual void Slot08();
                        virtual void Slot10();
                        virtual void Slot18();
                        virtual void Slot20();
                        virtual void Slot28();
                        virtual void Slot30();
                        virtual void Slot38();
                        virtual void Slot40();
                        virtual void Slot48();
                        virtual void Slot50();
                        virtual void Slot58();
                        virtual void Slot60();
                        virtual void Slot68();
                        virtual void Slot70();
                        virtual void Slot78();
                        virtual void Slot80();
                        virtual void Slot88();
                        virtual void Slot90();
                        virtual void Slot98();
                        virtual void SlotA0();
                        virtual void SlotA8();
                        virtual void SlotB0();
                        virtual void SlotB8();
                        virtual void SlotC0();
                        virtual void SlotC8();
                        virtual Kind GetKind() const throw();
                    };
                }
            }

            namespace InstanceTraits
            {
                namespace fl
                {
                    class XML
                    {
                    public:
                        VM& GetVM() const { return *pVM; }

                        char Unknown00[0x80];
                        VM* pVM;
                    };
                }
            }

            template<class T>
            class ArrayDH_POD
            {
            public:
                UPInt GetSize() const { return Size; }
                const T& Back() const { return Data[Size - 1]; }

                T* Data;
                UPInt Size;
                UPInt Policy;
                void* pHeap;
            };

            class XMLParser
            {
            public:
                enum Kind
                {
                    kNone,
                    kElement
                };

                CheckResult Parse(const StringDataPtr& str, UPInt& pos, bool isList) throw();

            private:
                void SetNodeKind(Kind k) throw();

                Kind GetCurrKind() const
                {
                    Kind kind = kNone;
                    if (KindStack.GetSize() != 0)
                        kind = KindStack.Back();
                    return kind;
                }

                char NsSep;
                Kind NodeKind;
                InstanceTraits::fl::XML& ITr;
                XML_Parser Parser;
                Instances::fl::XML* pCurrElem;
                void* RootElementsData;
                UPInt RootElementsSize;
                UPInt RootElementsPolicy;
                void* RootElementsHeap;
                ASString Text;
                ArrayDH_POD<Kind> KindStack;
            };

            // src: PC_PDB_2019 0x1421998b0
            CheckResult XMLParser::Parse(const StringDataPtr& str, UPInt& pos, bool isList) throw()
            {
                const UPInt start = pos;
                bool result = XML_Parse(Parser, str.ToCStr() + start, static_cast<int>(str.GetSize() - start), true) == XML_STATUS_OK;
                bool updatePos = true;

                if (!result)
                {
                    const XML_Error code = XML_GetErrorCode_2(Parser);
                    VM& vm = ITr.GetVM();
                    VM::ErrorID errorID = VM::eXMLMalformedElement;
                    const Kind kind = GetCurrKind();
                    bool throwError = true;

                    switch (code)
                    {
                    case XML_ERROR_NONE:
                        if (pos == start && pCurrElem && pCurrElem->GetKind() == Instances::fl::XML::kInstruction)
                        {
                            const UPInt size = str.GetSize() - start;
                            for (UPInt i = 0; i < size; ++i)
                            {
                                if (str.ToCStr()[i] == '?' && i + 1 < size && str.ToCStr()[i + 1] == '>')
                                {
                                    pos += i + 2;
                                    return true;
                                }
                            }
                        }
                        break;
                    case XML_ERROR_JUNK_AFTER_DOC_ELEMENT:
                        if (isList)
                        {
                            result = true;
                            throwError = false;
                        }
                        else if (pCurrElem && kind == kElement)
                            errorID = VM::eXMLPrefixNotBound;
                        else
                            errorID = VM::eXMLMarkupMustBeWellFormed;
                        break;
                    case XML_ERROR_NO_MEMORY:
                        errorID = VM::eOutOfMemoryError;
                        break;
                    case XML_ERROR_TAG_MISMATCH:
                        if (kind == kElement)
                            errorID = VM::eXMLPrefixNotBound;
                        break;
                    case XML_ERROR_NO_ELEMENTS:
                        if (isList)
                        {
                            updatePos = false;
                            throwError = false;
                        }
                        if (pCurrElem && kind == kElement)
                            errorID = VM::eXMLPrefixNotBound;
                        else
                            throwError = false;
                        break;
                    case XML_ERROR_DUPLICATE_ATTRIBUTE:
                        errorID = VM::eXMLDuplicateAttribute;
                        break;
                    case XML_ERROR_UNCLOSED_TOKEN:
                        errorID = VM::eXMLUnterminatedElement;
                        break;
                    case XML_ERROR_UNCLOSED_CDATA_SECTION:
                        errorID = VM::eXMLUnterminatedCData;
                        break;
                    case XML_ERROR_INVALID_TOKEN:
                        if (!pCurrElem)
                            throwError = false;
                        break;
                    case XML_ERROR_ABORTED:
                        updatePos = false;
                        throwError = false;
                        break;
                    default:
                        break;
                    }

                    if (throwError)
                        vm.ThrowUninitializedError(VM::Error(errorID, vm));
                }

                if (updatePos)
                    pos += XML_GetCurrentByteIndex(Parser);
                SetNodeKind(kNone);
                return result;
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_XMLParser_Parse

// @f4 0x142199b20
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace_Pick_AS3_Obj_All {
// src: PC_PDB_2019 0x142199b20
namespace Scaleform
{
	template <class T>
	class Pickable
	{
	public:
		T* pV;
	};

	namespace GFx
	{
		namespace AS3
		{
			// src: PC_PDB_2019 (RefCountBaseGC<328>: the GC reference count at +0x20)
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			namespace Instances
			{
				namespace fl
				{
					class Namespace : public RefCountBaseGC<328>
					{
					};
				}
			}

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				SPtr& Pick(Pickable<T> v)
				{
					if (v.pV != pObject)
					{
						if (pObject)
						{
							if (reinterpret_cast<uintptr_t>(pObject) & 1)
								pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
							else
								pObject->Release();
						}
						pObject = v.pV;
					}
					return *this;
				}
			};

			template class SPtr<const Scaleform::GFx::AS3::Instances::fl::Namespace>;
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace_Pick_AS3_Obj_All

// @f4 0x142199b80
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Domain_Pick {
// src: PC_PDB_2019 0x142199b80
namespace Scaleform
{
	template <class T>
	class Pickable
	{
	public:
		T* pV;
	};

	namespace GFx
	{
		namespace AS3
		{
			// src: PC_PDB_2019 (RefCountBaseGC<328>: the GC reference count at +0x20)
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			namespace Instances
			{
				namespace fl
				{
					class Domain : public RefCountBaseGC<328>
					{
					};
				}
			}

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				SPtr& Pick(Pickable<T> v)
				{
					if (v.pV != pObject)
					{
						if (pObject)
						{
							if (reinterpret_cast<uintptr_t>(pObject) & 1)
								pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
							else
								pObject->Release();
						}
						pObject = v.pV;
					}
					return *this;
				}
			};

			template class SPtr<Scaleform::GFx::AS3::Instances::fl::Domain>;
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Domain_Pick

// @f4 0x142199be0
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_InstanceTraits_MethodInd_Pick {
// src: PC_PDB_2019 0x142199be0
namespace Scaleform
{
	template <class T>
	class Pickable
	{
	public:
		T* pV;
	};

	namespace GFx
	{
		namespace AS3
		{
			// src: PC_PDB_2019 (RefCountBaseGC<328>: the GC reference count at +0x20)
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			namespace InstanceTraits
			{
				class MethodInd : public RefCountBaseGC<328>
				{
				};
			}

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				SPtr& Pick(Pickable<T> v)
				{
					if (v.pV != pObject)
					{
						if (pObject)
						{
							if (reinterpret_cast<uintptr_t>(pObject) & 1)
								pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
							else
								pObject->Release();
						}
						pObject = v.pV;
					}
					return *this;
				}
			};

			template class SPtr<Scaleform::GFx::AS3::InstanceTraits::MethodInd>;
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_InstanceTraits_MethodInd_Pick

// @f4 0x142199c40
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace_Pick_AS3_Obj_All_2 {
// src: PC_PDB_2019 0x142199c40

namespace Scaleform
{

namespace GFx { namespace AS3 {

template <class T> class SPtr;

// Reference-counted base of every ActionScript object.
template <unsigned Size>
class RefCountBaseGC
{
public:
    const void* vfptr;                     // 0x00
    void* unk08;                           // 0x08
    void* unk10;                           // 0x10
    void* unk18;                           // 0x18
    unsigned RefCount;                     // 0x20
    unsigned unk24;                        // 0x24

private:
    void ReleaseInternal() const;
    template <class T> friend class SPtr;
};

namespace Instances { namespace fl {

class Namespace : public Scaleform::GFx::AS3::RefCountBaseGC<328>
{
};

}}

}}

// Holds an object whose reference the SPtr picks up.
template <class T>
class Pickable
{
    friend class GFx::AS3::SPtr<T>;

    T* pV;

public:
    explicit Pickable(T* p = 0) : pV(p) { }
};

namespace GFx { namespace AS3 {

// Smart pointer that owns one reference to an ActionScript object.
template <class T>
class SPtr
{
public:
    T* pObject;

    // Takes over the reference held by the pickable object.
    SPtr& Pick(Pickable<T> v);
};

template <class T>
SPtr<T>& SPtr<T>::Pick(Pickable<T> v)
{
    if (v.pV != pObject)
    {
        T* pold = pObject;
        if (pold)
        {
            if ((uintptr_t)pold & 1)
                pObject = (T*)((uintptr_t)pold - 1);
            else if (pold->RefCount & 0x3fffff)
            {
                pold->RefCount = pold->RefCount - 1;
                pold->ReleaseInternal();
            }
        }
        pObject = v.pV;
    }
    return *this;
}

}}

}

template class Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>;
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace_Pick_AS3_Obj_All_2

// @f4 0x142199ca0
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Object_Pick {
// src: PC_PDB_2019 0x142199ca0
namespace Scaleform
{
	template <class T>
	class Pickable
	{
	public:
		T* pV;
	};

	namespace GFx
	{
		namespace AS3
		{
			// src: PC_PDB_2019 (RefCountBaseGC<328>: the GC reference count at +0x20)
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			namespace Instances
			{
				namespace fl
				{
					class Object : public RefCountBaseGC<328>
					{
					};
				}
			}

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				SPtr& Pick(Pickable<T> v)
				{
					if (v.pV != pObject)
					{
						if (pObject)
						{
							if (reinterpret_cast<uintptr_t>(pObject) & 1)
								pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
							else
								pObject->Release();
						}
						pObject = v.pV;
					}
					return *this;
				}
			};

			template class SPtr<Scaleform::GFx::AS3::Instances::fl::Object>;
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Object_Pick

// @f4 0x142199d00
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_InstanceTraits_Thunk_Pick {
// src: PC_PDB_2019 0x142199d00
namespace Scaleform
{
	template <class T>
	class Pickable
	{
	public:
		T* pV;
	};

	namespace GFx
	{
		namespace AS3
		{
			// src: PC_PDB_2019 (RefCountBaseGC<328>: the GC reference count at +0x20)
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			namespace InstanceTraits
			{
				class Thunk : public RefCountBaseGC<328>
				{
				};
			}

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				SPtr& Pick(Pickable<T> v)
				{
					if (v.pV != pObject)
					{
						if (pObject)
						{
							if (reinterpret_cast<uintptr_t>(pObject) & 1)
								pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
							else
								pObject->Release();
						}
						pObject = v.pV;
					}
					return *this;
				}
			};

			template class SPtr<Scaleform::GFx::AS3::InstanceTraits::Thunk>;
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_InstanceTraits_Thunk_Pick

// @f4 0x142199d60
namespace ns_Scaleform_GFx_AS3_SPtr_Pick_AS3_Obj_All {
// src: PC_PDB_2019 0x142199d60
namespace Scaleform
{
	template <class T>
	class Pickable
	{
	public:
		T* pV;
	};

	namespace GFx
	{
		namespace AS3
		{
			// src: PC_PDB_2019 (RefCountBaseGC<328>: the GC reference count at +0x20)
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			namespace InstanceTraits
			{
				class ThunkFunction : public RefCountBaseGC<328>
				{
				};
			}

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				SPtr& Pick(Pickable<T> v)
				{
					if (v.pV != pObject)
					{
						if (pObject)
						{
							if (reinterpret_cast<uintptr_t>(pObject) & 1)
								pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
							else
								pObject->Release();
						}
						pObject = v.pV;
					}
					return *this;
				}
			};

			template class SPtr<Scaleform::GFx::AS3::InstanceTraits::ThunkFunction>;
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Pick_AS3_Obj_All

// @f4 0x142199dc0
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_InstanceTraits_VTableInd_Pick {
// src: PC_PDB_2019 0x142199dc0
namespace Scaleform
{
	template <class T>
	class Pickable
	{
	public:
		T* pV;
	};

	namespace GFx
	{
		namespace AS3
		{
			// src: PC_PDB_2019 (RefCountBaseGC<328>: the GC reference count at +0x20)
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			namespace InstanceTraits
			{
				class VTableInd : public RefCountBaseGC<328>
				{
				};
			}

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				SPtr& Pick(Pickable<T> v)
				{
					if (v.pV != pObject)
					{
						if (pObject)
						{
							if (reinterpret_cast<uintptr_t>(pObject) & 1)
								pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
							else
								pObject->Release();
						}
						pObject = v.pV;
					}
					return *this;
				}
			};

			template class SPtr<Scaleform::GFx::AS3::InstanceTraits::VTableInd>;
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_InstanceTraits_VTableInd_Pick

// @f4 0x142199e20
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_XMLAttr_Pick {
// src: PC_PDB_2019 0x142199e20
namespace Scaleform
{
	template <class T>
	class Pickable
	{
	public:
		T* pV;
	};

	namespace GFx
	{
		namespace AS3
		{
			// src: PC_PDB_2019 (RefCountBaseGC<328>: the GC reference count at +0x20)
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			namespace Instances
			{
				namespace fl
				{
					class XMLAttr : public RefCountBaseGC<328>
					{
					};
				}
			}

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				SPtr& Pick(Pickable<T> v)
				{
					if (v.pV != pObject)
					{
						if (pObject)
						{
							if (reinterpret_cast<uintptr_t>(pObject) & 1)
								pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
							else
								pObject->Release();
						}
						pObject = v.pV;
					}
					return *this;
				}
			};

			template class SPtr<Scaleform::GFx::AS3::Instances::fl::XMLAttr>;
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_XMLAttr_Pick

// @f4 0x142199e80
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_XMLList_Pick {
// src: PC_PDB_2019 0x142199e80
namespace Scaleform
{
	template <class T>
	class Pickable
	{
	public:
		T* pV;
	};

	namespace GFx
	{
		namespace AS3
		{
			// src: PC_PDB_2019 (RefCountBaseGC<328>: the GC reference count at +0x20)
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			namespace Instances
			{
				namespace fl
				{
					class XMLList : public RefCountBaseGC<328>
					{
					};
				}
			}

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				SPtr& Pick(Pickable<T> v)
				{
					if (v.pV != pObject)
					{
						if (pObject)
						{
							if (reinterpret_cast<uintptr_t>(pObject) & 1)
								pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
							else
								pObject->Release();
						}
						pObject = v.pV;
					}
					return *this;
				}
			};

			template class SPtr<Scaleform::GFx::AS3::Instances::fl::XMLList>;
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_XMLList_Pick

// @f4 0x142199ff0
namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_Function {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
class FunctionBase
{
public:
    unsigned char m_pad_0000[0x20];         // +0x00
};

class Function : public FunctionBase
{
};
}

class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        int iValue;
        char m_bytes[16];
    };

    void Pick(Instances::Function* v);

    int Flags;                              // +0x00
    unsigned int m_pad_0004;                // +0x04
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};
}
}
}

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);

// src: PC_PDB_2019 0x142199ff0
void Scaleform::GFx::AS3::Value::Pick(Scaleform::GFx::AS3::Instances::Function* v)
{
    Instances::Function* pValue = v;
    if ((Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(Flags) >> 9) & 1;
        if (bWeak)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(this);
    }
    Flags &= 0xffffffee;
    Flags |= 0xe;
    VU temp;
    temp.pObject = pValue;
    value = temp;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_Function

// @f4 0x14219a040
namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_FunctionBase_AS3_Obj_All {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
class FunctionBase
{
public:
    unsigned char m_pad_0000[0x20];         // +0x00
};

}

class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        int iValue;
        char m_bytes[16];
    };

    void Pick(Instances::FunctionBase* v);

    int Flags;                              // +0x00
    unsigned int m_pad_0004;                // +0x04
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};
}
}
}

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);

// src: PC_PDB_2019 0x14219a040
void Scaleform::GFx::AS3::Value::Pick(Scaleform::GFx::AS3::Instances::FunctionBase* v)
{
    Instances::FunctionBase* pValue = v;
    if ((Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(Flags) >> 9) & 1;
        if (bWeak)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(this);
    }
    Flags &= 0xffffffee;
    Flags |= 0xe;
    VU temp;
    temp.pObject = pValue;
    value = temp;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_FunctionBase_AS3_Obj_All

// @f4 0x14219a090
namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_Namespace_AS3_Obj_All {
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl { class Namespace; } }

class Value
{
public:
    enum KindType { kNamespace = 9, kNamespaceObj = 11 };
    enum { kKindMask = 0x1f };

    union VU
    {
        bool BValue;
        double NValue;
        void* VObj[2];
    };

    KindType GetKind() const { return KindType(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal();
    }
    void Scaleform_GFx_AS3_Value_ReleaseInternal() throw();
    void Pick(Instances::fl::Namespace* v);

    unsigned long Flags;
    void* Bonus;
    VU value;
private:
    void ReleaseWeakRef() throw();
};

// src: PC_PDB_2019 0x14219a090
void Value::Pick(Instances::fl::Namespace* v)
{
    if (IsRefCounted())
        Release();
    Flags = (Flags & ~kKindMask) | kNamespaceObj;
    VU t;
    t.VObj[0] = v;
    value = t;
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_Namespace_AS3_Obj_All

// @f4 0x14219a0e0
namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_ThunkFunction_AS3_Obj_All {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
class FunctionBase
{
public:
    unsigned char m_pad_0000[0x20];         // +0x00
};

class Function : public FunctionBase
{
};

class ThunkFunction : public FunctionBase
{
};
}

class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        int iValue;
        char m_bytes[16];
    };

    void Pick(Instances::ThunkFunction* v);

    int Flags;                              // +0x00
    unsigned int m_pad_0004;                // +0x04
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};
}
}
}

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);

// src: PC_PDB_2019 0x14219a0e0
void Scaleform::GFx::AS3::Value::Pick(Scaleform::GFx::AS3::Instances::ThunkFunction* v)
{
    Instances::ThunkFunction* pValue = v;
    if ((Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(Flags) >> 9) & 1;
        if (bWeak)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(this);
    }
    Flags &= 0xffffffef;
    Flags |= 0xf;
    VU temp;
    temp.pObject = pValue;
    value = temp;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_ThunkFunction_AS3_Obj_All

// @f4 0x14219a1d0
namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_AS3_Obj_All {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {

class fl_Object {
public:
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
};

class FunctionBase : public fl_Object {
public:
    void* Prototype;
};

} // namespace Instances

class Value {
public:
    struct VU {
        unsigned long long low;
        unsigned long long high;
    };

    unsigned long Flags;
    unsigned long unk04;
    unsigned long long Bonus;
    VU value;

    void PickUnsafe(Instances::FunctionBase* v);
};

// src: PC_PDB_2019 0x14219a1d0
void Value::PickUnsafe(Instances::FunctionBase* v)
{
    Flags = (Flags & ~0x11u) | 0xEu;
    VU tmp;
    tmp.low = (unsigned long long)v;
    value = tmp;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_AS3_Obj_All

// @f4 0x14219a1f0
namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_FunctionBase {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {

class fl_Object {
public:
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
};

class FunctionBase : public fl_Object {
public:
    void* Prototype;
};

} // namespace Instances

class Value {
public:
    struct VU {
        unsigned long long low;
        unsigned long long high;
    };

    unsigned long Flags;
    unsigned long unk04;
    unsigned long long Bonus;
    VU value;

    void PickUnsafe(Instances::FunctionBase* v);
};

// src: PC_PDB_2019 0x14219a1f0
void Value::PickUnsafe(Instances::FunctionBase* v)
{
    Flags = (Flags & ~0x11u) | 0xEu;
    VU tmp;
    tmp.low = (unsigned long long)v;
    value = tmp;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_FunctionBase

// @f4 0x14219a210
namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_fl_Namespace {
namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace Instances {
class ThunkFunction;
}

class Value {
public:
    enum KindType {
        kThunkFunction = 11,
        kKindMask = 0x1f
    };

    union Extra {
        void* pWeakProxy;
    };

    union VU {
        struct VStr {
            void* _1;
            void* _2;
        };

        VU() {}
        VU(Instances::ThunkFunction* v) { VS._1 = v; }

        VStr VS;
        Instances::ThunkFunction* VThunkFunction;
    };

    void PickUnsafe(Instances::ThunkFunction* v);

    void SetKind(KindType kind) {
        Flags &= ~kKindMask;
        Flags |= kind;
    }

    unsigned long Flags;  // 00
    Extra Bonus;          // 08
    VU value;             // 10
};

// src: PC_PDB_2019 0x14219a210
void Value::PickUnsafe(Instances::ThunkFunction* v)
{
    SetKind(kThunkFunction);
    value = VU(v);
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_fl_Namespace

// @f4 0x14219a230
namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_ThunkFunction {
struct VU {
    unsigned __int64 lo;
    unsigned __int64 hi;
};

struct Value {
    unsigned long Flags;
    unsigned __int64 unk08;
    VU value;
};

struct ThunkFunction;

struct Holder {
    unsigned __int64 unk00;
    unsigned __int64 field08;
    Holder() {}
};

// src: PC_PDB_2019 0x14219a230
void Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_ThunkFunction(Value* self, ThunkFunction* v)
{
    Holder h;
    VU src;
    src.lo = (unsigned __int64)v;
    src.hi = h.field08;
    self->Flags = (self->Flags & ~0x10u) | 0xFu;
    self->value = src;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_ThunkFunction

// @f4 0x14219a250
namespace ns_Scaleform_ArrayBase_Pop_AS3_Obj_All {
namespace Scaleform {
namespace GFx { namespace AS3 { class XMLParser { public: enum Kind { kNone }; }; } }
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH_POD {};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH {
    void Resize(size_t newSize);
    T* Data;
    size_t Size;
    SizePolicy Policy;
    void* pHeap;
};
template <class ArrayDataT>
class ArrayBase {
public:
    typedef GFx::AS3::XMLParser::Kind ValueType;
    ValueType Pop();
    ArrayDataT Data;
};
}

using namespace Scaleform;
typedef GFx::AS3::XMLParser::Kind XKind;
typedef ArrayDataDH<XKind, AllocatorDH_POD<XKind, 2>, ArrayDefaultPolicy> KindArrayData;

// src: PC_PDB_2019 0x14219a250
template <>
XKind ArrayBase<KindArrayData>::Pop() {
    XKind t = Data.Data[Data.Size - 1];
    Data.Resize(Data.Size - 1);
    return t;
}
}   // namespace ns_Scaleform_ArrayBase_Pop_AS3_Obj_All

// @f4 0x14219a580
namespace ns_Scaleform_GFx_AS3_InstanceTraits_UserDefined_PreInit {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8(void*, void*);
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};


void* Scaleform_GFx_AS3_InstanceTraits_UserDefined_PreInit(Object* apArg1, void* apArg2, Object2* apArg3)
{
    apArg1->vf8(apArg2, apArg3->m10);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_UserDefined_PreInit

// @f4 0x14219a7a0
namespace ns_Scaleform_ArrayBase_PushBack_AS3_Obj_All {
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_Obj_All_3(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_PushBack_AS3_Obj_All(int64_t *argument1,int64_t *argument2)
{
  int64_t *value1;
  int64_t value2;

  Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_Obj_All_3((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = (int64_t *)(*argument1 + (argument1[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *argument2;
    *value1 = value2;
    if (value2 != 0) {
      *(uint32_t *)(value2 + 0x20) = *(int *)(value2 + 0x20) + 1U & 0x8fbfffff;
    }
  }
  return;
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_AS3_Obj_All

// @f4 0x14219a800
namespace ns_Scaleform_ArrayBase_PushBack_AS3_Obj_All_2 {
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_Obj_All_5(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_PushBack_AS3_Obj_All_2(int64_t *argument1,int64_t *argument2)
{
  int64_t *value1;
  int64_t value2;

  Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_Obj_All_5((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = (int64_t *)(*argument1 + (argument1[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *argument2;
    *value1 = value2;
    if (value2 != 0) {
      *(uint32_t *)(value2 + 0x20) = *(int *)(value2 + 0x20) + 1U & 0x8fbfffff;
    }
  }
  return;
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_AS3_Obj_All_2

// @f4 0x14219a880
namespace ns_Scaleform_ArrayBase_PushBack_AS3_Obj_All_3 {
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_Obj_All(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_PushBack_AS3_Obj_All_3(int64_t *argument1,int64_t *argument2)
{
  int *value1;
  int64_t *value2;
  int64_t value3;

  Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_Obj_All((uint64_t)(argument1), (uint64_t)(argument1[3]), (uint64_t)(argument1[1] + 1));
  value2 = (int64_t *)(*argument1 + (argument1[1] * 3 + -3) * 8);
  if (value2 != (int64_t *)0x0) {
    value3 = *argument2;
    *value2 = value3;
    value1 = (int *)(value3 + 0x18);
    *value1 = *value1 + 1;
    value2[1] = argument2[1];
    *(int *)(value2 + 2) = (int)argument2[2];
  }
  return;
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_AS3_Obj_All_3

// @f4 0x14219a8e0
namespace ns_Scaleform_ArrayBase_PushBack_AS3_Obj_All_4 {
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_Obj_All_2(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_PushBack_AS3_Obj_All_4(int64_t *argument1,int64_t *argument2)
{
  int64_t *value1;
  int64_t value2;

  Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_Obj_All_2((uint64_t)(argument1), (uint64_t)(argument1[3]), (uint64_t)(argument1[1] + 1));
  value1 = (int64_t *)(*argument1 + (argument1[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *argument2;
    *value1 = value2;
    if (value2 != 0) {
      *(uint32_t *)(value2 + 0x20) = *(int *)(value2 + 0x20) + 1U & 0x8fbfffff;
    }
  }
  return;
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_AS3_Obj_All_4

// @f4 0x14219a940
namespace ns_Scaleform_ArrayBase_PushBack_AS3_Obj_All_5 {
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_Obj_All_4(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_PushBack_AS3_Obj_All_5(int64_t *argument1,int64_t *argument2)
{
  int64_t *value1;
  int64_t value2;

  Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_Obj_All_4((uint64_t)(argument1), (uint64_t)(argument1[3]), (uint64_t)(argument1[1] + 1));
  value1 = (int64_t *)(*argument1 + (argument1[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *argument2;
    *value1 = value2;
    if (value2 != 0) {
      *(uint32_t *)(value2 + 0x20) = *(int *)(value2 + 0x20) + 1U & 0x8fbfffff;
    }
  }
  return;
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_AS3_Obj_All_5

// @f4 0x14219a9a0
namespace ns_Scaleform_ArrayBase_PushBack_Scaleform_GFx_AS3_XMLParser_Kind {
struct Object_14219a9a0 {
    uint32_t* data;
    uint64_t count;
    uint64_t capacity;
    void* allocator;
};

void Scaleform_ArrayDataBase_Reserve_AS3_Obj_All_4(Object_14219a9a0* array, void* allocator, uint64_t newCapacity);

void Scaleform_ArrayBase_PushBack_Scaleform_GFx_AS3_XMLParser_Kind(Object_14219a9a0* array, const uint32_t* value)
{
    uint64_t count = array->count;
    const uint32_t* valuePtr = value;
    void* allocator = array->allocator;
    uint64_t newCount = count + 1;

    if (newCount < count) {
        if (newCount < array->capacity / 2)
            Scaleform_ArrayDataBase_Reserve_AS3_Obj_All_4(array, allocator, newCount);
    } else {
        if (newCount > array->capacity)
            Scaleform_ArrayDataBase_Reserve_AS3_Obj_All_4(array, allocator, newCount + newCount / 4);
    }

    array->count = newCount;
    array->data[newCount - 1] = *valuePtr;
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_Scaleform_GFx_AS3_XMLParser_Kind

// @f4 0x14219aa10
namespace ns_Scaleform_ArrayData_PushBack_AS3_Obj_All {
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_Obj_All_3(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayData_PushBack_AS3_Obj_All(int64_t *argument1,int64_t *argument2)
{
  int64_t *value1;
  int64_t value2;

  Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_Obj_All_3((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = (int64_t *)(*argument1 + (argument1[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *argument2;
    *value1 = value2;
    if (value2 != 0) {
      *(uint32_t *)(value2 + 0x20) = *(int *)(value2 + 0x20) + 1U & 0x8fbfffff;
    }
  }
  return;
}
}   // namespace ns_Scaleform_ArrayData_PushBack_AS3_Obj_All

// @f4 0x14219aa70
namespace ns_Scaleform_ArrayData_PushBack_AS3_Obj_All_2 {
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_Obj_All_5(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayData_PushBack_AS3_Obj_All_2(int64_t *argument1,int64_t *argument2)
{
  int64_t *value1;
  int64_t value2;

  Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_Obj_All_5((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = (int64_t *)(*argument1 + (argument1[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *argument2;
    *value1 = value2;
    if (value2 != 0) {
      *(uint32_t *)(value2 + 0x20) = *(int *)(value2 + 0x20) + 1U & 0x8fbfffff;
    }
  }
  return;
}
}   // namespace ns_Scaleform_ArrayData_PushBack_AS3_Obj_All_2

// @f4 0x14219aad0
namespace ns_Scaleform_ArrayDataDH_PushBack_Scaleform_Pair_Scaleform_GFx_AS3_Value_u_long {
typedef uint64_t code_t(...);

struct ArrayData
{
    void *data;         // +0x0
    uint64_t size;      // +0x8
    uint64_t capacity;  // +0x10
    void *allocator;    // +0x18
};

void Scaleform_ArrayDataBase_Reserve_AS3_Obj_All_3(int64_t *a1, int64_t *a2, int64_t);

void Scaleform_ArrayDataDH_PushBack_Scaleform_Pair_Scaleform_GFx_AS3_Value_u_long(ArrayData *arr, uint64_t *value)
{
    uint64_t newSize = arr->size;
    uint64_t *item = value;
    void *allocator = arr->allocator;
    newSize++;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    if (newSize < arr->size)
    {
        if (newSize >= (arr->capacity >> 1)) goto done;
        Scaleform_ArrayDataBase_Reserve_AS3_Obj_All_3((int64_t *)arr, (int64_t *)allocator, (int64_t)newSize);
    }
    else
    {
        if (newSize <= arr->capacity) goto done;
        uint64_t growSize = (newSize >> 2) + newSize;
        Scaleform_ArrayDataBase_Reserve_AS3_Obj_All_3((int64_t *)arr, (int64_t *)allocator, (int64_t)growSize);
    }
done:
    arr->size = newSize;
    uint64_t *slot = (uint64_t *)((int64_t)arr->data + -0x10 + (int64_t)(newSize * 0x10));
    if (slot != (uint64_t *)0)
    {
        *slot = *item;
        slot[1] = item[1];
    }
    return;
}
}   // namespace ns_Scaleform_ArrayDataDH_PushBack_Scaleform_Pair_Scaleform_GFx_AS3_Value_u_long

// @f4 0x14219ab50
namespace ns_Scaleform_ArrayDataDH_PushBack_AS3_Obj_All {
// Scaleform array storage (SF_Array.h): appending one element.

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char UByte;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

class RefCountNTSImpl
{
public:
    void Release() const;
};

template <class C>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    C* pObject;
};

template <class T, int SID = 2>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Construct(void* p) { ::new (p) T(); }
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = (UByte*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void Destruct(T* p) { p->~T(); }
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

template <class T, int SID = 2>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Construct(void* p) { ::new (p) T(); }
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = (UByte*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void Destruct(T* p) { p->~T(); }
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

template <class T, int SID = 2>
struct AllocatorDH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Construct(void* p) {}
    static void Construct(void* p, const T& source) { *(T*)p = source; }
    static void ConstructArray(void*, UPInt) {}
    static void Destruct(T*) {}
    static void DestructArray(T*, UPInt) {}
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
};

template <class T, int SID = 2>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Construct(void* p) { ::new (p) T(); }
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = (UByte*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void Destruct(T* p) { p->~T(); }
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;
    typedef Allocator AllocatorType;

    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity < Policy.GetMinCapacity())
            newCapacity = Policy.GetMinCapacity();

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }

    const void* pHeap;
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::BaseType::ValueType ValueType;

    void Clear() { Data.ResizeNoConstruct(&Data, 0); }

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    void RemoveMultipleAt(UPInt index, UPInt num)
    {
        if (Data.Size == num)
        {
            Clear();
        }
        else
        {
            ArrayData::AllocatorType::DestructArray(Data.Data + index, num);
            ArrayData::AllocatorType::CopyArrayForward(Data.Data + index, Data.Data + index + num, Data.Size - num - index);
            Data.Size -= num;
        }
    }

    ArrayData Data;
};

namespace GFx { namespace AS3 {
class Value;
namespace Impl {
template <class T1, class T2, class T3>
struct Triple
{
    T1 First;
    T2 Second;
    T3 Third;
};
} } }

// src: PC_PDB_2019 0x14219ab50
template void ArrayDataDH<GFx::AS3::Impl::Triple<double, const GFx::AS3::Value*, unsigned long>, AllocatorDH<GFx::AS3::Impl::Triple<double, const GFx::AS3::Value*, unsigned long>, 2>, ArrayDefaultPolicy>::PushBack(const GFx::AS3::Impl::Triple<double, const GFx::AS3::Value*, unsigned long>& val);

}
}   // namespace ns_Scaleform_ArrayDataDH_PushBack_AS3_Obj_All

// @f4 0x14219abe0
namespace ns_Scaleform_ArrayDataDH_PushBack_AS3_Obj_All_2 {
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_Obj_All(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayDataDH_PushBack_AS3_Obj_All(int64_t *argument1,int64_t *argument2)
{
  int *value1;
  int64_t *value2;
  int64_t value3;

  Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_Obj_All((uint64_t)(argument1), (uint64_t)(argument1[3]), (uint64_t)(argument1[1] + 1));
  value2 = (int64_t *)(*argument1 + (argument1[1] * 3 + -3) * 8);
  if (value2 != (int64_t *)0x0) {
    value3 = *argument2;
    *value2 = value3;
    value1 = (int *)(value3 + 0x18);
    *value1 = *value1 + 1;
    value2[1] = argument2[1];
    *(int *)(value2 + 2) = (int)argument2[2];
  }
  return;
}
}   // namespace ns_Scaleform_ArrayDataDH_PushBack_AS3_Obj_All_2

// @f4 0x14219ac40
namespace ns_Scaleform_ArrayDataDH_PushBack_AS3_Obj_All_3 {
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_Obj_All_2(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayDataDH_PushBack_AS3_Obj_All_2(int64_t *argument1,int64_t *argument2)
{
  int64_t *value1;
  int64_t value2;

  Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_Obj_All_2((uint64_t)(argument1), (uint64_t)(argument1[3]), (uint64_t)(argument1[1] + 1));
  value1 = (int64_t *)(*argument1 + (argument1[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *argument2;
    *value1 = value2;
    if (value2 != 0) {
      *(uint32_t *)(value2 + 0x20) = *(int *)(value2 + 0x20) + 1U & 0x8fbfffff;
    }
  }
  return;
}
}   // namespace ns_Scaleform_ArrayDataDH_PushBack_AS3_Obj_All_3

// @f4 0x14219aca0
namespace ns_Scaleform_ArrayDataDH_PushBack_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_XML {
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_Obj_All_4(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayDataDH_PushBack_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_XML(int64_t *argument1,int64_t *argument2)
{
  int64_t *value1;
  int64_t value2;

  Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_Obj_All_4((uint64_t)(argument1), (uint64_t)(argument1[3]), (uint64_t)(argument1[1] + 1));
  value1 = (int64_t *)(*argument1 + (argument1[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *argument2;
    *value1 = value2;
    if (value2 != 0) {
      *(uint32_t *)(value2 + 0x20) = *(int *)(value2 + 0x20) + 1U & 0x8fbfffff;
    }
  }
  return;
}
}   // namespace ns_Scaleform_ArrayDataDH_PushBack_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_XML

// @f4 0x14219ad00
namespace ns_Scaleform_ArrayDataDH_PushBack_Scaleform_GFx_AS3_XMLParser_Kind {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace GFx { namespace AS3 { namespace XMLParser { enum Kind {}; } } }

    template<class T, int SID>
    struct AllocatorDH_POD
    {
        static void Construct(void* p, const T& source)
        {
            *static_cast<T*>(p) = source;
        }

        static void ConstructArray(void*, UPInt)
        {
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x14219ad00
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }

        const MemoryHeap* pHeap;
    };

    template void ArrayDataDH<GFx::AS3::XMLParser::Kind, AllocatorDH_POD<GFx::AS3::XMLParser::Kind, 2>, ArrayDefaultPolicy>::PushBack(GFx::AS3::XMLParser::Kind const& val);
}
}   // namespace ns_Scaleform_ArrayDataDH_PushBack_Scaleform_GFx_AS3_XMLParser_Kind

// @f4 0x14219ad70
namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_PushBack {
struct Node {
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
};

void Scaleform_ArrayDataDH_PushBack_Scaleform_GFx_AS3_Value(void* state);
void Scaleform_HashSetBase_Set_AS3_Obj_All(void* context, void* source, void** item);

void Scaleform_GFx_AS3_Impl_SparseArray_PushBack(Node* node, void* arg)
{
    void* current = (void*)node->unk00;

    if (current == (void*)node->unk40)
    {
        Scaleform_ArrayDataDH_PushBack_Scaleform_GFx_AS3_Value((char*)node + 0x38);
    }
    else
    {
        void* local[2];
        local[1] = arg;
        void** item = &local[0];
        void* spare = (char*)node + 0x10;
        *(void**)spare = current;
        local[0] = spare;
        Scaleform_HashSetBase_Set_AS3_Obj_All((char*)node + 0x58, (void*)node->unk60, item);
    }

    node->unk00++;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_PushBack

// @f4 0x14219adc0
namespace ns_Scaleform_GFx_AS3_XMLParser_PushNodeKind {
struct Object_14219a9a0;

struct Object_14219adc0 {
    uint32_t* data;
    uint64_t count;
    uint64_t capacity;
    void* allocator;
};

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    Object_14219adc0 array;
};
void Scaleform_ArrayDataBase_Reserve_AS3_Obj_All_4(Object_14219a9a0*,void*,uint64_t);

void Scaleform_GFx_AS3_XMLParser_PushNodeKind(Owner* owner, uint32_t value)
{
    Object_14219adc0* array = &owner->array;
    uint64_t count = array->count;
    void* allocator = array->allocator;
    uint64_t newCount = count + 1;
    if (newCount < count) {
        if (newCount < array->capacity / 2)
            Scaleform_ArrayDataBase_Reserve_AS3_Obj_All_4((Object_14219a9a0*)array, allocator, newCount);
    } else {
        if (newCount > array->capacity)
            Scaleform_ArrayDataBase_Reserve_AS3_Obj_All_4((Object_14219a9a0*)array, allocator, newCount + newCount / 4);
    }
    array->count = newCount;
    array->data[newCount - 1] = value;
}
}   // namespace ns_Scaleform_GFx_AS3_XMLParser_PushNodeKind

// @f4 0x14219ae30
namespace ns_Scaleform_GFx_AS3_Instances_FunctionBase_PushResult {
struct Record;
void Scaleform_GFx_AS3_Value_AddRefWeakRef(Record*);

namespace Scaleform { namespace GFx { namespace AS3 {

// src: PC_PDB_2019 Scaleform::GFx::AS3::Value
class Value
{
public:
    struct VU_14219ae30
    {
        unsigned __int64 first;
        unsigned __int64 second;
    };

    // src: PC_PDB_2019 Scaleform::GFx::AS3::Value
    Value(const Value& other) throw()
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if ((int)(other.Flags & 0x1f) > 9)
            other.AddRef();
    }

    // src: PC_PDB_2019 0x1420b5ef0
    bool IsWeakRef() const
    {
        return ((Flags >> 9) & 1) != 0;
    }

    unsigned long Flags;
    void* Bonus;
    VU_14219ae30 value;

private:
    // src: PC_PDB_2019 0x14207da40
    void AddRef() const
    {
        if (IsWeakRef())
            Scaleform_GFx_AS3_Value_AddRefWeakRef((Record*)this);
        else
            AddRefInternal();
    }

    // src: PC_PDB_2019 0x14207dae0
    void AddRefInternal() const;
};

struct ValueStack
{
    char pad00[0x40];
    Value* pCurrent;

    void Push(const Value& v)
    {
        ++pCurrent;
        ::new(pCurrent) Value(v);
    }
};

struct VM_14219ae30
{
    char pad00[0x80];
    ValueStack* stack;
};

namespace Instances {

// src: PC_PDB_2019 Scaleform::GFx::AS3::Instances::FunctionBase
class FunctionBase
{
protected:
    void PushResult(Value& value) const;

private:
    char pad00[0x28];
    VM_14219ae30* vm;
};

// src: PC_PDB_2019 0x14219ae30
void FunctionBase::PushResult(Value& value) const
{
    vm->stack->Push(value);
}

}
}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_FunctionBase_PushResult

// @f4 0x14219ae90
namespace ns_Scaleform_GFx_AS3_VM_PushResult {
struct Record {
    uint32_t flags;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Recorder {
    uint8_t unk00[0x40];
    Record* writePos;
};

void Scaleform_GFx_AS3_Value_AddRefWeakRef(Record* record);
void Scaleform_GFx_AS3_Value_AddRefInternal(Record* record);

void Scaleform_GFx_AS3_VM_PushResult(Recorder* recorder, Record* record)
{
    ++recorder->writePos;
    Record* dest = recorder->writePos;
    if (dest == 0)
        return;

    dest->flags = record->flags;
    dest->unk08 = record->unk08;
    dest->unk10 = record->unk10;
    dest->unk18 = record->unk18;

    uint32_t flags = record->flags;
    int32_t kind = (int32_t)(flags & 0x1f);
    if (kind > 9) {
        uint8_t upper = (uint8_t)(flags >> 9);
        if (upper & 1)
            return Scaleform_GFx_AS3_Value_AddRefWeakRef(record);
        return Scaleform_GFx_AS3_Value_AddRefInternal(record);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VM_PushResult

// @f4 0x14219aee0
namespace ns_Scaleform_DelegatedFile_Read {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
};


void Scaleform_DelegatedFile_Read(Object* apArg1)
{
    apArg1->m10->vf10();
}
}   // namespace ns_Scaleform_DelegatedFile_Read

// @f4 0x14219aef0
namespace ns_Scaleform_AllocatorBaseLH_328_Realloc {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;

void Scaleform_AllocatorBaseLH_328_Realloc(uint64_t argument1,uint64_t argument2)
{
                     ((Callback3V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x58)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(argument1), (uint64_t)(argument2));
  return;
}
}   // namespace ns_Scaleform_AllocatorBaseLH_328_Realloc

// @f4 0x14219af10
namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_RegisterClassInfoTable {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14219af10
typedef __int64 ptrdiff_t;
extern "C" size_t strlen(const char* text);
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
inline void*   operator new        (Scaleform::UPInt n, void *ptr)   ;
inline void    operator delete     (void *ptr, void *ptr2)           ;
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<class T>
class AtomicValueBase
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<typename T>
class ConstructorPagedMovCC : public ConstructorMov<T>
{
};
}
namespace Scaleform {
class String
{
public:
    static UPInt __stdcall BernsteinHashFunction(const void* pdataIn, UPInt size, UPInt seed = 5381);
};
class StringDataPtr
{
};
}
namespace Scaleform {
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
public:
    template<class CRef>
    inline void Add(void* pmemAddr, const CRef& key)
    {
        UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }
    void CheckExpand(void* pmemAddr);
private:
    template<class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue)
    {
        CheckExpand(pmemAddr);
        hashValue &= pTable->SizeMask;
        pTable->EntryCount++;
        SPInt   index        = hashValue;
        Entry*  naturalEntry = &(E(index));
        if (naturalEntry->IsEmpty())
        {
            new (naturalEntry) Entry(key, -1);
        }
        else
        {
            SPInt blankIndex = index;
            do {
                blankIndex = (blankIndex + 1) & pTable->SizeMask;
            } while(!E(blankIndex).IsEmpty());
            Entry*  blankEntry = &E(blankIndex);
            if (naturalEntry->GetCachedHash(pTable->SizeMask) == (UPInt)index)
            {
                new (blankEntry) Entry(*naturalEntry);
                naturalEntry->Value       = key;
                naturalEntry->NextInChain = blankIndex;
            }
            else
            {
                SPInt collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
                for (;;)
                {
                    Entry*  e = &E(collidedIndex);
                    if (e->NextInChain == index)
                    {
                        new (blankEntry) Entry(*naturalEntry);
                        e->NextInChain = blankIndex;
                        break;
                    }
                    collidedIndex = e->NextInChain;
                }
                naturalEntry->Value       = key;
                naturalEntry->NextInChain = -1;
            }
        }
        naturalEntry->SetCachedHash(hashValue);
    }
    Entry& E(UPInt index);
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };
    TableType*  pTable;
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> BaseType;
    template<class CRef>
    inline void Add(const CRef& key)
    {
        BaseType::Add(this, key);
    }
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
    C   First;
    U   Second;
    struct NodeRef
    {
        const C*   pFirst;
        const U*   pSecond;
        NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) { }
        inline UPInt GetHash() const            { return HashF()(*pFirst); }
    };
     HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond)  { }
    struct NodeHashF
    {
        template<class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetNodeEntry
{
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    SPInt NextInChain;
    C     Value;
    HashsetCachedNodeEntry(const C& key, SPInt next);
    bool    IsEmpty() const            ;
    UPInt   GetCachedHash(UPInt maskValue) const  ;
    void    SetCachedHash(UPInt hashValue)        ;
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
public:
    Container   mHash;
public:
    inline void    Add(const C& key, const U& value)
    {
        typename HashNode::NodeRef e(key, value);
        mHash.Add(e);
    }
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
enum PickType { PickValue };
template <typename T>
class Pickable
{
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx {
class   ASStringManager;
struct ASStringNode
{
};
struct ASStringNodeHolder
{
};
class ASConstString : protected ASStringNodeHolder
{
};
class ASString : public ASConstString
{
};
}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class VM;
template <typename T>
class SPtr
{
};
namespace ClassTraits
{
    class Traits;
}
struct TypeInfo
{
    const char* GetName() const { return Name; }
    UInt32              Flags;
    UInt16              InstanceSize;
    UInt16              ClassMethodNum;
    UInt16              ClassMemberNum;
    const char*         Name;
};
struct ThunkInfo;
struct ClassInfo
{
    const TypeInfo*     Type;
    const char* GetName() const { return Type->GetName(); }
};
namespace Abc
{
    typedef SInt32 SInd;
    class MiInd
    {
    };
}
}}}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix4x4;
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
    typedef Matrix3x4<float> Matrix3F;
}}
namespace Scaleform {
namespace GFx {
    typedef Scaleform::Double Double;
}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Traits;
class WeakProxy;
namespace Instances
{
    class Function;
    class ThunkFunction;
}
namespace Instances {
    namespace fl
    {
        class Namespace;
    }
}
namespace InstanceTraits
{
    class Traits;
}
class Value
{
};
template <int Stat> class RefCountCollector;
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
public:
    typedef class RefCountCollector<Stat> Collector;
    typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild );
private:
    enum States
    {
        State_InUse     = 0,
        State_InCycle   = 1,
        State_Garbage   = 2,
        State_Root      = 3,
        State_Removed   = 4,
        State_TempInUse = 5
    };
    union
    {
        mutable Collector*            _pRCC;
        mutable UPInt                 pRCCRaw;
    };
    union
    {
        mutable const RefCountBaseGC* pNext;
        mutable const RefCountBaseGC* pNextRoot;
    };
    union
    {
        mutable const RefCountBaseGC* pPrev;
        mutable const RefCountBaseGC* pPrevRoot;
    };
    mutable UInt32                    RefCount;
private:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat>
{
};
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class NamespaceInfo
{
};
class NamespaceSetInfo
{
};
enum MultinameKindBits
{
    MN_NS_Mask      = 0x03,
    MN_NS_Qualified = 0x00,
    MN_NS_Runtime   = 0x01,
    MN_NS_Multi     = 0x02,
    MN_NameLate     = 0x04,
    MN_Attr         = 0x08
};
class Multiname
{
};
class StringView
{
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class MethodInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasCode : public HasTraits
{
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class SlotInfo
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object : public GASRefCountBase
{
public:
    struct DynAttrsKey
    {
        struct HashFunctor
        {
        };
    };
    typedef HashLH<DynAttrsKey, Value, DynAttrsKey::HashFunctor> DynAttrsType;
protected:
    struct UserDataHolder : public NewOverrideBase<StatMV_VM_Instance_Mem>
    {
    };
private:
    SPtr<Traits>    pTraits;
    DynAttrsType    DynAttrs;
    UserDataHolder* pUserDataHolder;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Slots
{
};
class Traits : public GASRefCountBase, public Slots
{
};
namespace ClassTraits
{
    class Traits : public AS3::Traits
    {
    };
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
    };
    class CTraits : public Traits
    {
    };
}
class Instance : public AS3::Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Object : public Instance
    {
    };
}}
namespace InstanceTraits { namespace fl
{
    class Object : public CTraits
    {
    };
}}
namespace ClassTraits { namespace fl
{
    class Object : public Traits
    {
    };
}}
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class GlobalObject : public Instances::fl::Object
    {
    };
    struct ConstStringKey
    {
        const char *pChar;
        ConstStringKey(const char *pc)
        {
            pChar = pc;
        }
    };
    class ConstStringHashFn
    {
    public:
        size_t  operator()(const ConstStringKey& data) const
        {
            size_t  size = strlen(data.pChar);
            return String::BernsteinHashFunction(data.pChar, size);
        }
    };
    template <class U>
    class ConstStringHash : public Hash<ConstStringKey, U, ConstStringHashFn, AllocatorGH<ConstStringKey, Mem_Stat> > {};
    class GlobalObjectCPP : public GlobalObject
    {
    public:
        void RegisterClassInfoTable(const ClassInfo* table[]);
    private:
        ConstStringHash<const ClassInfo*> CIRegistrationHash;
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    void GlobalObjectCPP::RegisterClassInfoTable(const ClassInfo* table[])
    {
        for (unsigned i = 0; table[i] != 0; ++i)
            CIRegistrationHash.Add(table[i]->GetName(), table[i]);
    }
}}
}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_RegisterClassInfoTable

// @f4 0x14219afa0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_Function_RegisterSlots {
namespace Scaleform {

template <class T>
class Pickable {
public:
    T* pV;
    Pickable(T* p) : pV(p) {
        if (pV) {
            pV->AddRef();
        }
    }
};

namespace GFx {

struct ASStringManager;

struct ASStringNode {
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned int RefCount;
    unsigned int HashFlags;
    unsigned int Size;

    void ReleaseNode() throw();
    void Release() throw() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

class ASString {
public:
    ASStringNode* pNode;
    ASString(ASStringNode* node) throw() : pNode(node) {
        ++pNode->RefCount;
    }
    ~ASString() throw() {
        pNode->Release();
    }
};

struct ASStringManager {
    ASStringNode* CreateConstStringNode(const char* pchar, unsigned __int64 length, unsigned long flags) throw();
};

namespace AS3 {

class StringManager {
public:
    char pad00[0x208];
    ASStringManager* pASStringManager;
};

class AbsoluteIndex {
public:
    __int64 Index;
    explicit AbsoluteIndex(__int64 idx) : Index(idx) {}
};

class SlotInfo {
public:
    enum BindingType {
        BT_Unknown = 0,
        BT_Object = 4
    };
};

struct ClassInfo {
    char pad[0x40];
};

struct ThunkInfo {
    void* Method;
    void* ResultType;
    const char* Name;
    const char* NamespaceName;
    unsigned __int64 ArgInfo1;
    unsigned __int64 ArgInfo2;
};

namespace ClassTraits {
class Traits;
}

namespace Instances {
namespace fl {

class Namespace {
public:
    char pad00[0x20];
    mutable unsigned int RefCount;
    void AddRef() const {
        RefCount = (RefCount + 1) & 0x8fbfffff;
    }
};

} // namespace fl
} // namespace Instances

class VM {
public:
    char pad00[0x10];
    StringManager* pStringManager;
    char pad18[0x1a8 - 0x18];
    const Instances::fl::Namespace* PublicNamespace;
    char pad1b0[0x1d8 - 0x1b0];
    const ClassTraits::Traits* TraitsObject;

    StringManager& GetStringManager() const { return *pStringManager; }
    const Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace; }
    const ClassTraits::Traits* GetClassTraitsObject() const { return TraitsObject; }
};

class Traits {
public:
    char pad00[0x80];
    VM* pVM;

    VM& GetVM() const { return *pVM; }

protected:
    void AddSlotCPP(
        const ASString& name,
        Pickable<const Instances::fl::Namespace> ns,
        const ClassTraits::Traits* tr,
        SlotInfo::BindingType bt,
        AbsoluteIndex idx,
        bool isConst) throw();

    void Add2VT(const ClassInfo& ci, const ThunkInfo& func) throw();
};

namespace InstanceTraits {

class Traits : public AS3::Traits {
};

class CTraits : public Traits {
};

class Function : public CTraits {
private:
    void RegisterSlots();
};

} // namespace InstanceTraits
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern "C" {
extern const Scaleform::GFx::AS3::ClassInfo Scaleform_GFx_AS3_fl_FunctionCI;
extern const Scaleform::GFx::AS3::ThunkInfo Scaleform_GFx_AS3_InstanceTraits_Function_f[3];
}

// src: PC_PDB_2019 0x14219afa0
void Scaleform::GFx::AS3::InstanceTraits::Function::RegisterSlots()
{
    const ClassTraits::Traits* tr = GetVM().GetClassTraitsObject();
    Pickable<const Instances::fl::Namespace> ns(&GetVM().GetPublicNamespace());
    AddSlotCPP(
        ASString(GetVM().GetStringManager().pASStringManager->CreateConstStringNode("prototype", 9, 0)),
        ns,
        tr,
        SlotInfo::BT_Object,
        AbsoluteIndex(0x40),
        false);

    for (unsigned __int64 i = 0; i < 3; ++i) {
        Add2VT(Scaleform_GFx_AS3_fl_FunctionCI, Scaleform_GFx_AS3_InstanceTraits_Function_f[i]);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_Function_RegisterSlots

// @f4 0x14219c040
namespace ns_Scaleform_ArrayDataBase_Reserve_AS3_Obj_All_3 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheapAddr)->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
class Value;
}
}
}

namespace Scaleform {
template <class F, class S>
struct Pair
{
    F First;
    S Second;
};
}

namespace Scaleform {
// src: PC_PDB_2019 0x14219c040
template <>
void ArrayDataBase<Scaleform::Pair<const Scaleform::GFx::AS3::Value*, unsigned long>, AllocatorDH<Scaleform::Pair<const Scaleform::GFx::AS3::Value*, unsigned long>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorDH<Scaleform::Pair<const Scaleform::GFx::AS3::Value*, unsigned long>, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Pair<const Scaleform::GFx::AS3::Value*, unsigned long>*)Allocator::Realloc(Data, sizeof(Scaleform::Pair<const Scaleform::GFx::AS3::Value*, unsigned long>) * newCapacity);
        } else {
            Data = (Scaleform::Pair<const Scaleform::GFx::AS3::Value*, unsigned long>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Pair<const Scaleform::GFx::AS3::Value*, unsigned long>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_AS3_Obj_All_3

// @f4 0x14219c0e0
namespace ns_Scaleform_ArrayDataBase_Reserve_AS3_Obj_All_4 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class T, int SID = 2>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

}

namespace Scaleform { namespace GFx { namespace AS3 { class Value; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Impl {
template <class P0, class P1, class P2>
class Triple
{
public:
    char pad[24];
};
}}}}
namespace Scaleform {

// src: PC_PDB_2019 0x14219c0e0
template void ArrayDataBase<GFx::AS3::Impl::Triple<double, const GFx::AS3::Value*, unsigned long>, AllocatorDH<GFx::AS3::Impl::Triple<double, const GFx::AS3::Value*, unsigned long>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity);

}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_AS3_Obj_All_4

// @f4 0x14219c190
namespace ns_Scaleform_ArrayDataBase_Reserve_AS3_Obj_All_5 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class T, int SID = 2>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

}

namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class Value; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Impl {
template <class P0, class P1, class P2>
class Triple
{
public:
    char pad[24];
};
}}}}
namespace Scaleform {

// src: PC_PDB_2019 0x14219c190
template void ArrayDataBase<GFx::AS3::Impl::Triple<GFx::ASString, const GFx::AS3::Value*, unsigned long>, AllocatorDH<GFx::AS3::Impl::Triple<GFx::ASString, const GFx::AS3::Value*, unsigned long>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity);

}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_AS3_Obj_All_5

// @f4 0x14219c240
namespace ns_Scaleform_ArrayDataBase_Reserve_AS3_Obj_All_6 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheapAddr)->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <class T>
class SPtr
{
    T* pObject;
};

namespace Instances {
namespace fl {
class Namespace;
}
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x14219c240
template <>
void ArrayDataBase<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>, AllocatorDH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorDH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>) * newCapacity);
        } else {
            Data = (Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_AS3_Obj_All_6

// @f4 0x14219c2f0
namespace ns_Scaleform_ArrayDataBase_Reserve_AS3_Obj_All_7 {
namespace Scaleform {
	typedef unsigned __int64 UPInt;

	struct AllocInfo {
		unsigned StatId;
		AllocInfo(unsigned statId = 0) : StatId(statId) {}
	};

	class MemoryHeap {
	public:
		virtual void v0();
		virtual void v1();
		virtual void v2();
		virtual void v3();
		virtual void v4();
		virtual void v5();
		virtual void v6();
		virtual void v7();
		virtual void v8();
		virtual void v9();
		virtual void v10();
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
		virtual void v13();
		virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
	};
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
	class Memory {
	public:
		static void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(thisPtr, size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
		static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
	};

	template <int Stat>
	class AllocatorBaseLH {
	public:
		static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(Stat)); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; } template <class T> class SPtr { public: T* pObject; }; } }

	template <class T, int Stat>
	struct AllocatorLH : AllocatorBaseLH<Stat> {
		static bool IsMovable() { return true; }
	};

	struct ArrayDefaultPolicy {
		UPInt Capacity;
		UPInt GetMinCapacity() const { return 0; }
		UPInt GetGranularity() const { return 4; }
		bool NeverShrinking() const { return false; }
		UPInt GetCapacity() const { return Capacity; }
		void SetCapacity(UPInt capacity) { Capacity = capacity; }
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase {
		T* Data;
		UPInt Size;
		SizePolicy Policy;

		void Reserve(const void* pheapAddr, UPInt newCapacity);
	};

	// src: PC_PDB_2019 0x14219c2f0
	template <>
	void ArrayDataBase<GFx::AS3::SPtr<GFx::AS3::ClassTraits::Traits>, AllocatorLH<GFx::AS3::SPtr<GFx::AS3::ClassTraits::Traits>, 2>, ArrayDefaultPolicy >::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		typedef AllocatorLH<GFx::AS3::SPtr<GFx::AS3::ClassTraits::Traits>, 2> Alloc;
		if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
			return;
		if (newCapacity < Policy.GetMinCapacity())
			newCapacity = Policy.GetMinCapacity();
		if (newCapacity == 0) {
			if (Data) {
				Alloc::Free(Data);
				Data = 0;
			}
			Policy.SetCapacity(0);
		} else {
			UPInt gran = Policy.GetGranularity();
			UPInt capacity = (newCapacity + gran - 1) / gran * gran;
			if (Data)
				Data = (GFx::AS3::SPtr<GFx::AS3::ClassTraits::Traits>*)Alloc::Realloc(Data, sizeof(GFx::AS3::SPtr<GFx::AS3::ClassTraits::Traits>) * capacity);
			else
				Data = (GFx::AS3::SPtr<GFx::AS3::ClassTraits::Traits>*)Alloc::Alloc(pheapAddr, sizeof(GFx::AS3::SPtr<GFx::AS3::ClassTraits::Traits>) * capacity);
			Policy.SetCapacity(capacity);
		}
	}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_AS3_Obj_All_7

// @f4 0x14219c390
namespace ns_Scaleform_ArrayDataBase_Reserve_AS3_Obj_All_8 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheapAddr)->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <class T>
class SPtr
{
    T* pObject;
};

namespace Instances {
namespace fl {
class XML;
}
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x14219c390
template <>
void ArrayDataBase<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML>, AllocatorDH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorDH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML>, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML>*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML>) * newCapacity);
        } else {
            Data = (Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_AS3_Obj_All_8

// @f4 0x14219c440
namespace ns_Scaleform_ArrayDataBase_Reserve_AS3_Obj_All_9 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Virtual10();
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class XMLAttr;
}
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <class T>
class SPtr
{
    T* pObject;
};
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x14219c440
template <>
void ArrayDataBase<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XMLAttr>, AllocatorLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XMLAttr>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XMLAttr>, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XMLAttr>*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XMLAttr>) * newCapacity);
        } else {
            Data = (Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XMLAttr>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XMLAttr>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_AS3_Obj_All_9

// @f4 0x14219c4e0
namespace ns_Scaleform_ArrayDataBase_Reserve_AS3_Obj_All_10 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorDH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheapAddr)->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
class XMLParser
{
public:
    enum Kind : int;
};
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x14219c4e0
template <>
void ArrayDataBase<Scaleform::GFx::AS3::XMLParser::Kind, AllocatorDH_POD<Scaleform::GFx::AS3::XMLParser::Kind, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorDH_POD<Scaleform::GFx::AS3::XMLParser::Kind, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::AS3::XMLParser::Kind*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::AS3::XMLParser::Kind) * newCapacity);
        } else {
            Data = (Scaleform::GFx::AS3::XMLParser::Kind*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::AS3::XMLParser::Kind) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_AS3_Obj_All_10

// @f4 0x14219c5a0
namespace ns_Scaleform_ArrayBase_Resize_AS3_Obj_All {
struct Object
{
    void** elements;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_All_19(Object* object, Object* other, uint64_t count);

void Scaleform_ArrayBase_Resize_AS3_Obj_All(Object* object, uint64_t count)
{
    uint64_t oldCount = object->count;
    Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_All_19(object, object, count);
    if (count > oldCount)
    {
        void** element = object->elements + oldCount;
        uint64_t remaining = count - oldCount;
        for (; remaining != 0; --remaining)
        {
            if (element)
                *element = nullptr;
            ++element;
        }
    }
}
}   // namespace ns_Scaleform_ArrayBase_Resize_AS3_Obj_All

// @f4 0x14219c690
namespace ns_Scaleform_ArrayData_Resize_AS3_Obj_All_2 {
struct Object
{
    void** elements;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_All_12(Object* object, Object* other, uint64_t count);

void Scaleform_ArrayData_Resize_AS3_Obj_All(Object* object, uint64_t count)
{
    uint64_t oldCount = object->count;
    Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_All_12(object, object, count);
    if (count > oldCount)
    {
        void** element = object->elements + oldCount;
        uint64_t remaining = count - oldCount;
        for (; remaining != 0; --remaining)
        {
            if (element)
                *element = nullptr;
            ++element;
        }
    }
}
}   // namespace ns_Scaleform_ArrayData_Resize_AS3_Obj_All_2

// @f4 0x14219c6f0
namespace ns_Scaleform_ArrayData_Resize_AS3_Obj_All_3 {
struct Object
{
    void** elements;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_All_19(Object* object, Object* other, uint64_t count);

void Scaleform_ArrayData_Resize_AS3_Obj_All_2(Object* object, uint64_t count)
{
    uint64_t oldCount = object->count;
    Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_All_19(object, object, count);
    if (count > oldCount)
    {
        void** element = object->elements + oldCount;
        uint64_t remaining = count - oldCount;
        for (; remaining != 0; --remaining)
        {
            if (element)
                *element = nullptr;
            ++element;
        }
    }
}
}   // namespace ns_Scaleform_ArrayData_Resize_AS3_Obj_All_3

// @f4 0x14219c750
namespace ns_Scaleform_ArrayData_Resize_AS3_Obj_All_4 {
struct Object
{
    void** elements;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_Obj_All_5(Object* object, Object* other, uint64_t count);

void Scaleform_ArrayData_Resize_AS3_Obj_All_3(Object* object, uint64_t count)
{
    uint64_t oldCount = object->count;
    Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_Obj_All_5(object, object, count);
    if (count > oldCount)
    {
        void** element = object->elements + oldCount;
        uint64_t remaining = count - oldCount;
        for (; remaining != 0; --remaining)
        {
            if (element)
                *element = nullptr;
            ++element;
        }
    }
}
}   // namespace ns_Scaleform_ArrayData_Resize_AS3_Obj_All_4

// @f4 0x14219c7b0
namespace ns_Scaleform_ArrayDataDH_Resize_AS3_Obj_All {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;


    template<class T, int SID>
    struct AllocatorDH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }

        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T;
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x14219c7b0
        void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            BaseType::ResizeNoConstruct(pHeap, newSize);
            if (newSize > oldSize)
                Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }

        const MemoryHeap* pHeap;
    };

    template void ArrayDataDH<unsigned long, AllocatorDH<unsigned long, 2>, ArrayDefaultPolicy>::Resize(UPInt newSize);
}
}   // namespace ns_Scaleform_ArrayDataDH_Resize_AS3_Obj_All

// @f4 0x14219c820
namespace ns_Scaleform_ArrayDataDH_Resize_AS3_Obj_All_2 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace GFx { namespace AS3 { namespace XMLParser { enum Kind {}; } } }

    template<class T, int SID>
    struct AllocatorDH_POD
    {
        static void Construct(void* p, const T& source)
        {
            *static_cast<T*>(p) = source;
        }

        static void ConstructArray(void*, UPInt)
        {
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x14219c820
        void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            BaseType::ResizeNoConstruct(pHeap, newSize);
            if (newSize > oldSize)
                Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }

        const MemoryHeap* pHeap;
    };

    template void ArrayDataDH<GFx::AS3::XMLParser::Kind, AllocatorDH_POD<GFx::AS3::XMLParser::Kind, 2>, ArrayDefaultPolicy>::Resize(UPInt newSize);
}
}   // namespace ns_Scaleform_ArrayDataDH_Resize_AS3_Obj_All_2

// @f4 0x14219c890
namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_Resize {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14219c890
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
public:
    static void ConstructArray(void* p, UPInt count);
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy>     BaseType;
    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(pHeap, newSize);
        if(newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    const MemoryHeap* pHeap;
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    void    Clear()                     { Data.Resize(0); }
    void    Resize(UPInt newSize)       ;
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<class C>
class FixedSizeHash
{
};
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
public:
    void Clear();
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
public:
    Container   mHash;
public:
    inline void    Clear() { mHash.Clear(); }
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashDH
    : public Hash<C, U, HashF, AllocatorDH<C, SID>, HashNode, Entry,
                HashSetDH<HashNode, typename HashNode::NodeHashF,
                    typename HashNode::NodeAltHashF, SID, Entry> >
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template <typename T>
class Pickable
{
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx {
class   ASStringManager;
struct ASStringNode
{
};
struct ASStringNodeHolder
{
};
class ASConstString : protected ASStringNodeHolder
{
};
class ASString : public ASConstString
{
};
}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class VM;
namespace ClassTraits
{
    class Traits;
}
namespace Abc
{
    typedef SInt32 SInd;
    class MiInd
    {
    };
    class MbiInd
    {
    };
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Traits;
class WeakProxy;
namespace Instances
{
    class Function;
    class ThunkFunction;
}
namespace Instances {
    namespace fl
    {
        class Namespace;
    }
}
namespace InstanceTraits
{
    class Traits;
}
struct ThunkInfo
{
};
class Value
{
public:
    typedef Double Number;
private:
    union Extra
    {
        Extra() : pWeakProxy(0) {}
        Extra(WeakProxy* v) : pWeakProxy(v) {}
        WeakProxy* pWeakProxy;
    };
    union V1U
    {
        bool VBool;
        SInt32 VInt;
        UInt32 VUInt;
        ASStringNode* VStr;
        Object* VObj;
        Class* VClass;
        Instances::Function* VFunct;
        const ThunkInfo* VThunk;
        Instances::ThunkFunction* VThunkFunct;
        Instances::fl::Namespace* VNs;
        InstanceTraits::Traits* ITr;
        ClassTraits::Traits* CTr;
    };
    union V2U
    {
        Object* VObj;
        const Traits* pTraits;
    };
    struct VStruct
    {
        V1U _1;
        V2U _2;
    };
    union VU
    {
    public:
        VU() {}
        VU(bool v) { VS._1.VBool = v; }
        VU(SInt32 v) { VS._1.VInt = v; }
        VU(UInt32 v) { VS._1.VUInt = v; }
        VU(float v) { VNumber = v; }
        VU(Number v) { VNumber = v; }
        VU(ASStringNode* v) { VS._1.VStr = v; }
        VU(Object* v) { VS._1.VObj = v; }
        VU(Class* v) { VS._1.VClass = v; }
        VU(Instances::Function* v) { VS._1.VFunct = v; }
        VU(const ThunkInfo& v) { VS._1.VThunk = &v; }
        VU(Instances::ThunkFunction* v) { VS._1.VThunkFunct = v; }
        VU(Instances::fl::Namespace* v) { VS._1.VNs = v; }
        VU(InstanceTraits::Traits& tr) { VS._1.ITr = &tr; }
        VU(ClassTraits::Traits& tr) { VS._1.CTr = &tr; }
        VU(Object* p, const ThunkInfo& f)
        {
            VS._2.VObj = p;
            VS._1.VThunk = &f;
        }
        VU(Object* p, SInt32 v)
        {
            VS._2.VObj = p;
            VS._1.VInt = v;
        }
        VU(SInt32 v, const Traits& tr)
        {
            VS._2.pTraits = &tr;
            VS._1.VInt = v;
        }
    public:
        operator bool&() { return VS._1.VBool; }
        operator bool() const { return VS._1.VBool; }
        operator SInt32&() { return VS._1.VInt; }
        operator SInt32() const { return VS._1.VInt; }
        operator UInt32&() { return VS._1.VUInt; }
        operator UInt32() const { return VS._1.VUInt; }
        operator UPInt() const { return VS._1.VUInt; }
        operator Number&() { return reinterpret_cast<Number&>(VNumber); }
        operator Number() const { return VNumber; }
        operator ASStringNode*() const { return VS._1.VStr; }
        operator Object*() const { return VS._1.VObj; }
        operator Class*() const { return VS._1.VClass; }
        operator Instances::Function*() const { return VS._1.VFunct; }
        operator const ThunkInfo&() const { return *VS._1.VThunk; }
        operator Instances::ThunkFunction*() const { return VS._1.VThunkFunct; }
        operator Instances::fl::Namespace*() const { return VS._1.VNs; }
        Instances::Function* GetFunct() const { return VS._1.VFunct; }
        const ThunkInfo& GetThunkFunct() const { return *VS._1.VThunk; }
        const Traits& GetTraits() const { return *VS._2.pTraits; }
    public:
        double  VNumber;
        VStruct VS;
    };
private:
    UInt32  Flags;
    Extra   Bonus;
    VU      value;
};
template <int Stat> class RefCountCollector;
typedef ArrayDH<Value>  ValueArrayDH;
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat>
{
};
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class MethodInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class TraitInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasCode : public HasTraits
{
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class SlotInfo
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object : public GASRefCountBase
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Slots
{
};
class Traits : public GASRefCountBase, public Slots
{
};
namespace ClassTraits
{
    class Traits : public AS3::Traits
    {
    };
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
    };
    class CTraits : public Traits
    {
    };
}
class Instance : public AS3::Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Object : public Instance
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Impl
{
class SparseArray
{
public:
    void Resize(UPInt newLength);
private:
    void CutHash(UPInt pos, UPInt del_num, SparseArray* deleted = 0);
    UPInt GetValueHLowInd() const
    {
        return ValueHLowInd;
    }
    UPInt GetValueHHighInd() const
    {
        return ValueHHighInd;
    }
private:
    typedef HashDH<UPInt, Value> ValueHashDH;
    UPInt           Length;
    UPInt           ValueHLowInd;
    UPInt           ValueHHighInd;
    const Value     DefaultValue;
    ValueArrayDH    ValueA;
    ValueHashDH     ValueH;
};
}
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Impl
{
void SparseArray::Resize(UPInt newLength)
{
    if (newLength == 0)
    {
        ValueA.Clear();
        ValueH.Clear();
        ValueHLowInd = 0;
        ValueHHighInd = 0;
    }
    else if (newLength <= ValueA.GetSize() && ValueA.GetSize() != 0)
    {
        ValueA.Resize(newLength);
        ValueH.Clear();
        ValueHLowInd = 0;
        ValueHHighInd = 0;
    }
    else if (newLength < GetValueHLowInd())
    {
        ValueH.Clear();
        ValueHLowInd = 0;
        ValueHHighInd = 0;
    }
    else if (newLength < GetValueHHighInd())
    {
        CutHash(newLength, GetValueHHighInd() - newLength + 1, 0);
    }
    Length = newLength;
}
}
}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_Resize

// @f4 0x14219c9a0
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_Obj_All_2 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheapAddr)->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};
}

namespace Scaleform {
// src: PC_PDB_2019 0x14219c9a0
template <>
void ArrayDataBase<unsigned long, AllocatorDH<unsigned long, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
{
    typedef AllocatorDH<unsigned long, 2> Allocator;
    UPInt oldSize = Size;
    if (newSize < oldSize) {
        Allocator::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    } else if (newSize > Policy.GetCapacity()) {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_Obj_All_2

// @f4 0x14219ca00
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_Obj_All_3 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheapAddr)->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
class Value;
}
}
}

namespace Scaleform {
template <class F, class S>
struct Pair
{
    F First;
    S Second;
};
}

namespace Scaleform {
// src: PC_PDB_2019 0x14219ca00
template <>
void ArrayDataBase<Scaleform::Pair<const Scaleform::GFx::AS3::Value*, unsigned long>, AllocatorDH<Scaleform::Pair<const Scaleform::GFx::AS3::Value*, unsigned long>, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
{
    typedef AllocatorDH<Scaleform::Pair<const Scaleform::GFx::AS3::Value*, unsigned long>, 2> Allocator;
    UPInt oldSize = Size;
    if (newSize < oldSize) {
        Allocator::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    } else if (newSize > Policy.GetCapacity()) {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_Obj_All_3

// @f4 0x14219ca60
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_Obj_All_4 {
// src: PC_PDB_2019 0x14219ca60
// void Scaleform::ArrayDataBase<Triple<double,const Value*,unsigned long>, AllocatorDH<..., 2>, ArrayDefaultPolicy>::ResizeNoConstruct
// (Scaleform SDK SF_Array.h, instantiated in AS3_Obj_All.cpp)

namespace Scaleform {

typedef unsigned __int64 UPInt;

template <class T, int SID>
struct AllocatorDH
{
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;              // 00
    UPInt Size;           // 08
    SizePolicy Policy;    // 10
};

template <class T, class Allocator, class SizePolicy>
void ArrayDataBase<T, Allocator, SizePolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
{
    UPInt oldSize = Size;

    if (newSize < oldSize) {
        Allocator::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    } else if (newSize > Policy.GetCapacity()) {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}

namespace GFx {
namespace AS3 {

class Value;

namespace Impl {

template <typename T1, typename T2, typename T3>
struct Triple
{
    T1 First;
    T2 Second;
    T3 Third;
};

}
}
}

template void ArrayDataBase<GFx::AS3::Impl::Triple<double, const GFx::AS3::Value*, unsigned long>,
                            AllocatorDH<GFx::AS3::Impl::Triple<double, const GFx::AS3::Value*, unsigned long>, 2>,
                            ArrayDefaultPolicy>::ResizeNoConstruct(const void*, UPInt);

}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_Obj_All_4

// @f4 0x14219cac0
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_Obj_All_5 {
// Scaleform array storage (SF_Array.h): resizing an array without constructing new elements; shrinking destroys
// the dropped elements (last first) and may release memory, growing reserves 25% extra.

namespace Scaleform {

typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

class RefCountNTSImpl
{
public:
    void Release() const;
};

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    C* pObject;
};

template <class T, int SID = 2>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

template <class T, int SID = 2>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

template <class T, int SID = 2>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

namespace GFx {
class ASStringNode
{
public:
    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned RefCount;
    unsigned HashFlags;
    unsigned Size;
};

class ASString
{
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};
}
namespace GFx { namespace AS3 {
class Value;
namespace Impl {
template <class T1, class T2, class T3>
struct Triple
{
    T1 First;
    T2 Second;
    T3 Third;
};
} } }

// src: PC_PDB_2019 0x14219cac0
template void ArrayDataBase<GFx::AS3::Impl::Triple<GFx::ASString, const GFx::AS3::Value*, unsigned long>, AllocatorDH<GFx::AS3::Impl::Triple<GFx::ASString, const GFx::AS3::Value*, unsigned long>, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_Obj_All_5

// @f4 0x14219cb80
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_Obj_All_6 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheapAddr)->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <class T>
class SPtr
{
public:
    ~SPtr()
    {
        if (pObject) {
            if ((UPInt)pObject & 1)
                pObject = (T*)((UPInt)pObject - 1);
            else
                pObject->Release();
        }
    }

private:
    T* pObject;
};

template <int Stat>
class RefCountCollector;

template <int Stat>
class RefCountBaseGC
{
public:
    enum { Mask = 0x3FFFFF };

    virtual ~RefCountBaseGC();
    void Release() const
    {
        if ((RefCount & Mask) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    union {
        RefCountCollector<Stat>* _pRCC;
        UPInt pRCCRaw;
    };
    union {
        const RefCountBaseGC* pNext;
        const RefCountBaseGC* pNextRoot;
    };
    union {
        const RefCountBaseGC* pPrev;
        const RefCountBaseGC* pPrevRoot;
    };
    mutable unsigned long RefCount;
};

// Only the base this function needs.
class GASRefCountBase : public Scaleform::GFx::AS3::RefCountBaseGC<328>
{
};
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
// Only the base this function needs.
class Namespace : public Scaleform::GFx::AS3::GASRefCountBase
{
};
}
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x14219cb80
template <>
void ArrayDataBase<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>, AllocatorDH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
{
    typedef AllocatorDH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>, 2> Allocator;
    UPInt oldSize = Size;
    if (newSize < oldSize) {
        Allocator::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    } else if (newSize > Policy.GetCapacity()) {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_Obj_All_6

// @f4 0x14219cc50
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_Obj_All_7 {
// Scaleform::ArrayDataBase<GFx::AS3::SPtr<GFx::AS3::ClassTraits::Traits>, AllocatorLH<..., 2>, ArrayDefaultPolicy>::ResizeNoConstruct
// src: PC_PDB_2019 0x14219cc50 (Scaleform/GFx/AS3/Obj/AS3_Obj_All.cpp); body as in the Scaleform SDK (SF_ArrayBase.h).

namespace Scaleform
{
    typedef size_t UPInt;

    namespace GFx
    {
        namespace AS3
        {
            // src: Scaleform SDK (garbage-collected ref count: count in the low 22 bits)
            template <int Stat>
            class RefCountBaseGC
            {
            public:
                void Release()
                {
                    if ((RefCount & 0x3fffff) == 0)
                        return;
                    --RefCount;
                    ReleaseInternal();
                }

            private:
                void ReleaseInternal() const throw();

                char m_pad[0x20];
                unsigned int RefCount;  // +0x20
            };

            // src: Scaleform SDK (AS3 strong pointer; a set low bit marks a pointer that holds no reference)
            template <class T>
            class SPtr
            {
            public:
                ~SPtr()
                {
                    if (pObject)
                    {
                        if ((size_t)pObject & 1)
                            pObject = (T*)((size_t)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

                T* pObject;
            };

            namespace ClassTraits
            {
                // src: RTTI
                class Traits : public RefCountBaseGC<328>
                {
                };
            }
        }
    }

    // src: Scaleform SDK (AllocatorBaseLH / AllocatorLH, reduced)
    template <class T, int SID>
    struct AllocatorLH
    {
        static void DestructArray(T* p, UPInt count)
        {
            p += count - 1;
            for (UPInt i = 0; i < count; ++i, --p)
                p->~T();
        }
    };

    // src: Scaleform SDK (ArrayDefaultPolicy)
    struct ArrayDefaultPolicy
    {
        UPInt GetCapacity() const { return Capacity; }

        UPInt Capacity;
    };

    // src: Scaleform SDK (ArrayDataBase, reduced)
    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;

            if (newSize < oldSize)
            {
                Allocator::DestructArray(Data + newSize, oldSize - newSize);
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T* Data;             // 00
        UPInt Size;          // 08
        SizePolicy Policy;   // 10
    };

    template void ArrayDataBase<GFx::AS3::SPtr<GFx::AS3::ClassTraits::Traits>, AllocatorLH<GFx::AS3::SPtr<GFx::AS3::ClassTraits::Traits>, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void*, UPInt);
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_Obj_All_7

// @f4 0x14219cd20
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_Obj_All_8 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheapAddr)->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <class T>
class SPtr
{
public:
    ~SPtr()
    {
        if (pObject) {
            if ((UPInt)pObject & 1)
                pObject = (T*)((UPInt)pObject - 1);
            else
                pObject->Release();
        }
    }

private:
    T* pObject;
};

template <int Stat>
class RefCountCollector;

template <int Stat>
class RefCountBaseGC
{
public:
    enum { Mask = 0x3FFFFF };

    virtual ~RefCountBaseGC();
    void Release() const
    {
        if ((RefCount & Mask) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    union {
        RefCountCollector<Stat>* _pRCC;
        UPInt pRCCRaw;
    };
    union {
        const RefCountBaseGC* pNext;
        const RefCountBaseGC* pNextRoot;
    };
    union {
        const RefCountBaseGC* pPrev;
        const RefCountBaseGC* pPrevRoot;
    };
    mutable unsigned long RefCount;
};

// Only the base this function needs.
class GASRefCountBase : public Scaleform::GFx::AS3::RefCountBaseGC<328>
{
};

// Only the base this function needs.
class Object : public Scaleform::GFx::AS3::GASRefCountBase
{
};

// Only the base this function needs.
class Instance : public Scaleform::GFx::AS3::Object
{
};
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
// Only the base this function needs.
class Object : public Scaleform::GFx::AS3::Instance
{
};

// Only the base this function needs.
class XML : public Scaleform::GFx::AS3::Instances::fl::Object
{
};
}
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x14219cd20
template <>
void ArrayDataBase<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML>, AllocatorDH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML>, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
{
    typedef AllocatorDH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML>, 2> Allocator;
    UPInt oldSize = Size;
    if (newSize < oldSize) {
        Allocator::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    } else if (newSize > Policy.GetCapacity()) {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_Obj_All_8

// @f4 0x14219cdf0
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_Obj_All_9 {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			template <int Stat>
			class RefCountBaseGC
			{
			public:
				void AddRef() { RefCount = (RefCount + 1) & 0x8FBFFFFF; }
				void Release()
				{
					if ((RefCount & 0x3FFFFF) != 0) {
						--RefCount;
						ReleaseInternal();
					}
				}
				uint8_t unk00[0x20];
				uint32_t RefCount;  // 20

			private:
				void ReleaseInternal() const;
			};

			namespace Instances
			{
				namespace fl { class Object : public RefCountBaseGC<328> {}; }
				namespace fl { class XMLAttr : public Object {}; }
			}

			template <class T>
			class SPtr
			{
			public:
				SPtr(const SPtr& other) : pObject(other.pObject)
				{
					if (pObject)
						pObject->AddRef();
				}
				~SPtr()
				{
					if (pObject) {
						if (reinterpret_cast<uintptr_t>(pObject) & 1)
							pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
						else
							pObject->Release();
					}
				}
				T* GetPtr() const { return pObject; }
				T* pObject;
			};

		}
	}
}

namespace Scaleform
{
	struct ArrayDefaultPolicy
	{
		size_t GetCapacity() const { return Capacity; }
		size_t Capacity;
	};

	template <class T, int SID>
	struct AllocatorLH
	{
		static void DestructArray(T* p, size_t count)
		{
			p += count - 1;
			for (size_t i = 0; i < count; ++i, --p)
				p->~T();
		}
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase
	{
		void Reserve(const void* pheapAddr, size_t newCapacity);
		void ResizeNoConstruct(const void* pheapAddr, size_t newSize);

		T* Data;            // 00
		size_t Size;        // 08
		SizePolicy Policy;  // 10
	};

	typedef GFx::AS3::SPtr<GFx::AS3::Instances::fl::XMLAttr> AttrPtr;

	// src: PC_PDB_2019 0x14219cdf0
	template <>
	void ArrayDataBase<AttrPtr, AllocatorLH<AttrPtr, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, size_t newSize)
	{
		const size_t oldSize = Size;
		if (newSize < oldSize) {
			AllocatorLH<AttrPtr, 2>::DestructArray(Data + newSize, oldSize - newSize);
			if (newSize < (Policy.GetCapacity() >> 1))
				Reserve(pheapAddr, newSize);
		} else if (newSize > Policy.GetCapacity()) {
			Reserve(pheapAddr, newSize + (newSize >> 2));
		}
		Size = newSize;
	}
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_Obj_All_9

// @f4 0x14219cec0
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_Obj_All_10 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorDH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheapAddr)->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void DestructArray(T*, UPInt) {}
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
class XMLParser
{
public:
    enum Kind : int;
};
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x14219cec0
template <>
void ArrayDataBase<Scaleform::GFx::AS3::XMLParser::Kind, AllocatorDH_POD<Scaleform::GFx::AS3::XMLParser::Kind, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
{
    typedef AllocatorDH_POD<Scaleform::GFx::AS3::XMLParser::Kind, 2> Allocator;
    UPInt oldSize = Size;
    if (newSize < oldSize) {
        Allocator::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    } else if (newSize > Policy.GetCapacity()) {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_Obj_All_10

// @f4 0x14219cf20
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_ResolveNamespaces {
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_Instances_fl_XML_ResolveNamespaces() {
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_ResolveNamespaces

// @f4 0x14219d4b0
namespace ns_Scaleform_GFx_AS3_Instances_FunctionBase_RetrieveResult {

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        double dValue;
        char m_bytes[16];
    };

    Value& operator=(const Value& arOther)
    {
        Flags = arOther.Flags;
        Bonus = arOther.Bonus;
        value = arOther.value;
        return *this;
    }

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct ResultStack
{
    unsigned char m_pad_0000[0x40];         // +0x00
    Value* pCurrent;                        // +0x40
};

struct FunctionOwner
{
    unsigned char m_pad_0000[0x80];         // +0x00
    ResultStack* m_pResultStack;            // +0x80
};

namespace Instances
{
class FunctionBase
{
public:
    void RetrieveResult(Value& result) const;

    unsigned char m_pad_0000[0x28];         // +0x00
    FunctionOwner* m_pOwner;                // +0x28
};
}
}
}
}

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);

// src: PC_PDB_2019 0x14219d4b0
void Scaleform::GFx::AS3::Instances::FunctionBase::RetrieveResult(Scaleform::GFx::AS3::Value& result) const
{
    Scaleform::GFx::AS3::ResultStack* pStack = m_pOwner->m_pResultStack;
    if ((result.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(result.Flags) >> 9) & 1;
        if (bWeak)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&result);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&result);
    }
    Value* pValue = pStack->pCurrent;
    result = *pValue;
    pStack->pCurrent--;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_FunctionBase_RetrieveResult

// @f4 0x14219db40
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_SecFromTime {
extern double real_404e000000000000;
extern double real_408f400000000000;

double floor_2(double value);
double fmod_2(double value, double divisor);

double Scaleform_GFx_AS3_Instances_fl_Date_SecFromTime(double hours)
{
    double result = fmod_2(floor_2(hours / real_408f400000000000), real_404e000000000000);

    if (0.0 > result)
        result += real_404e000000000000;

    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_SecFromTime

// @f4 0x14219db80
namespace ns_Scaleform_Hash_Set_u_int64_Scaleform_GFx_AS3_Value {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void Scaleform_HashSetBase_Set_AS3_Obj_All(Object*, void*, void*);

void Scaleform_Hash_Set_u_int64_Scaleform_GFx_AS3_Value(Object* apArg1, void* apArg2, void* apArg3)
{
    StackObj20 tmp;
    tmp.m0 = apArg2;
    void* value = apArg1->m8;
    tmp.m8 = apArg3;
    Scaleform_HashSetBase_Set_AS3_Obj_All(apArg1, value, &tmp);
}
}   // namespace ns_Scaleform_Hash_Set_u_int64_Scaleform_GFx_AS3_Value

// @f4 0x14219dbb0
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_QName_Set {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, Object*);

void* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_QName_Set(Object3* apArg1, Object* apArg2)
{
    if ((void*)apArg2 != (void*)apArg1)
    {
        if (apArg2->m0 != 0)
        {
            apArg2->m0->m20 = (apArg2->m0->m20 + 1) & 0x8fbfffff;
        }
        if (apArg1->m0 != 0)
        {
            if ((((unsigned __int64)apArg1->m0) & 1) != 0)
            {
                apArg1->m0 = (Object4*)((uint8_t*)apArg1->m0 - 1);
            }
            else
            {
                if ((apArg1->m0->m20 & 0x3fffff) != 0)
                {
                    void* value3 = apArg1->m0;
                    apArg1->m0->m20 = apArg1->m0->m20 - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value3, apArg2);
                }
            }
        }
        apArg1->m0 = (Object4*)apArg2->m0;
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_QName_Set

// @f4 0x14219dc20
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_VMAppDomain_Set {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void* Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, Object*);

void* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_VMAppDomain_Set(Object3* apArg1, Object* apArg2)
{
    if ((void*)apArg2 != (void*)apArg1)
    {
        if (apArg2->m0 != 0)
        {
            apArg2->m0->m20 = (apArg2->m0->m20 + 1) & 0x8fbfffff;
        }
        if (apArg1->m0 != 0)
        {
            if ((((unsigned __int64)apArg1->m0) & 1) != 0)
            {
                apArg1->m0 = (Object4*)((uint8_t*)apArg1->m0 - 1);
            }
            else
            {
                if ((apArg1->m0->m20 & 0x3fffff) != 0)
                {
                    void* value3 = apArg1->m0;
                    apArg1->m0->m20 = apArg1->m0->m20 - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value3, apArg2);
                }
            }
        }
        apArg1->m0 = (Object4*)apArg2->m0;
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_VMAppDomain_Set

// @f4 0x14219dc90
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_XML_Set {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, Object*);

void* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_XML_Set(Object3* apArg1, Object* apArg2)
{
    if ((void*)apArg2 != (void*)apArg1)
    {
        if (apArg2->m0 != 0)
        {
            apArg2->m0->m20 = (apArg2->m0->m20 + 1) & 0x8fbfffff;
        }
        if (apArg1->m0 != 0)
        {
            if ((((unsigned __int64)apArg1->m0) & 1) != 0)
            {
                apArg1->m0 = (Object4*)((uint8_t*)apArg1->m0 - 1);
            }
            else
            {
                if ((apArg1->m0->m20 & 0x3fffff) != 0)
                {
                    void* value3 = apArg1->m0;
                    apArg1->m0->m20 = apArg1->m0->m20 - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value3, apArg2);
                }
            }
        }
        apArg1->m0 = (Object4*)apArg2->m0;
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_XML_Set

// @f4 0x14219dd00
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_XMLAttr_Set {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, Object*);

void* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_XMLAttr_Set(Object3* apArg1, Object* apArg2)
{
    if ((void*)apArg2 != (void*)apArg1)
    {
        if (apArg2->m0 != 0)
        {
            apArg2->m0->m20 = (apArg2->m0->m20 + 1) & 0x8fbfffff;
        }
        if (apArg1->m0 != 0)
        {
            if ((((unsigned __int64)apArg1->m0) & 1) != 0)
            {
                apArg1->m0 = (Object4*)((uint8_t*)apArg1->m0 - 1);
            }
            else
            {
                if ((apArg1->m0->m20 & 0x3fffff) != 0)
                {
                    void* value3 = apArg1->m0;
                    apArg1->m0->m20 = apArg1->m0->m20 - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value3, apArg2);
                }
            }
        }
        apArg1->m0 = (Object4*)apArg2->m0;
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_XMLAttr_Set

// @f4 0x14219dd70
namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_Set {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
public:
    void Assign(const Value& other);

    uint32_t Flags;
    uint64_t Bonus;
    uint64_t valueLow;
    uint64_t valueHigh;
};

namespace Impl {

struct SparseValueArray {
    Value* data;
    uint64_t size;
    uint64_t capacity;
    uint64_t allocatorState;
};

struct SparseValueTable {
    uint64_t entryCount;
};

struct SparseValueHash {
    SparseValueTable* table;
    void* heap;
};

struct SparseHashNodeRef {
    const uint64_t* key;
    const Value* value;
};

class SparseArray {
public:
    void Set(uint64_t ind, const Value& v);
    void Resize(uint64_t count);

private:
    void Optimize();

    uint64_t Length;
    uint64_t ValueHLowInd;
    uint64_t ValueHHighInd;
    Value DefaultValue;
    SparseValueArray ValueA;
    SparseValueHash ValueH;
};

void Scaleform_ArrayDataDH_PushBack_Scaleform_GFx_AS3_Value(SparseValueArray* self, const Value& v);
void Scaleform_HashSetBase_Set_AS3_Obj_All(SparseValueHash* self, void* heap, const SparseHashNodeRef* ref);

// src: PC_PDB_2019 0x14219dd70
void SparseArray::Set(uint64_t ind, const Value& v)
{
    if (ind >= Length)
        Resize(ind + 1);

    if (ind < ValueA.size) {
        ValueA.data[ind].Assign(v);
    } else if (ind == ValueA.size) {
        Scaleform_ArrayDataDH_PushBack_Scaleform_GFx_AS3_Value(&ValueA, v);
        Optimize();
    } else {
        SparseHashNodeRef ref = { &ind, &v };
        Scaleform_HashSetBase_Set_AS3_Obj_All(&ValueH, ValueH.heap, &ref);
        if (ind < ValueHLowInd || (ValueH.table && ValueH.table->entryCount == 1))
            ValueHLowInd = ind;
        if (ind > ValueHHighInd)
            ValueHHighInd = ind;
    }
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_SparseArray_Set

// @f4 0x14219dea0
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_SetChildren {
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_Instances_fl_XML_SetChildren() {
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_SetChildren
