// Functions of Havok/cloth/cloth/classes/reflections/hclBoneSpaceMeshMeshDeformPNTBOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <limits.h>
#include <xmmintrin.h>

// @f4 0x141df6ad0
namespace ns_finishLoadedObjecthclBoneSpaceMeshMeshDeformPNTBOperator {
extern const void* const hclOperator_vftable[];
extern const void* const hclBoneSpaceMeshMeshDeformPNTBOperator_vftable[];

struct OperatorSettings;
OperatorSettings* hkStringPtr_ctor_hkFinishLoadedObjectFlag(OperatorSettings* settings);

struct ClothOperator
{
    const void* const* dispatch;
    uint64_t referenceState;

    struct
    {
        uint64_t bindingState;
        uint32_t vertexFormat;
    } settings;
};

void finishLoadedObjecthclBoneSpaceMeshMeshDeformPNTBOperator(ClothOperator* storage)
{
    if (storage)
    {
        storage->dispatch = hclOperator_vftable;
        hkStringPtr_ctor_hkFinishLoadedObjectFlag(reinterpret_cast<OperatorSettings*>(&storage->settings));
        storage->dispatch = hclBoneSpaceMeshMeshDeformPNTBOperator_vftable;
        storage->settings.vertexFormat = 0x1d;
    }
}
}   // namespace ns_finishLoadedObjecthclBoneSpaceMeshMeshDeformPNTBOperator

