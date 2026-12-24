// Functions of bsmain/BSTextureStreamer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTEventSink.h"
#include <windows.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <Windows.h>

// @f4 0x141cb3010
namespace ns_BSTLocklessQueue_ObjQueueBase_dtor_BSTextureStreamer_2 {
extern "C" void BSTextureStreamer_TextureRequest_dtor(void* self);

extern "C" void BSTLocklessQueue_ObjQueueBase_dtor_BSTextureStreamer_2(void* self)
{
    uint8_t* p = static_cast<uint8_t*>(self) + 0x88000;
    int count = 0x7FF;
    do {
        p -= 0x110;
        BSTextureStreamer_TextureRequest_dtor(p);
        --count;
    } while (count >= 0);
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_dtor_BSTextureStreamer_2

// @f4 0x141cb3520
namespace ns_BSTextureIndex_Index_Reader_dtor {
struct BSFixedString
{
    ~BSFixedString();
};

void BSReadWriteLock_UnlockRead(void* object);

struct Element
{
    uint8_t unknown000[8];
    uint64_t unknown008;
};

struct Object
{
    Element unknown000[16];
    uint32_t unknown100[16];
    uint32_t count;
    uint8_t unknown144[0x7c];
    BSFixedString string;
    void* unknown1c8;
};

void BSTextureIndex_Index_Reader_dtor(Object* object)
{
    uint32_t count = object->count;
    if (count != 0)
    {
        uint32_t index = count - 1;
        do
        {
            object->unknown000[index].unknown008 = 0;
            object->unknown100[index] = 0;
        } while (index-- != 0);
        object->count = 0;
    }
    void* link = object->unknown1c8;
    if (link != NULL)
        BSReadWriteLock_UnlockRead(link);
    object->string.~BSFixedString();
}
}   // namespace ns_BSTextureIndex_Index_Reader_dtor

// @f4 0x141cb35a0
namespace ns_BSTextureStreamer_TextureEscalateRequest_dtor {
struct EntryNode {
    uint64_t fields[4];
};

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode* apEntry);
extern "C" void BSResource_EntryQueue_Push_ModelLoader_5(void* apQueue, EntryNode* apEntry);

struct QueueSlot {
    EntryNode* pHead;
    EntryNode** ppTail;
    uint64_t uiLock;

    void Push(EntryNode* apEntry) {
        BSResource_EntryQueue_Push_ModelLoader_5(this, apEntry);
    }
};

struct BucketQueue {
    QueueSlot Buckets[64];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode* apEntry) {
        uint32_t s = uiStep + (64U - 1U);
        Buckets[s & (64U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr {
    uint64_t aHeader[17632];
    BucketQueue ReleaseQueue;
};

extern "C" EntryDBMgr* BSTSingletonSDMBase_pinstanceS_23;

struct RHandle {
    EntryNode* pEntry;
    ~RHandle();
};

// src: PC_PDB_2019 0x141cb35a0
RHandle::~RHandle() {
    EntryNode* entry = pEntry;
    if (entry) {
        EntryDBMgr* db = BSTSingletonSDMBase_pinstanceS_23;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry)) {
            db->ReleaseQueue.Push(entry);
        }
    }
}
}   // namespace ns_BSTextureStreamer_TextureEscalateRequest_dtor

// @f4 0x141cb3600
namespace ns_BSTextureStreamer_TextureModifyBatchNoLimit_dtor {
struct Member18
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	Member18 k18;
};
void BSTObjectArena_dtor_BSTextureStreamer(void* apThis);
extern void* BSTextureStreamer_TextureModifyBatch_vftable[];

void BSTextureStreamer_TextureModifyBatchNoLimit_dtor(Object* apThis)
{
	BSTObjectArena_dtor_BSTextureStreamer(&apThis->k18);
	apThis->pVtable = BSTextureStreamer_TextureModifyBatch_vftable;
}
}   // namespace ns_BSTextureStreamer_TextureModifyBatchNoLimit_dtor

// @f4 0x141cb36f0
namespace ns_BSTextureIndex_Index_Writer_dtor {
struct BSFixedString
{
    ~BSFixedString();
};

void BSReadWriteLock_UnlockWrite(void* object);

struct Element
{
    uint8_t unknown000[8];
    uint64_t unknown008;
};

struct Object
{
    Element unknown000[16];
    uint32_t unknown100[16];
    uint32_t count;
    uint8_t unknown144[0x7c];
    BSFixedString string;
    void* unknown1c8;
};

void BSTextureIndex_Index_Writer_dtor(Object* object)
{
    uint32_t count = object->count;
    if (count != 0)
    {
        uint32_t index = count - 1;
        do
        {
            object->unknown000[index].unknown008 = 0;
            object->unknown100[index] = 0;
        } while (index-- != 0);
        object->count = 0;
    }
    void* link = object->unknown1c8;
    if (link != NULL)
        BSReadWriteLock_UnlockWrite(link);
    object->string.~BSFixedString();
}
}   // namespace ns_BSTextureIndex_Index_Writer_dtor

// @f4 0x141cb3770
namespace ns_BSTextureStreamer_NativeDesc_BSGraphics_TextureHeader_operator_assign {
// One 0x18-byte inline element of the record.  src: reasoned name
struct Entry
{
    uint64_t field0;    // +0x00
    uint32_t field8;    // +0x08
    uint32_t fieldc;    // +0x0c
    uint16_t field10;   // +0x10
    uint16_t field12;   // +0x12
    uint32_t pad14;     // +0x14

