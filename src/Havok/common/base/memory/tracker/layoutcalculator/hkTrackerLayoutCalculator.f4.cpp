// Functions of Havok/common/base/memory/tracker/layoutcalculator/hkTrackerLayoutCalculator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141abce10
namespace ns_hkTrackerLayoutCalculator_getHandler {
struct hkResult
{
    hkResult() {}
    int m_enum;
};

class hkMemoryAllocator
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void bufFree(void* p, int numBytes);    // 0x20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

namespace hkArrayUtil
{
    hkResult _reserve(hkMemoryAllocator& alloc, void* array, int capacity, int sizeElem);   // hkArrayUtil::_reserve
}

namespace hkString
{
    void memCpy(void* dst, const void* src, int n);     // memCpy
}

struct hkStringMapOperations;

template <class Ops, class Allocator>
class hkCachedHashMap
{
public:
    unsigned __int64 getWithDefault(unsigned __int64 key, unsigned __int64 def) const;
};

struct hkSubString
{
    const char* m_start;
    const char* m_end;
};

class hkTrackerLayoutHandler;

struct hkLocalCharArray
{
    explicit hkLocalCharArray(int n) throw()
    {
        m_data = m_storage;
        m_size = 0;
        m_capacityAndFlags = 0x80000080;
        setSize(n);
    }
    ~hkLocalCharArray() throw()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            hkContainerHeapAllocator::get().bufFree(m_data, m_capacityAndFlags & 0x3fffffff);
    }
    void setSize(int n)
    {
        int cap = m_capacityAndFlags & 0x3fffffff;
        if (cap < n)
        {
            int cap2 = 2 * cap;
            int newCap = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(hkContainerHeapAllocator::get(), this, newCap, 1);
        }
        m_size = n;
    }

    char* m_data;
    int m_size;
    int m_capacityAndFlags;
    char m_storage[128];
};

class hkTrackerLayoutCalculator
{
public:
    hkTrackerLayoutHandler* getHandler(const hkSubString& name) const;

    char pad00[0x38];
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_handlers;    // 0x38
};

// src: PC_PDB_2019 0x141abce10
hkTrackerLayoutHandler* hkTrackerLayoutCalculator::getHandler(const hkSubString& name) const
{
    int len = (int)(name.m_end - name.m_start);
    hkLocalCharArray buffer(len + 1);
    hkString::memCpy(buffer.m_data, name.m_start, len);
    buffer.m_data[len] = 0;
    return (hkTrackerLayoutHandler*)m_handlers.getWithDefault((unsigned __int64)buffer.m_data, 0);
}
}   // namespace ns_hkTrackerLayoutCalculator_getHandler

// @f4 0x141abe580
namespace ns_hkTrackerLayoutCalculator_dtor {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;  // container heap allocator

struct hkContainerHeapAllocator
{
	static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

class hkBaseObject
{
public:
	virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
	virtual void v01();
	virtual void v02();
	virtual void deleteThisReferencedObject();  // 18

	union
	{
		uint32_t memSizeAndRefCount;  // 08
		struct
		{
			uint16_t referenceCount;  // 08
			uint16_t memSize;         // 0A
		};
	};

	void removeReference()
	{
		if (memSize != 0) {
			uint32_t oldValue;
			uint32_t newValue;
			do {
				oldValue = memSizeAndRefCount;
				newValue = (((oldValue - 1) ^ oldValue) & 0xFFFF) ^ oldValue;
			} while ((uint32_t)_InterlockedCompareExchange((long*)&memSizeAndRefCount, newValue, oldValue) != oldValue);
			if ((uint16_t)newValue == 0)
				deleteThisReferencedObject();
		}
	}
};


template <class T> class hkRefPtr
{
public:
	~hkRefPtr()
	{
		if (m_pntr)
			m_pntr->removeReference();
		m_pntr = 0;
	}
	T* m_pntr;
};

template <class K> struct hkMapOperations {};

template <class K, class V, class Ops>
class hkMapBase
{
public:
	~hkMapBase() throw();
	void clearAndDeallocate(hkMemoryAllocator& alloc) throw();
	void* m_elem;
	int m_numElems;
	int m_hashMod;
};

template <class K, class V, class Allocator = hkContainerHeapAllocator, class Ops = hkMapOperations<K> >
class hkMap : public hkMapBase<K, V, Ops>
{
public:
	~hkMap() { this->clearAndDeallocate(Allocator::get()); }
};

struct hkStringMapOperations {};

template <class Ops, class Allocator>
class hkCachedHashMap
{
public:
	~hkCachedHashMap() throw();
	void* m_elem;
	int m_numElems;
	int m_hashMod;
	uint64_t unk10;
};

class hkTrackerLayoutHandler;

template <class V, class Allocator>
class hkStorageStringMap : public hkCachedHashMap<hkStringMapOperations, Allocator>
{
public:
	~hkStorageStringMap() { clear(); }
	void clear() throw();
};

class hkTrackerTypeTreeCache : public hkReferencedObject
{
};

class hkTrackerLayoutCalculator : public hkReferencedObject
{
public:
	virtual ~hkTrackerLayoutCalculator();
	void clear() throw();

	hkMap<unsigned __int64, unsigned __int64> m_map10;                                   // 10
	hkMap<unsigned __int64, unsigned __int64> m_map20;                                   // 20
	hkRefPtr<hkTrackerTypeTreeCache> m_typeCache;                                         // 30
	hkStorageStringMap<hkTrackerLayoutHandler*, hkContainerHeapAllocator> m_handlers;    // 38
	hkMap<unsigned __int64, unsigned __int64> m_map50;                                   // 50
};

// src: PC_PDB_2019 0x141abe580
hkTrackerLayoutCalculator::~hkTrackerLayoutCalculator()
{
	clear();
}
}   // namespace ns_hkTrackerLayoutCalculator_dtor

// @f4 0x141abe760
namespace ns_hkTrackerLayoutCalculator_createClassLayout {
struct hkSubString {
    const char* m_start;
    const char* m_end;
};

class hkTrackerTypeTreeNode {
public:
    int m_type;          // +0x00
    hkSubString m_name;  // +0x08

