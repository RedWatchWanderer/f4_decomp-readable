// Functions of Havok/cloth/cloth/classes/reflections/hclAntiPinchConstraintSetReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x141df3ef0
namespace ns_cleanupLoadedObjecthclAntiPinchConstraintSetPerParticle {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclAntiPinchConstraintSetPerParticle()
{
}
}   // namespace ns_cleanupLoadedObjecthclAntiPinchConstraintSetPerParticle

// @f4 0x141df3f40
namespace ns_cleanupLoadedObjecthclAntiPinchConstraintSet {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclAntiPinchConstraintSet(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclAntiPinchConstraintSet

// @f4 0x141df3f50
namespace ns_getVtablehclAntiPinchConstraintSet {
// vftables (src: RTTI): hclConstraintSet and hclAntiPinchConstraintSet.
extern const void* const hclConstraintSet_vftable[];
extern const void* const hclAntiPinchConstraintSet_vftable[];

// hkStringPtr finish-loading constructor (hkFinishLoadedObjectFlag).
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* string, int32_t finishing);

// A finish-loaded hclAntiPinchConstraintSet laid out on the stack.
struct ConstraintSet {
    const void* const* vftable;  // 00
    char pad08[8];
    char name[0x30];             // 10
};

// The vftable of hclAntiPinchConstraintSet, found by finish-constructing a temporary (Havok vtable registry helper).
const void* const* getVtablehclAntiPinchConstraintSet()
{
    ConstraintSet object;
    object.vftable = hclConstraintSet_vftable;
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(object.name, 0);
    return hclAntiPinchConstraintSet_vftable;
}
}   // namespace ns_getVtablehclAntiPinchConstraintSet

// @f4 0x141df3fc0
namespace ns_hclAntiPinchConstraintSet_ctor_hkFinishLoadedObjectFlag {
// The default constructor of hclAntiPinchConstraintSet: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (19).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString {
    NameString() { hkStringPtr_ctor_hkFinishLoadedObjectFlag(); }

    void hkStringPtr_ctor_hkFinishLoadedObjectFlag();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet() {}
    virtual ~hclConstraintSet();

    uint64_t           unk08;  // 08
    NameString   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclAntiPinchConstraintSet : public hclConstraintSet {
public:
    hclAntiPinchConstraintSet();
    virtual ~hclAntiPinchConstraintSet();
};

hclAntiPinchConstraintSet::hclAntiPinchConstraintSet()
{
    type = 19;
}
}   // namespace ns_hclAntiPinchConstraintSet_ctor_hkFinishLoadedObjectFlag

// @f4 0x141df4000
namespace ns_hclConstraintSet_ctor_hkFinishLoadedObjectFlag {
struct Member10
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10 k10;
	unsigned int u18;
};
extern void* hclConstraintSet_vftable[];
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* apThis);

Object* hclConstraintSet_ctor_hkFinishLoadedObjectFlag(Object* apThis)
{
	apThis->pVtable = hclConstraintSet_vftable;
	hkStringPtr_ctor_hkFinishLoadedObjectFlag(&apThis->k10);
	apThis->u18 = 0;
	return apThis;
}
}   // namespace ns_hclConstraintSet_ctor_hkFinishLoadedObjectFlag

