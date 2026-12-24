// Functions of Havok/cloth/cloth/classes/reflections/hclCompressibleLinkConstraintSetMxReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <limits.h>
#include <xmmintrin.h>

// @f4 0x141dfa780
namespace ns_cleanupLoadedObjecthclCompressibleLinkConstraintSetMxBatch {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclCompressibleLinkConstraintSetMxBatch()
{
}
}   // namespace ns_cleanupLoadedObjecthclCompressibleLinkConstraintSetMxBatch

// @f4 0x141dfa790
namespace ns_cleanupLoadedObjecthclCompressibleLinkConstraintSetMxSingle {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclCompressibleLinkConstraintSetMxSingle()
{
}
}   // namespace ns_cleanupLoadedObjecthclCompressibleLinkConstraintSetMxSingle

// @f4 0x141dfa7e0
namespace ns_cleanupLoadedObjecthclCompressibleLinkConstraintSetMx {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclCompressibleLinkConstraintSetMx(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclCompressibleLinkConstraintSetMx

// @f4 0x141dfa7f0
namespace ns_getVtablehclCompressibleLinkConstraintSetMx {
// vftables (src: RTTI): hclConstraintSet and hclAntiPinchConstraintSet.
extern const void* const hclConstraintSet_vftable[];
extern const void* const hclCompressibleLinkConstraintSetMx_vftable[];

// hkStringPtr finish-loading constructor (hkFinishLoadedObjectFlag).
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* string, int32_t finishing);

// A finish-loaded hclAntiPinchConstraintSet laid out on the stack.
struct ConstraintSet {
    const void* const* vftable;  // 00
    char pad08[8];
    char name[0x30];             // 10
};

// The vftable of hclAntiPinchConstraintSet, found by finish-constructing a temporary (Havok vtable registry helper).
const void* const* getVtablehclCompressibleLinkConstraintSetMx()
{
    ConstraintSet object;
    object.vftable = hclConstraintSet_vftable;
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(object.name, 0);
    return hclCompressibleLinkConstraintSetMx_vftable;
}
}   // namespace ns_getVtablehclCompressibleLinkConstraintSetMx

// @f4 0x141dfa880
namespace ns_hclCompressibleLinkConstraintSetMx_ctor_hkFinishLoadedObjectFlag {
// The default constructor of hclCompressibleLinkConstraintSetMx: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (21).  src: RTTI (the vtables it stores); Havok SDK class names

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
class hclCompressibleLinkConstraintSetMx : public hclConstraintSet {
public:
    hclCompressibleLinkConstraintSetMx();
    virtual ~hclCompressibleLinkConstraintSetMx();
};

hclCompressibleLinkConstraintSetMx::hclCompressibleLinkConstraintSetMx()
{
    type = 21;
}
}   // namespace ns_hclCompressibleLinkConstraintSetMx_ctor_hkFinishLoadedObjectFlag

// @f4 0x141dfa8c0
namespace ns_hkArray_dtor_hclCompressibleLinkConstraintSetMx_Batch {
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

void hkArray_dtor_hclCompressibleLinkConstraintSetMx_Batch(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 320);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_dtor_hclCompressibleLinkConstraintSetMx_Batch

// @f4 0x141dfa920
namespace ns_hkArray_dtor_hclCompressibleLinkConstraintSetMx_Single {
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

void hkArray_dtor_hclCompressibleLinkConstraintSetMx_Single(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 20);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_dtor_hclCompressibleLinkConstraintSetMx_Single

// @f4 0x141dfa9a0
namespace ns_hclCompressibleLinkConstraintSetMx_dtor {
// Allocator interface; only the buffer free (slot 4) is used here.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator shared by Havok arrays.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// Array whose capacity word keeps flag bits at the top; bit 31 means the storage is not owned.
template <class T>
struct hkArray
{
    T* data;
    int size;
    int capacityAndFlags;

    static hkMemoryAllocator* Allocator() { return &hkContainerHeapAllocator_s_alloc; }

