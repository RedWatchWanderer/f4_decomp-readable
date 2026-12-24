// Functions of Havok/common/geometryutilities/mesh/skin/hkSkinBinding in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <xmmintrin.h>

// @f4 0x141f625e0
namespace ns_hkSkinBinding_ctor_hkFinishLoadedObjectFlag {
struct DispatchObject { const void* dispatch; };
extern const char hkSkinBinding_vftable[];

DispatchObject* hkSkinBinding_ctor_hkFinishLoadedObjectFlag(DispatchObject* self)
{
    self->dispatch = hkSkinBinding_vftable;
    return self;
}
}   // namespace ns_hkSkinBinding_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f62600
namespace ns_hkSkinBinding_getNumSections {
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
};


void hkSkinBinding_getNumSections(Object* apArg1)
{
    apArg1->m10->vf4();
}
}   // namespace ns_hkSkinBinding_getNumSections

// @f4 0x141f62620
namespace ns_hkSkinBinding_lockSection {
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
};


void hkSkinBinding_lockSection(Object* apArg1)
{
    apArg1->m10->vf5();
}
}   // namespace ns_hkSkinBinding_lockSection

// @f4 0x141f62640
namespace ns_hkSkinBinding_unlockSection {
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


void hkSkinBinding_unlockSection(Object* apArg1)
{
    apArg1->m10->vf6();
}
}   // namespace ns_hkSkinBinding_unlockSection

// @f4 0x141f62660
namespace ns_hkSkinBinding_getName {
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
};


void hkSkinBinding_getName(Object* apArg1)
{
    apArg1->m10->vf7();
}
}   // namespace ns_hkSkinBinding_getName

// @f4 0x141f62680
namespace ns_hkSkinBinding_setName {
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
};


void hkSkinBinding_setName(Object* apArg1)
{
    apArg1->m10->vf8();
}
}   // namespace ns_hkSkinBinding_setName

// @f4 0x141f626a0
namespace ns_hkSkinBinding_getClassType {
extern unsigned char hkSkinBindingClass[];

void* hkSkinBinding_getClassType()
{
    return hkSkinBindingClass;
}
}   // namespace ns_hkSkinBinding_getClassType

// @f4 0x141f626b0
namespace ns_hkSkinBinding_findBone {
// Havok string helpers.
namespace hkString {
    int strCmp(const char* a, const char* b);
}

// A string owned when the low bit of the pointer is set.
class hkStringPtr {
public:
    const char* cString() const { return (const char*)((uintptr_t)m_stringAndFlag & ~(uintptr_t)1); }

    const char* m_stringAndFlag;
};

template <class T, class Allocator>
class hkArray {
public:
    int getSize() const { return m_size; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator {};
struct hkMatrix4f { float m[16]; };

// The base shape class.  src: PC_PDB_2019
class hkMeshShape {
public:
    void* m_vtable;
    uint32_t m_memSizeAndRefCount;
};

template <class T>
class hkRefPtr {
public:
    T* m_pntr;
};

// A mesh shape with a skeleton binding.  src: PC_PDB_2019
class hkSkinBinding : public hkMeshShape {
public:
    int findBone(const char* name) const;

    hkRefPtr<hkMeshShape> m_skin;
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_worldFromBoneTransforms;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_boneNames;
};

// src: PC_PDB_2019 0x141f626b0
int hkSkinBinding::findBone(const char* name) const
{
    for (int i = m_boneNames.getSize() - 1; i >= 0; i--) {
        const char* boneName = m_boneNames[i].cString();
        if (boneName && name && hkString::strCmp(boneName, name) == 0)
            return i;
    }
    return -1;
}
}   // namespace ns_hkSkinBinding_findBone

// @f4 0x141f62780
namespace ns_hkSkinBinding_dtor {
class Allocator_141f66250;

class Allocator_141f62780 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

struct SmallElement {
    uint64_t unk00;
};

struct BigElement {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

struct SmallArray {
    SmallElement* data;
    uint32_t size;
    uint32_t capacity;
};

struct BigArray {
    BigElement* data;
    uint32_t size;
    uint32_t capacity;
};

struct RefObject {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();

