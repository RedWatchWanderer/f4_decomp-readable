// Functions of bsshader/DebrisInstanceData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <functional>
#include "BSTArray.h"
#include "NiRefObject.h"
#include <new>
#include <string.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x1428dc1a0
namespace ns_NVFlex_DebrisInstanceData_ctor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x17];
    void* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};


extern int NiRefObject_ms_uiObjects;
extern unsigned char NiRefObject_vftable[];
extern unsigned char BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];
extern unsigned char NVFlex_DebrisInstanceData_vftable[];
void BSTArrayBase_ctor(void*);
void BSTArrayBase_InitialReserve(void*, void*, int, int);
void BSTAlignedHeapArrayAllocatorBase_ctor(void*);

void* NVFlex_DebrisInstanceData_ctor(Object* apArg1)
{
    StackObj20 tmp;
    apArg1->m8 = 0;
    apArg1->m0 = NiRefObject_vftable;
    _InterlockedIncrement((long*)&NiRefObject_ms_uiObjects);
    apArg1->m0 = NVFlex_DebrisInstanceData_vftable;
    BSTAlignedHeapArrayAllocatorBase_ctor(&apArg1->m10);
    Object2* sub = (Object2*)&apArg1->m10;
    BSTArrayBase_ctor(&sub->m10);
    tmp.m0 = BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable;
    tmp.m8 = sub;
    BSTArrayBase_InitialReserve(&sub->m10, &tmp, 0x90 + 0x70, 0x90);
    apArg1->m28 = 0;
    return apArg1;
}
}   // namespace ns_NVFlex_DebrisInstanceData_ctor

// @f4 0x1428dc2c0
namespace ns_NVFlex_DebrisInstanceData_QEmpty {
// NVFlex_DebrisInstanceData_QEmpty: whether the 32-bit value at +0x20 is zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t value;  // 20

    bool NVFlex_DebrisInstanceData_QEmpty();
};

bool Object::NVFlex_DebrisInstanceData_QEmpty()
{
    return value == 0;
}
}   // namespace ns_NVFlex_DebrisInstanceData_QEmpty

// @f4 0x1428dc2d0
namespace ns_NVFlex_DebrisInstanceData_Write {
// src: reasoned (the callable inside a VS2012 std::function: call in slot 2, delete in slot 4)
class FuncImpl
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Call(void* argument);      // slot 2
    virtual void Unk03();
    virtual void DeleteThis(bool deallocate); // slot 4
};

// src: reasoned (VS2012 std::function layout: small-object space, then the callable at 0x18)
struct Function
{
    uint8_t             space[0x18];
    FuncImpl* impl; // 0x18
};

// src: reasoned
struct Task
{
    int32_t NVFlex_DebrisInstanceData_Write(Function* function);

    uint8_t unk00[0x10];
    uint8_t argument[0x10]; // 0x10
    int32_t result;         // 0x20
};

// Runs the function on the argument and returns the result; the function (passed by value) is destroyed.
int32_t Task::NVFlex_DebrisInstanceData_Write(Function* function)
{
    if (!function->impl)
        std::_Xbad_function_call();
    function->impl->Call(argument);
    int32_t value = result;
    if (function->impl)
    {
        function->impl->DeleteThis(function->impl != reinterpret_cast<FuncImpl*>(function));
        function->impl = NULL;
    }
    if (function->impl)
    {
        function->impl->DeleteThis(function->impl != reinterpret_cast<FuncImpl*>(function));
        function->impl = NULL;
    }
    return value;
}
}   // namespace ns_NVFlex_DebrisInstanceData_Write

// @f4 0x1428dc350
namespace ns_NVFlex_DebrisInstanceData_Read {
class DispatchInterface_23 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_55 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(bool) = 0;
};
class DispatchInterface_38 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(bool) = 0;
};