    static void dumpType(const hkTrackerTypeTreeNode* node, hkOstream& os);
};

class hkTrackerTypeTreeCache {};

class hkTrackerTypeTreeParser {
public:
    static const hkTrackerTypeTreeNode* parseType(const char* name, hkTrackerTypeTreeCache& cache);
};

class hkMemoryTracker {
public:
    struct TypeDefinition {
        hkUint8 m_pad0[0x10];
        hkUint16 m_size;      // +0x10
        hkUint8 m_alignment;  // +0x12
        hkUint8 m_type;       // +0x13
    };

    struct Member {
        hkUint16 m_offset;     // +0x00
        hkUint16 m_dimension;  // +0x02
        hkUint8 m_pad0[4];
        const char* m_typeName;// +0x08
        const char* m_name;    // +0x10
        hkUint8 m_flags;       // +0x18
        hkUint8 m_pad1[7];
    };

    struct ClassDefinition : public TypeDefinition {
        hkUint8 m_pad1[4];
        const Member* m_members;      // +0x18
        const char* m_parentTypeName; // +0x20
        hkUint16 m_numMembers;        // +0x28
        hkUint8 m_isVirtual;          // +0x2a
        signed char m_parentOffset;   // +0x2b
    };

    static hkMemoryTracker& getInstance();
    const TypeDefinition* findTypeDefinition(const hkSubString& name);
    const ClassDefinition* findClassDefinition(const char* name);
};

class hkTrackerTypeLayout : public hkReferencedObject {
public:
    struct Member {
        const hkTrackerTypeTreeNode* m_type; // +0x00
        hkUint16 m_offset;                   // +0x08
        hkUint16 m_dimension;                // +0x0a
        const char* m_name;                  // +0x10
        int m_flags;                         // +0x18
        int m_pad;
    };

    const hkTrackerTypeTreeNode* m_type; // +0x10
    hkArray<Member> m_members;           // +0x18
    hkArray<void*> m_other;              // +0x28
    hkUint8 m_alignment;                 // +0x38
    hkUint16 m_size;                     // +0x3a
    hkUint8 m_isVirtual;                 // +0x3c
    hkUint8 m_isBasic;                   // +0x3d

    hkTrackerTypeLayout(const hkTrackerTypeTreeNode* type, hkUint8 alignment, hkUint16 size)
        : m_type(type), m_alignment(alignment), m_size(size), m_isVirtual(0), m_isBasic(0) {}

    virtual ~hkTrackerTypeLayout();

    void* operator new(size_t sz) {
        return hkMemoryRouter::getInstance().heap().blockAlloc((int)sz);
    }
    void operator delete(void* p) {}
};

class hkTrackerLayoutCalculator {
public:
    hkUint8 m_pad0[0x20];
    hkMapBase<hkUlong, hkUlong> m_missingTypes; // +0x20
    hkTrackerTypeTreeCache* m_typeCache;        // +0x30

    hkTrackerTypeLayout* createClassLayout(const hkTrackerTypeTreeNode* type);
};

hkTrackerTypeLayout* hkTrackerLayoutCalculator::createClassLayout(const hkTrackerTypeTreeNode* type) {
    if (type->m_type != 0x10 && type->m_type != 0x12) {
        return 0;
    }

    hkMemoryTracker& tracker = hkMemoryTracker::getInstance();
    const hkMemoryTracker::TypeDefinition* def = tracker.findTypeDefinition(type->m_name);
    if (!def) {
        if (!m_missingTypes.isValid(m_missingTypes.findKey((hkUlong)type))) {
            char buf[256];
            hkOstream os(buf, 256, true);
            hkTrackerTypeTreeNode::dumpType(type, os);
            m_missingTypes.insert(hkContainerHeapAllocator::s_alloc, (hkUlong)type, 1);
        }
        return 0;
    }

    if (def->m_type == 0) {
        return 0;
    }

    hkTrackerTypeLayout* layout = new hkTrackerTypeLayout(type, def->m_alignment, def->m_size);
    if (def->m_type == 2) {
        layout->m_isBasic = 1;
        return layout;
    }

    const hkMemoryTracker::ClassDefinition* cls = (const hkMemoryTracker::ClassDefinition*)def;
    layout->m_isVirtual = (cls->m_isVirtual != 0);

    int baseOffset = 0;
    while (cls) {
        for (int i = 0; i < cls->m_numMembers; ++i) {
            const hkMemoryTracker::Member& m = cls->m_members[i];
            int offset = m.m_offset + baseOffset;
            const hkTrackerTypeTreeNode* mType = hkTrackerTypeTreeParser::parseType(m.m_typeName, *m_typeCache);
            if (mType) {
                hkTrackerTypeLayout::Member& lm = layout->m_members.expandOne();
                int flags = 0;
                if (m.m_flags & 1) {
                    flags |= 1;
                }
                lm.m_type = mType;
                lm.m_name = m.m_name;
                lm.m_offset = (hkUint16)offset;
                lm.m_dimension = m.m_dimension;
                lm.m_flags = flags;
            }
        }
        if (!cls->m_parentTypeName) {
            break;
        }
        baseOffset += cls->m_parentOffset;
        cls = tracker.findClassDefinition(cls->m_parentTypeName);
    }

    return layout;
}
}   // namespace ns_hkTrackerLayoutCalculator_createClassLayout