// @f4 0x141df6b10
namespace ns_cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNTBOperator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNTBOperator(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNTBOperator

// @f4 0x141df6bb0
namespace ns_hclBoneSpaceMeshMeshDeformPNTBOperator_ctor_hkFinishLoadedObjectFlag {
// The default constructor of hclBoneSpaceMeshMeshDeformPNTBOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (29).  src: RTTI (the vtables it stores); Havok SDK class names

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
class hclBoneSpaceMeshMeshDeformPNTBOperator : public hclOperator {
public:
    hclBoneSpaceMeshMeshDeformPNTBOperator();
    virtual ~hclBoneSpaceMeshMeshDeformPNTBOperator();
};

hclBoneSpaceMeshMeshDeformPNTBOperator::hclBoneSpaceMeshMeshDeformPNTBOperator()
{
    type = 29;
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformPNTBOperator_ctor_hkFinishLoadedObjectFlag

// @f4 0x141df6bf0
namespace ns_hkArray_dtor_hclBoneSpaceDeformer_LocalBlockPNTB {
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

void hkArray_dtor_hclBoneSpaceDeformer_LocalBlockPNTB(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 640);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_dtor_hclBoneSpaceDeformer_LocalBlockPNTB

// @f4 0x141df6c50
namespace ns_hkArray_dtor_hclBoneSpaceDeformer_LocalBlockUnpackedPNTB {
typedef void (*BufFreeFn)(void* self, void* p, int numBytes);
struct HeapAllocator { BufFreeFn* vtable; };
extern HeapAllocator hkContainerHeapAllocator_s_alloc;
struct hkArray1024 { void* data; int size; int capacityAndFlags; void clearAndDeallocate(); };
void hkArray1024::clearAndDeallocate() { size = 0; if (capacityAndFlags >= 0) hkContainerHeapAllocator_s_alloc.vtable[4](&hkContainerHeapAllocator_s_alloc, data, (capacityAndFlags & 0x3fffffff) * 1024); data = 0; capacityAndFlags = 0x80000000; }
}   // namespace ns_hkArray_dtor_hclBoneSpaceDeformer_LocalBlockUnpackedPNTB

// @f4 0x141df6ce0
namespace ns_hclBoneSpaceMeshMeshDeformPNTBOperator_operator_delete {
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
void hclBoneSpaceMeshMeshDeformPNTBOperator_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformPNTBOperator_operator_delete

// @f4 0x141df6d30
namespace ns_hclBoneSpaceMeshMeshDeformPNTBOperator_scalar_deleting_dtor {
void hclBoneSpaceMeshMeshDeformPNTBOperator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclBoneSpaceMeshMeshDeformPNTBOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclBoneSpaceMeshMeshDeformPNTBOperator(void* object, uint32_t flags) {
    hclBoneSpaceMeshMeshDeformPNTBOperator_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 184 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformPNTBOperator_scalar_deleting_dtor

// @f4 0x141df6d90
namespace ns_hkArrayBase_hclBoneSpaceDeformer_LocalBlockPNTB_clearAndDeallocate {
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

// class key unknown (no RTTI)
class hclBoneSpaceDeformer {
public:
    // class key unknown (no RTTI)
    struct LocalBlockPNTB {
        uint8_t data[0x280];  // src: reasoned (the size the code uses)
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
void hkArrayBase<hclBoneSpaceDeformer::LocalBlockPNTB>::_clearAndDeallocate(hkMemoryAllocator& allocator)
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hclBoneSpaceDeformer::LocalBlockPNTB)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hclBoneSpaceDeformer_LocalBlockPNTB_clearAndDeallocate

// @f4 0x141df6de0
namespace ns_hkArrayBase_clearAndDeallocate_hclBoneSpaceDeformer_LocalBlockUnpackedPNTB {
class MemoryAllocator
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020(void* buffer, int32_t numBytes);
};

struct Element
{
    unsigned char unknown000[0x400];
};

class hkArray
{
public:
    enum
    {
        kCapacityMask = 0x3FFFFFFF,
        kDontDeallocate = (int32_t)0x80000000
    };

    void hkArrayBase_clearAndDeallocate_hclBoneSpaceDeformer(MemoryAllocator& allocator);

    Element* _data;
    int32_t _size;
    int32_t _capacityAndFlags;
};

void hkArray::hkArrayBase_clearAndDeallocate_hclBoneSpaceDeformer(MemoryAllocator& allocator)
{
    _size = 0;
    if ((_capacityAndFlags & kDontDeallocate) == 0)
    {
        allocator.unknown020(_data, (_capacityAndFlags & kCapacityMask) * sizeof(Element));
        _data = 0;
        _capacityAndFlags = kDontDeallocate;
    }
    else
    {
        _data = 0;
        _capacityAndFlags = kDontDeallocate;
    }
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hclBoneSpaceDeformer_LocalBlockUnpackedPNTB

// @f4 0x141df6e60
namespace ns_hkArray_clearAndDeallocate_hclBoneSpaceDeformer_LocalBlockPNTB {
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

void hkArray_clearAndDeallocate_hclBoneSpaceDeformer_LocalBlockPNTB(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 640);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hclBoneSpaceDeformer_LocalBlockPNTB

// @f4 0x141df6ec0
namespace ns_hkArray_clearAndDeallocate_hclBoneSpaceDeformer_LocalBlockUnpackedPNTB {
typedef void (*BufFreeFn)(void* self, void* p, int numBytes);
struct HeapAllocator { BufFreeFn* vtable; };
extern HeapAllocator hkContainerHeapAllocator_s_alloc;
struct hkArray1024 { void* data; int size; int capacityAndFlags; void clearAndDeallocate(); };
void hkArray1024::clearAndDeallocate() { size = 0; if (capacityAndFlags >= 0) hkContainerHeapAllocator_s_alloc.vtable[4](&hkContainerHeapAllocator_s_alloc, data, (capacityAndFlags & 0x3fffffff) * 1024); data = 0; capacityAndFlags = 0x80000000; }
}   // namespace ns_hkArray_clearAndDeallocate_hclBoneSpaceDeformer_LocalBlockUnpackedPNTB

// @f4 0x142b0b4b0
namespace ns_init_hclBoneSpaceMeshMeshDeformPNTBOperatorClass {
extern const char hclBoneSpaceMeshMeshDeformPNTBOperatorClass_Members[];
extern unsigned char hclBoneSpaceMeshMeshDeformOperatorClass[];
extern unsigned char hclBoneSpaceMeshMeshDeformPNTBOperatorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclBoneSpaceMeshMeshDeformPNTBOperatorClass()
{
    hkClass_ctor(hclBoneSpaceMeshMeshDeformPNTBOperatorClass, "hclBoneSpaceMeshMeshDeformPNTBOperator", hclBoneSpaceMeshMeshDeformOperatorClass, 184, 0, 0, 0, 0, hclBoneSpaceMeshMeshDeformPNTBOperatorClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace ns_init_hclBoneSpaceMeshMeshDeformPNTBOperatorClass

// @f4 0x142b0b520
namespace ns_init_hclBoneSpaceMeshMeshDeformPNTBOperatorTypeInfo {
extern const void* hclBoneSpaceMeshMeshDeformPNTBOperatorTypeInfo;
extern const void* hclBoneSpaceMeshMeshDeformPNTBOperatorTypeInfo_m_scopedName;
extern void (*hclBoneSpaceMeshMeshDeformPNTBOperatorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hclBoneSpaceMeshMeshDeformPNTBOperatorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hclBoneSpaceMeshMeshDeformPNTBOperatorTypeInfo_m_vtable;
extern unsigned __int64 hclBoneSpaceMeshMeshDeformPNTBOperatorTypeInfo_m_size;
extern char str_hclBoneSpaceMeshMeshDeformPNTBOperator[];
extern char str_hclBoneSpaceMeshMeshDeformPNTBOperator_2[];
void* getVtablehclBoneSpaceMeshMeshDeformPNTBOperator();
void finishLoadedObjecthclBoneSpaceMeshMeshDeformPNTBOperator();
void cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNTBOperator();

void init_hclBoneSpaceMeshMeshDeformPNTBOperatorTypeInfo()
{
	void* pResult = getVtablehclBoneSpaceMeshMeshDeformPNTBOperator();
	hclBoneSpaceMeshMeshDeformPNTBOperatorTypeInfo = str_hclBoneSpaceMeshMeshDeformPNTBOperator;
	hclBoneSpaceMeshMeshDeformPNTBOperatorTypeInfo_m_scopedName = str_hclBoneSpaceMeshMeshDeformPNTBOperator_2;
	hclBoneSpaceMeshMeshDeformPNTBOperatorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclBoneSpaceMeshMeshDeformPNTBOperator;
	hclBoneSpaceMeshMeshDeformPNTBOperatorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNTBOperator;
	hclBoneSpaceMeshMeshDeformPNTBOperatorTypeInfo_m_vtable = pResult;
	hclBoneSpaceMeshMeshDeformPNTBOperatorTypeInfo_m_size = 0xb8;
}
}   // namespace ns_init_hclBoneSpaceMeshMeshDeformPNTBOperatorTypeInfo
