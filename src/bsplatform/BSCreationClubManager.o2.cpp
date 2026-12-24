// Functions of bsplatform/BSCreationClubManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <functional>
#include <new>
#include <xutility>
#include <xmemory>
#include <memory>
#include <stdint.h>
#include <vector>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x1425d7930
namespace ns_std_Func_impl_Delete_this_BSCreationClubManager_17 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_d0a2a575...>, std::allocator<...>, ...>, virtual slot 4:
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

struct Lambdad0a2a575FuncImpl
{
    virtual Lambdad0a2a575FuncImpl* _Copy(void* where) = 0;
    virtual Lambdad0a2a575FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdad0a2a575FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdad0a2a575FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BSCreationClubManager_17

// @f4 0x1425d7990
namespace ns_std_Func_impl_Delete_this_BSCreationClubManager_18 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_e3889e3f...>, std::allocator<...>, ...>, virtual slot 4:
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

struct Lambdae3889e3fFuncImpl
{
    virtual Lambdae3889e3fFuncImpl* _Copy(void* where) = 0;
    virtual Lambdae3889e3fFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdae3889e3fFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdae3889e3fFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BSCreationClubManager_18

// @f4 0x1425d79f0
namespace ns_std_Func_impl_Delete_this_BSCreationClubManager_19 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_f0b55f18...>, std::allocator<...>, ...>, virtual slot 4:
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

struct Lambdaf0b55f18FuncImpl
{
    virtual Lambdaf0b55f18FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaf0b55f18FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaf0b55f18FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdaf0b55f18FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BSCreationClubManager_19

// @f4 0x1425d7a50
namespace ns_std_Func_impl_Delete_this_BSCreationClubManager_20 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_fe01bf3e...>, std::allocator<...>, ...>, virtual slot 4:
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

struct Lambdafe01bf3eFuncImpl
{
    virtual Lambdafe01bf3eFuncImpl* _Copy(void* where) = 0;
    virtual Lambdafe01bf3eFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdafe01bf3eFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdafe01bf3eFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BSCreationClubManager_20

// @f4 0x1425d7ab0
namespace ns_std_Func_impl_Do_call_BSCreationClubManager {
struct Captures {
    void* vtable;
    int* result;
    void* target;
};

void BSPlatform_BSCreation_operator_assign(void* target, void* value);

// Stores the result code; on success (0) also hands the value to the captured target (BSPlatform_BSCreation_operator_assign).
void std_Func_impl_Do_call_BSCreationClubManager(Captures* captures, const int* code, void* unused, void* value)
{
    int result = *code;
    *captures->result = result;
    if (result == 0) {
        BSPlatform_BSCreation_operator_assign(captures->target, value);
    }
}
}   // namespace ns_std_Func_impl_Do_call_BSCreationClubManager

// @f4 0x1425d7ad0
namespace ns_std_Func_impl_Do_call_BSCreationClubManager_2 {
struct Object
{
    uint8_t unknown000[8];
    uint32_t* unknown008;
};

void std_Func_impl_Do_call_BSCreationClubManager_2(Object* object, const uint32_t& value)
{
    *object->unknown008 = value;
}
}   // namespace ns_std_Func_impl_Do_call_BSCreationClubManager_2

// @f4 0x1425d7ae0
namespace ns_std_Func_impl_Do_call_BSCreationClubManager_3 {
struct Object
{
    void std_Func_impl_Do_call_BSCreationClubManager_3(const uint32_t& value) const;

    uint8_t unk00[0x8];
    uint32_t* target; // 0x08
};

// Stores the value through the pointer.
void Object::std_Func_impl_Do_call_BSCreationClubManager_3(const uint32_t& value) const
{
    *target = value;
}
}   // namespace ns_std_Func_impl_Do_call_BSCreationClubManager_3

// @f4 0x1425d7af0
namespace ns_std_Func_impl_Do_call_BSCreationClubManager_4 {
void lambda_0fb5607c_operator_call(void* self, int value, void* ptr);

void std_Func_impl_Do_call_BSCreationClubManager_4(void* self, int* arg1, void** arg2)
{
    lambda_0fb5607c_operator_call((char*)self + 8, *arg1, *arg2);
}
}   // namespace ns_std_Func_impl_Do_call_BSCreationClubManager_4

// @f4 0x1425d7b00
namespace ns_std_Func_impl_Do_call_BSCreationClubManager_5 {
struct Object
{
    uint8_t unknown000[8];
    uint32_t* valuePointer;
    void* unknown010;
};

void BSTArray_CopyTo_BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator(void* context, void* data);

void std_Func_impl_Do_call_BSCreationClubManager_5(Object* object, const uint32_t& value, uint32_t flags, void* context)
{
    uint32_t current = value;
    *object->valuePointer = current;
    if (current == 0)
        BSTArray_CopyTo_BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator(context, object->unknown010);
}
}   // namespace ns_std_Func_impl_Do_call_BSCreationClubManager_5

// @f4 0x1425d7b20
namespace ns_std_Func_impl_Do_call_BSCreationClubManager_6 {
struct Object
{
    uint8_t unknown000[8];
    uint32_t* valuePointer;
    void* unknown010;
};

void BSTArray_CopyTo_BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator(void* context, void* data);

void std_Func_impl_Do_call_BSCreationClubManager_6(Object* object, const uint32_t& value, uint32_t flags, void* context)
{
    uint32_t current = value;
    *object->valuePointer = current;
    if (current == 0)
        BSTArray_CopyTo_BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator(context, object->unknown010);
}
}   // namespace ns_std_Func_impl_Do_call_BSCreationClubManager_6

// @f4 0x1425d7b40
namespace ns_std_Func_impl_Do_call_BSCreationClubManager_7 {
struct Object
{
    uint8_t unknown000[8];
    uint32_t* valuePointer;
    void* unknown010;
};

void BSTArray_CopyTo_BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator(void* context, void* data);

void std_Func_impl_Do_call_BSCreationClubManager_7(Object* object, const uint32_t& value, uint32_t flags, void* context)
{
    uint32_t current = value;
    *object->valuePointer = current;
    if (current == 0)
        BSTArray_CopyTo_BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator(context, object->unknown010);
}
}   // namespace ns_std_Func_impl_Do_call_BSCreationClubManager_7

// @f4 0x1425d7b60
namespace ns_std_Func_impl_Do_call_BSPlatform_BNetResult_u_int64_char_BSCreationClubManager {
struct std_Func_impl_Do_call_BSPlatform_BNetResult_u_int64_char_BSCreationClubManager_Target;
void BSStringT_char_1_DynamicMemoryManagementPol_Set(std_Func_impl_Do_call_BSPlatform_BNetResult_u_int64_char_BSCreationClubManager_Target* target, void* value, void* extra);

// Reasoned: stores the result code; on success (0) forwards the value to the target (0x10).
struct std_Func_impl_Do_call_BSPlatform_BNetResult_u_int64_char_BSCreationClubManager_Object
{
    void std_Func_impl_Do_call_BSPlatform_BNetResult_u_int64_char_BSCreationClubManager(const int32_t* result, void* unused, void* const* value);

    uint64_t              unk00;
    int32_t*              out;    // 0x08
    std_Func_impl_Do_call_BSPlatform_BNetResult_u_int64_char_BSCreationClubManager_Target* target; // 0x10
};

void std_Func_impl_Do_call_BSPlatform_BNetResult_u_int64_char_BSCreationClubManager_Object::std_Func_impl_Do_call_BSPlatform_BNetResult_u_int64_char_BSCreationClubManager(const int32_t* result, void* unused, void* const* value)
{
    void* v = *value;
    int32_t r = *result;
    *out = r;
    if (r == 0)
        BSStringT_char_1_DynamicMemoryManagementPol_Set(target, v, NULL);
}
}   // namespace ns_std_Func_impl_Do_call_BSPlatform_BNetResult_u_int64_char_BSCreationClubManager

// @f4 0x1425d7b90
namespace ns_std_Func_impl_Do_call_BSCreationClubManager_8 {
struct Object
{
    void std_Func_impl_Do_call_BSCreationClubManager_8(const uint32_t& value) const;

    uint8_t unk00[0x8];
    uint32_t* target; // 0x08
};

// Stores the value through the pointer.
void Object::std_Func_impl_Do_call_BSCreationClubManager_8(const uint32_t& value) const
{
    *target = value;
}
}   // namespace ns_std_Func_impl_Do_call_BSCreationClubManager_8

// @f4 0x1425d7ba0
namespace ns_std_Func_impl_Do_call_BSCreationClubManager_9 {
struct Object
{
    uint8_t unknown000[8];
    uint32_t* valuePointer;
    void* unknown010;
};

void BSTArray_CopyTo_BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator(void* context, void* data);

void std_Func_impl_Do_call_BSCreationClubManager_9(Object* object, const uint32_t& value, uint32_t flags, void* context)
{
    uint32_t current = value;
    *object->valuePointer = current;
    if (current == 0)
        BSTArray_CopyTo_BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator(context, object->unknown010);
}
}   // namespace ns_std_Func_impl_Do_call_BSCreationClubManager_9

// @f4 0x1425d7bc0
namespace ns_std_Func_impl_Do_call_BSCreationClubManager_10 {
struct Object
{
    void std_Func_impl_Do_call_BSCreationClubManager_10(const uint32_t& value) const;

    uint8_t unk00[0x8];
    uint32_t* target; // 0x08
};

// Stores the value through the pointer.
void Object::std_Func_impl_Do_call_BSCreationClubManager_10(const uint32_t& value) const
{
    *target = value;
}
}   // namespace ns_std_Func_impl_Do_call_BSCreationClubManager_10

// @f4 0x1425d7bd0
namespace ns_std_Func_impl_Do_call_BSCreationClubManager_11 {
void std_Func_impl_Do_call_BSCreationClubManager_11(void *object, const uint32_t *source) {
  char *bytes = static_cast<char *>(object);
  uint32_t *destination = *reinterpret_cast<uint32_t **>(bytes + 8);
  *destination = *source;
}
}   // namespace ns_std_Func_impl_Do_call_BSCreationClubManager_11

// @f4 0x1425d7be0
namespace ns_std_Func_impl_Do_call_BSCreationClubManager_12 {
struct Object
{
    void std_Func_impl_Do_call_BSCreationClubManager_12(const uint32_t& value) const;

    uint8_t unk00[0x8];
    uint32_t* target; // 0x08
};

// Stores the value through the pointer.
void Object::std_Func_impl_Do_call_BSCreationClubManager_12(const uint32_t& value) const
{
    *target = value;
}
}   // namespace ns_std_Func_impl_Do_call_BSCreationClubManager_12

// @f4 0x1425d7bf0
namespace ns_std_Func_impl_Do_call_BSCreationClubManager_13 {
struct Object
{
    void std_Func_impl_Do_call_BSCreationClubManager_13(const uint32_t& value) const;

    uint8_t unk00[0x8];
    uint32_t* target; // 0x08
};

// Stores the value through the pointer.
void Object::std_Func_impl_Do_call_BSCreationClubManager_13(const uint32_t& value) const
{
    *target = value;
}
}   // namespace ns_std_Func_impl_Do_call_BSCreationClubManager_13

// @f4 0x1425d7c00
namespace ns_std_Func_impl_Do_call_BSCreationClubManager_14 {
struct Object
{
    void std_Func_impl_Do_call_BSCreationClubManager_14(const uint32_t& value) const;

    uint8_t unk00[0x8];
    uint32_t* target; // 0x08
};

// Stores the value through the pointer.
void Object::std_Func_impl_Do_call_BSCreationClubManager_14(const uint32_t& value) const
{
    *target = value;
}
}   // namespace ns_std_Func_impl_Do_call_BSCreationClubManager_14

// @f4 0x1425d7c10
namespace ns_std_Func_impl_Do_call_BSCreationClubManager_15 {
struct Context {
    void* unk00;
    int32_t* result;
    void* target;
};

void BSTArray_CopyTo_BSUserContent(void* owner, void* target);

// Stores the result and, when it is zero, hands the target on to the owner.
void std_Func_impl_Do_call_BSCreationClubManager_15(Context* context, const int32_t* result, void* unused, void* owner)
{
    int32_t value = *result;
    *context->result = value;
    if (value == 0)
        BSTArray_CopyTo_BSUserContent(owner, context->target);
}
}   // namespace ns_std_Func_impl_Do_call_BSCreationClubManager_15

// @f4 0x1425d7c30
namespace ns_std_Func_impl_Do_call_BSCreationClubManager_16 {
struct Object
{
    uint8_t unknown000[8];
    uint32_t* valuePointer;
    void* unknown010;
};

void BSTArray_CopyTo_BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator(void* context, void* data);

void std_Func_impl_Do_call_BSCreationClubManager_16(Object* object, const uint32_t& value, uint32_t flags, void* context)
{
    uint32_t current = value;
    *object->valuePointer = current;
    if (current == 0)
        BSTArray_CopyTo_BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator(context, object->unknown010);
}
}   // namespace ns_std_Func_impl_Do_call_BSCreationClubManager_16

// @f4 0x1425d7c50
namespace ns_std_Func_impl_Do_call_BSPlatform_BNetResult_u_int64_int_BSCreationClubManager {
// Virtual slot 2 (call) of a std::function holding a lambda that records a BNet result through its first capture
// and, on success, the reported value through its second.

struct ResultLambda
{
	void operator()(int32_t a_result, uint64_t, int32_t a_value) const
	{
		*resultOut = a_result;
		if (a_result == 0)
			*valueOut = a_value;
	}

	int32_t* resultOut;  // 00
	int32_t* valueOut;   // 08
};

struct ResultCallback
{
	virtual void Unk00();

	void std_Func_impl_Do_call_BSPlatform_BNetResult_u_int64_int_BSCreationClubManager(const int32_t& a_result, const uint64_t& a_unused, const int32_t& a_value);

	ResultLambda callable;  // 08
};

void ResultCallback::std_Func_impl_Do_call_BSPlatform_BNetResult_u_int64_int_BSCreationClubManager(const int32_t& a_result, const uint64_t& a_unused, const int32_t& a_value)
{
	callable(a_result, a_unused, a_value);
}
}   // namespace ns_std_Func_impl_Do_call_BSPlatform_BNetResult_u_int64_int_BSCreationClubManager

// @f4 0x1425d7c70
namespace ns_std_Func_impl_Do_call_BSCreationClubManager_17 {
void lambda_f0b55f18_operator_call(void* self, int value, void* ptr);

void std_Func_impl_Do_call_BSCreationClubManager_17(void* self, int* arg1, void** arg2)
{
    lambda_f0b55f18_operator_call((char*)self + 8, *arg1, *arg2);
}
}   // namespace ns_std_Func_impl_Do_call_BSCreationClubManager_17

// @f4 0x1425d7c80
namespace ns_std_Func_impl_Do_call_BSCreationClubManager_18 {
struct Object
{
    uint8_t unknown000[8];
    uint32_t* valuePointer;
    void* unknown010;
};

void BSTArray_CopyTo_BSTArray_u_int_BSTArrayHeapAllocator(void* context, void* data);

void std_Func_impl_Do_call_BSCreationClubManager_18(Object* object, const uint32_t& value, uint32_t flags, void* context)
{
    uint32_t current = value;
    *object->valuePointer = current;
    if (current == 0)
        BSTArray_CopyTo_BSTArray_u_int_BSTArrayHeapAllocator(context, object->unknown010);
}
}   // namespace ns_std_Func_impl_Do_call_BSCreationClubManager_18

// @f4 0x1425d7ca0
namespace ns_std_Func_class_Empty_BSCreationClubManager {
class NiRefObject {
public:
    bool std_Func_class_Empty_BSCreationClubManager();

    void* vtable;
    uint8_t pad8[0x10];
    void* reference;
};

bool NiRefObject::std_Func_class_Empty_BSCreationClubManager()
{
    return reference == 0;
}
}   // namespace ns_std_Func_class_Empty_BSCreationClubManager

// @f4 0x1425d7cb0
namespace ns_std_Func_class_Empty_BSCreationClubManager_2 {
class NiRefObject {
public:
    bool std_Func_class_Empty_BSCreationClubManager_2();

    void* vtable;
    uint8_t pad8[0x10];
    void* reference;
};

bool NiRefObject::std_Func_class_Empty_BSCreationClubManager_2()
{
    return reference == 0;
}
}   // namespace ns_std_Func_class_Empty_BSCreationClubManager_2

// @f4 0x1425d7cc0
namespace ns_std_Func_class_Empty_BSCreationClubManager_3 {
class NiRefObject {
public:
    bool std_Func_class_Empty_BSCreationClubManager_3();

    void* vtable;
    uint8_t pad8[0x10];
    void* reference;
};

bool NiRefObject::std_Func_class_Empty_BSCreationClubManager_3()
{
    return reference == 0;
}
}   // namespace ns_std_Func_class_Empty_BSCreationClubManager_3

// @f4 0x1425d7cd0
namespace ns_std_Func_class_Empty_BSCreationClubManager_4 {
class NiRefObject {
public:
    bool std_Func_class_Empty_BSCreationClubManager_4();

