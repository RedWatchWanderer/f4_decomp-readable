// Functions of Havok/common/serialize/data/dict/hkDataObjectDict in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1417cd830
namespace ns_StructArrayImplementation_ctor {
class hkDataWorldDict;

struct hkTypeManager
{
    struct Type;
};

struct MemberInfo_1417cd830
{
    char pad[0x20];
};

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() throw() {}

    uint16_t m_referenceCount;          // 0x08
    uint16_t m_memSizeAndFlags;         // 0x0A
    int m_pad;                          // 0x0C
};

class hkDataArrayImpl : public hkDataRefCounted
{
public:
    hkDataArrayImpl() throw()
    {
        m_pad = 0;
        m_referenceCount = 0;
        m_memSizeAndFlags = 0xFFFF;
    }
};

template <class T>
struct hkArrayBase
{
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArrayBase() throw() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    T* m_data;                          // 0x00
    int m_size;                         // 0x08
    int m_capacityAndFlags;             // 0x0C
};

class hkDataClassImpl
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual int getNumMembers() const;     // 0x48
    int pad08;
    mutable int m_referenceCount;          // 0x0C
};

class hkDataClassDict : public hkDataClassImpl
{
public:
    struct MemberInfo : MemberInfo_1417cd830 {};

    const MemberInfo& getMemberInfo(int index) const
    {
        int local = index - getNumMembers();
        const hkDataClassDict* c = this;
        do
        {
            local += c->m_memberInfo.m_size;
            if (local >= 0)
                return c->m_memberInfo.m_data[local];
            c = c->m_parent;
        } while (c);
        return m_memberInfo.m_data[-1];
    }

    char pad010[0x28 - 0x10];
    hkDataClassDict* m_parent;                     // 0x28
    char pad030[0x40 - 0x30];
    hkArrayBase<MemberInfo> m_memberInfo;          // 0x40
};

template <class T>
class hkRefPtr
{
public:
    hkRefPtr(T* p)
    {
        if (p)
            ++p->m_referenceCount;
        m_pntr = p;
    }
    T* m_pntr;
};

class StructArrayImplementation : public hkDataArrayImpl
{
public:
    StructArrayImplementation(hkDataWorldDict* world, hkTypeManager::Type* type, const hkDataClassDict* klass, int size);
    virtual ~StructArrayImplementation() throw();
    int _addMember(const hkDataClassDict::MemberInfo& info, int size);

    hkArrayBase<char[0x20]> m_memberData;       // 0x10
    hkRefPtr<const hkDataClassDict> m_class;    // 0x20
    hkTypeManager::Type* m_type;                // 0x28
    int m_size;                                 // 0x30
    hkDataWorldDict* m_world;                   // 0x38
};

class hkDataWorldDict
{
public:
    class ObjectTracker
    {
    public:
        void trackStructArray(hkDataArrayImpl* array);
    };

    char pad00[0x10];
    ObjectTracker* m_tracker;           // 0x10
};

// src: PC_PDB_2019 0x1417cd830
StructArrayImplementation::StructArrayImplementation(hkDataWorldDict* world, hkTypeManager::Type* type, const hkDataClassDict* klass, int size)
    : m_class(klass), m_type(type), m_size(size), m_world(world)
{
    for (int i = 0; i < m_class.m_pntr->getNumMembers(); i++)
        _addMember(m_class.m_pntr->getMemberInfo(i), m_size);
    m_world->m_tracker->trackStructArray(this);
}
}   // namespace ns_StructArrayImplementation_ctor

// @f4 0x1417cdbf0
namespace ns_BasicArrayImplementation_float_dtor {
class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int a_numBytes);
	virtual void blockFree(void* a_ptr, int a_numBytes);
	virtual void* bufAlloc(int& a_reqNumBytesInOut);
	virtual void bufFree(void* a_ptr, int a_numBytes);  // 20
};

template <class T>
struct hkArrayBase
{
	enum
	{
		CAPACITY_MASK = 0x3FFFFFFF,
		DONT_DEALLOCATE_FLAG = (int)0x80000000
	};

