// Functions of shared/distantterrain/BGSTerrainChunk in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include <Windows.h>
#include <string.h>

// @f4 0x1407bd010
namespace ns_BGSBtrDB_AttachWaterFunctor_operator_call {
struct Object;
struct Object2;
struct Object3;
struct AttachWaterFunctor;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

struct Object
{
    Object2* m0;
};

struct Object2
{
    uint8_t pad0[0x20];
    Object3* m20;
};

struct Object3
{
    Object7* m0;
    uint8_t pad8[0x8];
    Object5* m10;
    uint8_t pad18[0x9];
    unsigned char m21;
    unsigned char m22;
};

struct AttachWaterFunctor
{
    unsigned char m0;
};

struct Object5
{
    uint8_t pad0[0x128];
    void* m128;
    uint8_t pad130[0x4];
    unsigned short m134;
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void* vf10();
};

struct Object7
{
    Object8* m0;
};

struct Object8
{
    uint8_t pad0[0x8];
    void* m8;
};

struct StackObj30
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
    int m18;
};

extern void* BSTSingletonSDMBase_pinstanceS_32;
extern void* BGSTerrainManager_spWaterNode;
void* TESWaterSystem_AddLODWater(void*, void*, void*, void*, void*, unsigned char);
void* TESWaterSystem_RemoveLODWater(void*, void*, void*, void*);
void* NiAVObject_Update(void*, void*);

int BGSBtrDB_AttachWaterFunctor_operator_call(AttachWaterFunctor* apThis, void* __formal, Object* aHandle)
{
    Object3* value11 = aHandle->m0->m20;
    if (value11 != 0)
    {
        Object5* value3 = value11->m10;
        if (((value3 != 0 && value11->m22 != apThis->m0) && value11->m21 != 0) && value3->m134 != 0)
        {
            StackObj30 upd;
            for (unsigned int cur = 0; cur < (unsigned int)value3->m134; cur++)
            {
                Object6* sub = (Object6*)(((void**)value3->m128)[cur]);
                void* result = sub->vf10();
                if (apThis->m0 != 0)
                {
                    TESWaterSystem_AddLODWater(BSTSingletonSDMBase_pinstanceS_32, result, value11->m0->m0->m8, BGSTerrainManager_spWaterNode, value3, 1);
                    upd.m0 = 0;
                    upd.m8 = 0;
                    upd.m10 = 0;
                    upd.m18 = 0;
                    NiAVObject_Update(BGSTerrainManager_spWaterNode, &upd);
                }
                else
                {
                    TESWaterSystem_RemoveLODWater(BSTSingletonSDMBase_pinstanceS_32, result, BGSTerrainManager_spWaterNode, value3);
                }
            }
            (&value11->m22)[0] = apThis->m0;
        }
    }
    return 1;
}
}   // namespace ns_BGSBtrDB_AttachWaterFunctor_operator_call

// @f4 0x1407bd190
namespace ns_BGSBtrDB_OutputModelInfoFunctor_operator_call {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

int FormatTextBuffer(char* buf, size_t size, const char* fmt, ...);

extern const char string_485[];

struct Node
{
    virtual void Dummy00();
    virtual void Release();             // slot 1
    uint32_t refCount;                      // 0x08
    char pad0c[4];
    char name[0x5c];                    // 0x10
    float value;                        // 0x6c
};

struct Inner
{
    char pad00[0x18];
    Node* node;               // 0x18
};

struct Outer
{
    char pad00[0x20];
    Inner* inner;             // 0x20
};

struct Sink
{
    char pad00[0x20];
};

const char* BSFixedString_QString(const void* name);
void NiBinaryStream_PutS(void* target, void* text);


struct Logger2
{
    void* target;                       // 0x00
    char text[0x184];                   // 0x08
    uint32_t threshold;                 // 0x18c

    int BGSBtrDB_OutputModelInfoFunctor_operator_call(void* unused, Outer** pOuter);
};

int Logger2::BGSBtrDB_OutputModelInfoFunctor_operator_call(void* unused, Outer** pOuter)
{
    Node* node = (*pOuter)->inner->node;
    if (node)
        _InterlockedIncrement((long*)&node->refCount);
    if ((uint32_t)node->refCount > threshold)
    {
        const char* name = BSFixedString_QString(node->name);
        FormatTextBuffer(text, 0x184, string_485, node->refCount, name ? name : "unnamed node", (double)node->value);
        if (target)
            NiBinaryStream_PutS(target, text);
    }
    if (AtomicDecrement((long*)&node->refCount) == 0)
        node->Release();
    return 1;
}
}   // namespace ns_BGSBtrDB_OutputModelInfoFunctor_operator_call

// @f4 0x1407bd250
namespace ns_BGSBtrDB_UpdateMultiBoundVisibilityFunctor_operator_call {
// A position in the world.
struct GeometryRefreshPoint {
    GeometryRefreshPoint(const GeometryRefreshPoint& other) : x(other.x), y(other.y), z(other.z) {}

    float x;  // 00
    float y;  // 04
    float z;  // 08
};

// What the refresh visitor captures: the shader data and the object whose position (+0xA0) is used.
struct GeometryRefreshCapture {
    void* shader;    // 00
    char* object;    // 08
};

// A node with two geometry pieces (+0x10 and +0x18) and the object that decides whether they show (+0x00).
struct GeometryRefreshNode {
    void* owner;      // 00
    char unk08[0x08]; // 08
    char* second;     // 10
    char* first;      // 18
};

// The item being visited: its node at +0x20.
struct GeometryRefreshItem {
    char unk00[0x20];             // 00
    GeometryRefreshNode* node;    // 20
};

extern void* BSShaderManager_St;  // the shader manager

bool BGSTerrainNode_CheckNodeIntersectsViewFrustum2D(void* owner);                                                       // whether the pieces show
void ShadowSceneNode_UpdateMultiboundVisibility_BSMultiBoundNode_NiPoint3_BSCullingProcess(void* manager, char* geometry, GeometryRefreshPoint* position, void* shader);  // refreshes a piece

// Sets the draw state of a geometry piece (+0x140 -> +0x18 -> +0x10).
inline void GeometryRefreshSetState(char* geometry, uint32_t state)
{
    char* properties = *reinterpret_cast<char**>(geometry + 0x140);
    *reinterpret_cast<uint32_t*>(*reinterpret_cast<char**>(properties + 0x18) + 0x10) = state;
}

// src: reasoned name (a capturing visitor; the real name is not known yet).
// For an item's node: when its owner says the pieces show, resets each piece's draw state and refreshes it at the
// captured object's position; otherwise marks each piece hidden (state 2). Keeps visiting.
uint32_t BGSBtrDB_UpdateMultiBoundVisibilityFunctor_operator_call(GeometryRefreshCapture* capture, void* unused, GeometryRefreshItem** item)
{
    GeometryRefreshPoint position(*reinterpret_cast<GeometryRefreshPoint*>(capture->object + 0xA0));
    GeometryRefreshNode* node = (*item)->node;
    if (node) {
        char* first = node->first;
        char* second = node->second;
        if (BGSTerrainNode_CheckNodeIntersectsViewFrustum2D(node->owner)) {
            if (first) {
                GeometryRefreshSetState(first, 0);
                ShadowSceneNode_UpdateMultiboundVisibility_BSMultiBoundNode_NiPoint3_BSCullingProcess(BSShaderManager_St, first, &position, capture->shader);
            }
            if (second) {
                GeometryRefreshSetState(second, 0);
                ShadowSceneNode_UpdateMultiboundVisibility_BSMultiBoundNode_NiPoint3_BSCullingProcess(BSShaderManager_St, second, &position, capture->shader);
            }
        } else {
            if (first) {
                GeometryRefreshSetState(first, 2);
            }
            if (second) {
                GeometryRefreshSetState(second, 2);
            }
        }
    }
    return 1;
}
}   // namespace ns_BGSBtrDB_UpdateMultiBoundVisibilityFunctor_operator_call

// @f4 0x1407bd360
namespace ns_BSResource_EntryDB_BGSBtrDB_DBTraits_scalar_deleting_dtor {
struct MemoryManager;
struct BtrResourceEntryDatabase
{
    BtrResourceEntryDatabase* BSResource_EntryDB_BGSBtrDB_DBTraits_scalar_deleting_dtor(uint32_t deleteFlags);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void BSResource_EntryDB_BGSBtrDB_DBTraits_dtor(BtrResourceEntryDatabase* database);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

inline void FreeEntryDatabase(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

BtrResourceEntryDatabase* BtrResourceEntryDatabase::BSResource_EntryDB_BGSBtrDB_DBTraits_scalar_deleting_dtor(uint32_t deleteFlags)
{
    BSResource_EntryDB_BGSBtrDB_DBTraits_dtor(this);
    if (deleteFlags & 1)
        FreeEntryDatabase(this);
    return this;
}
}   // namespace ns_BSResource_EntryDB_BGSBtrDB_DBTraits_scalar_deleting_dtor

// @f4 0x1407bd3c0
namespace ns_BGSTerrainChunk_scalar_deleting_dtor {
// Deleting destructor: runs the destructor, then returns the block to the heap when bit 0 of the flags is set.
class HeapManager;
extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(HeapManager* manager, int* state);
void MemoryManager_Deallocate(HeapManager* manager, void* block, bool aligned);

struct Object
{
    void BGSTerrainChunk_dtor();
    Object* BGSTerrainChunk_scalar_deleting_dtor(uint32_t flags);
};

Object* Object::BGSTerrainChunk_scalar_deleting_dtor(uint32_t flags)
{
    BGSTerrainChunk_dtor();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BGSTerrainChunk_scalar_deleting_dtor

// @f4 0x1407bd420
namespace ns_BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_BGSTerrainChunk {
// Releases a tracked allocation after tearing down its two owned references.
// BSFixedString_dtor releases the tracked form at offset 0x20; BGSBtrDB_DBTraits_ArgsType_dtor drops
// the two remaining references held by the object.  // src: reasoned name
void BSFixedString_dtor(void* form);
void BGSBtrDB_DBTraits_ArgsType_dtor(void* object);
void MemoryManager_UpdateInitState(void* manager, BSSpinLock* lock);
void MemoryManager_Deallocate(void* manager, void* block, bool aligned);

extern char MemoryManager_Instance_cbuffer[];
extern BSSpinLock MemoryManager_Instance_uiinitFence;

void* ReleaseTrackedAllocation(void* object, uint32_t flags)
{
    char* base = static_cast<char*>(object);
    BSFixedString_dtor(base + 0x20);
    BGSBtrDB_DBTraits_ArgsType_dtor(base);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence.owningThread != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, base, false);
    }
    return object;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_BGSTerrainChunk

// @f4 0x1407bd4c0
namespace ns_BSResource_Streamer_AcquireEntry_BGSTerrainChunk {
struct Resource;
struct Owner;
struct Request;
struct ResourceHandle { Resource* resource; };
struct OwnerHandle { Owner* owner; };

struct RequestSlot
{
    uint64_t sequence;
    uint64_t state;
    void* source;
    void* destination;
    ResourceHandle primary;
    ResourceHandle secondary;
    OwnerHandle owner;
    Request* request;
};

struct RequestDetails
{
    uint64_t key;
    uint32_t offset;
    uint32_t length;
    ResourceHandle primary;
    ResourceHandle secondary;
    OwnerHandle owner;
};

struct RequestPool
{
    const RequestSlot* Slots() const
    {
        const size_t slotOffset = 0x2000;
        return reinterpret_cast<const RequestSlot*>(reinterpret_cast<const char*>(this) + slotOffset);
    }

    RequestDetails* Details()
    {
        const size_t detailOffset = 0xe400;
        return reinterpret_cast<RequestDetails*>(reinterpret_cast<char*>(this) + detailOffset);
    }
};
ResourceHandle& BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_2(ResourceHandle& destination, ResourceHandle& source);
OwnerHandle& BSFixedString_operator_assign_BSFixedString(OwnerHandle& destination, const OwnerHandle& source);

Request* BSResource_Streamer_AcquireEntry_BGSTerrainChunk(RequestPool* pool, RequestSlot* slot, RequestDetails* details)
{
    Request* request = slot->request;
    const uint32_t index = static_cast<uint32_t>(slot - pool->Slots());
    RequestDetails& record = pool->Details()[index];
    details->key = record.key;
    details->offset = record.offset;
    details->length = record.length;
    BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_2(details->primary, record.primary);
    BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_2(details->secondary, record.secondary);
    BSFixedString_operator_assign_BSFixedString(details->owner, record.owner);
    slot->request = 0;
    return request;
}
}   // namespace ns_BSResource_Streamer_AcquireEntry_BGSTerrainChunk

// @f4 0x1407bd560
namespace ns_BSResource_REntryCache_AcquireIfExist_BGSTerrainChunk {
struct _1407bd560_VolInt {
    volatile long v;
    _1407bd560_VolInt() {}
    explicit _1407bd560_VolInt(long x) : v(x) {}
};

static __forceinline long _1407bd560_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _1407bd560_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_AcquireIfExistImpl_BGSTerrainChunk(_1407bd560_Lock* self, void* arg);
}


struct _1407bd560_Lock {
    _1407bd560_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _1407bd560_Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = _1407bd560_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock(void* arg);
};


void _1407bd560_Lock::WithReadLock(void* arg) {
    LockRead();
    BSResource_REntryCache_AcquireIfExistImpl_BGSTerrainChunk(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace ns_BSResource_REntryCache_AcquireIfExist_BGSTerrainChunk

// @f4 0x1407bd610
namespace ns_BSResource_REntryCache_AcquireIfExistImpl_BGSTerrainChunk {
struct Key
{
    uint32_t lo;    // 00
    uint32_t hi;    // 04
    uint32_t extra; // 08

    uint64_t Wide() const { return ((uint64_t)hi << 32) | lo; }
    bool operator==(const Key& a_rhs) const { return (Wide() == a_rhs.Wide()) & (extra == a_rhs.extra); }
};

struct Entry
{
    Key key;                // 00
    volatile long refCount; // 0C
};

extern Entry BSResource_REntryCache_deadbeef_11;

Entry** BSResource_REntryCache_Search_BGSTerrainChunk(void* a_map, const Key* a_key, Entry* a_sentinel);

Entry* BSResource_REntryCache_AcquireIfExistImpl_BGSTerrainChunk(void* a_map, const Key* a_key)
{
    Entry* result = 0;
    Entry** slot = BSResource_REntryCache_Search_BGSTerrainChunk(a_map, a_key, &BSResource_REntryCache_deadbeef_11);
    if (slot) {
        Entry* entry = *slot;
        if (entry && entry != &BSResource_REntryCache_deadbeef_11 && entry->key == *a_key) {
            _InterlockedIncrement(&entry->refCount);
            _mm_mfence();
            result = entry;
        }
    }
    return result;
}
}   // namespace ns_BSResource_REntryCache_AcquireIfExistImpl_BGSTerrainChunk

// @f4 0x1407bd690
namespace ns_BSResource_REntryCache_AcquireReadCtrl_BGSTerrainChunk {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}
};

void BSResource_REntryCache_AcquireReadCtrl_BGSTerrainChunk(Ctrl* apCtrl, BSSafeSleep& arSleep)
{
	long iExpected = apCtrl->iValue & 0x7fffffff;
	long iOld;
	while ((iOld = apCtrl->CompareExchange(iExpected, iExpected + 1)) != iExpected)
	{
		if (iOld < 0)
		{
			arSleep.Wait();
			iExpected = apCtrl->iValue;
		}
		else
			iExpected = iOld;
		iExpected &= 0x7fffffff;
	}
}
}   // namespace ns_BSResource_REntryCache_AcquireReadCtrl_BGSTerrainChunk

// @f4 0x1407bd720
namespace ns_BSResource_REntryCache_AcquireWriteCtrl_BGSTerrainChunk {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}
};

void BSResource_REntryCache_AcquireWriteCtrl_BGSTerrainChunk(Ctrl* apCtrl, BSSafeSleep& arSleep)
{
	while (apCtrl->CompareExchange(0, 0x80000000) != 0)
		arSleep.Wait();
	_mm_mfence();
}
}   // namespace ns_BSResource_REntryCache_AcquireWriteCtrl_BGSTerrainChunk

// @f4 0x1407bd7a0
namespace ns_BSTObjectArena_Add_BGSTerrainChunk {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** BSTObjectArena_Reserve_BGSTerrainChunk(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_Add_BGSTerrainChunk(PointerBlockPool* pool, void* const* value)
{
    void** slot = BSTObjectArena_Reserve_BGSTerrainChunk(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace ns_BSTObjectArena_Add_BGSTerrainChunk

// @f4 0x1407bd7d0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BGSTerrainChunk {
struct LockFreeQueue {
    void* items[0x400];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_Add_BGSTerrainChunk(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_Add_BGSTerrainChunk(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x3ff) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x3ff] = item;
    long tail = writeTail;
    if (items[tail & 0x3ff]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x3ff]);
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BGSTerrainChunk

// @f4 0x1407bd8f0
namespace ns_BSTObjectArena_Begin_BGSTerrainChunk {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x400;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_Begin_BGSTerrainChunk(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_Begin_BGSTerrainChunk

// @f4 0x1407bd960
namespace ns_BSResource_EntryDBBase_CallFactoryCreate_BGSTerrainChunk {
// The record whose member at +0x20 is handed on.
struct Recordbd960
{
	void* unk00;     // 00
	void* unk08;     // 08
	void* unk10;     // 10
	void* unk18;     // 18
	void* m_member;  // 20
};

// The first argument: a handle passed by value, with a destructor; this callback does not use it.
struct Contextbd960
{
	void* m_value;  // 00

	~Contextbd960() {}
};

void BGSBtrDB_DBTraits_Create(void* a_first, void* a_second, void* a_third, void** a_member);

// A callback: drops its first argument, hands the next three on with the address of the record's member at +0x20.
void BSResource_EntryDBBase_CallFactoryCreate_BGSTerrainChunk(Contextbd960 a_context, void* a_first, void* a_second, void* a_third, Recordbd960* a_record)
{
	BGSBtrDB_DBTraits_Create(a_first, a_second, a_third, &a_record->m_member);
}
}   // namespace ns_BSResource_EntryDBBase_CallFactoryCreate_BGSTerrainChunk

// @f4 0x1407bd9a0
namespace ns_BSResource_EntryDBBase_CallWaitForEntry_BGSTerrainChunk {
// An 8-byte record passed by value.
struct Extra
{
	void* m_ptr;  // 00
};

void BSResource_EntryDBBaseUtil_WaitForEntry(void* a_target, bool a_flag, unsigned int a_value, Extra a_extra);

// A handler that forwards to BSResource_EntryDBBaseUtil_WaitForEntry; it keeps no state used here.
struct Handler
{
	void BSResource_EntryDBBase_CallWaitForEntry_BGSTerrainChunk(void* a_target, bool a_flag, unsigned int a_value, Extra a_extra);
};

// Forwards the target, flag, value and the by-value record to BSResource_EntryDBBaseUtil_WaitForEntry.
void Handler::BSResource_EntryDBBase_CallWaitForEntry_BGSTerrainChunk(void* a_target, bool a_flag, unsigned int a_value, Extra a_extra)
{
	BSResource_EntryDBBaseUtil_WaitForEntry(a_target, a_flag, a_value, a_extra);
}
}   // namespace ns_BSResource_EntryDBBase_CallWaitForEntry_BGSTerrainChunk

// @f4 0x1407bd9d0
namespace ns_BSResource_EntryDBBase_CancelEntry_BGSTerrainChunk {
struct EntryNode {
    uint64_t fields[4];
};

extern "C" int32_t BSResource_EntryDBBaseUtil_TryFailEntryAction(EntryNode* apEntry);
extern "C" void BSResource_EntryQueue_Push_TES_3(void* apQueue, EntryNode* apEntry);

struct QueueSlot {
    EntryNode* pHead;
    EntryNode** ppTail;
    uint64_t uiLock;

    void Push(EntryNode* apEntry) {
        BSResource_EntryQueue_Push_TES_3(this, apEntry);
    }
};

struct BucketQueue {
    QueueSlot Buckets[128];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode* apEntry) {
        uint32_t s = uiStep + (128U - 1U);
        Buckets[s & (128U - 1U)].Push(apEntry);
    }
};

struct EntryDBBase {
    uint64_t aHeader[9920];
    BucketQueue CancelQueue;

    void CancelEntry(EntryNode* apEntry);
};

// src: PC_PDB_2019 0x1407bd9d0
void EntryDBBase::CancelEntry(EntryNode* apEntry) {
    if (BSResource_EntryDBBaseUtil_TryFailEntryAction(apEntry) == 1) {
        CancelQueue.Push(apEntry);
    }
}
}   // namespace ns_BSResource_EntryDBBase_CancelEntry_BGSTerrainChunk

// @f4 0x1407bda20
namespace ns_BSResource_EntryDB_BGSBtrDB_DBTraits_CancelLoads {
struct Object;

struct Object
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

void BSResource_EntryDBBase_EmptyLoadQueue_BGSTerrainChunk(void*);

void BSResource_EntryDB_BGSBtrDB_DBTraits_CancelLoads(Object* apArg1)
{
    BSResource_EntryDBBase_EmptyLoadQueue_BGSTerrainChunk(&apArg1->m100);
}
}   // namespace ns_BSResource_EntryDB_BGSBtrDB_DBTraits_CancelLoads

// @f4 0x1407bda30
namespace ns_BSTObjectArena_Clear_BGSTerrainChunk {
// One block of the arena: 128 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[128];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void BSTObjectArena_Clear_BGSTerrainChunk(ObjectArena* arena, bool release)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 128) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, release);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, release);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (release) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BGSTerrainChunk

// @f4 0x1407bdb80
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BGSTerrainChunk {
// BSTLocklessQueue_PtrMultiProdCons_Clear_BGSTerrainChunk: clears the object's 0x2000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object {
    void BSTLocklessQueue_PtrMultiProdCons_Clear_BGSTerrainChunk();

    uint64_t       table[0x400];  // 0
    Bucket buckets[4];    // 2000
};

void Object::BSTLocklessQueue_PtrMultiProdCons_Clear_BGSTerrainChunk()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BGSTerrainChunk

// @f4 0x1407bdbc0
namespace ns_BSResource_REntryCache_Clear_BGSTerrainChunk {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}

	long Exchange(volatile long aiValue)
	{
		return _InterlockedExchange(&iValue, aiValue);
	}
};

struct Cache
{
	Ctrl kCtrl;
	void** ppEntries;
	unsigned int uiCount;
	unsigned int uiA;
	unsigned int uiB;

	void AcquireWriteCtrl(BSSafeSleep& arSleep)
	{
		while (kCtrl.CompareExchange(0, 0x80000000) != 0)
			arSleep.Wait();
		_mm_mfence();
	}

	void ReleaseWriteCtrl()
	{
		_mm_mfence();
		kCtrl.Exchange(0);
	}
};

void BSResource_REntryCache_Clear_BGSTerrainChunk(Cache* apThis)
{
	BSSafeSleep kSleep;
	kSleep.uiCount = 0;
	apThis->AcquireWriteCtrl(kSleep);
	for (unsigned int i = 0; i < apThis->uiCount; ++i)
		apThis->ppEntries[i] = 0;
	apThis->uiA = 0;
	apThis->uiB = 0;
	apThis->ReleaseWriteCtrl();
}
}   // namespace ns_BSResource_REntryCache_Clear_BGSTerrainChunk

// @f4 0x1407bdc80
namespace ns_BSTObjectArena_ClearFront_BGSTerrainChunk {
// BSTObjectArena_ClearFront_BGSTerrainChunk: drops the oldest slot of a pool that keeps its slots in linked blocks of 128. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[128];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_ClearFront_BGSTerrainChunk(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_ClearFront_BGSTerrainChunk(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 128)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace ns_BSTObjectArena_ClearFront_BGSTerrainChunk

// @f4 0x1407bdea0
namespace ns_BSResource_REntryCache_Create_BGSTerrainChunk {
struct HeapObject {
    uint8_t field_00[0x18];
    void* field_18;
    void* field_20;
    uint32_t field_28;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(char* heap, int* state);
void* MemoryManager_Allocate(char* heap, size_t size, uint32_t alignment, bool flag);
void BSResource_EntryBase_ctor_BSResource_ID(HeapObject* object, void* argument);

// Allocates a heap object, initialises its base and clears its trailing fields.
HeapObject* BSResource_REntryCache_Create_BGSTerrainChunk(void* owner, void* argument)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    HeapObject* object = static_cast<HeapObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(HeapObject), 0, false));
    if (object) {
        BSResource_EntryBase_ctor_BSResource_ID(object, argument);
        object->field_18 = 0;
        object->field_20 = 0;
        object->field_28 = 0;
        return object;
    }
    return 0;
}
}   // namespace ns_BSResource_REntryCache_Create_BGSTerrainChunk

// @f4 0x1407bdf20
namespace ns_BSResource_EntryDB_BGSBtrDB_DBTraits_Demand {
extern "C" void* BSResource_ID_ctor_char(void* p0);
extern "C" void* BSResource_EntryDBBase_Demand_BGSTerrainChunk(void* a0, void* a1, void* a2, void* a3, unsigned char a4, void* a5);

// src: reasoned name
// Forwards to the sub-object at offset 0x100, after a helper call
// resolves an extra operand; byte and stack arguments pass through.
void* forward_to_member(void* a0, void* a1, void* a2, unsigned char a3, void* a4)
{
    void* resolved[2];
    return BSResource_EntryDBBase_Demand_BGSTerrainChunk(static_cast<char*>(a0) + 0x100, a1,
                 BSResource_ID_ctor_char(&resolved[0]), a2, a3, a4);
}
}   // namespace ns_BSResource_EntryDB_BGSBtrDB_DBTraits_Demand

// @f4 0x1407bdf90
namespace ns_BSResource_EntryDBBase_Demand_BGSTerrainChunk {
struct Entry;
struct EntryKey;

void BSResource_REntryCache_NoOpFunctor_BGSTerrainChunk(Entry* entry);

// The per-thread context a lookup holds while it may create an entry.
struct ThreadContext {
    bool BSResource_SDirectory2_Exists(const EntryKey* key);
    void BSResource_SDirectory2_HandlePolicy_ReleaseReader();
};

// Holds the calling thread's context for the duration of a lookup.
struct ThreadContextScope {
    ThreadContextScope* BSResource_SDirectory2_GetReader();
    void Release() { context->BSResource_SDirectory2_HandlePolicy_ReleaseReader(); }

    ThreadContext* context;
};

// Creates a missing entry inside the scope of a held thread context.
struct CreateEntryFunctor {
    ThreadContextScope* scope;
};

// The keyed entry table.
struct EntryTable {
    Entry* BSResource_REntryCache_Acquire_BGSTerrainChunk(const EntryKey* key, void (*created)(Entry*));
    Entry* BSResource_REntryCache_AcquireIfExist_BGSTerrainChunk(const EntryKey* key);
    Entry* BSResource_REntryCache_Acquire_BSResource_ID_lambda_2694c30d(const EntryKey* key, const CreateEntryFunctor& create);
};

// A counted reference to an entry.
struct EntryPointer {
    EntryPointer& BSResource_RHandleType_operator_assign_BGSTerrainChunk(Entry* entry);

    Entry* entry;
};

struct EntryManager {
    uint32_t BSResource_EntryDBBase_DemandEntry_BGSTerrainChunk(const char* name, Entry* entry, EntryPointer& result, void* context, bool create);
    uint32_t BSResource_EntryDBBase_Demand_BGSTerrainChunk(const char* name, const EntryKey* key, EntryPointer& result, bool create, void* context);

    uint8_t unk00[0x80];
    EntryTable table;
};

// Looks up (or creates) the entry for a key and hands it to the request.
uint32_t EntryManager::BSResource_EntryDBBase_Demand_BGSTerrainChunk(const char* name, const EntryKey* key, EntryPointer& result, bool create, void* context)
{
    Entry* entry;
    if (create) {
        entry = table.BSResource_REntryCache_Acquire_BGSTerrainChunk(key, BSResource_REntryCache_NoOpFunctor_BGSTerrainChunk);
    } else {
        entry = table.BSResource_REntryCache_AcquireIfExist_BGSTerrainChunk(key);
        if (!entry) {
            ThreadContextScope scope;
            scope.BSResource_SDirectory2_GetReader();
            if (scope.context->BSResource_SDirectory2_Exists(key)) {
                CreateEntryFunctor functor = { &scope };
                entry = table.BSResource_REntryCache_Acquire_BSResource_ID_lambda_2694c30d(key, functor);
            }
            scope.Release();
        }
    }
    if (!entry)
        return 1;
    if (result.entry == entry)
        result.BSResource_RHandleType_operator_assign_BGSTerrainChunk(0);
    return BSResource_EntryDBBase_DemandEntry_BGSTerrainChunk(name, entry, result, context, create);
}
}   // namespace ns_BSResource_EntryDBBase_Demand_BGSTerrainChunk
