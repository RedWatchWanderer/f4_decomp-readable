// Functions of Havok/cloth/cloth/classes/reflections/hclMeshBoneDeformOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <limits.h>
#include <new>
#include <stdint.h>

// @f4 0x141dfc310
namespace ns_cleanupLoadedObjecthclMeshBoneDeformOperatorTriangleBonePair {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclMeshBoneDeformOperatorTriangleBonePair()
{
}
}   // namespace ns_cleanupLoadedObjecthclMeshBoneDeformOperatorTriangleBonePair

// @f4 0x141dfc360
namespace ns_cleanupLoadedObjecthclMeshBoneDeformOperator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclMeshBoneDeformOperator(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclMeshBoneDeformOperator

// @f4 0x141dfc3d0
namespace ns_hclMeshBoneDeformOperator_ctor_hkFinishLoadedObjectFlag {
// The default constructor of hclMeshBoneDeformOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (16).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString {
    NameString() { hkStringPtr_ctor_hkFinishLoadedObjectFlag(); }

    void hkStringPtr_ctor_hkFinishLoadedObjectFlag();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclMeshBoneDeformOperator : public hclOperator {
public:
    hclMeshBoneDeformOperator();
    virtual ~hclMeshBoneDeformOperator();
};

hclMeshBoneDeformOperator::hclMeshBoneDeformOperator()
{
    type = 16;
}
}   // namespace ns_hclMeshBoneDeformOperator_ctor_hkFinishLoadedObjectFlag

// @f4 0x141dfc410
namespace ns_hkArray_dtor_hclMeshBoneDeformOperatorReflection {
struct hkMemoryAllocator;

struct hkMemoryAllocatorVtbl {
    void* reserved[4];
    void (*bufFree)(hkMemoryAllocator* allocator, void* p, int numBytes);
};

struct hkMemoryAllocator {
    hkMemoryAllocatorVtbl* vtbl;
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            hkContainerHeapAllocator_s_alloc.vtbl->bufFree(&hkContainerHeapAllocator_s_alloc, m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

// An 80-byte array element whose type is not identified yet.
struct hkArrayElement {
    char data[0x50];
};

// src: reasoned name (hkArray<T>::~hkArray for an 80-byte element: frees the buffer and resets the array)
void hkArray_Destroy(hkArray<hkArrayElement>* array)
{
    array->~hkArray();
}
}   // namespace ns_hkArray_dtor_hclMeshBoneDeformOperatorReflection

// @f4 0x141dfc480
namespace ns_hclMeshBoneDeformOperator_dtor {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator hkContainerHeapAllocator_s_alloc;
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)hkContainerHeapAllocator_s_alloc.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
extern void* hclMeshBoneDeformOperator_vftable[];extern void* hclOperator_vftable[];extern void* hkBaseObject_vftable[];
struct Subobject {unsigned long long unk00,unk08,unk10;void hkStringPtr_dtor();};
struct Owner{void* vtable;unsigned long long unk08;Subobject sub;ArrayStorage first,second;void hclMeshBoneDeformOperator_dtor();};
void Owner::hclMeshBoneDeformOperator_dtor(){vtable=hclMeshBoneDeformOperator_vftable;second.release(2);first.release(80);vtable=hclOperator_vftable;sub.hkStringPtr_dtor();vtable=hkBaseObject_vftable;}
}   // namespace ns_hclMeshBoneDeformOperator_dtor

// @f4 0x141dfc540
namespace ns_hclMeshBoneDeformOperator_operator_delete {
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
void hclMeshBoneDeformOperator_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclMeshBoneDeformOperator_operator_delete

// @f4 0x141dfc590
namespace ns_hclMeshBoneDeformOperator_scalar_deleting_dtor {
void hclMeshBoneDeformOperator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclMeshBoneDeformOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclMeshBoneDeformOperator(void* object, uint32_t flags) {
    hclMeshBoneDeformOperator_dtor(object);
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
}   // namespace ns_hclMeshBoneDeformOperator_scalar_deleting_dtor

// @f4 0x141dfc5f0
namespace ns_hkArrayBase_clearAndDeallocate_hclMeshBoneDeformOperatorReflection {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// src: RTTI (class key)
class hclMeshBoneDeformOperator {
public:
    // class key unknown (no RTTI)
    struct TriangleBonePair {
        uint8_t data[0x50];  // src: reasoned (the size the code uses)
    };
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Empties the array and frees its heap block (unless it does not own it).  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hclMeshBoneDeformOperator::TriangleBonePair>::_clearAndDeallocate(hkMemoryAllocator& allocator)
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hclMeshBoneDeformOperator::TriangleBonePair)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hclMeshBoneDeformOperatorReflection

// @f4 0x141dfc650
namespace ns_hkArray_clearAndDeallocate_hclMeshBoneDeformOperatorReflection {
struct hkMemoryAllocator;

struct hkMemoryAllocatorVtbl {
    void* reserved[4];
    void (*bufFree)(hkMemoryAllocator* allocator, void* p, int numBytes);
};

struct hkMemoryAllocator {
    hkMemoryAllocatorVtbl* vtbl;
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            hkContainerHeapAllocator_s_alloc.vtbl->bufFree(&hkContainerHeapAllocator_s_alloc, m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

// An 80-byte array element whose type is not identified yet.
struct hkArrayElement {
    char data[0x50];
};

// src: reasoned name (hkArray<T>::~hkArray for an 80-byte element: frees the buffer and resets the array)
void hkArray_Destroy(hkArray<hkArrayElement>* array)
{
    array->~hkArray();
}
}   // namespace ns_hkArray_clearAndDeallocate_hclMeshBoneDeformOperatorReflection

// @f4 0x142b0ca40
namespace ns_init_hclMeshBoneDeformOperatorClass {
extern unsigned char hclMeshBoneDeformOperatorClass_Members[];
extern unsigned char hclOperatorClass[];
extern unsigned char hclMeshBoneDeformOperatorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclMeshBoneDeformOperatorClass()
{
    hkClass_ctor(hclMeshBoneDeformOperatorClass, "hclMeshBoneDeformOperator", hclOperatorClass, 72, 0, 0, 0, 0, hclMeshBoneDeformOperatorClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace ns_init_hclMeshBoneDeformOperatorClass

// @f4 0x142b0cab0
namespace ns_init_hclMeshBoneDeformOperatorTriangleBonePairClass {
extern unsigned char hclMeshBoneDeformOperator_TriangleBonePairClass_Members[];
extern unsigned char hclMeshBoneDeformOperatorTriangleBonePairClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclMeshBoneDeformOperatorTriangleBonePairClass()
{
    hkClass_ctor(hclMeshBoneDeformOperatorTriangleBonePairClass, "hclMeshBoneDeformOperatorTriangleBonePair", 0, 80, 0, 0, 0, 0, hclMeshBoneDeformOperator_TriangleBonePairClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hclMeshBoneDeformOperatorTriangleBonePairClass

// @f4 0x142b0cb10
namespace ns_init_hclMeshBoneDeformOperatorTypeInfo {
typedef void (*FinishObject)(void*, int);
typedef void (*CleanupObject)(void*);

struct ClothTypeInfo
{
    const char* name;
    const char* scopedName;
    FinishObject finish;
    CleanupObject cleanup;
    const void* vtable;
    size_t size;

    void Initialize(const char* typeName, const char* scopedTypeName, FinishObject finishObject,
                    CleanupObject cleanupObject, const void* virtualTable, size_t objectSize)
    {
        name = typeName;
        scopedName = scopedTypeName;
        finish = finishObject;
        cleanup = cleanupObject;
        vtable = virtualTable;
        size = objectSize;
    }
};

extern ClothTypeInfo hclMeshBoneDeformOperatorTypeInfo;
void finishLoadedObjecthclMeshBoneDeformOperator(void* object, int finishing);
void cleanupLoadedObjecthclMeshBoneDeformOperator(void* object);
const void* getVtablehclMeshBoneDeformOperator();

void init_hclMeshBoneDeformOperatorTypeInfo()
{
    hclMeshBoneDeformOperatorTypeInfo.Initialize("hclMeshBoneDeformOperator", "!hclMeshBoneDeformOperator",
                             finishLoadedObjecthclMeshBoneDeformOperator, cleanupLoadedObjecthclMeshBoneDeformOperator, getVtablehclMeshBoneDeformOperator(), 0x48);
}
}   // namespace ns_init_hclMeshBoneDeformOperatorTypeInfo