	void _clearAndDeallocate(hkMemoryAllocator& a_alloc)
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
			a_alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
		m_data = 0;
		m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
	}

	T*      m_data;              // 00
	int32_t m_size;              // 08
	int32_t m_capacityAndFlags;  // 0C
};

struct hkDataWorldNative
{
	uint8_t            unk00[0x18];
	hkMemoryAllocator* m_allocator;  // 18
};

class hkDataRefCounted  // src: RTTI
{
public:
	virtual ~hkDataRefCounted() {}

	uint32_t m_count;  // 08
	uint32_t pad0C;    // 0C
};

class hkDataArrayImpl : public hkDataRefCounted  // src: RTTI
{
};

template <class T>
class BasicArrayImplementation : public hkDataArrayImpl  // src: RTTI
{
public:
	virtual ~BasicArrayImplementation();

	hkArrayBase<T>     m_data;   // 10
	hkDataWorldNative* m_world;  // 20
};

// src: RTTI (BasicArrayImplementation<float>) - destructor
template <>
BasicArrayImplementation<float>::~BasicArrayImplementation()
{
	m_data._clearAndDeallocate(*m_world->m_allocator);
}
}   // namespace ns_BasicArrayImplementation_float_dtor

// @f4 0x1417cdc50
namespace ns_BasicArrayImplementation_char_dtor {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkDataWorld {
    uint8_t unk_00[0x18];
    hkMemoryAllocator* allocator;
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    void clearAndDeallocate(hkMemoryAllocator& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

class hkDataRefCounted {
public:
    virtual ~hkDataRefCounted() {}
    uint8_t unk_08[0x08];
};

// src: RTTI
template <typename T>
class BasicArrayImplementation : public hkDataRefCounted {
public:
    virtual ~BasicArrayImplementation();

    hkArrayBase<T> m_array;
    hkDataWorld* m_world;
};

template <>
BasicArrayImplementation<char*>::~BasicArrayImplementation() {
    m_array.clearAndDeallocate(*m_world->allocator);
}
}   // namespace ns_BasicArrayImplementation_char_dtor

// @f4 0x1417ce150
namespace ns_hkLocalArray_hkDataClassDict_dtor {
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

// src: RTTI (class key)
class hkDataClassDict;

// Havok's heap allocator for containers.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator ~hkArray frees through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};

// Frees the stack block (and the heap block, if the array grew past it).  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hkDataClassDict*>::~hkLocalArray()
{
    if (m_localMemory == m_data) {
        m_size = 0;
    }
    hkDeallocateStackInline(m_localMemory, m_initialCapacity);
}
}   // namespace ns_hkLocalArray_hkDataClassDict_dtor

// @f4 0x1417ce210
namespace ns_hkLocalArray_hkDataObjectDict_dtor {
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

// src: RTTI (class key)
class hkDataObjectDict;

// Havok's heap allocator for containers.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator ~hkArray frees through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};

// Frees the stack block (and the heap block, if the array grew past it).  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hkDataObjectDict*>::~hkLocalArray()
{
    if (m_localMemory == m_data) {
        m_size = 0;
    }
    hkDeallocateStackInline(m_localMemory, m_initialCapacity);
}
}   // namespace ns_hkLocalArray_hkDataObjectDict_dtor

// @f4 0x1417ce490
namespace ns_hkSerializeMultiMap_dtor_hkDataObjectDict_2 {
// Havok serialization: the destructor of a multi-map from class dictionaries to object dictionaries. Its index map
// gives its storage back and is destroyed, then its value chain array frees its buffer through the container heap
// allocator and is left empty.
// Written after the Havok 2014.1.0 SDK headers (src: Havok 2014.1.0 SDK, hkSerializeMultiMap.h, hkPointerMap.h,
// hkMap.h, hkArray.h/.inl, hkContainerAllocators.h, hkMemoryAllocator.h); the instance and the allocator global's
// name from the PDB (src: PDB 1.10.155). The map base's member and destructor keep their placeholders (in comments);
// the global keeps its placeholder.

typedef uint64_t hkUint64;   // src: Havok 2014.1.0 SDK, hkBaseTypes.h

// src: Havok 2014.1.0 SDK, hkMemoryAllocator.h (the first slots)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

// src: Havok 2014.1.0 SDK, hkContainerAllocators.h
struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
        virtual void* blockAlloc(int numBytes);
        virtual void blockFree(void* p, int numBytes);
        virtual void* bufAlloc(int& reqNumBytesInOut);
        virtual void bufFree(void* p, int numBytes);
    };

