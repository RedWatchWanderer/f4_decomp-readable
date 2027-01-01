// Functions of bsmain/BSStaticTriShapeDB in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <cstring>
#include <string.h>
#include <new>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <atomic>
#include <stdint.h>
#include "BSSpinLock.h"
#include <cstdint>
#include <utility>
#include "BSReadWriteLock.h"
#include "Setting.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BSTAtomicValue.h"
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "shared/Container.h"
#include "shared/Ctrl.h"
#include "shared/Cursor.h"
#include "shared/Group.h"
#include "shared/HandleOwner.h"
#include "shared/Member10_Object.h"
#include "shared/PointerBlockPool.h"
#include "shared/SlotBlock.h"
#include "shared/SourceStruct.h"
#include "shared/VolInt.h"
#include "BSFixedString.h"
#include "shared/QueuedFile.h"
#include "shared/BSIntToType.h"
#include "shared/Vector3.h"
#include "shared/NoOpFunctor.h"
#include "shared/FixedString.h"
#include "types/_RTL_CRITICAL_SECTION_DEBUG.h"
#include "types/_RTL_CRITICAL_SECTION.h"
#include "types/internal_state.h"
#include "enums/BSEventNotifyControl.h"
#include "enums/BSResource.h"
#include "enums/BSResource_EntryDBBaseUtil_RequestAction.h"
#include "enums/BSResource_EntryDBBaseUtil_TryFailAction.h"
#include "types/BSSafeSleep.h"
#include "layout/BSResource_ID.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "layout/BSTBTreePolicy_Value_DataList.h"
#include "layout/BSTSmartPointer_Stream.h"

template <class L, class R> struct ArrayEqualFunctor;
template <class T0> class BSTEventSink;
namespace BSStaticTriShapeDB { struct PSGRegisteredEvent; }

// @f4 0x141c81450  bsmain/BSStaticTriShapeDB.cpp:49
namespace ns_BSStaticTriShapeDB_CpuBuffer_ctor_uint64 {
struct Buffer {
    char* begin;          // 00
    char* end;            // 08
    void* parent;         // 10
    void* owner;          // 18
    unsigned int refs;    // 20
    char unk24[4];
    char data[8];         // 28
};

// src: reasoned; sets up an inline buffer of `size` bytes at +0x28 with one reference. Name unknown.
Buffer* BSStaticTriShapeDB_CpuBuffer_ctor_uint64(Buffer* buffer, void* aVertexDesc, unsigned int aVertexDataSize)
{
    buffer->owner = aVertexDesc;
    char* data = buffer->data;
    buffer->parent = 0;
    buffer->refs = 1;
    buffer->end = data + aVertexDataSize;
    buffer->begin = data;
    return buffer;
}
}   // namespace ns_BSStaticTriShapeDB_CpuBuffer_ctor_uint64

// @f4 0x141c81480  bsmain/BSStaticTriShapeDB.cpp:59
namespace ns_BSStaticTriShapeDB_CpuBuffer_ctor {
struct CpuBuffer {
    char* pVertexData;                 // 00
    char* pIndexData;                   // 08
    CpuBuffer* pParent;    // 10
    void* uiVertexDesc;                 // 18
    volatile long RefCount;          // 20
};

// src: reasoned; a view sharing the source buffer: copies its range and owner, points at it and adds a reference to it. Name unknown.
CpuBuffer* BSStaticTriShapeDB_CpuBuffer_ctor(CpuBuffer* buffer, CpuBuffer* apParent)
{
    buffer->pVertexData = apParent->pVertexData;
    buffer->pIndexData = apParent->pIndexData;
    buffer->pParent = apParent;
    void* owner = apParent->uiVertexDesc;
    buffer->RefCount = 1;
    buffer->uiVertexDesc = owner;
    _InterlockedIncrement(&apParent->RefCount);
    return buffer;
}
}   // namespace ns_BSStaticTriShapeDB_CpuBuffer_ctor

// @f4 0x141c814b0  bsmain/BSStaticTriShapeDB.cpp:63
namespace ns_BSStaticTriShapeDB_CpuBuffer_dtor {
struct Part;
void BSStaticTriShapeDB_DecRef(Part* part);

// An object with an optional part at +0x10.  src: reasoned name
struct CpuBuffer {
    char unknown000[0x10];
    Part* pParent;

    void BSStaticTriShapeDB_CpuBuffer_dtor();
};

// Hands the part on when there is one.
void CpuBuffer::BSStaticTriShapeDB_CpuBuffer_dtor()
{
    if (pParent)
        BSStaticTriShapeDB_DecRef(pParent);
}
}   // namespace ns_BSStaticTriShapeDB_CpuBuffer_dtor

// @f4 0x141c814d0  bsmain/BSStaticTriShapeDB.cpp:89
namespace ns_BSStaticTriShapeDB_CreateShape {
// src: PC_PDB_2019 0x141c814d0
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual operator bool() const;
    virtual void Seek(int iNumBytes);
    virtual unsigned int GetPosition() const;
    virtual void SetEndianSwap(bool b);
    virtual unsigned __int64 DoRead(void* pvBuffer, unsigned int uiBytes);
    unsigned __int64 m_uiAbsoluteCurrentPos;
};
class NiStream {
public:
    char pad[0x398];
    NiBinaryStream* m_pkIstr;
};
namespace BSStaticTriShapeDB {
    struct CpuBuffer { unsigned char* pVertexData; unsigned short* pIndexData; CpuBuffer* pParent; const unsigned __int64 uiVertexDesc; unsigned int RefCount; };
    CpuBuffer* CreateCpuBuffer(unsigned __int64 aVertexDesc, unsigned int aVertexCount, unsigned int aIndexCount);
    CpuBuffer* CreateShape(NiStream& arStream, unsigned __int64 aVertexDesc, unsigned int aVertexCount, unsigned int aIndexCount);
}
BSStaticTriShapeDB::CpuBuffer* BSStaticTriShapeDB::CreateShape(NiStream& arStream, unsigned __int64 aVertexDesc, unsigned int aVertexCount, unsigned int aIndexCount)
{
    unsigned int vertexDataSize = ((unsigned int)(aVertexDesc << 2) & 0x3c) * aVertexCount;
    unsigned int indexBufferSize = aIndexCount * 2;
    CpuBuffer* presult = CreateCpuBuffer(aVertexDesc, vertexDataSize, indexBufferSize);
    { NiBinaryStream* s = arStream.m_pkIstr; s->m_uiAbsoluteCurrentPos += s->DoRead(presult->pVertexData, vertexDataSize); }
    { NiBinaryStream* s = arStream.m_pkIstr; s->m_uiAbsoluteCurrentPos += s->DoRead(presult->pIndexData, indexBufferSize); }
    return presult;
}
}   // namespace ns_BSStaticTriShapeDB_CreateShape

// @f4 0x141c81570  bsmain/BSStaticTriShapeDB.cpp:106
namespace ns_BSStaticTriShapeDB_DecRef {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

struct CpuBuffer;
struct CpuBuffer
{
    char pad[0x10];
    CpuBuffer* pParent;           // 0x10
    char pad2[0x20 - 0x18];
    long RefCount;          // 0x20

    void BSStaticTriShapeDB_DecRef();
};


void CpuBuffer::BSStaticTriShapeDB_DecRef()
{
    if (_InterlockedDecrement(&RefCount) == 0)
    {
        if (pParent)
            pParent->BSStaticTriShapeDB_DecRef();
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, true);
    }
}
}   // namespace ns_BSStaticTriShapeDB_DecRef

// @f4 0x141c816f0  bsmain/BSStaticTriShapeDB.cpp:176
namespace ns_BSStaticTriShapeDB_DBTraits_Destroy {
extern "C" void BSStaticTriShapeDB_DecRef(void* ptr);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    uint8_t unk00[0x10];
    void* unk10;
    uint8_t unk18[8];
    volatile long refCount;
};

extern "C" void BSStaticTriShapeDB_DBTraits_Destroy(void** aStorage)
{
    Cls* obj = static_cast<Cls*>(*aStorage);
    if (_InterlockedDecrement(&obj->refCount) == 0) {
        if (obj->unk10 != nullptr) {
            BSStaticTriShapeDB_DecRef(obj->unk10);
        }
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, obj, true);
        *aStorage = nullptr;
        return;
    }
    *aStorage = nullptr;
}
}   // namespace ns_BSStaticTriShapeDB_DBTraits_Destroy

// @f4 0x141c81770  bsmain/BSStaticTriShapeDB.cpp:191
namespace ns_BSStaticTriShapeDB_DBTraits_IsReleasable {
struct CpuBuffer {
    char unk00[0x20];
    int RefCount;  // 20
};

// src: reasoned; true when the object kind is 1. Name unknown.
bool BSStaticTriShapeDB_DBTraits_IsReleasable(void* unused, CpuBuffer* const* aStorage)
{
    return (*aStorage)->RefCount == 1;
}
}   // namespace ns_BSStaticTriShapeDB_DBTraits_IsReleasable

// @f4 0x141c81790  bsmain/BSStaticTriShapeDB.cpp:692
namespace ns_BSStaticTriShapeDB_InitSDM {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSStaticTriShapeDB[];
extern unsigned char BSTSingletonSDMOpStaticBuffer_BSStaticTriShapeDB_Manager_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void* BSTSingletonSDMBase_pinstanceS_BSStaticTriShapeDB_Manager;
void* BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_ctor(void*);
void* BSStaticTriShapeDB_Manager_ctor(void*);

void BSStaticTriShapeDB_InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB = BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSStaticTriShapeDB);
    }
    if (BSTSingletonSDMBase_pinstanceS_BSStaticTriShapeDB_Manager == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSStaticTriShapeDB_Manager = BSStaticTriShapeDB_Manager_ctor(BSTSingletonSDMOpStaticBuffer_BSStaticTriShapeDB_Manager_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSStaticTriShapeDB_InitSDM

// @f4 0x141c817e0  bsmain/BSStaticTriShapeDB.cpp:698
namespace ns_BSStaticTriShapeDB_KillSDM {
extern "C" void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSStaticTriShapeDB_Manager;
extern "C" void* BSTSingletonSDMOpStaticBuffer_BSStaticTriShapeDB_Manager_QBuffer_cBuffer;
extern "C" void* BSStaticTriShapeDB_Manager_ctor(void* self);

extern "C" void BSStaticTriShapeDB_KillSDM()
{
    void* obj = BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void(*)(void*, void*)>(vtable[0])(obj, nullptr);
        BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB = nullptr;
    }
    if (BSTSingletonSDMBase_pinstanceS_BSStaticTriShapeDB_Manager == nullptr) {
        BSTSingletonSDMBase_pinstanceS_BSStaticTriShapeDB_Manager = BSStaticTriShapeDB_Manager_ctor(&BSTSingletonSDMOpStaticBuffer_BSStaticTriShapeDB_Manager_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSStaticTriShapeDB_KillSDM

// @f4 0x141c81930  bsmain/BSStaticTriShapeDB.cpp:797
namespace ns_BSStaticTriShapeDB_RegisterList {
void BSStaticTriShapeDB_Register();
void BSResource_TraverseNameTextList_void_cdecl_char(void*, void (*)());

void BSStaticTriShapeDB_RegisterList(void* apNameTextList)
{
    BSResource_TraverseNameTextList_void_cdecl_char(apNameTextList, BSStaticTriShapeDB_Register);
}
}   // namespace ns_BSStaticTriShapeDB_RegisterList

// @f4 0x141c821b0  bsmain/BSStaticTriShapeDB.cpp:1078
namespace ns_BSStaticTriShapeDB_Request_ShapeID {
extern "C" void BSResource_FileID_ctor_uint(void* self, uint32_t a, uint32_t b);
extern "C" void BSStaticTriShapeDB_Request_ID(void* self, void* a, uint32_t b, uint8_t c);
extern "C" uint32_t BSStaticTriShapeDB_ExtC_uiExt;

struct ShapeID {
    uint32_t FileID;
    uint32_t Offset;
};

struct Local {
    uint8_t unk00[8];
    uint32_t unk08;
};

extern "C" void BSStaticTriShapeDB_Request_ShapeID(ShapeID* aID, void* aResult, uint32_t aPriority, bool abCreateSRV)
{
    uint32_t ebx = aID->FileID;
    uint32_t edx = aID->Offset;
    Local local;
    BSResource_FileID_ctor_uint(&local, edx, BSStaticTriShapeDB_ExtC_uiExt);
    local.unk08 = ebx;
    BSStaticTriShapeDB_Request_ID(&local, aResult, aPriority, abCreateSRV);
}
}   // namespace ns_BSStaticTriShapeDB_Request_ShapeID

// @f4 0x141c82220  bsmain/BSStaticTriShapeDB.cpp:1052
namespace ns_BSStaticTriShapeDB_Request_ID {
struct Stream {
    virtual ~Stream() throw();
    uint32_t uiTotalSize;
    volatile long uiFlags;
};

struct BSBTreeFile_BPTree_Cursor_PageEntry {
    uint64_t pPage;
    uint64_t uiPageIndex;
};

struct Reader {
    BSBTreeFile_BPTree_Cursor_PageEntry PageA[3];
    uint32_t uiPosA[3];
    uint32_t uiDepth;
    uint64_t unk40;
    uint32_t E_NameID_uiDir;
    uint32_t pad4c;
    Stream* E_Stream;
    uint64_t E_VertexDesc;
    uint64_t unk60;
    uint8_t* pIndex;
};

extern "C" {
extern uint8_t* BSTSingletonSDMBase_pinstanceS_BSStaticTriShapeDB_Manager;
void BSReadWriteLock_LockForRead(void* lock);
uint32_t BSStaticTriShapeDB_Request_Reader(Reader* ctx, const void* id, void* handle, uint32_t flags, bool flag4);
void BSReadWriteLock_UnlockRead(void* lock);
}

// Acquires the BSStaticTriShapeDB lock, dispatches the request, clears temporary items, and releases the stream.
// src: PC_PDB_2019 0x141c82220
uint32_t BSStaticTriShapeDB_Request(const void* aID, void* aResult, uint32_t aPriority, bool abCreateSRV) {
    Reader rdr;
    rdr.PageA[0].pPage = 0;
    rdr.PageA[0].uiPageIndex = 0;
    rdr.PageA[1].pPage = 0;
    rdr.PageA[1].uiPageIndex = 0;
    rdr.PageA[2].pPage = 0;
    rdr.PageA[2].uiPageIndex = 0;
    rdr.uiPosA[2] = 0;
    rdr.uiDepth = 0;
    memset(rdr.uiPosA, 0, 8);
    rdr.unk40 = 0;
    rdr.E_NameID_uiDir = 0;
    rdr.E_Stream = nullptr;
    uint8_t* db = BSTSingletonSDMBase_pinstanceS_BSStaticTriShapeDB_Manager + 0x10;
    rdr.pIndex = db;
    BSReadWriteLock_LockForRead(db + 0x20);
    uint32_t res = BSStaticTriShapeDB_Request_Reader(&rdr, aID, aResult, aPriority, abCreateSRV);
    if (rdr.uiDepth != 0) {
        uint32_t i = rdr.uiDepth - 1;
        do {
            rdr.PageA[i].uiPageIndex = 0;
            rdr.uiPosA[i] = 0;
        } while (i-- != 0);
        rdr.uiDepth = 0;
    }
    BSReadWriteLock_UnlockRead(rdr.pIndex + 0x20);
    Stream* s = rdr.E_Stream;
    if (s) {
        long cur = s->uiFlags;
        long old;
        long next;
        do {
            old = cur;
            next = cur - 0x1000;
            cur = _InterlockedCompareExchange(&s->uiFlags, next, old);
        } while (cur != old);
        if ((next & 0xFFFFF000) == 0) {
            delete s;
        }
    }
    return res;
}
}   // namespace ns_BSStaticTriShapeDB_Request_ID

// @f4 0x141c82350  bsmain/BSStaticTriShapeDB.cpp:1095
namespace ns_BSStaticTriShapeDB_FlushReleases {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_FlushReleases_bool(void*, uint32_t);

void BSStaticTriShapeDB_FlushReleases(bool abMemoryPass)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_FlushReleases_bool(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, abMemoryPass);
}
}   // namespace ns_BSStaticTriShapeDB_FlushReleases

// @f4 0x141c82370  bsmain/BSStaticTriShapeDB.cpp:804
namespace ns_BSStaticTriShapeDB_ShapeIDToResourceID {
extern uint32_t BSStaticTriShapeDB_ExtC_uiExt;

namespace BSResource {
struct FileID {
    uint32_t uiFile;
    uint32_t uiExt;
    FileID() {}
    FileID(uint32_t a, uint32_t b);
};
}

struct ShapeID {
    uint32_t FileID;
    uint32_t Offset;
};

struct ID {
    BSResource::FileID fileID;
    uint32_t uiDir;
};

void BSStaticTriShapeDB_ShapeIDToResourceID(ID& aOutID, const ShapeID& aShapeID) {
    uint32_t dir = aShapeID.FileID;
    uint32_t offset = aShapeID.Offset;
    uint32_t base = BSStaticTriShapeDB_ExtC_uiExt;

    ID tmp;
    tmp.fileID.FileID::FileID(offset, base);
    uint64_t value = (uint64_t(tmp.fileID.uiExt) << 32) | uint64_t(tmp.fileID.uiFile);
    aOutID.fileID.uiFile = uint32_t(value);
    aOutID.fileID.uiExt = uint32_t(value >> 32);
    aOutID.uiDir = dir;
}
}   // namespace ns_BSStaticTriShapeDB_ShapeIDToResourceID

// @f4 0x141c82450  bsmain/BSStaticTriShapeDB.cpp:811
extern "C" {
    extern uint64_t BSTSingletonSDMBase_pinstanceS_BSStaticTriShapeDB_Manager;
    extern void BSTEventSource_BSStaticTriShapeDB_PSGRegisteredEvent_RegisterSink(void* rcx, void* rdx);
}

void BSStaticTriShapeDB_RegisterPSGRegisteredEvent(void* rcx, void* rdx) {
    void* target_rcx = (void*)((uintptr_t)BSTSingletonSDMBase_pinstanceS_BSStaticTriShapeDB_Manager + 0x38);
    void* target_rdx = rcx;

    BSTEventSource_BSStaticTriShapeDB_PSGRegisteredEvent_RegisterSink(target_rcx, target_rdx);
}

// @f4 0x141c82470  bsmain/BSStaticTriShapeDB.cpp:817
extern "C" {
    extern uint64_t BSTSingletonSDMBase_pinstanceS_BSStaticTriShapeDB_Manager;
    extern void BSTEventSource_BSStaticTriShapeDB_PSGRegisteredEvent_UnregisterSink(void* rcx, void* rdx);
}

void BSStaticTriShapeDB_UnregisterPSGRegisteredEvent(void* rcx, void* rdx) {
    void* target_rcx = (void*)((uintptr_t)BSTSingletonSDMBase_pinstanceS_BSStaticTriShapeDB_Manager + 0x38);
    void* target_rdx = rcx;

    BSTEventSource_BSStaticTriShapeDB_PSGRegisteredEvent_UnregisterSink(target_rcx, target_rdx);
}

// @f4 0x141c82490  bsmain/BSStaticTriShapeDB.cpp:1100
namespace ns_BSStaticTriShapeDB_QueuedHandles_ctor {
class QueuedFile;
// BSStaticTriShapeDB::QueuedHandles: a BSQueuedResourceCollection<BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>, 2> (primary vtable at +0,
// BSResource::IEntryDB::PostFlushNotify vtable at +0x60).  src: RTTI
struct QueuedHandles {
    const void* const* vtable;
    uint8_t unk08[0x58];
    const void* const* postFlushNotifyVtable;
    uint8_t unk68[0x20];
    volatile uint32_t queueState;  // shared with the loader threads
    uint8_t unk8c[0x34];
    uint32_t queueSize;
    uint32_t unkc4;
    int32_t BusyList;
};

// vtables of the collection base and of BSStaticTriShapeDB::QueuedHandles (primary, PostFlushNotify) (src: RTTI)
extern const void* const BSQueuedResourceCollection_vftable_BSStaticTriShapeDB_QueuedFile[];
extern const void* const BSQueuedResourceCollection_vftable_BSStaticTriShapeDB_IEntryDB[];
extern const void* const BSStaticTriShapeDB_QueuedHandles_vftable_QueuedFile[];
extern const void* const BSStaticTriShapeDB_QueuedHandles_vftable_BSResource[];
// base-class constructor
void BSQueuedResourceCollectionBase_ctor_IO_TASK_PRIORITY(QueuedHandles* collection, void* arg1, void* arg2, bool arg3);
// BSTArrayBase constructor
void BSTArrayBase_ctor(uint32_t* arrayBase);

// src: RTTI: constructor of BSStaticTriShapeDB::QueuedHandles (BSQueuedResourceCollection constructor inlined)
QueuedHandles* ConstructBSStaticTriShapeDB_QueuedHandles(QueuedHandles* handles, void* aePriority, QueuedFile* apParent)
{
    BSQueuedResourceCollectionBase_ctor_IO_TASK_PRIORITY(handles, aePriority, apParent, false);
    handles->vtable = BSQueuedResourceCollection_vftable_BSStaticTriShapeDB_QueuedFile;
    handles->postFlushNotifyVtable = BSQueuedResourceCollection_vftable_BSStaticTriShapeDB_IEntryDB;
    handles->queueState = 0x80000000;
    BSTArrayBase_ctor(&handles->queueSize);
    handles->BusyList = -1;
    handles->vtable = BSStaticTriShapeDB_QueuedHandles_vftable_QueuedFile;
    handles->postFlushNotifyVtable = BSStaticTriShapeDB_QueuedHandles_vftable_BSResource;
    return handles;
}
}   // namespace ns_BSStaticTriShapeDB_QueuedHandles_ctor

// @f4 0x141c82500  bsmain/BSStaticTriShapeDB.cpp:1103
namespace ns_BSStaticTriShapeDB_QueuedHandles_dtor {
// The queue's vtables (primary, then the lock base's).  src: RTTI BSStaticTriShapeDB::QueuedHandles
extern void* BSStaticTriShapeDB_QueuedHandles_vftable_QueuedFile[];
extern void* BSStaticTriShapeDB_QueuedHandles_vftable_BSResource[];

struct QueueBase;
struct LockBase;
struct HandleArray;
struct ArrayBase;
void QueuedFile_dtor(QueueBase* base) throw();
void BSResource_IEntryDB_PostFlushNotify_dtor(LockBase* lock) throw();
void BSTArray_Clear_BSStaticTriShapeDB(HandleArray* array, bool freeMemory) throw();
void BSTArrayBase_dtor(ArrayBase* base) throw();

// src: RTTI QueuedFile
struct QueueBase {
    ~QueueBase() { QueuedFile_dtor(this); }
    void** vtable;
    char unknown008[0x58];
};

// src: reasoned name
struct LockBase {
    ~LockBase() { BSResource_IEntryDB_PostFlushNotify_dtor(this); }
    void** vtable;
    char unknown008[0x20];
};

// The count half of an array.  src: BSTArray.h note
struct ArrayBase {
    ~ArrayBase() { BSTArrayBase_dtor(this); }
    uint32_t size;
    char unknown004[4];
};

// The inline-storage half.  src: reasoned name
struct SmallAllocator {
    char unknown000[0x38];
};

// A small array of handles.  src: reasoned name
struct HandleArray {
    ~HandleArray() { BSTArray_Clear_BSStaticTriShapeDB(this, true); }
    SmallAllocator ExtendedBuffer;
    ArrayBase base;
};

// src: RTTI BSStaticTriShapeDB::QueuedHandles
struct QueuedHandles : QueueBase, LockBase {
    __forceinline ~QueuedHandles()
    {
        QueueBase::vtable = BSStaticTriShapeDB_QueuedHandles_vftable_QueuedFile;
        LockBase::vtable = BSStaticTriShapeDB_QueuedHandles_vftable_BSResource;
    }
    HandleArray HandlesA;
};

void BSStaticTriShapeDB_QueuedHandles_dtor(QueuedHandles* self)
{
    self->~QueuedHandles();
}
}   // namespace ns_BSStaticTriShapeDB_QueuedHandles_dtor

// @f4 0x141c82df0  bsmain/BSStaticTriShapeDB.cpp:1184
namespace ns_BSStaticTriShapeDB_QueuedHandles_GetDescription {
int FormatTextBuffer(char* buffer, unsigned __int64 bufferSize, const char* format, ...);

// A task queue whose queued count sits at +0xc0.  src: STRING "Queued %u static tri shapes."
struct QueuedHandles {
    char unknown000[0xc0];
    unsigned int HandlesA_iSize;

    bool BSStaticTriShapeDB_QueuedHandles_GetDescription(char* buffer, unsigned int bufferSize);
};

// Writes the queue's status line.
bool QueuedHandles::BSStaticTriShapeDB_QueuedHandles_GetDescription(char* apDescription, unsigned int aiSize)
{
    FormatTextBuffer(apDescription, aiSize, "Queued %u static tri shapes.", HandlesA_iSize);
    return true;
}
}   // namespace ns_BSStaticTriShapeDB_QueuedHandles_GetDescription

// @f4 0x141c82e20  bsmain/BSStaticTriShapeDB.cpp:1200
namespace ns_BSStaticTriShapeDB_Builder_ctor {
extern char BSStaticTriShapeDB_Builder_vftable;  // vtable of BSStaticTriShapeDB::Builder (src: RTTI)

struct BSTBTreePolicy_Node {
    uint8_t unk00[0x320];
    uint64_t unk320;
    uint8_t unk328[0xa0];
    uint32_t uiUsedEntries;
};

BSTBTreePolicy_Node* BSTObjectArenaHeapAlloc_Allocate(void* owner, uint32_t size, uint8_t flag);


struct Chain {
    void* pHead;
    void* ppTail;
    void* pCurr;
    void* pAvail;
    void* pCurrAddPos;
    void* pCurrHeadPos;
    uint32_t Size;

    inline Chain()
    {
        pHead = 0;
        ppTail = this;
        pCurr = 0;
        pAvail = 0;
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
        Size = 0;
    }
};

struct BSTBTreePolicy {
    uint32_t uiActiveEntry;             // 0x00
    uint32_t uiAllocatedSize;          // 0x04
    BSTBTreePolicy_Node* pRoot;     // 0x08
    void* pAvailNodes;

    inline void Init(uint8_t flag)
    {
        uiActiveEntry = 0;
        uiAllocatedSize = 0x14;
        pRoot = 0;
        pAvailNodes = 0;
        BSTBTreePolicy_Node* allocated = BSTObjectArenaHeapAlloc_Allocate(this, 0x400, flag);
        allocated->uiUsedEntries = 0;
        allocated->unk320 = 0;
        pRoot = allocated;
    }
};

struct Builder {
    const void* vtable;         // 0x00
    Chain OutputDataA;      // 0x08
    uint8_t unk40[8];
    BSTBTreePolicy pool;        // 0x48
    Vector3 OutFileID;
    uint32_t unk6c;
    void* TotalBytes;
    void* unk78;
    void* unk80;
    uint8_t bLockedRenderer;
    uint8_t bReadOnly;
};

Builder* BSStaticTriShapeDB_Builder_ctor(Builder* self, const Vector3* aOutFileID, bool abLockRenderer)
{
    self->vtable = &BSStaticTriShapeDB_Builder_vftable;
    self->OutputDataA.Chain::Chain();
    self->pool.Init(abLockRenderer);
    self->OutFileID = *aOutFileID;
    self->TotalBytes = 0;
    self->unk78 = 0;
    self->unk80 = 0;
    self->bLockedRenderer = abLockRenderer;
    self->bReadOnly = 0;
    return self;
}
}   // namespace ns_BSStaticTriShapeDB_Builder_ctor

// @f4 0x141c83380  bsmain/BSStaticTriShapeDB.cpp:1288
namespace ns_BSStaticTriShapeDB_Builder_dtor {
// BSTObjectArena<DataListElem*,BSTObjectArenaHeapAlloc,1024>::~BSTObjectArena (0x141c87560)
struct ObjectArena_BSTObjectArena_dtor_Builder
{
    ~ObjectArena_BSTObjectArena_dtor_Builder() throw();
    char pad[0x38];
};


struct DataListNode
{
    char pad00[0x320];
    DataListNode* pNext;                      // 0x320
};

struct ClearFunc
{
};

// BSTBTreePolicy<...>::~BSTBTreePolicy (0x141c87400); its first dword is the node count.
struct BSTBTreePolicy
{
    ~BSTBTreePolicy() throw();
    uint32_t uiActiveEntry;                       // 0x48 in the Builder
    uint32_t pad04;
    void* pRoot;                            // 0x50
    DataListNode* pAvailNodes;         // 0x58
};

// BSTBTreePolicy<...>::ClearNode<lambda> (0x141c84f80, anonymous lambda type)
void BSTBTreePolicy_ClearNode_lambda_c0639b6d(BSTBTreePolicy* apPolicy, void** apNode, const ClearFunc* apFunc, bool abFree) throw();

struct LocalShapeMap
{
    char pad00[8];
    BSTBTreePolicy policy;       // 0x48 in the Builder
    BSTObjectArenaHeapAlloc& Alloc() { return *(BSTObjectArenaHeapAlloc*)&policy; }

    ~LocalShapeMap() throw()
    {
        ClearFunc clearFun;
        BSTBTreePolicy_ClearNode_lambda_c0639b6d(&policy, &policy.pRoot, &clearFun, true);
        DataListNode* pNode = policy.pAvailNodes;
        if (pNode)
        {
            do
            {
                DataListNode* pCurrent = pNode;
                pNode = pNode->pNext;
                Alloc().Deallocate(pCurrent);
            } while (pNode);
        }
        policy.uiActiveEntry = 0;
    }
};

namespace BSStaticTriShapeDB
{
// src: RTTI (class name)
class Builder
{
public:
    virtual ~Builder() throw();

    ObjectArena_BSTObjectArena_dtor_Builder OutputDataA;      // 0x08
    LocalShapeMap ShapeMap;                // 0x40
};

// src: PC_PDB_2019 0x141c83380
Builder::~Builder() throw()
{
}

}
}   // namespace ns_BSStaticTriShapeDB_Builder_dtor

// @f4 0x141c83580  bsmain/BSStaticTriShapeDB.cpp:1448
namespace ns_BSStaticTriShapeDB_Builder_AddShape_CpuBuffer {
// Temporary heap block that frees itself.
struct TempBuffer
{
    char* data;
};

void MemoryManager_AutoScrapBuffer_ctor_uint64(TempBuffer* buffer, uint32_t size, uint32_t alignment) throw();
void MemoryManager_AutoScrapBuffer_dtor(TempBuffer* buffer) throw();

// Owns a TempBuffer for the lifetime of a scope.
struct ScopedTempBuffer : TempBuffer
{
    ScopedTempBuffer(uint32_t size, uint32_t alignment) { MemoryManager_AutoScrapBuffer_ctor_uint64(this, size, alignment); }
    ~ScopedTempBuffer() { MemoryManager_AutoScrapBuffer_dtor(this); }
};

// Geometry source: vertex data, 16-bit index data and the vertex descriptor.
struct CpuBuffer
{
    void* pVertexData;
    void* pIndexData;    // 0x08
    uint64_t pParent;
    uint64_t uiVertexDesc;  // 0x18; the low four bits are the vertex size in dwords
};

struct Builder
{
    bool BSStaticTriShapeDB_Builder_AddShape_CpuBuffer(const CpuBuffer* source, uint32_t vertexCount, uint32_t indexCount, void* userData);
};

bool BSStaticTriShapeDB_Builder_AddShape_uint64(Builder* builder, uint64_t vertexDesc, const char* data, uint32_t size,
                   uint32_t vertexCount, uint32_t indexCount, void* userData) throw();

// Packs the vertices and the indices into one block and builds from it.
bool Builder::BSStaticTriShapeDB_Builder_AddShape_CpuBuffer(const CpuBuffer* source, uint32_t aTotalVertexes, uint32_t aTotalIndexes,
                                    void* aOutID)
{
    uint32_t vertexDataSize = (static_cast<uint32_t>(source->uiVertexDesc << 2) & 0x3C) * aTotalVertexes;
    uint32_t indexBufferSize = aTotalIndexes * 2;
    uint32_t dataSize = indexBufferSize + vertexDataSize;
    ScopedTempBuffer buffer(dataSize, 8);
    char* psrc = buffer.data;
    memcpy_s(psrc, vertexDataSize, source->pVertexData, vertexDataSize);
    memcpy_s(psrc + vertexDataSize, indexBufferSize, source->pIndexData, indexBufferSize);
    bool result = BSStaticTriShapeDB_Builder_AddShape_uint64(this, source->uiVertexDesc, psrc, dataSize, aTotalVertexes, aTotalIndexes, aOutID);
    return result;
}
}   // namespace ns_BSStaticTriShapeDB_Builder_AddShape_CpuBuffer

// @f4 0x141c83660  bsmain/BSStaticTriShapeDB.cpp:1324
namespace ns_BSStaticTriShapeDB_Builder_AddShape_uint64 {
struct BSSHA1_Value {
  unsigned char MD[20];
};
extern void BSSHA1_Value_ctor_uint64(BSSHA1_Value *, void *, unsigned);


namespace BSStaticTriShapeDB {
struct ShapeID {
  unsigned FileID, Offset;
};
struct DataListElem {
  DataListElem *pNext;
  unsigned Psg_Offset, Psg_VertexDescLow, Psg_VertexDescHigh, Psg_VertexCount, Psg_IndexCount;
  unsigned FileOffset, DataSize;
  void *payload() { return this + 1; }
};
struct DataList {
  DataListElem *pList;
  unsigned Count;
  DataList() : pList(0), Count(0) {}
  DataList &operator=(const DataList &rhs) {
    pList = rhs.pList;
    Count = rhs.Count;
    return *this;
  }
};
struct BTEntry {
  BSSHA1_Value Key;
  DataList Value;
};
struct TreePage {
  BTEntry Entries[20];
  TreePage *left;
  TreePage *right[20];
  unsigned uiUsedEntries;
};
struct Promotion {
  BTEntry Entry;
  TreePage *pNode;
  Promotion() : pNode(0) { memset(Entry.Key.MD, 0, sizeof(Entry.Key.MD)); }
};
struct NoOpFunctor {};
struct InsertResult {
  NoOpFunctor *rHandler;
  unsigned uiUniqueKey;
};
struct Tree {
  unsigned uiActiveEntry, uiAllocatedSize;
  TreePage *pRoot, *pAvailNodes;
  bool find(const BSSHA1_Value &, DataList &);
};
extern bool BSTBTreePolicy_Search_BSSHA1(TreePage *, const BSSHA1_Value &, DataList **);
inline bool Tree::find(const BSSHA1_Value &key, DataList &list) {
  DataList *found = &list;
  return pRoot && BSTBTreePolicy_Search_BSSHA1(pRoot, key, &found);
}
extern TreePage *BSTObjectArenaHeapAlloc_Allocate(Tree *, unsigned);
extern bool BSTBTreePolicy_InsertEntry_BSSHA1_Value_BSStaticTriShapeDB_BSStaticTriShapeDB(Tree *, TreePage *, unsigned &, Promotion &,
                          const BSSHA1_Value &, const DataList &, InsertResult &,
                          bool);
static inline TreePage *AllocatePage(Tree &tree) {
  TreePage *page = tree.pAvailNodes;
  if (page)
    tree.pAvailNodes = page->left;
  else {
    page = BSTObjectArenaHeapAlloc_Allocate(&tree, 1024);
    tree.uiAllocatedSize += 20;
  }
  return page;
}
struct OutputArena {
  char state[56];
  DataListElem **BSTObjectArena_Reserve_Builder();
};
class Builder {
  void *builderState;
  OutputArena OutputDataA;
  struct ShapeTree {
    void *allocator;
    Tree policy;
  } ShapeMap;
  unsigned OutFileID[3];
  unsigned __int64 TotalBytes;
  unsigned UniqueBytes, TotalShapes, UniqueShapes, CurrOffset;
  bool bLockedRenderer, bReadOnly;
  bool AddShape(unsigned __int64, void *, unsigned, unsigned, unsigned,
                ShapeID &);
};

// src: PC_PDB_2019 0x141c83660
bool Builder::AddShape(unsigned __int64 aVertexDesc, void *apSrc,
                       unsigned aDataSize, unsigned aTotalVertexes,
                       unsigned aTotalIndexes, ShapeID &aOutID) {
  const size_t payloadSize = aDataSize;
  BSSHA1_Value key;
  BSSHA1_Value_ctor_uint64(&key, apSrc, aDataSize);
  DataList list;

  bool bresult = false, unique = true;
  if (ShapeMap.policy.find(key, list)) {
    for (DataListElem *pelem = list.pList; pelem && unique; pelem = pelem->pNext) {
      if (aDataSize == pelem->DataSize &&
          memcmp(apSrc, pelem->payload(), payloadSize) == 0) {
        aOutID.FileID = OutFileID[0];
        aOutID.Offset = pelem->FileOffset;
        unique = false;
        bresult = true;
      } else
        unique = true;
    }
  }
  if (unique && !bReadOnly) {
    DataListElem *pelem = static_cast<DataListElem *>(
        MemoryManager::Instance().Allocate(sizeof(DataListElem) + payloadSize, 0, false));
    DataListElem **slot = OutputDataA.BSTObjectArena_Reserve_Builder();
    if (slot)
      *slot = pelem;
    aOutID.FileID = OutFileID[0];
    aOutID.Offset = pelem->FileOffset = CurrOffset;
    pelem->DataSize = aDataSize;
    pelem->Psg_Offset = CurrOffset;
    pelem->Psg_VertexDescLow = static_cast<unsigned>(aVertexDesc);
    pelem->Psg_VertexDescHigh = static_cast<unsigned>(aVertexDesc >> 32);
    pelem->Psg_VertexCount = aTotalVertexes;
    pelem->Psg_IndexCount = aTotalIndexes;
    memcpy_s(pelem->payload(), payloadSize, apSrc, payloadSize);
    pelem->pNext = list.pList;
    list.pList = pelem;
    ++list.Count;
    Tree &tree = ShapeMap.policy;
    if (!tree.pRoot) {
      TreePage *page = AllocatePage(tree);
      page->uiUsedEntries = 0;
      tree.pRoot = page;
      tree.pRoot->left = 0;
    }
    TreePage *root = tree.pRoot;
    NoOpFunctor visitor;
    Promotion promoted;
    unsigned split = 0;
    InsertResult result = {&visitor, 1};
    BSTBTreePolicy_InsertEntry_BSSHA1_Value_BSStaticTriShapeDB_BSStaticTriShapeDB(&tree, root, split, promoted, key, list, result, false);
    if (split) {
      TreePage *page = AllocatePage(tree);
      page->uiUsedEntries = 1;
      page->left = root;
      memcpy_s(&page->Entries[0].Key, sizeof(BSSHA1_Value), &promoted.Entry.Key,
               sizeof(BSSHA1_Value));
      page->Entries[0].Value = promoted.Entry.Value;
      page->right[0] = promoted.pNode;
      tree.pRoot = page;
    }
    tree.uiActiveEntry += result.uiUniqueKey;
    ++UniqueShapes;
    UniqueBytes += aDataSize;
    CurrOffset += aDataSize;
    bresult = true;
  }
  if (bresult) {
    ++TotalShapes;
    ++TotalBytes;
  }
  return bresult;
}
} // namespace BSStaticTriShapeDB
}   // namespace ns_BSStaticTriShapeDB_Builder_AddShape_uint64

// @f4 0x141c83bc0  bsmain/BSStaticTriShapeDB.cpp:74
namespace ns_BSStaticTriShapeDB_CreateCpuBuffer_uint64 {
extern uint32_t MemoryManager_Instance_uiinitFence;      // memory manager initialization state (2 = ready)

extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* manager, uint32_t* state) throw();

struct Block
{
    char* begin;        // 0x00
    char* end;          // 0x08
    void* unk10;        // 0x10
    void* owner;        // 0x18
    uint32_t count;     // 0x20
    uint32_t pad24;
    char payload[1];    // 0x28
};

Block* BSStaticTriShapeDB_CreateCpuBuffer_uint64(void* aVertexDesc, uint32_t aVertexDataSize, uint32_t aIndexDataSize)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Block* block = (Block*)MemoryManager_Instance_cbuffer.Allocate((size_t)aIndexDataSize + 0x28 + aVertexDataSize, 0x10, true);
    if (block)
    {
        block->begin = block->payload;
        block->end = block->begin + aVertexDataSize;
        block->unk10 = 0;
        block->owner = aVertexDesc;
        block->count = 1;
        return block;
    }
    return 0;
}
}   // namespace ns_BSStaticTriShapeDB_CreateCpuBuffer_uint64

// @f4 0x141c83c60  bsmain/BSStaticTriShapeDB.cpp:79
namespace ns_BSStaticTriShapeDB_CreateCpuBuffer_CpuBuffer {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct CpuBuffer
{
    const void* pVertexData;
    void* pIndexData;
    CpuBuffer* pParent;
    void* uiVertexDesc;
    long RefCount;
};

CpuBuffer* BSStaticTriShapeDB_CreateCpuBuffer_CpuBuffer(CpuBuffer* apBuffer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    CpuBuffer* resource = static_cast<CpuBuffer*>(
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CpuBuffer), 16, true));
    if (resource)
    {
        resource->pVertexData = apBuffer->pVertexData;
        resource->pIndexData = apBuffer->pIndexData;
        resource->pParent = apBuffer;
        resource->uiVertexDesc = apBuffer->uiVertexDesc;
        resource->RefCount = 1;
        _InterlockedIncrement(&apBuffer->RefCount);
        return resource;
    }
    return resource;
}
}   // namespace ns_BSStaticTriShapeDB_CreateCpuBuffer_CpuBuffer

// @f4 0x141c84180  bsmain/BSStaticTriShapeDB.cpp:924
namespace ns_BSStaticTriShapeDB_lambda_7d859c20_operator_call {
struct GridSpec
{
    uint64_t aVertexDesc;
    uint32_t aVertexCount;
    uint32_t aIndexCount;
};

struct CpuBuffer
{
    void* pVertexData;
    void* pIndexData;
};

CpuBuffer* BSStaticTriShapeDB_CreateCpuBuffer_uint64(uint64_t count, uint32_t span, uint32_t bytes);

void BSStaticTriShapeDB_lambda_7d859c20_operator_call(GridSpec* spec, CpuBuffer** arStorage)
{
    uint64_t count = spec->aVertexDesc;
    uint32_t dimC = spec->aIndexCount;
    uint32_t vertexDataSize = (uint32_t)((count << 2) & 0x3c) * spec->aVertexCount;
    uint32_t bytes = dimC * 2;
    CpuBuffer* presult = BSStaticTriShapeDB_CreateCpuBuffer_uint64(count, vertexDataSize, bytes);
    memset(presult->pVertexData, 0, vertexDataSize);
    memset(presult->pIndexData, 0, bytes);
    *arStorage = presult;
}
}   // namespace ns_BSStaticTriShapeDB_lambda_7d859c20_operator_call

// @f4 0x141c84200  bsmain/BSStaticTriShapeDB.cpp:997
namespace ns_BSStaticTriShapeDB_Request_Reader {
// src: PC_PDB_2019 (BSTSmartPointer<T, RefCountPolicy>)
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	T* operator->() const { return pPtr; }

	T* pPtr;  // 00
};

namespace BSResource
{
	// src: PC_PDB_2019 (BSResource::ErrorCode)
	enum ErrorCode
	{
		kNone = 0,
		kNotExist = 1,
		kAsyncPending = 6
	};

	// src: PC_PDB_2019 (BSResource::FileID / ID: hashed file name, extension and directory)
	struct FileID
	{
		unsigned int file;  // 00
		unsigned int ext;   // 04
	};

	struct ID : public FileID
	{
		unsigned int uiDir;  // 08
	};

	// src: PC_PDB_2019 (BSResource::Stream; vtable slot 11 is DoPrefetchAt)
	class Stream
	{
	public:
		virtual ~Stream();
		virtual void VirtualSlot01();
		virtual void VirtualSlot02();
		virtual void VirtualSlot03();
		virtual void VirtualSlot04();
		virtual void VirtualSlot05();
		virtual void VirtualSlot06();
		virtual void VirtualSlot07();
		virtual void VirtualSlot08();
		virtual void VirtualSlot09();
		virtual void VirtualSlot10();
		virtual ErrorCode DoPrefetchAt(unsigned __int64 auiBytes, unsigned __int64 auiPos, unsigned int auiPriority) const;

		unsigned int uiTotalSize;  // 08
		unsigned int uiFlags;      // 0C
	};

	template <class T, class CArgs>
	class Entry;

	template <class Traits>
	class EntryDB;

	template <class Traits, class DB>
	struct EntryDBTraits
	{
		struct CArgs;
	};

	template <class E, class DB>
	class RHandleType;
}

namespace BSBTreeFile
{
	// src: PC_PDB_2019 (fixed-size-entry leaf page; the top bit of the count marks a leaf)
	template <class E, class K, unsigned int SIZE>
	struct PGFSEDL
	{
		typedef E EntryType;

		bool IsValidIndex(unsigned int auiIndex) const { return auiIndex < (uiCount & 0x7FFFFFFF); }

		E aEntries[(SIZE - 4) / sizeof(E)];
		unsigned int auiUnused[(SIZE - 4 - ((SIZE - 4) / sizeof(E)) * sizeof(E)) / 4];
		unsigned int uiCount;  // SIZE - 4
	};

	// src: PC_PDB_2019 (BSBTreeFile::BPTree<Pager, Page, DEPTH>)
	template <class Pager, class Page, unsigned int DEPTH>
	class BPTree
	{
	public:
		struct Cursor
		{
			struct Level
			{
				Page* pPage;    // 00
				void* pHandle;  // 08
			};

			Level PageA[DEPTH];        // 00
			unsigned int uiPosA[DEPTH];  // 30
			unsigned int uiDepth;          // 3C
		};

		bool CursorGoto(Cursor& arCursor, const BSResource::ID& aKey) const;

		bool CursorGetEntry(const Cursor& arCursor, typename Page::EntryType& arEntry) const
		{
			if (arCursor.uiDepth != uiDepth)
			{
				return false;
			}
			const unsigned int uiLevel = uiDepth - 1;
			const Page* pPage = arCursor.PageA[uiLevel].pPage;
			const unsigned int uiIndex = arCursor.uiPosA[uiLevel];
			const bool bValid = pPage->IsValidIndex(uiIndex);
			if (bValid)
			{
				arEntry = pPage->aEntries[uiIndex];
			}
			return bValid;
		}

		Pager* pFPol;              // 00
		unsigned int auiRoot[5];    // 08
		unsigned int uiDepth;       // 1C
	};
}

namespace BSStaticTriShapeDB
{
	struct CpuBuffer;

	// src: PC_PDB_2019 (BSStaticTriShapeDB::Index)
	class Index
	{
	public:
		class Pager;

		struct Entry
		{
			const Entry& operator=(const Entry& arEntry);

			BSResource::ID NameID;                                   // 00
			unsigned int BaseOffset;                               // 0C
			BSTSmartPointer<BSResource::Stream> spStream;        // 10
			unsigned __int64 VertexDesc;                       // 18
			unsigned int VertexCount;                             // 20
			unsigned int IndexCount;                              // 24
		};

		typedef BSBTreeFile::BPTree<Pager, BSBTreeFile::PGFSEDL<Entry, BSResource::ID, 4096>, 3> Tree;

		struct CursorWithEntry : public Tree::Cursor
		{
			Entry entry;  // 40
		};

		Tree Tr;  // 00
	};

	class Reader : public Index::CursorWithEntry
	{
	public:
		Index* pIndex;  // 68
	};

	// src: PC_PDB_2019 (BSStaticTriShapeDB::DBTraits)
	struct DBTraits
	{
		struct ArgsType
		{
			unsigned __int64 VertexDesc;  // 00
			unsigned int Offset;          // 08
			unsigned int VertexCount;        // 0C
			unsigned int IndexCount;         // 10
			bool bCreateSRV;                // 14
		};
	};

	typedef BSResource::EntryDB<DBTraits> DB;
	typedef BSResource::Entry<CpuBuffer*, BSResource::EntryDBTraits<DBTraits, DB>::CArgs> DBEntry;
	typedef BSResource::RHandleType<DBEntry, DB> RHandle;

	BSResource::ErrorCode Request(Reader& aReader, const BSResource::ID& aID, RHandle& aResult, unsigned int aPriority, bool abCreateSRV);
}

namespace BSResource
{
	template <>
	class EntryDB<BSStaticTriShapeDB::DBTraits>
	{
	public:
		ErrorCode RequestBypassStreamLookup(const ID& aID, BSStaticTriShapeDB::RHandle& aResult, unsigned int aPriority,
			const BSStaticTriShapeDB::DBTraits::ArgsType& aArgs, const BSTSmartPointer<Stream>& aspStream);

		char cUnknown[0x108];
		unsigned int uiBasePriority;  // 108
	};
}

// BSTSingletonSDM<BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>>::pInstance
extern BSStaticTriShapeDB::DB* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

// src: PC_PDB_2019 0x141c84200
BSResource::ErrorCode BSStaticTriShapeDB::Request(Reader& aReader, const BSResource::ID& aID, RHandle& aResult, unsigned int aPriority, bool abCreateSRV)
{
	BSResource::ErrorCode ec = BSResource::kNotExist;
	if (aReader.pIndex->Tr.CursorGoto(aReader, aID) && aReader.pIndex->Tr.CursorGetEntry(aReader, aReader.entry))
	{
		Index::Entry& entry = aReader.entry;

		const unsigned __int64 uiVertexDesc = entry.VertexDesc;
		const unsigned int uiOffset = entry.BaseOffset + aID.file;
		const unsigned int uiVertices = entry.VertexCount;
		const unsigned int uiIndices = entry.IndexCount;

		DBTraits::ArgsType args;
		args.VertexDesc = uiVertexDesc;
		args.Offset = uiOffset;
		args.VertexCount = uiVertices;
		args.IndexCount = uiIndices;
		args.bCreateSRV = abCreateSRV;
		ec = BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->RequestBypassStreamLookup(aID, aResult, aPriority, args, entry.spStream);
		if (ec == BSResource::kAsyncPending && !(entry.spStream->uiFlags & 1))
		{
			const unsigned int uiVertexSize = static_cast<unsigned int>(uiVertexDesc << 2) & 0x3C;
			entry.spStream->DoPrefetchAt(uiVertexSize * uiVertices + uiIndices * sizeof(unsigned short), uiOffset,
				(aPriority << 8) | BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->uiBasePriority);
		}
	}
	return ec;
}
}   // namespace ns_BSStaticTriShapeDB_Request_Reader

// @f4 0x141c84380  bsmain/BSStaticTriShapeDB.cpp:1297
namespace ns_BSStaticTriShapeDB_lambda_c0639b6d_operator_call {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Node {
    Node* pNext;
};

extern "C" void BSStaticTriShapeDB_lambda_c0639b6d_operator_call(void* a, void* b, Node** aList)
{
    Node* pcurr = *aList;
    if (pcurr != nullptr) {
        do {
            Node* pnext = pcurr->pNext;
            if (MemoryManager_Instance_uiinitFence != 2U) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, pcurr, false);
            pcurr = pnext;
        } while (pcurr != nullptr);
    }
}
}   // namespace ns_BSStaticTriShapeDB_lambda_c0639b6d_operator_call

// @f4 0x141c843e0  bsmain/BSStaticTriShapeDB.cpp:1303
namespace ns_BSStaticTriShapeDB_lambda_c0639b6d_helper_func_cdecl {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Node {
    Node* pNext;
};

extern "C" void BSStaticTriShapeDB_lambda_c0639b6d_helper_func_cdecl(void* self, Node** aList)
{
    Node* node = *aList;
    if (node != nullptr) {
        do {
            Node* next = node->pNext;
            if (MemoryManager_Instance_uiinitFence != 2U) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
            node = next;
        } while (node != nullptr);
    }
}
}   // namespace ns_BSStaticTriShapeDB_lambda_c0639b6d_helper_func_cdecl

// @f4 0x141c84460  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSStaticTriShapeDB_lambda_4336fd2a_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BSStaticTriShapeDB_lambda_4336fd2a_operator_call(HandleOwner* owner, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle)
{
    void* entry = aHandle->pEntry;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_BSStaticTriShapeDB_lambda_4336fd2a_operator_call

// @f4 0x141c84520  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BSStaticTriShapeDB_lambda_02472ac0_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}

// @f4 0x141c84540  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSStaticTriShapeDB_lambda_02472ac0_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool BSStaticTriShapeDB_lambda_02472ac0_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_BSStaticTriShapeDB_lambda_02472ac0_helper_func_cdecl

// @f4 0x141c845a0  bsresource/bsresourceentrycache.h:415
namespace ns_BSResource_REntryCache_Acquire_BSStaticTriShapeDB_CpuBuffer {
namespace BSResource {

struct FileID {
    uint32_t uiFile;
    uint32_t uiExt;
};

struct ID : public FileID {
    uint32_t uiDir;
};

struct Entry {
    ID id;
    volatile long refCount;
    uint64_t pad10;
    void* pData18;
    void* pData20;
    uint32_t uiFlags28;
    uint32_t pad2c;
};

struct VolInt {
    volatile long v;
    explicit VolInt(long x) : v(x) {}
};

} // namespace BSResource

extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

extern uint32_t BSResource_REntryCache_deadbeef_BSStaticTriShapeDB;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

extern BSResource::Entry* BSResource_REntryCache_Create_BSStaticTriShapeDB(void* self, const BSResource::ID& arID);
extern void BSResource_REntryCache_RemoveTombstones_BSStaticTriShapeDB(void* self);
extern BSResource::Entry** BSResource_REntryCache_Search_BSStaticTriShapeDB(void* self, const BSResource::ID& arID, void* sentinel);
extern void* MemoryManager_Allocate(void* memMgr, uint64_t size, uint32_t align, bool aligned);
extern void MemoryManager_UpdateInitState(void* memMgr, uint32_t* fence);
extern void BSResource_EntryBase_ctor_BSResourceEntryDB(void* entry, const BSResource::ID& arID);
extern void* BSResource_DAP_Allocate(uint32_t size);
extern void BSResource_DAP_Deallocate(void* ptr);

namespace BSResource {

struct REntryCache {
    volatile long lock;
    uint32_t pad04;
    Entry** pTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint32_t uiGrowThreshold;
    uint32_t uiTotalAllocated;

    void LockRead(uint32_t& spins) {
        int32_t cur = lock & 0x7FFFFFFF;
        VolInt expected(cur);
        VolInt desired(cur + 1);
        long prev = _InterlockedCompareExchange(&lock, desired.v, expected.v);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            VolInt exp2(cur);
            VolInt des2(cur + 1);
            prev = _InterlockedCompareExchange(&lock, des2.v, exp2.v);
        }
    }

    bool UpgradeToWrite(uint32_t& spins) {
        VolInt desired((long)0x80000000);
        VolInt expected(1);
        bool ok = (_InterlockedCompareExchange(&lock, desired.v, expected.v) == 1);
        if (!ok) {
            _InterlockedDecrement(&lock);
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        } else {
            _mm_mfence();
        }
        return ok;
    }

    void UnlockWrite() {
        VolInt zero(0);
        _mm_mfence();
        _InterlockedExchange(&lock, zero.v);
    }

    static void InsertIntoTable(Entry** table, uint32_t cap, Entry* entry) {
        uint32_t mask = cap - 1;
        uint32_t idx = entry->id.uiFile & mask;
        uint32_t probes = mask;
        do {
            if (!table[idx]) {
                table[idx] = entry;
                probes = 1;
            } else {
                idx = (idx * 5 + 1) & mask;
            }
        } while (--probes != 0);
    }

    Entry* Acquire(const ID& arID, void (&arFunctor)(const Entry&));
};

// Acquires or creates a cached resource entry by ID, growing or purging tombstones as needed.
// src: PC_PDB_2019 0x141c845a0
Entry* REntryCache::Acquire(const ID& arID, void (&arFunctor)(const Entry&)) {
    Entry* pEntry = 0;
    struct { uint32_t n; } uiSpins = { 0 };

    do {
        LockRead(uiSpins.n);
        Entry** ppresult = BSResource_REntryCache_Search_BSStaticTriShapeDB(this, arID, &BSResource_REntryCache_deadbeef_BSStaticTriShapeDB);
        if (ppresult) {
            Entry* pFound = *ppresult;
            uint32_t bTombstone = (pFound == (Entry*)&BSResource_REntryCache_deadbeef_BSStaticTriShapeDB);
            if (!bTombstone && pFound) {
                _InterlockedIncrement(&pFound->refCount);
                pEntry = pFound;
                _mm_mfence();
                _InterlockedDecrement(&lock);
                continue;
            }
            if (uiCount + 1 < uiGrowThreshold) {
                if (UpgradeToWrite(uiSpins.n)) {
                    pEntry = BSResource_REntryCache_Create_BSStaticTriShapeDB(this, arID);
                    arFunctor(*pEntry);
                    if (uiCapacity > 0x20 && uiTombstones > (uiCapacity >> 1)) {
                        BSResource_REntryCache_RemoveTombstones_BSStaticTriShapeDB(this);
                        InsertIntoTable(pTable, uiCapacity, pEntry);
                        ++uiCount;
                        ++uiTotalAllocated;
                    } else {
                        *ppresult = pEntry;
                        uiTombstones -= bTombstone;
                        ++uiCount;
                        ++uiTotalAllocated;
                    }
                    UnlockWrite();
                }
                continue;
            }
        }

        if (UpgradeToWrite(uiSpins.n)) {
            uint32_t oldCap = uiCapacity;
            uint32_t newCap = oldCap + oldCap;
            Entry** newTable = (Entry**)BSResource_DAP_Allocate(newCap * 8);
            memset(newTable, 0, (size_t)newCap * 8);
            for (uint32_t ui = 0; ui < uiCapacity; ++ui) {
                Entry* e = pTable[ui];
                if (e && e != (Entry*)&BSResource_REntryCache_deadbeef_BSStaticTriShapeDB) {
                    InsertIntoTable(newTable, newCap, e);
                }
            }
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            Entry* e = (Entry*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Entry), 0, false);
            if (e) {
                BSResource_EntryBase_ctor_BSResourceEntryDB(e, arID);
                e->pData18 = 0;
                e->pData20 = 0;
                e->uiFlags28 = 0;
                pEntry = e;
            } else {
                pEntry = 0;
            }
            arFunctor(*pEntry);
            InsertIntoTable(newTable, newCap, pEntry);
            BSResource_DAP_Deallocate(pTable);
            uiCapacity = newCap;
            pTable = newTable;
            uiTombstones = 0;
            uint32_t newThresh = (newCap * 2) / 3;
            if (newThresh < 16) {
                newThresh = 16;
            }
            ++uiCount;
            ++uiTotalAllocated;
            uiGrowThreshold = newThresh;
            UnlockWrite();
        }
    } while (!pEntry);

    return pEntry;
}

} // namespace BSResource
}   // namespace ns_BSResource_REntryCache_Acquire_BSStaticTriShapeDB_CpuBuffer

// @f4 0x141c84930  bsresource/bsresourceentrycache.h:415
namespace ns_BSResource_REntryCache_Acquire_lambda_4efdf1a5 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager *, int *);
void *BSResource_DAP_Allocate(unsigned);
void BSResource_DAP_Deallocate(void *);

struct BSSafeSleep {
  unsigned attempts;
  BSSafeSleep() : attempts(0) {}
  void wait() {
    if (attempts < 10000) {
      ++attempts;
      Sleep(0);
    } else
      Sleep(1);
  }
};

namespace BSResource {
struct FileID {
  unsigned uiFile, uiExt;
};
struct ID : FileID {
  unsigned uiDir;
};
class Stream;
struct StreamPtr {
  Stream *pPtr;
};
namespace SDirectory2 {
class Cursor;
bool Retrieve(Cursor &, StreamPtr &);
} // namespace SDirectory2
struct EntryBase;
void BSResource_EntryBase_ctor_BSResourceEntryDB(EntryBase *, const ID &);
struct EntryBase {
  explicit EntryBase(const ID &arID) throw() { BSResource_EntryBase_ctor_BSResourceEntryDB(this, arID); }

  ID NameID;
  BSTAtomicValue<volatile unsigned> Ctrl;
  StreamPtr pStream;
};

template <class Storage, class Args> struct Entry : EntryBase {
  Entry *pNext;
  Storage Data;
  unsigned UserFlags;
  Entry(const ID &arID) throw()
      : EntryBase(arID), pNext(0), Data(), UserFlags(0) {}
  static void *operator new(size_t size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
  }
};
struct DAP {};
template <class S, class A, class Policy, unsigned Count>
struct EntryCacheTraits {
  typedef Entry<S, A> ResourceEntry;
};
template <class T> struct EntryDB;
template <class D, class T> struct EntryDBTraits {
  struct CArgs;
};
template <class Traits> struct REntryCache {
  typedef typename Traits::ResourceEntry ResourceEntry;
  BSTAtomicValue<volatile unsigned> Ctrl;
  ResourceEntry **ppTable;
  unsigned TableSize, TombstoneCount, Active, MaxActive, Misses;
  void AcquireReadCtrl(BSSafeSleep &arSleeper) {
    unsigned prior = Ctrl.value;
    for (;;) {
      prior &= 0x7fffffffu;
      const unsigned expected = prior;
      const unsigned desired = prior + 1;
      const unsigned observed = Ctrl.compareExchange(expected, desired);
      if (observed == expected)
        break;
      if (observed & 0x80000000u) {
        arSleeper.wait();
        prior = Ctrl.value;
        continue;
      }
      prior = observed;
    }
  }
  bool TryAcquireWriteOrResetCtrl(BSSafeSleep &arSleeper) {
    bool acquired = Ctrl.compareExchange(1, 0x80000000u) == 1;
    if (!acquired) {
      Ctrl.decrement();
      arSleeper.wait();
    } else
      _mm_mfence();
    return acquired;
  }
  static void insert(ResourceEntry **slots, unsigned count,
                     ResourceEntry *entry) {
    unsigned mask = count - 1;
    unsigned index = mask & entry->NameID.uiFile;
    unsigned left = mask;
    do {
      if (!slots[index]) {
        slots[index] = entry;
        left = 1;
      } else
        index = (index * 5 + 1) & mask;
    } while (--left);
  }
  template <class F> ResourceEntry *Acquire(const ID &, const F &);
};
} // namespace BSResource
namespace BSStaticTriShapeDB {
struct CpuBuffer;
struct DBTraits;
} // namespace BSStaticTriShapeDB
namespace BSResource {
typedef EntryCacheTraits<
    BSStaticTriShapeDB::CpuBuffer *,
    EntryDBTraits<BSStaticTriShapeDB::DBTraits,
                  EntryDB<BSStaticTriShapeDB::DBTraits>>::CArgs,
    DAP, 64>
    Traits;
typedef Traits::ResourceEntry ResourceEntry;
typedef REntryCache<Traits> Cache;
template <class E> struct CursorInitializer {
  SDirectory2::Cursor *&cursor;
  void operator()(E &entry) const {
    SDirectory2::Retrieve(*cursor, entry.pStream);
  }
};
extern ResourceEntry BSResource_REntryCache_deadbeef_BSStaticTriShapeDB;
ResourceEntry **BSResource_REntryCache_Search_BSStaticTriShapeDB(Cache *, const ID &, ResourceEntry *);
ResourceEntry *BSResource_REntryCache_Create_BSStaticTriShapeDB(Cache *, const ID &);
void BSResource_REntryCache_RemoveTombstones_BSStaticTriShapeDB(Cache *);

// src: PC_PDB_2019 0x141c84930
template <>
template <>
ResourceEntry *Cache::Acquire<CursorInitializer<ResourceEntry>>(
    const ID &arID, const CursorInitializer<ResourceEntry> &arFunctor) {
  ResourceEntry *result = 0;
  BSSafeSleep spins;
  do {
    AcquireReadCtrl(spins);
    ResourceEntry **slot = BSResource_REntryCache_Search_BSStaticTriShapeDB(this, arID, &BSResource_REntryCache_deadbeef_BSStaticTriShapeDB);
    ResourceEntry *old = 0;
    unsigned reused = 0;
    if (slot) {
      old = *slot;
      reused = old == &BSResource_REntryCache_deadbeef_BSStaticTriShapeDB;
    }
    if (!reused && old) {
      old->Ctrl.increment();
      result = old;
      _mm_mfence();
      Ctrl.decrement();
    } else if (slot && Active + 1 < MaxActive) {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      result = BSResource_REntryCache_Create_BSStaticTriShapeDB(this, arID);
      arFunctor(*result);
      if (TableSize > 32 && TombstoneCount > TableSize / 2) {
        BSResource_REntryCache_RemoveTombstones_BSStaticTriShapeDB(this);
        insert(ppTable, TableSize, result);
      } else {
        *slot = result;
        TombstoneCount -= reused;
      }
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    } else {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      const unsigned oldSize = TableSize;
      const unsigned count = oldSize << 1;
      ResourceEntry **slots = static_cast<ResourceEntry **>(
          BSResource_DAP_Allocate(count * unsigned(sizeof(ResourceEntry *))));
      memset(slots, 0, size_t(count) * sizeof(*slots));
      for (unsigned ui = 0; ui < TableSize; ++ui) {
        ResourceEntry *const &old = ppTable[ui];
        if (old && old != &BSResource_REntryCache_deadbeef_BSStaticTriShapeDB)
          insert(slots, count, old);
      }
      result = new ResourceEntry(arID);
      arFunctor(*result);
      insert(slots, count, result);
      BSResource_DAP_Deallocate(ppTable);
      TableSize = count;
      ppTable = slots;
      TombstoneCount = 0;
      unsigned limit = count * 2 / 3;
      MaxActive = limit < 16 ? 16 : limit;
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    }
  } while (!result);
  return result;
}
} // namespace BSResource
}   // namespace ns_BSResource_REntryCache_Acquire_lambda_4efdf1a5

// @f4 0x141c84ce0  bssystem/BSTBTreeFile.h:2070
namespace ns_BSBTreeFile_PGFSEDL_ClearEach_BSStaticTriShapeDB {
// src: PC_PDB_2019 0x141c84ce0

namespace BSResource {

struct FileID {
    uint32_t uiFile;
    uint32_t uiExt;

    __forceinline uint64_t GetValue64() const {
        return (static_cast<uint64_t>(uiExt) << 32) | uiFile;
    }
    __forceinline void SetValue64(uint64_t aVal) {
        uiFile = static_cast<uint32_t>(aVal);
        uiExt = static_cast<uint32_t>(aVal >> 32);
    }
    __forceinline FileID& operator=(const FileID& arOther) {
        SetValue64(arOther.GetValue64());
        return *this;
    }
    __forceinline bool operator==(const FileID& arOther) const {
        return GetValue64() == arOther.GetValue64();
    }
    __forceinline bool operator<(const FileID& arOther) const {
        return GetValue64() < arOther.GetValue64();
    }
    __forceinline bool operator>(const FileID& arOther) const {
        return GetValue64() > arOther.GetValue64();
    }
};

struct ID : FileID {
    uint32_t uiDir;

    __forceinline ID& operator=(const ID& arOther) {
        uiDir = arOther.uiDir;
        FileID::operator=(arOther);
        return *this;
    }
    __forceinline bool operator==(const ID& arOther) const {
        return (uiDir == arOther.uiDir) & FileID::operator==(arOther);
    }
    __forceinline bool operator<(const ID& arOther) const {
        return (uiDir < arOther.uiDir) | ((uiDir == arOther.uiDir) & FileID::operator<(arOther));
    }
    __forceinline bool operator>(const ID& arOther) const {
        return (uiDir > arOther.uiDir) | ((uiDir == arOther.uiDir) & FileID::operator>(arOther));
    }
};

class Stream {
public:
    virtual ~Stream();
    uint32_t pad08;
    long uiFlags;

    __forceinline void DecRef() {
        long expected = uiFlags;
        long oldVal;
        long newVal;
        do {
            oldVal = expected;
            newVal = oldVal - 0x1000;
            expected = _InterlockedCompareExchange(&uiFlags, newVal, oldVal);
        } while (expected != oldVal);
        if ((newVal & 0xfffff000) == 0) {
            delete this;
        }
    }
};

namespace Archive2 {
namespace Index {
class Pager;
struct EntryHeader {
    BSResource::ID NameID;
    uint8_t DataFileIndex;
    uint8_t ChunkCount;
    uint16_t ChunkOffsetOrType;
};
class Entry : public EntryHeader {
public:
    char Buffer[16];
    void* StringName;

    Entry(const Entry& arOther);
    ~Entry();
    Entry& operator=(const Entry& arOther);
    __forceinline const BSResource::ID& GetKey() const { return NameID; }
};
}
}

} // namespace BSResource

namespace BGSCombinedCellGeometryDB {
class CDXInfoKey {
public:
    uint64_t HighBits;
    uint64_t LowBits;

    __forceinline const CDXInfoKey& GetKey() const { return *this; }
    __forceinline bool operator==(const CDXInfoKey& o) const {
        return HighBits == o.HighBits && LowBits == o.LowBits;
    }
    __forceinline bool operator<(const CDXInfoKey& o) const {
        return HighBits < o.HighBits || (HighBits == o.HighBits && LowBits < o.LowBits);
    }
    __forceinline bool operator>(const CDXInfoKey& o) const {
        return HighBits > o.HighBits || (HighBits == o.HighBits && LowBits > o.LowBits);
    }
};
namespace CDX { class Pager; }
} // namespace BGSCombinedCellGeometryDB

namespace BSTextureArray {
class PagerType;
class MasterTexture;

struct Info {
    uint32_t uiWidth;
    uint32_t uiHeight;
    uint32_t uiFormat;
    uint32_t uiUserKey;

    __forceinline uint64_t Low64() const {
        return (static_cast<uint64_t>(uiHeight) << 32) | uiWidth;
    }
    __forceinline uint64_t High64() const {
        return (static_cast<uint64_t>(uiUserKey) << 32) | uiFormat;
    }
    __forceinline bool operator==(const Info& o) const {
        return Low64() == o.Low64() && High64() == o.High64();
    }
    __forceinline bool operator<(const Info& o) const {
        return Low64() <= o.Low64() && (Low64() != o.Low64() || High64() < o.High64());
    }
    __forceinline bool operator>(const Info& o) const {
        return o < *this;
    }
};

namespace MasterTextureDB {
struct Entry {
    Info Key;
    MasterTexture* pValue;

    __forceinline const Info& GetKey() const { return Key; }
};
}

class MasterTexture {
public:
    struct IDToVirtualEntry {
        BSResource::ID ID;
        uint32_t uiVirtualIndex;

        __forceinline const BSResource::ID& GetKey() const { return ID; }
    };
};

} // namespace BSTextureArray

namespace BSGraphics {
struct TextureHeader {
    uint64_t ui64;
};
}

namespace BSTextureStreamer {
class Pager;
struct TextureDescHeader {
    BSResource::ID ID;
    uint8_t ucDataFileIndex;
    uint8_t ucChunkCount;
    uint16_t usChunkOffset;
};
struct ChunkDesc {
    uint64_t uiDataFileOffset;
    uint32_t uiSize;
    uint32_t uiUncompressedSize;
    uint16_t usMipFirst;
    uint16_t usMipLast;
    uint32_t uiPadding;
};
template <class Hdr>
struct NativeDesc : TextureDescHeader {
    Hdr Info;
    ChunkDesc ChunkA[4];
    BSFixedString StreamName;

    NativeDesc(const NativeDesc& arOther);
    const NativeDesc& operator=(const NativeDesc& arOther);

    __forceinline const BSResource::ID& GetKey() const { return ID; }
};
}

namespace BSStaticTriShapeDB {
namespace Index {
class Pager;
struct Entry {
    BSResource::ID NameID;
    uint32_t BaseOffset;
    BSResource::Stream* Stream;
    uint64_t VertexDesc;
    uint32_t VertexCount;
    uint32_t IndexCount;

    Entry(const Entry& arOther);
    __forceinline ~Entry() {
        if (Stream) {
            Stream->DecRef();
        }
    }
    __forceinline const BSResource::ID& GetKey() const { return NameID; }
};
}
}

namespace BSBTreeFile {

template <class Pager, class NodePolicy, uint32_t MAX_DEPTH>
class BPTree {
public:
    struct NOOPFunctor {
        template <class T>
        __forceinline void operator()(T&) {}
    };
};

template <class Key, uint32_t PAGE_SIZE>
struct PageBasics {
    static const uint32_t FooterOffset = PAGE_SIZE - sizeof(uint32_t);
    static const uint32_t MaxInteriorKeys = ((PAGE_SIZE - 12U) / (sizeof(Key) + sizeof(uint64_t))) & ~1U;
    static const uint32_t HalfInteriorKeys = MaxInteriorKeys / 2;

    struct InteriorNode {
        Key KeyA[MaxInteriorKeys];
        uint64_t uiPageIndexA[MaxInteriorKeys + 1];
    };

    static __forceinline uint32_t GetInteriorCount(const InteriorNode* apNode) {
        return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(apNode) + FooterOffset);
    }
    static __forceinline void SetInteriorCount(InteriorNode* apNode, uint32_t auiCount) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(apNode) + FooterOffset) = auiCount;
    }
    static __forceinline uint32_t GetLeafCount(const void* apPage) {
        return *reinterpret_cast<const uint32_t*>(static_cast<const char*>(apPage) + FooterOffset) & 0x7fffffffU;
    }
    static __forceinline void SetLeafCount(void* apPage, uint32_t auiCount) {
        *reinterpret_cast<uint32_t*>(static_cast<char*>(apPage) + FooterOffset) = auiCount | 0x80000000U;
    }

    static void MoveToNode(InteriorNode* __restrict apDest, uint32_t auiDestPos, InteriorNode* __restrict apSrc, uint32_t auiSourcePos, uint32_t auiCount);
    static void ShiftRight(InteriorNode* apNode, uint32_t auiStart, uint32_t auiEnd);
    static void ShiftLeft(InteriorNode* apNode, uint32_t auiStart, uint32_t auiEnd);
    static void MoveLeft(InteriorNode* apNode, uint32_t auiDest, uint32_t auiStart, uint32_t auiCount);
    static void MoveRight(InteriorNode* apNode, uint32_t auiStart, uint32_t auiDest, uint32_t auiCount);
    static bool TryInsertAt(InteriorNode* apNode, const Key& arKey, uint64_t auiPageIndex, uint32_t auiPos);
    static uint32_t QPosForKey(const InteriorNode* apNode, const Key& arKey);
    static void InsertSplit(InteriorNode* __restrict apDest, InteriorNode* __restrict apSrc, Key& arKeySplit, uint64_t auiPageIndex, uint32_t auiPos);
};

template <class Entry, class Key, uint32_t PAGE_SIZE>
struct PGFSEDL : PageBasics<Key, PAGE_SIZE> {
    static const uint32_t MaxLeafEntries = ((PAGE_SIZE - sizeof(uint32_t)) / sizeof(Entry)) & ~1U;
    static const uint32_t HalfEntries = MaxLeafEntries / 2;

    struct LeafNode {
        Entry EntryA[MaxLeafEntries];
    };

private:
    static inline void MoveToNode(LeafNode* __restrict apDest, uint32_t auiDestPos, LeafNode* __restrict apSrc, uint32_t auiSrcPos, uint32_t auiCount) {
        if (auiCount != 0) {
            Entry* pDest = apDest->EntryA + auiDestPos;
            Entry* pSrc = apSrc->EntryA + auiSrcPos;
            size_t bytes = uint32_t(auiCount * uint32_t(sizeof(Entry)));
            memcpy_s(pDest, bytes, pSrc, bytes);
        }
    }
    static __forceinline void ShiftRight(LeafNode* apNode, uint32_t auiStart, uint32_t auiEnd) {
        auiEnd -= auiStart;
        if (auiEnd != 0) {
            Entry* p = apNode->EntryA + auiStart;
            size_t bytes = uint32_t(auiEnd * uint32_t(sizeof(Entry)));
            memmove_s(p + 1, bytes, p, bytes);
        }
    }
    static __forceinline void ShiftLeft(LeafNode* apNode, uint32_t auiStart, uint32_t auiEnd) {
        auiEnd -= auiStart;
        if (auiEnd != 0) {
            Entry* p = apNode->EntryA + auiStart;
            size_t bytes = uint32_t(auiEnd * uint32_t(sizeof(Entry)));
            memmove_s(p, bytes, p + 1, bytes);
        }
    }

public:
    template <class Functor>
    static void ClearEach(LeafNode* apNode, Functor& arFunctor);
    static bool TryRemoveAt(LeafNode* __restrict apNode, Entry& arPrev, uint32_t auiPos, uint32_t& aruiUnderflow);
    static bool Search(const LeafNode* apNode, const Key& arKey, uint32_t& aruiPos);
};

} // namespace BSBTreeFile

namespace BSBTreeFile {
template <>
template <>
void PGFSEDL<BSStaticTriShapeDB::Index::Entry, BSResource::ID, 4096>::ClearEach<BPTree<BSStaticTriShapeDB::Index::Pager, PGFSEDL<BSStaticTriShapeDB::Index::Entry, BSResource::ID, 4096>, 3>::NOOPFunctor>(LeafNode* apNode, BPTree<BSStaticTriShapeDB::Index::Pager, PGFSEDL<BSStaticTriShapeDB::Index::Entry, BSResource::ID, 4096>, 3>::NOOPFunctor& arFunctor) {
    typedef BSStaticTriShapeDB::Index::Entry EntryT;
    uint32_t count = GetLeafCount(apNode);
    for (uint32_t i = 0; i < count; ++i) {
        arFunctor(apNode->EntryA[i]);
        apNode->EntryA[i].~EntryT();
    }
    SetLeafCount(apNode, 0);
}
}
}   // namespace ns_BSBTreeFile_PGFSEDL_ClearEach_BSStaticTriShapeDB

// @f4 0x141c84d70  bscore/bsthashmap.h:304
namespace ns_BSTHashMapBase_ClearEach_BSSHA1 {

struct ClearFunctor
{
    void* pCapture;
};

struct BTNode
{
    char pad0[0x320];
    BTNode* pNextBlock;
};

struct BSTBTreePolicy : public BSTObjectArenaHeapAlloc
{
    uint32_t uiActiveEntry;
    BTNode* pRoot;
    BTNode* pAvailNodes;
};

void BSTBTreePolicy_ClearNode_lambda_c0639b6d(BSTBTreePolicy* apPolicy, BTNode** appRoot, ClearFunctor aFunctor, bool abFreeMemory);

struct BTreeHashMap
{
    void* vtable;
    BSTBTreePolicy kPolicy;

    void BSTHashMapBase_ClearEach_BSSHA1(ClearFunctor aFunctor, bool abFreeMemory);
};

void BTreeHashMap::BSTHashMapBase_ClearEach_BSSHA1(ClearFunctor aFunctor, bool abFreeMemory)
{
    BSTBTreePolicy* pPolicy = &kPolicy;
    BSTBTreePolicy_ClearNode_lambda_c0639b6d(pPolicy, &pPolicy->pRoot, aFunctor, abFreeMemory);
    if (abFreeMemory)
    {
        for (BTNode* pBlock = pPolicy->pAvailNodes; pBlock; )
        {
            BTNode* pFree = pBlock;
            pBlock = pBlock->pNextBlock;
            pPolicy->Deallocate(pFree);
        }
    }
    pPolicy->uiActiveEntry = 0;
}
}   // namespace ns_BSTHashMapBase_ClearEach_BSSHA1

// @f4 0x141c84dd0  bscore/bstbtree.h:359
namespace ns_BSTBTreePolicy_ClearEachImpl_BSSHA1_BSStaticTriShapeDB {
extern void BSTBTreePolicy_ClearNode_BSSHA1_BSStaticTriShapeDB(void* self, void* a2, void* arg, bool flag);
extern void BSTObjectArenaHeapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearEachImpl_BSSHA1_BSStaticTriShapeDB(void* self, void* arFunctor, bool abFreeMemory)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    BSTBTreePolicy_ClearNode_BSSHA1_BSStaticTriShapeDB(self, base + 0x8, arFunctor, abFreeMemory);
    if (abFreeMemory) {
        for (uint8_t* pavail = *reinterpret_cast<uint8_t**>(base + 0x10); pavail != nullptr; ) {
            uint8_t* pcurr = pavail;
            pavail = *reinterpret_cast<uint8_t**>(pavail + 0x320);
            BSTObjectArenaHeapAlloc_Deallocate(self, pcurr);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x0) = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearEachImpl_BSSHA1_BSStaticTriShapeDB

// @f4 0x141c84e30  bscore/bstbtree.h:359
namespace ns_BSTBTreePolicy_ClearEachImpl_lambda_c0639b6d {
extern void BSTBTreePolicy_ClearNode_lambda_c0639b6d(void* self, void* a2, void* arg, bool flag);
extern void BSTObjectArenaHeapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearEachImpl_lambda_c0639b6d(void* self, void* arFunctor, bool abFreeMemory)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    BSTBTreePolicy_ClearNode_lambda_c0639b6d(self, base + 0x8, arFunctor, abFreeMemory);
    if (abFreeMemory) {
        for (uint8_t* pavail = *reinterpret_cast<uint8_t**>(base + 0x10); pavail != nullptr; ) {
            uint8_t* pcurr = pavail;
            pavail = *reinterpret_cast<uint8_t**>(pavail + 0x320);
            BSTObjectArenaHeapAlloc_Deallocate(self, pcurr);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x0) = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearEachImpl_lambda_c0639b6d

// @f4 0x141c84e90  bscore/bstbtree.h:1145
namespace ns_BSTBTreePolicy_ClearNode_BSSHA1_BSStaticTriShapeDB {
struct BSTBTreePolicy_Node
{
    uint64_t pChange;
    uint64_t RefCount;
    uint64_t pNative;
    uint64_t pRenderer;
    uint64_t pParent;
    uint64_t PNode_pVoidPrev;
    uint64_t PNode_pVoidNext;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    BSTBTreePolicy_Node* pNodes[21];
    uint32_t uiUsedEntries;
};

struct BSTBTreePolicy
{
    uint32_t uiActiveEntry;
    uint32_t uiAllocatedSize;
    uint64_t pRoot;
    BSTBTreePolicy_Node* pAvailNodes;
};

void BSTObjectArenaHeapAlloc_Deallocate(BSTBTreePolicy* pool, BSTBTreePolicy_Node* node);

void BSTBTreePolicy_ClearNode_BSSHA1_BSStaticTriShapeDB(BSTBTreePolicy* pool, BSTBTreePolicy_Node** appNode, void* arFunctor, bool abFreeMemory)
{
    BSTBTreePolicy_Node* pnode = *appNode;
    if (pnode)
    {
        uint32_t uientry = pnode->uiUsedEntries;
        if (uientry)
        {
            BSTBTreePolicy_Node** ppcurr = pnode->pNodes;
            do
            {
                BSTBTreePolicy_ClearNode_BSSHA1_BSStaticTriShapeDB(pool, ppcurr, arFunctor, abFreeMemory);
                ++ppcurr;
                --uientry;
            } while (uientry);
            BSTBTreePolicy_ClearNode_BSSHA1_BSStaticTriShapeDB(pool, ppcurr, arFunctor, abFreeMemory);
        }
        if (abFreeMemory)
        {
            BSTObjectArenaHeapAlloc_Deallocate(pool, pnode);
            pool->uiAllocatedSize -= 0x14;
        }
        else
        {
            pnode->pNodes[0] = pool->pAvailNodes;
            pnode->uiUsedEntries = 0;
            pool->pAvailNodes = pnode;
        }
    }
    *appNode = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearNode_BSSHA1_BSStaticTriShapeDB

// @f4 0x141c84f80  bscore/bstbtree.h:1145
namespace ns_BSTBTreePolicy_ClearNode_lambda_c0639b6d {
extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

class BSTObjectArenaHeapAlloc {
public:
    void Deallocate(void* p) const;
    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
};

struct DataListNode {
    DataListNode* pNext;
};

struct BTEntry {
    uint8_t key[0x18];
    DataListNode* pHead;
    uint8_t pad[0x8];
};

struct BSTBTreePolicy_Node {
    BTEntry Entries[20];
    BSTBTreePolicy_Node* pNodes[21];
    unsigned int uiUsedEntries;
};

struct ClearFunctor {
    uint8_t dummy;
};

struct BSTBTreePolicy : public BSTObjectArenaHeapAlloc {
    BSTBTreePolicy_Node* pRoot;
    BSTBTreePolicy_Node* pAvailNodes;
};

static inline void FreeList(DataListNode* pHead);
class MemoryManagerAccess : public MemoryManager {
public:
    static void Init() { UpdateInitState((char*)&MemoryManager_Instance_cbuffer, (unsigned int*)&MemoryManager_Instance_uiinitFence); }
};
static inline void FreeList(DataListNode* pHead)
{
    while (pHead) {
        DataListNode* pNext = pHead->pNext;
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManagerAccess::Init();
        }
        MemoryManager_Instance_cbuffer.Deallocate(pHead, false);
        pHead = pNext;
    }
}

// src: PC_PDB_2019 0x141c84f80
void BSTBTreePolicy_ClearNode_lambda_c0639b6d(BSTBTreePolicy* self, BSTBTreePolicy_Node** appNode, ClearFunctor& arFunctor, bool abFreeMemory)
{
    BSTBTreePolicy_Node* pnode = *appNode;
    if (pnode) {
        unsigned int uientry = pnode->uiUsedEntries;
        if (uientry) {
            BSTBTreePolicy_Node** ppcurr = pnode->pNodes;
            BTEntry* pEntry = pnode->Entries;
            do {
                BSTBTreePolicy_ClearNode_lambda_c0639b6d(self, ppcurr, arFunctor, abFreeMemory);
                FreeList(pEntry->pHead);
                ++pEntry;
                ++ppcurr;
                --uientry;
            } while (uientry);
            BSTBTreePolicy_ClearNode_lambda_c0639b6d(self, ppcurr, arFunctor, abFreeMemory);
        }
        if (abFreeMemory) {
            self->Deallocate(pnode);
            self->uiAllocatedSize -= 20;
            *appNode = 0;
        } else {
            pnode->pNodes[0] = self->pAvailNodes;
            pnode->uiUsedEntries = 0;
            self->pAvailNodes = pnode;
            *appNode = 0;
        }
        return;
    }
    *appNode = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearNode_lambda_c0639b6d

// @f4 0x141c850f0  bssystem/BSTBTreeFile.h:1129
namespace ns_BSBTreeFile_BPTree_CursorClearEach_BSStaticTriShapeDB {

namespace BSBTreeFile
{
class MemoryPager
{
public:
    void DeallocatePage(void* apPage);
};

template <class Key, unsigned int PageSize>
struct PageBasics
{
    struct InteriorNode
    {
        Key KeyA[204];
        unsigned __int64 uiPageIndexA[205];
        unsigned int uiPad;
        unsigned int uiCount;
    };
};

template <class Value, class Key, unsigned int PageSize>
struct PGFSEDL : public PageBasics<Key, PageSize>
{
    struct LeafNode
    {
        Value EntryA[102];
        unsigned char aPad[12];
        unsigned int uiCount;
    };

    template <class F>
    static void ClearEach(LeafNode* apLeaf, F& arFunctor);
};
}

namespace BSResource
{
    struct ID
    {
        uint32_t uiFile;
        uint32_t uiExt;
        uint32_t uiDir;
    };
    // src: reasoned from the intrusive stream ref count
    class Stream
    {
    public:
        virtual ~Stream();
        void DecRef()
        {
            long flags = uiFlags;
            long previous;
            long reduced;
            do
            {
                previous = flags;
                reduced = previous - 0x1000;
                flags = _InterlockedCompareExchange(&uiFlags, reduced, previous);
            } while (flags != previous);
            if (!(reduced & 0xFFFFF000))
                delete this;
        }
    private:
        uint32_t uiTotalSize;
        long uiFlags;
    };
}
namespace BSStaticTriShapeDB
{
    namespace Index
    {
        // src: PDB 1.10.155
        struct Entry
        {
            BSResource::ID NameID;
            uint32_t BaseOffset;
            BSResource::Stream* pStream;
            uint64_t VertexDesc;
            uint32_t VertexCount;
            uint32_t IndexCount;
        };
        // src: PDB 1.10.155
        class Pager : public BSBTreeFile::MemoryPager
        {
        };
    }
}
namespace BSBTreeFile
{
template <class PagerType, class Leaf, unsigned int Fanout>
class BPTree : public Leaf
{
public:
    struct PagePtr
    {
        union
        {
            typename Leaf::InteriorNode* pIN;
            typename Leaf::LeafNode* pLN;
            void* pV;
        };
    };

    struct Cursor
    {
        struct PageEntry
        {
            PagePtr pPage;
            unsigned __int64 uiPageIndex;
        };

        PageEntry PageA[Fanout];
        unsigned int uiPosA[Fanout];
        unsigned int uiDepth;
    };

    struct NOOPFunctor
    {
    };


    template <class F>
    void CursorClearEach(Cursor& arCursor, F& arFunctor);

    PagerType* pFPol;
    PagePtr pRoot;
    unsigned __int64 uiRootPageIndex;
    unsigned int uiActive;
    unsigned int uiDepth;
};

}

typedef BSBTreeFile::PGFSEDL<BSStaticTriShapeDB::Index::Entry, BSResource::ID, 4096> ShapeLeaf;
typedef BSBTreeFile::BPTree<BSStaticTriShapeDB::Index::Pager, ShapeLeaf, 3> ShapeTree;

inline ShapeLeaf::InteriorNode* AsInterior(ShapeLeaf::InteriorNode* apNode)
{
    return (apNode->uiCount & 0x80000000) != 0 ? 0 : apNode;
}

// src: PC_PDB_2019 0x141c850f0
template <>
template <>
void ShapeTree::CursorClearEach<ShapeTree::NOOPFunctor>(Cursor& arCursor, NOOPFunctor& arFunctor)
{
    if (uiDepth > 1)
    {
        unsigned int uiLevel = 0;
        if (arCursor.PageA[0].pPage.pIN != pRoot.pIN)
        {
            arCursor.PageA[0].pPage.pIN = pRoot.pIN;
            arCursor.PageA[0].uiPageIndex = uiRootPageIndex;
        }

        do
        {
            ShapeLeaf::InteriorNode* pPage = arCursor.PageA[uiLevel].pPage.pIN;
            ShapeLeaf::InteriorNode* pNode = AsInterior(pPage);
            if (!pNode)
            {
                arCursor.uiPosA[uiLevel] = 0;
                ++uiLevel;
                continue;
            }

            arCursor.uiPosA[uiLevel] = 0;
            ++uiLevel;
            if (arCursor.PageA[uiLevel].uiPageIndex != pNode->uiPageIndexA[0])
            {
                arCursor.PageA[uiLevel].pPage.pIN = (ShapeLeaf::InteriorNode*)pNode->uiPageIndexA[0];
                arCursor.PageA[uiLevel].uiPageIndex = pNode->uiPageIndexA[0];
            }
        } while (uiLevel < uiDepth);
        --uiLevel;

        bool bFinished = false;
        while (!bFinished)
        {
            ShapeLeaf::LeafNode* apLeaf = arCursor.PageA[uiLevel].pPage.pLN;
            const unsigned int uiCount = apLeaf->uiCount & 0x7fffffff;
            for (unsigned int i = 0; i < uiCount; ++i)
            {
                BSResource::Stream* pStream = apLeaf->EntryA[i].pStream;
                if (pStream)
                    pStream->DecRef();
            }
            apLeaf->uiCount = 0x80000000;
            pFPol->DeallocatePage(arCursor.PageA[uiLevel].pPage.pV);
            arCursor.PageA[uiLevel].uiPageIndex = 0;
            arCursor.PageA[uiLevel].pPage.pIN = 0;

            bool bDescended = false;
            --uiLevel;
            do
            {
                unsigned int uipos = arCursor.uiPosA[uiLevel] + 1;
                ShapeLeaf::InteriorNode* pPage = arCursor.PageA[uiLevel].pPage.pIN;
                if (uipos <= pPage->uiCount)
                {
                    ShapeLeaf::InteriorNode* pNode = AsInterior(pPage);
                    unsigned int uiDepthAt = uiLevel;
                    do
                    {
                        arCursor.uiPosA[uiDepthAt] = uipos;
                        ++uiDepthAt;
                        arCursor.PageA[uiDepthAt].pPage.pIN = (ShapeLeaf::InteriorNode*)pNode->uiPageIndexA[uipos];
                        arCursor.PageA[uiDepthAt].uiPageIndex = pNode->uiPageIndexA[uipos];
                        pNode = AsInterior(arCursor.PageA[uiDepthAt].pPage.pIN);
                        uipos = 0;
                    } while (pNode);
                    uiLevel = uiDepthAt;
                    bDescended = true;
                }
                else
                {
                    if (uiLevel == 0)
                    {
                        bFinished = true;
                        break;
                    }
                    Cursor::PageEntry& rParent = arCursor.PageA[uiLevel];
                    pPage->uiCount = 0;
                    pFPol->DeallocatePage(rParent.pPage.pV);
                    rParent.uiPageIndex = 0;
                    rParent.pPage.pIN = 0;
                    --uiLevel;
                }
            } while (!bDescended);
        }

        unsigned int uiIndex = 1;
        do
        {
            arCursor.PageA[uiIndex].uiPageIndex = 0;
            arCursor.uiPosA[uiIndex] = 0;
        } while (++uiIndex < uiDepth);
    }
    else
    {
        ClearEach(pRoot.pLN, arFunctor);
    }
    pRoot.pIN->uiCount = 0x80000000;
    arCursor.uiDepth = 1;
    uiDepth = 1;
    uiActive = 0;
}
}   // namespace ns_BSBTreeFile_BPTree_CursorClearEach_BSStaticTriShapeDB

// @f4 0x141c85330  bsresource/BSResourceEntryDB.h:1641
namespace ns_BSResource_EntryDB_DemandUserCreate_lambda_3a6af36d {
extern "C" int32_t BSResource_EntryDBBaseUtil_DemandUserCreateAction(void* self);
extern "C" void BSStaticTriShapeDB_DBTraits_Create(void* self, void* param_rdx, void* param_r8, void* param_r9);
extern "C" void BSResource_EntryDBBaseUtil_PostDemandEntryAction(void* self);

struct Target {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct Source {
    uint64_t rdr;
    uint64_t args;
};

extern "C" bool BSResource_EntryDB_DemandUserCreate_lambda_3a6af36d(void* self, Target** arHandle, Source* arCreate)
{
    Target* target = *arHandle;
    if (target != nullptr && BSResource_EntryDBBaseUtil_DemandUserCreateAction(target) == BSResource::EntryDBBaseUtil_RequestAction::RA_LOAD) {
        uint64_t data;
        BSStaticTriShapeDB_DBTraits_Create((uint8_t*)(*(uint64_t*)arCreate) + 0x50, nullptr, *(void**)((uint8_t*)arCreate + 8), &data);
        (*arHandle)->unk20 = data;
        BSResource_EntryDBBaseUtil_PostDemandEntryAction(*arHandle);
        return true;
    }
    return false;
}
}   // namespace ns_BSResource_EntryDB_DemandUserCreate_lambda_3a6af36d

// @f4 0x141c853a0  bsresource/BSResourceEntryDB.h:1641
namespace ns_BSResource_EntryDB_DemandUserCreate_lambda_7d859c20 {
namespace BSStaticTriShapeDB
{
    struct DBTraits;
    struct CpuBuffer
    {
        void* pVertexData;
        void* pIndexData;
    };

    CpuBuffer* CreateCpuBuffer(uint64_t descriptor, unsigned vertexBytes, unsigned indexBytes);
}

// Capture and buffer field names are inferred from their use.
struct lambda_7d859c205962a797b160cc5ad868fb3f
{
    uint64_t aVertexDesc;
    unsigned aVertexCount;
    unsigned aIndexCount;
};

namespace BSResource
{
    struct FileID { uint32_t file, ext; };
    struct ID : FileID { uint32_t dir; };
    class Stream;

    struct EntryBase
    {
        ID id;
        long control;
        Stream* stream;
    };

    template <class Resource, class Args>
    class Entry : public EntryBase
    {
    public:
        Entry* pNext;  // Queue link used by EntryQueue::Push.
        Resource Data;
    };

    struct EntryDBBaseUtil
    {
        enum RequestAction { kCreate = 1 };
        static RequestAction DemandUserCreateAction(EntryBase*);
        static void PostDemandEntryAction(EntryBase*);
    };

    template <class Traits, class DB> struct EntryDBTraits { struct CArgs; };
    template <class T, class DB> class RHandleType
    {
    public:
        T* pEntry;
    };

    template <class Traits> class EntryDB;
    typedef BSStaticTriShapeDB::DBTraits Traits;
    typedef EntryDB<Traits> DB;
    typedef Entry<BSStaticTriShapeDB::CpuBuffer*, EntryDBTraits<Traits, DB>::CArgs> BufferEntry;
    typedef RHandleType<BufferEntry, DB> Handle;

    template <> class EntryDB<Traits>
    {
    public:
        template <class Create> bool DemandUserCreate(const Handle& arHandle, const Create& arCreate);
    };

    // src: PC_PDB_2019 0x141c853a0
    template <>
    bool EntryDB<Traits>::DemandUserCreate(const Handle& arHandle,
        const lambda_7d859c205962a797b160cc5ad868fb3f& arCreate)
    {
        if (arHandle.pEntry && EntryDBBaseUtil::DemandUserCreateAction(arHandle.pEntry) == ::BSResource::EntryDBBaseUtil_RequestAction::RA_LOAD)
        {
            unsigned vertexBytes = unsigned((arCreate.aVertexDesc << 2) & 0x3C) * arCreate.aVertexCount;
            unsigned indexBytes = arCreate.aIndexCount * sizeof(uint16_t);
            BSStaticTriShapeDB::CpuBuffer* buffer =
                BSStaticTriShapeDB::CreateCpuBuffer(arCreate.aVertexDesc, vertexBytes, indexBytes);
            memset(buffer->pVertexData, 0, vertexBytes);
            memset(buffer->pIndexData, 0, indexBytes);
            arHandle.pEntry->Data = buffer;
            EntryDBBaseUtil::PostDemandEntryAction(arHandle.pEntry);
            return true;
        }
        return false;
    }
}
}   // namespace ns_BSResource_EntryDB_DemandUserCreate_lambda_7d859c20

// @f4 0x141c85450  bsresource/BSResourceEntryDB.h:1641
namespace ns_BSResource_EntryDB_DemandUserCreate_lambda_d71cde2b {
extern "C" int32_t BSResource_EntryDBBaseUtil_DemandUserCreateAction(void* self);
extern "C" void BSStaticTriShapeDB_DBTraits_Create(void* self, void* param_rdx, void* param_r8, void* param_r9);
extern "C" void BSResource_EntryDBBaseUtil_PostDemandEntryAction(void* self);

struct Target {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct Source {
    uint64_t rdr;
    uint64_t args;
};

extern "C" bool BSResource_EntryDB_DemandUserCreate_lambda_d71cde2b(void* self, Target** arHandle, Source* arCreate)
{
    Target* target = *arHandle;
    if (target != nullptr && BSResource_EntryDBBaseUtil_DemandUserCreateAction(target) == BSResource::EntryDBBaseUtil_RequestAction::RA_LOAD) {
        uint64_t data;
        BSStaticTriShapeDB_DBTraits_Create((uint8_t*)(*(uint64_t*)arCreate) + 0x50, nullptr, *(void**)((uint8_t*)arCreate + 8), &data);
        (*arHandle)->unk20 = data;
        BSResource_EntryDBBaseUtil_PostDemandEntryAction(*arHandle);
        return true;
    }
    return false;
}
}   // namespace ns_BSResource_EntryDB_DemandUserCreate_lambda_d71cde2b

// @f4 0x141c854c0  bscore/bstarrayalg.h:197
namespace ns_Find_BSStaticTriShapeDB_PSGRegisteredEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSStaticTriShapeDB(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex,
    const ArrayEqualFunctor<BSTEventSink<BSStaticTriShapeDB::PSGRegisteredEvent>*,BSTEventSink<BSStaticTriShapeDB::PSGRegisteredEvent>*>& arFunctor) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSStaticTriShapeDB_PSGRegisteredEvent_ArrayEqualFunctor

// @f4 0x141c85510  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSStaticTriShapeDB_PSGRegisteredEvent {
struct BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEvent;  // BSTEventSink<BSStaticTriShapeDB::PSGRegisteredEvent>

// BSTArray<BSTEventSink<BSStaticTriShapeDB::PSGRegisteredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find(BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEventPtrArray& arArray, BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSStaticTriShapeDB_PSGRegisteredEvent

// @f4 0x141c85560  bscore/bstbtree.h:531
namespace ns_BSTBTreePolicy_InsertEntry_BSSHA1_Value_BSStaticTriShapeDB_BSStaticTriShapeDB {
struct Value {
  unsigned char MD[20];
  Value() {}
  Value(const Value &rhs) {
    memcpy_s(MD, sizeof(MD), rhs.MD, sizeof(MD));
  }
  Value &operator=(const Value &rhs) {
    memcpy_s(MD, sizeof(MD), rhs.MD, sizeof(MD));
    return *this;
  }
  bool operator==(const Value &rhs) const {
    return memcmp(MD, rhs.MD, sizeof(MD)) == 0;
  }
};
struct DataList {
  unsigned __int64 pList;
  unsigned Count;
  DataList() : pList(0), Count(0) {}
  DataList &operator=(const DataList &r) {
    pList = r.pList;
    Count = r.Count;
    return *this;
  }
  DataList(const DataList &r) : pList(r.pList), Count(r.Count) {}
};
struct BSStaticTriShapeDB_Builder_BTEntry {
  Value Key;
  DataList value;
  BSStaticTriShapeDB_Builder_BTEntry() {}
  BSStaticTriShapeDB_Builder_BTEntry(const BSStaticTriShapeDB_Builder_BTEntry &rhs) : Key(rhs.Key), value(rhs.value) {}
};
struct BSTBTreePolicy_Node {
  BSStaticTriShapeDB_Builder_BTEntry Entries[20];
  BSTBTreePolicy_Node *pNodes[21];
  unsigned uiUsedEntries;
};
struct ResourceTree;
struct BSTBTreePolicy_EntryAccum {
  BSStaticTriShapeDB_Builder_BTEntry Entry;
  BSTBTreePolicy_Node *pNode;
  BSTBTreePolicy_EntryAccum() : pNode(0) { memset(Entry.Key.MD, 0, sizeof(Entry.Key.MD)); }
};
struct BSTBTreePolicy_PreviousValueInvokedDetect {
  BSStaticTriShapeDB_Builder_BTEntry *rHandler;
  unsigned uiUniqueKey;
};
extern void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSSHA1(BSTBTreePolicy_EntryAccum *, BSTBTreePolicy_Node *, unsigned);
extern void BSTBTreePolicy_MoveToNode_BSSHA1(BSTBTreePolicy_Node *, unsigned, BSTBTreePolicy_Node *, unsigned,
                          unsigned);
extern BSTBTreePolicy_Node *BSTBTreePolicy_NewNode_BSSHA1(ResourceTree *);
extern void BSTBTreePolicy_Node_SetFromAccum_BSSHA1(BSTBTreePolicy_Node *, unsigned, const BSTBTreePolicy_EntryAccum *);
extern void BSTBTreePolicy_ShiftRight_BSSHA1(BSTBTreePolicy_Node *, unsigned, unsigned);
// src: the key length, paired records, child array, and median split.
bool BSTBTreePolicy_InsertEntry_BSSHA1_Value_BSStaticTriShapeDB_BSStaticTriShapeDB(ResourceTree *tree, BSTBTreePolicy_Node *apNode, unsigned &aruiHeightModified,
                   BSTBTreePolicy_EntryAccum &arAccum, const Value &arKey,
                   const DataList &arValue, BSTBTreePolicy_PreviousValueInvokedDetect &arPreviousValue, bool abRequireUnique) {
  unsigned index = 0;
  unsigned count = apNode->uiUsedEntries;
  unsigned uileft = 0, last = count;
  if (count) {
    do {
      unsigned mid = (uileft + last) / 2;
      if (memcmp(arKey.MD, apNode->Entries[mid].Key.MD, 20) <= 0)
        last = mid;
      else
        uileft = mid + 1;
    } while (uileft < last);
    if (last < count && apNode->Entries[last].Key == arKey) {
      arPreviousValue.uiUniqueKey = 0;
      if (!abRequireUnique) {
        apNode->Entries[last].value = arValue;
        return true;
      }
      return false;
    }
  }
  BSTBTreePolicy_EntryAccum accum;
  if (apNode->pNodes[last]) {
    bool success = BSTBTreePolicy_InsertEntry_BSSHA1_Value_BSStaticTriShapeDB_BSStaticTriShapeDB(tree, apNode->pNodes[last], aruiHeightModified, accum, arKey,
                                 arValue, arPreviousValue, abRequireUnique);
    if (!aruiHeightModified)
      return success;
  } else {
    accum.Entry.Key = arKey;
    accum.Entry.value = arValue;
    aruiHeightModified = 1;
  }
  if (count < 20) {
    BSTBTreePolicy_ShiftRight_BSSHA1(apNode, last, count);
    new (apNode->Entries + last) BSStaticTriShapeDB_Builder_BTEntry(accum.Entry);
    apNode->pNodes[last + 1] = accum.pNode;
    apNode->uiUsedEntries = count + 1;
    aruiHeightModified = 0;
  } else {
    BSTBTreePolicy_Node *pnewNode = BSTBTreePolicy_NewNode_BSSHA1(tree);
    if (last < 10) {
      BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSSHA1(&arAccum, apNode, 9);
      unsigned move = 9 - last;
      if (move) {
        size_t bytes = move * sizeof(BSStaticTriShapeDB_Builder_BTEntry);
        memmove_s(apNode->Entries + last + 1, bytes, apNode->Entries + last, bytes);
        bytes = move * sizeof(BSTBTreePolicy_Node *);
        memmove_s(apNode->pNodes + 2 + last, bytes, apNode->pNodes + 1 + last,
                  bytes);
      }
      BSTBTreePolicy_Node_SetFromAccum_BSSHA1(apNode, last, &accum);
      BSTBTreePolicy_MoveToNode_BSSHA1(pnewNode, 0, apNode, 10, 10);
    } else {
      unsigned distance = last - 10;
      if (distance) {
        BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSSHA1(&arAccum, apNode, 10);
        BSTBTreePolicy_MoveToNode_BSSHA1(pnewNode, 0, apNode, 11, distance - 1);
        BSTBTreePolicy_Node_SetFromAccum_BSSHA1(pnewNode, distance - 1, &accum);
        index = distance;
      } else
        arAccum = accum;
      if (index < 10)
        BSTBTreePolicy_MoveToNode_BSSHA1(pnewNode, index, apNode, 10 + index, 10 - index);
    }
    apNode->uiUsedEntries = 10;
    pnewNode->uiUsedEntries = 10;
    pnewNode->pNodes[0] = arAccum.pNode;
    arAccum.pNode = pnewNode;
  }
  return true;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_BSSHA1_Value_BSStaticTriShapeDB_BSStaticTriShapeDB

// @f4 0x141c85940  bscore/bstbtree.h:461
namespace ns_BSTBTreePolicy_InsertEntry_BSSHA1_Value_BSStaticTriShapeDB_BSStaticTriShapeDB_2 {
class BSSHA1 {
public:
    class Value {
        unsigned char MD[20];
    public:
        Value() { memset(MD, 0, sizeof(MD)); }
        Value(const Value& rhs) {
            memcpy_s(MD, sizeof(MD), rhs.MD, sizeof(MD));
        }
    };
};
namespace BSStaticTriShapeDB {
class Builder {
public:
    struct DataListElem;
    struct DataList {
        DataListElem* head;
        unsigned count;
        DataList() : head(0), count(0) {}
        DataList(const DataList& rhs) : head(rhs.head), count(rhs.count) {}
    };
    struct BTEntry { BSSHA1::Value key; DataList value; };
};
}
typedef BSSHA1::Value Digest;
typedef BSStaticTriShapeDB::Builder::DataList DataList;
typedef BSStaticTriShapeDB::Builder::BTEntry BTEntry;
extern bool BSTBTreePolicy_InsertEntry_BSSHA1_Value_BSStaticTriShapeDB_BSStaticTriShapeDB(void *self, void *apNode, unsigned &aruiHeightModified,
    void *arAccum, Digest const &arKey, DataList const &arValue,
    void *arPreviousValue, bool abRequireUnique);
extern void *BSTObjectArenaHeapAlloc_Allocate(BSTObjectArenaHeapAlloc const *self, unsigned auiSize);

template <class Key, class Value, class Entry, class Allocator, unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<Digest, DataList, BTEntry,
                       BSTObjectArenaHeapAlloc, 1024, false> ShapeTree;
template <>
class BSTBTreePolicy<Digest, DataList, BTEntry,
                     BSTObjectArenaHeapAlloc, 1024, false> : public BSTObjectArenaHeapAlloc {
    typedef BTEntry Entry;
    struct Node;
    struct EntryAccum { Entry entry; Node *right; EntryAccum() : right(0) {} };
    struct Node {
        Entry keys[20];
        Node *children[21];
        unsigned size;
        void SetFromAccum(unsigned auiIndex, const EntryAccum& arAccum) {
            new (keys + auiIndex) Entry(arAccum.entry);
            children[auiIndex + 1] = arAccum.right;
        }
    };
    struct NoOpFunctor {};
    template <class Visitor> struct PreviousValueInvokedDetect {
        Visitor &visitor;
        unsigned countAdded;
        PreviousValueInvokedDetect(Visitor& previous) : visitor(previous), countAdded(1) {}
    };
    unsigned uiActiveEntry, uiAllocatedSize;
    Node *pRoot, *pAvailNodes;
    Node* NewNode() {
        Node *root = pAvailNodes;
        if (root) {
            pAvailNodes = root->children[0];
        } else {
            root = static_cast<Node*>(BSTObjectArenaHeapAlloc_Allocate(this, 1024));
            uiAllocatedSize += 20;
        }
        root->children[0] = 0;
        root->size = 0;
        return root;
    }
    template <class Visitor>
    bool InsertEntry(Node *&arpNode, const Digest &arKey, const DataList &arValue,
                     Visitor &arPreviousValue, bool abRequireUnique);
};

template <>
// src: PC_PDB_2019 0x141c85940
bool ShapeTree::InsertEntry(Node *&arpNode, const Digest &arKey, const DataList &arValue,
                          NoOpFunctor &arPreviousValue, bool abRequireUnique)
{
    Node *pnode = arpNode;
    EntryAccum accum;
    unsigned uiheightModified = 0;
    PreviousValueInvokedDetect<NoOpFunctor> pvhid(arPreviousValue);
    bool bresult = BSTBTreePolicy_InsertEntry_BSSHA1_Value_BSStaticTriShapeDB_BSStaticTriShapeDB(this, pnode, uiheightModified, &accum,
                                  arKey, arValue, &pvhid, abRequireUnique);
    if (uiheightModified) {
        Node* root = NewNode();
        ++root->size;
        root->children[0] = pnode;
        root->SetFromAccum(0, accum);
        arpNode = root;
    }
    uiActiveEntry += pvhid.countAdded;
    return bresult;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_BSSHA1_Value_BSStaticTriShapeDB_BSStaticTriShapeDB_2

// @f4 0x141c85a70  bscore/bstbtree.h:507
namespace ns_BSTBTreePolicy_InsertEntryAtRoot_BSSHA1 {
extern "C" void* BSTObjectArenaHeapAlloc_Allocate(void* self, uint32_t size);
extern "C" void BSTBTreePolicy_InsertEntry_BSSHA1_Value_BSStaticTriShapeDB_BSStaticTriShapeDB_2(void* self, void* a, void* b, void* c, void* d, uint8_t e);

struct BSTBTreePolicy {
    uint32_t uiActiveEntry;
    uint32_t uiAllocatedSize;
    void* pRoot;
    void* pAvailNodes;
};

struct Node {
    uint8_t unk00[0x320];
    Node* unk320;
    uint8_t unk328[0xa0];
    uint32_t uiUsedEntries;
};

extern "C" void BSTBTreePolicy_InsertEntryAtRoot_BSSHA1(BSTBTreePolicy* self, void* arKey, void* arValue, void* arPreviousValue, uint8_t abRequireUnique)
{
    if (self->pRoot == nullptr) {
        Node* node = static_cast<Node*>(self->pAvailNodes);
        if (node != nullptr) {
            self->pAvailNodes = node->unk320;
        } else {
            node = static_cast<Node*>(BSTObjectArenaHeapAlloc_Allocate(self, 0x400));
            self->uiAllocatedSize += 0x14;
        }
        node->uiUsedEntries = 0;
        self->pRoot = node;
        node->unk320 = nullptr;
    }
    BSTBTreePolicy_InsertEntry_BSSHA1_Value_BSStaticTriShapeDB_BSStaticTriShapeDB_2(self, &self->pRoot, arKey, arValue, arPreviousValue, abRequireUnique);
}
}   // namespace ns_BSTBTreePolicy_InsertEntryAtRoot_BSSHA1

// @f4 0x141c85b20  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSStaticTriShapeDB_PSGRegisteredEvent_ArrayEqualFunctor {
struct BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEvent;  // BSTEventSink<BSStaticTriShapeDB::PSGRegisteredEvent>

// BSTArray<BSTEventSink<BSStaticTriShapeDB::PSGRegisteredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSStaticTriShapeDB::PSGRegisteredEvent>*, BSTEventSink<BSStaticTriShapeDB::PSGRegisteredEvent>*>: tells whether two items are the same.
struct BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEventEqualFunctor {
    bool operator()(const BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEvent* a, const BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEventPtrArray& arArray, BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEvent*& arValue, BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSStaticTriShapeDB_PSGRegisteredEvent_ArrayEqualFunctor

// @f4 0x141c85b80  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSStaticTriShapeDB_PSGRegisteredEvent {
struct BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEvent;  // BSTEventSink<BSStaticTriShapeDB::PSGRegisteredEvent>

// BSTArray<BSTEventSink<BSStaticTriShapeDB::PSGRegisteredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEventPtrArray& arArray, BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSStaticTriShapeDB_PSGRegisteredEvent

// @f4 0x141c85be0  bsresource/bsresourceentryqueue.h:275
namespace ns_BSResource_EntryBucketQueue_Process_BSStaticTriShapeDB {
// An entry waiting to be released.  src: PDB 1.10.155
struct BSResource_Entry {
    char payload[0x18];
    BSResource_Entry* pNext;
};

// One bucket: a non-reentrant spin lock and a singly linked queue.  src: PDB 1.10.155
struct EntryQueue {
    volatile long Lock;
    unsigned int reserved;
    BSResource_Entry* pHead;
    BSResource_Entry** ppTail;
};

// 512 buckets followed by the rotating step counter.  src: PDB 1.10.155
struct EntryBucketQueue {
    EntryQueue Buckets[512];
    volatile long uiStep;
};

extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);
    // src: PDB 1.10.155 EntryDBBase<...>::ReleaseEntry
    void __fastcall BSResource_EntryDBBase_ReleaseEntry_BSStaticTriShapeDB(void* database, BSResource_Entry* entry, unsigned int step);
}

// Drains one bucket of the release queue, releasing every entry it finds.  src: PDB 1.10.155
extern "C" void __fastcall BSResource_EntryBucketQueue_Process_BSStaticTriShapeDB(EntryBucketQueue* queue, void** aFunctor)
{
    unsigned int step;
    for (;;)
    {
        step = (unsigned int)queue->uiStep;
        long previous = (long)step;
        if (_InterlockedCompareExchange(&queue->uiStep, (long)((step + 1) & 0x1FF), previous) == previous)
            break;
    }

    EntryQueue* bucket = &queue->Buckets[step];
    BSResource_Entry* entry = nullptr;
    BSResource_Entry** head = &bucket->pHead;

    unsigned int spin;
    for (;;)
    {
        spin = 0;
        while (_InterlockedCompareExchange(&bucket->Lock, 1L, 0L) != 0L)
        {
            if (spin < 10000)
            {
                ++spin;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        _mm_mfence();

        BSResource_Entry* current = *head;
        unsigned char tookEntry = (unsigned char)(uintptr_t)current;
        if (current != nullptr)
        {
            entry = current;
            *head = current->pNext;
            current->pNext = nullptr;
            tookEntry = 1;
            if (*head == nullptr)
                bucket->ppTail = head;
        }
        _mm_mfence();
        _InterlockedExchange(&bucket->Lock, 0L);

        if (tookEntry == 0)
            break;

        BSResource_EntryDBBase_ReleaseEntry_BSStaticTriShapeDB(*aFunctor, entry, step);
    }
}
}   // namespace ns_BSResource_EntryBucketQueue_Process_BSStaticTriShapeDB

// @f4 0x141c85ce0  bsmain/BSQueuedResourceCollection.h:192
namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_02472ac0 {
extern "C" void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern "C" void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* db, void* handle);

struct ResourceEntry {
    uint8_t pad00[0x0c];
    volatile uint32_t stateFlags;
};

struct QueuedNode {
    ResourceEntry* entry;
    uint64_t pad08;
    uint32_t nextIndex;
    uint32_t pad14;
};

struct QueuedResourceList {
    uint8_t pad00[0x78];
    uint32_t pendingCount;
    uint8_t pad7c[0x0c];
    uint32_t capacityAndFlags;
    uint32_t pad8c;
    union {
        QueuedNode* heapData;
        uint8_t localStorage[0x38];
    };
    uint32_t headIndex;

    __forceinline QueuedNode* Data() {
        return (capacityAndFlags & 0x80000000u) ? reinterpret_cast<QueuedNode*>(localStorage) : heapData;
    }

    uint32_t DrainPending();
};

// Drains queued resource nodes and requests loading for entries in states 1 or 2.
// src: PC_PDB_2019 0x141c85ce0
uint32_t QueuedResourceList::DrainPending() {
    uint32_t* pCur = &headIndex;
    uint32_t idx = *pCur;
    while (idx != 0xffffffffu) {
        ResourceEntry* entry = Data()[idx].entry;
        if (entry != nullptr) {
            uint32_t state = entry->stateFlags & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, &Data()[idx]);
            }
        }
        *pCur = Data()[idx].nextIndex;
        --pendingCount;
        idx = *pCur;
    }
    return pendingCount;
}
}   // namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_02472ac0

// @f4 0x141c85dc0  bsmain/BSQueuedResourceCollection.h:192
namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_4336fd2a {
struct lambda_4336fd2a { int aeNewPriority; };   // the members used here

// addr: 0x141c9e280
// src: reasoned name

extern "C" {
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void*, void*, uint32_t);
}
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

struct Element {
    void* item;
    uint64_t unk;
    uint32_t next;
};

struct Item {
    char pad[0xc];
    uint32_t state;
};

uint32_t BSQueuedResourceCollection_ProcessBusyHandles_lambda_4336fd2a(Group* self, lambda_4336fd2a* aFunctor)
{
    uint32_t* link = &self->index;
    uint32_t curr = *link;
    while (curr != 0xffffffffu) {
        std::atomic_thread_fence(std::memory_order_acquire);
        Element* d1 = (self->flags & 0x80000000u) ? (Element*)&self->array : (Element*)self->array;
        void* item = d1[curr].item;
        bool keep = false;
        if (item) {
            uint32_t state = ((Item*)item)->state & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                std::atomic_thread_fence(std::memory_order_acquire);
                Element* d2 = (self->flags & 0x80000000u) ? (Element*)&self->array : (Element*)self->array;
                void* item2 = d2[curr].item;
                if (item2) {
                    BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, item2, aFunctor->aeNewPriority);
                }
                std::atomic_thread_fence(std::memory_order_acquire);
                Element* d3 = (self->flags & 0x80000000u) ? (Element*)&self->array : (Element*)self->array;
                link = &d3[curr].next;
                keep = true;
            }
        }
        if (!keep) {
            std::atomic_thread_fence(std::memory_order_acquire);
            Element* d4 = (self->flags & 0x80000000u) ? (Element*)&self->array : (Element*)self->array;
            *link = d4[curr].next;
            --self->count;
        }
        curr = *link;
    }
    return self->count;
}
}   // namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_4336fd2a

// @f4 0x141c85fc0  bscore/bstbtree.h:966
namespace ns_BSTBTreePolicy_Search_BSSHA1 {
// BSTBTreePolicy<BSSHA1::Value, BSStaticTriShapeDB::Builder::DataList, ...>::Search<ExtractValueFunctor>
// src: PC_PDB_2019 0x141c85fc0
namespace BSSHA1 {
class Value
{
public:
    bool operator==(const Value& rhs) const { return memcmp(MD, rhs.MD, sizeof(MD)) == 0; }
    unsigned char MD[20];
};
}

namespace BSStaticTriShapeDB { namespace Builder {
struct DataList
{
    DataList& operator=(const DataList& rhs) { pHead = rhs.pHead; uiCount = rhs.uiCount; return *this; }
    void* pHead;
    unsigned int uiCount;
};
struct BTEntry
{
    BSSHA1::Value kKey;   // +0x00
    DataList kValue;      // +0x18
};
} }

template <class K, class V, class E, class A, unsigned int N, unsigned int F> struct BSTBTreePolicy
{
    struct Node
    {
        E Entries[20];        // +0x000
        Node* pNodes[21];     // +0x320
        unsigned int uiUsedEntries; // +0x3c8
    };
    struct ExtractValueFunctor
    {
        V& rValueStore;
        void operator()(const E& arEntry) { rValueStore = arEntry.kValue; }
    };
    template <class FN> static bool Search(const Node* apNode, const K& arKey, FN& arFunctor)
    {
        do
        {
            unsigned int uiused = apNode->uiUsedEntries;
            unsigned int uileft = 0;
            unsigned int uiright = uiused;
            while (uileft < uiright)
            {
                unsigned int uiindex = (uileft + uiright) >> 1;
                if (memcmp(&arKey, &apNode->Entries[uiindex].kKey, sizeof(K)) <= 0)
                    uiright = uiindex;
                else
                    uileft = uiindex + 1;
            }
            if (uiright < uiused && apNode->Entries[uiright].kKey == arKey)
            {
                arFunctor(apNode->Entries[uiright]);
                return true;
            }
            apNode = apNode->pNodes[uiright];
        } while (apNode);
        return false;
    }
};

typedef BSTBTreePolicy<BSSHA1::Value, BSStaticTriShapeDB::Builder::DataList, BSStaticTriShapeDB::Builder::BTEntry, BSTObjectArenaHeapAlloc, 1024, 0> Policy;
template bool Policy::Search<Policy::ExtractValueFunctor>(const Policy::Node*, const BSSHA1::Value&, Policy::ExtractValueFunctor&);
}   // namespace ns_BSTBTreePolicy_Search_BSSHA1

// @f4 0x141c860c0  bscore/bstbtree.h:251
namespace ns_BSTBTreePolicy_SetAtImpl_BSSHA1_Value_BSStaticTriShapeDB_BSStaticTriShapeDB {
struct Arg;
void BSTBTreePolicy_InsertEntryAtRoot_BSSHA1(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void BSTBTreePolicy_SetAtImpl_BSSHA1_Value_BSStaticTriShapeDB_BSStaticTriShapeDB(Arg* a, Arg* arKey, Arg* arValue, Arg* arPreviousValue)
{
    BSTBTreePolicy_InsertEntryAtRoot_BSSHA1(a, arKey, arValue, arPreviousValue, false);
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_BSSHA1_Value_BSStaticTriShapeDB_BSStaticTriShapeDB

// @f4 0x141c860e0  bsresource/bsresourceutil.h:156
namespace ns_BSResource_TraverseNameTextList_void_cdecl_char {
namespace BSResource {

// Calls aFunc once per comma-separated name; leading tabs and spaces of each name are skipped.
template <class F>
void TraverseNameTextList(const char* apNameTextList, F& aFunc);

// src: PC_PDB_2019 0x141c860e0
template <>
void TraverseNameTextList<void(const char*)>(const char* apNameTextList, void (&aFunc)(const char*))
{
    enum State {
        STATE_SKIP_SPACE,
        STATE_READ_NAME,
        STATE_DONE
    };

    char name[260];
    char* pName = nullptr;
    int c = 0;
    State eState = STATE_SKIP_SPACE;
    while (eState != STATE_DONE) {
        switch (eState) {
        case STATE_SKIP_SPACE:
            c = *apNameTextList++;
            switch (c) {
            case 0:
                eState = STATE_DONE;
                break;
            case '\t':
            case ' ':
                break;
            default:
                eState = STATE_READ_NAME;
                pName = name;
                break;
            }
            break;
        case STATE_READ_NAME:
            switch (c) {
            case 0:
                *pName = '\0';
                aFunc(name);
                eState = STATE_DONE;
                break;
            case ',':
                *pName = '\0';
                aFunc(name);
                eState = STATE_SKIP_SPACE;
                break;
            default:
                *pName++ = static_cast<char>(c);
                c = *apNameTextList++;
                break;
            }
            break;
        }
    }
}

} // namespace BSResource
}   // namespace ns_BSResource_TraverseNameTextList_void_cdecl_char

// @f4 0x141c861b0  bssystem/BSTBTreeFile.h:784
namespace ns_BSBTreeFile_BPTree_ctor_BSStaticTriShapeDB {
// src: reasoned name
namespace BSStaticTriShapeDB {
struct Index {
struct Pager;
};
}

// A 0x1000-byte block whose last dword holds flags.  src: reasoned name
struct Block {
    char unknown000[0xffc];
    uint32_t flags;
};

bool BSBTreeFile_MemoryPager_AcquireRoot(BSStaticTriShapeDB::Index::Pager* owner, Block** block, void** cursor, uint32_t* isNew);

// The walk position.  src: reasoned name
struct WalkState {
    Block* block;
    void* cursor;
    WalkState() : block(0) {}
};

// Walks an owner's blocks.  src: reasoned name
struct BSBTreeFile_BPTree {
    BSStaticTriShapeDB::Index::Pager* pFPol;
    WalkState state;
    uint32_t uiActive;
    uint32_t uiDepth;

    BSBTreeFile_BPTree(BSStaticTriShapeDB::Index::Pager* owner);
};

BSBTreeFile_BPTree::BSBTreeFile_BPTree(BSStaticTriShapeDB::Index::Pager* owner)
    : pFPol(owner), uiActive(0), uiDepth(0)
{
    state.cursor = 0;
    Block* first = 0;
    uint32_t uifresh = 0;
    bool found = BSBTreeFile_MemoryPager_AcquireRoot(this->pFPol, &first, &state.cursor, &uifresh);
    state.block = first;
    if (uifresh)
        first->flags = 0x80000000;
    uiDepth += found;
}
}   // namespace ns_BSBTreeFile_BPTree_ctor_BSStaticTriShapeDB

// @f4 0x141c86220  bsmain/BSQueuedResourceCollection.h:134
namespace ns_BSQueuedResourceCollection_ctor_BSStaticTriShapeDB {
// BSQueuedResourceCollection<BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>, 2>: queued resource collection (primary vtable
// at +0, BSResource::IEntryDB::PostFlushNotify vtable at +0x60).  src: RTTI
struct BSQueuedResourceCollection_BSStaticTriShapeDB {
    const void* const* vtable;
    uint8_t unk08[0x58];
    const void* const* postFlushNotifyVtable;
    uint8_t unk68[0x20];
    uint32_t unk88;
    uint8_t unk8c[0x34];
    uint32_t queueSize;
    uint32_t unkc4;
    unsigned int BusyList;
};

// vtables of the collection and of its PostFlushNotify subobject (src: RTTI)
extern const void* const BSQueuedResourceCollection_vftable_BSStaticTriShapeDB_QueuedFile[];
extern const void* const BSQueuedResourceCollection_vftable_BSStaticTriShapeDB_IEntryDB[];
// base-class constructor
void BSQueuedResourceCollectionBase_ctor_IO_TASK_PRIORITY(BSQueuedResourceCollection_BSStaticTriShapeDB* collection);
// BSTArrayBase constructor
void BSTArrayBase_ctor(uint32_t* arrayBase);

// src: RTTI: constructor of BSQueuedResourceCollection<BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>, 2>
BSQueuedResourceCollection_BSStaticTriShapeDB* ConstructBSQueuedResourceCollection_BSStaticTriShapeDB(BSQueuedResourceCollection_BSStaticTriShapeDB* collection)
{
    BSQueuedResourceCollectionBase_ctor_IO_TASK_PRIORITY(collection);
    collection->vtable = BSQueuedResourceCollection_vftable_BSStaticTriShapeDB_QueuedFile;
    collection->postFlushNotifyVtable = BSQueuedResourceCollection_vftable_BSStaticTriShapeDB_IEntryDB;
    collection->unk88 = 0x80000000;
    BSTArrayBase_ctor(&collection->queueSize);
    collection->BusyList = -1;
    return collection;
}
}   // namespace ns_BSQueuedResourceCollection_ctor_BSStaticTriShapeDB

// @f4 0x141c86270  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_PSGRegisteredEvent {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor_PSGRegisteredEvent(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_ctor_PSGRegisteredEvent

// @f4 0x141c86290  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSStaticTriShapeDB_48 {
void BSTArrayBase_ctor(uint32_t*);

struct Object {
    uint32_t flags;
};

void* BSTArray_ctor_BSStaticTriShapeDB_48(Object* obj)
{
    obj->flags = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(obj) + 0x38));
    return obj;
}
}   // namespace ns_BSTArray_ctor_BSStaticTriShapeDB_48

// @f4 0x141c862e0  bscore/bstbtree.h:1212
namespace ns_BSTBTree_ctor_BSSHA1 {
struct Block {
    char unk000[0x320];
    void* next;
    char unk328[0x3c8 - 0x328];
    uint32_t count;
};

struct BlockPool;
Block* BSTObjectArenaHeapAlloc_Allocate(BlockPool* pool, uint32_t size);

struct BlockPool {
    BlockPool() : used(0), blockShift(0x14), head(0), freeList(0)
    {
        Block* block = BSTObjectArenaHeapAlloc_Allocate(this, 0x400);
        block->count = 0;
        block->next = 0;
        head = block;
    }

    uint32_t used;
    uint32_t blockShift;
    Block* head;
    Block* freeList;
};

class PoolOwner {
public:
    PoolOwner();

    void* unk00;
    BlockPool pool;
};

// src: reasoned name (sets up the block pool and allocates its first block)
PoolOwner::PoolOwner()
{
}
}   // namespace ns_BSTBTree_ctor_BSSHA1

// @f4 0x141c86340  bscore/bstbtree.h:212
namespace ns_BSTBTreePolicy_ctor_BSSHA1 {
struct Node;

uint64_t BSTObjectArenaHeapAlloc_Allocate(uint64_t, uint32_t);

uint64_t BSTBTreePolicy_ctor_BSSHA1(layout::BSTBTreePolicy_Value_DataList* self)
{
    self->uiActiveEntry = 0;
    self->pRoot = nullptr;
    self->pAvailNodes = nullptr;
    self->uiAllocatedSize = 0x14;
    const uint64_t callResult1 = BSTObjectArenaHeapAlloc_Allocate(reinterpret_cast<uint64_t>(self), 0x400);
    *reinterpret_cast<uint32_t*>(callResult1 + 0x3c8) = 0;
    *reinterpret_cast<uint64_t*>(callResult1 + 0x320) = static_cast<uint64_t>(0);
    self->pRoot = reinterpret_cast<Node*>(callResult1);
    return reinterpret_cast<uint64_t>(self);
}
}   // namespace ns_BSTBTreePolicy_ctor_BSSHA1

// @f4 0x141c86390  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSStaticTriShapeDB_PSGRegisteredEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct BSTEventSource_BSStaticTriShapeDB_PSGRegisteredEvent {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource_BSStaticTriShapeDB_PSGRegisteredEvent();
};

// Starts unlocked with empty lists.
BSTEventSource_BSStaticTriShapeDB_PSGRegisteredEvent::BSTEventSource_BSStaticTriShapeDB_PSGRegisteredEvent() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_BSStaticTriShapeDB_PSGRegisteredEvent_ctor

// @f4 0x141c86400  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_BSSHA1 {
struct Block {
    char unk000[0x320];
    void* next;
    char unk328[0x3c8 - 0x328];
    uint32_t count;
};

struct BlockPool;
Block* BSTObjectArenaHeapAlloc_Allocate(BlockPool* pool, uint32_t size);

struct BlockPool {
    BlockPool() : used(0), blockShift(0x14), head(0), freeList(0)
    {
        Block* block = BSTObjectArenaHeapAlloc_Allocate(this, 0x400);
        block->count = 0;
        block->next = 0;
        head = block;
    }

    uint32_t used;
    uint32_t blockShift;
    Block* head;
    Block* freeList;
};

class PoolOwner {
public:
    PoolOwner();

    void* unk00;
    BlockPool pool;
};

// src: reasoned name (sets up the block pool and allocates its first block)
PoolOwner::PoolOwner()
{
}
}   // namespace ns_BSTHashMapBase_ctor_BSSHA1

// @f4 0x141c86480  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_BSStaticTriShapeDB {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_BSStaticTriShapeDB(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_BSStaticTriShapeDB

// @f4 0x141c865a0  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_ctor_BSStaticTriShapeDB {
void BSTArrayBase_ctor(uint32_t*);

struct Object {
    uint32_t flags;
};

void* BSTSmallArray_ctor_BSStaticTriShapeDB(Object* obj)
{
    obj->flags = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(obj) + 0x38));
    return obj;
}
}   // namespace ns_BSTSmallArray_ctor_BSStaticTriShapeDB

// @f4 0x141c865d0  bsresource/bsresourceentry.h:140
namespace ns_BSResource_Entry_ctor_BSStaticTriShapeDB {
void BSResource_EntryBase_ctor_BSResourceEntryDB(void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field1;
    void* field2;
    int32_t field3;
};

void* BSResource_Entry_ctor_BSStaticTriShapeDB(void* apArg1)
{
    BSResource_EntryBase_ctor_BSResourceEntryDB(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field1 = nullptr;
    obj->field2 = nullptr;
    obj->field3 = 0;
    return apArg1;
}
}   // namespace ns_BSResource_Entry_ctor_BSStaticTriShapeDB

// @f4 0x141c86630  bsresource/BSResourceEntryDB.h:1385
namespace ns_BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_ctor {
extern "C" void __fastcall BSResource_IEntryDB_ctor(void* p);
extern "C" void __fastcall BSResource_EntryDBBase_ctor_BSStaticTriShapeDB(void* p);
extern "C" uint8_t BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_vftable[];

struct Derived;
extern "C" Derived* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

struct Base0 {
    void* vtbl;
    uint8_t pad[0xf8];
    Base0() { BSResource_IEntryDB_ctor(this); }
};

struct Base1 {
    uint8_t pad[0x243680];
    Base1() { BSResource_EntryDBBase_ctor_BSStaticTriShapeDB(this); }
};

struct Base2 {
    uint64_t val;
};

struct Derived : public Base0, public Base1, public Base2 {
    // src: reasoned name
    Derived();
};

Derived::Derived() {
    Base2* b = (Base2*)((char*)this + 0x243780);
    BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB = b ? (Derived*)((char*)b - 0x243780) : 0;
    vtbl = BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_vftable;
}
}   // namespace ns_BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_ctor

// @f4 0x141c866a0  bsresource/BSResourceEntryDB.h:486
namespace ns_BSResource_EntryDBBase_ctor_BSStaticTriShapeDB {
extern "C" {
void* BSResource_DAP_Allocate(uint64_t size);
void* memset_2(void* dst, int val, uint64_t size);
void BSResource_Streamer_ctor_BSStaticTriShapeDB(void* streamer);
}

namespace BSResource {

struct VolInt {
    volatile uint32_t v;
    explicit VolInt(uint32_t x) : v(x) {}
};

struct Queue {
    uint32_t uiLock;
    uint32_t pad04;
    void* pHead;
    void** ppTail;
    Queue() : uiLock(0), pHead(0), ppTail(&pHead) {}
};

struct REntryCache {
    VolInt kLock;
    uint32_t pad04;
    void* ppTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint32_t uiMinCap;
    uint32_t uiMaxLoad;

    REntryCache() : kLock(VolInt(0).v) {
        void* tbl = BSResource_DAP_Allocate(0x200);
        ppTable = tbl;
        uiCapacity = 0x40;
        uiTombstones = 0;
        uiCount = 0;
        uiMinCap = 0x10;
        uiMaxLoad = 0;
        memset_2(tbl, 0, 0x200);
    }
};

struct Streamer {
    uint8_t raw[0x240500];
    Streamer() { BSResource_Streamer_ctor_BSStaticTriShapeDB(this); }
};

struct EntryDBBase {
    void* pRootLocation;
    uint32_t ResourcePriorityBase;
    uint8_t bAllowDeadLoadSkipping;
    uint8_t pad0d[0x73];
    REntryCache kCache;
    uint8_t padA8[0x58];
    Streamer EStreamer;
    Queue ReleaseQueue_Buckets[512];
    uint32_t ReleaseQueue_uiStep;

    EntryDBBase();
};

// Initializes the resource entry database, hash table, streamer, and release queues.
// src: PC_PDB_2019 0x141c866a0
EntryDBBase::EntryDBBase()
    : pRootLocation(0), ResourcePriorityBase(8), bAllowDeadLoadSkipping(0), ReleaseQueue_uiStep(0)
{
}

} // namespace BSResource
}   // namespace ns_BSResource_EntryDBBase_ctor_BSStaticTriShapeDB

// @f4 0x141c86780
void BSTLocklessQueue_ObjQueueBase_ctor_BSStaticTriShapeDB(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_BSStaticTriShapeDB(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_BSStaticTriShapeDB(apThis);
	return apThis;
}

// @f4 0x141c867a0  bscore/bstlocklessqueue.h:386
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BSStaticTriShapeDB {
struct BSResource_StreamerTraits_StreamRequest {
    int64_t KeyHigh;
    int64_t KeyLow;
    uint64_t f10[6];
    BSResource_StreamerTraits_StreamRequest() : KeyHigh(-1), KeyLow(-1) {
        f10[0] = 0;
        f10[1] = 0;
        f10[2] = 0;
        f10[3] = 0;
        f10[4] = 0;
        f10[5] = 0;
    }
};

struct BSTLocklessQueue_PtrMultiProdCons {
    void* QueueA[32768];
    volatile long uiQueueStart;
    uint8_t pad0[0x7c];
    volatile long uiQueueFetched;
    uint8_t pad1[0x7c];
    volatile long uiQueueEnd;
    uint8_t pad2[0x7c];
    volatile long uiQueueAlloced;
    uint8_t pad3[0x7c];

    BSTLocklessQueue_PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
};

extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_BSStaticTriShapeDB(BSTLocklessQueue_PtrMultiProdCons* r, BSResource_StreamerTraits_StreamRequest* e);

struct BSTLocklessQueue_ObjQueueBase {
    BSResource_StreamerTraits_StreamRequest ObjectA[16384];
    BSTLocklessQueue_PtrMultiProdCons Queued;
    BSTLocklessQueue_PtrMultiProdCons Free;

    BSTLocklessQueue_ObjQueueBase();
};

// Initializes the lock-free entry map and enqueues all 16384 free entries.
// src: reasoned name
BSTLocklessQueue_ObjQueueBase::BSTLocklessQueue_ObjQueueBase() {
    for (int i = 0; i < 16384; ++i) {
        BSTLocklessQueue_PtrMultiProdCons_Add_BSStaticTriShapeDB(&Free, &ObjectA[i]);
    }
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BSStaticTriShapeDB

// @f4 0x141c86990  bscore/bstlocklessqueue.h:193
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char QueueA[0x40000];
    uint32_t uiQueueStart;
    char unknown40004[0x7c];
    uint32_t uiQueueFetched;
    char unknown40084[0x7c];
    uint32_t uiQueueEnd;
    char unknown40104[0x7c];
    uint32_t uiQueueAlloced;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor_BSStaticTriShapeDB();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor_BSStaticTriShapeDB()
{
    memset(QueueA, 0, sizeof(QueueA));
    uiQueueStart = 0;
    uiQueueEnd = 0;
    uiQueueFetched = 0;
    uiQueueAlloced = 0;
    return this;
}

// @f4 0x141c869d0  bsresource/bsresourceentrycache.h:341
namespace ns_BSResource_REntryCache_ctor_BSStaticTriShapeDB {
void* BSResource_DAP_Allocate(uint64_t size);

// src: reasoned name
struct CounterInit {
    volatile uint32_t value;
    CounterInit(uint32_t v) : value(v) {}
};
// A counter shared between threads.  src: reasoned name
struct BSTAtomicValue_unsigned_int {
    volatile uint32_t Value;
    BSTAtomicValue_unsigned_int(const CounterInit& init) : Value(init.value) {}
};
// A table of 0x40 eight-byte slots.  src: reasoned name
struct BSResource_REntryCache {
    BSTAtomicValue_unsigned_int Ctrl;
    void** ppTable;
    uint32_t TableSize;
    uint32_t TombstoneCount;
    uint32_t Active;
    uint32_t MaxActive;
    uint32_t Misses;

    BSResource_REntryCache();
};

BSResource_REntryCache::BSResource_REntryCache()
    : Ctrl(CounterInit(0))
{
    ppTable = (void**)BSResource_DAP_Allocate(0x200);
    TableSize = 0x40;
    TombstoneCount = 0;
    Active = 0;
    MaxActive = 0x10;
    Misses = 0;
    memset(ppTable, 0, 0x200);
}
}   // namespace ns_BSResource_REntryCache_ctor_BSStaticTriShapeDB

// @f4 0x141c86a60  bsresource/bsresourcestreamer.h:441
namespace ns_BSResource_Streamer_ctor_BSStaticTriShapeDB {
class BSFixedString {
public:
    const char* data;
    BSFixedString();
};

namespace BSStaticTriShapeDB { struct CpuBuffer; struct DBTraits { struct ArgsType { uint64_t unk00[3]; }; }; }
class LockFreeEntryMap { public: uint8_t unk00[0x180400]; LockFreeEntryMap(); };

extern "C" uint8_t BSResource_Streamer_deadbeef_BSStaticTriShapeDB[];

struct BSNonReentrantSpinLock {
    uint32_t uiLock;
    __forceinline BSNonReentrantSpinLock() : uiLock(0) {}
};

namespace BSResource {
template <class T, class ArgsT> class Entry {};
template <class TraitsT> class EntryDB {};
template <class TraitsT, class DBT>
struct EntryDBTraits {
    struct CArgs {
        typename TraitsT::ArgsType UserArgs;
        BSFixedString NameText;
    };
};
template <class EntryT, class DBT> class RHandleType {};
typedef Entry<BSStaticTriShapeDB::CpuBuffer*, EntryDBTraits<BSStaticTriShapeDB::DBTraits, EntryDB<BSStaticTriShapeDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSStaticTriShapeDB::DBTraits> > TargetHandle;
typedef EntryDBTraits<BSStaticTriShapeDB::DBTraits, EntryDB<BSStaticTriShapeDB::DBTraits> >::CArgs TargetArgs;

template <class HandleT, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest* pLeft;
        StreamRequest* pRight;
        StreamRequest** ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest** ppTableSlot;
        void* pEntry;
        __forceinline StreamRequest()
            : pLeft(0), pRight(0), ppRoot(0), ParentAndBlack(0), ppTableSlot(0), pEntry(0)
        {
            KeyHigh = 0xffffffffffffffffULL;
            KeyLow = 0xffffffffffffffffULL;
        }
    };
};

template <class HandleT, uint32_t N>
class Streamer {
public:
    typedef typename StreamerTraits<HandleT, N>::StreamRequest ReqT;
    ReqT* pTableA[N * 2];

    LockFreeEntryMap Queue;
    TargetArgs CArgsA[N];

    BSNonReentrantSpinLock SchedProtect;
    uint8_t unkLockPad[0x3c];
    ReqT RescheduleSearchRequest;
    volatile uint32_t IDGen;
    uint32_t unkIDPad;
    ReqT* pRoot;
    ReqT* pLowest;
    ReqT* pTombstone;
    uint32_t TableActive;

    Streamer();
};
}

// src: PC_PDB_2019 0x141c86a60
template <>
BSResource::Streamer<BSResource::TargetHandle, 16384>::Streamer()
    : IDGen(0)
    , pRoot(0)
    , pLowest(0)
    , pTombstone(reinterpret_cast<ReqT*>(BSResource_Streamer_deadbeef_BSStaticTriShapeDB))
    , TableActive(0)
{
    RescheduleSearchRequest.KeyHigh = 0;
    RescheduleSearchRequest.KeyLow = 0;
    memset(pTableA, 0, sizeof(pTableA));
}
}   // namespace ns_BSResource_Streamer_ctor_BSStaticTriShapeDB

// @f4 0x141c86ba0  bsmain/BSStaticTriShapeDB.h:313
namespace ns_BSStaticTriShapeDB_Builder_BTEntry_ctor {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

struct BTEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t Value_pList;
    uint32_t Value_Count;
};

extern "C" BTEntry* BSStaticTriShapeDB_Builder_BTEntry_ctor(BTEntry* self, BTEntry* aRhs)
{
    memcpy_s(self, 0x14, aRhs, 0x14);
    self->Value_pList = aRhs->Value_pList;
    self->Value_Count = aRhs->Value_Count;
    return self;
}
}   // namespace ns_BSStaticTriShapeDB_Builder_BTEntry_ctor

// @f4 0x141c86c00  bsresource/BSResourceEntryDB.h:436
namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BSStaticTriShapeDB_ArgsType {
extern "C" void BSFixedString_ctor_2(void* self);

struct Src {
    uint64_t VertexDesc;
    uint32_t Offset;
    uint32_t VertexCount;
    uint32_t IndexCount;
    uint8_t bCreateSRV;
};

struct BSResource_EntryDBTraits_CArgs {
    uint64_t UserArgs_VertexDesc;
    uint32_t UserArgs_Offset;
    uint32_t UserArgs_VertexCount;
    uint32_t UserArgs_IndexCount;
    uint8_t UserArgs_bCreateSRV;
    uint8_t unk15[3];
    uint64_t NameText;
};

extern "C" BSResource_EntryDBTraits_CArgs* BSResource_EntryDBTraits_CArgs_ctor_BSStaticTriShapeDB_ArgsType(BSResource_EntryDBTraits_CArgs* self, Src* aNameText, Src* arUserArgs)
{
    self->UserArgs_VertexDesc = arUserArgs->VertexDesc;
    self->UserArgs_Offset = arUserArgs->Offset;
    self->UserArgs_VertexCount = arUserArgs->VertexCount;
    self->UserArgs_IndexCount = arUserArgs->IndexCount;
    self->UserArgs_bCreateSRV = arUserArgs->bCreateSRV;
    BSFixedString_ctor_2(&self->NameText);
    return self;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BSStaticTriShapeDB_ArgsType

// @f4 0x141c86c40  bsresource/BSResourceEntryDB.h:440
namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BSStaticTriShapeDB {
// A counted pointer to a shared object; it is declared and defined in the unit.
struct RefPtr;

// The shape of the counted pointer's assignment routine.
typedef void RefAssignFn(RefPtr* self, const RefPtr* rhs);
extern RefAssignFn BSFixedString_ctor_2;

// The payload of a shared record: a small POD head followed by a counted
// pointer to the shared body.
struct BSResource_EntryDBTraits_CArgs {
    int64_t UserArgs_VertexDesc;
    uint32_t UserArgs_Offset;
    uint32_t UserArgs_VertexCount;
    uint32_t UserArgs_IndexCount;
    uint8_t UserArgs_bCreateSRV;
    void* NameText;
};

// Copy assignment: the POD head is copied field by field and the counted
// pointer at 0x18 is assigned.
BSResource_EntryDBTraits_CArgs* BSResource_EntryDBTraits_CArgs_ctor_BSStaticTriShapeDB(BSResource_EntryDBTraits_CArgs* self, const BSResource_EntryDBTraits_CArgs* arRhs)
{
    self->UserArgs_VertexDesc = arRhs->UserArgs_VertexDesc;
    self->UserArgs_Offset = arRhs->UserArgs_Offset;
    self->UserArgs_VertexCount = arRhs->UserArgs_VertexCount;
    self->UserArgs_IndexCount = arRhs->UserArgs_IndexCount;
    self->UserArgs_bCreateSRV = arRhs->UserArgs_bCreateSRV;
    BSFixedString_ctor_2((RefPtr*)&self->NameText, (const RefPtr*)&arRhs->NameText);
    return self;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BSStaticTriShapeDB

// @f4 0x141c86e70  bsmain/BSStaticTriShapeDB.cpp:224
namespace ns_BSStaticTriShapeDB_Index_Entry_ctor {
struct Entry {
    uint32_t NameID_uiFile;
    uint32_t NameID_uiExt;
    uint32_t NameID_uiDir;
    uint32_t BaseOffset;
    void* Stream;
    uint64_t VertexDesc;
    uint32_t VertexCount;
    uint32_t IndexCount;
};

struct RefCounted {
    uint8_t unk00[0xc];
    volatile long refCount;
};

extern "C" Entry* BSStaticTriShapeDB_Index_Entry_ctor(Entry* self, Entry* arRhs)
{
    self->NameID_uiFile = arRhs->NameID_uiFile;
    self->NameID_uiExt = arRhs->NameID_uiExt;
    self->NameID_uiDir = arRhs->NameID_uiDir;
    self->BaseOffset = arRhs->BaseOffset;
    self->Stream = arRhs->Stream;
    RefCounted* rc = static_cast<RefCounted*>(arRhs->Stream);
    if (rc != nullptr) {
        long eax = rc->refCount;
        long edx;
        do {
            edx = eax;
            long ecx = eax + 0x1000;
            eax = _InterlockedCompareExchange(&rc->refCount, ecx, eax);
        } while (eax != edx);
    }
    self->VertexDesc = arRhs->VertexDesc;
    self->VertexCount = arRhs->VertexCount;
    self->IndexCount = arRhs->IndexCount;
    return self;
}
}   // namespace ns_BSStaticTriShapeDB_Index_Entry_ctor

// @f4 0x141c86ee0  bsmain/BSStaticTriShapeDB.cpp:240
namespace ns_BSStaticTriShapeDB_Index_Entry_ctor_BSResource {
struct Stream {
    uint64_t unk00;
    uint32_t uiTotalSize;
    long uiFlags;
};

struct BSTSmartPointer_BSResource_Stream {
    Stream* pPtr;
};

struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct Entry {
    uint32_t NameID_uiFile;
    uint32_t NameID_uiExt;
    uint32_t NameID_uiDir;
    uint32_t BaseOffset;
    Stream* object;
    uint64_t VertexDesc;
    uint32_t VertexCount;
    uint32_t IndexCount;
};

Entry* BSStaticTriShapeDB_Index_Entry_ctor_BSResource(Entry* self, ID* aNameID, uint32_t aBaseOffset, BSTSmartPointer_BSResource_Stream* arStream, uint64_t aVertexDesc, uint32_t aVertexCount, uint32_t aIndexCount)
{
    self->NameID_uiFile = aNameID->uiFile;
    self->NameID_uiExt = aNameID->uiExt;
    self->NameID_uiDir = aNameID->uiDir;
    uint32_t* valueSlot = &self->BaseOffset;
    *valueSlot = aBaseOffset;

    self->object = arStream->pPtr;
    Stream* obj = arStream->pPtr;

    if (obj != 0) {
        long current = obj->uiFlags;
        long expected;
        long incremented;
        do {
            expected = current;
            incremented = expected + 0x1000;
            current = _InterlockedCompareExchange(&obj->uiFlags, incremented, expected);
        } while (current != expected);
    }

    self->VertexDesc = aVertexDesc;
    self->VertexCount = aVertexCount;
    self->IndexCount = aIndexCount;
    return self;
}
}   // namespace ns_BSStaticTriShapeDB_Index_Entry_ctor_BSResource

// @f4 0x141c86f40  bsmain/BSStaticTriShapeDB.cpp:215
namespace ns_BSStaticTriShapeDB_Index_Entry_ctor_2 {
struct Entry { layout::BSResource_ID NameID; char pad0c[0x4]; layout::BSTSmartPointer_Stream Stream; };   // the members used here

// src: REASONED initializes the selected object fields to their observed default values.
Entry* InitializeFields0And8And10(Entry* fields) {
    fields->NameID.uiFile = 0;
    fields->NameID.uiExt = 0;
    fields->NameID.uiDir = 0;
    fields->Stream.pPtr = nullptr;
    return fields;
}
}   // namespace ns_BSStaticTriShapeDB_Index_Entry_ctor_2

// @f4 0x141c86f50  bscore/bstbtree.h:135
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields0And8And10And18And20And28(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint32_t*>(fields + 16) = 0;
    *reinterpret_cast<uint64_t*>(fields + 24) = 0;
    *reinterpret_cast<uint32_t*>(fields + 32) = 0;
    *reinterpret_cast<uint64_t*>(fields + 40) = 0;
    return fields;
}

// @f4 0x141c86f70  bscore/bstbtree.h:100
void* BSTBTreePolicy_ExtractValueFunctor_ctor(void** self, void* arValueStore) { *self = arValueStore; return self; }

// @f4 0x141c86f80  bsmain/BSQueuedResourceCollection.h:109
namespace ns_BSQueuedResourceCollection_HandleEntry_ctor_BSStaticTriShapeDB_2 {

void BSFixedString_ctor_3(BSFixedString* dest, BSFixedString* source);

struct BSQueuedResourceCollection_HandleEntry
{
    void* object;               // 0x00
    BSFixedString Name;      // 0x08
    uint32_t NextBusy;                // 0x10
};

BSQueuedResourceCollection_HandleEntry* BSQueuedResourceCollection_HandleEntry_ctor_BSStaticTriShapeDB_2(BSQueuedResourceCollection_HandleEntry* self, BSQueuedResourceCollection_HandleEntry* aRhs)
{
    self->object = aRhs->object;
    aRhs->object = 0;
    BSFixedString_ctor_3(&self->Name, &aRhs->Name);
    self->NextBusy = aRhs->NextBusy;
    aRhs->NextBusy = 0xffffffff;
    return self;
}
}   // namespace ns_BSQueuedResourceCollection_HandleEntry_ctor_BSStaticTriShapeDB_2

// @f4 0x141c86fd0  bsmain/BSQueuedResourceCollection.h:104
namespace ns_BSQueuedResourceCollection_HandleEntry_ctor_CpuBuffer {
class Entry_CpuBuffer;
struct RHandleType { Entry_CpuBuffer* pEntry; };   // the members used here
struct HandleEntry { RHandleType Handle; BSFixedString Name; unsigned int NextBusy; };   // the members used here

void BSFixedString_ctor_3(void* apThis, void* apArg);

void** BSQueuedResourceCollection_HandleEntry_ctor_CpuBuffer(HandleEntry* apThis, void** amHandle, void* amName)
{
	apThis->Handle.pEntry = reinterpret_cast<Entry_CpuBuffer*>(*amHandle);
	*amHandle = 0;
	BSFixedString_ctor_3(&apThis->Name, amName);
	apThis->NextBusy = -1;
	return reinterpret_cast<void**>(apThis);
}
}   // namespace ns_BSQueuedResourceCollection_HandleEntry_ctor_CpuBuffer

// @f4 0x141c87010  bsmain/BSStaticTriShapeDB.cpp:311
namespace ns_BSStaticTriShapeDB_Index_ctor {
struct Object2
{
    uint8_t pad0[0xffc];
    int mffc;
};

struct BSReadWriteLock
{
    void* volatile m0; // +0x0
};

struct Index
{
    void* volatile Tr_pFPol; // +0x0
    void* Tr_pRoot; // +0x8
    uint64_t Tr_uiRootPageIndex; // +0x10
    uint32_t Tr_uiActive; // +0x18
    uint32_t Tr_uiDepth; // +0x1c
    BSReadWriteLock Lock; // +0x20
};

bool BSBTreeFile_MemoryPager_AcquireRoot(void*, void*&, uint64_t&, uint32_t&);
BSReadWriteLock* BSReadWriteLock_ctor(void*);

void* BSStaticTriShapeDB_Index_ctor(Index* apArg1, void* apArg2)
{
    apArg1->Tr_pFPol = apArg2;
    (&apArg1->Tr_pRoot)[0] = 0;
    *(uint64_t*)&apArg1->Tr_uiActive = 0;
    apArg1->Tr_uiRootPageIndex = 0;
    void* tmp = 0;
    uint32_t tmp2 = 0;
    bool result = BSBTreeFile_MemoryPager_AcquireRoot(apArg1->Tr_pFPol, tmp, apArg1->Tr_uiRootPageIndex, tmp2);
    apArg1->Tr_pRoot = tmp;
    if (tmp2 != 0)
    {
        ((Object2*)tmp)->mffc = 0x80000000;
    }
    apArg1->Tr_uiDepth += result;
    *BSReadWriteLock_ctor(&apArg1->Lock);
    return apArg1;
}
}   // namespace ns_BSStaticTriShapeDB_Index_ctor

// @f4 0x141c870b0  bsmain/BSStaticTriShapeDB.cpp:401
namespace ns_BSStaticTriShapeDB_Manager_ctor {
extern unsigned char BSTEventSink_BSResource_Archive2_ClearRegistryEvent_vftable[];
extern unsigned char BSStaticTriShapeDB_Manager_vftable[];
extern unsigned char BSTSingletonSDMBase_pinstanceS_BSStaticTriShapeDB_Manager[];
extern "C" void BSTArrayBase_ctor(__int64);
extern "C" void BSTArrayHeapAllocator_ctor(__int64);
extern "C" void BSBTreeFile_MemoryPager_ctor(__int64, int, int);
extern "C" void BSStaticTriShapeDB_Index_ctor(__int64, __int64);

struct SpinLockStandIn
{
    union {
        struct {
            volatile uint32_t owningThread; // +0x38
            volatile uint32_t lockCount; // +0x3c
        };
        volatile __int64 whole; // +0x38
    };
};

__int64 BSStaticTriShapeDB_Manager_ctor(__int64 self)
{
    __int64 v1003;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    unsigned int v1009;
    unsigned int v1010;
    __int64 v1024;
    __int64 v1025;
    __int64 v1040;
    __int64 v1054;
    __int64 v1068;
    __int64 v1082;
    __int64 v1096;
    __int64 v1110;
    __int64 v1125;
    v1003 = (__int64)((__int64)BSTEventSink_BSResource_Archive2_ClearRegistryEvent_vftable);
    v1004 = (__int64)((__int64)(self));
    *(__int64*)((char*)((__int64)(self))) = (__int64)(v1003);
    v1005 = (__int64)((__int64)(self) + (__int64)8);
    if (v1005 != (__int64)0) {
        v1006 = (__int64)(v1005 + (__int64)(-8));
        *(__int64*)BSTSingletonSDMBase_pinstanceS_BSStaticTriShapeDB_Manager = (__int64)(v1006);
    } else {
        *(__int64*)BSTSingletonSDMBase_pinstanceS_BSStaticTriShapeDB_Manager = (__int64)((__int64)0);
    }
    v1007 = (__int64)((__int64)BSStaticTriShapeDB_Manager_vftable);
    v1008 = (__int64)((__int64)(self) + (__int64)12);
    v1009 = (unsigned int)((unsigned int)0);
    *(__int64*)((char*)(v1008) - 12) = (__int64)(v1007);
    v1010 = (unsigned int)((int)4096);
    BSBTreeFile_MemoryPager_ctor((__int64)(v1008), (int)((int)(v1009)), (int)((int)(v1010)));
    v1024 = (__int64)(v1004 + (__int64)16);
    v1025 = (__int64)(v1004 + (__int64)12);
    BSStaticTriShapeDB_Index_ctor((__int64)(v1024), (__int64)(v1025));
    SpinLockStandIn* lock = (SpinLockStandIn*)(v1004 + 56);
    lock->owningThread = 0;
    lock->lockCount = 0;
    lock->whole;
    v1040 = (__int64)(v1004 + (__int64)64);
    BSTArrayHeapAllocator_ctor((__int64)(v1040));
    v1054 = (__int64)(v1004 + (__int64)80);
    BSTArrayBase_ctor((__int64)(v1054));
    v1068 = (__int64)(v1004 + (__int64)88);
    BSTArrayHeapAllocator_ctor((__int64)(v1068));
    v1082 = (__int64)(v1004 + (__int64)104);
    BSTArrayBase_ctor((__int64)(v1082));
    v1096 = (__int64)(v1004 + (__int64)112);
    BSTArrayHeapAllocator_ctor((__int64)(v1096));
    v1110 = (__int64)(v1004 + (__int64)128);
    BSTArrayBase_ctor((__int64)(v1110));
    *(unsigned char*)((char*)(v1004) + 136) = (unsigned char)((unsigned char)0);
    v1125 = (__int64)(v1004);
    return (__int64)(v1125);
}
}   // namespace ns_BSStaticTriShapeDB_Manager_ctor

// @f4 0x141c871f0  bsmain/BSStaticTriShapeDB.cpp:286
namespace ns_BSStaticTriShapeDB_Index_Pager_ctor {
void BSBTreeFile_MemoryPager_ctor(void*, void*, int);

void* BSStaticTriShapeDB_Index_Pager_ctor(void* apArg1, void* aPageCount)
{
    BSBTreeFile_MemoryPager_ctor(apArg1, aPageCount, 0x1000);
    return apArg1;
}
}   // namespace ns_BSStaticTriShapeDB_Index_Pager_ctor

// @f4 0x141c87210  bsmain/BSStaticTriShapeDB.cpp:425
namespace ns_BSStaticTriShapeDB_Reader_ctor {
// Constructs a reader of the static tri-shape database: its cursor and entry start empty, it points at the database
// manager's registry index, and it holds that index's read lock for its lifetime.
// Names from the PDB (src: PDB 1.10.155): BSStaticTriShapeDB::Reader with pIndex, Index with Tr and Lock,
// Index::CursorWithEntry with E, the B+ tree cursor with PageA, uiPosA and uiDepth, its PageEntry with pPage and
// uiPageIndex, PagePtr with pV, Index::Entry and its members, BSResource::ID and FileID with their members, Manager with
// Registry, the manager's instance pointer (in a comment; the global keeps its placeholder). The B+ tree types are
// written as plain classes for this one instance (the game's are templates). Private stand-ins until include/ has
// them; the lock callee after F4SE 0.6.23 GameTypes.h.


void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);  // BSReadWriteLock::LockForRead (src: F4SE 0.6.23 GameTypes.h)

namespace BSResource {

// src: PDB 1.10.155
struct FileID
{
    FileID() : uiFile(0), uiExt(0) {}

    uint32_t uiFile;
    uint32_t uiExt;
};

// src: PDB 1.10.155
struct ID : public FileID
{
    ID() : uiDir(0) {}

    uint32_t uiDir;
};

class Stream;   // src: PDB 1.10.155

}

// src: PDB 1.10.155 (member)
template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}

    T* pPtr;
};

namespace BSStaticTriShapeDB {

// src: PDB 1.10.155 (class names and members)
class Index
{
public:
    // The B+ tree's page pointer.
    struct PagePtr
    {
        PagePtr(void* page) : pV(page) {}

        void* pV;
    };

    // The B+ tree's cursor: a page and an index per level, and the depth reached.
    struct Cursor
    {
        struct PageEntry
        {
            PageEntry() : pPage(0), uiPageIndex(0) {}

            PagePtr  pPage;
            uint64_t uiPageIndex;
        };

        Cursor() : uiDepth(0)
        {
            memset(uiPosA, 0, sizeof(uiPosA));
        }

        PageEntry PageA[3];
        uint32_t  uiPosA[3];
        uint32_t  uiDepth;
    };

    struct Entry
    {
        BSResource::ID                      NameID;
        uint32_t                            BaseOffset;
        BSTSmartPointer<BSResource::Stream> Stream;
        uint64_t                            VertexDesc;
        uint32_t                            VertexCount;
        uint32_t                            IndexCount;
    };

    struct CursorWithEntry : public Cursor
    {
        Entry E;
    };

    uint8_t         Tr[0x20];
    BSReadWriteLock Lock;   // 20
};

// src: PDB 1.10.155 (member)
class Manager
{
public:
    uint8_t unknown000[0x10];
    Index   Registry;   // 10
};

extern Manager* BSTSingletonSDMBase_pinstanceS_BSStaticTriShapeDB_Manager;   // the manager's instance pointer (src: PDB 1.10.155)

// src: PDB 1.10.155
class Reader : public Index::CursorWithEntry
{
public:
    Reader();

    Index* pIndex;
};

Reader::Reader() : pIndex(&BSTSingletonSDMBase_pinstanceS_BSStaticTriShapeDB_Manager->Registry)
{
    BSReadWriteLock_LockForRead(&pIndex->Lock);
}

}
}   // namespace ns_BSStaticTriShapeDB_Reader_ctor

// @f4 0x141c87270  bscore/BSSHA1.h:29
namespace ns_BSSHA1_Value_ctor_BSStaticTriShapeDB {
extern "C" {
    size_t __imp_memcpy_s(void* dest, size_t destSize, const void* src, size_t count);
}

extern "C" {
    void* imp_memcpy_s[];
}

void* BSSHA1_Value_ctor_BSStaticTriShapeDB(void* self, void* aRhs) {
    void* dest = self;
    void* src = aRhs;
    uint32_t count = 0x14;
    uint32_t destSize = 0x14;

    auto memcpy_s_ptr = reinterpret_cast<size_t (*)(void*, size_t, const void*, size_t)>(imp_memcpy_s[0]);
    memcpy_s_ptr(dest, destSize, src, count);

    return self;
}
}   // namespace ns_BSSHA1_Value_ctor_BSStaticTriShapeDB

// @f4 0x141c872b0  bsmain/BSStaticTriShapeDB.cpp:439
namespace ns_BSStaticTriShapeDB_Writer_ctor {
struct ReadWriteLock;
struct SharedState
{
    uint8_t ownerState[0x10];
    struct ProtectedData
    {
        uint8_t state[0x20];
        ReadWriteLock* Lock();
    } protectedData;
};

void BSReadWriteLock_LockForWrite(ReadWriteLock* lock);
extern SharedState* BSTSingletonSDMBase_pinstanceS_BSStaticTriShapeDB_Manager;

struct WorkRange
{
    void* begin;
    void* end;
    void* capacity;
};

struct RecordCounts
{
    uint32_t read;
    uint32_t written;
};

struct Writer
{
    WorkRange pending;
    WorkRange completed;
    RecordCounts counts;
    void* scratch;
    void* result;
    uint32_t E_NameID_uiDir;
    void* E_Stream;
    void* E_VertexDesc;
    void* handler;
    SharedState::ProtectedData* pIndex;

    Writer* BSStaticTriShapeDB_Writer_ctor();
};

ReadWriteLock* SharedState::ProtectedData::Lock()
{
    return reinterpret_cast<ReadWriteLock*>(this + 1);
}

Writer* Writer::BSStaticTriShapeDB_Writer_ctor()
{
    pending.begin = 0;
    pending.end = 0;
    pending.capacity = 0;
    completed.begin = 0;
    completed.end = 0;
    completed.capacity = 0;
    scratch = 0;
    memset(&counts, 0, sizeof(counts));
    result = 0;
    E_NameID_uiDir = 0;
    E_Stream = 0;

    pIndex = &BSTSingletonSDMBase_pinstanceS_BSStaticTriShapeDB_Manager->protectedData;
    BSReadWriteLock_LockForWrite(pIndex->Lock());
    return this;
}
}   // namespace ns_BSStaticTriShapeDB_Writer_ctor

// @f4 0x141c87320
namespace ns_BSQueuedResourceCollection_dtor_BSStaticTriShapeDB {
struct Member60;
struct ArrayCount;
struct Member88;
struct OwnerBase;
void BSTArray_Clear_BSStaticTriShapeDB(Member88* member, bool freeBlock) throw();
void BSTArrayBase_dtor(ArrayCount* count) throw();
void BSResource_IEntryDB_PostFlushNotify_dtor(Member60* member) throw();
void QueuedFile_dtor(OwnerBase* base) throw();

// src: reasoned name
struct Member60 {
    char unknown000;
    ~Member60() { BSResource_IEntryDB_PostFlushNotify_dtor(this); }
};

// The count of an array; its destructor is the shared one.  src: BSTArray.h note
struct ArrayCount {
    uint32_t iSize;
    ~ArrayCount() { BSTArrayBase_dtor(this); }
};

// A block owner whose array count sits at +0x38.  src: reasoned name
struct Member88 {
    char unknown000[0x38];
    ArrayCount count;
    ~Member88() { BSTArray_Clear_BSStaticTriShapeDB(this, true); }
};

// src: reasoned name
struct OwnerBase {
    char unknown000;
    ~OwnerBase() { QueuedFile_dtor(this); }
};

// An object whose members are torn down before its base.  src: reasoned name
struct Owner : OwnerBase {
    char unknown001[0x5f];
    Member60 member60;
    char unknown061[0x27];
    Member88 member88;

    ~Owner();
};

// The members and the base are torn down.
Owner::~Owner()
{
}
}   // namespace ns_BSQueuedResourceCollection_dtor_BSStaticTriShapeDB

// @f4 0x141c87370  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_PSGRegisteredEvent {
struct BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEvent;  // BSTEventSink<BSStaticTriShapeDB::PSGRegisteredEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSStaticTriShapeDB::PSGRegisteredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_PSGRegisteredEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEventPtrArray::BSTArray_dtor_PSGRegisteredEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_PSGRegisteredEvent

// @f4 0x141c873b0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSStaticTriShapeDB_48 {
void BSTArray_Clear_BSStaticTriShapeDB(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSTArray_dtor_BSStaticTriShapeDB_48(void* apArg1)
{
    BSTArray_Clear_BSStaticTriShapeDB(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x38));
}
}   // namespace ns_BSTArray_dtor_BSStaticTriShapeDB_48

// @f4 0x141c87400  bscore/bstbtree.h:237
namespace ns_BSTBTreePolicy_dtor_BSSHA1 {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void*, void*);
extern "C" void BSTBTreePolicy_ClearNode_BSSHA1_BSStaticTriShapeDB(void*, void**, void*, bool);

struct Node
{
    uint8_t pad0[0x320];
    void* pNodes[21];
    uint32_t uiUsedEntries;
};

struct BSTBTreePolicy
{
    uint32_t uiActiveEntry;
    uint32_t uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;
};

void BSTBTreePolicy_dtor_BSSHA1(BSTBTreePolicy* thisPtr)
{
    Node* root = thisPtr->pRoot;
    if (root != 0)
    {
        uint32_t count = root->uiUsedEntries;
        if (count != 0)
        {
            void** child = &root->pNodes[0];
            uint32_t out;
            do
            {
                BSTBTreePolicy_ClearNode_BSSHA1_BSStaticTriShapeDB(thisPtr, child, &out, true);
                child = (void**)((uint8_t*)child + 8);
                --count;
            } while (count != 0);
            BSTBTreePolicy_ClearNode_BSSHA1_BSStaticTriShapeDB(thisPtr, child, &out, true);
        }
        BSTObjectArenaHeapAlloc_Deallocate(thisPtr, root);
        thisPtr->uiAllocatedSize = thisPtr->uiAllocatedSize - 0x14;
    }
    (&thisPtr->pRoot)[0] = 0;
    Node* avail = thisPtr->pAvailNodes;
    while (avail != 0)
    {
        Node* current = avail;
        avail = (Node*)current->pNodes[0];
        BSTObjectArenaHeapAlloc_Deallocate(thisPtr, current);
    }
    thisPtr->uiActiveEntry = 0;
}
}   // namespace ns_BSTBTreePolicy_dtor_BSSHA1

// @f4 0x141c874b0
namespace ns_BSTEventSource_BSStaticTriShapeDB_PSGRegisteredEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BSTEventSource_BSStaticTriShapeDB_PSGRegisteredEvent {
    void* vtable;
    ArrayStorage pSinksA;
    ArrayStorage pPendingRegistersA;
    ArrayStorage pPendingUnregistersA;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_BSStaticTriShapeDB_PSGRegisteredEvent_dtor(BSTEventSource_BSStaticTriShapeDB_PSGRegisteredEvent* object) {
    {
        ArrayStorage& array = object->pPendingUnregistersA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->pPendingRegistersA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->pSinksA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_BSStaticTriShapeDB_PSGRegisteredEvent_dtor

// @f4 0x141c87560  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_Builder {
struct Slot {
    uint64_t f0;
};

struct BSTObjectArena_Page {
    Slot cBuffer[1024];
    BSTObjectArena_Page* pNext;
};

struct BSTObjectArena {
    BSTObjectArena_Page* pHead;
    BSTObjectArena_Page** ppTail;
    BSTObjectArena_Page* pCurr;
    BSTObjectArena_Page* pAvail;
    Slot* pCurrAddPos;
    Slot* pCurrHeadPos;
    uint32_t Size;

    void BSTObjectArenaHeapAlloc_Deallocate(BSTObjectArena_Page* blk);
    void BSTObjectArena_dtor_Builder();
};

// src: reasoned name (BlockQueue destructor)
void BSTObjectArena::BSTObjectArena_dtor_Builder() {
    while (Size != 0) {
        ++pCurrHeadPos;
        Slot* end = reinterpret_cast<Slot*>(&pHead->pNext);
        if (pCurrHeadPos >= end) {
            BSTObjectArena_Page* next = *reinterpret_cast<BSTObjectArena_Page**>(end);
            if (pHead == pCurr) {
                pCurrAddPos = 0;
                pCurrHeadPos = 0;
                ppTail = &pHead;
                pCurr = 0;
            } else {
                pCurrHeadPos = next->cBuffer;
            }
            BSTObjectArenaHeapAlloc_Deallocate(pHead);
            pHead = next;
        }
        --Size;
    }
    while (pHead) {
        BSTObjectArena_Page* next = pHead->pNext;
        if (pHead == pCurr) {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        } else {
            pCurrHeadPos = next->cBuffer;
        }
        BSTObjectArenaHeapAlloc_Deallocate(pHead);
        pHead = next;
    }
    pCurr = 0;
    pCurrAddPos = 0;
    pCurrHeadPos = 0;
    ppTail = &pHead;
    while (pAvail) {
        BSTObjectArena_Page* next = pAvail->pNext;
        BSTObjectArenaHeapAlloc_Deallocate(pAvail);
        pAvail = next;
    }
}
}   // namespace ns_BSTObjectArena_dtor_Builder

// @f4 0x141c87660  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_CpuBuffer {
// One block of the arena: 128 slots, then the link to the next block.
struct BSTObjectArena_Page
{
    void* cBuffer[128];
    BSTObjectArena_Page* pNext;
};

struct BSTObjectArena
{
    void* pScrapHeap;
    BSTObjectArena_Page* pHead;        // 08: oldest block
    BSTObjectArena_Page** ppTail;   // 10
    BSTObjectArena_Page* pCurr;     // 18: block being filled
    BSTObjectArena_Page* pAvail;   // 20
    void** pCurrAddPos;        // 28
    void** pCurrHeadPos;         // 30
    uint32_t Size;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(BSTObjectArena* arena, BSTObjectArena_Page* page);
void BSTObjectArenaScrapAllocBase_dtor(BSTObjectArena* arena);

inline void ReleaseHead(BSTObjectArena* arena, BSTObjectArena_Page* page, BSTObjectArena_Page* next)
{
    if (page == arena->pCurr) {
        arena->pCurrAddPos = 0;
        arena->pCurrHeadPos = 0;
        arena->ppTail = &arena->pHead;
        arena->pCurr = 0;
    } else {
        arena->pCurrHeadPos = next->cBuffer;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->pHead = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_dtor_CpuBuffer(BSTObjectArena* arena)
{
    while (arena->Size) {
        BSTObjectArena_Page* page = arena->pHead;
        ++arena->pCurrHeadPos;
        if (arena->pCurrHeadPos >= page->cBuffer + 128) {
            BSTObjectArena_Page* next = page->pNext;
            ReleaseHead(arena, page, next);
        }
        --arena->Size;
    }
    while (arena->pHead) {
        BSTObjectArena_Page* next = arena->pHead->pNext;
        ReleaseHead(arena, arena->pHead, next);
    }
    arena->pCurr = 0;
    arena->pCurrAddPos = 0;
    arena->pCurrHeadPos = 0;
    arena->ppTail = &arena->pHead;
    while (arena->pAvail) {
        BSTObjectArena_Page* next = arena->pAvail->pNext;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->pAvail);
        arena->pAvail = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace ns_BSTObjectArena_dtor_CpuBuffer

// @f4 0x141c877e0
namespace ns_BSTSmallArray_dtor_BSStaticTriShapeDB {
void BSTArray_Clear_BSStaticTriShapeDB(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSTSmallArray_dtor_BSStaticTriShapeDB(void* apArg1)
{
    BSTArray_Clear_BSStaticTriShapeDB(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x38));
}
}   // namespace ns_BSTSmallArray_dtor_BSStaticTriShapeDB

// @f4 0x141c87810  bsresource/BSResourceEntryDB.h:1388
namespace ns_BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_dtor {
// Family reference: matched local task-0993; all counts, sparse offsets, stride and bindings independently reviewed for this target.
// src: RTTI identifies BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>; BSFixedString destructor is in official symbols.
// Reference: FNV hkfreelistallocator.cpp reverse destruction. This is a sparse ABI view; large tail offsets are measured from the target, not filler arrays.
class BSFixedString {void* value;public:~BSFixedString();};
struct StringEntry {BSFixedString name;unsigned __int64 field8,field10,field18;};
struct BSResource_EntryDBBase;
struct Drain {void BSResource_EntryBucketQueue_Process_BSStaticTriShapeDB(BSResource_EntryDBBase**);};
struct Embedded {void* field0;void BSResource_REntryCache_Clear_BSStaticTriShapeDB();};
struct BSResource_EntryDBBase {
unsigned __int64 pRootLocation;
unsigned __int64 field8;
unsigned __int64 field10;
unsigned __int64 field18;
unsigned __int64 field20;
unsigned __int64 field28;
unsigned __int64 field30;
unsigned __int64 field38;
unsigned __int64 field40;
unsigned __int64 field48;
unsigned __int64 field50;
unsigned __int64 field58;
unsigned __int64 field60;
unsigned __int64 field68;
unsigned __int64 field70;
unsigned __int64 field78;
Embedded field80;void* ECache_ppTable;
void BSResource_EntryDBBase_EmptyLoadQueue_BSStaticTriShapeDB();
Drain& Drains(){return *reinterpret_cast<Drain*>(reinterpret_cast<char*>(this)+0x240600);}
StringEntry* StringEnd(){return reinterpret_cast<StringEntry*>(reinterpret_cast<char*>(this)+0x240518);}
};
void BSResource_DAP_Deallocate(void*);void BSResource_IEntryDB_dtor(void*);
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern const unsigned char BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_vftable[];
namespace BSStaticTriShapeDB {struct DBTraits;}
namespace BSResource {template<class Traits>struct EntryDB {const void* vtable;
unsigned __int64 field8;
unsigned __int64 field10;
unsigned __int64 field18;
unsigned __int64 field20;
unsigned __int64 field28;
unsigned __int64 field30;
unsigned __int64 field38;
unsigned __int64 field40;
unsigned __int64 field48;
unsigned __int64 field50;
unsigned __int64 field58;
unsigned __int64 field60;
unsigned __int64 field68;
unsigned __int64 field70;
unsigned __int64 field78;
unsigned __int64 field80;
unsigned __int64 field88;
unsigned __int64 field90;
unsigned __int64 field98;
unsigned __int64 fielda0;
unsigned __int64 fielda8;
unsigned __int64 fieldb0;
unsigned __int64 fieldb8;
unsigned __int64 fieldc0;
unsigned __int64 fieldc8;
unsigned __int64 fieldd0;
unsigned __int64 fieldd8;
unsigned __int64 fielde0;
unsigned __int64 fielde8;
unsigned __int64 fieldf0;
unsigned __int64 fieldf8;
BSResource_EntryDBBase pool;~EntryDB();};}
template<>BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>::~EntryDB(){vtable=BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_vftable;{BSResource_EntryDBBase* current=&pool;current->BSResource_EntryDBBase_EmptyLoadQueue_BSStaticTriShapeDB();BSResource_EntryDBBase* context=current;for(unsigned __int64 i=512;i;--i)current->Drains().BSResource_EntryBucketQueue_Process_BSStaticTriShapeDB(&context);BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB=0;StringEntry* end=current->StringEnd();for(int i=16383;i>=0;--i)(--end)->name.~BSFixedString();current->field80.BSResource_REntryCache_Clear_BSStaticTriShapeDB();BSResource_DAP_Deallocate(current->ECache_ppTable);}BSResource_IEntryDB_dtor(this);}
}   // namespace ns_BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_dtor

// @f4 0x141c878d0  bsresource/BSResourceEntryDB.h:488
namespace ns_BSResource_EntryDBBase_dtor_BSStaticTriShapeDB {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSResource_REntryCache_Clear_BSStaticTriShapeDB(void* self);
extern "C" void BSResource_DAP_Deallocate(void* self);

extern "C" void BSResource_EntryDBBase_dtor_BSStaticTriShapeDB(void* self)
{
    uint8_t* p = static_cast<uint8_t*>(self);
    int edi = 0x3FFF;
    uint8_t* rbx = p + 0x240518;
    do {
        rbx -= 0x20;
        BSFixedString_dtor(rbx);
        --edi;
    } while (edi >= 0);
    BSResource_REntryCache_Clear_BSStaticTriShapeDB(p + 0x80);
    void* rcx = *reinterpret_cast<void**>(p + 0x88);
    BSResource_DAP_Deallocate(rcx);
}
}   // namespace ns_BSResource_EntryDBBase_dtor_BSStaticTriShapeDB

// @f4 0x141c87960  bsresource/bsresourceentrycache.h:346
namespace ns_BSResource_REntryCache_dtor_BSStaticTriShapeDB {
class BSResource_REntryCache {
public:
    uint8_t pad0[0x8];
    void* ppTable;
};

void BSResource_REntryCache_Clear_BSStaticTriShapeDB(BSResource_REntryCache* object);
void BSResource_DAP_Deallocate(void* unk8);

void BSResource_REntryCache_dtor_BSStaticTriShapeDB(BSResource_REntryCache* object)
{
    BSResource_REntryCache_Clear_BSStaticTriShapeDB(object);
    BSResource_DAP_Deallocate(object->ppTable);
}
}   // namespace ns_BSResource_REntryCache_dtor_BSStaticTriShapeDB

// @f4 0x141c87980  bsresource/bsresourcestreamer.h:449
namespace ns_BSResource_Streamer_dtor_BSStaticTriShapeDB {
void BSFixedString_dtor(void* string);

struct Entry {
    char name[0x20];
};

struct Table {
    char unk00[0x1c0418];
    Entry entries[0x4000];  // 1c0418
};

// src: reasoned; releases the name of every entry, last first (an array destructor). Name unknown.
void BSResource_Streamer_dtor_BSStaticTriShapeDB(Table* table)
{
    int i = 0x3fff;
    Entry* entry = table->entries + 0x4000;
    for (; i >= 0; --i) {
        --entry;
        BSFixedString_dtor(entry);
    }
}
}   // namespace ns_BSResource_Streamer_dtor_BSStaticTriShapeDB

// @f4 0x141c879c0  bsmain/BSStaticTriShapeDB.cpp:510
namespace ns_BSStaticTriShapeDB_CsgStream_dtor {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION* section);

class HeapManager;
extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void MemoryManager_Deallocate(HeapManager* heap, void* memory, bool aligned);

extern const void* BSStaticTriShapeDB_CsgStream_vftable[];  // BSStaticTriShapeDB::CsgStream vtable
extern const void* BSResource_StreamBase_vftable[];  // BSResource::StreamBase vtable

namespace BSResource
{
    class StreamBase
    {
    public:
        virtual ~StreamBase();

        uint32_t uiTotalSize;
        uint32_t uiFlags;  // reference count in the bits above 0xFFF

        void DecRef()
        {
            long current = static_cast<long>(uiFlags);
            long expected;
            long desired;
            do {
                expected = current;
                desired = current - 0x1000;
                current = _InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), desired, expected);
            } while (current != expected);
            if ((desired & 0xFFFFF000) == 0)
                delete this;
        }
    };
}

struct CriticalSectionStorage
{
    void* CriticalSection_DebugInfo;
    long CriticalSection_LockCount;
    long CriticalSection_RecursionCount;
    void* CriticalSection_OwningThread;
    void* CriticalSection_LockSemaphore;
    uint64_t CriticalSection_SpinCount;
};

struct StreamName
{
    void BSBTreeFile_PageInfoTable_dtor();
};

struct CsgStream
{
    const void* const* vtable;
    uint32_t uiTotalSize;
    uint32_t uiFlags;
    CriticalSectionStorage CacheProt;
    uint64_t unk38;
    void* pMemoryRoot;
    StreamName name;
    uint64_t PageCache_pLRU;
    uint64_t PageCache_ppTable;
    uint64_t PageCache_pInfoA;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t PageCache_pMemory;
    uint64_t unk80;
    BSResource::StreamBase* Source;
    void* pEntries;

    void BSStaticTriShapeDB_CsgStream_dtor();
};

static void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

void CsgStream::BSStaticTriShapeDB_CsgStream_dtor()
{
    vtable = BSStaticTriShapeDB_CsgStream_vftable;
    FreeMemory(pEntries);
    FreeMemory(pMemoryRoot);
    BSResource::StreamBase* stream = Source;
    if (stream)
        stream->DecRef();
    name.BSBTreeFile_PageInfoTable_dtor();
    DeleteCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(&CacheProt));
    vtable = BSResource_StreamBase_vftable;
}
}   // namespace ns_BSStaticTriShapeDB_CsgStream_dtor

// @f4 0x141c87bc0  bsmain/BSStaticTriShapeDB.cpp:403
namespace ns_BSStaticTriShapeDB_Manager_dtor {
struct ManagerDispatch;
struct RegistryIndex;
struct RegistryStorage;

struct Manager {
    const ManagerDispatch* dispatch;
    uint32_t registrationState;
    unsigned char registryIndexState[0x2c];

    void BSStaticTriShapeDB_Manager_dtor();
};

extern Manager* BSTSingletonSDMBase_pinstanceS_BSStaticTriShapeDB_Manager;
extern const ManagerDispatch BSStaticTriShapeDB_Manager_vftable;
extern const ManagerDispatch BSTEventSink_BSResource_Archive2_ClearRegistryEvent_vftable;

void BSBTreeFile_MemoryPager_dtor(RegistryIndex* index);
void BSTEventSource_BSStaticTriShapeDB_PSGRegisteredEvent_dtor(RegistryStorage* storage);

void Manager::BSStaticTriShapeDB_Manager_dtor()
{
    dispatch = &BSStaticTriShapeDB_Manager_vftable;
    BSTEventSource_BSStaticTriShapeDB_PSGRegisteredEvent_dtor(reinterpret_cast<RegistryStorage*>(this + 1));
    BSBTreeFile_MemoryPager_dtor(reinterpret_cast<RegistryIndex*>(registryIndexState));
    BSTSingletonSDMBase_pinstanceS_BSStaticTriShapeDB_Manager = 0;
    dispatch = &BSTEventSink_BSResource_Archive2_ClearRegistryEvent_vftable;
}
}   // namespace ns_BSStaticTriShapeDB_Manager_dtor

// @f4 0x141c87c40  bsmain/BSStaticTriShapeDB.cpp:427
namespace ns_BSStaticTriShapeDB_Reader_dtor {

extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);

struct BSStaticTriShapeDB_Index {
    uint8_t unk00[0x20];
    BSReadWriteLock Lock;
};

struct Stream {
    virtual ~Stream();
    uint32_t uiTotalSize;
    int32_t uiFlags;
};

struct Entry10 {
    void* ptr00;
    void* ptr08;
};

struct BSStaticTriShapeDB_Reader {
    uint8_t unk00[0x8];
    Entry10 entries[2];
    uint8_t unk28[8];
    uint32_t uiPosA[3];
    uint32_t uiDepth;
    uint8_t unk40[0x10];
    Stream* E_Stream;
    uint8_t unk58[0x10];
    BSStaticTriShapeDB_Index* pIndex;
};

// src: PC_PDB_2019 0x141c87c40
void LocalFn(BSStaticTriShapeDB_Reader* self) {
    uint32_t n = self->uiDepth;
    if (n != 0) {
        uint32_t i = n - 1;
        do {
            self->entries[i].ptr00 = nullptr;
            self->uiPosA[i] = 0;
        } while (i-- != 0);
        self->uiDepth = 0;
    }

    BSReadWriteLock_UnlockRead(&self->pIndex->Lock);

    Stream* ref = self->E_Stream;
    if (ref) {
        int32_t cur = ref->uiFlags;
        int32_t oldVal, newVal;
        do {
            oldVal = cur;
            newVal = oldVal - 0x1000;
            cur = _InterlockedCompareExchange((long*)&ref->uiFlags, newVal, oldVal);
        } while (cur != oldVal);
        if ((newVal & 0xfffff000) == 0) {
            delete ref;
        }
    }
}
}   // namespace ns_BSStaticTriShapeDB_Reader_dtor

// @f4 0x141c87ce0  bsmain/BSStaticTriShapeDB.cpp:441
namespace ns_BSStaticTriShapeDB_Writer_dtor {

struct BSStaticTriShapeDB_Index {
    uint8_t unk00[0x20];
    BSReadWriteLock Lock;
};

struct Stream {
    virtual void DeleteThis(uint32_t freeMem);
    uint32_t uiTotalSize;
    volatile long uiFlags;

    void DecRef() {
        long cur = uiFlags;
        long prev;
        long next;
        do {
            prev = cur;
            next = cur - 0x1000;
            cur = _InterlockedCompareExchange(&uiFlags, next, prev);
        } while (cur != prev);
        if ((next & 0xfffff000u) == 0) {
            DeleteThis(1);
        }
    }
};

struct Pair {
    uint64_t a;
    uint64_t b;
};

struct BSStaticTriShapeDB_Writer {
    uint8_t unk00[8];
    Pair arr[2];
    uint8_t unk28[8];
    uint32_t uiPosA[3];
    uint32_t uiDepth;
    uint8_t unk40[0x10];
    Stream* E_Stream;
    uint8_t unk58[0x10];
    BSStaticTriShapeDB_Index* pIndex;

    void Fn();
};

void BSStaticTriShapeDB_Writer::Fn() {
    if (uiDepth != 0) {
        uint32_t i = uiDepth - 1;
        do {
            arr[i].a = 0;
            uiPosA[i] = 0;
        } while (i-- != 0);
        uiDepth = 0;
    }
    pIndex->Lock.UnlockWrite();
    if (E_Stream) {
        E_Stream->DecRef();
    }
}
}   // namespace ns_BSStaticTriShapeDB_Writer_dtor

// @f4 0x141c87d90  bsresource/BSResourceEntryDB.h:353
namespace ns_BSResource_RHandleType_operator_assign_BSStaticTriShapeDB {
namespace BSStaticTriShapeDB {
    struct CpuBuffer;
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase;

    template <class T, class A> class Entry {};

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* head;
        void* tail;
        uint32_t count;
        void Push(T* apEntry);
    };

    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        RHandleType& operator=(T* apRhs);
    };
}

typedef BSResource::Entry<BSStaticTriShapeDB::CpuBuffer*, BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits, BSResource::EntryDB<BSStaticTriShapeDB::DBTraits> >::CArgs> CpuBufferEntry;

namespace BSResource {
    template <> class EntryDB<BSStaticTriShapeDB::DBTraits> {
    public:
        uint8_t unk000[0x240700];
        EntryQueue<CpuBufferEntry> aQueues[512];
        uint32_t uiQueueIndex;
    };
}

extern "C" BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

// src: PC_PDB_2019 0x141c87d90
template <>
BSResource::RHandleType<CpuBufferEntry, BSResource::EntryDB<BSStaticTriShapeDB::DBTraits> >&
BSResource::RHandleType<CpuBufferEntry, BSResource::EntryDB<BSStaticTriShapeDB::DBTraits> >::operator=(CpuBufferEntry* apRhs) {
    CpuBufferEntry* pOld = this->pEntry;
    if (apRhs != pOld) {
        this->pEntry = apRhs;
        if (pOld) {
            BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>* pDB = BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
            if (BSResource::EntryDBBaseUtil::ReleaseEntryAction((BSResource::EntryBase*)pOld)) {
                // The ring slot before the current one; kept as add/and like the shipped code.
                const uint64_t& ruiPrev = pDB->uiQueueIndex + 511;
                pDB->aQueues[ruiPrev & 511].Push(pOld);
            }
        }
    }
    return *this;
}
}   // namespace ns_BSResource_RHandleType_operator_assign_BSStaticTriShapeDB

// @f4 0x141c87e10  bsmain/BSStaticTriShapeDB.h:315
namespace ns_BSStaticTriShapeDB_Builder_BTEntry_operator_assign {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

struct BSStaticTriShapeDB_Builder_BTEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t Value_pList;
    uint32_t Value_Count;
};

extern "C" BSStaticTriShapeDB_Builder_BTEntry* BSStaticTriShapeDB_Builder_BTEntry_operator_assign(BSStaticTriShapeDB_Builder_BTEntry* self, BSStaticTriShapeDB_Builder_BTEntry* aRhs)
{
    memcpy_s(self, 0x14, aRhs, 0x14);
    self->Value_pList = aRhs->Value_pList;
    self->Value_Count = aRhs->Value_Count;
    return self;
}
}   // namespace ns_BSStaticTriShapeDB_Builder_BTEntry_operator_assign

// @f4 0x141c87e60  bsmain/BSStaticTriShapeDB.cpp:245
namespace ns_BSStaticTriShapeDB_Index_Entry_operator_assign {
struct Arg1;
struct BSStaticTriShapeDB_Index_Entry;

struct Member10_Arg1
{
	char pPtr[0x8];
};

struct Arg1
{
	unsigned int NameID_uiFile;
	unsigned int NameID_uiExt;
	unsigned int NameID_uiDir;
	unsigned int BaseOffset;
	Member10_Arg1 Stream;
	unsigned __int64 VertexDesc;
	unsigned int VertexCount;
	unsigned int IndexCount;
};

struct BSStaticTriShapeDB_Index_Entry
{
	unsigned int NameID_uiFile;
	unsigned int NameID_uiExt;
	unsigned int NameID_uiDir;
	unsigned int BaseOffset;
	Member10_Object Stream;
	unsigned __int64 VertexDesc;
	unsigned int VertexCount;
	unsigned int IndexCount;
};

void BSTSmartPointer_operator_assign_BSResource_TESDataHandler(void*, void*, unsigned __int64);

BSStaticTriShapeDB_Index_Entry* BSStaticTriShapeDB_Index_Entry_operator_assign(BSStaticTriShapeDB_Index_Entry* apThis, Arg1* arRhs)
{
	apThis->NameID_uiDir = arRhs->NameID_uiDir;
	unsigned __int64 v0 = ((unsigned __int64)arRhs->NameID_uiExt << 0x20) | (unsigned __int64)arRhs->NameID_uiFile;
	apThis->NameID_uiFile = (unsigned int)(v0);
	apThis->NameID_uiExt = (unsigned int)(v0 >> 0x20);
	BSTSmartPointer_operator_assign_BSResource_TESDataHandler(&apThis->Stream, &arRhs->Stream, v0 >> 0x20);
	apThis->BaseOffset = arRhs->BaseOffset;
	apThis->VertexDesc = arRhs->VertexDesc;
	apThis->VertexCount = arRhs->VertexCount;
	apThis->IndexCount = arRhs->IndexCount;
	return apThis;
}
}   // namespace ns_BSStaticTriShapeDB_Index_Entry_operator_assign

// @f4 0x141c87ed0  bscore/bstbtree.h:144
namespace ns_BSTBTreePolicy_EntryAccum_operator_assign_BSSHA1 {
extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

struct BSTBTreePolicy_EntryAccum {
    uint64_t unk00;
    uint64_t original;
    uint64_t klass;
    uint64_t Entry_Value_pList;
    uint32_t Entry_Value_Count;
    uint32_t unk24;
    uint64_t pNode;
};

extern "C" BSTBTreePolicy_EntryAccum* BSTBTreePolicy_EntryAccum_operator_assign_BSSHA1(BSTBTreePolicy_EntryAccum* self, BSTBTreePolicy_EntryAccum* arRhs)
{
    memcpy_s(self, 0x14, arRhs, 0x14);
    self->Entry_Value_pList = arRhs->Entry_Value_pList;
    self->Entry_Value_Count = arRhs->Entry_Value_Count;
    self->pNode = arRhs->pNode;
    return self;
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_operator_assign_BSSHA1

// @f4 0x141c87f60  bscore/BSSHA1.h:33
extern "C" {
    size_t __imp_memcpy_s(void* dest, size_t destSize, const void* src, size_t count);
}

extern "C" {
    void* imp_memcpy_s[];
}

void* BSSHA1_Value_operator_assign(void* param_rcx, void* aRhs) {
    void* dest = param_rcx;
    void* src = aRhs;
    uint32_t count = 0x14;
    uint32_t destSize = 0x14;

    auto memcpy_s_ptr = reinterpret_cast<size_t (*)(void*, size_t, const void*, size_t)>(imp_memcpy_s[0]);
    memcpy_s_ptr(dest, destSize, src, count);

    return param_rcx;
}

// @f4 0x141c881b0  bscore/BSSHA1.h:44
namespace ns_BSSHA1_Value_operator_le {
extern "C" int __cdecl memcmp(const void* a, const void* b, unsigned long long size);

// src: reasoned; true when the 20-byte key a orders at or before b. Name unknown.
bool BSSHA1_Value_operator_le(const void* a, const void* aRhs)
{
    return memcmp(a, aRhs, 0x14) <= 0;
}
}   // namespace ns_BSSHA1_Value_operator_le

// @f4 0x141c881d0  bscore/BSSHA1.h:42
namespace ns_BSSHA1_Value_operator_gt {
extern "C" int __cdecl memcmp(const void* a, const void* b, unsigned long long size);

// src: reasoned; true when the 20-byte key a orders after b. Name unknown.
bool BSSHA1_Value_operator_gt(const void* a, const void* aRhs)
{
    return memcmp(a, aRhs, 0x14) > 0;
}
}   // namespace ns_BSSHA1_Value_operator_gt

// @f4 0x141c88268
namespace ns_BSQueuedResourceCollection_vector_deleting_dtor_BSStaticTriShapeDB {

// src: RTTI, secondary base of BSQueuedResourceCollection
namespace BSResource {
    class IEntryDB {
    public:
        class PostFlushNotify {
        public:
            virtual ~PostFlushNotify();
        };
    };

    template <class Traits> class EntryDB;
}

namespace BSStaticTriShapeDB {
    struct DBTraits;
}

// src: RTTI, PostFlushNotify destructor override
// src: PC_PDB_2019 0x141c88280
template <class Database, unsigned int Count>
class BSQueuedResourceCollection : public QueuedFile, public BSResource::IEntryDB::PostFlushNotify {
public:
    BSQueuedResourceCollection() {}
    virtual ~BSQueuedResourceCollection();
};

static_assert(sizeof(QueuedFile) == 0x60, "PostFlushNotify must follow QueuedFile");
template BSQueuedResourceCollection<BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>, 2>::BSQueuedResourceCollection();
}   // namespace ns_BSQueuedResourceCollection_vector_deleting_dtor_BSStaticTriShapeDB

// @f4 0x141c88274
namespace ns_BSStaticTriShapeDB_QueuedHandles_vector_deleting_dtor {
namespace BSStaticTriShapeDB {

struct QueuedHandlesPrimaryBase {
    virtual ~QueuedHandlesPrimaryBase();
    char pad[0x58];
};

struct QueuedHandlesSecondaryBase {
    virtual ~QueuedHandlesSecondaryBase();
};

class QueuedHandles : public QueuedHandlesPrimaryBase, public QueuedHandlesSecondaryBase {
public:
    // src: RTTI 0x141c88274
    virtual ~QueuedHandles();
};

} // namespace BSStaticTriShapeDB

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<BSStaticTriShapeDB::QueuedHandles>();
}   // namespace ns_BSStaticTriShapeDB_QueuedHandles_vector_deleting_dtor

// @f4 0x141c88280
namespace ns_BSQueuedResourceCollection_scalar_deleting_dtor_BSStaticTriShapeDB {
// src: PC_PDB_2019 0x141c88280
// BSQueuedResourceCollection<BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>,2>::`scalar deleting destructor'

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* allocator, int* lockState) throw();
void MemoryManager_Deallocate(void* allocator, void* block, bool aligned) throw();
void BSTArray_Clear_BSStaticTriShapeDB(void* state, bool flag) throw();
void BSTArrayBase_dtor(void* array) throw();
void BSResource_IEntryDB_PostFlushNotify_dtor(void* subObject) throw();
void QueuedFile_dtor(void* object) throw();

// src: RTTI QueuedFile
struct QueuedFile {
    ~QueuedFile() throw() { QueuedFile_dtor(this); }
    void* vtable;
    uint64_t iKey;
    uint64_t pLeft;
    uint64_t pRight;
    uint64_t ppRoot;
    uint64_t uiParentAndBlack;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t spParent_m_pObject;
    uint64_t pChildren;
    uint64_t unk58;
};

// src: RTTI BSResource::IEntryDB::PostFlushNotify
struct PostFlushNotify {
    ~PostFlushNotify() throw() { BSResource_IEntryDB_PostFlushNotify_dtor(this); }
    void* vtable;
    uint64_t unk08;
    uint64_t pNext;
    uint64_t unk18;
    uint64_t unk20;
};

// src: PC_PDB_2019 HandlesA
struct BSTArray {
    ~BSTArray() throw() {
        BSTArray_Clear_BSStaticTriShapeDB(this, true);
        BSTArrayBase_dtor(&count);
    }
    uint64_t slot00;
    uint64_t HandleA_pBuffer;
    uint64_t slot10;
    uint64_t slot18;
    uint64_t slot20;
    uint64_t slot28;
    uint64_t slot30;
    uint32_t count;
};

// // src: PC_PDB_2019 0x141c88280
struct QueuedCollection : QueuedFile, PostFlushNotify {
    __forceinline ~QueuedCollection() throw() {}
    BSTArray HandlesA;
    uint32_t BusyList;
};

static inline void HeapFree(void* block) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

// Destroys the queued collection and, when asked, returns its memory to the heap.
QueuedCollection* BSQueuedResourceCollection_scalar_deleting_dtor_BSStaticTriShapeDB(QueuedCollection* self, unsigned int flags) {
    self->~QueuedCollection();
    if (flags & 1)
        HeapFree(self);
    return self;
}
}   // namespace ns_BSQueuedResourceCollection_scalar_deleting_dtor_BSStaticTriShapeDB

// @f4 0x141c88310
namespace ns_BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_scalar_deleting_dtor {
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_dtor(void *thisPtr);
extern void MemoryManager_UpdateInitState(void *cbuffer, void *fence);
extern void MemoryManager_Deallocate(void *cbuffer, void *ptr, int param);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

// Scalar deleting destructor for BSResource::EntryDB<BSStaticTriShapeDB::DBTraits> // src: PDB 1.10.155
void *__fastcall BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_scalar_deleting_dtor(void *thisPtr, int flags)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_dtor(thisPtr);
	if (flags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
		{
			MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		}
		MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, thisPtr, 0);
	}
	return thisPtr;
}
}   // namespace ns_BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_scalar_deleting_dtor

// @f4 0x141c88370
namespace ns_BSStaticTriShapeDB_Builder_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSStaticTriShapeDB_Builder_dtor(void*, int);

void* BSStaticTriShapeDB_Builder_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSStaticTriShapeDB_Builder_dtor(apArg1, apArg2);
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
}   // namespace ns_BSStaticTriShapeDB_Builder_scalar_deleting_dtor

// @f4 0x141c883d0
namespace ns_BSStaticTriShapeDB_CpuBuffer_scalar_deleting_dtor {
struct CpuBuffer;

struct CpuBuffer
{
    uint8_t pad0[0x10];
    void* pParent; // +0x10
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSStaticTriShapeDB_DecRef(void*, int);

void* BSStaticTriShapeDB_CpuBuffer_scalar_deleting_dtor(CpuBuffer* apArg1, int apArg2)
{
    if (apArg1->pParent != 0)
    {
        BSStaticTriShapeDB_DecRef(apArg1->pParent, apArg2);
    }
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
}   // namespace ns_BSStaticTriShapeDB_CpuBuffer_scalar_deleting_dtor

// @f4 0x141c88430
namespace ns_BSStaticTriShapeDB_CsgStream_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSStaticTriShapeDB_CsgStream_dtor(void*, int);

void* BSStaticTriShapeDB_CsgStream_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSStaticTriShapeDB_CsgStream_dtor(apArg1, apArg2);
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
}   // namespace ns_BSStaticTriShapeDB_CsgStream_scalar_deleting_dtor

// @f4 0x141c88490
namespace ns_BSStaticTriShapeDB_Index_Entry_scalar_deleting_dtor {
extern "C" int32_t MemoryManager_Instance_uiinitFence;   // global memory-manager init state (2 == initialized)
extern "C" char   MemoryManager_Instance_cbuffer[];  // the global memory manager object itself

void MemoryManager_UpdateInitState(void* manager, int32_t* state);        // lazy manager init/guard
void MemoryManager_Deallocate(void* manager, void* block, bool flag);// manager free/deallocate

// The object held at +0x10 of the owner: vtable at +0, packed refcount at +0xc.
struct Stream {
    virtual ~Stream();   // vtable slot 0, 32-bit arg
    uint32_t uiTotalSize;                     // +0x08
    volatile long uiFlags;                // +0x0c : high 20 bits = strong refs, low 12 = flags/weak
};
struct Entry {
    uint64_t  unk00, unk08;   // +0x00, +0x08
    Stream*  counter;       // +0x10
};

// returns `this`  (rax = rbx)
Entry* BSStaticTriShapeDB_Index_Entry_scalar_deleting_dtor(Entry* self, uint32_t flags)
{
    // +0x000a..0x0016: rbx=self; rcx=[self+0x10]; edi=flags(32-bit!); null-check ref target
    Stream* c = self->counter;
    if (c)
    {
        // +0x0018..0x0033: CAS retry loop.  Crucially, the *return* of the CAS
        // is stored in `current` and compared to the comparand `oldCount`
        // (do/while form). That is what makes MSVC emit `cmp eax,r8d; jne`
        // instead of folding to the cmpxchg ZF.
        uint32_t current  = c->uiFlags;      // mov eax,[rcx+0xc]; nop (loop alignment)
        uint32_t oldCount, newCount;
        do {
            oldCount = current;                                   // mov r8d,eax
            newCount = oldCount - 0x1000u;                        // lea r9d,[rax-0x1000]
            current = (uint32_t)_InterlockedCompareExchange(
                (long*)&c->uiFlags, (long)newCount, (long)oldCount); // lock cmpxchg; eax = actual
        } while (current != oldCount);                            // cmp eax,r8d; jne

        // +0x0035..0x003c: high 20 bits of the NEW count are zero -> last strong ref gone
        if ((newCount & 0xfffff000u) == 0)
            delete c;                  // +0x003e..0x0046: mov rax,[rcx]; mov edx,1; call [rax]
    }

    // +0x0048..0x004c: bit 0 of the 32-bit flags argument
    if (flags & 1)
    {
        // +0x004e..0x0065: lazy one-time init of the global manager
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        // +0x006a..0x0077: free `this` from that manager (r8d=0 => third arg false)
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;                           // +0x007c: mov rax,rbx
}
}   // namespace ns_BSStaticTriShapeDB_Index_Entry_scalar_deleting_dtor

// @f4 0x141c88520
namespace ns_BSQueuedResourceCollection_HandleEntry_scalar_deleting_dtor_BSStaticTriShapeDB {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSQueuedResourceCollection_HandleEntry_dtor_BSStaticTriShapeDB(void*, int);

void* BSQueuedResourceCollection_HandleEntry_scalar_deleting_dtor_BSStaticTriShapeDB(void* apArg1, int apArg2)
{
    BSQueuedResourceCollection_HandleEntry_dtor_BSStaticTriShapeDB(apArg1, apArg2);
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
}   // namespace ns_BSQueuedResourceCollection_HandleEntry_scalar_deleting_dtor_BSStaticTriShapeDB

// @f4 0x141c88580
namespace ns_BSStaticTriShapeDB_Manager_scalar_deleting_dtor {
struct Manager;

struct Manager
{
    void* m0; // +0x0
    uint8_t pad8[0x4];
    unsigned char mc; // +0xc
    uint8_t padd[0x2b];
    unsigned char PSGRegisteredSource[0x58]; // +0x38
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSTEventSink_BSResource_Archive2_ClearRegistryEvent_vftable[];
extern unsigned char BSStaticTriShapeDB_Manager_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_BSStaticTriShapeDB_Manager;
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSBTreeFile_MemoryPager_dtor(void*);
void* BSTEventSource_BSStaticTriShapeDB_PSGRegisteredEvent_dtor(void*, int);

void* BSStaticTriShapeDB_Manager_scalar_deleting_dtor(Manager* apArg1, int apArg2)
{
    apArg1->m0 = BSStaticTriShapeDB_Manager_vftable;
    BSTEventSource_BSStaticTriShapeDB_PSGRegisteredEvent_dtor(apArg1->PSGRegisteredSource, apArg2);
    BSBTreeFile_MemoryPager_dtor(&apArg1->mc);
    BSTSingletonSDMBase_pinstanceS_BSStaticTriShapeDB_Manager = 0;
    apArg1->m0 = BSTEventSink_BSResource_Archive2_ClearRegistryEvent_vftable;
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
}   // namespace ns_BSStaticTriShapeDB_Manager_scalar_deleting_dtor

// @f4 0x141c88610
namespace ns_BSStaticTriShapeDB_QueuedHandles_scalar_deleting_dtor {
// The queue's vtables (primary, then the lock base's).  src: RTTI BSStaticTriShapeDB::QueuedHandles
extern void* BSStaticTriShapeDB_QueuedHandles_vftable_QueuedFile[];
extern void* BSStaticTriShapeDB_QueuedHandles_vftable_BSResource[];

struct QueueBase;
struct LockBase;
struct HandleArray;
struct ArrayBase;
void QueuedFile_dtor(QueueBase* base) throw();
void BSResource_IEntryDB_PostFlushNotify_dtor(LockBase* lock) throw();
void BSTArray_Clear_BSStaticTriShapeDB(HandleArray* array, bool freeMemory) throw();
void BSTArrayBase_dtor(ArrayBase* base) throw();

// The engine's heap.  src: reasoned name
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned) throw();

// src: RTTI QueuedFile
struct QueueBase {
    ~QueueBase() { QueuedFile_dtor(this); }
    void** vtable;
    char unknown008[0x58];
};

// src: reasoned name
struct LockBase {
    ~LockBase() { BSResource_IEntryDB_PostFlushNotify_dtor(this); }
    void** vtable;
    char unknown008[0x20];
};

// The count half of an array.  src: BSTArray.h note
struct ArrayBase {
    ~ArrayBase() { BSTArrayBase_dtor(this); }
    uint32_t size;
    char unknown004[4];
};

// The inline-storage half.  src: reasoned name
struct SmallAllocator {
    char unknown000[0x38];
};

// A small array of handles.  src: reasoned name
struct HandleArray {
    ~HandleArray() { BSTArray_Clear_BSStaticTriShapeDB(this, true); }
    SmallAllocator ExtendedBuffer;
    ArrayBase base;
};

// src: RTTI BSStaticTriShapeDB::QueuedHandles
struct QueuedHandles : QueueBase, LockBase {
    __forceinline ~QueuedHandles()
    {
        QueueBase::vtable = BSStaticTriShapeDB_QueuedHandles_vftable_QueuedFile;
        LockBase::vtable = BSStaticTriShapeDB_QueuedHandles_vftable_BSResource;
    }
    HandleArray HandlesA;
};

// Destroys the queue and, when asked, frees its memory.
QueuedHandles* BSStaticTriShapeDB_QueuedHandles_scalar_deleting_dtor(QueuedHandles* self, uint32_t flags)
{
    self->~QueuedHandles();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSStaticTriShapeDB_QueuedHandles_scalar_deleting_dtor

// @f4 0x141c88700  bsresource/bsresourceentrycache.h:562
namespace ns_BSResource_REntryCache_AcquireIfExist_BSStaticTriShapeDB {
static __forceinline long Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}

struct BSResource_REntryCache;

extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_AcquireIfExistImpl_BSStaticTriShapeDB(BSResource_REntryCache* self, void* arg);
}

struct BSResource_REntryCache {
    VolInt Ctrl;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = Ctrl.v & 0x7FFFFFFF;
        long prev = Cas(&Ctrl.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = Ctrl.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = Cas(&Ctrl.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock(void* arg);
};

void BSResource_REntryCache::WithReadLock(void* arID) {
    LockRead();
    BSResource_REntryCache_AcquireIfExistImpl_BSStaticTriShapeDB(this, arID);
    _InterlockedDecrement(&Ctrl.v);
}
}   // namespace ns_BSResource_REntryCache_AcquireIfExist_BSStaticTriShapeDB

// @f4 0x141c887b0  bsresource/bsresourceentrycache.h:296
namespace ns_BSResource_REntryCache_AcquireIfExistImpl_BSStaticTriShapeDB {
extern unsigned char BSResource_REntryCache_deadbeef_BSStaticTriShapeDB[];

// BSResource::REntryCache<...>::Search // src: PDB 1.10.155
void** BSResource_REntryCache_Search_BSStaticTriShapeDB(void* self, const void* arID, const void* tombstone);

// BSResource::ID: file, extension and directory identifiers. // src: PDB 1.10.155
struct ID
{
    uint64_t QFileAndExt() const { return (static_cast<uint64_t>(uiExt) << 32) | uiFile; }
    unsigned int uiFile;
    unsigned int uiExt;
    unsigned int uiDir;
    bool operator==(const ID& arID) const { return (QFileAndExt() == arID.QFileAndExt()) & (uiDir == arID.uiDir); }
};

// Common part of every resource entry. // src: PDB 1.10.155
struct BSResource_Entry
{
    ID NameID;
    volatile long Ctrl;
};

// BSResource::REntryCache<...>::AcquireIfExistImpl: look up an existing entry
// by resource ID and add a reference to it. // src: PDB 1.10.155
BSResource_Entry* BSResource_REntryCache_AcquireIfExistImpl_BSStaticTriShapeDB(void* self, const ID* arID)
{
    const ID* id = arID;
    void** slot = BSResource_REntryCache_Search_BSStaticTriShapeDB(self, id, BSResource_REntryCache_deadbeef_BSStaticTriShapeDB);
    if (slot == nullptr)
        return nullptr;

    BSResource_Entry* pentry = (BSResource_Entry*)*slot;
    if (pentry == nullptr || (void*)pentry == BSResource_REntryCache_deadbeef_BSStaticTriShapeDB)
        return nullptr;

    if (!(pentry->NameID == *id))
        return nullptr;

    _InterlockedIncrement(&pentry->Ctrl);
    _mm_mfence();
    return pentry;
}
}   // namespace ns_BSResource_REntryCache_AcquireIfExistImpl_BSStaticTriShapeDB

// @f4 0x141c88830  bsresource/bsresourceentrycache.h:92
namespace ns_BSResource_REntryCache_AcquireReadCtrl_BSStaticTriShapeDB {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

static inline long CompareExchange(volatile long* addr, volatile long& exchange, volatile long& comparand)
{
    return _InterlockedCompareExchange(addr, exchange, comparand);
}

void BSResource_REntryCache_AcquireReadCtrl_BSStaticTriShapeDB(volatile long* lock, BSSafeSleep* arSleeper)
{
    unsigned int oldCount = *lock;
    oldCount &= 0x7fffffff;
    for (;;)
    {
        long comparand = oldCount;
        long exchange = oldCount + 1;
        long prev = CompareExchange(lock, exchange, comparand);
        if (prev == oldCount)
        {
            break;
        }
        if (prev < 0)
        {
            uint32_t n = arSleeper->uiCounter;
            if (n < 10000)
            {
                arSleeper->uiCounter = n + 1;
                Sleep(0);
                oldCount = *lock;
            }
            else
            {
                Sleep(1);
                oldCount = *lock;
            }
        }
        else
        {
            oldCount = prev;
        }
        oldCount &= 0x7fffffff;
    }
}
}   // namespace ns_BSResource_REntryCache_AcquireReadCtrl_BSStaticTriShapeDB

// @f4 0x141c888c0  bsresource/bsresourceentrycache.h:167
namespace ns_BSResource_REntryCache_AcquireWriteCtrl_BSStaticTriShapeDB {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCounter;

	void Wait()
	{
		if (uiCounter < 10000)
		{
			++uiCounter;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

void BSResource_REntryCache_AcquireWriteCtrl_BSStaticTriShapeDB(Ctrl* apCtrl, BSSafeSleep& arSleeper)
{
	while (apCtrl->CompareExchange(0, 0x80000000) != 0)
		arSleeper.Wait();
	_mm_mfence();
}
}   // namespace ns_BSResource_REntryCache_AcquireWriteCtrl_BSStaticTriShapeDB

// @f4 0x141c88a50  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_PSGRegisteredEvent {
struct BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEvent;  // BSTEventSink<BSStaticTriShapeDB::PSGRegisteredEvent>

// BSTArray<BSTEventSink<BSStaticTriShapeDB::PSGRegisteredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEventPtrArray::Add(BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEvent**>(data)[iindex]) BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_Add_PSGRegisteredEvent

// @f4 0x141c88ab0  bscore/BSTArray.inl:602
namespace ns_BSTArray_Add_BSStaticTriShapeDB_48 {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48>> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// The allocator of a BSTSmallArray with room for 48 bytes in place: the top bit of the capacity word says the items
// are in the local buffer.  src: RTTI (BSTSmallArrayHeapAllocator)
struct Unknown_Allocator {
    uint32_t capacity;
    union {
        void* heapData;
        uint64_t localData[6];
    };
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48>>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_Allocator* allocator;
};


void BSFixedString_ctor_3(BSFixedString* field, BSFixedString* other) throw();

// An item of the array; moving it leaves the source empty.
struct Unknown_Item {
    Unknown_Item(Unknown_Item&& other)
    {
        unk00 = other.unk00;
        other.unk00 = nullptr;
        BSFixedString_ctor_3(&unk08, &other.unk08);
        unk10 = other.unk10;
        other.unk10 = 0xffffffff;
    }

    void* unk00;
    BSFixedString unk08;
    uint32_t unk10;
};

// A BSTSmallArray of 24-byte items.
class BSTArray {
public:
    Unknown_Item* Data()
    {
        void* items;
        if (ExtendedBuffer.capacity & 0x80000000) {
            items = &ExtendedBuffer.heapData;
        } else {
            items = ExtendedBuffer.heapData;
        }
        return static_cast<Unknown_Item*>(items);
    }

    uint32_t BSTArray_Add_BSStaticTriShapeDB(Unknown_Item& item);

    Unknown_Allocator ExtendedBuffer;
    BSTArrayBase base;
};

// Adds an item at the end, moving it in; returns its index.
uint32_t BSTArray::BSTArray_Add_BSStaticTriShapeDB(Unknown_Item& amValue)
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable;
    functor.allocator = &ExtendedBuffer;
    uint32_t iindex = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), ExtendedBuffer.capacity & 0x7fffffff, 24);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (Data() + iindex) Unknown_Item(static_cast<Unknown_Item&&>(amValue));
    return iindex;
}
}   // namespace ns_BSTArray_Add_BSStaticTriShapeDB_48

// @f4 0x141c88b60  bscore/BSTObjectArena.h:176
void* BSTObjectArena_Reserve_Builder(void*, void*);

int BSTObjectArena_Add_Builder(void* apArg1, void* arElem)
{
    void* result = BSTObjectArena_Reserve_Builder(apArg1, arElem);
    if (result != 0)
    {
        *(void**)result = *(void**)arElem;
    }
    int value = *(int*)((uint8_t*)apArg1 + 0x30);
    value--;
    return value;
}

// @f4 0x141c88b90  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_Add_CpuBuffer {
void** BSTObjectArena_Reserve_CpuBuffer(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_Add_CpuBuffer(PointerBlockPool* pool, void* const* arElem)
{
    void** slot = BSTObjectArena_Reserve_CpuBuffer(pool);
    if (slot)
        *slot = *arElem;
    return pool->count - 1;
}
}   // namespace ns_BSTObjectArena_Add_CpuBuffer

// @f4 0x141c88c00  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_PSGRegisteredEvent {
struct BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEvent;  // BSTEventSink<BSStaticTriShapeDB::PSGRegisteredEvent>

// BSTArray<BSTEventSink<BSStaticTriShapeDB::PSGRegisteredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_PSGRegisteredEvent

// @f4 0x141c88c40  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSStaticTriShapeDB_48 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x30>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_BSStaticTriShapeDB();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_BSStaticTriShapeDB()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x30> > functor(this);
    return AddUninitialized(functor, oldCapacity, 24);
}
}   // namespace ns_BSTArray_AddUninitialized_BSStaticTriShapeDB_48

// @f4 0x141c88c80  bscore/bstbtree.h:151
namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSSHA1 {
struct BTEntry
{
    uint8_t unk00[0x28];
};

struct BSTBTreePolicy_Node
{
    BTEntry Entries[20]; // 0x000
    void*          extras[1]; // 0x320
};

struct BSTBTreePolicy_EntryAccum
{
    void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSSHA1(const BSTBTreePolicy_Node* source, uint32_t index);

    BTEntry item;  // 0x00
    void*          pNode; // 0x28
};

// Copies the item at the index and the extra value that follows it.
void BSTBTreePolicy_EntryAccum::BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSSHA1(const BSTBTreePolicy_Node* apNode, uint32_t auiIndex)
{
    memcpy_s(&item, sizeof(item), &apNode->Entries[auiIndex], sizeof(item));
    pNode = apNode->extras[auiIndex + 1];
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSSHA1

// @f4 0x141c89100  bscore/BSTObjectArena.h:554
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->pCurrAddPos;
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
    return Cursor(owner != 0 ? container->pCurrHeadPos : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_Begin_CpuBuffer(Container* container, Cursor* result)
{
    *result = container->pCurrHeadPos == container->pCurrAddPos ? EmptyCursor(container) : FilledCursor(container);
    return result;
}

// @f4 0x141c89180  bsresource/BSResourceEntryDB.h:1227
namespace ns_BSResource_EntryDBBase_CancelEntry_BSStaticTriShapeDB {
struct Slot
{
    unsigned __int64 data;
};

struct ReleaseQueue {
    Slot Buckets[1536];
    volatile unsigned int uiStep; // src: PDB 1.10.155
};

struct EntryDBBase {
    char pad[0x240600];
    ReleaseQueue ReleaseQueue;
};

extern "C" int BSResource_EntryDBBaseUtil_TryFailEntryAction(void* apEntry); // src: PDB 1.10.155 (TryFailEntryAction)
extern "C" void BSResource_EntryQueue_Push_BSStaticTriShapeDB(void* apBucket, void* apEntry); // src: PDB 1.10.155 (EntryQueue::Push)

void BSResource_EntryDBBase_CancelEntry_BSStaticTriShapeDB(EntryDBBase* thisPtr, void* apEntry) // src: PC_PDB_2019 0x141c89180 (CancelEntry)
{
    if (BSResource_EntryDBBaseUtil_TryFailEntryAction(apEntry) == BSResource::EntryDBBaseUtil_TryFailAction::TFA_RELEASE)
    {
        ReleaseQueue* pQueue = &thisPtr->ReleaseQueue;
        unsigned __int64 uiIndex = pQueue->uiStep + 511;
        uiIndex &= 511;
        BSResource_EntryQueue_Push_BSStaticTriShapeDB(&pQueue->Buckets[uiIndex * 3], apEntry);
    }
}
}   // namespace ns_BSResource_EntryDBBase_CancelEntry_BSStaticTriShapeDB

// @f4 0x141c891e0  bsresource/BSResourceEntryDB.h:1688
namespace ns_BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_CancelLoads {
struct Object;

struct Object
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

void BSResource_EntryDBBase_EmptyLoadQueue_BSStaticTriShapeDB(void*);

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_CancelLoads(Object* apArg1)
{
    BSResource_EntryDBBase_EmptyLoadQueue_BSStaticTriShapeDB(&apArg1->m100);
}
}   // namespace ns_BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_CancelLoads

// @f4 0x141c891f0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_PSGRegisteredEvent {
struct BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEvent;  // BSTEventSink<BSStaticTriShapeDB::PSGRegisteredEvent>

// BSTArray<BSTEventSink<BSStaticTriShapeDB::PSGRegisteredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_PSGRegisteredEvent

// @f4 0x141c89300  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_Builder {
struct BSTObjectArena_Page {
    uint64_t cBuffer[1024];
    BSTObjectArena_Page* pNext;
};

struct BSTObjectArena {
    BSTObjectArena_Page* pHead;
    BSTObjectArena_Page** ppTail;
    BSTObjectArena_Page* pCurr;
    BSTObjectArena_Page* pAvail;
    uint64_t* pCurrAddPos;
    uint64_t* pCurrHeadPos;
    uint32_t Size;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(BSTObjectArena* queue, BSTObjectArena_Page* page);

inline void BSTObjectArena::ReleaseHeadPage(bool freeMem) {
    BSTObjectArena_Page* next = pHead->pNext;
    if (pHead == pCurr) {
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
        ppTail = &pHead;
        pCurr = 0;
    } else {
        pCurrHeadPos = next->cBuffer;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, pHead);
    } else {
        pHead->pNext = pAvail;
        pAvail = pHead;
    }
    pHead = next;
}

// src: reasoned name (clear POD paged queue entries and optionally release page pool)
void ClearPagedQueue(BSTObjectArena* q, bool abFreeMemory) {
    while (q->Size != 0) {
        ++q->pCurrHeadPos;
        if (q->pCurrHeadPos >= q->pHead->cBuffer + 1024) {
            q->ReleaseHeadPage(abFreeMemory);
        }
        --q->Size;
    }
    while (q->pHead != 0) {
        q->ReleaseHeadPage(abFreeMemory);
    }
    q->pCurr = 0;
    q->pCurrAddPos = 0;
    q->pCurrHeadPos = 0;
    q->ppTail = &q->pHead;
    if (abFreeMemory) {
        while (q->pAvail != 0) {
            BSTObjectArena_Page* pnext = q->pAvail->pNext;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->pAvail);
            q->pAvail = pnext;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_Builder

// @f4 0x141c89430  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_CpuBuffer {
// One block of the arena: 128 slots, then the link to the next block.
struct BSTObjectArena_Page
{
    void* cBuffer[128];
    BSTObjectArena_Page* pNext;
};

struct BSTObjectArena
{
    void* pScrapHeap;
    BSTObjectArena_Page* pHead;        // 08: oldest block
    BSTObjectArena_Page** ppTail;   // 10
    BSTObjectArena_Page* pCurr;     // 18: block being filled
    BSTObjectArena_Page* pAvail;   // 20
    void** pCurrAddPos;        // 28
    void** pCurrHeadPos;         // 30
    uint32_t Size;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(BSTObjectArena* arena, BSTObjectArena_Page* page);

inline void ReleaseHead(BSTObjectArena* arena, BSTObjectArena_Page* page, BSTObjectArena_Page* next, bool release)
{
    if (page == arena->pCurr) {
        arena->pCurrAddPos = 0;
        arena->pCurrHeadPos = 0;
        arena->ppTail = &arena->pHead;
        arena->pCurr = 0;
    } else {
        arena->pCurrHeadPos = next->cBuffer;
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    } else {
        page->pNext = arena->pAvail;
        arena->pAvail = arena->pHead;
    }
    arena->pHead = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void BSTObjectArena_Clear_BSStaticTriShapeDB(BSTObjectArena* arena, bool abFreeMemory)
{
    while (arena->Size) {
        BSTObjectArena_Page* page = arena->pHead;
        ++arena->pCurrHeadPos;
        if (arena->pCurrHeadPos >= page->cBuffer + 128) {
            BSTObjectArena_Page* next = page->pNext;
            ReleaseHead(arena, page, next, abFreeMemory);
        }
        --arena->Size;
    }
    while (arena->pHead) {
        BSTObjectArena_Page* next = arena->pHead->pNext;
        ReleaseHead(arena, arena->pHead, next, abFreeMemory);
    }
    arena->pCurr = 0;
    arena->pCurrAddPos = 0;
    arena->pCurrHeadPos = 0;
    arena->ppTail = &arena->pHead;
    if (abFreeMemory) {
    while (arena->pAvail) {
        BSTObjectArena_Page* pnext = arena->pAvail->pNext;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->pAvail);
        arena->pAvail = pnext;
    }
    }
}
}   // namespace ns_BSTObjectArena_Clear_CpuBuffer

// @f4 0x141c89580  bscore/bstlocklessqueue.h:202
// Large fixed-size storage cleared on construction: a 0x40000-byte block of bytes
// followed by four dword members spaced 0x80 bytes apart.
struct BSTLocklessQueue_PtrMultiProdCons_Clear_BSStaticTriShapeDB_Storage {
    unsigned char QueueA[0x40000]; // 0x00000: bulk storage
    unsigned int uiQueueStart;         // 0x40000: first dword of the first trailing block
    unsigned int unk40004[31];     // 0x40004: rest of the first trailing block
    unsigned int uiQueueFetched;         // 0x40080: first dword of the second trailing block
    unsigned int unk40084[31];     // 0x40084: rest of the second trailing block
    unsigned int uiQueueEnd;         // 0x40100: first dword of the third trailing block
    unsigned int unk40104[31];     // 0x40104: rest of the third trailing block
    unsigned int uiQueueAlloced;         // 0x40180: first dword of the fourth trailing block
};

void BSTLocklessQueue_PtrMultiProdCons_Clear_BSStaticTriShapeDB(BSTLocklessQueue_PtrMultiProdCons_Clear_BSStaticTriShapeDB_Storage* self)
{
    memset(self, 0, 0x40000);
    self->uiQueueStart = 0;
    self->uiQueueEnd = 0;
    self->uiQueueFetched = 0;
    self->uiQueueAlloced = 0;
}

// @f4 0x141c895c0  bsresource/bsresourceentrycache.h:756
namespace ns_BSResource_REntryCache_Clear_BSStaticTriShapeDB {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCounter;

	void Wait()
	{
		if (uiCounter < 10000)
		{
			++uiCounter;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct BSTAtomicValue_unsigned_int
{
	volatile long Value;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&Value, aiExchange, aiComparand);
	}

	long Exchange(volatile long aiValue)
	{
		return _InterlockedExchange(&Value, aiValue);
	}
};

struct BSResource_REntryCache
{
	BSTAtomicValue_unsigned_int kCtrl;
	void** ppTable;
	unsigned int TableSize;
	unsigned int TombstoneCount;
	unsigned int Active;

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

void BSResource_REntryCache_Clear_BSStaticTriShapeDB(BSResource_REntryCache* apThis)
{
	BSSafeSleep sleeper;
	sleeper.uiCounter = 0;
	apThis->AcquireWriteCtrl(sleeper);
	for (unsigned int ui = 0; ui < apThis->TableSize; ++ui)
		apThis->ppTable[ui] = 0;
	apThis->TombstoneCount = 0;
	apThis->Active = 0;
	apThis->ReleaseWriteCtrl();
}
}   // namespace ns_BSResource_REntryCache_Clear_BSStaticTriShapeDB

// @f4 0x141c89680  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_Builder {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* page);

struct Page {
    uint64_t cBuffer[1024];
    Page* pNext;
};

struct BSTObjectArena {
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    uint64_t* pCurrAddPos;
    uint64_t* pCurrHeadPos;
    uint32_t Size;
};

// src: reasoned name
void PopFrontPage(BSTObjectArena* q, bool abFreeMemory)
{
    unsigned char take = abFreeMemory;
    q->pCurrHeadPos += 1;
    Page* cur = q->pHead;
    uint64_t* pageEnd = cur->cBuffer + 1024;
    if (q->pCurrHeadPos < pageEnd) {
        q->Size -= 1;
        return;
    }
    Page* next = cur->pNext;
    if (cur == q->pCurr) {
        q->ppTail = &q->pHead;
        q->pCurrAddPos = 0;
        q->pCurrHeadPos = 0;
        q->pCurr = 0;
    } else {
        q->pCurrHeadPos = next->cBuffer;
    }
    if (take) {
        BSTObjectArenaHeapAlloc_Deallocate(q, cur);
        q->pHead = next;
    } else {
        cur->pNext = q->pAvail;
        Page* oldHead = q->pHead;
        q->pHead = next;
        q->pAvail = oldHead;
    }
    q->Size -= 1;
}
}   // namespace ns_BSTObjectArena_ClearFront_Builder

// @f4 0x141c89710  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_CpuBuffer {
// One page of a paged arena: 0x400 bytes of 8-byte slots followed by the link
// that joins the pages of a single arena.
struct BSTObjectArena_Page
{
    uint64_t cBuffer[0x80];  // 0x000
    BSTObjectArena_Page* pNext;       // 0x400
};

// Bump allocator over a chain of 0x400-byte pages. Allocation hands out one
// 8-byte slot at a time from m_allocCursor; releasing walks m_cursor forward
// and returns a page to the free list (or the owning heap) once it is passed.
class BSTObjectArena
{
public:
    void BSTObjectArena_ClearFront_BSStaticTriShapeDB(bool releasePage);

private:
    void* pScrapHeap;             // 0x000
    BSTObjectArena_Page* pHead;        // 0x008
    BSTObjectArena_Page** ppTail;   // 0x010
    BSTObjectArena_Page* pCurr;    // 0x018
    BSTObjectArena_Page* pAvail;   // 0x020
    char* pCurrAddPos;      // 0x028
    char* pCurrHeadPos;           // 0x030
    uint32_t Size;          // 0x038
};

void BSTObjectArenaScrapAlloc_Deallocate(BSTObjectArena* arena, BSTObjectArena_Page* page);

void BSTObjectArena::BSTObjectArena_ClearFront_BSStaticTriShapeDB(bool abFreeMemory)
{
    pCurrHeadPos += 8;

    BSTObjectArena_Page* page = pHead;
    if (pCurrHeadPos >= (char*)&page->pNext)
    {
        BSTObjectArena_Page* next = page->pNext;
        if (page == pCurr)
        {
            ppTail = &pHead;
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            pCurr = 0;
        }
        else
        {
            pCurrHeadPos = (char*)next;
        }

        if (abFreeMemory)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, page);
        }
        else
        {
            page->pNext = pAvail;
            pAvail = pHead;
        }

        pHead = next;
    }

    --Size;
}
}   // namespace ns_BSTObjectArena_ClearFront_CpuBuffer

// @f4 0x141c897a0  bscore/bstbtree.h:401
namespace ns_BSTBTreePolicy_ClearImpl_BSSHA1 {
extern void BSTBTreePolicy_ClearNode_BSSHA1_BSStaticTriShapeDB(void* self, void* a2, uint32_t* a3, bool flag);
extern void BSTObjectArenaHeapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearImpl_BSSHA1(void* self, bool abFreeMemory)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    BSTBTreePolicy_ClearNode_BSSHA1_BSStaticTriShapeDB(self, base + 0x8, &dummy, abFreeMemory);
    if (abFreeMemory) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x10); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x320);
            BSTObjectArenaHeapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x0) = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearImpl_BSSHA1

// @f4 0x141c89820  bsresource/bsresourceentrycache.h:770
namespace ns_BSResource_REntryCache_Create_BSStaticTriShapeDB {
struct BSResource_Entry {
    uint8_t field_00[0x18];
    void* pNext;
    void* Data;
    uint32_t UserFlags;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(char* heap, int* state);
void* MemoryManager_Allocate(char* heap, size_t size, uint32_t alignment, bool flag);
void BSResource_EntryBase_ctor_BSResourceEntryDB(BSResource_Entry* object, void* argument);

// Allocates a heap object, initialises its base and clears its trailing fields.
BSResource_Entry* BSResource_REntryCache_Create_BSStaticTriShapeDB(void* owner, void* arID)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    BSResource_Entry* object = static_cast<BSResource_Entry*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(BSResource_Entry), 0, false));
    if (object) {
        BSResource_EntryBase_ctor_BSResourceEntryDB(object, arID);
        object->pNext = 0;
        object->Data = 0;
        object->UserFlags = 0;
        return object;
    }
    return 0;
}
}   // namespace ns_BSResource_REntryCache_Create_BSStaticTriShapeDB

// @f4 0x141c898a0  bssystem/BSTBTreeFile.h:1271
namespace ns_BSBTreeFile_BPTree_CursorBalancedInsert_BSStaticTriShapeDB {
struct IndexBuilder;
struct IndexTrack;
struct IndexEntry;
namespace BSStaticTriShapeDB {
struct Index {
struct Entry;
};
}

extern bool BSBTreeFile_BPTree_CursorTrySiblingOverflow_BSStaticTriShapeDB(IndexBuilder* builder, IndexTrack* track, const IndexEntry* entry,
                          BSStaticTriShapeDB::Index::Entry* output, uint32_t channel, uint32_t index);
extern bool BSBTreeFile_BPTree_CursorInsertSplitNonRoot_BSStaticTriShapeDB(IndexBuilder* builder, IndexTrack* track, const IndexEntry* entry,
                          BSStaticTriShapeDB::Index::Entry* output, uint32_t channel, uint32_t index);

bool BSBTreeFile_BPTree_CursorBalancedInsert_BSStaticTriShapeDB(IndexBuilder* builder, IndexTrack* arCursor, const IndexEntry* apLeaf,
                   BSStaticTriShapeDB::Index::Entry* arEntry, uint32_t auiLeafPos, uint32_t auiParentIndex) {
    bool bresult = BSBTreeFile_BPTree_CursorTrySiblingOverflow_BSStaticTriShapeDB(builder, arCursor, apLeaf, arEntry, auiLeafPos, auiParentIndex);
    if (!bresult)
        bresult = BSBTreeFile_BPTree_CursorInsertSplitNonRoot_BSStaticTriShapeDB(builder, arCursor, apLeaf, arEntry, auiLeafPos, auiParentIndex);
    return bresult;
}
}   // namespace ns_BSBTreeFile_BPTree_CursorBalancedInsert_BSStaticTriShapeDB

// @f4 0x141c89930  bssystem/BSTBTreeFile.h:859
namespace ns_BSBTreeFile_BPTree_CursorGetAt_BSStaticTriShapeDB {
struct Cursor { char pad00[0x30]; unsigned int uiPosA[3]; unsigned int uiDepth; };   // the members used here

void BSStaticTriShapeDB_Index_Entry_operator_assign(void* ctx, void* elem);

bool BSBTreeFile_BPTree_CursorGetAt_BSStaticTriShapeDB(const unsigned int* owner, Cursor* arCursor, void* arEntry)
{
    bool found = false;
    unsigned char* slab;
    unsigned int idx;
    unsigned int count = owner[0x1c / 4];
    if (arCursor->uiDepth == count) {
        size_t last = count - 1;
        slab = *(unsigned char**)(reinterpret_cast<unsigned char*>(arCursor) + last * 16);
        idx = *(unsigned int*)(reinterpret_cast<unsigned char*>(&arCursor->uiPosA) + last * 4);
        found = idx < (*(unsigned int*)(slab + 0xffc) & 0x7fffffffu);
    }
    if (found) {
        BSStaticTriShapeDB_Index_Entry_operator_assign(arEntry, slab + (size_t)idx * 40);
        return true;
    }
    return false;
}
}   // namespace ns_BSBTreeFile_BPTree_CursorGetAt_BSStaticTriShapeDB

// @f4 0x141c89990  bsmain/BSStaticTriShapeDB.cpp:322
namespace ns_BSStaticTriShapeDB_Index_CursorGetAt {
// The static tri-shape DB.  src: PC_PDB_2019
class BSStaticTriShapeDB
{
public:
    class Index
    {
    public:
        // One B-tree entry (40 bytes).  src: PC_PDB_2019
        struct Entry
        {
            const Entry& operator=(const Entry& aRhs);   // 0x141c87e60
            char m_pad000[0x28];
        };

        // A traversal cursor position.  src: PC_PDB_2019 (BPTree<...,3>::Cursor)
        class Cursor
        {
        public:
            struct StackEntry
            {
                void* m_pPage;    // 0x00
                void* m_pad008;   // 0x08
            };

            StackEntry m_akStack[3];   // 0x00
            uint32_t m_aiOffsets[3];   // 0x30
            uint32_t m_iLevel;         // 0x3c
        };

        // A cursor with room for the entry it points at.  src: PC_PDB_2019
        class CursorWithEntry : public Cursor
        {
        public:
            Entry E;   // 0x40
        };

        struct Tree
        {
            char m_pad000[0x1c];
            uint32_t uiDepth;   // 0x1c
        };

        struct Lock
        {
            char m_pad000[8];
        };

        Tree Tr;      // 0x00
        Lock Lock;    // 0x20

        bool CursorGetAt(CursorWithEntry& arCursor) const;
    };
};

// src: PC_PDB_2019 0x141c89990
bool BSStaticTriShapeDB::Index::CursorGetAt(CursorWithEntry& arCursor) const
{
    if (arCursor.m_iLevel == Tr.uiDepth)
    {
        uint32_t i = Tr.uiDepth - 1;
        void* pPage = arCursor.m_akStack[i].m_pPage;
        uint32_t uiOffset = arCursor.m_aiOffsets[i];
        uint32_t uiCount = *(uint32_t*)((char*)pPage + 0xffc) & 0x7fffffffu;

        bool bInRange = uiOffset < uiCount;
        if (!bInRange)
            return false;

        uint32_t uiIndex = bInRange ? uiOffset : 0;
        arCursor.E = ((Entry*)pPage)[uiIndex];
        return true;
    }
    return false;
}
}   // namespace ns_BSStaticTriShapeDB_Index_CursorGetAt

// @f4 0x141c899f0  bssystem/BSTBTreeFile.h:809
namespace ns_BSBTreeFile_BPTree_CursorGoto_BSStaticTriShapeDB {
namespace BSResource {
struct FileID {
    uint32_t uiFile;
    uint32_t uiExt;
};

struct ID : public FileID {
    uint32_t uiDir;
};
}

namespace BSBTreeFile {
template <class Key, uint32_t PAGE_SIZE>
struct PageBasics {
    typedef Key KeyType;

    struct InteriorNode;

    // Any page of the tree; the top bit of the last word marks a leaf.
    struct Page {
        const InteriorNode* AsInterior() const {
            return (uiFlags & 0x80000000) ? nullptr : reinterpret_cast<const InteriorNode*>(this);
        }

        uint8_t Data[PAGE_SIZE - 4];
        uint32_t uiFlags;
    };

    // An interior page: the separating keys, then the indices of the child pages.
    struct InteriorNode {
        Key KeyA[204];
        uint64_t ChildA[205];
        uint32_t uiReserved;
        uint32_t uiFlags;
    };

    static uint32_t QPosForKey(const InteriorNode* apNode, const Key& arKey);
};

template <class Entry, class Key, uint32_t PAGE_SIZE>
struct PGFSEDL : public PageBasics<Key, PAGE_SIZE> {
    struct LeafNode {
        uint8_t Data[PAGE_SIZE];
    };

    static bool Search(const LeafNode* apNode, const Key& arKey, uint32_t& aruiPos);
};

template <class Pager, class Policy, uint32_t MAX_DEPTH>
class BPTree : public Policy {
public:
    typedef typename Policy::Page Page;
    typedef typename Policy::InteriorNode InteriorNode;
    typedef typename Policy::LeafNode LeafNode;
    typedef const Page* PagePtr;

    struct Cursor {
        struct PageEntry {
            PagePtr pPage;
            uint64_t uiPageIndex;
        };

        PageEntry PageA[MAX_DEPTH];
        uint32_t uiPosA[MAX_DEPTH];
        uint32_t uiDepth;
    };

    typedef typename Policy::KeyType KeyType;

    bool CursorGoto(Cursor& arCursor, const KeyType& arKey) const;

    Pager* pFPol;
    PagePtr pRoot;
    uint64_t uiRootPageIndex;
    uint32_t uiActive;
    uint32_t uiDepth;
};
}

class BSStaticTriShapeDB {
public:
    struct Index {
        struct Entry {
            BSResource::ID Key;
        };
        class Pager;
    };
};

typedef BSBTreeFile::BPTree<BSStaticTriShapeDB::Index::Pager,
                            BSBTreeFile::PGFSEDL<BSStaticTriShapeDB::Index::Entry, BSResource::ID, 4096>, 3>
    IndexTree;

// src: PC_PDB_2019 0x141c899f0
// Walks the cursor down from the root to the leaf that holds the key; true when the leaf has it.
template <class Pager, class Policy, uint32_t MAX_DEPTH>
bool BSBTreeFile::BPTree<Pager, Policy, MAX_DEPTH>::CursorGoto(Cursor& arCursor, const KeyType& arKey) const {
    bool bresult = false;
    uint32_t uiLevel = 0;
    if (arCursor.PageA[0].pPage != pRoot) {
        arCursor.PageA[0].pPage = pRoot;
        arCursor.PageA[0].uiPageIndex = uiRootPageIndex;
    }
    do {
        const InteriorNode* pInterior = arCursor.PageA[uiLevel].pPage->AsInterior();
        if (pInterior) {
            uint32_t uiPos = Policy::QPosForKey(pInterior, arKey);
            arCursor.uiPosA[uiLevel] = uiPos;
            ++uiLevel;
            if (arCursor.PageA[uiLevel].uiPageIndex != pInterior->ChildA[uiPos]) {
                arCursor.PageA[uiLevel].pPage = reinterpret_cast<PagePtr>(pInterior->ChildA[uiPos]);
                arCursor.PageA[uiLevel].uiPageIndex = pInterior->ChildA[uiPos];
            }
        } else {
            bresult = Policy::Search(reinterpret_cast<const LeafNode*>(arCursor.PageA[uiLevel].pPage), arKey,
                                    arCursor.uiPosA[uiLevel]);
            ++uiLevel;
        }
    } while (uiLevel < uiDepth);
    arCursor.uiDepth = uiLevel;
    return bresult;
}

template bool IndexTree::CursorGoto(Cursor& arCursor, const BSResource::ID& arKey) const;
}   // namespace ns_BSBTreeFile_BPTree_CursorGoto_BSStaticTriShapeDB

// @f4 0x141c89ae0  bsmain/BSStaticTriShapeDB.cpp:340
namespace ns_BSStaticTriShapeDB_Index_CursorInsert {
extern "C" bool BSBTreeFile_BPTree_CursorGoto_BSStaticTriShapeDB(void* self);
extern "C" void BSBTreeFile_BPTree_CursorInsertAt_BSStaticTriShapeDB(void* self, void* a, void* b, void* c, uint8_t flag);

extern "C" void BSStaticTriShapeDB_Index_CursorInsert(void* self, void* arCursor, void* arEntry)
{
    uint8_t flag = static_cast<uint8_t>(BSBTreeFile_BPTree_CursorGoto_BSStaticTriShapeDB(self));
    BSBTreeFile_BPTree_CursorInsertAt_BSStaticTriShapeDB(self, arCursor, arEntry, reinterpret_cast<uint8_t*>(arCursor) + 0x40, flag);
}
}   // namespace ns_BSStaticTriShapeDB_Index_CursorInsert

// @f4 0x141c89b30  bssystem/BSTBTreeFile.h:1012
namespace ns_BSBTreeFile_BPTree_CursorInsertAt_BSStaticTriShapeDB {

namespace BSResource
{
    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;
    };
    struct ID : FileID
    {
        unsigned int uiDir;
    };
}

namespace BSBTreeFile
{
    class MemoryPager
    {
    public:
        bool AllocatePage(void*& page, unsigned __int64& pageIndex);
    };

    template<class Entry, class Key, int PageSize>
    struct PGFSEDL
    {
        typedef Entry EntryType;
        struct LeafNode;
        static bool TryReplaceAt(LeafNode*, const Entry&, unsigned int, Entry&);
        static bool TryInsertAt(LeafNode*, const Entry&, unsigned int);
        static void InsertSplit(LeafNode* __restrict, LeafNode* __restrict, const Entry&, unsigned int, Key&);
    };

    template<class Pager, class Policy, int MaxDepth>
    class BPTree : public Policy
    {
        typedef typename Policy::EntryType Entry;
        typedef typename Policy::LeafNode Leaf;
    public:
        class PagePtr
        {
        public:
            void* pV;
        };

        struct Cursor
        {
            struct PageEntry
            {
                PagePtr pPage;
                unsigned __int64 uiPageIndex;
            };
            PageEntry PageA[MaxDepth];
            unsigned int uiPosA[MaxDepth];
            unsigned int uiDepth;
        };
        bool CursorInsertAt(Cursor& arCursor, const Entry& arEntry, Entry& arPrevious, bool abKeyFound);
    private:
        bool CursorBalancedInsert(Cursor&, Leaf*, const Entry&, unsigned int, unsigned int, BSIntToType<1>);
        void NewRoot(const BSResource::ID&, unsigned __int64);

        Pager* pFPol;
        PagePtr pRoot;
        unsigned __int64 uiRootPageIndex;
        unsigned int uiActive;
        unsigned int uiDepth;
    };
}

namespace BSStaticTriShapeDB
{
    class Index
    {
    public:
        struct Entry;
        class Pager : public BSBTreeFile::MemoryPager {};
    };
}

typedef BSStaticTriShapeDB::Index::Entry TriShapeEntry;
typedef BSBTreeFile::PGFSEDL<TriShapeEntry, BSResource::ID, 4096> TriShapePolicy;
typedef BSBTreeFile::BPTree<BSStaticTriShapeDB::Index::Pager, TriShapePolicy, 3> TriShapeTree;

// src: PC_PDB_2019 0x141c89b30
template<> bool TriShapeTree::CursorInsertAt(Cursor& arCursor, const TriShapeEntry& arEntry,
                                             TriShapeEntry& arPrevious, bool abKeyFound)
{
    bool inserted = false;
    if (arCursor.uiDepth == uiDepth)
    {
        unsigned int uicurr = arCursor.uiDepth - 1;
        unsigned int pos = arCursor.uiPosA[uicurr];
        PagePtr page = arCursor.PageA[uicurr].pPage;
        if (!abKeyFound || (inserted = TryReplaceAt(static_cast<Leaf*>(page.pV), arEntry, pos, arPrevious)) != true)
        {
            if (!(inserted = TryInsertAt(static_cast<Leaf*>(page.pV), arEntry, pos)))
            {
                if (uicurr)
                    inserted = CursorBalancedInsert(arCursor, static_cast<Leaf*>(page.pV), arEntry, pos, uicurr - 1, BSIntToType<1>());
                else
                {
                    BSResource::ID keysplit;
                    keysplit.uiFile = 0;
                    keysplit.uiExt = 0;
                    keysplit.uiDir = 0;
                    unsigned __int64 uinewPage = 0;
                    PagePtr newPage = {};
                    if (pFPol->AllocatePage(newPage.pV, uinewPage))
                    {
                        InsertSplit(static_cast<Leaf*>(newPage.pV), static_cast<Leaf*>(page.pV), arEntry, pos, keysplit);
                        NewRoot(keysplit, uinewPage);
                        inserted = true;
                    }
                }
            }
            if (inserted)
                ++uiActive;
        }
    }
    return inserted;
}
}   // namespace ns_BSBTreeFile_BPTree_CursorInsertAt_BSStaticTriShapeDB

// @f4 0x141c89c90  bsmain/BSStaticTriShapeDB.cpp:334
namespace ns_BSStaticTriShapeDB_Index_CursorInsertAt {
struct CursorWithEntry;

struct Entry
{
	char data[0x8];
};

struct CursorWithEntry
{
	char pad00[0x40];
	Entry E;
};

void BSBTreeFile_BPTree_CursorInsertAt_BSStaticTriShapeDB(unsigned __int64, CursorWithEntry*, unsigned __int64, void*, unsigned char);

void BSStaticTriShapeDB_Index_CursorInsertAt(unsigned __int64 auiArg0, CursorWithEntry* arCursor, unsigned __int64 arEntry, bool abKeyFound)
{
	BSBTreeFile_BPTree_CursorInsertAt_BSStaticTriShapeDB(auiArg0, arCursor, arEntry, &arCursor->E, (unsigned char)((unsigned char)abKeyFound));
}
}   // namespace ns_BSStaticTriShapeDB_Index_CursorInsertAt

// @f4 0x141c89cb0  bssystem/BSTBTreeFile.h:1339
namespace ns_BSBTreeFile_BPTree_CursorInsertSplitNonRoot_BSStaticTriShapeDB {
// src: PDB 1.10.155
namespace BSResource {
struct FileID {
    unsigned int uiFile;
    unsigned int uiExt;

    FileID(unsigned int auiFile, unsigned int auiExt) : uiFile(auiFile), uiExt(auiExt) {}
    FileID(const FileID& arFile) : uiFile(arFile.uiFile), uiExt(arFile.uiExt) {}
};

struct ID : FileID {
    unsigned int uiDir;

    ID() : FileID(0, 0), uiDir(0) {}
    ID(const ID& arID) : FileID(arID), uiDir(arID.uiDir) {}
};
}

// src: PC_PDB_2019 0x141b59dd0
namespace BSBTreeFile {
class MemoryPager {
public:
    bool AllocatePage(void*& arpPage, unsigned __int64& aruiPageIndex);
};
}

// src: PC_PDB_2019 0x141c89cb0
namespace BSStaticTriShapeDB {
namespace Index {
struct Entry;
class Pager : public BSBTreeFile::MemoryPager {};
}
}

namespace BSBTreeFile {
// src: PC_PDB_2019 0x141b78ff0
template <class Key, unsigned int PageSize>
struct PageBasics {
    typedef unsigned __int64 PageIndex;
    enum { KeyCapacity = (PageSize - sizeof(PageIndex) - 2 * sizeof(unsigned int)) /
                         (sizeof(Key) + sizeof(PageIndex)) };

    struct InteriorNode {
        Key KeyA[KeyCapacity];
        PageIndex uiPageIndexA[KeyCapacity + 1];
        unsigned int uiPageMetadata; // src: reasoned name for the page header word
        unsigned int uiCount; // src: reasoned name for the occupied key count
    };

    static void InsertSplit(InteriorNode* __restrict apNewPage, InteriorNode* __restrict apPage,
        Key& arSplitKey, PageIndex auiNewPage, unsigned int auiPos);
    static bool TryOverflowRight(InteriorNode* __restrict apRight, InteriorNode* __restrict apPage,
        const Key& arKey, PageIndex auiNewPage, unsigned int auiPos,
        InteriorNode* __restrict apParent, unsigned int auiParentPos);
    static bool TryOverflowLeft(InteriorNode* __restrict apLeft, InteriorNode* __restrict apPage,
        const Key& arKey, PageIndex auiNewPage, unsigned int auiPos,
        InteriorNode* __restrict apParent, unsigned int auiParentPos);

    // src: PC_PDB_2019 0x141b7ba90
    static void ShiftRight(InteriorNode* apPage, unsigned int auiPos, unsigned int auiEnd)
    {
        unsigned int moved = auiEnd - auiPos;
        if (moved) {
            unsigned int keyBytes = moved * sizeof(Key);
            unsigned int childBytes = moved * sizeof(PageIndex);
            memmove_s(apPage->KeyA + auiPos + 1, keyBytes, apPage->KeyA + auiPos, keyBytes);
            memmove_s(apPage->uiPageIndexA + auiPos + 2, childBytes,
                apPage->uiPageIndexA + auiPos + 1, childBytes);
        }
    }

    // src: PC_PDB_2019 0x141cee880 (another specialization)
    static bool TryInsertAt(InteriorNode* apPage, const Key& arKey, PageIndex auiNewPage, unsigned int auiPos)
    {
        unsigned int count = apPage->uiCount;
        bool fits = count < KeyCapacity;
        if (fits) {
            ShiftRight(apPage, auiPos, count);
            struct KeySlot { Key* p; };
            KeySlot destination = { apPage->KeyA + auiPos };
            if (destination.p)
                new (destination.p) Key(arKey);
            apPage->uiPageIndexA[auiPos + 1] = auiNewPage;
            apPage->uiCount = count + 1;
        }
        return fits;
    }
};

// src: PC_PDB_2019 0x141c8ac90
template <class Entry, class Key, unsigned int PageSize>
struct PGFSEDL : PageBasics<Key, PageSize> {
    typedef Key KeyType;
    typedef Entry EntryType;
    struct LeafNode;

    static void InsertSplit(LeafNode* __restrict apNewPage, LeafNode* __restrict apPage,
        const Entry& arEntry, unsigned int auiPos, Key& arSplitKey);
};

// src: PC_PDB_2019 0x141c89cb0
template <class Pager, class Impl, unsigned int MaxDepth>
class BPTree : public Impl {
    typedef typename Impl::EntryType Entry;
    typedef typename Impl::KeyType Key;
    typedef typename Impl::LeafNode LeafNode;
    typedef typename Impl::InteriorNode InteriorNode;
    typedef typename Impl::PageIndex PageIndex;

    union PagePtr {
        void* pV;
        InteriorNode* pIN;
        LeafNode* pLN;
    };

public:
    struct Cursor {
        struct PageEntry {
            PagePtr pPage;
            PageIndex uiPageIndex;
        };
        PageEntry PageA[MaxDepth];
        unsigned int uiPosA[MaxDepth];
        unsigned int uiDepth;
    };

private:
    bool CursorInsertSplitNonRoot(Cursor& arCursor, LeafNode* apLeaf, const Entry& arEntry,
        unsigned int auiLeafPos, unsigned int auiParentIndex);

    Pager* pFPol;
    PagePtr pRoot;
    PageIndex uiRootPageIndex;
    unsigned int uiActive;
    unsigned int uiDepth;
};
}

typedef BSBTreeFile::PGFSEDL<BSStaticTriShapeDB::Index::Entry, BSResource::ID, 4096> StaticTriPages;
typedef BSBTreeFile::BPTree<BSStaticTriShapeDB::Index::Pager, StaticTriPages, 3> StaticTriTree;

// src: PC_PDB_2019 0x141c89cb0
template <>
bool StaticTriTree::CursorInsertSplitNonRoot(Cursor& arCursor, LeafNode* apLeaf,
    const Entry& arEntry, unsigned int auiLeafPos, unsigned int auiParentIndex)
{
    PageIndex uinewPage = 0;
    void* newLeaf = nullptr;
    if (pFPol->AllocatePage(newLeaf, uinewPage)) {
        Key keysplit;
        unsigned int pending = 1;
        unsigned int remainingLevels = auiParentIndex + 1;
        PageIndex uiinsertPage = uinewPage;
        StaticTriPages::InsertSplit(static_cast<LeafNode*>(newLeaf), apLeaf, arEntry, auiLeafPos, keysplit);
        do {
            InteriorNode* page = arCursor.PageA[auiParentIndex].pPage.pIN;
            unsigned int index = arCursor.uiPosA[auiParentIndex];
            if (TryInsertAt(page, keysplit, uiinsertPage, index)) {
                pending = false;
            } else {
                if (auiParentIndex) {
                    unsigned int parentLevel = auiParentIndex - 1;
                    InteriorNode* pparent = arCursor.PageA[parentLevel].pPage.pIN;
                    unsigned int uiparentPos = arCursor.uiPosA[parentLevel];
                    if (uiparentPos + 1 <= pparent->uiCount &&
                        TryOverflowRight(reinterpret_cast<InteriorNode*>(pparent->uiPageIndexA[uiparentPos + 1]),
                            page, keysplit, uiinsertPage, index, pparent, uiparentPos)) {
                        pending = false;
                    }
                    if (pending && uiparentPos &&
                        TryOverflowLeft(reinterpret_cast<InteriorNode*>(pparent->uiPageIndexA[uiparentPos - 1]),
                            page, keysplit, uiinsertPage, index, pparent, uiparentPos)) {
                        pending = false;
                    }
                }
                if (pending) {
                    void* right = nullptr;
                    if (pFPol->AllocatePage(right, uinewPage)) {
                        BSBTreeFile::PageBasics<Key, 4096>::InsertSplit(
                            static_cast<InteriorNode*>(right), page, keysplit, uiinsertPage, index);
                        uiinsertPage = uinewPage;
                        remainingLevels = auiParentIndex--;
                    }
                }
            }
            if (!remainingLevels) {
                if (pending) {
                    PageIndex left = 0;
                    void* copy = nullptr;
                    if (pFPol->AllocatePage(copy, left)) {
                        memcpy_s(copy, sizeof(InteriorNode), pRoot.pIN, sizeof(InteriorNode));
                        struct ChildHandle { PageIndex v; };
                        PagePtr root = pRoot;
                        ChildHandle leftChild = { left };
                        new (root.pIN->KeyA) Key(keysplit);
                        root.pIN->uiPageIndexA[0] = leftChild.v;
                        root.pIN->uiPageIndexA[1] = uiinsertPage;
                        root.pIN->uiCount = 1;
                        ++uiDepth;
                    }
                }
                return true;
            }
        } while (pending);
        return true;
    }
    return false;
}
}   // namespace ns_BSBTreeFile_BPTree_CursorInsertSplitNonRoot_BSStaticTriShapeDB

// @f4 0x141c8a040  bssystem/BSTBTreeFile.h:1296
namespace ns_BSBTreeFile_BPTree_CursorTrySiblingOverflow_BSStaticTriShapeDB {
namespace BSResource
{
    struct ID
    {
        uint32_t uiFile;
        uint32_t uiExt;
        uint32_t uiDir;
    };
}

namespace BSStaticTriShapeDB
{
    namespace Index
    {
        struct Entry;
        class Pager;
    }
}

namespace BSBTreeFile
{
    template <class TKey, unsigned int PAGE_SIZE>
    struct PageBasics
    {
        struct InteriorNode
        {
            TKey KeyA[204];
            void* ChildA[205];
            uint32_t uiReserved;
            uint32_t uiKeyCount;
        };
    };

    template <class TEntry, class TKey, unsigned int PAGE_SIZE>
    struct PGFSEDL
    {
        typedef typename PageBasics<TKey, PAGE_SIZE>::InteriorNode InteriorNode;

        struct LeafNode;

        static bool BalancedInsert(
            LeafNode* __restrict apLeft,
            LeafNode* __restrict apRight,
            LeafNode* __restrict apLeaf,
            const TEntry& arEntry,
            unsigned int auiLeafPos,
            InteriorNode* __restrict apParent,
            unsigned int auiParentPos,
            unsigned int& aruiDirtyMask);
    };

    template <class TPager, class TPageLayout, unsigned int MAX_DEPTH>
    class BPTree : public TPageLayout
    {
    public:
        typedef typename TPageLayout::LeafNode LeafNode;
        typedef typename TPageLayout::InteriorNode InteriorNode;

        struct PagePtr
        {
            PagePtr() : pPage(0) {}
            PagePtr(void* apPage) : pPage(apPage) {}
            void* pPage;
        };

        struct Cursor
        {
            struct PageEntry
            {
                InteriorNode* pPage;
                uint64_t uiPageIndex;
            };

            PageEntry PageA[MAX_DEPTH];
            unsigned int uiPosA[MAX_DEPTH];
            unsigned int uiDepth;
        };

    private:
        bool CursorTrySiblingOverflow(
            const Cursor& arCursor,
            LeafNode* apLeaf,
            const BSStaticTriShapeDB::Index::Entry& arEntry,
            unsigned int auiLeafPos,
            unsigned int auiParentIndex) const;

        TPager* pFPol;
        PagePtr pRoot;
        uint64_t uiRootPageIndex;
        unsigned int uiActive;
        unsigned int uiDepth;
    };
}

// src: PC_PDB_2019 0x141c8a040
template <>
bool BSBTreeFile::BPTree<
    BSStaticTriShapeDB::Index::Pager,
    BSBTreeFile::PGFSEDL<BSStaticTriShapeDB::Index::Entry, BSResource::ID, 4096>,
    3>::CursorTrySiblingOverflow(
    const Cursor& arCursor,
    LeafNode* apLeaf,
    const BSStaticTriShapeDB::Index::Entry& arEntry,
    unsigned int auiLeafPos,
    unsigned int auiParentIndex) const
{
    InteriorNode* pparent = arCursor.PageA[auiParentIndex].pPage;
    PagePtr kLeft;
    PagePtr kRight;
    unsigned int uiparentPos = arCursor.uiPosA[auiParentIndex];

    unsigned int uiSiblings = (uiparentPos != 0)
        ? (kLeft.pPage = pparent->ChildA[uiparentPos - 1], true)
        : false;
    uiSiblings += (uiparentPos + 1 <= pparent->uiKeyCount)
        ? (kRight.pPage = pparent->ChildA[uiparentPos + 1], true)
        : false;
    if (uiSiblings != 0)
    {
        unsigned int uidirtyMask;
        return BalancedInsert(
            static_cast<LeafNode*>(kLeft.pPage),
            static_cast<LeafNode*>(kRight.pPage),
            apLeaf,
            arEntry,
            auiLeafPos,
            pparent,
            uiparentPos,
            uidirtyMask);
    }

    return false;
}
}   // namespace ns_BSBTreeFile_BPTree_CursorTrySiblingOverflow_BSStaticTriShapeDB

// @f4 0x141c8a0f0  bscore/bstbtree.h:1122
namespace ns_BSTBTreePolicy_DeleteNode_BSSHA1 {
// Record reached through the owner's list head; only the fields this routine touches are named.
struct BSTBTreePolicy_Node {
    uint8_t pad_0000[0x320];
    BSTBTreePolicy_Node* next;
    uint8_t pad_0328[0xa0];
    int32_t uiUsedEntries;
};

// Owner object: a counter at +0x4 and the head of an intrusive list at +0x10.
struct BSTBTreePolicy {
    uint8_t pad_0000[4];
    int32_t uiAllocatedSize;
    uint8_t pad_0008[8];
    BSTBTreePolicy_Node* pAvailNodes;
};

void BSTObjectArenaHeapAlloc_Deallocate(BSTBTreePolicy* owner, BSTBTreePolicy_Node* entry, bool flag);

void BSTBTreePolicy_DeleteNode_BSSHA1(BSTBTreePolicy* owner, BSTBTreePolicy_Node* apNode, bool abFreeMemory) {
    if (abFreeMemory) {
        BSTObjectArenaHeapAlloc_Deallocate(owner, apNode, abFreeMemory);
        owner->uiAllocatedSize -= 20;
    } else {
        BSTBTreePolicy_Node* previous = owner->pAvailNodes;
        apNode->uiUsedEntries = 0;
        apNode->next = previous;
        owner->pAvailNodes = apNode;
    }
}
}   // namespace ns_BSTBTreePolicy_DeleteNode_BSSHA1

// @f4 0x141c8a200  bsmain/BSQueuedResourceCollection.h:237
namespace ns_BSQueuedResourceCollection_DoClearHandles_BSStaticTriShapeDB {
void BSTArray_Clear_BSStaticTriShapeDB(void*, bool);

void BSQueuedResourceCollection_DoClearHandles_BSStaticTriShapeDB(void* apArg1)
{
    BSTArray_Clear_BSStaticTriShapeDB((uint8_t*)apArg1 + 0x88, true);
}
}   // namespace ns_BSQueuedResourceCollection_DoClearHandles_BSStaticTriShapeDB

// @f4 0x141c8a210  bsmain/BSStaticTriShapeDB.cpp:680
// Does nothing (an empty override or callback).
void BSStaticTriShapeDB_CsgStream_DoClone()
{
}

// @f4 0x141c8a220  bsmain/BSStaticTriShapeDB.cpp:675
// Does nothing (an empty override or callback).
void BSStaticTriShapeDB_CsgStream_DoClose()
{
}

// @f4 0x141c8a230  bsmain/BSQueuedResourceCollection.h:260
namespace ns_BSQueuedResourceCollection_DoForceLoad_BSStaticTriShapeDB {
struct BSQueuedResourceCollection { char pad00[0x78]; unsigned int uiBusyCount; };   // the members used here

void BSQueuedResourceCollection_ProcessBusyHandles_lambda_02472ac0(void* apThis, void* apOut);

void BSQueuedResourceCollection_DoForceLoad_BSStaticTriShapeDB(BSQueuedResourceCollection* apThis)
{
	char acBuffer[8];
	BSQueuedResourceCollection_ProcessBusyHandles_lambda_02472ac0(apThis, acBuffer);
	apThis->uiBusyCount = 0;
}
}   // namespace ns_BSQueuedResourceCollection_DoForceLoad_BSStaticTriShapeDB

// @f4 0x141c8a250  bsmain/BSQueuedResourceCollection.h:234
struct UnkTarget
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    volatile unsigned int flags;  // 0x0C, state in bits 28-30
};

struct UnkSlot
{
    UnkTarget* target;  // 0x00
    void* data;         // 0x08
    unsigned int next;  // 0x10, 0xFFFFFFFF ends the chain
};

// Small array: bit 31 of capacity set means the slots are stored in place.
struct UnkSlotArray
{
    unsigned int capacity;  // 0x00
    UnkSlot* heapSlots;     // 0x08

    UnkSlot* Slots()
    {
        return (capacity & 0x80000000) ? reinterpret_cast<UnkSlot*>(&heapSlots) : heapSlots;
    }
};

struct UnkSlotList
{
    unsigned long long unk00;
    unsigned long long iKey;
    unsigned long long pLeft;
    unsigned long long pRight;
    unsigned long long ppRoot;
    unsigned long long uiParentAndBlack;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned long long unk40;
    unsigned long long spParent;
    unsigned long long pChildren;
    unsigned long long unk58;
    unsigned long long unk60;
    unsigned long long unk68;
    unsigned long long pNext;
    int uiBusyCount;                // 0x78
    unsigned int ePreviousPriority;
    unsigned long long unk80;
    UnkSlotArray slots;       // 0x88
    unsigned long long unk98;
    unsigned long long unkA0;
    unsigned long long unkA8;
    unsigned long long unkB0;
    unsigned long long unkB8;
    unsigned long long unkC0;
    unsigned int BusyList;        // 0xC8
};

// Unlinks every slot whose target is missing or not in state 1 or 2; returns the remaining count.
int BSQueuedResourceCollection_DoGetBusyHandleCount_BSStaticTriShapeDB(UnkSlotList* list)
{
    unsigned int* link = &list->BusyList;
    for (unsigned int index = list->BusyList; index != 0xFFFFFFFF; index = *link)
    {
        UnkTarget* target = list->slots.Slots()[index].target;
        if (target)
        {
            unsigned int state = target->flags & 0x70000000;
            if (state == 0x10000000 || state == 0x20000000)
            {
                link = &list->slots.Slots()[index].next;
                continue;
            }
        }
        *link = list->slots.Slots()[index].next;
        --list->uiBusyCount;
    }
    return list->uiBusyCount;
}

// @f4 0x141c8a2f0  bsmain/BSStaticTriShapeDB.cpp:677
namespace ns_BSStaticTriShapeDB_CsgStream_DoGetName {
struct Stream {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void target();
};
struct CsgStream {
    char m_pad[0x88];
    Stream* m_obj;
};

void BSStaticTriShapeDB_CsgStream_DoGetName(CsgStream* self) { self->m_obj->target(); }
}   // namespace ns_BSStaticTriShapeDB_CsgStream_DoGetName

// @f4 0x141c8a300  bsresource/BSResourceEntryDB.h:1371
namespace ns_BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_DoLoadIfSameOrBetter {
extern "C" void BSResource_EntryDBBase_PopIfSameOrBetter_BSStaticTriShapeDB(char*, int, unsigned char);
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_DoLoadIfSameOrBetter(char* self, int aPriority) { BSResource_EntryDBBase_PopIfSameOrBetter_BSStaticTriShapeDB(self + 0x100, aPriority, 1); }
}   // namespace ns_BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_DoLoadIfSameOrBetter

// @f4 0x141c8a310  bsresource/BSResourceEntryDB.h:1369
namespace ns_BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_DoMergeLoadsFromTo {
struct Object;

struct Object
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
};

void BSResource_Streamer_Reschedule_BSStaticTriShapeDB(void*);

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_DoMergeLoadsFromTo(Object* apArg1)
{
    BSResource_Streamer_Reschedule_BSStaticTriShapeDB(&apArg1->m200);
}
}   // namespace ns_BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_DoMergeLoadsFromTo

// @f4 0x141c8a320  bsmain/BSQueuedResourceCollection.h:213
namespace ns_BSQueuedResourceCollection_DoOnRequeue_BSStaticTriShapeDB {
void BSQueuedResourceCollection_ProcessBusyHandles_lambda_4336fd2a(void* apThis, int* apValue);

void BSQueuedResourceCollection_DoOnRequeue_BSStaticTriShapeDB(void* apThis, void* aeOldPriority, int aeNewPriority)
{
	int iValue = aeNewPriority;
	BSQueuedResourceCollection_ProcessBusyHandles_lambda_4336fd2a(apThis, &iValue);
}
}   // namespace ns_BSQueuedResourceCollection_DoOnRequeue_BSStaticTriShapeDB

// @f4 0x141c8a340  bsmain/BSStaticTriShapeDB.cpp:517
namespace ns_BSStaticTriShapeDB_CsgStream_DoOpen {
int BSStaticTriShapeDB_CsgStream_DoOpen()
{
    return BSResource::EC_NONE;
}
}   // namespace ns_BSStaticTriShapeDB_CsgStream_DoOpen

// @f4 0x141c8a350  bsmain/BSStaticTriShapeDB.cpp:660
namespace ns_BSStaticTriShapeDB_CsgStream_DoPrefetchAt {
namespace BSResource {
enum ErrorCode {
    kNone = 0,
    kInvalid = 8
};

class Stream {
public:
    virtual void vfn00();
    virtual void vfn08();
    virtual void vfn10();
    virtual void vfn18();
    virtual void vfn20();
    virtual void vfn28();
    virtual void vfn30();
    virtual void vfn38();
    virtual void vfn40();
    virtual void vfn48();
    virtual void vfn50();
    virtual ErrorCode DoPrefetchAt(unsigned __int64 aBytes, unsigned __int64 aOffset, unsigned int aPriority) const = 0;

    ErrorCode PrefetchAt(unsigned __int64 aBytes, unsigned __int64 aOffset, unsigned int aPriority) const {
        if ((uiFlags & 1) != 0) {
            return kInvalid;
        }
        return DoPrefetchAt(aBytes, aOffset, aPriority);
    }

    uint32_t uiTotalSize;
    uint32_t uiFlags;
};
}

template <class T>
struct BSTSmartPointer {
    T* pPtr;
    T* operator->() const { return pPtr; }
};

namespace BSStaticTriShapeDB {
struct CsgPageEntry {
    uint32_t CompressedSize;
    uint32_t FileOffset;
};

class CsgStream : public BSResource::Stream {
public:
    uint64_t CacheProt_CriticalSection_DebugInfo;
    uint64_t unk18;
    uint64_t CacheProt_CriticalSection_OwningThread;
    uint64_t CacheProt_CriticalSection_LockSemaphore;
    uint64_t CacheProt_CriticalSection_SpinCount;
    const unsigned int EntryCount;
    const unsigned int TableSize;
    char* pMemoryRoot;
    uint64_t PageCache_pAvail;
    uint64_t PageCache_pLRU;
    uint64_t PageCache_ppTable;
    uint64_t PageCache_pInfoA;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t PageCache_pMemory;
    uint64_t unk80;
    BSTSmartPointer<BSResource::Stream> Source;
    CsgPageEntry* pEntries;
    unsigned __int64 CurrentOffset;

private:
    virtual BSResource::ErrorCode DoPrefetchAt(unsigned __int64 aBytes, unsigned __int64 aOffset, unsigned int aPriority) const;
};

// src: PC_PDB_2019 0x141c8a350
BSResource::ErrorCode CsgStream::DoPrefetchAt(unsigned __int64 aBytes, unsigned __int64 aOffset, unsigned int aPriority) const {
    BSResource::ErrorCode eResult = BSResource::kInvalid;
    uint64_t uiStartPage = aOffset >> 16;
    {
    uint64_t endPage = (aBytes + aOffset) >> 16;
    if (uiStartPage < endPage && endPage < EntryCount) {
        const uint32_t& uiStartOffset = pEntries[uiStartPage].FileOffset;
        const CsgPageEntry& rEnd = pEntries[endPage];
        uint64_t bytes = rEnd.FileOffset - uiStartOffset + rEnd.CompressedSize;
        eResult = (BSResource::ErrorCode)(Source->PrefetchAt(bytes, uiStartOffset, aPriority));
      }
    }
    return eResult;
}
}
}   // namespace ns_BSStaticTriShapeDB_CsgStream_DoPrefetchAt

// @f4 0x141c8a3c0  bsmain/BSStaticTriShapeDB.cpp:603
namespace ns_BSStaticTriShapeDB_CsgStream_DoRead {
struct CsgStream { char pad00[0x98]; unsigned __int64 CurrentOffset; };   // the members used here

uint64_t BSStaticTriShapeDB_CsgStream_DoReadAt(CsgStream*, uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t BSStaticTriShapeDB_CsgStream_DoRead(CsgStream* self, uint64_t apBuffer, uint64_t aBytes, uint64_t arRead)
{
    const uint64_t value1 = self->CurrentOffset;
    const uint64_t callResult1 = BSStaticTriShapeDB_CsgStream_DoReadAt(self, apBuffer, aBytes, value1, arRead);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arRead);
    self->CurrentOffset = (self->CurrentOffset + value3);
    return callResult1;
}
}   // namespace ns_BSStaticTriShapeDB_CsgStream_DoRead

// @f4 0x141c8a400  bsmain/BSStaticTriShapeDB.cpp:525
namespace ns_BSStaticTriShapeDB_CsgStream_DoReadAt {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION*);

// src: zlib 1.2.7 public interface
typedef unsigned char Bytef;
struct z_stream {
    Bytef* next_in;
    unsigned int avail_in;
    unsigned long total_in;
    Bytef* next_out;
    unsigned int avail_out;
    unsigned long total_out;
    char* msg;
    internal_state* state;
    void* (*zalloc)(void*, unsigned int, unsigned int);
    void (*zfree)(void*, void*);
    void* opaque;
    int data_type;
    unsigned long adler;
    unsigned long reserved;
};

extern "C" int inflateInit_(z_stream*, const char*, int);
extern "C" int inflate(z_stream*, int);
extern "C" int inflateReset(z_stream*);
extern "C" int inflateEnd(z_stream*);

typedef void* (*AllocFn)(void*, unsigned int, unsigned int);
typedef void (*FreeFn)(void*, void*);
static __forceinline void InitFieldsA(z_stream* d, AllocFn a, FreeFn f) {
    d->zalloc = a; d->zfree = f; d->opaque = nullptr;
}
static __forceinline void InitFieldsB(z_stream* d, AllocFn a, FreeFn f) {
    d->zalloc = a; d->opaque = nullptr; d->zfree = f;
}
static __forceinline void InitFieldsC(z_stream* d, AllocFn a, FreeFn f) {
    d->opaque = nullptr; d->zfree = f; d->zalloc = a;
}
static __forceinline void SetInputA(z_stream* d, Bytef* data, unsigned int sz) {
    d->next_in = data; d->avail_in = sz;
}
static __forceinline void SetInputB(z_stream* d, Bytef* data, unsigned int sz) {
    d->avail_in = sz; d->next_in = data;
}
static __forceinline void SetInputC(z_stream* d, unsigned int sz, Bytef* data) {
    d->avail_in = sz; d->next_in = data;
}
static __forceinline void SetInputD(z_stream* d, unsigned int sz, Bytef* data) {
    d->next_in = data; d->avail_in = sz;
}

enum { Z_SYNC_FLUSH = 2 };

static inline void SwapScratch(MemoryManager::AutoScrapBuffer& scratch, MemoryManager::AutoScrapBuffer&& temporary)
{
    std::swap(temporary.pPtr, scratch.pPtr);
}

// src: PC_PDB_2019 and modding community
namespace BSResource {
enum ErrorCode { kSuccess = 0, kUnsupported = 8 };

class Stream {
public:
    virtual ~Stream();
    virtual ErrorCode DoOpen();
    virtual void DoClose();
    virtual uint64_t DoGetKey() const;
    virtual void DoGetInfo();
    virtual ErrorCode DoRead(void*, uint64_t, uint64_t&) const;
    virtual ErrorCode DoWrite(const void*, uint64_t, uint64_t&);
    virtual ErrorCode DoReadAt(void*, uint64_t, uint64_t, uint64_t&) const;

    unsigned int uiTotalSize;
    unsigned int uiFlags;
};

inline ErrorCode DoReadAt(const Stream* stream, void* buffer, uint64_t size, uint64_t offset, uint64_t& read)
{
    if (stream->uiFlags & 1)
        return kUnsupported;
    return stream->DoReadAt(buffer, size, offset, read);
}
}

// src: PC_PDB_2019 and the native critical-section interface
struct BSCriticalSection {
    void Lock() { EnterCriticalSection(&section); }
    void Unlock() { LeaveCriticalSection(&section); }

    _RTL_CRITICAL_SECTION section;
};

// src: PC_PDB_2019 for the page cache types and methods
namespace BSBTreeFile {
struct PageInfo {
    uint64_t pLeft;          // src: Reasoned from page lookup by key
    PageInfo* pRight;    // src: Reasoned from the LRU operations
    PageInfo* next;
};

class PageInfoTable {
public:
    bool AcquireInfo(PageInfo*&, uint64_t, uint64_t&, uint64_t&, uint64_t);
    void ReleaseInfo(PageInfo*&);

    PageInfo** pAvail;  // src: Reasoned from the page-table constructor
    unsigned int capacity;
    unsigned int entryCount;
    PageInfo* ppTable;
    PageInfo* pInfoA;
    PageInfo* mostRecent;
    PageInfo* freeEntries;
};

template <unsigned int PageShift>
struct PageCache {
    PageInfoTable table;
    char* pMemory;           // src: Reasoned from the page address calculation
    uint64_t pageCount;

    char* AcquirePage(uint64_t key, uint64_t& cached, uint64_t& dirty, uint64_t pageCount, PageInfo*& info)
    {
        info = nullptr;
        if (table.AcquireInfo(info, key, cached, dirty, pageCount))
            return pMemory + ((info - table.pInfoA) << PageShift);
        return nullptr;
    }

    void ReleasePage(char* page)
    {
        PageInfo* info = table.pInfoA + (static_cast<uint64_t>(page - pMemory) >> PageShift);
        table.ReleaseInfo(info);
    }
};
}

// src: PC_PDB_2019 0x141c8a400
namespace BSStaticTriShapeDB {
struct CsgPageEntry {
    unsigned int CompressedSize;  // src: Reasoned from the compressed source read
    unsigned int FileOffset;
};

class CsgStream : public BSResource::Stream {
    virtual BSResource::ErrorCode DoReadAt(void* apBuffer, uint64_t aBytes, uint64_t aOffset, uint64_t& arRead) const throw();
    static void* __cdecl zscrapAllocate(void*, unsigned int, unsigned int);
    static void __cdecl zscrapDeallocate(void*, void*);

    mutable BSCriticalSection CacheProt;
    const unsigned int EntryCount;
    const unsigned int TableSize;
    char* pMemoryRoot;
    mutable BSBTreeFile::PageCache<16> PageCache;
    BSResource::Stream* Source;
    CsgPageEntry* pEntries;
    uint64_t CurrentOffset;
};
}

// src: PC_PDB_2019 0x141c8a400
BSResource::ErrorCode BSStaticTriShapeDB::CsgStream::DoReadAt(
    void* apBuffer, uint64_t aBytes, uint64_t aOffset, uint64_t& arRead) const throw()
{
    char* pcurr = static_cast<char*>(apBuffer);
    MemoryManager::AutoScrapBuffer buf;
    uint64_t remain = aBytes;
    z_stream* pzstream = nullptr;
    z_stream*& decRef = pzstream;
    uint64_t nread = 0;
    uint64_t dirty = 0;
    uint64_t cached = 0;
    BSResource::ErrorCode eresult = BSResource::kSuccess;
    uint64_t pageIndex = aOffset >> 16;
    aOffset = static_cast<uint16_t>(aOffset);

    for (; pageIndex < EntryCount; ++pageIndex) {
        if (!remain || eresult != BSResource::kSuccess)
            break;

        const uint64_t pageSize = 1u << 16;
        const uint64_t available = pageSize - aOffset;
        const uint64_t bytesToCopy = remain < available ? remain : available;
        BSAutoLock<BSCriticalSection> lock(CacheProt);
        BSBTreeFile::PageInfo* info;
        char* page = PageCache.AcquirePage(pageIndex + 1, dirty, cached, 1, info);

        if (!cached) {
            uint64_t compressedRead = 0;
            if (!pzstream) {
                SwapScratch(buf, MemoryManager::AutoScrapBuffer(2 * pageSize + sizeof(z_stream), 8));
                pzstream = reinterpret_cast<z_stream*>(static_cast<char*>(buf.pPtr) + 2 * pageSize);
                memset(pzstream, 0, sizeof(*pzstream));
                InitFieldsA(pzstream, zscrapAllocate, zscrapDeallocate);
                inflateInit_(pzstream, "1.2.7", sizeof(*pzstream));
            }

            eresult = BSResource::DoReadAt(Source, buf.pPtr, pEntries[pageIndex].CompressedSize,
                                         pEntries[pageIndex].FileOffset, compressedRead);
            if (eresult == BSResource::kSuccess) {
                const CsgPageEntry* entries = pEntries;
                pzstream->avail_out = static_cast<unsigned int>(pageSize);
                pzstream->next_out = reinterpret_cast<Bytef*>(page);
                const unsigned int compressedSize = entries[pageIndex].CompressedSize;
                Bytef* compressedData = static_cast<Bytef*>(buf.pPtr);
                SetInputA(pzstream, compressedData, compressedSize);
                inflate(pzstream, Z_SYNC_FLUSH);
            }
            inflateReset(pzstream);
        }

        memcpy_s(pcurr, bytesToCopy, page + aOffset, bytesToCopy);
        remain -= bytesToCopy;
        nread += bytesToCopy;
        aOffset = 0;
        pcurr += bytesToCopy;
        PageCache.ReleasePage(page);
    }

    if (pzstream)
        inflateEnd(pzstream);
    arRead = nread;
    return eresult;
}
}   // namespace ns_BSStaticTriShapeDB_CsgStream_DoReadAt

// @f4 0x141c8a730  bsmain/BSQueuedResourceCollection.h:230
namespace ns_BSQueuedResourceCollection_DoRegisterPostFlush_BSStaticTriShapeDB {
struct Object
{
    uint8_t unknown000[0xf];
    uint8_t unknown00f;
    uint8_t unknown010[0x50];
    uint8_t unknown060;
};

extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_IEntryDB_RegisterPostFlushNotify(void* manager, void* field, uint8_t flag);

void BSQueuedResourceCollection_DoRegisterPostFlush_BSStaticTriShapeDB(Object* object)
{
    void* field = object ? &object->unknown060 : nullptr;
    BSResource_IEntryDB_RegisterPostFlushNotify(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, field, object->unknown00f);
}
}   // namespace ns_BSQueuedResourceCollection_DoRegisterPostFlush_BSStaticTriShapeDB

// @f4 0x141c8a750  bsmain/BSStaticTriShapeDB.cpp:622
namespace ns_BSStaticTriShapeDB_CsgStream_DoSeek {
struct CsgStream {
    uint8_t pad0[8];
    uint32_t uiTotalSize;
    uint8_t pad1[0x98 - 0xc];
    int64_t CurrentOffset;
};

// src: reasoned
int32_t BSStaticTriShapeDB_CsgStream_DoSeek(CsgStream* self, int64_t aOffset, int32_t aeWhence, int64_t* arPos) {
    int64_t pos = self->CurrentOffset;
    int64_t iendPos = self->uiTotalSize;
    switch (aeWhence) {
    case BSResource::SM_SET: pos = aOffset; break;
    case BSResource::SM_CUR: pos += aOffset; break;
    case BSResource::SM_END: pos = iendPos + aOffset; break;
    }
    if (pos < 0) pos = 0;
    else if (pos >= iendPos) pos = iendPos;
    self->CurrentOffset = pos;
    *arPos = pos;
    return BSResource::EC_NONE;
}
}   // namespace ns_BSStaticTriShapeDB_CsgStream_DoSeek

// @f4 0x141c8a7b0  bsmain/BSStaticTriShapeDB.cpp:654
// src: REASONED clears the output field and returns the constant result.
uint32_t ClearQwordOutputAt0AndReturn8(const void*, const void*, const void*, uint64_t* arWrite) {
    arWrite[0] = 0;
    return BSResource::EC_UNSUPPORTED;
}

// @f4 0x141c8a8a0  bsresource/BSResourceEntryDB.h:966
void* BSResource_EntryBucketQueue_Process_BSStaticTriShapeDB(void* part, void** object);

// src: reasoned; BSResource_EntryBucketQueue_Process_BSStaticTriShapeDB on the +0x240600 part with the address of a copy of the object pointer. Name unknown.
void BSResource_EntryDBBase_FlushReleaseQueue_BSStaticTriShapeDB(char* object)
{
    void* self = object;
    BSResource_EntryBucketQueue_Process_BSStaticTriShapeDB(object + 0x240600, &self);
}

// @f4 0x141c8a8c0  bsresource/BSResourceEntryDB.h:1700
namespace ns_BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_FlushReleases_bool {
extern "C" void BSResource_EntryBucketQueue_Process_BSStaticTriShapeDB(void* target, void** pptr);

struct BSResource_EntryDBBase {
    uint8_t arr[0x240600];
    unsigned char ReleaseQueue[0x3008];
};

struct Obj {
    uint8_t pad00[0x100];
    BSResource_EntryDBBase inner;
};

// Flushes either all staged chunks or a single chunk from the inner buffer to the target sink.
// src: reasoned name
void FlushRange(Obj* self, bool abFullQueue) {
    if (abFullQueue) {
        BSResource_EntryDBBase* p = &self->inner;
        void* ptr = p->arr;
        for (int i = 0; i < 0x200; ++i) {
            BSResource_EntryBucketQueue_Process_BSStaticTriShapeDB(p->ReleaseQueue, &ptr);
        }
    } else {
        BSResource_EntryDBBase* p = &self->inner;
        void* ptr = p->arr;
        BSResource_EntryBucketQueue_Process_BSStaticTriShapeDB(p->ReleaseQueue, &ptr);
    }
}
}   // namespace ns_BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_FlushReleases_bool

// @f4 0x141c8a940  bsresource/BSResourceEntryDB.h:1691
namespace ns_BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_FlushReleases {
// Hands the object's +0x100 block, by pointer to a local, to the container the block holds at +0x240600.
// src: reasoned name unknown; kept as the placeholder.

struct Block {
    uint8_t unk00[0x240600];
    uint8_t container[8];
};

struct Owner {
    uint8_t unk00[0x100];
    Block block;
};

void BSResource_EntryBucketQueue_Process_BSStaticTriShapeDB(void* container, Block** item);

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_FlushReleases(Owner* owner)
{
    Block* item = &owner->block;
    BSResource_EntryBucketQueue_Process_BSStaticTriShapeDB(item->container, &item);
}
}   // namespace ns_BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_FlushReleases

// @f4 0x141c8a970  bsmain/BSQueuedResourceCollection.h:249
namespace ns_BSQueuedResourceCollection_ForceLoad_BSStaticTriShapeDB {
struct BSQueuedResourceCollection { char pad00[0x78]; unsigned int uiBusyCount; };   // the members used here

void BSQueuedResourceCollection_ProcessBusyHandles_lambda_02472ac0(void* apThis, void* apOut);

void BSQueuedResourceCollection_ForceLoad_BSStaticTriShapeDB(BSQueuedResourceCollection* apThis)
{
	char acBuffer[8];
	BSQueuedResourceCollection_ProcessBusyHandles_lambda_02472ac0(apThis, acBuffer);
	apThis->uiBusyCount = 0;
}
}   // namespace ns_BSQueuedResourceCollection_ForceLoad_BSStaticTriShapeDB

// @f4 0x141c8a990  bsmain/BSQueuedResourceCollection.h:182
namespace ns_BSQueuedResourceCollection_GenerateKey_BSStaticTriShapeDB {
extern volatile long IOTask_iStaticCounter;
extern volatile long IOTask_iStaticOffset;

union QueueKey {
    uint64_t value;
    struct { uint16_t sequence; uint16_t serialLow; uint16_t serialHigh; uint8_t type; uint8_t priority; } parts;
};

namespace BSResource { template<class Traits> class EntryDB; }
namespace BSStaticTriShapeDB { struct DBTraits; }
template<class Database, unsigned Capacity>
class BSQueuedResourceCollection {
public:
    virtual void GenerateKey();
    QueueKey iKey;
};

// src: PC_PDB_2019 0x141c8a990
template<>
void BSQueuedResourceCollection<BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>, 2>::GenerateKey() {
    const unsigned int sequence = _InterlockedIncrement(&IOTask_iStaticCounter);
    const unsigned char priority = iKey.parts.priority;
    const unsigned int serial = _InterlockedIncrement(&IOTask_iStaticOffset);
    iKey.value = static_cast<unsigned short>(sequence) + ((uint64_t(4) << 48) + ((int64_t(serial) << 16) + (uint64_t(priority) << 56)));
}
}   // namespace ns_BSQueuedResourceCollection_GenerateKey_BSStaticTriShapeDB

// @f4 0x141c8a9e0  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_BSSHA1 {
bool BSTBTreePolicy_Search_BSSHA1(void* object, void* a, void* b);

struct BSTHashMapBase {
    char unk00[0x10];
    void* pRoot;  // 10
};

// src: reasoned; forwards to BSTBTreePolicy_Search_BSSHA1 on the +0x10 object with the address of the third argument; false without one. Name unknown.
bool BSTHashMapBase_GetAt_BSSHA1(BSTHashMapBase* owner, void* aKey, void* aValue)
{
    void* copy = aValue;
    if (owner->pRoot) {
        return BSTBTreePolicy_Search_BSSHA1(owner->pRoot, aKey, &copy);
    }
    return false;
}
}   // namespace ns_BSTHashMapBase_GetAt_BSSHA1

// @f4 0x141c8aa10  bssystem/BSTBTreeFile.h:1798
namespace ns_BSBTreeFile_PGFSEDL_GetAt_BSStaticTriShapeDB {
struct Entry
{
    uint32_t NameID[3];
    uint32_t BaseOffset;
    void* Stream;
    void* VertexDesc;
    uint32_t VertexCount;
    uint32_t IndexCount;
};

struct StreamRecordPage
{
    Entry records[102];
    uint32_t pageLink;
    uint32_t pageIndex;
    uint32_t pageFlags;
    uint32_t countAndFlags;
};

Entry* BSStaticTriShapeDB_Index_Entry_operator_assign(Entry* destination, const Entry* source);

bool BSBTreeFile_PGFSEDL_GetAt_BSStaticTriShapeDB(const StreamRecordPage* apNode, uint32_t auiPos, Entry* arEntry)
{
    const uint32_t count = apNode->countAndFlags & 0x7fffffff;
    const bool bresult = auiPos < count;
    if (bresult)
        BSStaticTriShapeDB_Index_Entry_operator_assign(arEntry, &apNode->records[auiPos]);
    return bresult;
}
}   // namespace ns_BSBTreeFile_PGFSEDL_GetAt_BSStaticTriShapeDB

// @f4 0x141c8aa50  bscore/bstbtree.h:338
namespace ns_BSTBTreePolicy_GetAtImpl_BSSHA1 {
bool BSTBTreePolicy_Search_BSSHA1(void* object, void* a, void* b);

struct BSTBTreePolicy {
    char unk00[0x8];
    void* pRoot;  // 08
};

// src: reasoned; forwards to BSTBTreePolicy_Search_BSSHA1 on the +0x08 object with the address of the third argument; false without one. Name unknown.
bool BSTBTreePolicy_GetAtImpl_BSSHA1(BSTBTreePolicy* owner, void* arKey, void* arValue)
{
    void* extractor = arValue;
    if (owner->pRoot) {
        return BSTBTreePolicy_Search_BSSHA1(owner->pRoot, arKey, &extractor);
    }
    return false;
}
}   // namespace ns_BSTBTreePolicy_GetAtImpl_BSSHA1

// @f4 0x141c8aa80  bsresource/BSResourceEntryDB.h:795
namespace ns_BSResource_EntryDBBase_GetEntry_BSStaticTriShapeDB {
extern char BSResource_REntryCache_NoOpFunctor_BSStaticTriShapeDB[];

struct Item;
struct Key;

struct Table
{
    char data[8];
};

struct BSResource_EntryDBBase
{
    char pad0[0x80];
    Table table;      // 0x80
};

struct GuardRef
{
    void** hr;
};

void BSResource_SDirectory2_GetReader(void** handle) throw();
void BSResource_SDirectory2_HandlePolicy_ReleaseReader(void* handle) throw();

Item* BSResource_REntryCache_Acquire_BSStaticTriShapeDB_CpuBuffer(Table* table, Key* key, const char* name) throw();
Item* BSResource_REntryCache_AcquireIfExist_BSStaticTriShapeDB(Table* table, Key* key) throw();
Item* BSResource_REntryCache_Acquire_lambda_4efdf1a5(Table* table, Key* key, GuardRef* ref) throw();
bool BSResource_SDirectory2_Exists(void* handle, Key* key) throw();

bool BSResource_EntryDBBase_GetEntry_BSStaticTriShapeDB(BSResource_EntryDBBase* self, Key* arNameID, Item** out, bool abCreateIfNotExist)
{
    Item* pentry;
    if (abCreateIfNotExist)
    {
        pentry = BSResource_REntryCache_Acquire_BSStaticTriShapeDB_CpuBuffer(&self->table, arNameID, BSResource_REntryCache_NoOpFunctor_BSStaticTriShapeDB);
    }
    else
    {
        pentry = BSResource_REntryCache_AcquireIfExist_BSStaticTriShapeDB(&self->table, arNameID);
        if (!pentry)
        {
            void* handle;
            BSResource_SDirectory2_GetReader(&handle);
            if (BSResource_SDirectory2_Exists(handle, arNameID))
            {
                GuardRef createStream;
                createStream.hr = &handle;
                pentry = BSResource_REntryCache_Acquire_lambda_4efdf1a5(&self->table, arNameID, &createStream);
            }
            BSResource_SDirectory2_HandlePolicy_ReleaseReader(handle);
        }
    }
    *out = pentry;
    return pentry != 0;
}
}   // namespace ns_BSResource_EntryDBBase_GetEntry_BSStaticTriShapeDB

// @f4 0x141c8abd0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_EntryDB_BSStaticTriShapeDB {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSStaticTriShapeDB[];
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void* BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_ctor(void*);

void BSTSingletonSDM_InitSDM_EntryDB_BSStaticTriShapeDB()
{
    if (BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB = BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSStaticTriShapeDB);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_EntryDB_BSStaticTriShapeDB

// @f4 0x141c8ac00  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_BSStaticTriShapeDB_Manager {
extern unsigned char BSTSingletonSDMOpStaticBuffer_BSStaticTriShapeDB_Manager_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_BSStaticTriShapeDB_Manager;
void* BSStaticTriShapeDB_Manager_ctor(void*);

void BSTSingletonSDM_InitSDM_BSStaticTriShapeDB_Manager()
{
    if (BSTSingletonSDMBase_pinstanceS_BSStaticTriShapeDB_Manager == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSStaticTriShapeDB_Manager = BSStaticTriShapeDB_Manager_ctor(BSTSingletonSDMOpStaticBuffer_BSStaticTriShapeDB_Manager_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSStaticTriShapeDB_Manager

// @f4 0x141c8ac30  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_EntryDB_BSStaticTriShapeDB {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSStaticTriShapeDB[];
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void* BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_ctor(void*);

void BSTSingletonSDMBase_InitSDM_EntryDB_BSStaticTriShapeDB()
{
    if (BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB = BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSStaticTriShapeDB);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_EntryDB_BSStaticTriShapeDB

// @f4 0x141c8ac60  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_BSStaticTriShapeDB_Manager {
extern unsigned char BSTSingletonSDMOpStaticBuffer_BSStaticTriShapeDB_Manager_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_BSStaticTriShapeDB_Manager;
void* BSStaticTriShapeDB_Manager_ctor(void*);

void BSTSingletonSDMBase_InitSDM_BSStaticTriShapeDB_Manager()
{
    if (BSTSingletonSDMBase_pinstanceS_BSStaticTriShapeDB_Manager == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSStaticTriShapeDB_Manager = BSStaticTriShapeDB_Manager_ctor(BSTSingletonSDMOpStaticBuffer_BSStaticTriShapeDB_Manager_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSStaticTriShapeDB_Manager

// @f4 0x141c8ae00  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSStaticTriShapeDB {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
}

// BSTSingletonSDM_KillSDM_BSStaticTriShapeDB: release the global singleton.
void BSTSingletonSDM_KillSDM_BSStaticTriShapeDB()
{
    void* obj = BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
    if (obj) {
        void** vt = *(void***)obj;
        ((void(__fastcall*)(void*, uint32_t))vt[0])(obj, 0);
        BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSStaticTriShapeDB

// @f4 0x141c8ae30  bscore/bstsingleton.h:128
// BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBSStaticTriShapeDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBSStaticTriShapeDB_DBTraits();
};

extern BSResource_EntryDBBSStaticTriShapeDB_DBTraits* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>>>>
struct BSResource_EntryDBBSStaticTriShapeDB_DBTraitsSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBSStaticTriShapeDB_DBTraitsSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB_global) {
        BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB_global->~BSResource_EntryDBBSStaticTriShapeDB_DBTraits();
        BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB_global = nullptr;
    }
}

// @f4 0x141c8aeb0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSStaticTriShapeDB {
struct BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEvent;  // BSTEventSink<BSStaticTriShapeDB::PSGRegisteredEvent>

// BSTArray<BSTEventSink<BSStaticTriShapeDB::PSGRegisteredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSStaticTriShapeDB

// @f4 0x141c8af60  bscore/bstbtree.h:952
namespace ns_BSTBTreePolicy_MoveToNode_BSSHA1 {
void BSTBTreePolicy_MoveToNode_BSSHA1(int64_t apDestNode,uint32_t auiDestIndex,int64_t apSourceNode,uint64_t auiSourceIndex,uint32_t auiCount)

{

  if (auiCount != 0) {

    memcpy_s((void*)(apDestNode + (uint64_t)auiDestIndex * 0x28), (size_t)((uint64_t)auiCount * 0x28), (const void*)(apSourceNode + (auiSourceIndex & 0xffffffff) * 0x28), (size_t)((uint64_t)auiCount * 0x28));

    memcpy_s((void*)(apDestNode + ((uint64_t)auiDestIndex + 0x65) * 8), (size_t)((uint64_t)auiCount * 8), (const void*)(apSourceNode + ((auiSourceIndex & 0xffffffff) + 0x65) * 8), (size_t)((uint64_t)auiCount * 8));

  }

  return;

}
}   // namespace ns_BSTBTreePolicy_MoveToNode_BSSHA1

// @f4 0x141c8b030  bscore/bstbtree.h:1100
namespace ns_BSTBTreePolicy_NewNode_BSSHA1 {
extern "C" void *BSTObjectArenaHeapAlloc_Allocate(void *pool, unsigned int size);

// src: reasoned name - pops a node from the pool's free list, allocating a fresh 0x400-byte block when the list is empty, and clears the node's link and state fields.
struct BSTBTreePolicy
{
    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    void *pRoot;
    void *pAvailNodes;

    void *PopFreeNode();
};

void *BSTBTreePolicy::PopFreeNode()
{
    void *presult = this->pAvailNodes;

    if (presult != 0) {
        this->pAvailNodes = *(void **)((char *)presult + 0x320);
    } else {
        presult = BSTObjectArenaHeapAlloc_Allocate(this, 0x400);
        this->uiAllocatedSize += 0x14;
    }

    *(void **)((char *)presult + 0x320) = 0;
    *(unsigned int *)((char *)presult + 0x3c8) = 0;
    return presult;
}
}   // namespace ns_BSTBTreePolicy_NewNode_BSSHA1

// @f4 0x141c8b080  bssystem/BSTBTreeFile.h:1619
uint64_t BSBTreeFile_MemoryPager_AllocatePage(uint64_t, uint64_t);

uint64_t BSBTreeFile_BPTree_NewPage_BSStaticTriShapeDB(uint64_t self, uint64_t arResult)
{
    uint64_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self);
    outputValue1 = 0;
    const uint64_t callResult1 = BSBTreeFile_MemoryPager_AllocatePage(value1, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value4 = outputValue1;
    *reinterpret_cast<uint64_t*>(arResult) = value4;
    return callResult1;
}

// @f4 0x141c8b0b0  bssystem/BSTBTreeFile.h:1633
namespace ns_BSBTreeFile_BPTree_NewRoot_BSStaticTriShapeDB {
struct BSBTreeFile_BPTree;
struct Local20;
struct Local8;
struct ID;
struct Type4_8;

struct BSBTreeFile_BPTree
{
	unsigned __int64 pFPol;
	Type4_8* pRoot;
	char pad10[0xc];
	unsigned int uiDepth;
};

struct Local20
{
	unsigned __int64 u0;
};

struct Local8
{
	unsigned __int64 u0;
};

struct ID
{
	unsigned int uiFile;
	unsigned int uiExt;
	unsigned int uiDir;
};

struct Type4_8
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	char pad0c[0x984];
	unsigned __int64 u990;
	unsigned __int64 u998;
	char pad9a0[0x65c];
	unsigned int uffc;
};

unsigned char BSBTreeFile_MemoryPager_AllocatePage(unsigned __int64, void*, void*);
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void*, size_t, const void*, size_t);

void BSBTreeFile_BPTree_NewRoot_BSStaticTriShapeDB(BSBTreeFile_BPTree* apThis, ID* arKey, unsigned __int64 auiRight)
{
	Local8 kLocal8;
	Local20 uinewPage;
	unsigned __int64 v0 = apThis->pFPol;
	uinewPage.u0 = 0;
	kLocal8.u0 = 0;
	unsigned char allocatePage = BSBTreeFile_MemoryPager_AllocatePage(v0, &kLocal8, &uinewPage);
	if ((unsigned char)allocatePage)
	{
	memcpy_s((void*)kLocal8.u0, 0x1000, apThis->pRoot, 0x1000);
	Type4_8* v1 = apThis->pRoot;
	unsigned __int64 v2 = uinewPage.u0;
	if (v1)
	{
	v1->u0 = arKey->uiFile;
	v1->u4 = arKey->uiExt;
	unsigned int v3 = arKey->uiDir;
	v1->u8 = v3;
	}
	v1->u990 = v2;
	v1->u998 = auiRight;
	v1->uffc = 1;
	++apThis->uiDepth;
	}
}
}   // namespace ns_BSBTreeFile_BPTree_NewRoot_BSStaticTriShapeDB

// @f4 0x141c8b150  bsresource/bsresourceentrycache.h:69
namespace ns_BSResource_REntryCache_NoOpFunctor_BSStaticTriShapeDB {
// Same code as 0x140043a30 (matched). Original name unknown.

void BSResource_REntryCache_NoOpFunctor_BSStaticTriShapeDB()
{
}
}   // namespace ns_BSResource_REntryCache_NoOpFunctor_BSStaticTriShapeDB

// @f4 0x141c8b160  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSStaticTriShapeDB_PSGRegisteredEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

namespace BSStaticTriShapeDB {
class PSGRegisteredEvent;
}
class BSTEventSource_BSStaticTriShapeDB_PSGRegisteredEvent;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const BSStaticTriShapeDB::PSGRegisteredEvent* event, BSTEventSource_BSStaticTriShapeDB_PSGRegisteredEvent* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_BSStaticTriShapeDB_PSGRegisteredEvent {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_BSStaticTriShapeDB_PSGRegisteredEvent_Notify(const BSStaticTriShapeDB::PSGRegisteredEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_BSStaticTriShapeDB_PSGRegisteredEvent::BSTEventSource_BSStaticTriShapeDB_PSGRegisteredEvent_Notify(const BSStaticTriShapeDB::PSGRegisteredEvent* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_BSStaticTriShapeDB_PSGRegisteredEvent_Notify

// @f4 0x141c8b460  bsmain/BSStaticTriShapeDB.cpp:368
namespace ns_BSStaticTriShapeDB_Index_OnClearRegistry {
void BSReadWriteLock_LockForWrite(BSReadWriteLock* apLock) throw();
void BSReadWriteLock_UnlockWrite(BSReadWriteLock* apLock) throw();

class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock& arLock) throw() : pLock(&arLock) { BSReadWriteLock_LockForWrite(pLock); }
    ~BSAutoWriteLock() throw() { if (pLock) BSReadWriteLock_UnlockWrite(pLock); }
    BSReadWriteLock* pLock;
};

struct BSBTreeFile_BPTree_Cursor_PageEntry
{
    void* pPage;
    uint64_t uiPageIndex;

    BSBTreeFile_BPTree_Cursor_PageEntry() throw() : pPage(0), uiPageIndex(0) {}
};

struct Cursor
{
    BSBTreeFile_BPTree_Cursor_PageEntry PageA[3];
    uint32_t uiPosA[3];
    uint32_t uiDepth;

    Cursor() throw() : uiDepth(0)
    {
        memset(uiPosA, 0, sizeof(uiPosA));
    }

    ~Cursor() throw()
    {
        if (uiDepth) {
            uint32_t i = uiDepth - 1;
            for (;;) {
                PageA[i].uiPageIndex = 0;
                uiPosA[i] = 0;
                uint32_t uiIdx = i;
                --i;
                if (uiIdx == 0)
                    break;
            }
        }
    }
};

struct NOOPFunctor
{
    char pad;
};

struct BPTree
{
    char pad[0x20];
};

struct Index
{
    BPTree Tr;
    BSReadWriteLock Lock;
    void OnClearRegistry();
};

void BSBTreeFile_BPTree_CursorClearEach_BSStaticTriShapeDB(BPTree* apTree, Cursor* apCursor, NOOPFunctor* apFunctor) throw();

void Index::OnClearRegistry()
{
    BSAutoWriteLock lock(Lock);
    {
        Cursor cursor;
        NOOPFunctor functor;
        BSBTreeFile_BPTree_CursorClearEach_BSStaticTriShapeDB(&Tr, &cursor, &functor);
    }
}
}   // namespace ns_BSStaticTriShapeDB_Index_OnClearRegistry

// @f4 0x141c8b4f0  bsmain/BSQueuedResourceCollection.h:244
namespace ns_BSQueuedResourceCollection_OnErrorImpl_BSStaticTriShapeDB {
// Does nothing (an empty override or callback).
void BSQueuedResourceCollection_OnErrorImpl_BSStaticTriShapeDB()
{
}
}   // namespace ns_BSQueuedResourceCollection_OnErrorImpl_BSStaticTriShapeDB

// @f4 0x141c8b500  bscore/BSTObjectArena.h:66
namespace ns_BSTObjectArena_PageEnd_Builder {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_PageEnd_Builder(Obj* apPage) { return (Obj*)(apPage + 0x2000); }
}   // namespace ns_BSTObjectArena_PageEnd_Builder

// @f4 0x141c8b510  bscore/BSTObjectArena.h:66
void* BSTObjectArena_PageEnd_CpuBuffer(void* apPage)
{
    return (void*)((uintptr_t)apPage + 0x400);
}

// @f4 0x141c8b520  bscore/BSTObjectArena.h:68
void* BSTObjectArena_PageEndT_BSStaticTriShapeDB(void* apPage)
{
    return (void*)((uintptr_t)apPage + 0x400);
}

// @f4 0x141c8b530  bsresource/bsresourceentryqueue.h:71
namespace ns_BSResource_EntryQueue_Pop_BSStaticTriShapeDB {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct BSResource_Entry {
    uint8_t pad[0x18];
    BSResource_Entry* pNext;
};

struct BSResource_EntryQueue {
    long Lock;
    uint32_t pad_04;
    BSResource_Entry* pHead;
    BSResource_Entry** ppTail;
};

// Pops the head of a lock-protected queue into *out; returns whether one was taken.
bool BSResource_EntryQueue_Pop_BSStaticTriShapeDB(BSResource_EntryQueue* queue, BSResource_Entry** arpEntry)
{
    unsigned int spins = 0;
    while (_InterlockedCompareExchange(&queue->Lock, 1, 0) != 0) {
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
    bool popped;
    BSResource_Entry* pentry = queue->pHead;
    if (pentry) {
        *arpEntry = pentry;
        queue->pHead = pentry->pNext;
        pentry->pNext = 0;
        popped = true;
        if (queue->pHead == 0)
            queue->ppTail = &queue->pHead;
    } else {
        popped = false;
    }
    _mm_mfence();
    _InterlockedExchange(&queue->Lock, 0);
    return popped;
}
}   // namespace ns_BSResource_EntryQueue_Pop_BSStaticTriShapeDB

// @f4 0x141c8b7a0  bsresource/BSResourceEntryDB.h:947
namespace ns_BSResource_EntryDBBase_PopIfSameOrBetter_BSStaticTriShapeDB {
struct BSResource_EntryDBTraits_CArgs
{
    uint8_t pad[0x18];
    BSFixedString NameText;
};

struct BSResourceEntry
{
    void* m0;
};

struct EntryDBBase
{
    uint8_t pad0[0x100];
    void* field100;
    bool BSResource_EntryDBBase_PopIfSameOrBetter_BSStaticTriShapeDB(unsigned int aPriority, bool abSkipIfBusy);
};

void BSFixedString_ctor(void*);
void BSFixedString_dtor(void* object);
BSResourceEntry* BSResource_Streamer_PopRequestIfSameOrBetter_BSStaticTriShapeDB(void*, unsigned int, BSResource_EntryDBTraits_CArgs&);
bool BSResource_EntryDBBase_LoadEntryFromQueue_BSStaticTriShapeDB(void*, BSResourceEntry*, const BSResource_EntryDBTraits_CArgs&, bool);

bool EntryDBBase::BSResource_EntryDBBase_PopIfSameOrBetter_BSStaticTriShapeDB(unsigned int aPriority, bool abSkipIfBusy)
{
    BSResource_EntryDBTraits_CArgs cargs;
    BSFixedString_ctor(&cargs.NameText);

    BSResourceEntry* pentry = BSResource_Streamer_PopRequestIfSameOrBetter_BSStaticTriShapeDB((uint8_t*)this + 0x100, aPriority, cargs);
    bool bresult = pentry != nullptr;
    if (bresult)
    {
        if (!BSResource_EntryDBBase_LoadEntryFromQueue_BSStaticTriShapeDB(this, pentry, cargs, abSkipIfBusy))
        {
            pentry = BSResource_Streamer_PopRequestIfSameOrBetter_BSStaticTriShapeDB((uint8_t*)this + 0x100, aPriority, cargs);
            if (pentry != nullptr)
            {
                do
                {
                    if (BSResource_EntryDBBase_LoadEntryFromQueue_BSStaticTriShapeDB(this, pentry, cargs, abSkipIfBusy))
                        break;
                    pentry = BSResource_Streamer_PopRequestIfSameOrBetter_BSStaticTriShapeDB((uint8_t*)this + 0x100, aPriority, cargs);
                } while (pentry != nullptr);
            }
        }
    }

    BSFixedString_dtor(&cargs.NameText);
    return bresult;
}
}   // namespace ns_BSResource_EntryDBBase_PopIfSameOrBetter_BSStaticTriShapeDB

// @f4 0x141c8baa0  bsmain/BSStaticTriShapeDB.cpp:407
namespace ns_BSStaticTriShapeDB_Manager_ProcessEvent {
struct Index
{
	char Tr_pFPol[0x8];
};

struct Manager
{
	char pad00[0x10];
	Index Registry;
};
void BSStaticTriShapeDB_Index_OnClearRegistry(void* apThis);

int BSStaticTriShapeDB_Manager_ProcessEvent(Manager* apThis)
{
	BSStaticTriShapeDB_Index_OnClearRegistry(&apThis->Registry);
	return Continue;
}
}   // namespace ns_BSStaticTriShapeDB_Manager_ProcessEvent

// @f4 0x141c8bad0  bsresource/bsresourcestreamer.h:273
namespace ns_BSResource_Streamer_PruneHeadProcessed_BSStaticTriShapeDB {
struct BSResource_Entry {
    uint32_t NameID[3];
    uint32_t Ctrl;
};

struct BSResource_StreamerTraits_StreamRequest {
    uint64_t fields0[2];
    BSResource_StreamerTraits_StreamRequest* pLeft;
    BSResource_StreamerTraits_StreamRequest* pRight;
    uint64_t ppRoot;
    uintptr_t ParentAndBlack;
    void** ppTableSlot;
    BSResource_Entry* pEntry;

    BSResource_StreamerTraits_StreamRequest* GetParent() const {
        return reinterpret_cast<BSResource_StreamerTraits_StreamRequest*>(ParentAndBlack & ~static_cast<uintptr_t>(1));
    }
};

struct BSResource_Streamer {
    uint8_t headerData[0x240490];
    BSResource_StreamerTraits_StreamRequest* pLowest;
    void* pTombstone;
    uint32_t TableActive;
};

extern void BSTIntrusiveRBTree_Remove_BSStaticTriShapeDB(BSResource_StreamerTraits_StreamRequest* node);

// src: reasoned name (prune expired RB-tree front entries onto free list)
BSResource_StreamerTraits_StreamRequest* PruneExpiredTreeNodes(BSResource_Streamer* owner, BSResource_StreamerTraits_StreamRequest** appDeadHead) {
    BSResource_StreamerTraits_StreamRequest* cur = owner->pLowest;
    while (cur != 0) {
        BSResource_Entry* obj = cur->pEntry;
        if (obj != 0) {
            uint32_t st = obj->Ctrl & 0x70000000u;
            if (st != 0x30000000u && st != 0x40000000u && st != 0x50000000u) {
                break;
            }
        }
        BSResource_StreamerTraits_StreamRequest* child = cur;
        BSResource_StreamerTraits_StreamRequest* next = 0;
        if (cur->pRight != 0) {
            next = cur->pRight;
            while (next->pLeft != 0) {
                next = next->pLeft;
            }
        } else {
            BSResource_StreamerTraits_StreamRequest* parent = cur->GetParent();
            while (parent != 0 && next == 0) {
                if (parent->pLeft == child) {
                    next = parent;
                } else {
                    child = parent;
                    parent = parent->GetParent();
                }
            }
        }
        if (cur == owner->pLowest) {
            owner->pLowest = next;
        }
        BSTIntrusiveRBTree_Remove_BSStaticTriShapeDB(cur);
        *cur->ppTableSlot = owner->pTombstone;
        cur->ppTableSlot = 0;
        --owner->TableActive;
        cur->pRight = *appDeadHead;
        *appDeadHead = cur;
        cur = next;
    }
    return cur;
}
}   // namespace ns_BSResource_Streamer_PruneHeadProcessed_BSStaticTriShapeDB

// @f4 0x141c8bd40  bsresource/BSResourceEntryDB.h:549
namespace ns_BSResource_EntryDBBase_QueueToStreamer_BSStaticTriShapeDB {
namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    uint32_t Ctrl;
};

struct BSFixedString {
    const char* pData;
};

struct CArgs {
    uint64_t f0;
    uint32_t f8;
    uint32_t fc;
    uint32_t f10;
    uint8_t f14;
    BSFixedString str;
};

} // namespace BSResource

extern "C" {
BSResource::BSFixedString* BSFixedString_ctor_char(BSResource::BSFixedString* dst, const char* src);
BSResource::BSFixedString* BSFixedString_ctor_2(BSResource::BSFixedString* dst, const BSResource::BSFixedString* src);
void BSFixedString_dtor(BSResource::BSFixedString* str);
bool BSResource_Streamer_Request_BSStaticTriShapeDB(void* streamer, BSResource::Entry* entry, uint32_t prio, const BSResource::CArgs* args);
bool BSResource_EntryDBBase_PopIfSameOrBetter_BSStaticTriShapeDB(void* db, uint32_t prio, bool flag);
void BSResource_EntryDBBase_LoadEntryFromQueue_BSStaticTriShapeDB(void* db, BSResource::Entry* entry, const BSResource::CArgs* args, uint32_t flag);
}

namespace BSResource {

struct EntryDBBase {
    uint8_t pad0[0x100];
    uint8_t kStreamer[8];

    uint32_t QueueToStreamer(const char* apPath, Entry* apEntry, uint32_t auiPriority, const CArgs& arArgs);
};

// Queues a resource entry to the streamer or loads it synchronously if the streamer queue is full.
// src: PC_PDB_2019 0x141c8bd40
uint32_t EntryDBBase::QueueToStreamer(const char* apNameText, Entry* apEntry, uint32_t aPriority, const CArgs& arUserArgs) {
    BSFixedString tmp;
    BSFixedString* pTmp = BSFixedString_ctor_char(&tmp, apNameText);

    CArgs cargs;
    cargs.f0 = arUserArgs.f0;
    cargs.f8 = arUserArgs.f8;
    cargs.fc = arUserArgs.fc;
    cargs.f10 = arUserArgs.f10;
    cargs.f14 = arUserArgs.f14;
    BSFixedString_ctor_2(&cargs.str, pTmp);
    BSFixedString_dtor(&tmp);

    uint32_t popPriority = aPriority ? (aPriority - 1) : 0;
    uint32_t eresult = 6;
    while (!BSResource_Streamer_Request_BSStaticTriShapeDB(kStreamer, apEntry, aPriority, &cargs)) {
        if (!BSResource_EntryDBBase_PopIfSameOrBetter_BSStaticTriShapeDB(this, popPriority, true)) {
            BSResource_EntryDBBase_LoadEntryFromQueue_BSStaticTriShapeDB(this, apEntry, &cargs, 0);
            eresult = ((apEntry->Ctrl & 0x70000000u) != 0x30000000u) ? 1u : 0u;
            break;
        }
    }

    BSFixedString_dtor(&cargs.str);
    return eresult;
}

} // namespace BSResource
}   // namespace ns_BSResource_EntryDBBase_QueueToStreamer_BSStaticTriShapeDB

// @f4 0x141c8be60  bscore/bstevent.h:131
namespace ns_BSTEventSource_BSStaticTriShapeDB_PSGRegisteredEvent_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct BSTEventSource_BSStaticTriShapeDB_PSGRegisteredEvent
{
	BSSpinLock mLock;
	PointerArray pSinksA;
	PointerArray pPendingRegistersA;
	PointerArray pPendingUnregistersA;
	uint8_t cNotifying;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_BSStaticTriShapeDB_PSGRegisteredEvent_RegisterSink(BSTEventSource_BSStaticTriShapeDB_PSGRegisteredEvent* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->mLock, 0);
	if (lists->cNotifying > 0)
		lists->pPendingRegistersA.AddUnique(pSink);
	else
		lists->pSinksA.AddUnique(pSink);
	uint32_t index = lists->pPendingUnregistersA.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pPendingUnregistersA.RemoveAt(index);
	lists->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_BSStaticTriShapeDB_PSGRegisteredEvent_RegisterSink

// @f4 0x141c8c020  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSStaticTriShapeDB {
void BSTArray_RemoveFast_BSStaticTriShapeDB(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BSStaticTriShapeDB

// @f4 0x141c8c080  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_Builder {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* blk);
struct BSTObjectArena_Page {
    char cBuffer[0x2000];
    BSTObjectArena_Page* pNext;
};
struct BSTObjectArena {
    BSTObjectArena_Page* pHead;
    BSTObjectArena_Page** ppTail;
    BSTObjectArena_Page* pCurr;
    BSTObjectArena_Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
};
void BSTObjectArena_RemoveHeadPage_Builder(BSTObjectArena* q, bool abFreeMemory) {
    BSTObjectArena_Page* h = q->pHead;
    BSTObjectArena_Page* pnext = h->pNext;
    if (h == q->pCurr) {
        q->ppTail = &q->pHead;
        q->pCurrAddPos = 0;
        q->pCurrHeadPos = 0;
        q->pCurr = 0;
    } else {
        q->pCurrHeadPos = (char*)pnext;
    }
    if (abFreeMemory) {
        BSTObjectArenaHeapAlloc_Deallocate(q, h);
        q->pHead = pnext;
    } else {
        h->pNext = q->pAvail;
        q->pAvail = q->pHead;
        q->pHead = pnext;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_Builder

// @f4 0x141c8c100  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_CpuBuffer {
struct Entry
{
    uint8_t unknown000[0x400];
    Entry* parent;
};

struct BSTObjectArena
{
    uint8_t unknown000[0x8];
    Entry* pHead;
    Entry** ppTail;
    Entry* pCurr;
    Entry* pAvail;
    Entry* pCurrAddPos;
    Entry* pCurrHeadPos;
};

void BSTObjectArenaScrapAlloc_Deallocate(BSTObjectArena* list, Entry* entry);

void BSTObjectArena_RemoveHeadPage_CpuBuffer(BSTObjectArena* list, bool abFreeMemory)
{
    Entry** headLink = &list->pHead;
    Entry* head = *headLink;
    Entry* parent = head->parent;
    if (head == list->pCurr)
    {
        list->ppTail = headLink;
        list->pCurrAddPos = NULL;
        list->pCurrHeadPos = NULL;
        list->pCurr = NULL;
    }
    else
    {
        list->pCurrHeadPos = parent;
    }
    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(list, head);
        *headLink = parent;
    }
    else
    {
        Entry* stored = list->pAvail;
        head->parent = stored;
        Entry* previousHead = *headLink;
        *headLink = parent;
        list->pAvail = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_CpuBuffer

// @f4 0x141c8c180  bsresource/bsresourceentrycache.h:881
namespace ns_BSResource_REntryCache_RemoveTombstones_BSStaticTriShapeDB {
extern "C" void BSTObjectArenaScrapAllocBase_ctor(void* q);
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void* q, size_t size);
extern "C" void BSTObjectArena_dtor_CpuBuffer(void* q);
extern "C" uint8_t BSResource_REntryCache_deadbeef_BSStaticTriShapeDB;

struct Entry {
    uint32_t NameID_uiFile;
};

struct BSResource_REntryCache {
    uint64_t f00;
    Entry** ppTable;
    uint32_t TableSize;
    uint32_t TombstoneCount;
    uint32_t Active;

    void RehashClearTombstones();
};

struct Page {
    Entry* cBuffer[128];
    Page* pNext;
};

struct Iter {
    Entry** cur;
    Page* page;

    Iter(Entry** c, Page* p) : cur(c), page(p) {}
    bool operator!=(const Iter& o) const { return cur != o.cur; }
    void operator++() {
        ++cur;
        if (cur >= page->cBuffer + 128) {
            page = page->pNext;
            if (page) {
                cur = page->cBuffer;
            }
        }
    }
};

struct Alloc {
    uint64_t pScrapHeap;
    Alloc() { BSTObjectArenaScrapAllocBase_ctor(this); }
};

struct BSTObjectArena {
    Alloc alloc;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    Entry** pCurrAddPos;
    Entry** pCurrHeadPos;
    uint32_t Size;

    BSTObjectArena()
        : alloc()
        , pHead(NULL)
        , ppTail(&pHead)
        , pCurr(NULL)
        , pAvail(NULL)
        , pCurrAddPos(NULL)
        , pCurrHeadPos(NULL)
        , Size(0) {
    }

    ~BSTObjectArena() {
        BSTObjectArena_dtor_CpuBuffer(this);
    }

    Entry** AllocSlot() {
        if (!pCurr || pCurrAddPos == pCurr->cBuffer + 128) {
            Page* page = pAvail;
            if (page) {
                pAvail = page->pNext;
            } else {
                page = (Page*)BSTObjectArenaScrapAlloc_Allocate(this, sizeof(Page));
            }
            if (page) {
                page->pNext = NULL;
                *ppTail = page;
                ppTail = &page->pNext;
                pCurr = page;
            } else {
                pCurr = NULL;
            }
            if (!pCurrHeadPos) {
                pCurrHeadPos = (Entry**)pCurr;
            }
            pCurrAddPos = pCurr->cBuffer;
        }
        ++Size;
        return pCurrAddPos++;
    }

    Entry** EndPtr() const {
        Entry** e = pCurrAddPos;
        if (pCurr && e >= pCurr->cBuffer + 128 && pCurr->pNext) {
            e = pCurr->pNext->cBuffer;
        }
        return e;
    }

    Iter Begin() const {
        return (pCurrHeadPos == pCurrAddPos)
            ? Iter(EndPtr(), NULL)
            : Iter(pHead ? pCurrHeadPos : NULL, pHead);
    }

    Iter End() const {
        return Iter(EndPtr(), NULL);
    }
};

// Rehashes table buckets to purge tombstone sentinels using a temporary chunk queue.
// src: reasoned name
void BSResource_REntryCache::RehashClearTombstones() {
    if (Active != 0) {
        BSTObjectArena arena;
        for (uint32_t i = 0; i < TableSize; ++i) {
            Entry* const* slot = &ppTable[i];
            Entry* e = *slot;
            if (e && e != (Entry*)&BSResource_REntryCache_deadbeef_BSStaticTriShapeDB) {
                Entry** dst = arena.AllocSlot();
                if (dst) {
                    *dst = *slot;
                }
            }
        }

        memset(ppTable, 0, (size_t)TableSize * 8);
        TombstoneCount = 0;

        Iter it = arena.Begin();
        Iter end = arena.End();
        while (it != end) {
            Entry* e = *it.cur;
            uint32_t mask = TableSize - 1;
            Entry** b = ppTable;
            uint32_t idx = e->NameID_uiFile & mask;
            uint32_t probes = mask;
            do {
                if (!b[idx]) {
                    b[idx] = e;
                    probes = 1;
                } else {
                    idx = (idx * 5 + 1) & mask;
                }
            } while (--probes != 0);
            ++it;
        }
    } else {
        memset(ppTable, 0, (size_t)TableSize * 8);
        TombstoneCount = 0;
    }
}
}   // namespace ns_BSResource_REntryCache_RemoveTombstones_BSStaticTriShapeDB

// @f4 0x141c8c510  bsresource/BSResourceEntryDB.h:1517
namespace ns_BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_RequestBypassStreamLookup {
// src: reasoned name unknown; kept as the placeholder (EntryDB<BSStaticTriShapeDB::DBTraits>::RequestBypassStreamLookup).
// Acquires (or creates) the cache entry for an id; a new entry is queued to the streamer with the given stream.

namespace BSResource {
struct ID;
}
struct Stream;
struct Args;

struct Entry
{
    uint8_t unk00[0xc];
    long Ctrl;
};

void BSResource_REntryCache_NoOpFunctor_BSStaticTriShapeDB(const Entry& entry);   // the acquire callback

struct EntryCache
{
    Entry* BSResource_REntryCache_Acquire_BSStaticTriShapeDB_CpuBuffer(const BSResource::ID& id, void (*callback)(const Entry&));   // Acquire
};

struct BSResource_RHandleType
{
    BSResource_RHandleType& BSResource_RHandleType_operator_assign_BSStaticTriShapeDB(Entry* entry);   // RHandleType::operator=

    Entry* pEntry;
};

uint32_t BSResource_EntryDBBaseUtil_RequestUserCreateAction_BSTSmartPointer(Entry* entry, Stream* const& stream);   // RequestUserCreateAction

struct EntryDBBase
{
    uint32_t BSResource_EntryDBBase_QueueToStreamer_BSStaticTriShapeDB(const char* path, Entry* entry, unsigned int priority, const Args& args);

    uint8_t unk00[0x80];
    EntryCache cache;
};

struct LocalEntryDB
{
    uint32_t BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_RequestBypassStreamLookup(const BSResource::ID& arID, BSResource_RHandleType& arResult, unsigned int aPriority,
                           const Args& aArgs, Stream* const& aspUseStream);

    uint8_t unk00[0x100];
    EntryDBBase base;
};

uint32_t LocalEntryDB::BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_RequestBypassStreamLookup(const BSResource::ID& arID, BSResource_RHandleType& arResult, unsigned int aPriority,
                                         const Args& aArgs, Stream* const& aspUseStream)
{
    EntryDBBase* db = &base;
    uint32_t eresult = 8;
    Entry* entry = db->cache.BSResource_REntryCache_Acquire_BSStaticTriShapeDB_CpuBuffer(arID, BSResource_REntryCache_NoOpFunctor_BSStaticTriShapeDB);
    if (entry)
    {
        if (arResult.pEntry == entry)
            arResult.BSResource_RHandleType_operator_assign_BSStaticTriShapeDB(0);
        eresult = BSResource_EntryDBBaseUtil_RequestUserCreateAction_BSTSmartPointer(entry, aspUseStream);
        if (eresult == 1)
        {
            _InterlockedIncrement(&entry->Ctrl);
            eresult = db->BSResource_EntryDBBase_QueueToStreamer_BSStaticTriShapeDB(0, entry, aPriority, aArgs);
        }
    }
    arResult.BSResource_RHandleType_operator_assign_BSStaticTriShapeDB(entry);
    return eresult;
}
}   // namespace ns_BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_RequestBypassStreamLookup

// @f4 0x141c8c5d0  bsresource/BSResourceEntryDB.h:1483
namespace ns_BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_RequestUserCreate {
// BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_RequestUserCreate: finds the object for a key in the owner's table (BSResource_REntryCache_Acquire_BSStaticTriShapeDB_CpuBuffer with the matcher BSResource_REntryCache_NoOpFunctor_BSStaticTriShapeDB) and
// hands it to the given holder (BSResource_RHandleType_operator_assign_BSStaticTriShapeDB); when the holder already holds that object it is cleared first. Returns
// BSResource_EntryDBBaseUtil_RequestUserCreateAction_BSResourceEntryDB's answer for the object, or 8 when there is none. The owner, its table, the holder and the object are
// private stand-ins in own words.

struct FoundObject;
struct ObjectTable;

typedef void (*Matcher)(void* item);

void BSResource_REntryCache_NoOpFunctor_BSStaticTriShapeDB(void* item);   // the matcher
FoundObject* BSResource_REntryCache_Acquire_BSStaticTriShapeDB_CpuBuffer(ObjectTable* table, void* key, Matcher matcher);
uint32_t BSResource_EntryDBBaseUtil_RequestUserCreateAction_BSResourceEntryDB(FoundObject* object);

struct BSResource_RHandleType
{
    void BSResource_RHandleType_operator_assign_BSStaticTriShapeDB(FoundObject* object);   // holds the object

    FoundObject* pEntry;
};

struct ObjectTable
{
    uint8_t unknown000[0x8];
};

struct BSResource_EntryDB_BSStaticTriShapeDB_DBTraits
{
    uint32_t BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_RequestUserCreate(void* key, BSResource_RHandleType& holder);

    uint8_t unknown000[0x180];
    ObjectTable table;
};

uint32_t BSResource_EntryDB_BSStaticTriShapeDB_DBTraits::BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_RequestUserCreate(void* arID, BSResource_RHandleType& arResult)
{
    uint32_t eresult = 8;
    FoundObject* found = BSResource_REntryCache_Acquire_BSStaticTriShapeDB_CpuBuffer(&table, arID, BSResource_REntryCache_NoOpFunctor_BSStaticTriShapeDB);
    if (found)
    {
        if (arResult.pEntry == found)
            arResult.BSResource_RHandleType_operator_assign_BSStaticTriShapeDB(0);
        eresult = BSResource_EntryDBBaseUtil_RequestUserCreateAction_BSResourceEntryDB(found);
    }
    arResult.BSResource_RHandleType_operator_assign_BSStaticTriShapeDB(found);
    return eresult;
}
}   // namespace ns_BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_RequestUserCreate

// @f4 0x141c8c640  bsresource/bsresourcestreamer.h:478
namespace ns_BSResource_Streamer_Reschedule_BSStaticTriShapeDB {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

namespace StaticTriShapeStreaming {

enum { RequestCapacity = 16384, TableCapacity = 2 * RequestCapacity };

struct ResourceEntry {
    unsigned NameID_uiFile, NameID_uiExt, NameID_uiDir;
    volatile unsigned Ctrl;
    bool queued() const {
        unsigned state = Ctrl & 0x70000000;
        return state != 0x30000000 && state != 0x40000000 && state != 0x50000000;
    }
};

struct StreamRequest {
    uint64_t KeyHigh, KeyLow;
    unsigned priority() const { return unsigned(KeyHigh >> 32); }
    void setPriority(unsigned value) {
        KeyHigh = (KeyHigh & 0xffffffffULL) | (uint64_t(value) << 32);
    }

    StreamRequest *pLeft, *pRight, **ppRoot;
    uintptr_t ParentAndBlack;
    StreamRequest** ppTableSlot;
    ResourceEntry* pEntry;

    StreamRequest* parent() const {
        return reinterpret_cast<StreamRequest*>(ParentAndBlack & ~uintptr_t(1));
    }
    StreamRequest* successor() {
        StreamRequest* child = this;
        StreamRequest* result = 0;
        if (pRight) {
            result = pRight;
            while (result->pLeft) {
                result = result->pLeft;
            }
        } else {
            for (StreamRequest* up = parent(); up && !result;) {
                if (up->pLeft == child) {
                    result = up;
                } else {
                    child = up;
                    up = up->parent();
                }
            }
        }
        return result;
    }
    bool active() const { return pEntry && pEntry->queued(); }
};

struct RequestList {
    StreamRequest* head;
    RequestList() : head(0) {}
    void push(StreamRequest* r) {
        StreamRequest* previous = head;
        head = r;
        r->pRight = previous;
    }
};

struct SpinWait {
    unsigned count;
    SpinWait() : count(0) {}
    void wait() {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

struct BSNonReentrantSpinLock {
    long uiLock;
    void acquire() {
        SpinWait spin;
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0) {
            spin.wait();
        }
        _mm_mfence();
    }
    void release() {
        _mm_mfence();
        _InterlockedExchange(&uiLock, 0);
    }
};

struct QueueGuard {
    BSNonReentrantSpinLock* lock;
    QueueGuard(BSNonReentrantSpinLock& mutex) : lock(&mutex) { lock->acquire(); }
    void release() {
        if (lock) {
            lock->release();
        }
    }
};

struct IncomingQueue {
    StreamRequest* QueueA[TableCapacity];
    __declspec(align(128)) volatile unsigned uiQueueStart;
    __declspec(align(128)) volatile unsigned uiQueueFetched;
    __declspec(align(128)) volatile unsigned uiQueueEnd;
    __declspec(align(128)) volatile unsigned uiQueueAlloced;
};

struct StreamRequestKey {
    const StreamRequest* req;
    StreamRequestKey(const StreamRequest* p) : req(p) {}
    bool operator<(const StreamRequestKey& other) const {
        return (req->KeyHigh < other.req->KeyHigh) |
               ((req->KeyHigh == other.req->KeyHigh) & (req->KeyLow < other.req->KeyLow));
    }
};
struct Streamer;
extern StreamRequest BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB;
extern StreamRequest* BSTIntrusiveRBTree_Search_BSStaticTriShapeDB(StreamRequest*, const StreamRequestKey&);
extern void BSTIntrusiveRBTree_Remove_BSStaticTriShapeDB(StreamRequest*);
extern void BSTIntrusiveRBTree_Insert_BSStaticTriShapeDB(StreamRequest**, StreamRequest*, StreamRequest**);
extern StreamRequest* BSTLocklessQueue_PtrMultiProdCons_Next_BSStaticTriShapeDB(IncomingQueue*);
extern void BSResource_Streamer_ReleaseRequestList_BSStaticTriShapeDB(Streamer*, StreamRequest**);

struct Streamer {
    StreamRequest* pTableA[TableCapacity];
    StreamRequest Queue_ObjectA[RequestCapacity];
    IncomingQueue Queue_Queued, Queue_Free;
    unsigned char CArgsA[RequestCapacity][32];
    BSNonReentrantSpinLock SchedProtect;
    __declspec(align(64)) StreamRequest RescheduleSearchRequest;
    unsigned IDGen;
    StreamRequest *pRoot, *pLowest, *pTombstone;
    unsigned TableActive;

    static StreamRequestKey keyFor(const StreamRequest* node) {
        return node ? StreamRequestKey(node) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB);
    }
    void insert(StreamRequest* item) {
        if (keyFor(item) < keyFor(pLowest)) {
            pLowest = item;
        }
        StreamRequest* result;
        BSTIntrusiveRBTree_Insert_BSStaticTriShapeDB(&pRoot, item, &result);
    }
    void retire(StreamRequest* item, RequestList& discard) {
        StreamRequest* const& tombstone = pTombstone;
        StreamRequest** slot = item->ppTableSlot;
        *slot = tombstone;
        StreamRequest* previous = discard.head;
        item->ppTableSlot = 0;
        --TableActive;
        discard.head = item;
        item->pRight = previous;
    }
    unsigned findFreeSlot(unsigned probe) const {
        unsigned slot = TableCapacity;
        unsigned remaining = TableCapacity;
        while (slot == TableCapacity) {
            if (!remaining) {
                break;
            }
            if (!pTableA[probe] || pTableA[probe] == pTombstone) {
                slot = probe;
            }
            --remaining;
            probe = (5 * probe + 1) & (TableCapacity - 1);
        }
        return slot;
    }
    void indexRequest(StreamRequest* item) {
        unsigned slot =
            findFreeSlot((reinterpret_cast<uintptr_t>(item->pEntry) >> 4) & (TableCapacity - 1));
        item->ppTableSlot = &pTableA[slot];
        *item->ppTableSlot = item;
        ++TableActive;
    }
};

// src: RTTI and modding community. The BSStaticTriShapeDB entry database forwards its load-priority
// merge to this streamer.
void BSResource_Streamer_Reschedule_BSStaticTriShapeDB(Streamer* queue, unsigned aOld, unsigned aNew) {
    RequestList discard;
    {
        QueueGuard guard(queue->SchedProtect);
        queue->RescheduleSearchRequest.setPriority(aNew + 1);
        StreamRequest* pending = 0;
        StreamRequest* item = BSTIntrusiveRBTree_Search_BSStaticTriShapeDB(queue->pRoot, &queue->RescheduleSearchRequest);
        while (item && item->priority() <= aOld) {
            StreamRequest* next = item->successor();
            if (item == queue->pLowest) {
                queue->pLowest = next;
            }
            BSTIntrusiveRBTree_Remove_BSStaticTriShapeDB(item);
            if (item->active()) {
                item->setPriority(aNew);
                item->pRight = pending;
                pending = item;
            } else {
                queue->retire(item, discard);
            }
            item = next;
        }
        StreamRequest* node = pending;
        while (node) {
            StreamRequest* next = node->pRight;
            queue->insert(node);
            node = next;
        }
        while (StreamRequest* entry = BSTLocklessQueue_PtrMultiProdCons_Next_BSStaticTriShapeDB(&queue->Queue_Queued)) {
            _mm_mfence();
            if (entry->active()) {
                unsigned priority = entry->priority();
                if (priority > aNew && priority <= aOld) {
                    entry->setPriority(aNew);
                }
                queue->insert(entry);
                queue->indexRequest(entry);
            } else {
                discard.push(entry);
            }
        }
        guard.release();
    }
    BSResource_Streamer_ReleaseRequestList_BSStaticTriShapeDB(queue, &discard.head);
}

} // namespace StaticTriShapeStreaming
}   // namespace ns_BSResource_Streamer_Reschedule_BSStaticTriShapeDB

// @f4 0x141c8ca30  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_Builder {
struct PointerPage
{
    void* entries[1024];
    PointerPage* next;
};

struct BSTObjectArena
{
    void* pHead;
    PointerPage** ppTail;
    PointerPage* pCurr;
    PointerPage* pAvail;
    void** pCurrAddPos;
    PointerPage* pCurrHeadPos;
    uint32_t Size;

    void** BSTObjectArena_Reserve_Builder();
};

void* BSTObjectArenaHeapAlloc_Allocate(BSTObjectArena* queue, size_t bytes);

void** BSTObjectArena::BSTObjectArena_Reserve_Builder()
{
    if (!pCurr || pCurrAddPos == pCurr->entries + 1024)
    {
        PointerPage* page = pAvail;
        if (page)
            pAvail = page->next;
        else
            page = static_cast<PointerPage*>(BSTObjectArenaHeapAlloc_Allocate(this, sizeof(PointerPage)));

        if (page)
        {
            PointerPage** link = &page->next;
            *link = 0;
            *ppTail = page;
            ppTail = link;
        }
        pCurr = page;
        pCurrAddPos = reinterpret_cast<void**>(page);
        if (!pCurrHeadPos)
            pCurrHeadPos = page;
    }
    void** slot = pCurrAddPos;
    ++Size;
    pCurrAddPos = reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(slot) + sizeof(*slot));
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_Builder

// @f4 0x141c8cac0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_CpuBuffer {
struct BSTObjectArena {
    char pad[0x10];
    SlotBlock** ppTail;
    SlotBlock* pCurr;
    SlotBlock* pAvail;
    void** pCurrAddPos;
    SlotBlock* pCurrHeadPos;
    unsigned int Size;
};

void* BSTObjectArenaScrapAlloc_Allocate(BSTObjectArena* queue, unsigned long long size);

void** BSTObjectArena_Reserve_CpuBuffer(BSTObjectArena* queue)
{
    if (queue->pCurr == 0 || queue->pCurrAddPos == queue->pCurr->slots + 128) {
        SlotBlock* block = queue->pAvail;
        if (block != 0) {
            queue->pAvail = block->next;
        } else {
            block = static_cast<SlotBlock*>(BSTObjectArenaScrapAlloc_Allocate(queue, sizeof(SlotBlock)));
        }
        if (block != 0) {
            block->next = 0;
            *queue->ppTail = block;
            queue->ppTail = &block->next;
        }
        queue->pCurr = block;
        queue->pCurrAddPos = block->slots;
        if (queue->pCurrHeadPos == 0) {
            queue->pCurrHeadPos = block;
        }
    }
    void** slot = queue->pCurrAddPos;
    ++queue->Size;
    queue->pCurrAddPos = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_CpuBuffer

// @f4 0x141c8cb50  bsresource/bsresourcestreamer.h:311
namespace ns_BSResource_Streamer_ScheduleRequestList_BSStaticTriShapeDB {
struct BSResource_StreamerTraits_StreamRequest {
    uint64_t KeyHigh;
    uint64_t KeyLow;
    void* pLeft;
    BSResource_StreamerTraits_StreamRequest* pRight; // here a list link: next
};

struct NodePtr {
    BSResource_StreamerTraits_StreamRequest* p;
    NodePtr(BSResource_StreamerTraits_StreamRequest* x) : p(x) {}
    NodePtr(const NodePtr& o) : p(o.p) {}
};

extern BSResource_StreamerTraits_StreamRequest BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB;
extern "C" void BSTIntrusiveRBTree_Insert_BSStaticTriShapeDB(void* tree, BSResource_StreamerTraits_StreamRequest* node, BSResource_StreamerTraits_StreamRequest** outInserted);

struct BSResource_Streamer {
    uint8_t headerBlock[0x240488];
    void* pRoot;
    BSResource_StreamerTraits_StreamRequest* pLowest;
};

static inline bool KeyLess(const BSResource_StreamerTraits_StreamRequest* a, const BSResource_StreamerTraits_StreamRequest* b) {
    return static_cast<bool>((a->KeyHigh < b->KeyHigh) | ((a->KeyHigh == b->KeyHigh) & (a->KeyLow < b->KeyLow)));
}

// src: reasoned name (splice singly-linked node list into intrusive 128-bit key-ordered tree at offset 0x240488)
void SpliceListToTree(BSResource_Streamer* owner, BSResource_StreamerTraits_StreamRequest** apHead) {
    BSResource_StreamerTraits_StreamRequest* preq = *apHead;
    while (preq != 0) {
        BSResource_StreamerTraits_StreamRequest* next = preq->pRight;
        NodePtr curMin = owner->pLowest ? NodePtr(owner->pLowest) : NodePtr(&BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB);
        if (KeyLess(preq, curMin.p)) {
            owner->pLowest = preq;
        }
        BSResource_StreamerTraits_StreamRequest* inserted;
        BSTIntrusiveRBTree_Insert_BSStaticTriShapeDB(&owner->pRoot, preq, &inserted);
        preq = next;
    }
    *apHead = 0;
}
}   // namespace ns_BSResource_Streamer_ScheduleRequestList_BSStaticTriShapeDB

// @f4 0x141c8cc10  bscore/bstintrusiverbtree.h:349
namespace ns_BSTIntrusiveRBTree_Search_BSStaticTriShapeDB {
struct TreeKey {
    uint64_t KeyHigh;
    uint64_t KeyLow;
};

inline bool operator<(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.KeyHigh == y.KeyHigh;
    bool lowLess = x.KeyLow < y.KeyLow;
    bool highLess = x.KeyHigh < y.KeyHigh;
    return sameHigh & lowLess | highLess;
}

inline bool operator>(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.KeyHigh == y.KeyHigh;
    bool lowMore = x.KeyLow > y.KeyLow;
    bool highMore = x.KeyHigh > y.KeyHigh;
    return sameHigh & lowMore | highMore;
}

struct BSResource_StreamerTraits_StreamRequest {
    TreeKey key;      // +0x00
    BSResource_StreamerTraits_StreamRequest* pLeft;   // +0x10
    BSResource_StreamerTraits_StreamRequest* pRight;  // +0x18
};

extern TreeKey BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB;

struct KeyRef {
    KeyRef(const TreeKey* key) : key(key) {}
    const TreeKey* key;
};

BSResource_StreamerTraits_StreamRequest* BSTIntrusiveRBTree_Search_BSStaticTriShapeDB(BSResource_StreamerTraits_StreamRequest* apTreeRoot, const TreeKey* const& arKey)
{
    BSResource_StreamerTraits_StreamRequest* pbestNode = 0;
    KeyRef kbest(&BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB);
    while (apTreeRoot) {
        const TreeKey& key = *arKey;
        bool sameHigh = kbest.key->KeyHigh == key.KeyHigh;
        bool sameLow = kbest.key->KeyLow == key.KeyLow;
        if (sameHigh & sameLow)
            break;
        const KeyRef& ref = apTreeRoot ? KeyRef(&apTreeRoot->key) : KeyRef(&BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB);
        if (!(*ref.key < key) && *ref.key < *kbest.key) {
            pbestNode = apTreeRoot;
            kbest = ref;
        }
        if (key < *ref.key)
            apTreeRoot = apTreeRoot->pLeft;
        else if (key > *ref.key)
            apTreeRoot = apTreeRoot->pRight;
    }
    return pbestNode;
}
}   // namespace ns_BSTIntrusiveRBTree_Search_BSStaticTriShapeDB

// @f4 0x141c8cd40  bssystem/BSTBTreeFile.h:1770
namespace ns_BSBTreeFile_PGFSEDL_Search_BSStaticTriShapeDB {
// src: PC_PDB_2019 0x141c8cd40

namespace BSResource {

struct FileID {
    uint32_t uiFile;
    uint32_t uiExt;

    __forceinline uint64_t GetValue64() const {
        return (static_cast<uint64_t>(uiExt) << 32) | uiFile;
    }
    __forceinline void SetValue64(uint64_t aVal) {
        uiFile = static_cast<uint32_t>(aVal);
        uiExt = static_cast<uint32_t>(aVal >> 32);
    }
    __forceinline FileID& operator=(const FileID& arOther) {
        SetValue64(arOther.GetValue64());
        return *this;
    }
    __forceinline bool operator==(const FileID& arOther) const {
        return GetValue64() == arOther.GetValue64();
    }
    __forceinline bool operator<(const FileID& arOther) const {
        return GetValue64() < arOther.GetValue64();
    }
    __forceinline bool operator>(const FileID& arOther) const {
        return GetValue64() > arOther.GetValue64();
    }
};

struct ID : FileID {
    uint32_t uiDir;

    __forceinline ID& operator=(const ID& arOther) {
        uiDir = arOther.uiDir;
        FileID::operator=(arOther);
        return *this;
    }
    __forceinline bool operator==(const ID& arOther) const {
        return (uiDir == arOther.uiDir) & FileID::operator==(arOther);
    }
    __forceinline bool operator<(const ID& arOther) const {
        return (uiDir < arOther.uiDir) | ((uiDir == arOther.uiDir) & FileID::operator<(arOther));
    }
    __forceinline bool operator>(const ID& arOther) const {
        return (uiDir > arOther.uiDir) | ((uiDir == arOther.uiDir) & FileID::operator>(arOther));
    }
};

class Stream {
public:
    virtual ~Stream();
    uint32_t pad08;
    long uiFlags;

    __forceinline void DecRef() {
        long expected = uiFlags;
        long oldVal;
        long newVal;
        do {
            oldVal = expected;
            newVal = oldVal - 0x1000;
            expected = _InterlockedCompareExchange(&uiFlags, newVal, oldVal);
        } while (expected != oldVal);
        if ((newVal & 0xfffff000) == 0) {
            delete this;
        }
    }
};

namespace Archive2 {
namespace Index {
class Pager;
struct EntryHeader {
    BSResource::ID NameID;
    uint8_t DataFileIndex;
    uint8_t ChunkCount;
    uint16_t ChunkOffsetOrType;
};
class Entry : public EntryHeader {
public:
    char Buffer[16];
    void* StringName;

    Entry(const Entry& arOther);
    ~Entry();
    Entry& operator=(const Entry& arOther);
    __forceinline const BSResource::ID& GetKey() const { return NameID; }
};
}
}

} // namespace BSResource

namespace BGSCombinedCellGeometryDB {
class CDXInfoKey {
public:
    uint64_t HighBits;
    uint64_t LowBits;

    __forceinline const CDXInfoKey& GetKey() const { return *this; }
    __forceinline bool operator==(const CDXInfoKey& o) const {
        return HighBits == o.HighBits && LowBits == o.LowBits;
    }
    __forceinline bool operator<(const CDXInfoKey& o) const {
        return HighBits < o.HighBits || (HighBits == o.HighBits && LowBits < o.LowBits);
    }
    __forceinline bool operator>(const CDXInfoKey& o) const {
        return HighBits > o.HighBits || (HighBits == o.HighBits && LowBits > o.LowBits);
    }
};
namespace CDX { class Pager; }
} // namespace BGSCombinedCellGeometryDB

namespace BSTextureArray {
class PagerType;
class MasterTexture;

struct Info {
    uint32_t uiWidth;
    uint32_t uiHeight;
    uint32_t uiFormat;
    uint32_t uiUserKey;

    __forceinline uint64_t Low64() const {
        return (static_cast<uint64_t>(uiHeight) << 32) | uiWidth;
    }
    __forceinline uint64_t High64() const {
        return (static_cast<uint64_t>(uiUserKey) << 32) | uiFormat;
    }
    __forceinline bool operator==(const Info& o) const {
        return Low64() == o.Low64() && High64() == o.High64();
    }
    __forceinline bool operator<(const Info& o) const {
        return Low64() <= o.Low64() && (Low64() != o.Low64() || High64() < o.High64());
    }
    __forceinline bool operator>(const Info& o) const {
        return o < *this;
    }
};

namespace MasterTextureDB {
struct Entry {
    Info Key;
    MasterTexture* pValue;

    __forceinline const Info& GetKey() const { return Key; }
};
}

class MasterTexture {
public:
    struct IDToVirtualEntry {
        BSResource::ID ID;
        uint32_t uiVirtualIndex;

        __forceinline const BSResource::ID& GetKey() const { return ID; }
    };
};

} // namespace BSTextureArray

namespace BSGraphics {
struct TextureHeader {
    uint64_t ui64;
};
}

namespace BSTextureStreamer {
class Pager;
struct TextureDescHeader {
    BSResource::ID ID;
    uint8_t ucDataFileIndex;
    uint8_t ucChunkCount;
    uint16_t usChunkOffset;
};
struct ChunkDesc {
    uint64_t uiDataFileOffset;
    uint32_t uiSize;
    uint32_t uiUncompressedSize;
    uint16_t usMipFirst;
    uint16_t usMipLast;
    uint32_t uiPadding;
};
template <class Hdr>
struct NativeDesc : TextureDescHeader {
    Hdr Info;
    ChunkDesc ChunkA[4];
    BSFixedString StreamName;

    NativeDesc(const NativeDesc& arOther);
    const NativeDesc& operator=(const NativeDesc& arOther);

    __forceinline const BSResource::ID& GetKey() const { return ID; }
};
}

namespace BSStaticTriShapeDB {
namespace Index {
class Pager;
struct Entry {
    BSResource::ID NameID;
    uint32_t BaseOffset;
    BSResource::Stream* Stream;
    uint64_t VertexDesc;
    uint32_t VertexCount;
    uint32_t IndexCount;

    Entry(const Entry& arOther);
    __forceinline ~Entry() {
        if (Stream) {
            Stream->DecRef();
        }
    }
    __forceinline const BSResource::ID& GetKey() const { return NameID; }
};
}
}

namespace BSBTreeFile {

template <class Pager, class NodePolicy, uint32_t MAX_DEPTH>
class BPTree {
public:
    struct NOOPFunctor {
        template <class T>
        __forceinline void operator()(T&) {}
    };
};

template <class Key, uint32_t PAGE_SIZE>
struct PageBasics {
    static const uint32_t FooterOffset = PAGE_SIZE - sizeof(uint32_t);
    static const uint32_t MaxInteriorKeys = ((PAGE_SIZE - 12U) / (sizeof(Key) + sizeof(uint64_t))) & ~1U;
    static const uint32_t HalfInteriorKeys = MaxInteriorKeys / 2;

    struct InteriorNode {
        Key KeyA[MaxInteriorKeys];
        uint64_t uiPageIndexA[MaxInteriorKeys + 1];
    };

    static __forceinline uint32_t GetInteriorCount(const InteriorNode* apNode) {
        return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(apNode) + FooterOffset);
    }
    static __forceinline void SetInteriorCount(InteriorNode* apNode, uint32_t auiCount) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(apNode) + FooterOffset) = auiCount;
    }
    static __forceinline uint32_t GetLeafCount(const void* apPage) {
        return *reinterpret_cast<const uint32_t*>(static_cast<const char*>(apPage) + FooterOffset) & 0x7fffffffU;
    }
    static __forceinline void SetLeafCount(void* apPage, uint32_t auiCount) {
        *reinterpret_cast<uint32_t*>(static_cast<char*>(apPage) + FooterOffset) = auiCount | 0x80000000U;
    }

    static void MoveToNode(InteriorNode* __restrict apDest, uint32_t auiDestPos, InteriorNode* __restrict apSrc, uint32_t auiSourcePos, uint32_t auiCount);
    static void ShiftRight(InteriorNode* apNode, uint32_t auiStart, uint32_t auiEnd);
    static void ShiftLeft(InteriorNode* apNode, uint32_t auiStart, uint32_t auiEnd);
    static void MoveLeft(InteriorNode* apNode, uint32_t auiDest, uint32_t auiStart, uint32_t auiCount);
    static void MoveRight(InteriorNode* apNode, uint32_t auiStart, uint32_t auiDest, uint32_t auiCount);
    static bool TryInsertAt(InteriorNode* apNode, const Key& arKey, uint64_t auiPageIndex, uint32_t auiPos);
    static uint32_t QPosForKey(const InteriorNode* apNode, const Key& arKey);
    static void InsertSplit(InteriorNode* __restrict apDest, InteriorNode* __restrict apSrc, Key& arKeySplit, uint64_t auiPageIndex, uint32_t auiPos);
};

template <class Entry, class Key, uint32_t PAGE_SIZE>
struct PGFSEDL : PageBasics<Key, PAGE_SIZE> {
    static const uint32_t MaxLeafEntries = ((PAGE_SIZE - sizeof(uint32_t)) / sizeof(Entry)) & ~1U;
    static const uint32_t HalfEntries = MaxLeafEntries / 2;

    struct LeafNode {
        Entry EntryA[MaxLeafEntries];
    };

private:
    static inline void MoveToNode(LeafNode* __restrict apDest, uint32_t auiDestPos, LeafNode* __restrict apSrc, uint32_t auiSrcPos, uint32_t auiCount) {
        if (auiCount != 0) {
            Entry* pDest = apDest->EntryA + auiDestPos;
            Entry* pSrc = apSrc->EntryA + auiSrcPos;
            size_t bytes = uint32_t(auiCount * uint32_t(sizeof(Entry)));
            memcpy_s(pDest, bytes, pSrc, bytes);
        }
    }
    static __forceinline void ShiftRight(LeafNode* apNode, uint32_t auiStart, uint32_t auiEnd) {
        auiEnd -= auiStart;
        if (auiEnd != 0) {
            Entry* p = apNode->EntryA + auiStart;
            size_t bytes = uint32_t(auiEnd * uint32_t(sizeof(Entry)));
            memmove_s(p + 1, bytes, p, bytes);
        }
    }
    static __forceinline void ShiftLeft(LeafNode* apNode, uint32_t auiStart, uint32_t auiEnd) {
        auiEnd -= auiStart;
        if (auiEnd != 0) {
            Entry* p = apNode->EntryA + auiStart;
            size_t bytes = uint32_t(auiEnd * uint32_t(sizeof(Entry)));
            memmove_s(p, bytes, p + 1, bytes);
        }
    }

public:
    template <class Functor>
    static void ClearEach(LeafNode* apNode, Functor& arFunctor);
    static bool TryRemoveAt(LeafNode* __restrict apNode, Entry& arPrev, uint32_t auiPos, uint32_t& aruiUnderflow);
    static bool Search(const LeafNode* apNode, const Key& arKey, uint32_t& aruiPos);
};

} // namespace BSBTreeFile

namespace BSBTreeFile {
template <>
bool PGFSEDL<BSStaticTriShapeDB::Index::Entry, BSResource::ID, 4096>::Search(const LeafNode* apNode, const BSResource::ID& arKey, uint32_t& aruiPos) {
    uint32_t uiactive = GetLeafCount(apNode);
    uint32_t low = 0;
    uint32_t uiright = uiactive;
    while (low < uiright) {
        uint32_t uiindex = (low + uiright) >> 1;
        if (!(arKey > apNode->EntryA[uiindex].GetKey())) {
            uiright = uiindex;
        } else {
            low = uiindex + 1;
        }
    }
    aruiPos = uiright;
    return uiright < uiactive && apNode->EntryA[uiright].GetKey() == arKey;
}
}
}   // namespace ns_BSBTreeFile_PGFSEDL_Search_BSStaticTriShapeDB

// @f4 0x141c8ce40  bsresource/bsresourceentrycache.h:814
namespace ns_BSResource_REntryCache_Search_BSStaticTriShapeDB {
struct HashKey
{
    unsigned int low;    // 00
    unsigned int high;   // 04
    unsigned int extra;  // 08
};

struct BSResource_REntryCache
{
    void* m_flags;            // 00
    HashKey** ppTable;      // 08
    unsigned int TableSize;  // 10
};

static unsigned long long CombineKey(const HashKey* key)
{
    return ((unsigned long long)key->high << 32) | key->low;
}

HashKey** BSResource_REntryCache_Search_BSStaticTriShapeDB(BSResource_REntryCache* table, const HashKey* arID, HashKey* apTombstone)
{
    unsigned int toexamine = table->TableSize;
    unsigned int mask = toexamine - 1;
    HashKey** result = 0;
    unsigned int index = arID->low & mask;
    do {
        HashKey** slot = &table->ppTable[index];
        HashKey* entry = *slot;
        if (entry == 0) {
            if (result == 0) {
                result = slot;
            }
            toexamine = 1;
        } else if (entry == apTombstone) {
            if (result == 0) {
                result = slot;
            }
            index = (index * 5 + 1) & mask;
        } else {
            bool sameId = CombineKey(entry) == CombineKey(arID);
            bool sameExtra = entry->extra == arID->extra;
            if (sameId & sameExtra) {
                result = slot;
                toexamine = 1;
            } else {
                index = (index * 5 + 1) & mask;
            }
        }
    } while (--toexamine != 0);
    return result;
}
}   // namespace ns_BSResource_REntryCache_Search_BSStaticTriShapeDB

// @f4 0x141c8cf00  bsmain/BSStaticTriShapeDB.h:321
namespace ns_BSStaticTriShapeDB_Builder_BTEntry_Set {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

struct DataList {
    uint64_t pList;
    uint32_t Count;
};

extern "C" void BSStaticTriShapeDB_Builder_BTEntry_Set(void* self, const void* aKey, DataList* aValue)
{
    memcpy_s(self, 0x14, aKey, 0x14);
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<uint64_t*>(p + 0x18) = *reinterpret_cast<const uint64_t*>(reinterpret_cast<const uint8_t*>(aValue));
    *reinterpret_cast<uint32_t*>(p + 0x20) = *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(aValue) + 8);
}
}   // namespace ns_BSStaticTriShapeDB_Builder_BTEntry_Set

// @f4 0x141c8cf60  bscore/bstbtree.h:259
namespace ns_BSTBTreePolicy_SetAtImpl_BSSHA1_Value_BSStaticTriShapeDB_BSStaticTriShapeDB_2 {
// BSTBTreePolicy<BSSHA1::Value, BSStaticTriShapeDB::Builder::DataList,
// BSStaticTriShapeDB::Builder::BTEntry, BSTObjectArenaHeapAlloc, 1024, 0>::SetAtImpl  // src: PDB 1.10.155

struct BSTBTreePolicy_Node
{
    char pad0[0x320];
    BSTBTreePolicy_Node* pNodes[1];
    char pad1[0xA0];
    uint32_t uiUsedEntries;
    char pad2[0x34];
};

struct BSTBTreePolicy
{
    char pad0[4];
    uint32_t uiAllocatedSize;
    BSTBTreePolicy_Node* pRoot;
    BSTBTreePolicy_Node* pAvailNodes;
};


extern "C" void* BSTObjectArenaHeapAlloc_Allocate(BSTBTreePolicy* allocator, unsigned int size);
extern "C" bool BSTBTreePolicy_InsertEntry_BSSHA1_Value_BSStaticTriShapeDB_BSStaticTriShapeDB_2(BSTBTreePolicy* policy, BSTBTreePolicy_Node** root, const void* key, const void* value, NoOpFunctor* functor, bool allowReplace);

bool BSTBTreePolicy_SetAtImpl_BSSHA1_Value_BSStaticTriShapeDB_BSStaticTriShapeDB_2(BSTBTreePolicy* policy, const void* arKey, const void* arValue)
{
    if (policy->pRoot == nullptr)
    {
        BSTBTreePolicy_Node* node = policy->pAvailNodes;
        if (node != nullptr)
        {
            policy->pAvailNodes = node->pNodes[0];
        }
        else
        {
            node = (BSTBTreePolicy_Node*)BSTObjectArenaHeapAlloc_Allocate(policy, 0x400);
            policy->uiAllocatedSize += 20;
        }
        node->uiUsedEntries = 0;
        policy->pRoot = node;
        node->pNodes[0] = nullptr;
    }
    NoOpFunctor functor;
    return BSTBTreePolicy_InsertEntry_BSSHA1_Value_BSStaticTriShapeDB_BSStaticTriShapeDB_2(policy, &policy->pRoot, arKey, arValue, &functor, false);
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_BSSHA1_Value_BSStaticTriShapeDB_BSStaticTriShapeDB_2

// @f4 0x141c8d010  bscore/bstbtree.h:188
namespace ns_BSTBTreePolicy_Node_SetFromAccum_BSSHA1 {
void BSTBTreePolicy_Node_SetFromAccum_BSSHA1(int64_t self,uint32_t auiIndex,int64_t arAccum)

{

  int64_t value1;

  value1 = self + (uint64_t)auiIndex * 0x28;

  if (value1 != 0) {

    memcpy_s((void*)(value1), (size_t)(0x14), (const void*)(arAccum), (size_t)(0x14));

    *(uint64_t *)(value1 + 0x18) = *(uint64_t *)(arAccum + 0x18);

    *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(arAccum + 0x20);

  }

  *(uint64_t *)(self + 800 + (uint64_t)(auiIndex + 1) * 8) = *(uint64_t *)(arAccum + 0x28);

  return;

}
}   // namespace ns_BSTBTreePolicy_Node_SetFromAccum_BSSHA1

// @f4 0x141c8d0e0  bscore/bstbtree.h:883
namespace ns_BSTBTreePolicy_ShiftRight_BSSHA1 {
// A record of the wide parallel array.  src: reasoned name
struct Record {
    unsigned char bytes[0x28];  // 0x00
};

// Opens a one-element gap at the given index in both parallel arrays: the wide
// records at 0x000 and the pointer array at 0x328.  src: reasoned name
void InsertRecordSlot(char* apNode, uint32_t auiStart, uint32_t auiEnd)
{
    uint32_t count = auiEnd - auiStart;
    if (!count)
        return;
    Record* recs = (Record*)apNode;
    memmove_s(recs + auiStart + 1, count * sizeof(Record), recs + auiStart, count * sizeof(Record));
    void** src = (void**)(apNode + 0x328);
    void** dst = (void**)(apNode + 0x330);
    memmove_s(dst + auiStart, count * sizeof(void*), src + auiStart, count * sizeof(void*));
}
}   // namespace ns_BSTBTreePolicy_ShiftRight_BSSHA1

// @f4 0x141c8d180  bsresource/bsresourceentrycache.h:156
namespace ns_BSResource_REntryCache_TryAcquireWriteOrResetCtrl_BSStaticTriShapeDB {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

union LockVal {
    volatile long Ctrl;
};

bool BSResource_REntryCache_TryAcquireWriteOrResetCtrl_BSStaticTriShapeDB(LockVal* lockVal, BSSafeSleep* arSleeper) {
    LockVal desired;
    desired.Ctrl = static_cast<long>(0x80000000u);
    LockVal expected;
    expected.Ctrl = 1;
    bool ok = (_InterlockedCompareExchange(&lockVal->Ctrl, desired.Ctrl, expected.Ctrl) == 1);
    if (!ok) {
        _InterlockedDecrement(&lockVal->Ctrl);
        if (arSleeper->uiCounter < 10000) {
            ++(arSleeper->uiCounter);
            Sleep(0);
        } else {
            Sleep(1);
        }
    } else {
        _mm_mfence();
    }
    return ok;
}
}   // namespace ns_BSResource_REntryCache_TryAcquireWriteOrResetCtrl_BSStaticTriShapeDB

// @f4 0x141c8d2b0  bssystem/BSTBTreeFile.h:1823
namespace ns_BSBTreeFile_PGFSEDL_TryReplaceAt_BSStaticTriShapeDB {
struct Object {
    uint32_t lo;
    uint32_t hi;
    uint32_t NameID_uiDir;
    uint32_t BaseOffset;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
};

struct Table {
    uint64_t unk00;
    Object entries[1];
};

void BSTSmartPointer_operator_assign_BSResource_TESDataHandler(void* dst, const void* src);

bool BSBTreeFile_PGFSEDL_TryReplaceAt_BSStaticTriShapeDB(Object* apNode, Object* arEntry, uint32_t auiPos, Object* arPrevious)
{
    Object* a = &apNode[auiPos];
    Object* b = arEntry;

    arPrevious->NameID_uiDir = a->NameID_uiDir;
    uint64_t key = ((uint64_t)a->hi << 32) | a->lo;
    arPrevious->lo = (uint32_t)key;
    arPrevious->hi = (uint32_t)(key >> 32);
    BSTSmartPointer_operator_assign_BSResource_TESDataHandler(&arPrevious->unk10, &a->unk10);
    arPrevious->BaseOffset = a->BaseOffset;
    arPrevious->unk18 = a->unk18;
    arPrevious->unk20 = a->unk20;
    arPrevious->unk24 = a->unk24;

    a->NameID_uiDir = b->NameID_uiDir;
    uint64_t key2 = ((uint64_t)b->hi << 32) | b->lo;
    a->lo = (uint32_t)key2;
    a->hi = (uint32_t)(key2 >> 32);
    BSTSmartPointer_operator_assign_BSResource_TESDataHandler(&a->unk10, &b->unk10);
    a->BaseOffset = b->BaseOffset;
    a->unk18 = b->unk18;
    a->unk20 = b->unk20;
    a->unk24 = b->unk24;

    return true;
}
}   // namespace ns_BSBTreeFile_PGFSEDL_TryReplaceAt_BSStaticTriShapeDB

// @f4 0x141c8d3a0  bscore/bstevent.h:166
namespace ns_BSTEventSource_BSStaticTriShapeDB_PSGRegisteredEvent_UnregisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct BSTEventSource_BSStaticTriShapeDB_PSGRegisteredEvent
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pPendingRegistersA;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

void BSTArray_RemoveFast_BSStaticTriShapeDB(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_BSStaticTriShapeDB_PSGRegisteredEvent_UnregisterSink(BSTEventSource_BSStaticTriShapeDB_PSGRegisteredEvent* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->mLock, 0);
    if (source->cNotifying > 0)
    {
        SinkArray* list = &source->pPendingUnregistersA;
        if (source->pPendingUnregistersA.Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(pSink);
        if (found != 0xFFFFFFFF)
            BSTArray_RemoveFast_BSStaticTriShapeDB(list, found, 1);
    }
    uint32_t index = source->pPendingRegistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pPendingRegistersA.RemoveAt(index);
    source->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_BSStaticTriShapeDB_PSGRegisteredEvent_UnregisterSink

// @f4 0x141c8d5a0  bsresource/BSResourceEntryDB.h:1377
// Reports that no special handling is requested.
int BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_UserFlush()
{
    return 0;
}

// @f4 0x141c8d5b0  bscore/BSTArray.inl:286
namespace ns_BSTArray_begin_BSStaticTriShapeDB {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct BSTArray_BSTEventSink_BSStaticTriShapeDB_PSGRegisteredEvent__ptr {
    void* pBuffer;
    int unused08;
    int unused0c;
    int iSize;
};

void* BSTArray_begin_BSStaticTriShapeDB(BSTArray_BSTEventSink_BSStaticTriShapeDB_PSGRegisteredEvent__ptr* self, void* out)
{
    if (self->iSize == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->pBuffer;
    return out;
}
}   // namespace ns_BSTArray_begin_BSStaticTriShapeDB

// @f4 0x141c8d5d0  bscore/BSTArray.inl:308
extern "C" uint64_t* BSTArray_end_BSStaticTriShapeDB(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}

// @f4 0x141c8d600  bsmain/BSStaticTriShapeDB.cpp:459
namespace ns_BSStaticTriShapeDB_CsgStream_zscrapAllocate {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);
void ScrapHeap_Allocate(void*, uint32_t, uint32_t);

void BSStaticTriShapeDB_CsgStream_zscrapAllocate(void*, uint32_t auiNumItems, uint32_t auiSize)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), auiNumItems * auiSize, 8);
}
}   // namespace ns_BSStaticTriShapeDB_CsgStream_zscrapAllocate

// @f4 0x141c8d660  bsmain/BSStaticTriShapeDB.cpp:467
namespace ns_BSStaticTriShapeDB_CsgStream_zscrapDeallocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSStaticTriShapeDB_CsgStream_zscrapDeallocate(ScrapAllocator*, void* apPtr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPtr);
}
}   // namespace ns_BSStaticTriShapeDB_CsgStream_zscrapDeallocate

// @f4 0x142af4230  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB

// @f4 0x142af4240  bsmain/BSStaticTriShapeDB.cpp:41
namespace ns_init_BSStaticTriShapeDB_CExtC {
extern unsigned char CExtC[];
void BSResource_ID_ctor_char_BSResourceID(void*, const char*);

void init_BSStaticTriShapeDB_CExtC()
{
    BSResource_ID_ctor_char_BSResourceID(CExtC, ".csg");
}
}   // namespace ns_init_BSStaticTriShapeDB_CExtC

// @f4 0x142af4260  bsmain/BSStaticTriShapeDB.cpp:40
namespace ns_init_BSStaticTriShapeDB_ExtC {

extern FixedString BSStaticTriShapeDB_ExtC;
void BSResource_ID_ctor_char_BSResourceID(FixedString* destination, const char* text);

void init_BSStaticTriShapeDB_ExtC()
{
    return BSResource_ID_ctor_char_BSResourceID(&BSStaticTriShapeDB_ExtC, ".psg");
}
}   // namespace ns_init_BSStaticTriShapeDB_ExtC

// @f4 0x142bfe2d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB
