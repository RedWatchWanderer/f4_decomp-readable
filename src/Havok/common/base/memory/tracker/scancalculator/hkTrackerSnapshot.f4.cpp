// Functions of Havok/common/base/memory/tracker/scancalculator/hkTrackerSnapshot in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141abb6f0
namespace ns_hkTrackerSnapshot_init {
class hkClass {
public:
    bool equals(const hkClass* other) const;
};

struct hkDefaultMemoryTracker {
    struct ClassAlloc {
        hkUint64 q[4];
    };
    virtual ~hkDefaultMemoryTracker();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual const hkClass* getClassType() const;

    hkUint8 m_pad[0x98];
    hkMapBase<hkUlong, ClassAlloc*> m_classMap;
};

class hkMemorySnapshot {
public:
    hkUint8 m_pad[0x60];
    void setAllocator(hkMemoryAllocator* a);
    void sort();
};

class hkMemorySystem {
public:
    static hkMemorySystem& getInstance();
    virtual ~hkMemorySystem();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void printStatistics(hkOstream& out);
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual hkResult getMemorySnapshot(hkMemorySnapshot& snapshot);
};

struct hkArrayStreamWriter : public hkStreamWriter {
    hkArrayBase<char>* m_arr;
    hkMemoryAllocator* m_alloc;
    int m_offset;
    int m_ownerShip;

    inline hkArrayStreamWriter(hkArrayBase<char>* arr, hkMemoryAllocator* alloc, int ownerShip)
        : m_arr(arr), m_alloc(alloc), m_offset(arr->getSize()), m_ownerShip(ownerShip) {
        m_arr->_reserve(*m_alloc, m_arr->getSize() + 1);
        (*m_arr)[m_arr->getSize()] = 0;
    }
    virtual ~hkArrayStreamWriter() {
        if (m_ownerShip == 0) {
            hkArrayBase<char>* a = m_arr;
            if (a) {
                hkMemoryRouter::getInstance().heap().blockFree(a, sizeof(hkArrayBase<char>));
            }
        }
    }
    virtual int write(const void*, int) { return 0; }
    virtual hkBool isOk() const { return true; }
};

namespace hkAlgorithm {
    template <typename T, typename Cmp>
    void quickSortRecursive(T* a, int lo, int hi, Cmp cmp);
}

extern "C" hkDefaultMemoryTracker* hkMemoryTracker_s_singleton;
extern "C" hkClass hkDefaultMemoryTrackerClass;
extern "C" unsigned int compareClassAllocs(const hkDefaultMemoryTracker::ClassAlloc& a, const hkDefaultMemoryTracker::ClassAlloc& b);

struct TrackerSnapshot {
    hkMemoryAllocator* m_alloc;
    hkArrayBase<hkDefaultMemoryTracker::ClassAlloc> m_classAllocs;
    hkMemorySnapshot m_snapshot;
    hkArrayBase<char> m_memStats;

    hkResult hkTrackerSnapshot_init(hkMemorySystem* memSys, hkDefaultMemoryTracker* tracker);
};

hkResult TrackerSnapshot::hkTrackerSnapshot_init(hkMemorySystem* memSys, hkDefaultMemoryTracker* tracker) {
    m_classAllocs._clearAndDeallocate(*m_alloc);

    if (!tracker) {
        tracker = hkMemoryTracker_s_singleton;
        if (!tracker || !hkDefaultMemoryTrackerClass.equals(tracker->getClassType())) {
            return HK_FAILURE;
        }
    }

    if (!memSys) {
        memSys = &hkMemorySystem::getInstance();
    }

    m_snapshot.setAllocator(m_alloc);
    memSys->getMemorySnapshot(m_snapshot);
    m_snapshot.sort();

    {
        hkArrayStreamWriter sw(&m_memStats, m_alloc, 1);
        hkOstream os(&sw);
        memSys->printStatistics(os);
    }

    m_classAllocs._reserve(*m_alloc, tracker->m_classMap.getSize());
    m_classAllocs.clear();

    const hkMapBase<hkUlong, hkDefaultMemoryTracker::ClassAlloc*>& classMap = tracker->m_classMap;
    for (hkMapBase<hkUlong, hkDefaultMemoryTracker::ClassAlloc*>::Iterator it = classMap.getIterator();
         classMap.isValid(it);
         it = classMap.getNext(it)) {
        hkDefaultMemoryTracker::ClassAlloc* ca = classMap.getValue(it);
        m_classAllocs._expandOne(*m_alloc) = *ca;
    }

    if (m_classAllocs.getSize() > 1) {
        hkAlgorithm::quickSortRecursive<hkDefaultMemoryTracker::ClassAlloc, unsigned int (*)(const hkDefaultMemoryTracker::ClassAlloc&, const hkDefaultMemoryTracker::ClassAlloc&)>(
            m_classAllocs.begin(), 0, m_classAllocs.getSize() - 1, compareClassAllocs);
    }

    return HK_SUCCESS;
}
}   // namespace ns_hkTrackerSnapshot_init

// @f4 0x141abc160
namespace ns_hkArrayStreamWriter_ctor_hkTrackerSnapshot {
class hkMemoryAllocator { public: virtual void v0(); };

struct hkResult { int r; hkResult() : r(0) {} ~hkResult() throw() {} };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator& a, void* arr, int n, int sz); };

template <class T> struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}
    uint32_t m_memSizeAndRefCount;
};

class hkStreamWriter : public hkReferencedObject
{
public:
    virtual ~hkStreamWriter();
};

class hkArrayStreamWriter : public hkStreamWriter
{
public:
    enum ArrayOwnership { ARRAY_BORROW, ARRAY_TAKE };

    hkArrayStreamWriter(hkArrayBase<char>* arr, hkMemoryAllocator& allocator, ArrayOwnership o);
    virtual ~hkArrayStreamWriter();

    hkArrayBase<char>* m_arr;
    hkMemoryAllocator& m_allocator;
    int m_offset;
    ArrayOwnership m_ownerShip;
};

// src: PC_PDB_2019 0x141abc160
hkArrayStreamWriter::hkArrayStreamWriter(hkArrayBase<char>* arr, hkMemoryAllocator& allocator, ArrayOwnership o)
    : m_arr(arr), m_allocator(allocator), m_offset(arr->m_size), m_ownerShip(o)
{
    int n = m_arr->m_size + 1;
    int cap = m_arr->m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int grown = cap * 2;
        hkResult r = hkArrayUtil::_reserve(m_allocator, m_arr, n < grown ? grown : n, 1);
    }
    m_arr->m_data[m_arr->m_size] = 0;
}
}   // namespace ns_hkArrayStreamWriter_ctor_hkTrackerSnapshot
