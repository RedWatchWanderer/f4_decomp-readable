// Functions of Havok/common/serialize/util/hkSerializeUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include <windows.h>

// @f4 0x141503040
namespace ns_hkBinaryTagfile_Header_ctor {
struct Member10
{
	char data[0x10];
};

struct Object
{
	char pad00[0x10];
	Member10 k10;
	unsigned __int64 u20;
	unsigned int u28;
	unsigned int u2c;
};
void hkStringPtr_ctor_void(void* apThis);

Object* hkBinaryTagfile_Header_ctor(Object* apThis)
{
	hkStringPtr_ctor_void(&apThis->k10);
	apThis->u2c = 0x80000000;
	apThis->u20 = 0;
	apThis->u28 = 0;
	return apThis;
}
}   // namespace ns_hkBinaryTagfile_Header_ctor

// @f4 0x141503070
namespace ns_hkXmlTagfile_Header_ctor {
extern "C" {
    void hkStringPtr_ctor_void(void* param);
}

struct TargetObject {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint64_t unk_0x10;
    uint64_t field_0x18;
    uint32_t field_0x20;
    uint32_t field_0x24;
};

void* hkXmlTagfile_Header_ctor(TargetObject* self) {
    hkStringPtr_ctor_void((uint8_t*)self + 8);
    self->field_0x18 = 0;
    self->field_0x20 = 0;
    self->field_0x24 = 0x80000000;
    return self;
}
}   // namespace ns_hkXmlTagfile_Header_ctor

// @f4 0x1415030a0
namespace ns_hkPackfileWriter_Options_ctor_hkPackfileWriter_Options {
// src: Havok copy-constructor shape (hkArray(const hkArray&) appends the source items through the container heap
// allocator). Copies a record's scalars and pointer, then its array. Record name unknown.

struct hkContainerHeapAllocator;
extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

struct Element;

// src: Havok (hkArray<T>: data, size, capacity | DONT_DEALLOCATE_FLAG)
struct ElementArray
{
    ElementArray(const ElementArray& a);

    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayBase_unsigned_short_append(ElementArray* array, hkContainerHeapAllocator* allocator, const Element* items, int count);   // _append

ElementArray::ElementArray(const ElementArray& a) : m_data(0), m_size(0), m_capacityAndFlags(0x80000000)
{
    hkArrayBase_unsigned_short_append(this, &hkContainerHeapAllocator_s_alloc, a.m_data, a.m_size);
}

struct HavokRecord
{
    HavokRecord(const HavokRecord& rhs);

    uint32_t first;        // 00
    uint32_t second;       // 04
    uint8_t flagA;         // 08
    uint8_t flagB;         // 09
    void* object;          // 10
    ElementArray items;    // 18
};

HavokRecord::HavokRecord(const HavokRecord& rhs)
    : first(rhs.first), second(rhs.second), flagA(rhs.flagA), flagB(rhs.flagB), object(rhs.object), items(rhs.items)
{
}
}   // namespace ns_hkPackfileWriter_Options_ctor_hkPackfileWriter_Options

// @f4 0x141503120
namespace ns_PeekStreamReader_ctor {
extern void* PeekStreamReader_vftable[]; // ??_7PeekStreamReader@?A0xf0ca5a43@@6B@

struct Reader;
void PeekStreamReader_expandPeekBuffer(Reader* reader, uint32_t size); // allocate the peek buffer

// src: RTTI (PeekStreamReader, anonymous namespace; Havok stream reader base)
struct Reader
{
    Reader* PeekStreamReader_ctor(void* stream); // constructor