    hkMemoryAllocator& get(const void*);
};

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc (src: PDB 1.10.155)

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, hkArray.h/.inl
template <typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = int(0x3FFFFFFF),
        DONT_DEALLOCATE_FLAG = int(0x80000000)
    };

    int getCapacity() const { return m_capacityAndFlags & static_cast<int>(CAPACITY_MASK); }

    void clear() { m_size = 0; }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            int numBytes = getCapacity() * int(sizeof(T));
            alloc.bufFree(m_data, numBytes);
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T>
{
public:
    ~hkArray() { clearAndDeallocate(); }

    void clearAndDeallocate() { this->_clearAndDeallocate(Allocator().get(this)); }
};

// src: Havok 2014.1.0 SDK, hkMap.h
template <typename KEY, typename VAL>
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    void clearAndDeallocate(hkMemoryAllocator& alloc);   // clearAndDeallocate (src: PDB 1.10.155)

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

typedef hkMapBase<hkUint64, hkUint64> hkPointerMapStorageBase;

void hkMapBase_dtor_hkMap(hkPointerMapStorageBase* map);   // hkMapBase's destructor (src: PDB 1.10.155)

template <typename KEY, typename VAL, typename Allocator>
class hkMap : public hkMapBase<KEY, VAL>
{
public:
    ~hkMap()
    {
        this->clearAndDeallocate(Allocator().get(this));
        hkMapBase_dtor_hkMap(this);
    }
};

// src: Havok 2014.1.0 SDK, hkPointerMap.h (pointer and int keys and values share 64-bit storage)
template <typename K, typename V, typename Allocator = hkContainerHeapAllocator>
class hkPointerMap
{
public:
    ~hkPointerMap() {}

    hkMap<hkUint64, hkUint64, Allocator> m_map;
};

class hkDataClassDict;    // src: RTTI
class hkDataObjectDict;   // src: RTTI

// src: Havok 2014.1.0 SDK, hkSerializeMultiMap.h
template <typename KEY, typename VALUE, typename INDEXMAPTYPE = hkPointerMap<KEY, int> >
class hkSerializeMultiMap
{
public:
    ~hkSerializeMultiMap();

    struct Value
    {
        VALUE value;
        int   next;
    };

    hkArray<Value> m_valueChain;
    INDEXMAPTYPE   m_indexMap;
    int            m_freeChainStart;
};

template <>
hkSerializeMultiMap<hkDataClassDict*, hkDataObjectDict*,
                    hkPointerMap<hkDataClassDict*, int, hkContainerHeapAllocator> >::~hkSerializeMultiMap()
{
}
}   // namespace ns_hkSerializeMultiMap_dtor_hkDataObjectDict_2

// @f4 0x1417cf3e0
namespace ns_BasicArrayImplementation_char_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};

struct hkMemoryRouter
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* heap;
};

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() {}

    void operator delete(void* p, size_t numBytes)
    {
        hkDataRefCounted* object = static_cast<hkDataRefCounted*>(p);
        int size = object->m_memSize == 0xffff ? (int)numBytes : object->m_memSize;
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->heap->blockFree(p, size);
    }

    uint16_t unk08;
    uint16_t m_memSize;
    int32_t m_count;
};

struct hkDataWorldDict
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    hkMemoryAllocator* m_allocator;
};

template <typename T>
struct hkArrayBase
{
    void _clearAndDeallocate(hkMemoryAllocator& allocator)
    {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0)
        {
            allocator.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
class BasicArrayImplementation : public hkDataRefCounted
{
public:
    virtual ~BasicArrayImplementation()
    {
        m_array._clearAndDeallocate(*m_world->m_allocator);
    }

    hkArrayBase<T> m_array;
    hkDataWorldDict* m_world;
    uint64_t unk28;
};

template class BasicArrayImplementation<char*>;

}   // namespace ns_BasicArrayImplementation_char_scalar_deleting_dtor
