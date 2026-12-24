// Functions of bsmenu/components/BSGFxObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <memory>
#include <stdint.h>
#include <string.h>

// @f4 0x1420f0690
namespace ns_BSGFxObject_BSGFxObjectInit_ctor {
void BSFixedStringCS_ctor_char(void* str, const char* text); // constructs a fixed string

// src: reasoned
struct NamedValue
{
    NamedValue(const char* name, void* object, uint32_t value);

    uint8_t  name[8]; // 0x00
    void*    object;  // 0x08
    uint32_t value;   // 0x10
};

// Constructor.
NamedValue::NamedValue(const char* n, void* o, uint32_t v)
{
    BSFixedStringCS_ctor_char(name, n);
    object = o;
    value = v;
}
}   // namespace ns_BSGFxObject_BSGFxObjectInit_ctor

// @f4 0x1420f06d0
namespace ns_BSGFxObject_ctor_void {
// Initialises the array allocator.  src: BSTArray
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* alloc);
// Initialises the array size.  src: BSTArray
extern "C" void BSTArrayBase_ctor(BSTArrayBase* base);

// A dynamic array built from the engine's allocator/base pair.  src: reasoned name
template <class T>
struct DynamicArray
{
    BSTArrayHeapAllocator alloc;   // +0x00
    BSTArrayBase          base;    // +0x10

    DynamicArray()
    {
        BSTArrayHeapAllocator_ctor(&alloc);
        BSTArrayBase_ctor(&base);
    }
};

// The object owning one array.  src: reasoned name
struct Object
{
    uint64_t      field0;   // +0x00
    uint32_t      field8;   // +0x08
    uint8_t       pad0c[0x14];
    DynamicArray<int> array;   // +0x20

    Object();
};

// Constructs the object and its array.  src: reasoned name
Object::Object() : field0(0), field8(0)
{
}
}   // namespace ns_BSGFxObject_ctor_void

// @f4 0x1420f0710
namespace ns_BSGFxObject_ctor_Scaleform_GFx_Movie_BSGFxObject_BSGFxObjectInit {
struct BSGFxObject_ctor_Scaleform_GFx_Movie_BSGFxObject_BSGFxObjectInit_Params {
    uint8_t base[8];
    void* second;
    uint32_t third;
};

struct BSGFxObject_ctor_Scaleform_GFx_Movie_BSGFxObject_BSGFxObjectInit_Object {
    void* first;
    uint32_t count;
    uint8_t reserved[0x14];
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void* BSFixedStringCS_QString(BSGFxObject_ctor_Scaleform_GFx_Movie_BSGFxObject_BSGFxObjectInit_Params* params);
void Scaleform_GFx_Movie_CreateObject(void* owner, BSGFxObject_ctor_Scaleform_GFx_Movie_BSGFxObject_BSGFxObjectInit_Object* object, void* name, void* second, uint32_t third);
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// Constructor: clears the header, builds the object from the parameters and initialises the trailing array.
BSGFxObject_ctor_Scaleform_GFx_Movie_BSGFxObject_BSGFxObjectInit_Object* BSGFxObject_ctor_Scaleform_GFx_Movie_BSGFxObject_BSGFxObjectInit(BSGFxObject_ctor_Scaleform_GFx_Movie_BSGFxObject_BSGFxObjectInit_Object* object, void* owner, BSGFxObject_ctor_Scaleform_GFx_Movie_BSGFxObject_BSGFxObjectInit_Params* params)
{
    object->first = 0;
    object->count = 0;
    Scaleform_GFx_Movie_CreateObject(owner, object, BSFixedStringCS_QString(params), params->second, params->third);
    BSTArrayHeapAllocator_ctor(&object->allocator);
    BSTArrayBase_ctor(&object->base);
    return object;
}
}   // namespace ns_BSGFxObject_ctor_Scaleform_GFx_Movie_BSGFxObject_BSGFxObjectInit

// @f4 0x1420f0780
namespace ns_BSGFxObject_ctor_Scaleform_GFx_Value {
class BSTArrayHeapAllocator_ctor_ : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_ctor_() throw();
};

struct BSTArrayBase_ctor_ : public BSTArrayBase
{
    BSTArrayBase_ctor_() throw();
};

namespace Scaleform { namespace GFx {

class Value
{
public:
    class ObjectInterface
    {
    public:
        void ObjectAddRef(Value* value, void* object);
    };

    enum { VTC_ManagedBit = 0x40 };

    union ValueUnion
    {
        int NValue;
        unsigned int UNValue;
        double DNValue;
        bool BValue;
        const char* pString;
        void* pData;
    };

    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue())
            AcquireManagedValue(src);
    }

    bool IsManagedValue() const { return (Type >> 6) & 1; }

    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

} }

class UsesBSGFXFunctionHandler
{
public:
    UsesBSGFXFunctionHandler() {}

    BSTArrayHeapAllocator_ctor_ allocator;
    BSTArrayBase_ctor_ base;
};

class BSGFxObject : public Scaleform::GFx::Value, public UsesBSGFXFunctionHandler
{
public:
    BSGFxObject(const Scaleform::GFx::Value& arValue);
};

// src: PC_PDB_2019 0x1420f0780
BSGFxObject::BSGFxObject(const Scaleform::GFx::Value& arValue)
    : Scaleform::GFx::Value(arValue)
{
}
}   // namespace ns_BSGFxObject_ctor_Scaleform_GFx_Value

// @f4 0x1420f0840
namespace ns_BSGFxObject_ctor_Scaleform_GFx_Value_char {
namespace Scaleform {
namespace GFx {
class Value {
public:
    ~Value();

private:
    class ObjectInterface;
    ObjectInterface* pObjectInterface;
    uint32_t Type;
    union ValueUnion {
        const char* string;
        void* object;
        double number;
    } mValue;
    uint64_t DataAux;
};
}
}

extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* array);

class BSGFxFunctionBase;

template <class T, class Allocator>
class BSTArray {
public:
    BSTArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~BSTArray();

private:
    Allocator allocator;
    BSTArrayBase base;
};

class UsesBSGFXFunctionHandler {
    BSTArray<std::unique_ptr<BSGFxFunctionBase>, BSTArrayHeapAllocator> functions;
};

class BSGFxObject : public Scaleform::GFx::Value, public UsesBSGFXFunctionHandler {
public:
    BSGFxObject(const Scaleform::GFx::Value& arFlashObject, const char* apRelativePathToMember);

protected:
    static Scaleform::GFx::Value AcquireFlashObjectByMemberName(const Scaleform::GFx::Value& arFlashObject,
                                                                const char* apRelativePathToMember);
};

// src: PC_PDB_2019 0x1420f0840
BSGFxObject::BSGFxObject(const Scaleform::GFx::Value& arFlashObject, const char* apRelativePathToMember)
    : Value(AcquireFlashObjectByMemberName(arFlashObject, apRelativePathToMember)) {}
}   // namespace ns_BSGFxObject_ctor_Scaleform_GFx_Value_char

// @f4 0x1420f0880
namespace ns_BSGFxObject_ctor_BSFixedStringCS {
namespace Scaleform {
namespace GFx {
class Value {
public:
    explicit Value(const char* text) : pObjectInterface(nullptr) {
        mValue.string = text;
        Type = VT_String;
    }
    ~Value();

private:
    enum ValueType { VT_String = 6 };
    class ObjectInterface;
    ObjectInterface* pObjectInterface;
    uint32_t Type;
    union ValueUnion {
        const char* string;
        void* object;
        double number;
    } mValue;
    uint64_t DataAux;
};
}
}

extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* array);

class BSGFxFunctionBase;

template <class T, class Allocator>
class BSTArray {
public:
    BSTArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~BSTArray();

private:
    Allocator allocator;
    BSTArrayBase base;
};

class UsesBSGFXFunctionHandler {
    BSTArray<std::unique_ptr<BSGFxFunctionBase>, BSTArrayHeapAllocator> functions;
};

class BSFixedStringCS {
public:
    const char* QString() const;
};

class BSGFxObject : public Scaleform::GFx::Value, public UsesBSGFXFunctionHandler {
public:
    explicit BSGFxObject(const BSFixedStringCS& text);
};

// src: PC_PDB_2019 0x1420f0880
BSGFxObject::BSGFxObject(const BSFixedStringCS& text) : Value(text.QString()) {}
}   // namespace ns_BSGFxObject_ctor_BSFixedStringCS

// @f4 0x1420f0a60
namespace ns_BSGFxObject_Invoke_char_Scaleform_GFx_Value_Scaleform_GFx_Value_u_int {
void Scaleform_GFx_Value_ObjectInterface_Invoke(void* a, void* b, void* c, void* d, void* e, uint64_t f, bool g);

struct Object
{
    void BSGFxObject_Invoke_char_Scaleform_GFx_Value_Scaleform_GFx_Value_u_int(void* a, void* b, void* c, uint32_t d);

    void*    unk00; // 0x00
    uint32_t flags; // 0x08
    void*    unk10; // 0x10
};

void Object::BSGFxObject_Invoke_char_Scaleform_GFx_Value_Scaleform_GFx_Value_u_int(void* a, void* b, void* c, uint32_t d)
{
    Scaleform_GFx_Value_ObjectInterface_Invoke(unk00, unk10, b, a, c, d, (flags & 0x8f) == 10);
}
}   // namespace ns_BSGFxObject_Invoke_char_Scaleform_GFx_Value_Scaleform_GFx_Value_u_int

// @f4 0x1420f0aa0
namespace ns_BSGFxObject_Invoke_char_Scaleform_GFx_Value {
void Scaleform_GFx_Value_ObjectInterface_Invoke(char*, char*, char*, char*, char*, char*, uint8_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSGFxObject_Invoke_char_Scaleform_GFx_Value(char* arg0, char* arg1, char* arg2)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x8));
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x10));
    char* value3 = *reinterpret_cast<char**>(arg0);
    uint32_t value4 = value1 & 0x8f;
    bool value5 = value4 == 0xA;
    Scaleform_GFx_Value_ObjectInterface_Invoke(value3, value2, arg2, arg1, 0, 0, value5);
}
}   // namespace ns_BSGFxObject_Invoke_char_Scaleform_GFx_Value

// @f4 0x1420f0ae0
namespace ns_BSGFxObject_HasMember {
void Scaleform_GFx_Value_ObjectInterface_HasMember(void* first, void* second, void* arg, bool kind);

// Reasoned: forwards with whether the masked type (0x08 & 0x8f) is 10.
struct BSGFxObject_HasMember_Object
{
    void BSGFxObject_HasMember(void* arg);

    void*    first;  // 0x00
    uint32_t flags;  // 0x08
    void*    second; // 0x10
};

void BSGFxObject_HasMember_Object::BSGFxObject_HasMember(void* arg)
{
    Scaleform_GFx_Value_ObjectInterface_HasMember(first, second, arg, (flags & 0x8f) == 0xa);
}
}   // namespace ns_BSGFxObject_HasMember

// @f4 0x1420f0b10
namespace ns_BSGFxObject_GetMember_char_Scaleform_GFx_Value {
struct Object {
    void* unknown000;
    uint32_t unknown008;
    uint8_t unknown00c[4];
    void* unknown010;
};

void Scaleform_GFx_Value_ObjectInterface_GetMember(void* object, void* target, void* source, void* context, bool condition);

void BSGFxObject_GetMember_char_Scaleform_GFx_Value(Object* object, void* source, void* context)
{
    uint32_t flags = object->unknown008;
    void* destination = object->unknown010;
    void* target = object->unknown000;
    Scaleform_GFx_Value_ObjectInterface_GetMember(target, destination, source, context, (flags & 0x8f) == 0xa);
}
}   // namespace ns_BSGFxObject_GetMember_char_Scaleform_GFx_Value

// @f4 0x1420f0b50
namespace ns_BSGFxObject_SetMember_char_Scaleform_GFx_Value {
struct Object {
    void* unknown000;
    uint32_t unknown008;
    uint8_t unknown00c[4];
    void* unknown010;
};

void Scaleform_GFx_Value_ObjectInterface_SetMember(void* object, void* target, void* source, void* context, bool condition);

void BSGFxObject_SetMember_char_Scaleform_GFx_Value(Object* object, void* source, void* context)
{
    uint32_t flags = object->unknown008;
    void* destination = object->unknown010;
    void* target = object->unknown000;
    Scaleform_GFx_Value_ObjectInterface_SetMember(target, destination, source, context, (flags & 0x8f) == 0xa);
}
}   // namespace ns_BSGFxObject_SetMember_char_Scaleform_GFx_Value

// @f4 0x1420f0b90
namespace ns_BSGFxObject_SetMember_char_BSGFxObject {
struct Object {
    void* unknown000;
    uint32_t unknown008;
    uint8_t unknown00c[4];
    void* unknown010;
};

void Scaleform_GFx_Value_ObjectInterface_SetMember(void* object, void* target, void* source, void* context, bool condition);

void BSGFxObject_SetMember_char_BSGFxObject(Object* object, void* source, void* context)
{
    uint32_t flags = object->unknown008;
    void* destination = object->unknown010;
    void* target = object->unknown000;
    Scaleform_GFx_Value_ObjectInterface_SetMember(target, destination, source, context, (flags & 0x8f) == 0xa);
}
}   // namespace ns_BSGFxObject_SetMember_char_BSGFxObject

// @f4 0x1420f0bd0
namespace ns_BSGFxObject_GetArraySize {
namespace Scaleform
{
namespace GFx
{

// src: Scaleform GFx 4 SDK (layout and type codes)
class Value
{
public:
    enum ValueType
    {
        VT_Undefined = 0x00,
        VT_Int = 0x03,
        VT_Number = 0x05,
        VT_Array = 0x09,
        VT_DisplayObject = 0x0A,

        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8F
    };

    class ObjectInterface
    {
    public:
        uint32_t GetArraySize(void* data) const throw();                                           // GetArraySize
        bool Scaleform_GFx_Value_ObjectInterface_GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const throw();   // GetMember
        void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(Value* value, void* data) throw();                                       // ObjectRelease
    };

    union ValueUnion
    {
        int32_t IValue;
        uint32_t UValue;
        double NValue;
        void* pData;
    };

    Value() throw() : pObjectInterface(0), Type(VT_Undefined) {}
    ~Value() throw()
    {
        if (IsManagedValue())
            pObjectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectRelease(this, mValue.pData);
    }

    bool IsManagedValue() const { return ((uint32_t)Type >> 6) & 1; }
    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }

    uint32_t GetUInt() const
    {
        ValueType type = GetType();
        if (type == VT_Int)
            return mValue.IValue;
        if (type == VT_Number)
            return (uint32_t)mValue.NValue;
        return mValue.UValue;
    }

    ObjectInterface* pObjectInterface;  // 0x00
    ValueType Type;                     // 0x08
    ValueUnion mValue;                  // 0x10
};

}
}

// The element count of an array value; for other objects, their "length" member.
uint32_t BSGFxObject_GetArraySize(const Scaleform::GFx::Value* value)
{
    using Scaleform::GFx::Value;
    if (value->GetType() == Value::VT_Array)
        return value->pObjectInterface->GetArraySize(value->mValue.pData);
    else
    {
        Value length;
        value->pObjectInterface->Scaleform_GFx_Value_ObjectInterface_GetMember(value->mValue.pData, "length", &length, value->IsDisplayObject());
        return length.GetUInt();
    }
}
}   // namespace ns_BSGFxObject_GetArraySize

// @f4 0x1420f0c80
namespace ns_BSGFxObject_ClearElements {
struct ScriptValue {
    void* context;
    uint32_t flags;
    void* object;
};

extern const char string_632[];
extern const char string_625[];
int32_t BSGFxObject_GetArraySize(ScriptValue* value);
void Scaleform_GFx_Value_ObjectInterface_RemoveElements(void* context, void* object, uint32_t start, int32_t count);
uint32_t BSGFxObject_GetMemberUInt(ScriptValue* value, const char* name);
void BSGFxObject_InvokeT_int_unsigned_int(ScriptValue* value, const char* name, uint32_t start, uint32_t count);

// Empties an array value: arrays are cleared directly, other objects get splice(0, length).
void BSGFxObject_ClearElements(ScriptValue* value) {
    uint32_t kind = value->flags & 0x8f;
    if (kind == 9) {
        if (BSGFxObject_GetArraySize(value)) {
            Scaleform_GFx_Value_ObjectInterface_RemoveElements(value->context, value->object, 0, -1);
        }
    } else if ((kind == 8 || kind == 9 || kind == 10 || kind == 11) && kind != 9) {
        BSGFxObject_InvokeT_int_unsigned_int(value, string_625, 0, BSGFxObject_GetMemberUInt(value, string_632));
    }
}
}   // namespace ns_BSGFxObject_ClearElements

// @f4 0x1420f0d00
namespace ns_BSGFxObject_PushBack {
class Value;
class ObjectInterface;

void Scaleform_GFx_Value_ObjectInterface_PushBack(ObjectInterface* objects, void* data, const Value* value);
void Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(ObjectInterface* objects, Value* value, void* data);

// What a value holds: a pointer to its data and one more word.
struct ValueData {
    void* data;
    uint64_t aux;
};

// A value passed between the game and the user-interface scripts.  src: Scaleform SDK naming
class Value {
public:
    enum {
        VT_Object = 8,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VT_Closure = 11,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8F
    };

    Value(const Value& other) : objects(0), type(other.type)
    {
        value = other.value;
        if (other.IsManagedValue()) {
            AcquireManagedValue(other);
        }
    }

    uint32_t GetType() const { return type & VTC_TypeMask; }
    bool IsManagedValue() const { return (type & VTC_ManagedBit) != 0; }
    bool IsArray() const { return GetType() == VT_Array; }
    bool IsObject() const
    {
        return GetType() == VT_Object || GetType() == VT_DisplayObject || GetType() == VT_Closure;
    }

    void AcquireManagedValue(const Value& other)
    {
        objects = other.objects;
        Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(objects, this, value.data);
    }

    void BSGFxObject_PushBack(const Value& item);

    ObjectInterface* objects;
    uint32_t type;
    ValueData value;
};

// Calls a script method of an object with one argument.
void BSGFxObject_InvokeT_Scaleform_GFx_Value(Value* object, const char* method, Value argument);

// Appends an item: directly for an array, through the script method "push" for other objects.
void Value::BSGFxObject_PushBack(const Value& item)
{
    if (IsArray()) {
        Scaleform_GFx_Value_ObjectInterface_PushBack(objects, value.data, &item);
    } else if (IsObject()) {
        BSGFxObject_InvokeT_Scaleform_GFx_Value(this, "push", item);
    }
}
}   // namespace ns_BSGFxObject_PushBack

// @f4 0x1420f0dc0
namespace ns_BSGFxObject_GetMember_char {
class ObjectInterface;

// A Scaleform value: its interface, its type (low bits 0x8f; 10: display object) and its data.  src: modding community (F4SE GFxValue)
class GFxValue {
public:
    enum {
        kType_Undefined = 0,
        kType_DisplayObject = 10,
        kMask_Type = 0x8F
    };

    uint32_t GetType() const { return type & kMask_Type; }
    bool IsDisplayObject() const { return GetType() == kType_DisplayObject; }

    ObjectInterface* objectInterface;
    uint32_t type;
    uint32_t unk0C;
    void* data;
    void* unk18;
};

void Scaleform_GFx_Value_ObjectInterface_GetMember(ObjectInterface* objectInterface, void* data, const char* name, GFxValue* value, bool isDisplayObject);

// Reads a member of a Scaleform object into the child value (undefined first, in case there is none).  src: modding community (F4SE 0.6.23)
GFxValue* GetChildElement(GFxValue* parent, GFxValue& child, const char* path)
{
    child.objectInterface = 0;
    child.type = GFxValue::kType_Undefined;
    Scaleform_GFx_Value_ObjectInterface_GetMember(parent->objectInterface, parent->data, path, &child, parent->IsDisplayObject());
    return &child;
}
}   // namespace ns_BSGFxObject_GetMember_char

// @f4 0x1420f0e00
namespace ns_BSGFxObject_GetMemberObjectByPath {
void BSGFxObject_AcquireFlashObjectByMemberName(void*, void*);

void* BSGFxObject_GetMemberObjectByPath(void* apArg1, void* apArg2)
{
    BSGFxObject_AcquireFlashObjectByMemberName(apArg2, apArg1);
    return apArg2;
}
}   // namespace ns_BSGFxObject_GetMemberObjectByPath

// @f4 0x1420f0ea0
namespace ns_BSGFxObject_GetMemberBool {
struct MovieObjectInterface;

struct MovieValue
{
    MovieObjectInterface* objectInterface;
    uint32_t type;
    union
    {
        bool boolean;
        void* managedData;
    } payload;

    bool IsManaged() const
    {
        return (type >> 6) & 1;
    }
};

void Scaleform_GFx_Value_ObjectInterface_GetMember(MovieObjectInterface* objectInterface, void* object, const char* name,
                   MovieValue* result, bool displayObject);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(MovieObjectInterface* objectInterface, MovieValue* value, void* managedData);

bool BSGFxObject_GetMemberBool(const MovieValue* object, const char* name)
{
    MovieValue result;
    result.objectInterface = 0;
    result.type = 0;
    Scaleform_GFx_Value_ObjectInterface_GetMember(object->objectInterface, object->payload.managedData, name, &result,
                  (object->type & 0x8f) == 10);
    bool value = result.payload.boolean;
    if (result.IsManaged())
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(result.objectInterface, &result, result.payload.managedData);
    return value;
}
}   // namespace ns_BSGFxObject_GetMemberBool

// @f4 0x1420f0f10
namespace ns_BSGFxObject_GetMemberInt {
struct ObjectInterface;
struct GFxValue;

bool Scaleform_GFx_Value_ObjectInterface_GetMember(ObjectInterface* objects, void* data, const char* name, GFxValue* value, bool isDisplayObject) throw();
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(ObjectInterface* objects, GFxValue* value, void* data) throw();

// Scaleform value (GFx::Value layout): owning interface, type tag, payload.
struct GFxValue
{
    enum
    {
        kTypeMask = 0x8f,
        kInt = 4,
        kNumber = 5,
        kDisplayObject = 10,
        kManagedBit = 0x40
    };

    ObjectInterface* objectInterface;
    uint32_t type;  // 0x08
    union
    {
        int intValue;
        double numberValue;
        void* data;
    } value;        // 0x10

    GFxValue() : objectInterface(0), type(0) {}
    ~GFxValue()
    {
        if (IsManaged())
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(objectInterface, this, value.data);
    }

    bool IsManaged() const { return ((type >> 6) & 1) != 0; }
    uint32_t GetType() const { return type & kTypeMask; }
    bool IsDisplayObject() const { return GetType() == kDisplayObject; }

    bool GetMember(const char* name, GFxValue* result) const
    {
        return Scaleform_GFx_Value_ObjectInterface_GetMember(objectInterface, value.data, name, result, IsDisplayObject());
    }

