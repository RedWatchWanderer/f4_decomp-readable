// Functions of bsmain/BSPortalGraph in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <windows.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <math.h>
#include "NiPoint3.h"
#include <atomic>
#include <stdint.h>
#include "BSTArray.h"
#include "NiRefObject.h"
#include <emmintrin.h>
#include <new>
#include "BSFixedString.h"
#include "NiObject.h"
#include "Setting.h"
#include "shared/HashMap.h"
#include "shared/OwnedObject.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/RefBase.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableEntry.h"
#include "shared/TableEntry.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "shared/BSTArrayIterator.h"
#include "NiObjectNET.h"
#include "types/BSMultiBoundRoom.h"
#include "types/NiNode.h"
#include "types/BSPortal.h"
#include "types/BSOcclusionShape.h"
#include "enums/BSContainer.h"
#include "layout/NiPointer_BSMultiBoundRoom.h"

template <class L, class R> struct ArrayEqualFunctor;

// @f4 0x141cbbd80  bsmain/BSPortalGraph.cpp:45
namespace ns_BSPortalGraphEntry_dtor {
struct BSPortalGraphEntry;
struct Object2;
struct NiRefObject;
struct BSMultiBoundRoom;

class BSPortalGraph;
struct BSPortalGraphEntry
{
    void* m0;
    uint8_t pad8[0x8];
    BSPortalGraph* pPortalGraph;
    void* lMultiBoundRoomAccumList_pBuffer;
    uint8_t pad20[0x8];
    int lMultiBoundRoomAccumList_iSize;
    uint8_t pad2c[0x4];
    BSMultiBoundRoom* spMultiBoundRoomRoot;
    uint8_t pad38[0x8];
    unsigned char m40;
    uint8_t pad41[0x27];
    unsigned char m68;
    uint8_t pad69[0xd7];
    int uiWorldID;
};

struct Object2
{
    NiRefObject* m0;
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

struct BSMultiBoundRoom
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

extern int NiRefObject_ms_uiObjects;
extern unsigned char NiRefObject_vftable[];
extern unsigned char BSPortalGraphEntry_vftable[];
void BSTArrayHeapAllocator_Deallocate(void*);
void BSPortalGraphEntry_ClearVisibility(void*);
void BSTArray_NiPointer_BSMultiBoundRoom_BSTArrayHeapAllocator_dtor(void*);
void BSTScatterTableBase_dtor_BSCompoundFrustum(void*);
void BSCompoundFrustum_dtor(void*);

void BSPortalGraphEntry_dtor(BSPortalGraphEntry* apArg1)
{
    BSPortalGraphEntry* thisPtr = apArg1;
    void* vt0 = BSPortalGraphEntry_vftable;
    thisPtr->m0 = vt0;
    BSPortalGraphEntry_ClearVisibility(thisPtr);
    Object2* value10 = (Object2*)thisPtr->lMultiBoundRoomAccumList_pBuffer;
    if (value10 != 0)
    {
        Object2* value8 = value10;
        if (thisPtr->lMultiBoundRoomAccumList_iSize != 0)
        {
            uint64_t count = (uint32_t)thisPtr->lMultiBoundRoomAccumList_iSize;
            do
            {
                NiRefObject* ptr = value8->m0;
                if (ptr != 0)
                {
                    long refCount = _InterlockedDecrement((long*)&ptr->m_uiRefCount);
                    if (refCount == 0)
                    {
                        ptr->DeleteThis();
                    }
                }
                value8 = (Object2*)((uint8_t*)value8 + 8);
                --count;
            } while (count != 0);
        }
        BSTArrayHeapAllocator_Deallocate(&thisPtr->lMultiBoundRoomAccumList_pBuffer);
        thisPtr->lMultiBoundRoomAccumList_iSize = 0;
    }
    BSMultiBoundRoom* root = thisPtr->spMultiBoundRoomRoot;
    if (root != 0)
    {
        thisPtr->spMultiBoundRoomRoot = 0;
        long refCount = _InterlockedDecrement((long*)&root->m_uiRefCount);
        if (refCount == 0)
        {
            root->DeleteThis();
        }
    }
    thisPtr->pPortalGraph = 0;
    thisPtr->uiWorldID = 0;
    BSCompoundFrustum_dtor(&thisPtr->m68);
    BSTScatterTableBase_dtor_BSCompoundFrustum(&thisPtr->m40);
    BSMultiBoundRoom* root2 = thisPtr->spMultiBoundRoomRoot;
    if (root2 != 0)
    {
        long refCount = _InterlockedDecrement((long*)&root2->m_uiRefCount);
        if (refCount == 0)
        {
            root2->DeleteThis();
        }
    }
    BSTArray_NiPointer_BSMultiBoundRoom_BSTArrayHeapAllocator_dtor(&thisPtr->lMultiBoundRoomAccumList_pBuffer);
    void* vt1 = NiRefObject_vftable;
    thisPtr->m0 = vt1;
    _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
}
}   // namespace ns_BSPortalGraphEntry_dtor

// @f4 0x141cbbe70  bsmain/BSPortalGraph.cpp:178
namespace ns_BSPortalGraphEntry_SetRoomRoot {
// A reference-counted object that frees itself.  src: reasoned name
struct BSMultiBoundRoom {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long m_uiRefCount;
};

// An object holding a counted pointer at +0x30.  src: reasoned name
struct BSPortalGraphEntry {
    char unknown000[0x30];
    BSMultiBoundRoom* spMultiBoundRoomRoot;