    Entry& operator=(const Entry& other)
    {
        field0 = other.field0;
        field8 = other.field8;
        fieldc = other.fieldc;
        field10 = other.field10;
        field12 = other.field12;
        return *this;
    }
};

// The 0x80-byte record copied here.  src: reasoned name
struct Record
{
    uint32_t field0;        // +0x00
    uint32_t field4;        // +0x04
    uint32_t field8;        // +0x08
    uint8_t  fieldc;        // +0x0c
    uint8_t  count;         // +0x0d
    uint16_t offset;        // +0x0e
    uint8_t  field10[8];    // +0x10
    uint8_t  inlineData[0x60];   // +0x18
    void*    ref;           // +0x78
};

extern "C" void* BSFixedString_operator_assign_BSFixedString(void* dest, const void* source);

// Copies one record, including its inline element array.  src: reasoned name
Record* BSTextureStreamer_NativeDesc_BSGraphics_TextureHeader_operator_assign(Record* self, const Record* source)
{
    self->field8 = source->field8;

    uint64_t packed = ((uint64_t)source->field4 << 32) | source->field0;
    self->field0 = (uint32_t)packed;
    self->field4 = (uint32_t)(packed >> 32);

    self->fieldc = source->fieldc;
    self->count = source->count;
    self->offset = source->offset;
    *(uint64_t*)self->field10 = *(const uint64_t*)source->field10;
    self->field10[7] = 0;

    BSFixedString_operator_assign_BSFixedString(&self->ref, &source->ref);

    Entry* destEntry = (Entry*)((char*)self + self->offset);
    const Entry* srcEntry = (const Entry*)((const char*)source + source->offset);
    uint32_t count = source->count;
    for (uint32_t i = 0; i < count; ++i)
    {
        *destEntry++ = *srcEntry++;
    }

    return self;
}
}   // namespace ns_BSTextureStreamer_NativeDesc_BSGraphics_TextureHeader_operator_assign

// @f4 0x141cb39f0
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_b4ccce7b_operator_call {
uint64_t BSBTreeFile_BPTree_CursorGoto_BSTextureStreamer(uint64_t, uint64_t, uint64_t);
uint64_t BSBTreeFile_BPTree_CursorRemoveAt_BSTextureStreamer(uint64_t, uint64_t, uint64_t);

uint32_t BSTSetBase_SetForEachConstShimFunctor_lambda_b4ccce7b_operator_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1 + 0x10);
    const uint64_t callResult1 = BSBTreeFile_BPTree_CursorGoto_BSTextureStreamer((value2 + 0x999f8), value3, arg2);
    if (static_cast<uint8_t>(callResult1) == 0) {
        return 1;
    }
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value1);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value1 + 0x8);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value1 + 0x10);
    BSBTreeFile_BPTree_CursorRemoveAt_BSTextureStreamer((value5 + 0x999f8), value7, value6);
    return 1;
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_b4ccce7b_operator_call

