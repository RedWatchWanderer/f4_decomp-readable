// Functions of Havok/cloth/cloth/classes/reflections/hclVolumeConstraintReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141e04ae0
namespace ns_cleanupLoadedObjecthclVolumeConstraintFrameData {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclVolumeConstraintFrameData()
{
}
}   // namespace ns_cleanupLoadedObjecthclVolumeConstraintFrameData

// @f4 0x141e04af0
namespace ns_cleanupLoadedObjecthclVolumeConstraintApplyData {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclVolumeConstraintApplyData()
{
}
}   // namespace ns_cleanupLoadedObjecthclVolumeConstraintApplyData

// @f4 0x141e04b40
namespace ns_cleanupLoadedObjecthclVolumeConstraint {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclVolumeConstraint(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclVolumeConstraint

// @f4 0x141e04b50
namespace ns_getVtablehclVolumeConstraint {
// vftables (src: RTTI): hclConstraintSet and hclAntiPinchConstraintSet.
extern const void* const hclConstraintSet_vftable[];
extern const void* const hclVolumeConstraint_vftable[];

// hkStringPtr finish-loading constructor (hkFinishLoadedObjectFlag).
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* string, int32_t finishing);

// A finish-loaded hclAntiPinchConstraintSet laid out on the stack.
struct ConstraintSet {
    const void* const* vftable;  // 00
    char pad08[8];
    char name[0x30];             // 10
};

// The vftable of hclAntiPinchConstraintSet, found by finish-constructing a temporary (Havok vtable registry helper).
const void* const* getVtablehclVolumeConstraint()
{
    ConstraintSet object;
    object.vftable = hclConstraintSet_vftable;
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(object.name, 0);
    return hclVolumeConstraint_vftable;
}
}   // namespace ns_getVtablehclVolumeConstraint

// @f4 0x141e04be0
namespace ns_hclVolumeConstraint_ctor_hkFinishLoadedObjectFlag {
// The default constructor of hclVolumeConstraint: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (6).  src: RTTI (the vtables it stores); Havok SDK class names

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
class hclVolumeConstraint : public hclConstraintSet {
public:
    hclVolumeConstraint();
    virtual ~hclVolumeConstraint();
};

hclVolumeConstraint::hclVolumeConstraint()
{
    type = 6;
}
}   // namespace ns_hclVolumeConstraint_ctor_hkFinishLoadedObjectFlag

// @f4 0x141e04c20
namespace ns_hkArray_hclVolumeConstraint_ApplyData_hkContainerHeapAllocator_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hclVolumeConstraint_ApplyData_hkContainerHeapAllocator_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hclVolumeConstraint_ApplyData_hkContainerHeapAllocator_dtor

// @f4 0x141e04c80
namespace ns_hkArray_hclVolumeConstraint_FrameData_hkContainerHeapAllocator_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hclVolumeConstraint_FrameData_hkContainerHeapAllocator_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hclVolumeConstraint_FrameData_hkContainerHeapAllocator_dtor

// @f4 0x141e04d00
namespace ns_hclVolumeConstraint_dtor {
// Reference: saved FNV hkxattributeholder.cpp two-array cleanup; own task0949 allocator helper; target strides32/32 independently verified and global allocator.
struct Allocator {virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual void ReturnMemory(void*,unsigned);};extern Allocator hkContainerHeapAllocator_s_alloc;
template<class T>struct Array {T* data;int count;unsigned capacity;void Clear(Allocator* allocator){count=0;if((capacity&0x80000000)==0)allocator->ReturnMemory(data,(capacity&0x3fffffff)*sizeof(T));data=0;capacity=0x80000000;}};
struct Entry {unsigned __int64 field0,field8,field10,field18;};
struct Object {void* field0;void* field8;void* field10;void* field18;Array<Entry> first;Array<Entry> second;void hclConstraintSet_dtor();void hclVolumeConstraint_dtor();};
void Object::hclVolumeConstraint_dtor(){second.Clear(&hkContainerHeapAllocator_s_alloc);first.Clear(&hkContainerHeapAllocator_s_alloc);hclConstraintSet_dtor();}
}   // namespace ns_hclVolumeConstraint_dtor

// @f4 0x141e04da0
namespace ns_hclVolumeConstraint_operator_delete {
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
void hclVolumeConstraint_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclVolumeConstraint_operator_delete

// @f4 0x141e04df0
namespace ns_hclVolumeConstraint_scalar_deleting_dtor {
void hclVolumeConstraint_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclVolumeConstraint; REASONED destroys the object and conditionally releases its storage.
void* DeletehclVolumeConstraint(void* object, uint32_t flags) {
    hclVolumeConstraint_dtor(object);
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
}   // namespace ns_hclVolumeConstraint_scalar_deleting_dtor

// @f4 0x141e04e50
namespace ns_hkArrayBase_hclVolumeConstraint_ApplyData_clearAndDeallocate {
struct Element { const char* name; int type; const char* valueClass; int flags; };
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
    void hkArrayBase_hclVolumeConstraint_ApplyData_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hclVolumeConstraint_ApplyData_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hclVolumeConstraint_ApplyData_clearAndDeallocate

// @f4 0x141e04eb0
namespace ns_hkArrayBase_hclVolumeConstraint_FrameData_clearAndDeallocate {
struct Element { const char* name; int type; const char* valueClass; int flags; };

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
    void hkArrayBase_hclVolumeConstraint_FrameData_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_hclVolumeConstraint_FrameData_clearAndDeallocate(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hclVolumeConstraint_FrameData_clearAndDeallocate

// @f4 0x141e04f30
namespace ns_hkArray_clearAndDeallocate_hclVolumeConstraintReflection {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_hclVolumeConstraintReflection(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_clearAndDeallocate_hclVolumeConstraintReflection

// @f4 0x141e04f90
namespace ns_hkArray_clearAndDeallocate_hclVolumeConstraintReflection_2 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_hclVolumeConstraintReflection_2(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_clearAndDeallocate_hclVolumeConstraintReflection_2

// @f4 0x142b0feb0
namespace ns_init_hclVolumeConstraintApplyDataClass {
extern unsigned char hclVolumeConstraint_ApplyDataClass_Members[];
extern unsigned char hclVolumeConstraintApplyDataClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclVolumeConstraintApplyDataClass()
{
    hkClass_ctor(hclVolumeConstraintApplyDataClass, "hclVolumeConstraintApplyData", 0, 32, 0, 0, 0, 0, hclVolumeConstraint_ApplyDataClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hclVolumeConstraintApplyDataClass

// @f4 0x142b0ff10
namespace ns_init_hclVolumeConstraintClass {
extern unsigned char hclVolumeConstraintClass_Members[];
extern unsigned char hclConstraintSetClass[];
extern unsigned char hclVolumeConstraintClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclVolumeConstraintClass()
{
    hkClass_ctor(hclVolumeConstraintClass, "hclVolumeConstraint", hclConstraintSetClass, 64, 0, 0, 0, 0, hclVolumeConstraintClass_Members, 2, 0, 0, 0, 2);
}
}   // namespace ns_init_hclVolumeConstraintClass

// @f4 0x142b0ff80
namespace ns_init_hclVolumeConstraintFrameDataClass {
extern unsigned char hclVolumeConstraint_FrameDataClass_Members[];
extern unsigned char hclVolumeConstraintFrameDataClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclVolumeConstraintFrameDataClass()
{
    hkClass_ctor(hclVolumeConstraintFrameDataClass, "hclVolumeConstraintFrameData", 0, 32, 0, 0, 0, 0, hclVolumeConstraint_FrameDataClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hclVolumeConstraintFrameDataClass

// @f4 0x142b0ffe0
namespace ns_init_hclVolumeConstraintTypeInfo {
extern const char* hclVolumeConstraintTypeInfo;
extern const char* hclVolumeConstraintTypeInfo_m_scopedName;
extern void* hclVolumeConstraintTypeInfo_m_finishLoadedObjectFunction;
extern void* hclVolumeConstraintTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hclVolumeConstraintTypeInfo_m_vtable;
extern unsigned __int64 hclVolumeConstraintTypeInfo_m_size;
void* getVtablehclVolumeConstraint();
void finishLoadedObjecthclVolumeConstraint(void* apObject);
void cleanupLoadedObjecthclVolumeConstraint(void* apObject);

void init_hclVolumeConstraintTypeInfo()
{
	void* pType = getVtablehclVolumeConstraint();
	hclVolumeConstraintTypeInfo = "hclVolumeConstraint";
	hclVolumeConstraintTypeInfo_m_scopedName = "!hclVolumeConstraint";
	hclVolumeConstraintTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclVolumeConstraint;
	hclVolumeConstraintTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclVolumeConstraint;
	hclVolumeConstraintTypeInfo_m_vtable = pType;
	hclVolumeConstraintTypeInfo_m_size = 0x40;
}
}   // namespace ns_init_hclVolumeConstraintTypeInfo
