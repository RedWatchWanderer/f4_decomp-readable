// Functions of Havok/common/base/memory/tracker/default/hkDefaultMemoryTracker in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <math.h>
#include <string.h>

// @f4 0x141ac3630
namespace ns_hkDefaultMemoryTracker_ClassAlloc_operator_eq {
struct hkBool
{
    char m_bool;
};

struct hkDefaultMemoryTracker
{
    struct ClassAlloc
    {
        const char* m_typeName;
        uint64_t m_size;
        void* m_ptr;
        int m_flags;

        hkBool operator==(const ClassAlloc& rhs) const;
    };
};

int hkString_strCmp(const char* a, const char* b);

// src: PC_PDB_2019 0x141ac3630
hkBool hkDefaultMemoryTracker::ClassAlloc::operator==(const ClassAlloc& rhs) const
{
    hkBool result;
    if (m_typeName != rhs.m_typeName)
    {
        if (!m_typeName || !rhs.m_typeName || hkString_strCmp(m_typeName, rhs.m_typeName) != 0)
        {
            result.m_bool = 0;
            return result;
        }
    }
    char equal;
    if (m_size == rhs.m_size && m_ptr == rhs.m_ptr && m_flags == rhs.m_flags)
        equal = 1;
    else
        equal = 0;
    result.m_bool = equal;
    return result;
}
}   // namespace ns_hkDefaultMemoryTracker_ClassAlloc_operator_eq

// @f4 0x141ac36c0
namespace ns_hkDefaultMemoryTracker_onNewReferencedObject {
// src: PC_PDB_2019 0x141ac36c0
// hkDefaultMemoryTracker::onNewObject

class hkDefaultMemoryTracker
{
public:
    struct ClassAlloc;

    virtual void reservedSlot();
    virtual void onNewObject(const char* typeName, unsigned __int64 size, void* ptr);

protected:
    ClassAlloc* _addClassAlloc(const char* typeName, unsigned __int64 size, void* ptr, int state);
};

void hkDefaultMemoryTracker::onNewObject(const char* typeName, unsigned __int64 size, void* ptr)
{
    _addClassAlloc(typeName, size, ptr, 1);
}
}   // namespace ns_hkDefaultMemoryTracker_onNewReferencedObject

// @f4 0x141ac36e0
namespace ns_hkDefaultMemoryTracker_onDeleteReferencedObject {
void hkDefaultMemoryTracker_removeClassAlloc();

void hkDefaultMemoryTracker_onDeleteReferencedObject(void)
{
    hkDefaultMemoryTracker_removeClassAlloc();
    return;
}
}   // namespace ns_hkDefaultMemoryTracker_onDeleteReferencedObject

// @f4 0x141ac36f0
namespace ns_hkDefaultMemoryTracker_onNewObject {
void* hkDefaultMemoryTracker_addClassAlloc(void* pThis, const char* name, unsigned __int64 size, void* ptr, int flag);

void hkDefaultMemoryTracker_onNewObject(void* pThis, const char* name, unsigned __int64 size, void* ptr)
{
    hkDefaultMemoryTracker_addClassAlloc(pThis, name, size, ptr, 0);
}
}   // namespace ns_hkDefaultMemoryTracker_onNewObject

// @f4 0x141ac3710
namespace ns_hkDefaultMemoryTracker_onDeleteObject {
void hkDefaultMemoryTracker_removeClassAlloc();

void hkDefaultMemoryTracker_onDeleteObject(void)
{
    hkDefaultMemoryTracker_removeClassAlloc();
    return;
}
}   // namespace ns_hkDefaultMemoryTracker_onDeleteObject

// @f4 0x141ac3720
namespace ns_hkDefaultMemoryTracker_onNewRaw {
// Memory tracker the engine reports allocations to.
class hkDefaultMemoryTracker
{
public:
    struct ClassAlloc;

    virtual void onNewRaw(const char* name, unsigned __int64 size, void* ptr);

protected:
    ClassAlloc* _addClassAlloc(const char* name, unsigned __int64 size, void* ptr, int alignment);
};

// src: PC_PDB_2019 0x141ac3720
void hkDefaultMemoryTracker::onNewRaw(const char* name, unsigned __int64 size, void* ptr)
{
    _addClassAlloc(name, size, ptr, 0);
}
}   // namespace ns_hkDefaultMemoryTracker_onNewRaw