// @f4 0x141cb3a64
namespace ns_BSTextureStreamer_Manager_vector_deleting_dtor {
namespace BSTextureStreamer {

struct ManagerPrimaryBase {
    virtual ~ManagerPrimaryBase();
    char pad[0x48];
};

struct ManagerSecondaryBase {
    virtual ~ManagerSecondaryBase();
};

class Manager : public ManagerPrimaryBase, public ManagerSecondaryBase {
public:
    // src: RTTI 0x141cb3a64
    virtual ~Manager();
};

} // namespace BSTextureStreamer

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<BSTextureStreamer::Manager>();
}   // namespace ns_BSTextureStreamer_Manager_vector_deleting_dtor

// @f4 0x141cb3a70
namespace ns_BSTextureStreamer_Manager_vector_deleting_dtor_2 {
namespace BSResource
{
    struct NameFoundEvent;
    namespace Archive2
    {
        class RegisteredEvent;
    }
}

// src: RTTI, thread state inferred from the event sink base offsets
class BSThread
{
public:
    virtual ~BSThread();

private:
    CRITICAL_SECTION lock;
    HANDLE thread;
    DWORD ownerThreadID;
    DWORD threadID;
    bool running;
    const char* name;
};

// src: RTTI
namespace BSTextureStreamer
{
    class ManagerThread : public BSThread
    {
        BSTEventSink<BSResource::NameFoundEvent> nameFoundSink;
    };

    class Manager : public ManagerThread,
                    public BSTEventSink<BSResource::Archive2::RegisteredEvent>
    {
    public:
        virtual ~Manager();
        Manager();
    };
}

// src: PC_PDB_2019 0x141cb3a70
// src: RTTI, the event sink bases share Manager's virtual destructor.
BSTextureStreamer::Manager::Manager()
{
}
}   // namespace ns_BSTextureStreamer_Manager_vector_deleting_dtor_2

// @f4 0x141cb3a7c
namespace ns_BSTextureStreamer_Manager_vector_deleting_dtor_3 {
namespace BSTextureStreamer {

struct ManagerPrimaryBase {
    virtual ~ManagerPrimaryBase();
    char pad[0x58];
};

struct ManagerSecondaryBase {
    virtual ~ManagerSecondaryBase();
};

class Manager : public ManagerPrimaryBase, public ManagerSecondaryBase {
public:
    // src: RTTI 0x141cb3a7c
    virtual ~Manager();
};

} // namespace BSTextureStreamer

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<BSTextureStreamer::Manager>();
}   // namespace ns_BSTextureStreamer_Manager_vector_deleting_dtor_3

// @f4 0x141cb3a90
namespace ns_BSTextureStreamer_TextureRequest_default_ctor_closure {
namespace BSTextureStreamer
{
	struct NativeDesc
	{
		uint64_t q0, q1, q2, q3, q4, q5, q6, q7;
		uint64_t q8, q9, q10, q11, q12, q13, q14, q15;
	};

	struct TextureRequest
	{
		TextureRequest(bool abForceSRGB = true);

		NativeDesc Desc;
		uint32_t uiUncompressedSizes0;
		uint32_t uiUncompressedSizes1;
		uint32_t uiUncompressedSizes2;
		uint32_t uiUncompressedSizes3;
		uint64_t uiParentAndBlack;
		TextureRequest* pLeft;
		TextureRequest* pRight;
		TextureRequest** ppRoot;
		TextureRequest* pNext;
		TextureRequest* pAuxBatchLink;
		uint64_t Handle;
		void* spTexture;
		const char* Name;
		volatile uint32_t* puiUserTag;
		void* pInputBuffer;
		uint32_t uiMinLODOrSlice;
		uint32_t uiPriority;
		uint32_t uiReqID;
		uint32_t uiTotalLoadSize;
		volatile uint32_t uiIoTag;
		uint32_t uiIoTagValue;
		uint16_t usFirstDesiredChunk;
		uint16_t usLastDesiredChunk;
		uint32_t eType;
		bool bForceSRGB;
		bool bAllowDegrade;
		bool bEscalated;
		bool bQueueAllocated;
		bool bNeedTagSignal;
		bool bDegradeInProgress;
	};
}

// src: PC_PDB_2019 0x141cb3a90
BSTextureStreamer::TextureRequest g_textureRequests[2];
}   // namespace ns_BSTextureStreamer_TextureRequest_default_ctor_closure

// @f4 0x141cb3b40
namespace ns_BSTSmartPointer_scalar_deleting_dtor_BSTextureStreamer {
// src: PC_PDB_2019 0x141cb3b40
// BSMain/BSTextureStreamer.cpp: BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>::`scalar deleting destructor'

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

// The global memory manager and its initialization state.
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

namespace BSResource
{
class Stream
{
public:
    virtual ~Stream();

    // The reference count lives in the upper 20 bits of m_uiFlags; returns the remaining count bits.
    unsigned int DecRef()
    {
        unsigned int uiCurrent = m_uiFlags;
        unsigned int uiExpected;
        unsigned int uiNew;
        do
        {
            uiExpected = uiCurrent;
            uiNew = uiExpected - 0x1000;
            uiCurrent = (unsigned int)_InterlockedCompareExchange(reinterpret_cast<long*>(&m_uiFlags), (long)uiNew, (long)uiExpected);
        } while (uiCurrent != uiExpected);
        return uiNew & 0xFFFFF000;
    }

    unsigned int m_uiTotalSize;
    unsigned int m_uiFlags;
};
}

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* pPtr)
    {
        if (pPtr->DecRef() == 0)
            delete pPtr;
    }
};

template <class T, template <class> class RefManager>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager<T>::Release(pPtr);
    }

    T* pPtr;
};

typedef BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> StreamPointer;

void* BSTSmartPointer_scalar_deleting_dtor_BSTextureStreamer(StreamPointer* pPointer, unsigned int uiFlags)
{
    pPointer->~StreamPointer();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(pPointer, false);
    return pPointer;
}
}   // namespace ns_BSTSmartPointer_scalar_deleting_dtor_BSTextureStreamer

// @f4 0x141cb3bd0
namespace ns_BSTextureStreamer_NativeDesc_scalar_deleting_dtor {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct Cls {
    uint8_t unk00[0x78];
};

extern "C" Cls* BSTextureStreamer_NativeDesc_scalar_deleting_dtor(Cls* self, uint32_t flags)
{
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 0x78);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSTextureStreamer_NativeDesc_scalar_deleting_dtor

// @f4 0x141cb3c30
namespace ns_BSTextureStreamer_Manager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTextureStreamer_Manager_dtor(void*, int);

void* BSTextureStreamer_Manager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTextureStreamer_Manager_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTextureStreamer_Manager_scalar_deleting_dtor

// @f4 0x141cb3c90
namespace ns_BSTextureStreamer_StreamDetailI_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTextureStreamer_StreamDetailI_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTextureStreamer_StreamDetailI_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = BSTextureStreamer_StreamDetailI_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTextureStreamer_StreamDetailI_scalar_deleting_dtor

// @f4 0x141cb3ce0
namespace ns_BSTextureStreamer_TextureModifyBatch_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTextureStreamer_TextureModifyBatch_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTextureStreamer_TextureModifyBatch_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = BSTextureStreamer_TextureModifyBatch_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTextureStreamer_TextureModifyBatch_scalar_deleting_dtor

// @f4 0x141cb3d30
namespace ns_BSTextureStreamer_TextureModifyBatchNoLimit_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member18
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	Member18 k18;
};
void BSTObjectArena_dtor_BSTextureStreamer(void* apThis);
extern void* BSTextureStreamer_TextureModifyBatch_vftable[];

Object* BSTextureStreamer_TextureModifyBatchNoLimit_scalar_deleting_dtor(Object* apThis, unsigned int auiFlags)
{
	BSTObjectArena_dtor_BSTextureStreamer(&apThis->k18);
	apThis->pVtable = BSTextureStreamer_TextureModifyBatch_vftable;
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_BSTextureStreamer_TextureModifyBatchNoLimit_scalar_deleting_dtor

// @f4 0x141cb3da0
namespace ns_BSTextureStreamer_TextureRequest_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTextureStreamer_TextureRequest_dtor(void*, int);

void* BSTextureStreamer_TextureRequest_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTextureStreamer_TextureRequest_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTextureStreamer_TextureRequest_scalar_deleting_dtor

// @f4 0x141cb3e00
namespace ns_BSTextureStreamer_zlibStreamDetail_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTextureStreamer_StreamDetailI_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTextureStreamer_zlibStreamDetail_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = BSTextureStreamer_StreamDetailI_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTextureStreamer_zlibStreamDetail_scalar_deleting_dtor

// @f4 0x141cb3e50
namespace ns_BSTArray_Add_BSTextureStreamer {
struct RefObject {
    char pad[0xc];
    volatile long refs;

    void AddRef() {
        long seen = refs;
        long expected;
        do {
            expected = seen;
            seen = _InterlockedCompareExchange(&refs, expected + 0x1000, expected);
        } while (seen != expected);
    }
};

struct RefArray : BSTArrayHeapAllocator {
    BSTArrayBase base;
    RefObject** items() { return (RefObject**)data; }
};

uint32_t BSTArray_Add_BSTextureStreamer(RefArray* self, RefObject** item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(self);
    uint32_t index = self->base.AddUninitialized(functor, self->capacity, 8);
    if (index != 0xFFFFFFFF) {
        RefObject** slot = self->items() + index;
        if (slot) {
            *slot = *item;
            RefObject* obj = *item;
            if (obj)
                obj->AddRef();
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTextureStreamer

// @f4 0x141cb3ed0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BSTextureStreamer_TextureEscalateRequest {
struct QueueItem;

struct RingCursor
{
    __declspec(align(128)) volatile long index;
};

struct ConcurrentRing
{
    QueueItem* slots[64];
    uint8_t counterSeparation[128];
    RingCursor consumed;
    RingCursor published;
    RingCursor reserved;
};

extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t milliseconds);

void BSTLocklessQueue_PtrMultiProdCons_Add_BSTextureStreamer_TextureEscalateRequest(ConcurrentRing* queue, QueueItem* item)
{
    long position = queue->reserved.index;
    for (;;)
    {
        const long next = position + 1;
        if (((queue->consumed.index ^ next) & 0x3f) == 0)
        {
            Sleep(0);
        }
        else if (_InterlockedCompareExchange(&queue->reserved.index, next, position) == position)
        {
            break;
        }
        position = queue->reserved.index;
    }

    position &= 0x3f;
    queue->slots[position] = item;
    long published = queue->published.index;
    uint32_t slot = published & 0x3f;
    while (queue->slots[slot] && queue->published.index != queue->reserved.index &&
           _InterlockedCompareExchange(&queue->published.index, published + 1, published) == published)
    {
        published = queue->published.index;
        slot = published & 0x3f;
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BSTextureStreamer_TextureEscalateRequest

// @f4 0x141cb3f90
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BSTextureStreamer_TextureRequest {
struct LockFreeQueue {
    void* items[0x1000];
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

    void BSTLocklessQueue_PtrMultiProdCons_Add_BSTextureStreamer_TextureRequest(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_Add_BSTextureStreamer_TextureRequest(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0xfff) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0xfff] = item;
    long tail = writeTail;
    if (items[tail & 0xfff]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0xfff]);
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BSTextureStreamer_TextureRequest
