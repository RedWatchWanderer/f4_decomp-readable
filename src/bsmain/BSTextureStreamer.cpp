// Functions of bsmain/BSTextureStreamer in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "NiObject.h"
#include <string.h>
#include <stdlib.h>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <type_traits>
#include "NiRefObject.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <stddef.h>
#include "BSFixedString.h"
#include <atomic>
#include <windows.h>
#include "BSTEventSink.h"
#include <Windows.h>
#include "BSSpinLock.h"
#include "BSReadWriteLock.h"
#include "TESForm.h"
#include "NiPointer_NiTexture.h"
#include <math.h>
#include "NiPoint3.h"
#include "Setting.h"
#include "shared/BSEventFlag.h"
#include "shared/Bucket.h"
#include "shared/EntryNode.h"
#include "shared/Member10_Object.h"
#include "shared/Member20_Object.h"
#include "shared/Position.h"
#include "shared/ResourceId.h"
#include "BSTArray_inst.h"
#include "shared/SmartPtr.h"
#include "NiPointer.h"
#include "shared/BSIntToType.h"
#include "NiAVObject.h"
#include "BSTSingletonSDM.h"
#include "BSTEventSource.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "types/NiNode.h"
#include "types/NiDefaultAVObjectPalette.h"
#include "types/IRendererResourceManager.h"
#include "shared/BSTSmallIndexScatterTableUtil.h"
#include "enums/BSContainer.h"
#include "enums/BSEventNotifyControl.h"
#include "enums/BSResource.h"
#include "enums/BSTextureStreamer.h"
#include "types/BSTextureStreamer_StreamDetailI.h"
#include "types/BSTextureStreamer_TextureModifyBatch.h"
#include "enums/BSResource_EntryDBBaseUtil_RequestAction.h"
#include "enums/BSResource_EntryDBBaseUtil_TryFailAction.h"
#include "layout/BSResource_RHandleType_Entry_NiTexture.h"

// @f4 0x141caeb30  bsmain/BSTextureStreamer.cpp:90
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
};

extern "C" TargetStruct* BSTextureStreamer_ChunkDesc_ctor(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}

// @f4 0x141caeb50  bsmain/BSTextureStreamer.cpp:98
namespace ns_BSTextureStreamer_ChunkDesc_ctor_2 {
struct ChunkDesc
{
    uint64_t uiDataFileOffset;
    uint32_t uiSize;
    uint32_t uiUncompressedSize;
    uint16_t usMipFirst;
    uint16_t usMipLast;
};

extern "C" ChunkDesc* BSTextureStreamer_ChunkDesc_ctor_2(ChunkDesc* self, ChunkDesc* arRhs)
{
    self->uiDataFileOffset = arRhs->uiDataFileOffset;
    self->uiSize = arRhs->uiSize;
    self->uiUncompressedSize = arRhs->uiUncompressedSize;
    self->usMipFirst = arRhs->usMipFirst;
    self->usMipLast = arRhs->usMipLast;

    return self;
}
}   // namespace ns_BSTextureStreamer_ChunkDesc_ctor_2

// @f4 0x141caeb80  bsmain/BSTextureStreamer.cpp:101
// Does nothing (an empty override or callback).
void BSTextureStreamer_ChunkDesc_dtor()
{
}

// @f4 0x141caeb90  bsmain/BSTextureStreamer.cpp:104
struct DataBlock
{
    uint64_t uiDataFileOffset;
    uint32_t uiSize;
    uint32_t uiUncompressedSize;
    uint16_t usMipFirst;
    uint16_t usMipLast;
};

extern "C" DataBlock* BSTextureStreamer_ChunkDesc_operator_assign(DataBlock* self, DataBlock* arRhs)
{
    self->uiDataFileOffset = arRhs->uiDataFileOffset;
    self->uiSize = arRhs->uiSize;
    self->uiUncompressedSize = arRhs->uiUncompressedSize;
    self->usMipFirst = arRhs->usMipFirst;
    self->usMipLast = arRhs->usMipLast;

    return self;
}

// @f4 0x141caebc0  bsmain/BSTextureStreamer.cpp:117
namespace ns_BSTextureStreamer_TextureDescHeader_ctor_ushort {
// The four fields this routine writes, back to back with nothing between them: eight bytes, four bytes,
// and two two-byte fields.
struct TextureDescHeader
{
    unsigned long long at0;
    unsigned int ID_uiDir;
    unsigned short atC;
    unsigned short usChunkOffset;
};

// BSTextureStreamer_TextureDescHeader_ctor_ushort  // src: unknown
//
// Starts the block over: the eight-byte field at the front, the four-byte field below it and the first
// of the two two-byte fields are all set to zero - one zero value, each field written at its own width -
// and the last two bytes take the incoming value instead. Then the block is handed back to the caller,
// the same block it came in as: nothing here copies or reallocates it, and nothing reads it before
// overwriting it, so this fills the block out rather than amending what it already held. The eight
// bytes at the front go as one value, the four below them as one value, and the last four as two
// two-byte writes, which is the widest way each of these fields can be written.
TextureDescHeader* BSTextureStreamer_TextureDescHeader_ctor_ushort(TextureDescHeader* block, unsigned short ausChunkOffset)
{
    unsigned long long& head = block->at0;
    head = 0;
    block->ID_uiDir = 0;
    block->atC = 0;
    block->usChunkOffset = ausChunkOffset;
    return block;
}
}   // namespace ns_BSTextureStreamer_TextureDescHeader_ctor_ushort

// @f4 0x141caebe0  bsmain/BSTextureStreamer.cpp:125
namespace ns_BSTextureStreamer_TextureDescHeader_ctor {
struct BSTextureStreamer_TextureDescHeader;
struct TextureDescHeader;

struct BSTextureStreamer_TextureDescHeader
{
	unsigned int ID_uiFile;
	unsigned int ID_uiExt;
	unsigned int ID_uiDir;
	unsigned char ucDataFileIndex;
	unsigned char ucChunkCount;
	unsigned short usChunkOffset;
};

struct TextureDescHeader
{
	unsigned int ID_uiFile;
	unsigned int ID_uiExt;
	unsigned int ID_uiDir;
	unsigned char ucDataFileIndex;
	unsigned char ucChunkCount;
	unsigned short usChunkOffset;
};

TextureDescHeader* BSTextureStreamer_TextureDescHeader_ctor(TextureDescHeader* apThis, BSTextureStreamer_TextureDescHeader* arRhs)
{
	apThis->ID_uiFile = arRhs->ID_uiFile;
	apThis->ID_uiExt = arRhs->ID_uiExt;
	apThis->ID_uiDir = arRhs->ID_uiDir;
	apThis->ucDataFileIndex = arRhs->ucDataFileIndex;
	apThis->ucChunkCount = arRhs->ucChunkCount;
	apThis->usChunkOffset = arRhs->usChunkOffset;
	return apThis;
}
}   // namespace ns_BSTextureStreamer_TextureDescHeader_ctor

// @f4 0x141caec10  bsmain/BSTextureStreamer.cpp:129
// Does nothing (an empty override or callback).
void BSTextureStreamer_TextureDescHeader_dtor()
{
}

// @f4 0x141caec20  bsmain/BSTextureStreamer.cpp:141
struct BSTextureStreamer_TextureDescHeader_operator_assign_Struct {
    uint32_t ID_uiFile;
    uint32_t ID_uiExt;
    uint32_t ID_uiDir;
    uint8_t ucDataFileIndex;
    uint8_t ucChunkCount;
    uint16_t usChunkOffset;
};

extern "C" BSTextureStreamer_TextureDescHeader_operator_assign_Struct* BSTextureStreamer_TextureDescHeader_operator_assign(BSTextureStreamer_TextureDescHeader_operator_assign_Struct* self, BSTextureStreamer_TextureDescHeader_operator_assign_Struct* arRhs)
{
    self->ID_uiDir = arRhs->ID_uiDir;
    uint64_t packed = (static_cast<uint64_t>(arRhs->ID_uiExt) << 32) | arRhs->ID_uiFile;
    self->ID_uiFile = static_cast<uint32_t>(packed);
    self->ID_uiExt = static_cast<uint32_t>(packed >> 32);
    self->ucDataFileIndex = arRhs->ucDataFileIndex;
    self->ucChunkCount = arRhs->ucChunkCount;
    self->usChunkOffset = arRhs->usChunkOffset;
    return self;
}

// @f4 0x141caec60  bsmain/BSTextureStreamer.cpp:133
// Returns a pointer to data embedded in the object: the 16-bit relative
// offset stored at +0xE is added to the object's base address.
namespace BSTextureStreamer
{
struct TextureDescHeader
{
    char pad0[0xE];
    unsigned short usChunkOffset; // +0xE
};
}

void* BSTextureStreamer_TextureDescHeader_QChunkA(void* obj)
{
    return (char*)obj + reinterpret_cast<BSTextureStreamer::TextureDescHeader*>(obj)->usChunkOffset;
}

// @f4 0x141caec70  bsmain/BSTextureStreamer.cpp:137
namespace ns_BSTextureStreamer_TextureDescHeader_QChunkA_2 {
// An entry of a small record holder: the 16-bit field offsets from the
// entry's base to its record buffer.
struct TextureDescHeader
{
    void*          unk00;
    int            ID_uiDir;
    unsigned short unk0C;
    unsigned short usChunkOffset;
    unsigned char* QChunkA();
};

static_assert(offsetof(TextureDescHeader, usChunkOffset) == 0xE, "");

// Returns the entry's record buffer.
unsigned char* TextureDescHeader::QChunkA()
{
    return (unsigned char*)this + usChunkOffset;
}
}   // namespace ns_BSTextureStreamer_TextureDescHeader_QChunkA_2

// @f4 0x141caec80  bsmain/BSTextureStreamer.cpp:149
namespace ns_BSTextureStreamer_CopyChunkData {
struct BSTextureStreamer_ChunkDesc
{
    uint64_t uiDataFileOffset;         // 0x00
    uint32_t uiSize;         // 0x08
    uint32_t uiUncompressedSize;         // 0x0c
    uint16_t usMipFirst;         // 0x10
    uint16_t usMipLast;         // 0x12
    char pad14[4];
};

struct BSTextureStreamer_TextureDescHeader
{
    char pad00[0xd];
    uint8_t ucChunkCount;              // 0x0d
    uint16_t usChunkOffset;            // 0x0e

    BSTextureStreamer_ChunkDesc* entries() { return (BSTextureStreamer_ChunkDesc*)((char*)this + usChunkOffset); }
};

void BSTextureStreamer_CopyChunkData(BSTextureStreamer_TextureDescHeader* arDest, BSTextureStreamer_TextureDescHeader* arSrc)
{
    BSTextureStreamer_ChunkDesc* pdest = arDest->entries();
    BSTextureStreamer_ChunkDesc* psrc = arSrc->entries();
    uint32_t uisize = arSrc->ucChunkCount;
    if (uisize)
    {
        uint64_t n = uisize;
        do
        {
            BSTextureStreamer_ChunkDesc* p = pdest++;
            p->uiDataFileOffset = psrc->uiDataFileOffset;
            p->uiSize = psrc->uiSize;
            p->uiUncompressedSize = psrc->uiUncompressedSize;
            p->usMipFirst = psrc->usMipFirst;
            p->usMipLast = psrc->usMipLast;
            ++psrc;
        } while (--n);
    }
}
}   // namespace ns_BSTextureStreamer_CopyChunkData

// @f4 0x141caece0  bsmain/BSTextureStreamer.cpp:2533
namespace ns_BSTextureStreamer_TextureModifyBatch_ctor {
// name: vtable ??_7TextureModifyBatch@BSTextureStreamer@@6B@

extern const void* const BSTextureStreamer_TextureModifyBatch_vftable[];

// src: RTTI BSTextureStreamer::TextureModifyBatch (constructor)
namespace BSTextureStreamer {
class TextureModifyBatch {
public:
    TextureModifyBatch();

    const void* const* vtable;
    void* pHead;
    void* ppTail;
};
}

BSTextureStreamer::TextureModifyBatch::TextureModifyBatch()
{
    vtable = BSTextureStreamer_TextureModifyBatch_vftable;
    pHead = 0;
    ppTail = &pHead;
}
}   // namespace ns_BSTextureStreamer_TextureModifyBatch_ctor

// @f4 0x141caed10  bsmain/BSTextureStreamer.cpp:2535
namespace ns_BSTextureStreamer_TextureModifyBatch_dtor {
// The destructor of BSTextureStreamer::TextureModifyBatch: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace BSTextureStreamer {
// src: RTTI
class TextureModifyBatch {
public:
    virtual ~TextureModifyBatch();
};
}

BSTextureStreamer::TextureModifyBatch::~TextureModifyBatch()
{
}
}   // namespace ns_BSTextureStreamer_TextureModifyBatch_dtor

// @f4 0x141caed30  bsmain/BSTextureStreamer.cpp:3414
namespace ns_BSTextureStreamer_TextureModifyBatch_AllocRequest {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BSTextureStreamer;
void BSTLocklessQueue_PtrMultiProdCons_Next_TextureRequest(unsigned __int64);

void BSTextureStreamer_TextureModifyBatch_AllocRequest()
{
	BSTLocklessQueue_PtrMultiProdCons_Next_TextureRequest(BSTSingletonSDMBase_pinstanceS_BSTextureStreamer + 0x90280);
}
}   // namespace ns_BSTextureStreamer_TextureModifyBatch_AllocRequest

// @f4 0x141caed50  bsmain/BSTextureStreamer.cpp:3421
namespace ns_BSTextureStreamer_CreateTextureModifyBatchNoLimit {
// src: the import's mangled name
class MemoryManager
{
public:
    void* Allocate(uint64_t size, uint32_t alignment, bool aligned);
    static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t      MemoryManager_Instance_uiinitFence; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// A list with a few counters, as the batch keeps it.
struct BSTextureStreamer_Queue
{
    BSTextureStreamer_Queue() : head(NULL), tail(&head), unk10(NULL), unk18(NULL), unk20(NULL), unk28(NULL), unk30(0) {}
    void*    head; // 0x00
    void**   tail; // 0x08
    void*    unk10;
    void*    unk18;
    void*    unk20;
    void*    unk28;
    uint32_t unk30;
};

extern void* BSTextureStreamer_TextureModifyBatchNoLimit_vftable[]; // ??_7TextureModifyBatchNoLimit@BSTextureStreamer@@6B@

namespace BSTextureStreamer
{
    // src: RTTI
    // The part set up before the members: the list head and the vtable.
    struct TextureModifyBatchNoLimit_Head
    {
        TextureModifyBatchNoLimit_Head() throw()
        {
            head = NULL;
            tail = &head;
            vtable = BSTextureStreamer_TextureModifyBatchNoLimit_vftable;
        }
        void** vtable; // 0x00
        void*  head;   // 0x08
        void** tail;   // 0x10
    };

    class TextureModifyBatchNoLimit : public TextureModifyBatchNoLimit_Head
    {
    public:
        TextureModifyBatchNoLimit() throw() : unk50(NULL), unk58(NULL), unk60(false) {}

        static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
        static void  operator delete(void*) {}

        static void BSTextureStreamer_CreateTextureModifyBatchNoLimit(TextureModifyBatchNoLimit** out);

        BSTextureStreamer_Queue queue;  // 0x18
        void* unk50;
        void* unk58;
        bool  unk60;
    };

    // Creates a batch.
    void TextureModifyBatchNoLimit::BSTextureStreamer_CreateTextureModifyBatchNoLimit(TextureModifyBatchNoLimit** apBatch)
    {
        *apBatch = new TextureModifyBatchNoLimit;
    }
}
}   // namespace ns_BSTextureStreamer_CreateTextureModifyBatchNoLimit

// @f4 0x141caedf0  bsmain/BSTextureStreamer.cpp:2538
namespace ns_BSTextureStreamer_InitSDM {
extern unsigned char BSTSingletonSDMOpStaticBuffer_BSTextureStreamer_Manager_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureStreamer;
void* BSTextureStreamer_Manager_ctor(void*);

void BSTextureStreamer_InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTextureStreamer == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTextureStreamer = BSTextureStreamer_Manager_ctor(BSTSingletonSDMOpStaticBuffer_BSTextureStreamer_Manager_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTextureStreamer_InitSDM

// @f4 0x141caee20  bsmain/BSTextureStreamer.cpp:2543
namespace ns_BSTextureStreamer_KillSDM {
class Manager {
public:
    virtual void Destroy(bool releaseStorage);
};
extern Manager* BSTSingletonSDMBase_pinstanceS_BSTextureStreamer;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void BSTextureStreamer_KillSDM() {
    if (BSTSingletonSDMBase_pinstanceS_BSTextureStreamer) {
        BSTSingletonSDMBase_pinstanceS_BSTextureStreamer->Destroy(false);
        BSTSingletonSDMBase_pinstanceS_BSTextureStreamer = nullptr;
    }
}
}   // namespace ns_BSTextureStreamer_KillSDM

// @f4 0x141caee50  bsmain/BSTextureStreamer.cpp:2548
namespace ns_BSTextureStreamer_RefreshFromSources {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureStreamer;
void BSTextureStreamer_Manager_Refresh(void*);

void BSTextureStreamer_RefreshFromSources()
{
    BSTextureStreamer_Manager_Refresh(BSTSingletonSDMBase_pinstanceS_BSTextureStreamer);
}
}   // namespace ns_BSTextureStreamer_RefreshFromSources

// @f4 0x141caee70  bsmain/BSTextureStreamer.cpp:2556
namespace ns_BSTextureStreamer_GetDesc {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureStreamer;
void BSTextureStreamer_Manager_GetDesc(void*, void*, void*);

void BSTextureStreamer_GetDesc(void* arID, void* arDesc)
{
    BSTextureStreamer_Manager_GetDesc(BSTSingletonSDMBase_pinstanceS_BSTextureStreamer, arID, arDesc);
}
}   // namespace ns_BSTextureStreamer_GetDesc

// @f4 0x141caee90  bsmain/BSTextureStreamer.cpp:2563
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureStreamer;
void BSTextureStreamer_Manager_ExistsIn(void*, void*);

void BSTextureStreamer_ExistsIn(void* apArg1)
{
    BSTextureStreamer_Manager_ExistsIn(BSTSingletonSDMBase_pinstanceS_BSTextureStreamer, apArg1);
}

// @f4 0x141caeeb0  bsmain/BSTextureStreamer.cpp:2586
namespace ns_BSTextureStreamer_DemandLoadForHandle {
// Forwards the call to the manager singleton.

struct Manager
{
	void* Demand(void* a_first, void* a_second, void* a_third, bool a_flag, int32_t a_value, bool a_option);
};

extern Manager* BSTSingletonSDMBase_pinstanceS_BSTextureStreamer;

void* BSTextureStreamer_DemandLoadForHandle(void* arHandle, void* apName, void* arDesc, bool abForceSRGB, unsigned int auiMinLOD, bool aAllowDegrade)
{
	return BSTSingletonSDMBase_pinstanceS_BSTextureStreamer->Demand(arHandle, apName, arDesc, abForceSRGB, auiMinLOD, aAllowDegrade);
}
}   // namespace ns_BSTextureStreamer_DemandLoadForHandle

// @f4 0x141caeef0  bsmain/BSTextureStreamer.cpp:2575
namespace ns_BSTextureStreamer_RequestLoadForHandle {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BSTextureStreamer;
void BSTextureStreamer_Manager_Request(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned char, unsigned int, unsigned int, unsigned char);

void BSTextureStreamer_RequestLoadForHandle(unsigned __int64 arHandle, unsigned __int64 apName, unsigned __int64 arDesc, bool abForceSRGB, unsigned int auiMinLOD, unsigned int auiPriority, bool aAllowDegrade)
{
	BSTextureStreamer_Manager_Request(BSTSingletonSDMBase_pinstanceS_BSTextureStreamer, arHandle, apName, arDesc, (unsigned char)abForceSRGB, auiMinLOD, auiPriority, (unsigned char)aAllowDegrade);
}
}   // namespace ns_BSTextureStreamer_RequestLoadForHandle

// @f4 0x141caef40  bsmain/BSTextureStreamer.cpp:2599
namespace ns_BSTextureStreamer_WaitForStreamedHandle {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureStreamer;
void BSTextureStreamer_Manager_WaitForStreamedHandle(void*, void*);

void BSTextureStreamer_WaitForStreamedHandle(void* arHandle)
{
    BSTextureStreamer_Manager_WaitForStreamedHandle(BSTSingletonSDMBase_pinstanceS_BSTextureStreamer, arHandle);
}
}   // namespace ns_BSTextureStreamer_WaitForStreamedHandle

// @f4 0x141caef60  bsmain/BSTextureStreamer.cpp:2592
namespace ns_BSTextureStreamer_EscalateHandle {
extern void *BSTSingletonSDMBase_pinstanceS_BSTextureStreamer;
void BSTextureStreamer_Manager_EscalateHandle(void *global, void *object);

void BSTextureStreamer_EscalateHandle(void *arHandle) {
  void *global = BSTSingletonSDMBase_pinstanceS_BSTextureStreamer;
  BSTextureStreamer_Manager_EscalateHandle(global, arHandle);
}
}   // namespace ns_BSTextureStreamer_EscalateHandle

// @f4 0x141caef80  bsmain/BSTextureStreamer.cpp:2605
namespace ns_BSTextureStreamer_BeginBatch {
struct Node {
    void* next;  // 00
};

struct TextureModifyBatch {
    void* vtable;           // 00
    Node pHead;    // 08
    Node* ppTail;   // 10
};

// src: reasoned; empties the list (tail points at the head, head next null). Name unknown.
void BSTextureStreamer_BeginBatch(TextureModifyBatch* arBatch)
{
    arBatch->ppTail = &arBatch->pHead;
    arBatch->pHead.next = 0;
}
}   // namespace ns_BSTextureStreamer_BeginBatch

// @f4 0x141caefa0  bsmain/BSTextureStreamer.cpp:2614
namespace ns_BSTextureStreamer_TryAddToBatch {
class NiTexture;
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureStreamer;  // the global manager

bool BSTextureStreamer_Manager_TryAddToBatch(void* manager, void* a, void* b, void* c, int d);

// src: reasoned; asks the global manager through BSTextureStreamer_Manager_TryAddToBatch and adds 1 to *count when it succeeds. Name unknown.
void BSTextureStreamer_TryAddToBatch(void* arBatch, NiTexture* apTexture, void* apTag, int* aruiTagValue, unsigned int aPriorityOffset)
{
    bool bresult = BSTextureStreamer_Manager_TryAddToBatch(BSTSingletonSDMBase_pinstanceS_BSTextureStreamer, arBatch, apTexture, apTag, aPriorityOffset);
    *aruiTagValue += bresult;
}
}   // namespace ns_BSTextureStreamer_TryAddToBatch

// @f4 0x141caefe0  bsmain/BSTextureStreamer.cpp:2623
namespace ns_BSTextureStreamer_SubmitBatch {
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSTextureStreamer;
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_TextureRequest(void* self, void* ptr);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* handle);

struct TextureModifyBatch {
    uint8_t unk00[8];
    void* pHead;
    void* ppTail;
};

extern "C" bool BSTextureStreamer_SubmitBatch(TextureModifyBatch* arBatch)
{
    void* ptr = arBatch->pHead;
    uint8_t* base = static_cast<uint8_t*>(BSTSingletonSDMBase_pinstanceS_BSTextureStreamer);
    void** slot = &arBatch->pHead;
    if (ptr != nullptr) {
        BSTLocklessQueue_PtrMultiProdCons_Add_TextureRequest(base + 0x88080, ptr);
        arBatch->ppTail = slot;
        *slot = nullptr;
        SetEvent(*reinterpret_cast<void**>(base + 0x98da0));
    }
    return true;
}
}   // namespace ns_BSTextureStreamer_SubmitBatch

// @f4 0x141caf050  bsmain/BSTextureStreamer.cpp:2629
namespace ns_BSTextureStreamer_ReleaseBatch {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureStreamer;
void BSTextureStreamer_Manager_ReleaseBatch(void*, void*);

void BSTextureStreamer_ReleaseBatch(void* arBatch)
{
    BSTextureStreamer_Manager_ReleaseBatch(BSTSingletonSDMBase_pinstanceS_BSTextureStreamer, arBatch);
}
}   // namespace ns_BSTextureStreamer_ReleaseBatch

// @f4 0x141caf070  bsmain/BSTextureStreamer.cpp:2640
namespace ns_BSTextureStreamer_RequestLoadForArraySlice {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BSTextureStreamer;
void BSTextureStreamer_Manager_RequestLoadForArraySlice(unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned int, unsigned __int64);

void BSTextureStreamer_RequestLoadForArraySlice(unsigned __int64 apTexture, unsigned __int64 arDesc, unsigned int auiSlice, unsigned int auiPriority, unsigned __int64 apTag)
{
	BSTextureStreamer_Manager_RequestLoadForArraySlice(BSTSingletonSDMBase_pinstanceS_BSTextureStreamer, apTexture, arDesc, auiSlice, auiPriority, apTag);
}
}   // namespace ns_BSTextureStreamer_RequestLoadForArraySlice

// @f4 0x141caf0d0  bsmain/BSTextureStreamer.cpp:2658
namespace ns_BSTextureStreamer_RequestPrefetch {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureStreamer;
void BSTextureStreamer_Manager_RequestPrefetch(void*, void*, int, int);

void BSTextureStreamer_RequestPrefetch(void* arID, unsigned int auiMinLOD, unsigned int auiPriority)
{
    BSTextureStreamer_Manager_RequestPrefetch(BSTSingletonSDMBase_pinstanceS_BSTextureStreamer, arID, auiMinLOD, auiPriority);
}
}   // namespace ns_BSTextureStreamer_RequestPrefetch

// @f4 0x141caf0f0  bsmain/BSTextureStreamer.cpp:3219
namespace ns_BSTextureStreamer_GetChunkUncompressedSizesFromStream {
struct Stream;
struct Arg2;
struct Arg1;

struct Stream
{
	char pad00[0x10];
	unsigned __int64 puiUncompressedSizesA;
	char pad18[0x28];
	unsigned int uiChunkCount;
};

struct Arg2
{
	unsigned int u0;
};

struct Arg1
{
	unsigned __int64 u0;
};

void BSTextureStreamer_GetChunkUncompressedSizesFromStream(Stream* arStream, Arg1* apOutSizes, Arg2* auiOutChunkCount)
{
	auiOutChunkCount->u0 = arStream->uiChunkCount;
	unsigned __int64 u102 = arStream->puiUncompressedSizesA;
	apOutSizes->u0 = u102;
}
}   // namespace ns_BSTextureStreamer_GetChunkUncompressedSizesFromStream

// @f4 0x141caf110  bsmain/BSTextureStreamer.cpp:3228
namespace ns_BSTextureStreamer_GetAvailableMipsFromStream {
struct BSTextureStreamer_ChunkDesc {
    char unk00[0x10];
    unsigned short usMipFirst;   // 10
    unsigned short usMipLast;  // 12
    char unk14[4];
};

struct Stream {
    char unk00[8];
    BSTextureStreamer_ChunkDesc* pChunkA;  // 08
    char unk10[0x3c];
    unsigned int uiFirstAvailChunk;       // 4c
    unsigned int uiLastAvailChunk;       // 50
};

// src: reasoned; reads the first value of entry indexA and the second value of entry indexB. Name unknown.
void BSTextureStreamer_GetAvailableMipsFromStream(Stream* arStream, unsigned int* auiOutFirstMip, unsigned int* auiOutLastMip)
{
    *auiOutFirstMip = arStream->pChunkA[arStream->uiFirstAvailChunk].usMipFirst;
    *auiOutLastMip = arStream->pChunkA[arStream->uiLastAvailChunk].usMipLast;
}
}   // namespace ns_BSTextureStreamer_GetAvailableMipsFromStream

// @f4 0x141caf140  bsmain/BSTextureStreamer.cpp:3237
namespace ns_BSTextureStreamer_ReadMipsToTexture {
struct Stream;

void BSTextureStreamer_PreloadState_ReadMipsToTexture(void* a, Stream* self, void* arg);
void BSTextureStreamer_ReadState_ReadMipsToTexture(void* a, Stream* self, void* arg);

struct Stream
{
    char pad0[0x18];
    void* pPreload;    // 0x18
    void* pRead;   // 0x20

    void BSTextureStreamer_ReadMipsToTexture(void* arg);
};

void Stream::BSTextureStreamer_ReadMipsToTexture(void* apDest)
{
    if (pPreload)
        BSTextureStreamer_PreloadState_ReadMipsToTexture(pPreload, this, apDest);
    else if (pRead)
        BSTextureStreamer_ReadState_ReadMipsToTexture(pRead, this, apDest);
}
}   // namespace ns_BSTextureStreamer_ReadMipsToTexture

// @f4 0x141caf180  bsmain/BSTextureStreamer.cpp:3255
namespace ns_BSTextureStreamer_BeginMipIteration {
// One 0x18-byte entry of the animation table.  src: reasoned name
struct BSTextureStreamer_ChunkDesc {
    char pad00[0x10];
    uint16_t usMipFirst;   // +0x10
    uint16_t usMipLast;   // +0x12
    char pad14[4];
};

// The animation state.  src: reasoned name
struct Stream {
    char pad00[8];
    BSTextureStreamer_ChunkDesc* pChunkA;     // +0x08
    char pad10[8];
    void* pPreload;      // +0x18
    void* pRead;      // +0x20
    char pad28[0x1c];
    uint32_t uiCurrentChunk;   // +0x44
    uint32_t uiCurrentMip;   // +0x48
    uint32_t uiFirstAvailChunk;   // +0x4c
    uint32_t uiLastAvailChunk;   // +0x50
};

extern "C" bool BSTextureStreamer_PreloadState_BeginMipIteration(void* owner, Stream* self);
extern "C" bool BSTextureStreamer_ReadState_BeginMipIteration(void* owner, Stream* self);

// Reports the current frame's two 16-bit values and the frame advance result.
// src: reasoned name
bool BSTextureStreamer_BeginMipIteration(Stream* arStream, uint32_t* auiStartMip, uint32_t* auiEndMip)
{
    BSTextureStreamer_ChunkDesc* entries = arStream->pChunkA;
    bool bresult = false;

    uint32_t index = arStream->uiFirstAvailChunk;
    uint16_t current = entries[index].usMipFirst;
    arStream->uiCurrentChunk = 0;
    arStream->uiCurrentMip = current;

    uint32_t nextIndex = arStream->uiLastAvailChunk;
    *auiEndMip = entries[nextIndex].usMipLast;

    if (arStream->pPreload != NULL)
        bresult = BSTextureStreamer_PreloadState_BeginMipIteration(arStream->pPreload, arStream);
    else if (arStream->pRead != NULL)
        bresult = BSTextureStreamer_ReadState_BeginMipIteration(arStream->pRead, arStream);

    *auiStartMip = arStream->uiCurrentMip;

    return bresult;
}
}   // namespace ns_BSTextureStreamer_BeginMipIteration

// @f4 0x141caf2a0  bsmain/BSTextureStreamer.cpp:3311
// Does nothing (an empty override or callback).
void BSTextureStreamer_SetThreadAffinityEnabled()
{
}

// @f4 0x141caf2b0  bsmain/BSTextureStreamer.cpp:56
// Always false (a trivial override).
bool BSTextureStreamer_CanUseHardwareDecompression(unsigned int aTextureSize)
{
    return false;
}

// @f4 0x141caf2c0  bsmain/BSTextureStreamer.cpp:2666
namespace ns_BSTextureStreamer_PreloadState_ReadMipsToTexture {
namespace BSTextureStreamer {

class StreamDetailI {
public:
    virtual ~StreamDetailI();
    virtual void Reserved01() = 0;
    virtual void SetTotalOut(unsigned size) = 0;
    virtual void SetAvailableIn(unsigned size) = 0;
    virtual void Reserved04() = 0;
    virtual bool HasInput() = 0;
    virtual void SetInputBuffer(const char* data) = 0;
    virtual void Reserved07() = 0;
    virtual void Uninitialize() = 0;
    virtual bool Reset() = 0;
    virtual size_t GetOutputPosition() = 0;
    virtual void SetOutputBuffer(char* data) = 0;
    virtual bool Inflate() = 0;

    bool isSoftware;
};

struct MipChunk {
    uint64_t uiDataFileOffset;
    unsigned uiSize;
    unsigned uiUncompressedSize;
    unsigned short usMipFirst;
    unsigned short usMipLast;
};

struct Stream {
    StreamDetailI* pStreamDetail;
    const MipChunk* pChunkA;
    const unsigned* puiUncompressedSizesA;
    char unknownStreamState[0x2c];
    unsigned uiCurrentChunk;
    unsigned uiCurrentMip;
    unsigned uiFirstAvailChunk;
    unsigned uiLastAvailChunk;
};

bool DecompressThroughShadowBuffer(Stream& stream, char*& destination);

class PreloadState {
public:
    bool ReadMipsToTexture(Stream& stream, char* destination);

private:
    const char* pInputBuffer;
    const char* pInputPos;
};

// src: PC_PDB_2019 0x141caf2c0
bool PreloadState::ReadMipsToTexture(Stream& arStream, char* apDest)
{
    char* output = apDest;
    arStream.uiCurrentChunk = 0;
    pInputPos = pInputBuffer;
    bool bresult = true;
    if (arStream.uiCurrentChunk < arStream.uiFirstAvailChunk) {
        do {
            output += arStream.puiUncompressedSizesA[arStream.uiCurrentChunk++];
        } while (arStream.uiCurrentChunk < arStream.uiFirstAvailChunk);
        apDest = output;
    }

    const unsigned uilastChunk = arStream.uiLastAvailChunk;
    while (arStream.uiCurrentChunk <= uilastChunk && bresult) {
        arStream.pStreamDetail->SetAvailableIn(arStream.pChunkA[arStream.uiCurrentChunk].uiSize);
        arStream.pStreamDetail->SetInputBuffer(pInputPos);
        if (!arStream.pStreamDetail->isSoftware) {
            arStream.pStreamDetail->SetOutputBuffer(output);
            bresult = arStream.pStreamDetail->Inflate();
            output += arStream.puiUncompressedSizesA[arStream.uiCurrentChunk];
            apDest = output;
        } else {
            bresult = DecompressThroughShadowBuffer(arStream, apDest);
            output = apDest;
        }

        pInputPos += arStream.pChunkA[arStream.uiCurrentChunk].uiSize;
        ++arStream.uiCurrentChunk;
        arStream.pStreamDetail->Reset();
        arStream.pStreamDetail->SetTotalOut(0);
    }
    return bresult;
}

}
}   // namespace ns_BSTextureStreamer_PreloadState_ReadMipsToTexture

// @f4 0x141caf3f0  bsmain/BSTextureStreamer.cpp:2721
namespace ns_BSTextureStreamer_PreloadState_BeginMipIteration {
struct BSTextureStreamer_ChunkDesc
{
    uint64_t uiDataFileOffset;
    uint32_t uiSize;  // 0x08
    uint32_t uiUncompressedSize;
    uint64_t unk10;
};

struct StreamDetailI
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void SetAvailableIn(uint32_t size); // slot 3
    virtual void unk04();
    virtual void unk05();
    virtual void SetInputBuffer(void* data);    // slot 6

    bool isSoftware; // 0x08
};

struct Stream
{
    StreamDetailI*  pStreamDetail;    // 0x00
    BSTextureStreamer_ChunkDesc* pChunkA; // 0x08
    uint8_t          unk10[0x34];
    uint32_t         uiCurrentChunk;   // 0x44
    uint32_t         uiCurrentMip;
    uint32_t         uiFirstAvailChunk;   // 0x4C
};

struct PreloadState
{
    bool BSTextureStreamer_PreloadState_BeginMipIteration(Stream* context);

    void*    pInputBuffer;   // 0x00
    void*    pInputPos; // 0x08
    uint64_t pShadowPos;
    void*    pShadowBuffer;    // 0x18
};

// Rewinds the buffer and writes it to the context's sink, through a copy when the sink is not direct.
bool PreloadState::BSTextureStreamer_PreloadState_BeginMipIteration(Stream* arStream)
{
    arStream->uiCurrentChunk = 0;
    pInputPos = pInputBuffer;
    while (arStream->uiCurrentChunk < arStream->uiFirstAvailChunk)
    {
        ++arStream->uiCurrentChunk;
    }
    arStream->pStreamDetail->SetAvailableIn(arStream->pChunkA[arStream->uiCurrentChunk].uiSize);
    arStream->pStreamDetail->SetInputBuffer(pInputPos);
    if (!arStream->pStreamDetail->isSoftware)
    {
        uint32_t size = arStream->pChunkA[arStream->uiCurrentChunk].uiSize;
        memcpy_s(pShadowBuffer, size, pInputPos, size);
        arStream->pStreamDetail->SetInputBuffer(pShadowBuffer);
    }
    return true;
}
}   // namespace ns_BSTextureStreamer_PreloadState_BeginMipIteration

// @f4 0x141caf490  bsmain/BSTextureStreamer.cpp:2751
namespace ns_BSTextureStreamer_PreloadState_ReadNextMip {
namespace BSTextureStreamer {

struct ChunkDesc {
    uint64_t uiDataFileOffset;
    uint32_t uiSize;
    uint32_t uiUncompressedSize;
    uint16_t usMipFirst;
    uint16_t usMipLast;
    uint32_t uiPadding;
};

class StreamDetailI {
public:
    virtual ~StreamDetailI();
    virtual void vfn1();
    virtual void SetTotalOut(uint32_t);
    virtual void SetAvailableIn(uint32_t);
    virtual void SetAvailableOut(uint32_t);
    virtual bool InputAvailable() const;
    virtual void SetInputBuffer(void*);
    virtual void vfn7();
    virtual void vfn8();
    virtual bool Reset();
    virtual size_t GetTotalOut() const;
    virtual void SetOutputBuffer(void*);
    virtual bool Inflate();

    bool isSoftware;
};

struct PreloadState;
struct ReadState;
class BSEventFlag;

struct Stream {
    StreamDetailI* pStreamDetail;
    const ChunkDesc* pChunkA;
    const uint32_t* puiUncompressedSizesA;
    PreloadState* pPreload;
    ReadState* pRead;
    BSEventFlag* pEventFlag;
    void* pShadowBuffer;
    uint32_t uiShadowBufferSize;
    uint32_t uiShadowAvail;
    uint32_t uiChunkCount;
    uint32_t uiCurrentChunk;
    uint32_t uiCurrentMip;
    uint32_t uiFirstAvailChunk;
    uint32_t uiLastAvailChunk;
};

struct PreloadState {
    void* pInputBuffer;
    char* pInputPos;
    char* pShadowPos;
    void* pShadowBuffer;

    bool ReadNextMip(Stream& arStream, void* apDest, size_t auiDestSize);
};

// src: PC_PDB_2019 0x141caf490
bool PreloadState::ReadNextMip(Stream& arStream, void* apDest, size_t auiDestSize) {
    bool bOk = true;
    while (auiDestSize != 0 && bOk) {
        if (arStream.uiShadowAvail == 0) {
            pShadowPos = static_cast<char*>(arStream.pShadowBuffer);
            if (!arStream.pStreamDetail->isSoftware) {
                if (!arStream.pStreamDetail->InputAvailable()) {
                    pInputPos += arStream.pChunkA[arStream.uiCurrentChunk].uiSize;
                    ++arStream.uiCurrentChunk;
                    uint32_t uiInputSize = arStream.pChunkA[arStream.uiCurrentChunk].uiSize;
                    memcpy_s(pShadowBuffer, uiInputSize, pInputPos, uiInputSize);
                    arStream.pStreamDetail->SetInputBuffer(pShadowBuffer);
                    arStream.pStreamDetail->SetAvailableIn(uiInputSize);
                }
                arStream.uiShadowAvail = arStream.pChunkA[arStream.uiCurrentChunk].uiUncompressedSize;
                arStream.pStreamDetail->SetOutputBuffer(arStream.pShadowBuffer);
                bOk = arStream.pStreamDetail->Inflate();
                arStream.pStreamDetail->SetAvailableIn(0);
            } else {
                if (!arStream.pStreamDetail->InputAvailable()) {
                    pInputPos += arStream.pChunkA[arStream.uiCurrentChunk].uiSize;
                    ++arStream.uiCurrentChunk;
                    arStream.pStreamDetail->Reset();
                    arStream.pStreamDetail->SetTotalOut(0);
                    arStream.pStreamDetail->SetAvailableIn(arStream.pChunkA[arStream.uiCurrentChunk].uiSize);
                    arStream.pStreamDetail->SetInputBuffer(pInputPos);
                }
                size_t prevOut = arStream.pStreamDetail->GetTotalOut();
                arStream.pStreamDetail->SetAvailableOut(arStream.uiShadowBufferSize);
                arStream.pStreamDetail->SetOutputBuffer(arStream.pShadowBuffer);
                bOk = arStream.pStreamDetail->Inflate();
                if (bOk) {
                    arStream.uiShadowAvail = static_cast<uint32_t>(arStream.pStreamDetail->GetTotalOut() - prevOut);
                }
            }
        }
        if (arStream.uiShadowAvail != 0) {
            size_t uitocopy = arStream.uiShadowAvail;
            if (auiDestSize < uitocopy) {
                uitocopy = auiDestSize;
            }
            if (apDest) {
                memcpy_s(apDest, uitocopy, pShadowPos, uitocopy);
                apDest = static_cast<char*>(apDest) + uitocopy;
            }
            pShadowPos += uitocopy;
            auiDestSize -= uitocopy;
            arStream.uiShadowAvail -= static_cast<uint32_t>(uitocopy);
        }
    }
    ++arStream.uiCurrentMip;
    if (!bOk || arStream.uiCurrentMip > arStream.pChunkA[arStream.uiLastAvailChunk].usMipLast) {
        arStream.pStreamDetail->Reset();
        arStream.pStreamDetail->SetTotalOut(0);
    }
    return bOk;
}

}  // namespace BSTextureStreamer
}   // namespace ns_BSTextureStreamer_PreloadState_ReadNextMip

// @f4 0x141caf6c0  bsmain/BSTextureStreamer.cpp:2833
namespace ns_BSTextureStreamer_PreloadState_SkipBytes {
class BSEventFlag;

namespace BSTextureStreamer
{
    struct PreloadState;
    struct ReadState;

    // One compressed chunk of a streamed texture.  src: modding community (the BA2 texture chunk record)
    struct ChunkDesc
    {
        unsigned __int64 uiDataFileOffset;       // 0x00
        unsigned int uiSize;       // 0x08
        unsigned int uiUncompressedSize;     // 0x0c
        unsigned short usMipFirst;       // 0x10
        unsigned short usMipLast;        // 0x12
        unsigned int uiPadding;            // 0x14
    };

    // The decompressor behind a stream (zlibStreamDetail in the game).  src: PC_PDB_2019 (StreamDetailI, vtable
    // 0x142e2ef88); the slot names are reasoned from the zlib stream fields they set, except Uninitialize
    class StreamDetailI
    {
    public:
        virtual ~StreamDetailI();                                   // 0x00
        virtual void Initialize();                                  // 0x08
        virtual void SetTotalOut(int aiTotalOut);                   // 0x10
        virtual void SetAvailableIn(unsigned int auiAvailableIn);   // 0x18
        virtual void SetAvailableOut(unsigned int auiAvailableOut); // 0x20
        virtual bool InputAvailable();                              // 0x28
        virtual void SetInputBuffer(void* apBuffer);                // 0x30
        virtual void Virtual38();                                   // 0x38
        virtual void Uninitialize();                                // 0x40
        virtual void Reset();                                       // 0x48
        virtual unsigned __int64 GetTotalOut();                     // 0x50
        virtual void SetOutputBuffer(void* apBuffer);               // 0x58
        virtual bool Inflate();                                     // 0x60
    };

    // src: PC_PDB_2019 (Stream, 0x58 bytes)
    struct Stream
    {
        StreamDetailI* pStreamDetail;               // 0x00
        const ChunkDesc* pChunkA;                   // 0x08
        const unsigned int* puiUncompressedSizesA;  // 0x10
        PreloadState* pPreload;                     // 0x18
        ReadState* pRead;                           // 0x20
        BSEventFlag* pEventFlag;                    // 0x28
        void* pShadowBuffer;                        // 0x30
        unsigned int uiShadowBufferSize;            // 0x38
        unsigned int uiShadowAvail;                 // 0x3c
        unsigned int uiChunkCount;                  // 0x40
        unsigned int uiCurrentChunk;                // 0x44
        unsigned int uiCurrentMip;                  // 0x48
        unsigned int uiFirstAvailChunk;             // 0x4c
        unsigned int uiLastAvailChunk;              // 0x50
    };

    // src: PC_PDB_2019 (PreloadState, 0x20 bytes)
    struct PreloadState
    {
        bool SkipBytes(Stream& arStream, unsigned __int64 aSkipCount);

        void* pInputBuffer;   // 0x00
        char* pInputPos;      // 0x08
        char* pShadowPos;     // 0x10
        void* pShadowBuffer;  // 0x18
    };
}

// src: PC_PDB_2019 0x141caf6c0
// Moves the shadow position on by aSkipCount bytes of decompressed data, inflating more chunks as needed; on a failed
// inflate the decompressor is reset.
bool BSTextureStreamer::PreloadState::SkipBytes(Stream& arStream, unsigned __int64 aSkipCount)
{
    bool bStreamOk = true;
    if (aSkipCount)
    {
        while (aSkipCount && bStreamOk)
        {
            if (arStream.uiShadowAvail == 0)
            {
                pShadowPos = static_cast<char*>(arStream.pShadowBuffer);
                if (!arStream.pStreamDetail->InputAvailable())
                {
                    pInputPos += arStream.pChunkA[arStream.uiCurrentChunk].uiSize;
                    ++arStream.uiCurrentChunk;
                    arStream.pStreamDetail->Reset();
                    arStream.pStreamDetail->SetTotalOut(0);
                    arStream.pStreamDetail->SetAvailableIn(arStream.pChunkA[arStream.uiCurrentChunk].uiSize);
                    arStream.pStreamDetail->SetInputBuffer(pInputPos);
                }
                const unsigned __int64 uiStartOut = arStream.pStreamDetail->GetTotalOut();
                arStream.pStreamDetail->SetAvailableOut(arStream.uiShadowBufferSize);
                arStream.pStreamDetail->SetOutputBuffer(arStream.pShadowBuffer);
                const bool bInflated = arStream.pStreamDetail->Inflate();
                if (bInflated)
                    arStream.uiShadowAvail = static_cast<unsigned int>(arStream.pStreamDetail->GetTotalOut() - uiStartOut);
                bStreamOk = bInflated;
            }

            if (arStream.uiShadowAvail)
            {
                const unsigned __int64 toskip = aSkipCount < arStream.uiShadowAvail ? aSkipCount : arStream.uiShadowAvail;
                pShadowPos += toskip;
                aSkipCount -= toskip;
                arStream.uiShadowAvail -= static_cast<unsigned int>(toskip);
            }
        }
        if (!bStreamOk)
        {
            arStream.pStreamDetail->Reset();
            arStream.pStreamDetail->SetTotalOut(0);
        }
    }
    return bStreamOk;
}
}   // namespace ns_BSTextureStreamer_PreloadState_SkipBytes

// @f4 0x141caf820  bsmain/BSTextureStreamer.cpp:2924
namespace ns_BSTextureStreamer_ReadState_ReadMipsToTexture {
struct BSTextureStreamer_StreamDetailI;
struct ReaderMethods {
  void *beforeSelect[2];
  void (*select)(BSTextureStreamer_StreamDetailI *, unsigned);
  void (*SetAvailableIn)(BSTextureStreamer_StreamDetailI *, unsigned);
  void *beforeSource[2];
  void (*SetInputBuffer)(BSTextureStreamer_StreamDetailI *, void *);
  void *beforeReset[2];
  void (*reset)(BSTextureStreamer_StreamDetailI *);
  void *beforeOffset;
  void (*SetOutputBuffer)(BSTextureStreamer_StreamDetailI *, unsigned __int64);
  bool (*Inflate)(BSTextureStreamer_StreamDetailI *);
};
struct BSTextureStreamer_StreamDetailI {
  ReaderMethods *methods;
  bool isSoftware;
};
struct Stream;
struct AsyncMethods {
  void *beforeStart[12];
  void (*start)(Stream *, void *, unsigned __int64, unsigned __int64, unsigned,
                unsigned *, unsigned *, void *);
  void (*complete)(Stream *, unsigned *, unsigned, void *);
};
struct Stream {
  AsyncMethods *methods;
  unsigned uiTotalSize, uiFlags;
};
struct ChunkDesc {
  unsigned __int64 uiDataFileOffset;
  unsigned uiSize, uiUncompressedSize;
  void *context;
};
struct BSTextureStreamer_Stream {
  BSTextureStreamer_StreamDetailI *pStreamDetail;
  ChunkDesc *pChunkA;
  unsigned *puiUncompressedSizesA;
  char rangeState[0x10];
  void *pEventFlag;
  char taskState[0x14];
  unsigned uiCurrentChunk, uiCurrentMip, uiFirstAvailChunk, uiLastAvailChunk;
  bool BSTextureStreamer_DecompressThroughShadowBuffer(unsigned __int64 *);
  void advance(unsigned &pending) {
    ++uiCurrentChunk;
    pending = pChunkA[uiCurrentChunk].uiSize;
    pStreamDetail->methods->reset(pStreamDetail);
    pStreamDetail->methods->select(pStreamDetail, 0);
  }
};
struct ReadState {
  void *pBuffers[2];
  Stream *spStream;
  unsigned __int64 pCurrentOut, uiPos;
  unsigned uiTags[2], uiTagVals[2];
  unsigned uiBufferSize, uiRemainFetch, uiRemainIn, uiUncompSize, uiWhichFetch, uiWhichWait,
      uiToFetch;
  unsigned uiChunkRemain, uiChunkToFetch, uiFetchingChunk, uiPriority;
  void BSTextureStreamer_ReadState_StartNextFetch(BSTextureStreamer_Stream *);
  void start(BSTextureStreamer_Stream &req, unsigned amount) {
    if (!(spStream->uiFlags & 1))
      spStream->methods->start(spStream, pBuffers[0], amount, uiPos, uiPriority,
                             uiTags, uiTagVals, req.pEventFlag);
  }
  void complete(BSTextureStreamer_Stream &req) {
    BSTextureStreamer_ReadState_StartNextFetch(&req);
    spStream->methods->complete(spStream, &uiTags[uiWhichWait],
                              uiTagVals[uiWhichWait], req.pEventFlag);
    uiTagVals[uiWhichWait] = 0;
    uiTags[uiWhichWait] = 0;
  }
  bool BSTextureStreamer_ReadState_ReadMipsToTexture(BSTextureStreamer_Stream &, unsigned __int64);
};
bool ReadState::BSTextureStreamer_ReadState_ReadMipsToTexture(BSTextureStreamer_Stream &arStream, unsigned __int64 apDest) {
  for (arStream.uiCurrentChunk = 0; arStream.uiCurrentChunk < arStream.uiFirstAvailChunk; ++arStream.uiCurrentChunk)
    apDest += arStream.puiUncompressedSizesA[arStream.uiCurrentChunk];
  unsigned uilastChunk = arStream.uiLastAvailChunk;
  unsigned &firstTicket = uiTags[0];
  unsigned &firstAmount = uiTagVals[0];
  firstTicket = uiTags[1] = 0;
  firstAmount = 0;
  uiTagVals[1] = 0;
  uiWhichFetch = uiWhichWait = 0;
  pCurrentOut = apDest;
  uiRemainIn = uiRemainFetch = arStream.pChunkA[arStream.uiCurrentChunk].uiSize;
  uiPos = arStream.pChunkA[arStream.uiCurrentChunk].uiDataFileOffset;
  uiFetchingChunk = arStream.uiCurrentChunk;
  uiChunkToFetch = uiChunkRemain = uilastChunk - arStream.uiCurrentChunk + 1;
  bool success;
  if (!arStream.pStreamDetail->isSoftware) {
    start(arStream, uiRemainIn);
    uiRemainFetch -= uiRemainIn;
    uiPos += uiRemainIn;
    do {
      complete(arStream);
      arStream.pStreamDetail->methods->SetAvailableIn(arStream.pStreamDetail, uiRemainIn);
      arStream.pStreamDetail->methods->SetInputBuffer(arStream.pStreamDetail, pBuffers[uiWhichWait]);
      arStream.pStreamDetail->methods->SetOutputBuffer(arStream.pStreamDetail, pCurrentOut);
      success = arStream.pStreamDetail->methods->Inflate(arStream.pStreamDetail);
      uiRemainIn = 0;
      pCurrentOut += arStream.pChunkA[arStream.uiCurrentChunk].uiUncompressedSize;
      uiWhichWait ^= 1;
      if (--uiChunkRemain)
        arStream.advance(uiRemainIn);
    } while (uiChunkRemain && success);
  } else {
    uiToFetch = uiRemainIn < uiBufferSize ? uiRemainIn : uiBufferSize;
    start(arStream, uiToFetch);
    uiRemainFetch -= uiToFetch;
    uiPos += uiToFetch;
    do {
      complete(arStream);
      unsigned uitoread = uiBufferSize;
      if (uiRemainIn < uitoread)
        uitoread = uiRemainIn;
      if (uitoread) {
        uiRemainIn -= uitoread;
        arStream.pStreamDetail->methods->SetAvailableIn(arStream.pStreamDetail, uitoread);
        arStream.pStreamDetail->methods->SetInputBuffer(arStream.pStreamDetail, pBuffers[uiWhichWait]);
        success = arStream.BSTextureStreamer_DecompressThroughShadowBuffer(&pCurrentOut);
        uiWhichWait ^= 1;
        if (!uiRemainIn && --uiChunkRemain)
          arStream.advance(uiRemainIn);
      } else
        success = false;
    } while (uiChunkRemain && success);
  }
  return success;
}
}   // namespace ns_BSTextureStreamer_ReadState_ReadMipsToTexture

// @f4 0x141cafb10  bsmain/BSTextureStreamer.cpp:3039
namespace ns_BSTextureStreamer_ReadState_BeginMipIteration {
// src: PC_PDB_2019 0x141cafb10

class BSEventFlag;

// The read stream the texture streamer reads from.
class BSResource_Stream {
public:
    virtual void FUN_00();
    virtual void FUN_01();
    virtual void FUN_02();
    virtual void FUN_03(void* apArg);
    virtual void FUN_04();
    virtual void FUN_05();
    virtual void FUN_06();
    virtual void FUN_07();
    virtual void FUN_08();
    virtual void FUN_09();
    virtual void FUN_0a();
    virtual void FUN_0b();
    virtual void DoStartTaggedPrioritizedRead(void* apDest, unsigned int auiSize, unsigned __int64 auiOffset,
                             unsigned int auiPriority, volatile unsigned int* apuiTags,
                             unsigned int* apuiTagVals, BSEventFlag* apEventFlag);

    int uiTotalSize;
    unsigned int uiFlags;
};

// The stream's private detail object.
class BSStreamDetail {
public:
    virtual void FUN_00();
    virtual void FUN_01();
    virtual void FUN_02();
    virtual void SetAvailableIn(void* apArg);
};

struct BSTextureStreamer {
    struct ChunkDesc;
    struct Stream;
    struct ReadState;
};

struct BSTextureStreamer::ChunkDesc {
    unsigned __int64 uiOffset;
    unsigned int uiUncompressedSize;
    unsigned int uiCompressedSize;
    unsigned int uiChunkIndex;
    unsigned int uiFlags;
};

struct BSTextureStreamer::Stream {
    BSStreamDetail* pStreamDetail;
    const ChunkDesc* pChunkA;
    const unsigned int* puiUncompressedSizesA;
    void* pPreload;
    ReadState* pRead;
    BSEventFlag* pEventFlag;
    void* pShadowBuffer;
    unsigned int uiShadowBufferSize;
    unsigned int uiShadowAvail;
    unsigned int uiChunkCount;
    unsigned int uiCurrentChunk;
    unsigned int uiCurrentMip;
    unsigned int uiFirstAvailChunk;
    unsigned int uiLastAvailChunk;
};

struct BSTextureStreamer::ReadState {
    void* pBuffers[2];
    BSResource_Stream* spStream;
    char* pCurrentOut;
    unsigned __int64 uiPos;
    volatile unsigned int uiTags[2];
    unsigned int uiTagVals[2];
    unsigned int uiBufferSize;
    unsigned int uiRemainFetch;
    unsigned int uiRemainIn;
    unsigned int uiUncompSize;
    unsigned int uiWhichFetch;
    unsigned int uiWhichWait;
    unsigned int uiToFetch;
    unsigned int uiChunkRemain;
    unsigned int uiChunkToFetch;
    unsigned int uiFetchingChunk;
    unsigned int uiPriority;

    bool BeginMipIteration(BSTextureStreamer::Stream& arStream);
};

bool BSTextureStreamer::ReadState::BeginMipIteration(BSTextureStreamer::Stream& arStream)
{
    while (arStream.uiCurrentChunk < arStream.uiFirstAvailChunk)
        arStream.uiCurrentChunk++;

    pCurrentOut = static_cast<char*>(arStream.pShadowBuffer);
    uiTags[0] = uiTags[1] = 0;
    uiTagVals[0] = uiTagVals[1] = 0;

    unsigned __int64 uiOffset = arStream.pChunkA[arStream.uiCurrentChunk].uiOffset;
    uiPos = uiOffset;

    unsigned int uiChunkSize = arStream.pChunkA[arStream.uiCurrentChunk].uiUncompressedSize;
    uiWhichFetch = 0;
    uiWhichWait = 0;
    uiRemainFetch = uiChunkSize;
    uiRemainIn = uiChunkSize;
    uiToFetch = uiChunkSize < uiBufferSize ? uiChunkSize : uiBufferSize;

    unsigned int uiChunksAvail = arStream.uiLastAvailChunk - arStream.uiCurrentChunk + 1;
    uiChunkRemain = uiChunksAvail;
    uiChunkToFetch = uiChunksAvail;
    uiFetchingChunk = arStream.uiCurrentChunk;

    BSResource_Stream* pStream = spStream;
    if ((pStream->uiFlags & 1) == 0)
        pStream->DoStartTaggedPrioritizedRead(pBuffers[0], uiToFetch, uiOffset, uiPriority, uiTags, uiTagVals, arStream.pEventFlag);

    arStream.pStreamDetail->SetAvailableIn(0);

    uiRemainFetch -= uiToFetch;
    uiPos += uiToFetch;
    return true;
}
}   // namespace ns_BSTextureStreamer_ReadState_BeginMipIteration

// @f4 0x141cafc10  bsmain/BSTextureStreamer.cpp:3070
namespace ns_BSTextureStreamer_ReadState_ReadNextMip {
// src: reasoned
struct BSEventFlag;
struct BSResourceStream
{
    virtual void reserved00() = 0;
    virtual void DoOpen() = 0;
    virtual void DoClose() = 0;
    virtual void DoGetKey() = 0;
    virtual void DoGetInfo() = 0;
    virtual void DoClone() = 0;
    virtual void DoRead() = 0;
    virtual void DoReadAt() = 0;
    virtual void DoWrite() = 0;
    virtual void DoSeek() = 0;
    virtual void DoSetEndOfStream() = 0;
    virtual void DoPrefetchAt() = 0;
    virtual void DoStartTaggedPrioritizedRead(void* buffer, unsigned __int64 toFetch, unsigned __int64 pos, unsigned int priority, volatile unsigned int* tags, unsigned int* tagVals, void* eventFlag) = 0;

    virtual void DoWaitTags(unsigned int* tags, unsigned int tagValue, void* eventFlag) = 0;

    unsigned char reservedPad[4];
    unsigned int uiFlags;
};

// src: PDB 1.10.155
struct BSTextureStreamer
{
    struct StreamDetailI
    {
        virtual void reserved00() = 0;
        virtual void reserved08() = 0;
        virtual void SetTotalOut(unsigned int totalOut) = 0;
        virtual void SetAvailableIn(unsigned int available) = 0;
        virtual void SetAvailableOut(unsigned int available) = 0;
        virtual bool InputAvailable() = 0;
        virtual void SetInputBuffer(void* buffer) = 0;
        virtual void reserved38() = 0;
        virtual void reserved40() = 0;
        virtual bool Reset() = 0;
        virtual unsigned __int64 GetTotalOut() = 0;
        virtual void SetOutputBuffer(void* buffer) = 0;
        virtual bool Inflate() = 0;
    };

    struct ChunkDesc
    {
        unsigned __int64 uiDataFileOffset;
        unsigned int uiSize;
        unsigned int uiUncompressedSize;
        unsigned int uiCrc;
        unsigned int uiPadding;
    };

    struct Stream
    {
        StreamDetailI* pStreamDetail;
        const ChunkDesc* pChunkA;
        const unsigned int* puiUncompressedSizesA;
        void* pPreload;
        void* pRead;
        void* pEventFlag;
        void* pShadowBuffer;
        unsigned int uiShadowBufferSize;
        unsigned int uiShadowAvail;
        unsigned int uiChunkCount;
        unsigned int uiCurrentChunk;
        unsigned int uiCurrentMip;
        unsigned int uiFirstAvailChunk;
        unsigned int uiLastAvailChunk;
    };

    struct ReadState
    {
        void* pBuffers[2];
        BSResourceStream* spStream;
        char* pCurrentOut;
        unsigned __int64 uiPos;
        volatile unsigned int uiTags[2];
        unsigned int uiTagVals[2];
        unsigned int uiBufferSize;
        unsigned int uiRemainFetch;
        unsigned int uiRemainIn;
        unsigned int uiUncompSize;
        unsigned int uiWhichFetch;
        unsigned int uiWhichWait;
        unsigned int uiToFetch;
        unsigned int uiChunkRemain;
        unsigned int uiChunkToFetch;
        unsigned int uiFetchingChunk;
        unsigned int uiPriority;

        void StartNextFetch(Stream& arStream);
        bool ReadNextMip(Stream& arStream, void* apDest, unsigned __int64 auiDestSize);
    };
};

bool BSTextureStreamer::ReadState::ReadNextMip(Stream& arStream, void* apDest, unsigned __int64 auiDestSize) // src: PC_PDB_2019 0x141cafc10
{
    bool succeeded = true;
    char* pdest = (char*)apDest;

    for (unsigned __int64 uiremain = auiDestSize; uiremain != 0; )
    {
        if (!succeeded)
            break;

        if (arStream.uiShadowAvail == 0)
        {
            pCurrentOut = (char*)arStream.pShadowBuffer;
            if (!arStream.pStreamDetail->InputAvailable())
            {
                StartNextFetch(arStream);

                spStream->DoWaitTags((unsigned int*)&uiTags[uiWhichWait], uiTagVals[uiWhichWait], arStream.pEventFlag);
                uiTagVals[uiWhichWait] = 0;
                uiTags[uiWhichWait] = 0;

                unsigned int uitoread = uiBufferSize;
                unsigned int remainIn = uiRemainIn;
                if (remainIn < uitoread)
                    uitoread = remainIn;
                uiRemainIn = remainIn - uitoread;
                arStream.pStreamDetail->SetAvailableIn(uitoread);
                arStream.pStreamDetail->SetInputBuffer(pBuffers[uiWhichWait]);
            }

            unsigned __int64 totalOut = arStream.pStreamDetail->GetTotalOut();
            arStream.pStreamDetail->SetAvailableOut(arStream.uiShadowBufferSize);
            arStream.pStreamDetail->SetOutputBuffer(arStream.pShadowBuffer);
            bool inflated = arStream.pStreamDetail->Inflate();
            succeeded = inflated;
            if (inflated)
                arStream.uiShadowAvail = (unsigned int)(arStream.pStreamDetail->GetTotalOut() - totalOut);

            if (!arStream.pStreamDetail->InputAvailable())
            {
                uiWhichWait ^= 1u;
                if (uiRemainIn == 0 && --uiChunkRemain != 0)
                {
                    uiRemainIn = arStream.pChunkA[++arStream.uiCurrentChunk].uiSize;
                    succeeded = arStream.pStreamDetail->Reset();
                    if (succeeded)
                        arStream.pStreamDetail->SetTotalOut(0);
                }
            }
        }

        unsigned int avail = arStream.uiShadowAvail;
        if (avail != 0)
        {
            unsigned __int64 uitocopy = uiremain < avail ? uiremain : avail;
            if (pdest)
            {
                memcpy_s(pdest, uitocopy, pCurrentOut, uitocopy);
                pdest += uitocopy;
            }
            pCurrentOut += uitocopy;
            uiremain -= uitocopy;
            arStream.uiShadowAvail -= (unsigned int)uitocopy;
        }
    }

    ++arStream.uiCurrentMip;
    return succeeded;
}
}   // namespace ns_BSTextureStreamer_ReadState_ReadNextMip

// @f4 0x141cafde0  bsmain/BSTextureStreamer.cpp:3141
namespace ns_BSTextureStreamer_ReadState_SkipBytes {
// src: reasoned
struct BSEventFlag;
struct BSResource_Stream
{
    virtual void reserved00() = 0;
    virtual void DoOpen() = 0;
    virtual void DoClose() = 0;
    virtual void DoGetKey() = 0;
    virtual void DoGetInfo() = 0;
    virtual void DoClone() = 0;
    virtual void DoRead() = 0;
    virtual void DoReadAt() = 0;
    virtual void DoWrite() = 0;
    virtual void DoSeek() = 0;
    virtual void DoSetEndOfStream() = 0;
    virtual void DoPrefetchAt() = 0;
    virtual void DoStartTaggedPrioritizedRead(void* buffer, unsigned __int64 toFetch, unsigned __int64 pos, unsigned int priority, volatile unsigned int* tags, unsigned int* tagVals, void* eventFlag) = 0;

    virtual void DoWaitTags(unsigned int* tags, unsigned int tagValue, void* eventFlag) = 0;

    unsigned char reservedPad[4];
    unsigned int uiFlags;
};

// src: PDB 1.10.155
struct BSTextureStreamer
{
    struct StreamDetailI
    {
        virtual void reserved00() = 0;
        virtual void reserved08() = 0;
        virtual void SetTotalOut(unsigned int totalOut) = 0;
        virtual void SetAvailableIn(unsigned int available) = 0;
        virtual void SetAvailableOut(unsigned int available) = 0;
        virtual bool InputAvailable() = 0;
        virtual void SetInputBuffer(void* buffer) = 0;
        virtual void reserved38() = 0;
        virtual void reserved40() = 0;
        virtual bool Reset() = 0;
        virtual unsigned __int64 GetTotalOut() = 0;
        virtual void SetOutputBuffer(void* buffer) = 0;
        virtual bool Inflate() = 0;
    };

    struct ChunkDesc
    {
        unsigned __int64 uiDataFileOffset;
        unsigned int uiSize;
        unsigned int uiUncompressedSize;
        unsigned int uiCrc;
        unsigned int uiPadding;
    };

    struct Stream
    {
        StreamDetailI* pStreamDetail;
        const ChunkDesc* pChunkA;
        const unsigned int* puiUncompressedSizesA;
        void* pPreload;
        void* pRead;
        void* pEventFlag;
        void* pShadowBuffer;
        unsigned int uiShadowBufferSize;
        unsigned int uiShadowAvail;
        unsigned int uiChunkCount;
        unsigned int uiCurrentChunk;
        unsigned int uiCurrentMip;
        unsigned int uiFirstAvailChunk;
        unsigned int uiLastAvailChunk;
    };

    struct ReadState
    {
        void* pBuffers[2];
        BSResource_Stream* spStream;
        char* pCurrentOut;
        unsigned __int64 uiPos;
        volatile unsigned int uiTags[2];
        unsigned int uiTagVals[2];
        unsigned int uiBufferSize;
        unsigned int uiRemainFetch;
        unsigned int uiRemainIn;
        unsigned int uiUncompSize;
        unsigned int uiWhichFetch;
        unsigned int uiWhichWait;
        unsigned int uiToFetch;
        unsigned int uiChunkRemain;
        unsigned int uiChunkToFetch;
        unsigned int uiFetchingChunk;
        unsigned int uiPriority;

        bool SkipBytes(Stream& arStream, unsigned __int64 aSkipCount);
    };
};

bool BSTextureStreamer::ReadState::SkipBytes(Stream& arStream, unsigned __int64 aSkipCount) // src: PC_PDB_2019 0x141cafde0
{
    bool succeeded = true;

    for (unsigned __int64 uiremain = aSkipCount; uiremain != 0; )
    {
        if (!succeeded)
            break;

        if (arStream.uiShadowAvail == 0)
        {
            pCurrentOut = (char*)arStream.pShadowBuffer;
            if (!arStream.pStreamDetail->InputAvailable())
            {
                if (uiRemainFetch == 0)
                {
                    ++uiFetchingChunk;
                    uiRemainFetch = arStream.pChunkA[uiFetchingChunk].uiSize;
                    uiPos = arStream.pChunkA[uiFetchingChunk].uiDataFileOffset;

                }

                if (uiRemainFetch)
                {
                    uiToFetch = uiRemainFetch < uiBufferSize ? uiRemainFetch : uiBufferSize;
                    uiWhichFetch ^= 1u;
                    uiTagVals[uiWhichFetch] = 0;
                    uiTags[uiWhichFetch] = 0;
                    BSResource_Stream* pStream = spStream;
                    if ((pStream->uiFlags & 1) == 0)
                        pStream->DoStartTaggedPrioritizedRead(pBuffers[uiWhichFetch], uiToFetch, uiPos, uiPriority, (unsigned int*)&uiTags[uiWhichFetch], &uiTagVals[uiWhichFetch], arStream.pEventFlag);

                    uiRemainFetch -= uiToFetch;
                    uiPos += uiToFetch;
                }

                spStream->DoWaitTags((unsigned int*)&uiTags[uiWhichWait], uiTagVals[uiWhichWait], arStream.pEventFlag);
                uiTagVals[uiWhichWait] = 0;
                uiTags[uiWhichWait] = 0;

                unsigned int uitoread = uiBufferSize;
                unsigned int remainIn = uiRemainIn;
                if (remainIn < uitoread)
                    uitoread = remainIn;
                uiRemainIn = remainIn - uitoread;
                arStream.pStreamDetail->SetAvailableIn(uitoread);
                arStream.pStreamDetail->SetInputBuffer(pBuffers[uiWhichWait]);
            }

            unsigned __int64 totalOut = arStream.pStreamDetail->GetTotalOut();
            arStream.pStreamDetail->SetAvailableOut(arStream.uiShadowBufferSize);
            arStream.pStreamDetail->SetOutputBuffer(arStream.pShadowBuffer);
            bool inflated = arStream.pStreamDetail->Inflate();
            succeeded = inflated;
            if (inflated)
                arStream.uiShadowAvail = (unsigned int)(arStream.pStreamDetail->GetTotalOut() - totalOut);

            if (!arStream.pStreamDetail->InputAvailable())
            {
                uiWhichWait ^= 1u;
                if (uiRemainIn == 0 && --uiChunkRemain != 0)
                {
                    uiRemainIn = arStream.pChunkA[++arStream.uiCurrentChunk].uiSize;
                    succeeded = arStream.pStreamDetail->Reset();
                    if (succeeded)
                        arStream.pStreamDetail->SetTotalOut(0);
                }
            }
        }

        unsigned int avail = arStream.uiShadowAvail;
        if (avail != 0)
        {
            unsigned __int64 toskip = uiremain < avail ? uiremain : avail;
            pCurrentOut += toskip;
            uiremain -= toskip;
            arStream.uiShadowAvail -= (unsigned int)toskip;
        }
    }

    return succeeded;
}
}   // namespace ns_BSTextureStreamer_ReadState_SkipBytes

// @f4 0x141cb0030  bsmain/BSTextureStreamer.cpp:2880
namespace ns_BSTextureStreamer_ReadState_StartNextFetch {
class BSEventFlag;

namespace BSResource
{
    class Stream
    {
    public:
        virtual ~Stream();
        virtual void DoOpen();
        virtual void DoClose();
        virtual void DoGetKey();
        virtual void DoGetInfo();
        virtual void DoClone();
        virtual void DoRead();
        virtual void DoReadAt();
        virtual void DoWrite();
        virtual void DoSeek();
        virtual void DoSetEndOfStream();
        virtual void DoPrefetchAt();
        virtual void DoStartTaggedPrioritizedRead(void* apBuffer, uint64_t auiSize, uint64_t auiPos, uint32_t auiPriority,
                                         volatile uint32_t* apuiTag, uint32_t* apuiTagVal, BSEventFlag* apEventFlag);

        uint32_t uiTotalSize;
        uint32_t uiFlags;
    };
}

namespace BSTextureStreamer
{
    struct StreamDetailI
    {
        void* pVtable;
        bool isSoftware;
    };

    struct ChunkDesc
    {
        uint64_t uiDataFileOffset;
        uint32_t uiSize;
        uint32_t uiUncompressedSize;
        uint32_t uiFirstMip;
        uint32_t uiPadding;
    };

    struct PreloadState;
    struct ReadState;

    struct Stream
    {
        StreamDetailI* pStreamDetail;
        const ChunkDesc* pChunkA;
        const uint32_t* puiUncompressedSizesA;
        PreloadState* pPreload;
        ReadState* pRead;
        BSEventFlag* pEventFlag;
        void* pShadowBuffer;
        uint32_t uiShadowBufferSize;
        uint32_t uiShadowAvail;
        uint32_t uiChunkCount;
        uint32_t uiCurrentChunk;
        uint32_t uiCurrentMip;
        uint32_t uiFirstAvailChunk;
        uint32_t uiLastAvailChunk;
    };

    struct ReadState
    {
        void* pBuffers[2];
        BSResource::Stream* spStream;
        char* pCurrentOut;
        uint64_t uiPos;
        volatile uint32_t uiTags[2];
        uint32_t uiTagVals[2];
        uint32_t uiBufferSize;
        uint32_t uiRemainFetch;
        uint32_t uiRemainIn;
        uint32_t uiUncompSize;
        uint32_t uiWhichFetch;
        uint32_t uiWhichWait;
        uint32_t uiToFetch;
        uint32_t uiChunkRemain;
        uint32_t uiChunkToFetch;
        uint32_t uiFetchingChunk;
        uint32_t uiPriority;

        void StartNextFetch(Stream& arStream);
    };
}

// src: PC_PDB_2019 0x141cb0030
void BSTextureStreamer::ReadState::StartNextFetch(BSTextureStreamer::Stream& arStream)
{
    if (uiRemainFetch == 0)
    {
        if (--uiChunkToFetch != 0)
        {
            ++uiFetchingChunk;
            uiRemainFetch = arStream.pChunkA[uiFetchingChunk].uiSize;
            uiPos = arStream.pChunkA[uiFetchingChunk].uiDataFileOffset;
        }
    }

    if (uiRemainFetch != 0)
    {
        uiToFetch = arStream.pStreamDetail->isSoftware
            ? ((uiRemainFetch < uiBufferSize) ? uiRemainFetch : uiBufferSize)
            : uiRemainFetch;
        uiWhichFetch ^= 1;
        uiTagVals[uiWhichFetch] = 0;
        uiTags[uiWhichFetch] = 0;

        if ((spStream->uiFlags & 1) == 0)
        {
            spStream->DoStartTaggedPrioritizedRead(
                pBuffers[uiWhichFetch],
                uiToFetch,
                uiPos,
                uiPriority,
                &uiTags[uiWhichFetch],
                &uiTagVals[uiWhichFetch],
                arStream.pEventFlag);
        }

        uiRemainFetch -= uiToFetch;
        uiPos += uiToFetch;
    }
}
}   // namespace ns_BSTextureStreamer_ReadState_StartNextFetch

// @f4 0x141cb0140  bsmain/BSTextureStreamer.cpp:601
namespace ns_BSTextureStreamer_DecompressIntoShadowBuffer {
struct Stream {
    void* pStreamDetail;
    uint8_t unk08[0x28];
    void* pShadowBuffer;
    uint32_t uiShadowBufferSize;
    uint32_t uiShadowAvail;
};

extern "C" bool BSTextureStreamer_DecompressIntoShadowBuffer(Stream* aStream)
{
    void* obj = aStream->pStreamDetail;
    uint64_t uilastTotal = reinterpret_cast<BSTextureStreamer::StreamDetailI*>(obj)->GetTotalOut();

    void* obj2 = aStream->pStreamDetail;
    reinterpret_cast<BSTextureStreamer::StreamDetailI*>(obj2)->SetAvailableOut(aStream->uiShadowBufferSize);

    void* obj3 = aStream->pStreamDetail;
    reinterpret_cast<BSTextureStreamer::StreamDetailI*>(obj3)->SetOutputBuffer(aStream->pShadowBuffer);

    void* obj4 = aStream->pStreamDetail;
    bool success = reinterpret_cast<BSTextureStreamer::StreamDetailI*>(obj4)->Inflate();

    if (success) {
        void* obj5 = aStream->pStreamDetail;
        uint32_t r2 = reinterpret_cast<BSTextureStreamer::StreamDetailI*>(obj5)->GetTotalOut();
        aStream->uiShadowAvail = r2 - static_cast<uint32_t>(uilastTotal);
    }
    return success;
}
}   // namespace ns_BSTextureStreamer_DecompressIntoShadowBuffer

// @f4 0x141cb01c0  bsmain/BSTextureStreamer.cpp:633
namespace ns_BSTextureStreamer_DecompressThroughShadowBuffer {
// src: PC_PDB_2019 0x141cb01c0

extern __declspec(thread) uint32_t etMemContextS;
struct Ctx { uint32_t old; };

namespace BSTextureStreamer {

// Stand-in for the stream detail interface: only the virtual slots used here are given signatures.
struct StreamDetailI {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void SetAvailableOut(uint32_t size) = 0;
    virtual bool InputAvailable() = 0;
    virtual void v6() = 0;
    virtual void v7() = 0;
    virtual void v8() = 0;
    virtual void v9() = 0;
    virtual char* GetTotalOut() = 0;
    virtual void SetOutputBuffer(void* buffer) = 0;
    virtual bool Inflate() = 0;
};

struct Stream {
    StreamDetailI* pStreamDetail;        // 0x00
    const void* pChunkA;                 // 0x08
    const uint32_t* puiUncompressedSizesA; // 0x10
    void* pPreload;                      // 0x18
    void* pRead;                         // 0x20
    void* pEventFlag;                    // 0x28
    void* pShadowBuffer;                 // 0x30
    uint32_t uiShadowBufferSize;         // 0x38
    uint32_t uiShadowAvail;              // 0x3c
    uint32_t uiChunkCount;               // 0x40
    uint32_t uiCurrentChunk;             // 0x44
    uint32_t uiCurrentMip;               // 0x48
    uint32_t uiFirstAvailChunk;          // 0x4c
    uint32_t uiLastAvailChunk;           // 0x50
};

bool DecompressThroughShadowBuffer(Stream& aStream, char*& arpRealOut)
{
    Ctx ctx;
    ctx.old = etMemContextS;
    etMemContextS = 42;

    char* previous = aStream.pStreamDetail->GetTotalOut();
    char* pout = arpRealOut;
    aStream.pStreamDetail->SetAvailableOut(aStream.uiShadowBufferSize);
    aStream.pStreamDetail->SetOutputBuffer(aStream.pShadowBuffer);
    bool success = aStream.pStreamDetail->Inflate();
    while (success) {
        char* current = aStream.pStreamDetail->GetTotalOut();
        size_t count = static_cast<size_t>(current - previous);
        previous = aStream.pStreamDetail->GetTotalOut();
        memcpy_s(pout, count, aStream.pShadowBuffer, count);
        pout += count;
        aStream.pStreamDetail->SetAvailableOut(aStream.uiShadowBufferSize);
        aStream.pStreamDetail->SetOutputBuffer(aStream.pShadowBuffer);
        if (!aStream.pStreamDetail->InputAvailable())
            break;
        success = aStream.pStreamDetail->Inflate();
        if (success != true)
            break;
    }
    arpRealOut = pout;
    etMemContextS = ctx.old;
    return success;
}

} // namespace BSTextureStreamer
}   // namespace ns_BSTextureStreamer_DecompressThroughShadowBuffer

// @f4 0x141cb0300  bsmain/BSTextureStreamer.cpp:1577
namespace ns_BSTextureStreamer_lambda_b4ccce7b_operator_call {
struct BPTree;
struct PagerCursor;
struct NativeDesc;
namespace BSResource {
struct ID;
}

extern "C" bool BSBTreeFile_BPTree_CursorGoto_BSTextureStreamer(BPTree* tree, PagerCursor* cursor, const BSResource::ID* id);
extern "C" void BSBTreeFile_BPTree_CursorRemoveAt_BSTextureStreamer(BPTree* tree, PagerCursor* cursor, NativeDesc* desc);

// State captured by the pager's remove-through-cursor callback.  // src: PDB 1.10.155
struct PagerRemoveContext
{
    void* __this;          // +0   owner whose B+ tree starts 0x999f8 bytes in
    NativeDesc* escratch;     // +8   descriptor mapped to the resource
    PagerCursor* wrtr;  // +10  position of the resource in the tree
};

// Removes the given resource id from the pager's B+ tree.  // src: PDB 1.10.155
__int64 BSTextureStreamer_lambda_b4ccce7b_operator_call(PagerRemoveContext* self, const BSResource::ID* arID)
{
    if (BSBTreeFile_BPTree_CursorGoto_BSTextureStreamer((BPTree*)((char*)self->__this + 0x999f8), self->wrtr, arID))
        BSBTreeFile_BPTree_CursorRemoveAt_BSTextureStreamer((BPTree*)((char*)self->__this + 0x999f8), self->wrtr, self->escratch);
    return BSContainer::Continue;
}
}   // namespace ns_BSTextureStreamer_lambda_b4ccce7b_operator_call

// @f4 0x141cb0590  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSTextureStreamer_lambda_7107e743_operator_call {
struct Resource;
struct ResourcePriorityQueue;

struct ResourceManager
{
    std::aligned_storage<0x200, 8>::type managerState;

    ResourcePriorityQueue& GetPriorityQueue()
    {
        return *reinterpret_cast<ResourcePriorityQueue*>(&managerState + 1);
    }
};

extern ResourceManager* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(ResourcePriorityQueue* queue, Resource* resource, uint32_t priority);

struct SetResourcePriority
{
    uint32_t priority;
    bool BSTextureStreamer_lambda_7107e743_operator_call(Resource* const& entry) const;
};

bool SetResourcePriority::BSTextureStreamer_lambda_7107e743_operator_call(Resource* const& aHandle) const
{
    Resource* resource = aHandle;
    if (resource)
        BSResource_Streamer_RescheduleEntry_NiTexture(&BSTSingletonSDMBase_pinstanceS_BSTextureDB->GetPriorityQueue(), resource, priority);
    return false;
}
}   // namespace ns_BSTextureStreamer_lambda_7107e743_operator_call

// @f4 0x141cb0620  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSTextureStreamer_lambda_ef818c5b_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BSTextureStreamer_lambda_ef818c5b_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_BSTextureStreamer_lambda_ef818c5b_operator_call

// @f4 0x141cb0640  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSTextureStreamer_lambda_ef818c5b_helper_func_cdecl {
// The engine-wide object the registration is sent to.
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool BSTextureStreamer_lambda_ef818c5b_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_BSTextureStreamer_lambda_ef818c5b_helper_func_cdecl

// @f4 0x141cb0670  bscore/BSTObjectArena.h:169
namespace ns_BSTObjectArena_Allocate_BSTextureStreamer {
void* BSTObjectArena_Reserve_BSTextureStreamer(void* object, const unsigned char* key);
void BSTextureStreamer_TextureRequest_ctor(void* entry, unsigned char key);

// src: reasoned; looks the key up and, when found, passes the key byte on to BSTextureStreamer_TextureRequest_ctor. Name unknown.
void BSTObjectArena_Allocate_BSTextureStreamer(void* object, const unsigned char* arU0)
{
    void* entry = BSTObjectArena_Reserve_BSTextureStreamer(object, arU0);
    if (entry) {
        BSTextureStreamer_TextureRequest_ctor(entry, *arU0);
    }
}
}   // namespace ns_BSTObjectArena_Allocate_BSTextureStreamer

// @f4 0x141cb06d0  bssystem/BSTBTreeFile.h:2070
namespace ns_BSBTreeFile_PGFSEDL_ClearEach_BSTextureStreamer {

namespace BSGraphics { struct TextureHeader; }
namespace BSResource { struct ID { unsigned int iFile; unsigned int iExt; unsigned int iDir; }; }

namespace BSTextureStreamer {
class Pager;
template <class H> struct NativeDesc
{
    char data[0x78];
    BSFixedString kName; // 0x78
};
}

namespace BSBTreeFile {

template <class T, class K, unsigned int N> struct PGFSEDL
{
    struct LeafNode
    {
        T EntryA[30];
        char pad[0xffc - sizeof(T) * 30];
        unsigned int uiCount; // 0xffc, high bit = leaf flag
    };
    template <class F> static void ClearEach(LeafNode* apNode, F& arFunctor);
};

template <class P, class S, unsigned int M> struct BPTree
{
    struct NOOPFunctor {};
};

template <class T, class K, unsigned int N>
template <class F>
void PGFSEDL<T, K, N>::ClearEach(LeafNode* apNode, F& arFunctor)
{
    unsigned int n = apNode->uiCount & 0x7fffffff;
    for (unsigned int i = 0; i < n; ++i)
        apNode->EntryA[i].~T();
    apNode->uiCount = 0x80000000;
}

typedef PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096> TexturePGFSEDL;
template void TexturePGFSEDL::ClearEach<BPTree<BSTextureStreamer::Pager, TexturePGFSEDL, 16>::NOOPFunctor>(TexturePGFSEDL::LeafNode*, BPTree<BSTextureStreamer::Pager, TexturePGFSEDL, 16>::NOOPFunctor&);

}
}   // namespace ns_BSBTreeFile_PGFSEDL_ClearEach_BSTextureStreamer

// @f4 0x141cb0790  bssystem/BSTBTreeFile.h:1129
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BSBTreeFile_BPTree_CursorClearEach_BSTextureStreamer {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

namespace BSGraphics {
struct TextureHeader;
}

namespace BSResource {
struct ID;
}

namespace BSTextureStreamer {
template <class Header>
struct NativeDesc;
}

namespace BSBTreeFile {

class MemoryPager {
public:
    void DeallocatePage(void* page);
};

template <class Value, class Key, int PageSize>
struct PGFSEDL;

template <int PageSize>
struct PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, PageSize> {
    struct Record {
        unsigned char descriptor[0x78];
        BSFixedString name;
    };

    enum : unsigned {
        PayloadSize = PageSize - 2 * sizeof(unsigned),
        KeySize = 12,  // The branch stores one resource ID per separator.
        BranchCapacity = (PayloadSize - sizeof(uint64_t)) / (KeySize + sizeof(uint64_t))
    };
};

template <class FilePolicy, class Layout, int MaxDepth>
class BPTree : public Layout {
    typedef typename Layout::Record Record;

    struct Page {
        enum : unsigned {
            LeafFlag = 0x80000000u,
            CountMask = LeafFlag - 1
        };

        union {
            unsigned char records[Layout::PayloadSize];
            struct {
                unsigned char keys[Layout::BranchCapacity][Layout::KeySize];
                uint64_t children[Layout::BranchCapacity + 1];
            } branch;
        } data;
        unsigned pageState;
        unsigned countFlags;

        // Only occupied leaf slots contain live records.
        Record& RecordAt(unsigned index)
        {
            return *reinterpret_cast<Record*>(&data.records[index * sizeof(Record)]);
        }

        Page* AsBranch()
        {
            return (countFlags & LeafFlag) ? nullptr : this;
        }
    };

    typedef Page* PagePtr;
    FilePolicy* pFPol;
    PagePtr pRoot;
    uint64_t uiRootPageIndex;
    unsigned uiActive;
    unsigned uiDepth;

public:
    struct Cursor {
        struct PageEntry {
            PagePtr page;
            uint64_t pageIndex;

            void Assign(const uint64_t& child)
            {
                // This in-memory tree uses page addresses as child indices.
                page = reinterpret_cast<PagePtr>(child);
                pageIndex = child;
            }

            void Release(FilePolicy& pager)
            {
                pager.DeallocatePage(page);
                pageIndex = 0;
                page = nullptr;
            }
        };

        PageEntry PageA[MaxDepth];
        unsigned uiPosA[MaxDepth];
        unsigned uiDepth;
    };

    struct NOOPFunctor {};

    template <class Functor>
    void CursorClearEach(Cursor& arCursor, Functor& arFunctor);
};

}

namespace BSTextureStreamer {

class Pager : public BSBTreeFile::MemoryPager {};

}

typedef BSBTreeFile::PGFSEDL<
    BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>
    NativeTextureTreeLayout;
typedef BSBTreeFile::BPTree<BSTextureStreamer::Pager, NativeTextureTreeLayout, 16>
    NativeTextureTree;

// src: PC_PDB_2019 0x141cb0790
template <>
template <>
void NativeTextureTree::CursorClearEach<NativeTextureTree::NOOPFunctor>(
    Cursor& arCursor, NOOPFunctor& arFunctor)
{
    static_assert(sizeof(NativeTextureTree) == 32, "Texture streamer tree size");
    static_assert(sizeof(Record) == 128, "Texture record size");
    static_assert(sizeof(Page) == 4096, "Texture streamer page size");
    static_assert(sizeof(Cursor) == 328, "Texture streamer cursor size");

    if (uiDepth > 1) {
        unsigned level = 0;
        if (arCursor.PageA[0].page != pRoot) {
            arCursor.PageA[0].page = pRoot;
            arCursor.PageA[0].pageIndex = uiRootPageIndex;
        }

        // Follow the leftmost path, reusing pages already held by the cursor.
        do {
            Cursor::PageEntry& entry = arCursor.PageA[level];
            Page* branch = entry.page->AsBranch();
            if (!branch) {
                arCursor.uiPosA[level] = 0;
                ++level;
                continue;
            }

            arCursor.uiPosA[level] = 0;
            ++level;
            if (arCursor.PageA[level].pageIndex != branch->data.branch.children[0]) {
                arCursor.PageA[level].Assign(branch->data.branch.children[0]);
            }
        } while (level < uiDepth);
        --level;

        bool finished = false;
        while (!finished) {
            Cursor::PageEntry& leaf = arCursor.PageA[level];
            Page* pLeaf = leaf.page;
            const unsigned count = pLeaf->countFlags & Page::CountMask;
            for (unsigned i = 0; i < count; ++i) {
                pLeaf->RecordAt(i).~Record();
            }
            pLeaf->countFlags = Page::LeafFlag;
            leaf.Release(*pFPol);

            // Release exhausted ancestors until a sibling is available or we reach the root.
            bool descended = false;
            --level;
            do {
                unsigned uipos = arCursor.uiPosA[level] + 1;
                Page* page = arCursor.PageA[level].page;
                if (uipos <= page->countFlags) {
                    Page* branch = page->AsBranch();
                    do {
                        arCursor.uiPosA[level] = uipos;
                        ++level;
                        arCursor.PageA[level].Assign(branch->data.branch.children[uipos]);
                        branch = arCursor.PageA[level].page->AsBranch();
                        uipos = 0;
                    } while (branch);
                    descended = true;
                } else {
                    if (level == 0) {
                        finished = true;
                        break;
                    }
                    Cursor::PageEntry& parent = arCursor.PageA[level];
                    page->countFlags = 0;
                    parent.Release(*pFPol);
                    --level;
                }
            } while (!descended);
        }

        unsigned i = 1;
        do {
            arCursor.PageA[i].pageIndex = 0;
            arCursor.uiPosA[i] = 0;
        } while (++i < uiDepth);
    } else {
        Page* pLeaf = pRoot;
        const unsigned count = pLeaf->countFlags & Page::CountMask;
        for (unsigned i = 0; i < count; ++i) {
            pLeaf->RecordAt(i).~Record();
        }
        pLeaf->countFlags = Page::LeafFlag;
    }

    // Keep the root page as the only leaf of the empty tree.
    pRoot->countFlags = Page::LeafFlag;
    arCursor.uiDepth = 1;
    uiDepth = 1;
    uiActive = 0;
}
}   // namespace ns_BSBTreeFile_BPTree_CursorClearEach_BSTextureStreamer
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x141cb09d0  bsresource/BSResourceEntryDB.h:1641
namespace ns_BSResource_EntryDB_BSTextureDB_DBTraits_DemandUserCreate_lambda_629cb2bb {
// src: PC_PDB_2019 0x141cb09d0 (BSResource::EntryDB<BSTextureDB::DBTraits>::DemandUserCreate)

struct NiTextureStub : NiRefObject {
    void ReleaseVia(NiTextureStub*& slot) {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            slot->DeleteThis();
    }
};

template <class T>
struct NiPointerNoDtor {
    NiPointerNoDtor& operator=(const NiPointerNoDtor& rkPointer) {
        T* pOld = m_pObject;
        if (pOld != rkPointer.m_pObject) {
            if (rkPointer.m_pObject)
                rkPointer.m_pObject->IncRefCount();
            m_pObject = rkPointer.m_pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

struct BSResource_Entry {
    uint8_t m_unk00[0x20];
    NiPointerNoDtor<NiTextureStub> Data;  // +0x20
};

struct BSResource_RHandleType {
    BSResource_Entry* pEntry;
};

struct CreateLambdaStub {
    uint8_t m_unk[1];
};

extern int BSResource_EntryDBBaseUtil_DemandUserCreateAction(BSResource_Entry* entry);
extern void BSResource_EntryDBBaseUtil_PostDemandEntryAction(BSResource_Entry* entry);
extern void BSTextureStreamer_lambda_629cb2bb_operator_call(const CreateLambdaStub* create, NiPointerNoDtor<NiTextureStub>* out);

bool BSResource_EntryDB_BSTextureDB_DBTraits_DemandUserCreate_lambda_629cb2bb(void* self, BSResource_RHandleType* arHandle, const CreateLambdaStub* arCreate)
{
    bool result = false;
    if (arHandle->pEntry && BSResource_EntryDBBaseUtil_DemandUserCreateAction(arHandle->pEntry) == BSResource::EntryDBBaseUtil_RequestAction::RA_LOAD) {
        NiPointerNoDtor<NiTextureStub> data = { nullptr };
        BSTextureStreamer_lambda_629cb2bb_operator_call(arCreate, &data);

        NiPointerNoDtor<NiTextureStub>* __restrict dst = &arHandle->pEntry->Data;
        *dst = data;

        NiTextureStub* toRelease = data.m_pObject;
        BSResource_EntryDBBaseUtil_PostDemandEntryAction(arHandle->pEntry);

        result = true;
        if (toRelease)
            toRelease->ReleaseVia(data.m_pObject);
    }
    return result;
}
}   // namespace ns_BSResource_EntryDB_BSTextureDB_DBTraits_DemandUserCreate_lambda_629cb2bb

// @f4 0x141cb0c70  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_BSResource {
void BSTScatterTableBase_ForEachImpl_BSResource(void* self, void** value);

void BSTSetBase_ForEach_BSResource(void* self, void* arFunctor)
{
    void* saved = arFunctor;
    BSTScatterTableBase_ForEachImpl_BSResource((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_BSResource

// @f4 0x141cb0c90  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_BSResource {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}


namespace BSResource {
// The id of a resource file.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (12 bytes)
struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};
}

namespace BSGraphics {
// The header of a texture.  src: modding community (Buffout 4 PDB, name)
struct TextureHeader;
}

namespace BSTextureStreamer {
// The description of a texture in the streamer's file.  src: modding community (Buffout 4 PDB, name)
template <class T>
struct NativeDesc;

// The tree of textures in the streamer's file.  src: modding community (Buffout 4 PDB, name:
// BSBTreeFile::BPTree<BSTextureStreamer::Pager,...,16>)
class TextureTree {
public:
    // A place in the tree.  src: modding community (Buffout 4 PDB, name)
    struct Cursor;

    // BSBTreeFile::BPTree<...>::CursorGoto  // src: modding community (Buffout 4 PDB)
    bool BSBTreeFile_BPTree_CursorGoto_BSTextureStreamer(Cursor& cursor, const BSResource::ID& id);
    // BSBTreeFile::BPTree<...>::CursorRemoveAt  // src: modding community (Buffout 4 PDB)
    void BSBTreeFile_BPTree_CursorRemoveAt_BSTextureStreamer(Cursor& cursor, NativeDesc<BSGraphics::TextureHeader>& desc);
};

// The texture streamer.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (its tree at +0x999f8)
class Manager {
public:
    uint8_t pad00000[0x999f8];
    TextureTree tree;
};
}

// A hash table: a set of resource ids.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class BSTScatterTableBase {
public:
    struct Entry {
        BSResource::ID Item;
        Entry* pNext;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<BSResource::ID,BSTScatterTableDefaultHashPolicy,BSTSca  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_BSResource(F& functor);

    uint32_t pad00;
    uint32_t uiSize;
    uint8_t pad08[0x18];
    Entry* pTable;
};

// _lambda_b4ccce7bfc1f0eaf25b9bd0b5299d209_: removes each texture id from the tree (its type has no name in C++).
struct RemoveTextures {
    void operator()(const BSResource::ID& id) const
    {
        if (manager->tree.BSBTreeFile_BPTree_CursorGoto_BSTextureStreamer(cursor, id)) {
            manager->tree.BSBTreeFile_BPTree_CursorRemoveAt_BSTextureStreamer(cursor, desc);
        }
    }

    BSTextureStreamer::Manager* manager;
    BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>& desc;
    BSTextureStreamer::TextureTree::Cursor& cursor;
};

// BSTSetBase<...>::SetForEachConstShimFunctor: calls a set functor that returns nothing.  src: modding community (Buffout 4 PDB, name)
template <class F>
struct SetForEachConstShimFunctor {
    BSContainer::ForEachResult operator()(BSResource::ID const& key)
    {
        functor(key);
        return BSContainer::kContinue;
    }

    F& functor;
};

// Calls the functor on each used entry until it says to stop.
template <>
void BSTScatterTableBase::BSTScatterTableBase_ForEachImpl_BSResource<SetForEachConstShimFunctor<RemoveTextures>>(SetForEachConstShimFunctor<RemoveTextures>& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (pTable) {
        last = pTable + uiSize;
        entry = pTable;
        bool found = false;
        while (!found && entry < last) {
            if (entry->pNext) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = pTable ? pTable + uiSize : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->Item);
        do {
            ++entry;
        } while (entry < last && !entry->pNext);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BSResource

// @f4 0x141cb0d60  bscore/bstintrusiverbtree.h:45
// src: PDB 1.10.155 name BSTIntrusiveRBTree::Iterate; description (ours): finds the neighboring node in tree order, ignoring the tagged parent color.
const uintptr_t* BSTIntrusiveRBTree_TextureRequest_unsigned_int64_Iterate_LeftRight(const uintptr_t* node) {
    const uintptr_t* result = nullptr;
    if (node) {
        const uintptr_t* branch = reinterpret_cast<const uintptr_t*>(node[20]);
        if (branch) {
            const uintptr_t* child = reinterpret_cast<const uintptr_t*>(branch[19]);
            if (child) {
                do {
                    node = child;
                    child = reinterpret_cast<const uintptr_t*>(child[19]);
                } while (child);
                return node;
            }
            return branch;
        }
        const uintptr_t* parent = reinterpret_cast<const uintptr_t*>(node[18] & ~uintptr_t(1));
        while (parent && !result) {
            if (parent[19] == reinterpret_cast<uintptr_t>(node)) {
                result = parent;
            } else {
                node = parent;
                parent = reinterpret_cast<const uintptr_t*>(parent[18] & ~uintptr_t(1));
            }
        }
    }
    return result;
}

// @f4 0x141cb0dd0  bscore/bstintrusiverbtree.h:547
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSTextureStreamer_LocalHeap_FreeBlock_uint64_FreeBlockAccess_LeftRight {
struct BSTextureStreamer_LocalHeap_FreeBlock {
    BSTextureStreamer_LocalHeap_FreeBlock** uiSizeFlags;
    uint64_t pPrev;
    BSTextureStreamer_LocalHeap_FreeBlock* pLeft;
    BSTextureStreamer_LocalHeap_FreeBlock* pRight;
    uint64_t ppRoot;
    uint64_t pLeftSibling;
    uint64_t pRightSibling;
    uintptr_t uiParentAndBlack;

    BSTextureStreamer_LocalHeap_FreeBlock* GetParent() const {
        return reinterpret_cast<BSTextureStreamer_LocalHeap_FreeBlock*>(uiParentAndBlack & ~static_cast<uintptr_t>(1));
    }
    void SetParent(BSTextureStreamer_LocalHeap_FreeBlock* p) {
        uiParentAndBlack &= static_cast<uintptr_t>(1);
        uiParentAndBlack |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (uiParentAndBlack & 1) != 0;
    }
    bool IsRed() const {
        return (~uiParentAndBlack & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            uiParentAndBlack |= 1;
        } else {
            uiParentAndBlack &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = uiParentAndBlack;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        uiParentAndBlack = v;
    }
};

extern void BSTIntrusiveRBTree_Rotate_BSTextureStreamer_LocalHeap_FreeBlock_uint64_FreeBlockAccess_RightLeft(BSTextureStreamer_LocalHeap_FreeBlock*& root, BSTextureStreamer_LocalHeap_FreeBlock* node);
extern void BSTIntrusiveRBTree_Rotate_BSTextureStreamer_LocalHeap_FreeBlock_uint64_FreeBlockAccess_LeftRight(BSTextureStreamer_LocalHeap_FreeBlock*& root, BSTextureStreamer_LocalHeap_FreeBlock* node);

static inline void RotateInline(BSTextureStreamer_LocalHeap_FreeBlock*& root, BSTextureStreamer_LocalHeap_FreeBlock* node) {
    BSTextureStreamer_LocalHeap_FreeBlock* y = node->pRight;
    BSTextureStreamer_LocalHeap_FreeBlock* p = node->GetParent();
    BSTextureStreamer_LocalHeap_FreeBlock* yl = y->pLeft;
    y->pLeft = node;
    node->SetParent(y);
    node->pRight = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->pLeft == node) {
        p->pLeft = y;
    } else {
        p->pRight = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree delete fixup, left case)
bool FixupTaggedRBDeleteLeft(BSTextureStreamer_LocalHeap_FreeBlock*& arpTreeRoot, BSTextureStreamer_LocalHeap_FreeBlock*& arpChild, BSTextureStreamer_LocalHeap_FreeBlock*& arpParent) {
    BSTextureStreamer_LocalHeap_FreeBlock* ptemp = arpParent->pRight;
    if (ptemp->IsRed()) {
        ptemp->uiParentAndBlack |= 1;
        arpParent->uiParentAndBlack &= ~static_cast<uintptr_t>(1);
        RotateInline(arpTreeRoot, arpParent);
        ptemp = arpParent->pRight;
    }
    BSTextureStreamer_LocalHeap_FreeBlock* ptempChild0 = ptemp->pLeft;
    BSTextureStreamer_LocalHeap_FreeBlock* wr = ptemp->pRight;
    bool done = false;
    if ((ptempChild0 == 0 || ptempChild0->IsBlack()) && (wr == 0 || wr->IsBlack())) {
        ptemp->uiParentAndBlack &= ~static_cast<uintptr_t>(1);
        arpChild = arpParent;
        arpParent = arpParent->GetParent();
    } else {
        if (wr == 0 || wr->IsBlack()) {
            ptempChild0->uiParentAndBlack |= 1;
            ptemp->uiParentAndBlack &= ~static_cast<uintptr_t>(1);
            BSTIntrusiveRBTree_Rotate_BSTextureStreamer_LocalHeap_FreeBlock_uint64_FreeBlockAccess_RightLeft(arpTreeRoot, ptemp);
            ptemp = arpParent->pRight;
        }
        ptemp->SetBlackMasked(arpParent->IsBlack());
        arpParent->uiParentAndBlack |= 1;
        if (ptemp->pRight != 0) {
            ptemp->pRight->uiParentAndBlack |= 1;
        }
        BSTIntrusiveRBTree_Rotate_BSTextureStreamer_LocalHeap_FreeBlock_uint64_FreeBlockAccess_LeftRight(arpTreeRoot, arpParent);
        done = true;
    }
    return done;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSTextureStreamer_LocalHeap_FreeBlock_uint64_FreeBlockAccess_LeftRight

// @f4 0x141cb0f10  bscore/bstintrusiverbtree.h:547
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSTextureStreamer_TextureRequest_uint64_TextureRequestAccess_LeftRight {
class TextureRequest;

extern "C" {
void __fastcall BSTIntrusiveRBTree_Rotate_BSTextureStreamer_TextureRequest_uint64_TextureRequestAccess_LeftRight(TextureRequest** ppRoot, TextureRequest* pNode);
void __fastcall BSTIntrusiveRBTree_Rotate_BSTextureStreamer_TextureRequest_uint64_TextureRequestAccess_RightLeft(TextureRequest** ppRoot, TextureRequest* pNode);
}

class TextureRequest {
public:
    uint8_t pad00[0x90];
    uint64_t uiParentAndBlack;
    TextureRequest* pLeft;
    TextureRequest* pRight;

    __forceinline bool IsBlack() const { return (uiParentAndBlack & 1ULL) != 0; }
    __forceinline bool IsRed() const { return !(uiParentAndBlack & 1ULL); }
    __forceinline void SetBlack() { uiParentAndBlack |= 1ULL; }
    __forceinline void SetRed() { uiParentAndBlack &= ~1ULL; }
    __forceinline void SetBlack(bool abBlack) {
        uiParentAndBlack = abBlack ? (uiParentAndBlack | 1ULL) : (uiParentAndBlack & ~1ULL);
    }
    __forceinline TextureRequest* GetParent() const {
        return reinterpret_cast<TextureRequest*>(uiParentAndBlack & ~1ULL);
    }
    __forceinline void SetParent(TextureRequest* apParent) {
        uiParentAndBlack &= 1ULL;
        uiParentAndBlack |= reinterpret_cast<uint64_t>(apParent);
    }
};

struct DirLR {
    static __forceinline TextureRequest*& Left(TextureRequest* n) { return n->pLeft; }
    static __forceinline TextureRequest*& Right(TextureRequest* n) { return n->pRight; }
};

struct DirRL {
    static __forceinline TextureRequest*& Left(TextureRequest* n) { return n->pRight; }
    static __forceinline TextureRequest*& Right(TextureRequest* n) { return n->pLeft; }
};

template <typename Dir>
static __forceinline void RotateInline(TextureRequest*& arpTreeRoot, TextureRequest* apNode) {
    TextureRequest* pPivot = Dir::Right(apNode);
    TextureRequest* pParent = apNode->GetParent();
    TextureRequest* pSub = Dir::Left(pPivot);
    Dir::Left(pPivot) = apNode;
    apNode->SetParent(pPivot);
    Dir::Right(apNode) = pSub;
    if (pSub) {
        pSub->SetParent(apNode);
    }
    if (!pParent) {
        arpTreeRoot = pPivot;
    } else if (Dir::Left(pParent) == apNode) {
        Dir::Left(pParent) = pPivot;
    } else {
        Dir::Right(pParent) = pPivot;
    }
    pPivot->SetParent(pParent);
}

// src: PC_PDB_2019 0x141cb0f10
bool BSTIntrusiveRBTree_RebalanceAfterRemove_BSTextureStreamer_TextureRequest_uint64_TextureRequestAccess_LeftRight(TextureRequest*& arpTreeRoot, TextureRequest*& arpChild, TextureRequest*& arpParent) {
    TextureRequest* ptemp = DirLR::Right(arpParent);
    if (ptemp->IsRed()) {
        ptemp->SetBlack();
        arpParent->SetRed();
        BSTIntrusiveRBTree_Rotate_BSTextureStreamer_TextureRequest_uint64_TextureRequestAccess_LeftRight(&arpTreeRoot, arpParent);
        ptemp = DirLR::Right(arpParent);
    }
    TextureRequest* ptempChild0 = DirLR::Left(ptemp);
    TextureRequest* pFar = DirLR::Right(ptemp);
    bool bDone = false;
    if ((!ptempChild0 || ptempChild0->IsBlack()) && (!pFar || pFar->IsBlack())) {
        ptemp->SetRed();
        arpChild = arpParent;
        arpParent = arpParent->GetParent();
    } else {
        if (!pFar || pFar->IsBlack()) {
            ptempChild0->SetBlack();
            ptemp->SetBlack(false);
            BSTIntrusiveRBTree_Rotate_BSTextureStreamer_TextureRequest_uint64_TextureRequestAccess_RightLeft(&arpTreeRoot, ptemp);
            ptemp = DirLR::Right(arpParent);
        }
        ptemp->SetBlack(arpParent->IsBlack());
        arpParent->SetBlack();
        if (DirLR::Right(ptemp)) {
            DirLR::Right(ptemp)->SetBlack();
        }
        BSTIntrusiveRBTree_Rotate_BSTextureStreamer_TextureRequest_uint64_TextureRequestAccess_LeftRight(&arpTreeRoot, arpParent);
        bDone = true;
    }
    return bDone;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSTextureStreamer_TextureRequest_uint64_TextureRequestAccess_LeftRight

// @f4 0x141cb1060  bscore/bstintrusiverbtree.h:547
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSTextureStreamer_LocalHeap_FreeBlock_uint64_FreeBlockAccess_RightLeft {
struct BSTextureStreamer_LocalHeap_FreeBlock {
    BSTextureStreamer_LocalHeap_FreeBlock** uiSizeFlags;
    uint64_t pPrev;
    BSTextureStreamer_LocalHeap_FreeBlock* pLeft;
    BSTextureStreamer_LocalHeap_FreeBlock* pRight;
    uint64_t ppRoot;
    uint64_t pLeftSibling;
    uint64_t pRightSibling;
    uintptr_t uiParentAndBlack;

    BSTextureStreamer_LocalHeap_FreeBlock* GetParent() const {
        return reinterpret_cast<BSTextureStreamer_LocalHeap_FreeBlock*>(uiParentAndBlack & ~static_cast<uintptr_t>(1));
    }
    void SetParent(BSTextureStreamer_LocalHeap_FreeBlock* p) {
        uiParentAndBlack &= static_cast<uintptr_t>(1);
        uiParentAndBlack |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (uiParentAndBlack & 1) != 0;
    }
    bool IsRed() const {
        return (~uiParentAndBlack & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            uiParentAndBlack |= 1;
        } else {
            uiParentAndBlack &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = uiParentAndBlack;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        uiParentAndBlack = v;
    }
};

extern void BSTIntrusiveRBTree_Rotate_BSTextureStreamer_LocalHeap_FreeBlock_uint64_FreeBlockAccess_LeftRight(BSTextureStreamer_LocalHeap_FreeBlock*& root, BSTextureStreamer_LocalHeap_FreeBlock* node);
extern void BSTIntrusiveRBTree_Rotate_BSTextureStreamer_LocalHeap_FreeBlock_uint64_FreeBlockAccess_RightLeft(BSTextureStreamer_LocalHeap_FreeBlock*& root, BSTextureStreamer_LocalHeap_FreeBlock* node);

static inline void RotateInline(BSTextureStreamer_LocalHeap_FreeBlock*& root, BSTextureStreamer_LocalHeap_FreeBlock* node) {
    BSTextureStreamer_LocalHeap_FreeBlock* y = node->pLeft;
    BSTextureStreamer_LocalHeap_FreeBlock* p = node->GetParent();
    BSTextureStreamer_LocalHeap_FreeBlock* yl = y->pRight;
    y->pRight = node;
    node->SetParent(y);
    node->pLeft = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->pRight == node) {
        p->pRight = y;
    } else {
        p->pLeft = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree delete fixup, right case)
bool FixupTaggedRBDeleteRight(BSTextureStreamer_LocalHeap_FreeBlock*& arpTreeRoot, BSTextureStreamer_LocalHeap_FreeBlock*& arpChild, BSTextureStreamer_LocalHeap_FreeBlock*& arpParent) {
    BSTextureStreamer_LocalHeap_FreeBlock* ptemp = arpParent->pLeft;
    if (ptemp->IsRed()) {
        ptemp->uiParentAndBlack |= 1;
        arpParent->uiParentAndBlack &= ~static_cast<uintptr_t>(1);
        RotateInline(arpTreeRoot, arpParent);
        ptemp = arpParent->pLeft;
    }
    BSTextureStreamer_LocalHeap_FreeBlock* ptempChild0 = ptemp->pRight;
    BSTextureStreamer_LocalHeap_FreeBlock* wr = ptemp->pLeft;
    bool done = false;
    if ((ptempChild0 == 0 || ptempChild0->IsBlack()) && (wr == 0 || wr->IsBlack())) {
        ptemp->uiParentAndBlack &= ~static_cast<uintptr_t>(1);
        arpChild = arpParent;
        arpParent = arpParent->GetParent();
    } else {
        if (wr == 0 || wr->IsBlack()) {
            ptempChild0->uiParentAndBlack |= 1;
            ptemp->uiParentAndBlack &= ~static_cast<uintptr_t>(1);
            BSTIntrusiveRBTree_Rotate_BSTextureStreamer_LocalHeap_FreeBlock_uint64_FreeBlockAccess_LeftRight(arpTreeRoot, ptemp);
            ptemp = arpParent->pLeft;
        }
        ptemp->SetBlackMasked(arpParent->IsBlack());
        arpParent->uiParentAndBlack |= 1;
        if (ptemp->pLeft != 0) {
            ptemp->pLeft->uiParentAndBlack |= 1;
        }
        BSTIntrusiveRBTree_Rotate_BSTextureStreamer_LocalHeap_FreeBlock_uint64_FreeBlockAccess_RightLeft(arpTreeRoot, arpParent);
        done = true;
    }
    return done;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSTextureStreamer_LocalHeap_FreeBlock_uint64_FreeBlockAccess_RightLeft

// @f4 0x141cb11a0  bscore/bstintrusiverbtree.h:547
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSTextureStreamer_TextureRequest_uint64_TextureRequestAccess_RightLeft {
class TextureRequest;

extern "C" {
void __fastcall BSTIntrusiveRBTree_Rotate_BSTextureStreamer_TextureRequest_uint64_TextureRequestAccess_RightLeft(TextureRequest** ppRoot, TextureRequest* pNode);
void __fastcall BSTIntrusiveRBTree_Rotate_BSTextureStreamer_TextureRequest_uint64_TextureRequestAccess_LeftRight(TextureRequest** ppRoot, TextureRequest* pNode);
}

class TextureRequest {
public:
    uint8_t pad00[0x90];
    uint64_t uiParentAndBlack;
    TextureRequest* pLeft;
    TextureRequest* pRight;

    __forceinline bool IsBlack() const { return (uiParentAndBlack & 1ULL) != 0; }
    __forceinline bool IsRed() const { return !(uiParentAndBlack & 1ULL); }
    __forceinline void SetBlack() { uiParentAndBlack |= 1ULL; }
    __forceinline void SetRed() { uiParentAndBlack &= ~1ULL; }
    __forceinline void SetBlack(bool abBlack) {
        uiParentAndBlack = abBlack ? (uiParentAndBlack | 1ULL) : (uiParentAndBlack & ~1ULL);
    }
    __forceinline TextureRequest* GetParent() const {
        return reinterpret_cast<TextureRequest*>(uiParentAndBlack & ~1ULL);
    }
    __forceinline void SetParent(TextureRequest* apParent) {
        uiParentAndBlack &= 1ULL;
        uiParentAndBlack |= reinterpret_cast<uint64_t>(apParent);
    }
};

struct DirLR {
    static __forceinline TextureRequest*& Left(TextureRequest* n) { return n->pLeft; }
    static __forceinline TextureRequest*& Right(TextureRequest* n) { return n->pRight; }
};

struct DirRL {
    static __forceinline TextureRequest*& Left(TextureRequest* n) { return n->pRight; }
    static __forceinline TextureRequest*& Right(TextureRequest* n) { return n->pLeft; }
};

template <typename Dir>
static __forceinline void RotateInline(TextureRequest*& arpTreeRoot, TextureRequest* apNode) {
    TextureRequest* pPivot = Dir::Right(apNode);
    TextureRequest* pParent = apNode->GetParent();
    TextureRequest* pSub = Dir::Left(pPivot);
    Dir::Left(pPivot) = apNode;
    apNode->SetParent(pPivot);
    Dir::Right(apNode) = pSub;
    if (pSub) {
        pSub->SetParent(apNode);
    }
    if (!pParent) {
        arpTreeRoot = pPivot;
    } else if (Dir::Left(pParent) == apNode) {
        Dir::Left(pParent) = pPivot;
    } else {
        Dir::Right(pParent) = pPivot;
    }
    pPivot->SetParent(pParent);
}

// src: PC_PDB_2019 0x141cb11a0
bool RebalanceAfterRemove(TextureRequest*& arpTreeRoot, TextureRequest*& arpChild, TextureRequest*& arpParent) {
    TextureRequest* ptemp = DirRL::Right(arpParent);
    if (ptemp->IsRed()) {
        ptemp->SetBlack();
        arpParent->SetRed();
        BSTIntrusiveRBTree_Rotate_BSTextureStreamer_TextureRequest_uint64_TextureRequestAccess_RightLeft(&arpTreeRoot, arpParent);
        ptemp = DirRL::Right(arpParent);
    }
    TextureRequest* ptempChild0 = DirRL::Left(ptemp);
    TextureRequest* pFar = DirRL::Right(ptemp);
    bool bDone = false;
    if ((!ptempChild0 || ptempChild0->IsBlack()) && (!pFar || pFar->IsBlack())) {
        ptemp->SetRed();
        arpChild = arpParent;
        arpParent = arpParent->GetParent();
    } else {
        if (!pFar || pFar->IsBlack()) {
            ptempChild0->SetBlack();
            ptemp->SetBlack(false);
            BSTIntrusiveRBTree_Rotate_BSTextureStreamer_TextureRequest_uint64_TextureRequestAccess_LeftRight(&arpTreeRoot, ptemp);
            ptemp = DirRL::Right(arpParent);
        }
        ptemp->SetBlack(arpParent->IsBlack());
        arpParent->SetBlack();
        if (DirRL::Right(ptemp)) {
            DirRL::Right(ptemp)->SetBlack();
        }
        BSTIntrusiveRBTree_Rotate_BSTextureStreamer_TextureRequest_uint64_TextureRequestAccess_RightLeft(&arpTreeRoot, arpParent);
        bDone = true;
    }
    return bDone;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSTextureStreamer_TextureRequest_uint64_TextureRequestAccess_RightLeft

// @f4 0x141cb13e0  bscore/bstintrusiverbtree.h:491
namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BSTextureStreamer_LocalHeap_FreeBlock_uint64_FreeBlockAccess_LeftRight {
struct BSTextureStreamer_LocalHeap_FreeBlock {
    uint64_t uiSizeFlags;
    uint64_t pPrev;
    BSTextureStreamer_LocalHeap_FreeBlock* pLeft;
    BSTextureStreamer_LocalHeap_FreeBlock* pRight;
    uint64_t ppRoot;
    uint64_t pLeftSibling;
    uint64_t pRightSibling;
    uintptr_t uiParentAndBlack;

    BSTextureStreamer_LocalHeap_FreeBlock* GetParent() const {
        return reinterpret_cast<BSTextureStreamer_LocalHeap_FreeBlock*>(uiParentAndBlack & ~static_cast<uintptr_t>(1));
    }
    void SetParent(BSTextureStreamer_LocalHeap_FreeBlock* p) {
        uiParentAndBlack &= static_cast<uintptr_t>(1);
        uiParentAndBlack |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsRed() const {
        return (~uiParentAndBlack & 1) != 0;
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = uiParentAndBlack;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        uiParentAndBlack = v;
    }
};

static inline void RotateInner(BSTextureStreamer_LocalHeap_FreeBlock*& root, BSTextureStreamer_LocalHeap_FreeBlock* node) {
    BSTextureStreamer_LocalHeap_FreeBlock* y = node->pRight;
    BSTextureStreamer_LocalHeap_FreeBlock* p = node->GetParent();
    BSTextureStreamer_LocalHeap_FreeBlock* yl = y->pLeft;
    y->pLeft = node;
    node->SetParent(y);
    node->pRight = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->pLeft == node) {
        p->pLeft = y;
    } else {
        p->pRight = y;
    }
    y->SetParent(p);
}

static inline void RotateOuter(BSTextureStreamer_LocalHeap_FreeBlock*& root, BSTextureStreamer_LocalHeap_FreeBlock* node) {
    BSTextureStreamer_LocalHeap_FreeBlock* y = node->pLeft;
    BSTextureStreamer_LocalHeap_FreeBlock* p = node->GetParent();
    BSTextureStreamer_LocalHeap_FreeBlock* yr = y->pRight;
    y->pRight = node;
    node->SetParent(y);
    node->pLeft = yr;
    if (yr != 0) {
        yr->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->pRight == node) {
        p->pRight = y;
    } else {
        p->pLeft = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree insert fixup, left case)
bool FixupTaggedRBInsertLeft(BSTextureStreamer_LocalHeap_FreeBlock*& arpTreeRoot, BSTextureStreamer_LocalHeap_FreeBlock*& apNode, BSTextureStreamer_LocalHeap_FreeBlock*& apParent, BSTextureStreamer_LocalHeap_FreeBlock* apGrandparent) {
    BSTextureStreamer_LocalHeap_FreeBlock* puncle = apGrandparent->pRight;
    if (puncle != 0 && puncle->IsRed()) {
        apParent->uiParentAndBlack |= 1;
        puncle->uiParentAndBlack |= 1;
        apParent = apGrandparent->GetParent();
        if (apParent == 0) {
            return true;
        }
        apNode = apGrandparent;
        apGrandparent->uiParentAndBlack &= ~static_cast<uintptr_t>(1);
        return (apParent->uiParentAndBlack & 1) ? true : false;
    } else {
        if (apNode == apParent->pRight) {
            RotateInner(arpTreeRoot, apParent);
            BSTextureStreamer_LocalHeap_FreeBlock* tmp = apParent;
            apParent = apNode;
            apNode = tmp;
        }
        apParent->uiParentAndBlack |= 1;
        apGrandparent->SetBlackMasked(false);
        RotateOuter(arpTreeRoot, apGrandparent);
        return true;
    }
}
}   // namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BSTextureStreamer_LocalHeap_FreeBlock_uint64_FreeBlockAccess_LeftRight

// @f4 0x141cb1530  bscore/bstintrusiverbtree.h:491
namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BSTextureStreamer_TextureRequest_uint64_TextureRequestAccess_LeftRight {
// src: PC_PDB_2019 0x141cb1530

namespace BSTextureStreamer {
struct TextureRequest {
    uint8_t unk00[0x90];
    union {
        uint64_t parentAndColor;
        uint8_t colorBit : 1;
    };
    TextureRequest* pLeft;
    TextureRequest* pRight;

    inline TextureRequest* parent() const {
        return (TextureRequest*)(parentAndColor & ~1ULL);
    }
    inline void setParent(TextureRequest* p) {
        parentAndColor = (parentAndColor & 1ULL) | (uint64_t)p;
    }
    inline bool isBlack() const {
        return colorBit;
    }
    inline bool isRed() const {
        return ((~(uint8_t)parentAndColor) & 1) != 0;
    }
    inline void setBlack() {
        parentAndColor |= 1ULL;
    }
    inline void setRed() {
        parentAndColor &= ~1ULL;
    }
};
struct TextureRequestAccess {};
}

template <class T, class K, class A>
class BSTIntrusiveRBTree {
public:
    struct RightLeft {};
    struct LeftRight {};
private:
    template <class Dir>
    static void Rotate(T*& root, T* node);
    friend bool target(T** root, T** curPtr, T** parentPtr, T* gp);
};

typedef BSTextureStreamer::TextureRequest RBNode;
typedef BSTIntrusiveRBTree<RBNode, uint64_t, BSTextureStreamer::TextureRequestAccess> TreeType;

bool target(RBNode** arpTreeRoot, RBNode** apNode, RBNode** apParent, RBNode* apGrandparent) {
    RBNode* puncle = apGrandparent->pRight;
    if (puncle && puncle->isRed()) {
        (*apParent)->setBlack();
        puncle->setBlack();
        RBNode* ggp = apGrandparent->parent();
        *apParent = ggp;
        if (!ggp) {
            return true;
        }
        *apNode = apGrandparent;
        apGrandparent->setRed();
        return (*apParent)->isBlack();
    }

    RBNode* p = *apParent;
    RBNode* r = p->pRight;
    if (*apNode == r) {
        RBNode* rl = r->pLeft;
        RBNode* pParent = p->parent();
        r->pLeft = p;
        p->setParent(r);
        p->pRight = rl;
        if (rl) {
            rl->setParent(p);
        }
        if (!pParent) {
            *arpTreeRoot = r;
        } else if (pParent->pLeft == p) {
            pParent->pLeft = r;
        } else {
            pParent->pRight = r;
        }
        r->setParent(pParent);
        RBNode* oldCur = *apNode;
        RBNode* oldPar = *apParent;
        *apParent = oldCur;
        *apNode = oldPar;
    }

    (*apParent)->setBlack();
    apGrandparent->setRed();
    TreeType::Rotate<TreeType::RightLeft>(*arpTreeRoot, apGrandparent);
    return true;
}
}   // namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BSTextureStreamer_TextureRequest_uint64_TextureRequestAccess_LeftRight

// @f4 0x141cb1660  bscore/bstintrusiverbtree.h:491
namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BSTextureStreamer_LocalHeap_FreeBlock_uint64_FreeBlockAccess_RightLeft {
struct BSTextureStreamer_LocalHeap_FreeBlock {
    uint64_t uiSizeFlags;
    uint64_t pPrev;
    BSTextureStreamer_LocalHeap_FreeBlock* pLeft;
    BSTextureStreamer_LocalHeap_FreeBlock* pRight;
    uint64_t ppRoot;
    uint64_t pLeftSibling;
    uint64_t pRightSibling;
    uintptr_t uiParentAndBlack;

    BSTextureStreamer_LocalHeap_FreeBlock* GetParent() const {
        return reinterpret_cast<BSTextureStreamer_LocalHeap_FreeBlock*>(uiParentAndBlack & ~static_cast<uintptr_t>(1));
    }
    void SetParent(BSTextureStreamer_LocalHeap_FreeBlock* p) {
        uiParentAndBlack &= static_cast<uintptr_t>(1);
        uiParentAndBlack |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsRed() const {
        return (~uiParentAndBlack & 1) != 0;
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = uiParentAndBlack;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        uiParentAndBlack = v;
    }
};

static inline void RotateInner(BSTextureStreamer_LocalHeap_FreeBlock*& root, BSTextureStreamer_LocalHeap_FreeBlock* node) {
    BSTextureStreamer_LocalHeap_FreeBlock* y = node->pLeft;
    BSTextureStreamer_LocalHeap_FreeBlock* p = node->GetParent();
    BSTextureStreamer_LocalHeap_FreeBlock* yl = y->pRight;
    y->pRight = node;
    node->SetParent(y);
    node->pLeft = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->pRight == node) {
        p->pRight = y;
    } else {
        p->pLeft = y;
    }
    y->SetParent(p);
}

static inline void RotateOuter(BSTextureStreamer_LocalHeap_FreeBlock*& root, BSTextureStreamer_LocalHeap_FreeBlock* node) {
    BSTextureStreamer_LocalHeap_FreeBlock* y = node->pRight;
    BSTextureStreamer_LocalHeap_FreeBlock* p = node->GetParent();
    BSTextureStreamer_LocalHeap_FreeBlock* yr = y->pLeft;
    y->pLeft = node;
    node->SetParent(y);
    node->pRight = yr;
    if (yr != 0) {
        yr->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->pLeft == node) {
        p->pLeft = y;
    } else {
        p->pRight = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree insert fixup, right case)
bool FixupTaggedRBInsertRight(BSTextureStreamer_LocalHeap_FreeBlock*& arpTreeRoot, BSTextureStreamer_LocalHeap_FreeBlock*& apNode, BSTextureStreamer_LocalHeap_FreeBlock*& apParent, BSTextureStreamer_LocalHeap_FreeBlock* apGrandparent) {
    BSTextureStreamer_LocalHeap_FreeBlock* puncle = apGrandparent->pLeft;
    if (puncle != 0 && puncle->IsRed()) {
        apParent->uiParentAndBlack |= 1;
        puncle->uiParentAndBlack |= 1;
        apParent = apGrandparent->GetParent();
        if (apParent == 0) {
            return true;
        }
        apNode = apGrandparent;
        apGrandparent->uiParentAndBlack &= ~static_cast<uintptr_t>(1);
        return (apParent->uiParentAndBlack & 1) ? true : false;
    } else {
        if (apNode == apParent->pLeft) {
            RotateInner(arpTreeRoot, apParent);
            BSTextureStreamer_LocalHeap_FreeBlock* tmp = apParent;
            apParent = apNode;
            apNode = tmp;
        }
        apParent->uiParentAndBlack |= 1;
        apGrandparent->SetBlackMasked(false);
        RotateOuter(arpTreeRoot, apGrandparent);
        return true;
    }
}
}   // namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BSTextureStreamer_LocalHeap_FreeBlock_uint64_FreeBlockAccess_RightLeft

// @f4 0x141cb17b0  bscore/bstintrusiverbtree.h:491
namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BSTextureStreamer_TextureRequest_uint64_TextureRequestAccess_RightLeft {
// src: PC_PDB_2019 0x141cb17b0

namespace BSTextureStreamer {
struct TextureRequest {
    uint8_t unk00[0x90];
    union {
        uint64_t parentAndColor;
        uint8_t colorBit : 1;
    };
    TextureRequest* pLeft;
    TextureRequest* pRight;

    inline TextureRequest* parent() const {
        return (TextureRequest*)(parentAndColor & ~1ULL);
    }
    inline void setParent(TextureRequest* p) {
        parentAndColor = (parentAndColor & 1ULL) | (uint64_t)p;
    }
    inline bool isBlack() const {
        return colorBit;
    }
    inline bool isRed() const {
        return ((~(uint8_t)parentAndColor) & 1) != 0;
    }
    inline void setBlack() {
        parentAndColor |= 1ULL;
    }
    inline void setRed() {
        parentAndColor &= ~1ULL;
    }
};
struct TextureRequestAccess {};
}

template <class T, class K, class A>
class BSTIntrusiveRBTree {
public:
    struct RightLeft {};
    struct LeftRight {};
private:
    template <class Dir>
    static void Rotate(T*& root, T* node);
    friend bool target(T** root, T** curPtr, T** parentPtr, T* gp);
};

typedef BSTextureStreamer::TextureRequest RBNode;
typedef BSTIntrusiveRBTree<RBNode, uint64_t, BSTextureStreamer::TextureRequestAccess> TreeType;

bool target(RBNode** arpTreeRoot, RBNode** apNode, RBNode** apParent, RBNode* apGrandparent) {
    RBNode* puncle = apGrandparent->pLeft;
    if (puncle && puncle->isRed()) {
        (*apParent)->setBlack();
        puncle->setBlack();
        RBNode* ggp = apGrandparent->parent();
        *apParent = ggp;
        if (!ggp) {
            return true;
        }
        *apNode = apGrandparent;
        apGrandparent->setRed();
        return (*apParent)->isBlack();
    }

    RBNode* p = *apParent;
    RBNode* l = p->pLeft;
    if (*apNode == l) {
        RBNode* lr = l->pRight;
        RBNode* pParent = p->parent();
        l->pRight = p;
        p->setParent(l);
        p->pLeft = lr;
        if (lr) {
            lr->setParent(p);
        }
        if (!pParent) {
            *arpTreeRoot = l;
        } else if (pParent->pRight == p) {
            pParent->pRight = l;
        } else {
            pParent->pLeft = l;
        }
        l->setParent(pParent);
        RBNode* oldCur = *apNode;
        RBNode* oldPar = *apParent;
        *apParent = oldCur;
        *apNode = oldPar;
    }

    (*apParent)->setBlack();
    apGrandparent->setRed();
    TreeType::Rotate<TreeType::LeftRight>(*arpTreeRoot, apGrandparent);
    return true;
}
}   // namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BSTextureStreamer_TextureRequest_uint64_TextureRequestAccess_RightLeft

// @f4 0x141cb18e0  bscore/bstintrusiverbtree.h:436
namespace ns_BSTIntrusiveRBTree_Rotate_BSTextureStreamer_LocalHeap_FreeBlock_uint64_FreeBlockAccess_LeftRight {
struct BSTextureStreamer_LocalHeap_FreeBlock
{
    void* uiSizeFlags;
    void* pPrev;
    BSTextureStreamer_LocalHeap_FreeBlock* pLeft;
    BSTextureStreamer_LocalHeap_FreeBlock* pRight;
    std::aligned_storage<0x18, 8>::type subtreeState;
    uintptr_t uiParentAndBlack;

    BSTextureStreamer_LocalHeap_FreeBlock* Parent() const
    {
        return reinterpret_cast<BSTextureStreamer_LocalHeap_FreeBlock*>(uiParentAndBlack & ~uintptr_t(1));
    }

    void SetParent(BSTextureStreamer_LocalHeap_FreeBlock* parent)
    {
        uiParentAndBlack &= 1;
        uiParentAndBlack |= reinterpret_cast<uintptr_t>(parent);
    }
};

struct FreeBlock
{
    BSTextureStreamer_LocalHeap_FreeBlock* root;
    void BSTIntrusiveRBTree_Rotate_BSTextureStreamer_LocalHeap_FreeBlock_uint64_FreeBlockAccess_LeftRight(BSTextureStreamer_LocalHeap_FreeBlock* node);
};

void FreeBlock::BSTIntrusiveRBTree_Rotate_BSTextureStreamer_LocalHeap_FreeBlock_uint64_FreeBlockAccess_LeftRight(BSTextureStreamer_LocalHeap_FreeBlock* apNode)
{
    BSTextureStreamer_LocalHeap_FreeBlock* pnewRotationRoot = apNode->pRight;
    BSTextureStreamer_LocalHeap_FreeBlock* parent = apNode->Parent();
    BSTextureStreamer_LocalHeap_FreeBlock* moved = pnewRotationRoot->pLeft;
    pnewRotationRoot->pLeft = apNode;
    apNode->SetParent(pnewRotationRoot);
    apNode->pRight = moved;
    if (moved)
        moved->SetParent(apNode);

    if (!parent)
        root = pnewRotationRoot;
    else if (parent->pLeft == apNode)
        parent->pLeft = pnewRotationRoot;
    else
        parent->pRight = pnewRotationRoot;

    pnewRotationRoot->SetParent(parent);
}
}   // namespace ns_BSTIntrusiveRBTree_Rotate_BSTextureStreamer_LocalHeap_FreeBlock_uint64_FreeBlockAccess_LeftRight

// @f4 0x141cb1950  bscore/bstintrusiverbtree.h:436
namespace ns_BSTIntrusiveRBTree_Rotate_BSTextureStreamer_TextureRequest_uint64_TextureRequestAccess_LeftRight {
// Node of BSTIntrusiveRBTree<BSTextureStreamer::TextureRequest, unsigned __int64,
// BSTextureStreamer::TextureRequestAccess>.  // src: PDB 1.10.155
struct TextureRequest
{
    char pad0[0x90];
    uint64_t uiParentAndBlack;  // parent pointer with the black flag in bit 0
    TextureRequest* pLeft;
    TextureRequest* pRight;
};

// Rotate a left-right step of an intrusive red-black tree.  // src: PDB 1.10.155
void BSTIntrusiveRBTree_Rotate_BSTextureStreamer_TextureRequest_uint64_TextureRequestAccess_LeftRight(TextureRequest** arpTreeRoot, uint64_t apNode)
{
    TextureRequest* node = (TextureRequest*)apNode;
    TextureRequest* pnewRotationRoot = node->pRight;
    uint64_t oldParentAndBlack = node->uiParentAndBlack;
    TextureRequest* innerLeft = pnewRotationRoot->pLeft;
    pnewRotationRoot->pLeft = node;
    node->uiParentAndBlack = (node->uiParentAndBlack & 1) | (uint64_t)pnewRotationRoot;
    uint64_t parent = oldParentAndBlack & 0xFFFFFFFFFFFFFFFEull;
    node->pRight = innerLeft;

    if (innerLeft != nullptr)
    {
        innerLeft->uiParentAndBlack = (innerLeft->uiParentAndBlack & 1) | apNode;
    }

    if (parent == 0)
    {
        *arpTreeRoot = pnewRotationRoot;
        pnewRotationRoot->uiParentAndBlack = (pnewRotationRoot->uiParentAndBlack & 1) | (oldParentAndBlack & 0xFFFFFFFFFFFFFFFEull);
    }
    else
    {
        TextureRequest* parentNode = (TextureRequest*)parent;
        if (parentNode->pLeft == node)
            parentNode->pLeft = pnewRotationRoot;
        else
            parentNode->pRight = pnewRotationRoot;
        pnewRotationRoot->uiParentAndBlack = (pnewRotationRoot->uiParentAndBlack & 1) | parent;
    }
}
}   // namespace ns_BSTIntrusiveRBTree_Rotate_BSTextureStreamer_TextureRequest_uint64_TextureRequestAccess_LeftRight

// @f4 0x141cb19f0  bscore/bstintrusiverbtree.h:436
namespace ns_RotateTreeRightWithParentTagAt38 {
struct FreeBlock   // the members used here
{
    char pad00[0x10];
    FreeBlock* pLeft;   // 0x10
    FreeBlock* pRight;   // 0x18
    char pad20[0x18];
    unsigned __int64 uiParentAndBlack;   // 0x38
};

// src: REASONED rotates the selected node and preserves the color bit in every parent link.
void RotateTreeRightWithParentTagAt38(uintptr_t* root, FreeBlock* node) {
    FreeBlock* pnewRotationRoot = node->pLeft;
    const uintptr_t oldParentAndColor = node->uiParentAndBlack;
    FreeBlock* moved = pnewRotationRoot->pRight;
    pnewRotationRoot->pRight = node;
    node->uiParentAndBlack = (node->uiParentAndBlack & 1) | reinterpret_cast<uintptr_t>(pnewRotationRoot);
    const uintptr_t oldParent = oldParentAndColor & ~uintptr_t(1);
    node->pLeft = moved;
    if (moved) {
        FreeBlock* child = moved;
        child->uiParentAndBlack = (child->uiParentAndBlack & 1) | reinterpret_cast<uintptr_t>(node);
    }
    uintptr_t* parent = reinterpret_cast<uintptr_t*>(oldParent);
    FreeBlock* replacement = pnewRotationRoot;
    FreeBlock* original = node;
    if (!parent) {
        *root = reinterpret_cast<uintptr_t>(replacement);
    } else if (parent[3] == reinterpret_cast<uintptr_t>(original)) {
        parent[3] = reinterpret_cast<uintptr_t>(replacement);
    } else {
        parent[2] = reinterpret_cast<uintptr_t>(replacement);
    }
    pnewRotationRoot->uiParentAndBlack = (pnewRotationRoot->uiParentAndBlack & 1) | oldParent;
}
}   // namespace ns_RotateTreeRightWithParentTagAt38

// @f4 0x141cb1a60  bscore/bstintrusiverbtree.h:436
namespace ns_BSTIntrusiveRBTree_Rotate_BSTextureStreamer_TextureRequest_uint64_TextureRequestAccess_RightLeft {
struct BSTextureStreamer_TextureRequest {
    char unk0[0x90];
    unsigned long long uiParentAndBlack;
    BSTextureStreamer_TextureRequest* pLeft;
    BSTextureStreamer_TextureRequest* pRight;
};

void __fastcall LocalFn(BSTextureStreamer_TextureRequest** arpTreeRoot, BSTextureStreamer_TextureRequest* apNode) {
    BSTextureStreamer_TextureRequest* pnewRotationRoot = apNode->pLeft;
    unsigned long long pRaw = apNode->uiParentAndBlack;
    BSTextureStreamer_TextureRequest* r = pnewRotationRoot->pRight;
    pnewRotationRoot->pRight = apNode;
    apNode->uiParentAndBlack = (apNode->uiParentAndBlack & 1ULL) | (unsigned long long)pnewRotationRoot;
    BSTextureStreamer_TextureRequest* p = (BSTextureStreamer_TextureRequest*)(pRaw & ~1ULL);
    apNode->pLeft = r;
    if (r) {
        r->uiParentAndBlack = (r->uiParentAndBlack & 1ULL) | (unsigned long long)apNode;
    }
    if (!p) {
        *arpTreeRoot = pnewRotationRoot;
    } else if (p->pRight == apNode) {
        p->pRight = pnewRotationRoot;
    } else {
        p->pLeft = pnewRotationRoot;
    }
    pnewRotationRoot->uiParentAndBlack = (pnewRotationRoot->uiParentAndBlack & 1ULL) | (unsigned long long)p;
}
}   // namespace ns_BSTIntrusiveRBTree_Rotate_BSTextureStreamer_TextureRequest_uint64_TextureRequestAccess_RightLeft

// @f4 0x141cb1b00  bscore/BSTScatterTable.h:527
namespace ns_BSTScatterTableKernel_SetAtIfNotPresent_BSResource {
struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;

    ID(const ID& o) : uiFile(o.uiFile), uiExt(o.uiExt), uiDir(o.uiDir) {}

    bool operator==(const ID& o) const {
        uint64_t a = (static_cast<uint64_t>(uiExt) << 32) | uiFile;
        uint64_t b = (static_cast<uint64_t>(o.uiExt) << 32) | o.uiFile;
        return (a == b) & (uiDir == o.uiDir);
    }
};

struct BSTScatterTableEntry {
    ID Item;
    uint32_t unk0c;
    BSTScatterTableEntry* pNext;

    BSTScatterTableEntry(const ID& newKey, BSTScatterTableEntry* nextEntry)
        : Item(newKey), pNext(nextEntry) {}
};

struct BSTScatterTableKernel;
extern "C" BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BSResource_ID(BSTScatterTableKernel* table, BSTScatterTableEntry* entries);
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, const void* key, uint32_t keySize, uint32_t seed);

struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry* pTerminator;

    int32_t SetAtIfNotPresent(BSTScatterTableEntry* entries, uint32_t hash, const ID* key, const ID* unusedVal);
};

// src: PC_PDB_2019 0x141cb1b00
int32_t BSTScatterTableKernel::SetAtIfNotPresent(BSTScatterTableEntry* entries, uint32_t auiHashValue, const ID* aKey, const ID* aValue) {
    int32_t result = 0;
    if (entries) {
        BSTScatterTableEntry* phead = &entries[auiHashValue & (uiSize - 1)];
        if (!phead->pNext) {
            new (phead) BSTScatterTableEntry(*aKey, pTerminator);
            --uiFree;
            result = 1;
        } else {
            BSTScatterTableEntry* cur = phead;
            do {
                if (cur->Item == *aKey) {
                    result = -1;
                    break;
                }
                cur = cur->pNext;
            } while (cur != pTerminator);
            if (!result) {
                BSTScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSResource_ID(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, &phead->Item, sizeof(ID), 0);
                    BSTScatterTableEntry* pcoll = &entries[existingHash & (uiSize - 1)];
                    if (phead == pcoll) {
                        new (freeEntry) BSTScatterTableEntry(*aKey, phead->pNext);
                        phead->pNext = freeEntry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(freeEntry, sizeof(BSTScatterTableEntry), phead, sizeof(BSTScatterTableEntry));
                        pcoll->pNext = freeEntry;
                        new (phead) BSTScatterTableEntry(*aKey, pTerminator);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAtIfNotPresent_BSResource

// @f4 0x141cb1ca0  bscore/BSTScatterTable.h:1098
namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_BSResource_ID_BSTSetKeyValuePolicy_BSTScatterTableKernel {
struct BSTScatterTableBase
{
    char pad[0x20];
    void* pTable;          // 0x20
};

void BSCRC32_GenerateCRC(uint32_t* outHash, const void* key, uint32_t seed, uint32_t size);
void BSTScatterTableBase_Rehash_BSResource_ID(BSTScatterTableBase* self);
int BSTScatterTableKernel_SetAtIfNotPresent_BSResource(BSTScatterTableBase* self, void* entries, uint32_t hash, const void* key, void* a, void* b);

bool BSTScatterTableBase_SetAtIfNotPresentImpl_BSResource_ID_BSTSetKeyValuePolicy_BSTScatterTableKernel(BSTScatterTableBase* self, const void* aKey, void* aValue, void* arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, aKey, 12, 0);
    uint32_t h = hash;
    int iresult = BSTScatterTableKernel_SetAtIfNotPresent_BSResource(self, self->pTable, h, aKey, aValue, arPreviousValue);
    while (iresult == 0)
    {
        BSTScatterTableBase_Rehash_BSResource_ID(self);
        iresult = BSTScatterTableKernel_SetAtIfNotPresent_BSResource(self, self->pTable, h, aKey, aValue, arPreviousValue);
    }
    return iresult == 1;
}
}   // namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_BSResource_ID_BSTSetKeyValuePolicy_BSTScatterTableKernel

// @f4 0x141cb1d80  bssystem/BSTBTreeFile.h:784
namespace ns_BSBTreeFile_BPTree_ctor_BSTextureStreamer {
// src: reasoned name
namespace BSTextureStreamer {
struct Pager;
}

// A 0x1000-byte block whose last dword holds flags.  src: reasoned name
struct Block {
    char unknown000[0xffc];
    uint32_t flags;
};

bool BSBTreeFile_MemoryPager_AcquireRoot(BSTextureStreamer::Pager* owner, Block** block, void** cursor, uint32_t* isNew);

// The walk position.  src: reasoned name
struct WalkState {
    Block* block;
    void* cursor;
    WalkState() : block(0) {}
};

// Walks an owner's blocks.  src: reasoned name
struct BSBTreeFile_BPTree {
    BSTextureStreamer::Pager* pFPol;
    WalkState state;
    uint32_t uiActive;
    uint32_t uiDepth;

    BSBTreeFile_BPTree(BSTextureStreamer::Pager* owner);
};

BSBTreeFile_BPTree::BSBTreeFile_BPTree(BSTextureStreamer::Pager* owner)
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
}   // namespace ns_BSBTreeFile_BPTree_ctor_BSTextureStreamer

// @f4 0x141cb1df0  bscore/BSTArray.inl:43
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
RecordArray* BSTArray_ctor_Stream(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}

// @f4 0x141cb1fb0  bsmain/bstexturestreamertypes.h:135
namespace ns_BSTextureStreamer_NativeDesc_BSGraphics_TextureHeader_ctor {
// BSFixedString copy constructor.  // src: PDB 1.10.155
void BSFixedString_ctor_2(BSFixedString* dst, const BSFixedString* src);

namespace BSResource
{
    struct FileID
    {
        uint32_t uiFile;
        uint32_t uiExt;
    };

    struct ID : FileID
    {
        uint32_t uiDir;
    };
}

namespace BSGraphics
{
    struct TextureHeader
    {
        uint64_t ui64;
    };
}

namespace BSTextureStreamer
{
    struct TextureDescHeader
    {
        BSResource::ID ID;
        uint8_t ucDataFileIndex;
        uint8_t ucChunkCount;
        uint16_t usChunkOffset;
    };

    struct ChunkDesc
    {
        uint64_t uiDataFileOffset;
        uint32_t uiSize;
        uint32_t uiUncompressedSize;
        uint16_t usMipFirst;
        uint16_t usMipLast;
        uint32_t uiPadding;

        ChunkDesc()
            : uiDataFileOffset(0),
              uiSize(0),
              uiUncompressedSize(0),
              usMipFirst(0),
              usMipLast(0)
        {
        }

        ChunkDesc& operator=(const ChunkDesc& rhs)
        {
            uiDataFileOffset = rhs.uiDataFileOffset;
            uiSize = rhs.uiSize;
            uiUncompressedSize = rhs.uiUncompressedSize;
            usMipFirst = rhs.usMipFirst;
            usMipLast = rhs.usMipLast;
            return *this;
        }
    };

    template <class T>
    struct NativeDesc : TextureDescHeader
    {
        T Info;
        ChunkDesc ChunkA[4];
        BSFixedString StreamName;
    };
}

// BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>::NativeDesc<BSGraphics::TextureHeader>  // src: PDB 1.10.155
BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>* BSTextureStreamer_NativeDesc_BSGraphics_TextureHeader_ctor(
    BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>* self,
    const BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>* arRhs)
{
    self->ID.uiFile = arRhs->ID.uiFile;
    self->ID.uiExt = arRhs->ID.uiExt;
    self->ID.uiDir = arRhs->ID.uiDir;
    self->ucDataFileIndex = arRhs->ucDataFileIndex;
    self->ucChunkCount = arRhs->ucChunkCount;
    self->usChunkOffset = arRhs->usChunkOffset;
    self->Info = arRhs->Info;
    for (int i = 0; i < 4; ++i)
    {
        self->ChunkA[i].uiDataFileOffset = 0;
        self->ChunkA[i].uiSize = 0;
        self->ChunkA[i].uiUncompressedSize = 0;
        self->ChunkA[i].usMipFirst = 0;
        self->ChunkA[i].usMipLast = 0;
    }
    BSFixedString_ctor_2(&self->StreamName, &arRhs->StreamName);

    BSTextureStreamer::ChunkDesc* dstChunks =
        (BSTextureStreamer::ChunkDesc*)((char*)self + self->usChunkOffset);
    const BSTextureStreamer::ChunkDesc* srcChunks =
        (const BSTextureStreamer::ChunkDesc*)((const char*)arRhs + arRhs->usChunkOffset);

    uint32_t chunkCount = arRhs->ucChunkCount;
    if (chunkCount != 0)
    {
        size_t count = chunkCount;
        do
        {
            *dstChunks++ = *srcChunks++;
        } while (--count);
    }

    return self;
}
}   // namespace ns_BSTextureStreamer_NativeDesc_BSGraphics_TextureHeader_ctor

// @f4 0x141cb2090
void BSTLocklessQueue_ObjQueueBase_ctor_TextureEscalateRequest(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_TextureEscalateRequest(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_TextureEscalateRequest(apThis);
	return apThis;
}

// @f4 0x141cb20b0
void BSTLocklessQueue_ObjQueueBase_ctor_TextureRequest(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_TextureRequest(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_TextureRequest(apThis);
	return apThis;
}

// @f4 0x141cb20d0  bscore/bstlocklessqueue.h:386
namespace TextureStreaming {

struct TextureEntry {
    void* Handle;
    TextureEntry() : Handle(0) {}
};

struct PointerQueue {
    TextureEntry* QueueA[64];
    __declspec(align(128)) volatile unsigned uiQueueStart;
    __declspec(align(128)) volatile unsigned uiQueueFetched;
    __declspec(align(128)) volatile unsigned uiQueueEnd;
    __declspec(align(128)) volatile unsigned uiQueueAlloced;

    PointerQueue() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
};

extern void BSTLocklessQueue_PtrMultiProdCons_Add_TextureEscalateRequest(PointerQueue*, TextureEntry*);

struct TextureEntryQueue {
    TextureEntry ObjectA[32];
    PointerQueue Queued;
    PointerQueue Free;

    TextureEntryQueue();
};

// src: INFERRED fixed storage and paired producer-consumer queues
TextureEntryQueue::TextureEntryQueue() {
    for (unsigned i = 0; i < 32; ++i)
        BSTLocklessQueue_PtrMultiProdCons_Add_TextureEscalateRequest(&Free, &ObjectA[i]);
}

}

// @f4 0x141cb22e0  bscore/bstlocklessqueue.h:386
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_TextureRequest {
namespace BSTextureStreamer {
struct TextureHeaderDesc {
    uint64_t uiHeaderWords[16];
};
struct TextureRequest {
    TextureRequest();   // the game calls the closure that passes true for abQueueAllocated

    TextureHeaderDesc Desc;
    uint32_t uiUncompressedSizesA[4];
    uint64_t uiParentAndBlack;
    TextureRequest* pLeft;
    TextureRequest* pRight;
    TextureRequest** ppRoot;
    TextureRequest* pNext;
    TextureRequest* pAuxBatchLink;
    void* Handle;
    void* spTexture;
    void* Name;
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
    int32_t eType;
    bool bForceSRGB;
    bool bAllowDegrade;
    bool bEscalated;
    bool bQueueAllocated;
    bool bNeedTagSignal;
    bool bDegradeInProgress;
};
}  // namespace BSTextureStreamer
namespace BSTLocklessQueue {

template <class T, uint32_t CAPACITY, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueFetched;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
    __declspec(align(128)) volatile uint32_t uiQueueAlloced;
};

template <class T, uint32_t CAPACITY>
class PtrSingleProdCons {
public:
    PtrSingleProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
};

template <class QueueContainer, class T, uint32_t COUNT, uint32_t UNKNOWN>
class ObjQueueBase {
private:
    ObjQueueBase();

public:
    T ObjectA[COUNT];
    QueueContainer Queued;
    QueueContainer Free;
};

// src: PC_PDB_2019 0x141cb22e0
template <>
ObjQueueBase<
    PtrMultiProdCons<BSTextureStreamer::TextureRequest, 4096, 0>,
    BSTextureStreamer::TextureRequest,
    2048,
    0>::ObjQueueBase() {
    for (uint32_t i = 0; i < 2048; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_TextureRequest

// @f4 0x141cb24b0  bscore/bstlocklessqueue.h:193
namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_TextureEscalateRequest {
// A fixed buffer followed by its counters.  src: reasoned name
struct BSTLocklessQueue_PtrMultiProdCons {
    char QueueA[0x200];
    uint32_t uiQueueStart;
    char unknown204[0x7c];
    uint32_t uiQueueFetched;
    char unknown284[0x7c];
    uint32_t uiQueueEnd;
    char unknown304[0x7c];
    uint32_t uiQueueAlloced;

    BSTLocklessQueue_PtrMultiProdCons* BSTLocklessQueue_PtrMultiProdCons_ctor_TextureEscalateRequest();
};

// Starts with a cleared buffer and every counter at zero.
BSTLocklessQueue_PtrMultiProdCons* BSTLocklessQueue_PtrMultiProdCons::BSTLocklessQueue_PtrMultiProdCons_ctor_TextureEscalateRequest()
{
    memset(QueueA, 0, sizeof(QueueA));
    uiQueueStart = 0;
    uiQueueEnd = 0;
    uiQueueFetched = 0;
    uiQueueAlloced = 0;
    return this;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_TextureEscalateRequest

// @f4 0x141cb24f0  bscore/bstlocklessqueue.h:193
namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_TextureRequest {
// A fixed buffer followed by its counters.  src: reasoned name
struct BSTLocklessQueue_PtrMultiProdCons {
    char QueueA[0x8000];
    uint32_t uiQueueStart;
    char unknown8004[0x7c];
    uint32_t uiQueueFetched;
    char unknown8084[0x7c];
    uint32_t uiQueueEnd;
    char unknown8104[0x7c];
    uint32_t uiQueueAlloced;

    BSTLocklessQueue_PtrMultiProdCons* BSTLocklessQueue_PtrMultiProdCons_ctor_TextureRequest();
};

// Starts with a cleared buffer and every counter at zero.
BSTLocklessQueue_PtrMultiProdCons* BSTLocklessQueue_PtrMultiProdCons::BSTLocklessQueue_PtrMultiProdCons_ctor_TextureRequest()
{
    memset(QueueA, 0, sizeof(QueueA));
    uiQueueStart = 0;
    uiQueueEnd = 0;
    uiQueueFetched = 0;
    uiQueueAlloced = 0;
    return this;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_TextureRequest

// @f4 0x141cb2580  bssystem/BSTBTreeFile.h:1244
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct Pair10 {
    uint64_t a;
    uint64_t b;
    Pair10() : a(0), b(0) {}
};

struct Cursor16 {
    Pair10 PageA[16];
    uint64_t uiPosA[8];
    uint32_t depth140;
    Cursor16();
};

// src: PC_PDB_2019 0x141cb2580
Cursor16::Cursor16() : depth140(0) {
    memset(uiPosA, 0, sizeof(uiPosA));
}

// @f4 0x141cb25f0  bsmain/bstextureindex.h:85
namespace ns_BSTextureIndex_Index_CursorWithEntry_ctor {
extern "C" void BSBTreeFile_BPTree_Cursor_ctor_BSTextureStreamer(void* self);
extern "C" void BSFixedString_ctor(void* self);

struct Cls {
    uint8_t unk000[0x148];
    uint64_t unk148;
    uint64_t unk150;
    uint16_t unk158;
    uint8_t unk15a[6];
    uint64_t unk160;
    uint64_t unk168;
    uint32_t unk170;
    uint32_t unk174;
    uint64_t unk178;
    uint64_t unk180;
    uint32_t unk188;
    uint32_t unk18c;
    uint64_t unk190;
    uint64_t unk198;
    uint32_t unk1a0;
    uint32_t unk1a4;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint32_t unk1b8;
    uint32_t unk1bc;
    uint8_t unk1c0[8];
};

extern "C" Cls* BSTextureIndex_Index_CursorWithEntry_ctor(Cls* self)
{
    BSBTreeFile_BPTree_Cursor_ctor_BSTextureStreamer(self);
    uint8_t* rcx = reinterpret_cast<uint8_t*>(self) + 0x1c0;
    self->unk148 = 0;
    self->unk150 = 0;
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 0x158) = 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->unk160 = 0;
    self->unk168 = 0;
    self->unk170 = 0;
    self->unk178 = 0;
    self->unk180 = 0;
    self->unk188 = 0;
    self->unk190 = 0;
    self->unk198 = 0;
    self->unk1a0 = 0;
    self->unk1a8 = 0;
    self->unk1b0 = 0;
    self->unk1b8 = 0;
    BSFixedString_ctor(rcx);
    *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(self) + 0x156) = 0x18;
    return self;
}
}   // namespace ns_BSTextureIndex_Index_CursorWithEntry_ctor

// @f4 0x141cb26c0  bsmain/BSTextureStreamer.cpp:834
namespace ns_BSTextureStreamer_LocalHeap_ctor {
namespace BSTextureStreamer
{
class LocalHeap
{
public:
    struct FreeBlock
    {
        uint64_t Size;
        FreeBlock* pNext;
    };

    LocalHeap();

private:
    char* pMemoryBase;
    FreeBlock* pFreeList;
    unsigned int uiFreeBlocks;
    unsigned int uiAllocatedBlocks;

    void InsertFreeBlock(FreeBlock* block);
};
}

void BSTextureStreamer_LocalHeap_InsertFreeBlock(BSTextureStreamer::LocalHeap* heap, BSTextureStreamer::LocalHeap::FreeBlock* block);

namespace BSTextureStreamer
{
// src: PC_PDB_2019 0x141cb26c0
LocalHeap::LocalHeap()
{
    char* base = (char*)VirtualAlloc(0, 0x2000000, MEM_RESERVE, PAGE_READWRITE);
    uint64_t zero = 0;
    pMemoryBase = base;
    pFreeList = 0;
    uiFreeBlocks = 0;
    uiAllocatedBlocks = 0;
    if (VirtualAlloc(base, 0x2000000, MEM_COMMIT, PAGE_READWRITE) != 0)
    {
        FreeBlock* pfreeBlock = (FreeBlock*)pMemoryBase;
        pfreeBlock->Size = 0x1fffff0;
        pfreeBlock->pNext = 0;
        InsertFreeBlock(pfreeBlock);
    }
}
}
}   // namespace ns_BSTextureStreamer_LocalHeap_ctor

// @f4 0x141cb2a60  bsmain/BSTextureStreamer.cpp:672
void BSBTreeFile_MemoryPager_ctor(void*, void*, int);

void* BSTextureStreamer_Pager_ctor(void* apArg1, void* auiPageCount)
{
    BSBTreeFile_MemoryPager_ctor(apArg1, auiPageCount, 0x1000);
    return apArg1;
}

// @f4 0x141cb2a90  bsmain/bstextureindex.h:125
namespace ns_BSTextureIndex_Index_Reader_ctor {
struct BSTextureIndex_Index;
struct BSTextureIndex_Index_Reader;


struct BSTextureIndex_Index
{
	char pad00[0xc58];
	BSReadWriteLock RWLock;
};

struct BSTextureIndex_Index_Reader
{
	char pad00[0x1c8];
	void* Lock;
	BSTextureIndex_Index* rIndex;
};

void BSTextureIndex_Index_CursorWithEntry_ctor();
void BSReadWriteLock_LockForRead(void*);

BSTextureIndex_Index_Reader* BSTextureIndex_Index_Reader_ctor(BSTextureIndex_Index_Reader* apThis, BSTextureIndex_Index* arIndex)
{
	BSTextureIndex_Index_CursorWithEntry_ctor();
	apThis->Lock = &arIndex->RWLock;
	BSReadWriteLock_LockForRead(&arIndex->RWLock);
	apThis->rIndex = arIndex;
	return apThis;
}
}   // namespace ns_BSTextureIndex_Index_Reader_ctor

// @f4 0x141cb2b80  bsmain/BSTextureStreamer.cpp:988
namespace ns_BSTextureStreamer_TextureRequest_ctor {
// src: PC_PDB_2019 0x141cb2b80
class BSFixedString { public: BSFixedString(); const char* data; };
extern long BSTextureStreamer_GlobalReqID;
namespace BSTextureStreamer {
struct Chunk {
    void* data;
    void* stream;
    unsigned size;
    Chunk() : data(0),stream(0),size(0) {}
};
struct NativeDesc {
    void* texture;
    unsigned format;
    unsigned short width, headerSize;
    void* stream;
    Chunk chunks[4];
    BSFixedString name;
    NativeDesc() : texture(0),format(0),width(0),headerSize(0),stream(0) { headerSize=24; }
};
template<class T> struct ResourceHandle { T* pEntry; ResourceHandle() : pEntry(0) {} };
template<class T> struct NiPointer { T* m_pObject; NiPointer() : m_pObject(0) {} };
class NiTexture;
struct TextureRequest {
    NativeDesc Desc;
    unsigned uiUncompressedSizesA[4];
    uintptr_t uiParentAndBlack;
    TextureRequest* pLeft;
    TextureRequest* pRight;
    TextureRequest** ppRoot;
    TextureRequest* pNext;
    TextureRequest* pAuxBatchLink;
    ResourceHandle<NiTexture> Handle;
    NiPointer<NiTexture> spTexture;
    BSFixedString Name;
    volatile unsigned* puiUserTag;
    void* pInputBuffer;
    unsigned uiMinLODOrSlice, uiPriority, uiReqID, uiTotalLoadSize;
    volatile unsigned uiIoTag;
    unsigned uiIoTagValue;
    unsigned short usFirstDesiredChunk, usLastDesiredChunk;
    unsigned eType;
    bool bForceSRGB, bAllowDegrade, bEscalated, bQueueAllocated, bNeedTagSignal, bDegradeInProgress;
    TextureRequest(bool abQueueAllocated);
};
TextureRequest::TextureRequest(bool abQueueAllocated)
    : uiParentAndBlack(0),pLeft(0),pRight(0),ppRoot(0),pNext(0),pAuxBatchLink(0),Handle(),spTexture(),
    pInputBuffer(0),uiMinLODOrSlice(0),uiPriority(0),uiReqID(_InterlockedExchangeAdd(&BSTextureStreamer_GlobalReqID,1)),
    uiTotalLoadSize(0),uiIoTag(0),uiIoTagValue(0),bForceSRGB(false),bAllowDegrade(true),bEscalated(false),
    bQueueAllocated(abQueueAllocated),bNeedTagSignal(true),bDegradeInProgress(false) {}
}
}   // namespace ns_BSTextureStreamer_TextureRequest_ctor

// @f4 0x141cb2c90  bsmain/BSTextureStreamer.cpp:1097
namespace ns_BSTextureStreamer_Manager_UpdateContext_ctor {
extern "C" void BSTextureStreamer_LocalHeap_ctor(void* self);
extern "C" void* BSTextureStreamer_TextureModifyBatch_vftable;

struct UpdateContext {
    uint64_t Heap_pMemoryBase;
    uint64_t Heap_pFreeList;
    uint64_t unk10;
    void* vtable18;
    uint64_t WaitQueue_pHead;
    void* WaitQueue_ppTail;
    void* vtable30;
    uint64_t RescheduleQueue_pHead;
    void* RescheduleQueue_ppTail;
};

extern "C" UpdateContext* BSTextureStreamer_Manager_UpdateContext_ctor(UpdateContext* self)
{
    BSTextureStreamer_LocalHeap_ctor(self);
    uint8_t* base = reinterpret_cast<uint8_t*>(self);
    void* p20 = base + 0x20;
    self->WaitQueue_ppTail = p20;
    *reinterpret_cast<void**>(p20) = nullptr;
    void* p38 = base + 0x38;
    self->vtable18 = &BSTextureStreamer_TextureModifyBatch_vftable;
    *reinterpret_cast<void**>(p38) = nullptr;
    self->RescheduleQueue_ppTail = p38;
    self->vtable30 = &BSTextureStreamer_TextureModifyBatch_vftable;
    return self;
}
}   // namespace ns_BSTextureStreamer_Manager_UpdateContext_ctor

// @f4 0x141cb2cd0  bsmain/bstextureindex.h:105
namespace ns_BSTextureIndex_Index_Writer_ctor {
struct BSTextureIndex_Index;
struct BSTextureIndex_Index_Writer;


struct BSTextureIndex_Index
{
	char pad00[0xc58];
	BSReadWriteLock RWLock;
};

struct BSTextureIndex_Index_Writer
{
	char pad00[0x1c8];
	void* Lock;
	BSTextureIndex_Index* rIndex;
};

void BSTextureIndex_Index_CursorWithEntry_ctor();
void BSReadWriteLock_LockForWrite(void*);

BSTextureIndex_Index_Writer* BSTextureIndex_Index_Writer_ctor(BSTextureIndex_Index_Writer* apThis, BSTextureIndex_Index* arIndex)
{
	BSTextureIndex_Index_CursorWithEntry_ctor();
	apThis->Lock = &arIndex->RWLock;
	BSReadWriteLock_LockForWrite(&arIndex->RWLock);
	apThis->rIndex = arIndex;
	return apThis;
}
}   // namespace ns_BSTextureIndex_Index_Writer_ctor

// @f4 0x141cb2d40  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_Stream {
struct RefCountedNode
{
    void* dispatch;
    uint32_t unk08;
    uint32_t refState;
};

struct BSTArray
{
    BSTArrayHeapAllocator allocator;
    uint32_t iSize;
};

void BSTArrayBase_dtor(void* obj);
void BSTArrayHeapAllocator_dtor(void* obj);

void BSTArray_dtor_Stream(BSTArray* owner)
{
    RefCountedNode** slot = (RefCountedNode**)owner->allocator.data;
    if (slot != 0)
    {
        uint32_t n = owner->iSize;
        for (uint32_t i = 0; i < n; ++i)
        {
            RefCountedNode* node = *slot;
            if (node != 0)
            {
                uint32_t observed = node->refState;
                uint32_t desired;
                uint32_t previous;
                do
                {
                    previous = observed;
                    desired = previous - 0x1000;
                    observed = _InterlockedCompareExchange((long*)&node->refState, desired, previous);
                } while (observed != previous);

                if ((desired & 0xfffff000) == 0)
                {
                    void** vtable = (void**)node->dispatch;
                    ((void (*)(RefCountedNode*, int))vtable[0])(node, 1);
                }
            }
            ++slot;
        }
        owner->allocator.Deallocate();
        owner->iSize = 0;
    }
    BSTArrayBase_dtor(&owner->iSize);
    BSTArrayHeapAllocator_dtor(owner);
}
}   // namespace ns_BSTArray_dtor_Stream

// @f4 0x141cb2dd0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_BSTextureStreamer {
struct QueueElem;
extern void BSTextureStreamer_TextureRequest_dtor(QueueElem* elem);
struct QueueElem {
    uint64_t payload[34];
    ~QueueElem() {
        BSTextureStreamer_TextureRequest_dtor(this);
    }
};

struct BSTObjectArena_Page {
    QueueElem cBuffer[512];
    BSTObjectArena_Page* pNext;
};

struct BSTObjectArena {
    BSTObjectArena_Page* pHead;
    BSTObjectArena_Page** ppTail;
    BSTObjectArena_Page* pCurr;
    BSTObjectArena_Page* pAvail;
    QueueElem* pCurrAddPos;
    QueueElem* pCurrHeadPos;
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

// src: reasoned name (destroy object-destructed paged queue entries and release all pages)
void DestroyPagedQueue(BSTObjectArena* q) {
    while (q->Size != 0) {
        q->pCurrHeadPos->~QueueElem();
        ++q->pCurrHeadPos;
        if (q->pCurrHeadPos >= q->pHead->cBuffer + 512) {
            q->ReleaseHeadPage(true);
        }
        --q->Size;
    }
    while (q->pHead != 0) {
        q->ReleaseHeadPage(true);
    }
    q->pCurr = 0;
    q->pCurrAddPos = 0;
    q->pCurrHeadPos = 0;
    q->ppTail = &q->pHead;
    while (q->pAvail != 0) {
        BSTObjectArena_Page* next = q->pAvail->pNext;
        BSTObjectArenaHeapAlloc_Deallocate(q, q->pAvail);
        q->pAvail = next;
    }
}
}   // namespace ns_BSTObjectArena_dtor_BSTextureStreamer

// @f4 0x141cb2f20  bsmain/bstextureindex.h:215
namespace ns_BSTextureIndex_Index_dtor {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned __int64 NameTable_pTableA;
	char pad10[0x10];
	Member20_Object k20;
};

void BSTArray_dtor_Stream(void*);
void BSTSmallIndexScatterTableUtil_DeleteTable(unsigned __int64);

void BSTextureIndex_Index_dtor(Object* apThis)
{
	BSTArray_dtor_Stream(&apThis->k20);
	BSTSmallIndexScatterTableUtil_DeleteTable(apThis->NameTable_pTableA);
}
}   // namespace ns_BSTextureIndex_Index_dtor

// @f4 0x141cb2f50
namespace ns_BSTLocklessQueue_ObjMultiProdCons_dtor_BSTextureStreamer {
extern "C" void BSTextureStreamer_TextureRequest_dtor(void* self);

extern "C" void BSTLocklessQueue_ObjMultiProdCons_dtor_BSTextureStreamer(void* self)
{
    uint8_t* p = static_cast<uint8_t*>(self) + 0x88000;
    int count = 0x7FF;
    do {
        p -= 0x110;
        BSTextureStreamer_TextureRequest_dtor(p);
        --count;
    } while (count >= 0);
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_dtor_BSTextureStreamer

// @f4 0x141cb2f90
namespace ns_BSTLocklessQueue_ObjQueueBase_dtor_TextureEscalateRequest {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BSTextureDB;

extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* entry);               // ReleaseEntryAction
extern void BSResource_EntryQueue_Push_NiTexture(void* bucket, void* entry); // EntryQueue::Push

struct TextureEscalateRequest {
    void* entry;
};

struct ObjQueueBase {
    TextureEscalateRequest ObjectA[32];
};

struct ReleaseBucket {
    char data[24];
};

struct EntryDbSingleton {
    char pad[0x22700];
    ReleaseBucket buckets[64];
    volatile unsigned int uiStep;
};

// Destroys the escalation-request queue, returning pending entries to the
// texture database's release queue.
// Real name: BSTLocklessQueue::ObjQueueBase<...>::~ObjQueueBase  // src: PDB 1.10.155
void BSTLocklessQueue_ObjQueueBase_dtor_TextureEscalateRequest(ObjQueueBase* self)
{
    TextureEscalateRequest* cursor = self->ObjectA + 32;
    for (int i = 31; i >= 0; --i) {
        TextureEscalateRequest* slot = --cursor;
        void* entry = slot->entry;
        if (entry != nullptr) {
            EntryDbSingleton* db = (EntryDbSingleton*)BSTSingletonSDMBase_pinstanceS_BSTextureDB;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry)) {
                unsigned int uiIndex = db->uiStep + 63;
                uiIndex &= 0x3F;
                ReleaseBucket* bucket = &db->buckets[uiIndex];
                BSResource_EntryQueue_Push_NiTexture(bucket, entry);
            }
        }
    }
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_dtor_TextureEscalateRequest

// @f4 0x141cb3010
namespace ns_BSTLocklessQueue_ObjQueueBase_dtor_TextureRequest {
extern "C" void BSTextureStreamer_TextureRequest_dtor(void* self);

extern "C" void BSTLocklessQueue_ObjQueueBase_dtor_TextureRequest(void* self)
{
    uint8_t* p = static_cast<uint8_t*>(self) + 0x88000;
    int count = 0x7FF;
    do {
        p -= 0x110;
        BSTextureStreamer_TextureRequest_dtor(p);
        --count;
    } while (count >= 0);
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_dtor_TextureRequest

// @f4 0x141cb3520  bsmain/bstextureindex.h:127
namespace ns_BSTextureIndex_Index_Reader_dtor {

void BSReadWriteLock_UnlockRead(void* object);

struct BSBTreeFile_BPTree_Cursor_PageEntry
{
    uint8_t unknown000[8];
    uint64_t uiPageIndex;
};

struct BSTextureIndex_Index_Reader
{
    BSBTreeFile_BPTree_Cursor_PageEntry PageA[16];
    uint32_t uiPosA[16];
    uint32_t uiDepth;
    uint8_t unknown144[0x7c];
    BSFixedString E_StreamName;
    void* Lock;
};

void BSTextureIndex_Index_Reader_dtor(BSTextureIndex_Index_Reader* object)
{
    uint32_t count = object->uiDepth;
    if (count != 0)
    {
        uint32_t index = count - 1;
        do
        {
            object->PageA[index].uiPageIndex = 0;
            object->uiPosA[index] = 0;
        } while (index-- != 0);
        object->uiDepth = 0;
    }
    void* link = object->Lock;
    if (link != NULL)
        BSReadWriteLock_UnlockRead(link);
    object->E_StreamName.~BSFixedString();
}
}   // namespace ns_BSTextureIndex_Index_Reader_dtor

// @f4 0x141cb35a0
namespace ns_BSTextureStreamer_TextureEscalateRequest_dtor {
extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode* apEntry);
extern "C" void BSResource_EntryQueue_Push_NiTexture(void* apQueue, EntryNode* apEntry);

struct QueueSlot {
    EntryNode* pHead;
    EntryNode** ppTail;
    uint64_t uiLock;

    void Push(EntryNode* apEntry) {
        BSResource_EntryQueue_Push_NiTexture(this, apEntry);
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

extern "C" EntryDBMgr* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

struct BSTextureStreamer_TextureEscalateRequest {
    EntryNode* pEntry;
    ~BSTextureStreamer_TextureEscalateRequest();
};

// src: PC_PDB_2019 0x141cb35a0
BSTextureStreamer_TextureEscalateRequest::~BSTextureStreamer_TextureEscalateRequest() {
    EntryNode* entry = pEntry;
    if (entry) {
        EntryDBMgr* db = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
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

struct TextureModifyBatchNoLimit
{
	void** pVtable;
	char pad08[0x10];
	Member18 k18;
};
void BSTObjectArena_dtor_BSTextureStreamer(void* apThis);
extern void* BSTextureStreamer_TextureModifyBatch_vftable[];

void BSTextureStreamer_TextureModifyBatchNoLimit_dtor(TextureModifyBatchNoLimit* apThis)
{
	BSTObjectArena_dtor_BSTextureStreamer(&apThis->k18);
	apThis->pVtable = BSTextureStreamer_TextureModifyBatch_vftable;
}
}   // namespace ns_BSTextureStreamer_TextureModifyBatchNoLimit_dtor

// @f4 0x141cb36f0  bsmain/bstextureindex.h:107
namespace ns_BSTextureIndex_Index_Writer_dtor {

void BSReadWriteLock_UnlockWrite(void* object);

struct BSBTreeFile_BPTree_Cursor_PageEntry
{
    uint8_t unknown000[8];
    uint64_t uiPageIndex;
};

struct BSTextureIndex_Index_Writer
{
    BSBTreeFile_BPTree_Cursor_PageEntry PageA[16];
    uint32_t uiPosA[16];
    uint32_t uiDepth;
    uint8_t unknown144[0x7c];
    BSFixedString E_StreamName;
    void* Lock;
};

void BSTextureIndex_Index_Writer_dtor(BSTextureIndex_Index_Writer* object)
{
    uint32_t count = object->uiDepth;
    if (count != 0)
    {
        uint32_t index = count - 1;
        do
        {
            object->PageA[index].uiPageIndex = 0;
            object->uiPosA[index] = 0;
        } while (index-- != 0);
        object->uiDepth = 0;
    }
    void* link = object->Lock;
    if (link != NULL)
        BSReadWriteLock_UnlockWrite(link);
    object->E_StreamName.~BSFixedString();
}
}   // namespace ns_BSTextureIndex_Index_Writer_dtor

// @f4 0x141cb3770  bsmain/bstexturestreamertypes.h:139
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
struct BSTextureStreamer_NativeDesc_BSGraphics_TextureHeader
{
    uint32_t ID_uiFile;        // +0x00
    uint32_t ID_uiExt;        // +0x04
    uint32_t ID_uiDir;        // +0x08
    uint8_t  ucDataFileIndex;        // +0x0c
    uint8_t  ucChunkCount;         // +0x0d
    uint16_t usChunkOffset;        // +0x0e
    uint8_t  field10[8];    // +0x10
    uint8_t  ChunkA[0x60];   // +0x18
    void*    StreamName;           // +0x78
};

extern "C" void* BSFixedString_operator_assign(void* dest, const void* source);

// Copies one record, including its inline element array.  src: reasoned name
BSTextureStreamer_NativeDesc_BSGraphics_TextureHeader* BSTextureStreamer_NativeDesc_BSGraphics_TextureHeader_operator_assign(BSTextureStreamer_NativeDesc_BSGraphics_TextureHeader* self, const BSTextureStreamer_NativeDesc_BSGraphics_TextureHeader* arRhs)
{
    self->ID_uiDir = arRhs->ID_uiDir;

    uint64_t packed = ((uint64_t)arRhs->ID_uiExt << 32) | arRhs->ID_uiFile;
    self->ID_uiFile = (uint32_t)packed;
    self->ID_uiExt = (uint32_t)(packed >> 32);

    self->ucDataFileIndex = arRhs->ucDataFileIndex;
    self->ucChunkCount = arRhs->ucChunkCount;
    self->usChunkOffset = arRhs->usChunkOffset;
    *(uint64_t*)self->field10 = *(const uint64_t*)arRhs->field10;
    self->field10[7] = 0;

    BSFixedString_operator_assign(&self->StreamName, &arRhs->StreamName);

    Entry* destEntry = (Entry*)((char*)self + self->usChunkOffset);
    const Entry* srcEntry = (const Entry*)((const char*)arRhs + arRhs->usChunkOffset);
    uint32_t count = arRhs->ucChunkCount;
    for (uint32_t i = 0; i < count; ++i)
    {
        *destEntry++ = *srcEntry++;
    }

    return self;
}
}   // namespace ns_BSTextureStreamer_NativeDesc_BSGraphics_TextureHeader_operator_assign

// @f4 0x141cb39f0  bscore/bstset.h:155
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_b4ccce7b_operator_call {
uint64_t BSBTreeFile_BPTree_CursorGoto_BSTextureStreamer(uint64_t, uint64_t, uint64_t);
uint64_t BSBTreeFile_BPTree_CursorRemoveAt_BSTextureStreamer(uint64_t, uint64_t, uint64_t);

uint32_t BSTSetBase_SetForEachConstShimFunctor_lambda_b4ccce7b_operator_call(uint64_t self, uint64_t akKey)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1 + 0x10);
    const uint64_t callResult1 = BSBTreeFile_BPTree_CursorGoto_BSTextureStreamer((value2 + 0x999f8), value3, akKey);
    if (static_cast<uint8_t>(callResult1) == 0) {
        return BSContainer::Continue;
    }
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value1);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value1 + 0x8);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value1 + 0x10);
    BSBTreeFile_BPTree_CursorRemoveAt_BSTextureStreamer((value5 + 0x999f8), value7, value6);
    return BSContainer::Continue;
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
#ifdef __clang__   // Visual C++ makes this function by itself; it calls the constructor with its default argument
void TextureRequest_ctor(void* request, bool forceSRGB) __asm__("??0TextureRequest@BSTextureStreamer@ns_BSTextureStreamer_TextureRequest_default_ctor_closure@@QEAA@_N@Z");
void TextureRequest_default_ctor_closure(void* request) __asm__("??_FTextureRequest@BSTextureStreamer@ns_BSTextureStreamer_TextureRequest_default_ctor_closure@@QEAAXXZ");
void TextureRequest_default_ctor_closure(void* request) { TextureRequest_ctor(request, true); }
#endif
}   // namespace ns_BSTextureStreamer_TextureRequest_default_ctor_closure

// @f4 0x141cb3b40
namespace ns_BSTSmartPointer_scalar_deleting_dtor_Stream {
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
            uiCurrent = _InterlockedCompareExchange(&m_uiFlags, (long)uiNew, (long)uiExpected);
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

void* BSTSmartPointer_scalar_deleting_dtor_Stream(StreamPointer* pPointer, unsigned int uiFlags)
{
    pPointer->~StreamPointer();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(pPointer, false);
    return pPointer;
}
}   // namespace ns_BSTSmartPointer_scalar_deleting_dtor_Stream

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

// @f4 0x141cb3d30
namespace ns_BSTextureStreamer_TextureModifyBatchNoLimit_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member18
{
	char data[0x8];
};

struct TextureModifyBatchNoLimit
{
	void** pVtable;
	char pad08[0x10];
	Member18 k18;
};
void BSTObjectArena_dtor_BSTextureStreamer(void* apThis);
extern void* BSTextureStreamer_TextureModifyBatch_vftable[];

TextureModifyBatchNoLimit* BSTextureStreamer_TextureModifyBatchNoLimit_scalar_deleting_dtor(TextureModifyBatchNoLimit* apThis, unsigned int auiFlags)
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

// @f4 0x141cb3ed0  bscore/bstlocklessqueue.h:218
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_TextureEscalateRequest {
struct QueueItem;

struct RingCursor
{
    __declspec(align(128)) volatile long index;
};

struct BSTLocklessQueue_PtrMultiProdCons
{
    QueueItem* QueueA[64];
    uint8_t counterSeparation[128];
    RingCursor consumed;
    RingCursor published;
    RingCursor reserved;
};

extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t milliseconds);

void BSTLocklessQueue_PtrMultiProdCons_Add_TextureEscalateRequest(BSTLocklessQueue_PtrMultiProdCons* queue, QueueItem* apElement)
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
    queue->QueueA[position] = apElement;
    unsigned int j = queue->published.index;
    uint32_t slot = j & 0x3f;
    while (queue->QueueA[slot] && queue->published.index != queue->reserved.index &&
           _InterlockedCompareExchange(&queue->published.index, j + 1, j) == j)
    {
        j = queue->published.index;
        slot = j & 0x3f;
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_TextureEscalateRequest

// @f4 0x141cb3f90  bscore/bstlocklessqueue.h:218
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_TextureRequest {
struct BSTLocklessQueue_PtrMultiProdCons {
    void* QueueA[0x1000];
    volatile long uiQueueStart;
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
    volatile long uiQueueFetched;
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
    volatile long uiQueueEnd;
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
    volatile long uiQueueAlloced;

    void BSTLocklessQueue_PtrMultiProdCons_Add_TextureRequest(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void BSTLocklessQueue_PtrMultiProdCons::BSTLocklessQueue_PtrMultiProdCons_Add_TextureRequest(void* apElement) {
    unsigned int i;
    for (i = uiQueueAlloced; ; i = uiQueueAlloced) {
        if (((uiQueueFetched ^ (i + 1)) & 0xfff) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&uiQueueAlloced, i + 1, i) == i) {
            break;
        }
    }
    QueueA[i & 0xfff] = apElement;
    unsigned int j = uiQueueEnd;
    if (QueueA[j & 0xfff]) {
        do {
            if (uiQueueEnd == uiQueueAlloced) {
                break;
            }
            if (_InterlockedCompareExchange(&uiQueueEnd, j + 1, j) != j) {
                break;
            }
            j = uiQueueEnd;
        } while (QueueA[j & 0xfff]);
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_TextureRequest

// @f4 0x141cb4060  bsmain/bstextureindex.h:194
namespace ns_BSTextureIndex_Index_AddDataFile {
struct Stream { void* vtable; };
struct FileID
{
	unsigned int unk00;
	unsigned int unk04;
};
struct ID : FileID
{
	unsigned int uiDir;
};
struct ArrayBase
{
	void* pData;
	unsigned int unk08;
	unsigned int unk0C;
};
struct StreamArray : ArrayBase
{
};
struct Index
{
	unsigned char NameTable[32];
	StreamArray DataFileA;
	unsigned int DataFileA_iSize;
	unsigned char pad34[4];
	ID DataFileNameIDA[256];
    void AddDataFile(const SmartPtr* arspStream, const ID* aNameID, unsigned int aDataFileIndex);
};

void BSTArray_Add_Stream(StreamArray* a_array, const SmartPtr* a_stream);
SmartPtr* BSTSmartPointer_operator_assign_BSResource_TESDataHandler(SmartPtr* a_this, const SmartPtr* a_other);

// src: PC_PDB_2019 0x141cb4060
void Index::AddDataFile(const SmartPtr* arspStream,
	const ID* aNameID, unsigned int aDataFileIndex)
{
	if (aDataFileIndex == DataFileA_iSize)
	{
		BSTArray_Add_Stream(&DataFileA, arspStream);
		ID& dst = DataFileNameIDA[aDataFileIndex];
		dst.uiDir = aNameID->uiDir;
		unsigned long long packed = ((unsigned long long)aNameID->unk04 << 32) | aNameID->unk00;
		*&dst.unk00 = (unsigned int)packed;
		*&dst.unk04 = (unsigned int)(packed >> 32);
	}
	else
	{
		SmartPtr* dataFiles = (SmartPtr*)DataFileA.pData;
		BSTSmartPointer_operator_assign_BSResource_TESDataHandler(dataFiles + aDataFileIndex, arspStream);
	}
}
}   // namespace ns_BSTextureIndex_Index_AddDataFile

// @f4 0x141cb4150  bsmain/BSTextureStreamer.cpp:3335
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BSTextureStreamer_TextureModifyBatchNoLimit_AllocRequest {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

class NiTexture : public NiRefObject {
};



namespace BSTextureStreamer {
    struct TextureModifyBatchNoLimit;
}

template <class T, class TAlloc, unsigned int N>
class BSTObjectArena : public TAlloc {
    friend struct BSTextureStreamer::TextureModifyBatchNoLimit;

public:
    struct Page {
        T cBuffer[N];
        Page* pNext;
    };

    void RemoveHeadPage(Page* pPage, Page*& rpNextPage, bool bDeallocate) {
        Page* pNext = rpNextPage;
        if (pPage == pCurr) {
            pCurrAddPos = NULL;
            pCurrHeadPos = NULL;
            ppTail = &pHead;
            pCurr = NULL;
        } else {
            pCurrHeadPos = pNext->cBuffer;
        }
        if (bDeallocate) {
            TAlloc::Deallocate(pPage);
            pHead = pNext;
        } else {
            rpNextPage = pAvail;
            pAvail = pHead;
            pHead = pNext;
        }
    }

    __forceinline void Clear(bool bDeallocate) {
        if (Size != 0) {
            do {
                pCurrHeadPos->~T();
                Page* pPage = pHead;
                ++pCurrHeadPos;
                if (pCurrHeadPos >= pPage->cBuffer + N) {
                    RemoveHeadPage(pPage, pPage->pNext, bDeallocate);
                }
            } while (--Size != 0);
        }
        while (pHead != NULL) {
            Page* pNext = pHead->pNext;
            if (pHead == pCurr) {
                pCurrAddPos = NULL;
                pCurrHeadPos = NULL;
                ppTail = &pHead;
                pCurr = NULL;
            } else {
                pCurrHeadPos = (T*)pNext;
            }
            pHead->pNext = pAvail;
            pAvail = pHead;
            pHead = pNext;
        }
        ppTail = &pHead;
        pCurr = NULL;
        pCurrAddPos = NULL;
        pCurrHeadPos = NULL;
        if (bDeallocate) {
            while (pAvail) {
                Page* pNext = pAvail->pNext;
                TAlloc::Deallocate(pAvail);
                pAvail = pNext;
            }
        }
    }

private:
    void* Reserve();

public:
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    T* pCurrAddPos;
    T* pCurrHeadPos;
    unsigned int Size;
};

namespace BSTextureDB {
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase {};

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* pEntry);
    };

    template <class T, class TArgs>
    class Entry : public EntryBase {
    };

    template <class T>
    class EntryQueue {
    public:
        void Push(T* pEntry);
        uint64_t queueWords[3];
    };

    template <class TTraits, class TDB>
    struct EntryDBTraits {
        struct CArgs {};
    };

    template <class TTraits>
    class EntryDB {
    public:
        typedef Entry<NiPointer<NiTexture>, typename EntryDBTraits<TTraits, EntryDB<TTraits> >::CArgs> EntryType;

        enum { kQueueCount = 64 };

        void Release(EntryType* pEntry) {
            if (EntryDBBaseUtil::ReleaseEntryAction(pEntry)) {
                unsigned int uiIndex = uiActiveQueue + 63;
                uiIndex &= 0x3F;
                ReleaseQueues[uiIndex].Push(pEntry);
            }
        }

        EntryQueue<EntryType>& GetReleaseQueue(const unsigned int& ruiIndex) {
            return ReleaseQueues[ruiIndex];
        }

        uint8_t baseStorage[0x22700];
        EntryQueue<EntryType> ReleaseQueues[64];
        volatile unsigned int uiActiveQueue;
    };

    template <class TEntry, class TDB>
    class RHandleType {
    public:
        ~RHandleType();
        TEntry* pEntry;
    };
}

extern BSResource::EntryDB<BSTextureDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

namespace BSResource {
    template <class TEntry, class TDB>
    inline RHandleType<TEntry, TDB>::~RHandleType() {
        if (pEntry) {
            BSTSingletonSDMBase_pinstanceS_BSTextureDB->Release(pEntry);
        }
    }
}

namespace BSGraphics {
    struct TextureHeader {
        uint8_t headerStorage[0x78];
    };
}

namespace BSTextureStreamer {
    enum TextureRequestType {
        TRT_LOAD = 0
    };

    template <class T>
    struct NativeDesc {
        T Header;
        BSFixedString Name;
    };

    struct TextureRequest {
        TextureRequest(bool bEscalated) throw();   // Q14: no-throw keeps the placement-new tail call
        __forceinline ~TextureRequest() throw() {}   // Q14: no-throw keeps the inlined arena destruction free of an exception frame

        NativeDesc<BSGraphics::TextureHeader> Desc;
        unsigned int uiUncompressedSizesA[4];
        unsigned __int64 uiParentAndBlack;
        TextureRequest* pLeft;
        TextureRequest* pRight;
        TextureRequest** ppRoot;
        TextureRequest* pNext;
        TextureRequest* pAuxBatchLink;
        BSResource::RHandleType<
            BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,
            BSResource::EntryDB<BSTextureDB::DBTraits>
        > Handle;
        NiPointer<NiTexture> spTexture;
        BSFixedString Name;
        volatile unsigned int* puiUserTag;
        void* pInputBuffer;
        unsigned int uiMinLODOrSlice;
        unsigned int uiPriority;
        unsigned int uiReqID;
        unsigned int uiTotalLoadSize;
        volatile unsigned int uiIoTag;
        unsigned int uiIoTagValue;
        unsigned short usFirstDesiredChunk;
        unsigned short usLastDesiredChunk;
        TextureRequestType eType;
        bool bForceSRGB;
        bool bAllowDegrade;
        bool bEscalated;
        bool bQueueAllocated;
        bool bNeedTagSignal;
        bool bDegradeInProgress;
    };

    struct TextureModifyBatch {
        virtual ~TextureModifyBatch();
        uint64_t batchMembers[2];
    };

    struct TextureModifyBatchNoLimit : public TextureModifyBatch {
    private:
        virtual TextureRequest* AllocRequest();

    public:
        BSTObjectArena<TextureRequest, BSTObjectArenaHeapAlloc, 512> TextureRequestArena;
        TextureRequest* pAvailRequests;
        TextureRequest* pPendingDegradeRequests;
        bool bCleanupPassPending;
    };
}

// src: PC_PDB_2019 0x141cb4150
BSTextureStreamer::TextureRequest* BSTextureStreamer::TextureModifyBatchNoLimit::AllocRequest() {
    TextureRequest* pResult = NULL;
    if (bCleanupPassPending) {
        TextureRequest* pRequest = pPendingDegradeRequests;
        while (pRequest && !pRequest->bDegradeInProgress) {
            pPendingDegradeRequests = pRequest->pAuxBatchLink;
            pRequest->pAuxBatchLink = NULL;
            pRequest = pPendingDegradeRequests;
        }
        if (!pPendingDegradeRequests) {
            TextureRequestArena.Clear(false);
            pAvailRequests = NULL;
        }
        bCleanupPassPending = false;
    }

    if (pPendingDegradeRequests && !pPendingDegradeRequests->bDegradeInProgress) {
        pResult = pPendingDegradeRequests;
        pPendingDegradeRequests = pResult->pAuxBatchLink;
    } else if (pAvailRequests) {
        pResult = pAvailRequests;
        pAvailRequests = pResult->pAuxBatchLink;
    } else {
        void* pMem = TextureRequestArena.Reserve();
        if (pMem) {
            pResult = new (pMem) TextureRequest(false);
        }
    }
    return pResult;
}
}   // namespace ns_BSTextureStreamer_TextureModifyBatchNoLimit_AllocRequest
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x141cb4380  bsmain/BSTextureStreamer.cpp:875
namespace ns_BSTextureStreamer_LocalHeap_Allocate {
class BSTextureStreamer
{
public:
    // src: PC_PDB_2019 (BSTextureStreamer::LocalHeap, 24 bytes: a 32 MB block carved into 64-byte-aligned blocks)
    class LocalHeap
    {
    public:
        // A block header; free blocks are also nodes of the size tree and of a ring of blocks of the same size.
        // src: reasoned layout (the size keeps two flag bits on top: allocated and first of its size)
        struct FreeBlock
        {
            unsigned __int64 uiSize;   // 0x00
            FreeBlock* pPrevious;      // 0x08 the block before this one in memory
            FreeBlock* pLeft;          // 0x10
            FreeBlock* pRight;         // 0x18
            FreeBlock* ppRoot;        // 0x20
            FreeBlock* pLeftSibling;          // 0x28 ring of free blocks of the same size
            FreeBlock* pPrev;          // 0x30
        };

        void* Allocate(unsigned int auiSize);

    private:
        void RemoveFreeBlock(FreeBlock* apBlock);   // private in the map

    public:
        char* pMemoryBase;              // 0x00
        FreeBlock* pFreeList;           // 0x08 the root of the size tree
        unsigned int uiFreeBlocks;      // 0x10
        unsigned int uiAllocatedBlocks; // 0x14
    };
};

typedef BSTextureStreamer::LocalHeap::FreeBlock FreeBlock;

// BSTIntrusiveRBTree<FreeBlock,unsigned __int64,FreeBlockAccess>::Insert (no bound name in the symbol map): inserts the
// block, and returns in arpExisting the block of the same size already in the tree (or the block itself)
void BSTIntrusiveRBTree_Insert_LocalHeap(FreeBlock*& arpRoot, FreeBlock* apBlock, FreeBlock*& arpExisting);

// src: reasoned name (the best-fit search of the size tree: the smallest free block that is large enough)
// Q14: an inline helper (probably the tree's own lookup, name unknown); written in the body, the walk takes other registers
inline FreeBlock* FindBestFit(FreeBlock* apRoot, unsigned __int64 auiSize)
{
    const unsigned __int64 uiSizeMask = 0x3fffffffffffffffULL;
    // Q14: best, bestSize, then the walk pointer (another declaration order swaps rcx and rdx in the walk)
    FreeBlock* pBest = 0;
    unsigned __int64 uiBestSize = (unsigned __int64)-1;
    FreeBlock* pNode = apRoot;
    while (pNode)
    {
        if (uiBestSize == auiSize)
            break;
        unsigned __int64 uiNodeSize = pNode->uiSize & uiSizeMask;
        if (uiNodeSize >= auiSize && uiNodeSize < uiBestSize)
        {
            pBest = pNode;
            uiBestSize = uiNodeSize;
        }
        if (auiSize < uiNodeSize)
            pNode = pNode->pLeft;
        else if (auiSize > uiNodeSize)
            pNode = pNode->pRight;
    }
    return pBest;
}

// src: PC_PDB_2019 0x141cb4380
void* BSTextureStreamer::LocalHeap::Allocate(unsigned int auiSize)
{
    void* pResult = 0;
    auiSize += 0x3f;
    auiSize &= ~0x3fu;
    if (uiFreeBlocks != 0)
    {
        FreeBlock* pBlock = FindBestFit(pFreeList, auiSize);
        if (pBlock)
        {
            const unsigned __int64 uiSizeMask = 0x3fffffffffffffffULL;
            unsigned __int64 uicurrSize = pBlock->uiSize & uiSizeMask;
            unsigned __int64 uidiff = uicurrSize - auiSize;
            char* pMemory = reinterpret_cast<char*>(pBlock) + 0x10;
            RemoveFreeBlock(pBlock);

            if (uidiff >= 0x40)
            {
                FreeBlock* pRemainder = reinterpret_cast<FreeBlock*>(pMemory + auiSize);
                FreeBlock* pFollowing = 0;
                pRemainder->uiSize = uidiff - 0x10;
                pRemainder->pPrevious = pBlock;
                pBlock->uiSize = auiSize | 0x8000000000000000ULL;

                char* pRemainderEnd = reinterpret_cast<char*>(pRemainder) + (pRemainder->uiSize & uiSizeMask) + 0x10;
                char* pHeapEnd = pMemoryBase + 0x2000000;
                pFollowing = (pRemainderEnd < pHeapEnd) ? reinterpret_cast<FreeBlock*>(pRemainderEnd) : 0;
                if (pFollowing)
                    pFollowing->pPrevious = pRemainder;

                FreeBlock* pExisting = 0;
                BSTIntrusiveRBTree_Insert_LocalHeap(pFreeList, pRemainder, pExisting);
                FreeBlock* pInsertionPoint = pExisting;
                if (pInsertionPoint == pRemainder)
                {
                    pRemainder->pPrev = pRemainder;
                    pRemainder->pLeftSibling = pRemainder;
                    pRemainder->uiSize |= 0x4000000000000000ULL;
                }
                else
                {
                    pRemainder->pPrev = pInsertionPoint;
                    pRemainder->pLeftSibling = pInsertionPoint->pLeftSibling;
                    pInsertionPoint->pLeftSibling->pPrev = pRemainder;
                    pInsertionPoint->pLeftSibling = pRemainder;
                }
                ++uiFreeBlocks;
            }
            else
            {
                pBlock->uiSize = uicurrSize | 0x8000000000000000ULL;
            }

            ++uiAllocatedBlocks;
            pResult = pMemory;
        }
    }
    return pResult;
}
}   // namespace ns_BSTextureStreamer_LocalHeap_Allocate

// @f4 0x141cb4900  bscore/BSTObjectArena.h:554
// Position in a chunked buffer, paired with the buffer that owns it.
struct ChunkCursor
{
    ChunkCursor(char* position, void* owner) : position(position), owner(owner) {}

    char* position;
    void* owner;
};

// Reader over a chunked buffer; each pool block ends with a link to the next block.
struct ChunkReader
{
    void* pHead;        // 0x00
    uint64_t pad08;
    char* pCurr;         // 0x10
    uint64_t pad18;
    char* pCurrAddPos;        // 0x20
    char* pCurrHeadPos;      // 0x28

    char* StartPosition() const
    {
        char* position = pCurrAddPos;
        if (pCurr)
        {
            char** link = (char**)(pCurr + 0x22000);
            if (position >= (char*)link && *link)
                position = *link;
        }
        return position;
    }

    ChunkCursor BSTObjectArena_Begin_BSTextureStreamer() const;
};

// Returns the cursor for the current position; at the start it follows the block link when the start is past the end.
ChunkCursor ChunkReader::BSTObjectArena_Begin_BSTextureStreamer() const
{
    return pCurrHeadPos == pCurrAddPos ? ChunkCursor(StartPosition(), 0) : ChunkCursor(pHead ? pCurrHeadPos : 0, pHead);
}

// @f4 0x141cb49b0  bsmain/BSTextureStreamer.cpp:1341
namespace ns_BSTextureStreamer_Manager_CalculateTotalSrcSize {
namespace BSTextureStreamer
{
    struct ChunkInfo
    {
        uint32_t uiSrcSize;
        uint32_t unk04;
        uint32_t unk08;
        uint32_t unk0C;
        uint32_t unk10;
        uint32_t unk14;
    };

    struct NativeDesc
    {
        uint64_t unk00;
        uint8_t storage[6];
        uint16_t usChunkOffset;
        uint8_t unk10[0x70];

        const ChunkInfo* GetChunks() const
        {
            return reinterpret_cast<const ChunkInfo*>(storage + usChunkOffset);
        }
    };

    struct TextureRequest
    {
        NativeDesc Desc;
        uint32_t uiUncompressedSizesA[4];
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

    class Manager
    {
    public:
        static unsigned int CalculateTotalSrcSize(TextureRequest* apReq);
    };

    // src: PC_PDB_2019 0x141cb49b0
    unsigned int Manager::CalculateTotalSrcSize(TextureRequest* apReq)
    {
        unsigned int totalSize = 0;
        for (unsigned int curr = apReq->usFirstDesiredChunk, last = apReq->usLastDesiredChunk; curr <= last; ++curr)
        {
            totalSize += apReq->Desc.GetChunks()[curr].uiSrcSize;
        }
        apReq->uiTotalLoadSize = totalSize;
        return totalSize;
    }
}
}   // namespace ns_BSTextureStreamer_Manager_CalculateTotalSrcSize

// @f4 0x141cb4a90  bsresource/BSResourceEntryDB.h:1744
namespace ns_BSResource_EntryDB_BSTextureDB_DBTraits_Cancel {
struct BSResource_RHandleType {
    EntryNode* pEntry;
};

extern "C" int32_t BSResource_EntryDBBaseUtil_TryFailEntryAction(EntryNode* apEntry);
extern "C" void BSResource_EntryQueue_Push_NiTexture(void* apQueue, EntryNode* apEntry);
extern "C" void BSResource_RHandleType_operator_assign_TESDataHandler(BSResource_RHandleType* apHandle, EntryNode* apVal);

struct QueueSlot {
    EntryNode* pHead;
    EntryNode** ppTail;
    uint64_t uiLock;

    void Push(EntryNode* apEntry) {
        BSResource_EntryQueue_Push_NiTexture(this, apEntry);
    }
};

struct BSResource_EntryBucketQueue {
    QueueSlot Buckets[64];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode* apEntry) {
        uint32_t s = uiStep + (64U - 1U);
        Buckets[s & (64U - 1U)].Push(apEntry);
    }
};

struct EntryDB {
    uint64_t aHeader[17632];
    BSResource_EntryBucketQueue ReleaseQueue;

    void Cancel(BSResource_RHandleType& arHandle);
};

// src: PC_PDB_2019 0x141cb4a90
void EntryDB::Cancel(BSResource_RHandleType& arHandle) {
    EntryNode* pEntry = arHandle.pEntry;
    if (pEntry) {
        if (BSResource_EntryDBBaseUtil_TryFailEntryAction(pEntry) == BSResource::EntryDBBaseUtil_TryFailAction::TFA_RELEASE) {
            ReleaseQueue.Push(pEntry);
        }
        BSResource_RHandleType_operator_assign_TESDataHandler(&arHandle, 0);
    }
}
}   // namespace ns_BSResource_EntryDB_BSTextureDB_DBTraits_Cancel

// @f4 0x141cb4b00  bsmain/BSTextureStreamer.h:76
// Does nothing (an empty override or callback).
void BSTextureStreamer_TextureModifyBatch_Cleanup()
{
}

// @f4 0x141cb4b10  bsmain/BSTextureStreamer.cpp:3374
namespace ns_BSTextureStreamer_TextureModifyBatchNoLimit_Cleanup {
// src: PC_PDB_2019 0x141cb4b10

namespace BSTextureStreamer {

struct TextureRequest {
    uint8_t m_pad00[0xb8];
    TextureRequest* m_next; // +0xb8
    uint8_t m_padC0[0x4d];
    uint8_t m_flag;         // +0x10d
    uint8_t m_pad10e[2];

    ~TextureRequest();
};

struct Chunk {
    TextureRequest cBuffer[0x200]; // 0x22000 bytes
    Chunk* pNext;                 // +0x22000
};

struct RequestQueue {
    Chunk* pHead;           // +0x00
    Chunk** ppTail;      // +0x08
    Chunk* pCurr;           // +0x10
    Chunk* pAvail;       // +0x18
    TextureRequest* pCurrAddPos;   // +0x20
    TextureRequest* pCurrHeadPos; // +0x28
    uint32_t Size;        // +0x30
    uint32_t m_pad34;

    struct Iterator {
        TextureRequest* m_cur;
        Chunk* m_chunk;

        Iterator(TextureRequest* cur, Chunk* chunk) : m_cur(cur), m_chunk(chunk) {}
        Iterator(const Iterator& rhs) : m_cur(rhs.m_cur), m_chunk(rhs.m_chunk) {}

        void Next() {
            ++m_cur;
            if (m_cur >= &m_chunk->cBuffer[0x200]) {
                m_chunk = m_chunk->pNext;
                if (m_chunk) {
                    m_cur = &m_chunk->cBuffer[0];
                }
            }
        }
    };

    TextureRequest* End() const {
        TextureRequest* cur = pCurrAddPos;
        if (pCurr && cur >= &pCurr->cBuffer[0x200] && pCurr->pNext) {
            cur = &pCurr->pNext->cBuffer[0];
        }
        return cur;
    }

    Iterator Begin() const {
        return (pCurrHeadPos == pCurrAddPos)
            ? Iterator(End(), 0)
            : Iterator(pHead ? pCurrHeadPos : 0, pHead);
    }

    void PopFront() {
        pCurrHeadPos->~TextureRequest();
        Chunk* head = pHead;
        pCurrHeadPos += 1;
        if (pCurrHeadPos >= &head->cBuffer[0x200]) {
            Chunk* next = head->pNext;
            if (head == pCurr) {
                pCurrAddPos = 0;
                pCurrHeadPos = 0;
                ppTail = &pHead;
                pCurr = 0;
            } else {
                pCurrHeadPos = &next->cBuffer[0];
            }
            head->pNext = pAvail;
            Chunk* oldHead = pHead;
            pHead = next;
            pAvail = oldHead;
        }
        --Size;
    }
};

class TextureModifyBatchNoLimit {
public:
    uint8_t m_pad08[0x10];
    RequestQueue TextureRequestArena;    // +0x18
    TextureRequest* pAvailRequests; // +0x50
    TextureRequest* pPendingDegradeRequests; // +0x58
    bool bCleanupPassPending;            // +0x60

private:
    virtual void Cleanup();
};

void TextureModifyBatchNoLimit::Cleanup() {
    while (TextureRequestArena.Size != 0) {
        if (TextureRequestArena.pCurrHeadPos->m_flag != 0) {
            break;
        }
        TextureRequestArena.PopFront();
    }

    if (TextureRequestArena.Size != 0) {
        pPendingDegradeRequests = 0;
        pAvailRequests = 0;
        RequestQueue::Iterator it = TextureRequestArena.Begin();
        TextureRequest* end = TextureRequestArena.End();
        while (it.m_cur != end) {
            TextureRequest* req = it.m_cur;
            req->m_next = 0;
            TextureRequest** slot = (req->m_flag != 0) ? &pPendingDegradeRequests : &pAvailRequests;
            *slot = req;
            it.Next();
        }
        bCleanupPassPending = true;
    }
}

}
}   // namespace ns_BSTextureStreamer_TextureModifyBatchNoLimit_Cleanup

// @f4 0x141cb4c90  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_Stream {
namespace BSResource
{
class Stream
{
public:
    virtual void Destroy(uint32_t flags) throw();
    char pad08[4];
    volatile long refs;     // 0x0c
};
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer() throw()
    {
        T* s = pPtr;
        if (s)
        {
            long old = s->refs;
            long expected, desired;
            do
            {
                expected = old;
                desired = expected - 0x1000;
                old = _InterlockedCompareExchange(&s->refs, desired, expected);
            } while (old != expected);
            if ((desired & 0xfffff000) == 0)
                s->Destroy(1);
        }
    }
    T* pPtr;
};

template <class T, class Allocator>
class BSTArray : public Allocator
{
public:
    void Clear(bool abFreeMemory);

    BSTArrayBase base;                    // 0x10
};

// src: PC_PDB_2019 0x141cb4c90
template <>
void BSTArray<BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Clear(bool abFreeMemory)
{
    typedef BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> T;
    T* items = static_cast<T*>(this->data);
    if (items)
    {
        uint32_t size = base.size;
        if (size != 0)
        {
            uint64_t count = size;
            T* it = items;
            do
            {
                it->~T();
                ++it;
            } while (--count != 0);
        }
        if (abFreeMemory)
            this->Deallocate();
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_Stream

// @f4 0x141cb4d30  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_BSTextureStreamer {
struct QueueElem;
extern void BSTextureStreamer_TextureRequest_dtor(QueueElem* elem);
struct QueueElem {
    uint64_t payload[34];
    ~QueueElem() {
        BSTextureStreamer_TextureRequest_dtor(this);
    }
};

struct BSTObjectArena_Page {
    QueueElem cBuffer[512];
    BSTObjectArena_Page* pNext;
};

struct BSTObjectArena {
    BSTObjectArena_Page* pHead;
    BSTObjectArena_Page** ppTail;
    BSTObjectArena_Page* pCurr;
    BSTObjectArena_Page* pAvail;
    QueueElem* pCurrAddPos;
    QueueElem* pCurrHeadPos;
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

// src: reasoned name (clear object-destructed paged queue entries and optionally release page pool)
void ClearPagedQueue(BSTObjectArena* q, bool abFreeMemory) {
    while (q->Size != 0) {
        q->pCurrHeadPos->~QueueElem();
        ++q->pCurrHeadPos;
        if (q->pCurrHeadPos >= q->pHead->cBuffer + 512) {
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
            BSTObjectArena_Page* next = q->pAvail->pNext;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->pAvail);
            q->pAvail = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BSTextureStreamer

// @f4 0x141cb4e90  bscore/BSTSmallIndexScatterTable.h:226
namespace ns_BSTSmallIndexScatterTable_Clear_BSTextureIndex {
extern unsigned char BSTSmallIndexScatterTableUtil_uiInvalidTableA[];

void BSTSmallIndexScatterTableUtil_DeleteTable(unsigned char* pointer);
void BSTSmallIndexScatterTableUtil_InitializeToUnoccupied(unsigned char* pointer, int32_t count);

struct BSTSmallIndexScatterTable
{
    uint8_t unknown000[0x8];
    unsigned char* pTableA;
    int32_t uiSize;
    int32_t uiMask;
    int32_t uiAvail;
    int32_t uiLastFree;
};

void BSTSmallIndexScatterTable_Clear_BSTextureIndex(BSTSmallIndexScatterTable* object, bool abFreeMemory)
{
    unsigned char* pointer = object->pTableA;
    if (pointer == BSTSmallIndexScatterTableUtil_uiInvalidTableA)
        return;

    if (abFreeMemory)
    {
        BSTSmallIndexScatterTableUtil_DeleteTable(pointer);
        object->pTableA = BSTSmallIndexScatterTableUtil_uiInvalidTableA;
        object->uiMask = 1;
        object->uiSize = 2;
        object->uiAvail = 0;
        object->uiLastFree = 1;
        return;
    }

    BSTSmallIndexScatterTableUtil_InitializeToUnoccupied(pointer, object->uiSize);
    int32_t value = object->uiSize;
    object->uiAvail = value;
    object->uiLastFree = value - 1;
}
}   // namespace ns_BSTSmallIndexScatterTable_Clear_BSTextureIndex

// @f4 0x141cb4f00  bscore/bstlocklessqueue.h:202
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_TextureEscalateRequest {
// BSTLocklessQueue_PtrMultiProdCons_Clear_TextureEscalateRequest: clears the object's 0x200-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct BSTLocklessQueue_PtrMultiProdCons {
    void BSTLocklessQueue_PtrMultiProdCons_Clear_TextureEscalateRequest();

    uint64_t       QueueA[0x40];  // 0
    Bucket buckets[4];    // 200
};

void BSTLocklessQueue_PtrMultiProdCons::BSTLocklessQueue_PtrMultiProdCons_Clear_TextureEscalateRequest()
{
    memset(QueueA, 0, sizeof(QueueA));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_TextureEscalateRequest

// @f4 0x141cb4f40  bscore/bstlocklessqueue.h:202
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_TextureRequest {
// BSTLocklessQueue_PtrMultiProdCons_Clear_TextureRequest: clears the object's 0x8000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct BSTLocklessQueue_PtrMultiProdCons {
    void BSTLocklessQueue_PtrMultiProdCons_Clear_TextureRequest();

    uint64_t       QueueA[0x1000];  // 0
    Bucket buckets[4];    // 8000
};

void BSTLocklessQueue_PtrMultiProdCons::BSTLocklessQueue_PtrMultiProdCons_Clear_TextureRequest()
{
    memset(QueueA, 0, sizeof(QueueA));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_TextureRequest

// @f4 0x141cb4f80  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_BSTextureStreamer {
extern "C" void BSTextureStreamer_TextureRequest_dtor(void* self);
extern "C" void BSTObjectArena_RemoveHeadPage_BSTextureStreamer(void* self, uint8_t flag);

struct BSTObjectArena {
    uint64_t pHead;
    uint8_t unk08[0x20];
    uint64_t pCurrHeadPos;
    uint32_t Size;
};

extern "C" void BSTObjectArena_ClearFront_BSTextureStreamer(BSTObjectArena* self, uint8_t abFreeMemory)
{
    BSTextureStreamer_TextureRequest_dtor(reinterpret_cast<void*>(self->pCurrHeadPos));
    uint64_t base = self->pHead;
    self->pCurrHeadPos += 0x110;
    if (self->pCurrHeadPos >= base + 0x22000) {
        BSTObjectArena_RemoveHeadPage_BSTextureStreamer(self, abFreeMemory);
    }
    --self->Size;
}
}   // namespace ns_BSTObjectArena_ClearFront_BSTextureStreamer

// @f4 0x141cb5000  bsmain/BSTextureStreamer.cpp:1214
namespace ns_BSTextureStreamer_Manager_ConsumeRescheduleRequests {
namespace BSTextureStreamer
{
    struct TextureRequest;

    class LocalHeap
    {
        struct FreeBlock;
        void* arena;
        FreeBlock* freeBlockTree;
        uint32_t freeBlockCount;
    };

    struct TextureModifyBatch
    {
        virtual ~TextureModifyBatch();

        TextureRequest* pHead;
        TextureRequest** ppTail;

        void Reset()
        {
            ppTail = &pHead;
            *ppTail = nullptr;
        }
    };

    class Manager
    {
    public:
        struct UpdateContext
        {
            LocalHeap Heap;
            TextureModifyBatch WaitQueue;
            TextureModifyBatch RescheduleQueue;
        };

        void ConsumeRescheduleRequests(UpdateContext& context);
        void ScheduleList(TextureRequest** head);
    };

    // src: PC_PDB_2019 0x141cb5000
    void Manager::ConsumeRescheduleRequests(UpdateContext& arCtx)
    {
        ScheduleList(&arCtx.RescheduleQueue.pHead);
        arCtx.RescheduleQueue.Reset();
    }
}
}   // namespace ns_BSTextureStreamer_Manager_ConsumeRescheduleRequests

// @f4 0x141cb5030  bsmain/BSTextureStreamer.cpp:1221
namespace ns_BSTextureStreamer_Manager_ConsumeToSchedule {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

struct TextureEntry {
  char resourceState[0x18];
  TextureEntry *nextRelease;
};
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(TextureEntry *);
struct SafeSleep {
  unsigned count;
  SafeSleep() : count(0) {}
  void wait() {
    if (count < 10000) {
      ++count;
      Sleep(0);
    } else
      Sleep(1);
  }
};
struct QueueLock {
  volatile long value;
  void acquire() {
    SafeSleep backoff;
    while (_InterlockedCompareExchange(&value, 1, 0)) {
      backoff.wait();
    }
    _mm_mfence();
  }
  void release() {
    _mm_mfence();
    _InterlockedExchange(&value, 0);
  }
};
template <class Mutex> struct LockPolicy {
  static void acquire(Mutex &m) { m.acquire(); }
  static void release(Mutex &m) { m.release(); }
};
template <class Mutex, template <class> class Policy = LockPolicy>
struct AutoLock {
  Mutex *held;
  AutoLock(Mutex &m) : held(&m) { Policy<Mutex>::acquire(*held); }
  ~AutoLock() {
    if (held)
      Policy<Mutex>::release(*held);
  }
};
struct ReleaseQueue {
  QueueLock lock;
  TextureEntry *head;
  TextureEntry **tail;
  void append(TextureEntry *entry) {
    AutoLock<QueueLock> guard(lock);
    *tail = entry;
    tail = &entry->nextRelease;
  }
};
struct TextureDatabase {
  char entryStorage[0x22700];
  ReleaseQueue queues[64];
  volatile unsigned current;
  void enqueue(TextureEntry *entry, unsigned index) {
    queues[index % 64].append(entry);
  }
  void release(TextureEntry *entry) { enqueue(entry, current + 63); }
};
extern TextureDatabase *BSTSingletonSDMBase_pinstanceS_BSTextureDB;
struct TextureHandle {
  TextureEntry *entry;
  void clear() {
    TextureEntry *old = entry;
    if (old) {
      entry = 0;
      TextureDatabase *database = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
      if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(old))
        database->release(old);
    }
  }
};
namespace BSTextureStreamer {
struct TextureRequest {
  char Desc[128];
  unsigned uiUncompressedSizesA[4];
  uintptr_t uiParentAndBlack;
  TextureRequest *pLeft, *pRight, **ppRoot, *pNext, *pAuxBatchLink;
  TextureHandle Handle;
  void *spTexture;
  const char *Name;
  volatile unsigned *puiUserTag;
  void *pInputBuffer;
  unsigned uiMinLODOrSlice, uiPriority, uiReqID, uiTotalLoadSize;
  volatile unsigned uiIoTag;
  unsigned uiIoTagValue;
  unsigned short usFirstDesiredChunk, usLastDesiredChunk;
  int eType;
  bool bForceSRGB, bAllowDegrade, bEscalated, bQueueAllocated, bNeedTagSignal,
      bDegradeInProgress;

  unsigned __int64 key() const {
    return ((static_cast<unsigned __int64>(eType) << 28 | uiPriority) << 32) |
           uiReqID;
  }
  TextureRequest *parent() const {
    return reinterpret_cast<TextureRequest *>(uiParentAndBlack & ~uintptr_t(1));
  }
  static TextureRequest *successor(TextureRequest *child) {
    TextureRequest *next = 0;
    if (child) {
      if (child->pRight) {
        next = child->pRight;
        while (next->pLeft)
          next = next->pLeft;
      } else {
        TextureRequest *up = child->parent();
        while (up && !next) {
          if (up->pLeft == child)
            next = up;
          else {
            child = up;
            up = up->parent();
          }
        }
      }
    }
    return next;
  }
};
struct TextureEscalateRequest {
  TextureHandle Handle;
};

struct RequestQueues {
  TextureRequest requests[2048];
  char pending[0x8200], free[0x8200];
};
struct EscalationQueues {
  TextureEscalateRequest ObjectA[32];
  char Queued[0x400], Free[0x400];
};
struct Manager {
  struct UpdateContext {
    char streamState[0x20];
    TextureRequest *WaitQueue_pHead;
  };
  char threadState[0x80];
  RequestQueues RequestQueue;
  EscalationQueues EscalateQueue;
  void *pThreadZStream, *pThreadShadowBuffer;
  TextureRequest *pRootRequest, *pLowestRequest;
  void ConsumeToSchedule(UpdateContext &arCtx);
  void insert(TextureRequest *);
};
} // namespace BSTextureStreamer
using namespace BSTextureStreamer;
extern TextureRequest *BSTLocklessQueue_PtrMultiProdCons_Next_TextureRequest(void *);
extern void BSTIntrusiveRBTree_Insert_TextureRequest(TextureRequest *&, TextureRequest *,
                          TextureRequest *&);
extern void BSTextureStreamer_Manager_ScheduleList(Manager *, TextureRequest *&);
extern TextureEscalateRequest *BSTLocklessQueue_PtrMultiProdCons_Next_TextureEscalateRequest(void *);
extern void BSTIntrusiveRBTree_Remove_BSTextureStreamer(TextureRequest *);
extern void BSTLocklessQueue_PtrMultiProdCons_Add_TextureEscalateRequest(void *, TextureEscalateRequest *);
inline void Manager::insert(TextureRequest *request) {
  if (!pLowestRequest || request->key() < pLowestRequest->key())
    pLowestRequest = request;
  TextureRequest *inserted;
  BSTIntrusiveRBTree_Insert_TextureRequest(pRootRequest, request, inserted);
}

// src: PC_PDB_2019 0x141cb5030
void Manager::ConsumeToSchedule(UpdateContext &arCtx) {
  while (TextureRequest *request = BSTLocklessQueue_PtrMultiProdCons_Next_TextureRequest(RequestQueue.pending)) {
    insert(request);
    BSTextureStreamer_Manager_ScheduleList(this, request->pNext);
  }
  while (TextureEscalateRequest *escalation =
             BSTLocklessQueue_PtrMultiProdCons_Next_TextureEscalateRequest(EscalateQueue.Queued)) {
    bool found = false;
    TextureRequest *current = pLowestRequest;
    while (current && !found) {
      TextureRequest *next = TextureRequest::successor(current);
      found = current->Handle.entry == escalation->Handle.entry;
      if (found) {
        if (current == pLowestRequest)
          pLowestRequest = TextureRequest::successor(current);
        BSTIntrusiveRBTree_Remove_BSTextureStreamer(current);
        current->uiPriority = 0;
        insert(current);
        current->bEscalated = true;
      }
      current = next;
    }
    if (!found) {
      for (current = arCtx.WaitQueue_pHead; !found && current;
           current = current->pNext) {
        found = current->Handle.entry == escalation->Handle.entry;
        if (found) {
          current->uiPriority = 0;
          current->bEscalated = true;
        }
      }
    }
    escalation->Handle.clear();
    BSTLocklessQueue_PtrMultiProdCons_Add_TextureEscalateRequest(EscalateQueue.Free, escalation);
  }
}
}   // namespace ns_BSTextureStreamer_Manager_ConsumeToSchedule

// @f4 0x141cb53f0  bssystem/BSTBTreeFile.h:1271
bool BSBTreeFile_BPTree_CursorTrySiblingOverflow_BSTextureStreamer(uint64_t object, uint64_t source, uint64_t value, uint64_t context, uint32_t count, uint32_t flags);
void BSBTreeFile_BPTree_CursorInsertSplitNonRoot_BSTextureStreamer(uint64_t object, uint64_t source, uint64_t value, uint64_t context, uint32_t count, uint32_t flags);

void BSBTreeFile_BPTree_CursorBalancedInsert_BSTextureStreamer(uint64_t object, uint64_t arCursor, uint64_t apLeaf, uint64_t arEntry, uint32_t auiLeafPos, uint32_t auiParentIndex)
{
    if (!BSBTreeFile_BPTree_CursorTrySiblingOverflow_BSTextureStreamer(object, arCursor, apLeaf, arEntry, auiLeafPos, auiParentIndex))
        BSBTreeFile_BPTree_CursorInsertSplitNonRoot_BSTextureStreamer(object, arCursor, apLeaf, arEntry, auiLeafPos, auiParentIndex);
}

// @f4 0x141cb5480  bssystem/BSTBTreeFile.h:859
namespace ns_BSBTreeFile_BPTree_CursorGetAt_BSTextureStreamer {
// src: PC_PDB_2019 0x141cb5480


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

    __forceinline ID() {
        uiFile = 0;
        uiExt = 0;
        uiDir = 0;
    }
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

} // namespace BSResource

namespace BSBTreeFile {

class MemoryPager {
public:
    uint32_t uiPageSize;

    bool AllocatePage(void*& arpPage, uint64_t& aruiPageIndex);
    void DeallocatePage(void* apPage);

    template <class T>
    __forceinline bool AcquirePage(T*& arpPage, uint64_t auiPageIndex) {
        arpPage = reinterpret_cast<T*>(auiPageIndex);
        return true;
    }
};

} // namespace BSBTreeFile

namespace BSResource {
namespace Archive2 {
namespace Index {
class Pager : public BSBTreeFile::MemoryPager {};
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

    __forceinline CDXInfoKey() {
        HighBits = 0;
        LowBits = 0;
    }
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
namespace CDX { class Pager : public BSBTreeFile::MemoryPager {}; }
} // namespace BGSCombinedCellGeometryDB

namespace BSTextureArray {
class PagerType : public BSBTreeFile::MemoryPager {};
class MasterTexture;

struct Info {
    uint32_t uiWidth;
    uint32_t uiHeight;
    uint32_t uiFormat;
    uint32_t uiUserKey;

    __forceinline Info() {
        uiWidth = 0;
        uiHeight = 0;
        uiFormat = 0;
        uiUserKey = 0;
    }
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
class Pager : public BSBTreeFile::MemoryPager {};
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
class Pager : public BSBTreeFile::MemoryPager {};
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
    static __forceinline bool IsLeafPage(const void* apPage) {
        return (*reinterpret_cast<const uint32_t*>(static_cast<const char*>(apPage) + FooterOffset) & 0x80000000U) != 0;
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
    static bool TryInsertAt(InteriorNode* apNode, const Key& arKey, uint64_t auiPageIndex, uint32_t auiPos);
    static uint32_t QPosForKey(const InteriorNode* apNode, const Key& arKey);
    static void InsertSplit(InteriorNode* __restrict apDest, InteriorNode* __restrict apSrc, Key& arKeySplit, uint64_t auiPageIndex, uint32_t auiPos);
    static bool TryOverflowLeft(InteriorNode* __restrict apLeft, InteriorNode* __restrict apNode, const Key& arKey, uint64_t auiPageIndex, uint32_t auiPos, InteriorNode* __restrict apParent, uint32_t auiParentPos);
    static bool TryOverflowRight(InteriorNode* __restrict apRight, InteriorNode* __restrict apNode, const Key& arKey, uint64_t auiPageIndex, uint32_t auiPos, InteriorNode* __restrict apParent, uint32_t auiParentPos);
    static InteriorNode* Underflow(InteriorNode* __restrict apLeft, InteriorNode* __restrict apRight, InteriorNode* __restrict apNode, uint32_t auiNodePos, InteriorNode* __restrict apParent, uint32_t auiParentPos, uint32_t& aruiDirtyMask);
};

template <class Entry, class Key, uint32_t PAGE_SIZE>
struct PGFSEDL : PageBasics<Key, PAGE_SIZE> {
    typedef Entry EntryType;
    typedef Key KeyType;
    static const uint32_t PageSizeC = PAGE_SIZE;
    static const uint32_t MaxLeafEntries = ((PAGE_SIZE - sizeof(uint32_t)) / sizeof(Entry)) & ~1U;
    static const uint32_t HalfEntries = MaxLeafEntries / 2;

    struct LeafNode {
        Entry EntryA[MaxLeafEntries];
    };

    static __forceinline bool GetAt(const LeafNode* apNode, uint32_t auiPos, Entry& arEntry) {
        bool ok = auiPos < PageBasics<Key, PAGE_SIZE>::GetLeafCount(apNode);
        if (ok) {
            arEntry = apNode->EntryA[auiPos];
        }
        return ok;
    }
    static __forceinline bool RemoveAtInline(LeafNode* __restrict apNode, Entry& arPrev, uint32_t auiPos, uint32_t& aruiUnderflow) {
        uint32_t count = PageBasics<Key, PAGE_SIZE>::GetLeafCount(apNode);
        if (auiPos < count) {
            uint32_t newCount = count - 1;
            Entry* p = apNode->EntryA + auiPos;
            arPrev = *p;
            p->~Entry();
            uint32_t moveCount = newCount - auiPos;
            if (moveCount != 0) {
                size_t bytes = uint32_t(moveCount * uint32_t(sizeof(Entry)));
                memmove_s(p, bytes, p + 1, bytes);
            }
            PageBasics<Key, PAGE_SIZE>::SetLeafCount(apNode, newCount);
            aruiUnderflow = newCount < HalfEntries ? 1U : 0U;
            return true;
        }
        return false;
    }
    template <class Functor>
    static void ClearEach(LeafNode* apNode, Functor& arFunctor);
    static bool TryInsertAt(LeafNode* apNode, const Entry& arEntry, uint32_t auiPos);
    static bool TryReplaceAt(LeafNode* apNode, const Entry& arEntry, uint32_t auiPos, Entry& arPrevious);
    static bool TryRemoveAt(LeafNode* __restrict apNode, Entry& arPrev, uint32_t auiPos, uint32_t& aruiUnderflow);
    static bool Search(const LeafNode* apNode, const Key& arKey, uint32_t& aruiPos);
    static void InsertSplit(LeafNode* __restrict apDest, LeafNode* __restrict apSrc, const Entry& arEntry, uint32_t auiPos, Key& arKeySplit);
    static LeafNode* Underflow(LeafNode* __restrict apLeft, LeafNode* __restrict apRight, LeafNode* __restrict apNode, typename PageBasics<Key, PAGE_SIZE>::InteriorNode* __restrict apParent, uint32_t auiParentPos, uint32_t& aruiDirtyMask);
    static bool BalancedInsert(LeafNode* __restrict apLeft, LeafNode* __restrict apRight, LeafNode* __restrict apNode, const Entry& arEntry, uint32_t auiPos, typename PageBasics<Key, PAGE_SIZE>::InteriorNode* __restrict apParent, uint32_t auiParentPos, uint32_t& aruiDirtyFlags);
};

template <class Pager, class NodePolicy, uint32_t MAX_DEPTH>
class BPTree : public NodePolicy {
public:
    typedef typename NodePolicy::EntryType Entry;
    typedef typename NodePolicy::KeyType Key;
    typedef typename NodePolicy::LeafNode LeafNode;
    typedef typename NodePolicy::InteriorNode InteriorNode;

    class PagePtr {
    public:
        union {
            InteriorNode* pIN;
            LeafNode* pLN;
            void* pV;
        };
        __forceinline InteriorNode* GetInterior() const {
            return (*reinterpret_cast<const uint32_t*>(static_cast<const char*>(pV) + NodePolicy::FooterOffset) & 0x80000000U) ? nullptr : pIN;
        }
    };

    struct Cursor {
        struct PageEntry {
            PagePtr pPage;
            uint64_t uiPageIndex;
        };
        PageEntry PageA[MAX_DEPTH];
        uint32_t uiPosA[MAX_DEPTH];
        uint32_t uiDepth;
    };

    struct NOOPFunctor {
        template <class T>
        __forceinline void operator()(T&) {}
    };

    Pager* pFPol;
    PagePtr pRoot;
    uint64_t uiRootPageIndex;
    uint32_t uiActive;
    uint32_t uiDepth;

    bool CursorGetAt(const Cursor& arCursor, Entry& arEntry) const;
    bool CursorGoto(Cursor& arCursor, const Key& arKey) const;
    bool CursorInsertAt(Cursor& arCursor, const Entry& arEntry, Entry& arPrevious, bool abKeyFound);
    bool CursorNext(Cursor& arCursor, Entry& arEntry) const;
    bool CursorRemoveAt(Cursor& arCursor, Entry& arPrev);
    template <class Functor>
    void CursorClearEach(Cursor& arCursor, Functor& arFunctor);

private:
    void NewRoot(const Key& arKey, uint64_t auiRightPage);
    bool CursorBalancedInsert(Cursor& arCursor, LeafNode* apLeaf, const Entry& arEntry, uint32_t auiLeafPos, uint32_t auiParentIndex, BSIntToType<1>);
    bool CursorTrySiblingOverflow(const Cursor& arCursor, LeafNode* apLeaf, const Entry& arEntry, uint32_t auiLeafPos, uint32_t auiParentIndex) const;
    bool CursorInsertSplitNonRoot(Cursor& arCursor, LeafNode* apLeaf, const Entry& arEntry, uint32_t auiLeafPos, uint32_t auiParentIndex);
    bool CursorUnderflow(Cursor& arCursor, LeafNode* apLeaf, uint32_t auiParentIndex);
};

} // namespace BSBTreeFile

namespace BSBTreeFile {
template <>
bool BPTree<BSTextureStreamer::Pager, PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::CursorGetAt(const Cursor& arCursor, Entry& arEntry) const {
    if (arCursor.uiDepth == uiDepth) {
        uint32_t d = uiDepth - 1;
        LeafNode* pLeaf = arCursor.PageA[d].pPage.pLN;
        uint32_t pos = arCursor.uiPosA[d];
        if (GetAt(pLeaf, pos, arEntry)) {
            return true;
        }
    }
    return false;
}
}
}   // namespace ns_BSBTreeFile_BPTree_CursorGetAt_BSTextureStreamer

// @f4 0x141cb54e0  bsmain/bstextureindex.h:144
namespace ns_BSTextureIndex_Index_CursorGetAt {
namespace BSResource {
class Stream;
struct FileID {
    uint32_t file;
    uint32_t ext;
};
struct ID : FileID {
    uint32_t dir;
};
}

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
    T* ptr;
};
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

namespace BSGraphics {
struct TextureHeader {
    uint16_t height;
    uint16_t width;
    uint8_t mipCount;
    uint8_t format;
    uint8_t flags;
    uint8_t tileMode;
};
}

namespace BSTextureStreamer {
class Pager;
struct TextureDescHeader {
    BSResource::ID id;
    uint8_t dataFileIndex;
    uint8_t chunkCount;
    uint16_t chunkOffset;
};
struct ChunkDesc {
    uint64_t offset;
    uint32_t compressedSize;
    uint32_t uncompressedSize;
    uint16_t firstMip;
    uint16_t lastMip;
};
template <class Header> struct NativeDesc : TextureDescHeader {
    Header Info;
    ChunkDesc ChunkA[4];
    BSFixedString StreamName;

    const NativeDesc& operator=(const NativeDesc& other);
};
}

namespace BSBTreeFile {
template <class Entry, class Key, unsigned PageSize> struct PGFSEDL {
    typedef Entry EntryType;
    struct LeafNode {
        Entry entries[(PageSize - sizeof(uint32_t)) / sizeof(Entry)];
        uint8_t unused[(PageSize - sizeof(uint32_t)) % sizeof(Entry)];
        uint32_t countAndLeafFlag;
    };

    static bool GetAt(const LeafNode* leaf, uint32_t index, Entry& entry) {
        const bool inRange = index < (leaf->countAndLeafFlag & 0x7fffffffu);
        if (inRange) {
            entry = leaf->entries[index];
            return true;
        }
        return inRange;
    }
};

template <class Pager, class Format, unsigned MaxDepth> class BPTree {
    struct PageHandle {
        void* page;
        uint64_t id;
    };
    Pager* pFPol;
    PageHandle root;
    uint32_t uiActive;
    uint32_t uiDepth;

public:
    struct Cursor {
        PageHandle PageA[MaxDepth];
        uint32_t uiPosA[MaxDepth];
        uint32_t uiDepth;
    };

    bool CursorGetAt(const Cursor& cursor, typename Format::EntryType& entry) const {
        if (cursor.uiDepth != uiDepth)
            return false;
        const uint32_t level = uiDepth - 1;
        const typename Format::LeafNode* leaf = static_cast<const typename Format::LeafNode*>(cursor.PageA[level].page);
        return Format::GetAt(leaf, cursor.uiPosA[level], entry);
    }
};
}

namespace BSTextureIndex {
template <class Pager, class Header> class Index {
    typedef BSTextureStreamer::NativeDesc<Header> Entry;
    typedef BSBTreeFile::PGFSEDL<Entry, BSResource::ID, 4096> PageFormat;
    typedef BSBTreeFile::BPTree<Pager, PageFormat, 16> Tree;

    struct DataFileLookup {
        uint8_t allocatorStorage;
        uint32_t* buckets;
        uint32_t capacity;
        uint32_t mask;
        uint32_t freeCount;
        uint32_t lastFree;
    } NameTable;
    BSTArray<BSTSmartPointer<BSResource::Stream> > DataFileA;
    BSResource::ID DataFileNameIDA[256];
    Tree Tr;

public:
    class CursorWithEntry {
        friend class Index;
        typename Tree::Cursor cursor;
        Entry E;
    };
    bool CursorGetAt(CursorWithEntry& cursor) const;
};

typedef Index<BSTextureStreamer::Pager, BSGraphics::TextureHeader> TextureIndex;

// src: PC_PDB_2019 0x141cb54e0
template <> bool TextureIndex::CursorGetAt(CursorWithEntry& arCursor) const {
    return Tr.CursorGetAt(arCursor.cursor, arCursor.E);
}
}
}   // namespace ns_BSTextureIndex_Index_CursorGetAt

// @f4 0x141cb5540  bssystem/BSTBTreeFile.h:809
namespace ns_BSBTreeFile_BPTree_CursorGoto_BSTextureStreamer {
struct ResourceNode
{
    ResourceNode* const& Child(uint32_t index) const
    {
        const size_t childrenOffset = 0x990;
        const char* bytes = reinterpret_cast<const char*>(this);
        return reinterpret_cast<ResourceNode* const*>(bytes + childrenOffset)[index];
    }

    ResourceNode* Branch()
    {
        const size_t flagsOffset = 0xffc;
        const uint32_t leafFlag = 0x80000000;
        const char* bytes = reinterpret_cast<const char*>(this);
        return (*reinterpret_cast<const uint32_t*>(bytes + flagsOffset) & leafFlag) ? 0 : this;
    }
};

uint32_t BSBTreeFile_PageBasics_BSResource_ID_4096_QPosForKey(ResourceNode* node, const ResourceId& id);
bool BSBTreeFile_PGFSEDL_Search_BSTextureStreamer(ResourceNode* node, const ResourceId& id, uint32_t* index);

struct NodeCursor
{
    ResourceNode* node;
    ResourceNode* cached;
};

struct BSBTreeFile_BPTree_Cursor
{
    NodeCursor PageA[16];
    uint32_t uiPosA[16];
    uint32_t uiDepth;
};

struct BSBTreeFile_BPTree
{
    void* pFPol;
    NodeCursor root;
    uint32_t uiActive;
    uint32_t uiDepth;

    bool BSBTreeFile_BPTree_CursorGoto_BSTextureStreamer(BSBTreeFile_BPTree_Cursor& path, const ResourceId& id);
};

bool BSBTreeFile_BPTree::BSBTreeFile_BPTree_CursorGoto_BSTextureStreamer(BSBTreeFile_BPTree_Cursor& arCursor, const ResourceId& arKey)
{
    bool bresult = false;
    uint32_t depth = 0;
    if (arCursor.PageA[0].node != root.node)
    {
        arCursor.PageA[0].node = root.node;
        arCursor.PageA[0].cached = root.cached;
    }

    do
    {
        const uint32_t level = depth;
        ResourceNode* node = arCursor.PageA[level].node;
        ResourceNode* branch = node->Branch();
        if (branch)
        {
            const uint32_t index = BSBTreeFile_PageBasics_BSResource_ID_4096_QPosForKey(branch, arKey);
            ++depth;
            arCursor.uiPosA[level] = index;
            ResourceNode* const& child = branch->Child(index);
            if (arCursor.PageA[depth].cached != child)
            {
                arCursor.PageA[depth].node = child;
                arCursor.PageA[depth].cached = child;
            }
        }
        else
        {
            bresult = BSBTreeFile_PGFSEDL_Search_BSTextureStreamer(node, arKey, &arCursor.uiPosA[level]);
            ++depth;
        }
    } while (depth < uiDepth);

    arCursor.uiDepth = depth;
    return bresult;
}
}   // namespace ns_BSBTreeFile_BPTree_CursorGoto_BSTextureStreamer

// @f4 0x141cb5640  bsmain/bstextureindex.h:150
namespace ns_BSTextureIndex_Index_CursorInsert {
uint64_t BSBTreeFile_BPTree_CursorGoto_BSTextureStreamer(uint64_t);
uint64_t BSBTreeFile_BPTree_CursorInsertAt_BSTextureStreamer(uint64_t, uint64_t, uint64_t, uint64_t, uint8_t);

uint64_t BSTextureIndex_Index_CursorInsert(uint64_t self, uint64_t arWriter, uint64_t arEntry)
{
    const uint64_t callResult1 = BSBTreeFile_BPTree_CursorGoto_BSTextureStreamer(self + 0xc38);
    const uint64_t callResult2 = BSBTreeFile_BPTree_CursorInsertAt_BSTextureStreamer(self + 0xc38, arWriter, arEntry, arWriter + 0x148, static_cast<uint8_t>(callResult1));
    return callResult2;
}
}   // namespace ns_BSTextureIndex_Index_CursorInsert

// @f4 0x141cb5690  bssystem/BSTBTreeFile.h:1012
namespace ns_BSBTreeFile_BPTree_CursorInsertAt_BSTextureStreamer {
// Source: disassembly of 0x141cb5690 + PC_PDB_2019 class layouts (BPTree, Cursor, PagePtr, PGFSEDL LeafNode,
// NativeDesc, TextureDescHeader, TextureHeader, ChunkDesc, BSResource::ID/FileID, MemoryPager) and parameter names.


// Layouts below: PC_PDB_2019 (bsresourceid.h, bstexturestreamertypes.h, bstbtreefile.h, bstexturestreamer.cpp)
namespace BSResource {
struct FileID {
    FileID() : uiFile(0), uiExt(0) {}

    uint32_t uiFile;   // 0x0
    uint32_t uiExt;    // 0x4
};

struct ID : public FileID {
    ID() : uiDir(0) {}

    uint32_t uiDir;    // 0x8
};
}

namespace BSGraphics {
struct TextureHeader {
    union {
        uint64_t ui64;   // 0x0
        struct {
            uint16_t uiHeight;     // 0x0
            uint16_t uiWidth;      // 0x2
            uint8_t uiMipCount;    // 0x4
            uint8_t uiFormat;      // 0x5
            uint8_t uiFlags;       // 0x6
            uint8_t uiTilemode;    // 0x7
        };
    };
};
}

namespace BSTextureStreamer {
struct TextureDescHeader {
    BSResource::ID ID;          // 0x0
    uint8_t ucDataFileIndex;    // 0xc
    uint8_t ucChunkCount;       // 0xd
    uint16_t usChunkOffset;     // 0xe
};

// 24 bytes in the PDB; the last 4 bytes are left to alignment
struct ChunkDesc {
    uint64_t uiDataFileOffset;     // 0x00
    uint32_t uiSize;               // 0x08
    uint32_t uiUncompressedSize;   // 0x0c
    uint16_t usMipFirst;           // 0x10
    uint16_t usMipLast;            // 0x12
};

template <class T>
struct NativeDesc : public TextureDescHeader {
    const NativeDesc& operator=(const NativeDesc& arDesc);

    T Info;                     // 0x10
    ChunkDesc ChunkA[4];        // 0x18
    BSFixedString StreamName;   // 0x78
};
}

namespace BSBTreeFile {
class MemoryPager {
public:
    bool AllocatePage(void*& apPage, uint64_t& auiPageIndex);

    uint32_t uiPageSize;   // 0x00
};

template <class Value, unsigned int PageSize>
struct PageBasics {
    struct InteriorNode;
};

template <class Key, class Value, unsigned int PageSize>
struct PGFSEDL : public PageBasics<Value, PageSize> {
    struct LeafNode {
        Key EntryA[PageSize / sizeof(Key) - 2];   // 0x000
    };

    static bool TryInsertAt(LeafNode* apNode, const Key& akKey, uint32_t auiPos);
    static void InsertSplit(LeafNode* __restrict apNewNode, LeafNode* __restrict apNode, const Key& akKey, uint32_t auiPos, Value& akSplitKey);
};

template <class Pager, class Policy, unsigned int Depth>
class BPTree;
}

namespace BSTextureStreamer {
class Pager : public BSBTreeFile::MemoryPager {
};
}

namespace BSBTreeFile {
template <>
class BPTree<BSTextureStreamer::Pager, PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>
    : public PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096> {
public:
    class PagePtr {
    public:
        union {
            InteriorNode* pIN;
            LeafNode* pLN;
            void* pV;
        };
    };

    struct Cursor {
        struct PageEntry {
            PagePtr pPage;          // 0x00
            uint64_t uiPageIndex;   // 0x08
        };

        PageEntry PageA[16];        // 0x000
        uint32_t uiPosA[16];        // 0x100
        uint32_t uiDepth;           // 0x140
    };

    bool CursorInsertAt(Cursor& arCursor, const BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>& arEntry, BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>& arPrevious, bool abKeyFound);

private:
    bool CursorBalancedInsert(Cursor& arCursor, LeafNode* apNode, const BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>& arEntry, uint32_t auiPos, uint32_t auiLevel, BSIntToType<1>);
    void NewRoot(const BSResource::ID& akSplitKey, uint64_t auiPageIndex);

    BSTextureStreamer::Pager* pFPol;   // 0x00
    PagePtr pRoot;                     // 0x08
    uint64_t uiRootPageIndex;          // 0x10
    uint32_t uiActive;                 // 0x18
    uint32_t uiDepth;                  // 0x1c
};
}

// src: PC_PDB_2019 0x141cb5690
bool BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::CursorInsertAt(
    Cursor& arCursor, const BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>& arEntry, BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>& arPrevious, bool abKeyFound)
{
    bool bResult = false;
    if (arCursor.uiDepth == uiDepth) {
        uint32_t uicurr = arCursor.uiDepth - 1;
        PagePtr pleaf = arCursor.PageA[uicurr].pPage;
        uint32_t uipos = arCursor.uiPosA[uicurr];
        if (abKeyFound) {
            arPrevious = pleaf.pLN->EntryA[uipos];
            pleaf.pLN->EntryA[uipos] = arEntry;
            bResult = true;
        } else {
            bResult = TryInsertAt(pleaf.pLN, arEntry, uipos);
            if (!bResult) {
                if (uicurr) {
                    bResult = CursorBalancedInsert(arCursor, pleaf.pLN, arEntry, uipos, uicurr - 1, BSIntToType<1>());
                } else {
                    BSResource::ID keysplit;
                    uint64_t uinewPage = 0;
                    void* pNewPage = 0;
                    if (pFPol->AllocatePage(pNewPage, uinewPage)) {
                        InsertSplit(static_cast<LeafNode*>(pNewPage), pleaf.pLN, arEntry, uipos, keysplit);
                        NewRoot(keysplit, uinewPage);
                        bResult = true;
                    }
                }
            }
            if (bResult)
                ++uiActive;
        }
    }
    return bResult;
}
}   // namespace ns_BSBTreeFile_BPTree_CursorInsertAt_BSTextureStreamer

// @f4 0x141cb5810  bsmain/bstextureindex.h:148
namespace ns_BSTextureIndex_Index_CursorInsertAt {
struct Arg1;

struct Member148_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x148];
	Member148_Arg1 k148;
};

void BSBTreeFile_BPTree_CursorInsertAt_BSTextureStreamer(unsigned __int64, Arg1*, unsigned __int64, void*, unsigned char);

void BSTextureIndex_Index_CursorInsertAt(unsigned __int64 auiArg0, Arg1* arWriter, unsigned __int64 arEntry, unsigned char abKeyFound)
{
	BSBTreeFile_BPTree_CursorInsertAt_BSTextureStreamer(auiArg0 + 0xc38, arWriter, arEntry, &arWriter->k148, abKeyFound);
}
}   // namespace ns_BSTextureIndex_Index_CursorInsertAt

// @f4 0x141cb5840  bssystem/BSTBTreeFile.h:1339
namespace ns_BSBTreeFile_BPTree_CursorInsertSplitNonRoot_BSTextureStreamer {
namespace BSResource {
    // src: PC_PDB_2019, member names describe the three components of a resource key.
    struct ID {
        ID() : uiFile(0), uiExt(0), uiDir(0) {}

        unsigned int uiFile;
        unsigned int uiExt;
        unsigned int uiDir;
    };
}

namespace BSGraphics {
    struct TextureHeader;  // src: PC_PDB_2019
}

namespace BSTextureStreamer {
    template <class Header>
    struct NativeDesc;  // src: PC_PDB_2019
}

namespace BSBTreeFile {
    // src: PC_PDB_2019 0x141b59dd0
    class MemoryPager {
    public:
        bool AllocatePage(void*& apPage, uint64_t& auiPageIndex);
    };

    // src: PC_PDB_2019, node members describe the stored keys, child indices and entry count.
    template <class Key, unsigned int PageSize>
    struct PageBasics {
        enum { InteriorCapacity = (PageSize - sizeof(uint64_t) - 2 * sizeof(unsigned int)) /
                                  (sizeof(Key) + sizeof(uint64_t)) };

        struct InteriorNode {
            Key KeyA[InteriorCapacity];
            uint64_t ChildA[InteriorCapacity + 1];
            unsigned int uiPageMetadata;
            unsigned int uiCount;
        };

        // src: Reasoned name for shifting the entries at and after the insertion point.
        static void ShiftForInsert(InteriorNode* apNode, unsigned int auiPos, unsigned int auiCount)
        {
            const unsigned int shift = auiCount - auiPos;
            if (shift != 0) {
                const unsigned int keyBytes = static_cast<unsigned int>(shift * sizeof(Key));
                const unsigned int childBytes = static_cast<unsigned int>(shift * sizeof(uint64_t));
                Key* keys = apNode->KeyA + auiPos;
                memmove_s(keys + 1, keyBytes, keys, keyBytes);
                memmove_s(apNode->ChildA + auiPos + 2, childBytes,
                          apNode->ChildA + auiPos + 1, childBytes);
            }
        }

        // src: Reasoned name for inserting a separator without splitting the node.
        static bool TryInsert(InteriorNode* __restrict apNode, const Key& arKey,
                              uint64_t auiPageIndex, unsigned int auiPos)
        {
            const unsigned int count = apNode->uiCount;
            const bool hasRoom = count < InteriorCapacity;
            if (hasRoom) {
                ShiftForInsert(apNode, auiPos, count);
                struct KeySlot { Key* p; };
                KeySlot destination = { apNode->KeyA + auiPos };
                if (destination.p) {
                    new (destination.p) Key(arKey);
                }
                apNode->ChildA[auiPos + 1] = auiPageIndex;
                apNode->uiCount = count + 1;
            }
            return hasRoom;
        }

        static void InsertSplit(InteriorNode* __restrict apRight, InteriorNode* __restrict apLeft,
                                Key& arKey, uint64_t auiPageIndex, unsigned int auiPos);
        static bool TryOverflowRight(InteriorNode* __restrict apRight, InteriorNode* __restrict apNode,
                                     const Key& arKey, uint64_t auiPageIndex, unsigned int auiPos,
                                     InteriorNode* __restrict apParent, unsigned int auiParentPos);
        static bool TryOverflowLeft(InteriorNode* __restrict apLeft, InteriorNode* __restrict apNode,
                                    const Key& arKey, uint64_t auiPageIndex, unsigned int auiPos,
                                    InteriorNode* __restrict apParent, unsigned int auiParentPos);
    };

    // src: PC_PDB_2019 0x141cb79b0
    template <class Entry, class Key, unsigned int PageSize>
    struct PGFSEDL : PageBasics<Key, PageSize> {
        typedef Entry EntryType;
        typedef Key KeyType;
        typedef PageBasics<Key, PageSize> Basics;
        enum { PageBytes = PageSize };

        struct LeafNode;
        static void InsertSplit(LeafNode* __restrict apRight, LeafNode* __restrict apLeft,
                                const Entry& arEntry, unsigned int auiPos, Key& arKey);
    };
}

namespace BSTextureStreamer {
    class Pager : public BSBTreeFile::MemoryPager {};  // src: PC_PDB_2019
}

namespace BSBTreeFile {
    // src: PC_PDB_2019 0x141cb5840
    template <class Pager, class PagePolicy, unsigned int MaxDepth>
    class BPTree : public PagePolicy {
        typedef typename PagePolicy::Basics Basics;
        typedef typename Basics::InteriorNode InteriorNode;
        typedef typename PagePolicy::LeafNode LeafNode;
        typedef typename PagePolicy::EntryType Entry;
        typedef typename PagePolicy::KeyType Key;

        union PagePtr {
            void* pPage;
            LeafNode* pLeaf;
            InteriorNode* pInterior;
        };

        struct Cursor {
            struct PageEntry {
                PagePtr pPage;
                uint64_t uiPageIndex;
            };

            PageEntry PageA[MaxDepth];
            unsigned int uiPosA[MaxDepth];
            unsigned int uiDepth;
        };

        bool CursorInsertSplitNonRoot(Cursor& arCursor, LeafNode* apLeaf, const Entry& arEntry,
                                      unsigned int auiLeafPos, unsigned int auiParentIndex);

        // src: PC_PDB_2019 0x141cb80c0
        void NewRoot(const Key& arKey, uint64_t auiPageIndex)
        {
            uint64_t rootCopyIndex = 0;
            void* rootCopy = 0;
            if (pFPol->AllocatePage(rootCopy, rootCopyIndex)) {
                memcpy_s(rootCopy, PagePolicy::PageBytes, pRoot.pPage, PagePolicy::PageBytes);
                struct ChildHandle { uint64_t v; };
                PagePtr root = pRoot;
                ChildHandle oldRootPage = { rootCopyIndex };
                new (root.pInterior->KeyA) Key(arKey);
                root.pInterior->ChildA[0] = oldRootPage.v;
                root.pInterior->ChildA[1] = auiPageIndex;
                root.pInterior->uiCount = 1;
                ++uiDepth;
            }
        }

        Pager* pFPol;
        PagePtr pRoot;
        uint64_t uiRootPageIndex;
        unsigned int uiActive;
        unsigned int uiDepth;
    };

    // src: PC_PDB_2019 0x141cb5840
    template <class Pager, class PagePolicy, unsigned int MaxDepth>
    bool BPTree<Pager, PagePolicy, MaxDepth>::CursorInsertSplitNonRoot(
        Cursor& arCursor, LeafNode* apLeaf, const Entry& arEntry,
        unsigned int auiLeafPos, unsigned int auiParentIndex)
    {
        uint64_t uinewPage = 0;
        void* newLeaf = 0;
        if (pFPol->AllocatePage(newLeaf, uinewPage)) {
            Key keysplit;
            unsigned int level = auiParentIndex + 1;
            unsigned int uicurr = auiParentIndex;
            unsigned int pending = 1;
            uint64_t uiinsertPage = uinewPage;
            PagePolicy::InsertSplit(static_cast<LeafNode*>(newLeaf), apLeaf, arEntry, auiLeafPos, keysplit);

            for (;;) {
                InteriorNode* node = arCursor.PageA[uicurr].pPage.pInterior;
                const unsigned int pos = arCursor.uiPosA[uicurr];
                if (Basics::TryInsert(node, keysplit, uiinsertPage, pos)) {
                    pending = 0;
                } else {
                    if (uicurr != 0) {
                        const unsigned int parentIndex = uicurr - 1;
                        InteriorNode* pparent = arCursor.PageA[parentIndex].pPage.pInterior;
                        const unsigned int uiparentPos = arCursor.uiPosA[parentIndex];
                        if (uiparentPos + 1 <= pparent->uiCount &&
                            Basics::TryOverflowRight(
                                reinterpret_cast<InteriorNode*>(pparent->ChildA[uiparentPos + 1]),
                                node, keysplit, uiinsertPage, pos, pparent, uiparentPos)) {
                            pending = 0;
                        }
                        if (pending && uiparentPos != 0 &&
                            Basics::TryOverflowLeft(
                                reinterpret_cast<InteriorNode*>(pparent->ChildA[uiparentPos - 1]),
                                node, keysplit, uiinsertPage, pos, pparent, uiparentPos)) {
                            pending = 0;
                        }
                    }

                    if (pending) {
                        void* newInterior = 0;
                        if (pFPol->AllocatePage(newInterior, uinewPage)) {
                            Basics::InsertSplit(static_cast<InteriorNode*>(newInterior), node, keysplit, uiinsertPage, pos);
                            uiinsertPage = uinewPage;
                            level = uicurr;
                            --uicurr;
                        }
                    }
                }
                if (level == 0) {
                    break;
                }
                if (pending == 0) {
                    return true;
                }
            }

            if (pending) {
                NewRoot(keysplit, uiinsertPage);
            }
            return true;
        }
        return false;
    }

    typedef PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>
        TexturePagePolicy;

    template bool BPTree<BSTextureStreamer::Pager, TexturePagePolicy, 16>::CursorInsertSplitNonRoot(
        Cursor&, TexturePagePolicy::LeafNode*, const TexturePagePolicy::EntryType&,
        unsigned int, unsigned int);
}
}   // namespace ns_BSBTreeFile_BPTree_CursorInsertSplitNonRoot_BSTextureStreamer

// @f4 0x141cb5bb0  bssystem/BSTBTreeFile.h:1077
namespace ns_BSBTreeFile_BPTree_CursorRemoveAt_BSTextureStreamer {
// Source: disassembly of 0x141cb5bb0 (and of 0x141cbae70 for TryRemoveAt) + PDB facts: pdb_function names/params,
// pdb_class layouts of BPTree, Cursor, PageEntry, PGFSEDL LeafNode, NativeDesc, TextureDescHeader, TextureHeader,
// ChunkDesc, BSResource::ID / FileID (bstbtreefile.h, bstexturestreamertypes.h, bsgraphicsrenderer_win32.h)

namespace BSStringPool {
class Entry;
}


namespace BSResource {
struct FileID {
    unsigned int uiFile;   // 0x00
    unsigned int uiExt;    // 0x04
};

struct ID : public FileID {
    unsigned int uiDir;    // 0x08
};
}

namespace BSGraphics {
struct TextureHeader {
    union {
        unsigned __int64 ui64;          // 0x00
        struct {
            unsigned short uiHeight;    // 0x00
            unsigned short uiWidth;     // 0x02
            unsigned char uiMipCount;   // 0x04
            unsigned char uiFormat;     // 0x05
            unsigned char uiFlags;      // 0x06
            unsigned char uiTilemode;   // 0x07
        };
    };
};
}

namespace BSTextureStreamer {
struct ChunkDesc {
    unsigned __int64 uiDataFileOffset;   // 0x00
    unsigned int uiSize;                 // 0x08
    unsigned int uiUncompressedSize;     // 0x0c
    unsigned short usMipFirst;           // 0x10
    unsigned short usMipLast;            // 0x12
};

struct TextureDescHeader {
    BSResource::ID ID;                // 0x00
    unsigned char ucDataFileIndex;    // 0x0c
    unsigned char ucChunkCount;       // 0x0d
    unsigned short usChunkOffset;     // 0x0e
};

template <class T>
struct NativeDesc : public TextureDescHeader {
    const NativeDesc& operator=(const NativeDesc& arRHS);

    T Info;                     // 0x10
    ChunkDesc ChunkA[4];        // 0x18
    BSFixedString StreamName;   // 0x78
};
}

namespace BSBTreeFile {
class MemoryPager {
public:
    unsigned int uiPageSize;   // 0x00
};

template <class Key, unsigned int PageSize>
struct PageBasics {
};

template <class Value, class Key, unsigned int PageSize>
struct PGFSEDL : public PageBasics<Key, PageSize> {
    struct LeafNode {
        Value EntryA[PageSize / sizeof(Value) - 2];   // 0x000
    };

    // @f4-second-body 0x141cbae70
    // Q14: __forceinline, the game inlines this body here and keeps an out-of-line copy too
    static __forceinline bool TryRemoveAt(LeafNode* __restrict apNode, Value& arPrev, unsigned int auiPos, unsigned int& aruiUnderflow)
    {
        // a leaf page keeps its entry count in the page's last word, top bit set
        bool bResult = false;
        unsigned int uiCount = ((unsigned int*)apNode)[PageSize / 4 - 1] & 0x7FFFFFFF;
        if (auiPos < uiCount) {
            unsigned int uiNewCount = uiCount - 1;
            // Q14: the copy-out comes before the entry pointer local, which gives the game's register choice
            arPrev = apNode->EntryA[auiPos];
            Value* pEntry = &apNode->EntryA[auiPos];
            pEntry->~Value();
            unsigned int uiMove = uiNewCount - auiPos;
            if (uiMove) {
                memmove_s(pEntry, uiMove * (unsigned int)sizeof(Value), pEntry + 1, uiMove * (unsigned int)sizeof(Value));
            }
            ((unsigned int*)apNode)[PageSize / 4 - 1] = uiNewCount | 0x80000000;
            aruiUnderflow = uiNewCount < (PageSize / sizeof(Value) - 2) / 2;
            bResult = true;
        }
        return bResult;
    }
};

template <class Pager, class Policy, unsigned int Depth>
class BPTree : public Policy {
public:
    class PagePtr {
    public:
        union {
            typename Policy::LeafNode* pLN;
            void* pV;
        };
    };

    struct Cursor {
        struct PageEntry {
            PagePtr pPage;                    // 0x00
            unsigned __int64 uiPageIndex;     // 0x08
        };

        PageEntry PageA[Depth];   // 0x000
        unsigned int uiPosA[Depth];   // 0x100
        unsigned int uiDepth;     // 0x140
    };

    bool CursorRemoveAt(Cursor& arCursor, BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>& arPrev);

private:
    bool CursorUnderflow(Cursor& arCursor, typename Policy::LeafNode* apLeaf, unsigned int auiParentIndex);

    Pager* pFPol;                         // 0x00
    PagePtr pRoot;                        // 0x08
    unsigned __int64 uiRootPageIndex;     // 0x10
    unsigned int uiActive;                // 0x18
    unsigned int uiDepth;                 // 0x1c
};
}

namespace BSTextureStreamer {
class Pager : public BSBTreeFile::MemoryPager {
};
}

typedef BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16> TextureTree;  // src: reasoned (short name for the target tree instance, disasm 0x141cb5bb0)

// src: PC_PDB_2019 0x141cb5bb0
template <>
bool TextureTree::CursorRemoveAt(Cursor& arCursor, BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>& arPrev)
{
    bool bResult = false;
    if (arCursor.uiDepth == uiDepth) {
        unsigned int uicurr = arCursor.uiDepth - 1;
        unsigned int uiUnderflow = 0;
        PagePtr pleaf = arCursor.PageA[uicurr].pPage;
        bResult = TryRemoveAt(pleaf.pLN, arPrev, arCursor.uiPosA[uicurr], uiUnderflow);
        // Q14: compared with true, as the game's cmp against 1 shows
        if (bResult == true) {
            --uiActive;
            if (uiUnderflow) {
                if (uicurr) {
                    bResult = CursorUnderflow(arCursor, pleaf.pLN, uicurr - 1);
                } else if (!(((unsigned int*)pleaf.pLN)[4096 / 4 - 1] & 0x7FFFFFFF)) {
                    ((unsigned int*)pRoot.pLN)[4096 / 4 - 1] = 0x80000000;
                    uiDepth = 1;
                }
            }
        }
    }
    return bResult;
}
}   // namespace ns_BSBTreeFile_BPTree_CursorRemoveAt_BSTextureStreamer

// @f4 0x141cb5d00  bssystem/BSTBTreeFile.h:1296
namespace ns_BSBTreeFile_BPTree_CursorTrySiblingOverflow_BSTextureStreamer {
namespace BSResource
{
    struct ID
    {
        uint32_t uiFile;
        uint32_t uiExt;
        uint32_t uiDir;
    };

}

namespace BSGraphics
{
    struct TextureHeader;
}

namespace BSTextureStreamer
{
    class Pager;
    template <class T> struct NativeDesc;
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
            const BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>& arEntry,
            unsigned int auiLeafPos,
            unsigned int auiParentIndex) const;

        TPager* pFPol;
        PagePtr pRoot;
        uint64_t uiRootPageIndex;
        unsigned int uiActive;
        unsigned int uiDepth;
    };
}

// src: PC_PDB_2019 0x141cb5d00
template <>
bool BSBTreeFile::BPTree<
    BSTextureStreamer::Pager,
    BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>,
    16>::CursorTrySiblingOverflow(
    const Cursor& arCursor,
    LeafNode* apLeaf,
    const BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>& arEntry,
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
}   // namespace ns_BSBTreeFile_BPTree_CursorTrySiblingOverflow_BSTextureStreamer

// @f4 0x141cb5db0  bssystem/BSTBTreeFile.h:1426
namespace ns_BSBTreeFile_BPTree_CursorUnderflow_BSTextureStreamer {
namespace BSResource {
struct ID {
    unsigned int uiRaw;
    unsigned int unk04;
    unsigned int unk08;
};
}

namespace BSGraphics {
struct TextureHeader {
    unsigned int uiWidth;
    unsigned int uiHeight;
    unsigned int uiFormat;
    unsigned int uiMipLevels;
};
}

namespace BSTextureStreamer {
template <class T>
struct NativeDesc {
    T Header;
    void* pValue;
};
}

namespace BSBTreeFile {
class MemoryPager {
public:
    void DeallocatePage(void* apPage);
};

template <class TKey, unsigned int uiPageSize>
struct PageBasics {
    enum {
        kPageSize = uiPageSize,
        kKeyCount = (uiPageSize - 32) / (sizeof(TKey) + sizeof(unsigned __int64))
    };
    struct InteriorNode {
        TKey KeyA[kKeyCount];
        __declspec(align(16)) unsigned __int64 uiPageIndexA[kKeyCount + 1];
    };
    static unsigned int* QFlagsAddr(void* apPage)
    {
        return reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(apPage) + uiPageSize -
                                               sizeof(unsigned int));
    }
    static const unsigned int* QFlagsAddr(const void* apPage)
    {
        return reinterpret_cast<const unsigned int*>(reinterpret_cast<const unsigned char*>(apPage) +
                                                     uiPageSize - sizeof(unsigned int));
    }
    static unsigned int QActiveCount(const InteriorNode* apNode) { return *QFlagsAddr(apNode); }
    static void SetActiveCount(InteriorNode* apNode, unsigned int auiCount) { *QFlagsAddr(apNode) = auiCount; }
    static InteriorNode* Underflow(InteriorNode* __restrict apLeft, InteriorNode* __restrict apRight, InteriorNode* __restrict apNode,
                                   unsigned int auiPos, InteriorNode* __restrict apParent,
                                   unsigned int auiParentPos, unsigned int& aruiDirtyMask);
    static void ShiftLeft(InteriorNode* apNode, unsigned int auiStart, unsigned int auiEnd);
};

template <class TEntry, class TKey, unsigned int uiPageSize>
struct PGFSEDL : public PageBasics<TKey, uiPageSize> {
    typedef PageBasics<TKey, uiPageSize> TPageBasics;
    struct LeafNode {
        TEntry EntryA[(uiPageSize - 32) / sizeof(TEntry)];
    };
    static LeafNode* Underflow(LeafNode* __restrict apLeft, LeafNode* __restrict apRight, LeafNode* __restrict apNode,
                               typename TPageBasics::InteriorNode* __restrict apParent, unsigned int auiPos,
                               unsigned int& aruiDirtyMask);
};

template <class TFPol, class TPolicy, int iMaxDepth>
class BPTree : public TPolicy {
public:
    class PagePtr {
    public:
        PagePtr() : pV(0) {}
        PagePtr(void* apPage) : pV(apPage) {}
        PagePtr(typename TPolicy::LeafNode* apLeafNode) : pLN(apLeafNode) {}
        PagePtr(typename TPolicy::TPageBasics::InteriorNode* apInteriorNode) : pIN(apInteriorNode) {}
        ~PagePtr() {}
        operator typename TPolicy::TPageBasics::InteriorNode*() const { return pIN; }
        operator const typename TPolicy::TPageBasics::InteriorNode*() const { return pIN; }
        operator typename TPolicy::LeafNode*() const { return pLN; }
        operator const typename TPolicy::LeafNode*() const { return pLN; }
        operator void*() const { return pV; }
        operator const void*() const { return pV; }
        operator bool() const { return pV != 0; }
        bool operator!() const { return pV == 0; }
        const PagePtr& operator=(void* apPage) { pV = apPage; return *this; }
        const PagePtr& operator=(typename TPolicy::LeafNode* apLeafNode) { pLN = apLeafNode; return *this; }
        const PagePtr& operator=(typename TPolicy::TPageBasics::InteriorNode* apInteriorNode)
        {
            pIN = apInteriorNode;
            return *this;
        }
        bool operator==(const typename TPolicy::LeafNode* apLeafNode) const { return pLN == apLeafNode; }
        bool operator==(const typename TPolicy::TPageBasics::InteriorNode* apInteriorNode) const
        {
            return pIN == apInteriorNode;
        }
        bool operator==(const void* apPage) const { return pV == apPage; }
        bool operator==(const PagePtr& arPagePtr) const { return pV == arPagePtr.pV; }
        union {
            typename TPolicy::TPageBasics::InteriorNode* pIN;
            typename TPolicy::LeafNode* pLN;
            void* pV;
        };
    };

    struct Cursor {
        struct PageEntry {
            PagePtr pPage;
            union {
                unsigned __int64 uiPageIndex;
                struct {
                    unsigned int uiLow;
                    unsigned int uiHigh;
                };
            };
        };
        PageEntry PageA[iMaxDepth];
        unsigned int uiPosA[iMaxDepth];
        unsigned int uiDepth;
    };

private:
    bool GetLeftSibling(PagePtr& arpSibling, const typename TPolicy::TPageBasics::InteriorNode* apParent,
                        unsigned int auiPos) const
    {
        if (auiPos != 0) {
            arpSibling = reinterpret_cast<void*>(apParent->uiPageIndexA[auiPos - 1]);
            return true;
        }
        return false;
    }
    bool GetRightSibling(PagePtr& arpSibling, const typename TPolicy::TPageBasics::InteriorNode* apParent,
                         unsigned int auiPos) const
    {
        if (auiPos + 1 <= TPolicy::TPageBasics::QActiveCount(apParent)) {
            arpSibling = reinterpret_cast<void*>(apParent->uiPageIndexA[auiPos + 1]);
            return true;
        }
        return false;
    }
    unsigned int GetSiblings(PagePtr& arpLeft, PagePtr& arpRight,
                             const typename TPolicy::TPageBasics::InteriorNode* apParent,
                             unsigned int auiPos) const
    {
        return GetLeftSibling(arpLeft, apParent, auiPos) + GetRightSibling(arpRight, apParent, auiPos);
    }

    bool CursorUnderflow(Cursor& arCursor, typename TPolicy::LeafNode* apLeaf, unsigned int auiParentIndex);

public:
    TFPol* pFPol;
    PagePtr pRoot;
    unsigned __int64 uiRootPageIndex;
    unsigned int uiActive;
    unsigned int uiDepth;
};

// src: PC_PDB_2019 0x141cb5db0
template <class TFPol, class TPolicy, int iMaxDepth>
bool BPTree<TFPol, TPolicy, iMaxDepth>::CursorUnderflow(Cursor& arCursor, typename TPolicy::LeafNode* apLeaf,
                                                       unsigned int auiParentIndex)
{
    typedef typename TPolicy::TPageBasics TPageBasics;
    typedef typename TPageBasics::InteriorNode InteriorNode;

    PagePtr apNode = apLeaf;
    InteriorNode* pparent = arCursor.PageA[auiParentIndex].pPage;
    unsigned int uiChildPos;
    unsigned int uiPos = arCursor.uiPosA[auiParentIndex];
    PagePtr pleft;
    PagePtr pright;
    unsigned int uiSiblings = uiPos != 0 ? (pleft = reinterpret_cast<void*>(pparent->uiPageIndexA[uiPos - 1]), true) : false;
    uiSiblings += uiPos + 1 <= TPageBasics::QActiveCount(pparent)
                      ? (pright = reinterpret_cast<void*>(pparent->uiPageIndexA[uiPos + 1]), true)
                      : false;
    if (uiSiblings != 0) {
        unsigned int uidirtyMask;
        PagePtr pdel = TPolicy::Underflow(pleft, pright, apLeaf, pparent, uiPos, uidirtyMask);
        unsigned int uiParentPos = uiPos;
        unsigned int uiLevel = auiParentIndex + 1;
        unsigned int uidone = 0;

        do {
            if (!pdel)
                return true;

            uiChildPos = uiParentPos;
            if (pdel == apNode) {
                arCursor.PageA[uiLevel].pPage = (void*)0;
                arCursor.PageA[uiLevel].uiPageIndex = 0;
                arCursor.uiPosA[uiLevel] = 0xFFFFFFFF;
            } else if (pdel == pright) {
                uiChildPos = uiParentPos + 1;
            }

            pFPol->DeallocatePage(pdel);
            pleft = PagePtr();
            pright = PagePtr();
            apNode = pparent;

            if (auiParentIndex != 0) {
                if (TPageBasics::QActiveCount(pparent) > 102) {
                    unsigned int uiCount = TPageBasics::QActiveCount(pparent) - 1;
                    TPageBasics::ShiftLeft(pparent, uiChildPos - 1, uiCount);
                    TPageBasics::SetActiveCount(pparent, uiCount);
                    return true;
                }
                --auiParentIndex;
                uiParentPos = arCursor.uiPosA[auiParentIndex];
                pparent = arCursor.PageA[auiParentIndex].pPage;
                uiSiblings = uiParentPos != 0 ? (pleft = reinterpret_cast<void*>(pparent->uiPageIndexA[uiParentPos - 1]), true) : false;
                uiSiblings += uiParentPos + 1 <= TPageBasics::QActiveCount(pparent)
                                  ? (pright = reinterpret_cast<void*>(pparent->uiPageIndexA[uiParentPos + 1]), true)
                                  : false;
                if (uiSiblings != 0)
                    pdel = TPageBasics::Underflow(pleft, pright, apNode, uiChildPos,
                                                   pparent, uiParentPos, uidirtyMask);
                --uiLevel;
            } else {
                unsigned int uiCount = TPageBasics::QActiveCount(pparent);
                if (uiCount > 1) {
                    TPageBasics::ShiftLeft(pparent, uiChildPos - 1, uiCount - 1);
                    TPageBasics::SetActiveCount(pparent, uiCount - 1);
                } else {
                    PagePtr pnewRoot = reinterpret_cast<void*>(pparent->uiPageIndexA[0]);
                    memcpy_s(pRoot, 4096, pnewRoot, 4096);
                    pFPol->DeallocatePage(pnewRoot);
                    // Keep the null sibling available across the cursor shift (L0339).
                    pright = PagePtr();
                    uidone = 1;
                    unsigned int i = uiDepth - 1;
                    while (i > 1) {
                        unsigned int prev = i - 1;
                        arCursor.uiPosA[prev] = arCursor.uiPosA[i];
                        arCursor.PageA[prev].pPage = arCursor.PageA[i].pPage;
                        arCursor.PageA[prev].uiPageIndex = arCursor.PageA[i].uiPageIndex;
                        i = prev;
                    }
                    uiLevel = uiDepth - 1;
                    arCursor.PageA[uiLevel].pPage = (void*)0;
                    // L0236: clear both halves so VC2012 can share the zero before combining stores.
                    arCursor.PageA[uiLevel].uiLow = 0;
                    arCursor.PageA[uiLevel].uiHigh = 0;
                    arCursor.uiPosA[uiLevel] = 0xFFFFFFFF;
                    uiDepth = uiLevel;
                }
                pdel = pright;
            }
        } while (!uidone);
        return true;
    }
    return false;
}
}

namespace BSTextureStreamer {
class Pager : public BSBTreeFile::MemoryPager {};
}

template class BSBTreeFile::BPTree<BSTextureStreamer::Pager,
                                   BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>,
                                                        BSResource::ID, 4096>,
                                   16>;
}   // namespace ns_BSBTreeFile_BPTree_CursorUnderflow_BSTextureStreamer

// @f4 0x141cb60b0  bsmain/BSTextureStreamer.cpp:916
namespace ns_BSTextureStreamer_LocalHeap_Deallocate {
struct LocalHeap;
struct FreeBlock;

void BSTextureStreamer_LocalHeap_RemoveFreeBlock(LocalHeap* allocator, FreeBlock* block);
void BSTIntrusiveRBTree_Insert_LocalHeap(FreeBlock** root, FreeBlock* block, FreeBlock** existing);

struct LocalHeap
{
    uint8_t* pMemoryBase;
    FreeBlock* pFreeList;
    uint32_t uiFreeBlocks;
    uint32_t uiAllocatedBlocks;
    void Deallocate(uint8_t* memory);
};

struct FreeBlock
{
    uint64_t uiSizeFlags;
    FreeBlock* pPrev;
    uint8_t unk10[0x18];
    FreeBlock* pLeftSibling;
    FreeBlock* pRightSibling;
};

struct BlockPrefix
{
    uint64_t size;
    FreeBlock* previous;
};

static inline FreeBlock* NextBlock(LocalHeap* allocator, FreeBlock* block, uint64_t header)
{
    uint8_t* end = reinterpret_cast<uint8_t*>(block) + (header & 0x3fffffffffffffffULL) + 0x10;
    return end < allocator->pMemoryBase + 0x2000000 ? reinterpret_cast<FreeBlock*>(end) : 0;
}

// src: PC_PDB_2019 0x141cb60b0
void LocalHeap::Deallocate(uint8_t* apBuffer)
{
    BlockPrefix* prefix = reinterpret_cast<BlockPrefix*>(apBuffer - offsetof(FreeBlock, unk10));
    FreeBlock* block = reinterpret_cast<FreeBlock*>(prefix);
    FreeBlock* previous = prefix->previous;
    const uint64_t sizeMask = 0x3fffffffffffffffULL;
    const uint64_t allocatedBit = 0x8000000000000000ULL;

    while (previous != 0 && (previous->uiSizeFlags & allocatedBit) == 0)
    {
        BSTextureStreamer_LocalHeap_RemoveFreeBlock(this, previous);
        uint64_t mergedSize = (block->uiSizeFlags & sizeMask) + 0x10;
        previous->uiSizeFlags += mergedSize;
        block = previous;
        previous = block->pPrev;
    }

    uint64_t header = block->uiSizeFlags;
    FreeBlock* pnext = NextBlock(this, block, header);
    while (pnext != 0)
    {
        if ((pnext->uiSizeFlags & allocatedBit) != 0)
        {
            pnext->pPrev = block;
            break;
        }
        uint64_t followingSize = pnext->uiSizeFlags & sizeMask;
        block->uiSizeFlags = header + 0x10 + followingSize;
        BSTextureStreamer_LocalHeap_RemoveFreeBlock(this, pnext);
        header = block->uiSizeFlags;
        pnext = NextBlock(this, block, header);
    }

    block->uiSizeFlags &= 0x7fffffffffffffffULL;

    FreeBlock* treeRoot = 0;
    BSTIntrusiveRBTree_Insert_LocalHeap(&pFreeList, block, &treeRoot);
    FreeBlock* found = treeRoot;

    if (found == block)
    {
        block->pRightSibling = block;
        block->pLeftSibling = block;
        block->uiSizeFlags |= 0x4000000000000000ULL;
    }
    else
    {
        block->pRightSibling = found;
        block->pLeftSibling = found->pLeftSibling;
        found->pLeftSibling->pRightSibling = block;
        found->pLeftSibling = block;
    }

    ++uiFreeBlocks;
    --uiAllocatedBlocks;
}
}   // namespace ns_BSTextureStreamer_LocalHeap_Deallocate

// @f4 0x141cb6200  bsmain/BSTextureStreamer.cpp:1293
namespace ns_BSTextureStreamer_Manager_DecompressStreamedLoad {
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContextScope {
  unsigned previous;
  MemoryContextScope(unsigned context) throw() : previous(etMemContextS) {
    etMemContextS = context;
  }
  ~MemoryContextScope() throw() { etMemContextS = previous; }
};


extern void BSReadWriteLock_LockForRead(BSReadWriteLock *lock) throw();
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock *lock) throw();
template <class T> struct BSAutoLockReadLockPolicy {
  static void Lock(T &lock) throw() { BSReadWriteLock_LockForRead(&lock); }
  static void Unlock(T &lock) throw() { BSReadWriteLock_UnlockRead(&lock); }
};

namespace BSResource {
class Stream {
public:
  virtual ~Stream() throw();
  unsigned uiTotalSize;
  long uiFlags;
  void IncRef() throw() {
    long current = uiFlags;
    long expected;
    do {
      expected = current;
      current = _InterlockedCompareExchange(&uiFlags, expected + 0x1000, expected);
    } while (current != expected);
  }
  void DecRef() throw() {
    long current = uiFlags;
    long expected, updated;
    do {
      expected = current;
      updated = current - 0x1000;
      current = _InterlockedCompareExchange(&uiFlags, updated, expected);
    } while (current != expected);
    if ((updated & 0xfffff000) == 0)
      delete this;
  }
};
} // namespace BSResource
template <class T> class BSTSmartPointer {
public:
  T *pPtr;
  BSTSmartPointer() : pPtr(0) {}
  ~BSTSmartPointer() throw() {
    if (pPtr)
      pPtr->DecRef();
  }
  BSTSmartPointer &operator=(const BSTSmartPointer &rhs) throw() {
    T *old = pPtr;
    if (old != rhs.pPtr) {
      pPtr = rhs.pPtr;
      if (pPtr)
        pPtr->IncRef();
      if (old)
        old->DecRef();
    }
    return *this;
  }
  T *operator->() const { return pPtr; }
};

class NiTexture;

namespace BSTextureStreamer {
class StreamDetailI;
struct ChunkDesc {
  unsigned __int64 uiDataFileOffset;
  unsigned uiSize;
  char pad0c[0xc];
};
struct RequestDesc {
  char pad00[0xc];
  unsigned char ucDataFileIndex;
  unsigned char ucChunkCount;
  unsigned short usChunkOffset;
  char pad10[0x70];
};
struct TextureRequest {
  RequestDesc Desc;
  unsigned uiUncompressedSizesA[4];
  uintptr_t uiParentAndBlack;
  TextureRequest *pLeft, *pRight, **ppRoot, *pNext, *pAuxBatchLink;
  void *Handle;
  NiTexture *spTexture;
  const char *Name;
  volatile unsigned *puiUserTag;
  void *pInputBuffer;
  unsigned uiMinLODOrSlice, uiPriority, uiReqID, uiTotalLoadSize;
  volatile unsigned uiIoTag;
  unsigned uiIoTagValue;
  unsigned short usFirstDesiredChunk, usLastDesiredChunk;
  int eType;
  bool bForceSRGB, bAllowDegrade, bEscalated, bQueueAllocated, bNeedTagSignal,
      bDegradeInProgress;

  const ChunkDesc *GetChunks() const {
    return reinterpret_cast<const ChunkDesc *>(
        reinterpret_cast<const char *>(this) + Desc.usChunkOffset);
  }
};

struct InputStream {
  void *pInputBuffer;
  void *pad[3];
};

struct StreamedLoad {
  StreamDetailI *pStreamDetail;
  const ChunkDesc *pChunkA;
  const unsigned *puiUncompressedSizesA;
  InputStream *pPreload;
  void *pRead;
  void *pEventFlag;
  void *pShadowBuffer;
  unsigned __int64 uiShadowBufferSize;
  unsigned uiChunkCount;
  unsigned uiCurrentChunk;
  unsigned uiCurrentMip;
  unsigned uiFirstAvailChunk;
  unsigned uiLastAvailChunk;
};
} // namespace BSTextureStreamer

class IRendererResourceManager {
public:
  virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
  virtual void CreateTriShapeRendererData(); virtual void CreateSubIndexTriShape(); virtual void IncRefTriShape(); virtual void DecRefTriShape();
  virtual void v08(); virtual void v09(); virtual void IncRefDynamicTriShape(); virtual void DecRefDynamicTriShape();
  virtual void ConvertBSTriShapeToBSDynamicTriShape(); virtual void ApplyMaterials(); virtual void SetTriShapeStreamDynamicFlags(); virtual void CreateParticleShape();
  virtual void IncRefParticleShape(); virtual void DecRefParticleShape(); virtual void CreateLineShape(); virtual void v19();
  virtual void v20(); virtual void v21(); virtual void IncRefLines(); virtual void DecRefLines();
  virtual void IncRefDynamicLines(); virtual void DecRefDynamicLines(); virtual void LoadTexture(); virtual void CreateStreamingTexture();
  virtual bool ReadStreamingTextureData(NiTexture *apTexture,
                            BSTextureStreamer::StreamedLoad *apLoad) throw();
  virtual void CreateStreamingTextureArraySlice();
  virtual bool ReadStreamingTextureDataToArraySlice(NiTexture *apTexture,
                                 BSTextureStreamer::StreamedLoad *apLoad,
                                 unsigned auiSlice) throw();
};
extern IRendererResourceManager *IRendererResourceManager_pInstance;
inline void LoadStreamedNoThrow(IRendererResourceManager *apLoader, NiTexture *apTexture, BSTextureStreamer::StreamedLoad *apLoad) throw() {
  apLoader->ReadStreamingTextureData(apTexture, apLoad);
}
inline void LoadStreamedSliceNoThrow(IRendererResourceManager *apLoader, NiTexture *apTexture, BSTextureStreamer::StreamedLoad *apLoad, unsigned auiSlice) throw() {
  apLoader->ReadStreamingTextureDataToArraySlice(apTexture, apLoad, auiSlice);
}

namespace BSTextureStreamer {
class Manager {
public:
  virtual unsigned ThreadProc();

  char pad08[0x98d80 - 8];
  StreamDetailI *pThreadZStream;
  void *pThreadShadowBuffer;
  TextureRequest *pRootRequest;
  TextureRequest *pLowestRequest;
  BSEventFlag HasWork;
  BSEventFlag AnyTextureComplete;
  BSReadWriteLock StreamArrayLock;
  void *Pg;
  char pad98dc0[0x20];
  BSTSmartPointer<BSResource::Stream> *Tr_DataFileA_pBuffer;
  unsigned Tr_DataFileA_iAllocSize;
  unsigned pad98dec;
  unsigned Tr_DataFileA_iSize;

  void DecompressStreamedLoad(TextureRequest *apReq);
  bool GetStream(unsigned auiIndex,
                 BSTSmartPointer<BSResource::Stream> &aspStream) throw() {
    bool bFound = auiIndex < Tr_DataFileA_iSize;
    if (bFound)
      aspStream = Tr_DataFileA_pBuffer[auiIndex];
    return bFound;
  }
};
} // namespace BSTextureStreamer
using namespace BSTextureStreamer;

// src: PC_PDB_2019 0x141cb6200
void Manager::DecompressStreamedLoad(TextureRequest *apReq) {
  MemoryContextScope memoryContext(0x2a);
  BSTSmartPointer<BSResource::Stream> spStream;
  BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(StreamArrayLock);
  if (GetStream(apReq->Desc.ucDataFileIndex, spStream)) {
    InputStream plst;
    StreamedLoad stream;
    stream.pStreamDetail = pThreadZStream;
    stream.pEventFlag = 0;
    stream.uiCurrentChunk = stream.uiCurrentMip = 0;
    stream.pRead = 0;
    stream.pChunkA = apReq->GetChunks();
    stream.puiUncompressedSizesA = apReq->uiUncompressedSizesA;
    stream.pPreload = &plst;
    stream.pShadowBuffer = pThreadShadowBuffer;
    stream.uiShadowBufferSize = 0x80000;
    stream.uiChunkCount = apReq->Desc.ucChunkCount;
    stream.uiFirstAvailChunk = apReq->usFirstDesiredChunk;
    stream.uiLastAvailChunk = apReq->usLastDesiredChunk;
    plst.pInputBuffer = apReq->pInputBuffer;
    MemoryContextScope loadContext(0x2a);
    if (apReq->eType == ::BSTextureStreamer::TRT_ARRAY_LOAD)
      LoadStreamedSliceNoThrow(IRendererResourceManager_pInstance, apReq->spTexture, &stream,
                                       apReq->uiMinLODOrSlice);
    else
      LoadStreamedNoThrow(IRendererResourceManager_pInstance, apReq->spTexture, &stream);
  }
}
}   // namespace ns_BSTextureStreamer_Manager_DecompressStreamedLoad

// @f4 0x141cb63e0  bsmain/BSTextureStreamer.cpp:1902
namespace ns_BSTextureStreamer_Manager_Demand {
struct TextureResult
{
    uint64_t unk00;
    uint64_t unk08;
};

struct BSTextureStreamer_ChunkReadDesc
{
    TextureResult* puiUncompressedSizesA;
    uint64_t pDestinationBase;
    uint16_t usChunkCount;
    uint16_t usDataFileIndex;
    uint16_t usFirstDesiredChunk;
    uint16_t usLastDesiredChunk;
};

void NiTexture_SetLoadLevel(uint32_t format);
void* NiTexture_CreateStreaming(void* name, BSTextureStreamer_ChunkReadDesc* request, void* data, uint64_t unused, bool flagA, bool flagB);
int BSTextureStreamer_Manager_LoadChunks_NiTexture(void* self, void* texture, void* name, TextureResult* result, uint32_t width, uint32_t height,
                  uint32_t depth, uint32_t levels, bool flag, uint32_t extra);
void BSResource_EntryDB_BSTextureDB_DBTraits_DemandUserCreate_lambda_b91db845(void* manager, void* key, void** texture);
void BSResource_EntryDB_BSTextureDB_DBTraits_Cancel(void* manager, void* key);
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

bool BSTextureStreamer_Manager_Demand(void* self, void* arHandle, void* apName, void* arDesc, bool abForceSRGB, uint32_t auiMinLOD, bool aAllowDegrade)
{
    NiTexture_SetLoadLevel(auiMinLOD);
    TextureResult uiuncompressedSizesA;
    BSTextureStreamer_ChunkReadDesc readDesc;
    readDesc.puiUncompressedSizesA = &uiuncompressedSizesA;
    void* texture = NiTexture_CreateStreaming(arDesc, &readDesc, apName, 0, abForceSRGB, aAllowDegrade);
    int error = BSTextureStreamer_Manager_LoadChunks_NiTexture(self, texture, arDesc, &uiuncompressedSizesA, readDesc.usChunkCount, readDesc.usDataFileIndex, readDesc.usFirstDesiredChunk,
                              readDesc.usLastDesiredChunk, false, 0);
    if (error == 0)
    {
        void* created = texture;
        BSResource_EntryDB_BSTextureDB_DBTraits_DemandUserCreate_lambda_b91db845(BSTSingletonSDMBase_pinstanceS_BSTextureDB, arHandle, &created);
    }
    else
        BSResource_EntryDB_BSTextureDB_DBTraits_Cancel(BSTSingletonSDMBase_pinstanceS_BSTextureDB, arHandle);
    return error == 0;
}
}   // namespace ns_BSTextureStreamer_Manager_Demand

// @f4 0x141cb64f0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_Stream {
struct RefCountedNode
{
    void* dispatch;
    uint32_t unk08;
    uint32_t refState;
};

struct BSTArray
{
    RefCountedNode** pBuffer;
};

void BSTArray_DestructItems_Stream(BSTArray* owner, uint32_t aiStartIndex, uint32_t aiCount)
{
    RefCountedNode** slot = owner->pBuffer + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        RefCountedNode* node = *slot;
        if (node != 0)
        {
            uint32_t observed = node->refState;
            uint32_t desired;
            uint32_t previous;
            do
            {
                previous = observed;
                desired = previous - 0x1000;
                observed = _InterlockedCompareExchange((long*)&node->refState, desired, previous);
            } while (observed != previous);

            if ((desired & 0xfffff000) == 0)
            {
                void** vtable = (void**)node->dispatch;
                ((void (*)(RefCountedNode*, int))vtable[0])(node, 1);
            }
        }
        ++slot;
    }
}
}   // namespace ns_BSTArray_DestructItems_Stream

// @f4 0x141cb65d0  bsmain/BSTextureStreamer.cpp:1916
namespace ns_BSTextureStreamer_Manager_EscalateHandle {
extern "C" void* BSTLocklessQueue_PtrMultiProdCons_Next_TextureEscalateRequest(void* self);
extern "C" void BSResource_RHandleType_operator_assign_TESDataHandler(void* self, void* entry);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_TextureEscalateRequest(void* self, void* ptr);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* handle);

struct Manager {
    uint8_t unk00[0x98580];
    uint8_t unk98580[0x400];
    uint8_t unk98980[0x420];
    void* HasWork;
};

struct BSResource_Entry {
    uint8_t unk00[0xc];
    volatile long Ctrl;
};

extern "C" bool BSTextureStreamer_Manager_EscalateHandle(Manager* self, layout::BSResource_RHandleType_Entry_NiTexture* arHandle)
{
    void* pereq = BSTLocklessQueue_PtrMultiProdCons_Next_TextureEscalateRequest(&self->unk98980);
    void* rsi = pereq;
    bool bresult = pereq != nullptr;
    if (bresult) {
        BSResource_Entry* rc = reinterpret_cast<BSResource_Entry*>(arHandle->pEntry);
        _InterlockedIncrement(&rc->Ctrl);
        // The original keeps the incremented entry in RDX for operator=.
        BSResource_RHandleType_operator_assign_TESDataHandler(rsi, rc);
        BSTLocklessQueue_PtrMultiProdCons_Add_TextureEscalateRequest(&self->unk98580, rsi);
        SetEvent(self->HasWork);
    }
    return bresult;
}
}   // namespace ns_BSTextureStreamer_Manager_EscalateHandle

// @f4 0x141cb6840  bssystem/BSTBTreeFile.h:1798
namespace ns_BSBTreeFile_PGFSEDL_GetAt_BSTextureStreamer {
void BSTextureStreamer_NativeDesc_BSGraphics_TextureHeader_operator_assign(void* target, void* entry);

struct Entry {
    char bytes[0x80];
};

struct Table {
    Entry entries[0x1f];  // 000
    char unkf80[0x7c];
    unsigned int count;              // ffc (the high bit is a flag)
};

// src: reasoned; when the index is in range, hands that entry to BSTextureStreamer_NativeDesc_BSGraphics_TextureHeader_operator_assign; returns whether it was. Name unknown.
bool BSBTreeFile_PGFSEDL_GetAt_BSTextureStreamer(Table* apNode, unsigned int auiPos, void* arEntry)
{
    bool bresult = auiPos < (apNode->count & 0x7fffffff);
    if (bresult) {
        BSTextureStreamer_NativeDesc_BSGraphics_TextureHeader_operator_assign(arEntry, &apNode->entries[auiPos]);
    }
    return bresult;
}
}   // namespace ns_BSBTreeFile_PGFSEDL_GetAt_BSTextureStreamer

// @f4 0x141cb6880  bsmain/bstextureindex.h:158
namespace ns_BSTextureIndex_Index_GetDataFileAt {
// Counted pointer whose count lives in the upper bits of the object's word at +0x0C.
struct CountedPointer {
    void* pPtr;

    CountedPointer& BSTSmartPointer_operator_assign_BSResource_TESDataHandler(const CountedPointer& other);
};

// Array of counted pointers.
struct CountedPointerArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Owner of a counted-pointer array at +0x20.
struct BSTextureIndex_Index {
    void* unk00;                 // +0x00
    void* NameTable_pTableA;                 // +0x08
    void* unk10;                 // +0x10
    void* unk18;                 // +0x18
    CountedPointerArray DataFileA; // +0x20

    bool BSTextureIndex_Index_GetDataFileAt(CountedPointer& result, uint32_t index) const;
};

// Copies the entry at index into result; returns false when index is out of range.
bool BSTextureIndex_Index::BSTextureIndex_Index_GetDataFileAt(CountedPointer& arspStream, uint32_t auiIndex) const
{
    bool valid = auiIndex < DataFileA.size;
    if (valid) {
        arspStream.BSTSmartPointer_operator_assign_BSResource_TESDataHandler(static_cast<const CountedPointer*>(DataFileA.data)[auiIndex]);
    }
    return valid;
}
}   // namespace ns_BSTextureIndex_Index_GetDataFileAt

// @f4 0x141cb68b0  bsmain/bstextureindex.h:167
namespace ns_BSTextureIndex_Index_GetDataFileIndex {
namespace BSResource
{
    // src: PC_PDB_2019 (BSResource::ID, 12 bytes: a file, extension and directory hash; uiDir at 8, the other names assumed)
    struct ID
    {
        unsigned __int64 QFileAndExt() const { return (static_cast<unsigned __int64>(uiExt) << 32) | uiFile; }
        bool operator==(const ID& arOther) const { return (QFileAndExt() == arOther.QFileAndExt()) & (uiDir == arOther.uiDir); }

        unsigned int uiFile;   // 0x00
        unsigned int uiExt;    // 0x04
        unsigned int uiDir;    // 0x08
    };
}

namespace BSResource
{
    class Stream;
}

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount>
class BSTSmartPointer;


namespace BSTextureStreamer
{
    class Pager;
}

namespace BSGraphics
{
    struct TextureHeader;
}

namespace BSTextureIndex
{
    // src: PC_PDB_2019 (BSTSmallIndexScatterTable over the data file IDs, 32 bytes: a slot per ID hash, each holding the
    // file's index in its high half and the next slot of the chain in its low half, 0xffff ending either; field names
    // assumed)
    struct DataFileScatterTable
    {
        unsigned int QFirstSlot(unsigned int auiHash) const { return pSlots[auiHash & uiMask]; }
        unsigned int QNextSlot(unsigned int auiSlot) const { return pSlots[auiSlot & 0xffff]; }

        void* pArray;           // 0x00
        unsigned int* pSlots;   // 0x08
        unsigned int uiSize;    // 0x10
        unsigned int uiMask;    // 0x14
        char cData18[0x20 - 0x18];
    };

    // src: PC_PDB_2019 (BSTextureIndex::Index<Pager, Header>, 3168 bytes: NameTable at 0, DataFileA at 0x20,
    // DataFileNameIDA at 0x38)
    template <class Pager, class Header>
    class Index
    {
    public:
        unsigned int GetDataFileIndex(const BSResource::ID& aNameID);

        DataFileScatterTable NameTable;                                                                            // 0x00
        BSTArray<BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> DataFileA;   // 0x20
        BSResource::ID DataFileNameIDA[256];                                                                       // 0x38
    };

    // The index of the data file with this ID, or the data file count when there is none.
    // src: PC_PDB_2019 0x141cb68b0
    template <class Pager, class Header>
    unsigned int Index<Pager, Header>::GetDataFileIndex(const BSResource::ID& aNameID)
    {
        unsigned int chain = NameTable.QFirstSlot(aNameID.uiFile);
        unsigned int uiIndex = DataFileA.size;
        if ((chain & 0xffff0000) != 0xffff0000)
        {
            const unsigned int uiFirst = chain >> 16;
            if (DataFileNameIDA[uiFirst] == aNameID)
                uiIndex = uiFirst;
            else
            {
                const unsigned int uiNotFound = DataFileA.size;
                const DataFileScatterTable& rTable = NameTable;
                while (uiIndex == uiNotFound && (chain & 0xffff) != 0xffff)
                {
                    chain = rTable.QNextSlot(chain);
                    const unsigned int uiFile = chain >> 16;
                    if (DataFileNameIDA[uiFile] == aNameID)
                        uiIndex = uiFile;
                }
            }
        }
        return uiIndex;
    }

    template class Index<BSTextureStreamer::Pager, BSGraphics::TextureHeader>;
}
}   // namespace ns_BSTextureIndex_Index_GetDataFileIndex

// @f4 0x141cb69b0  bsmain/BSTextureStreamer.cpp:1591
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTextureStreamer_Manager_GetDesc {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x141cb69b0 (function name, parameters and the local)
// src: PDB 1.10.155 (namespace, class, struct, enumeration, member, method and template argument names, the
// layouts of the stand-in types; untouched ranges are gaps named by their offset)

class NiTexture;

namespace BSGraphics
{
    struct TextureHeader
    {
        TextureHeader()
        {
            uiHeight = 0;
            uiWidth = 0;
            uiMipCount = 0;
            uiFormat = 0;
            uiFlags = 0;
            uiTilemode = 0;
        }

        unsigned short uiHeight;   // 00
        unsigned short uiWidth;    // 02
        unsigned char uiMipCount;  // 04
        unsigned char uiFormat;    // 05
        unsigned char uiFlags;     // 06
        unsigned char uiTilemode;  // 07
    };
}

namespace BSResource
{
    struct FileID
    {
        FileID()
        {
            uiFile = 0;
            uiExt = 0;
        }

        unsigned int uiFile;  // 00
        unsigned int uiExt;   // 04
    };

    struct ID : FileID
    {
        ID() { uiDir = 0; }

        unsigned int uiDir;  // 08
    };

    template <class T> class Entry;
    namespace Archive2
    {
        struct ClearRegistryEvent;
        class RegisteredEvent;
    }
    struct NameFoundEvent;

    enum ErrorCode
    {
        EC_NONE = 0
    };

    // src: PDB 1.10.155 (members, IncRef, DecRef and their parameters; the destructor in slot 0): the reference
    // count sits in the upper bits of the flags (steps of 0x1000), lowered with a compare-exchange loop
    class StreamBase
    {
    public:
        virtual ~StreamBase();

        unsigned int IncRef()
        {
            unsigned int uiSeenFlags = uiFlags;
            unsigned int uiOldFlags;
            unsigned int uiNewFlags;
            do
            {
                uiOldFlags = uiSeenFlags;
                uiNewFlags = uiOldFlags + 0x1000;
                uiSeenFlags = _InterlockedCompareExchange(&uiFlags, uiNewFlags, uiOldFlags);
            } while (uiSeenFlags != uiOldFlags);
            return uiNewFlags & 0xFFFFF000;
        }

        unsigned int DecRef()
        {
            unsigned int uiSeenFlags = uiFlags;
            unsigned int uiOldFlags;
            unsigned int uiNewFlags;
            do
            {
                uiOldFlags = uiSeenFlags;
                uiNewFlags = uiOldFlags - 0x1000;
                uiSeenFlags = _InterlockedCompareExchange(&uiFlags, uiNewFlags, uiOldFlags);
            } while (uiSeenFlags != uiOldFlags);
            return uiNewFlags & 0xFFFFF000;
        }

        unsigned int uiTotalSize;  // 08
        unsigned int uiFlags;      // 0c
    };

    // src: PDB 1.10.155 (base)
    class Stream : public StreamBase
    {
    };
}

// src: PDB 1.10.155 (the enumeration, the enumerators the code uses and the surrounding values)
enum MEM_CONTEXT
{
    MC_FILE_MODELDB = 0x10,
    MC_FILE_TEXTUREDB = 0x11,
    MC_RESOURCE_TEXTURE = 0x2a
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does
// not name
extern __declspec(thread) MEM_CONTEXT tls_index;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's
// memory context is set for the scope and the old one put back at its end
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = tls_index;
        tls_index = memContext;
    }
    void Leave() { tls_index = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;  // 00
};


// IRendererResourceManager::pInstance (src: PDB 1.10.155), a static member the shared map does not name
extern IRendererResourceManager* IRendererResourceManager_pInstance;

// src: PDB 1.10.155 (the destructor and virtual slot 1; the size, 0x50)
class BSThread
{
public:
    BSThread(const BSThread&);
    BSThread();
    BSThread& operator=(const BSThread&);

    virtual ~BSThread();
    virtual unsigned int ThreadProc();

    static bool bAllowAffinityS;

    unsigned char unknown008[0x48];
};

namespace BSTextureStreamer
{
    class Manager;
}



template <class T0>
struct BSTSingletonSDMBase : public T0, private BSTSingletonSDMOpStaticBuffer<BSTextureStreamer::Manager>
{
    BSTSingletonSDMBase(const BSTSingletonSDMBase<T0>&);
    BSTSingletonSDMBase();
    ~BSTSingletonSDMBase();
    const BSTSingletonSDMBase<T0>& operator=(const BSTSingletonSDMBase<T0>&);

    unsigned char unknown000[0x1];
};







// src: PC_PDB_2019 0x141b10930, 0x141b10bf0; src: PDB 1.10.155 (its members)
class BSReadWriteLock
{
public:
    void LockForRead() throw();
    void UnlockRead() throw();

    unsigned int uiWriterThread;  // 00
    unsigned int uiLock;          // 04
};

namespace BSBTreeFile
{
    class MemoryPager
    {
    protected:
        MemoryPager(unsigned int auiPageCount, unsigned int auiPageSize);
        ~MemoryPager();

    public:
        void DeallocatePage(void* apPage);

        unsigned int uiPageSize;  // 00
    };
}

namespace BSTextureStreamer
{
    class Pager : public BSBTreeFile::MemoryPager
    {
    public:
        Pager(unsigned int auiPageCount);
        ~Pager();
    };
}

// src: PDB 1.10.155 (the class template, from its instance with the TextureHeader and NativeDesc arguments
// (the parameter names are ours), the nested node types, QFlagsAddr, QActiveCount and SetActiveCount)
namespace BSBTreeFile
{
    template <class T0, unsigned int I0>
    struct PageBasics
    {
        struct InteriorNode
        {
            T0 KeyA[204];                    // 000
            unsigned __int64 uiPageIndexA[205];  // 990
        };

        template <class T1>
        struct LeafOf
        {
        };

        static unsigned int* QFlagsAddr(void* apPage) { return reinterpret_cast<unsigned int*>(static_cast<char*>(apPage) + 0xffc); }
        static unsigned int QActiveCount(const InteriorNode* apNode) { return *QFlagsAddr(const_cast<InteriorNode*>(apNode)) & 0x7fffffff; }
        static void SetActiveCount(InteriorNode* apNode, unsigned int auiCount) { *QFlagsAddr(apNode) = auiCount | 0x80000000; }
    };

    template <class T0, class T1, unsigned int I0>
    struct PGFSEDL : public PageBasics<T1, I0>
    {
        struct LeafNode
        {
            T0 EntryA[30];  // 000
        };

        static unsigned int QActiveCount(const LeafNode* apNode) { return *PageBasics<T1, I0>::QFlagsAddr(const_cast<LeafNode*>(apNode)) & 0x7fffffff; }
        static void SetActiveCount(LeafNode* apNode, unsigned int auiCount) { *PageBasics<T1, I0>::QFlagsAddr(apNode) = auiCount | 0x80000000; }
    };
}

namespace BSTextureStreamer
{
    struct TextureDescHeader
    {
        TextureDescHeader()
        {
            ucDataFileIndex = 0;
            ucChunkCount = 0;
            usChunkOffset = 0;
        }

        BSResource::ID ID;                      // 00
        unsigned char ucDataFileIndex;      // 0c
        unsigned char ucChunkCount;         // 0d
        unsigned short usChunkOffset;    // 0e
    };

    struct ChunkDesc
    {
        ChunkDesc()
        {
            uiDataFileOffset = 0;
            uiSize = 0;
            uiUncompressedSize = 0;
            usMipFirst = 0;
            usMipLast = 0;
        }

        unsigned __int64 uiDataFileOffset;  // 00
        unsigned int uiSize;                // 08
        unsigned int uiUncompressedSize;    // 0c
        unsigned short usMipFirst;          // 10
        unsigned short usMipLast;           // 12
        unsigned int uiPadding;                 // 14
    };

    template <class T0>
    struct NativeDesc : public TextureDescHeader
    {
        const NativeDesc& operator=(const NativeDesc& arRhs) throw();

        T0 Info;                // 10
        ChunkDesc ChunkA[4];    // 18
        BSFixedString StreamName;  // 78
    };
}

namespace BSBTreeFile
{
    template <class T0, class T1, unsigned int I0>
    class BPTree : public T1
    {
    public:
        class PagePtr
        {
        public:
            void* pV;  // 00
        };

        struct Cursor
        {
            struct PageEntry
            {
                PageEntry() { pPage.pV = 0; uiPageIndex = 0; }

                PagePtr pPage;               // 00
                unsigned __int64 uiPageIndex;  // 08
            };

            Cursor()
            {
                // Q14: the positions are cleared in two halves for the bytes. One memset of the whole array
                // is emitted as a call under these flags; the game clears it inline with eight 8-byte stores.
                memset(uiPosA, 0, sizeof(uiPosA) / 2);
                memset(uiPosA + 8, 0, sizeof(uiPosA) / 2);
                uiDepth = 0;
            }

            PageEntry PageA[16];     // 000
            unsigned int uiPosA[16];  // 100
            unsigned int uiDepth;    // 140
        };

        struct NOOPFunctor
        {
        };

        BPTree(T0* apPager);
        ~BPTree();

        bool CursorGoto(Cursor& arCursor, const BSResource::ID& arKey) const throw();

        T0* pFPol;                  // 00
        PagePtr pRoot;              // 08
        unsigned __int64 uiRootPageIndex;  // 10
        unsigned int uiActive;      // 18
        unsigned int uiDepth;       // 1c
    };
}

// src: PDB 1.10.155 (the class template, from its instances with the Pager and TextureHeader arguments (the
// parameter names are ours), the constructor, the destructor, static members, members at their offsets, the
// size, 0xc60; the NameTable member is a gap here)
namespace BSTextureIndex
{
    template <class T0, class T1>
    class Index
    {
    public:
        class CursorWithEntry : public BSBTreeFile::BPTree<T0, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<T1>, BSResource::ID, 4096>, 16>::Cursor
        {
        public:
            CursorWithEntry() { E.usChunkOffset = 0x18; }

            BSTextureStreamer::NativeDesc<T1> E;  // 148
        };

        class Reader : public CursorWithEntry
        {
        public:
            Reader(Index& arIndex) : Lock(arIndex.RWLock), rIndex(arIndex) {}
            ~Reader() throw()
            {
                if (uiDepth != 0)
                {
                    unsigned int i = uiDepth - 1;
                    do
                    {
                        PageA[i].uiPageIndex = 0;
                        uiPosA[i] = 0;
                    } while (i-- != 0);
                    uiDepth = 0;
                }
            }

            BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> Lock;  // 1c8
            Index& rIndex;                                                // 1d0
        };

        Index(T0* apPager);
        ~Index();

        static const unsigned int MaxDataFilesC;

        unsigned char unknown000[0xc38];
        BSBTreeFile::BPTree<T0, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<T1>, BSResource::ID, 4096>, 16> Tr;  // c38
        BSReadWriteLock RWLock;  // c58
    };
}

namespace BSTextureStreamer
{
    // src: PDB 1.10.155 (the enumeration, the enumerators)
    enum TextureRequestType
    {
        TRT_MODIFY = 0,
        TRT_ARRAY_LOAD = 1,
        TRT_FULL_LOAD = 2,
        TRT_UPGRADE_LOAD = 3,
        TRT_TOTAL = 4
    };

    struct PreloadState
    {
        void* pInputBuffer;   // 00
        char* pInputPos;      // 08
        char* pShadowPos;     // 10
        void* pShadowBuffer;  // 18
    };

    class StreamDetailI
    {
    public:
        virtual ~StreamDetailI();
        virtual void SetAllocators(void* (*akAlloc)(void*, unsigned int, unsigned int), void (*akFree)(void*)) = 0;
        virtual void SetTotalOut(unsigned int auiTotalOut) = 0;
        virtual void SetAvailableIn(unsigned int auiAvailableIn) = 0;
        virtual void SetAvailableOut(unsigned int auiAvailableOut) = 0;
        virtual bool InputAvailable() const = 0;
        virtual void SetInputBuffer(void* apBuffer) = 0;
        virtual bool InitStream() = 0;
        virtual void Uninitialize() = 0;
        virtual bool Reset() = 0;
        virtual unsigned __int64 GetTotalOut() const = 0;
        virtual void SetOutputBuffer(void* apBuffer) = 0;
        virtual bool Inflate() = 0;

        bool isSoftware;  // 08
    };

    struct Stream
    {
        Stream(BSEventFlag* apEventFlag);

        StreamDetailI* pStreamDetail;               // 00
        const ChunkDesc* pChunkA;                   // 08
        const unsigned int* puiUncompressedSizesA;  // 10
        PreloadState* pPreload;                     // 18
        void* pRead;                                // 20
        BSEventFlag* pEventFlag;                    // 28
        void* pShadowBuffer;                        // 30
        unsigned int uiShadowBufferSize;            // 38
        unsigned int uiShadowAvail;                 // 3c
        unsigned int uiChunkCount;                  // 40
        unsigned int uiCurrentChunk;                // 44
        unsigned int uiCurrentMip;                  // 48
        unsigned int uiFirstAvailChunk;             // 4c
        unsigned int uiLastAvailChunk;              // 50
        unsigned char unknown054[0x4];
    };

    struct TextureRequest
    {
        NativeDesc<BSGraphics::TextureHeader> Desc;  // 00
        unsigned int uiUncompressedSizesA[4];        // 80
        unsigned __int64 uiParentAndBlack;           // 90
        TextureRequest* pLeft;                       // 98
        TextureRequest* pRight;                      // a0
        TextureRequest** ppRoot;                     // a8
        TextureRequest* pNext;                       // b0
        TextureRequest* pAuxBatchLink;               // b8
        unsigned __int64 Handle;                     // c0
        unsigned __int64 spTexture;                  // c8
        BSFixedString* pName;                        // d0
        unsigned int* puiUserTag;           // d8
        void* pInputBuffer;                          // e0
        unsigned int uiMinLODOrSlice;                // e8
        unsigned int uiPriority;                     // ec
        unsigned int uiReqID;                        // f0
        unsigned int uiTotalLoadSize;                // f4
        unsigned int uiIoTag;               // f8
        unsigned int uiIoTagValue;                   // fc
        unsigned short usFirstDesiredChunk;          // 100
        unsigned short usLastDesiredChunk;         // 102
        TextureRequestType eType;                    // 104
        bool bForceSRGB;                             // 108
        bool bAllowDegrade;                          // 109
        bool bEscalated;                             // 10a
        bool bQueueAllocated;                        // 10b
        bool bNeedTagSignal;                         // 10c
        bool bDegradeInProgress;                     // 10d
        unsigned char unknown10e[0x2];
    };

    enum BSEventNotifyControl
    {
    };

    class Manager : public BSThread,
                    public BSTEventSink<BSResource::NameFoundEvent>,
                    public BSTEventSink<BSResource::Archive2::RegisteredEvent>,
                    public BSTEventSink<BSResource::Archive2::ClearRegistryEvent>,
                    public BSTSingletonSDM<BSTextureStreamer::Manager, BSTSingletonSDMOpStaticBuffer>
    {
    public:
        Manager();

        virtual ~Manager();
        virtual BSEventNotifyControl ProcessEvent(const BSResource::Archive2::ClearRegistryEvent&, BSTEventSource<BSResource::Archive2::ClearRegistryEvent>*);
        virtual BSEventNotifyControl ProcessEvent(const BSResource::Archive2::RegisteredEvent& arEvt, BSTEventSource<BSResource::Archive2::RegisteredEvent>*);
        virtual BSEventNotifyControl ProcessEvent(const BSResource::NameFoundEvent& arEvt, BSTEventSource<BSResource::NameFoundEvent>*);

        bool GetDesc(const BSResource::ID& arID, NativeDesc<BSGraphics::TextureHeader>& arDesc);

        unsigned char unknown068[0x98d10];
        StreamDetailI* pThreadZStream;  // 98d80 (std::unique_ptr, the pointer member)
        void* pThreadShadowBuffer;      // 98d88
        TextureRequest* pRootRequest;   // 98d90
        TextureRequest* pLowestRequest; // 98d98
        BSEventFlag HasWork;            // 98da0
        BSEventFlag AnyTextureComplete; // 98da8
        BSReadWriteLock StreamArrayLock;      // 98db0
        unsigned char unknown98db8[0x8];      // 98db8 (the pager)
        BSTextureIndex::Index<Pager, BSGraphics::TextureHeader> Tr;  // 98dc0
        unsigned char unknown99a20[0x30];
        bool bRun;                    // 99a50
        bool bThreadActive;           // 99a51
        unsigned char unknown99a52[0x2e];
    };
}

// src: PC_PDB_2019 0x141cb69b0
namespace BSTextureStreamer
{
    inline bool LoadEntry(BSTextureIndex::Index<Pager, BSGraphics::TextureHeader>::Reader& arReader, unsigned int auiLevel)
    {
        BSBTreeFile::PGFSEDL<NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::LeafNode* pLeaf = reinterpret_cast<BSBTreeFile::PGFSEDL<NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::LeafNode*>(arReader.PageA[auiLevel].pPage.pV);
        unsigned int uiPos = arReader.uiPosA[auiLevel];
        bool bValid = uiPos < BSBTreeFile::PGFSEDL<NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::QActiveCount(pLeaf);
        if (bValid)
            arReader.E = pLeaf->EntryA[uiPos];
        return bValid;
    }
}

bool BSTextureStreamer::Manager::GetDesc(const BSResource::ID& arID, NativeDesc<BSGraphics::TextureHeader>& arDesc)
{
    BSTextureIndex::Index<Pager, BSGraphics::TextureHeader>::Reader rdr(Tr);
    auto& rTree = Tr.Tr;
    bool bFound = rTree.CursorGoto(rdr, arID) && rdr.uiDepth == rTree.uiDepth && LoadEntry(rdr, rTree.uiDepth - 1);
    if (bFound)
        arDesc = rdr.E;
    return bFound;
}
}   // namespace ns_BSTextureStreamer_Manager_GetDesc
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141cb6d00  bsmain/BSTextureStreamer.cpp:328
namespace ns_BSTextureStreamer_zlibStreamDetail_GetTotalOut {
struct zlibStreamDetail
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int zlibStream_avail_in;
    int zlibStream_total_in;
    int unk20;
    int unk24;
    int zlibStream_avail_out;
    int zlibStream_total_out;
};
int BSTextureStreamer_zlibStreamDetail_GetTotalOut(const zlibStreamDetail* record)
{
    return record->zlibStream_total_out;
}
}   // namespace ns_BSTextureStreamer_zlibStreamDetail_GetTotalOut

// @f4 0x141cb6d10  bsmain/BSTextureStreamer.cpp:1961
namespace ns_BSTextureStreamer_Manager_HandleLoadRequest {
extern __declspec(thread) unsigned etMemContextS;
namespace BSResource {
enum ErrorCode { Success = 0 };
}
extern void *BSTSingletonSDMBase_pinstanceS_BSTextureDB;
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(etMemContextS) { etMemContextS = 42; }
  ~MemoryContext() { etMemContextS = previous; }
};
class NiTexture : public NiRefObject {
public:
  static void SetLoadLevel(unsigned);
  static NiTexture *CreateStreaming(const void *, void *, const char *, bool, bool, bool);
};

extern const char *BSFixedString_QString(const BSFixedString *);

extern void BSTIntrusiveRBTree_Remove_BSTextureStreamer(void *);
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Cancel(void *, void *);

extern void BSResource_EntryDB_BSTextureDB_DBTraits_DemandUserCreate_lambda_b91db845(void *, void *, NiTexture **);
namespace BSTextureStreamer {
class LocalHeap {
public:
  void *Allocate(unsigned);
};
struct TextureRequest {
  unsigned char Desc[128];
  unsigned uiUncompressedSizesA[4];
  size_t uiParentAndBlack;
  TextureRequest *pLeft, *pRight, **ppRoot, *pNext, *pAuxBatchLink;
  void *Handle;
  NiTexture *spTexture;
  BSFixedString Name;
  volatile unsigned *puiUserTag;
  void *pInputBuffer;
  unsigned uiMinLODOrSlice, uiPriority, uiReqID, uiTotalLoadSize;
  volatile unsigned uiIoTag;
  unsigned uiIoTagValue;
  unsigned short usFirstDesiredChunk, usLastDesiredChunk;
  unsigned eType;
  bool bForceSRGB, bAllowDegrade, bEscalated, bQueueAllocated, bNeedTagSignal, bDegradeInProgress;
};
struct TextureModifyBatch {
  void *batch;
  TextureRequest *pHead;
  TextureRequest **ppTail;
};
struct ReadDescriptor {
  unsigned *puiUncompressedSizesA;
  void *pDestinationBase;
  unsigned short usChunkCount, usDataFileIndex, usFirstDesiredChunk, usLastDesiredChunk;
};
extern TextureRequest *BSTIntrusiveRBTree_TextureRequest_unsigned_int64_Iterate_LeftRight(TextureRequest *);
extern void BSResource_EntryDB_BSTextureDB_DBTraits_DemandUserCreate_lambda_629cb2bb(void *, void *, TextureRequest **);
class Manager {
  char queueAndThreadState[0x90280];
  char freeRequestQueue[626064 - 0x90280];
  TextureRequest *pRootRequest;
  TextureRequest *pLowestRequest;
  void Unlink(TextureRequest *request) {
    if (request == pLowestRequest)
      pLowestRequest = BSTIntrusiveRBTree_TextureRequest_unsigned_int64_Iterate_LeftRight(request);
    BSTIntrusiveRBTree_Remove_BSTextureStreamer(request);
  }

public:
  static unsigned CalculateTotalSrcSize(TextureRequest *);
  void ReleaseRequest(TextureRequest *&);
  BSResource::ErrorCode LoadChunks(TextureRequest *);
  void StartStreamingChunks(TextureRequest *);
  void HandleLoadRequest(TextureModifyBatch &, LocalHeap &, TextureRequest *) throw();
};

extern void *BSResource_RHandleType_operator_assign_TESDataHandler(void *, void *);
extern BSFixedString *BSFixedString_ctor(BSFixedString *);
extern BSFixedString &BSFixedString_operator_assign_2(BSFixedString *, BSFixedString &&);
extern void BSFixedString_dtor(BSFixedString *);
extern void BSTLocklessQueue_PtrMultiProdCons_Add_TextureRequest(void *, TextureRequest *);
// @f4-second-body 0x141cb9070
void Manager::ReleaseRequest(TextureRequest *&request) {
  if (request->puiUserTag) {
    unsigned prior = *request->puiUserTag;
    *request->puiUserTag = prior + request->bNeedTagSignal;
  }
  NiTexture *old = request->spTexture;
  if (old) {
    request->spTexture = 0;
    old->DecRefCount();
  }
  BSResource_RHandleType_operator_assign_TESDataHandler(&request->Handle, 0);
  request->pNext = 0;
  BSFixedString empty;
  BSFixedString *value = BSFixedString_ctor(&empty);
  BSFixedString_operator_assign_2(&request->Name, static_cast<BSFixedString &&>(*value));
  BSFixedString_dtor(&empty);
  request->pInputBuffer = 0;
  request->puiUserTag = 0;
  request->bEscalated = false;
  request->bNeedTagSignal = true;
  request->bDegradeInProgress = false;
  if (request->bQueueAllocated)
    BSTLocklessQueue_PtrMultiProdCons_Add_TextureRequest(freeRequestQueue, request);
  request = 0;
}

// src: PC_PDB_2019 0x141cb6d10
void Manager::HandleLoadRequest(TextureModifyBatch &arWaitQueue, LocalHeap &arHeap,
                                TextureRequest *apReq) throw() {
  MemoryContext context;
  unsigned uitotalSize;
  NiTexture *&destination = apReq->spTexture;
  if (!destination) {
    ReadDescriptor readDesc;
    readDesc.puiUncompressedSizesA = apReq->uiUncompressedSizesA;
    readDesc.pDestinationBase = 0;
    NiTexture::SetLoadLevel(apReq->uiMinLODOrSlice);
    const char *filename = BSFixedString_QString(&apReq->Name);
    NiTexture *texture = NiTexture::CreateStreaming(apReq, &readDesc, filename, false,
                                                    apReq->bForceSRGB, apReq->bAllowDegrade);
    NiTexture *old = destination;
    if (old != texture) {
      if (texture)
        texture->IncRefCount();
      destination = texture;
      if (old)
        old->DecRefCount();
    }
    apReq->usFirstDesiredChunk = readDesc.usFirstDesiredChunk;
    apReq->usLastDesiredChunk = readDesc.usLastDesiredChunk;
    uitotalSize = readDesc.usChunkCount ? CalculateTotalSrcSize(apReq) : 0;
  } else {
    uitotalSize = apReq->uiTotalLoadSize;
  }
  if (uitotalSize) {
    if (uitotalSize < 0x1ffffc0) {
      apReq->pInputBuffer = arHeap.Allocate(uitotalSize);
      if (apReq->pInputBuffer) {
        StartStreamingChunks(apReq);
        Unlink(apReq);
        *arWaitQueue.ppTail = apReq;
        arWaitQueue.ppTail = &apReq->pNext;
        *arWaitQueue.ppTail = 0;
      }
      return;
    }
    if (LoadChunks(apReq) == BSResource::Success) {
      NiTexture *texture = destination;
      BSResource_EntryDB_BSTextureDB_DBTraits_DemandUserCreate_lambda_b91db845(BSTSingletonSDMBase_pinstanceS_BSTextureDB, &apReq->Handle, &texture);
    } else {
      BSResource_EntryDB_BSTextureDB_DBTraits_Cancel(BSTSingletonSDMBase_pinstanceS_BSTextureDB, &apReq->Handle);
    }
  } else {
    TextureRequest *request = apReq;
    BSResource_EntryDB_BSTextureDB_DBTraits_DemandUserCreate_lambda_629cb2bb(BSTSingletonSDMBase_pinstanceS_BSTextureDB, &apReq->Handle, &request);
  }
  Unlink(apReq);
  ReleaseRequest(apReq);
}
} // namespace BSTextureStreamer
}   // namespace ns_BSTextureStreamer_Manager_HandleLoadRequest

// @f4 0x141cb6f50  bsmain/BSTextureStreamer.cpp:2212
namespace ns_BSTextureStreamer_Manager_HandleLoadToArraySliceRequest {
namespace BSTextureStreamer
{
    struct TextureRequest;
    struct TextureModifyBatch { void* vtable; TextureRequest* pHead; TextureRequest** ppTail; };
    struct LocalHeap { char* pMemoryBase; void* pFreeList; unsigned int uiFreeBlocks; unsigned int uiAllocatedBlocks; };
    struct TextureRequest
    {
        char Desc[0x80];
        unsigned int uiUncompressedSizesA[4];
        unsigned __int64 uiParentAndBlack;
        TextureRequest* pLeft;
        TextureRequest* pRight;
        TextureRequest** ppRoot;
        TextureRequest* pNext;
        TextureRequest* pAuxBatchLink;
        char Handle[8];
        void* spTexture;
        char Name[8];
        volatile unsigned int* puiUserTag;
        void* pInputBuffer;
        unsigned int uiMinLODOrSlice;
        unsigned int uiPriority;
        unsigned int uiReqID;
        unsigned int uiTotalLoadSize;
        volatile unsigned int uiIoTag;
        unsigned int uiIoTagValue;
        unsigned short usFirstDesiredChunk;
        unsigned short usLastDesiredChunk;
        unsigned int eType;
    };
    struct Manager
    {
        char base[0x98d98];
        TextureRequest* pLowestRequest;
        void HandleLoadToArraySliceRequest(TextureModifyBatch& arWaitQueue, LocalHeap& arHeap, TextureRequest* apReq);
    };
    struct ChunkReadDesc
    {
        unsigned int* puiUncompressedSizesA;
        unsigned int unk08;
        unsigned int unk0c;
        unsigned short usChunkCount;
        unsigned short usDataFileIndex;
        unsigned short usFirstDesiredChunk;
        unsigned short usLastDesiredChunk;
    };
    struct RendererVTable
    {
        char pad[0xe8];
        char (*createArraySlice)(void*, void*, TextureRequest*, ChunkReadDesc*, unsigned int);
    };
    struct RendererManager { RendererVTable* vtable; };
}

extern "C" __declspec(thread) int etMemContextS;
extern BSTextureStreamer::RendererManager* IRendererResourceManager_pInstance;

extern "C"
{
    unsigned int BSTextureStreamer_Manager_CalculateTotalSrcSize(BSTextureStreamer::TextureRequest*);
    void* BSTextureStreamer_LocalHeap_Allocate(BSTextureStreamer::LocalHeap*, unsigned int);
    void BSTextureStreamer_Manager_StartStreamingChunks(BSTextureStreamer::Manager*, BSTextureStreamer::TextureRequest*);
    BSTextureStreamer::TextureRequest* BSTIntrusiveRBTree_TextureRequest_unsigned_int64_Iterate_LeftRight(BSTextureStreamer::TextureRequest*);
    void BSTIntrusiveRBTree_Remove_BSTextureStreamer(BSTextureStreamer::TextureRequest*);
    void BSTextureStreamer_Manager_LoadChunks_TextureRequest(BSTextureStreamer::Manager*, BSTextureStreamer::TextureRequest*);
    __declspec(noalias) void BSTextureStreamer_Manager_ReleaseRequest(BSTextureStreamer::Manager*, BSTextureStreamer::TextureRequest**);
}

// Saves the thread-local load marker and installs a temporary one.
struct LoadTagScope
{
    int saved;
    LoadTagScope() : saved(etMemContextS) { etMemContextS = 42; }
};

// src: PC_PDB_2019 0x141cb6f50
void BSTextureStreamer::Manager::HandleLoadToArraySliceRequest(
        TextureModifyBatch& arWaitQueue, LocalHeap& arHeap, TextureRequest* apReq)
{
    unsigned int uitotalSize = 0;
    char bvalid = 0;

    if (apReq->uiTotalLoadSize == 0)
    {
        ChunkReadDesc readDesc;
        readDesc.puiUncompressedSizesA = apReq->uiUncompressedSizesA;
        LoadTagScope scope;
        RendererManager* pRenderer = IRendererResourceManager_pInstance;
        bvalid = pRenderer->vtable->createArraySlice(
            pRenderer, apReq->spTexture, apReq, &readDesc, apReq->uiMinLODOrSlice);
        if (bvalid == 1)
        {
            apReq->usFirstDesiredChunk = readDesc.usFirstDesiredChunk;
            apReq->usLastDesiredChunk = readDesc.usLastDesiredChunk;
            if (readDesc.usChunkCount != 0)
                uitotalSize = BSTextureStreamer_Manager_CalculateTotalSrcSize(apReq);
        }
        etMemContextS = scope.saved;
    }
    else
    {
        uitotalSize = apReq->uiTotalLoadSize;
        bvalid = 1;
    }

    if (uitotalSize != 0)
    {
        if (uitotalSize < 0x1ffffc0)
        {
            void* pBuffer = BSTextureStreamer_LocalHeap_Allocate(&arHeap, uitotalSize);
            apReq->pInputBuffer = pBuffer;
            if (pBuffer != nullptr)
            {
                BSTextureStreamer_Manager_StartStreamingChunks(this, apReq);
                if (apReq == this->pLowestRequest)
                    this->pLowestRequest = BSTIntrusiveRBTree_TextureRequest_unsigned_int64_Iterate_LeftRight(apReq);
                BSTIntrusiveRBTree_Remove_BSTextureStreamer(apReq);
                *arWaitQueue.ppTail = apReq;
                arWaitQueue.ppTail = &apReq->pNext;
                apReq->pNext = nullptr;
            }
            return;
        }
        BSTextureStreamer_Manager_LoadChunks_TextureRequest(this, apReq);
    }
    else if (bvalid != 0)
    {
        return;
    }

    if (apReq == this->pLowestRequest)
        this->pLowestRequest = BSTIntrusiveRBTree_TextureRequest_unsigned_int64_Iterate_LeftRight(apReq);
    BSTIntrusiveRBTree_Remove_BSTextureStreamer(apReq);
    BSTextureStreamer_Manager_ReleaseRequest(this, &apReq);
}
}   // namespace ns_BSTextureStreamer_Manager_HandleLoadToArraySliceRequest

// @f4 0x141cb7100  bsmain/BSTextureStreamer.cpp:2031
namespace ns_BSTextureStreamer_Manager_HandleModifyRequest {
extern __declspec(thread) unsigned etMemContextS;
namespace BSResource {
enum ErrorCode { Success = 0 };
}
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(etMemContextS) { etMemContextS = 42; }
  ~MemoryContext() { etMemContextS = previous; }
};
namespace BSGraphics {
class Texture { public: char header[0x3d]; unsigned char uiDegradeLevel; };
class Renderer {
public:
  bool TextureUpgrade(Texture*, unsigned, bool, Texture*&);
  Texture* TextureDegrade(Texture*, unsigned, bool);
  void DecRef(Texture*);
};
}
extern BSGraphics::Renderer BSGraphics_gRenderer;
class NiTexture : public NiRefObject {
public:
  BSFixedString m_kName;
  unsigned uiFlags;
  NiTexture *m_pkPrev, *m_pkNext;
  void* spStream;
  BSGraphics::Texture* pRendererTexture;
  unsigned char DesiredDegradeLevel;
};

extern void BSTIntrusiveRBTree_Remove_BSTextureStreamer(void *);

namespace BSTextureStreamer {
class LocalHeap {
public:
  void *Allocate(unsigned);
};
struct TextureRequest {
  struct {
    char header[12];
    unsigned char ucDataFileIndex, ucMipCount;
    unsigned short usChunkOffset;
    char chunkData[0x70];
  } Desc;
  unsigned uiUncompressedSizesA[4];
  size_t uiParentAndBlack;
  TextureRequest *pLeft, *pRight, **ppRoot, *pNext, *pAuxBatchLink;
  void *Handle;
  NiTexture *spTexture;
  BSFixedString Name;
  volatile unsigned *puiUserTag;
  void *pInputBuffer;
  unsigned uiMinLODOrSlice, uiPriority, uiReqID, uiTotalLoadSize;
  volatile unsigned uiIoTag;
  unsigned uiIoTagValue;
  unsigned short usFirstDesiredChunk, usLastDesiredChunk;
  unsigned eType;
  bool bForceSRGB, bAllowDegrade, bEscalated, bQueueAllocated, bNeedTagSignal, bDegradeInProgress;
};
struct TextureModifyBatch {
  void *batch;
  TextureRequest *pHead;
  TextureRequest **ppTail;
};
struct ReadDescriptor {
  unsigned *puiUncompressedSizesA;
  void *pDestinationBase;
  unsigned short usChunkCount, usDataFileIndex, usFirstDesiredChunk, usLastDesiredChunk;
};
extern TextureRequest *BSTIntrusiveRBTree_TextureRequest_unsigned_int64_Iterate_LeftRight(TextureRequest *);
class Manager {
  char queueAndThreadState[0x98d90];
  TextureRequest *pRootRequest;
  TextureRequest *pLowestRequest;
  void Unlink(TextureRequest *request) {
    if (request == pLowestRequest)
      pLowestRequest = BSTIntrusiveRBTree_TextureRequest_unsigned_int64_Iterate_LeftRight(request);
    BSTIntrusiveRBTree_Remove_BSTextureStreamer(request);
  }

public:
  static unsigned CalculateTotalSrcSize(TextureRequest *);
  void ReleaseRequest(TextureRequest *&);
  BSResource::ErrorCode LoadChunks(TextureRequest *);
  void StartStreamingChunks(TextureRequest *);
  void Schedule(TextureRequest*);
  void HandleModifyRequest(TextureModifyBatch&, TextureModifyBatch&, LocalHeap&, TextureRequest*) throw();
};

struct BSShaderResourceManager {
  struct Methods {
    void* resourceMethods[38];
    bool (*UpdateStreamingTextureToDesiredMipLevel)(BSShaderResourceManager*, NiTexture*, unsigned&, const void*, ReadDescriptor&);
    void (*FinishStreamingTextureUpgade)(BSShaderResourceManager*, NiTexture*);
  }* methods;
};
extern BSShaderResourceManager* IRendererResourceManager_pInstance;
inline void Append(TextureModifyBatch& batch, TextureRequest* req) {
  *batch.ppTail = req;
  batch.ppTail = &req->pNext;
  *batch.ppTail = 0;
}

// src: PC_PDB_2019 0x141cb7100
void Manager::HandleModifyRequest(TextureModifyBatch& arWaitQueue, TextureModifyBatch& arRescheduleQueue,
                                  LocalHeap& arHeap, TextureRequest* apReq) throw()
{
  TextureRequest* request = apReq;
  unsigned uioldLevel = 0;
  Unlink(request);
  NiTexture* ptexture = request->spTexture;
  if (ptexture->spStream) {
    BSGraphics::Texture* pbsgtex = ptexture->pRendererTexture;
    if (pbsgtex) {
      unsigned uidegradeLevel = pbsgtex->uiDegradeLevel;
      unsigned uidesiredDegradeLevel = ptexture->DesiredDegradeLevel;
      if (uidesiredDegradeLevel < uidegradeLevel) {
        BSGraphics::Texture* pnewbsgtex = 0;
        bool bcanupgrade = BSGraphics_gRenderer.TextureUpgrade(pbsgtex, uidesiredDegradeLevel, (ptexture->uiFlags >> 7) & 1, pnewbsgtex);
        ptexture->uiFlags &= ~0x80;
        if (pnewbsgtex != pbsgtex) {
          ptexture->pRendererTexture = pnewbsgtex;
          BSGraphics_gRenderer.DecRef(pbsgtex);
        }
        if (bcanupgrade) {
          request->eType = 3;
          Schedule(request);
          return;
        }
      } else if (uidesiredDegradeLevel > uidegradeLevel) {
        BSGraphics::Texture* pnewbsgtex = BSGraphics_gRenderer.TextureDegrade(pbsgtex, uidesiredDegradeLevel, false);
        if (pnewbsgtex != pbsgtex) {
          ptexture->pRendererTexture = pnewbsgtex;
          BSGraphics_gRenderer.DecRef(pbsgtex);
        }
      }
    }
    ptexture->uiFlags &= ~0x10;
    ReleaseRequest(apReq);
    return;
  }
  MemoryContext context;
  ReadDescriptor readDesc;
  readDesc.puiUncompressedSizesA = request->uiUncompressedSizesA;
  readDesc.pDestinationBase = 0;
  bool read = IRendererResourceManager_pInstance->methods->UpdateStreamingTextureToDesiredMipLevel(IRendererResourceManager_pInstance, request->spTexture, uioldLevel,
      reinterpret_cast<const char*>(&request->Desc) + request->Desc.usChunkOffset, readDesc);
  NiTexture* current = request->spTexture;
  if (uioldLevel > current->DesiredDegradeLevel) {
    if (read) {
      request->Desc.ucMipCount = static_cast<unsigned char>(readDesc.usChunkCount);
      request->Desc.ucDataFileIndex = static_cast<unsigned char>(readDesc.usDataFileIndex);
      request->usFirstDesiredChunk = readDesc.usFirstDesiredChunk;
      request->usLastDesiredChunk = readDesc.usLastDesiredChunk;
      if (CalculateTotalSrcSize(request)) {
        if (request->uiTotalLoadSize < 0x1ffffc0) {
          request->pInputBuffer = arHeap.Allocate(request->uiTotalLoadSize);
          if (request->pInputBuffer) {
            StartStreamingChunks(request);
            Append(arWaitQueue, request);
          } else {
            request->eType = 3;
            Schedule(request);
          }
        } else {
          LoadChunks(request);
          current = request->spTexture;
          goto finish;
        }
      }
      return;
    }
    current->uiFlags &= ~0x10;
    goto release;
  } else if (uioldLevel < current->DesiredDegradeLevel) {
    if (read)
      goto release;
    if (request->puiUserTag) {
      *request->puiUserTag += request->bNeedTagSignal;
      request->bNeedTagSignal = false;
      request = apReq;
      request->bDegradeInProgress = true;
    }
    Append(arRescheduleQueue, request);
    return;
  }
finish:
  IRendererResourceManager_pInstance->methods->FinishStreamingTextureUpgade(IRendererResourceManager_pInstance, current);
release:
  ReleaseRequest(apReq);
}
}
}   // namespace ns_BSTextureStreamer_Manager_HandleModifyRequest

// @f4 0x141cb7530  bsmain/BSTextureStreamer.cpp:343
namespace ns_BSTextureStreamer_zlibStreamDetail_Inflate {
unsigned int inflate(void* lock, unsigned int mode);

struct zlibStreamDetail {
    void* unk00;    // 00
    void* unk08;    // 08
    char zlibStream_next_in[8];   // 10
};

// src: reasoned; true when inflate on the +0x10 lock (mode 2) returns 0 or 1. Name unknown.
bool BSTextureStreamer_zlibStreamDetail_Inflate(zlibStreamDetail* object)
{
    return inflate(object->zlibStream_next_in, 2) < 2;
}
}   // namespace ns_BSTextureStreamer_zlibStreamDetail_Inflate

// @f4 0x141cb7550  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_BSTextureStreamer {
extern unsigned char BSTSingletonSDMOpStaticBuffer_BSTextureStreamer_Manager_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureStreamer;
void* BSTextureStreamer_Manager_ctor(void*);

void BSTSingletonSDM_InitSDM_BSTextureStreamer()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTextureStreamer == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTextureStreamer = BSTextureStreamer_Manager_ctor(BSTSingletonSDMOpStaticBuffer_BSTextureStreamer_Manager_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTextureStreamer

// @f4 0x141cb7580  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_BSTextureStreamer {
extern unsigned char BSTSingletonSDMOpStaticBuffer_BSTextureStreamer_Manager_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureStreamer;
void* BSTextureStreamer_Manager_ctor(void*);

void BSTSingletonSDMBase_InitSDM_BSTextureStreamer()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTextureStreamer == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTextureStreamer = BSTextureStreamer_Manager_ctor(BSTSingletonSDMOpStaticBuffer_BSTextureStreamer_Manager_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSTextureStreamer

// @f4 0x141cb75c0  bsmain/BSTextureStreamer.cpp:303
namespace ns_BSTextureStreamer_zlibStreamDetail_InitStream {
struct zlibStreamDetail;

struct zlibStreamDetail
{
	char pad00[0x10];
	Member10_Object k10;
};

extern __declspec(thread) unsigned int etMemContextS;
unsigned int inflateInit_2(void*, void*, unsigned int);

unsigned char BSTextureStreamer_zlibStreamDetail_InitStream(zlibStreamDetail* apThis)
{
	unsigned int v0 = etMemContextS;
	etMemContextS = 0x2a;
	unsigned int inflateInit = inflateInit_2(&apThis->k10, "1.2.7", 0x58);
	etMemContextS = v0;
	return !inflateInit;
}
}   // namespace ns_BSTextureStreamer_zlibStreamDetail_InitStream

// @f4 0x141cb7630  bsmain/BSTextureStreamer.cpp:287
namespace ns_BSTextureStreamer_zlibStreamDetail_InputAvailable {
struct zlibStreamDetail
{
    bool BSTextureStreamer_zlibStreamDetail_InputAvailable() const;

    uint8_t unk00[0x18];
    uint32_t zlibStream_avail_in; // 0x18
};

// Compares the field with zero.
bool zlibStreamDetail::BSTextureStreamer_zlibStreamDetail_InputAvailable() const
{
    return zlibStream_avail_in != 0;
}
}   // namespace ns_BSTextureStreamer_zlibStreamDetail_InputAvailable

// @f4 0x141cb7640  bscore/bstintrusiverbtree.h:94
namespace ns_BSTIntrusiveRBTree_Insert_LocalHeap {
namespace BSTextureStreamer {
struct LocalHeap {
    struct Block {
        uint64_t uiSizeAndFlags;
        void* pMem;
    };
    struct FreeBlock : Block {
        FreeBlock* pLeft;
        FreeBlock* pRight;
        FreeBlock** ppRoot;
        FreeBlock* pLeftSibling;
        FreeBlock* pRightSibling;
        uint64_t uiParentAndBlack;
    };
    struct FreeBlockAccess {
        static uint64_t GetKey(const FreeBlock* n) {
            return n->uiSizeAndFlags & 0x3FFFFFFFFFFFFFFFULL;
        }
    };
};
}  // namespace BSTextureStreamer

template <class Node, class Key, class Access>
class BSTIntrusiveRBTree : public Access {
    struct LeftRight {};
    struct RightLeft {};

    template <class Dir>
    static bool ResolveInsertUpwards(Node*& arpTreeRoot, Node*& apCurrent, Node*& apParent, Node* apGrandParent);

public:
    static void Insert(Node*& arpTreeRoot, Node* apInsertNode, Node*& arpCurrent);
};


// src: PC_PDB_2019 0x141cb7640
template <>
void BSTIntrusiveRBTree<
    BSTextureStreamer::LocalHeap::FreeBlock,
    uint64_t,
    BSTextureStreamer::LocalHeap::FreeBlockAccess>::Insert(
    BSTextureStreamer::LocalHeap::FreeBlock*& arpTreeRoot,
    BSTextureStreamer::LocalHeap::FreeBlock* apInsertNode,
    BSTextureStreamer::LocalHeap::FreeBlock*& arpCurrent) {
    typedef BSTextureStreamer::LocalHeap::FreeBlock Node;
    typedef BSTextureStreamer::LocalHeap::FreeBlockAccess Access;
    if (!arpTreeRoot) {
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->uiParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    Node* pparent;
    Node* pcurrent = arpTreeRoot;
    uint64_t k = Access::GetKey(apInsertNode);
    bool found = false;
    do {        uint64_t kn = Access::GetKey(pcurrent);

        pparent = pcurrent;
        if (k < kn) {
            pcurrent = pcurrent->pLeft;
        } else if (k > kn) {
            pcurrent = pcurrent->pRight;
        } else {
            arpCurrent = pcurrent;
            found = true;
        }
    } while (pcurrent && !found);

    if (!found) {
        Node* cur = apInsertNode;
        Node* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->uiParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (k < Access::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if ((~par->uiParentAndBlack & 1) != 0) {
            for (;;) {
                Node* pgrandparent = reinterpret_cast<Node*>(par->uiParentAndBlack & ~static_cast<uintptr_t>(1));
                bool done = (par == pgrandparent->pLeft)
                    ? ResolveInsertUpwards<LeftRight>(arpTreeRoot, cur, pparent, pgrandparent)
                    : ResolveInsertUpwards<RightLeft>(arpTreeRoot, cur, pparent, pgrandparent);
                if (done) {
                    break;
                }
                par = pparent;
            }
        }
        arpCurrent = apInsertNode;
    }
}
}   // namespace ns_BSTIntrusiveRBTree_Insert_LocalHeap

// @f4 0x141cb7780  bscore/bstintrusiverbtree.h:94
namespace ns_BSTIntrusiveRBTree_Insert_TextureRequest {
// src: PC_PDB_2019 0x141cb7780

namespace BSTextureStreamer
{
    enum TextureRequestType
    {
        kTextureRequestTypeNone = 0
    };

    struct TextureRequest
    {
        unsigned __int64 Desc[16];
        unsigned int uiUncompressedSizesA[4];
        unsigned __int64 uiParentAndBlack;
        TextureRequest* pLeft;
        TextureRequest* pRight;
        TextureRequest** ppRoot;
        TextureRequest* pNext;
        TextureRequest* pAuxBatchLink;
        void* Handle;
        NiPointer<NiTexture> spTexture;
        BSFixedString Name;
        volatile unsigned int* puiUserTag;
        void* pInputBuffer;
        unsigned int uiMinLODOrSlice;
        unsigned int uiPriority;
        unsigned int uiReqID;
        unsigned int uiTotalLoadSize;
        volatile unsigned int uiIoTag;
        unsigned int uiIoTagValue;
        unsigned short usFirstDesiredChunk;
        unsigned short usLastDesiredChunk;
        TextureRequestType eType;
        bool bForceSRGB;
        bool bAllowDegrade;
        bool bEscalated;
        bool bQueueAllocated;
        bool bNeedTagSignal;
        bool bDegradeInProgress;
    };

    struct TextureRequestAccess
    {
        static unsigned __int64 QKey(const TextureRequest* apReq)
        {
            return ((static_cast<unsigned __int64>(apReq->eType) << 28 | apReq->uiPriority) << 32) | apReq->uiReqID;
        }
    };
}

template <class T0, class TA, class TB>
class BSTIntrusiveRBTree : public TB
{
public:
    struct LeftRight;
    struct RightLeft;

private:
    // Q14: out-of-line callee in the same header does not escape &pparent or &pcurrent
    template <class TDir>
    __declspec(noalias) static bool ResolveInsertUpwards(T0*& arpTreeRoot, T0*& arpCurrent, T0*& arpParent, T0* apGrandParent);

public:
    // src: PC_PDB_2019 0x141cb7780
    static void Insert(T0*& arpTreeRoot, T0* apInsertNode, T0*& arpCurrent)
    {
        if (arpTreeRoot == nullptr)
        {
            apInsertNode->pLeft = nullptr;
            apInsertNode->pRight = nullptr;
            apInsertNode->uiParentAndBlack = 1;
            apInsertNode->ppRoot = &arpTreeRoot;
            arpTreeRoot = apInsertNode;
            arpCurrent = apInsertNode;
        }
        else
        {
            T0* pparent = nullptr;
            T0* pcurrent = arpTreeRoot;
            TA k = TB::QKey(apInsertNode);
            bool found = false;
            do
            {
                pparent = pcurrent;
                TA kn = TB::QKey(pcurrent);
                if (k < kn)
                    pcurrent = pcurrent->pLeft;
                else if (k > kn)
                    pcurrent = pcurrent->pRight;
                else
                {
                    arpCurrent = pcurrent;
                    found = true;
                }
            } while (pcurrent && !found);

            if (!found)
            {
                pcurrent = apInsertNode;
                pcurrent->pLeft = nullptr;
                pcurrent->pRight = nullptr;
                pcurrent->uiParentAndBlack = reinterpret_cast<unsigned __int64>(pparent) & ~1ULL;
                pcurrent->ppRoot = &arpTreeRoot;
                TA parentKey = TB::QKey(pparent);
                // Q14: keeps parentKey distinct across the comparison so k/found match the original register assignment
                std::atomic_signal_fence(std::memory_order_seq_cst);
                if (k < parentKey)
                    pparent->pLeft = apInsertNode;
                else
                    pparent->pRight = apInsertNode;

                bool isRed = !(pparent->uiParentAndBlack & 1);
                if (isRed)
                {
                    while (true)
                    {
                        T0* pgrandparent = reinterpret_cast<T0*>(pparent->uiParentAndBlack & ~1ULL);
                        bool bdone = (pparent == pgrandparent->pLeft)
                            ? ResolveInsertUpwards<LeftRight>(arpTreeRoot, pcurrent, pparent, pgrandparent)
                            : ResolveInsertUpwards<RightLeft>(arpTreeRoot, pcurrent, pparent, pgrandparent);
                        if (bdone)
                            break;
                    }
                }
                arpCurrent = apInsertNode;
            }
        }
    }
};

// src: PC_PDB_2019 0x141cb7780
template void BSTIntrusiveRBTree<BSTextureStreamer::TextureRequest, unsigned __int64, BSTextureStreamer::TextureRequestAccess>::Insert(
    BSTextureStreamer::TextureRequest*& arpTreeRoot,
    BSTextureStreamer::TextureRequest* apInsertNode,
    BSTextureStreamer::TextureRequest*& arpCurrent);
}   // namespace ns_BSTIntrusiveRBTree_Insert_TextureRequest

// @f4 0x141cb7930  bsmain/BSTextureStreamer.cpp:756
namespace ns_BSTextureStreamer_LocalHeap_InsertFreeBlock {
struct FreeBlock   // the members used here
{
    unsigned __int64 uiSizeFlags;   // 0x00
    char pad08[0x20];
    FreeBlock* pLeftSibling;   // 0x28
    FreeBlock* pRightSibling;   // 0x30
};
struct LocalHeap { char pad00[0x8]; FreeBlock* pFreeList; unsigned int uiFreeBlocks; };   // the members used here

uint64_t BSTIntrusiveRBTree_Insert_LocalHeap(uint64_t, FreeBlock*, uint64_t);

void BSTextureStreamer_LocalHeap_InsertFreeBlock(LocalHeap* self, FreeBlock* apFreeBlock)
{
    uint64_t outputValue1 = 0;
    BSTIntrusiveRBTree_Insert_LocalHeap((reinterpret_cast<uint64_t>(&self->pFreeList)), apFreeBlock, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value3 = outputValue1;
    if (value3 == reinterpret_cast<uint64_t>(apFreeBlock)) {
        apFreeBlock->pRightSibling = apFreeBlock;
        apFreeBlock->pLeftSibling = apFreeBlock;
        apFreeBlock->uiSizeFlags = (apFreeBlock->uiSizeFlags | 0x4000000000000000ULL);
        self->uiFreeBlocks = (self->uiFreeBlocks + 1);
        return;
    }
    apFreeBlock->pRightSibling = reinterpret_cast<FreeBlock*>(value3);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value3 + 0x28);
    apFreeBlock->pLeftSibling = reinterpret_cast<FreeBlock*>(value5);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value3 + 0x28);
    *reinterpret_cast<uint64_t*>(value7 + 0x30) = reinterpret_cast<uint64_t>(apFreeBlock);
    *reinterpret_cast<uint64_t*>(value3 + 0x28) = reinterpret_cast<uint64_t>(apFreeBlock);
    self->uiFreeBlocks = (self->uiFreeBlocks + 1);
}
}   // namespace ns_BSTextureStreamer_LocalHeap_InsertFreeBlock

// @f4 0x141cb7b80  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTextureStreamer {
// BSTextureStreamer::Manager: the singleton object (destroyed through its virtual destructor).
class Manager {
public:
    virtual ~Manager();
};

extern Manager* BSTSingletonSDMBase_pinstanceS_BSTextureStreamer_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTextureStreamer::Manager,BSTSingletonSDMOpStaticBuffer>
struct BSTextureStreamer_ManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTextureStreamer_ManagerSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTextureStreamer_global) {
        BSTSingletonSDMBase_pinstanceS_BSTextureStreamer_global->~Manager();
        BSTSingletonSDMBase_pinstanceS_BSTextureStreamer_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTextureStreamer

// @f4 0x141cb7bb0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTextureStreamer {
// BSTextureStreamer::Manager: the singleton object (destroyed through its virtual destructor).
class Manager {
public:
    virtual ~Manager();
};

extern Manager* BSTSingletonSDMBase_pinstanceS_BSTextureStreamer_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTextureStreamer::Manager,BSTSingletonSDMOpStaticBuffer<BSTextureStreamer::Manager>>>
struct BSTextureStreamer_ManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTextureStreamer_ManagerSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTextureStreamer_global) {
        BSTSingletonSDMBase_pinstanceS_BSTextureStreamer_global->~Manager();
        BSTSingletonSDMBase_pinstanceS_BSTextureStreamer_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTextureStreamer

// @f4 0x141cb7be0  bsmain/BSTextureStreamer.cpp:1733
namespace ns_BSTextureStreamer_Manager_LoadChunks_TextureRequest {
struct TextureRequest
{
    uint8_t  unk000[0x0C];
    uint8_t  Desc_ucDataFileIndex;
    uint8_t  Desc_ucChunkCount;
    uint8_t  unk00E[0x72];
    uint64_t unk080;      // 0x80, passed by address
    uint8_t  unk088[0x40];
    void*    spTexture;
    uint8_t  unk0D0[0x18];
    uint32_t uiMinLODOrSlice;
    uint8_t  unk0EC[0x14];
    uint16_t usFirstDesiredChunk;
    uint16_t usLastDesiredChunk;
    uint32_t eType;
};

namespace BSTextureStreamer {
struct Manager;
}
void BSTextureStreamer_Manager_LoadChunks_NiTexture(BSTextureStreamer::Manager* handler, void* unk0C8, TextureRequest* request, uint64_t* unk080,
                   uint32_t unk00D, uint32_t unk00C, uint32_t unk100, uint32_t unk102, bool unk104IsOne,
                   uint32_t unk0E8);

// Unpacks the request's fields and forwards them to the handler's worker function.
void BSTextureStreamer_Manager_LoadChunks_TextureRequest(BSTextureStreamer::Manager* handler, TextureRequest* apReq)
{
    BSTextureStreamer_Manager_LoadChunks_NiTexture(handler, apReq->spTexture, apReq, &apReq->unk080, apReq->Desc_ucChunkCount, apReq->Desc_ucDataFileIndex,
                  apReq->usFirstDesiredChunk, apReq->usLastDesiredChunk, apReq->eType == 1, apReq->uiMinLODOrSlice);
}
}   // namespace ns_BSTextureStreamer_Manager_LoadChunks_TextureRequest

// @f4 0x141cb8040  bssystem/BSTBTreeFile.h:2088
namespace ns_BSBTreeFile_PGFSEDL_MoveToNode_BSTextureStreamer {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

extern "C" void BSBTreeFile_PGFSEDL_MoveToNode_BSTextureStreamer(void* apDest, uint32_t auiDestPos, const void* apSrc, uint32_t auiSrcPos, uint32_t auiCount)
{
    if (auiCount != 0) {
        memcpy_s(static_cast<uint8_t*>(apDest) + (static_cast<uint64_t>(auiDestPos) << 7),
                 auiCount << 7,
                 static_cast<const uint8_t*>(apSrc) + (static_cast<uint64_t>(auiSrcPos) << 7),
                 auiCount << 7);
    }
}
}   // namespace ns_BSBTreeFile_PGFSEDL_MoveToNode_BSTextureStreamer

// @f4 0x141cb8090  bssystem/BSTBTreeFile.h:1619
namespace ns_BSBTreeFile_BPTree_NewPage_BSTextureStreamer {
uint64_t BSBTreeFile_MemoryPager_AllocatePage(uint64_t, uint64_t, unsigned __int64&);

uint64_t BSBTreeFile_BPTree_NewPage_BSTextureStreamer(uint64_t self, uint64_t arResult, unsigned __int64& aruiPageIndex)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self);
    uint64_t    outputValue1 = 0;
    const uint64_t callResult1 = BSBTreeFile_MemoryPager_AllocatePage(value1, reinterpret_cast<uintptr_t>(&outputValue1), aruiPageIndex);
    const uint64_t value4 = outputValue1;
    *reinterpret_cast<uint64_t*>(arResult) = value4;
    return callResult1;
}
}   // namespace ns_BSBTreeFile_BPTree_NewPage_BSTextureStreamer

// @f4 0x141cb80c0  bssystem/BSTBTreeFile.h:1633
namespace ns_BSBTreeFile_BPTree_NewRoot_BSTextureStreamer {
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

void BSBTreeFile_BPTree_NewRoot_BSTextureStreamer(BSBTreeFile_BPTree* apThis, ID* arKey, unsigned __int64 auiRight)
{
	Local8 kLocal8;
	Local20 uinewPage;
	unsigned __int64 v0 = apThis->pFPol;
	uinewPage.u0 = 0;
	kLocal8.u0 = 0;
	unsigned char allocatePage = BSBTreeFile_MemoryPager_AllocatePage(v0, &kLocal8, &uinewPage);
	if (allocatePage)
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
}   // namespace ns_BSBTreeFile_BPTree_NewRoot_BSTextureStreamer

// @f4 0x141cb8160  bscore/bstlocklessqueue.h:289
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_TextureEscalateRequest {
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct BSTLocklessQueue_PtrMultiProdCons {
    void* QueueA[64];
    volatile long uiQueueStart;
    char pad1[124];
    volatile long uiQueueFetched;
    char pad2[124];
    volatile long uiQueueEnd;
};

void* RingQueuePop(BSTLocklessQueue_PtrMultiProdCons* q)
{
    unsigned int i = q->uiQueueStart;
    long tail = q->uiQueueEnd;
    for (;;) {
        if (i == tail)
            return nullptr;
        if (_InterlockedCompareExchange(&q->uiQueueStart, i + 1, i) == i)
            break;
        i = q->uiQueueStart;
        tail = q->uiQueueEnd;
    }

    void** slot = q->QueueA + ((unsigned long)i & 0x3f);
    void* pelement = *slot;
    *slot = nullptr;

    unsigned int j = q->uiQueueFetched;
    for (;;) {
        if (q->QueueA[q->uiQueueFetched & 0x3f] != nullptr)
            break;
        if (q->uiQueueFetched == q->uiQueueStart)
            break;
        if (_InterlockedCompareExchange(&q->uiQueueFetched, j + 1, j) != j)
            break;
        j = q->uiQueueFetched;
    }
    return pelement;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_TextureEscalateRequest

// @f4 0x141cb8210  bscore/bstlocklessqueue.h:289
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_TextureRequest {
struct BSTLocklessQueue_PtrMultiProdCons {
    void* QueueA[0x1000];
    volatile long uiQueueStart;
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
    volatile long uiQueueFetched;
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
    volatile long uiQueueEnd;

    void* BSTLocklessQueue_PtrMultiProdCons_Next_TextureRequest();
};

// Pops the next item from a lock-free ring buffer and advances the read tail.
// src: reasoned name
void* BSTLocklessQueue_PtrMultiProdCons::BSTLocklessQueue_PtrMultiProdCons_Next_TextureRequest() {
    for (;;) {
        unsigned int i = uiQueueStart;
        if (i == uiQueueEnd) {
            return nullptr;
        }
        if (_InterlockedCompareExchange(&uiQueueStart, i + 1, i) == i) {
            void* pelement = QueueA[i & 0xfff];
            QueueA[i & 0xfff] = nullptr;
            unsigned int j = uiQueueFetched;
            if (!QueueA[uiQueueFetched & 0xfff]) {
                do {
                    if (uiQueueFetched == uiQueueStart) {
                        break;
                    }
                    if (_InterlockedCompareExchange(&uiQueueFetched, j + 1, j) != j) {
                        break;
                    }
                    j = uiQueueFetched;
                } while (!QueueA[uiQueueFetched & 0xfff]);
            }
            return pelement;
        }
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_TextureRequest

// @f4 0x141cb82d0  bsmain/bstextureindex.h:206
namespace ns_BSTextureIndex_Index_OnClearRegistry {

class BSAutoWriteLock {
public:
  explicit BSAutoWriteLock(BSReadWriteLock *apLock) throw() : pLock(apLock) { pLock->LockForWrite(); }
  ~BSAutoWriteLock() throw() {
    if (pLock)
      pLock->UnlockWrite();
  }
  BSReadWriteLock *pLock;
};

namespace BSResource {
class Stream {
public:
  virtual ~Stream() throw();
  unsigned uiTotalSize;
  long uiFlags;
  void DecRef() throw() {
    long current = uiFlags;
    long expected, updated;
    do {
      expected = current;
      updated = current - 0x1000;
      current = _InterlockedCompareExchange(&uiFlags, updated, expected);
    } while (current != expected);
    if ((updated & 0xfffff000) == 0)
      delete this;
  }
};
struct ID {
  unsigned uiFile, uiExt, uiDir;
};
}

template <class T> class BSTSmartPointer {
public:
  T *ptr;
  ~BSTSmartPointer() throw() {
    if (ptr)
      ptr->DecRef();
  }
};

template <class T> struct BSTArray {
  T *pBuffer;
  unsigned iAllocSize;
  unsigned pad;
  unsigned iSize;
  static __forceinline void DestructItems(T *apItems, unsigned auiCount) throw() {
    for (unsigned i = 0; i < auiCount; ++i)
      apItems[i].~T();
  }
  __forceinline void clear() throw() {
    if (pBuffer) {
      DestructItems(pBuffer, iSize);
      iSize = 0;
    }
  }
};

extern unsigned int BSTSmallIndexScatterTableUtil_uiInvalidTableA[];
struct BSTSmallIndexScatterTable {
  void *pAccess;
  unsigned int *pTableA;
  unsigned int uiSize;
  unsigned int uiMask;
  unsigned int uiAvail;
  unsigned int uiLastFree;
  void Clear() throw() {
    if (pTableA != BSTSmallIndexScatterTableUtil_uiInvalidTableA) {
      BSTSmallIndexScatterTableUtil::InitializeToUnoccupied(pTableA, uiSize);
      uiAvail = uiSize;
      uiLastFree = uiSize - 1;
    }
  }
};

struct PageRef {
  void *pPage;
  void *pID;
  PageRef() : pPage(0), pID(0) {}
  void Release() { pID = 0; }
};
struct Cursor {
  PageRef PageA[16];
  unsigned uiPosA[16];
  unsigned uiDepth;
  ~Cursor() {
    if (uiDepth) {
      unsigned i = uiDepth - 1;
      do {
        PageA[i].Release();
        uiPosA[i] = 0;
      } while (i-- != 0);
    }
  }
};
struct NOOPFunctor {};
struct BPTree {
  void *pFPol;
  PageRef Root;
  unsigned uiActive, uiDepth;
};
extern void BSBTreeFile_BPTree_CursorClearEach_BSTextureStreamer(BPTree *self, Cursor &arCursor, NOOPFunctor &arFunctor) throw();

namespace BSTextureStreamer {
class Pager;
}
namespace BSGraphics {
struct TextureHeader;
}
namespace BSTextureIndex {
template <class P, class H> class Index {
public:
  BSTSmallIndexScatterTable NameTable;
  BSTArray<BSTSmartPointer<BSResource::Stream> > DataFileA;
  BSResource::ID DataFileNameIDA[256];
  BPTree Tr;
  BSReadWriteLock RWLock;
  void OnClearRegistry();
};
}

// src: PC_PDB_2019 0x141cb82d0
template <>
void BSTextureIndex::Index<BSTextureStreamer::Pager, BSGraphics::TextureHeader>::OnClearRegistry() {
  BSAutoWriteLock lock(&RWLock);
  {
    Cursor cursor = { {}, {}, 0 };
    NOOPFunctor functor;
    BSBTreeFile_BPTree_CursorClearEach_BSTextureStreamer(&Tr, cursor, functor);
  }
  DataFileA.clear();
  NameTable.Clear();
}
}   // namespace ns_BSTextureIndex_Index_OnClearRegistry

// @f4 0x141cb8480  bsmain/BSTextureStreamer.cpp:1878
namespace ns_BSTextureStreamer_Manager_PostLoadChunks {
class NiTexture;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern "C" void BSResource_EntryDB_BSTextureDB_DBTraits_DemandUserCreate_lambda_b91db845(void* a, void* b, void* c, uint32_t d);
extern "C" void BSResource_EntryDB_BSTextureDB_DBTraits_Cancel(void* a, void* b, void* c, uint32_t d);

extern "C" void BSTextureStreamer_Manager_PostLoadChunks(void* rcx, void* arHandle, NiTexture* apTexture, uint32_t aeResult)
{
    void* p = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
    if (aeResult == BSResource::EC_NONE) {
        void* local_r8 = apTexture;
        BSResource_EntryDB_BSTextureDB_DBTraits_DemandUserCreate_lambda_b91db845(p, arHandle, &local_r8, aeResult);
        return;
    }
    BSResource_EntryDB_BSTextureDB_DBTraits_Cancel(p, arHandle, apTexture, aeResult);
}
}   // namespace ns_BSTextureStreamer_Manager_PostLoadChunks

// @f4 0x141cb84d0  bsmain/BSTextureStreamer.cpp:1562
namespace ns_BSTextureStreamer_Manager_ProcessEvent_ClearRegistryEvent {
namespace BSTextureStreamer {
struct Manager;
}
struct CriticalSection;
struct PendingResources;

void BSReadWriteLock_LockForWrite(CriticalSection* lock);
void BSReadWriteLock_UnlockWrite(CriticalSection* lock);
void BSTextureIndex_Index_OnClearRegistry(PendingResources* resources);

struct ResourceLockScope
{
    CriticalSection* lock;

    void Enter(CriticalSection* section)
    {
        lock = section;
        BSReadWriteLock_LockForWrite(lock);
    }

    void Leave()
    {
        if (lock)
        {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

int BSTextureStreamer_Manager_ProcessEvent_Archive2(BSTextureStreamer::Manager* repository)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(repository);
    const size_t lockOffset = 0x98d50;
    const size_t pendingResourcesOffset = 0x98d60;
    ResourceLockScope scope;
    scope.Enter(reinterpret_cast<CriticalSection*>(base + lockOffset));
    BSTextureIndex_Index_OnClearRegistry(reinterpret_cast<PendingResources*>(base + pendingResourcesOffset));
    scope.Leave();
    return Continue;
}
}   // namespace ns_BSTextureStreamer_Manager_ProcessEvent_ClearRegistryEvent

// @f4 0x141cb8520  bsmain/BSTextureStreamer.cpp:1501
namespace ns_BSTextureStreamer_Manager_ProcessEvent_NameFoundEvent {
struct ID
{
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct NameFoundEvent
{
    void* pNameText;
    const ID* rID;
};

struct ResourceLock
{
    uint32_t uiWriterThread;
    uint32_t uiLock;
};

struct ResourceTable
{
    uint8_t tableState[0x20];
    void* pTable;
};

extern uint32_t DDSEXT_uiExt;
extern uint32_t DDXEXT_uiExt;
extern uint32_t GNFEXT_uiExt;

void BSReadWriteLock_LockForWrite(ResourceLock* lock);
void BSReadWriteLock_UnlockWrite(ResourceLock* lock);
void BSTScatterTableBase_SetAtIfNotPresentImpl_BSResource(ResourceTable* table, const ID* key, const ID* value);

struct LockScope
{
    ResourceLock* lock;

    void Enter(ResourceLock* target)
    {
        lock = target;
        BSReadWriteLock_LockForWrite(lock);
    }

    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockWrite(lock);
    }
};

struct Manager
{
    uint8_t cacheStorage[0x98d60];
    ResourceLock resourceLock;
    uint8_t synchronizedState[0xc70];
    ResourceTable resourceTable;

    uint32_t BSTextureStreamer_Manager_ProcessEvent_NameFoundEvent(const NameFoundEvent& event);
};

uint32_t Manager::BSTextureStreamer_Manager_ProcessEvent_NameFoundEvent(const NameFoundEvent& arEvt)
{
    uint32_t type = arEvt.rID->uiExt;
    if (type == DDSEXT_uiExt || type == DDXEXT_uiExt || type == GNFEXT_uiExt)
    {
        LockScope scope;
        scope.Enter(&resourceLock);
        const ID* key = arEvt.rID;
        BSTScatterTableBase_SetAtIfNotPresentImpl_BSResource(&resourceTable, key, key);
        scope.Leave();
    }
    return Continue;
}
}   // namespace ns_BSTextureStreamer_Manager_ProcessEvent_NameFoundEvent

// @f4 0x141cb8ff0  bsmain/BSTextureStreamer.cpp:2482
namespace ns_BSTextureStreamer_Manager_ReleaseBatch {
struct NiTexture
{
    uint8_t pad[0x18];
    uint32_t uiFlags;             // 0x18
};

struct TextureRequest
{
    uint8_t pad0[0xb0];
    TextureRequest* pNext;                 // 0xb0
    uint8_t pad1[0xc8 - 0xb8];
    NiTexture* spTexture;                // 0xc8
};

struct TextureModifyBatch
{
    virtual void v0();
    virtual void AllocRequest();
    virtual void Cleanup();      // 0x10
    TextureRequest* pHead;                 // 0x8
    TextureRequest** ppTail;                // 0x10
};

namespace BSTextureStreamer {
struct Manager;
}

void BSTextureStreamer_Manager_ReleaseRequest(BSTextureStreamer::Manager* self, TextureRequest** node);

static void DoCreateAsyncStream(BSTextureStreamer::Manager* self, TextureModifyBatch* list)
{
    TextureRequest* node = list->pHead;
    list->ppTail = &list->pHead;
    list->pHead = 0;
    while (node)
    {
        TextureRequest* next = node->pNext;
        node->spTexture->uiFlags &= ~0x10u;
        BSTextureStreamer_Manager_ReleaseRequest(self, &node);
        node = next;
    }
}

void BSTextureStreamer_Manager_ReleaseBatch(BSTextureStreamer::Manager* self, TextureModifyBatch* arBatch)
{
    DoCreateAsyncStream(self, arBatch);
    arBatch->Cleanup();
}
}   // namespace ns_BSTextureStreamer_Manager_ReleaseBatch

// @f4 0x141cb9070  bsmain/BSTextureStreamer.cpp:1155
namespace ns_BSTextureStreamer_Manager_ReleaseRequest {
struct NiRefObject {
    virtual void s0();
    virtual void DeleteThis();
};

struct StatCounter {
    volatile int count;
};

extern "C" void* BSResource_RHandleType_operator_assign_TESDataHandler(void*, void*);
extern "C" __int64 BSFixedString_ctor(__int64);
extern "C" void BSFixedString_operator_assign_2(__int64, __int64);
extern "C" void BSFixedString_dtor(__int64);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_TextureRequest(__int64, __int64);

void BSTextureStreamer_Manager_ReleaseRequest(__int64 self, uint8_t** apReq)
{
    uint8_t* req = *apReq;
    StatCounter* stat = (StatCounter*)(*(void**)(req + 0xd8));
    if (stat != 0) {
        unsigned int uitag = stat->count;
        req = *apReq;
        ((StatCounter*)(*(void**)(req + 0xd8)))->count = *(req + 0x10c) + uitag;
    }

    req = *apReq;
    __int64 zero = (unsigned int)0;
    void* obj = *(void**)(req + 0xc8);
    if (obj != 0) {
        *(void**)(req + 0xc8) = (void*)(uintptr_t)zero;
        long n = _InterlockedDecrement((long*)((uint8_t*)obj + 8));
        if (n == 0) {
            ((NiRefObject*)obj)->DeleteThis();
        }
    }

    req = *apReq;
    BSResource_RHandleType_operator_assign_TESDataHandler((void*)(req + 0xc0), (void*)0);

    req = *apReq;
    __int64 temp;
    __int64* pTemp = &temp;
    *(uint64_t*)(req + 0xb0) = (uint64_t)zero;
    __int64 str = BSFixedString_ctor((__int64)pTemp);
    req = *apReq;
    BSFixedString_operator_assign_2((__int64)(req + 0xd0), str);
    BSFixedString_dtor((__int64)pTemp);

    req = *apReq;
    *(uint64_t*)(req + 0xe0) = (uint64_t)zero;
    req = *apReq;
    *(uint64_t*)(req + 0xd8) = (uint64_t)zero;
    req = *apReq;
    *(req + 0x10a) = (uint8_t)zero;
    req = *apReq;
    *(req + 0x10c) = 1;
    req = *apReq;
    *(req + 0x10d) = (uint8_t)zero;

    req = *apReq;
    if (*(req + 0x10b) != (uint8_t)zero) {
        BSTLocklessQueue_PtrMultiProdCons_Add_TextureRequest(self + 0x90280, (__int64)req);
    }

    *apReq = (uint8_t*)(uintptr_t)zero;
}
}   // namespace ns_BSTextureStreamer_Manager_ReleaseRequest

// @f4 0x141cb9170  bscore/bstintrusiverbtree.h:204
namespace ns_BSTIntrusiveRBTree_Remove_LocalHeap {
struct BSTextureStreamer_LocalHeap_FreeBlock {
    uint64_t uiSizeFlags;
    uint64_t pPrev;
    BSTextureStreamer_LocalHeap_FreeBlock* pLeft;
    BSTextureStreamer_LocalHeap_FreeBlock* pRight;
    BSTextureStreamer_LocalHeap_FreeBlock** ppRoot;
    uint64_t pLeftSibling;
    uint64_t pRightSibling;
    uintptr_t uiParentAndBlack;

    BSTextureStreamer_LocalHeap_FreeBlock* GetParent() const {
        return reinterpret_cast<BSTextureStreamer_LocalHeap_FreeBlock*>(uiParentAndBlack & ~static_cast<uintptr_t>(1));
    }
    void SetParent(BSTextureStreamer_LocalHeap_FreeBlock* p) {
        uiParentAndBlack &= static_cast<uintptr_t>(1);
        uiParentAndBlack |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (uiParentAndBlack & 1) != 0;
    }
    bool IsRed() const {
        return (~uiParentAndBlack & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            uiParentAndBlack |= 1;
        } else {
            uiParentAndBlack &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = uiParentAndBlack;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        uiParentAndBlack = v;
    }
};

extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_BSTextureStreamer_LocalHeap_FreeBlock_uint64_FreeBlockAccess_LeftRight(BSTextureStreamer_LocalHeap_FreeBlock** rootPtr, BSTextureStreamer_LocalHeap_FreeBlock*& x, BSTextureStreamer_LocalHeap_FreeBlock*& xParent);
extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_BSTextureStreamer_LocalHeap_FreeBlock_uint64_FreeBlockAccess_RightLeft(BSTextureStreamer_LocalHeap_FreeBlock** rootPtr, BSTextureStreamer_LocalHeap_FreeBlock*& x, BSTextureStreamer_LocalHeap_FreeBlock*& xParent);

// src: reasoned name (intrusive red-black tree node unlink with bit-0 color tag)
void UnlinkTaggedRBNode(BSTextureStreamer_LocalHeap_FreeBlock* node) {
    bool isBlack = node->IsBlack();
    BSTextureStreamer_LocalHeap_FreeBlock** rootPtr = node->ppRoot;
    BSTextureStreamer_LocalHeap_FreeBlock* x;
    BSTextureStreamer_LocalHeap_FreeBlock* pparent;
    BSTextureStreamer_LocalHeap_FreeBlock* y = node;
    BSTextureStreamer_LocalHeap_FreeBlock* cx;
    BSTextureStreamer_LocalHeap_FreeBlock* cp;

    BSTextureStreamer_LocalHeap_FreeBlock* pleftChild = node->pLeft;
    BSTextureStreamer_LocalHeap_FreeBlock* right = 0;
    if (pleftChild == 0) {
        cx = node->pRight;
        x = cx;
    } else {
        right = node->pRight;
        if (right == 0) {
            cx = pleftChild;
            x = cx;
        } else {
            y = right;
            while (y->pLeft != 0) {
                y = y->pLeft;
            }
            cx = y->pRight;
            x = cx;
        }
    }

    if (y == node) {
        cp = node->GetParent();
        pparent = cp;
        if (cx != 0) {
            cx->SetParent(cp);
        }
        if (cp != 0) {
            if (node == cp->pLeft) {
                cp->pLeft = cx;
            } else {
                cp->pRight = cx;
            }
        } else {
            *rootPtr = cx;
        }
    } else {
        pleftChild->SetParent(y);
        y->pLeft = pleftChild;
        if (right == y) {
            cp = y;
            pparent = cp;
        } else {
            cp = y->GetParent();
            pparent = cp;
            if (cx != 0) {
                cx->SetParent(cp);
            }
            cp->pLeft = cx;
            y->pRight = right;
            right->SetParent(y);
        }
        BSTextureStreamer_LocalHeap_FreeBlock* nodeParent = node->GetParent();
        if (nodeParent != 0) {
            if (node == nodeParent->pLeft) {
                nodeParent->pLeft = y;
            } else {
                nodeParent->pRight = y;
            }
        } else {
            *rootPtr = y;
        }
        y->SetParent(nodeParent);
        bool boldsuccessorBlack = y->IsBlack();
        y->SetBlack(isBlack);
        isBlack = boldsuccessorBlack;
    }

    if (isBlack) {
        bool done = false;
        while (!done && cx != *rootPtr && (cx == 0 || cx->IsBlack())) {
            if (cx == cp->pLeft) {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_BSTextureStreamer_LocalHeap_FreeBlock_uint64_FreeBlockAccess_LeftRight(rootPtr, x, pparent);
            } else {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_BSTextureStreamer_LocalHeap_FreeBlock_uint64_FreeBlockAccess_RightLeft(rootPtr, x, pparent);
            }
            if (!done) {
                cx = x;
                cp = pparent;
            } else {
                cx = x;
            }
        }
        if (cx != 0) {
            cx->SetBlack(true);
        }
    }
}
}   // namespace ns_BSTIntrusiveRBTree_Remove_LocalHeap

// @f4 0x141cb9310  bscore/bstintrusiverbtree.h:204
namespace ns_BSTIntrusiveRBTree_Remove_TextureRequest {
struct BSTextureStreamer_TextureRequest;
extern "C" bool BSTIntrusiveRBTree_RebalanceAfterRemove_BSTextureStreamer_TextureRequest_uint64_TextureRequestAccess_LeftRight(BSTextureStreamer_TextureRequest** root, BSTextureStreamer_TextureRequest** fixNode, BSTextureStreamer_TextureRequest** fixParent);
extern "C" bool BSTIntrusiveRBTree_RebalanceAfterRemove_BSTextureStreamer_TextureRequest_uint64_TextureRequestAccess_RightLeft(BSTextureStreamer_TextureRequest** root, BSTextureStreamer_TextureRequest** fixNode, BSTextureStreamer_TextureRequest** fixParent);

struct BSTextureStreamer_TextureRequest {
    uint8_t pad_0[0x90];
    uintptr_t uiParentAndBlack;
    BSTextureStreamer_TextureRequest* pLeft;
    BSTextureStreamer_TextureRequest* pRight;
    BSTextureStreamer_TextureRequest** ppRoot;
};

// Unlinks and rebalances a red-black tree node.
// src: reasoned name
void UnlinkRBNode(BSTextureStreamer_TextureRequest* z) {
    bool isBlack = (z->uiParentAndBlack & 1) != 0;
    BSTextureStreamer_TextureRequest** pptreeRoot = z->ppRoot;
    BSTextureStreamer_TextureRequest* pleftChild = z->pLeft;
    BSTextureStreamer_TextureRequest* y = z;
    BSTextureStreamer_TextureRequest* fixNode;
    BSTextureStreamer_TextureRequest* pparent;
    BSTextureStreamer_TextureRequest* fn;
    BSTextureStreamer_TextureRequest* fp;
    BSTextureStreamer_TextureRequest* nRight;

    if (!pleftChild) {
        fn = z->pRight;
        fixNode = fn;
    } else {
        nRight = z->pRight;
        if (!nRight) {
            fn = pleftChild;
            fixNode = fn;
        } else {
            y = nRight;
            while (y->pLeft) {
                y = y->pLeft;
            }
            fn = y->pRight;
            fixNode = fn;
        }
    }

    if (y == z) {
        fp = (BSTextureStreamer_TextureRequest*)(z->uiParentAndBlack & ~(uintptr_t)1);
        pparent = fp;
        if (fn) {
            fn->uiParentAndBlack &= 1;
            fn->uiParentAndBlack |= (uintptr_t)fp;
        }
        if (fp) {
            if (z == fp->pLeft) {
                fp->pLeft = fn;
            } else {
                fp->pRight = fn;
            }
        } else {
            *pptreeRoot = fn;
        }
    } else {
        pleftChild->uiParentAndBlack &= 1;
        pleftChild->uiParentAndBlack |= (uintptr_t)y;
        y->pLeft = pleftChild;
        if (nRight == y) {
            fp = y;
            pparent = fp;
        } else {
            fp = (BSTextureStreamer_TextureRequest*)(y->uiParentAndBlack & ~(uintptr_t)1);
            pparent = fp;
            if (fn) {
                fn->uiParentAndBlack &= 1;
                fn->uiParentAndBlack |= (uintptr_t)fp;
            }
            fp->pLeft = fn;
            y->pRight = nRight;
            nRight->uiParentAndBlack &= 1;
            nRight->uiParentAndBlack |= (uintptr_t)y;
        }
        BSTextureStreamer_TextureRequest* premoveParent = (BSTextureStreamer_TextureRequest*)(z->uiParentAndBlack & ~(uintptr_t)1);
        if (premoveParent) {
            if (z == premoveParent->pLeft) {
                premoveParent->pLeft = y;
            } else {
                premoveParent->pRight = y;
            }
        } else {
            *pptreeRoot = y;
        }
        y->uiParentAndBlack &= 1;
        y->uiParentAndBlack |= (uintptr_t)premoveParent;
        bool boldsuccessorBlack = (y->uiParentAndBlack & 1) != 0;
        if (isBlack) y->uiParentAndBlack |= 1;
        else y->uiParentAndBlack &= ~(uintptr_t)1;
        isBlack = boldsuccessorBlack;
    }

    if (isBlack) {
        bool stop = false;
        while (!stop) {
            if (fn == *pptreeRoot) break;
            if (fn && (fn->uiParentAndBlack & 1) == 0) break;
            if ((fn == fp->pLeft)
                ? BSTIntrusiveRBTree_RebalanceAfterRemove_BSTextureStreamer_TextureRequest_uint64_TextureRequestAccess_LeftRight(pptreeRoot, &fixNode, &pparent)
                : BSTIntrusiveRBTree_RebalanceAfterRemove_BSTextureStreamer_TextureRequest_uint64_TextureRequestAccess_RightLeft(pptreeRoot, &fixNode, &pparent)) {
                fn = fixNode;
                break;
            }
            fn = fixNode;
            fp = pparent;
        }
        if (fn) {
            fn->uiParentAndBlack |= 1;
        }
    }
}
}   // namespace ns_BSTIntrusiveRBTree_Remove_TextureRequest

// @f4 0x141cb9510  bssystem/BSTBTreeFile.h:621
namespace ns_BSBTreeFile_PageBasics_BSResource_ID_4096_RemoveAt {
struct Object;

struct Object
{
	char pad00[0xffc];
	unsigned int uffc;
};

unsigned __int64 BSBTreeFile_PageBasics_BSResource_ID_4096_ShiftLeft(Object*, unsigned int, unsigned int);

void BSBTreeFile_PageBasics_BSResource_ID_4096_RemoveAt(Object* apNode, unsigned int auiPos)
{
	unsigned int v0 = apNode->uffc - 1;
	unsigned __int64 shiftLeft = BSBTreeFile_PageBasics_BSResource_ID_4096_ShiftLeft(apNode, auiPos - 1, v0);
	unsigned __int64 v1 = shiftLeft;
	apNode->uffc = v0;
}
}   // namespace ns_BSBTreeFile_PageBasics_BSResource_ID_4096_RemoveAt

// @f4 0x141cb9540  bsmain/BSTextureStreamer.cpp:779
namespace ns_BSTextureStreamer_LocalHeap_RemoveFreeBlock {
struct BSTextureStreamer_LocalHeap_FreeBlock {
    uint64_t uiSizeFlags;
    uint64_t pPrev;
    BSTextureStreamer_LocalHeap_FreeBlock* pLeft;
    BSTextureStreamer_LocalHeap_FreeBlock* pRight;
    BSTextureStreamer_LocalHeap_FreeBlock** ppRoot;
    BSTextureStreamer_LocalHeap_FreeBlock* pLeftSibling;
    BSTextureStreamer_LocalHeap_FreeBlock* pRightSibling;
    uintptr_t uiParentAndBlack;
};

struct BSTextureStreamer_LocalHeap {
    uint64_t pMemoryBase;
    BSTextureStreamer_LocalHeap_FreeBlock* pFreeList;
    int32_t uiFreeBlocks;
};

void UnlinkTaggedRBNode(BSTextureStreamer_LocalHeap_FreeBlock* node);

void remove_node(BSTextureStreamer_LocalHeap* tree, BSTextureStreamer_LocalHeap_FreeBlock* apFreeBlock) {
    if (apFreeBlock->uiSizeFlags & 0x4000000000000000ULL) {
        BSTextureStreamer_LocalHeap_FreeBlock* next = apFreeBlock->pRightSibling;
        if (next != apFreeBlock) {
            BSTextureStreamer_LocalHeap_FreeBlock** rootPtr = &tree->pFreeList;
            next->uiParentAndBlack = (apFreeBlock->uiParentAndBlack & 1) ? (next->uiParentAndBlack | 1) : (next->uiParentAndBlack & ~1ULL);
            BSTextureStreamer_LocalHeap_FreeBlock* parent = (BSTextureStreamer_LocalHeap_FreeBlock*)(apFreeBlock->uiParentAndBlack & ~1ULL);
            next->uiParentAndBlack = (next->uiParentAndBlack & 1) | (uintptr_t)parent;
            if (!parent) {
                *rootPtr = next;
            } else if (parent->pLeft == apFreeBlock) {
                parent->pLeft = next;
            } else {
                parent->pRight = next;
            }
            BSTextureStreamer_LocalHeap_FreeBlock* left = apFreeBlock->pLeft;
            next->pLeft = left;
            if (left) {
                left->uiParentAndBlack = (left->uiParentAndBlack & 1) | (uintptr_t)next;
            }
            BSTextureStreamer_LocalHeap_FreeBlock* right = apFreeBlock->pRight;
            next->pRight = right;
            if (right) {
                right->uiParentAndBlack = (right->uiParentAndBlack & 1) | (uintptr_t)next;
            }
            next->uiSizeFlags |= 0x4000000000000000ULL;
            next->ppRoot = rootPtr;
            next->pLeftSibling = apFreeBlock->pLeftSibling;
            apFreeBlock->pLeftSibling->pRightSibling = next;
            apFreeBlock->uiSizeFlags &= ~0x4000000000000000ULL;
            --tree->uiFreeBlocks;
            return;
        }
        UnlinkTaggedRBNode(apFreeBlock);
        apFreeBlock->uiSizeFlags &= ~0x4000000000000000ULL;
    } else {
        apFreeBlock->pRightSibling->pLeftSibling = apFreeBlock->pLeftSibling;
        apFreeBlock->pLeftSibling->pRightSibling = apFreeBlock->pRightSibling;
    }
    --tree->uiFreeBlocks;
}
}   // namespace ns_BSTextureStreamer_LocalHeap_RemoveFreeBlock

// @f4 0x141cb9660  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_BSTextureStreamer {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* blk);
struct BSTObjectArena_Page {
    char cBuffer[0x22000];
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
void BSTObjectArena_RemoveHeadPage_BSTextureStreamer(BSTObjectArena* q, bool abFreeMemory) {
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
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSTextureStreamer

// @f4 0x141cb9c60  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_BSTextureStreamer {
struct Page;
struct BSTObjectArena   // the members used here
{
    char pad00[0x8];
    Page** ppTail;   // 0x08
    Page* pCurr;   // 0x10
    Page* pAvail;   // 0x18
    char* pCurrAddPos;   // 0x20
    char* pCurrHeadPos;   // 0x28
    unsigned int Size;   // 0x30
};

extern "C" uint8_t* BSTObjectArenaHeapAlloc_Allocate(void* alloc, uint32_t sz);

void* BSTObjectArena_Reserve_BSTextureStreamer(BSTObjectArena* pool)
{
    Page* cur_blk = pool->pCurr;
    if (!cur_blk || reinterpret_cast<uint8_t*>(pool->pCurrAddPos) == reinterpret_cast<uint8_t*>(cur_blk) + 139264) {
        uint8_t* blk = reinterpret_cast<uint8_t*>(pool->pAvail);
        if (blk) {
            pool->pAvail = reinterpret_cast<Page*>(*reinterpret_cast<uint8_t**>(blk + 139264));
        } else {
            blk = BSTObjectArenaHeapAlloc_Allocate(pool, 139272);
        }
        if (blk) {
            *reinterpret_cast<uint8_t**>(blk + 139264) = nullptr;
            *reinterpret_cast<uint8_t**>(pool->ppTail) = blk;
            pool->ppTail = reinterpret_cast<Page**>(blk + 139264);
        }
        pool->pCurr = reinterpret_cast<Page*>(blk);
        pool->pCurrAddPos = reinterpret_cast<char*>(blk);
        if (!pool->pCurrHeadPos) {
            pool->pCurrHeadPos = reinterpret_cast<char*>(blk);
        }
    }
    void* presult = pool->pCurrAddPos;
    ++(pool->Size);
    pool->pCurrAddPos = reinterpret_cast<char*>(static_cast<uint8_t*>(presult) + 272);
    return presult;
}
}   // namespace ns_BSTObjectArena_Reserve_BSTextureStreamer

// @f4 0x141cb9d00  bsmain/BSTextureStreamer.cpp:319
int inflateReset_2(void* p);

bool BSTextureStreamer_zlibStreamDetail_Reset(char* self)
{
    return inflateReset_2(self + 0x10) == 0;
}

// @f4 0x141cb9d30  bsmain/BSTextureStreamer.cpp:1133
namespace ns_BSTextureStreamer_Manager_Schedule {
struct TextureRequest
{
    unsigned char unk00[0xec];
    uint32_t uiPriority;
    uint32_t uiReqID;
    unsigned char unk_f4[0x10];
    int32_t eType;
};

struct Manager
{
    unsigned char unk00[0x98d90];
    uint64_t pRootRequest;
    TextureRequest* pLowestRequest;
    void Schedule(TextureRequest* entry);
};

void BSTIntrusiveRBTree_Insert_TextureRequest(void* slot, void* value, uint64_t* key);

void Manager::Schedule(TextureRequest* apReq)
{
    TextureRequest* current = this->pLowestRequest;

    if (current != 0)
    {
        uint64_t currentKey = ((uint64_t)((int64_t)current->eType << 0x1c) | current->uiPriority) << 0x20 | current->uiReqID;
        uint64_t entryKey   = ((uint64_t)((int64_t)apReq->eType << 0x1c) | apReq->uiPriority) << 0x20 | apReq->uiReqID;

        if (entryKey < currentKey)
            this->pLowestRequest = apReq;
    }
    else
    {
        this->pLowestRequest = apReq;
    }

    uint64_t pcurr;
    BSTIntrusiveRBTree_Insert_TextureRequest(&pRootRequest, apReq, &pcurr);
}
}   // namespace ns_BSTextureStreamer_Manager_Schedule

// @f4 0x141cb9db0  bsmain/BSTextureStreamer.cpp:1202
namespace ns_BSTextureStreamer_Manager_ScheduleList {
namespace BSTextureStreamer
{
struct Manager
{
    char pad0[0x98D98];
    int64_t pLowestRequest; // +0x98D98
};
}

void BSTIntrusiveRBTree_Insert_TextureRequest(uint64_t, uint64_t, uint64_t);

void BSTextureStreamer_Manager_ScheduleList(int64_t self,int64_t *appList)
{
  int64_t value2;

  uint8_t auStackX_10 [8];
  int64_t value1 = *appList;
  while (value1 != 0) {
    *appList = *(int64_t *)(value1 + 0xb0);
    *(uint64_t *)(value1 + 0xb0) = 0;
    value2 = reinterpret_cast<BSTextureStreamer::Manager*>(self)->pLowestRequest;
    if ((value2 == 0) ||
       ((((int64_t)*(int *)(value1 + 0x104) << 0x1c | (uint64_t)*(uint32_t *)(value1 + 0xec)) << 0x20 |
        (uint64_t)*(uint32_t *)(value1 + 0xf0)) <
        (((int64_t)*(int *)(value2 + 0x104) << 0x1c | (uint64_t)*(uint32_t *)(value2 + 0xec)) << 0x20 |
        (uint64_t)*(uint32_t *)(value2 + 0xf0)))) {
      reinterpret_cast<BSTextureStreamer::Manager*>(self)->pLowestRequest = value1;
    }
    BSTIntrusiveRBTree_Insert_TextureRequest((uint64_t)(self + 0x98d90),(uint64_t)(value1),(uint64_t)(auStackX_10));
    value1 = *appList;
  }
}
}   // namespace ns_BSTextureStreamer_Manager_ScheduleList

// @f4 0x141cb9ee0  bssystem/BSTBTreeFile.h:1770
namespace ns_BSBTreeFile_PGFSEDL_Search_BSTextureStreamer {
// src: PC_PDB_2019 0x141cb9ee0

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
bool PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::Search(const LeafNode* apNode, const BSResource::ID& arKey, uint32_t& aruiPos) {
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
}   // namespace ns_BSBTreeFile_PGFSEDL_Search_BSTextureStreamer

// @f4 0x141cba000  bsmain/BSTextureStreamer.cpp:256
namespace ns_BSTextureStreamer_zlibStreamDetail_SetAllocators {
struct zlibStreamDetail;

struct zlibStreamDetail
{
	char pad00[0x40];
	unsigned __int64 zlibStream_zalloc;
	unsigned __int64 zlibStream_zfree;
	unsigned __int64 zlibStream_opaque;
};

void BSTextureStreamer_zlibStreamDetail_SetAllocators(zlibStreamDetail* apThis, unsigned __int64 alloc, unsigned __int64 dealloc)
{
	apThis->zlibStream_zalloc = alloc;
	apThis->zlibStream_zfree = dealloc;
	apThis->zlibStream_opaque = 0;
}
}   // namespace ns_BSTextureStreamer_zlibStreamDetail_SetAllocators

// @f4 0x141cba020  bscore/BSTScatterTable.h:1120
namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_BSResource {
// An owner of the hash table the lookup runs against.  src: reasoned name
struct BSTScatterTableBase {
    uint64_t unknown00;             // 0x00
    unsigned char unknown08[0x18];  // 0x08
    void* pTable;                    // 0x20
};

extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, const void* data, int32_t length, uint32_t seed);
extern "C" int32_t BSTScatterTableKernel_SetAtIfNotPresent_BSResource(BSTScatterTableBase* owner, void* table, uint32_t hash, const void* key, void* value,
                                 void* entry);
extern "C" void BSTScatterTableBase_Rehash_BSResource_ID(BSTScatterTableBase* owner);

// Inserts or looks the key up, retrying after the owner flushes.  src: reasoned name
bool TableOwner_InsertOrFind(BSTScatterTableBase* owner, const void* aKey, void* aValue)
{
    uint16_t entry;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, aKey, 0xc, 0);
    uint32_t cachedHash = hash;
    int32_t status = BSTScatterTableKernel_SetAtIfNotPresent_BSResource(owner, owner->pTable, cachedHash, aKey, aValue, &entry);
    while (status == 0) {
        BSTScatterTableBase_Rehash_BSResource_ID(owner);
        status = BSTScatterTableKernel_SetAtIfNotPresent_BSResource(owner, owner->pTable, cachedHash, aKey, aValue, &entry);
    }
    return status == 1;
}
}   // namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_BSResource

// @f4 0x141cba0d0  bsmain/BSTextureStreamer.cpp:273
namespace ns_BSTextureStreamer_zlibStreamDetail_SetAvailableIn {
struct zlibStreamDetail
{
    uint8_t unk00[0x18];
    uint32_t zlibStream_avail_in; // 0x18
};

// Sets the 32-bit field at offset 0x18.
void BSTextureStreamer_zlibStreamDetail_SetAvailableIn(zlibStreamDetail* object, uint32_t aSize)
{
    object->zlibStream_avail_in = aSize;
}
}   // namespace ns_BSTextureStreamer_zlibStreamDetail_SetAvailableIn

// @f4 0x141cba0e0  bsmain/BSTextureStreamer.cpp:555
namespace ns_BSTextureStreamer_Stream_SetAvailableOut {
struct StreamDetailI
{
    virtual void unk00();
    virtual void SetAllocators();
    virtual void SetTotalOut();
    virtual void SetAvailableIn();
    virtual void Call(); // slot 4
};

struct Stream
{
    void BSTextureStreamer_Stream_SetAvailableOut();

    StreamDetailI* target; // 0x00
};

// Forwards to the target.
void Stream::BSTextureStreamer_Stream_SetAvailableOut()
{
    target->Call();
}
}   // namespace ns_BSTextureStreamer_Stream_SetAvailableOut

// @f4 0x141cba0f0  bsmain/BSTextureStreamer.cpp:280
namespace ns_BSTextureStreamer_zlibStreamDetail_SetAvailableOut {
struct zlibStreamDetail
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int zlibStream_avail_in;
    int zlibStream_total_in;
    int unk20;
    int unk24;
    int zlibStream_avail_out;
};
void BSTextureStreamer_zlibStreamDetail_SetAvailableOut(zlibStreamDetail* record, unsigned int aSize)
{
    record->zlibStream_avail_out = aSize;
}
}   // namespace ns_BSTextureStreamer_zlibStreamDetail_SetAvailableOut

// @f4 0x141cba100  bsmain/BSTextureStreamer.cpp:722
// Sets or clears the low bit of the object's flag word.
namespace BSTextureStreamer {
struct LocalHeap {
struct FreeBlock
{
    char padding[0x38];
    unsigned __int64 uiParentAndBlack;
};
};
}

void BSTextureStreamer_LocalHeap_FreeBlockAccess_SetBlack(BSTextureStreamer::LocalHeap::FreeBlock* apBlock, bool abBlack)
{
    if (abBlack)
        apBlock->uiParentAndBlack |= 1ULL;
    else
        apBlock->uiParentAndBlack &= ~1ULL;
}

// @f4 0x141cba110  bsmain/BSTextureStreamer.cpp:1033
// src: PDB 1.10.155 name BSTextureStreamer::TextureRequestAccess::SetBlack; description (ours): sets or clears one field bit according to the requested state.
namespace BSTextureStreamer
{
struct TextureRequest
{
    char pad0[0x90];
    unsigned __int64 uiParentAndBlack; // +0x90
};
}

void BSTextureStreamer_TextureRequestAccess_SetBlack(uint64_t* apReq, bool abBlack) {
    if (abBlack) {
        reinterpret_cast<BSTextureStreamer::TextureRequest*>(apReq)->uiParentAndBlack |= 0x1;
    } else {
        reinterpret_cast<BSTextureStreamer::TextureRequest*>(apReq)->uiParentAndBlack &= ~0x1;
    }
}

// @f4 0x141cba130  bsmain/BSTextureStreamer.cpp:535
namespace ns_BSTextureStreamer_Stream_SetInputBuffer {
struct StreamDetailI
{
    virtual void unk00();
    virtual void SetAllocators();
    virtual void SetTotalOut();
    virtual void SetAvailableIn();
    virtual void SetAvailableOut();
    virtual void InputAvailable();
    virtual void Call(); // slot 6
};

struct Stream
{
    void BSTextureStreamer_Stream_SetInputBuffer();

    StreamDetailI* target; // 0x00
};

// Forwards to the target.
void Stream::BSTextureStreamer_Stream_SetInputBuffer()
{
    target->Call();
}
}   // namespace ns_BSTextureStreamer_Stream_SetInputBuffer

// @f4 0x141cba140  bsmain/BSTextureStreamer.cpp:295
// mov qword ptr [rcx + 0x10], rdx. // src: reasoned name

void BSTextureStreamer_zlibStreamDetail_SetInputBuffer(void* self, void* apBuffer, void* a3, void* a4)
{
    *(void**)((char*)self + 0x10) = apBuffer;
}

// @f4 0x141cba150  bsmain/BSTextureStreamer.cpp:738
// mov qword ptr [rcx + 0x10], rdx. // src: reasoned name

void BSTextureStreamer_LocalHeap_FreeBlockAccess_SetLeftChild(void* apBlock, void* apChild, void* a3, void* a4)
{
    *(void**)((char*)apBlock + 0x10) = apChild;
}

// @f4 0x141cba160  bsmain/BSTextureStreamer.cpp:1049
namespace ns_BSTextureStreamer_TextureRequestAccess_SetLeftChild {
struct TextureRequest {
    char m_pad_0x0[0x98];
    void* pRight;
};

void BSTextureStreamer_TextureRequestAccess_SetLeftChild(TextureRequest* apReq, void* apChild) { apReq->pRight = apChild; }
}   // namespace ns_BSTextureStreamer_TextureRequestAccess_SetLeftChild

// @f4 0x141cba170  bscore/bstintrusiverbtree.h:30
// mov qword ptr [rcx + 0x18], rdx. // src: reasoned name

void BSTIntrusiveRBTree_LeftRight_SetOtherSide_LocalHeap(void* apParent, void* apChild, void* a3, void* a4)
{
    *(void**)((char*)apParent + 0x18) = apChild;
}

// @f4 0x141cba180  bscore/bstintrusiverbtree.h:30
namespace ns_BSTIntrusiveRBTree_LeftRight_SetOtherSide_TextureRequest {
struct TextureRequest {
    char m_pad_0x0[0xa0];
    void* pLeft;
};

void BSTIntrusiveRBTree_LeftRight_SetOtherSide_TextureRequest(TextureRequest* apParent, void* apChild) { apParent->pLeft = apChild; }
}   // namespace ns_BSTIntrusiveRBTree_LeftRight_SetOtherSide_TextureRequest

// @f4 0x141cba190  bscore/bstintrusiverbtree.h:38
// mov qword ptr [rcx + 0x10], rdx. // src: reasoned name

void BSTIntrusiveRBTree_RightLeft_SetOtherSide_LocalHeap(void* apParent, void* apChild, void* a3, void* a4)
{
    *(void**)((char*)apParent + 0x10) = apChild;
}

// @f4 0x141cba1a0  bscore/bstintrusiverbtree.h:38
namespace ns_BSTIntrusiveRBTree_RightLeft_SetOtherSide_TextureRequest {
struct TextureRequest {
    char m_pad_0x0[0x98];
    void* pLeft;
};

void BSTIntrusiveRBTree_RightLeft_SetOtherSide_TextureRequest(TextureRequest* apParent, void* apChild) { apParent->pLeft = apChild; }
}   // namespace ns_BSTIntrusiveRBTree_RightLeft_SetOtherSide_TextureRequest

// @f4 0x141cba1b0  bsmain/BSTextureStreamer.cpp:540
namespace ns_BSTextureStreamer_Stream_SetOutputBuffer {
struct StreamDetailI
{
    virtual void unk00();
    virtual void SetAllocators();
    virtual void SetTotalOut();
    virtual void SetAvailableIn();
    virtual void SetAvailableOut();
    virtual void InputAvailable();
    virtual void SetInputBuffer();
    virtual void InitStream();
    virtual void Uninitialize();
    virtual void Reset();
    virtual void GetTotalOut();
    virtual void Call(); // slot 11
};

struct Stream
{
    void BSTextureStreamer_Stream_SetOutputBuffer();

    StreamDetailI* target; // 0x00
};

// Forwards to the target.
void Stream::BSTextureStreamer_Stream_SetOutputBuffer()
{
    target->Call();
}
}   // namespace ns_BSTextureStreamer_Stream_SetOutputBuffer

// @f4 0x141cba1c0  bsmain/BSTextureStreamer.cpp:335
// mov qword ptr [rcx + 0x20], rdx. // src: reasoned name

void BSTextureStreamer_zlibStreamDetail_SetOutputBuffer(void* self, void* apBuffer, void* a3, void* a4)
{
    *(void**)((char*)self + 0x20) = apBuffer;
}

// @f4 0x141cba1d0  bsmain/BSTextureStreamer.cpp:728
namespace ns_BSTextureStreamer_LocalHeap_FreeBlockAccess_SetParent {
struct FreeBlock;

struct FreeBlock
{
	char pad00[0x38];
	unsigned __int64 uiParentAndBlack;
};

void BSTextureStreamer_LocalHeap_FreeBlockAccess_SetParent(FreeBlock* apBlock, unsigned __int64 apParent)
{
	apBlock->uiParentAndBlack &= 1;
	apBlock->uiParentAndBlack |= apParent;
}
}   // namespace ns_BSTextureStreamer_LocalHeap_FreeBlockAccess_SetParent

// @f4 0x141cba1e0  bsmain/BSTextureStreamer.cpp:1039
namespace ns_BSTextureStreamer_TextureRequestAccess_SetParent {
struct TextureRequest;

struct TextureRequest
{
	char pad00[0x90];
	unsigned __int64 uiParentAndBlack;
};

void BSTextureStreamer_TextureRequestAccess_SetParent(TextureRequest* apReq, unsigned __int64 apParent)
{
	apReq->uiParentAndBlack &= 1;
	apReq->uiParentAndBlack |= apParent;
}
}   // namespace ns_BSTextureStreamer_TextureRequestAccess_SetParent

// @f4 0x141cba1f0  bsmain/BSTextureStreamer.cpp:724
void BSTextureStreamer_LocalHeap_FreeBlockAccess_SetRed(void *apBlock, uint8_t abRed) {
  uint64_t *flags =
      reinterpret_cast<uint64_t *>(static_cast<char *>(apBlock) + 0x38);
  if (abRed) {
    *flags &= ~1ULL;
  } else {
    *flags |= 1;
  }
}

// @f4 0x141cba200  bsmain/BSTextureStreamer.cpp:1035
namespace ns_BSTextureStreamer_TextureRequestAccess_SetRed {
struct TextureRequest {
    char unk00[0x90];
    unsigned long long uiParentAndBlack;  // 90
};

// src: reasoned; clears bit 0 of the flags when the argument is true, sets it otherwise. Name unknown.
void BSTextureStreamer_TextureRequestAccess_SetRed(TextureRequest* apReq, bool abRed)
{
    if (abRed) {
        apReq->uiParentAndBlack &= ~1ull;
        return;
    }
    apReq->uiParentAndBlack |= 1;
}
}   // namespace ns_BSTextureStreamer_TextureRequestAccess_SetRed

// @f4 0x141cba220  bsmain/BSTextureStreamer.cpp:740
// mov qword ptr [rcx + 0x18], rdx. // src: reasoned name

void BSTextureStreamer_LocalHeap_FreeBlockAccess_SetRightChild(void* apBlock, void* apChild, void* a3, void* a4)
{
    *(void**)((char*)apBlock + 0x18) = apChild;
}

// @f4 0x141cba230  bsmain/BSTextureStreamer.cpp:1051
namespace ns_BSTextureStreamer_TextureRequestAccess_SetRightChild {
struct TextureRequest {
    char m_pad_0x0[0xa0];
    void* ppRoot;
};

void BSTextureStreamer_TextureRequestAccess_SetRightChild(TextureRequest* apReq, void* apChild) { apReq->ppRoot = apChild; }
}   // namespace ns_BSTextureStreamer_TextureRequestAccess_SetRightChild

// @f4 0x141cba240  bsmain/BSTextureStreamer.cpp:744
// mov qword ptr [rcx + 0x20], rdx. // src: reasoned name

void BSTextureStreamer_LocalHeap_FreeBlockAccess_SetRootPtr(void* apBlock, void* appRoot, void* a3, void* a4)
{
    *(void**)((char*)apBlock + 0x20) = appRoot;
}

// @f4 0x141cba250  bsmain/BSTextureStreamer.cpp:1055
namespace ns_BSTextureStreamer_TextureRequestAccess_SetRootPtr {
struct TextureRequest {
    char m_pad_0x0[0xa8];
    void* pLeft;
};

void BSTextureStreamer_TextureRequestAccess_SetRootPtr(TextureRequest* apReq, void* appRoot) { apReq->pLeft = appRoot; }
}   // namespace ns_BSTextureStreamer_TextureRequestAccess_SetRootPtr

// @f4 0x141cba260  bsmain/BSTextureStreamer.cpp:504
void BSTextureStreamer_Stream_SetStreamDetail(__int64* destination, __int64 apDetail)
{
    *destination = apDetail;
}

// @f4 0x141cba270  bscore/bstintrusiverbtree.h:29
struct BSTextureStreamer_LocalHeap_FreeBlock {
  uint64_t  uiSizeFlags;
  void *pPrev;
  void *pLeft;
};

void BSTIntrusiveRBTree_LeftRight_SetThisSide_LocalHeap(BSTextureStreamer_LocalHeap_FreeBlock *apParent, void *apChild) {
  apParent->pLeft = apChild;
}

// @f4 0x141cba280  bscore/bstintrusiverbtree.h:29
namespace ns_BSTIntrusiveRBTree_LeftRight_SetThisSide_TextureRequest {
struct TextureRequest {
    char m_pad_0x0[0x98];
    void* pRight;
};

void BSTIntrusiveRBTree_LeftRight_SetThisSide_TextureRequest(TextureRequest* apParent, void* apChild) { apParent->pRight = apChild; }
}   // namespace ns_BSTIntrusiveRBTree_LeftRight_SetThisSide_TextureRequest

// @f4 0x141cba290  bscore/bstintrusiverbtree.h:37
// mov qword ptr [rcx + 0x18], rdx. // src: reasoned name

void BSTIntrusiveRBTree_RightLeft_SetThisSide_LocalHeap(void* apParent, void* apChild, void* a3, void* a4)
{
    *(void**)((char*)apParent + 0x18) = apChild;
}

// @f4 0x141cba2a0  bscore/bstintrusiverbtree.h:37
namespace ns_BSTIntrusiveRBTree_RightLeft_SetThisSide_TextureRequest {
struct TextureRequest {
    char m_pad_0x0[0xa0];
    void* pRight;
};

void BSTIntrusiveRBTree_RightLeft_SetThisSide_TextureRequest(TextureRequest* apParent, void* apChild) { apParent->pRight = apChild; }
}   // namespace ns_BSTIntrusiveRBTree_RightLeft_SetThisSide_TextureRequest

// @f4 0x141cba2b0  bsmain/BSTextureStreamer.cpp:545
namespace ns_BSTextureStreamer_Stream_SetTotalOut {
struct StreamDetailI
{
    virtual void unk00();
    virtual void SetAllocators();
    virtual void Call(); // slot 2
};

struct Stream
{
    void BSTextureStreamer_Stream_SetTotalOut();

    StreamDetailI* target; // 0x00
};

// Forwards to the target.
void Stream::BSTextureStreamer_Stream_SetTotalOut()
{
    target->Call();
}
}   // namespace ns_BSTextureStreamer_Stream_SetTotalOut

// @f4 0x141cba2c0  bsmain/BSTextureStreamer.cpp:266
namespace ns_BSTextureStreamer_zlibStreamDetail_SetTotalOut {
struct zlibStreamDetail
{
    uint8_t unk00[0x2C];
    uint32_t zlibStream_total_out; // 0x2C
};

// Sets the 32-bit field at offset 0x2C.
void BSTextureStreamer_zlibStreamDetail_SetTotalOut(zlibStreamDetail* object, uint32_t aSize)
{
    object->zlibStream_total_out = aSize;
}
}   // namespace ns_BSTextureStreamer_zlibStreamDetail_SetTotalOut

// @f4 0x141cba2d0  bssystem/BSTBTreeFile.h:2116
namespace ns_BSBTreeFile_PGFSEDL_ShiftLeft {
extern "C" __declspec(dllimport) int __cdecl memmove_s(void* dest, size_t destSize, const void* src, size_t count);

struct Elem
{
    char data[0x80];
};

struct Table
{
    Elem items[1];

    void BSBTreeFile_PGFSEDL_ShiftLeft(uint32_t index, uint32_t end);
};

void Table::BSBTreeFile_PGFSEDL_ShiftLeft(uint32_t auiStart, uint32_t auiEnd)
{
    uint32_t uishift = auiEnd - auiStart;
    if (uishift)
    {
        uint32_t bytes = uishift * sizeof(Elem);
        memmove_s(items + auiStart, bytes, items + auiStart + 1, bytes);
    }
}
}   // namespace ns_BSBTreeFile_PGFSEDL_ShiftLeft

// @f4 0x141cba300  bssystem/BSTBTreeFile.h:285
namespace ns_BSBTreeFile_PageBasics_BSResource_ID_4096_ShiftLeft {
// Removes entry a_index from two parallel arrays (12-byte entries at +0x000, 8-byte entries at +0x998) by shifting the
// entries up to a_end down by one.

struct ID
{
	uint32_t uiFile;  // 00
	uint32_t uiExt;  // 04
	uint32_t uiDir;  // 08
};

struct BSBTreeFile_PageBasics_BSResource_ID_4096_InteriorNode
{
	void BSBTreeFile_PageBasics_BSResource_ID_4096_ShiftLeft(uint32_t a_index, uint32_t a_end);

	ID KeyA[204];  // 000
	uint64_t unk990;  // 990
	uint64_t values[1];    // 998
};

void BSBTreeFile_PageBasics_BSResource_ID_4096_InteriorNode::BSBTreeFile_PageBasics_BSResource_ID_4096_ShiftLeft(uint32_t auiStart, uint32_t auiEnd)
{
	uint32_t count = auiEnd - auiStart;
	if (count) {
		uint32_t entryBytes = count * 12;
		uint32_t uishiftPageIndexSize = count * 8;
		memmove_s(&KeyA[auiStart], entryBytes, &KeyA[auiStart] + 1, entryBytes);
		memmove_s(&values[auiStart], uishiftPageIndexSize, &values[auiStart] + 1, uishiftPageIndexSize);
	}
}
}   // namespace ns_BSBTreeFile_PageBasics_BSResource_ID_4096_ShiftLeft

// @f4 0x141cba3c0  bsmain/BSTextureStreamer.cpp:1367
namespace ns_BSTextureStreamer_Manager_StartStreamingChunks {
class BSReadWriteLock {
public:
    void LockForRead() throw();
    void UnlockRead() throw();
    unsigned uiWriterThread;
    volatile unsigned uiLock;
};

namespace BSResource {
class Stream {
public:
    virtual ~Stream() throw();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual unsigned DoPrefetchAt(unsigned __int64 uiBytes, unsigned __int64 uiOffset, unsigned uiPriority) const;
    virtual unsigned DoStartTaggedPrioritizedRead(void* apBuffer, unsigned __int64 uiBytes, unsigned __int64 uiOffset, unsigned uiPriority,
                                                  volatile unsigned* apCompletionTagOut, unsigned& arCompletionTagWaitValue,
                                                  BSEventFlag* apEventFlag) const throw();

    unsigned uiTotalSize;
    long uiFlags;

    bool IsWritable() const { return (uiFlags & 1) != 0; }
    unsigned StartTaggedPrioritizedRead(void* apBuffer, unsigned __int64 uiBytes, unsigned __int64 uiOffset, unsigned uiPriority,
                                        volatile unsigned* apCompletionTagOut, unsigned& arCompletionTagWaitValue,
                                        BSEventFlag* apEventFlag) const throw() {
        if (IsWritable())
            return 8;
        return DoStartTaggedPrioritizedRead(apBuffer, uiBytes, uiOffset, uiPriority, apCompletionTagOut, arCompletionTagWaitValue, apEventFlag);
    }
    void IncRef() throw() {
        long current = uiFlags;
        long expected;
        do {
            expected = current;
            current = _InterlockedCompareExchange(&uiFlags, expected + 0x1000, expected);
        } while (current != expected);
    }
    void DecRef() throw() {
        long current = uiFlags;
        long expected, updated;
        do {
            expected = current;
            updated = current - 0x1000;
            current = _InterlockedCompareExchange(&uiFlags, updated, expected);
        } while (current != expected);
        if ((updated & 0xfffff000) == 0)
            delete this;
    }
};
}
template <class T>
class BSTSmartPointer {
public:
    T* pPtr;
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() throw() {
        if (pPtr)
            pPtr->DecRef();
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& rhs) throw() {
        T* old = pPtr;
        if (old != rhs.pPtr) {
            pPtr = rhs.pPtr;
            if (pPtr)
                pPtr->IncRef();
            if (old)
                old->DecRef();
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
};

struct RenderGlobals {
    char pad00[0x108];
    unsigned uiFrameTag;
};
extern RenderGlobals* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

namespace BSTextureStreamer {
struct ChunkDesc {
    unsigned __int64 uiDataFileOffset;
    unsigned uiSize;
    char pad0c[0xc];
};
struct RequestDesc {
    char pad00[0xc];
    unsigned char ucDataFileIndex;
    unsigned char pad0d;
    unsigned short usChunkOffset;
    char pad10[0x70];
};
struct TextureRequest {
    RequestDesc Desc;
    unsigned uiUncompressedSizesA[4];
    uintptr_t uiParentAndBlack;
    TextureRequest *pLeft, *pRight, **ppRoot, *pNext, *pAuxBatchLink;
    void* Handle;
    void* spTexture;
    const char* Name;
    volatile unsigned* puiUserTag;
    void* pInputBuffer;
    unsigned uiMinLODOrSlice, uiPriority, uiReqID, uiTotalLoadSize;
    volatile unsigned uiIoTag;
    unsigned uiIoTagValue;
    unsigned short usFirstDesiredChunk, usLastDesiredChunk;
    int eType;
    bool bForceSRGB, bAllowDegrade, bEscalated, bQueueAllocated, bNeedTagSignal, bDegradeInProgress;

    const ChunkDesc& GetChunk(unsigned auiIndex) const {
        return *reinterpret_cast<const ChunkDesc*>(reinterpret_cast<const char*>(this) + (Desc.usChunkOffset + static_cast<size_t>(auiIndex) * sizeof(ChunkDesc)));
    }
};

class Manager {
public:
    virtual unsigned ThreadProc();

    char pad08[0x98d80 - 8];
    void* pThreadZStream;
    void* pThreadShadowBuffer;
    TextureRequest* pRootRequest;
    TextureRequest* pLowestRequest;
    BSEventFlag HasWork;
    BSEventFlag AnyTextureComplete;
    BSReadWriteLock StreamArrayLock;
    void* Pg;
    char pad98dc0[0x20];
    BSTSmartPointer<BSResource::Stream>* Tr_DataFileA_pBuffer;
    unsigned Tr_DataFileA_iAllocSize;
    unsigned pad98dec;
    unsigned Tr_DataFileA_iSize;

    void StartStreamingChunks(TextureRequest* apReq);
    bool GetStream(unsigned auiIndex, BSTSmartPointer<BSResource::Stream>& aspStream) throw() {
        bool bFound = auiIndex < Tr_DataFileA_iSize;
        if (bFound)
            aspStream = Tr_DataFileA_pBuffer[auiIndex];
        return bFound;
    }
};
}
using namespace BSTextureStreamer;

// src: PC_PDB_2019 0x141cba3c0
void Manager::StartStreamingChunks(TextureRequest* apReq)
{
    BSTSmartPointer<BSResource::Stream> spStream;
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(StreamArrayLock);
    if (GetStream(apReq->Desc.ucDataFileIndex, spStream)) {
        char* psrcBuffer = static_cast<char*>(apReq->pInputBuffer);
        apReq->uiIoTag = 0;
        apReq->uiIoTagValue = 0;
        unsigned priority = apReq->bEscalated ? 0 : (apReq->uiPriority << 8) | BSTSingletonSDMBase_pinstanceS_BSTextureDB->uiFrameTag;
        unsigned uiError = 0;
        unsigned uiLast = apReq->usLastDesiredChunk;
        for (unsigned curr = apReq->usFirstDesiredChunk; curr <= uiLast && uiError == 0; ++curr) {
            const ChunkDesc& chunk = apReq->GetChunk(curr);
            uiError = spStream->StartTaggedPrioritizedRead(psrcBuffer, chunk.uiSize, chunk.uiDataFileOffset, priority, &apReq->uiIoTag, apReq->uiIoTagValue, &HasWork);
            psrcBuffer += chunk.uiSize;
        }
        apReq->bEscalated = false;
    }
}
}   // namespace ns_BSTextureStreamer_Manager_StartStreamingChunks

// @f4 0x141cba5c0  bsmain/BSTextureStreamer.cpp:2470
namespace ns_BSTextureStreamer_Manager_SubmitBatch {
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_TextureRequest(void* self, void* ptr);
extern "C" void* imp_SetEvent;

struct Manager {
    uint8_t unk00[0x98da0];
    void* HasWork;
};

struct TextureModifyBatch {
    uint64_t unk00;
    void* pHead;
    void* ppTail;
};

extern "C" bool BSTextureStreamer_Manager_SubmitBatch(Manager* self, TextureModifyBatch* arBatch)
{
    void** slot = &arBatch->pHead;
    if (arBatch->pHead != nullptr) {
        BSTLocklessQueue_PtrMultiProdCons_Add_TextureRequest(reinterpret_cast<uint8_t*>(self) + 0x88080, arBatch->pHead);
        arBatch->ppTail = slot;
        *slot = nullptr;
        reinterpret_cast<int(__stdcall*)(void*)>(imp_SetEvent)(self->HasWork);
    }
    return true;
}
}   // namespace ns_BSTextureStreamer_Manager_SubmitBatch

// @f4 0x141cbad00  bsmain/BSTextureStreamer.cpp:2447
namespace ns_BSTextureStreamer_Manager_TryAddToBatch {
// src: PC_PDB_2019 0x141cbad00 (declaration types; members are read and written at byte offsets)

uint8_t* BSFixedString_operator_assign(uint8_t*, uint8_t*);

bool BSTextureStreamer_Manager_TryAddToBatch(uint8_t* self, uint8_t* arBatch, uint8_t* apTexture, uint8_t* apTag, uint32_t aPriorityOffset)
{
    uint64_t t0;
    uint64_t preq;
    uint8_t* t2;
    uint64_t t3;
    if ((uint64_t)apTexture != (uint64_t)0) {
        t0 = *(uint64_t*)(arBatch);
        preq = (uint64_t)((BSTextureStreamer::TextureModifyBatch *)arBatch)->AllocRequest();
        t2 = *(uint8_t**)((uint8_t*)t0 + 0x8);
        if (preq != (uint64_t)0) {
            t3 = *(uint64_t*)((uint8_t*)preq + 0xc8);
            if (t3 != (uint64_t)apTexture) {
                _InterlockedIncrement((long*)(apTexture + 0x8));
                *(uint64_t*)((uint8_t*)preq + 0xc8) = (uint64_t)apTexture;
                if (t3 != (uint64_t)0) {
                    ((NiRefObject *)t3)->DecRefCount();
                }
            }
            *(uint32_t*)((uint8_t*)preq + 0x104) = 0;
            *(uint32_t*)((uint8_t*)preq + 0xec) = (aPriorityOffset + 9);
            BSFixedString_operator_assign((uint8_t*)(preq + (uint64_t)0xd0), (apTexture + 0x10));
            *(uint64_t*)((uint8_t*)preq + 0xd8) = (uint64_t)apTag;
            *((uint8_t*)preq + 0x10c) = (uint8_t)0x1;
            *(uint64_t*)((uint8_t*)*(uint64_t*)(arBatch + 0x10)) = preq;
            *(uint64_t*)(arBatch + 0x10) = (preq + (uint64_t)0xb0);
            *(uint64_t*)((uint8_t*)(preq + (uint64_t)0xb0)) = (uint64_t)0;
            return true;
        } else {
            return false;
        }
    } else {
        return false;
    }
}
}   // namespace ns_BSTextureStreamer_Manager_TryAddToBatch

// @f4 0x141cbade0  bssystem/BSTBTreeFile.h:1837
namespace ns_BSBTreeFile_PGFSEDL_TryInsertAt_BSTextureStreamer {
struct Element
{
    char data[0x80];
};

struct Source;

void BSTextureStreamer_NativeDesc_BSGraphics_TextureHeader_ctor(Element* element, const Source* source) throw();

struct Table
{
    bool BSBTreeFile_PGFSEDL_TryInsertAt_BSTextureStreamer(const Source* source, uint32_t index);

    Element elements[0x1f];   // 0x00
    char pad[0x7c];
    uint32_t count : 31;                // 0xffc
    uint32_t flag : 1;
};

bool Table::BSBTreeFile_PGFSEDL_TryInsertAt_BSTextureStreamer(const Source* arEntry, uint32_t auiPos)
{
    uint32_t used = count;
    if (used < 30)
    {
        uint32_t tail = used - auiPos;
        if (tail != 0)
        {
            Element* from = &elements[auiPos];
            memmove_s(from + 1, tail << 7, from, tail << 7);
        }
        Element* slot = &elements[auiPos];
        if (slot)
            BSTextureStreamer_NativeDesc_BSGraphics_TextureHeader_ctor(slot, arEntry);
        count = used + 1;
        flag = 1;
        return true;
    }
    return false;
}
}   // namespace ns_BSBTreeFile_PGFSEDL_TryInsertAt_BSTextureStreamer

// @f4 0x141cbae70  bssystem/BSTBTreeFile.h:1990
namespace ns_BSBTreeFile_PGFSEDL_TryRemoveAt_BSTextureStreamer {
// src: PC_PDB_2019 0x141cbae70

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
bool PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::TryRemoveAt(LeafNode* __restrict apNode, BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>& arPrev, uint32_t auiPos, uint32_t& aruiUnderflow) {
    typedef BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader> EntryT;
    uint32_t count = GetLeafCount(apNode);
    if (auiPos < count) {
        --count;
        EntryT* p = apNode->EntryA + auiPos;
        arPrev = *p;
        p->~EntryT();
        ShiftLeft(apNode, auiPos, count);
        SetLeafCount(apNode, count);
        aruiUnderflow = count < HalfEntries ? 1U : 0U;
        return true;
    }
    return false;
}
}
}   // namespace ns_BSBTreeFile_PGFSEDL_TryRemoveAt_BSTextureStreamer

// @f4 0x141cbaf20  bssystem/BSTBTreeFile.h:1823
namespace ns_BSBTreeFile_PGFSEDL_TryReplaceAt_BSTextureStreamer {
struct Slot
{
    char data[128];
};

void BSTextureStreamer_NativeDesc_BSGraphics_TextureHeader_operator_assign(void* dst, void* src);

bool BSBTreeFile_PGFSEDL_TryReplaceAt_BSTextureStreamer(Slot* apNode, void* arEntry, uint32_t auiPos, void* arPrevious)
{
    Slot* slot = apNode + auiPos;
    BSTextureStreamer_NativeDesc_BSGraphics_TextureHeader_operator_assign(arPrevious, slot);
    BSTextureStreamer_NativeDesc_BSGraphics_TextureHeader_operator_assign(slot, arEntry);
    return true;
}
}   // namespace ns_BSBTreeFile_PGFSEDL_TryReplaceAt_BSTextureStreamer

// @f4 0x141cbaf60  bssystem/BSTBTreeFile.h:2015
namespace ns_BSBTreeFile_PGFSEDL_Underflow_BSTextureStreamer {
namespace BSResource {
struct FileID {
    uint32_t uiFile;
    uint32_t uiExt;
};

struct ID : public FileID {
    ID& operator=(const ID& arID) {
        uiDir = arID.uiDir;
        const uint64_t uiKey = (static_cast<uint64_t>(arID.uiExt) << 32) | arID.uiFile;
        uiFile = static_cast<uint32_t>(uiKey);
        uiExt = static_cast<uint32_t>(uiKey >> 32);
        return *this;
    }

    uint32_t uiDir;
};
}  // namespace BSResource

namespace BSGraphics {
struct TextureHeader {
    uint8_t Data[0x60];
};
}  // namespace BSGraphics

namespace BSTextureStreamer {
template <class T>
struct NativeDesc {
    BSResource::ID kID;
    uint32_t uiReserved;
    T kHeader;
    uint64_t uiReserved2;
    const char* pName;
};
}  // namespace BSTextureStreamer

namespace BSBTreeFile {

template <class Key, uint32_t PAGE_SIZE>
struct PageBasics {
    // An interior page: the separating keys, then the child pages, then the key count.
    struct InteriorNode {
        Key KeyA[(PAGE_SIZE - 16) / (sizeof(Key) + 8)];
        uint64_t ChildA[(PAGE_SIZE - 16) / (sizeof(Key) + 8) + 1];
        uint32_t uiReserved;
        uint32_t uiFlags;
    };
};

template <class Entry, class Key, uint32_t PAGE_SIZE>
struct PGFSEDL : public PageBasics<Key, PAGE_SIZE> {
    typedef typename PageBasics<Key, PAGE_SIZE>::InteriorNode InteriorNode;
    typedef Entry EntryType;

    enum {
        MAX_ENTRIES = (PAGE_SIZE - 4) / sizeof(Entry),
        MIN_ENTRIES = MAX_ENTRIES / 2
    };

    // A leaf page: the entries, then the entry count with the leaf bit on top.
    struct LeafNode {
        uint32_t GetCount() const { return uiFlags & 0x7FFFFFFF; }
        void SetCount(uint32_t auiCount) { uiFlags = auiCount | 0x80000000; }

        Entry EntryA[MAX_ENTRIES];
        uint8_t Pad[PAGE_SIZE - 4 - MAX_ENTRIES * sizeof(Entry)];
        uint32_t uiFlags;
    };

    static LeafNode* Underflow(LeafNode* __restrict apLeft, LeafNode* __restrict apRight, LeafNode* __restrict apNode,
                               InteriorNode* __restrict apParent, uint32_t auiPos, uint32_t& aruiRemoved);

private:
    static void MoveToNode(LeafNode* __restrict apDest, uint32_t auiDestPos, LeafNode* __restrict apSource, uint32_t auiSourcePos,
                           uint32_t auiCount) {
        if (auiCount) {
            const uint32_t uiSize = auiCount * sizeof(Entry);
            memcpy_s(&apDest->EntryA[auiDestPos], uiSize, &apSource->EntryA[auiSourcePos], uiSize);
        }
    }
};

}  // namespace BSBTreeFile

typedef BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096> TexturePolicy;

// src: PC_PDB_2019 0x141cbaf60
// Rebalances a leaf that fell below half full: borrow an entry from a sibling with spares, or merge with one and return
// the emptied page.
template <>
TexturePolicy::LeafNode* TexturePolicy::Underflow(LeafNode* __restrict apLeft, LeafNode* __restrict apRight, LeafNode* __restrict apNode,
                                                  InteriorNode* __restrict apParent, uint32_t auiParentPos, uint32_t& aruiDirtyMask) {
    uint32_t uileftActive = apLeft ? apLeft->GetCount() : 0;
    uint32_t uirightActive = apRight ? apRight->GetCount() : 0;
    uint32_t uiNode = apNode->GetCount();
    LeafNode* pResult = nullptr;
    if (uirightActive > MIN_ENTRIES) {
        apParent->KeyA[auiParentPos] = apRight->EntryA[0].kID;
        MoveToNode(apNode, uiNode, apRight, 0, 1);
        const uint32_t uiRightCount = uirightActive - 1;
        if (uiRightCount) {
            const uint32_t uiSize = uiRightCount * sizeof(EntryType);
            memmove_s(&apRight->EntryA[0], uiSize, &apRight->EntryA[1], uiSize);
        }
        apRight->SetCount(uiRightCount);
        apNode->SetCount(uiNode + 1);
        aruiDirtyMask = 2;
    } else if (uileftActive > MIN_ENTRIES) {
        const uint32_t uiLeftCount = uileftActive - 1;
        if (uiNode) {
            const uint32_t uiSize = uiNode * sizeof(EntryType);
            memmove_s(&apNode->EntryA[1], uiSize, &apNode->EntryA[0], uiSize);
        }
        MoveToNode(apNode, 0, apLeft, uiLeftCount, 1);
        apLeft->SetCount(uiLeftCount);
        apNode->SetCount(uiNode + 1);
        apParent->KeyA[auiParentPos - 1] = apLeft->EntryA[uiLeftCount - 1].kID;
        aruiDirtyMask = 1;
    } else if (uirightActive) {
        MoveToNode(apNode, uiNode, apRight, 0, uirightActive);
        apNode->SetCount(uiNode + uirightActive);
        pResult = apRight;
    } else if (uileftActive) {
        MoveToNode(apLeft, uileftActive, apNode, 0, uiNode);
        apLeft->SetCount(uiNode + uileftActive);
        aruiDirtyMask = 1;
        pResult = apNode;
    }
    return pResult;
}
}   // namespace ns_BSBTreeFile_PGFSEDL_Underflow_BSTextureStreamer

// @f4 0x141cbb190  bssystem/BSTBTreeFile.h:643
namespace ns_BSBTreeFile_PageBasics_BSResource_ID_4096_Underflow {
struct TreeKey {
    unsigned uiFile;
    unsigned uiExt;
    unsigned uiDir;
    void copyFrom(const TreeKey& source) {
        memcpy_s(this, sizeof(*this), &source, sizeof(source));
    }
};

struct ArchiveTreePage {
    TreeKey keys[204];
    ArchiveTreePage* children[205];
    unsigned char reserved[4];
    unsigned count;

};
typedef ArchiveTreePage TreePage;

extern void BSBTreeFile_PageBasics_BSResource_ID_4096_ShiftLeft(TreePage*, unsigned first, unsigned last);
extern void BSBTreeFile_PageBasics_BSResource_ID_4096_ShiftRight(TreePage*, unsigned first, unsigned last);
extern void BSBTreeFile_PageBasics_BSResource_ID_4096_MoveToNode(TreePage*, unsigned dest, const TreePage*, unsigned first, unsigned count);

enum ChangedSibling { NoSibling, LeftSibling, RightSibling };

TreePage* BSBTreeFile_PageBasics_BSResource_ID_4096_Underflow(TreePage* apLeft, TreePage* apRight, TreePage* apNode, unsigned auiDelPos,
                        TreePage* apParent, unsigned auiParentPos, ChangedSibling& aruiDirtyMask)
{
    unsigned uileftActive = apLeft ? apLeft->count : 0;
    unsigned rightCount = apRight ? apRight->count : 0;
    unsigned uinodeActive = apNode->count;
    unsigned index = auiDelPos - 1;
    TreePage* retired = 0;
    if (rightCount > 102) {
        unsigned uinewRightActive = rightCount - 1;
        unsigned tail = uinodeActive - index - 1;
        if (tail) {
            unsigned keyBytes = tail * unsigned(sizeof(TreeKey));
            unsigned childBytes = tail * unsigned(sizeof(TreePage*));
            memmove_s(apNode->keys + index, keyBytes, apNode->keys + index + 1, keyBytes);
            memmove_s(apNode->children + index + 1, childBytes, apNode->children + index + 2, childBytes);
        }
        (apNode->keys + uinodeActive)[-1].copyFrom(apParent->keys[auiParentPos]);
        apNode->children[uinodeActive] = apRight->children[0];
        apParent->keys[auiParentPos].copyFrom(apRight->keys[0]);
        apRight->children[0] = apRight->children[1];
        BSBTreeFile_PageBasics_BSResource_ID_4096_ShiftLeft(apRight, 0, uinewRightActive);
        apRight->count = uinewRightActive;
        aruiDirtyMask = RightSibling;
    } else if (uileftActive > 102) {
        unsigned uinewLeftActive = uileftActive - 1;
        unsigned uiparentKeyPos = auiParentPos - 1;
        BSBTreeFile_PageBasics_BSResource_ID_4096_ShiftRight(apNode, 0, index);
        apNode->children[1] = apNode->children[0];
        apNode->keys[0].copyFrom(apParent->keys[uiparentKeyPos]);
        apNode->children[0] = apLeft->children[uileftActive];
        apParent->keys[uiparentKeyPos].copyFrom(apLeft->keys[uinewLeftActive]);
        apLeft->count = uinewLeftActive;
        aruiDirtyMask = LeftSibling;
    } else if (rightCount) {
        BSBTreeFile_PageBasics_BSResource_ID_4096_ShiftLeft(apNode, index, uinodeActive - 1);
        (apNode->keys + uinodeActive)[-1].copyFrom(apParent->keys[auiParentPos]);
        apNode->children[uinodeActive] = apRight->children[0];
        BSBTreeFile_PageBasics_BSResource_ID_4096_MoveToNode(apNode, uinodeActive, apRight, 0, rightCount);
        apNode->count = uinodeActive + rightCount;
        retired = apRight;
    } else if (uileftActive) {
        unsigned uileftDest = uileftActive + 1;
        apLeft->keys[uileftActive].copyFrom((apParent->keys + auiParentPos)[-1]);
        apLeft->children[uileftDest] = apNode->children[0];
        BSBTreeFile_PageBasics_BSResource_ID_4096_MoveToNode(apLeft, uileftDest, apNode, 0, index);
        BSBTreeFile_PageBasics_BSResource_ID_4096_MoveToNode(apLeft, uileftDest + index, apNode, auiDelPos, uinodeActive - auiDelPos);
        apLeft->count = uileftActive + uinodeActive;
        aruiDirtyMask = LeftSibling;
        retired = apNode;
    }
    return retired;
}
}   // namespace ns_BSBTreeFile_PageBasics_BSResource_ID_4096_Underflow

// @f4 0x141cbb4c0  bsmain/BSTextureStreamer.cpp:312
namespace ns_BSTextureStreamer_zlibStreamDetail_Uninitialize {
struct zlibStreamDetail;

struct zlibStreamDetail
{
    uint8_t pad0[0x10];
    unsigned char zlibStream[0x58]; // +0x10
};

void inflateEnd_2(void*);

void BSTextureStreamer_zlibStreamDetail_Uninitialize(zlibStreamDetail* apArg1)
{
    inflateEnd_2(apArg1->zlibStream);
}
}   // namespace ns_BSTextureStreamer_zlibStreamDetail_Uninitialize

// @f4 0x141cbb4d0  bsmain/BSTextureStreamer.cpp:1145
namespace ns_BSTextureStreamer_Manager_Unschedule {
struct Manager;

struct Manager
{
	char pad00[0x98d98];
	unsigned __int64 pLowestRequest;
    void Unschedule(unsigned __int64 auiArg1);
};

unsigned __int64 BSTIntrusiveRBTree_TextureRequest_unsigned_int64_Iterate_LeftRight(unsigned __int64);
void BSTIntrusiveRBTree_Remove_BSTextureStreamer(unsigned __int64);

void Manager::Unschedule(unsigned __int64 apReq)
{
	if (apReq == pLowestRequest)
	{
	unsigned __int64 bSTextureStreamer = BSTIntrusiveRBTree_TextureRequest_unsigned_int64_Iterate_LeftRight(apReq);
	pLowestRequest = bSTextureStreamer;
	}
	BSTIntrusiveRBTree_Remove_BSTextureStreamer(apReq);
}
}   // namespace ns_BSTextureStreamer_Manager_Unschedule

// @f4 0x141cbb510  bsmain/BSTextureStreamer.cpp:1931
namespace ns_BSTextureStreamer_Manager_WaitForStreamedHandle {
class NiTexture;
namespace BSTextureDB { struct DBTraits; }

namespace BSResource {
    enum ErrorCode { kNone, kNotExist };
    struct FileID { unsigned int uiFile, uiExt; };
    struct ID : FileID { unsigned int uiDir; };
    struct EntryBase {
        ID NameID;
        long Ctrl;
    };
    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase*);
    };
    template<class T, class Args> class Entry : public EntryBase {};
    template<class Traits> class EntryDB;
    template<class Traits, class DB> struct EntryDBTraits { struct CArgs; };
    template<class E, class DB> class RHandleType {
    public:
        E* pEntry;
    };
    template<class E> class EntryQueue {
    public:
        void Push(E*);
        char pad[24];
    };
}
static __forceinline bool Pending(const void* owner, BSResource::EntryBase* e)
{
    if (!owner) return false;
    unsigned int s = (unsigned int)e->Ctrl & 0x70000000u;
    if (s == 0x20000000u || s == 0x10000000u) return true;
    return false;
}

namespace BSTextureStreamer {
    typedef BSResource::EntryDB<BSTextureDB::DBTraits> TextureDB;
    typedef BSResource::Entry<NiPointer<NiTexture>,
        BSResource::EntryDBTraits<BSTextureDB::DBTraits, TextureDB>::CArgs> TextureEntry;
    typedef BSResource::RHandleType<TextureEntry, TextureDB> TextureHandle;
    struct TextureEscalateRequest { TextureHandle handle; };
}

namespace BSResource {
    template<> class EntryDB<BSTextureDB::DBTraits> {
    public:
        char pad[0x22700];
        EntryQueue<BSTextureStreamer::TextureEntry> releaseQueues[64];
        volatile uint32_t releaseCount;
    };
}
extern BSTextureStreamer::TextureDB* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

namespace BSTLocklessQueue {
    template<class T, unsigned int N, unsigned int M> class PtrMultiProdCons {
    public:
        void Add(T*);
        char pad[0x400];
    };
    template<class T, unsigned int N, unsigned int M> class ObjMultiProdCons {
    public:
        PtrMultiProdCons<T, 2 * N, M> Queued;
        PtrMultiProdCons<T, 2 * N, M> Free;
    };
}

struct RingQueue;
void* RingQueuePop(RingQueue*);


namespace BSTextureStreamer {
    class Manager {
    public:
        BSResource::ErrorCode WaitForStreamedHandle(const TextureHandle& arHandle);
        char pad0[0x98580];
        BSTLocklessQueue::ObjMultiProdCons<TextureEscalateRequest, 32, 0> EscalateQueue;
        char pad1[0x98da0 - 0x98d80];
        BSEventFlag HasWork;
        BSEventFlag AnyTextureComplete;
        char pad2[0x99a50 - 0x98db0];
        bool bRun;
    };
}

// src: PC_PDB_2019 0x141cbb510
BSResource::ErrorCode BSTextureStreamer::Manager::WaitForStreamedHandle(const TextureHandle& arHandle)
{
    bool escalated = false;
    while (true) {
        if (!Pending(arHandle.pEntry, arHandle.pEntry)) break;
        if (!escalated) {
            TextureEscalateRequest* request = static_cast<TextureEscalateRequest*>(
                RingQueuePop(reinterpret_cast<RingQueue*>(&EscalateQueue.Free)));
            escalated = request != 0;
            if (escalated) {
                TextureEntry* entry = arHandle.pEntry;
                _InterlockedIncrement(&entry->Ctrl);
                TextureEntry* old = request->handle.pEntry;
                if (entry != old) {
                    request->handle.pEntry = entry;
                    if (old) {
                        TextureDB* db = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
                        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(old)) {
                            unsigned int i = db->releaseCount + 0x3f;
                            db->releaseQueues[i & 0x3f].Push(old);
                        }
                    }
                }
                EscalateQueue.Queued.Add(request);
                SetEvent(HasWork.hEvent);
            }
        }
        if (bRun) {
            SetEvent(HasWork.hEvent);
            WaitForSingleObjectEx(AnyTextureComplete.hEvent, 16u, FALSE);
        }
    }
    bool missing = false;
    if (arHandle.pEntry) {
        unsigned int state = 0x70000000 & arHandle.pEntry->Ctrl;
        missing = state == 0x50000000 || state == 0;
    }
    return missing ? BSResource::kNotExist : BSResource::kNone;
}
}   // namespace ns_BSTextureStreamer_Manager_WaitForStreamedHandle

// @f4 0x141cbb6a0  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_begin_BSTextureStreamer {
struct Page
{
    unsigned char cBuffer[0x22000];
    Page* pNext;
};

class BSTObjectArena
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = pCurrAddPos;
        if (pCurr && where >= pCurr->cBuffer + 0x22000 && pCurr->pNext)
            where = pCurr->pNext->cBuffer;
        return where;
    }

    Position BSTObjectArena_begin_BSTextureStreamer() const;

    void* pHead;
    uint8_t unknown008[0x8];
    Page* pCurr;
    uint8_t unknown018[0x8];
    unsigned char* pCurrAddPos;
    unsigned char* pCurrHeadPos;
};

Position BSTObjectArena::BSTObjectArena_begin_BSTextureStreamer() const
{
    return pCurrHeadPos == pCurrAddPos ? Position(StartPosition(), 0) : Position(pHead ? pCurrHeadPos : 0, pHead);
}
}   // namespace ns_BSTObjectArena_begin_BSTextureStreamer

// @f4 0x141cbb780  VC/Memory:1432
struct Deletable
{
	virtual ~Deletable();
};

void std_unique_ptr_reset_BSTextureStreamer(Deletable** apThis, Deletable* apObject)
{
	if (apObject != *apThis)
	{
		if (*apThis)
			delete (*apThis);
		*apThis = apObject;
	}
}

// @f4 0x141cbb7c0  bsmain/BSTextureStreamer.cpp:1118
namespace ns_BSTextureStreamer_Manager_zscrapAllocate {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);
void ScrapHeap_Allocate(void*, uint32_t, uint32_t);

void BSTextureStreamer_Manager_zscrapAllocate(void*, uint32_t auiNumItems, uint32_t auiSize)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), auiNumItems * auiSize, 8);
}
}   // namespace ns_BSTextureStreamer_Manager_zscrapAllocate

// @f4 0x141cbb820  bsmain/BSTextureStreamer.cpp:1126
namespace ns_BSTextureStreamer_Manager_zscrapDeallocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTextureStreamer_Manager_zscrapDeallocate(ScrapAllocator*, void* apPtr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPtr);
}
}   // namespace ns_BSTextureStreamer_Manager_zscrapDeallocate

// @f4 0x142af46e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTextureStreamer {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTextureStreamer();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTextureStreamer()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTextureStreamer);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTextureStreamer

// @f4 0x142af46f0  bsmain/BSTextureStreamer.cpp:1078
namespace ns_init_BSTextureStreamer_DDSEXT {
extern unsigned char DDSEXT[];
void BSResource_ID_ctor_char_BSResourceID(void*, const char*);

void init_BSTextureStreamer_DDSEXT()
{
    BSResource_ID_ctor_char_BSResourceID(DDSEXT, ".dds");
}
}   // namespace ns_init_BSTextureStreamer_DDSEXT

// @f4 0x142af4710  bsmain/BSTextureStreamer.cpp:1079
namespace ns_init_BSTextureStreamer_DDXEXT {

extern ResourceId DDXEXT;
ResourceId* BSResource_ID_ctor_char_BSResourceID(ResourceId* id, const char* path);

void init_BSTextureStreamer_DDXEXT()
{
    BSResource_ID_ctor_char_BSResourceID(&DDXEXT, ".ddx");
}
}   // namespace ns_init_BSTextureStreamer_DDXEXT

// @f4 0x142af4730  bsmain/BSTextureStreamer.cpp:1080
extern unsigned char GNFEXT[];
void BSResource_ID_ctor_char_BSResourceID(void*, const char*);

void init_BSTextureStreamer_GNFEXT()
{
    BSResource_ID_ctor_char_BSResourceID(GNFEXT, ".gnf");
}

// @f4 0x142af4750  bsmain/BSTextureStreamer.cpp:1077
namespace ns_init_BSTextureStreamer_TDXEXT {
extern unsigned char TDXEXT[];
void BSResource_ID_ctor_char_BSResourceID(void*, const char*);

void init_BSTextureStreamer_TDXEXT()
{
    BSResource_ID_ctor_char_BSResourceID(TDXEXT, ".tdx");
}
}   // namespace ns_init_BSTextureStreamer_TDXEXT

// @f4 0x142bfe500
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTextureStreamer {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<B...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTextureStreamer()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTextureStreamer
