// Functions of Havok/common/serialize/serialize/hkRelocationInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/hkStringMapOperations.h"

// @f4 0x141934950
namespace ns_hkRelocationInfo_dtor {
// src: PC_PDB_2019 0x141934950

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern "C" unsigned long hkMemoryRouter_s_memoryRouter;

struct hkMemoryAllocator {
    virtual void dtor_0() {}
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    char f00[0x58];
    hkMemoryAllocator* m_heap; // 0x58
};

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct hkStringMapOperations {};
struct hkContainerHeapAllocator {};

template <class Ops, class Alloc>
class hkCachedHashMap {
public:
    ~hkCachedHashMap();
};

template <class V, class Alloc>
class hkStorageStringMap {
public:
    void clear();
};

template <class T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }
};

struct hkRelocElem16 { char d[16]; };
struct hkRelocElem32 { char d[32]; };
struct hkRelocElem8  { char d[8]; };

class hkRelocationInfo {
public:
    hkArray<hkRelocElem8> m_a00;   // 0x00
    hkArray<hkRelocElem32> m_a10;  // 0x10
    hkArray<hkRelocElem16> m_a20;  // 0x20
    hkArray<hkRelocElem16> m_a30;  // 0x30
    hkStorageStringMap<int, hkContainerHeapAllocator>* m_map; // 0x40

    ~hkRelocationInfo();
};

hkRelocationInfo::~hkRelocationInfo() {
    hkStorageStringMap<int, hkContainerHeapAllocator>* p = m_map;
    if (p) {
        p->clear();
        ((hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>*)p)->~hkCachedHashMap();
        hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        router->m_heap->blockFree(p, 0x18);
    }
}
}   // namespace ns_hkRelocationInfo_dtor

// @f4 0x141934a90
namespace ns_hkRelocationInfo_addImport {
// hkRelocationInfo::addImport
// src: PC_PDB_2019 0x141934a90

template <typename Operations, typename Allocator>
class hkCachedHashMap {
public:
    typedef class Dummy* Iterator;

    hkCachedHashMap(Operations ops = Operations());

    Iterator findKey(hkUlong key) const;
    hkBool isValid(Iterator it) const;
    hkUlong getKey(Iterator it) const;
    void insert(hkUlong key, hkUlong val);

    void* m_elem;    // 00
    int m_numElems;  // 08
    int m_hashMod;   // 0C
    void* m_unk10;   // 10
};

// hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>::setValue
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_setValue(hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>* map, class Dummy* it, hkUlong val);

namespace hkString {
char* __cdecl strDup(const char* src, hkMemoryAllocator& alloc);
}

// A string map that owns copies of its keys.
template <typename V>
class hkStorageStringMap {
public:
    typedef hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> Map;
    typedef Map::Iterator Iterator;

    __forceinline void* __cdecl operator new(hk_size_t nbytes) { void* obj = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(hkStorageStringMap)); return obj; }
    __forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { if (p) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkStorageStringMap)); } }

    Iterator findKey(const char* key) const { return m_map.findKey(hkUlong(key)); }
    hkBool isValid(Iterator it) const { return m_map.isValid(it); }

    __forceinline const char* insert(const char* key, V val)
    {
        Iterator it = findKey(key);
        if (!isValid(it)) {
            const char* k = hkString::strDup(key, hkContainerHeapAllocator::s_alloc);
            m_map.insert(hkUlong(k), hkUlong(val));
            return k;
        } else {
            const char* k = reinterpret_cast<const char*>(m_map.getKey(it));
            hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_setValue(&m_map, it, hkUlong(val));
            return k;
        }
    }

    Map m_map;
};

class hkRelocationInfo {
public:
    struct Import {
        Import(int off, const char* id) : m_fromOffset(off), m_identifier(id) {}
        hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

        int m_fromOffset;          // 00
        const char* m_identifier;  // 08
    };

    void addImport(int off, const char* name);

    char pad00[0x30];                 // 00
    hkArray<Import> m_imports;        // 30
    hkStorageStringMap<int>* m_pool;  // 40
};

void hkRelocationInfo::addImport(int off, const char* name)
{
    if (m_pool == 0) {
        m_pool = new hkStorageStringMap<int>();
    }
    m_imports.pushBack(Import(off, m_pool->insert(name, 0)));
}
}   // namespace ns_hkRelocationInfo_addImport