    void ClearAndDeallocate()
    {
        size = 0;
        if (capacityAndFlags >= 0)
            Allocator()->bufFree(data, (capacityAndFlags & 0x3fffffff) * sizeof(T));
        data = 0;
        capacityAndFlags = 0x80000000;
    }
};

// 20-byte element.
struct SmallRecord
{
    uint8_t bytes[20];
};

// 320-byte element.
struct LargeRecord
{
    uint8_t bytes[320];
};

// Object holding two Havok arrays after its base part.
struct RecordHolder
{
    uint8_t base[0x20];
    hkArray<LargeRecord> largeRecords;  // 0x20
    hkArray<SmallRecord> smallRecords;  // 0x30

    void hclCompressibleLinkConstraintSetMx_dtor();
};

void hclConstraintSet_dtor(RecordHolder* holder);

// Destructor body: frees both arrays in reverse order, then destroys the base part.
void RecordHolder::hclCompressibleLinkConstraintSetMx_dtor()
{
    smallRecords.ClearAndDeallocate();
    largeRecords.ClearAndDeallocate();
    hclConstraintSet_dtor(this);
}
}   // namespace ns_hclCompressibleLinkConstraintSetMx_dtor

// @f4 0x141dfaa40
namespace ns_hclCompressibleLinkConstraintSetMx_operator_delete {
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
void hclCompressibleLinkConstraintSetMx_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclCompressibleLinkConstraintSetMx_operator_delete

// @f4 0x141dfaa90
namespace ns_hclCompressibleLinkConstraintSetMx_scalar_deleting_dtor {
void hclCompressibleLinkConstraintSetMx_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclCompressibleLinkConstraintSetMx; REASONED destroys the object and conditionally releases its storage.
void* DeletehclCompressibleLinkConstraintSetMx(void* object, uint32_t flags) {
    hclCompressibleLinkConstraintSetMx_dtor(object);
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
}   // namespace ns_hclCompressibleLinkConstraintSetMx_scalar_deleting_dtor

// @f4 0x141dfaaf0
namespace ns_hkArrayBase_hclCompressibleLinkConstraintSetMx_Batch_clearAndDeallocate {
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
class hclCompressibleLinkConstraintSetMx {
public:
    // class key unknown (no RTTI)
    struct Batch {
        uint8_t data[0x140];  // src: reasoned (the size the code uses)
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
void hkArrayBase<hclCompressibleLinkConstraintSetMx::Batch>::_clearAndDeallocate(hkMemoryAllocator& allocator)
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hclCompressibleLinkConstraintSetMx::Batch)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hclCompressibleLinkConstraintSetMx_Batch_clearAndDeallocate

// @f4 0x141dfab40
namespace ns_hkArrayBase_hclCompressibleLinkConstraintSetMx_Single_clearAndDeallocate {
struct BlockAllocator;

struct AllocationDispatch
{
    void* destroy;
    void* allocate;
    void* resize;
    void* allocateBuffer;
    void (*freeBlock)(BlockAllocator*, void*, int32_t);
};

struct BlockAllocator
{
    const AllocationDispatch* dispatch;
};

struct RecordArray
{
    void* data;
    int32_t count;
    int32_t capacityAndFlags;