// @f4 0x141ac3740
namespace ns_hkDefaultMemoryTracker_onDeleteRaw {
void hkDefaultMemoryTracker_removeClassAlloc();

void hkDefaultMemoryTracker_onDeleteRaw(void)
{
    hkDefaultMemoryTracker_removeClassAlloc();
    return;
}
}   // namespace ns_hkDefaultMemoryTracker_onDeleteRaw

// @f4 0x141ac37c0
namespace ns_hkDefaultMemoryTracker_clearTypeDefinitions {
struct hkStringMapOperations {};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
void hkCachedHashMap_ctor(void* map, hkStringMapOperations operations);
void hkCachedHashMap_dtor(void* map);
void hkCachedHashMap_swap(void* first, void* second);

// src: PC_PDB_2019 0x141ac37c0
class hkDefaultMemoryTracker
{
public:
    virtual void clearTypeDefinitions();

private:
    uint8_t trackerState[0xa8];
    uint8_t typeDefinitions[0x20];
    uint8_t criticalSection[0x28];
};

void hkDefaultMemoryTracker::clearTypeDefinitions()
{
    EnterCriticalSection(criticalSection);
    {
        uint8_t emptyMap[32];
        hkCachedHashMap_ctor(emptyMap, hkStringMapOperations());
        hkCachedHashMap_swap(typeDefinitions, emptyMap);
        hkCachedHashMap_dtor(emptyMap);
    }
    LeaveCriticalSection(criticalSection);
}
}   // namespace ns_hkDefaultMemoryTracker_clearTypeDefinitions

// @f4 0x141ac3830
namespace ns_hkDefaultMemoryTracker_findTypeDefinition {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern uint64_t hkCachedHashMap_getWithDefault_hkDefaultMemoryTracker(uint64_t, uint64_t, uint64_t);

uint64_t hkDefaultMemoryTracker_findTypeDefinition(int64_t argument1,uint64_t argument2)
{
  uint64_t value1;

  EnterCriticalSection((void *)(argument1 + 0xd0));
  value1 = hkCachedHashMap_getWithDefault_hkDefaultMemoryTracker((uint64_t)(argument1 + 0xb0), (uint64_t)(argument2), (uint64_t)(0));
  LeaveCriticalSection((void *)(argument1 + 0xd0));
  return value1;
}
}   // namespace ns_hkDefaultMemoryTracker_findTypeDefinition

// @f4 0x141ac3890
namespace ns_hkDefaultMemoryTracker_getTypeDefinitions {
// src: PC_PDB_2019 0x141ac3890
// hkDefaultMemoryTracker::getTypeDefinitions (Havok/Common/Base/Memory/Tracker/Default/hkDefaultMemoryTracker.cpp):
// copies every registered type definition into the caller's array (when given) and returns how many there are.

// src: Havok (hkBool)
class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = char(b); }
    operator bool() const { return m_bool != 0; }

    char m_bool;
};

// src: Havok (opaque iterator type of the hash maps)
class Dummy;

struct hkStringMapOperations;
struct hkDefaultMemoryTrackerAllocator;

// src: Havok (hkCachedHashMap)
template <class Operations, class Allocator>
class hkCachedHashMap
{
public:
    typedef Dummy* Iterator;

    Iterator getIterator() const;
    Iterator getNext(Iterator it) const;
    hkBool isValid(Iterator it) const;
    int getSize() const { return m_numElems; }

    void* m_elem;        // 00
    int m_numElems;      // 08
    int m_hashMod;       // 0c
};

typedef hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator> hkCachedStringHashMap;

// hkCachedHashMap<hkStringMapOperations,hkDefaultMemoryTrackerAllocator>::getValue (not bound yet)
unsigned __int64 hkCachedHashMap_getValue(const hkCachedStringHashMap* map, hkCachedStringHashMap::Iterator it);

// src: Havok (hkStringMap)
template <class V, class Allocator>
class hkStringMap
{
public:
    typedef typename hkCachedHashMap<hkStringMapOperations, Allocator>::Iterator Iterator;

