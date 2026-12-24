// Functions of bsmain/BSPortalGraph in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <windows.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <math.h>
#include "NiPoint3.h"

// @f4 0x141cbbd80
namespace ns_BSPortalGraphEntry_dtor {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0;
    uint8_t pad8[0x8];
    void* m10;
    void* m18;
    uint8_t pad20[0x8];
    int m28;
    uint8_t pad2c[0x4];
    Object4* m30;
    uint8_t pad38[0x8];
    unsigned char m40;
    uint8_t pad41[0x27];
    unsigned char m68;
    uint8_t pad69[0xd7];
    int m140;
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

extern int NiRefObject_ms_uiObjects;
extern unsigned char NiRefObject_vftable[];
extern unsigned char BSPortalGraphEntry_vftable[];
void BSTArrayHeapAllocator_Deallocate(void*);
void BSPortalGraphEntry_ClearVisibility(void*);
void BSTArray_NiPointer_BSMultiBoundRoom_BSTArrayHeapAllocator_dtor(void*);
void BSTScatterTableBase_dtor_BSPortalGraph(void*);
void BSCompoundFrustum_dtor(void*);

void BSPortalGraphEntry_dtor(Object* apArg1)
{
    Object* thisPtr = apArg1;
    void* vt0 = BSPortalGraphEntry_vftable;
    thisPtr->m0 = vt0;
    BSPortalGraphEntry_ClearVisibility(thisPtr);
    Object2* value10 = (Object2*)thisPtr->m18;
    if (value10 != 0)
    {
        Object2* value8 = value10;
        if (thisPtr->m28 != 0)
        {
            uint64_t count = (uint32_t)thisPtr->m28;
            do
            {
                Object3* ptr = value8->m0;
                if (ptr != 0)
                {
                    long refCount = _InterlockedDecrement((long*)&ptr->m8);
                    if (refCount == 0)
                    {
                        ptr->vf1();
                    }
                }
                value8 = (Object2*)((uint8_t*)value8 + 8);
                --count;
            } while (count != 0);
        }
        BSTArrayHeapAllocator_Deallocate(&thisPtr->m18);
        thisPtr->m28 = 0;
    }
    Object4* root = thisPtr->m30;
    if (root != 0)
    {
        thisPtr->m30 = 0;
        long refCount = _InterlockedDecrement((long*)&root->m8);
        if (refCount == 0)
        {
            root->vf1();
        }
    }
    thisPtr->m10 = 0;
    thisPtr->m140 = 0;
    BSCompoundFrustum_dtor(&thisPtr->m68);
    BSTScatterTableBase_dtor_BSPortalGraph(&thisPtr->m40);
    Object4* root2 = thisPtr->m30;
    if (root2 != 0)
    {
        long refCount = _InterlockedDecrement((long*)&root2->m8);
        if (refCount == 0)
        {
            root2->vf1();
        }
    }
    BSTArray_NiPointer_BSMultiBoundRoom_BSTArrayHeapAllocator_dtor(&thisPtr->m18);
    void* vt1 = NiRefObject_vftable;
    thisPtr->m0 = vt1;
    _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
}
}   // namespace ns_BSPortalGraphEntry_dtor

// @f4 0x141cbbe70
namespace ns_BSPortalGraphEntry_SetRoomRoot {
// A reference-counted object that frees itself.  src: reasoned name
struct RefObject {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x30.  src: reasoned name
struct Holder {
    char unknown000[0x30];
    RefObject* object;