    union {
        uint32_t refCount;
        struct {
            uint16_t count;
            uint16_t flags;
        };
    };
};

struct Object {
    void* vtable;
    uint64_t unk08;
    RefObject* refObject;
    BigArray bigArray;
    SmallArray smallArray;
};

extern Allocator_141f66250 hkContainerHeapAllocator_s_alloc;
extern "C" uint8_t hkBaseObject_vftable[];

void hkStringPtr_dtor(SmallElement* element);

static inline Allocator_141f62780* GlobalAllocator()
{
    return reinterpret_cast<Allocator_141f62780*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc));
}

void hkSkinBinding_dtor(Object* object)
{
    SmallElement* elements = object->smallArray.data;
    for (int index = (int)object->smallArray.size - 1; index >= 0; --index) {
        hkStringPtr_dtor(&elements[index]);
    }

    uint32_t smallCapacity = object->smallArray.capacity;
    object->smallArray.size = 0;
    if ((int)smallCapacity >= 0)
        GlobalAllocator()->unk20(object->smallArray.data, (smallCapacity & 0x3fffffff) * 8);
    object->smallArray.data = 0;
    (&object->smallArray.capacity)[0] = 0x80000000;

    uint32_t bigCapacity = object->bigArray.capacity;
    object->bigArray.size = 0;
    if ((int)bigCapacity >= 0)
        GlobalAllocator()->unk20(object->bigArray.data, (bigCapacity & 0x3fffffff) * 64);
    object->bigArray.data = 0;
    (&object->bigArray.capacity)[0] = 0x80000000;

    RefObject* refObject = object->refObject;
    if (refObject != 0 && refObject->flags != 0) {
        uint32_t current;
        uint32_t updated;
        do {
            current = refObject->refCount;
            updated = (current & 0xffff0000u) | ((current - 1) & 0xffffu);
        } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&refObject->refCount), (long)updated, (long)current) != (long)current);
        if ((uint16_t)updated == 0)
            refObject->unk18();
    }
    object->refObject = 0;

    (&object->vtable)[0] = hkBaseObject_vftable;
}
}   // namespace ns_hkSkinBinding_dtor

// @f4 0x141f62880
namespace ns_hkSkinBinding_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkSkinBinding_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkSkinBinding_operator_delete

// @f4 0x141f628e0
namespace ns_hkSkinBinding_scalar_deleting_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkMemoryRouter {
public:
    uint64_t pad00[11];
    hkMemoryAllocator* m_heap;
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    uint16_t m_pad08;
    uint16_t m_memSizeAndFlags;
    uint32_t m_referenceCount;
};

class hkSkinBinding : public hkReferencedObject {
public:
    uint64_t pad10[5];

    virtual ~hkSkinBinding();

    static void operator delete(void* p) {
        hkSkinBinding* obj = static_cast<hkSkinBinding*>(p);
        uint16_t memSize = obj->m_memSizeAndFlags;
        int size = sizeof(hkSkinBinding);
        if (memSize != 0xffff) {
            size = memSize;
        }
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->m_heap->blockFree(obj, size);
    }
};

// src: PC_PDB_2019 0x141f628e0
void* hkSkinBinding_scalar_deleting_dtor(hkSkinBinding* self, unsigned int flags) {
    self->hkSkinBinding::~hkSkinBinding();
    if (flags & 1) {
        hkSkinBinding::operator delete(self);
    }
    return self;
}
}   // namespace ns_hkSkinBinding_scalar_deleting_dtor

// @f4 0x141f62940
namespace ns_hkArrayBase_hkMatrix4f_append {
struct Matrix {
    __m128 rows[4];

    void CopyFrom(const Matrix& other) {
        rows[0] = other.rows[0];
        rows[1] = other.rows[1];
        rows[2] = other.rows[2];
        rows[3] = other.rows[3];
    }
};

struct ArrayAllocator;
struct MatrixArray;

struct ReserveResult {
    int32_t status;
};

extern void hkArrayUtil_reserve(ReserveResult* result, ArrayAllocator* allocator,
                         MatrixArray* array, int32_t capacity, uint32_t elementSize);

struct MatrixArray {
    Matrix* values;
    int32_t size;
    int32_t capacityAndFlags;

    void Reserve(ArrayAllocator* allocator, int32_t requestedCapacity) {
        const int32_t capacity = capacityAndFlags & 0x3fffffff;
        if (capacity < requestedCapacity) {
            ReserveResult result;
            const int32_t doubled = capacity * 2;
            hkArrayUtil_reserve(&result, allocator, this,
                         requestedCapacity < doubled ? doubled : requestedCapacity, sizeof(Matrix));
        }
    }

    void hkArrayBase_hkMatrix4f_append(ArrayAllocator* allocator, const Matrix* source, int32_t count);
};

void MatrixArray::hkArrayBase_hkMatrix4f_append(ArrayAllocator* allocator, const Matrix* source, int32_t count) {
    const int32_t newSize = size + count;
    if (newSize > (capacityAndFlags & 0x3fffffff))
        Reserve(allocator, newSize);

    Matrix* destination = values + size;
    for (int32_t index = 0; index < count; ++index)
        destination[index].CopyFrom(source[index]);

    size = newSize;
}
}   // namespace ns_hkArrayBase_hkMatrix4f_append