    Iterator getIterator() const { return m_map.getIterator(); }
    Iterator getNext(Iterator it) const { return m_map.getNext(it); }
    hkBool isValid(Iterator it) const { return m_map.isValid(it); }
    V getValue(Iterator it) const { return (V)hkCachedHashMap_getValue(&m_map, it); }
    int getSize() const { return m_map.getSize(); }

    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

// src: Havok (hkMemoryTracker)
class hkMemoryTracker
{
public:
    // src: PC_PDB_2019
    struct TypeDefinition
    {
        const char* m_typeName;      // 00
        const char* m_library;       // 08
        unsigned short m_size;       // 10
        unsigned char m_alignment;   // 12
        unsigned char m_type;        // 13
    };
};

// src: PC_PDB_2019 (reduced to the fields used here)
class hkDefaultMemoryTracker : public hkMemoryTracker
{
public:
    virtual unsigned __int64 getTypeDefinitions(const TypeDefinition** typeDefinitions);

    char m_trackerData[0xb0 - 0x08];                                                    // 08 maps and free list
    hkStringMap<const TypeDefinition*, hkDefaultMemoryTrackerAllocator> m_nameTypeMap;  // b0
};

unsigned __int64 hkDefaultMemoryTracker::getTypeDefinitions(const TypeDefinition** typeDefinitions)
{
    if (typeDefinitions)
    {
        hkStringMap<const TypeDefinition*, hkDefaultMemoryTrackerAllocator>::Iterator iter = m_nameTypeMap.getIterator();
        for (; m_nameTypeMap.isValid(iter); iter = m_nameTypeMap.getNext(iter))
        {
            *typeDefinitions++ = m_nameTypeMap.getValue(iter);
        }
    }
    return m_nameTypeMap.getSize();
}
}   // namespace ns_hkDefaultMemoryTracker_getTypeDefinitions

// @f4 0x141ac3960
namespace ns_hkDefaultMemoryTracker_findClassAlloc {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern uint64_t hkMapBase_getWithDefault_u_int64_u_int64(uint64_t, uint64_t, uint64_t);

uint64_t hkDefaultMemoryTracker_findClassAlloc(int64_t argument1,uint64_t argument2)
{
  uint64_t value1;

  EnterCriticalSection((void *)(argument1 + 0xd0));
  value1 = hkMapBase_getWithDefault_u_int64_u_int64((uint64_t)(argument1 + 0xa0), (uint64_t)(argument2), (uint64_t)(0));
  LeaveCriticalSection((void *)(argument1 + 0xd0));
  return value1;
}
}   // namespace ns_hkDefaultMemoryTracker_findClassAlloc

// @f4 0x141ac39c0
namespace ns_hkDefaultMemoryTracker_setAssertRemoveAlloc {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);

void hkDefaultMemoryTracker_setAssertRemoveAlloc(int64_t argument1,uint64_t argument2)
{
  EnterCriticalSection((void *)(argument1 + 0xd0));
  *(uint64_t *)(argument1 + 200) = argument2;
                     LeaveCriticalSection((void *)(argument1 + 0xd0));
  return;
}
}   // namespace ns_hkDefaultMemoryTracker_setAssertRemoveAlloc

// @f4 0x141ac3a10
namespace ns_hkDefaultMemoryTracker_clearTrackingHistory {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    unsigned char m20; // +0x20
};

void hkMapBase_clear_hkMap(void*);

void hkDefaultMemoryTracker_clearTrackingHistory(Object* apArg1)
{
    hkMapBase_clear_hkMap(&apArg1->m10);
    hkMapBase_clear_hkMap(&apArg1->m20);
}
}   // namespace ns_hkDefaultMemoryTracker_clearTrackingHistory

// @f4 0x141ac3b20
namespace ns_hkDefaultMemoryTracker_addClassAlloc {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* apSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* apSection);

class hkMemoryAllocator { public: virtual ~hkMemoryAllocator(); };
extern hkMemoryAllocator* hkDefaultMemoryTrackerAllocator_s_allocator;

template <class K> struct hkMapOperations {};
template <class K, class V, class Ops>
struct hkMapBase {
    unsigned int insert(hkMemoryAllocator& alloc, K key, V value);
    void* storage; int size; int cap;
};
typedef hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> > hkPointerMapBase;