    void BSPortalGraphEntry_SetRoomRoot(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
void Holder::BSPortalGraphEntry_SetRoomRoot(RefObject* other)
{
    RefObject* old = object;
    if (old != other) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace ns_BSPortalGraphEntry_SetRoomRoot

// @f4 0x141cbbeb0
namespace ns_BSPortalGraphEntry_ResetRoomAccumList {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;   // 0x08
};

class BSMultiBoundRoom;

class BSPortalGraphEntry
{
public:
    void ResetRoomAccumList();

    char pad00[0x18];
    NiRefObject** roomData;       // 0x18
    uint32_t roomCapacity;        // 0x20
    uint32_t pad24;
    uint32_t roomCount;           // 0x28
};

// src: PC_PDB_2019 0x141cbbeb0
void BSPortalGraphEntry::ResetRoomAccumList()
{
    NiRefObject** data = roomData;
    if (data)
    {
        uint32_t size = roomCount;
        if (size != 0)
        {
            uint64_t count = size;
            NiRefObject** it = data;
            do
            {
                NiRefObject* room = *it;
                if (room && AtomicDecrement(&room->refCount) == 0)
                    room->DeleteThis();
                ++it;
            } while (--count != 0);
        }
        roomCount = 0;
    }
}
}   // namespace ns_BSPortalGraphEntry_ResetRoomAccumList

// @f4 0x141cbbf10
namespace ns_BSPortalGraphEntry_AddRoomToAccumList {
extern void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern unsigned int BSTArrayBase_AddUninitialized(void* array, void* functor, unsigned int capacity, unsigned int elemSize);

class BSMultiBoundRoom {
public:
    virtual void vf0() throw();
    virtual void DeleteThis() throw();
    volatile long m_uiRefCount;
};

struct RoomArray {
    void* data;
    unsigned int capacity;
    unsigned int pad;
    unsigned int size;
};

class BSPortalGraphEntry {
    char pad0[0x18];
    RoomArray lMultiBoundRoomAccumList;
public:
    void AddRoomToAccumList(BSMultiBoundRoom* apRoom) throw();
};

static inline void incRef(BSMultiBoundRoom* p) throw()
{
    if (p) _InterlockedIncrement(&p->m_uiRefCount);
}

static inline void decRef(BSMultiBoundRoom* p) throw()
{
    if (p) {
        long count0 = _InterlockedDecrement(&p->m_uiRefCount);
        if (count0 == 0)
            p->DeleteThis();
    }
}

// src: PC_PDB_2019 0x141cbbf10
void BSPortalGraphEntry::AddRoomToAccumList(BSMultiBoundRoom* apRoom) throw()
{
    RoomArray* arr = &lMultiBoundRoomAccumList;
    unsigned int n = arr->size;
    unsigned int found = 0xffffffff;
    unsigned int i = 0;

    if (n != 0) {
        do {
            if (found != 0xffffffff) break;
            BSMultiBoundRoom** p = (BSMultiBoundRoom**)arr->data;
            if (p[i] == apRoom) found = i;
            ++i;
        } while (i < n);
        if (found != 0xffffffff) return;
    }

    incRef(apRoom);

    void* functor[2];
    functor[0] = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor[1] = arr;
    unsigned int idx = BSTArrayBase_AddUninitialized((char*)arr + 0x10, functor, arr->capacity, 8);
    BSMultiBoundRoom** slot = (BSMultiBoundRoom**)arr->data + idx;
    if (slot) {
        *slot = apRoom;
        incRef(apRoom);
        *slot = apRoom;
    }
    decRef(apRoom);
}
}   // namespace ns_BSPortalGraphEntry_AddRoomToAccumList

// @f4 0x141cbbfd0
namespace ns_BSPortalGraphEntry_ClearVisibility {
extern "C" unsigned char VisMapLock[];
extern "C" long _InterlockedDecrement(volatile long* value);

void BSReadWriteLock_LockForWrite(void* lock);    // BSReadWriteLock::LockForWrite
void BSReadWriteLock_UnlockWrite(void* lock);    // BSReadWriteLock::UnlockWrite
void BSCompoundFrustum_Free(void* frustum); // BSCompoundFrustum::Free

struct BSCompoundFrustum;

// Entry of the visibility scatter table: key, value, then the collision link.
struct VisibilityEntry
{
    const void* pKey;
    BSCompoundFrustum* pValue;
    VisibilityEntry* pNext;
};

struct VisibilityMap
{
    char gap0;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    VisibilityEntry* pTerminator;
    char gap18;
    char reserved[7];
    VisibilityEntry* pTable;
};

struct BSMultiBoundRoom
{
    void** pVtable;
    volatile long m_uiRefCount;
};

struct RoomPointer
{
    BSMultiBoundRoom* m_pObject;
};

struct BSPortalGraphEntry
{
    char base[0x30];
    RoomPointer spMultiBoundRoomRoot;
    char gap38[0x04];
    VisibilityMap kVisibilityMap;
};

// BSPortalGraphEntry::ClearVisibility  // src: PDB 1.10.155
void BSPortalGraphEntry_ClearVisibility(BSPortalGraphEntry* entry)
{
    int count;
    BSMultiBoundRoom* room;
    VisibilityEntry** p_pNext;
    VisibilityEntry* pTable = nullptr;
    int uiSize;

    BSReadWriteLock_LockForWrite(VisMapLock);

    pTable = entry->kVisibilityMap.pTable;
    if (pTable != nullptr)
    {
        uiSize = entry->kVisibilityMap.uiSize;
        if (uiSize != 0)
        {
            p_pNext = &pTable->pNext;
            do
            {
                --uiSize;
                if (*p_pNext != nullptr)
                {
                    BSCompoundFrustum_Free(*(BSCompoundFrustum**)(p_pNext - 1));
                    *p_pNext = nullptr;
                }
                p_pNext += 3;
            } while (uiSize != 0);
        }
    }
    else
    {
        entry->kVisibilityMap.uiSize = 0;
    }

    count = entry->kVisibilityMap.uiSize;
    entry->kVisibilityMap.uiFree = count;
    entry->kVisibilityMap.uiLastFree = count;
    BSReadWriteLock_UnlockWrite(VisMapLock);

    room = entry->spMultiBoundRoomRoot.m_pObject;
    if (room != nullptr)
    {
        entry->spMultiBoundRoomRoot.m_pObject = nullptr;
        long remaining = _InterlockedDecrement(&room->m_uiRefCount);
        if (remaining == 0)
        {
            void** vtable = (void**)room->pVtable;
            ((void(__fastcall*)(BSMultiBoundRoom*))vtable[1])(room);
        }
    }
}
}   // namespace ns_BSPortalGraphEntry_ClearVisibility