    void BSPortalGraphEntry_SetRoomRoot(BSMultiBoundRoom* other);
};

// Takes a reference to the new object and releases the old one.
void BSPortalGraphEntry::BSPortalGraphEntry_SetRoomRoot(BSMultiBoundRoom* apRoom)
{
    BSMultiBoundRoom* old = spMultiBoundRoomRoot;
    if (old != apRoom) {
        if (apRoom)
            _InterlockedIncrement(&apRoom->m_uiRefCount);
        spMultiBoundRoomRoot = apRoom;
        if (old && _InterlockedDecrement(&old->m_uiRefCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace ns_BSPortalGraphEntry_SetRoomRoot

// @f4 0x141cbbeb0  bsmain/BSPortalGraph.cpp:184
namespace ns_BSPortalGraphEntry_ResetRoomAccumList {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;   // 0x08
};


class BSPortalGraphEntry
{
public:
    void ResetRoomAccumList();

    char pad00[0x18];
    NiRefObject** lMultiBoundRoomAccumList_pBuffer;       // 0x18
    uint32_t lMultiBoundRoomAccumList_iAllocSize;        // 0x20
    uint32_t pad24;
    uint32_t lMultiBoundRoomAccumList_iSize;           // 0x28
};

// src: PC_PDB_2019 0x141cbbeb0
void BSPortalGraphEntry::ResetRoomAccumList()
{
    NiRefObject** data = lMultiBoundRoomAccumList_pBuffer;
    if (data)
    {
        uint32_t size = lMultiBoundRoomAccumList_iSize;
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
        lMultiBoundRoomAccumList_iSize = 0;
    }
}
}   // namespace ns_BSPortalGraphEntry_ResetRoomAccumList

// @f4 0x141cbbf10  bsmain/BSPortalGraph.cpp:161
namespace ns_BSPortalGraphEntry_AddRoomToAccumList {
extern void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern unsigned int BSTArrayBase_AddUninitialized(void* array, void* functor, unsigned int capacity, unsigned int elemSize);

class BSMultiBoundRoom {
public:
    virtual void vf0() throw();
    virtual void DeleteThis() throw();
    volatile long m_uiRefCount;
};

struct BSTArray_NiPointer_BSMultiBoundRoom {
    void* pBuffer;
    unsigned int iAllocSize;
    unsigned int pad;
    unsigned int iSize;
};

class BSPortalGraphEntry {
    char pad0[0x18];
    BSTArray_NiPointer_BSMultiBoundRoom lMultiBoundRoomAccumList;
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
    BSTArray_NiPointer_BSMultiBoundRoom* arr = &lMultiBoundRoomAccumList;
    unsigned int n = arr->iSize;
    unsigned int found = 0xffffffff;
    unsigned int i = 0;

    if (n != 0) {
        do {
            if (found != 0xffffffff) break;
            BSMultiBoundRoom** p = (BSMultiBoundRoom**)arr->pBuffer;
            if (p[i] == apRoom) found = i;
            ++i;
        } while (i < n);
        if (found != 0xffffffff) return;
    }

    incRef(apRoom);

    void* functor[2];
    functor[0] = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor[1] = arr;
    unsigned int idx = BSTArrayBase_AddUninitialized((char*)arr + 0x10, functor, arr->iAllocSize, 8);
    BSMultiBoundRoom** slot = (BSMultiBoundRoom**)arr->pBuffer + idx;
    if (slot) {
        *slot = apRoom;
        incRef(apRoom);
        *slot = apRoom;
    }
    decRef(apRoom);
}
}   // namespace ns_BSPortalGraphEntry_AddRoomToAccumList

// @f4 0x141cbbfd0  bsmain/BSPortalGraph.cpp:149
namespace ns_BSPortalGraphEntry_ClearVisibility {
extern "C" unsigned char VisMapLock[];
extern "C" long _InterlockedDecrement(volatile long* value);

void BSReadWriteLock_LockForWrite(void* lock);    // BSReadWriteLock::LockForWrite
void BSReadWriteLock_UnlockWrite(void* lock);    // BSReadWriteLock::UnlockWrite
void BSCompoundFrustum_Free(void* frustum); // BSCompoundFrustum::Free

struct BSCompoundFrustum;

// Entry of the visibility scatter table: key, value, then the collision link.
struct BSTScatterTableEntry_void_ptr_BSCompoundFrustum_ptr
{
    const void* Key;
    BSCompoundFrustum* Value;
    BSTScatterTableEntry_void_ptr_BSCompoundFrustum_ptr* pNext;
};

struct BSTDefaultScatterTable_void_ptr_BSCompoundFrustum_ptr
{
    char gap0;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    BSTScatterTableEntry_void_ptr_BSCompoundFrustum_ptr* pTerminator;
    char gap18;
    char reserved[7];
    BSTScatterTableEntry_void_ptr_BSCompoundFrustum_ptr* pTable;
};

struct BSMultiBoundRoom
{
    void** pVtable;
    volatile long m_uiRefCount;
};

struct NiPointer_BSMultiBoundRoom
{
    BSMultiBoundRoom* m_pObject;
};

struct BSPortalGraphEntry
{
    char base[0x30];
    NiPointer_BSMultiBoundRoom spMultiBoundRoomRoot;
    char gap38[0x04];
    BSTDefaultScatterTable_void_ptr_BSCompoundFrustum_ptr kVisibilityMap;
    void ClearVisibility();
};

// BSPortalGraphEntry::ClearVisibility  // src: PDB 1.10.155
void BSPortalGraphEntry::ClearVisibility()
{
    int count;
    BSMultiBoundRoom* room;
    BSTScatterTableEntry_void_ptr_BSCompoundFrustum_ptr** p_pNext;
    BSTScatterTableEntry_void_ptr_BSCompoundFrustum_ptr* pTable = nullptr;
    int uiSize;

    BSReadWriteLock_LockForWrite(VisMapLock);

    pTable = kVisibilityMap.pTable;
    if (pTable != nullptr)
    {
        uiSize = kVisibilityMap.uiSize;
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
        kVisibilityMap.uiSize = 0;
    }

    count = kVisibilityMap.uiSize;
    kVisibilityMap.uiFree = count;
    kVisibilityMap.uiLastFree = count;
    BSReadWriteLock_UnlockWrite(VisMapLock);

    room = spMultiBoundRoomRoot.m_pObject;
    if (room != nullptr)
    {
        spMultiBoundRoomRoot.m_pObject = nullptr;
        long remaining = _InterlockedDecrement(&room->m_uiRefCount);
        if (remaining == 0)
        {
            void** vtable = room->pVtable;
            ((void(__fastcall*)(BSMultiBoundRoom*))vtable[1])(room);
        }
    }
}
}   // namespace ns_BSPortalGraphEntry_ClearVisibility

// @f4 0x141cbc080  bsmain/BSPortalGraph.cpp:170
namespace ns_BSPortalGraphEntry_SetPortalGraph {
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

void BSPortalGraphEntry_SetPortalGraph(uint64_t self, uint64_t apPortalGraph)
{
    *reinterpret_cast<uint64_t*>(self + 0x10) = apPortalGraph;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x30);
    if (value2 == 0) {
        return;
    }
    *reinterpret_cast<uint64_t*>(self + 0x30) = 0;
    const uint32_t atomicValue4 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value2 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue4 != 0) {
        return;
    }
    reinterpret_cast<NiRefObject*>(value2)->DeleteThis();
    return;
}
}   // namespace ns_BSPortalGraphEntry_SetPortalGraph

// @f4 0x141cbc1f0  bsmain/BSPortalGraph.cpp:98
namespace ns_BSPortalGraphEntry_AddVisibilityToMap {
struct BSCompoundFrustum;

struct Map
{
    uint8_t pad0[0x20];
    void* pTable;
};

void BSCRC32_GenerateCRC_uint64(void*, uint64_t, int);
void BSReadWriteLock_LockForWrite(void*);
__declspec(noalias) void BSReadWriteLock_UnlockWrite(void* __restrict);
unsigned char BSTScatterTableKernel_SetAt_BSCompoundFrustum_NoOpPreviousValueFunctor(void*, void*, int, void*, void*, void*);
void BSTScatterTableBase_Rehash_BSCompoundFrustum(void*);
extern void* VisMapLock;

class BSPortalGraphEntry
{
public:
    void AddVisibilityToMap(void* apSpace, BSCompoundFrustum* apCompoundFrustum);
};

void BSPortalGraphEntry::AddVisibilityToMap(void* apSpace, BSCompoundFrustum* apCompoundFrustum)
{
    {
        uint32_t crc;
        uint8_t scratch;
    uint64_t space = (uint64_t)(uintptr_t)apSpace;
    BSReadWriteLock_LockForWrite(&VisMapLock);
    Map* map = (Map*)(this + 0x40);
    BSCRC32_GenerateCRC_uint64(&crc, space, 0);
    uint32_t hash = crc;
    void* entries = map->pTable;
    if (!BSTScatterTableKernel_SetAt_BSCompoundFrustum_NoOpPreviousValueFunctor(map, entries, hash, &apSpace, &apCompoundFrustum, &scratch))
    {
        do
        {
            BSTScatterTableBase_Rehash_BSCompoundFrustum(map);
        } while (!BSTScatterTableKernel_SetAt_BSCompoundFrustum_NoOpPreviousValueFunctor(map, map->pTable, hash, &apSpace, &apCompoundFrustum, &scratch));
    }
    }
    return BSReadWriteLock_UnlockWrite(&VisMapLock);
}
}   // namespace ns_BSPortalGraphEntry_AddVisibilityToMap

// @f4 0x141cbc2b0  bsmain/BSPortalGraph.cpp:109
namespace ns_BSPortalGraphEntry_GetVisibilityFromMap {
struct BSPortalGraphEntry;

void BSCRC32_GenerateCRC_uint64(unsigned int*, unsigned __int64, unsigned int);

struct HashEntry0
{
	unsigned __int64 Key;
	unsigned __int64 value;
	HashEntry0* pNext;
};

struct BSTHashMap_void_ptr_BSCompoundFrustum_ptr_BSTDefaultScatterTable
{
	char pad00[0xc];
	unsigned int uiSize;
	char pad10[0x8];
	HashEntry0* pTerminator;
	char pad20[0x8];
	HashEntry0* pTable;
};

struct HashIter0
{
	HashEntry0* entry;
	bool operator!=(const HashIter0& aOther) const { return entry != aOther.entry; }
	HashEntry0* operator->() const { return entry; }
};

inline HashIter0 Find(BSTHashMap_void_ptr_BSCompoundFrustum_ptr_BSTDefaultScatterTable& aTable, const unsigned __int64& arKey)
{
	unsigned int hash;
	BSCRC32_GenerateCRC_uint64(&hash, arKey, 0);
	HashEntry0* result = 0;
	if (aTable.pTable)
	{
		HashEntry0* entry = &aTable.pTable[hash & (aTable.uiSize - 1)];
		if (entry && entry->pNext)
		{
			do
			{
				if (entry->Key == arKey)
				{
					result = entry;
					break;
				}
				entry = entry->pNext;
			} while (entry && entry != aTable.pTerminator);
		}
	}
	HashIter0 it = { result };
	return it;
}

inline bool Get(BSTHashMap_void_ptr_BSCompoundFrustum_ptr_BSTDefaultScatterTable& aTable, const unsigned __int64& arKey, unsigned __int64& arValue)
{
	HashIter0 it = Find(aTable, arKey);
	HashIter0 end = { 0 };
	const bool found = it != end;
	if (found)
		arValue = it->value;
	return found;
}

#pragma pack(push, 1)
struct BSPortalGraphEntry
{
	char pad00[0x38];
	BSTHashMap_void_ptr_BSCompoundFrustum_ptr_BSTDefaultScatterTable kVisibilityMap;
    unsigned __int64 GetVisibilityFromMap(unsigned __int64 auiArg1);
};
#pragma pack(pop)

extern char VisMapLock[];
void BSReadWriteLock_LockForRead(void*);
void BSReadWriteLock_UnlockRead(void*);

unsigned __int64 BSPortalGraphEntry::GetVisibilityFromMap(unsigned __int64 apSpace)
{
	BSReadWriteLock_LockForRead(VisMapLock);
	unsigned __int64 hv0;
	hv0 = 0;
	Get(kVisibilityMap, apSpace, hv0);
	BSReadWriteLock_UnlockRead(VisMapLock);
	return hv0;
}
}   // namespace ns_BSPortalGraphEntry_GetVisibilityFromMap

// @f4 0x141cbc360  bsmain/BSPortalGraph.cpp:122
namespace ns_BSPortalGraphEntry_RemoveVisibilityFromMap {
struct BSReadWriteLock {
    void BSReadWriteLock_LockForWrite() throw();     // LockForWrite
    void UnlockWrite() throw();

    uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};
extern BSReadWriteLock VisMapLock;

struct Value;
void BSCompoundFrustum_Free(Value* value) throw();
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const void* key, uint32_t seed) throw();

struct BSTScatterTableEntry_void_ptr_BSCompoundFrustum_ptr {
    const void* Key;            // 0x00
    Value* value;     // 0x08
    BSTScatterTableEntry_void_ptr_BSCompoundFrustum_ptr* pNext;      // 0x10
};

struct BSPortalGraphEntry {
    uint8_t pad00[0x44];
    uint32_t kVisibilityMap_uiSize;          // 0x44
    uint32_t kVisibilityMap_uiFree;              // 0x48
    uint32_t kVisibilityMap_uiLastFree;
    BSTScatterTableEntry_void_ptr_BSCompoundFrustum_ptr* kVisibilityMap_pTerminator;  // 0x50
    uint8_t pad58[8];
    BSTScatterTableEntry_void_ptr_BSCompoundFrustum_ptr* kVisibilityMap_pTable;   // 0x60

    void BSPortalGraphEntry_RemoveVisibilityFromMap(const void* key) throw();
};

void BSPortalGraphEntry::BSPortalGraphEntry_RemoveVisibilityFromMap(const void* apSpace) throw()
{
    Value* removed = 0;
    VisMapLock.BSReadWriteLock_LockForWrite();
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, apSpace, 0);
    if (kVisibilityMap_pTable) {
        BSTScatterTableEntry_void_ptr_BSCompoundFrustum_ptr* entry = &kVisibilityMap_pTable[(kVisibilityMap_uiSize - 1) & hash];
        if (entry->pNext) {
            BSTScatterTableEntry_void_ptr_BSCompoundFrustum_ptr* previous = 0;
            do {
                if (entry->Key == apSpace) {
                    BSTScatterTableEntry_void_ptr_BSCompoundFrustum_ptr* following = entry->pNext;
                    removed = entry->value;
                    if (following == kVisibilityMap_pTerminator) {
                        if (previous)
                            previous->pNext = kVisibilityMap_pTerminator;
                        entry->pNext = 0;
                    } else {
                        entry->pNext = 0;
                        memcpy_s(entry, sizeof(*entry), following, sizeof(*following));
                        following->pNext = 0;
                    }
                    ++kVisibilityMap_uiFree;
                    break;
                }
                previous = entry;
                entry = entry->pNext;
            } while (entry != kVisibilityMap_pTerminator);
        }
    }
    VisMapLock.UnlockWrite();
    if (removed)
        BSCompoundFrustum_Free(removed);
}
}   // namespace ns_BSPortalGraphEntry_RemoveVisibilityFromMap

// @f4 0x141cbc5b0  bsmain/BSPortalGraph.cpp:201
namespace ns_BSPortalGraph_dtor {
// Count of live reference-counted objects.
extern long NiRefObject_ms_uiObjects;

// src: RTTI (NiRefObject): a reference-counted object; DeleteThis is its second virtual function.
class NiRefObject
{
public:
	virtual ~NiRefObject() { _InterlockedDecrement(&NiRefObject_ms_uiObjects); }
	virtual void DeleteThis();

