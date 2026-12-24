// Functions of Havok/cloth/cloth/classes/reflections/hclClothDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x141df8eb0
namespace ns_hclClothData_staticClass {
extern char hclClothDataClass;

class BGSProcedureRangeExecState
{
public:
    const void* hclClothData_staticClass() const;
};

const void* BGSProcedureRangeExecState::hclClothData_staticClass() const
{
    return &hclClothDataClass;
}
}   // namespace ns_hclClothData_staticClass

// @f4 0x141df8ec0
namespace ns_finishLoadedObjecthclClothData {
uint64_t hkStringPtr_ctor_hkFinishLoadedObjectFlag(uint64_t);

extern unsigned char hclClothData_vftable[];

void finishLoadedObjecthclClothData(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = reinterpret_cast<uintptr_t>(hclClothData_vftable);
        hkStringPtr_ctor_hkFinishLoadedObjectFlag((arg1 + 16));
    }
}
}   // namespace ns_finishLoadedObjecthclClothData

// @f4 0x141df8ef0
namespace ns_cleanupLoadedObjecthclClothData {
struct Object
{
    virtual void Call(uint32_t flags); // slot 0

    void cleanupLoadedObjecthclClothData();
};

// Calls virtual function 0 with 0.
void Object::cleanupLoadedObjecthclClothData()
{
    Call(0);
}
}   // namespace ns_cleanupLoadedObjecthclClothData

// @f4 0x141df8f00
namespace ns_getVtablehclClothData {
// src: PC_PDB_2019 0x141df8f00
extern uint8_t hclClothData_vftable[];
extern "C" void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* self, uint32_t flag);

struct Obj
{
    uint64_t vtablePtr;   // 0x00 -> rsp+0x20
    uint8_t pad[0x10];    // 0x08..0x17
    uint8_t tail[0x60];   // 0x18..0x77
};

uint64_t getVtablehclClothData()
{
    Obj o;
    o.vtablePtr = (uint64_t)hclClothData_vftable;
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(&o.pad[8], 0);
    return o.vtablePtr;
}
}   // namespace ns_getVtablehclClothData

// @f4 0x141df9050
namespace ns_hclClothData_ctor_hkFinishLoadedObjectFlag {
extern void* hclClothData_vftable[];
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* apThis);

void** hclClothData_ctor(void** apThis)
{
	*apThis = hclClothData_vftable;
	hkStringPtr_ctor_hkFinishLoadedObjectFlag(apThis + 2);
	return apThis;
}
}   // namespace ns_hclClothData_ctor_hkFinishLoadedObjectFlag

// @f4 0x141df9080
namespace ns_hkArray_hclBufferDefinition_hkContainerHeapAllocator_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hclBufferDefinition_hkContainerHeapAllocator_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hclBufferDefinition_hkContainerHeapAllocator_dtor

// @f4 0x141df90e0
namespace ns_hkArray_hclClothState_hkContainerHeapAllocator_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hclClothState_hkContainerHeapAllocator_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hclClothState_hkContainerHeapAllocator_dtor

// @f4 0x141df9140
namespace ns_hkArray_hclOperator_hkContainerHeapAllocator_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hclOperator_hkContainerHeapAllocator_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hclOperator_hkContainerHeapAllocator_dtor

// @f4 0x141df91a0
namespace ns_hkArray_hclSimClothData_hkContainerHeapAllocator_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hclSimClothData_hkContainerHeapAllocator_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hclSimClothData_hkContainerHeapAllocator_dtor

