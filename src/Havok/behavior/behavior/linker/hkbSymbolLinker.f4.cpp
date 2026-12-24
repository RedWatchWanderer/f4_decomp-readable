// Functions of Havok/behavior/behavior/linker/hkbSymbolLinker in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418b15d0
#pragma push_macro("g_vectorfConstants")
namespace ns_hkbSymbolLinker_link_char_int {
#define g_vectorfConstants g_vectorfConstants_2

struct hkStringMapOperations {};
extern hkUlong hkCachedHashMap_getWithDefault_hkStringMap(const void *self, hkUlong key, hkUlong def) throw();
extern void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(void *self, hkUlong key, hkUlong val) throw();
extern unsigned int hkMapBase_insert_hkMemoryAllocator_u_int64_u_int64(void *self, hkMemoryAllocator &alloc, hkUlong key, hkUlong val) throw();

struct hkbStringMapIntMap {
  hkUlong m_pad[3];
  int getWithDefault(const char *key, int def) const {
    return static_cast<int>(hkCachedHashMap_getWithDefault_hkStringMap(this, (hkUlong)key, (hkUlong)def));
  }
  void insert(const char *key, int val) { hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(this, (hkUlong)key, (hkUlong)val); }
};

extern void *hkStringPtr_ctor_char(void *self, const char *string) throw();
extern void *hkStringPtr_ctor_hkStringPtr(void *self, const void *other) throw();
extern void hkStringPtr_dtor(void *self) throw();

struct hkbNamePtr {
  hkbNamePtr(const char *name) throw() { hkStringPtr_ctor_char(this, name); }
  hkbNamePtr(const hkbNamePtr &other) throw() { hkStringPtr_ctor_hkStringPtr(this, &other); }
  ~hkbNamePtr() throw() { hkStringPtr_dtor(this); }
  const char *cString() const { return reinterpret_cast<const char *>(reinterpret_cast<hkUlong>(m_stringAndFlag) & ~static_cast<hkUlong>(1)); }
  const char *m_stringAndFlag;
};

struct hkbIdPointerMap {
  hkbIdPointerMap() : m_elem(0), m_numElems(0), m_hashMod(-1) {}
  void insert(int key, int val) { hkMapBase_insert_hkMemoryAllocator_u_int64_u_int64(this, hkContainerHeapAllocator::s_alloc, key, val); }
  void *m_elem;
  int m_numElems;
  int m_hashMod;
};

class hkbSymbolIdMap : public hkReferencedObject {
public:
  __forceinline void *operator new(hk_size_t nbytes) {
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
  }
  hkbSymbolIdMap() {}
  hkArray<int> m_internalToExternalMap;
  hkbIdPointerMap m_externalToInternalMap;
};

class hkbSymbolLinker {
public:
  hkbSymbolIdMap *link(const char *const *symbolNames, int numSymbolNames);
  hkArray<hkbNamePtr> m_idToNameMap;
  hkbStringMapIntMap m_nameToIdMap;
};

// src: PC_PDB_2019 0x1418b15d0
hkbSymbolIdMap *hkbSymbolLinker::link(const char *const *symbolNames, int numSymbolNames) {
  hkbSymbolIdMap *map = new hkbSymbolIdMap();
  for (int i = 0; i < numSymbolNames; i++) {
    const char *name = symbolNames[i];
    int id = m_nameToIdMap.getWithDefault(name, -1);
    if (id == -1) {
      id = m_idToNameMap.getSize();
      {
        hkbNamePtr nameString(name);
        m_idToNameMap.pushBack(nameString);
      }
      m_nameToIdMap.insert(m_idToNameMap[id].cString(), id);
    }
    map->m_internalToExternalMap.pushBack(id);
    map->m_externalToInternalMap.insert(id, i);
  }
  return map;
}
}   // namespace ns_hkbSymbolLinker_link_char_int
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1418b1790
namespace ns_hkbSymbolLinker_link_hkStringPtr_int {
// src: PC_PDB_2019 0x1418b1790 (hkbSymbolLinker::link, Havok/Behavior/Behavior/Linker/hkbSymbolLinker.cpp)
// Copies the symbol names into a scratch buffer of plain C strings on the thread's LIFO stack and links those.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot of the thread's router)

// src: Havok (hkLifoAllocator)
class hkLifoAllocator
{
public:
    void* fastBlockAlloc(int numBytes)
    {
        void* p = m_cur;
        void* next = (char*)p + numBytes;
        if (numBytes <= m_slabSize && next <= m_end)
        {
            m_cur = next;
            return p;
        }
        return allocateFromNewSlab(numBytes);
    }

    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char*)p + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }

protected:
    void* allocateFromNewSlab(int numBytes);
    void slowBlockFree(void* p, int numBytes);

public:
    void* m_vtable;              // 00
    void* m_impl;                // 08
    int m_slabSize;              // 10
    void* m_cur;                 // 18
    void* m_end;                 // 20
    void* m_firstNonLifoEnd;     // 28
};

// src: Havok (hkMemoryRouter, one per thread, found through a TLS slot; its LIFO stack comes first)
class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkLifoAllocator& stack() { return m_stack; }

    hkLifoAllocator m_stack;   // 00
};

// src: Havok (hkAllocateStack / hkDeallocateStack)
template <class T>
inline T* hkAllocateStack(int n)
{
    hkLifoAllocator& stack = hkMemoryRouter::getInstance().stack();
    return (T*)stack.fastBlockAlloc((n * (int)sizeof(T) + 127) & ~127);
}

template <class T>
inline void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}

// src: Havok (hkLocalBuffer<T>, a scratch buffer taken from the thread's LIFO allocator)
template <class T>
class hkLocalBuffer
{
public:
    hkLocalBuffer(int n) : m_size(n) { m_p = hkAllocateStack<T>(n); }
    ~hkLocalBuffer() { hkDeallocateStack(m_p, m_size); }

    T& operator[](int i) { return m_p[i]; }
    T* begin() { return m_p; }

    T* m_p;       // 00
    int m_size;   // 08
};

// src: Havok (hkStringPtr; bit 0 of the pointer is the "owned" flag)
class hkStringPtr
{
public:
    const char* cString() const { return (const char*)((unsigned __int64)m_stringAndFlag & ~(unsigned __int64)1); }

    const char* m_stringAndFlag;
};

class hkbSymbolIdMap;

// src: PC_PDB_2019 (hkbSymbolLinker)
class hkbSymbolLinker
{
public:
    hkbSymbolIdMap* link(const char* const* symbolNames, int numSymbolNames);
    hkbSymbolIdMap* link(const hkStringPtr* symbolNames, int numSymbolNames);
};

hkbSymbolIdMap* hkbSymbolLinker::link(const hkStringPtr* symbolNames, int numSymbolNames)
{
    hkLocalBuffer<const char*> names(numSymbolNames);
    for (int i = 0; i < numSymbolNames; i++)
    {
        names[i] = symbolNames[i].cString();
    }
    return link(names.begin(), numSymbolNames);
}
}   // namespace ns_hkbSymbolLinker_link_hkStringPtr_int