    void**   vtable;   // 0x00
    uint32_t header;   // 0x08, Havok object header 0xffff0001
    uint8_t  unk0C[4];
    void*    stream;   // 0x10
    struct Buffer
    {
        void Init()
        {
            capacity = 0x80000000;
            data = NULL;
            size = 0;
        }
        void*    data;     // 0x18
        uint32_t size;     // 0x20
        uint32_t capacity; // 0x24
    } buffer;
    uint32_t position; // 0x28
};

Reader* Reader::PeekStreamReader_ctor(void* s)
{
    stream = s;
    header = 0xffff0001;
    vtable = PeekStreamReader_vftable;
    buffer.Init();
    position = 0;
    PeekStreamReader_expandPeekBuffer(this, 0x200);
    return this;
}
}   // namespace ns_PeekStreamReader_ctor

// @f4 0x141503170
namespace ns_hkSerializeDeprecated_XmlPackfileHeader_ctor {
extern void hkStringPtr_ctor_void(void* self) throw();

struct Obj {
    void* pad0;
    char m1[8];
    char m2[0x10];
    void* ptr;
    int a;
    int b;
};

Obj* hkSerializeDeprecated_XmlPackfileHeader_ctor(Obj* self)
{
    hkStringPtr_ctor_void(&self->m1);
    hkStringPtr_ctor_void(&self->m2);
    self->ptr = 0;
    self->a = 0;
    self->b = 0x80000000;
    return self;
}
}   // namespace ns_hkSerializeDeprecated_XmlPackfileHeader_ctor

// @f4 0x141503220
namespace ns_hkPackfileHeader_ctor {
struct Object;

struct Object
{
	unsigned int u0;
	unsigned int u4;
	char pad08[0x20];
	unsigned char u28;
	char pad29[0xf];
	unsigned int u38;
};

void hkString_memSet(Object*, unsigned int, unsigned int);

Object* hkPackfileHeader_ctor(Object* apThis, unsigned int auiArg1)
{
	hkString_memSet(apThis, (unsigned int)auiArg1 | 0xffffffff, 0x40);
	apThis->u0 = 0x57e0e057;
	apThis->u4 = 0x10c0c010;
	apThis->u28 = 0;
	apThis->u38 = 0;
	return apThis;
}
}   // namespace ns_hkPackfileHeader_ctor

// @f4 0x1415032a0
namespace ns_hkTypeInfoRegistry_ctor {
// Vtable of the type-info registry.  src: RTTI (class key)
extern "C" char hkTypeInfoRegistry_vftable[];

// Operations passed by value to the cached hash map constructor.  src: reasoned name
struct hkStringMapOperations {};

// Constructs the cached hash map at +0x10.  src: reasoned name
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(void* map, hkStringMapOperations ops);

// Type-info registry object constructed here.  src: PDB 1.10.155
struct hkTypeInfoRegistry {
    void** vtable;      // +0
    uint32_t memSizeAndRefCount; // +8
    char pad00c[4];
    char map10[0x18];   // +0x10
    uint32_t finishFlag;       // +0x28
    uint32_t informMemoryTracker; // +0x2c
};

// Constructs a type-info registry with the given finish and memory-tracker flags.  src: PDB 1.10.155
hkTypeInfoRegistry* hkTypeInfoRegistry_ctor(hkTypeInfoRegistry* self, int finishFlag, int informMemoryTracker)
{
    self->vtable = (void**)hkTypeInfoRegistry_vftable;
    self->memSizeAndRefCount = 0xffff0001;
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(self->map10, hkStringMapOperations());
    self->finishFlag = finishFlag;
    self->informMemoryTracker = informMemoryTracker;
    return self;
}
}   // namespace ns_hkTypeInfoRegistry_ctor

// @f4 0x141503330
namespace ns_hkArray_hkDataClassImpl_hkContainerTempAllocator_dtor {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerTempAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_hkDataClassImpl_hkContainerTempAllocator_dtor();
};

void BufferStub::hkArray_hkDataClassImpl_hkContainerTempAllocator_dtor()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerTempAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace ns_hkArray_hkDataClassImpl_hkContainerTempAllocator_dtor

// @f4 0x1415033a0
namespace ns_hkLocalBuffer_char_dtor_hkSerializeUtil {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void slowBlockFree(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// A block of Ts on the thread's Havok stack for the lifetime of the object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalBuffer {
public:
    hkLocalBuffer(int numElements, const char* what);
    ~hkLocalBuffer();

    T* m_p;
    int m_size;
};

template <>
hkLocalBuffer<char>::~hkLocalBuffer()
{
    hkDeallocateStackInline(m_p, m_size);
}
}   // namespace ns_hkLocalBuffer_char_dtor_hkSerializeUtil

// @f4 0x141503410
namespace ns_hkRefPtr_hkClassNameRegistry_dtor {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_hkClassNameRegistry_dtor

// @f4 0x141503470
namespace ns_hkRefPtr_hkResource_dtor {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_hkResource_dtor

// @f4 0x141503500
namespace ns_hkSerializeUtil_FormatDetails_dtor {
// Havok's memory allocator interface.
class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int a_numBytes);
	virtual void blockFree(void* a_ptr, int a_numBytes);
	virtual void* bufAlloc(int& a_reqNumBytesInOut);
	virtual void bufFree(void* a_ptr, int a_numBytes);
};

// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// hkContainerHeapAllocator: the heap that Havok's containers allocate from.
struct hkContainerHeapAllocator
{
	static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// Havok's dynamic array.
template <class T>
struct hkArray
{
	enum
	{
		CAPACITY_MASK = 0x3FFFFFFF,
		DONT_DEALLOCATE_FLAG = 0x80000000
	};

	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