    void* vtable;
    uint8_t pad8[0x10];
    void* reference;
};

bool NiRefObject::std_Func_class_Empty_BSCreationClubManager_4()
{
    return reference == 0;
}
}   // namespace ns_std_Func_class_Empty_BSCreationClubManager_4

// @f4 0x1425d7ce0
namespace ns_std_Callable_base_lambda_0334f482_0_Get_BSCreationClubManager {
struct Holder;

Holder *std_Callable_base_lambda_0334f482_0_Get_BSCreationClubManager(Holder *self)
{
    return self;
}
}   // namespace ns_std_Callable_base_lambda_0334f482_0_Get_BSCreationClubManager

// @f4 0x1425d7cf0
namespace ns_std_Callable_base_lambda_0334f482_0_Get_BSCreationClubManager_2 {
struct Holder;

Holder *std_Callable_base_lambda_0334f482_0_Get_BSCreationClubManager_2(Holder *self)
{
    return self;
}
}   // namespace ns_std_Callable_base_lambda_0334f482_0_Get_BSCreationClubManager_2

// @f4 0x1425d7d00
namespace ns_std_Callable_base_lambda_07bd1a2a_0_Get_BSCreationClubManager {
void* std_Callable_base_lambda_07bd1a2a_0_Get_BSCreationClubManager(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_07bd1a2a_0_Get_BSCreationClubManager

// @f4 0x1425d7d10
namespace ns_std_Callable_base_lambda_07bd1a2a_0_Get_BSCreationClubManager_2 {
void* std_Callable_base_lambda_07bd1a2a_0_Get_BSCreationClubManager_2(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_07bd1a2a_0_Get_BSCreationClubManager_2

// @f4 0x1425d7d20
namespace ns_std_Callable_base_lambda_0bac696f_0_Get_BSCreationClubManager {
void* std_Callable_base_lambda_0bac696f_0_Get_BSCreationClubManager(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_0bac696f_0_Get_BSCreationClubManager

// @f4 0x1425d7d30
namespace ns_std_Callable_base_lambda_0bac696f_0_Get_BSCreationClubManager_2 {
// Returns its argument unchanged.
void* std_Callable_base_lambda_0bac696f_0_Get_BSCreationClubManager_2(void* object)
{
    return object;
}
}   // namespace ns_std_Callable_base_lambda_0bac696f_0_Get_BSCreationClubManager_2

// @f4 0x1425d7d40
namespace ns_std_Callable_base_lambda_0fb5607c_0_Get_BSCreationClubManager {
void* std_Callable_base_lambda_0fb5607c_0_Get_BSCreationClubManager(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_0fb5607c_0_Get_BSCreationClubManager

// @f4 0x1425d7d50
namespace ns_std_Callable_base_lambda_0fb5607c_0_Get_BSCreationClubManager_2 {
void* std_Callable_base_lambda_0fb5607c_0_Get_BSCreationClubManager_2(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_0fb5607c_0_Get_BSCreationClubManager_2

// @f4 0x1425d7d60
namespace ns_std_Callable_base_lambda_19d063ef_0_Get_BSCreationClubManager {
// Returns its argument unchanged.
void* std_Callable_base_lambda_19d063ef_0_Get_BSCreationClubManager(void* object)
{
    return object;
}
}   // namespace ns_std_Callable_base_lambda_19d063ef_0_Get_BSCreationClubManager

// @f4 0x1425d7d70
namespace ns_std_Callable_base_lambda_19d063ef_0_Get_BSCreationClubManager_2 {
void* std_Callable_base_lambda_19d063ef_0_Get_BSCreationClubManager_2(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_19d063ef_0_Get_BSCreationClubManager_2

// @f4 0x1425d7d80
namespace ns_std_Callable_base_lambda_4af6dde3_0_Get_BSCreationClubManager {
void* std_Callable_base_lambda_4af6dde3_0_Get_BSCreationClubManager(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_4af6dde3_0_Get_BSCreationClubManager

// @f4 0x1425d7d90
namespace ns_std_Callable_base_lambda_4af6dde3_0_Get_BSCreationClubManager_2 {
// Returns the pointer it is given (an identity accessor).
void* std_Callable_base_lambda_4af6dde3_0_Get_BSCreationClubManager_2(void* object)
{
    return object;
}
}   // namespace ns_std_Callable_base_lambda_4af6dde3_0_Get_BSCreationClubManager_2

// @f4 0x1425d7da0
namespace ns_std_Callable_base_lambda_5168267b_0_Get_BSCreationClubManager {
void* std_Callable_base_lambda_5168267b_0_Get_BSCreationClubManager(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_5168267b_0_Get_BSCreationClubManager

// @f4 0x1425d7db0
namespace ns_std_Callable_base_lambda_5168267b_0_Get_BSCreationClubManager_2 {
// Returns its argument unchanged.
void* std_Callable_base_lambda_5168267b_0_Get_BSCreationClubManager_2(void* object)
{
    return object;
}
}   // namespace ns_std_Callable_base_lambda_5168267b_0_Get_BSCreationClubManager_2

// @f4 0x1425d7dc0
namespace ns_std_Callable_base_lambda_5e1d7808_0_Get_BSCreationClubManager {
struct Holder;

// Returns the object pointer unchanged.
Holder* std_Callable_base_lambda_5e1d7808_0_Get_BSCreationClubManager(Holder* self)
{
    return self;
}
}   // namespace ns_std_Callable_base_lambda_5e1d7808_0_Get_BSCreationClubManager

// @f4 0x1425d7dd0
namespace ns_std_Callable_base_lambda_5e1d7808_0_Get_BSCreationClubManager_2 {
void* std_Callable_base_lambda_5e1d7808_0_Get_BSCreationClubManager_2(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_5e1d7808_0_Get_BSCreationClubManager_2

// @f4 0x1425d7de0
namespace ns_std_Callable_base_lambda_686312c7_0_Get_BSCreationClubManager {
void* std_Callable_base_lambda_686312c7_0_Get_BSCreationClubManager(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_686312c7_0_Get_BSCreationClubManager

// @f4 0x1425d7df0
namespace ns_std_Callable_base_lambda_686312c7_0_Get_BSCreationClubManager_2 {
void* std_Callable_base_lambda_686312c7_0_Get_BSCreationClubManager_2(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_686312c7_0_Get_BSCreationClubManager_2

// @f4 0x1425d7e00
namespace ns_std_Callable_base_lambda_72b2a867_0_Get_BSCreationClubManager {
// Returns its argument unchanged.
void* std_Callable_base_lambda_72b2a867_0_Get_BSCreationClubManager(void* object)
{
    return object;
}
}   // namespace ns_std_Callable_base_lambda_72b2a867_0_Get_BSCreationClubManager

// @f4 0x1425d7e10
namespace ns_std_Callable_base_lambda_72b2a867_0_Get_BSCreationClubManager_2 {
void* std_Callable_base_lambda_72b2a867_0_Get_BSCreationClubManager_2(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_72b2a867_0_Get_BSCreationClubManager_2

// @f4 0x1425d7e20
namespace ns_std_Callable_base_lambda_7f629fda_0_Get_BSCreationClubManager {
// src: reasoned name unavailable; returns its argument unchanged
void* std_Callable_base_lambda_7f629fda_0_Get_BSCreationClubManager(void* object)
{
    return object;
}
}   // namespace ns_std_Callable_base_lambda_7f629fda_0_Get_BSCreationClubManager

// @f4 0x1425d7e30
namespace ns_std_Callable_base_lambda_7f629fda_0_Get_BSCreationClubManager_2 {
void* std_Callable_base_lambda_7f629fda_0_Get_BSCreationClubManager_2(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_7f629fda_0_Get_BSCreationClubManager_2

// @f4 0x1425d7e40
namespace ns_std_Callable_base_lambda_95f5adb3_0_Get_BSCreationClubManager {
// Returns its argument unchanged.
void* std_Callable_base_lambda_95f5adb3_0_Get_BSCreationClubManager(void* object)
{
    return object;
}
}   // namespace ns_std_Callable_base_lambda_95f5adb3_0_Get_BSCreationClubManager

// @f4 0x1425d7e50
namespace ns_std_Callable_base_lambda_95f5adb3_0_Get_BSCreationClubManager_2 {
void* std_Callable_base_lambda_95f5adb3_0_Get_BSCreationClubManager_2(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_95f5adb3_0_Get_BSCreationClubManager_2

// @f4 0x1425d7e60
namespace ns_std_Callable_base_lambda_a48f425a_0_Get_BSCreationClubManager {
// Returns the pointer it is handed, unchanged: an identity accessor.  src: reasoned name
void* IdentityPointer(void* object)
{
    return object;
}
}   // namespace ns_std_Callable_base_lambda_a48f425a_0_Get_BSCreationClubManager

// @f4 0x1425d7e70
namespace ns_std_Callable_base_lambda_a48f425a_0_Get_BSCreationClubManager_2 {
void* std_Callable_base_lambda_a48f425a_0_Get(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_a48f425a_0_Get_BSCreationClubManager_2

// @f4 0x1425d7e80
namespace ns_std_Callable_base_lambda_a4dff8ae_0_Get_BSCreationClubManager {
void* std_Callable_base_lambda_a4dff8ae_0_Get_BSCreationClubManager(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_a4dff8ae_0_Get_BSCreationClubManager

// @f4 0x1425d7e90
namespace ns_std_Callable_base_lambda_a4dff8ae_0_Get_BSCreationClubManager_2 {
// Returns its argument unchanged.
void* std_Callable_base_lambda_a4dff8ae_0_Get_BSCreationClubManager_2(void* object)
{
    return object;
}
}   // namespace ns_std_Callable_base_lambda_a4dff8ae_0_Get_BSCreationClubManager_2

// @f4 0x1425d7ea0
namespace ns_std_Callable_base_lambda_a9ebd384_0_Get_BSCreationClubManager {
void* std_Callable_base_lambda_a9ebd384_0_Get_BSCreationClubManager(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_a9ebd384_0_Get_BSCreationClubManager

// @f4 0x1425d7eb0
namespace ns_std_Callable_base_lambda_a9ebd384_0_Get_BSCreationClubManager_2 {
void* std_Callable_base_lambda_a9ebd384_0_Get_BSCreationClubManager_2(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_a9ebd384_0_Get_BSCreationClubManager_2

// @f4 0x1425d7ec0
namespace ns_std_Callable_base_lambda_ac270bf7_0_Get_BSCreationClubManager {
void* std_Callable_base_lambda_ac270bf7_0_Get_BSCreationClubManager(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_ac270bf7_0_Get_BSCreationClubManager

// @f4 0x1425d7ed0
namespace ns_std_Callable_base_lambda_ac270bf7_0_Get_BSCreationClubManager_2 {
// Returns its argument unchanged.
void* std_Callable_base_lambda_ac270bf7_0_Get_BSCreationClubManager_2(void* object)
{
    return object;
}
}   // namespace ns_std_Callable_base_lambda_ac270bf7_0_Get_BSCreationClubManager_2

// @f4 0x1425d7ee0
namespace ns_std_Callable_base_lambda_d0a2a575_0_Get_BSCreationClubManager {
void* std_Callable_base_lambda_d0a2a575_0_Get_BSCreationClubManager(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_d0a2a575_0_Get_BSCreationClubManager

// @f4 0x1425d7ef0
namespace ns_std_Callable_base_lambda_d0a2a575_0_Get_BSCreationClubManager_2 {
void* std_Callable_base_lambda_d0a2a575_0_Get_BSCreationClubManager_2(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_d0a2a575_0_Get_BSCreationClubManager_2

// @f4 0x1425d7f00
namespace ns_std_Callable_base_lambda_e3889e3f_0_Get_BSCreationClubManager {
// Returns its argument unchanged.
void* std_Callable_base_lambda_e3889e3f_0_Get_BSCreationClubManager(void* object)
{
    return object;
}
}   // namespace ns_std_Callable_base_lambda_e3889e3f_0_Get_BSCreationClubManager

// @f4 0x1425d7f10
namespace ns_std_Callable_base_lambda_e3889e3f_0_Get_BSCreationClubManager_2 {
void* std_Callable_base_lambda_e3889e3f_0_Get_BSCreationClubManager_2(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_e3889e3f_0_Get_BSCreationClubManager_2

// @f4 0x1425d7f20
namespace ns_std_Callable_base_lambda_f0b55f18_0_Get_BSCreationClubManager {
void* std_Callable_base_lambda_f0b55f18_0_Get_BSCreationClubManager(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_f0b55f18_0_Get_BSCreationClubManager

// @f4 0x1425d7f30
namespace ns_std_Callable_base_lambda_f0b55f18_0_Get_BSCreationClubManager_2 {
void* std_Callable_base_lambda_f0b55f18_0_Get_BSCreationClubManager_2(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_f0b55f18_0_Get_BSCreationClubManager_2

// @f4 0x1425d7f40
namespace ns_std_Callable_base_lambda_fe01bf3e_0_Get_BSCreationClubManager {
// Returns its argument unchanged.
void* std_Callable_base_lambda_fe01bf3e_0_Get_BSCreationClubManager(void* object)
{
    return object;
}
}   // namespace ns_std_Callable_base_lambda_fe01bf3e_0_Get_BSCreationClubManager

// @f4 0x1425d7f50
namespace ns_std_Callable_base_lambda_fe01bf3e_0_Get_BSCreationClubManager_2 {
void* std_Callable_base_lambda_fe01bf3e_0_Get_BSCreationClubManager_2(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_fe01bf3e_0_Get_BSCreationClubManager_2

// @f4 0x1425d7f60
namespace ns_std_Func_impl_Get_BSCreationClubManager {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BSCreationClubManager(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BSCreationClubManager

// @f4 0x1425d7f70
namespace ns_std_Func_impl_Get_BSCreationClubManager_2 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BSCreationClubManager_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BSCreationClubManager_2

// @f4 0x1425d7f80
namespace ns_std_Func_impl_Get_BSCreationClubManager_3 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BSCreationClubManager_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BSCreationClubManager_3

// @f4 0x1425d7f90
namespace ns_std_Func_impl_Get_BSCreationClubManager_4 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BSCreationClubManager_4(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BSCreationClubManager_4

// @f4 0x1425d7fa0
namespace ns_std_Func_impl_Get_BSCreationClubManager_5 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BSCreationClubManager_5(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BSCreationClubManager_5

// @f4 0x1425d7fb0
namespace ns_std_Func_impl_Get_BSCreationClubManager_6 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BSCreationClubManager_6(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BSCreationClubManager_6

// @f4 0x1425d7fc0
namespace ns_std_Func_impl_Get_BSCreationClubManager_7 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BSCreationClubManager_7(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BSCreationClubManager_7

// @f4 0x1425d7fd0
namespace ns_std_Func_impl_Get_BSCreationClubManager_8 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BSCreationClubManager_8(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BSCreationClubManager_8

// @f4 0x1425d7fe0
namespace ns_std_Func_impl_Get_BSCreationClubManager_9 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BSCreationClubManager_9(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BSCreationClubManager_9

// @f4 0x1425d7ff0
namespace ns_std_Func_impl_Get_BSCreationClubManager_10 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BSCreationClubManager_10(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BSCreationClubManager_10

// @f4 0x1425d8000
namespace ns_std_Func_impl_Get_BSCreationClubManager_11 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BSCreationClubManager_11(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BSCreationClubManager_11

// @f4 0x1425d8010
namespace ns_std_Func_impl_Get_BSCreationClubManager_12 {
// std::_Func_impl holding a BSPlatform::BNetResult(uint64_t) completion lambda.
class BNetResultCallbackImpl_95f5adb3 {
public:
    const void* _Get() const;

    const void* const* vtable; // 00
    void* callable;            // 08 (the stored lambda)
};

// src: RTTI std::_Func_impl<...BNetResult...>::_Get (virtual slot 6): address of the stored callable
const void* BNetResultCallbackImpl_95f5adb3::_Get() const
{
    return &callable;
}
}   // namespace ns_std_Func_impl_Get_BSCreationClubManager_12

// @f4 0x1425d8020
namespace ns_std_Func_impl_Get_BSCreationClubManager_13 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BSCreationClubManager_12(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BSCreationClubManager_13

// @f4 0x1425d8030
namespace ns_std_Func_impl_Get_BSCreationClubManager_14 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BSCreationClubManager_13(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BSCreationClubManager_14

// @f4 0x1425d8040
namespace ns_std_Func_impl_Get_BSCreationClubManager_15 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BSCreationClubManager_14(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BSCreationClubManager_15

// @f4 0x1425d8050
namespace ns_std_Func_impl_Get_BSCreationClubManager_16 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BSCreationClubManager_15(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BSCreationClubManager_16

// @f4 0x1425d8060
namespace ns_std_Func_impl_Get_BSCreationClubManager_17 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BSCreationClubManager_16(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BSCreationClubManager_17

// @f4 0x1425d8070
namespace ns_std_Func_impl_Get_BSCreationClubManager_18 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BSCreationClubManager_17(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BSCreationClubManager_18

// @f4 0x1425d8080
namespace ns_std_Func_impl_Get_BSCreationClubManager_19 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BSCreationClubManager_18(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BSCreationClubManager_19

// @f4 0x1425d8090
namespace ns_std_Func_impl_Get_BSCreationClubManager_20 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BSCreationClubManager_19(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BSCreationClubManager_20

// @f4 0x1425d80a0
namespace ns_std_Func_impl_Move_BSCreationClubManager {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char std_Func_impl_vftable_169;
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

	FuncImpl* std_Func_impl_Move_BSCreationClubManager(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Move_BSCreationClubManager(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

		dest = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &std_Func_impl_vftable_169;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace ns_std_Func_impl_Move_BSCreationClubManager

// @f4 0x1425d8120
namespace ns_std_Func_impl_Move_BSCreationClubManager_2 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char std_Func_impl_vftable_176;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Move_BSCreationClubManager_2(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &std_Func_impl_vftable_176;
    where->payload = source->payload;
    return where;
}
}   // namespace ns_std_Func_impl_Move_BSCreationClubManager_2

// @f4 0x1425d8190
namespace ns_std_Func_impl_Move_BSCreationClubManager_3 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char std_Func_impl_vftable_172;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Move_BSCreationClubManager_3(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &std_Func_impl_vftable_172;
    where->payload = source->payload;
    return where;
}
}   // namespace ns_std_Func_impl_Move_BSCreationClubManager_3

// @f4 0x1425d8200
namespace ns_std_Func_impl_Move_BSCreationClubManager_4 {
// src: PC_PDB_2019 0x1425d8200

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    void* Allocate(unsigned __int64 size, unsigned int alignment, bool aligned);   // 0x141b0efd0
    static MemoryManager* GetInstance()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return (MemoryManager*)MemoryManager_Instance_cbuffer;
    }

protected:
    static void UpdateInitState(char* manager, unsigned int* state);                 // 0x141b0f450
};

namespace std {
__declspec(dllimport, noreturn) void _Xbad_alloc();
}

// std::function storage as VC2012 lays it out: the local space, then the pointer to the implementation.
struct FuncBase {
    virtual FuncBase* Copy(void* where) = 0;
    virtual void Delete(bool deallocate) = 0;
};

struct FunctionBase {
    FunctionBase() {}
    ~FunctionBase()
    {
        if (impl != 0) {
            impl->Delete(!Local());
            impl = 0;
        }
    }

    void Set(FuncBase* value)
    {
        impl = value;
    }
    bool Local() const
    {
        return (void*)impl == (void*)&space;
    }
    void Reset(const FunctionBase& right)
    {
        if (right.impl == 0)
            Set(0);
        else if (right.Local())
            Set(right.impl->Copy((void*)&space));
        else
            Set(right.impl->Copy(0));
    }

    void* space[3];
    FuncBase* impl;
};

struct Function : FunctionBase {
    Function(const Function& right)
    {
        Reset(right);
    }
};

struct Lambda {
    Function next;
    unsigned __int64 value;
};


struct Callable {
    Lambda callee;
};

struct Allocator {
    void* allocate(unsigned __int64 count)
    {
        void* ptr = MemoryManager::GetInstance()->Allocate(count * 0x38, 0, false);
        if (ptr == 0)
            std::_Xbad_alloc();
        return ptr;
    }
};

struct ImplBase {
    ImplBase() {}
    virtual ~ImplBase();
};

struct FuncImpl : ImplBase {
    FuncImpl(Callable&& value, const Allocator& al = Allocator()) : callee(static_cast<Callable&&>(value)), alloc(al) {}

    virtual ~FuncImpl();

    Callable callee;
    Allocator alloc;
};

void* std_Func_impl_Move_BSCreationClubManager_4(FuncImpl* self, void* where)
{
    if (where == 0)
        where = self->alloc.allocate(1);
    ::new (where) FuncImpl(static_cast<Callable&&>(self->callee));
    return where;
}
}   // namespace ns_std_Func_impl_Move_BSCreationClubManager_4

// @f4 0x1425d82c0
namespace ns_std_Func_impl_Move_BSCreationClubManager_5 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char std_Func_impl_vftable_179;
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

	FuncImpl* std_Func_impl_Move_BSCreationClubManager_5(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Move_BSCreationClubManager_5(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

		dest = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &std_Func_impl_vftable_179;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace ns_std_Func_impl_Move_BSCreationClubManager_5

// @f4 0x1425d8340
namespace ns_std_Func_impl_Move_BSCreationClubManager_6 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char std_Func_impl_vftable_181;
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

	FuncImpl* std_Func_impl_Move_BSCreationClubManager_6(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Move_BSCreationClubManager_6(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

		dest = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &std_Func_impl_vftable_181;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace ns_std_Func_impl_Move_BSCreationClubManager_6

// @f4 0x1425d83c0
namespace ns_std_Func_impl_Move_BSCreationClubManager_7 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char std_Func_impl_vftable_178;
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

	FuncImpl* std_Func_impl_Move_BSCreationClubManager_7(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Move_BSCreationClubManager_7(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

		dest = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &std_Func_impl_vftable_178;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace ns_std_Func_impl_Move_BSCreationClubManager_7

// @f4 0x1425d8440
namespace ns_std_Func_impl_Move_BSCreationClubManager_8 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char std_Func_impl_vftable_185;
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

	FuncImpl* std_Func_impl_Move_BSCreationClubManager_8(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Move_BSCreationClubManager_8(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

		dest = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &std_Func_impl_vftable_185;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace ns_std_Func_impl_Move_BSCreationClubManager_8

// @f4 0x1425d84c0
namespace ns_std_Func_impl_Move_BSCreationClubManager_9 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char std_Func_impl_vftable_173;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Move_BSCreationClubManager_9(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &std_Func_impl_vftable_173;
    where->payload = source->payload;
    return where;
}
}   // namespace ns_std_Func_impl_Move_BSCreationClubManager_9

// @f4 0x1425d8530
namespace ns_std_Func_impl_Move_BSCreationClubManager_10 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char std_Func_impl_vftable_177;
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

	FuncImpl* std_Func_impl_Move_BSCreationClubManager_10(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Move_BSCreationClubManager_10(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

		dest = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &std_Func_impl_vftable_177;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace ns_std_Func_impl_Move_BSCreationClubManager_10

// @f4 0x1425d85b0
namespace ns_std_Func_impl_Move_BSCreationClubManager_11 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char std_Func_impl_vftable_175;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Move_BSCreationClubManager_11(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &std_Func_impl_vftable_175;
    where->payload = source->payload;
    return where;
}
}   // namespace ns_std_Func_impl_Move_BSCreationClubManager_11

// @f4 0x1425d8620
namespace ns_std_Func_impl_Move_BSCreationClubManager_12 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char std_Func_impl_vftable_174;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Move_BSCreationClubManager_12(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &std_Func_impl_vftable_174;
    where->payload = source->payload;
    return where;
}
}   // namespace ns_std_Func_impl_Move_BSCreationClubManager_12

// @f4 0x1425d8690
namespace ns_std_Func_impl_Move_BSCreationClubManager_13 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char std_Func_impl_vftable_170;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Move_BSCreationClubManager_13(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &std_Func_impl_vftable_170;
    where->payload = source->payload;
    return where;
}
}   // namespace ns_std_Func_impl_Move_BSCreationClubManager_13

// @f4 0x1425d8700
namespace ns_std_Func_impl_Move_BSCreationClubManager_14 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char std_Func_impl_vftable_186;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Move_BSCreationClubManager_14(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &std_Func_impl_vftable_186;
    where->payload = source->payload;
    return where;
}
}   // namespace ns_std_Func_impl_Move_BSCreationClubManager_14

// @f4 0x1425d8770
namespace ns_std_Func_impl_Move_BSCreationClubManager_15 {
struct MemoryManager;
struct RequestContext;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* const std_Func_impl_vftable_187[];

void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void* MemoryManager_Allocate(MemoryManager*, size_t, uint32_t, bool);

struct CompletionCallable {
    const void* dispatch;
    RequestContext* context;
    size_t allocatorState;

    explicit CompletionCallable(const CompletionCallable& source)
        : dispatch(std_Func_impl_vftable_187), context(source.context)
    {
    }
};

CompletionCallable* std_Func_impl_Move_BSCreationClubManager_15(const CompletionCallable* source, void* storage)
{
    if (!storage) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CompletionCallable), 0, false);
        if (!storage)
            std::_Xbad_alloc();
    }
    return new (storage) CompletionCallable(*source);
}
}   // namespace ns_std_Func_impl_Move_BSCreationClubManager_15

// @f4 0x1425d87e0
namespace ns_std_Func_impl_Move_BSCreationClubManager_16 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char std_Func_impl_vftable_180;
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

	FuncImpl* std_Func_impl_Move_BSCreationClubManager_16(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Move_BSCreationClubManager_16(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

		dest = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &std_Func_impl_vftable_180;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace ns_std_Func_impl_Move_BSCreationClubManager_16

// @f4 0x1425d8860
namespace ns_std_Func_impl_Move_BSCreationClubManager_17 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char std_Func_impl_vftable_188;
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

	FuncImpl* std_Func_impl_Move_BSCreationClubManager_17(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Move_BSCreationClubManager_17(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

		dest = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &std_Func_impl_vftable_188;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace ns_std_Func_impl_Move_BSCreationClubManager_17

// @f4 0x1425d88e0
namespace ns_std_Func_impl_Move_BSCreationClubManager_18 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char std_Func_impl_vftable_171;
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

	FuncImpl* std_Func_impl_Move_BSCreationClubManager_18(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Move_BSCreationClubManager_18(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

		dest = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &std_Func_impl_vftable_171;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace ns_std_Func_impl_Move_BSCreationClubManager_18

// @f4 0x1425d8a30
namespace ns_std_Func_impl_Move_BSCreationClubManager_20 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char std_Func_impl_vftable_182;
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

	FuncImpl* std_Func_impl_Move_BSCreationClubManager_20(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Move_BSCreationClubManager_20(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

		dest = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &std_Func_impl_vftable_182;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace ns_std_Func_impl_Move_BSCreationClubManager_20

// @f4 0x1425d8ab0
namespace ns_std_Func_class_Resetm_BSCreationClubManager {
class Impl
{
public:
    virtual void Unknown00();
    virtual Impl* Copy(void* buffer);                 // slot 1 (0x08)
    virtual Impl* CopyHeap();
    virtual void Move(void* buffer);
    virtual void Destroy(bool freeMemory);                      // slot 4 (0x20)
};

struct Function
{
    char buffer[0x18];
    Impl* impl;       // 0x18

    void std_Func_class_Resetm_BSCreationClubManager(Function* other);
};

void Function::std_Func_class_Resetm_BSCreationClubManager(Function* other)
{
    if (!other->impl)
    {
        impl = 0;
    }
    else if (other->impl == (Impl*)other)
    {
        impl = other->impl->Copy(this);
        if (other->impl)
        {
            other->impl->Destroy(other->impl != (Impl*)other);
            other->impl = 0;
        }
    }
    else
    {
        impl = other->impl;
        other->impl = 0;
    }
}
}   // namespace ns_std_Func_class_Resetm_BSCreationClubManager

// @f4 0x1425d8b30
namespace ns_std_Func_class_Resetm_BSCreationClubManager_2 {
struct Node {
    virtual Node* U0();
    virtual Node* Clone(Node* parent);
    virtual void U10();
    virtual void U18();
    virtual void Destroy(bool freeSelf);
    uint64_t u8;
    uint64_t u10;
    Node* child;
};
void std_Func_class_Resetm_BSCreationClubManager_2(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        Node* sc = src->child;
        if (sc) {
            sc->Destroy(sc != src);
            src->child = 0;
        }
        return;
    }
    dst->child = c;
    src->child = 0;
}
}   // namespace ns_std_Func_class_Resetm_BSCreationClubManager_2

// @f4 0x1425d8bb0
namespace ns_std_Func_class_Resetm_BSCreationClubManager_3 {
struct Node {
    virtual Node* U0();
    virtual Node* Clone(Node* parent);
    virtual void U10();
    virtual void U18();
    virtual void Destroy(bool freeSelf);
    uint64_t u8;
    uint64_t u10;
    Node* child;
};
void std_Func_class_Resetm_BSCreationClubManager_3(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        Node* sc = src->child;
        if (sc) {
            sc->Destroy(sc != src);
            src->child = 0;
        }
        return;
    }
    dst->child = c;
    src->child = 0;
}
}   // namespace ns_std_Func_class_Resetm_BSCreationClubManager_3

// @f4 0x1425d8c30
namespace ns_std_Func_class_Resetm_BSCreationClubManager_4 {
struct Node {
    virtual Node* U0();
    virtual Node* Clone(Node* parent);
    virtual void U10();
    virtual void U18();
    virtual void Destroy(bool freeSelf);
    uint64_t u8;
    uint64_t u10;
    Node* child;
};
void std_Func_class_Resetm_BSCreationClubManager_4(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        Node* sc = src->child;
        if (sc) {
            sc->Destroy(sc != src);
            src->child = 0;
        }
        return;
    }
    dst->child = c;
    src->child = 0;
}
}   // namespace ns_std_Func_class_Resetm_BSCreationClubManager_4

// @f4 0x1425d8cb0
namespace ns_std_Func_impl_Target_type_BSCreationClubManager {
// src: reasoned name

extern unsigned char lambda_0334f482_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BSCreationClubManager()
{
    return lambda_0334f482_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BSCreationClubManager

// @f4 0x1425d8cc0
namespace ns_std_Func_impl_Target_type_BSCreationClubManager_2 {
// src: reasoned name

extern unsigned char lambda_07bd1a2a_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BSCreationClubManager_2()
{
    return lambda_07bd1a2a_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BSCreationClubManager_2

// @f4 0x1425d8cd0
namespace ns_std_Func_impl_Target_type_BSCreationClubManager_3 {
// src: reasoned name

extern unsigned char lambda_0bac696f_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BSCreationClubManager_3()
{
    return lambda_0bac696f_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BSCreationClubManager_3

// @f4 0x1425d8ce0
namespace ns_std_Func_impl_Target_type_BSCreationClubManager_4 {
// src: reasoned name

extern unsigned char lambda_0fb5607c_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BSCreationClubManager_4()
{
    return lambda_0fb5607c_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BSCreationClubManager_4

// @f4 0x1425d8cf0
namespace ns_std_Func_impl_Target_type_BSCreationClubManager_5 {
// src: reasoned name

extern unsigned char lambda_19d063ef_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BSCreationClubManager_5()
{
    return lambda_19d063ef_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BSCreationClubManager_5

// @f4 0x1425d8d00
namespace ns_std_Func_impl_Target_type_BSCreationClubManager_6 {
// src: reasoned name

extern unsigned char lambda_4af6dde3_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BSCreationClubManager_6()
{
    return lambda_4af6dde3_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BSCreationClubManager_6

// @f4 0x1425d8d10
namespace ns_std_Func_impl_Target_type_BSCreationClubManager_7 {
// src: reasoned name

extern unsigned char lambda_5168267b_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BSCreationClubManager_7()
{
    return lambda_5168267b_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BSCreationClubManager_7

// @f4 0x1425d8d20
namespace ns_std_Func_impl_Target_type_BSCreationClubManager_8 {
// src: reasoned name

extern unsigned char lambda_5e1d7808_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BSCreationClubManager_8()
{
    return lambda_5e1d7808_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BSCreationClubManager_8

// @f4 0x1425d8d30
namespace ns_std_Func_impl_Target_type_BSCreationClubManager_9 {
// src: reasoned name

extern unsigned char lambda_686312c7_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BSCreationClubManager_9()
{
    return lambda_686312c7_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BSCreationClubManager_9

// @f4 0x1425d8d40
namespace ns_std_Func_impl_Target_type_BSCreationClubManager_10 {
// src: RTTI â€” type descriptor ??_R0?AV<lambda_72b2a86752ade662ef1830fca3318a49>@@@8
// std::_Func_impl::_Target_type(): hands back the stored callable's type descriptor.
extern "C" const char lambda_72b2a867_RTTI_Type_Descriptor;

const char* std_Func_impl_Target_type_BSCreationClubManager_10()
{
    return &lambda_72b2a867_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BSCreationClubManager_10

// @f4 0x1425d8d50
namespace ns_std_Func_impl_Target_type_BSCreationClubManager_11 {
// src: reasoned name

extern unsigned char lambda_7f629fda_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BSCreationClubManager_11()
{
    return lambda_7f629fda_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BSCreationClubManager_11

// @f4 0x1425d8d60
namespace ns_std_Func_impl_Target_type_BSCreationClubManager_12 {
// src: reasoned name

extern unsigned char lambda_95f5adb3_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BSCreationClubManager_12()
{
    return lambda_95f5adb3_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BSCreationClubManager_12

// @f4 0x1425d8d70
namespace ns_std_Func_impl_Target_type_BSCreationClubManager_13 {
// src: reasoned name

extern unsigned char lambda_a48f425a_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BSCreationClubManager_13()
{
    return lambda_a48f425a_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BSCreationClubManager_13

// @f4 0x1425d8d80
namespace ns_std_Func_impl_Target_type_BSCreationClubManager_14 {
// src: reasoned name

extern unsigned char lambda_a4dff8ae_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BSCreationClubManager_14()
{
    return lambda_a4dff8ae_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BSCreationClubManager_14

// @f4 0x1425d8d90
namespace ns_std_Func_impl_Target_type_BSCreationClubManager_15 {
// src: reasoned name

extern unsigned char lambda_a9ebd384_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BSCreationClubManager_15()
{
    return lambda_a9ebd384_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BSCreationClubManager_15

// @f4 0x1425d8da0
namespace ns_std_Func_impl_Target_type_BSCreationClubManager_16 {
// src: reasoned name

extern unsigned char lambda_ac270bf7_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BSCreationClubManager_16()
{
    return lambda_ac270bf7_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BSCreationClubManager_16

// @f4 0x1425d8db0
namespace ns_std_Func_impl_Target_type_BSCreationClubManager_17 {
// src: reasoned name

extern unsigned char lambda_d0a2a575_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BSCreationClubManager_17()
{
    return lambda_d0a2a575_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BSCreationClubManager_17

// @f4 0x1425d8dc0
namespace ns_std_Func_impl_Target_type_BSCreationClubManager_18 {
// src: reasoned name

extern unsigned char lambda_e3889e3f_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BSCreationClubManager_18()
{
    return lambda_e3889e3f_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BSCreationClubManager_18

// @f4 0x1425d8dd0
namespace ns_std_Func_impl_Target_type_BSCreationClubManager_19 {
// src: reasoned name

extern unsigned char lambda_f0b55f18_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BSCreationClubManager_19()
{
    return lambda_f0b55f18_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BSCreationClubManager_19

// @f4 0x1425d8de0
namespace ns_std_Func_impl_Target_type_BSCreationClubManager_20 {
// src: reasoned name

extern unsigned char lambda_fe01bf3e_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BSCreationClubManager_20()
{
    return lambda_fe01bf3e_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BSCreationClubManager_20

// @f4 0x1425d8df0
namespace ns_std_allocator_allocate_BSCreationClubManager {
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(n * 32, 0, false);
}
void* std_allocator_allocate_BSCreationClubManager(void* self, size_t count) {
    void* ptr = 0;
    if (count) {
        if (count > 0x7ffffffffffffffULL || (ptr = Alloc32(count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace ns_std_allocator_allocate_BSCreationClubManager

// @f4 0x1425d8e60
namespace ns_std_allocator_allocate_BSCreationClubManager_2 {
class MemoryManager;
class GameAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements(GameAllocator*, size_t count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (count != 0) {
        if (count <= SIZE_MAX / elementSize) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace ns_std_allocator_allocate_BSCreationClubManager_2

// @f4 0x1425d8ed0
namespace ns_std_allocator_allocate_BSCreationClubManager_3 {
class MemoryManager;
class GameAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements(GameAllocator*, size_t count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (count != 0) {
        if (count <= SIZE_MAX / elementSize) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace ns_std_allocator_allocate_BSCreationClubManager_3

// @f4 0x1425d8f40
namespace ns_std_allocator_allocate_BSCreationClubManager_4 {
// std_allocator_allocate_BSCreationClubManager_2: allocates room for a_count 56-byte items from the engine heap; throws bad_alloc when the size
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
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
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
    Item* std_allocator_allocate_BSCreationClubManager_2(size_t a_count);
};

Item* Allocator::std_allocator_allocate_BSCreationClubManager_2(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < a_count ||
               (block = HeapAllocate(a_count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_allocator_allocate_BSCreationClubManager_4

// @f4 0x1425d8fb0
namespace ns_std_allocator_allocate_BSCreationClubManager_5 {
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(n * 32, 0, false);
}
void* std_allocator_allocate_BSCreationClubManager_3(void* self, size_t count) {
    void* ptr = 0;
    if (count) {
        if (count > 0x7ffffffffffffffULL || (ptr = Alloc32(count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace ns_std_allocator_allocate_BSCreationClubManager_5

// @f4 0x1425d9020
namespace ns_std_allocator_allocate_BSCreationClubManager_6 {
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(n * 32, 0, false);
}
void* std_allocator_allocate_BSCreationClubManager_4(void* self, size_t count) {
    void* ptr = 0;
    if (count) {
        if (count > 0x7ffffffffffffffULL || (ptr = Alloc32(count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace ns_std_allocator_allocate_BSCreationClubManager_6

// @f4 0x1425d9090
namespace ns_std_allocator_allocate_BSCreationClubManager_7 {
namespace std {
__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

void* MemoryManager_Allocate(void* pool, size_t size, size_t alignment, int flags);
void MemoryManager_UpdateInitState(void* pool, void* flag);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

// Allocates storage for the given number of 32-byte elements; throws std::bad_alloc when too large or out of memory.
void* std_allocator_allocate_BSCreationClubManager_5(void* unused, size_t count)
{
    void* result = 0;
    if (count) {
        if (count <= 0x7ffffffffffffff) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            result = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * 32, 0, 0);
        }
        if (!result) {
            std::_Xbad_alloc();
        }
    }
    return result;
}
}   // namespace ns_std_allocator_allocate_BSCreationClubManager_7

// @f4 0x1425d9100
namespace ns_std_allocator_allocate_BSCreationClubManager_8 {
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(n * 32, 0, false);
}
void* std_allocator_allocate_BSCreationClubManager_6(void* self, size_t count) {
    void* ptr = 0;
    if (count) {
        if (count > 0x7ffffffffffffffULL || (ptr = Alloc32(count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace ns_std_allocator_allocate_BSCreationClubManager_8

// @f4 0x1425d9170
namespace ns_std_allocator_allocate_BSCreationClubManager_9 {
class MemoryManager;
class GameAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements(GameAllocator*, size_t count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (count != 0) {
        if (count <= SIZE_MAX / elementSize) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace ns_std_allocator_allocate_BSCreationClubManager_9

// @f4 0x1425d91e0
namespace ns_std_allocator_allocate_BSCreationClubManager_10 {
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(n * 32, 0, false);
}
void* std_allocator_allocate_BSCreationClubManager_7(void* self, size_t count) {
    void* ptr = 0;
    if (count) {
        if (count > 0x7ffffffffffffffULL || (ptr = Alloc32(count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace ns_std_allocator_allocate_BSCreationClubManager_10

// @f4 0x1425d9250
namespace ns_std_allocator_allocate_BSCreationClubManager_11 {
class MemoryManager;
class GameAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements(GameAllocator*, size_t count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (count != 0) {
        if (count <= SIZE_MAX / elementSize) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace ns_std_allocator_allocate_BSCreationClubManager_11

// @f4 0x1425d92c0
namespace ns_std_allocator_allocate_BSCreationClubManager_12 {
class MemoryManager;
class GameAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements(GameAllocator*, size_t count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (count != 0) {
        if (count <= SIZE_MAX / elementSize) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace ns_std_allocator_allocate_BSCreationClubManager_12

// @f4 0x1425d9330
namespace ns_std_allocator_allocate_BSCreationClubManager_13 {
class MemoryManager;
class GameAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements(GameAllocator*, size_t count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (count != 0) {
        if (count <= SIZE_MAX / elementSize) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace ns_std_allocator_allocate_BSCreationClubManager_13

// @f4 0x1425d93a0
namespace ns_std_allocator_allocate_BSCreationClubManager_14 {
class MemoryManager;
class GameAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements(GameAllocator*, size_t count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (count != 0) {
        if (count <= SIZE_MAX / elementSize) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace ns_std_allocator_allocate_BSCreationClubManager_14

// @f4 0x1425d9410
namespace ns_std_allocator_allocate_BSCreationClubManager_15 {
class MemoryManager;
class GameAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements(GameAllocator*, size_t count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (count != 0) {
        if (count <= SIZE_MAX / elementSize) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace ns_std_allocator_allocate_BSCreationClubManager_15

// @f4 0x1425d9480
namespace ns_std_allocator_allocate_BSCreationClubManager_16 {
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(n * 32, 0, false);
}
void* std_allocator_allocate_BSCreationClubManager_8(void* self, size_t count) {
    void* ptr = 0;
    if (count) {
        if (count > 0x7ffffffffffffffULL || (ptr = Alloc32(count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace ns_std_allocator_allocate_BSCreationClubManager_16

// @f4 0x1425d94f0
namespace ns_std_allocator_allocate_BSCreationClubManager_17 {
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(n * 32, 0, false);
}
void* std_allocator_allocate_BSCreationClubManager_9(void* self, size_t count) {
    void* ptr = 0;
    if (count) {
        if (count > 0x7ffffffffffffffULL || (ptr = Alloc32(count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace ns_std_allocator_allocate_BSCreationClubManager_17

// @f4 0x1425d9560
namespace ns_std_allocator_allocate_BSCreationClubManager_18 {
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(n * 32, 0, false);
}
void* std_allocator_allocate_BSCreationClubManager_10(void* self, size_t count) {
    void* ptr = 0;
    if (count) {
        if (count > 0x7ffffffffffffffULL || (ptr = Alloc32(count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace ns_std_allocator_allocate_BSCreationClubManager_18

// @f4 0x1425d95d0
namespace ns_std_allocator_allocate_BSCreationClubManager_19 {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// Returns the memory manager, setting it up first if needed.
inline MemoryManager* GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return &MemoryManager_Instance_cbuffer;
}

// A 0x38-byte element kept in a standard container.
struct Element
{
    uint8_t data[0x38];
};

// Standard-library allocator backed by the game heap.
struct GameHeapAllocator
{
    Element* std_allocator_allocate_BSCreationClubManager_11(size_t count);
};

// allocate: room for count elements; throws bad_alloc on overflow or when the heap is exhausted.
Element* GameHeapAllocator::std_allocator_allocate_BSCreationClubManager_11(size_t count)
{
    void* memory = 0;
    if (count != 0 && ((size_t)-1 / sizeof(Element) < count ||
                       (memory = MemoryManager_Allocate(GetMemoryManager(), count * sizeof(Element), 0, false)) == 0))
        std::_Xbad_alloc();
    return static_cast<Element*>(memory);
}
}   // namespace ns_std_allocator_allocate_BSCreationClubManager_19

// @f4 0x1425d9640
namespace ns_std_allocator_allocate_BSCreationClubManager_20 {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void* MemoryManager_Allocate(void* allocator, size_t size, unsigned int alignment, bool aligned);

// src: REASONED allocates storage for fixed-size elements and throws on failure.
void* AllocateElements32(void*, size_t count) {
    const size_t elementSize = 32;
    void* storage = nullptr;
    if (count != 0) {
        if (count <= SIZE_MAX / elementSize) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            storage = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
        }
        if (!storage) {
            std::_Xbad_alloc();
        }
    }
    return storage;
}
}   // namespace ns_std_allocator_allocate_BSCreationClubManager_20

// @f4 0x1425d9710
namespace ns_std_allocator_deallocate_BSCreationClubManager {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_BSCreationClubManager(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_allocator_deallocate_BSCreationClubManager

// @f4 0x1425d9750
namespace ns_std_allocator_deallocate_BSCreationClubManager_2 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_BSCreationClubManager_2(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_allocator_deallocate_BSCreationClubManager_2

// @f4 0x1425d9790
namespace ns_std_allocator_deallocate_BSCreationClubManager_3 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_BSCreationClubManager_3(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_allocator_deallocate_BSCreationClubManager_3

// @f4 0x1425d97d0
namespace ns_std_allocator_deallocate_BSCreationClubManager_4 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_BSCreationClubManager_4(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_allocator_deallocate_BSCreationClubManager_4

// @f4 0x1425d9810
namespace ns_std_allocator_deallocate_BSCreationClubManager_5 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_BSCreationClubManager_5(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_allocator_deallocate_BSCreationClubManager_5

// @f4 0x1425d9850
namespace ns_std_allocator_deallocate_BSCreationClubManager_6 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_BSCreationClubManager_6(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_allocator_deallocate_BSCreationClubManager_6

// @f4 0x1425d9890
namespace ns_std_allocator_deallocate_BSCreationClubManager_7 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_BSCreationClubManager_7(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_allocator_deallocate_BSCreationClubManager_7

// @f4 0x1425d98d0
namespace ns_std_allocator_deallocate_BSCreationClubManager_8 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_BSCreationClubManager_8(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_allocator_deallocate_BSCreationClubManager_8

// @f4 0x1425d9910
namespace ns_std_allocator_deallocate_BSCreationClubManager_9 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_BSCreationClubManager_9(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_allocator_deallocate_BSCreationClubManager_9

// @f4 0x1425d9950
namespace ns_std_allocator_deallocate_BSCreationClubManager_10 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_BSCreationClubManager_10(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_allocator_deallocate_BSCreationClubManager_10

// @f4 0x1425d9990
namespace ns_std_allocator_deallocate_BSCreationClubManager_11 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_BSCreationClubManager_11(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_allocator_deallocate_BSCreationClubManager_11

// @f4 0x1425d99d0
namespace ns_std_allocator_deallocate_BSCreationClubManager_12 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_BSCreationClubManager_12(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_allocator_deallocate_BSCreationClubManager_12

// @f4 0x1425d9a10
namespace ns_std_allocator_deallocate_BSCreationClubManager_13 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_BSCreationClubManager_13(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_allocator_deallocate_BSCreationClubManager_13

// @f4 0x1425d9a50
namespace ns_std_allocator_deallocate_BSCreationClubManager_14 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_BSCreationClubManager_14(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_allocator_deallocate_BSCreationClubManager_14

// @f4 0x1425d9a90
namespace ns_std_allocator_deallocate_BSCreationClubManager_15 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_BSCreationClubManager_15(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_allocator_deallocate_BSCreationClubManager_15

// @f4 0x1425d9ad0
namespace ns_std_allocator_deallocate_BSCreationClubManager_16 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_BSCreationClubManager_16(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_allocator_deallocate_BSCreationClubManager_16

// @f4 0x1425d9b10
namespace ns_std_allocator_deallocate_BSCreationClubManager_17 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_BSCreationClubManager_17(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_allocator_deallocate_BSCreationClubManager_17

// @f4 0x1425d9b50
namespace ns_std_allocator_deallocate_BSCreationClubManager_18 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_BSCreationClubManager_18(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_allocator_deallocate_BSCreationClubManager_18

// @f4 0x1425d9b90
namespace ns_std_allocator_deallocate_BSCreationClubManager_19 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_BSCreationClubManager_19(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_allocator_deallocate_BSCreationClubManager_19

// @f4 0x1425d9bd0
namespace ns_std_allocator_deallocate_BSCreationClubManager_20 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_BSCreationClubManager_20(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_allocator_deallocate_BSCreationClubManager_20

// @f4 0x1425d9c50
namespace ns_bnet_UniquePtr_reset_BSCreationClubManager {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_BSCreationClubManager(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_reset_BSCreationClubManager

// @f4 0x1425d9c90
namespace ns_bnet_UniquePtr_reset_BSCreationClubManager_2 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_BSCreationClubManager_2(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_reset_BSCreationClubManager_2

// @f4 0x1425d9cd0
namespace ns_bnet_UniquePtr_reset_BSCreationClubManager_3 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_BSCreationClubManager_3(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_reset_BSCreationClubManager_3

// @f4 0x1425d9d10
namespace ns_bnet_UniquePtr_reset_BSCreationClubManager_4 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_BSCreationClubManager_4(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_reset_BSCreationClubManager_4

// @f4 0x1425d9d50
namespace ns_bnet_UniquePtr_reset_BSCreationClubManager_5 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_BSCreationClubManager_5(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_reset_BSCreationClubManager_5

// @f4 0x1425d9d90
namespace ns_bnet_UniquePtr_reset_BSCreationClubManager_6 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_BSCreationClubManager_6(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_reset_BSCreationClubManager_6

// @f4 0x1425d9dd0
namespace ns_bnet_UniquePtr_reset_BSCreationClubManager_7 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_BSCreationClubManager_7(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_reset_BSCreationClubManager_7

// @f4 0x1425d9e10
namespace ns_bnet_UniquePtr_reset_BSCreationClubManager_8 {
struct CleanupObject
{
    void* pointer;
    void (*release)(void*);
};

void bnet_UniquePtr_reset_BSCreationClubManager_8(CleanupObject* object)
{
    void (*release)(void*) = object->release;
    if (release != NULL)
        release(object->pointer);
    object->pointer = NULL;
}
}   // namespace ns_bnet_UniquePtr_reset_BSCreationClubManager_8

// @f4 0x1425d9e50
namespace ns_bnet_UniquePtr_reset_BSCreationClubManager_9 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_BSCreationClubManager_9(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_BSCreationClubManager_9

// @f4 0x1425d9e90
namespace ns_bnet_UniquePtr_reset_BSCreationClubManager_10 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_BSCreationClubManager_10(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_BSCreationClubManager_10

// @f4 0x1425d9ed0
namespace ns_bnet_UniquePtr_reset_BSCreationClubManager_11 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_BSCreationClubManager_11(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_BSCreationClubManager_11

// @f4 0x1425d9f10
namespace ns_bnet_UniquePtr_reset_BSCreationClubManager_12 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_BSCreationClubManager_12(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_BSCreationClubManager_12

// @f4 0x1425d9f50
namespace ns_bnet_UniquePtr_bnet_VCCS_Wallet_Balance_reset {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_VCCS_Wallet_Balance_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_VCCS_Wallet_Balance_reset

// @f4 0x1425d9f90
namespace ns_bnet_UniquePtr_bnet_VCCS_Catalog_Item_reset {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_VCCS_Catalog_Item_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_VCCS_Catalog_Item_reset

// @f4 0x1425d9fd0
namespace ns_bnet_UniquePtr_bnet_VCCS_Wallet_PurchaseResult_reset {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_VCCS_Wallet_PurchaseResult_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_VCCS_Wallet_PurchaseResult_reset

// @f4 0x142b42d30
namespace ns_init_DEG_10_BSCreationClubManager {
extern float DEG_1_BSCreationClubManager;
extern float real_41200000;
extern float DEG_10_BSCreationClubManager;

void init_DEG_10_BSCreationClubManager()
{
	DEG_10_BSCreationClubManager = real_41200000 * DEG_1_BSCreationClubManager;
}
}   // namespace ns_init_DEG_10_BSCreationClubManager

// @f4 0x142b42d50
namespace ns_init_DEG_120_BSCreationClubManager {
extern float DEG_1_BSCreationClubManager;
extern float real_42f00000;
extern float DEG_120_BSCreationClubManager;

void init_DEG_120_BSCreationClubManager()
{
	DEG_120_BSCreationClubManager = real_42f00000 * DEG_1_BSCreationClubManager;
}
}   // namespace ns_init_DEG_120_BSCreationClubManager

// @f4 0x142b42d70
namespace ns_init_DEG_135_BSCreationClubManager {
extern float DEG_1_BSCreationClubManager;
extern float real_43070000;
extern float DEG_135_BSCreationClubManager;

void init_DEG_135_BSCreationClubManager()
{
	DEG_135_BSCreationClubManager = real_43070000 * DEG_1_BSCreationClubManager;
}
}   // namespace ns_init_DEG_135_BSCreationClubManager

// @f4 0x142b42d90
namespace ns_init_DEG_150_BSCreationClubManager {
extern float DEG_1_BSCreationClubManager;
extern float real_43160000;
extern float DEG_150_BSCreationClubManager;

void init_DEG_150_BSCreationClubManager()
{
	DEG_150_BSCreationClubManager = real_43160000 * DEG_1_BSCreationClubManager;
}
}   // namespace ns_init_DEG_150_BSCreationClubManager

// @f4 0x142b42db0
namespace ns_init_DEG_15_BSCreationClubManager {
extern float DEG_1_BSCreationClubManager;
extern float real_41700000;
extern float DEG_15_BSCreationClubManager;

void init_DEG_15_BSCreationClubManager()
{
	DEG_15_BSCreationClubManager = real_41700000 * DEG_1_BSCreationClubManager;
}
}   // namespace ns_init_DEG_15_BSCreationClubManager

// @f4 0x142b42dd0
namespace ns_init_DEG_180_BSCreationClubManager {
extern float DEG_1_BSCreationClubManager;
extern float real_43340000;
extern float DEG_180_BSCreationClubManager;

void init_DEG_180_BSCreationClubManager()
{
	DEG_180_BSCreationClubManager = real_43340000 * DEG_1_BSCreationClubManager;
}
}   // namespace ns_init_DEG_180_BSCreationClubManager

// @f4 0x142b42df0
namespace ns_init_DEG_1_BSCreationClubManager {
extern float DEG_TO_RAD_BSCreationClubManager;
extern float DEG_1_BSCreationClubManager;

void init_DEG_1_BSCreationClubManager()
{
    DEG_1_BSCreationClubManager = DEG_TO_RAD_BSCreationClubManager;
}
}   // namespace ns_init_DEG_1_BSCreationClubManager

// @f4 0x142b42e10
namespace ns_init_DEG_270_BSCreationClubManager {
extern float DEG_1_BSCreationClubManager;
extern float DEG_270_BSCreationClubManager;

// Dynamic initializer: derives the scaled value from its base (times 270).
void init_DEG_270_BSCreationClubManager()
{
    DEG_270_BSCreationClubManager = DEG_1_BSCreationClubManager * 270.0f;
}
}   // namespace ns_init_DEG_270_BSCreationClubManager

// @f4 0x142b42e30
namespace ns_init_DEG_30_BSCreationClubManager {
extern float DEG_1_BSCreationClubManager;
extern float real_41f00000;
extern float DEG_30_BSCreationClubManager;

void init_DEG_30_BSCreationClubManager()
{
	DEG_30_BSCreationClubManager = real_41f00000 * DEG_1_BSCreationClubManager;
}
}   // namespace ns_init_DEG_30_BSCreationClubManager

// @f4 0x142b42e50
namespace ns_init_DEG_360_BSCreationClubManager {
extern float DEG_1_BSCreationClubManager;
extern float real_43b40000;
extern float DEG_360_BSCreationClubManager;

void init_DEG_360_BSCreationClubManager()
{
	DEG_360_BSCreationClubManager = real_43b40000 * DEG_1_BSCreationClubManager;
}
}   // namespace ns_init_DEG_360_BSCreationClubManager

// @f4 0x142b42e70
namespace ns_init_DEG_45_BSCreationClubManager {
extern float DEG_1_BSCreationClubManager;
extern float real_42340000;
extern float DEG_45_BSCreationClubManager;

void init_DEG_45_BSCreationClubManager()
{
	DEG_45_BSCreationClubManager = real_42340000 * DEG_1_BSCreationClubManager;
}
}   // namespace ns_init_DEG_45_BSCreationClubManager

// @f4 0x142b42e90
namespace ns_init_DEG_5_BSCreationClubManager {
extern float DEG_1_BSCreationClubManager;
extern float real_40a00000;
extern float DEG_5_BSCreationClubManager;

void init_DEG_5_BSCreationClubManager()
{
	DEG_5_BSCreationClubManager = real_40a00000 * DEG_1_BSCreationClubManager;
}
}   // namespace ns_init_DEG_5_BSCreationClubManager

// @f4 0x142b42eb0
namespace ns_init_DEG_60_BSCreationClubManager {
extern float DEG_1_BSCreationClubManager;
extern float real_42700000;
extern float DEG_60_BSCreationClubManager;

void init_DEG_60_BSCreationClubManager()
{
	DEG_60_BSCreationClubManager = real_42700000 * DEG_1_BSCreationClubManager;
}
}   // namespace ns_init_DEG_60_BSCreationClubManager

// @f4 0x142b42ed0
namespace ns_init_DEG_75_BSCreationClubManager {
// dynamic initializer for 'DEG_75' // src: PDB 1.10.155
extern float DEG_1_BSCreationClubManager;
extern float DEG_75_BSCreationClubManager;

void init_DEG_75_BSCreationClubManager()
{
    DEG_75_BSCreationClubManager = DEG_1_BSCreationClubManager * 75.0f;
}
}   // namespace ns_init_DEG_75_BSCreationClubManager

// @f4 0x142b42ef0
namespace ns_init_DEG_90_BSCreationClubManager {
extern float DEG_1_BSCreationClubManager;
extern float real_42b40000;
extern float DEG_90_BSCreationClubManager;

void init_DEG_90_BSCreationClubManager()
{
	DEG_90_BSCreationClubManager = real_42b40000 * DEG_1_BSCreationClubManager;
}
}   // namespace ns_init_DEG_90_BSCreationClubManager

// @f4 0x142b42f10
namespace ns_init_uiEditorNumSearchResults {
// src: placeholder name init_uiEditorNumSearchResults (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b42f10)

extern SettingT<INISettingCollection> uiEditorNumSearchResults_2;
extern void atexit_uiEditorNumSearchResults();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS_2) { etMemContextS_2 = value; }
    ~ContextScope() { etMemContextS_2 = previous; }
};

struct SettingLifetime {
    ~SettingLifetime();   // Setting::~Setting
};

struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&uiEditorNumSearchResults_2);
    }
};

int init_uiEditorNumSearchResults()
{
    reinterpret_cast<SettingInit &>(uiEditorNumSearchResults_2).SettingInit::SettingInit();
    return atexit(atexit_uiEditorNumSearchResults);
}
}   // namespace ns_init_uiEditorNumSearchResults

// @f4 0x142c04ba0
namespace ns_atexit_uiEditorNumSearchResults {
// `dynamic atexit destructor for 'uiEditorNumSearchResults'' (BSModsManager.cpp)
// src: PC_PDB_2019 0x142c04ba0
// The object (key "uiEditorNumSearchResults:Bethesda.net") is not in the shared symbol map yet, so it is referenced by address.
extern SettingT<INISettingCollection> uiEditorNumSearchResults_2;

void atexit_uiEditorNumSearchResults()
{
    uiEditorNumSearchResults_2.~SettingT<INISettingCollection>();
}
}   // namespace ns_atexit_uiEditorNumSearchResults