void NVFlex_DebrisInstanceData_Read(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value121 = *reinterpret_cast<const uint64_t*>(arg2 + 0x18);
    if (!(value121 != 0)) {
        std::_Xbad_function_call();
    } else {
        const uint64_t value281 = *reinterpret_cast<const uint64_t*>(value121);
        reinterpret_cast<DispatchInterface_23*>(value121)->Invoke((arg1 + 16));
        const uint64_t value381 = *reinterpret_cast<const uint64_t*>(arg2 + 0x18);
        if (!(value381 == 0)) {
            const uint64_t value471 = *reinterpret_cast<const uint64_t*>(value381);
            reinterpret_cast<DispatchInterface_38*>(value381)->Invoke(value381 != arg2);
            *reinterpret_cast<uint64_t*>(arg2 + 0x18) = 0;
        }
        const uint64_t value671 = *reinterpret_cast<const uint64_t*>(arg2 + 0x18);
        if (!(value671 == 0)) {
            const uint64_t value761 = *reinterpret_cast<const uint64_t*>(value671);
            reinterpret_cast<DispatchInterface_55*>(value671)->Invoke(value671 != arg2);
            *reinterpret_cast<uint64_t*>(arg2 + 0x18) = 0;
        }
        return;
    }
}
}   // namespace ns_NVFlex_DebrisInstanceData_Read

// @f4 0x1428dc3c0
namespace ns_NVFlex_DebrisInstanceData_DeleteThis {
class DispatchInterface_4e {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
uint64_t NVFlex_DebrisInstanceDataOwner_RecycleInstanceData(uint64_t, uint64_t);
class DispatchInterface_3d {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t NVFlex_DebrisInstanceData_DeleteThis(uint64_t arg1)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (!(value61 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value61)->value);
        const uint64_t value191 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        if (!(value191 == 0)) {
            *reinterpret_cast<uint32_t*>(arg1 + 0x20) = 0;
        }
        const uint64_t callResult391 = NVFlex_DebrisInstanceDataOwner_RecycleInstanceData(value61, arg1);
        const uint32_t atomicValue441 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value61)->value));
        if (!(atomicValue441 != 0)) {
            const uint64_t value501 = *reinterpret_cast<const uint64_t*>(value61);
            return reinterpret_cast<DispatchInterface_3d*>(value61)->Invoke();
        } else {
            return callResult391;
        }
    } else {
        const uint64_t value651 = *reinterpret_cast<const uint64_t*>(arg1);
        return reinterpret_cast<DispatchInterface_4e*>(arg1)->Invoke(1);
    }
}
}   // namespace ns_NVFlex_DebrisInstanceData_DeleteThis

// @f4 0x1428dc420
namespace ns_NVFlex_DebrisInstanceDataOwner_ctor {
// NVFlex::DebrisInstanceDataOwner's constructor: the base part, its vtable and an empty BSTArray.
// src: RTTI (??_7DebrisInstanceDataOwner@NVFlex@@6B@)
// The base constructor (0x141bb0bc0) and the array constructors are not bound yet, so they are called by
// placeholder and the vtable is stored explicitly in the order the game's constructor does it.

void BSGeometry_ctor(void* base);                         // the base class constructor
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* base);                 // BSTArrayBase's constructor

extern const uint8_t NVFlex_DebrisInstanceDataOwner_vftable[];   // NVFlex::DebrisInstanceDataOwner's vtable

struct Array
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

inline void Construct(Array* array)
{
    BSTArrayHeapAllocator_ctor(&array->allocator);
    BSTArrayBase_ctor(&array->base);
}

namespace NVFlex
{
    struct DebrisInstanceDataOwner
    {
        DebrisInstanceDataOwner();

        const void* vtbl;
        uint8_t unk008[0x160 - 0x08];
        Array instances;
    };

    DebrisInstanceDataOwner::DebrisInstanceDataOwner()
    {
        BSGeometry_ctor(this);
        vtbl = NVFlex_DebrisInstanceDataOwner_vftable;
        Construct(&instances);
    }
}
}   // namespace ns_NVFlex_DebrisInstanceDataOwner_ctor

// @f4 0x1428dc470
namespace ns_NVFlex_DebrisInstanceDataOwner_dtor {
struct Member160
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x158];
	Member160 k160;
};
extern void* NVFlex_DebrisInstanceDataOwner_vftable[];
void BSTArray_NiPointer_NVFlex_DebrisInstanceData_BSTArrayHeapAllocator_dtor(void* apThis);
void BSGeometry_dtor(Object* apThis);