// @f4 0x141df4030
namespace ns_hkArray_dtor_hclAntiPinchConstraintSetReflection {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void hkArray_dtor_hclAntiPinchConstraintSetReflection(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_dtor_hclAntiPinchConstraintSetReflection

// @f4 0x141df40b0
namespace ns_hclAntiPinchConstraintSet_operator_delete {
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
void hclAntiPinchConstraintSet_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclAntiPinchConstraintSet_operator_delete

// @f4 0x141df4100
namespace ns_hclConstraintSet_operator_delete {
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
void hclConstraintSet_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclConstraintSet_operator_delete

// @f4 0x141df4160
namespace ns_hclAntiPinchConstraintSet_scalar_deleting_dtor {
void hclAntiPinchConstraintSet_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclAntiPinchConstraintSet; REASONED destroys the object and conditionally releases its storage.
void* DeletehclAntiPinchConstraintSet(void* object, uint32_t flags) {
    hclAntiPinchConstraintSet_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 64 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hclAntiPinchConstraintSet_scalar_deleting_dtor

// @f4 0x141df41c0
namespace ns_hclConstraintSet_scalar_deleting_dtor {
void hclConstraintSet_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclConstraintSet; REASONED destroys the object and conditionally releases its storage.
void* DeletehclConstraintSet(void* object, uint32_t flags) {
    hclConstraintSet_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 32 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hclConstraintSet_scalar_deleting_dtor

// @f4 0x141df4220
namespace ns_hkArrayBase_hclAntiPinchConstraintSet_PerParticle_clearAndDeallocate {
// Havok memory allocator interface as the game links it (Havok 2014.1.0-r1).
// Only the members this array code needs; bufFree is the 4th dispatch slot.
class hkMemoryAllocator { // src: reasoned
public:
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int numBytes);
	virtual void blockFree(void* p, int numBytes);
	virtual void* bufAlloc(int& reqNumBytesInOut);
	virtual void bufFree(void* p, int numBytes);
};

// One entry of the anti-pinch per-particle constraint data (4 bytes).
struct hclAntiPinchConstraintSet_Particle { // src: PDB 1.10.155
	unsigned int particleIndex;
};

// hkArrayBase<T> storage block as laid out in the executable.
struct hkArrayBaseParticleArray { // src: PDB 1.10.155
	hclAntiPinchConstraintSet_Particle* m_data;      // +0x00
	int m_size;                                      // +0x08
	int m_capacityAndFlags;                          // +0x0C
};

// hkArrayBase<hclAntiPinchConstraintSet::PerParticle>::_clearAndDeallocate // src: PDB 1.10.155
void hkArrayBase_hclAntiPinchConstraintSet_PerParticle_clearAndDeallocate(hkArrayBaseParticleArray* array, hkMemoryAllocator* alloc)
{
	int capacityAndFlags = array->m_capacityAndFlags;
	array->m_size = 0;
	if (capacityAndFlags >= 0) {
		int numBytes = (capacityAndFlags & 0x3FFFFFFF) * 4;
		alloc->bufFree(array->m_data, numBytes);
		array->m_data = nullptr;
		array->m_capacityAndFlags = 0x80000000;
	} else {
		array->m_data = nullptr;
		array->m_capacityAndFlags = 0x80000000;
	}
}
}   // namespace ns_hkArrayBase_hclAntiPinchConstraintSet_PerParticle_clearAndDeallocate

// @f4 0x141df4290
namespace ns_hkArray_clearAndDeallocate_hclAntiPinchConstraintSetReflection {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_hclAntiPinchConstraintSetReflection(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 4);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_clearAndDeallocate_hclAntiPinchConstraintSetReflection

// @f4 0x142b0a9e0
namespace ns_init_hclAntiPinchConstraintSetClass {
extern unsigned char hclAntiPinchConstraintSetClass_Members[];
extern unsigned char hclConstraintSetClass[];
extern unsigned char hclAntiPinchConstraintSetClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclAntiPinchConstraintSetClass()
{
    hkClass_ctor(hclAntiPinchConstraintSetClass, "hclAntiPinchConstraintSet", hclConstraintSetClass, 64, 0, 0, 0, 0, hclAntiPinchConstraintSetClass_Members, 5, 0, 0, 0, 1);
}
}   // namespace ns_init_hclAntiPinchConstraintSetClass

// @f4 0x142b0aa50
namespace ns_init_hclAntiPinchConstraintSetPerParticleClass {
extern unsigned char hclAntiPinchConstraintSet_PerParticleClass_Members[];
extern unsigned char hclAntiPinchConstraintSetPerParticleClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclAntiPinchConstraintSetPerParticleClass()
{
    hkClass_ctor(hclAntiPinchConstraintSetPerParticleClass, "hclAntiPinchConstraintSetPerParticle", 0, 4, 0, 0, 0, 0, hclAntiPinchConstraintSet_PerParticleClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace ns_init_hclAntiPinchConstraintSetPerParticleClass

// @f4 0x142b0aac0
namespace ns_init_hclAntiPinchConstraintSetTypeInfo {
extern const char* hclAntiPinchConstraintSetTypeInfo;
extern const char* hclAntiPinchConstraintSetTypeInfo_m_scopedName;
extern void* hclAntiPinchConstraintSetTypeInfo_m_finishLoadedObjectFunction;
extern void* hclAntiPinchConstraintSetTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hclAntiPinchConstraintSetTypeInfo_m_vtable;
extern unsigned __int64 hclAntiPinchConstraintSetTypeInfo_m_size;
void* getVtablehclAntiPinchConstraintSet();
void finishLoadedObjecthclAntiPinchConstraintSet(void* apObject);
void cleanupLoadedObjecthclAntiPinchConstraintSet(void* apObject);

void init_hclAntiPinchConstraintSetTypeInfo()
{
	void* pType = getVtablehclAntiPinchConstraintSet();
	hclAntiPinchConstraintSetTypeInfo = "hclAntiPinchConstraintSet";
	hclAntiPinchConstraintSetTypeInfo_m_scopedName = "!hclAntiPinchConstraintSet";
	hclAntiPinchConstraintSetTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclAntiPinchConstraintSet;
	hclAntiPinchConstraintSetTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclAntiPinchConstraintSet;
	hclAntiPinchConstraintSetTypeInfo_m_vtable = pType;
	hclAntiPinchConstraintSetTypeInfo_m_size = 0x40;
}
}   // namespace ns_init_hclAntiPinchConstraintSetTypeInfo