// @f4 0x141df9200
namespace ns_hkArray_hclTransformSetDefinition_hkContainerHeapAllocator_dtor {
// hkContainerHeapAllocator::s_alloc — first field is the vtable pointer // src: reasoned
struct hkContainerHeapAllocator_s {
    void* vtable;
};

extern hkContainerHeapAllocator_s hkContainerHeapAllocator_s_alloc;

// hkArray<hclTransformSetDefinition const*,hkContainerHeapAllocator>::~hkArray // src: PDB 1.10.155
void hkArray_hclTransformSetDefinition_hkContainerHeapAllocator_dtor(void* _this) {
    // hkArray layout: m_data (0x0), m_size (0x8), m_capacityAndFlags (0xC) // src: reasoned
    void** m_data = (void**)_this;
    int32_t* m_size = (int32_t*)((uint8_t*)_this + 8);
    int32_t* m_capacityAndFlags = (int32_t*)((uint8_t*)_this + 0xC);

    int32_t capacityAndFlags = *m_capacityAndFlags;
    *m_size = 0;

    if (capacityAndFlags >= 0) {
        void* data = *m_data;
        // bufFree via vtable[4] (offset 0x20), this=&hkContainerHeapAllocator_s_alloc // src: reasoned
        void** vtable = (void**)hkContainerHeapAllocator_s_alloc.vtable;
        ((void(*)(void*, void*, int32_t))vtable[4])(&hkContainerHeapAllocator_s_alloc, data, (capacityAndFlags & 0x3FFFFFFF) * 8);
        *m_data = 0;
        *m_capacityAndFlags = 0x80000000;
    } else {
        *m_data = 0;
        *m_capacityAndFlags = 0x80000000;
    }
}
}   // namespace ns_hkArray_hclTransformSetDefinition_hkContainerHeapAllocator_dtor