struct FreeLink { FreeLink* next; };

class hkFreeList {
public:
    FreeLink* m_free;
    unsigned __int64 m_elementSize;
    char pad10[0x30];
    char* m_top;
    char* m_blockEnd;
    char pad58[0x18];
    unsigned __int64 m_numFreeElements;
protected:
    void* addSpace();
public:
    void* allocate()
    {
        FreeLink* p = m_free;
        if (p)
        {
            --m_numFreeElements;
            m_free = p->next;
            return p;
        }
        char* top = m_top;
        if (top >= m_blockEnd)
            return addSpace();
        --m_numFreeElements;
        m_top = top + m_elementSize;
        return top;
    }
};

class hkMemoryTracker { public: virtual ~hkMemoryTracker(); };

class hkDefaultMemoryTracker : public hkMemoryTracker {
public:
    struct ClassAlloc {
        const char* m_typeName;
        unsigned __int64 m_size;
        void* m_ptr;
        int m_flags;
    };
protected:
    ClassAlloc* _addClassAlloc(const char* typeName, unsigned __int64 size, void* ptr, int flags);
public:
    bool m_trackingEnabled;
    char pad10[0x10];
    hkPointerMapBase m_createdMap;
    hkFreeList m_classAllocFreeList;
    hkPointerMapBase m_classAllocMap;
    char pad_b0[0x20];
    char m_criticalSection[0x28];
};

// src: PC_PDB_2019 0x141ac3b20
hkDefaultMemoryTracker::ClassAlloc* hkDefaultMemoryTracker::_addClassAlloc(const char* typeName, unsigned __int64 size, void* ptr, int flags)
{
    if (!ptr)
        return 0;
    EnterCriticalSection(m_criticalSection);
    ClassAlloc* alloc = (ClassAlloc*)m_classAllocFreeList.allocate();
    alloc->m_typeName = typeName;
    alloc->m_size = size;
    alloc->m_ptr = ptr;
    alloc->m_flags = flags;
    m_classAllocMap.insert(*hkDefaultMemoryTrackerAllocator_s_allocator, (unsigned __int64)ptr, (unsigned __int64)alloc);
    if (m_trackingEnabled)
        m_createdMap.insert(*hkDefaultMemoryTrackerAllocator_s_allocator, (unsigned __int64)ptr, (unsigned __int64)alloc);
    LeaveCriticalSection(m_criticalSection);
    return alloc;
}
}   // namespace ns_hkDefaultMemoryTracker_addClassAlloc

// @f4 0x141ac3c20
namespace ns_hkDefaultMemoryTracker_removeClassAlloc {
class hkDefaultMemoryTracker;
class hkDefaultMemoryTracker {
protected:
    void _removeClassAlloc(void * ptr);
};

extern uint8_t * hkDefaultMemoryTrackerAllocator_s_allocator;
uint8_t * hkMapBase_findKey_u_int64(uint8_t *, uint64_t);
uint32_t hkMapBase_insert_hkMemoryAllocator_u_int64_u_int64(uint8_t *, uint8_t *, uint64_t, uint64_t);
void hkMapBase_remove_hkMap(uint8_t *, uint8_t *);
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(uint8_t *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(uint8_t *);

// src: PC_PDB_2019 0x141ac3c20
void hkDefaultMemoryTracker::_removeClassAlloc(void * ptr)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)ptr;
    uint64_t *v1;
    uint8_t *v2;