	void clearAndDeallocate()
	{
		m_size = 0;
		if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
			hkContainerHeapAllocator::get().bufFree(m_data, getCapacity() * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
	}

	T* m_data;               // 00
	int m_size;              // 08
	int m_capacityAndFlags;  // 0C
};

struct ShortArrayOwner;
void hkStringPtr_dtor(void* a_member);

struct ShortArrayOwner
{
	void hkSerializeUtil_FormatDetails_dtor();

	uint64_t unk00;              // 00
	uint64_t m_member08;         // 08
	uint64_t unk10;              // 10
	hkArray<uint16_t> m_values;  // 18
};

void ShortArrayOwner::hkSerializeUtil_FormatDetails_dtor()
{
	m_values.clearAndDeallocate();
	hkStringPtr_dtor(&m_member08);
}
}   // namespace ns_hkSerializeUtil_FormatDetails_dtor

// @f4 0x141503570
namespace ns_hkBinaryTagfile_Header_dtor {
// The global allocator exposes a function table; its fifth slot frees a block.
struct AllocatorVtable {
    void* reserved0;
    void* reserved1;
    void* reserved2;
    void* reserved3;
    void (*Release)(void* allocator, void* block, uint32_t byteCount);
};

struct GlobalAllocator {
    AllocatorVtable* vtable;
};

extern GlobalAllocator hkContainerHeapAllocator_s_alloc;

void hkStringPtr_dtor(BSSpinLock* lock);

// A buffer record with an inline lock and a heap-allocated payload.
struct BufferRecord {
    void* unk00;
    void* unk08;
    BSSpinLock lock;
    void* unk18;
    void* block;
    uint32_t count;
    uint32_t capacity;
};

// hkBinaryTagfile_Header_dtor: releases the payload and resets the record before unlocking.
void hkBinaryTagfile_Header_dtor(BufferRecord* self)
{
    uint32_t storedCapacity = self->capacity;
    self->count = 0;

    if (static_cast<int32_t>(storedCapacity) >= 0) {
        hkContainerHeapAllocator_s_alloc.vtable->Release(&hkContainerHeapAllocator_s_alloc, self->block, (storedCapacity & 0x3fffffffu) * 2u);
    }

    self->block = nullptr;
    self->capacity = 0x80000000u;
    hkStringPtr_dtor(&self->lock);
}
}   // namespace ns_hkBinaryTagfile_Header_dtor

// @f4 0x1415035d0
namespace ns_hkXmlTagfile_Header_dtor {
struct WideBufferOwnerStorage
{
    void* vtable;
    void* baseState;
    void* context;
    void* data;
    unsigned int size;
    int capacityAndFlags;
};

struct WideBufferAllocator
{
    void** vtable;
};

extern WideBufferAllocator hkContainerHeapAllocator_s_alloc;
extern void hkStringPtr_dtor(void* base);

// src: reasoned name; frees owned wide-character storage before destroying the base state.
void DestroyWideBufferOwner(WideBufferOwnerStorage* owner)
{
    owner->size = 0;
    if (owner->capacityAndFlags >= 0) {
        unsigned int capacity = owner->capacityAndFlags & 0x3fffffff;
        typedef void (*FreeBlock)(WideBufferAllocator*, void*, unsigned int);
        ((FreeBlock)hkContainerHeapAllocator_s_alloc.vtable[4])(&hkContainerHeapAllocator_s_alloc, owner->data, capacity * 2);
    }
    owner->data = 0;
    owner->capacityAndFlags = static_cast<int>(0x80000000u);
    hkStringPtr_dtor(&owner->baseState);
}
}   // namespace ns_hkXmlTagfile_Header_dtor

// @f4 0x141503630
namespace ns_hkPackfileWriter_Options_dtor {
struct HavokAllocator;
typedef void (*ReleaseBlock)(HavokAllocator* allocator, void* block, int32_t bytes);

struct HavokAllocator
{
    const ReleaseBlock* vtable;
};

struct IndexArrayOwner
{
    void* vtable;
    uint32_t referenceState;
    void* indexSource;
    uint16_t* indices;
    int32_t count;
    int32_t capacityAndFlags;
};

extern HavokAllocator hkContainerHeapAllocator_s_alloc;

void hkPackfileWriter_Options_dtor(IndexArrayOwner* owner)
{
    const int32_t capacityAndFlags = owner->capacityAndFlags;
    owner->count = 0;
    if (capacityAndFlags >= 0)
    {
        HavokAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->vtable[4](allocator, owner->indices, (capacityAndFlags & 0x3fffffff) * sizeof(uint16_t));
    }
    owner->indices = 0;
    owner->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkPackfileWriter_Options_dtor

// @f4 0x1415036a0
namespace ns_hkTagfileWriter_Options_dtor {
class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

struct HalfBuffer {
    uint32_t field00;
    uint32_t unk04;
    void* data;
    uint32_t field10;
    int32_t count;
};

void hkTagfileWriter_Options_dtor(HalfBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->field10 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 2;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkTagfileWriter_Options_dtor

// @f4 0x141503710
namespace ns_PeekStreamReader_dtor {
extern "C" void* hkBaseObject_vftable;
extern "C" char hkContainerTempAllocator_s_alloc;

struct hkBaseObject {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
    uint32_t unk20;
    uint32_t unk24;
};

extern "C" void PeekStreamReader_dtor(hkBaseObject* self)
{
    uint32_t flags = self->unk24;
    self->unk20 = 0;
    if (static_cast<int32_t>(flags) >= 0) {
        void* p = self->unk18;
        void** vt = *reinterpret_cast<void***>(&hkContainerTempAllocator_s_alloc);
        typedef void (*Fn)(void*, void*, uint32_t);
        Fn fn = reinterpret_cast<Fn>(vt[4]);
        fn(&hkContainerTempAllocator_s_alloc, p, flags & 0x3FFFFFFF);
    }
    self->unk18 = nullptr;
    self->unk24 = 0x80000000;
    self->vtable = &hkBaseObject_vftable;
}
}   // namespace ns_PeekStreamReader_dtor

// @f4 0x141503770
namespace ns_hkSerializeDeprecated_XmlPackfileHeader_dtor {
extern "C" void* hkContainerHeapAllocator_s_alloc;
extern "C" void hkStringPtr_dtor(void* self);

struct Cls {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* ptr20;
    uint32_t unk28;
    uint32_t flags2c;
};

extern "C" void hkSerializeDeprecated_XmlPackfileHeader_dtor(Cls* self)
{
    uint32_t flags = self->flags2c;
    self->unk28 = 0;
    if (static_cast<int32_t>(flags) >= 0) {
        void* p = self->ptr20;
        void** vt = *reinterpret_cast<void***>(&hkContainerHeapAllocator_s_alloc);
        typedef void (*Fn)(void*, void*, uint32_t);
        Fn fn = reinterpret_cast<Fn>(vt[4]);
        fn(&hkContainerHeapAllocator_s_alloc, p, (flags & 0x3FFFFFFFU) * 2);
    }
    self->ptr20 = nullptr;
    self->flags2c = 0x80000000U;
    hkStringPtr_dtor(&self->unk10);
    hkStringPtr_dtor(&self->unk08);
}
}   // namespace ns_hkSerializeDeprecated_XmlPackfileHeader_dtor

// @f4 0x1415038b0
namespace ns_hkTypeInfoRegistry_dtor {
extern void* hkBaseObject_vftable[];
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(void* apThis);

void hkTypeInfoRegistry_dtor(void** apThis)
{
	hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(apThis + 2);
	*apThis = hkBaseObject_vftable;
}
}   // namespace ns_hkTypeInfoRegistry_dtor

// @f4 0x141503900
namespace ns_hkTagfileWriter_AddDataObjectListener_operator_delete {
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
void hkTagfileWriter_AddDataObjectListener_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkTagfileWriter_AddDataObjectListener_operator_delete

// @f4 0x141503950
namespace ns_PeekStreamReader_operator_delete {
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
void PeekStreamReader_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_PeekStreamReader_operator_delete

// @f4 0x1415039a0
namespace ns_hkBinaryTagfileWriter_operator_delete {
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
void hkBinaryTagfileWriter_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkBinaryTagfileWriter_operator_delete

// @f4 0x1415039f0
namespace ns_hkTagfileReader_operator_delete {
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
void hkTagfileReader_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkTagfileReader_operator_delete

// @f4 0x141503a40
namespace ns_hkTagfileWriter_operator_delete {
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
void hkTagfileWriter_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkTagfileWriter_operator_delete

// @f4 0x141503a90
namespace ns_hkTypeInfoRegistry_operator_delete {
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
void hkTypeInfoRegistry_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkTypeInfoRegistry_operator_delete

// @f4 0x141503ae0
namespace ns_hkXmlTagfileReader_operator_delete {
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
void hkXmlTagfileReader_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkXmlTagfileReader_operator_delete

// @f4 0x141503b30
namespace ns_hkXmlTagfileWriter_operator_delete {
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
void hkXmlTagfileWriter_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkXmlTagfileWriter_operator_delete

// @f4 0x141503c90
namespace ns_hkTagfileWriter_AddDataObjectListener_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkTagfileWriter_AddDataObjectListener_scalar_deleting_dtor

// @f4 0x141503cf0
namespace ns_ForwardingPackfileListerer_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;   // memory router TLS slot

class hkMemoryAllocator
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void BlockFree(void* memory, int bytes);   // 0x10
};

struct hkMemoryRouter
{
    char pad00[0x58];
    hkMemoryAllocator* heap;   // 0x58
};

// src: RTTI (vtable ??_7hkBaseObject@@6B@)
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    static void operator delete(void* memory, size_t bytes)
    {
        hkReferencedObject* object = static_cast<hkReferencedObject*>(memory);
        int size = object->memSizeAndFlags == 0xffff ? (int)bytes : object->memSizeAndFlags;
        static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter))->heap->BlockFree(memory, size);
    }

    uint16_t referenceCount;    // 0x08
    uint16_t memSizeAndFlags;   // 0x0A
};

// src: RTTI (`anonymous namespace'::ForwardingPackfileListerer, virtual slot 0: deleting destructor)
class ForwardingPackfileListener : public hkReferencedObject
{
public:
    void* ForwardingPackfileListerer_scalar_deleting_dtor(uint32_t flags);

    char pad10[0x28 - 0x10];
};

// Destroys the listener and returns its memory to the Havok heap when bit 0 of the flags is set.
void* ForwardingPackfileListener::ForwardingPackfileListerer_scalar_deleting_dtor(uint32_t flags)
{
    this->ForwardingPackfileListener::~ForwardingPackfileListener();
    if (flags & 1)
        operator delete(this, sizeof(ForwardingPackfileListener));
    return this;
}
}   // namespace ns_ForwardingPackfileListerer_scalar_deleting_dtor

// @f4 0x141503d50
namespace ns_PeekStreamReader_scalar_deleting_dtor {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator hkContainerTempAllocator_s_alloc;
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)hkContainerTempAllocator_s_alloc.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
extern unsigned hkMemoryRouter_s_memoryRouter;extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned);
struct Callback{virtual void v0();virtual void v1();virtual void Notify(void*,unsigned);};struct ThreadData{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;Callback* callback;};extern void* hkBaseObject_vftable[];struct Owner{void* vtable;unsigned short field08,size;unsigned field0c;void* field10;ArrayStorage array;void* field28;Owner* PeekStreamReader_scalar_deleting_dtor(unsigned);};Owner* Owner::PeekStreamReader_scalar_deleting_dtor(unsigned flags){array.release(1);vtable=hkBaseObject_vftable;if(flags&1){unsigned bytes=size==0xffff?0x30:size;ThreadData* thread=(ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);thread->callback->Notify(this,bytes);}return this;}
}   // namespace ns_PeekStreamReader_scalar_deleting_dtor

// @f4 0x141503df0
namespace ns_hkBinaryTagfileWriter_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkBinaryTagfileWriter_scalar_deleting_dtor

// @f4 0x141503e50
namespace ns_hkTagfileReader_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkTagfileReader_scalar_deleting_dtor

// @f4 0x141503eb0
namespace ns_hkTagfileWriter_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkTagfileWriter_scalar_deleting_dtor

// @f4 0x141503f10
namespace ns_hkTypeInfoRegistry_scalar_deleting_dtor {
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(void* self);

extern char hkBaseObject_vftable;
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct Allocator
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

struct TlsBlock
{
    char pad00[0x58];
    Allocator* allocator;
};

struct Object
{
    void* vtable;
    uint16_t unk08;
    uint16_t memSize;
};

Object* hkTypeInfoRegistry_scalar_deleting_dtor(Object* self, int flags)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor((char*)self + 0x10);
    self->vtable = &hkBaseObject_vftable;

    if (flags & 1)
    {
        uint32_t size = 0x30;
        if (self->memSize != 0xffff)
            size = self->memSize;

        TlsBlock* tls = (TlsBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        tls->allocator->unk10(self, size);
    }

    return self;
}
}   // namespace ns_hkTypeInfoRegistry_scalar_deleting_dtor

// @f4 0x141503f80
namespace ns_hkXmlTagfileReader_scalar_deleting_dtor {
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

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    uint16_t m_pad08;
    uint16_t m_memSizeAndFlags;
    uint32_t m_referenceCount;

    static void operator delete(void* p) {
        hkReferencedObject* obj = static_cast<hkReferencedObject*>(p);
        uint16_t memSize = obj->m_memSizeAndFlags;
        int size = sizeof(hkReferencedObject);
        if (memSize != 0xffff) {
            size = memSize;
        }
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->m_heap->blockFree(obj, size);
    }
};

// src: PC_PDB_2019 0x141503f80
void* hkXmlTagfileReader_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags) {
    self->hkBaseObject::~hkBaseObject();
    if (flags & 1) {
        hkReferencedObject::operator delete(self);
    }
    return self;
}
}   // namespace ns_hkXmlTagfileReader_scalar_deleting_dtor

// @f4 0x141503fe0
namespace ns_hkXmlTagfileWriter_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkXmlTagfileWriter_scalar_deleting_dtor
