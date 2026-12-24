// Functions of Havok/cloth/internal/cloth/constraint/antipinch/hclAntiPinchConstraintSetCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141f79300
namespace ns_hkArray_dtor_hclAntiPinchConstraintSetCpu {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_dtor_hclAntiPinchConstraintSetCpu(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff));
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_dtor_hclAntiPinchConstraintSetCpu

// @f4 0x141f79370
namespace ns_hclAntiPinchConstraintInstanceData_dtor {
// Reference: FNV hkxsparselyanimatedenumclass.cpp array destruction. Target contains three arrays; final base type from target vtable binding.
struct Allocator {virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual void ReturnMemory(void*,int);};extern Allocator hkContainerHeapAllocator_s_alloc;
struct hkBaseObject {virtual ~hkBaseObject(){};};
template<class T>struct Array {T* data;int count,capacity;void Clear(Allocator& allocator){count=0;if((capacity&0x80000000)==0)allocator.ReturnMemory(data,(capacity&0x3fffffff)*sizeof(T));data=0;capacity=0x80000000;}};
struct Object:hkBaseObject {unsigned __int64 field8;Array<int> first,second;Array<char> third;void hclAntiPinchConstraintInstanceData_dtor();};
void Object::hclAntiPinchConstraintInstanceData_dtor(){third.Clear(hkContainerHeapAllocator_s_alloc);second.Clear(hkContainerHeapAllocator_s_alloc);first.Clear(hkContainerHeapAllocator_s_alloc);hkBaseObject::~hkBaseObject();}
}   // namespace ns_hclAntiPinchConstraintInstanceData_dtor

// @f4 0x141f79440
namespace ns_hclAntiPinchConstraintInstanceData_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hclAntiPinchConstraintInstanceData_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hclAntiPinchConstraintInstanceData_operator_new

// @f4 0x141f79470
namespace ns_hclAntiPinchConstraintInstanceData_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hclAntiPinchConstraintInstanceData_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclAntiPinchConstraintInstanceData_operator_delete

// @f4 0x141f79500
namespace ns_hclAntiPinchConstraintInstanceData_scalar_deleting_dtor {
void hclAntiPinchConstraintInstanceData_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclAntiPinchConstraintInstanceData; REASONED destroys the object and conditionally releases its storage.
void* DeletehclAntiPinchConstraintInstanceData(void* object, uint32_t flags) {
    hclAntiPinchConstraintInstanceData_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 72 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hclAntiPinchConstraintInstanceData_scalar_deleting_dtor

// @f4 0x141f79560
namespace ns_hkArrayBase_clearAndDeallocate_hclAntiPinchConstraintSetCpu {
// Clears the count and returns owned storage through the allocator.
struct MemoryInterface {
 virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
 virtual void returnStorage(void*, int);
};
struct Buffer {
 void* storage; int used; int capacityFlags;
 void hkArrayBase_clearAndDeallocate_hclAntiPinchConstraintSetCpu(MemoryInterface& memory) throw();
};
void Buffer::hkArrayBase_clearAndDeallocate_hclAntiPinchConstraintSetCpu(MemoryInterface& memory) throw() {
 used=0;
 if((capacityFlags&0x80000000)==0) memory.returnStorage(storage,(capacityFlags&0x3fffffff)*1);
 storage=0; capacityFlags=0x80000000;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hclAntiPinchConstraintSetCpu

// @f4 0x141f79600
namespace ns_hkArrayBase_reserve_hclAntiPinchConstraintSetCpu {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve_hclAntiPinchConstraintSetCpu(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 1);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_reserve_hclAntiPinchConstraintSetCpu

// @f4 0x141f79650
namespace ns_hkArrayBase_setSize_hclAntiPinchConstraintSetCpu {
// Growable byte array: data pointer, element count, capacity with flag bits in the top two bits.
struct ByteArray
{
    uint8_t* data;
    int size;
    int capacityAndFlags;

    void hkArrayBase_setSize_hclAntiPinchConstraintSetCpu(void* allocator, int n, const uint8_t& fill);
};

// Grows the storage of an array to hold at least the requested number of elements.
void hkArrayUtil_reserve(int* result, void* allocator, void* array, int capacity, int elementSize);

// src: reasoned name unknown; kept as the placeholder.
// Resizes the array to n elements, filling every newly added element with the given byte.
void ByteArray::hkArrayBase_setSize_hclAntiPinchConstraintSetCpu(void* allocator, int n, const uint8_t& fill)
{
    int capacity = capacityAndFlags & 0x3fffffff;
    if (capacity < n)
    {
        int doubled = capacity * 2;
        int result;
        hkArrayUtil_reserve(&result, allocator, this, n < doubled ? doubled : n, 1);
    }
    int count = n - size;
    uint8_t* p = data + size;
    for (int i = 0; i < count; ++i)
    {
        new (p + i) uint8_t(fill);
    }
    size = n;
}
}   // namespace ns_hkArrayBase_setSize_hclAntiPinchConstraintSetCpu

// @f4 0x141f796e0
namespace ns_hkArray_clearAndDeallocate_hclAntiPinchConstraintSetCpu {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_clearAndDeallocate_hclAntiPinchConstraintSetCpu(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff));
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hclAntiPinchConstraintSetCpu

// @f4 0x141f797b0
namespace ns_hkArray_setSize_int_hkEnum_hclAntiPinchConstraintInstanceData_State_u_char {
struct GrowResult {
    uint32_t status;
};

extern const uint8_t hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserve(GrowResult* result, const void* allocator, void* array, int32_t capacity, int32_t elementSize);

// A Havok-style byte array.  src: modding community (hkArray)
struct ByteArray {
    uint8_t* data;
    int32_t size;
    int32_t capacityAndFlags;
};

inline void ConstructFill(uint8_t* bytes, int32_t count, const uint8_t& fill) {
    for (int32_t i = 0; i < count; ++i) {
        new (bytes + i) uint8_t(fill);
    }
}

// Resizes the array to size, filling new bytes with *fill (growing the buffer, at least doubling, when needed).
void hkArray_setSize_int_hkEnum_hclAntiPinchConstraintInstanceData_State_u_char(ByteArray* array, int32_t size, const uint8_t* fill) {
    int32_t capacity = array->capacityAndFlags & 0x3fffffff;
    if (capacity < size) {
        int32_t doubled = capacity * 2;
        GrowResult result;
        hkArrayUtil_reserve(&result, hkContainerHeapAllocator_s_alloc, array, size < doubled ? doubled : size, 1);
    }
    ConstructFill(array->data + array->size, size - array->size, *fill);
    array->size = size;
}
}   // namespace ns_hkArray_setSize_int_hkEnum_hclAntiPinchConstraintInstanceData_State_u_char