    if (a1 != (uint8_t *)0x0) {
        EnterCriticalSection((uint8_t *)(self + 0xd0));
        v2 = hkMapBase_findKey_u_int64((uint8_t *)(self + 0xa0),(uint64_t)a1);
        if ((int)v2 <= *(int *)(self + 0xac)) {
            v1 = *(uint64_t **)(*(int64_t *)(self + 0xa0) + 8 + (int64_t)(int)v2 * 0x10);
            *(int64_t *)(self + 0x98) = *(int64_t *)(self + 0x98) + 1;
            *v1 = *(uint64_t *)(self + 0x30);
            *(uint64_t **)(self + 0x30) = v1;
            hkMapBase_remove_hkMap((uint8_t *)(self + 0xa0),v2);
            if (v1 == *(uint64_t **)(self + 200)) {
                *(uint64_t *)(self + 200) = 0;
            }
        }
        if (self[8] != (uint8_t)0x0) {
            v2 = hkMapBase_findKey_u_int64((uint8_t *)(self + 0x20),(uint64_t)a1);
            if (!((int)v2 > *(int *)(self + 0x2c))) {
                hkMapBase_remove_hkMap((uint8_t *)(self + 0x20),v2);
            }
            else {
                hkMapBase_insert_hkMemoryAllocator_u_int64_u_int64((uint8_t *)(self + 0x10),hkDefaultMemoryTrackerAllocator_s_allocator,(uint64_t)a1,1);
            }
        }
        LeaveCriticalSection((uint8_t *)(self + 0xd0));
    }
    return;
}
}   // namespace ns_hkDefaultMemoryTracker_removeClassAlloc

// @f4 0x141ac3d80
namespace ns_hkCachedHashMap_ctor {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern int64_t * hkDefaultMemoryTrackerAllocator_s_allocator;
extern void hkString_memSet(uint64_t, uint64_t, uint64_t);

uint64_t * hkCachedHashMap_ctor(uint64_t *argument1)
{
  uint64_t value1;

  value1 = ((Callback2R)(*(uint64_t *)(*hkDefaultMemoryTrackerAllocator_s_allocator + 8)))((uint64_t)(hkDefaultMemoryTrackerAllocator_s_allocator), (uint64_t)(0x180));
  *argument1 = value1;
  hkString_memSet((uint64_t)(value1), (uint64_t)(0xff), (uint64_t)(0x180));
  *(uint32_t *)(argument1 + 1) = 0;
  *(uint32_t *)((int64_t)argument1 + 0xc) = 0xf;
  return argument1;
}
}   // namespace ns_hkCachedHashMap_ctor

// @f4 0x141ac3dd0
namespace ns_hkMap_ctor_hkDefaultMemoryTracker {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};

extern void* hkDefaultMemoryTrackerAllocator_s_allocator;
void hkMapBase_reserve_hkMap(Object*, void*, int);

void* hkMap_ctor_hkDefaultMemoryTracker(Object* apArg1, int apArg2)
{
    apArg1->mc = 0xffffffff;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    if (apArg2 != 0)
    {
        hkMapBase_reserve_hkMap(apArg1, hkDefaultMemoryTrackerAllocator_s_allocator, apArg2);
    }
    return apArg1;
}
}   // namespace ns_hkMap_ctor_hkDefaultMemoryTracker

// @f4 0x141ac3e50
namespace ns_hkStringMap_ctor_hkDefaultMemoryTracker {
// src: PC_PDB_2019 0x141ac3e50

class hkStringMapOperations {
};

extern void hkCachedHashMap_ctor(void* self, hkStringMapOperations operations);

void* hkStringMap_ctor_hkDefaultMemoryTracker(void* self) {
    hkCachedHashMap_ctor(self, hkStringMapOperations());
    return self;
}
}   // namespace ns_hkStringMap_ctor_hkDefaultMemoryTracker

// @f4 0x141ac3e70
namespace ns_hkCachedHashMap_dtor {
struct Item
{
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

struct Manager
{
    void** vtable;
};

extern Manager* hkDefaultMemoryTrackerAllocator_s_allocator;

void hkCachedHashMap_dtor(Item* item)
{
    Manager* manager = hkDefaultMemoryTrackerAllocator_s_allocator;
    void** vtable = manager->vtable;
    uint32_t count = item->unk0c + 1;
    uint32_t size = (count + count * 2) * 8;
    ((void (*)(Manager*, void*, uint32_t))vtable[2])(manager, item->unk00, size);
}
}   // namespace ns_hkCachedHashMap_dtor

// @f4 0x141ac3ea0
namespace ns_hkMap_dtor_hkDefaultMemoryTracker {
extern void* hkDefaultMemoryTrackerAllocator_s_allocator;
void hkMapBase_dtor_hkMap(void*);
void hkMapBase_clearAndDeallocate_hkMap(void*, void*);

void hkMap_dtor_hkDefaultMemoryTracker(void* apArg1)
{
    hkMapBase_clearAndDeallocate_hkMap(apArg1, hkDefaultMemoryTrackerAllocator_s_allocator);
    hkMapBase_dtor_hkMap(apArg1);
}
}   // namespace ns_hkMap_dtor_hkDefaultMemoryTracker

// @f4 0x141ac3ed0
namespace ns_hkPointerMap_void_int_hkDefaultMemoryTrackerAllocator_dtor {
extern void* hkDefaultMemoryTrackerAllocator_s_allocator;
void hkMapBase_dtor_hkMap(void*);
void hkMapBase_clearAndDeallocate_hkMap(void*, void*);

void hkPointerMap_void_int_hkDefaultMemoryTrackerAllocator_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate_hkMap(apArg1, hkDefaultMemoryTrackerAllocator_s_allocator);
    hkMapBase_dtor_hkMap(apArg1);
}
}   // namespace ns_hkPointerMap_void_int_hkDefaultMemoryTrackerAllocator_dtor