    int GetInt() const
    {
        uint32_t kind = GetType();
        if (kind == kInt)
            return value.intValue;
        if (kind == kNumber)
            return (int)value.numberValue;
        return value.intValue;
    }
};

// Reads a named member of a Scaleform object as an integer.
int BSGFxObject_GetMemberInt(const GFxValue* object, const char* name)
{
    GFxValue member;
    object->GetMember(name, &member);
    return member.GetInt();
}
}   // namespace ns_BSGFxObject_GetMemberInt

// @f4 0x1420f0f90
namespace ns_BSGFxObject_GetMemberUInt {
struct Source_BSGFxObject_GetMemberUInt {
    void* owner;
    uint32_t flags;
    uint32_t unk0c;
    void* item;
};

struct Value_BSGFxObject_GetMemberUInt {
    void* ptr;
    uint32_t type;
    uint32_t unk0c;
    union {
        int32_t i;
        double d;
        void* p;
    } v;
};

void Scaleform_GFx_Value_ObjectInterface_GetMember(void* owner, void* item, void* arg, Value_BSGFxObject_GetMemberUInt* out, bool flag);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* ptr, Value_BSGFxObject_GetMemberUInt* value, void* data);

int32_t BSGFxObject_GetMemberUInt(Source_BSGFxObject_GetMemberUInt* src, void* arg) {
    Value_BSGFxObject_GetMemberUInt val;
    val.ptr = 0;
    val.type = 0;
    Scaleform_GFx_Value_ObjectInterface_GetMember(src->owner, src->item, arg, &val, (src->flags & 0x8f) == 0xa);
    uint32_t t = val.type;
    uint32_t kind = t & 0x8f;
    int32_t result;
    if (kind == 3) {
        result = val.v.i;
    } else if (kind == 5) {
        result = (int32_t)(int64_t)val.v.d;
    } else {
        result = val.v.i;
    }
    if ((bool)((t >> 6) & 1)) {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(val.ptr, &val, val.v.p);
    }
    return result;
}
}   // namespace ns_BSGFxObject_GetMemberUInt

// @f4 0x1420f1210
namespace ns_BSGFxObject_SetMemberUInt {
enum GFxValueType : unsigned int
{
    kUndefined = 0,
    kUInt = 4,
    kDisplayObject = 10,
    kManagedBit = 0x40,
    kTypeMask = 0x8F,
};

struct GFxValue
{
    void* pObjectInterface;  // 0x00
    unsigned int Type;       // 0x08
    unsigned int pad0C;      // 0x0C
    union
    {
        unsigned int UValue;
        void* pData;
    } mValue;                // 0x10
    size_t dataAux;          // 0x18
};

extern "C" void Scaleform_GFx_Value_ObjectInterface_SetMember(void* pObjectInterface, void* pData, const char* pName, const GFxValue* pValue, bool bIsDisplayObject);
extern "C" void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* pObjectInterface, GFxValue* pValue, void* pData);

// BSGFxObject::SetMemberUInt  // src: PDB 1.10.155
void BSGFxObject_SetMemberUInt(GFxValue* thisPtr, const char* apMemberName, unsigned int aValue)
{
    GFxValue newValue;
    newValue.mValue.UValue = aValue;
    void* pData = thisPtr->mValue.pData;
    void* pObjectInterface = thisPtr->pObjectInterface;
    unsigned int type = thisPtr->Type;
    newValue.pObjectInterface = nullptr;
    newValue.Type = kUInt;
    Scaleform_GFx_Value_ObjectInterface_SetMember(pObjectInterface, pData, apMemberName, &newValue, (type & kTypeMask) == kDisplayObject);
    unsigned int newValueType = newValue.Type;
    if ((unsigned char)(newValueType >> 6) & 1)
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(newValue.pObjectInterface, &newValue, newValue.mValue.pData);
}
}   // namespace ns_BSGFxObject_SetMemberUInt

// @f4 0x1420f13a0
namespace ns_BSGFxObject_GetParentMovie {
struct Inner
{
    uint8_t unk00[0x8];
    void* value; // 0x08
};

struct Object
{
    void* BSGFxObject_GetParentMovie() const;

    Inner* inner; // 0x00
};

// Returns the inner object's value.
void* Object::BSGFxObject_GetParentMovie() const
{
    return inner->value;
}
}   // namespace ns_BSGFxObject_GetParentMovie

// @f4 0x1420f1540
namespace ns_BSGFxObject_AcquireFlashObjectByPath {
extern "C" {
    void Scaleform_GFx_Movie_GetVariable(void* param1, void* param2);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint32_t unk_field_2;
    uint32_t unk_field_3;
};

TargetObject* BSGFxObject_AcquireFlashObjectByPath(TargetObject* self, void* param_rdx) {
    self->unk_field_1 = 0;
    self->unk_field_2 = 0;
    Scaleform_GFx_Movie_GetVariable(param_rdx, self);
    return self;
}
}   // namespace ns_BSGFxObject_AcquireFlashObjectByPath

// @f4 0x1420f1570
namespace ns_ConstructActionScriptObject {
struct Movie;
struct Invocation
{
    const char* name;
    const void* arguments;
    uint32_t argumentCount;
};

struct MovieValue
{
    void* object;
    uint32_t type;

    MovieValue() : object(0), type(0)
    {
    }
};

const char* BSFixedStringCS_QString(const Invocation* invocation);
bool Scaleform_GFx_Movie_CreateObject(Movie* movie, MovieValue* result, const char* name,
                  const void* arguments, uint32_t argumentCount);

MovieValue* ConstructActionScriptObject(MovieValue* result, Movie* movie, const Invocation* invocation)
{
    result->MovieValue::MovieValue();
    Scaleform_GFx_Movie_CreateObject(movie, result, BSFixedStringCS_QString(invocation),
                  invocation->arguments, invocation->argumentCount);
    return result;
}
}   // namespace ns_ConstructActionScriptObject

// @f4 0x1420f15d0
namespace ns_BSGFxObject_InvokeT_int_unsigned_int {
struct ObjectInterface;
struct MovieValue;
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(ObjectInterface* interface, MovieValue* value, void* object);

struct MovieValue
{
    ObjectInterface* interface;
    uint32_t type;
    union
    {
        int32_t signedNumber;
        uint32_t unsignedNumber;
        void* object;
    } data;
    void* auxiliaryData;

    explicit MovieValue(int32_t number) : interface(0), type(3)
    {
        data.signedNumber = number;
    }

    explicit MovieValue(uint32_t number) : interface(0), type(4)
    {
        data.unsignedNumber = number;
    }

    bool IsManaged() const { return (type >> 6) & 1; }

    void Clear()
    {
        if (IsManaged())
        {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(interface, this, data.object);
            interface = 0;
        }
        type = 0;
    }
};

bool Scaleform_GFx_Value_ObjectInterface_Invoke(ObjectInterface* interface, void* object,
    MovieValue* result, const char* name, const MovieValue* args,
    size_t count, bool displayObject);

void BSGFxObject_InvokeT_int_unsigned_int(MovieValue* receiver, const char* name, int32_t first, uint32_t second)
{
    MovieValue args[] = {MovieValue(first), MovieValue(second)};
    Scaleform_GFx_Value_ObjectInterface_Invoke(receiver->interface, receiver->data.object, 0, name,
        args, 2, (receiver->type & 0x8f) == 10);

    MovieValue* cursor = args + 2;
    int32_t remaining = 1;
    do
    {
        (--cursor)->Clear();
    }
    while (--remaining >= 0);
}
}   // namespace ns_BSGFxObject_InvokeT_int_unsigned_int

// @f4 0x1420f1690
namespace ns_BSTArray_ctor_BSGFxObject {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor_BSGFxObject(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSGFxObject

// @f4 0x1420f16b0
namespace ns_UsesBSGFXFunctionHandler_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// UsesBSGFXFunctionHandler_ctor: construct the array allocator and base, then return it.
void* UsesBSGFXFunctionHandler_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_UsesBSGFXFunctionHandler_ctor

// @f4 0x142b15220
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_BSGFxObject {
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
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_BSGFxObject