	uint32_t DecRefCount()
	{
		uint32_t count = _InterlockedDecrement(&m_uiRefCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	long m_uiRefCount;
};

inline void ReleaseRef(NiRefObject* obj)
{
	if (obj) {
		obj->DecRefCount();
	}
}

struct PortalListNode
{
	PortalListNode* next;
	void* unk08;
	void* item;
};

struct PortalNodePool
{
	void BSPointerAllocator_Deallocate(PortalListNode* node);

	uint32_t count;
};

struct PortalList
{
	void Clear()
	{
		PortalListNode* node = m_pkHead;
		while (node) {
			PortalListNode* current = node;
			node = node->next;
			current->item = 0;
			m_kAllocator.BSPointerAllocator_Deallocate(current);
		}
		m_kAllocator.count = 0;
		m_pkHead = 0;
		m_pkTail = 0;
	}

	~PortalList() { Clear(); }

	PortalListNode* m_pkHead;
	PortalListNode* m_pkTail;
	PortalNodePool m_kAllocator;
};

struct RefArray : BSTArrayHeapAllocator, BSTArrayBase
{
	void Clear()
	{
		if (data) {
			NiRefObject** items = (NiRefObject**)data;
			uint32_t count = size;
			for (uint32_t i = 0; i < count; ++i) {
				ReleaseRef(items[i]);
			}
			Deallocate();
			size = 0;
		}
	}
};

void BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_dtor(void* obj);
void BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_dtor(void* obj);
void BSTArray_NiPointer_BSMultiBoundRoom_BSTArrayHeapAllocator_dtor(void* obj);

// src: RTTI (BSPortalGraph)
class BSPortalGraph : public NiRefObject
{
public:
	virtual ~BSPortalGraph() throw();

	PortalList lOccluderList;
	PortalList lPortalList;
	RefArray lMultiBoundRoomList;
	RefArray m_kAlwaysRenderChildren;
	NiRefObject* spPortalNodeRoot;
	RefArray array78;
	RefArray array90;
	RefArray arrayA8;
	uint32_t uiWorldID;
};

BSPortalGraph::~BSPortalGraph() throw()
{
	lPortalList.Clear();
	lMultiBoundRoomList.Clear();
	lOccluderList.Clear();
	m_kAlwaysRenderChildren.Clear();
	NiRefObject* ref = spPortalNodeRoot;
	if (ref) {
		spPortalNodeRoot = 0;
		ReleaseRef(ref);
	}
	uiWorldID = 0;
	BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_dtor(&arrayA8);
	BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_dtor(&array90);
	BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_dtor(&array78);
	ReleaseRef(spPortalNodeRoot);
	BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_dtor(&m_kAlwaysRenderChildren);
	BSTArray_NiPointer_BSMultiBoundRoom_BSTArrayHeapAllocator_dtor(&lMultiBoundRoomList);
}
}   // namespace ns_BSPortalGraph_dtor

// @f4 0x141cbc7c0  bsmain/BSPortalGraph.cpp:219
namespace ns_BSPortalGraph_AddOccluder {
class BSOcclusionShape;
extern "C" void* BSPointerAllocator_Allocate(void* self);

struct NiTListItem_BSOcclusionShape_ptr {
    NiTListItem_BSOcclusionShape_ptr* m_pkNext;
    NiTListItem_BSOcclusionShape_ptr* m_pkPrev;
    void* m_element;
};

struct BSPortalGraph {
    uint8_t unk00[0x10];
    NiTListItem_BSOcclusionShape_ptr* lOccluderList_m_pkHead;
    NiTListItem_BSOcclusionShape_ptr* lOccluderList_m_pkTail;
    uint32_t lOccluderList_m_kAllocator;
};

extern "C" void BSPortalGraph_AddOccluder(BSPortalGraph* self, BSOcclusionShape* apOccluder)
{
    if (apOccluder == nullptr) {
        return;
    }
    NiTListItem_BSOcclusionShape_ptr* node = self->lOccluderList_m_pkHead;
    if (node != nullptr) {
        do {
            void** keyPtr = &node->m_element;
            NiTListItem_BSOcclusionShape_ptr* cur = node;
            node = node->m_pkNext;
            if (apOccluder == *keyPtr) {
                if (cur != nullptr) {
                    return;
                }
                break;
            }
        } while (node != nullptr);
    }
    NiTListItem_BSOcclusionShape_ptr* newNode = static_cast<NiTListItem_BSOcclusionShape_ptr*>(BSPointerAllocator_Allocate(&self->lOccluderList_m_kAllocator));
    newNode->m_element = apOccluder;
    newNode->m_pkNext = nullptr;
    newNode->m_pkPrev = self->lOccluderList_m_pkTail;
    NiTListItem_BSOcclusionShape_ptr* tail = self->lOccluderList_m_pkTail;
    if (tail != nullptr) {
        tail->m_pkNext = newNode;
    } else {
        self->lOccluderList_m_pkHead = newNode;
    }
    ++self->lOccluderList_m_kAllocator;
    self->lOccluderList_m_pkTail = newNode;
}
}   // namespace ns_BSPortalGraph_AddOccluder

// @f4 0x141cbc850  bsmain/BSPortalGraph.cpp:234
namespace ns_BSPortalGraph_RemoveOccluder {
class BSOcclusionShape;
// An entry of the list; the next link is first and the key trails at +0x10.
// src: reasoned name
struct NiTListItem_BSOcclusionShape_ptr
{
    NiTListItem_BSOcclusionShape_ptr*   m_pkNext;      // +0x00
    uint8_t pad008[8];
    void*   m_element;       // +0x10
};

// The object owning the list head at +0x10.  src: reasoned name
struct BSPortalGraph
{
    uint8_t pad000[0x10];
    NiTListItem_BSOcclusionShape_ptr*   lOccluderList_m_pkHead;      // +0x10
    void RemoveOccluder(BSOcclusionShape* apOccluder);
};

extern "C" void NiTPointerListBase_RemovePos_BSOcclusionShape(NiTListItem_BSOcclusionShape_ptr** head, NiTListItem_BSOcclusionShape_ptr** node);

// Finds the entry whose key matches.  src: reasoned name
inline NiTListItem_BSOcclusionShape_ptr* Find(NiTListItem_BSOcclusionShape_ptr** link, void* key)
{
    NiTListItem_BSOcclusionShape_ptr* node = *link;
    while (node != NULL)
    {
        void*& nodeKey = node->m_element;
        NiTListItem_BSOcclusionShape_ptr* cur = node;
        node = node->m_pkNext;
        if (key == nodeKey)
            return cur;
    }
    return NULL;
}

// Finds the entry whose key matches and removes it.  src: reasoned name
void BSPortalGraph::RemoveOccluder(BSOcclusionShape* apOccluder)
{
    if (apOccluder != NULL)
    {
        NiTListItem_BSOcclusionShape_ptr* found = Find(&lOccluderList_m_pkHead, apOccluder);
        if (found != NULL)
            NiTPointerListBase_RemovePos_BSOcclusionShape(&lOccluderList_m_pkHead, &found);
    }
}
}   // namespace ns_BSPortalGraph_RemoveOccluder

// @f4 0x141cbc8b0  bsmain/BSPortalGraph.cpp:248
namespace ns_BSPortalGraph_AddRoom {
class BSMultiBoundRoom;
struct BSTArray_NiPointer_BSMultiBoundRoom
{
    void** pBuffer;
    uint8_t unknown008[0x8];
    uint32_t iSize;
};

struct BSPortalGraph
{
    uint8_t unknown000[0x40];
    BSTArray_NiPointer_BSMultiBoundRoom lMultiBoundRoomList;
    void AddRoom(BSMultiBoundRoom* value);
};

void BSTArray_Add_BSMultiBoundRoom(BSTArray_NiPointer_BSMultiBoundRoom* sub, void* value);

void BSPortalGraph::AddRoom(BSMultiBoundRoom* apRoom)
{
    if (apRoom == nullptr)
        return;
    uint32_t count = lMultiBoundRoomList.iSize;
    BSTArray_NiPointer_BSMultiBoundRoom* sub = &lMultiBoundRoomList;
    int found = -1;
    uint32_t index = 0;
    if (count != 0)
    {
        uint64_t offset = 0;
        do
        {
            if (found != -1)
                break;
            void** entries = sub->pBuffer;
            if (entries[offset] == apRoom)
                found = index;
            ++index;
            ++offset;
        } while (index < count);
    }
    if (found != -1)
        return;
    BSTArray_Add_BSMultiBoundRoom(sub, apRoom);
}
}   // namespace ns_BSPortalGraph_AddRoom

// @f4 0x141cbc910  bsmain/BSPortalGraph.cpp:263
namespace ns_BSPortalGraph_RemoveRoom {
class BSMultiBoundRoom;
struct ListenerArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

void BSTArray_NiPointer_BSMultiBoundRoom_BSTArrayHeapAllocator_RemoveFast(ListenerArray* array, uint32_t index, uint32_t count);

struct BSPortalGraph {
    uint8_t unk00[0x40];
    ListenerArray lMultiBoundRoomList;
    void RemoveRoom(BSMultiBoundRoom* listener);
};

// Removes listener from the owner's list when it is there.
void BSPortalGraph::RemoveRoom(BSMultiBoundRoom* apRoom) {
    ListenerArray& listeners = lMultiBoundRoomList;
    uint32_t index = 0xffffffff;
    uint32_t size = listeners.base.size;
    for (uint32_t i = 0; i < size && index == 0xffffffff; ++i) {
        if (static_cast<void**>(listeners.heap.data)[i] == apRoom) {
            index = i;
        }
    }
    if (apRoom && index != 0xffffffff) {
        BSTArray_NiPointer_BSMultiBoundRoom_BSTArrayHeapAllocator_RemoveFast(&listeners, index, 1);
    }
}
}   // namespace ns_BSPortalGraph_RemoveRoom

// @f4 0x141cbc970  bsmain/BSPortalGraph.cpp:278
namespace ns_BSPortalGraph_AddPortal {
uint64_t BSPointerAllocator_Allocate(uint64_t);

void BSPortalGraph_AddPortal(uint64_t self, uint64_t apPortal)
{
    if (!(apPortal == 0)) {
        const uint64_t callResult301 = BSPointerAllocator_Allocate((self + 0x38));
        *reinterpret_cast<uint64_t*>(callResult301 + 0x10) = apPortal;
        *reinterpret_cast<uint64_t*>(callResult301) = 0;
        const uint64_t value461 = *reinterpret_cast<const uint64_t*>(self + 0x30);
        *reinterpret_cast<uint64_t*>(callResult301 + 0x8) = value461;
        const uint64_t value541 = *reinterpret_cast<const uint64_t*>(self + 0x30);
        if (!(value541 == 0)) {
            *reinterpret_cast<uint64_t*>(value541) = callResult301;
        } else {
            *reinterpret_cast<uint64_t*>(self + 0x28) = callResult301;
        }
        *reinterpret_cast<uint32_t*>(self + 0x38) = (*reinterpret_cast<const uint32_t*>(self + 0x38) + 1);
        *reinterpret_cast<uint64_t*>(self + 0x30) = callResult301;
    }
}
}   // namespace ns_BSPortalGraph_AddPortal

// @f4 0x141cbc9e0  bsmain/BSPortalGraph.cpp:292
namespace ns_BSPortalGraph_RemovePortal {
// src: PC_PDB_2019 0x141cbc9e0
class BSPortal;

struct BSPortalListNode {
    BSPortalListNode* m_pkNext;
    BSPortalListNode* m_pkPrev;
    BSPortal* m_element;
};

typedef BSPortalListNode* NiTListIterator;

struct BSPortalPtrList {
    BSPortalListNode* m_pkHead;

    NiTListIterator GetHeadPos() const { return m_pkHead; }

    BSPortal* const& GetNext(NiTListIterator& kPos) const
    {
        BSPortal* const& element = kPos->m_element;
        kPos = kPos->m_pkNext;
        return element;
    }

    NiTListIterator FindPos(BSPortal* const& element) const
    {
        NiTListIterator kPos = GetHeadPos();
        while (kPos) {
            NiTListIterator kPrev = kPos;
            if (element == GetNext(kPos))
                return kPrev;
        }
        return 0;
    }
};

class BSPortalGraph {
public:
    void* vtbl;
    unsigned int m_uiRefCount;
    BSPortalPtrList lOccluderList;  // at +0x10
    void* lOccluderList_m_pkTail;
    unsigned int lOccluderList_m_kAllocator;
    BSPortalPtrList lPortalList;  // at +0x28