    void hkArrayBase_hclCompressibleLinkConstraintSetMx_Single_clearAndDeallocate(BlockAllocator* allocator);
};

void RecordArray::hkArrayBase_hclCompressibleLinkConstraintSetMx_Single_clearAndDeallocate(BlockAllocator* allocator)
{
    count = 0;
    const int32_t storage = capacityAndFlags;
    if (storage >= 0)
    {
        allocator->dispatch->freeBlock(allocator, data, (storage & 0x3fffffff) * 20u);
    }
    data = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArrayBase_hclCompressibleLinkConstraintSetMx_Single_clearAndDeallocate

// @f4 0x141dfabb0
namespace ns_hkArray_clearAndDeallocate_hclCompressibleLinkConstraintSetMx_Batch {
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

void hkArray_clearAndDeallocate_hclCompressibleLinkConstraintSetMx_Batch(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 320);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hclCompressibleLinkConstraintSetMx_Batch

// @f4 0x141dfac10
namespace ns_hkArray_clearAndDeallocate_hclCompressibleLinkConstraintSetMx_Single {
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

void hkArray_clearAndDeallocate_hclCompressibleLinkConstraintSetMx_Single(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 20);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hclCompressibleLinkConstraintSetMx_Single

// @f4 0x142b0c160
namespace ns_init_hclCompressibleLinkConstraintSetMxBatchClass {
extern unsigned char hclCompressibleLinkConstraintSetMx_BatchClass_Members[];
extern unsigned char hclCompressibleLinkConstraintSetMxBatchClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclCompressibleLinkConstraintSetMxBatchClass()
{
    hkClass_ctor(hclCompressibleLinkConstraintSetMxBatchClass, "hclCompressibleLinkConstraintSetMxBatch", 0, 320, 0, 0, 0, 0, hclCompressibleLinkConstraintSetMx_BatchClass_Members, 6, 0, 0, 0, 0);
}
}   // namespace ns_init_hclCompressibleLinkConstraintSetMxBatchClass

// @f4 0x142b0c1c0
namespace ns_init_hclCompressibleLinkConstraintSetMxClass {
extern unsigned char hclCompressibleLinkConstraintSetMxClass_Members[];
extern unsigned char hclConstraintSetClass[];
extern unsigned char hclCompressibleLinkConstraintSetMxClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclCompressibleLinkConstraintSetMxClass()
{
    hkClass_ctor(hclCompressibleLinkConstraintSetMxClass, "hclCompressibleLinkConstraintSetMx", hclConstraintSetClass, 64, 0, 0, 0, 0, hclCompressibleLinkConstraintSetMxClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hclCompressibleLinkConstraintSetMxClass

// @f4 0x142b0c230
namespace ns_init_hclCompressibleLinkConstraintSetMxSingleClass {
extern unsigned char hclCompressibleLinkConstraintSetMx_SingleClass_Members[];
extern unsigned char hclCompressibleLinkConstraintSetMxSingleClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclCompressibleLinkConstraintSetMxSingleClass()
{
    hkClass_ctor(hclCompressibleLinkConstraintSetMxSingleClass, "hclCompressibleLinkConstraintSetMxSingle", 0, 20, 0, 0, 0, 0, hclCompressibleLinkConstraintSetMx_SingleClass_Members, 6, 0, 0, 0, 0);
}
}   // namespace ns_init_hclCompressibleLinkConstraintSetMxSingleClass

// @f4 0x142b0c290
namespace ns_init_hclCompressibleLinkConstraintSetMxTypeInfo {
extern const char* hclCompressibleLinkConstraintSetMxTypeInfo;
extern const char* hclCompressibleLinkConstraintSetMxTypeInfo_m_scopedName;
extern void* hclCompressibleLinkConstraintSetMxTypeInfo_m_finishLoadedObjectFunction;
extern void* hclCompressibleLinkConstraintSetMxTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hclCompressibleLinkConstraintSetMxTypeInfo_m_vtable;
extern unsigned __int64 hclCompressibleLinkConstraintSetMxTypeInfo_m_size;
void* getVtablehclCompressibleLinkConstraintSetMx();
void finishLoadedObjecthclCompressibleLinkConstraintSetMx(void* apObject);
void cleanupLoadedObjecthclCompressibleLinkConstraintSetMx(void* apObject);

void init_hclCompressibleLinkConstraintSetMxTypeInfo()
{
	void* pType = getVtablehclCompressibleLinkConstraintSetMx();
	hclCompressibleLinkConstraintSetMxTypeInfo = "hclCompressibleLinkConstraintSetMx";
	hclCompressibleLinkConstraintSetMxTypeInfo_m_scopedName = "!hclCompressibleLinkConstraintSetMx";
	hclCompressibleLinkConstraintSetMxTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclCompressibleLinkConstraintSetMx;
	hclCompressibleLinkConstraintSetMxTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclCompressibleLinkConstraintSetMx;
	hclCompressibleLinkConstraintSetMxTypeInfo_m_vtable = pType;
	hclCompressibleLinkConstraintSetMxTypeInfo_m_size = 0x40;
}
}   // namespace ns_init_hclCompressibleLinkConstraintSetMxTypeInfo