// @f4 0x141df92c0
namespace ns_hclClothData_operator_delete {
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
void hclClothData_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclClothData_operator_delete

// @f4 0x141df9310
namespace ns_hclClothData_scalar_deleting_dtor {
void hclClothData_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclClothData; REASONED destroys the object and conditionally releases its storage.
void* DeletehclClothData(void* object, uint32_t flags) {
    hclClothData_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 128 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hclClothData_scalar_deleting_dtor

// @f4 0x141df9370
namespace ns_hkArrayBase_hclBufferDefinition_clearAndDeallocate {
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
    void hkArrayBase_hclBufferDefinition_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_hclBufferDefinition_clearAndDeallocate(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hclBufferDefinition_clearAndDeallocate

// @f4 0x141df93d0
namespace ns_hkArrayBase_hclClothState_clearAndDeallocate {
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
    void hkArrayBase_hclClothState_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hclClothState_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hclClothState_clearAndDeallocate

// @f4 0x141df9430
namespace ns_hkArrayBase_hclOperator_clearAndDeallocate {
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
    void hkArrayBase_hclOperator_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_hclOperator_clearAndDeallocate(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hclOperator_clearAndDeallocate

// @f4 0x141df9490
namespace ns_hkArrayBase_hclSimClothData_clearAndDeallocate {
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
    void hkArrayBase_hclSimClothData_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hclSimClothData_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hclSimClothData_clearAndDeallocate

// @f4 0x141df94f0
namespace ns_hkArrayBase_hclTransformSetDefinition_clearAndDeallocate {
// The heap interface the array frees its block through.
struct MemoryHeap
{
    virtual ~MemoryHeap();
    virtual void* Allocate(size_t size, uint32_t alignment);
    virtual void* Reallocate(void* block, size_t size, uint32_t alignment);
    virtual void Unknown18();
    virtual void Deallocate(void* block, uint32_t size);
};

// A dynamic array of pointers whose block comes from a caller-supplied heap. The top bit of the
// capacity word marks a block the array does not own.
struct HeapPointerArray
{
    void** data;        // 00
    uint32_t size;      // 08
    int32_t capacity;   // 0C

    void hkArrayBase_hclTransformSetDefinition_clearAndDeallocate(MemoryHeap* heap);
};

// Empties the array and returns its block to the heap when the array owns it.
void HeapPointerArray::hkArrayBase_hclTransformSetDefinition_clearAndDeallocate(MemoryHeap* heap)
{
    size = 0;
    if (capacity >= 0) {
        heap->Deallocate(data, static_cast<uint32_t>(capacity & 0x3fffffff) * 8u);
    }
    data = 0;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace ns_hkArrayBase_hclTransformSetDefinition_clearAndDeallocate

// @f4 0x141df95a0
namespace ns_hkArray_hclBufferDefinition_hkContainerHeapAllocator_clearAndDeallocate {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hclBufferDefinition_hkContainerHeapAllocator_clearAndDeallocate(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hclBufferDefinition_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141df9600
namespace ns_hkArray_hclClothState_hkContainerHeapAllocator_clearAndDeallocate {
// hkArray of 8-byte elements: clears the size and, when the storage is heap-allocated (capacity flag clear), frees
// it through the container heap allocator; leaves the array empty with the "don't free" flag set.

class hkContainerHeapAllocator
{
public:
	virtual void Unk00() = 0;
	virtual void Unk01() = 0;
	virtual void Unk02() = 0;
	virtual void Unk03() = 0;
	virtual void BufFree(void* a_ptr, int32_t a_numBytes) = 0;  // 0x20
};

extern uint64_t hkContainerHeapAllocator_s_alloc;

struct Element8
{
	uint64_t unk00;  // 00
};

struct hkArray8
{
	void hkArray_hclClothState_hkContainerHeapAllocator_clearAndDeallocate();

	Element8* data;                 // 00
	int32_t size;                    // 08
	int32_t capacityAndFlags;        // 0C
};

void hkArray8::hkArray_hclClothState_hkContainerHeapAllocator_clearAndDeallocate()
{
	size = 0;
	if (capacityAndFlags >= 0)
		reinterpret_cast<hkContainerHeapAllocator*>(&hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacityAndFlags & 0x3FFFFFFF) * sizeof(Element8));
	data = 0;
	capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_hclClothState_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141df9660
namespace ns_hkArray_hclOperator_hkContainerHeapAllocator_clearAndDeallocate {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hclOperator_hkContainerHeapAllocator_clearAndDeallocate(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hclOperator_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141df96c0
namespace ns_hkArray_hclSimClothData_hkContainerHeapAllocator_clearAndDeallocate {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hclSimClothData_hkContainerHeapAllocator_clearAndDeallocate(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hclSimClothData_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141df9720
namespace ns_hkArray_clearAndDeallocate_hclTransformSetDefinition {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_hclTransformSetDefinition(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_clearAndDeallocate_hclTransformSetDefinition

// @f4 0x142b0bcd0
namespace ns_init_hclClothDataClass {
extern unsigned char hclClothDataEnums[];
extern unsigned char hclClothDataClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hclClothDataClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclClothDataClass()
{
    hkClass_ctor(hclClothDataClass, "hclClothData", hkReferencedObjectClass_2, 128, 0, 0, hclClothDataEnums, 1, hclClothDataClass_Members, 8, 0, 0, 0, 1);
}
}   // namespace ns_init_hclClothDataClass

// @f4 0x142b0bd50
namespace ns_init_hclClothDataClass_Members {
extern uint64_t hclClothDataPlatformEnum;
extern uint64_t hclClothDataClass_Members_7_m_enum;

// src: REASONED; Copies the static scalar value.
void init_hclClothDataClass_Members() {
    hclClothDataClass_Members_7_m_enum = hclClothDataPlatformEnum;
}
}   // namespace ns_init_hclClothDataClass_Members

// @f4 0x142b0bd60
namespace ns_init_hclClothDataTypeInfo {
extern const void* hclClothDataTypeInfo;
extern const void* hclClothDataTypeInfo_m_scopedName;
extern void (*hclClothDataTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hclClothDataTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hclClothDataTypeInfo_m_vtable;
extern unsigned __int64 hclClothDataTypeInfo_m_size;
extern char str_hclClothData[];
extern char str_hclClothData_2[];
void* getVtablehclClothData();
void finishLoadedObjecthclClothData();
void cleanupLoadedObjecthclClothData();

void init_hclClothDataTypeInfo()
{
	void* pResult = getVtablehclClothData();
	hclClothDataTypeInfo = str_hclClothData;
	hclClothDataTypeInfo_m_scopedName = str_hclClothData_2;
	hclClothDataTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclClothData;
	hclClothDataTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclClothData;
	hclClothDataTypeInfo_m_vtable = pResult;
	hclClothDataTypeInfo_m_size = 0x80;
}
}   // namespace ns_init_hclClothDataTypeInfo
