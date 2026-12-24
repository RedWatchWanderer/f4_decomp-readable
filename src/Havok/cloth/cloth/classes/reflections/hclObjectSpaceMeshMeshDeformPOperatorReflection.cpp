// Functions of Havok/cloth/cloth/classes/reflections/hclObjectSpaceMeshMeshDeformPOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141dfe4f0
namespace ns_cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPOperator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPOperator(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPOperator

// @f4 0x141dfe590
namespace ns_hclObjectSpaceMeshMeshDeformPOperator_ctor_hkFinishLoadedObjectFlag {
// The default constructor of hclObjectSpaceMeshMeshDeformPOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (30).  src: RTTI (the vtables it stores); Havok SDK class names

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
class hclObjectSpaceMeshMeshDeformPOperator : public hclOperator {
public:
    hclObjectSpaceMeshMeshDeformPOperator();
    virtual ~hclObjectSpaceMeshMeshDeformPOperator();
};

hclObjectSpaceMeshMeshDeformPOperator::hclObjectSpaceMeshMeshDeformPOperator()
{
    type = 30;
}
}   // namespace ns_hclObjectSpaceMeshMeshDeformPOperator_ctor_hkFinishLoadedObjectFlag

// @f4 0x141dfe5d0
namespace ns_hkArray_hclObjectSpaceDeformer_LocalBlockP_hkContainerHeapAllocator_dtor {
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

void hkArray_hclObjectSpaceDeformer_LocalBlockP_hkContainerHeapAllocator_dtor(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 128);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_hclObjectSpaceDeformer_LocalBlockP_hkContainerHeapAllocator_dtor

// @f4 0x141dfe630
namespace ns_hkArray_dtor_hclObjectSpaceDeformer_LocalBlockUnpackedP {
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

void hkArray_dtor_hclObjectSpaceDeformer_LocalBlockUnpackedP(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 256);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_dtor_hclObjectSpaceDeformer_LocalBlockUnpackedP

// @f4 0x141dfe6c0
namespace ns_hclObjectSpaceMeshMeshDeformPOperator_operator_delete {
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
void hclObjectSpaceMeshMeshDeformPOperator_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclObjectSpaceMeshMeshDeformPOperator_operator_delete

// @f4 0x141dfe710
namespace ns_hclObjectSpaceMeshMeshDeformPOperator_scalar_deleting_dtor {
// Scalar deleting destructor shape for the Havok cloth operator: runs the destructor and, when bit 0 of the flags is
// set, frees the block on the thread's Havok heap with the size recorded in the object (or the class size when the
// object has none recorded).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void* blockAlloc(int a_numBytes);
	virtual void blockFree(void* a_ptr, int a_numBytes);
};

struct hkMemoryRouter
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	uint64_t unk40;  // 40
	uint64_t unk48;  // 48
	uint64_t unk50;  // 50
	hkMemoryAllocator* heap;  // 58
};

class hclObjectSpaceMeshMeshDeformPOperator
{
public:
	void hclObjectSpaceMeshMeshDeformPOperator_dtor();
	hclObjectSpaceMeshMeshDeformPOperator* hclObjectSpaceMeshMeshDeformPOperator_scalar_deleting_dtor(uint32_t a_flags);

	virtual void Unk00();

	uint16_t referenceCount;   // 08
	uint16_t memSizeAndFlags;  // 0A
	uint32_t unk0C;            // 0C
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	uint64_t unk40;  // 40
	uint64_t unk48;  // 48
	uint64_t unk50;  // 50
	uint64_t unk58;  // 58
	uint64_t unk60;  // 60
	uint64_t unk68;  // 68
	uint64_t unk70;  // 70
	uint64_t unk78;  // 78
	uint64_t unk80;  // 80
	uint64_t unk88;  // 88
	uint64_t unk90;  // 90
	uint64_t unk98;  // 98
	uint64_t unkA0;  // A0
	uint64_t unkA8;  // A8
	uint64_t unkB0;  // B0
	uint64_t unkB8;  // B8
	uint64_t unkC0;  // C0
};

// src: RTTI (hclObjectSpaceMeshMeshDeformPOperator, virtual slot 0)
hclObjectSpaceMeshMeshDeformPOperator* hclObjectSpaceMeshMeshDeformPOperator::hclObjectSpaceMeshMeshDeformPOperator_scalar_deleting_dtor(uint32_t a_flags)
{
	hclObjectSpaceMeshMeshDeformPOperator_dtor();
	if (a_flags & 1) {
		int size = memSizeAndFlags == 0xFFFF ? (int)sizeof(hclObjectSpaceMeshMeshDeformPOperator) : memSizeAndFlags;
		hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
		router->heap->blockFree(this, size);
	}
	return this;
}
}   // namespace ns_hclObjectSpaceMeshMeshDeformPOperator_scalar_deleting_dtor

// @f4 0x141dfe770
namespace ns_hkArrayBase_hclObjectSpaceDeformer_LocalBlockP_clearAndDeallocate {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArrayBase_hclObjectSpaceDeformer_LocalBlockP_clearAndDeallocate(hkArray48* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 128);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArrayBase_hclObjectSpaceDeformer_LocalBlockP_clearAndDeallocate

// @f4 0x141dfe7d0
namespace ns_hkArrayBase_clearAndDeallocate_LocalBlockUnpackedP {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArrayBase_clearAndDeallocate_LocalBlockUnpackedP(hkArray48* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 256);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_LocalBlockUnpackedP

// @f4 0x141dfe850
namespace ns_hkArray_clearAndDeallocate_hclObjectSpaceDeformer_LocalBlockP {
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

void hkArray_clearAndDeallocate_hclObjectSpaceDeformer_LocalBlockP(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 128);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hclObjectSpaceDeformer_LocalBlockP

// @f4 0x141dfe8b0
namespace ns_hkArray_clearAndDeallocate_hclObjectSpaceDeformer_LocalBlockUnpackedP {
struct HavokAllocator
{
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void FreeBlock(void* memory, uint32_t bytes);
};

extern HavokAllocator hkContainerHeapAllocator_s_alloc;

inline void ReleaseBlock(void* memory, uint32_t bytes)
{
    HavokAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
    allocator->FreeBlock(memory, bytes);
}

struct HavokArray
{
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};

void hkArray_clearAndDeallocate_hclObjectSpaceDeformer_LocalBlockUnpackedP(HavokArray* array)
{
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        const uint32_t capacity = capacityAndFlags & 0x3fffffffu;
        ReleaseBlock(array->data, capacity * 256);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_clearAndDeallocate_hclObjectSpaceDeformer_LocalBlockUnpackedP

// @f4 0x142b0d070
namespace ns_init_hclObjectSpaceMeshMeshDeformPOperatorClass {
extern const char hclObjectSpaceMeshMeshDeformPOperatorClass_Members[];
extern unsigned char hclObjectSpaceMeshMeshDeformOperatorClass[];
extern unsigned char hclObjectSpaceMeshMeshDeformPOperatorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclObjectSpaceMeshMeshDeformPOperatorClass()
{
    hkClass_ctor(hclObjectSpaceMeshMeshDeformPOperatorClass, "hclObjectSpaceMeshMeshDeformPOperator", hclObjectSpaceMeshMeshDeformOperatorClass, 200, 0, 0, 0, 0, hclObjectSpaceMeshMeshDeformPOperatorClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace ns_init_hclObjectSpaceMeshMeshDeformPOperatorClass

// @f4 0x142b0d0e0
namespace ns_init_hclObjectSpaceMeshMeshDeformPOperatorTypeInfo {
extern const void* hclObjectSpaceMeshMeshDeformPOperatorTypeInfo;
extern const void* hclObjectSpaceMeshMeshDeformPOperatorTypeInfo_m_scopedName;
extern void (*hclObjectSpaceMeshMeshDeformPOperatorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hclObjectSpaceMeshMeshDeformPOperatorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hclObjectSpaceMeshMeshDeformPOperatorTypeInfo_m_vtable;
extern unsigned __int64 hclObjectSpaceMeshMeshDeformPOperatorTypeInfo_m_size;
extern char str_hclObjectSpaceMeshMeshDeformPOperator[];
extern char str_hclObjectSpaceMeshMeshDeformPOperator_2[];
void* getVtablehclObjectSpaceMeshMeshDeformPOperator();
void finishLoadedObjecthclObjectSpaceMeshMeshDeformPOperator();
void cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPOperator();

void init_hclObjectSpaceMeshMeshDeformPOperatorTypeInfo()
{
	void* pResult = getVtablehclObjectSpaceMeshMeshDeformPOperator();
	hclObjectSpaceMeshMeshDeformPOperatorTypeInfo = str_hclObjectSpaceMeshMeshDeformPOperator;
	hclObjectSpaceMeshMeshDeformPOperatorTypeInfo_m_scopedName = str_hclObjectSpaceMeshMeshDeformPOperator_2;
	hclObjectSpaceMeshMeshDeformPOperatorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclObjectSpaceMeshMeshDeformPOperator;
	hclObjectSpaceMeshMeshDeformPOperatorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPOperator;
	hclObjectSpaceMeshMeshDeformPOperatorTypeInfo_m_vtable = pResult;
	hclObjectSpaceMeshMeshDeformPOperatorTypeInfo_m_size = 0xc8;
}
}   // namespace ns_init_hclObjectSpaceMeshMeshDeformPOperatorTypeInfo