    void RemovePortal(BSPortal* apPortal);
};

// NiTPointerListBase<NiTPointerAllocator<unsigned __int64>,BSPortal * __ptr64>::RemovePos
void NiTPointerListBase_NiTPointerAllocator_unsigned_int64_BSPortal_RemovePos(BSPortalPtrList* list, NiTListIterator* pos);

void BSPortalGraph::RemovePortal(BSPortal* apPortal)
{
    if (apPortal) {
        NiTListIterator kPos = lPortalList.FindPos(apPortal);
        if (kPos)
            NiTPointerListBase_NiTPointerAllocator_unsigned_int64_BSPortal_RemovePos(&lPortalList, &kPos);
    }
}
}   // namespace ns_BSPortalGraph_RemovePortal

// @f4 0x141cbca40  bsmain/BSPortalGraph.cpp:303
namespace ns_BSPortalGraph_AttachAlwaysRenderChild {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);
extern "C" volatile long kAlwaysQueueCrit;


template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class U> unsigned int Add(U value);
    void RemoveFast(unsigned int index, unsigned int count);

    template <class U> unsigned int Find(const U& value) const
    {
        unsigned int result = UINT32_MAX;
        for (unsigned int index = 0; index < size && result == UINT32_MAX; ++index) {
            if (static_cast<const T*>(data)[index] == value)
                result = index;
        }
        return result;
    }
};

class BSPortalGraph : public NiRefObject {
public:
    void AttachAlwaysRenderChild(NiAVObject* child);

private:
    unsigned char visibilityLists[0x78 - sizeof(NiRefObject)];
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> kAttachAlwaysRenderQueue;
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> kDetachAlwaysRenderQueue;
};

// src: PC_PDB_2019 0x141cbca40
void BSPortalGraph::AttachAlwaysRenderChild(NiAVObject* pkChild)
{
    if (pkChild) {
        unsigned int spins = 0;
        while (_InterlockedCompareExchange(&kAlwaysQueueCrit, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();

        if (kAttachAlwaysRenderQueue.Find(pkChild) == UINT32_MAX) {
            kAttachAlwaysRenderQueue.Add(pkChild);
            const unsigned int removalIndex = kDetachAlwaysRenderQueue.Find(pkChild);
            if (removalIndex != UINT32_MAX)
                kDetachAlwaysRenderQueue.RemoveFast(removalIndex, 1);
        }

        _mm_mfence();
        _InterlockedExchange(&kAlwaysQueueCrit, 0);
    }
}
}   // namespace ns_BSPortalGraph_AttachAlwaysRenderChild

// @f4 0x141cbcb60  bsmain/BSPortalGraph.cpp:325
namespace ns_BSPortalGraph_DetachAlwaysRenderChild {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// kAlwaysQueueCrit: spin lock serializing the always-render queues.  src: reasoned
extern "C" unsigned kAlwaysQueueCrit;


// BSTArray<T,Allocator>: the heap block, its size in bytes and the element count.
template <class T, class Allocator>
class BSTArray
{
public:
    T* pBuffer;          // +0x00  BSTArrayHeapAllocator::data
    uint32_t iAllocSize; // +0x08  BSTArrayHeapAllocator::capacity
    uint32_t pad;        // +0x0c
    BSTArrayBase base;   // +0x10
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct HeapAllocatorFunctor
{
    const void* vftable;
    void* allocator;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>::`vftable'  // src: PDB 1.10.155
extern const unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

// BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator>::RemoveFast  // src: PDB 1.10.155
extern "C" void BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_RemoveFast_uint(BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>* pArray,
                              unsigned int aiIndex, unsigned int aiHowMany);

// BSPortalGraph  src: PDB 1.10.155
struct BSPortalGraph
{
    char pad_0000[0x78];
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> kAttachAlwaysRenderQueue;  // +0x78
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> kDetachAlwaysRenderQueue;  // +0x90
    void DetachAlwaysRenderChild(NiAVObject* pkChild);
};

// BSPortalGraph::DetachAlwaysRenderChild  // src: PDB 1.10.155
void BSPortalGraph::DetachAlwaysRenderChild(NiAVObject* pkChild)
{
    unsigned int spinCount = 0;
    while (_InterlockedCompareExchange(&kAlwaysQueueCrit, 1, 0) != 0)
    {
        if (spinCount < 0x2710)
        {
            ++spinCount;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    _mm_mfence();

    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>& detachQueue = kDetachAlwaysRenderQueue;
    uint32_t allocSize = detachQueue.iAllocSize;

    HeapAllocatorFunctor arFunctor;
    arFunctor.vftable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    arFunctor.allocator = &detachQueue;

    uint32_t index = detachQueue.base.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(arFunctor), allocSize,
        sizeof(NiPointer<NiAVObject>));

    if (index != 0xFFFFFFFFu)
    {
        NiPointer<NiAVObject>* element = &detachQueue.pBuffer[index];
        if (element != nullptr)
            new (element) NiPointer<NiAVObject>(pkChild);
    }

    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>& attachQueue = kAttachAlwaysRenderQueue;
    unsigned int foundIndex = 0xFFFFFFFFu;
    for (uint32_t i = 0; i < attachQueue.base.size && foundIndex == 0xFFFFFFFFu; ++i)
    {
        if (attachQueue.pBuffer[i] == pkChild)
            foundIndex = i;
    }
    if (foundIndex != 0xFFFFFFFFu)
        BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_RemoveFast_uint(&attachQueue, foundIndex, 1);

    _mm_mfence();
    _InterlockedExchange(&kAlwaysQueueCrit, 0);
}
}   // namespace ns_BSPortalGraph_DetachAlwaysRenderChild

// @f4 0x141cbcc80  bsmain/BSPortalGraph.cpp:338
namespace ns_BSPortalGraph_RemoveAllAlwaysRenderChildren {
// A reference-counted scene object: vtable, then the count.
struct RefObject {
    void** vtable;
    long refCount;
};

typedef void (*DeleteThis)(RefObject*);
typedef void (*DetachCall)(RefObject*, void*);

// Drops one reference and deletes the object when it was the last.
inline void DecRef(RefObject* object)
{
    if (_InterlockedDecrement(&object->refCount) == 0)
        ((DeleteThis)object->vtable[1])(object);
}

// An array of counted references: heap block, then the element count.
struct RefArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear()
    {
        if (data) {
            RefObject** items = static_cast<RefObject**>(data);
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                RefObject* child = items[i];
                if (child) {
                    long left = _InterlockedDecrement(&child->refCount);
                    if (left == 0)
                        ((DeleteThis)child->vtable[1])(child);
                }
            }
            Deallocate();
            size = 0;
        }
    }
};

// src: RTTI
class BSPortalGraph {
public:
    uint8_t pad00[0x58];
    RefArray m_kAlwaysRenderChildren;

    void RemoveAllAlwaysRenderChildren();
};

// src: PC_PDB_2019 0x141cbcc80
void BSPortalGraph::RemoveAllAlwaysRenderChildren()
{
    for (uint32_t i = 0; i < m_kAlwaysRenderChildren.size; ++i) {
        RefObject* child = static_cast<RefObject**>(m_kAlwaysRenderChildren.data)[i];
        if (child) {
            _InterlockedIncrement(&child->refCount);
            reinterpret_cast<NiAVObject*>(child)->SetAppCulled(0);
            DecRef(child);
        }
    }
    m_kAlwaysRenderChildren.Clear();
}
}   // namespace ns_BSPortalGraph_RemoveAllAlwaysRenderChildren

// @f4 0x141cbcd30  bsmain/BSPortalGraph.cpp:352
namespace ns_BSPortalGraph_GetAlwaysRenderAt {
struct ChildObject;

struct BSPortalGraph
{
    uint8_t unknown00[0x58];
    ChildObject** m_kAlwaysRenderChildren_pBuffer;  // 0x58

    ChildObject* BSPortalGraph_GetAlwaysRenderAt(uint32_t index);
};

// Returns the child at index.
ChildObject* BSPortalGraph::BSPortalGraph_GetAlwaysRenderAt(uint32_t i)
{
    return m_kAlwaysRenderChildren_pBuffer[i];
}
}   // namespace ns_BSPortalGraph_GetAlwaysRenderAt

// @f4 0x141cbcd50  bsmain/BSPortalGraph.cpp:357
namespace ns_BSPortalGraph_GetAlwaysRenderArrayCount {
struct BSPortalGraph
{
    int unk00;
    int unk04;
    int m_uiRefCount;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int lOccluderList_m_kAllocator;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int lPortalList_m_kAllocator;
    int unk3c;
    int unk40;
    int unk44;
    int lMultiBoundRoomList_iAllocSize;
    int unk4c;
    int lMultiBoundRoomList_iSize;
    int unk54;
    int unk58;
    int unk5c;
    int m_kAlwaysRenderChildren_iAllocSize;
    int unk64;
    int m_kAlwaysRenderChildren_iSize;
    int GetAlwaysRenderArrayCount() const;
};
int BSPortalGraph::GetAlwaysRenderArrayCount() const
{
    return m_kAlwaysRenderChildren_iSize;
}
}   // namespace ns_BSPortalGraph_GetAlwaysRenderArrayCount

// @f4 0x141cbcd60  bsmain/BSPortalGraph.cpp:363
namespace ns_BSPortalGraph_GetAlwaysRenderObjectByName {
// src: PC_PDB_2019 0x141cbcd60



template <class T>
class NiTPointerList
{
public:
    void* m_pkFirst;
    void* m_pkLast;
    uint32_t m_uiSize;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
    const T& operator[](uint32_t index) const { return data[index]; }
    T* GetData() const { return data; }
};


class BSPortalGraph : public NiRefObject
{
public:
    NiAVObject* GetAlwaysRenderObjectByName(BSFixedString const& aName);

    NiTPointerList<BSOcclusionShape*> lOccluderList;
    NiTPointerList<BSPortal*> lPortalList;
    BSTArray<NiPointer<BSMultiBoundRoom> > lMultiBoundRoomList;
    BSTArray<NiPointer<NiAVObject> > m_kAlwaysRenderChildren;
    NiPointer<NiNode> spPortalNodeRoot;
    BSTArray<NiPointer<NiAVObject> > kAttachAlwaysRenderQueue;
    BSTArray<NiPointer<NiAVObject> > kDetachAlwaysRenderQueue;
    BSTArray<NiPointer<NiNode> > kUnboundNodes;
    uint32_t uiWorldID;
};

class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* apObject, BSFixedString const& arName, bool abFirst, bool abRecurse);
};

NiAVObject* BSPortalGraph::GetAlwaysRenderObjectByName(BSFixedString const& aName)
{
    NiAVObject* pret = 0;
    uint32_t i = 0;
    while (i < m_kAlwaysRenderChildren.size) {
        pret = BSUtilities::GetObjectByName(m_kAlwaysRenderChildren[i], aName, true, true);
        i++;
        if (!pret)
            continue;
        return pret;
    }
    return pret;
}
}   // namespace ns_BSPortalGraph_GetAlwaysRenderObjectByName

// @f4 0x141cbcdc0  bsmain/BSPortalGraph.cpp:377
namespace ns_BSPortalGraph_AttachQAlwaysRenderChild {
// src: PC_PDB_2019 0x141cbcdc0
extern "C" void BSPortalGraph_AttachSafeQAlwaysRenderChild(void* self, void* child);
extern "C" volatile long kAlwaysQueueCrit;
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t ms);
    struct BSPortalGraph { void* vtable;
    void AttachQAlwaysRenderChild(NiAVObject* child);
};
void BSPortalGraph::AttachQAlwaysRenderChild(NiAVObject* pkChild)
{
    uint32_t spins = 0;
    while (_InterlockedCompareExchange(&kAlwaysQueueCrit, 1, 0) != 0) {
        if (spins < 10000) { ++spins; Sleep(0); } else { Sleep(1); }
    }
    _mm_mfence();
    BSPortalGraph_AttachSafeQAlwaysRenderChild(this, pkChild);
    _mm_mfence();
    _InterlockedExchange(&kAlwaysQueueCrit, 0);
}
}   // namespace ns_BSPortalGraph_AttachQAlwaysRenderChild

// @f4 0x141cbce60  bsmain/BSPortalGraph.cpp:383
namespace ns_BSPortalGraph_DetachQAlwaysRenderChild {
class BSPortalGraph;
class NiAVObject;
extern "C" void BSPortalGraph_DetachSafeQAlwaysRenderChild(void* a, void* b);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);
extern "C" volatile long kAlwaysQueueCrit;

extern "C" void BSPortalGraph_DetachQAlwaysRenderChild(BSPortalGraph* a, NiAVObject* pkChild)
{
    unsigned int spin = 0;
    while (_InterlockedCompareExchange(&kAlwaysQueueCrit, 1, 0) != 0) {
        if (spin < 0x2710U) {
            ++spin;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
    BSPortalGraph_DetachSafeQAlwaysRenderChild(a, pkChild);
    _mm_mfence();
    _InterlockedExchange(&kAlwaysQueueCrit, 0);
}
}   // namespace ns_BSPortalGraph_DetachQAlwaysRenderChild

// @f4 0x141cbd080  bsmain/BSPortalGraph.cpp:490
namespace ns_BSPortalGraph_ProcessQueuedRemovals {
// src: PC_PDB_2019 0x141cbd080


template <class T>
class PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(!size ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(!size ? 0 : static_cast<T*>(data) + size); }

    __forceinline void clear()
    {
        T* pItems = static_cast<T*>(data);
        if (pItems)
        {
            const unsigned int uiSize = size;
            if (uiSize)
            {
                unsigned __int64 uiCount = uiSize;
                do
                {
                    pItems->~T();
                    ++pItems;
                } while (--uiCount);
            }
            size = 0;
        }
    }
};

class BSPortalGraph : public NiRefObject
{
public:
    void ProcessQueuedRemovals();
private:

    void DetachSafeQAlwaysRenderChild(NiAVObject* apChild);
public:
    typedef PointerArray<NiPointer<NiAVObject> > ObjectArray;

    char pad10[0x90 - 0x10];
    ObjectArray kDetachAlwaysRenderQueue;   // +0x90
};

void BSPortalGraph::ProcessQueuedRemovals()
{
    for (ObjectArray::iterator it = kDetachAlwaysRenderQueue.begin(), itEnd = kDetachAlwaysRenderQueue.end(); it != itEnd; ++it)
    {
        auto DetachChild = [&]()
        {
            if (*it != nullptr)
                DetachSafeQAlwaysRenderChild(*it);
        };
        DetachChild();
    }
    kDetachAlwaysRenderQueue.clear();
}
}   // namespace ns_BSPortalGraph_ProcessQueuedRemovals

// @f4 0x141cbd140  bsmain/BSPortalGraph.cpp:507
namespace ns_BSPortalGraph_AddUnboundNode {
struct NiNode
{
    const void* dispatch;
    long m_uiRefCount;
};

struct ResourceArray
{
    NiNode** entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;
};

struct BSPortalGraph
{
    uint8_t collectionState[0xa8];
    ResourceArray kUnboundNodes;
    void AddUnboundNode(NiNode* resource);
};

extern const char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;

struct ArrayAllocatorBinding
{
    const void* dispatch;
    ResourceArray* array;

    explicit ArrayAllocatorBinding(ResourceArray* storage) : dispatch(&BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable), array(storage) {}
};

uint32_t BSTArrayBase_AddUninitialized(uint32_t* count, ArrayAllocatorBinding* allocator, uint32_t capacity, uint32_t entrySize);

struct ResourcePtr
{
    NiNode* resource;

    explicit ResourcePtr(NiNode* value) throw() : resource(value)
    {
        _InterlockedIncrement(&value->m_uiRefCount);
    }
};

void BSPortalGraph::AddUnboundNode(NiNode* apNode)
{
    if (apNode)
    {
        ResourceArray& resources = kUnboundNodes;
        ArrayAllocatorBinding allocator(&resources);
        const uint32_t index = BSTArrayBase_AddUninitialized(&resources.count, &allocator, resources.capacity, sizeof(ResourcePtr));
        if (index != uint32_t(-1))
            new (resources.entries + index) ResourcePtr(apNode);
    }
}
}   // namespace ns_BSPortalGraph_AddUnboundNode

// @f4 0x141cbd1b0  bsmain/BSPortalGraph.cpp:518
namespace ns_BSPortalGraph_RemoveUnboundNode {
class NiNode;
struct BSTArray_NiPointer_NiNode
{
    void** pBuffer;
    uint8_t unknown008[0x8];
    uint32_t iSize;
};

struct BSPortalGraph
{
    uint8_t unknown000[0xa8];
    BSTArray_NiPointer_NiNode kUnboundNodes;
    void RemoveUnboundNode(NiNode* value);
};

void BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_RemoveFast(BSTArray_NiPointer_NiNode* array, int index, int flag);

void BSPortalGraph::RemoveUnboundNode(NiNode* apNode)
{
    BSTArray_NiPointer_NiNode* array = &kUnboundNodes;
    int index = -1;
    uint32_t count = array->iSize;
    for (uint32_t i = 0; i < count && index == -1; ++i)
    {
        if (array->pBuffer[i] == apNode)
            index = (int)i;
    }
    if (index != -1)
        BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_RemoveFast(array, index, 1);
}
}   // namespace ns_BSPortalGraph_RemoveUnboundNode

// @f4 0x141cbd210  bsmain/BSPortalGraph.cpp:532
namespace ns_BSPortalGraph_IsCompatibleEntry {
struct BSPortalGraph {
    char unk00[0xc0];
    int uiWorldID;  // c0
};

struct BSPortalGraphEntry {
    char unk000[0x10];
    BSPortalGraph* pPortalGraph;  // 10
    char unk018[0x128];
    int uiWorldID;             // 140
};

// src: reasoned; true when the reference still points at the item with the same stamp. Name unknown.
bool BSPortalGraph_IsCompatibleEntry(BSPortalGraph* item, BSPortalGraphEntry* apEntry)
{
    return item == apEntry->pPortalGraph && item->uiWorldID == apEntry->uiWorldID;
}
}   // namespace ns_BSPortalGraph_IsCompatibleEntry

// @f4 0x141cbd230  bsmain/BSPortalGraph.cpp:392
namespace ns_BSPortalGraph_AttachSafeQAlwaysRenderChild {


// src: modding community, intrusive scene graph pointer
template <class T>
class NiPointer {
public:
    explicit NiPointer(T* object) : object(object)
    {
        if (object)
            object->IncRefCount();
    }

    NiPointer(const NiPointer& other) : object(other.object)
    {
        if (object)
            object->IncRefCount();
    }

    ~NiPointer() throw() // Q14: Releasing a reference is a non-throwing operation.
    {
        if (object)
            object->DecRefCount();
    }

    T* Get() const { return object; } // src: reasoned, access to the retained object

private:
    T* object; // src: reasoned, retained object
};

// src: modding community, linked list with head, tail and count
template <class T>
class NiTPointerList {
    struct Node {
        Node* next;
        Node* previous;
        T item;
    };

    Node* head;
    Node* tail;
    uint32_t count;
};

// src: PC_PDB_2019, array layout and element construction
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }

    template <class U>
    uint32_t Add(U item) throw() // Q14: Allocation failure is reported by the index.
    {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        const uint32_t index = AddUninitialized(allocator, this->capacity, sizeof(T));
        if (index != UINT32_MAX)
            new (static_cast<T*>(this->data) + index) T(item);
        return index;
    }
};

// src: PC_PDB_2019 0x141cbd230
class BSPortalGraph : public NiRefObject {
    void AttachSafeQAlwaysRenderChild(NiAVObject* pkChild);

    NiTPointerList<BSOcclusionShape*> lOccluderList;
    NiTPointerList<BSPortal*> lPortalList;
    BSTArray<NiPointer<BSMultiBoundRoom>> lMultiBoundRoomList;
    BSTArray<NiPointer<NiAVObject>> m_kAlwaysRenderChildren;
    NiPointer<NiNode> spPortalNodeRoot;
    BSTArray<NiPointer<NiAVObject>> kAttachAlwaysRenderQueue;
    BSTArray<NiPointer<NiAVObject>> kDetachAlwaysRenderQueue;
    BSTArray<NiPointer<NiNode>> kUnboundNodes;
    uint32_t uiWorldID;
};

// src: PC_PDB_2019 0x1400078e0
class AutoMemContext {
public:
    explicit AutoMemContext(uint32_t context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext() { etMemContextS = previousContext; }

private:
    uint32_t previousContext;
};

// src: PC_PDB_2019 0x141cbd230
void BSPortalGraph::AttachSafeQAlwaysRenderChild(NiAVObject* pkChild)
{
    const uint32_t portalGraphMemoryContext = 24; // src: reasoned, allocation context used for portal graph children
    AutoMemContext memoryContext(portalGraphMemoryContext);
    if (!pkChild)
        return;

    bool alreadyAttached = false;
    for (uint32_t i = 0; i < m_kAlwaysRenderChildren.GetSize(); ++i) {
        const NiPointer<NiAVObject> spChild = m_kAlwaysRenderChildren[i];
        if (spChild.Get() && spChild.Get() == pkChild)
            alreadyAttached = true;
    }

    if (!alreadyAttached)
        m_kAlwaysRenderChildren.Add(pkChild);
}
}   // namespace ns_BSPortalGraph_AttachSafeQAlwaysRenderChild

// @f4 0x141cbd4d0  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_NiPointer_BSMultiBoundRoom {
struct BSMultiBoundRoom {
    void* field_00;
    unsigned int m_uiRefCount;
};

struct RefPointer {
    RefPointer(BSMultiBoundRoom* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(&object->m_uiRefCount);
        }
    }
    BSMultiBoundRoom* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_Add_BSMultiBoundRoom(RefArray* array, BSMultiBoundRoom* aP0)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int iindex = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (iindex != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[iindex]) RefPointer(aP0);
    }
    return iindex;
}
}   // namespace ns_BSTArray_Add_NiPointer_BSMultiBoundRoom

// @f4 0x141cbd540  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_void_BSPortalGraph: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_void_BSPortalGraph(uint64_t* aData, uint32_t aInitialValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aData, aInitialValue);
    return hash;
}

// @f4 0x141cbd560  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_void_BSIntToType_BSPortalGraph {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_void_BSIntToType_BSPortalGraph(Key** aData, int aInitialValue, Context* context)
{
    Handle uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC.value;
}
}   // namespace ns_BSCRC32_CRC_void_BSIntToType_BSPortalGraph

// @f4 0x141cbd5a0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSCompoundFrustum {

struct BSTScatterTableKernel
{
    uint32_t pad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterTableEntry* pTerminator;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove(BSTScatterTableKernel* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const uint64_t* arKey, uint64_t** arFunctor)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry* pentry = &apTable[auiHashValue & (table->uiSize - 1)];
        if (pentry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (pentry->key == *arKey) {
                    removed = true;
                    **arFunctor = pentry->value;
                    ScatterTableEntry* pfree = pentry->next;
                    if (pfree == table->pTerminator) {
                        if (previous)
                            previous->next = table->pTerminator;
                        pentry->next = 0;
                    } else {
                        pentry->next = 0;
                        memcpy_s(pentry, sizeof(*pentry), pfree, sizeof(*pentry));
                        pfree->next = 0;
                    }
                    ++table->uiFree;
                } else {
                    previous = pentry;
                    pentry = pentry->next;
                }
            } while (!removed && pentry != table->pTerminator);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSCompoundFrustum

// @f4 0x141cbd6b0  bscore/bstarrayalg.h:197
namespace ns_Find_NiPointer_BSMultiBoundRoom_ArrayEqualFunctor_BSPortalGraph {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_NiPointer_BSMultiBoundRoom_ArrayEqualFunctor_BSPortalGraph(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex,
    const ArrayEqualFunctor<NiPointer<BSMultiBoundRoom>,BSMultiBoundRoom*>& arFunctor) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_NiPointer_BSMultiBoundRoom_ArrayEqualFunctor_BSPortalGraph

// @f4 0x141cbd700  bscore/bstarrayalg.h:197
namespace ns_Find_NiPointer_BSMultiBoundRoom_ArrayEqualFunctor_BSPortalGraph_2 {
struct Resource;
struct ResourceArray
{
    Resource** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    int32_t Find_NiPointer_BSMultiBoundRoom_ArrayEqualFunctor_BSPortalGraph_2(Resource* const& resource, uint32_t start,
    const ArrayEqualFunctor<NiPointer<BSMultiBoundRoom>,NiPointer<BSMultiBoundRoom> >& arFunctor) const;
};

int32_t ResourceArray::Find_NiPointer_BSMultiBoundRoom_ArrayEqualFunctor_BSPortalGraph_2(Resource* const& arValue, uint32_t aiStartIndex,
    const ArrayEqualFunctor<NiPointer<BSMultiBoundRoom>,NiPointer<BSMultiBoundRoom> >& arFunctor) const
{
    int32_t found = -1;
    for (uint32_t index = aiStartIndex; index < count && found == -1; ++index)
    {
        if (entries[index] == arValue)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_NiPointer_BSMultiBoundRoom_ArrayEqualFunctor_BSPortalGraph_2

// @f4 0x141cbd750  bscore/bstarrayalg.h:215
namespace ns_Find_NiPointer_BSMultiBoundRoom_BSTArrayHeapAllocator_BSMultiBoundRoom {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_NiPointer_BSMultiBoundRoom_BSTArrayHeapAllocator_BSMultiBoundRoom(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_NiPointer_BSMultiBoundRoom_BSTArrayHeapAllocator_BSMultiBoundRoom

// @f4 0x141cbd7a0  bscore/bstarrayalg.h:197
namespace ns_Find_NiPointer_NiNode {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_NiNode(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex,
    const ArrayEqualFunctor<NiPointer<NiNode>,NiNode*>& arFunctor) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_NiPointer_NiNode

// @f4 0x141cbd7f0  bscore/bstarrayalg.h:220
namespace ns_Find_NiPointer_NiNode_BSTArrayHeapAllocator_NiNode {
// The same machine code as Find<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator,BSTEventSink<MovementMessageUpdateRequestImmediate>*>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator>&,BSTEventSink<MovementMessageUpdateRequestImmediate>*&) (0x14001cf40); the declarations below are named after that copy's types.

struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_NiPointer_NiNode_BSTArrayHeapAllocator_NiNode(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& arArray, BSTEventSinkMovementMessageUpdateRequestImmediate*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_NiPointer_NiNode_BSTArrayHeapAllocator_NiNode

// @f4 0x141cbd840  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSPortalGraph {
struct BSTScatterTableEntry_void_ptr_BSCompoundFrustum_ptr {
    uint64_t Key;
    uint64_t Value;
    BSTScatterTableEntry_void_ptr_BSCompoundFrustum_ptr* pNext;
};

struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t unk08;
    BSTScatterTableEntry_void_ptr_BSCompoundFrustum_ptr* pTerminator;

    bool BSTScatterTableKernel_GetAt_BSPortalGraph(BSTScatterTableEntry_void_ptr_BSCompoundFrustum_ptr* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool BSTScatterTableKernel::BSTScatterTableKernel_GetAt_BSPortalGraph(BSTScatterTableEntry_void_ptr_BSCompoundFrustum_ptr* apTable, uint32_t auiHashValue, const uint64_t* aKey, uint64_t* aValue) {
    BSTScatterTableEntry_void_ptr_BSCompoundFrustum_ptr* found = 0;
    if (apTable) {
        BSTScatterTableEntry_void_ptr_BSCompoundFrustum_ptr* nd = &apTable[(uiSize - 1) & auiHashValue];
        if (nd && nd->pNext) {
            do {
                if (nd->Key == *aKey) {
                    found = nd;
                    break;
                }
                nd = nd->pNext;
            } while (nd && nd != pTerminator);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->Value;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSPortalGraph

// @f4 0x141cbd8b0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_NiPointer_BSMultiBoundRoom_ArrayEqualFunctor_BSPortalGraph {
struct Entry;
struct EntryArray
{
    Entry** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;
};

bool IsInArray_NiPointer_BSMultiBoundRoom_ArrayEqualFunctor_BSPortalGraph(const EntryArray* arArray, Entry* const& arValue,
    const ArrayEqualFunctor<NiPointer<BSMultiBoundRoom>,BSMultiBoundRoom*>& arFunctor)
{
    const uint32_t missing = uint32_t(-1);
    const uint32_t count = arArray->count;
    uint32_t found = missing;
    uint32_t index = 0;
    if (index < count)
    {
        size_t byteOffset = 0;
        do
        {
            if (found != missing)
                break;
            Entry** entries = arArray->entries;
            Entry* current = *reinterpret_cast<Entry**>(
                reinterpret_cast<unsigned char*>(entries) + byteOffset);
            if (current == arValue)
                found = index;
            ++index;
            byteOffset += sizeof(Entry*);
        } while (index < count);
    }
    return found != missing;
}
}   // namespace ns_IsInArray_NiPointer_BSMultiBoundRoom_ArrayEqualFunctor_BSPortalGraph

// @f4 0x141cbd910  bscore/bstarrayalg.h:305
namespace ns_IsInArray_NiPointer_BSMultiBoundRoom_ArrayEqualFunctor_BSPortalGraph_2 {
// Linear search container: elements follow the pointer at offset zero, and the
// element count is stored at offset 0x10.
struct BSTArray_NiPointer_BSMultiBoundRoom {
    const uint64_t* pBuffer;
    uint32_t iAllocSize;
    uint32_t unk0C;
    uint32_t iSize;
};

// Returns whether the array contains the pointed-to value.
bool IsInArray_NiPointer_BSMultiBoundRoom_ArrayEqualFunctor_BSPortalGraph_2(const BSTArray_NiPointer_BSMultiBoundRoom* arArray, const uint64_t* arValue,
    const ArrayEqualFunctor<NiPointer<BSMultiBoundRoom>,NiPointer<BSMultiBoundRoom> >& arFunctor)
{
    uint32_t found = 0xFFFFFFFFu;
    for (uint32_t i = 0; i < arArray->iSize && found == 0xFFFFFFFFu; ++i) {
        if (arArray->pBuffer[i] == *arValue) {
            found = i;
        }
    }
    return found != 0xFFFFFFFFu;
}
}   // namespace ns_IsInArray_NiPointer_BSMultiBoundRoom_ArrayEqualFunctor_BSPortalGraph_2

// @f4 0x141cbd970  bscore/bstarrayalg.h:310
namespace ns_IsInArray_NiPointer_BSMultiBoundRoom_BSPortalGraph {
// The same machine code as IsInArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>,BSTArrayHeapAllocator,BSTEventSink<MovementMessageUpdateRequestImmediate>*>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator>&,BSTEventSink<MovementMessageUpdateRequestImmediate>*&,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>&) (0x14001d910); the declarations below are named after that copy's types.

struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTEventSink<MovementMessageUpdateRequestImmediate>*>: tells whether two items are the same.
struct BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor {
    bool operator()(const BSTEventSinkMovementMessageUpdateRequestImmediate* a, const BSTEventSinkMovementMessageUpdateRequestImmediate* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_NiPointer_BSMultiBoundRoom_BSPortalGraph(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& arArray, BSTEventSinkMovementMessageUpdateRequestImmediate*& arValue, BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_NiPointer_BSMultiBoundRoom_BSPortalGraph

// @f4 0x141cbd9d0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_NiPointer_BSMultiBoundRoom_BSPortalGraph_2 {
// The same machine code as IsInArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>,BSTArrayHeapAllocator,BSTEventSink<MovementMessageUpdateRequestImmediate>*>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator>&,BSTEventSink<MovementMessageUpdateRequestImmediate>*&,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>&) (0x14001d910); the declarations below are named after that copy's types.

struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTEventSink<MovementMessageUpdateRequestImmediate>*>: tells whether two items are the same.
struct BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor {
    bool operator()(const BSTEventSinkMovementMessageUpdateRequestImmediate* a, const BSTEventSinkMovementMessageUpdateRequestImmediate* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_NiPointer_BSMultiBoundRoom_BSPortalGraph_2(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& arArray, BSTEventSinkMovementMessageUpdateRequestImmediate*& arValue, BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_NiPointer_BSMultiBoundRoom_BSPortalGraph_2

// @f4 0x141cbda30  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSCompoundFrustum_BSTScatterTableHeapAllocator {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_BSCompoundFrustum_BSTScatterTableHeapAllocator(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* pentry = owner->entries;
    if (pentry != 0) {
        uint32_t uisize = owner->count;
        while (uisize != 0) {
            uisize--;
            if (pentry->handle != 0) {
                aFunctor(pentry, pentry->payload);
                pentry->handle = 0;
            }
            pentry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSCompoundFrustum_BSTScatterTableHeapAllocator

// @f4 0x141cbdaf0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_DoClearVisibilityMap {
struct BSTScatterTableEntry_void_ptr_BSCompoundFrustum_ptr {
    uint64_t reserved00;
    void* Value;
    void* pNext;
};

struct BSTScatterTableBase {
    uint32_t reserved00;
    int32_t uiSize;
    int32_t uiFree;
    int32_t uiLastFree;
    uint8_t pad10[0x10];
    BSTScatterTableEntry_void_ptr_BSCompoundFrustum_ptr* pTable;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSCompoundFrustum_Free(void* value);
void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, BSTScatterTableEntry_void_ptr_BSCompoundFrustum_ptr* entries, int zero);

void BSTScatterTableBase_KillTable_DoClearVisibilityMap(BSTScatterTableBase* self, void*, bool abFreeMemory)
{
    if (self->pTable != NULL) {
        unsigned int uisize = self->uiSize;
        if (uisize != 0) {
            BSTScatterTableEntry_void_ptr_BSCompoundFrustum_ptr* pentry = self->pTable;
            do {
                --uisize;
                if (pentry->pNext != NULL) {
                    BSCompoundFrustum_Free(pentry->Value);
                    pentry->pNext = NULL;
                }
                ++pentry;
            } while (uisize != 0);
        }
        if (abFreeMemory) {
            BSTScatterTableEntry_void_ptr_BSCompoundFrustum_ptr* entries = self->pTable;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, entries, 0);
            self->uiSize = 0;
            self->pTable = NULL;
        }
    } else {
        self->uiSize = 0;
    }
    self->uiFree = self->uiSize;
    self->uiLastFree = self->uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_DoClearVisibilityMap

// @f4 0x141cbdbb0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSCompoundFrustum_NoOpPreviousValueFunctor {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BSCompoundFrustum(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_BSCompoundFrustum_NoOpPreviousValueFunctor(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BSCompoundFrustum_NoOpPreviousValueFunctor(
    ScatterTableEntry* entries,
    uint32_t           auiHashValue,
    const uint64_t*    aKey,
    const uint64_t*    aValue) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->next) {
            phead->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = phead;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSCompoundFrustum(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, phead->key, 0);
                    ScatterTableEntry* pcoll = &entries[existingHash & (capacity - 1)];
                    if (phead == pcoll) {
                        freeEntry->Set(*aKey, *aValue, phead->next);
                        phead->next = freeEntry;
                    } else {
                        while (pcoll->next != phead) {
                            pcoll = pcoll->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            phead,
                            sizeof(ScatterTableEntry));
                        pcoll->next = freeEntry;
                        phead->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSCompoundFrustum_NoOpPreviousValueFunctor

// @f4 0x141cbdd20  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSCompoundFrustum_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_BSCompoundFrustum(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSCompoundFrustum_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSCompoundFrustum_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSCompoundFrustum_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BSCompoundFrustum(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSCompoundFrustum_BSTScatterTableKernel

// @f4 0x141cbddc0  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_NiPointer_BSMultiBoundRoom_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_NiPointer_BSMultiBoundRoom_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x141cbdf20  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPointer_BSMultiBoundRoom_BSTArrayHeapAllocator_dtor {
struct NiPointer_BSMultiBoundRoom { RefBase* m_pObject; };

struct BSTArray_NiPointer_BSMultiBoundRoom {
    NiPointer_BSMultiBoundRoom* pBuffer;
    uint64_t cap;
    uint32_t iSize;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_NiPointer_BSMultiBoundRoom_BSTArrayHeapAllocator_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void BSTArray_NiPointer_BSMultiBoundRoom::BSTArray_NiPointer_BSMultiBoundRoom_BSTArrayHeapAllocator_dtor() {
    NiPointer_BSMultiBoundRoom* p = pBuffer;
    if (p) {
        if (iSize) {
            size_t i = iSize;
            do {
                if (p->m_pObject) {
                    p->m_pObject->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        iSize = 0;
    }
    BSTArrayBase_dtor(&iSize);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace ns_BSTArray_NiPointer_BSMultiBoundRoom_BSTArrayHeapAllocator_dtor

// @f4 0x141cbdfe0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSCompoundFrustum {
struct BSTScatterTableEntry_void_ptr_BSCompoundFrustum_ptr {
    void* Key;
    void* Value;
    void* pNext;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    BSTScatterTableEntry_void_ptr_BSCompoundFrustum_ptr* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BSCompoundFrustum(BSTScatterTableEntry_void_ptr_BSCompoundFrustum_ptr* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BSCompoundFrustum(Collection* object)
{
    BSTScatterTableEntry_void_ptr_BSCompoundFrustum_ptr* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->pNext) {
                BSTScatterTableKernel_NoOpFunctor_BSCompoundFrustum(entry, &entry->Value);
                entry->pNext = 0;
            }
            ++entry;
        }
        BSTScatterTableEntry_void_ptr_BSCompoundFrustum_ptr* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BSCompoundFrustum

// @f4 0x141cbe190  bsmain/BSPortalGraph.cpp:139
namespace ns_DoClearVisibilityMap_operator_call {
void BSCompoundFrustum_Free(void*);

uint32_t DoClearVisibilityMap_operator_call(void*, void*, void* apItem)
{
    BSCompoundFrustum_Free(apItem);
    return BSContainer::Continue;
}
}   // namespace ns_DoClearVisibilityMap_operator_call

// @f4 0x141cbe1b0
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSCompoundFrustum(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x141cbe200
namespace ns_NiPointer_BSMultiBoundRoom_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* NiPointer_BSMultiBoundRoom_scalar_deleting_dtor(layout::NiPointer_BSMultiBoundRoom* self, uint32_t flags) {
    BSMultiBoundRoom* ref = self->m_pObject;
    if (ref != nullptr) {
        reinterpret_cast<NiRefObject*>(ref)->DecRefCount();
    }
    if (flags & 1) {
        HeapFree(reinterpret_cast<void**>(self));
    }
    return self;
}
}   // namespace ns_NiPointer_BSMultiBoundRoom_scalar_deleting_dtor

// @f4 0x141cbe270
namespace ns_BSPortalGraph_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPortalGraph_dtor(void*, int);

void* BSPortalGraph_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSPortalGraph_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSPortalGraph_scalar_deleting_dtor

// @f4 0x141cbe2d0
namespace ns_BSPortalGraphEntry_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPortalGraphEntry_dtor(void*, int);

void* BSPortalGraphEntry_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSPortalGraphEntry_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSPortalGraphEntry_scalar_deleting_dtor

// @f4 0x141cbe330  bscore/BSTArray.inl:602
namespace ns_BSTArray_NiPointer_BSMultiBoundRoom_BSTArrayHeapAllocator_Add {
class NiRefObject {
public:
    virtual ~NiRefObject();
    volatile long m_uiRefCount;
};

struct NiPointer {
    __forceinline NiPointer(const NiPointer& other) {
        m_pObject = other.m_pObject;
        NiRefObject* value = other.m_pObject;
        if (value) {
            _InterlockedIncrement(&value->m_uiRefCount);
        }
        m_pObject = value;
    }
    NiRefObject* m_pObject;
};

struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_NiPointer_BSMultiBoundRoom_BSTArrayHeapAllocator_Add(const NiPointer& value);
};

// Appends value.
uint32_t PointerArray::BSTArray_NiPointer_BSMultiBoundRoom_BSTArrayHeapAllocator_Add(const NiPointer& amValue) {
    uint32_t cap = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t iindex = AddUninitialized(functor, cap, sizeof(NiPointer));
    new (&static_cast<NiPointer*>(data)[iindex]) NiPointer(amValue);
    return iindex;
}
}   // namespace ns_BSTArray_NiPointer_BSMultiBoundRoom_BSTArrayHeapAllocator_Add

// @f4 0x141cbe3a0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSMultiBoundRoom {
struct NiPointerBSMultiBoundRoom;  // NiPointer<BSMultiBoundRoom>

// BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator>
struct NiPointerBSMultiBoundRoomArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerBSMultiBoundRoomArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<BSMultiBoundRoom>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSMultiBoundRoom

// @f4 0x141cbe3e0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSCompoundFrustum {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSCompoundFrustum(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSCompoundFrustum

// @f4 0x141cbe430  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiPointer_BSMultiBoundRoom_BSTArrayHeapAllocator_Clear {
struct NiPointer_BSMultiBoundRoom {
    RefBase* m_pObject;
};
struct Elem16 {
    RefBase* obj;
    uint64_t unk08;
};

struct BSTArray_NiPointer_BSMultiBoundRoom {
    NiPointer_BSMultiBoundRoom* pBuffer;
    uint64_t cap;
    uint32_t iSize;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_NiPointer_BSMultiBoundRoom_BSTArrayHeapAllocator_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void BSTArray_NiPointer_BSMultiBoundRoom::BSTArray_NiPointer_BSMultiBoundRoom_BSTArrayHeapAllocator_Clear(bool abFreeMemory) {
    NiPointer_BSMultiBoundRoom* p = pBuffer;
    if (p) {
        if (iSize) {
            size_t i = iSize;
            do {
                if (p->m_pObject) {
                    p->m_pObject->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (abFreeMemory) {
            BSTArrayHeapAllocator_Deallocate();
        }
        iSize = 0;
    }
}
}   // namespace ns_BSTArray_NiPointer_BSMultiBoundRoom_BSTArrayHeapAllocator_Clear

// @f4 0x141cbe4d0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSCompoundFrustum {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSCompoundFrustum(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSCompoundFrustum

// @f4 0x141cbe520  bscore/BSTArray.inl:1452
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTArray_NiPointer_BSMultiBoundRoom_BSTArrayHeapAllocator_DestructItems(RefCounted*** apThis, unsigned int aiStartIndex, unsigned int aiCount)
{
	RefCounted** ppEntry = *apThis + aiStartIndex;
	for (unsigned int i = 0; i < aiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}

// @f4 0x141cbe580  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSPortalGraph_2 {
struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    TableEntry* pTerminator;

    TableEntry* BSTScatterTableKernel_GetAt_BSPortalGraph_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_BSPortalGraph_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* presult = 0;
    if (apTable) {
        TableEntry* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry && pentry->next) {
            uint64_t k = aKey;
            do {
                if (pentry->key == k) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->next;
            } while (pentry && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSPortalGraph_2

// @f4 0x141cbe5e0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSCompoundFrustum {
void BSCRC32_GenerateCRC_uint64(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct BSTScatterTableEntry_void_ptr_BSCompoundFrustum_ptr {
    const void *Key;    // +0x00
    uint64_t Value;     // +0x08
    BSTScatterTableEntry_void_ptr_BSCompoundFrustum_ptr *pNext;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct BSTScatterTableBase {
    uint32_t unk000;      // +0x00
    uint32_t uiSize;        // +0x04
    uint32_t uiFree;      // +0x08
    uint32_t uiLastFree;      // +0x0c
    BSTScatterTableEntry_void_ptr_BSCompoundFrustum_ptr *pTerminator;       // +0x10
    uint64_t unk018;      // +0x18
    BSTScatterTableEntry_void_ptr_BSCompoundFrustum_ptr *pTable;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_BSCompoundFrustum(BSTScatterTableBase *table, const void **aKey, uint64_t *aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);

    BSTScatterTableEntry_void_ptr_BSCompoundFrustum_ptr *found = 0;
    BSTScatterTableEntry_void_ptr_BSCompoundFrustum_ptr *buckets = table->pTable;
    if (buckets) {
        uint64_t index = (table->uiSize - 1) & (uint64_t)hash;
        BSTScatterTableEntry_void_ptr_BSCompoundFrustum_ptr *entry = &buckets[index];
        if (entry && entry->pNext) {
            do {
                if (entry->Key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
                if (!entry)
                    break;
            } while (entry != table->pTerminator);
        }
    }

    bool result = found != 0;
    if (result)
        *aValue = found->Value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSCompoundFrustum

// @f4 0x141cbe680  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSCompoundFrustum {
// BSTScatterTableEntry<void*, BSCompoundFrustum*>: one slot of the hash table.
struct BSTScatterTableEntry_void_ptr_BSCompoundFrustum_ptr {
    void* Key;
    void* Value;
    BSTScatterTableEntry_void_ptr_BSCompoundFrustum_ptr* pNext;
};

// BSTScatterTableKernel for keys void* and values BSCompoundFrustum*: the counts of a hash table.
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry_void_ptr_BSCompoundFrustum_ptr* GetNewEntry(BSTScatterTableEntry_void_ptr_BSCompoundFrustum_ptr* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTScatterTableEntry_void_ptr_BSCompoundFrustum_ptr* BSTScatterTableKernel::GetNewEntry(BSTScatterTableEntry_void_ptr_BSCompoundFrustum_ptr* apTable)
{
    BSTScatterTableEntry_void_ptr_BSCompoundFrustum_ptr* presult = nullptr;
    if (uiFree) {
        uint32_t mask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            if (!apTable[uiLastFree].pNext) {
                presult = &apTable[uiLastFree];
            }
        } while (!presult);
        --uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSCompoundFrustum

// @f4 0x141cbe6e0  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_void_Hash_BSPortalGraph {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_void_Hash_BSPortalGraph(Context* context, Key** aKey)
{
    Handle handle;
    BSCRC32_GenerateCRC_uint64(&handle, *aKey, 0);
    return handle.value;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_void_Hash_BSPortalGraph

// @f4 0x141cbe770  bscore/BSTArray.inl:1478
namespace ns_BSTArray_NiPointer_BSMultiBoundRoom_BSTArrayHeapAllocator_MoveItems {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTArray_NiPointer_BSMultiBoundRoom_BSTArrayHeapAllocator_MoveItems(CharPtrArray* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(char*));
}
}   // namespace ns_BSTArray_NiPointer_BSMultiBoundRoom_BSTArrayHeapAllocator_MoveItems

// @f4 0x141cbe7a0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_MoveItems {
struct NiPointerNiNode;  // NiPointer<NiNode>

// BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator>
struct NiPointerNiNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerNiNodeArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 8  /* sizeof(NiPointer<NiNode>) */);
}
}   // namespace ns_BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_MoveItems

// @f4 0x141cbe7d0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSCompoundFrustum {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSCompoundFrustum()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSCompoundFrustum

// @f4 0x141cbe7e0  bscore/BSTScatterTable.h:1615
void* BSTScatterTableDefaultKVStorage_void_BSCompoundFrustum_QKey(void* value)
{
    return value;
}

// @f4 0x141cbe7f0  bscore/BSTScatterTable.h:77
namespace ns_BSTScatterTableEntry_QKey_BSCompoundFrustum {
// Returns its argument unchanged.
void* BSTScatterTableEntry_QKey_BSCompoundFrustum(void* object)
{
    return object;
}
}   // namespace ns_BSTScatterTableEntry_QKey_BSCompoundFrustum

// @f4 0x141cbe800  bsmain/BSPortalGraph.h:85
namespace ns_BSPortalGraphEntry_QRoomAccumList {
class BSPortalGraphEntry;
// lea rax, [rcx + 0x18]. // src: reasoned name

void* BSPortalGraphEntry_QRoomAccumList(BSPortalGraphEntry* self)
{
    return (char*)self + 0x18;
}
}   // namespace ns_BSPortalGraphEntry_QRoomAccumList

// @f4 0x141cbe810  bscore/BSTScatterTable.h:163
extern char BSTScatterTableKernel_deadbeef_BSCompoundFrustum;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BSCompoundFrustum() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BSCompoundFrustum() const
{
    return &BSTScatterTableKernel_deadbeef_BSCompoundFrustum;
}

// @f4 0x141cbe820  bscore/BSTScatterTable.h:1616
// lea rax, [rcx + 8]. // src: reasoned name

void* BSTScatterTableDefaultKVStorage_void_BSCompoundFrustum_QValue(void* self)
{
    return (char*)self + 8;
}

// @f4 0x141cbe830  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BSCompoundFrustum {
// lea rax, [rcx + 8]. // src: reasoned name

void* BSTScatterTableEntry_QValue_BSCompoundFrustum(void* self)
{
    return (char*)self + 8;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BSCompoundFrustum

// @f4 0x141cbe840  bsmain/BSPortalGraph.h:154
namespace ns_BSPortalGraphEntry_QWorldID {
struct BSPortalGraphEntry {
    char m_pad[0x140];
    int uiWorldID;
    int QWorldID();
};

int BSPortalGraphEntry::QWorldID() { return uiWorldID; }
}   // namespace ns_BSPortalGraphEntry_QWorldID

// @f4 0x141cbe850  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSCompoundFrustum {

struct BSTScatterTableEntry_void_ptr_BSCompoundFrustum_ptr
{
	void* Key;
	void* Value;
	BSTScatterTableEntry_void_ptr_BSCompoundFrustum_ptr* pNext;
};

struct BSTScatterTableBase
{
	uint32_t unk00;
	uint32_t uiSize;
	uint32_t uiFree;
	uint32_t uiLastFree;
	BSTScatterTableEntry_void_ptr_BSCompoundFrustum_ptr* pTerminator;
	void* unk18;
	BSTScatterTableEntry_void_ptr_BSCompoundFrustum_ptr* pTable;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BSCompoundFrustum_BSTScatterTableHeapAllocator(BSTScatterTableBase* table, BSTScatterTableEntry_void_ptr_BSCompoundFrustum_ptr* entries, uint32_t hash, BSTScatterTableEntry_void_ptr_BSCompoundFrustum_ptr* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_BSCompoundFrustum(BSTScatterTableBase* table)
{
	uint32_t oldCapacity = table->uiSize;
	BSTScatterTableEntry_void_ptr_BSCompoundFrustum_ptr* poldTable = table->pTable;
	uint32_t uinewsize = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	BSTScatterTableEntry_void_ptr_BSCompoundFrustum_ptr* entries = static_cast<BSTScatterTableEntry_void_ptr_BSCompoundFrustum_ptr*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, uinewsize * sizeof(BSTScatterTableEntry_void_ptr_BSCompoundFrustum_ptr), 0, false));
	table->uiSize = uinewsize;
	table->uiFree = uinewsize;
	table->pTable = entries;
	table->uiLastFree = uinewsize;
	if (entries)
	{
		BSTScatterTableEntry_void_ptr_BSCompoundFrustum_ptr* slot = entries;
		for (uint32_t n = uinewsize; n != 0; --n)
		{
			slot->pNext = NULL;
			++slot;
		}
	}
	if (!poldTable)
		return;
	BSTScatterTableEntry_void_ptr_BSCompoundFrustum_ptr* pentry = poldTable;
	uint32_t uioldsize = oldCapacity;
	while (uioldsize)
	{
		--uioldsize;
		if (pentry->pNext)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, pentry->Key, 0);
			BSTScatterTableKernel_SetAt_BSCompoundFrustum_BSTScatterTableHeapAllocator(table, table->pTable, hash, pentry);
		}
		++pentry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSCompoundFrustum

// @f4 0x141cbe960  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_BSCompoundFrustum {
// BSTHashMapBase_RemoveAt_BSCompoundFrustum: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_BSCompoundFrustum(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_RemoveAt_BSCompoundFrustum(void* const& a_key, void* a_value);
};
void Owner::BSTHashMapBase_RemoveAt_BSCompoundFrustum(void* const& aKey, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_BSCompoundFrustum(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_BSCompoundFrustum

// @f4 0x141cbe9c0  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_BSCompoundFrustum {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct BSTScatterTableKernel_AlwaysMatchExtractValueFunctor {
    void* pValueStore;
};

void BSTScatterTableKernel_ConditionalRemoveAt_BSCompoundFrustum(Arg* a, Arg* b, Arg* c, Arg* d, BSTScatterTableKernel_AlwaysMatchExtractValueFunctor* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_BSCompoundFrustum(Arg* a, Arg* apTable, Arg* auiHashValue, Arg* aKey, void* aValue)
{
    BSTScatterTableKernel_AlwaysMatchExtractValueFunctor functor;
    functor.pValueStore = aValue;
    BSTScatterTableKernel_ConditionalRemoveAt_BSCompoundFrustum(a, apTable, auiHashValue, aKey, &functor);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_BSCompoundFrustum

// @f4 0x141cbe9f0  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_BSCompoundFrustum {
// BSTScatterTableBase_RemoveAtImpl_BSCompoundFrustum: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_BSCompoundFrustum(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_BSCompoundFrustum(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_RemoveAtImpl_BSCompoundFrustum(void* const& aKey, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_BSCompoundFrustum(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_BSCompoundFrustum

// @f4 0x141cbea50  bscore/BSTArray.inl:1146
namespace ns_BSTArray_NiPointer_BSMultiBoundRoom_BSTArrayHeapAllocator_RemoveFast {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A BSTArray of counted pointers.
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
	void BSTArray_NiPointer_BSMultiBoundRoom_BSTArrayHeapAllocator_RemoveFast(uint32_t a_index, uint32_t a_count);
};

// Removes a_count elements from a_index: releases them, then moves the last elements of the array into the gap.
void PointerArray::BSTArray_NiPointer_BSMultiBoundRoom_BSTArrayHeapAllocator_RemoveFast(uint32_t aiIndex, uint32_t aiHowMany)
{
	uint32_t tail = size - aiIndex - aiHowMany;
	uint32_t iitemsToMove = tail < aiHowMany ? tail : aiHowMany;
	NiPointer<NiRefObject>* items = static_cast<NiPointer<NiRefObject>*>(data) + aiIndex;
	for (uint32_t i = 0; i < aiHowMany; ++i)
		items[i].Release();
	MoveItems(data, aiIndex, size - iitemsToMove, iitemsToMove, sizeof(NiPointer<NiRefObject>));
	size -= aiHowMany;
}
}   // namespace ns_BSTArray_NiPointer_BSMultiBoundRoom_BSTArrayHeapAllocator_RemoveFast

// @f4 0x141cbeaf0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_RemoveFast {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A BSTArray of counted pointers.
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
	void BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_RemoveFast(uint32_t a_index, uint32_t a_count);
};

// Removes a_count elements from a_index: releases them, then moves the last elements of the array into the gap.
void PointerArray::BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_RemoveFast(uint32_t aiIndex, uint32_t aiHowMany)
{
	uint32_t tail = size - aiIndex - aiHowMany;
	uint32_t iitemsToMove = tail < aiHowMany ? tail : aiHowMany;
	NiPointer<NiRefObject>* items = static_cast<NiPointer<NiRefObject>*>(data) + aiIndex;
	for (uint32_t i = 0; i < aiHowMany; ++i)
		items[i].Release();
	MoveItems(data, aiIndex, size - iitemsToMove, iitemsToMove, sizeof(NiPointer<NiRefObject>));
	size -= aiHowMany;
}
}   // namespace ns_BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_RemoveFast

// @f4 0x141cbeb90  bscore/BSTArray.inl:451
namespace ns_BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 8);
}
}   // namespace ns_BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x141cbebe0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSCompoundFrustum_BSTScatterTableHeapAllocator {
struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSCompoundFrustum(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSCompoundFrustum_BSTScatterTableHeapAllocator(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->pTerminator;
            --table->uiFree;
            inserted = true;
        } else {
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_BSCompoundFrustum(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, phead->key, 0);
            ScatterEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead) {
                    pcoll = pcoll->next;
                }
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->pTerminator;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSCompoundFrustum_BSTScatterTableHeapAllocator

// @f4 0x141cbed30  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSCompoundFrustum_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSCompoundFrustum_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSCompoundFrustum(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSCompoundFrustum_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSCompoundFrustum_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BSCompoundFrustum(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSCompoundFrustum_BSTScatterTableHeapAllocator

// @f4 0x142af47d0  bsmain/BSPortalGraph.cpp:89
namespace ns_init_VisMapLock {
extern unsigned char VisMapLock[];
void BSReadWriteLock_ctor(void*);

void init_VisMapLock()
{
    BSReadWriteLock_ctor(VisMapLock);
}
}   // namespace ns_init_VisMapLock

// @f4 0x142af47e0  bsmain/BSPortalGraph.cpp:33
namespace ns_init_kAlwaysQueueCrit {
void atexit_kAlwaysQueueCrit();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_kAlwaysQueueCrit()
{
    atexit_atonexit(atexit_kAlwaysQueueCrit);
}
}   // namespace ns_init_kAlwaysQueueCrit

// @f4 0x142bfe510
namespace ns_atexit_kAlwaysQueueCrit {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_kAlwaysQueueCrit()
{
}
}   // namespace ns_atexit_kAlwaysQueueCrit