void NVFlex_DebrisInstanceDataOwner_dtor(Object* apThis)
{
	apThis->pVtable = NVFlex_DebrisInstanceDataOwner_vftable;
	BSTArray_NiPointer_NVFlex_DebrisInstanceData_BSTArrayHeapAllocator_dtor(&apThis->k160);
	BSGeometry_dtor(apThis);
}
}   // namespace ns_NVFlex_DebrisInstanceDataOwner_dtor

// @f4 0x1428dc4b0
namespace ns_NVFlex_DebrisInstanceDataOwner_CreateInstanceData {
// src: PC_PDB_2019 0x1428dc4b0

template <class T> class NiPointer {
public:
    T* object;

    NiPointer() : object(0) {}
    NiPointer(const NiPointer& other) : object(other.object) {
        if (object)
            object->IncRefCount();
    }
    NiPointer& operator=(T* other) {
        T* old = object;
        if (old != other) {
            if (other)
                other->IncRefCount();
            object = other;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return object; }
    T* operator->() const { return object; }
};

struct Transform {
    float rotation[3][4];
    float translation[3];
    float scale;
};

struct Bound {
    float center[3];
    float radius;
};

struct BSGeometry : NiRefObject { // src: RTTI
    const char* name;
    void* controller;
    void* extraData;
    void* parent;
    Transform local;
    Transform world;
    Bound worldBound;
    Transform previousWorld;
    void* collision;
    uint64_t flags;
    uint64_t userData;
    float fade;
    uint32_t updateState;
    Bound modelBound;
    void* properties[2];
    void* skin;
    void* renderData;
    uint64_t vertexDescriptor;
    uint16_t geometryType;
};

struct AlignedHeapStorage {
    void* data;
    uint32_t capacity;
};

struct InstanceBuffer : AlignedHeapStorage, BSTArrayBase {};

namespace NVFlex {
struct DebrisInstanceDataOwner;

class DebrisInstanceData : public NiRefObject { // src: RTTI
public:
    InstanceBuffer instances;
    NiPointer<DebrisInstanceDataOwner> owner;
};

struct DebrisArray : BSTArrayHeapAllocator, BSTArrayBase {
    DebrisInstanceData* Back() const {
        return static_cast<DebrisInstanceData**>(data)[size - 1];
    }
    void PopBack() {
        DebrisInstanceData* entry = Back();
        if (entry)
            entry->DecRefCount();
        --size;
    }
};

struct DebrisInstanceDataOwner : BSGeometry { // src: RTTI
    DebrisArray available;
protected:
    NiPointer<DebrisInstanceData> CreateInstanceData();
public:
};
}

static_assert(sizeof(BSGeometry) == 0x160, "geometry size");
static_assert(sizeof(NVFlex::DebrisInstanceData) == 0x30, "debris instance size");

struct MemoryManager;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern "C" void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);
extern "C" NVFlex::DebrisInstanceData* NVFlex_DebrisInstanceData_ctor(void*);

NiPointer<NVFlex::DebrisInstanceData> NVFlex::DebrisInstanceDataOwner::CreateInstanceData()
{
    NiPointer<DebrisInstanceData> instance;
    if (available.size) {
        instance = available.Back();
        available.PopBack();
    } else {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(DebrisInstanceData), 0, false);
        instance = storage ? NVFlex_DebrisInstanceData_ctor(storage) : 0;
    }

    if (instance)
        instance->owner = this;
    return instance;
}
}   // namespace ns_NVFlex_DebrisInstanceDataOwner_CreateInstanceData

// @f4 0x1428dc5e0
namespace ns_NVFlex_DebrisInstanceDataOwner_RecycleInstanceData {
extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
int BSTArrayBase_AddUninitialized(void*, void*, int, int);

struct DebrisData
{
    uint8_t pad0[0x8];
    int refCount;
    uint8_t padc[0x1c];
    void* field28;
};

struct RefCounted
{
    virtual void vf0();
    virtual void vf1(DebrisData*);
    int refCount;
};

struct DebrisInstanceDataOwner
{
    uint8_t pad0[0x160];
    void* data;
    uint32_t capacity;
    uint32_t size;
    uint8_t allocator;
};

struct AllocatorFunctor
{
    void* vtbl;
    DebrisInstanceDataOwner* owner;
};

void NVFlex_DebrisInstanceDataOwner_RecycleInstanceData(DebrisInstanceDataOwner* owner, DebrisData* data)
{
    if (data != 0)
    {
        RefCounted* old = (RefCounted*)data->field28;
        if (old != 0)
        {
            data->field28 = 0;
            if (_InterlockedDecrement((long*)&old->refCount) == 0)
            {
                old->vf1(data);
            }
        }

        uint8_t* pool = (uint8_t*)owner + 0x160;
        AllocatorFunctor functor;
        functor.vtbl = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.owner = (DebrisInstanceDataOwner*)pool;
        uint32_t index = BSTArrayBase_AddUninitialized((void*)(pool + 0x10), &functor, *(uint32_t*)(pool + 8), 8);
        if (index != 0xffffffff)
        {
            void** slot = (void**)((uint8_t*)owner->data + (uint64_t)index * 8);
            if (slot != 0)
            {
                *slot = data;
                _InterlockedIncrement((long*)&data->refCount);
            }
        }
    }
}
}   // namespace ns_NVFlex_DebrisInstanceDataOwner_RecycleInstanceData

// @f4 0x1428dc670
namespace ns_BSTArray_Add_DebrisInstanceData {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_Add_DebrisInstanceData(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_DebrisInstanceData

// @f4 0x1428dc710
namespace ns_BSTArray_ctor_DebrisData {
struct AlignedArray;
struct ArrayStorage;

struct AlignedAllocator
{
    void* allocation;
    size_t capacity;
};

struct AllocatorBinding
{
    const void* dispatch;
    AlignedAllocator* allocator;
};

extern const char BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable;
void BSTAlignedHeapArrayAllocatorBase_ctor(AlignedAllocator* allocator);
void BSTArrayBase_ctor(ArrayStorage* storage);
void BSTArrayBase_InitialReserve(ArrayStorage* storage, AllocatorBinding* allocator, uint32_t capacity, uint32_t entrySize);

struct AlignedArray
{
    AlignedAllocator allocator;

    ArrayStorage* Storage()
    {
        return reinterpret_cast<ArrayStorage*>(this + 1);
    }

    AlignedArray(uint32_t capacity)
    {
        BSTAlignedHeapArrayAllocatorBase_ctor(&allocator);
        BSTArrayBase_ctor(Storage());
        AllocatorBinding binding = { &BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable, &allocator };
        BSTArrayBase_InitialReserve(Storage(), &binding, capacity, 0x90);
    }

    AlignedArray* BSTArray_ctor_DebrisData(uint32_t capacity);
};

AlignedArray* AlignedArray::BSTArray_ctor_DebrisData(uint32_t capacity)
{
    this->AlignedArray::AlignedArray(capacity);
    return this;
}
}   // namespace ns_BSTArray_ctor_DebrisData

// @f4 0x1428dc770
namespace ns_BSTArray_NiPointer_NVFlex_DebrisInstanceData_BSTArrayHeapAllocator_ctor {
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
RecordArray* BSTArray_NiPointer_NVFlex_DebrisInstanceData_BSTArrayHeapAllocator_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_NiPointer_NVFlex_DebrisInstanceData_BSTArrayHeapAllocator_ctor

// @f4 0x1428dc7e0
namespace ns_BSTArray_dtor_DebrisData {
void BSTArrayBase_dtor(void* base);
void BSTAlignedHeapArrayAllocatorBase_dtor(void* allocator);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* allocator);

// src: REASONED; Releases the array storage and bases.
void BSTArray_dtor_DebrisData(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(array);
}
}   // namespace ns_BSTArray_dtor_DebrisData

// @f4 0x1428dc820
namespace ns_BSTArray_NiPointer_NVFlex_DebrisInstanceData_BSTArrayHeapAllocator_dtor {
struct RefBase {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem { RefBase* obj; };

struct ScrapArr {
    Elem* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_NiPointer_NVFlex_DebrisInstanceData_BSTArrayHeapAllocator_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr::BSTArray_NiPointer_NVFlex_DebrisInstanceData_BSTArrayHeapAllocator_dtor() {
    Elem* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace ns_BSTArray_NiPointer_NVFlex_DebrisInstanceData_BSTArrayHeapAllocator_dtor

// @f4 0x1428dc8b0
namespace ns_NiPointer_NVFlex_DebrisInstanceDataOwner_operator_assign {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_NVFlex_DebrisInstanceDataOwner_operator_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_NVFlex_DebrisInstanceDataOwner_operator_assign

// @f4 0x1428dc910
namespace ns_std_Func_class_operator_call_BSTArray_NVFlex_DebrisData_DebrisInstanceData {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void std_Func_class_operator_call_BSTArray_NVFlex_DebrisData_DebrisInstanceData(char* apThis)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2();
}
}   // namespace ns_std_Func_class_operator_call_BSTArray_NVFlex_DebrisData_DebrisInstanceData

// @f4 0x1428dc930
namespace ns_std_Func_class_operator_call_BSTArray_NVFlex_DebrisData_DebrisInstanceData_2 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void std_Func_class_operator_call_BSTArray_NVFlex_DebrisData_DebrisInstanceData_2(char* apThis)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2();
}
}   // namespace ns_std_Func_class_operator_call_BSTArray_NVFlex_DebrisData_DebrisInstanceData_2

// @f4 0x1428dc950
namespace ns_NiPointer_NVFlex_DebrisInstanceData_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct RefCounted {
    virtual void Destroy();
    virtual void DeleteThis();
    uint32_t refCount;
};

struct Holder {
    RefCounted* object;
};

// Releases the held object, then frees the holder when the low flag bit is set.
Holder* NiPointer_NVFlex_DebrisInstanceData_scalar_deleting_dtor(Holder* holder, uint32_t flags)
{
    RefCounted* object = holder->object;
    if (object) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0)
            object->DeleteThis();
    }

    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, holder, 0);
    }

    return holder;
}
}   // namespace ns_NiPointer_NVFlex_DebrisInstanceData_scalar_deleting_dtor

// @f4 0x1428dc9c0
namespace ns_NVFlex_DebrisInstanceData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NVFlex_DebrisInstanceData_dtor(void*, int);

void* NVFlex_DebrisInstanceData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NVFlex_DebrisInstanceData_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_NVFlex_DebrisInstanceData_scalar_deleting_dtor

// @f4 0x1428dca20
namespace ns_NVFlex_DebrisInstanceDataOwner_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x158];
    unsigned char m160; // +0x160
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char NVFlex_DebrisInstanceDataOwner_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, unsigned char);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSGeometry_dtor(void*);
void* BSTArray_NiPointer_NVFlex_DebrisInstanceData_BSTArrayHeapAllocator_dtor(void*, int);

void* NVFlex_DebrisInstanceDataOwner_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = NVFlex_DebrisInstanceDataOwner_vftable;
    BSTArray_NiPointer_NVFlex_DebrisInstanceData_BSTArrayHeapAllocator_dtor(&apArg1->m160, apArg2);
    BSGeometry_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}
}   // namespace ns_NVFlex_DebrisInstanceDataOwner_scalar_deleting_dtor

// @f4 0x1428dcab0
namespace ns_BSTArray_AddUninitialized_DebrisInstanceData {
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_AddUninitialized_NVFlex(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace ns_BSTArray_AddUninitialized_DebrisInstanceData

// @f4 0x1428dcaf0
namespace ns_BSTArray_Clear_DebrisData {
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_Clear_DebrisData(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_DebrisData

// @f4 0x1428dcb20
namespace ns_BSTArray_NiPointer_NVFlex_DebrisInstanceData_BSTArrayHeapAllocator_Clear {
struct RefBase {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8 {
    RefBase* obj;
};
struct Elem16 {
    RefBase* obj;
    uint64_t unk08;
};

struct ScrapArr {
    Elem8* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_NiPointer_NVFlex_DebrisInstanceData_BSTArrayHeapAllocator_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr::BSTArray_NiPointer_NVFlex_DebrisInstanceData_BSTArrayHeapAllocator_Clear(bool freeMem) {
    Elem8* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NiPointer_NVFlex_DebrisInstanceData_BSTArrayHeapAllocator_Clear

// @f4 0x1428dcbb0
namespace ns_BSTArray_DestructItems_DebrisInstanceData {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTArray_DestructItems_DebrisInstanceData(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace ns_BSTArray_DestructItems_DebrisInstanceData

// @f4 0x1428dcc10
namespace ns_NVFlex_DebrisInstanceDataOwner_GetRTTI {
extern char NVFlex_DebrisInstanceDataOwner_ms_RTTI;

class BGSProcedureRangeExecState
{
public:
    const void* NVFlex_DebrisInstanceDataOwner_GetRTTI() const;
};

const void* BGSProcedureRangeExecState::NVFlex_DebrisInstanceDataOwner_GetRTTI() const
{
    return &NVFlex_DebrisInstanceDataOwner_ms_RTTI;
}
}   // namespace ns_NVFlex_DebrisInstanceDataOwner_GetRTTI

// @f4 0x1428dcc20
namespace ns_BSTArray_InitialReserve_DebrisData {
// src: RTTI (BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor): an array allocator for 16-byte aligned heap
// blocks, with its functor.
template <uint32_t Alignment>
class BSTAlignedHeapArrayAllocator {
public:
    struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor {
        AllocatorFunctor(BSTAlignedHeapArrayAllocator* allocator) : allocator(allocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
        void Deallocate();

        BSTAlignedHeapArrayAllocator* allocator;
    };

    void* data;         // 00
    uint32_t capacity;  // 08
};

// A BSTArray on 16-byte aligned heap blocks, seen as its allocator and base parts.
struct AlignedHeapArrayParts {
    BSTAlignedHeapArrayAllocator<16> allocator;  // 00
    BSTArrayBase base;                           // 10
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSTArray<T, BSTAlignedHeapArrayAllocator<16>>::reserve, one instance of the template). Makes
// room for count items of 0x90 bytes through a temporary allocator functor.
void BSTArray_InitialReserve_DebrisData(AlignedHeapArrayParts* array, uint32_t count)
{
    BSTArrayBase_InitialReserve(&array->base, BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor(&array->allocator), count, 0x90);
}
}   // namespace ns_BSTArray_InitialReserve_DebrisData

// @f4 0x1428dcc80
namespace ns_BSTArray_RemoveLast_NVFlex {
class Ref {
public:
    virtual void Unk00();
    virtual void DeleteThis();  // slot 1
    volatile long refCount;     // 08
};
struct Stack {
    Ref** items;  // 00
    char pad08[8];
    uint32_t count;         // 10
};

// Pops the top reference, releasing it.
void BSTArray_RemoveLast_NVFlex(Stack* stack)
{
    Ref* top = stack->items[stack->count - 1];
    if (top && _InterlockedDecrement(&top->refCount) == 0) {
        top->DeleteThis();
    }
    --stack->count;
}
}   // namespace ns_BSTArray_RemoveLast_NVFlex

// @f4 0x142b502b0
namespace ns_init_NVFlex_DebrisInstanceDataOwner_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NVFlex_DebrisInstanceDataOwner_ms_RTTI;
extern TypeInfo BSGeometry_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the DebrisInstanceDataOwner type by name.  src: STRING "DebrisInstanceDataOwner"
void init_NVFlex_DebrisInstanceDataOwner_ms_RTTI()
{
    NiRTTI_ctor(&NVFlex_DebrisInstanceDataOwner_ms_RTTI, "DebrisInstanceDataOwner", &BSGeometry_ms_RTTI);
}
}   // namespace ns_init_NVFlex_DebrisInstanceDataOwner_ms_RTTI