// @f4 0x141ac3f00
namespace ns_hkPointerMap_dtor_hkDefaultMemoryTracker {
extern void* hkDefaultMemoryTrackerAllocator_s_allocator;
void hkMapBase_dtor_hkMap(void*);
void hkMapBase_clearAndDeallocate_hkMap(void*, void*);

void hkPointerMap_dtor_hkDefaultMemoryTracker(void* apArg1)
{
    hkMapBase_clearAndDeallocate_hkMap(apArg1, hkDefaultMemoryTrackerAllocator_s_allocator);
    hkMapBase_dtor_hkMap(apArg1);
}
}   // namespace ns_hkPointerMap_dtor_hkDefaultMemoryTracker

// @f4 0x141ac3f40
namespace ns_hkDefaultMemoryTracker_dtor {
extern uint8_t hkMemoryTracker_vftable[];
extern uint64_t hkDefaultMemoryTrackerAllocator_s_allocator;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void *);
extern void hkMapBase_dtor_hkMap(uint64_t);
extern void hkMapBase_clearAndDeallocate_hkMap(uint64_t, uint64_t);
extern void hkFreeList_freeAllMemory(uint64_t);
extern void hkCachedHashMap_dtor(uint64_t);

void hkDefaultMemoryTracker_dtor(uint64_t *argument1)
{
  DeleteCriticalSection((void *)(argument1 + 0x1a));
  hkCachedHashMap_dtor((uint64_t)(argument1 + 0x16));
  hkMapBase_clearAndDeallocate_hkMap((uint64_t)(argument1 + 0x14), (uint64_t)(hkDefaultMemoryTrackerAllocator_s_allocator));
  hkMapBase_dtor_hkMap((uint64_t)(argument1 + 0x14));
  hkFreeList_freeAllMemory((uint64_t)(argument1 + 6));
  hkMapBase_clearAndDeallocate_hkMap((uint64_t)(argument1 + 4), (uint64_t)(hkDefaultMemoryTrackerAllocator_s_allocator));
  hkMapBase_dtor_hkMap((uint64_t)(argument1 + 4));
  hkMapBase_clearAndDeallocate_hkMap((uint64_t)(argument1 + 2), (uint64_t)(hkDefaultMemoryTrackerAllocator_s_allocator));
  hkMapBase_dtor_hkMap((uint64_t)(argument1 + 2));
  *argument1 = reinterpret_cast<uint64_t>(hkMemoryTracker_vftable);
  return;
}
}   // namespace ns_hkDefaultMemoryTracker_dtor

// @f4 0x141ac3fe0
namespace ns_hkCachedHashMap_operator_new_hkDefaultMemoryTracker {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkCachedHashMap_operator_new_hkDefaultMemoryTracker(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x18));
  return;
}
}   // namespace ns_hkCachedHashMap_operator_new_hkDefaultMemoryTracker

// @f4 0x142aeb280
namespace ns_init_hkDefaultMemoryTrackerClass {
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkDefaultMemoryTrackerClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hkDefaultMemoryTrackerClass()
{
    hkClass_ctor(hkDefaultMemoryTrackerClass, "hkDefaultMemoryTracker", hkReferencedObjectClass_2, 248, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkDefaultMemoryTrackerClass
