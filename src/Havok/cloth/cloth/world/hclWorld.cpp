// Functions of Havok/cloth/cloth/world/hclWorld in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <xmmintrin.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x141dd10c0
namespace ns_hkArray_hclClothInstance_hkContainerHeapAllocator_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hclClothInstance_hkContainerHeapAllocator_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hclClothInstance_hkContainerHeapAllocator_dtor

// @f4 0x141dd1120
namespace ns_hkArray_hclWorldListener_hkContainerHeapAllocator_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hclWorldListener_hkContainerHeapAllocator_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hclWorldListener_hkContainerHeapAllocator_dtor

// @f4 0x141dd1180
namespace ns_hkArray_hclAction_hkContainerHeapAllocator_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hclAction_hkContainerHeapAllocator_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hclAction_hkContainerHeapAllocator_dtor

// @f4 0x141dd11e0
namespace ns_hkArray_hclCollidable_hkContainerHeapAllocator_dtor_hclWorld {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hclCollidable_hkContainerHeapAllocator_dtor_hclWorld(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hclCollidable_hkContainerHeapAllocator_dtor_hclWorld

// @f4 0x141dd1310
namespace ns_hclWorld_scalar_deleting_dtor {
void hclWorld_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclWorld; REASONED destroys the object and conditionally releases its storage.
void* DeletehclWorld(void* object, uint32_t flags) {
    hclWorld_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 160 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hclWorld_scalar_deleting_dtor

// @f4 0x141dd1370
namespace ns_hclWorldListener_scalar_deleting_dtor {
void hclWorldListener_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* hclWorldListener_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    hclWorldListener_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_hclWorldListener_scalar_deleting_dtor

// @f4 0x141dd13a0
namespace ns_hkArrayBase_hclClothInstance_clearAndDeallocate {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hclClothInstance_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hclClothInstance_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hclClothInstance_clearAndDeallocate

// @f4 0x141dd1400
namespace ns_hkArrayBase_hclWorldListener_clearAndDeallocate {
class Allocator
{
public:
    virtual void Method0();
    virtual void Method1();
    virtual void Method2();
    virtual void Method3();
    virtual void Free(void *memory, int size);
};

struct ArrayStorage
{
    void *data;
    int size;
    int capacity;
};

void hkArrayBase_hclWorldListener_clearAndDeallocate(ArrayStorage *array, Allocator *allocator)
{
    int capacity = array->capacity;
    array->size = 0;
    if (capacity >= 0) {
        allocator->Free(array->data, (capacity & 0x3fffffff) * 8);
    }
    array->data = 0;
    array->capacity = (int)0x80000000;
}
}   // namespace ns_hkArrayBase_hclWorldListener_clearAndDeallocate

// @f4 0x141dd1460
namespace ns_hkArrayBase_hclAction_clearAndDeallocate {
typedef void* Element;

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hclAction_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_hclAction_clearAndDeallocate(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hclAction_clearAndDeallocate

// @f4 0x141dd14c0
namespace ns_hkArrayBase_hclCollidable_clearAndDeallocate_hclWorld {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hclCollidable_clearAndDeallocate_hclWorld(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hclCollidable_clearAndDeallocate_hclWorld(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hclCollidable_clearAndDeallocate_hclWorld

// @f4 0x141dd1520
namespace ns_hkArrayBase_hclClothInstance_pushBack {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_hclClothInstance_pushBack(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_hclClothInstance_pushBack(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace ns_hkArrayBase_hclClothInstance_pushBack

// @f4 0x141dd1570
namespace ns_hkArrayBase_hclWorldListener_pushBack {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_hclWorldListener_pushBack(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_hclWorldListener_pushBack(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace ns_hkArrayBase_hclWorldListener_pushBack

// @f4 0x141dd15c0
namespace ns_hkArrayBase_hclAction_pushBack {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_hclAction_pushBack(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_hclAction_pushBack(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace ns_hkArrayBase_hclAction_pushBack

// @f4 0x141dd1610
namespace ns_hkArrayBase_hclCollidable_pushBack_hclWorld {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_hclCollidable_pushBack_hclWorld(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_hclCollidable_pushBack_hclWorld(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace ns_hkArrayBase_hclCollidable_pushBack_hclWorld

// @f4 0x141dd1660
namespace ns_hkArrayBase_hclFullClothJob_pushBack {
// Havok's memory allocator interface (only passed through here).
struct hkMemoryAllocator;

// hkArrayUtil::_reserveMore: grows an array's storage by one step.
void hkArrayUtil_reserveMore(hkMemoryAllocator* a_allocator, void* a_array, int a_elementSize);

// A 64-byte item of four SIMD vectors (a 4x4 matrix or transform).
struct Matrix4 {
    __m128 m_col0;
    __m128 m_col1;
    __m128 m_col2;
    __m128 m_col3;
};

// Havok's dynamic array base with the allocator passed in.
struct Matrix4Array {
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void hkArrayBase_hclFullClothJob_pushBack(hkMemoryAllocator& a_allocator, const Matrix4& a_item);

    Matrix4* m_data;  // 00
    int m_size;                 // 08
    int m_capacityAndFlags;     // 0C
};

// Appends a copy of a_item, growing the storage through the allocator first when the array is full.
void Matrix4Array::hkArrayBase_hclFullClothJob_pushBack(hkMemoryAllocator& a_allocator, const Matrix4& a_item)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(&a_allocator, this, sizeof(Matrix4));
    new (m_data + m_size) Matrix4(a_item);
    m_size++;
}
}   // namespace ns_hkArrayBase_hclFullClothJob_pushBack

// @f4 0x141dd16d0
namespace ns_hkArrayBase_void_reserve {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_void_reserve(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_void_reserve

// @f4 0x141dd1720
namespace ns_hkArrayBase_void_setSize {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { uint64_t* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArrayBase_void_setSize(hkArray8* self, void* alloc, int numElem, const uint64_t& fill) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
    }
    int oldSize = self->m_size;
    int count = numElem - oldSize;
    uint64_t* dst = &self->m_data[oldSize];
    for (int i = 0; i < count; ++i) {
        dst[i] = fill;
    }
    self->m_size = numElem;
}
}   // namespace ns_hkArrayBase_void_setSize

// @f4 0x141dd17f0
namespace ns_hkArray_hclClothInstance_hkContainerHeapAllocator_clearAndDeallocate {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hclClothInstance_hkContainerHeapAllocator_clearAndDeallocate(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hclClothInstance_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141dd1850
namespace ns_hkArray_hclWorldListener_hkContainerHeapAllocator_clearAndDeallocate {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hclWorldListener_hkContainerHeapAllocator_clearAndDeallocate(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hclWorldListener_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141dd18b0
namespace ns_hkArray_hclAction_hkContainerHeapAllocator_clearAndDeallocate {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hclAction_hkContainerHeapAllocator_clearAndDeallocate(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hclAction_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141dd1910
namespace ns_hkArray_hclCollidable_hkContainerHeapAllocator_clearAndDeallocate_hclWorld {
struct Allocator
{
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Free(void* memory, uint32_t size);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

inline void ReleaseMemory(void* memory, uint32_t size)
{
    Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
    allocator->Free(memory, size);
}

struct PointerArray
{
    void** entries;
    uint32_t count;
    int32_t capacityAndFlags;

    void hkArray_hclCollidable_hkContainerHeapAllocator_clearAndDeallocate_hclWorld();
};

void PointerArray::hkArray_hclCollidable_hkContainerHeapAllocator_clearAndDeallocate_hclWorld()
{
    const int32_t capacity = capacityAndFlags;
    count = 0;
    if (capacity >= 0)
    {
        ReleaseMemory(entries, (capacity & 0x3fffffff) * sizeof(*entries));
        entries = 0;
        capacityAndFlags = INT32_MIN;
        return;
    }
    entries = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hclCollidable_hkContainerHeapAllocator_clearAndDeallocate_hclWorld

// @f4 0x141dd1970
namespace ns_hclWorldListener_clothAddedCallback {
class hclWorldListener;

// src: RTTI (slot 1 of hclWorldListener's vtable); the function's name is not known. It does nothing (an empty virtual function).
void hclWorldListener_clothAddedCallback(hclWorldListener* object)
{
}
}   // namespace ns_hclWorldListener_clothAddedCallback

// @f4 0x141dd1980
namespace ns_hclWorldListener_clothRemovedCallback {
class hclWorldListener;

// src: RTTI (slot 2 of hclWorldListener's vtable); the function's name is not known. It does nothing (an empty virtual function).
void hclWorldListener_clothRemovedCallback(hclWorldListener* object)
{
}
}   // namespace ns_hclWorldListener_clothRemovedCallback

// @f4 0x141dd1990
namespace ns_hclWorldListener_collidableAddedCallback {
class hclWorldListener;

// src: RTTI (slot 3 of hclWorldListener's vtable); the function's name is not known. It does nothing (an empty virtual function).
void hclWorldListener_collidableAddedCallback(hclWorldListener* object)
{
}
}   // namespace ns_hclWorldListener_collidableAddedCallback

// @f4 0x141dd19a0
namespace ns_hclWorldListener_collidableRemovedCallback {
class hclWorldListener;

// src: RTTI (slot 4 of hclWorldListener's vtable); the function's name is not known. It does nothing (an empty virtual function).
void hclWorldListener_collidableRemovedCallback(hclWorldListener* object)
{
}
}   // namespace ns_hclWorldListener_collidableRemovedCallback

// @f4 0x141dd19b0
namespace ns_hkArrayBase_hclClothInstance_getCapacity {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_hclClothInstance_getCapacity(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_hclClothInstance_getCapacity

// @f4 0x141dd19c0
namespace ns_hkArrayBase_hclWorldListener_getCapacity {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_hclWorldListener_getCapacity(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_hclWorldListener_getCapacity

// @f4 0x141dd19d0
namespace ns_hkArrayBase_hclAction_getCapacity {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_hclAction_getCapacity(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_hclAction_getCapacity

// @f4 0x141dd19e0
namespace ns_hkArrayBase_hclCollidable_getCapacity {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_hclCollidable_getCapacity(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_hclCollidable_getCapacity

// @f4 0x141dd19f0
namespace ns_hclClothData_getName {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint64_t MaskQwordAt10ByFFFFFFFFFFFFFFFE(const uint64_t* fields) {
    return static_cast<uint64_t>(fields[2]) & 0xfffffffffffffffe;
}
}   // namespace ns_hclClothData_getName

// @f4 0x141dd1a00
namespace ns_hkArrayBase_hclCollidable_getSize_hclWorld {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_hclCollidable_getSize_hclWorld(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_hkArrayBase_hclCollidable_getSize_hclWorld

// @f4 0x141dd1a10
namespace ns_hkArrayBase_hclWorldListener_getSize {
struct Object
{
    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Returns the 32-bit field at offset 0x8.
uint32_t hkArrayBase_hclWorldListener_getSize(const Object* object)
{
    return object->value;
}
}   // namespace ns_hkArrayBase_hclWorldListener_getSize

// @f4 0x141dd1a20
namespace ns_hkArrayBase_hclAction_getSize {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_hclAction_getSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_hkArrayBase_hclAction_getSize

// @f4 0x141dd1a30
namespace ns_hkArrayBase_hclCollidable_getSize_hclWorld_2 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_hclCollidable_getSize_hclWorld_2(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_hkArrayBase_hclCollidable_getSize_hclWorld_2

// @f4 0x141dd1a40
namespace ns_hkArrayBase_hclClothState_BufferAccess_getSize {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_hclClothState_BufferAccess_getSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_hkArrayBase_hclClothState_BufferAccess_getSize

// @f4 0x141dd1a50
namespace ns_hkArrayBase_hclWorldListener_indexOf {
struct Body;
struct BodyArray
{
    Body** data;
    int size;
    int capacity;
    int hkArrayBase_hclWorldListener_indexOf(Body* const& value, int first, int last) const;
};

// src: New Vegas Havok array search reference.
int BodyArray::hkArrayBase_hclWorldListener_indexOf(Body* const& value, int first, int last) const
{
    if (last < 0)
        last = size;
    for (int i = first; i < last; ++i)
        if (data[i] == value)
            return i;
    return -1;
}
}   // namespace ns_hkArrayBase_hclWorldListener_indexOf

// @f4 0x141dd1a90
namespace ns_hkArrayBase_hclAction_indexOf {
struct Body;
struct BodyArray
{
    Body** data;
    int size;
    int capacity;
    int hkArrayBase_hclAction_indexOf(Body* const& value, int first, int last) const;
};

// src: New Vegas Havok array search reference.
int BodyArray::hkArrayBase_hclAction_indexOf(Body* const& value, int first, int last) const
{
    if (last < 0)
        last = size;
    for (int i = first; i < last; ++i)
        if (data[i] == value)
            return i;
    return -1;
}
}   // namespace ns_hkArrayBase_hclAction_indexOf

// @f4 0x141dd1ad0
namespace ns_hkArrayBase_hclCollidable_indexOf {
struct Body;
struct BodyArray
{
    Body** data;
    int size;
    int capacity;
    int hkArrayBase_hclCollidable_indexOf(Body* const& value, int first, int last) const;
};

// src: New Vegas Havok array search reference.
int BodyArray::hkArrayBase_hclCollidable_indexOf(Body* const& value, int first, int last) const
{
    if (last < 0)
        last = size;
    for (int i = first; i < last; ++i)
        if (data[i] == value)
            return i;
    return -1;
}
}   // namespace ns_hkArrayBase_hclCollidable_indexOf

// @f4 0x141dd1b10
namespace ns_hkJobQueue_hkJobHandlerFuncs_initProcessJobFuncs {
// src: unknown (stand-in type; address 0x141dd1b10)

// A two-field record: a 64-bit value followed by a 32-bit value.
struct UnkClass {
    uint64_t unk00;
    uint32_t unk08;

    void hkJobQueue_hkJobHandlerFuncs_initProcessJobFuncs(uint64_t value, uint32_t flags);
};

static_assert(offsetof(UnkClass, unk08) == 0x8, "");

// Sets the record's two fields.
void UnkClass::hkJobQueue_hkJobHandlerFuncs_initProcessJobFuncs(uint64_t value, uint32_t flags) {
    unk00 = value;
    unk08 = flags;
}
}   // namespace ns_hkJobQueue_hkJobHandlerFuncs_initProcessJobFuncs

// @f4 0x141dd1b20
namespace ns_hclWorldListener_postSimulationCallback {
class hclWorldListener;

// src: RTTI (slot 6 of hclWorldListener's vtable); the function's name is not known. It does nothing (an empty virtual function).
void hclWorldListener_postSimulationCallback(hclWorldListener* object)
{
}
}   // namespace ns_hclWorldListener_postSimulationCallback

// @f4 0x141dd1b30
namespace ns_hclWorldListener_preSimulationCallback {
class hclWorldListener;

// src: RTTI (slot 5 of hclWorldListener's vtable); the function's name is not known. It does nothing (an empty virtual function).
void hclWorldListener_preSimulationCallback(hclWorldListener* object)
{
}
}   // namespace ns_hclWorldListener_preSimulationCallback

// @f4 0x141dd1b40
namespace ns_hkArray_hclClothInstance_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hclClothInstance_hkContainerHeapAllocator_pushBack

// @f4 0x141dd1ba0
namespace ns_hkArray_hclWorldListener_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hclWorldListener_hkContainerHeapAllocator_pushBack

// @f4 0x141dd1c00
namespace ns_hkArray_hclAction_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hclAction_hkContainerHeapAllocator_pushBack

// @f4 0x141dd1c60
namespace ns_hkArray_hclCollidable_hkContainerHeapAllocator_pushBack_hclWorld {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hclCollidable_hkContainerHeapAllocator_pushBack_hclWorld

// @f4 0x141dd1cc0
namespace ns_hkArray_hclFullClothJob_hkContainerHeapAllocator_pushBack {
// hkArray<hclFullClothJob, hkContainerHeapAllocator>::pushBack
// src: PDB 1.10.155

extern unsigned char hkContainerHeapAllocator_s_alloc[]; // hkContainerHeapAllocator::s_alloc
void hkArrayUtil_reserveMore(const void* allocator, const void** data, int elementSize); // hkArrayUtil::_reserveMore

struct __declspec(align(16)) hclFullClothJob
{
    unsigned __int64 m_hkJob;
    unsigned __int64 m_executionData[7];
};

struct hkArrayJob
{
    hclFullClothJob* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArray_hclFullClothJob_hkContainerHeapAllocator_pushBack(hkArrayJob* self, const hclFullClothJob* job)
{
    if (self->m_size == (self->m_capacityAndFlags & 0x3FFFFFFF))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, (const void**)&self->m_data, sizeof(hclFullClothJob));
    hclFullClothJob* slot = &self->m_data[self->m_size];
    if (slot != nullptr)
        *slot = *job;
    ++self->m_size;
}
}   // namespace ns_hkArray_hclFullClothJob_hkContainerHeapAllocator_pushBack

// @f4 0x141dd1e00
namespace ns_hkArray_void_hkContainerHeapAllocator_setSize {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { uint64_t* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArray_void_hkContainerHeapAllocator_setSize(hkArray8* self, int numElem, const uint64_t& fill) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
    }
    int oldSize = self->m_size;
    int count = numElem - oldSize;
    uint64_t* dst = &self->m_data[oldSize];
    for (int i = 0; i < count; ++i) {
        dst[i] = fill;
    }
    self->m_size = numElem;
}
}   // namespace ns_hkArray_void_hkContainerHeapAllocator_setSize
